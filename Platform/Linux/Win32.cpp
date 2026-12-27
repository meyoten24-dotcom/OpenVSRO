// Objects, threads, time and system information of the Windows API on Linux (include\windows.h).

#include <windows.h>
#include <process.h>

#include <sched.h>
#include <sys/random.h>
#include <sys/resource.h>
#include <sys/syscall.h>
#include <sys/sysinfo.h>
#include <time.h>
#include <unistd.h>

#include <atomic>
#include <vector>

#include "Fault.h"
#include "Handle.h"

// ---------------------------------------------------------------------------------- errors
static thread_local DWORD t_dwLastError;

DWORD GetLastError()                { return t_dwLastError; }
void  SetLastError(DWORD dwError)   { t_dwLastError = dwError; }

BOOL FailErrno()
{
    DWORD dwError;
    switch (errno)
    {
    case ENOENT:    dwError = ERROR_FILE_NOT_FOUND; break;
    case ENOTDIR:   dwError = ERROR_PATH_NOT_FOUND; break;
    case EACCES:
    case EPERM:
    case EROFS:
    case EISDIR:    dwError = ERROR_ACCESS_DENIED; break;
    case EEXIST:    dwError = ERROR_ALREADY_EXISTS; break;
    case EBADF:     dwError = ERROR_INVALID_HANDLE; break;
    case ENOMEM:    dwError = ERROR_NOT_ENOUGH_MEMORY; break;
    case EINVAL:    dwError = ERROR_INVALID_PARAMETER; break;
    default:        dwError = 0x20000000 | errno; break;    // (application-defined range)
    }
    SetLastError(dwError);
    return FALSE;
}

// ---------------------------------------------------------------------------------- handles
namespace
{

// A handle has 31 bits, as code that keeps one in an int expects (GFXFileManager): 2 are zero, 16
// say which slot, 13 how often the slot was used.
const size_t MAX_HANDLES = 65536 - 1;
const DWORD MAX_COUNT = 0x1FFF;

struct HandleSlot
{
    std::mutex lock;
    DWORD nCount;       // how often the slot was used; part of the handle
    std::shared_ptr<CHandleObject> pObject;
};

struct HandleTable
{
    std::mutex lock;
    std::vector<DWORD> freeSlots;
    DWORD nUsed = 0;
    HandleSlot slots[MAX_HANDLES];
};

// Never destroyed: threads still run while the static objects are.
HandleTable& Handles()
{
    static HandleTable* s_pTable = new HandleTable();
    return *s_pTable;
}

HandleSlot* LockSlot(HANDLE hObject, std::unique_lock<std::mutex>& lock)
{
    ULONG_PTR n = (ULONG_PTR)hObject;
    size_t nSlot = ((n >> 2) & 0xFFFF) - 1;
    if (n > 0x7FFFFFFF || (n & 3) != 0 || nSlot >= MAX_HANDLES)
        return NULL;
    HandleSlot& slot = Handles().slots[nSlot];
    lock = std::unique_lock<std::mutex>(slot.lock);
    if (!slot.pObject || slot.nCount != (DWORD)(n >> 18))
        return NULL;
    return &slot;
}

} // namespace

HANDLE NewHandle(std::shared_ptr<CHandleObject> pObject)
{
    HandleTable& table = Handles();
    DWORD nSlot;
    {
        std::lock_guard<std::mutex> lock(table.lock);
        if (!table.freeSlots.empty())
        {
            nSlot = table.freeSlots.back();
            table.freeSlots.pop_back();
        }
        else if (table.nUsed < MAX_HANDLES)
            nSlot = table.nUsed++;
        else
        {
            SetLastError(ERROR_NOT_ENOUGH_MEMORY);
            return NULL;
        }
    }
    HandleSlot& slot = table.slots[nSlot];
    std::lock_guard<std::mutex> lock(slot.lock);
    slot.pObject = std::move(pObject);
    slot.nCount = (slot.nCount + 1) & MAX_COUNT;
    return (HANDLE)(ULONG_PTR)((slot.nCount << 18) | ((nSlot + 1) << 2));
}

std::shared_ptr<CHandleObject> FindHandle(HANDLE hObject)
{
    std::unique_lock<std::mutex> lock;
    HandleSlot* pSlot = LockSlot(hObject, lock);
    if (!pSlot)
        return nullptr;
    return pSlot->pObject;
}

BOOL CloseHandle(HANDLE hObject)
{
    if (hObject == GetCurrentThread() || hObject == GetCurrentProcess())
        return TRUE;
    std::shared_ptr<CHandleObject> pObject;     // destroyed after the locks are released
    {
        std::unique_lock<std::mutex> lock;
        HandleSlot* pSlot = LockSlot(hObject, lock);
        if (!pSlot)
        {
            SetLastError(ERROR_INVALID_HANDLE);
            return FALSE;
        }
        pObject.swap(pSlot->pObject);
    }
    HandleTable& table = Handles();
    std::lock_guard<std::mutex> lock(table.lock);
    table.freeSlots.push_back((DWORD)(((ULONG_PTR)hObject >> 2) & 0xFFFF) - 1);
    return TRUE;
}

DWORD WaitForSingleObject(HANDLE hObject, DWORD dwMilliseconds)
{
    std::shared_ptr<CHandleObject> p = FindHandle(hObject);
    if (!p)
    {
        SetLastError(ERROR_INVALID_HANDLE);
        return WAIT_FAILED;
    }
    return p->Wait(dwMilliseconds);
}

DWORD WaitForMultipleObjects(DWORD nCount, const HANDLE* phObject, BOOL bAll, DWORD dwMilliseconds)
{
    if (!bAll)
    {
        SetLastError(ERROR_INVALID_PARAMETER);
        return WAIT_FAILED;
    }
    ULONGLONG nStart = GetTickCount64();
    for (DWORD i = 0; i < nCount; ++i)
    {
        ULONGLONG nGone = GetTickCount64() - nStart;
        DWORD dwLeft = dwMilliseconds == INFINITE ? INFINITE : nGone < dwMilliseconds ? (DWORD)(dwMilliseconds - nGone) : 0;
        DWORD dwResult = WaitForSingleObject(phObject[i], dwLeft);
        if (dwResult != WAIT_OBJECT_0)
            return dwResult;
    }
    return WAIT_OBJECT_0;
}

// ---------------------------------------------------------------------------------- events ...
namespace
{

struct Waitable : CHandleObject
{
    std::mutex m;
    std::condition_variable cv;

    template <class F> bool WaitUntil(std::unique_lock<std::mutex>& lock, DWORD dwMilliseconds, F ready)
    {
        if (dwMilliseconds == INFINITE)
        {
            cv.wait(lock, ready);
            return true;
        }
        return cv.wait_for(lock, std::chrono::milliseconds(dwMilliseconds), ready);
    }
};

struct Event : Waitable
{
    bool bManualReset, bSet;

    virtual DWORD Wait(DWORD dwMilliseconds)
    {
        std::unique_lock<std::mutex> lock(m);
        if (!WaitUntil(lock, dwMilliseconds, [&] { return bSet; }))
            return WAIT_TIMEOUT;
        if (!bManualReset)
            bSet = false;
        return WAIT_OBJECT_0;
    }
};

struct Semaphore : Waitable
{
    LONG lCount, lMaximum;
    int  fdName = -1;

    virtual ~Semaphore()
    {
        if (fdName != -1)
            close(fdName);
    }

    virtual DWORD Wait(DWORD dwMilliseconds)
    {
        std::unique_lock<std::mutex> lock(m);
        if (!WaitUntil(lock, dwMilliseconds, [&] { return lCount > 0; }))
            return WAIT_TIMEOUT;
        --lCount;
        return WAIT_OBJECT_0;
    }
};

struct Mutex : Waitable
{
    DWORD dwOwner = 0;
    int   nLocks = 0;

    virtual DWORD Wait(DWORD dwMilliseconds)
    {
        DWORD dwThread = GetCurrentThreadId();
        std::unique_lock<std::mutex> lock(m);
        if (!WaitUntil(lock, dwMilliseconds, [&] { return nLocks == 0 || dwOwner == dwThread; }))
            return WAIT_TIMEOUT;
        dwOwner = dwThread;
        ++nLocks;
        return WAIT_OBJECT_0;
    }
};

struct Thread : Waitable
{
    unsigned (*pfn)(void*) = NULL;
    void* pArg = NULL;
    DWORD dwThreadID = 0;
    DWORD dwExitCode = STILL_ACTIVE;
    bool  bStarted = false, bDone = false;
    int   nSuspended = 0;

    virtual DWORD Wait(DWORD dwMilliseconds)
    {
        std::unique_lock<std::mutex> lock(m);
        return WaitUntil(lock, dwMilliseconds, [&] { return bDone; }) ? WAIT_OBJECT_0 : WAIT_TIMEOUT;
    }
};

struct ThreadExit { unsigned nCode; };

} // namespace

HANDLE CreateEventA(LPSECURITY_ATTRIBUTES, BOOL bManualReset, BOOL bInitialState, LPCSTR)
{
    std::shared_ptr<Event> p = std::make_shared<Event>();
    p->bManualReset = bManualReset != FALSE;
    p->bSet = bInitialState != FALSE;
    SetLastError(ERROR_SUCCESS);
    return NewHandle(p);
}

BOOL SetEvent(HANDLE hEvent)
{
    std::shared_ptr<Event> p = GetHandleObject<Event>(hEvent);
    if (!p)
        return FALSE;
    std::lock_guard<std::mutex> lock(p->m);
    p->bSet = true;
    if (p->bManualReset)
        p->cv.notify_all();
    else
        p->cv.notify_one();
    return TRUE;
}

BOOL ResetEvent(HANDLE hEvent)
{
    std::shared_ptr<Event> p = GetHandleObject<Event>(hEvent);
    if (!p)
        return FALSE;
    std::lock_guard<std::mutex> lock(p->m);
    p->bSet = false;
    return TRUE;
}

// A name only tells whether another process has one of it; the count is not shared.
HANDLE CreateSemaphoreA(LPSECURITY_ATTRIBUTES, LONG lInitial, LONG lMaximum, LPCSTR pszName)
{
    if (lMaximum <= 0 || lInitial < 0 || lInitial > lMaximum)
    {
        SetLastError(ERROR_INVALID_PARAMETER);
        return NULL;
    }
    std::shared_ptr<Semaphore> p = std::make_shared<Semaphore>();
    p->lCount = lInitial;
    p->lMaximum = lMaximum;
    if (pszName)
        p->fdName = BSTakeName(pszName);
    HANDLE hSemaphore = NewHandle(p);
    if (hSemaphore)
        SetLastError(pszName && p->fdName == -1 ? ERROR_ALREADY_EXISTS : ERROR_SUCCESS);
    return hSemaphore;
}

BOOL ReleaseSemaphore(HANDLE hSemaphore, LONG lCount, LPLONG plPrevious)
{
    std::shared_ptr<Semaphore> p = GetHandleObject<Semaphore>(hSemaphore);
    if (!p)
        return FALSE;
    std::lock_guard<std::mutex> lock(p->m);
    if (lCount <= 0 || lCount > p->lMaximum - p->lCount)
    {
        SetLastError(lCount <= 0 ? ERROR_INVALID_PARAMETER : 298);  // ERROR_TOO_MANY_POSTS
        return FALSE;
    }
    if (plPrevious)
        *plPrevious = p->lCount;
    p->lCount += lCount;
    if (lCount == 1)
        p->cv.notify_one();
    else
        p->cv.notify_all();
    return TRUE;
}

HANDLE CreateMutexA(LPSECURITY_ATTRIBUTES, BOOL bInitialOwner, LPCSTR)
{
    std::shared_ptr<Mutex> p = std::make_shared<Mutex>();
    if (bInitialOwner)
        p->Wait(0);
    SetLastError(ERROR_SUCCESS);
    return NewHandle(p);
}

BOOL ReleaseMutex(HANDLE hMutex)
{
    std::shared_ptr<Mutex> p = GetHandleObject<Mutex>(hMutex);
    if (!p)
        return FALSE;
    std::lock_guard<std::mutex> lock(p->m);
    if (p->nLocks == 0 || p->dwOwner != GetCurrentThreadId())
    {
        SetLastError(288);      // ERROR_NOT_OWNER
        return FALSE;
    }
    if (--p->nLocks == 0)
        p->cv.notify_one();
    return TRUE;
}

void InitializeCriticalSection(CRITICAL_SECTION* pcs)
{
    pthread_mutexattr_t attr;
    pthread_mutexattr_init(&attr);
    pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);
    pthread_mutex_init(&pcs->m, &attr);
    pthread_mutexattr_destroy(&attr);
}

void DeleteCriticalSection(CRITICAL_SECTION* pcs)
{
    pthread_mutex_destroy(&pcs->m);
}

// ---------------------------------------------------------------------------------- threads
static void* ThreadMain(void* pParam)
{
    std::shared_ptr<Thread> p = *(std::shared_ptr<Thread>*)pParam;
    delete (std::shared_ptr<Thread>*)pParam;
    BSFaultInitThread();
    {
        std::unique_lock<std::mutex> lock(p->m);
        p->dwThreadID = GetCurrentThreadId();
        p->cv.notify_all();
        p->cv.wait(lock, [&] { return p->nSuspended == 0; });
        p->bStarted = true;
    }
    unsigned nCode;
    try
    {
        nCode = p->pfn(p->pArg);
    }
    catch (ThreadExit& exit)
    {
        nCode = exit.nCode;
    }
    std::lock_guard<std::mutex> lock(p->m);
    p->dwExitCode = nCode;
    p->bDone = true;
    p->cv.notify_all();
    return NULL;
}

UINT_PTR _beginthreadex(void*, unsigned nStackSize, unsigned (*pfn)(void*), void* pArg,
                        unsigned nFlags, unsigned* pnThreadID)
{
    std::shared_ptr<Thread> p = std::make_shared<Thread>();
    p->pfn = pfn;
    p->pArg = pArg;
    p->nSuspended = (nFlags & CREATE_SUSPENDED) ? 1 : 0;
    HANDLE hThread = NewHandle(p);
    if (!hThread)
        return 0;

    // The size asked for is the part that is there at once on Windows; the whole stack has 1 MB.
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    pthread_attr_setstacksize(&attr, nStackSize > 0x200000 ? (nStackSize + 0xFFFF) & ~0xFFFFu : 0x200000);
    pthread_t thread;
    std::shared_ptr<Thread>* pParam = new std::shared_ptr<Thread>(p);
    int nError = pthread_create(&thread, &attr, ThreadMain, pParam);
    pthread_attr_destroy(&attr);
    if (nError != 0)
    {
        delete pParam;
        CloseHandle(hThread);
        errno = nError;
        FailErrno();
        return 0;
    }
    std::unique_lock<std::mutex> lock(p->m);
    p->cv.wait(lock, [&] { return p->dwThreadID != 0; });
    if (pnThreadID)
        *pnThreadID = p->dwThreadID;
    return (UINT_PTR)hThread;
}

void _endthreadex(unsigned nCode)
{
    throw ThreadExit{ nCode };
}

HANDLE CreateThread(LPSECURITY_ATTRIBUTES, SIZE_T nStackSize, LPTHREAD_START_ROUTINE pfn,
                    LPVOID pArg, DWORD dwFlags, LPDWORD pdwThreadID)
{
    return (HANDLE)_beginthreadex(NULL, (unsigned)nStackSize, pfn, pArg, dwFlags, pdwThreadID);
}

DWORD ResumeThread(HANDLE hThread)
{
    std::shared_ptr<Thread> p = GetHandleObject<Thread>(hThread);
    if (!p)
        return (DWORD)-1;
    std::lock_guard<std::mutex> lock(p->m);
    DWORD dwCount = p->nSuspended;
    if (p->nSuspended > 0 && --p->nSuspended == 0)
        p->cv.notify_all();
    return dwCount;
}

DWORD SuspendThread(HANDLE hThread)
{
    std::shared_ptr<Thread> p = GetHandleObject<Thread>(hThread);
    if (!p)
        return (DWORD)-1;
    std::lock_guard<std::mutex> lock(p->m);
    if (p->bStarted)
    {
        SetLastError(ERROR_ACCESS_DENIED);
        return (DWORD)-1;
    }
    return p->nSuspended++;
}

BOOL SetThreadPriority(HANDLE, int)
{
    return TRUE;        // every thread has the priority of the process
}

BOOL GetExitCodeThread(HANDLE hThread, LPDWORD pdwCode)
{
    std::shared_ptr<Thread> p = GetHandleObject<Thread>(hThread);
    if (!p)
        return FALSE;
    std::lock_guard<std::mutex> lock(p->m);
    *pdwCode = p->dwExitCode;
    return TRUE;
}

HANDLE GetCurrentThread()       { return (HANDLE)(LONG_PTR)-2; }
HANDLE GetCurrentProcess()      { return (HANDLE)(LONG_PTR)-1; }
DWORD  GetCurrentProcessId()    { return (DWORD)getpid(); }

DWORD GetCurrentThreadId()
{
    static thread_local DWORD t_dwThreadID = (DWORD)syscall(SYS_gettid);
    return t_dwThreadID;
}

void ExitProcess(UINT nCode)
{
    fflush(NULL);
    _exit((int)nCode);
}

void Sleep(DWORD dwMilliseconds)
{
    if (dwMilliseconds == 0)
    {
        sched_yield();
        return;
    }
    timespec ts = { (time_t)(dwMilliseconds / 1000), (long)(dwMilliseconds % 1000) * 1000000 };
    while (nanosleep(&ts, &ts) == -1 && errno == EINTR)
        ;
}

BOOL SwitchToThread()
{
    return sched_yield() == 0;
}

void DebugBreak()
{
    __asm__ volatile("int3");
}

BOOL IsDebuggerPresent()
{
    int nTracer = 0;
    if (FILE* pFile = fopen("/proc/self/status", "r"))
    {
        char szLine[256];
        while (fgets(szLine, sizeof(szLine), pFile))
            if (sscanf(szLine, "TracerPid: %d", &nTracer) == 1)
                break;
        fclose(pFile);
    }
    return nTracer != 0;
}

void OutputDebugStringA(LPCSTR)
{
}

// ---------------------------------------------------------------------------------- time
// FILETIME: 100 ns since 1601-01-01.
static const LONGLONG UNIX_EPOCH = 116444736000000000LL;

static LONGLONG FromFileTime(const FILETIME* pft)
{
    return ((LONGLONG)pft->dwHighDateTime << 32) | pft->dwLowDateTime;
}

static void ToFileTime(LONGLONG n, FILETIME* pft)
{
    pft->dwLowDateTime = (DWORD)n;
    pft->dwHighDateTime = (DWORD)(n >> 32);
}

static LONGLONG FloorDiv(LONGLONG a, LONGLONG b)
{
    return a / b - (a % b < 0);
}

static void TmToSystemTime(const tm& t, int nMilliseconds, SYSTEMTIME* pst)
{
    pst->wYear = (WORD)(t.tm_year + 1900);
    pst->wMonth = (WORD)(t.tm_mon + 1);
    pst->wDayOfWeek = (WORD)t.tm_wday;
    pst->wDay = (WORD)t.tm_mday;
    pst->wHour = (WORD)t.tm_hour;
    pst->wMinute = (WORD)t.tm_min;
    pst->wSecond = (WORD)t.tm_sec;
    pst->wMilliseconds = (WORD)nMilliseconds;
}

void GetLocalTime(SYSTEMTIME* pst)
{
    timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    tm t;
    localtime_r(&ts.tv_sec, &t);
    TmToSystemTime(t, (int)(ts.tv_nsec / 1000000), pst);
}

BOOL SetLocalTime(const SYSTEMTIME* pst)
{
    tm t = {};
    t.tm_year = pst->wYear - 1900;
    t.tm_mon = pst->wMonth - 1;
    t.tm_mday = pst->wDay;
    t.tm_hour = pst->wHour;
    t.tm_min = pst->wMinute;
    t.tm_sec = pst->wSecond;
    t.tm_isdst = -1;
    timespec ts = { mktime(&t), pst->wMilliseconds * 1000000L };
    if (clock_settime(CLOCK_REALTIME, &ts) == 0)
        return TRUE;
    SetLastError(errno == EPERM ? ERROR_PRIVILEGE_NOT_HELD : ERROR_INVALID_PARAMETER);
    return FALSE;
}

LONG CompareFileTime(const FILETIME* a, const FILETIME* b)
{
    ULONGLONG x = ((ULONGLONG)a->dwHighDateTime << 32) | a->dwLowDateTime;
    ULONGLONG y = ((ULONGLONG)b->dwHighDateTime << 32) | b->dwLowDateTime;
    return x < y ? -1 : x > y;
}

void GetSystemTime(SYSTEMTIME* pst)
{
    FILETIME ft;
    GetSystemTimeAsFileTime(&ft);
    FileTimeToSystemTime(&ft, pst);
}

void GetSystemTimeAsFileTime(FILETIME* pft)
{
    timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    ToFileTime(ts.tv_sec * 10000000LL + ts.tv_nsec / 100 + UNIX_EPOCH, pft);
}

// The times of this process; the start time is not known (0).
BOOL GetProcessTimes(HANDLE, FILETIME* pCreation, FILETIME* pExit, FILETIME* pKernel, FILETIME* pUser)
{
    rusage usage;
    if (getrusage(RUSAGE_SELF, &usage) != 0)
        return FailErrno();
    ToFileTime(0, pCreation);
    ToFileTime(0, pExit);
    ToFileTime(usage.ru_stime.tv_sec * 10000000LL + usage.ru_stime.tv_usec * 10, pKernel);
    ToFileTime(usage.ru_utime.tv_sec * 10000000LL + usage.ru_utime.tv_usec * 10, pUser);
    return TRUE;
}

BOOL FileTimeToSystemTime(const FILETIME* pft, SYSTEMTIME* pst)
{
    LONGLONG n = FromFileTime(pft);
    if (n < 0)
    {
        SetLastError(ERROR_INVALID_PARAMETER);
        return FALSE;
    }
    n -= UNIX_EPOCH;
    time_t tSeconds = FloorDiv(n, 10000000);
    tm t;
    gmtime_r(&tSeconds, &t);
    TmToSystemTime(t, (int)((n - tSeconds * 10000000) / 10000), pst);
    return TRUE;
}

BOOL SystemTimeToFileTime(const SYSTEMTIME* pst, FILETIME* pft)
{
    static const BYTE s_byDays[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    bool bLeap = (pst->wYear % 4 == 0 && pst->wYear % 100 != 0) || pst->wYear % 400 == 0;
    if (pst->wYear < 1601 || pst->wYear > 30827 || pst->wMonth < 1 || pst->wMonth > 12 ||
        pst->wDay < 1 || pst->wDay > s_byDays[pst->wMonth - 1] + (bLeap && pst->wMonth == 2) ||
        pst->wHour > 23 || pst->wMinute > 59 || pst->wSecond > 59 || pst->wMilliseconds > 999)
    {
        SetLastError(ERROR_INVALID_PARAMETER);
        return FALSE;
    }
    tm t = {};
    t.tm_year = pst->wYear - 1900;
    t.tm_mon = pst->wMonth - 1;
    t.tm_mday = pst->wDay;
    t.tm_hour = pst->wHour;
    t.tm_min = pst->wMinute;
    t.tm_sec = pst->wSecond;
    ToFileTime(timegm(&t) * 10000000LL + pst->wMilliseconds * 10000LL + UNIX_EPOCH, pft);
    return TRUE;
}

// Both use the offset of now, not the one of the time given, as Windows.
static LONGLONG LocalOffset()
{
    time_t tNow = time(NULL);
    tm t;
    localtime_r(&tNow, &t);
    return t.tm_gmtoff * 10000000LL;
}

BOOL FileTimeToLocalFileTime(const FILETIME* pft, FILETIME* pftLocal)
{
    ToFileTime(FromFileTime(pft) + LocalOffset(), pftLocal);
    return TRUE;
}

BOOL LocalFileTimeToFileTime(const FILETIME* pftLocal, FILETIME* pft)
{
    ToFileTime(FromFileTime(pftLocal) - LocalOffset(), pft);
    return TRUE;
}

ULONGLONG GetTickCount64()
{
    timespec ts;
    clock_gettime(CLOCK_BOOTTIME, &ts);
    return ts.tv_sec * 1000ULL + ts.tv_nsec / 1000000;
}

DWORD GetTickCount()
{
    return (DWORD)GetTickCount64();
}

BOOL QueryPerformanceCounter(LARGE_INTEGER* p)
{
    timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    p->QuadPart = ts.tv_sec * 10000000LL + ts.tv_nsec / 100;
    return TRUE;
}

BOOL QueryPerformanceFrequency(LARGE_INTEGER* p)
{
    p->QuadPart = 10000000;
    return TRUE;
}

// ---------------------------------------------------------------------------------- the system
void GetSystemInfo(SYSTEM_INFO* pInfo)
{
    pInfo->dwPageSize = (DWORD)sysconf(_SC_PAGESIZE);
    // The CPUs the process may use, not the ones of the machine (containers, taskset).
    cpu_set_t set;
    int nCpus = sched_getaffinity(0, sizeof(set), &set) == 0 ? CPU_COUNT(&set)
                                                             : (int)sysconf(_SC_NPROCESSORS_ONLN);
    pInfo->dwNumberOfProcessors = nCpus > 0 ? nCpus : 1;
}

void GlobalMemoryStatus(MEMORYSTATUS* pStatus)
{
    struct sysinfo info;
    memset(pStatus, 0, sizeof(*pStatus));
    pStatus->dwLength = sizeof(*pStatus);
    if (sysinfo(&info) != 0)
        return;
    SIZE_T nUnit = info.mem_unit;
    pStatus->dwTotalPhys = info.totalram * nUnit;
    pStatus->dwAvailPhys = (info.freeram + info.bufferram) * nUnit;
    pStatus->dwTotalPageFile = (info.totalram + info.totalswap) * nUnit;
    pStatus->dwAvailPageFile = (info.freeram + info.freeswap) * nUnit;
    pStatus->dwTotalVirtual = pStatus->dwAvailVirtual = 0x7FFFFFFE0000ULL;
    pStatus->dwMemoryLoad = info.totalram ? (DWORD)(100 - info.freeram * 100 / info.totalram) : 0;
}

HRESULT CoCreateGuid(GUID* pGuid)
{
    BYTE* p = (BYTE*)pGuid;
    size_t nDone = 0;
    while (nDone < sizeof(*pGuid))
    {
        ssize_t n = getrandom(p + nDone, sizeof(*pGuid) - nDone, 0);
        if (n < 0 && errno != EINTR)
            return E_FAIL;
        if (n > 0)
            nDone += n;
    }
    // Version 4, as Windows makes them.
    pGuid->Data3 = (WORD)((pGuid->Data3 & 0x0FFF) | 0x4000);
    pGuid->Data4[0] = (BYTE)((pGuid->Data4[0] & 0x3F) | 0x80);
    return S_OK;
}

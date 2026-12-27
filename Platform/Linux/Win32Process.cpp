// Processes, libraries, the console and queues between threads of the Windows API on Linux
// (include\windows.h).

#include <windows.h>
#include <tlhelp32.h>

#include <dirent.h>
#include <dlfcn.h>
#include <fcntl.h>
#include <limits.h>
#include <poll.h>
#include <signal.h>
#include <spawn.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <sys/un.h>
#include <sys/wait.h>
#include <termios.h>
#include <unistd.h>

#include <deque>
#include <map>
#include <string>
#include <vector>

#include "Handle.h"
#include "Path.h"

// ---------------------------------------------------------------------------------- queues
namespace
{

struct CompletionPort : CHandleObject
{
    struct PACKET
    {
        DWORD        dwBytes;
        ULONG_PTR    ulKey;
        LPOVERLAPPED pOverlapped;
    };
    std::mutex m;
    std::condition_variable cv;
    std::deque<PACKET> packets;
};

} // namespace

HANDLE CreateIoCompletionPort(HANDLE hFile, HANDLE hPort, ULONG_PTR, DWORD)
{
    if (hFile != INVALID_HANDLE_VALUE || hPort)
    {
        SetLastError(ERROR_INVALID_PARAMETER);
        return NULL;
    }
    return NewHandle(std::make_shared<CompletionPort>());
}

BOOL PostQueuedCompletionStatus(HANDLE hPort, DWORD dwBytes, ULONG_PTR ulKey, LPOVERLAPPED pOverlapped)
{
    std::shared_ptr<CompletionPort> p = GetHandleObject<CompletionPort>(hPort);
    if (!p)
        return FALSE;
    std::lock_guard<std::mutex> lock(p->m);
    CompletionPort::PACKET packet = { dwBytes, ulKey, pOverlapped };
    p->packets.push_back(packet);
    p->cv.notify_one();
    return TRUE;
}

BOOL GetQueuedCompletionStatus(HANDLE hPort, LPDWORD pdwBytes, ULONG_PTR* pulKey, LPOVERLAPPED* pp,
                               DWORD dwMilliseconds)
{
    *pp = NULL;
    std::shared_ptr<CompletionPort> p = GetHandleObject<CompletionPort>(hPort);
    if (!p)
        return FALSE;
    std::unique_lock<std::mutex> lock(p->m);
    auto ready = [&] { return !p->packets.empty(); };
    if (dwMilliseconds == INFINITE)
        p->cv.wait(lock, ready);
    else if (!p->cv.wait_for(lock, std::chrono::milliseconds(dwMilliseconds), ready))
    {
        SetLastError(WAIT_TIMEOUT);
        return FALSE;
    }
    *pdwBytes = p->packets.front().dwBytes;
    *pulKey = p->packets.front().ulKey;
    *pp = p->packets.front().pOverlapped;
    p->packets.pop_front();
    return TRUE;
}

// ---------------------------------------------------------------------------------- timers
// All timers are called from one thread, one after the other.
namespace
{

typedef std::chrono::steady_clock Clock;

struct Timer
{
    WAITORTIMERCALLBACK pfn;
    PVOID               pParam;
    Clock::duration     period;
    Clock::time_point   due;
};

struct TimerQueue
{
    std::mutex m;
    std::condition_variable cv;
    std::map<ULONG_PTR, Timer> timers;
    ULONG_PTR nLast = 0;
    bool bStarted = false;
};

// Never destroyed: its thread runs until the process ends.
TimerQueue& Timers()
{
    static TimerQueue* s_pQueue = new TimerQueue;
    return *s_pQueue;
}

DWORD TimerThread(LPVOID)
{
    TimerQueue& queue = Timers();
    std::unique_lock<std::mutex> lock(queue.m);
    for (;;)
    {
        auto next = queue.timers.end();
        for (auto it = queue.timers.begin(); it != queue.timers.end(); ++it)
            if (next == queue.timers.end() || it->second.due < next->second.due)
                next = it;
        if (next == queue.timers.end())
        {
            queue.cv.wait(lock);
            continue;
        }
        Clock::time_point due = next->second.due;
        if (due > Clock::now())
        {
            queue.cv.wait_until(lock, due);
            continue;
        }
        Timer timer = next->second;
        if (timer.period == Clock::duration::zero())
            queue.timers.erase(next);
        else
            next->second.due += timer.period;
        lock.unlock();
        timer.pfn(timer.pParam, TRUE);
        lock.lock();
    }
    return 0;
}

} // namespace

BOOL CreateTimerQueueTimer(HANDLE* phTimer, HANDLE, WAITORTIMERCALLBACK pfn, PVOID pParam,
                           DWORD dwDue, DWORD dwPeriod, ULONG)
{
    TimerQueue& queue = Timers();
    std::lock_guard<std::mutex> lock(queue.m);
    if (!queue.bStarted)
    {
        HANDLE hThread = CreateThread(NULL, 0, TimerThread, NULL, 0, NULL);
        if (!hThread)
            return FALSE;
        CloseHandle(hThread);
        queue.bStarted = true;
    }
    Timer timer = { pfn, pParam, std::chrono::milliseconds(dwPeriod),
                    Clock::now() + std::chrono::milliseconds(dwDue) };
    queue.timers[++queue.nLast] = timer;
    *phTimer = (HANDLE)queue.nLast;
    queue.cv.notify_one();
    return TRUE;
}

BOOL DeleteTimerQueueTimer(HANDLE, HANDLE hTimer, HANDLE)
{
    TimerQueue& queue = Timers();
    std::lock_guard<std::mutex> lock(queue.m);
    return queue.timers.erase((ULONG_PTR)hTimer) != 0;
}

// ---------------------------------------------------------------------------------- processes
namespace
{

struct Snapshot : CHandleObject
{
    std::vector<PROCESSENTRY32> list;
    size_t nNext = 0;
};

} // namespace

HANDLE CreateToolhelp32Snapshot(DWORD, DWORD)
{
    std::shared_ptr<Snapshot> p = std::make_shared<Snapshot>();
    DIR* pDir = opendir("/proc");
    while (dirent* pEntry = pDir ? readdir(pDir) : NULL)
    {
        int nID = atoi(pEntry->d_name);
        char szPath[4096];
        if (nID <= 0)
            continue;
        ssize_t n = readlink(("/proc/" + std::to_string(nID) + "/exe").c_str(), szPath, sizeof(szPath) - 1);
        if (n <= 0)
            continue;       // a kernel thread or a process of somebody else
        szPath[n] = 0;
        // The name of a program that was replaced while it runs ends in " (deleted)".
        if (char* pDeleted = strstr(szPath, " (deleted)"))
            *pDeleted = 0;
        PROCESSENTRY32 entry = {};
        entry.dwSize = sizeof(entry);
        entry.th32ProcessID = nID;
        const char* pszName = strrchr(szPath, '/');
        _snprintf_s(entry.szExeFile, sizeof(entry.szExeFile), _TRUNCATE, "%s.exe", pszName ? pszName + 1 : szPath);
        p->list.push_back(entry);
    }
    if (pDir)
        closedir(pDir);
    return NewHandle(p);
}

BOOL Process32First(HANDLE hSnapshot, PROCESSENTRY32* pEntry)
{
    std::shared_ptr<Snapshot> p = GetHandleObject<Snapshot>(hSnapshot);
    if (!p)
        return FALSE;
    p->nNext = 0;
    return Process32Next(hSnapshot, pEntry);
}

BOOL Process32Next(HANDLE hSnapshot, PROCESSENTRY32* pEntry)
{
    std::shared_ptr<Snapshot> p = GetHandleObject<Snapshot>(hSnapshot);
    if (!p)
        return FALSE;
    if (p->nNext == p->list.size())
    {
        SetLastError(ERROR_NO_MORE_FILES);
        return FALSE;
    }
    *pEntry = p->list[p->nNext++];
    return TRUE;
}

namespace
{

struct Process : CHandleObject
{
    int fd = -1;        // pidfd

    virtual ~Process()
    {
        close(fd);
    }
    virtual DWORD Wait(DWORD dwMilliseconds)
    {
        pollfd p = { fd, POLLIN, 0 };
        int n;
        while ((n = poll(&p, 1, dwMilliseconds > INT_MAX ? -1 : (int)dwMilliseconds)) < 0 && errno == EINTR) {}
        return n == 1 ? WAIT_OBJECT_0 : n == 0 ? WAIT_TIMEOUT : WAIT_FAILED;
    }
};

// A child stays in the list of processes until its parent asks for its end.
DWORD WaitForChild(LPVOID pParam)
{
    while (waitpid((pid_t)(LONG_PTR)pParam, NULL, 0) == -1 && errno == EINTR) {}
    return 0;
}

} // namespace

HANDLE OpenProcess(DWORD, BOOL, DWORD dwProcessID)
{
    int fd = (int)syscall(SYS_pidfd_open, (pid_t)dwProcessID, 0);
    if (fd == -1)
    {
        FailErrno();
        return NULL;
    }
    std::shared_ptr<Process> p = std::make_shared<Process>();
    p->fd = fd;
    return NewHandle(p);
}

BOOL TerminateProcess(HANDLE hProcess, UINT nCode)
{
    if (hProcess == GetCurrentProcess())
        _exit(nCode);
    std::shared_ptr<Process> p = GetHandleObject<Process>(hProcess);
    return p && (syscall(SYS_pidfd_send_signal, p->fd, SIGKILL, NULL, 0) == 0 || FailErrno());
}

// "<path>\<name>.exe" is the program <path>/<name>. It has a session of its own, so that Ctrl+C
// and the end of this terminal do not reach it, nothing to read and the output of this program.
// Only the program is taken: no caller gives it arguments.
BOOL CreateProcessA(LPCSTR pszProgram, LPSTR, LPSECURITY_ATTRIBUTES, LPSECURITY_ATTRIBUTES, BOOL, DWORD, LPVOID,
                    LPCSTR pszDir, STARTUPINFOA*, PROCESS_INFORMATION* pInfo)
{
    if (!pszProgram)
    {
        SetLastError(ERROR_INVALID_PARAMETER);
        return FALSE;
    }
    std::string strProgram = pszProgram;
    if (strProgram.size() > 4 && strcasecmp(strProgram.c_str() + strProgram.size() - 4, ".exe") == 0)
        strProgram.erase(strProgram.size() - 4);
    strProgram = BSPath(strProgram.c_str());

    posix_spawn_file_actions_t actions;
    posix_spawn_file_actions_init(&actions);
    posix_spawn_file_actions_addopen(&actions, 0, "/dev/null", O_RDONLY, 0);
    posix_spawn_file_actions_addclosefrom_np(&actions, 3);
    if (pszDir)
        posix_spawn_file_actions_addchdir_np(&actions, BSPath(pszDir).c_str());
    posix_spawnattr_t attributes;
    posix_spawnattr_init(&attributes);
    sigset_t none;
    sigemptyset(&none);
    posix_spawnattr_setsigmask(&attributes, &none);
    posix_spawnattr_setflags(&attributes, POSIX_SPAWN_SETSID | POSIX_SPAWN_SETSIGMASK);
    char* apszArguments[] = { &strProgram[0], NULL };
    pid_t nID;
    int nError = posix_spawn(&nID, strProgram.c_str(), &actions, &attributes, apszArguments, environ);
    posix_spawnattr_destroy(&attributes);
    posix_spawn_file_actions_destroy(&actions);
    if (nError)
    {
        errno = nError;
        return FailErrno();
    }
    pInfo->dwProcessId = nID;
    pInfo->hProcess = OpenProcess(SYNCHRONIZE | PROCESS_TERMINATE, FALSE, nID);
    pInfo->hThread = CreateThread(NULL, 0x10000, WaitForChild, (LPVOID)(LONG_PTR)nID, 0, NULL);
    pInfo->dwThreadId = 0;
    return TRUE;
}

// ---------------------------------------------------------------------------------- names
// A name that one process at a time can have: an abstract socket, which goes away with the process.
int BSTakeName(const char* pszName)
{
    sockaddr_un address = {};
    address.sun_family = AF_UNIX;
    int n = snprintf(address.sun_path + 1, sizeof(address.sun_path) - 1, "OpenVSRO/%s", pszName);
    if (n >= (int)sizeof(address.sun_path) - 1)
        n = sizeof(address.sun_path) - 2;
    int fd = socket(AF_UNIX, SOCK_DGRAM | SOCK_CLOEXEC, 0);
    if (fd != -1 && bind(fd, (sockaddr*)&address, (socklen_t)(offsetof(sockaddr_un, sun_path) + 1 + n)) == 0)
        return fd;
    int nError = errno;
    if (fd != -1)
        close(fd);
    errno = nError;
    return -1;
}

// ---------------------------------------------------------------------------------- libraries
// <name>.dll is lib<name>.so next to the program.
HMODULE LoadLibraryA(LPCSTR pszFile)
{
    std::string strName = pszFile;
    for (char& c : strName)
        if (c == '\\')
            c = '/';
    strName = strName.substr(strName.rfind('/') + 1);
    size_t nDot = strName.rfind('.');
    if (nDot != std::string::npos)
        strName.erase(nDot);
    char szExe[MAX_PATH];
    GetModuleFileNameA(NULL, szExe, MAX_PATH);
    std::string strPath = BSPath(szExe);
    strPath = strPath.substr(0, strPath.rfind('/') + 1) + "lib" + strName + ".so";
    strPath = BSPath(strPath.c_str());
    if (access(strPath.c_str(), F_OK) != 0)
    {
        SetLastError(ERROR_MOD_NOT_FOUND);
        return NULL;
    }
    void* p = dlopen(strPath.c_str(), RTLD_NOW | RTLD_LOCAL);
    if (!p)
    {
        fprintf(stderr, "%s\n", dlerror());
        SetLastError(ERROR_BAD_EXE_FORMAT);
    }
    return (HMODULE)p;
}

FARPROC GetProcAddress(HMODULE hModule, LPCSTR pszName)
{
    FARPROC p = hModule ? (FARPROC)dlsym(hModule, pszName) : NULL;
    if (!p)
        SetLastError(127);      // ERROR_PROC_NOT_FOUND
    return p;
}

BOOL FreeLibrary(HMODULE hModule)
{
    return hModule && dlclose(hModule) == 0;
}

// ---------------------------------------------------------------------------------- console
HANDLE GetStdHandle(DWORD nWhich)
{
    // The number of the file, the way a program inherits it: closing it does not close the file.
    static HANDLE s_ahFile[2];
    static std::mutex s_lock;
    int fd = nWhich == STD_INPUT_HANDLE ? 0 : 1;
    std::lock_guard<std::mutex> lock(s_lock);
    if (!s_ahFile[fd])
        s_ahFile[fd] = BSFileHandle(dup(fd));
    return s_ahFile[fd];
}

DWORD GetFileType(HANDLE hFile)
{
    int fd = BSFileOf(hFile);
    struct stat st;
    if (fd == -1 || fstat(fd, &st) != 0)
        return FILE_TYPE_UNKNOWN;
    if (isatty(fd))
        return FILE_TYPE_CHAR;
    return S_ISFIFO(st.st_mode) || S_ISSOCK(st.st_mode) ? FILE_TYPE_PIPE : FILE_TYPE_DISK;
}

BOOL SetConsoleTextAttribute(HANDLE hFile, WORD wColor)
{
    // 7: the terminal's own colour. The bits are blue, green, red there and red, green, blue here.
    char szCode[16] = "\033[0m";
    if (wColor != 7)
        snprintf(szCode, sizeof(szCode), "\033[%d;3%dm", (wColor & 8) ? 1 : 0,
                 ((wColor & 1) << 2) | (wColor & 2) | ((wColor & 4) >> 2));
    DWORD dwWritten;
    return WriteFile(hFile, szCode, (DWORD)strlen(szCode), &dwWritten, NULL);
}

BOOL SetConsoleTitleA(LPCSTR pszTitle)
{
    if (isatty(1))
        printf("\033]0;%s\007", pszTitle), fflush(stdout);
    return TRUE;
}

// ---------------------------------------------------------------------------------- stop signals
// SIGINT (Ctrl+C) and SIGTERM (kill, a service manager, a container) go to one thread, which may
// do anything: a signal handler may not.
static PHANDLER_ROUTINE s_pfnCtrlHandler;
static sigset_t s_stopSignals;

__attribute__((constructor(102))) static void InitStopSignals()
{
    sigemptyset(&s_stopSignals);
    sigaddset(&s_stopSignals, SIGINT);
    sigaddset(&s_stopSignals, SIGTERM);
}

static DWORD SignalThread(LPVOID)
{
    for (;;)
    {
        int nSignal;
        if (sigwait(&s_stopSignals, &nSignal) == 0)
            s_pfnCtrlHandler(CTRL_C_EVENT);
    }
    return 0;
}

BOOL SetConsoleCtrlHandler(PHANDLER_ROUTINE pfn, BOOL bAdd)
{
    if (!pfn || !bAdd || s_pfnCtrlHandler)
        return TRUE;
    s_pfnCtrlHandler = pfn;
    // Called from the main thread before it starts any other.
    pthread_sigmask(SIG_BLOCK, &s_stopSignals, NULL);
    HANDLE hThread = CreateThread(NULL, 0, SignalThread, NULL, 0, NULL);
    if (!hThread)
        return FALSE;
    CloseHandle(hThread);
    return TRUE;
}

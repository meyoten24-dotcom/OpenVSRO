#pragma once

// The part of the Windows API the servers use, for Linux (docs/LINUX.md). The types have the sizes
// of the 64-bit Windows: DWORD and LONG are 4 bytes, wchar_t is 2 (-fshort-wchar), so the packets
// and the rows of the database keep their layout. Win32.cpp has the functions.

#include <errno.h>
#include <limits.h>
#include <pthread.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#define WINAPI
#define CALLBACK
#define APIENTRY
#define __stdcall
#define __cdecl
#define __thiscall
#define __fastcall
#define __forceinline   inline __attribute__((always_inline))
#define __int64         long long
#define __int32         int
#define __int16         short
#define __int8          char
#define _TRUNCATE       ((size_t)-1)
#define BS_DECLSPEC_noinline    __attribute__((noinline))
#define BS_DECLSPEC_noreturn    __attribute__((noreturn))
#define BS_DECLSPEC_novtable
#define BS_DECLSPEC_dllimport
#define BS_DECLSPEC_dllexport   __attribute__((visibility("default")))
#define BS_DECLSPEC_thread      __thread
#define __declspec(x)   BS_DECLSPEC_##x
#define __debugbreak()  DebugBreak()
#define CONST           const
#define FAR
#define IN
#define OUT
#define VOID            void
#define __single_inheritance
#define __multiple_inheritance
#define __virtual_inheritance
#define YieldProcessor() __builtin_ia32_pause()
#define ALREADY_HAVE_WINDOWS_TYPE           // for the ODBC headers, which then leave out these two
#define SQL_API
typedef signed char SQLSCHAR;
typedef short RETCODE;
typedef struct HWND__* SQLHWND;
#define GUID_DEFINED

typedef int                 BOOL;
typedef unsigned char       BYTE;
typedef unsigned char       BOOLEAN;
typedef char                CHAR;
typedef unsigned char       UCHAR;
typedef signed char         SCHAR;
typedef double              DOUBLE;
typedef short               SHORT;
typedef unsigned short      USHORT;
typedef unsigned short      WORD;
typedef int                 INT;
typedef unsigned int        UINT;
typedef int                 LONG;       // 4 bytes, "long" has 8 here
typedef unsigned int        ULONG;
typedef unsigned int        DWORD;
typedef long long           LONGLONG;
typedef unsigned long long  ULONGLONG;
typedef unsigned long long  DWORDLONG;
typedef unsigned long long  DWORD64;
typedef long long           INT64;
typedef unsigned long long  UINT64;
typedef unsigned int        UINT32;
typedef int                 INT32;
typedef long long           INT_PTR;    // the Windows types: "long long", not "long"
typedef unsigned long long  UINT_PTR;
typedef long long           LONG_PTR;
typedef unsigned long long  ULONG_PTR;
typedef unsigned long long  DWORD_PTR;
typedef unsigned long long  SIZE_T;
typedef long long           SSIZE_T;
typedef float               FLOAT;
typedef wchar_t             WCHAR;
typedef char                TCHAR;
typedef void*               PVOID;
typedef void*               LPVOID;
typedef const void*         LPCVOID;
typedef char*               LPSTR;
typedef char*               PSTR;
typedef const char*         LPCSTR;
typedef const char*         PCSTR;
typedef wchar_t*            LPWSTR;
typedef const wchar_t*      LPCWSTR;
typedef BYTE*               LPBYTE;
typedef BYTE*               PBYTE;
typedef WORD*               LPWORD;
typedef DWORD*              LPDWORD;
typedef DWORD*              PDWORD;
typedef LONG*               LPLONG;
typedef LONG*               PLONG;
typedef BOOL*               LPBOOL;
typedef int*                LPINT;
typedef void*               HANDLE;
typedef HANDLE*             PHANDLE;
typedef struct HINSTANCE__* HINSTANCE;
typedef HINSTANCE           HMODULE;
typedef struct HWND__*      HWND;
typedef struct HMENU__*     HMENU;
typedef struct HICON__*     HICON;
typedef struct HFONT__*     HFONT;
typedef struct HDC__*       HDC;
typedef struct HKEY__*      HKEY;
typedef INT                 HRESULT;
typedef WORD                ATOM;
typedef int                 (*FARPROC)();
typedef DWORD               COLORREF;
typedef DWORD               LCID;
typedef UINT_PTR            WPARAM;
typedef LONG_PTR            LPARAM;
typedef LONG_PTR            LRESULT;

#define TRUE    1
#define FALSE   0
#ifndef NULL
#define NULL    __null
#endif
#define MAX_PATH                260
#define INFINITE                0xFFFFFFFFu
#define INVALID_HANDLE_VALUE    ((HANDLE)(LONG_PTR)-1)
#define MAXDWORD                0xFFFFFFFFu

#define S_OK            ((HRESULT)0)
#define S_FALSE         ((HRESULT)1)
#define E_NOINTERFACE   ((HRESULT)0x80004002)
#define E_FAIL          ((HRESULT)0x80004005)
#define E_INVALIDARG    ((HRESULT)0x80070057)
#define E_OUTOFMEMORY   ((HRESULT)0x8007000E)
#define SUCCEEDED(hr)   ((HRESULT)(hr) >= 0)
#define FAILED(hr)      ((HRESULT)(hr) < 0)

#define LOWORD(l)       ((WORD)((DWORD_PTR)(l) & 0xFFFF))
#define HIWORD(l)       ((WORD)(((DWORD_PTR)(l) >> 16) & 0xFFFF))
#define LOBYTE(w)       ((BYTE)((DWORD_PTR)(w) & 0xFF))
#define HIBYTE(w)       ((BYTE)(((DWORD_PTR)(w) >> 8) & 0xFF))
#define MAKEWORD(a, b)  ((WORD)(((BYTE)(a)) | ((WORD)((BYTE)(b))) << 8))
#define MAKELONG(a, b)  ((LONG)(((WORD)(a)) | ((DWORD)((WORD)(b))) << 16))
#define MAKELPARAM(l, h) ((LPARAM)(DWORD)MAKELONG(l, h))
#define RGB(r, g, b)    ((COLORREF)((BYTE)(r) | ((WORD)(BYTE)(g) << 8) | ((DWORD)(BYTE)(b) << 16)))
#define ZeroMemory(p, n)        memset((p), 0, (n))
#define CopyMemory(d, s, n)     memcpy((d), (s), (n))
#define FillMemory(p, n, v)     memset((p), (v), (n))
#define UNREFERENCED_PARAMETER(p) ((void)(p))
#define FIELD_OFFSET(type, field)  ((LONG)__builtin_offsetof(type, field))
#define _countof(a)     (sizeof(a) / sizeof((a)[0]))
#ifndef NOMINMAX
#ifndef __cplusplus
#define max(a, b)       (((a) > (b)) ? (a) : (b))
#define min(a, b)       (((a) < (b)) ? (a) : (b))
#endif
#endif

typedef union _LARGE_INTEGER
{
    struct { DWORD LowPart; LONG HighPart; };
    struct { DWORD LowPart; LONG HighPart; } u;
    LONGLONG QuadPart;
} LARGE_INTEGER, *PLARGE_INTEGER;
typedef union _ULARGE_INTEGER
{
    struct { DWORD LowPart; DWORD HighPart; };
    struct { DWORD LowPart; DWORD HighPart; } u;
    ULONGLONG QuadPart;
} ULARGE_INTEGER;
typedef struct tagPOINT { LONG x, y; } POINT;
typedef struct tagSIZE { LONG cx, cy; } SIZE;
typedef struct tagRECT { LONG left, top, right, bottom; } RECT, *LPRECT;
typedef struct _GUID { DWORD Data1; WORD Data2, Data3; BYTE Data4[8]; } GUID;
typedef const GUID& REFCLSID;
typedef const GUID& REFIID;
typedef struct tagMSG
{
    HWND hwnd; UINT message; WPARAM wParam; LPARAM lParam; DWORD time; POINT pt;
} MSG;

// ------------------------------------------------------------------ errors
#define ERROR_SUCCESS               0
#define NO_ERROR                    0
#define ERROR_FILE_NOT_FOUND        2
#define ERROR_PATH_NOT_FOUND        3
#define ERROR_ACCESS_DENIED         5
#define ERROR_INVALID_HANDLE        6
#define ERROR_NOT_ENOUGH_MEMORY     8
#define ERROR_NO_MORE_FILES         18
#define ERROR_SHARING_VIOLATION     32
#define ERROR_HANDLE_EOF            38
#define ERROR_FILE_EXISTS           80
#define ERROR_INVALID_PARAMETER     87
#define ERROR_INSUFFICIENT_BUFFER   122
#define ERROR_BUFFER_OVERFLOW       111
#define ERROR_MOD_NOT_FOUND         126
#define ERROR_ALREADY_EXISTS        183
#define ERROR_BAD_EXE_FORMAT        193
#define ERROR_PRIVILEGE_NOT_HELD    1314
#define ERROR_IO_PENDING            997
DWORD GetLastError();
void  SetLastError(DWORD dwError);

// ------------------------------------------------------------------ objects, threads
#define WAIT_OBJECT_0       0
#define WAIT_ABANDONED      0x80
#define WAIT_TIMEOUT        258
#define WAIT_FAILED         0xFFFFFFFFu
#define STILL_ACTIVE        259
#define CREATE_SUSPENDED    4
#define THREAD_PRIORITY_IDLE            -15
#define THREAD_PRIORITY_LOWEST          -2
#define THREAD_PRIORITY_BELOW_NORMAL    -1
#define THREAD_PRIORITY_NORMAL          0
#define THREAD_PRIORITY_ABOVE_NORMAL    1
#define THREAD_PRIORITY_HIGHEST         2
#define THREAD_PRIORITY_TIME_CRITICAL   15
typedef struct _SECURITY_ATTRIBUTES
{
    DWORD nLength; LPVOID lpSecurityDescriptor; BOOL bInheritHandle;
} SECURITY_ATTRIBUTES, *LPSECURITY_ATTRIBUTES;
typedef DWORD (*LPTHREAD_START_ROUTINE)(LPVOID);
BOOL   CloseHandle(HANDLE hObject);
DWORD  WaitForSingleObject(HANDLE hObject, DWORD dwMilliseconds);
DWORD  WaitForMultipleObjects(DWORD nCount, const HANDLE* phObject, BOOL bAll, DWORD dwMilliseconds);  // bAll only
inline BOOL TerminateThread(HANDLE, DWORD)      { return FALSE; }       // not possible: it runs on
HANDLE CreateEventA(LPSECURITY_ATTRIBUTES, BOOL bManualReset, BOOL bInitialState, LPCSTR pszName);
BOOL   SetEvent(HANDLE hEvent);
BOOL   ResetEvent(HANDLE hEvent);
HANDLE CreateSemaphoreA(LPSECURITY_ATTRIBUTES, LONG lInitial, LONG lMaximum, LPCSTR pszName);
BOOL   ReleaseSemaphore(HANDLE hSemaphore, LONG lCount, LPLONG plPrevious);
HANDLE CreateMutexA(LPSECURITY_ATTRIBUTES, BOOL bInitialOwner, LPCSTR pszName);
BOOL   ReleaseMutex(HANDLE hMutex);
HANDLE CreateThread(LPSECURITY_ATTRIBUTES, SIZE_T nStackSize, LPTHREAD_START_ROUTINE pfn,
                    LPVOID pArg, DWORD dwFlags, LPDWORD pdwThreadID);
// Only the start of a thread made with CREATE_SUSPENDED can be held back: a running thread is not
// stopped, SuspendThread fails.
DWORD  ResumeThread(HANDLE hThread);
DWORD  SuspendThread(HANDLE hThread);
BOOL   SetThreadPriority(HANDLE hThread, int nPriority);
BOOL   GetExitCodeThread(HANDLE hThread, LPDWORD pdwCode);
HANDLE GetCurrentThread();
DWORD  GetCurrentThreadId();
HANDLE GetCurrentProcess();
DWORD  GetCurrentProcessId();
void   ExitProcess(UINT nCode) __attribute__((noreturn));
void   Sleep(DWORD dwMilliseconds);
BOOL   SwitchToThread();
void   DebugBreak();
BOOL   IsDebuggerPresent();
#define SEM_FAILCRITICALERRORS  1
#define SEM_NOGPFAULTERRORBOX   2
#define SEM_NOOPENFILEERRORBOX  0x8000
inline UINT SetErrorMode(UINT)  { return 0; }
void   OutputDebugStringA(LPCSTR psz);
#define CreateEvent     CreateEventA
#define CreateSemaphore CreateSemaphoreA
#define CreateMutex     CreateMutexA
#define OutputDebugString OutputDebugStringA

typedef struct _RTL_CRITICAL_SECTION { pthread_mutex_t m; } CRITICAL_SECTION, *LPCRITICAL_SECTION;
void InitializeCriticalSection(CRITICAL_SECTION* pcs);
void DeleteCriticalSection(CRITICAL_SECTION* pcs);
inline void EnterCriticalSection(CRITICAL_SECTION* pcs)     { pthread_mutex_lock(&pcs->m); }
inline BOOL TryEnterCriticalSection(CRITICAL_SECTION* pcs)  { return pthread_mutex_trylock(&pcs->m) == 0; }
inline void LeaveCriticalSection(CRITICAL_SECTION* pcs)     { pthread_mutex_unlock(&pcs->m); }

inline LONG InterlockedIncrement(volatile LONG* p)          { return __sync_add_and_fetch(p, 1); }
inline LONG InterlockedDecrement(volatile LONG* p)          { return __sync_sub_and_fetch(p, 1); }
inline LONG InterlockedExchange(volatile LONG* p, LONG n)   { return __atomic_exchange_n(p, n, __ATOMIC_SEQ_CST); }
inline LONG InterlockedExchangeAdd(volatile LONG* p, LONG n) { return __sync_fetch_and_add(p, n); }
inline LONG InterlockedCompareExchange(volatile LONG* p, LONG n, LONG c) { return __sync_val_compare_and_swap(p, c, n); }
inline PVOID InterlockedExchangePointer(PVOID volatile* p, PVOID v)     { return __atomic_exchange_n(p, v, __ATOMIC_SEQ_CST); }
inline PVOID InterlockedCompareExchangePointer(PVOID volatile* p, PVOID v, PVOID c) { return __sync_val_compare_and_swap(p, c, v); }

// A queue between threads (Win32.cpp); no file or socket can be connected to it.
typedef struct _OVERLAPPED { ULONG_PTR Internal, InternalHigh; DWORD Offset, OffsetHigh; HANDLE hEvent; } OVERLAPPED, *LPOVERLAPPED;
HANDLE CreateIoCompletionPort(HANDLE hFile, HANDLE hPort, ULONG_PTR ulKey, DWORD nThreads);
BOOL   PostQueuedCompletionStatus(HANDLE hPort, DWORD dwBytes, ULONG_PTR ulKey, LPOVERLAPPED p);
BOOL   GetQueuedCompletionStatus(HANDLE hPort, LPDWORD pdwBytes, ULONG_PTR* pulKey, LPOVERLAPPED* pp, DWORD dwMilliseconds);

typedef void (*WAITORTIMERCALLBACK)(PVOID pParam, BOOLEAN bTimer);
BOOL   CreateTimerQueueTimer(HANDLE* phTimer, HANDLE hQueue, WAITORTIMERCALLBACK pfn, PVOID pParam,
                             DWORD dwDue, DWORD dwPeriod, ULONG ulFlags);
BOOL   DeleteTimerQueueTimer(HANDLE hQueue, HANDLE hTimer, HANDLE hEvent);

// ------------------------------------------------------------------ faults (Fault.cpp)
#define EXCEPTION_ACCESS_VIOLATION          0xC0000005u
#define EXCEPTION_IN_PAGE_ERROR             0xC0000006u
#define EXCEPTION_ILLEGAL_INSTRUCTION       0xC000001Du
#define EXCEPTION_INT_DIVIDE_BY_ZERO        0xC0000094u
#define EXCEPTION_BREAKPOINT                0x80000003u
#define EXCEPTION_EXECUTE_HANDLER           1
#define EXCEPTION_CONTINUE_SEARCH           0
#define EXCEPTION_CONTINUE_EXECUTION        -1
typedef struct _EXCEPTION_RECORD
{
    DWORD ExceptionCode; DWORD ExceptionFlags; struct _EXCEPTION_RECORD* ExceptionRecord;
    PVOID ExceptionAddress; DWORD NumberParameters; ULONG_PTR ExceptionInformation[15];
} EXCEPTION_RECORD;
typedef struct _CONTEXT { ULONG_PTR Rip, Rsp, Rbp; } CONTEXT;
typedef struct _EXCEPTION_POINTERS
{
    EXCEPTION_RECORD* ExceptionRecord; CONTEXT* ContextRecord;
} EXCEPTION_POINTERS, *LPEXCEPTION_POINTERS;
// A structured handler is a C++ one here: the fault arrives as a C++ exception.
#define __try           try
#define __except(x)     catch (...)

// ------------------------------------------------------------------ time
typedef struct _FILETIME { DWORD dwLowDateTime, dwHighDateTime; } FILETIME;
typedef struct _SYSTEMTIME
{
    WORD wYear, wMonth, wDayOfWeek, wDay, wHour, wMinute, wSecond, wMilliseconds;
} SYSTEMTIME, *LPSYSTEMTIME;
void  GetLocalTime(SYSTEMTIME* pst);
void  GetSystemTime(SYSTEMTIME* pst);
void  GetSystemTimeAsFileTime(FILETIME* pft);
BOOL  GetProcessTimes(HANDLE hProcess, FILETIME* pCreation, FILETIME* pExit, FILETIME* pKernel, FILETIME* pUser);
BOOL  FileTimeToSystemTime(const FILETIME* pft, SYSTEMTIME* pst);
BOOL  SystemTimeToFileTime(const SYSTEMTIME* pst, FILETIME* pft);
LONG  CompareFileTime(const FILETIME* a, const FILETIME* b);
BOOL  SetLocalTime(const SYSTEMTIME* pst);       // for root (CAP_SYS_TIME)
BOOL  FileTimeToLocalFileTime(const FILETIME* pft, FILETIME* pftLocal);
BOOL  LocalFileTimeToFileTime(const FILETIME* pftLocal, FILETIME* pft);
DWORD GetTickCount();
ULONGLONG GetTickCount64();
BOOL  QueryPerformanceCounter(LARGE_INTEGER* p);
BOOL  QueryPerformanceFrequency(LARGE_INTEGER* p);

// ------------------------------------------------------------------ files
#define GENERIC_READ            0x80000000u
#define GENERIC_WRITE           0x40000000u
#define GENERIC_ALL             0x10000000u
#define FILE_SHARE_READ         1
#define FILE_SHARE_WRITE        2
#define FILE_SHARE_DELETE       4
#define CREATE_NEW              1
#define CREATE_ALWAYS           2
#define OPEN_EXISTING           3
#define OPEN_ALWAYS             4
#define TRUNCATE_EXISTING       5
#define FILE_ATTRIBUTE_READONLY     1
#define FILE_ATTRIBUTE_DIRECTORY    0x10
#define FILE_ATTRIBUTE_ARCHIVE      0x20
#define FILE_ATTRIBUTE_NORMAL       0x80
#define FILE_FLAG_SEQUENTIAL_SCAN   0x08000000
#define FILE_FLAG_RANDOM_ACCESS     0x10000000
#define FILE_FLAG_WRITE_THROUGH     0x80000000u
#define INVALID_FILE_ATTRIBUTES     0xFFFFFFFFu
#define INVALID_FILE_SIZE           0xFFFFFFFFu
#define INVALID_SET_FILE_POINTER    0xFFFFFFFFu
#define FILE_BEGIN              0
#define FILE_CURRENT            1
#define FILE_END                2
#define PAGE_READONLY           2
#define PAGE_READWRITE          4
#define FILE_MAP_WRITE          2
#define FILE_MAP_READ           4
#define FILE_MAP_ALL_ACCESS     0xF001F
typedef struct _WIN32_FILE_ATTRIBUTE_DATA
{
    DWORD dwFileAttributes; FILETIME ftCreationTime, ftLastAccessTime, ftLastWriteTime;
    DWORD nFileSizeHigh, nFileSizeLow;
} WIN32_FILE_ATTRIBUTE_DATA;
typedef struct _WIN32_FIND_DATAA
{
    DWORD dwFileAttributes; FILETIME ftCreationTime, ftLastAccessTime, ftLastWriteTime;
    DWORD nFileSizeHigh, nFileSizeLow, dwReserved0, dwReserved1;
    char cFileName[MAX_PATH]; char cAlternateFileName[14];
} WIN32_FIND_DATAA, WIN32_FIND_DATA;
typedef enum { GetFileExInfoStandard } GET_FILEEX_INFO_LEVELS;
// The paths: "\" separates folders too, and a name is found whatever its case (Win32File.cpp).
HANDLE CreateFileA(LPCSTR pszPath, DWORD dwAccess, DWORD dwShare, LPSECURITY_ATTRIBUTES,
                   DWORD dwCreation, DWORD dwFlags, HANDLE hTemplate);
BOOL   ReadFile(HANDLE hFile, LPVOID p, DWORD nBytes, LPDWORD pnRead, LPOVERLAPPED);
BOOL   WriteFile(HANDLE hFile, LPCVOID p, DWORD nBytes, LPDWORD pnWritten, LPOVERLAPPED);
BOOL   FlushFileBuffers(HANDLE hFile);
BOOL   SetEndOfFile(HANDLE hFile);
DWORD  SetFilePointer(HANDLE hFile, LONG lDistance, LPLONG plHigh, DWORD dwMethod);
BOOL   SetFilePointerEx(HANDLE hFile, LARGE_INTEGER nDistance, LARGE_INTEGER* pNew, DWORD dwMethod);
DWORD  GetFileSize(HANDLE hFile, LPDWORD pdwHigh);
BOOL   GetFileSizeEx(HANDLE hFile, LARGE_INTEGER* pSize);
BOOL   GetFileTime(HANDLE hFile, FILETIME* pCreation, FILETIME* pAccess, FILETIME* pWrite);
BOOL   SetFileTime(HANDLE hFile, const FILETIME* pCreation, const FILETIME* pAccess, const FILETIME* pWrite);
BOOL   SetFileAttributesA(LPCSTR pszPath, DWORD dwAttributes);      // FILE_ATTRIBUTE_READONLY
BOOL   RemoveDirectoryA(LPCSTR pszPath);
inline void* IntToPtr(int n)            { return (void*)(INT_PTR)n; }
inline int   PtrToInt(const void* p)    { return (int)(INT_PTR)p; }
HANDLE CreateFileMappingA(HANDLE hFile, LPSECURITY_ATTRIBUTES, DWORD dwProtect, DWORD dwSizeHigh,
                          DWORD dwSizeLow, LPCSTR pszName);
LPVOID MapViewOfFile(HANDLE hMapping, DWORD dwAccess, DWORD dwOffsetHigh, DWORD dwOffsetLow, SIZE_T nBytes);
BOOL   UnmapViewOfFile(LPCVOID p);
BOOL   FlushViewOfFile(LPCVOID p, SIZE_T nBytes);
DWORD  GetFileAttributesA(LPCSTR pszPath);
BOOL   GetFileAttributesExA(LPCSTR pszPath, GET_FILEEX_INFO_LEVELS, LPVOID pData);
BOOL   DeleteFileA(LPCSTR pszPath);
BOOL   CreateDirectoryA(LPCSTR pszPath, LPSECURITY_ATTRIBUTES);
BOOL   CopyFileA(LPCSTR pszFrom, LPCSTR pszTo, BOOL bFailIfExists);
BOOL   MoveFileA(LPCSTR pszFrom, LPCSTR pszTo);
HANDLE FindFirstFileA(LPCSTR pszPattern, WIN32_FIND_DATAA* pData);
BOOL   FindNextFileA(HANDLE hFind, WIN32_FIND_DATAA* pData);
BOOL   FindClose(HANDLE hFind);
DWORD  GetModuleFileNameA(HMODULE hModule, LPSTR psz, DWORD cch);
DWORD  GetCurrentDirectoryA(DWORD cch, LPSTR psz);
BOOL   SetCurrentDirectoryA(LPCSTR pszPath);
#define CreateFile          CreateFileA
#define CreateFileMapping   CreateFileMappingA
#define GetFileAttributes   GetFileAttributesA
#define DeleteFile          DeleteFileA
#define CreateDirectory     CreateDirectoryA
#define FindFirstFile       FindFirstFileA
#define FindNextFile        FindNextFileA
#define GetModuleFileName   GetModuleFileNameA

// ------------------------------------------------------------------ strings
#define CP_ACP              0
#define CP_UTF8             65001
#define LOCALE_USER_DEFAULT     0x400
#define LOCALE_SYSTEM_DEFAULT   0x800
#define NORM_IGNORECASE     1
#define NORM_IGNOREKANATYPE 0x10000
#define CSTR_LESS_THAN      1
#define CSTR_EQUAL          2
#define CSTR_GREATER_THAN   3
int  lstrlenA(LPCSTR psz);
int  lstrlenW(LPCWSTR psz);
int  lstrcmpA(LPCSTR a, LPCSTR b);
inline LPSTR lstrcpyA(LPSTR a, LPCSTR b)    { return strcpy(a, b); }
LPSTR lstrcpynA(LPSTR pszDst, LPCSTR pszSrc, int cch);
int  lstrcmpiA(LPCSTR a, LPCSTR b);
int  CompareStringA(LCID, DWORD dwFlags, LPCSTR a, int cchA, LPCSTR b, int cchB);
BOOL IsDBCSLeadByte(BYTE by);
// The code page of the server's text: the environment variable OPENVSRO_CODEPAGE (949, 936, 950,
// 932, 874, 1250 ... 1258), 1252 without it. On Windows it is the one of the system.
UINT GetACP();
int  MultiByteToWideChar(UINT nCodePage, DWORD dwFlags, LPCSTR psz, int cb, LPWSTR pwsz, int cwch);
int  WideCharToMultiByte(UINT nCodePage, DWORD dwFlags, LPCWSTR pwsz, int cwch, LPSTR psz, int cb,
                         LPCSTR pszDefault, LPBOOL pbUsedDefault);
#define lstrlen     lstrlenA
#define lstrcmp     lstrcmpA
#define lstrcmpi    lstrcmpiA

// Dates and times as on an English Windows.
#define LOCALE_USE_CP_ACP   0x40000000
#define LOCALE_SSHORTDATE   0x1F
#define LOCALE_SLONGDATE    0x20
#define LOCALE_STIMEFORMAT  0x1003
int  GetLocaleInfoA(LCID, DWORD dwType, LPSTR psz, int cch);
int  GetDateFormatA(LCID, DWORD dwFlags, const SYSTEMTIME* pst, LPCSTR pszFormat, LPSTR psz, int cch);
int  GetTimeFormatA(LCID, DWORD dwFlags, const SYSTEMTIME* pst, LPCSTR pszFormat, LPSTR psz, int cch);

// ------------------------------------------------------------------ the system
typedef struct _SYSTEM_INFO { DWORD dwPageSize; DWORD dwNumberOfProcessors; } SYSTEM_INFO;
typedef struct _MEMORYSTATUS
{
    DWORD dwLength, dwMemoryLoad;
    SIZE_T dwTotalPhys, dwAvailPhys, dwTotalPageFile, dwAvailPageFile, dwTotalVirtual, dwAvailVirtual;
} MEMORYSTATUS;
void GetSystemInfo(SYSTEM_INFO* pInfo);
HRESULT CoCreateGuid(GUID* pGuid);      // random bytes of the kernel

// There is no registry: nothing is found and nothing is kept.
#define HKEY_CURRENT_USER   ((HKEY)(ULONG_PTR)0x80000001)
#define REG_SZ              1
#define REG_BINARY          3
#define REG_DWORD           4
inline LONG RegOpenKeyA(HKEY, LPCSTR, HKEY*)                                    { return ERROR_FILE_NOT_FOUND; }
inline LONG RegCloseKey(HKEY)                                                   { return ERROR_SUCCESS; }
inline LONG RegSetValueExA(HKEY, LPCSTR, DWORD, DWORD, const BYTE*, DWORD)      { return ERROR_INVALID_HANDLE; }
inline LONG RegQueryValueExA(HKEY, LPCSTR, LPDWORD, LPDWORD, BYTE*, LPDWORD)    { return ERROR_INVALID_HANDLE; }
void GlobalMemoryStatus(MEMORYSTATUS* pStatus);

// Processes (Win32Process.cpp).
#define SYNCHRONIZE             0x00100000
#define PROCESS_TERMINATE       1
#define CREATE_NEW_CONSOLE      0x10
typedef struct { DWORD cb; DWORD dwFlags; WORD wShowWindow; } STARTUPINFOA;
typedef struct { HANDLE hProcess, hThread; DWORD dwProcessId, dwThreadId; } PROCESS_INFORMATION;
HANDLE OpenProcess(DWORD dwAccess, BOOL bInherit, DWORD dwProcessID);
BOOL   TerminateProcess(HANDLE hProcess, UINT nCode);
BOOL   CreateProcessA(LPCSTR pszProgram, LPSTR pszCmdLine, LPSECURITY_ATTRIBUTES pProcess, LPSECURITY_ATTRIBUTES pThread,
                      BOOL bInherit, DWORD dwFlags, LPVOID pEnvironment, LPCSTR pszDir, STARTUPINFOA* pStart,
                      PROCESS_INFORMATION* pInfo);

// .ini files (Win32File.cpp).
DWORD GetPrivateProfileStringA(LPCSTR pszSection, LPCSTR pszKey, LPCSTR pszDefault, LPSTR psz, DWORD cch, LPCSTR pszFile);
UINT  GetPrivateProfileIntA(LPCSTR pszSection, LPCSTR pszKey, INT nDefault, LPCSTR pszFile);

// <name>.dll is lib<name>.so next to the program.
HMODULE LoadLibraryA(LPCSTR pszFile);
inline HMODULE GetModuleHandleA(LPCSTR)      { return NULL; }     // no library of Windows is loaded
FARPROC GetProcAddress(HMODULE hModule, LPCSTR pszName);
BOOL    FreeLibrary(HMODULE hModule);
int     WinMain(HINSTANCE hInstance, HINSTANCE hPrevious, LPSTR pszCmdLine, int nShow);     // Main.cpp

// The console: the terminal, or what the standard input and output are. SIGINT and SIGTERM are
// Ctrl+C.
#define STD_INPUT_HANDLE        ((DWORD)-10)
#define STD_OUTPUT_HANDLE       ((DWORD)-11)
#define FILE_TYPE_UNKNOWN       0
#define FILE_TYPE_DISK          1
#define FILE_TYPE_CHAR          2
#define FILE_TYPE_PIPE          3
#define CTRL_C_EVENT            0
#define CTRL_BREAK_EVENT        1
#define ENABLE_PROCESSED_INPUT  1
#define ENABLE_LINE_INPUT       2
#define ENABLE_ECHO_INPUT       4
typedef BOOL (*PHANDLER_ROUTINE)(DWORD dwCtrlType);
HANDLE GetStdHandle(DWORD nWhich);
DWORD  GetFileType(HANDLE hFile);
BOOL   SetConsoleTextAttribute(HANDLE hFile, WORD wColor);
BOOL   SetConsoleTitleA(LPCSTR pszTitle);
BOOL   SetConsoleCtrlHandler(PHANDLER_ROUTINE pfn, BOOL bAdd);
inline BOOL AllocConsole()                                      { return FALSE; }
inline BOOL SetConsoleOutputCP(UINT)                            { return TRUE; }
inline BOOL SetConsoleMode(HANDLE, DWORD)                       { return TRUE; }
inline BOOL SetEnvironmentVariableA(LPCSTR pszName, LPCSTR psz) { return (psz ? setenv(pszName, psz, 1) : unsetenv(pszName)) == 0; }

#define MB_OK                   0
#define MB_OKCANCEL             1
#define MB_YESNOCANCEL          3
#define MB_YESNO                4
#define MB_TYPEMASK             0xF
#define MB_ICONHAND             0x10
#define MB_ICONERROR            0x10
#define MB_ICONSTOP             0x10
#define MB_ICONEXCLAMATION      0x30
#define MB_ICONWARNING          0x30
#define MB_ICONINFORMATION      0x40
#define MB_TASKMODAL            0x2000
#define MB_TOPMOST              0x40000
#define IDOK                    1
#define IDCANCEL                2
#define IDYES                   6
#define IDNO                    7

#include "crt_win.h"

#pragma once

#include <windows.h>

#include <chrono>
#include <condition_variable>
#include <memory>
#include <mutex>

// The object behind a HANDLE.
struct CHandleObject
{
    virtual ~CHandleObject() {}
    // WaitForSingleObject. The objects without a signal state fail.
    virtual DWORD Wait(DWORD dwMilliseconds) { (void)dwMilliseconds; SetLastError(ERROR_INVALID_HANDLE); return WAIT_FAILED; }
};

// A HANDLE is an index and a count, not a pointer: a closed handle fails, as on Windows, and does
// not reach the object that has its place now.
HANDLE NewHandle(std::shared_ptr<CHandleObject> pObject);
std::shared_ptr<CHandleObject> FindHandle(HANDLE hObject);

template <class T> std::shared_ptr<T> GetHandleObject(HANDLE hObject)
{
    std::shared_ptr<T> p = std::dynamic_pointer_cast<T>(FindHandle(hObject));
    if (!p)
        SetLastError(ERROR_INVALID_HANDLE);
    return p;
}

// Sets the last error from errno.
BOOL FailErrno();

// Files (Win32File.cpp), names (Win32Process.cpp).
HANDLE BSFileHandle(int fd);
int    BSFileOf(HANDLE hFile);
int    BSTakeName(const char* pszName);

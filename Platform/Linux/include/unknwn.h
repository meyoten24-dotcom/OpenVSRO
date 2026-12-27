#pragma once

// The base interfaces of COM objects, for the billing libraries GlobalManager loads by name.
#include <windows.h>
struct IUnknown
{
    virtual HRESULT QueryInterface(REFIID riid, void** ppv) = 0;
    virtual ULONG   AddRef() = 0;
    virtual ULONG   Release() = 0;
};
struct IClassFactory : public IUnknown
{
    virtual HRESULT CreateInstance(IUnknown* pOuter, REFIID riid, void** ppv) = 0;
    virtual HRESULT LockServer(BOOL bLock) = 0;
};

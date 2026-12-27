// Faults as C++ exceptions, what /EHa and _set_se_translator are on Windows: a bad pointer or a
// division by zero in a message handler ends in the handler's catch (...).
//
// Needs GCC with -fnon-call-exceptions -fasynchronous-unwind-tables (clang removes the landing
// pads of functions that call nothing) and the linker's --wrap=__gxx_personality_v0.

#include <eh.h>
#include <signal.h>
#include <sys/mman.h>
#include <ucontext.h>
#include <unwind.h>

#include <stdexcept>

#include "Fault.h"

static thread_local _se_translator_function t_pfnTranslator;
static thread_local bool  t_bThrowing;      // the next exception the personality sees is a fault
static thread_local void* t_pFault;         // the exception object of the last fault

// The stack the signal handler runs on: a stack overflow leaves no room on the thread's own.
struct FaultStack
{
    static const size_t SIZE = 256 * 1024;
    void* p;
    FaultStack()
    {
        p = mmap(NULL, SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (p == MAP_FAILED)
        {
            p = NULL;
            return;
        }
        stack_t st = {};
        st.ss_sp = p;
        st.ss_size = SIZE;
        sigaltstack(&st, NULL);
    }
    ~FaultStack()
    {
        if (!p)
            return;
        stack_t st = {};
        st.ss_flags = SS_DISABLE;
        sigaltstack(&st, NULL);
        munmap(p, SIZE);
    }
};

void BSFaultInitThread()
{
    static thread_local FaultStack t_stack;
    (void)&t_stack;
}

_se_translator_function _set_se_translator(_se_translator_function pfn)
{
    BSFaultInitThread();
    _se_translator_function pfnOld = t_pfnTranslator;
    t_pfnTranslator = pfn;
    return pfnOld;
}

static void OnFault(int nSignal, siginfo_t* pInfo, void* pContext)
{
    greg_t* regs = ((ucontext_t*)pContext)->uc_mcontext.gregs;

    EXCEPTION_RECORD record = {};
    CONTEXT context = { (ULONG_PTR)regs[REG_RIP], (ULONG_PTR)regs[REG_RSP], (ULONG_PTR)regs[REG_RBP] };
    EXCEPTION_POINTERS pointers = { &record, &context };
    record.ExceptionCode = nSignal == SIGFPE ? EXCEPTION_INT_DIVIDE_BY_ZERO
                         : nSignal == SIGILL ? EXCEPTION_ILLEGAL_INSTRUCTION
                         : nSignal == SIGBUS ? EXCEPTION_IN_PAGE_ERROR
                                             : EXCEPTION_ACCESS_VIOLATION;
    record.ExceptionAddress = (PVOID)regs[REG_RIP];
    if (nSignal == SIGSEGV)
    {
        record.NumberParameters = 2;
        record.ExceptionInformation[0] = (regs[REG_ERR] & 2) ? 1 : 0;
        record.ExceptionInformation[1] = (ULONG_PTR)pInfo->si_addr;
        // A call through a bad pointer: there is no function to unwind from at that address, so
        // the exception starts at the call.
        if (pInfo->si_addr == (void*)regs[REG_RIP])
        {
            record.ExceptionInformation[0] = 8;
            regs[REG_RIP] = *(greg_t*)regs[REG_RSP] - 1;
            regs[REG_RSP] += 8;
        }
    }

    t_bThrowing = true;
    if (t_pfnTranslator)
        t_pfnTranslator(record.ExceptionCode, &pointers);
    throw BSFault{ record.ExceptionCode, record.ExceptionAddress,
                   (void*)record.ExceptionInformation[1] };
}

__attribute__((constructor(101))) static void InstallFaultHandlers()
{
    struct sigaction action = {};
    action.sa_sigaction = OnFault;
    // SA_NODEFER: the handler is left by the exception, never by a return, so the signal must not
    // stay blocked.
    action.sa_flags = SA_SIGINFO | SA_NODEFER | SA_ONSTACK;
    const int signals[] = { SIGSEGV, SIGBUS, SIGFPE, SIGILL };
    for (int nSignal : signals)
        sigaction(nSignal, &action, NULL);
    signal(SIGPIPE, SIG_IGN);
    BSFaultInitThread();
}

// ---------------------------------------------------------------------------------- unwinding
// The C++ personality ends the process when the exception comes from an instruction no entry of
// the function's call-site table covers: the compiler took it for one that cannot throw (code of
// the C++ library compiled without -fnon-call-exceptions, a call of a C library function). A fault
// goes on to the caller there; the objects of that one function are not destroyed.
// A noexcept function still ends the process.

static ULONGLONG ReadUleb(const BYTE*& p)
{
    ULONGLONG n = 0;
    int nShift = 0;
    BYTE by;
    do
    {
        by = *p++;
        n |= (ULONGLONG)(by & 0x7F) << nShift;
        nShift += 7;
    } while (by & 0x80);
    return n;
}

template <class T> static ULONGLONG ReadFixed(const BYTE*& p)
{
    T n;
    __builtin_memcpy(&n, p, sizeof(n));
    p += sizeof(n);
    return (ULONGLONG)n;
}

static ULONGLONG ReadEncoded(const BYTE*& p, int nEncoding)
{
    switch (nEncoding & 0x0F)
    {
    case 0x01:  return ReadUleb(p);
    case 0x02:  return ReadFixed<WORD>(p);
    case 0x03:  return ReadFixed<DWORD>(p);
    case 0x0B:  return ReadFixed<INT>(p);
    default:    return ReadFixed<ULONGLONG>(p);
    }
}

static bool HasCallSite(_Unwind_Context* pContext)
{
    const BYTE* p = (const BYTE*)_Unwind_GetLanguageSpecificData(pContext);
    if (!p)
        return true;
    int bBefore = 0;
    ULONG_PTR nIP = _Unwind_GetIPInfo(pContext, &bBefore);
    if (!bBefore)
        --nIP;
    nIP -= _Unwind_GetRegionStart(pContext);

    if (*p++ != 0xFF)       // a landing pad base of its own: GCC writes none
        return true;
    if (*p++ != 0xFF)
        ReadUleb(p);        // the offset of the type table
    int nEncoding = *p++;
    ULONGLONG cbTable = ReadUleb(p);
    const BYTE* pEnd = p + cbTable;
    while (p < pEnd)
    {
        ULONGLONG nStart = ReadEncoded(p, nEncoding);
        ULONGLONG nLength = ReadEncoded(p, nEncoding);
        ReadEncoded(p, nEncoding);      // landing pad
        ReadUleb(p);                    // action
        if (nIP < nStart)
            return false;
        if (nIP < nStart + nLength)
            return true;
    }
    return false;
}

extern "C" _Unwind_Reason_Code __real___gxx_personality_v0(int, _Unwind_Action, _Unwind_Exception_Class,
                                                           _Unwind_Exception*, _Unwind_Context*);

extern "C" _Unwind_Reason_Code __wrap___gxx_personality_v0(int nVersion, _Unwind_Action nActions,
    _Unwind_Exception_Class nClass, _Unwind_Exception* pException, _Unwind_Context* pContext)
{
    if (t_bThrowing)
    {
        t_bThrowing = false;
        t_pFault = pException;
    }
    if (pException == t_pFault && !HasCallSite(pContext))
        return _URC_CONTINUE_UNWIND;
    return __real___gxx_personality_v0(nVersion, nActions, nClass, pException, pContext);
}

// A failed check of the C++ library (gen_stl.py).
namespace std
{
void __bs_check_failed(const char* pszCondition)
{
    throw std::out_of_range(pszCondition);
}
}

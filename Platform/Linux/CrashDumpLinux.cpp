// ServerFramework\CrashDump.h on Linux: what ends the process is an exception nobody catches, a
// fault included. Its call stack goes to <module dir>\<service>_[YYYY-MM-DD hh-mm-ss].txt and to
// the fatal log; abort() then leaves a core file when the system is set to (ulimit -c).

#include "ServerFramework/CrashDump.h"

#include <cxxabi.h>
#include <execinfo.h>
#include <strsafe.h>
#include <unistd.h>

#include <exception>
#include <stdexcept>
#include <string>
#include <typeinfo>

#include "Fault.h"
#include "ServerFramework/ServerConfig.h"
#include "ServerFramework/LogQueue.h"
#include "ServerFramework/ServerDataExtern.h"

BYTE g_bCrashDumpWritten;

static std::string DescribeException()
{
    char szText[512];
    try
    {
        std::exception_ptr p = std::current_exception();
        if (!p)
            return "terminated without an exception";
        std::rethrow_exception(p);
    }
    catch (BSFault& fault)
    {
        StringCchPrintfA(szText, sizeof(szText), "fault 0x%08X at %p, address %p", fault.dwCode, fault.pCode, fault.pData);
    }
    catch (unsigned int nCode)      // BSInstallSETranslator
    {
        StringCchPrintfA(szText, sizeof(szText), "fault 0x%08X", nCode);
    }
    catch (std::exception& e)
    {
        StringCchPrintfA(szText, sizeof(szText), "%s: %s", typeid(e).name(), e.what());
    }
    catch (...)
    {
        const std::type_info* pType = abi::__cxa_current_exception_type();
        StringCchPrintfA(szText, sizeof(szText), "exception of type %s", pType ? pType->name() : "?");
    }
    return szText;
}

static void OnTerminate()
{
    static volatile LONG s_bRunning;
    if (InterlockedExchange(&s_bRunning, 1))
        for (;;)
            pause();        // another thread is at it and ends the process

    std::string strText = "crash: " + DescribeException();
    void* apFrames[64];
    int nFrames = backtrace(apFrames, 64);
    char** ppszNames = backtrace_symbols(apFrames, nFrames);
    for (int i = 0; ppszNames && i < nFrames; ++i)
        strText.append("\n  ").append(ppszNames[i]);
    fprintf(stderr, "%s\n", strText.c_str());

    SYSTEMTIME st;
    GetLocalTime(&st);
    char szFile[MAX_PATH];
    StringCchPrintfA(szFile, MAX_PATH, "%s\\%s_[%04d-%02d-%02d %02d-%02d-%02d].txt", g_ServerGlobals.szModuleDir,
                     g_ServerGlobals.szServiceName, st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
    FILE* pFile;
    if (fopen_s(&pFile, szFile, "w") == 0)
    {
        fprintf(pFile, "%s\n", strText.c_str());
        fclose(pFile);
    }
    FatalLog_AppendLine(strText.c_str());
    g_bCrashDumpWritten = 1;
    abort();
}

DWORD WINAPI CrashDump_WriteDump(LPVOID)                            { return 1; }
LONG WINAPI CrashDump_TopLevelExceptionFilter(EXCEPTION_POINTERS*)  { return EXCEPTION_EXECUTE_HANDLER; }
void CrashDump_InstallFilter()                                      { std::set_terminate(OnTerminate); }

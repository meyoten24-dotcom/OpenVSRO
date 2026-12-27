// BSLib\BSDebug.h and CrashReport.h on Linux. There is no window and no minidump: a failed
// assertion goes to the log with its call stack, and the reports to a crash intake are not sent.

#include "BSLib/BSDebug.h"
#include "BSLib/CrashReport.h"

#include <strsafe.h>
#include <eh.h>
#include <execinfo.h>

#include <string>

DWORD g_dwBSDebugFlags[2] = { BSDBG_BREAK, 0 };
BOOL  g_bBSDebugAsserted = FALSE;
char  g_szBSDebugError[4096];

static PFN_BSASSERT_CALLBACK s_pfnAssertCallback;
static PFN_BSDEBUG_OUTPUT    s_pfnDebugOutput;
static PFN_BSHEADLESS_OUTPUT s_pfnHeadlessOutput;

void BSDebugSetFlags(DWORD dwWithDebugger, DWORD dwWithoutDebugger)
{
    g_dwBSDebugFlags[0] = dwWithDebugger;
    g_dwBSDebugFlags[1] = dwWithoutDebugger;
}

void BSDebugSetAssertCallback(PFN_BSASSERT_CALLBACK pfn)    { s_pfnAssertCallback = pfn; }
void BSDebugSetOutputCallback(PFN_BSDEBUG_OUTPUT pfn)       { s_pfnDebugOutput = pfn; }
void BSDebugSetHeadless(PFN_BSHEADLESS_OUTPUT pfnOutput)    { s_pfnHeadlessOutput = pfnOutput; }
bool BSDebugIsHeadless()                                    { return true; }

int BSMessageBox(HWND, const char* pszText, const char* pszCaption, UINT uType)
{
    if (!pszText)
        pszText = "";
    if (!pszCaption)
        pszCaption = "Error";
    if (s_pfnHeadlessOutput)
        s_pfnHeadlessOutput(pszCaption, pszText);
    else
        fprintf(stderr, "[%s] %s\n", pszCaption, pszText);
    UINT uButtons = uType & MB_TYPEMASK;
    return uButtons == MB_YESNO || uButtons == MB_YESNOCANCEL ? IDYES : IDOK;
}

int BSMessageBoxPrintf(const char* pszFormat, ...)
{
    char szText[1024];
    va_list args;
    va_start(args, pszFormat);
    StringCchVPrintfA(szText, 1024, pszFormat, args);
    va_end(args);
    return BSMessageBox(NULL, szText, "BSObj Plugin", 0);
}

void BSDebugOutput(const char* pszFormat, ...)
{
    if (!s_pfnDebugOutput)
        return;
    char szText[1024];
    va_list args;
    va_start(args, pszFormat);
    StringCchVPrintfA(szText, 1024, pszFormat, args);
    va_end(args);
    StringCchCatA(szText, 1024, "\n");
    s_pfnDebugOutput(szText);
}

void File_AppendString(const char* pszPath, const char* pszText)
{
    FILE* pFile = NULL;
    if (fopen_s(&pFile, pszPath, "a") == 0 && pFile)
    {
        fprintf_s(pFile, "%s", pszText);
        fclose(pFile);
    }
}

// The calling functions, one per line, without this module's own.
static std::string CallStack(int nSkip)
{
    void* apFrames[32];
    int n = backtrace(apFrames, 32);
    char** ppszNames = backtrace_symbols(apFrames, n);
    std::string str;
    for (int i = nSkip + 1; ppszNames && i < n; ++i)
        str.append("\n  ").append(ppszNames[i]);
    free(ppszNames);
    return str;
}

BOOL BSAssertFail()
{
    // Every place once only, some are hit for every object at a shutdown.
    static PVOID volatile s_apKnown[256];
    void* pAddress = __builtin_return_address(0);
    for (int i = 0; i < 256; ++i)
    {
        PVOID pOld = InterlockedCompareExchangePointer(&s_apKnown[i], pAddress, NULL);
        if (pOld == pAddress)
            return !IsDebuggerPresent();
        if (!pOld)
            break;
    }
    BSMessageBox(NULL, ("assertion failed (reported once)" + CallStack(1)).c_str(), "BSLib Debug Module", 0);
    return !IsDebuggerPresent();
}

void BSAssertFailAndThrow()
{
    BSAssertFail();
    throw 0;
}

static void SETranslator(unsigned int uCode, EXCEPTION_POINTERS*)
{
    throw uCode;
}

void BSInstallSETranslator()
{
    _set_se_translator(SETranslator);
}

bool BSAssertDialog(int nLine, const char* pszFile, const char* pszFormat, ...)
{
    char szExpr[1024];
    va_list args;
    va_start(args, pszFormat);
    _vsnprintf_s(szExpr, sizeof(szExpr), _TRUNCATE, pszFormat, args);
    va_end(args);

    g_bBSDebugAsserted = TRUE;
    DWORD dwFlags = g_dwBSDebugFlags[!IsDebuggerPresent()];
    if ((dwFlags & BSDBG_CALLBACK) && s_pfnAssertCallback)
        s_pfnAssertCallback(nLine, pszFile, szExpr);
    char szText[0x600];
    StringCchPrintfA(szText, sizeof(szText), "Debug Assertion Failed: %s, line %d of %s", szExpr, nLine, pszFile);
    BSMessageBox(NULL, (szText + CallStack(1)).c_str(), "BSLib Debug Module", 0);
    if (dwFlags & (BSDBG_DIALOG_CONTINUE | BSDBG_DIALOG_EXIT))
        ExitProcess(3);
    return !(dwFlags & BSDBG_BREAK);
}

HMODULE BSLoadDbgHelp()                             { return NULL; }
bool BSDebugLoadDbgHelp()                           { return false; }
LONG BSDebugWriteMiniDump(EXCEPTION_POINTERS*)      { return EXCEPTION_EXECUTE_HANDLER; }

void CrashReport_Configure(const char*, const char*, const char*, const char*)      {}
bool CrashReport_IsEnabled()                                                        { return false; }
void CrashReport_SubmitCrashDump(const char*)                                       {}
void CrashReport_SubmitException(EXCEPTION_POINTERS*)                               {}
void CrashReport_ReportAssert(const char*, int, const char*, void*, bool)           {}

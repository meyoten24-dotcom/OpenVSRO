#include "SMAuditLog.h"

#include <stdio.h>
#include <strsafe.h>

#include "Tools/ServiceManager/Framework/SMCSetting.h"
#include "Tools/ServiceManager/Framework/SMLog.h"

extern sSMCSetting g_SMCSetting;

CSMAuditLog g_SMAuditLog;

CSMAuditLog::CSMAuditLog()
{
    InitializeCriticalSection(&m_cs);
}

CSMAuditLog::~CSMAuditLog()
{
    DeleteCriticalSection(&m_cs);
}

void CSMAuditLog::Record(const char* pszModule, const char* pszAction, const char* pszTarget,
                         WORD wOpcode, const char* pszResult, const char* pszDetails)
{
    SYSTEMTIME st;
    GetLocalTime(&st);
    char szTime[64];
    sprintf_s(szTime, sizeof(szTime), "%04d-%02d-%02d %02d:%02d:%02d",
              st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);

    SM_AUDIT_ENTRY entry;
    entry.strTimestamp = szTime;
    entry.strOperator  = g_SMCSetting.szUserID[0] ? g_SMCSetting.szUserID : "(unauthenticated)";
    entry.strModule    = pszModule  ? pszModule  : "";
    entry.strAction    = pszAction  ? pszAction  : "";
    entry.strTarget    = pszTarget  ? pszTarget  : "";
    entry.wOpcode      = wOpcode;
    entry.strResult    = pszResult  ? pszResult  : "";
    entry.strDetails   = pszDetails ? pszDetails : "";

    EnterCriticalSection(&m_cs);
    if (m_vecEntries.size() >= 5000)
        m_vecEntries.erase(m_vecEntries.begin());
    m_vecEntries.push_back(entry);
    LeaveCriticalSection(&m_cs);
}

void CSMAuditLog::GetSnapshot(std::vector<SM_AUDIT_ENTRY>* pOut)
{
    if (!pOut)
        return;
    EnterCriticalSection(&m_cs);
    *pOut = m_vecEntries;
    LeaveCriticalSection(&m_cs);
}

size_t CSMAuditLog::GetCount()
{
    EnterCriticalSection(&m_cs);
    size_t n = m_vecEntries.size();
    LeaveCriticalSection(&m_cs);
    return n;
}

bool CSMAuditLog::ExportToFile(char* pszOutPath, size_t cbOutPath)
{
    SYSTEMTIME st;
    GetLocalTime(&st);
    char szPath[MAX_PATH];
    if (StringCchPrintfA(szPath, MAX_PATH,
                         "%s\\SMCAuditHistory_[%04d-%02d-%02d %02d-%02d-%02d].tsv",
                         g_SMCSetting.szCurrentDir[0] ? g_SMCSetting.szCurrentDir : ".",
                         st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond) != S_OK)
        return false;

    FILE* pFile = NULL;
    if (fopen_s(&pFile, szPath, "w") != 0 || !pFile)
        return false;

    fprintf(pFile, "Timestamp\tOperator\tModule\tAction\tTarget\tOpcode\tResult\tDetails\n");

    std::vector<SM_AUDIT_ENTRY> vecSnap;
    GetSnapshot(&vecSnap);
    for (size_t i = 0; i < vecSnap.size(); ++i)
    {
        const SM_AUDIT_ENTRY& e = vecSnap[i];
        fprintf(pFile, "%s\t%s\t%s\t%s\t%s\t0x%04X\t%s\t%s\n",
                e.strTimestamp.c_str(), e.strOperator.c_str(), e.strModule.c_str(),
                e.strAction.c_str(), e.strTarget.c_str(), (unsigned int)e.wOpcode,
                e.strResult.c_str(), e.strDetails.c_str());
    }
    fclose(pFile);

    if (pszOutPath && cbOutPath > 0)
        strcpy_s(pszOutPath, cbOutPath, szPath);

    SMLog(SM_LOG_NOTIFY, "audit history exported : %s", szPath);
    return true;
}

void CSMAuditLog::Clear()
{
    EnterCriticalSection(&m_cs);
    m_vecEntries.clear();
    LeaveCriticalSection(&m_cs);
}

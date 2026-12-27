#pragma once

#include <windows.h>
#include <string>
#include <vector>

// Real operator management audit history for the native OpenVSRO SMC.
// Records every administrative request dispatched through SMC (operator, timestamp,
// module, action, target, protocol opcode, outcome) and supports TSV export.
struct SM_AUDIT_ENTRY
{
    std::string strTimestamp;
    std::string strOperator;
    std::string strModule;
    std::string strAction;
    std::string strTarget;
    WORD        wOpcode;
    std::string strResult;
    std::string strDetails;
};

class CSMAuditLog
{
public:
    CSMAuditLog();
    ~CSMAuditLog();

    void Record(const char* pszModule, const char* pszAction, const char* pszTarget,
                WORD wOpcode, const char* pszResult, const char* pszDetails);

    void GetSnapshot(std::vector<SM_AUDIT_ENTRY>* pOut);
    size_t GetCount();
    bool ExportToFile(char* pszOutPath, size_t cbOutPath);
    void Clear();

private:
    CRITICAL_SECTION            m_cs;
    std::vector<SM_AUDIT_ENTRY> m_vecEntries;
};

extern CSMAuditLog g_SMAuditLog;

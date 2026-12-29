#pragma once

#include <windows.h>
#include <string>
#include <vector>

#include "ServerFramework/WindowBase.h"

enum
{
    // Control ID of the log list (the frame window's WM_NOTIFY checks it).
    SMC_LOG_LIST_ID     = 0x100,
};

struct SM_LOG_ENTRY
{
    DWORD       dwFlags;
    std::string strText;
    std::string strTime;
};

// The console's log list: a dark-themed report ListView with severity filtering,
// live search, warning/fatal counters, and full-history export.
class CLogWindow : public ServerFramework::CWindowBase
{
public:
    CLogWindow();
    virtual ~CLogWindow();

    bool Create(HWND hParent, HINSTANCE hInstance);
    void AddLog(DWORD dwFlags, const char* pszText);
    void Save();
    void Clear();

    // Severity filter: -1 = All, 0 = Notify, 1 = Warning, 2 = Fatal.
    void SetFilter(int nSeverityFilter, const char* pszSearch);
    int  GetWarningCount() const { return m_nWarnCount; }
    int  GetFatalCount() const   { return m_nFatalCount; }
    int  GetTotalCount() const   { return (int)m_vecEntries.size(); }

    static const char* GetSeverityName(DWORD dwFlags);

private:
    bool MatchesFilter(const SM_LOG_ENTRY& entry) const;
    void AppendEntryToList(const SM_LOG_ENTRY& entry);
    void RebuildFilteredView();

private:
    std::vector<SM_LOG_ENTRY>   m_vecEntries;
    int                         m_nSeverityFilter;
    std::string                 m_strSearchFilter;
    int                         m_nWarnCount;
    int                         m_nFatalCount;
};

#include "LogWindow.h"

#include <commctrl.h>
#include <cctype>
#include <stdio.h>
#include <string.h>
#include <strsafe.h>

#include "ServerFramework/GdiUtil.h"
#include "ServerFramework/Win32Dialog.h"
#include "Tools/ServiceManager/Framework/SMCSetting.h"
#include "Tools/ServiceManager/Framework/SMLog.h"
#include "SMTheme.h"

using namespace ServerFramework;

extern sSMCSetting g_SMCSetting;

static const char* const s_apszSeverityName[] = { "notify", "warning", "fatal", "unknown" };

static bool LogContainsNoCase(const std::string& strText, const std::string& strNeedle)
{
    if (strNeedle.empty())
        return true;
    std::string a = strText;
    std::string b = strNeedle;
    for (size_t i = 0; i < a.size(); ++i) a[i] = (char)tolower((unsigned char)a[i]);
    for (size_t i = 0; i < b.size(); ++i) b[i] = (char)tolower((unsigned char)b[i]);
    return a.find(b) != std::string::npos;
}

CLogWindow::CLogWindow()
    : m_nSeverityFilter(-1),
      m_nWarnCount(0),
      m_nFatalCount(0)
{
}

CLogWindow::~CLogWindow()
{
}

const char* CLogWindow::GetSeverityName(DWORD dwFlags)
{
    BYTE bySeverity = (BYTE)(dwFlags >> 24);
    if (bySeverity <= 3)
        return s_apszSeverityName[bySeverity];
    return "unknown";
}

bool CLogWindow::Create(HWND hParent, HINSTANCE hInstance)
{
    m_hWnd = CreateWindowExA(WS_EX_CLIENTEDGE, WC_LISTVIEWA, NULL,
                             WS_CHILD | WS_VISIBLE | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
                             0, 0, 100, 100,
                             hParent, (HMENU)SMC_LOG_LIST_ID, hInstance, NULL);
    if (!m_hWnd)
        return false;

    SMCTheme::StyleDarkListView(m_hWnd);
    SendMessageA(m_hWnd, WM_SETFONT, (WPARAM)SMCTheme::g_SMTheme.m_hFontMono, TRUE);

    ListView_InsertColumnA_2(m_hWnd, 0, "Severity", 76, LVCFMT_LEFT);
    ListView_InsertColumnA_2(m_hWnd, 1, "Console Log", 760, LVCFMT_LEFT);
    ListView_InsertColumnA_2(m_hWnd, 2, "Timestamp", 170, LVCFMT_LEFT);
    return true;
}

bool CLogWindow::MatchesFilter(const SM_LOG_ENTRY& entry) const
{
    BYTE bySev = (BYTE)(entry.dwFlags >> 24);
    if (m_nSeverityFilter >= 0 && (int)bySev != m_nSeverityFilter)
        return false;
    if (!m_strSearchFilter.empty())
    {
        if (!LogContainsNoCase(entry.strText, m_strSearchFilter) &&
            !LogContainsNoCase(GetSeverityName(entry.dwFlags), m_strSearchFilter) &&
            !LogContainsNoCase(entry.strTime, m_strSearchFilter))
            return false;
    }
    return true;
}

void CLogWindow::AppendEntryToList(const SM_LOG_ENTRY& entry)
{
    if (!IsWindow(m_hWnd))
        return;

    int nCount = (int)SendMessageA(m_hWnd, LVM_GETITEMCOUNT, 0, 0);
    if (nCount >= 4000)
        SendMessageA(m_hWnd, LVM_DELETEITEM, 0, 0);

    LVITEMA item;
    memset(&item, 0, sizeof(item));
    item.mask = LVIF_TEXT | LVIF_PARAM;
    item.iSubItem = 0;
    item.pszText = (LPSTR)GetSeverityName(entry.dwFlags);
    item.lParam = entry.dwFlags;
    item.iItem = (int)SendMessageA(m_hWnd, LVM_GETITEMCOUNT, 0, 0);
    int nItem = (int)SendMessageA(m_hWnd, LVM_INSERTITEMA, 0, (LPARAM)&item);

    item.mask = LVIF_TEXT;
    item.iItem = nItem;
    item.iSubItem = 1;
    item.pszText = (LPSTR)entry.strText.c_str();
    SendMessageA(m_hWnd, LVM_SETITEMA, 0, (LPARAM)&item);

    item.mask = LVIF_TEXT;
    item.iItem = nItem;
    item.iSubItem = 2;
    item.pszText = (LPSTR)entry.strTime.c_str();
    SendMessageA(m_hWnd, LVM_SETITEMA, 0, (LPARAM)&item);
    SendMessageA(m_hWnd, LVM_ENSUREVISIBLE, nItem, TRUE);
}

void CLogWindow::RebuildFilteredView()
{
    if (!IsWindow(m_hWnd))
        return;
    SendMessageA(m_hWnd, WM_SETREDRAW, FALSE, 0);
    SendMessageA(m_hWnd, LVM_DELETEALLITEMS, 0, 0);
    for (size_t i = 0; i < m_vecEntries.size(); ++i)
    {
        if (MatchesFilter(m_vecEntries[i]))
            AppendEntryToList(m_vecEntries[i]);
    }
    SendMessageA(m_hWnd, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(m_hWnd, NULL, FALSE);
}

void CLogWindow::AddLog(DWORD dwFlags, const char* pszText)
{
    SYSTEMTIME st;
    char szTime[64];
    GetLocalTime(&st);
    sprintf_s(szTime, sizeof(szTime), "%04d/%02d/%02d %02d:%02d:%02d.%03d",
              st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);

    SM_LOG_ENTRY entry;
    entry.dwFlags = dwFlags;
    entry.strText = pszText ? pszText : "";
    entry.strTime = szTime;

    if (m_vecEntries.size() >= 4000)
    {
        BYTE byOld = (BYTE)(m_vecEntries.front().dwFlags >> 24);
        if (byOld == 1 && m_nWarnCount > 0) --m_nWarnCount;
        else if (byOld == 2 && m_nFatalCount > 0) --m_nFatalCount;
        m_vecEntries.erase(m_vecEntries.begin());
    }

    BYTE bySev = (BYTE)(dwFlags >> 24);
    if (bySev == 1) ++m_nWarnCount;
    else if (bySev == 2) ++m_nFatalCount;

    m_vecEntries.push_back(entry);
    if (MatchesFilter(entry))
        AppendEntryToList(entry);
}

void CLogWindow::SetFilter(int nSeverityFilter, const char* pszSearch)
{
    m_nSeverityFilter = nSeverityFilter;
    m_strSearchFilter = pszSearch ? pszSearch : "";
    RebuildFilteredView();
}

void CLogWindow::Save()
{
    SYSTEMTIME st;
    char szFileName[MAX_PATH];
    GetLocalTime(&st);
    StringCchPrintfA(szFileName, MAX_PATH, "%s\\SMCReportLog_[%04d-%02d-%02d %02d-%02d-%02d].txt",
                     g_SMCSetting.szCurrentDir, st.wYear, st.wMonth, st.wDay, st.wHour,
                     st.wMinute, st.wSecond);
    FILE* pFile = NULL;
    if (fopen_s(&pFile, szFileName, "w") || !pFile)
        return;
    for (size_t i = 0; i < m_vecEntries.size(); ++i)
    {
        const SM_LOG_ENTRY& e = m_vecEntries[i];
        fprintf(pFile, "%s\t%s\t%s\n", GetSeverityName(e.dwFlags), e.strText.c_str(), e.strTime.c_str());
    }
    fclose(pFile);
    SMLog(SM_LOG_NOTIFY, "successfully log saved : %s", szFileName);
}

void CLogWindow::Clear()
{
    m_vecEntries.clear();
    m_nWarnCount = 0;
    m_nFatalCount = 0;
    if (IsWindow(m_hWnd))
        SendMessageA(m_hWnd, LVM_DELETEALLITEMS, 0, 0);
}

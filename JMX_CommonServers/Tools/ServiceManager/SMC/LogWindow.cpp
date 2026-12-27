#include "LogWindow.h"

#include <commctrl.h>
#include <stdio.h>
#include <string>
#include <strsafe.h>

#include "ServerFramework/GdiUtil.h"
#include "ServerFramework/Win32Dialog.h"
#include "Tools/ServiceManager/Framework/SMCSetting.h"
#include "Tools/ServiceManager/Framework/SMLog.h"
#include "SMTheme.h"

using namespace ServerFramework;

extern sSMCSetting g_SMCSetting;

static const char* const s_apszSeverityName[] = { "notify", "warning", "fatal", "unknown" };

CLogWindow::CLogWindow()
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

void CLogWindow::AddLog(DWORD dwFlags, const char* pszText)
{
    if (!IsWindow(m_hWnd))
        return;

    // Keep console memory bounded for long-running operations sessions.
    int nCount = (int)SendMessageA(m_hWnd, LVM_GETITEMCOUNT, 0, 0);
    if (nCount >= 4000)
        SendMessageA(m_hWnd, LVM_DELETEITEM, 0, 0);

    LVITEMA item;
    memset(&item, 0, sizeof(item));
    item.mask = LVIF_TEXT | LVIF_PARAM;
    item.iSubItem = 0;
    item.pszText = (LPSTR)GetSeverityName(dwFlags);
    item.lParam = dwFlags;
    item.iItem = (int)SendMessageA(m_hWnd, LVM_GETITEMCOUNT, 0, 0);
    int nItem = (int)SendMessageA(m_hWnd, LVM_INSERTITEMA, 0, (LPARAM)&item);

    item.mask = LVIF_TEXT;
    item.iItem = nItem;
    item.iSubItem = 1;
    item.pszText = (LPSTR)(pszText ? pszText : "");
    SendMessageA(m_hWnd, LVM_SETITEMA, 0, (LPARAM)&item);

    SYSTEMTIME st;
    char szTime[64];
    GetLocalTime(&st);
    sprintf_s(szTime, sizeof(szTime), "%04d/%02d/%02d %02d:%02d:%02d.%03d",
              st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);
    item.mask = LVIF_TEXT;
    item.iItem = nItem;
    item.iSubItem = 2;
    item.pszText = szTime;
    SendMessageA(m_hWnd, LVM_SETITEMA, 0, (LPARAM)&item);
    SendMessageA(m_hWnd, LVM_ENSUREVISIBLE, nItem, TRUE);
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
    for (int nItem = (int)ListView_GetFirstItem(m_hWnd); nItem != -1;
         nItem = (int)SendMessageA(m_hWnd, LVM_GETNEXTITEM, nItem, LVNI_ALL))
    {
        std::string strType = ListView_GetItemTextString(m_hWnd, nItem, 0);
        std::string strLog = ListView_GetItemTextString(m_hWnd, nItem, 1);
        std::string strTime = ListView_GetItemTextString(m_hWnd, nItem, 2);
        fprintf(pFile, "%s\t%s\t%s\n", strType.c_str(), strLog.c_str(), strTime.c_str());
    }
    fclose(pFile);
    SMLog(SM_LOG_NOTIFY, "successfully log saved : %s", szFileName);
}

void CLogWindow::Clear()
{
    if (IsWindow(m_hWnd))
        SendMessageA(m_hWnd, LVM_DELETEALLITEMS, 0, 0);
}

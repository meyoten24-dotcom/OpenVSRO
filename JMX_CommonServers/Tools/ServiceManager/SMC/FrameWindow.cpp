#include "FrameWindow.h"

#include <commctrl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strsafe.h>
#include <vector>

#include "BSNet/IBSNet.h"
#include "BSNet/Msg.h"
#include "Common/Framework/MassiveMsg.h"
#include "ServerFramework/GdiUtil.h"
#include "ServerFramework/Win32PopupMenu.h"
#include "Tools/ServiceManager/Framework/SMCSetting.h"
#include "Tools/ServiceManager/Framework/SMLog.h"
#include "Tools/ServiceManager/Framework/WindowClass.h"
#include "resource.h"
#include "SMAuditLog.h"
#include "ServerArchitecture.h"
#include "SMNet.h"
#include "SMProcess.h"
#include "SMTheme.h"

using namespace ServerFramework;
using namespace SMCTheme;

extern sSMCSetting g_SMCSetting;

HWND g_hFrameWnd = NULL;

enum
{
    ID_LOG_SAVE_AND_CLEAR   = 0x100,
    ID_LOG_SAVE             = 0x101,
    ID_LOG_CLEAR            = 0x102,

    SMC_UI_TIMER_ID         = 0x7701,
    SMC_TOPBAR_HEIGHT       = 44,
    SMC_SIDEBAR_WIDTH       = 232,
    SMC_LOG_HEIGHT          = 168,
};

static void StripColorCodes(const char* pszSrc, char* pszDst, size_t cbDst)
{
    if (!pszSrc || !pszDst || cbDst == 0)
        return;
    size_t j = 0;
    for (size_t i = 0; pszSrc[i] != 0 && j + 1 < cbDst; ++i)
    {
        if (pszSrc[i] == '^' && pszSrc[i + 1] >= '0' && pszSrc[i + 1] <= '9')
        {
            ++i;
            continue;
        }
        pszDst[j++] = pszSrc[i];
    }
    pszDst[j] = 0;
}

CFrameWindow::CFrameWindow()
    : m_dw8C(0),
      m_bShowSidebar(true),
      m_bShowLog(true),
      m_bPluginsLoaded(false),
      m_bConnected(false),
      m_nActiveNavId(SM_PAGE_DASHBOARD)
{
    g_pfnSMLog = PostLog;
}

CFrameWindow::~CFrameWindow()
{
    if (IsWindow(m_hWnd))
        KillTimer(m_hWnd, SMC_UI_TIMER_ID);
    g_SMTheme.Shutdown();
}

void __cdecl CFrameWindow::PostLog(DWORD dwFlags, const char* pszText)
{
    if (!IsWindow(g_hFrameWnd))
        return;
    CMsg* pMsg = g_pBSNet->AllocMsg(FALSE);
    pMsg->WriteBytes(&dwFlags, 4);
    *pMsg << pszText;
    PostMessageA(g_hFrameWnd, WM_SM_LOG, 0, (LPARAM)pMsg);
}

bool CFrameWindow::Create(HINSTANCE hInstance)
{
    char szText[MAX_PATH];
    g_SMTheme.Initialize();

    HCURSOR hCursor = LoadCursorA(NULL, IDC_ARROW);
    if (!SMC_RegisterWindowClass(hInstance, hCursor, "SMC", g_SMTheme.m_hBrApp))
        return false;

    HMENU hMenu = LoadMenuA(hInstance, MAKEINTRESOURCEA(IDR_MAINMENU));
    RECT rc = { 0, 0, 1360, 840 };
    if (!CWin32SizeRuler::Create(0, "SMC", "OpenVSRO Service Manager Console",
                                 WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN, rc, NULL, hMenu, hInstance))
        return false;

    RECT rcInit = { 0, 0, 200, 200 };
    if (!m_NavSidebar.Create(m_hWnd, hInstance, rcInit))
        return false;
    if (!m_DashboardView.Create(m_hWnd, hInstance, rcInit))
        return false;
    if (!m_TabWindow.Create(m_hWnd, hInstance))
        return false;
    m_TabWindow.SetColors(CLR_ACCENT, CLR_BG_CARD);
    ShowWindow(m_TabWindow.m_hWnd, SW_HIDE);

    if (!m_LogWindow.Create(m_hWnd, hInstance))
    {
        if (StringCchPrintfA(szText, MAX_PATH, "Failed to create log window: 0x%x", GetLastError()) == S_OK)
        {
            MessageBoxA(m_hWnd, szText, "OpenVSRO SMC", MB_ICONERROR);
            Clipboard_SetText(szText);
        }
        return false;
    }

    InsertCommandHandler(ID_APP_EXIT,           &CFrameWindow::OnExit);
    InsertCommandHandler(ID_APP_LOADPLUGINS,    &CFrameWindow::OnLoadPlugins);
    InsertCommandHandler(ID_VIEW_DASHBOARD,     &CFrameWindow::OnViewDashboard);
    InsertCommandHandler(ID_VIEW_TOGGLE_SIDEBAR,&CFrameWindow::OnViewToggleSidebar);
    InsertCommandHandler(ID_VIEW_TOGGLE_LOG,    &CFrameWindow::OnViewToggleLog);
    InsertCommandHandler(ID_VIEW_POLL_TELEMETRY,&CFrameWindow::OnViewPollTelemetry);
    InsertCommandHandler(ID_VIEW_REFRESH,       &CFrameWindow::OnViewRefresh);
    InsertCommandHandler(ID_VIEW_EXPORT_AUDIT,  &CFrameWindow::OnViewExportAudit);
    InsertCommandHandler(ID_HELP_ABOUT,         &CFrameWindow::OnHelpAbout);

    InsertMsgHandler(WM_SIZE,               &CFrameWindow::OnSize);
    InsertMsgHandler(WM_PAINT,              &CFrameWindow::OnPaint);
    InsertMsgHandler(WM_TIMER,              &CFrameWindow::OnTimer);
    InsertMsgHandler(WM_ERASEBKGND,         &CFrameWindow::OnEraseBkgnd);
    InsertMsgHandler(WM_NOTIFY,             &CFrameWindow::OnNotify);
    InsertMsgHandler(WM_SM_NAV_SELECT,      &CFrameWindow::OnNavSelect);
    InsertMsgHandler(WM_SM_LOG,             &CFrameWindow::OnLog);
    InsertMsgHandler(WM_SM_DISPATCH,        &CFrameWindow::OnDispatch);
    InsertMsgHandler(WM_SM_CONNECTED,       &CFrameWindow::OnConnected);
    InsertMsgHandler(WM_SM_DISCONNECTED,    &CFrameWindow::OnDisconnected);
    InsertMsgHandler(WM_SM_ARCH_READY,      &CFrameWindow::OnArchReady);
    InsertMsgHandler(WM_MEASUREITEM,        &CFrameWindow::OnMeasureItem);
    InsertMsgHandler(WM_DRAWITEM,           &CFrameWindow::OnDrawItem);

    CenterOnParent();
    LayoutShell();
    Show(SW_SHOW);
    Update();
    g_hFrameWnd = m_hWnd;

    SetTimer(m_hWnd, SMC_UI_TIMER_ID, 2000, NULL);

    BYTE byError = g_SMNet.Start(m_hWnd);
    if (!byError)
        return true;

    if (StringCchPrintfA(szText, MAX_PATH, "cannot start smnet : %d", byError) == S_OK)
        MessageBoxA(NULL, szText, "fatal error", MB_ICONHAND);
    return false;
}

void CFrameWindow::LayoutShell()
{
    if (!IsWindow(m_hWnd))
        return;

    RECT rc;
    GetClientRect(&rc);
    int nW = rc.right - rc.left;
    int nH = rc.bottom - rc.top;
    if (nW <= 0 || nH <= 0)
        return;

    int nTopY = SMC_TOPBAR_HEIGHT;
    int nSideW = m_bShowSidebar ? SMC_SIDEBAR_WIDTH : 0;
    int nLogH  = m_bShowLog ? SMC_LOG_HEIGHT : 0;
    if (nLogH > nH / 2)
        nLogH = nH / 2;

    int nWorkX = nSideW;
    int nWorkY = nTopY;
    int nWorkW = (nW - nSideW > 20) ? (nW - nSideW) : 20;
    int nWorkH = (nH - nTopY - nLogH > 40) ? (nH - nTopY - nLogH) : 40;

    if (IsWindow(m_NavSidebar.GetHWnd()))
    {
        ShowWindow(m_NavSidebar.GetHWnd(), m_bShowSidebar ? SW_SHOW : SW_HIDE);
        if (m_bShowSidebar)
            MoveWindow(m_NavSidebar.GetHWnd(), 0, nTopY, nSideW, nH - nTopY, TRUE);
    }

    if (IsWindow(m_DashboardView.GetHWnd()))
        MoveWindow(m_DashboardView.GetHWnd(), nWorkX, nWorkY, nWorkW, nWorkH, TRUE);

    if (IsWindow(m_TabWindow.m_hWnd))
    {
        MoveWindow(m_TabWindow.m_hWnd, nWorkX, nWorkY, nWorkW, nWorkH, TRUE);
        m_TabWindow.LayoutTabs();
    }

    if (IsWindow(m_LogWindow.m_hWnd))
    {
        ShowWindow(m_LogWindow.m_hWnd, m_bShowLog ? SW_SHOW : SW_HIDE);
        if (m_bShowLog)
            MoveWindow(m_LogWindow.m_hWnd, nWorkX, nWorkY + nWorkH + 1, nWorkW, nLogH - 1, TRUE);
    }

    RECT rcBar = { 0, 0, nW, SMC_TOPBAR_HEIGHT };
    InvalidateRect(m_hWnd, &rcBar, FALSE);
}

void CFrameWindow::PaintTopBar(HDC hdc, int nW)
{
    RECT rcBar = { 0, 0, nW, SMC_TOPBAR_HEIGHT };
    FillSolidRect(hdc, rcBar, CLR_BG_TOOLBAR);

    RECT rcDiv = { 0, SMC_TOPBAR_HEIGHT - 1, nW, SMC_TOPBAR_HEIGHT };
    FillSolidRect(hdc, rcDiv, CLR_BORDER);

    // Brand accent dot + title
    RECT rcBrandMark = { 14, 15, 22, 29 };
    DrawRoundedCard(hdc, rcBrandMark, CLR_ACCENT, CLR_ACCENT, 4);

    SetBkMode(hdc, TRANSPARENT);
    HGDIOBJ hOldFont = SelectObject(hdc, g_SMTheme.m_hFontSection);
    SetTextColor(hdc, CLR_TEXT_PRIMARY);
    RECT rcBrand = { 30, 0, 224, SMC_TOPBAR_HEIGHT };
    DrawTextA(hdc, "OpenVSRO SMC", -1, &rcBrand, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

    // Breadcrumb
    char szCrumb[192] = { 0 };
    m_NavSidebar.GetItemBreadcrumb(m_nActiveNavId, szCrumb, sizeof(szCrumb));
    SelectObject(hdc, g_SMTheme.m_hFontBody);
    SetTextColor(hdc, CLR_TEXT_SECONDARY);
    RECT rcCrumb = { 244, 0, nW - 410, SMC_TOPBAR_HEIGHT };
    DrawTextA(hdc, szCrumb, -1, &rcCrumb, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

    // Right-side live status pills: Division + Operator + Connection state
    CERT_DIVISION* pDiv = g_ServerArchitecture.GetCurrentDivision();
    CERT_DATA_GROUP* pGrp = g_ServerArchitecture.FindSecurityGroup(g_SMCSetting.bySecurityGroup);

    char szOp[128];
    sprintf_s(szOp, sizeof(szOp), "%s (%s)",
              g_SMCSetting.szUserID[0] ? g_SMCSetting.szUserID : "Guest",
              pGrp ? pGrp->szName : "Pending");

    char szDiv[96];
    sprintf_s(szDiv, sizeof(szDiv), "Div: %s", pDiv ? pDiv->szName : "--");

    RECT rcConn = { nW - 118, 10, nW - 14, SMC_TOPBAR_HEIGHT - 10 };
    DrawStatusPill(hdc, rcConn,
                   m_bConnected ? "CONNECTED" : "OFFLINE",
                   m_bConnected ? CLR_SUCCESS_BG : CLR_DANGER_BG,
                   m_bConnected ? CLR_SUCCESS : CLR_DANGER,
                   g_SMTheme.m_hFontSmall);

    RECT rcOp = { nW - 280, 10, nW - 126, SMC_TOPBAR_HEIGHT - 10 };
    DrawStatusPill(hdc, rcOp, szOp, CLR_BG_CARD, CLR_TEXT_PRIMARY, g_SMTheme.m_hFontSmall);

    RECT rcDivPill = { nW - 404, 10, nW - 288, SMC_TOPBAR_HEIGHT - 10 };
    DrawStatusPill(hdc, rcDivPill, szDiv, CLR_INFO_BG, CLR_INFO, g_SMTheme.m_hFontSmall);

    SelectObject(hdc, hOldFont);
}

void CFrameWindow::SyncSidebarPluginsAndBadges()
{
    std::vector<std::string> vecNames;
    for (SMPluginList::iterator it = m_listPlugin.begin(); it != m_listPlugin.end(); ++it)
        vecNames.push_back((*it)->strName);
    m_NavSidebar.SetPluginNames(vecNames);

    int nTotBodies = 0, nRunBodies = 0;
    ServerBodyList* pBodies = g_ServerArchitecture.GetServerBodyList();
    for (ServerBodyList::iterator it = pBodies->begin(); it != pBodies->end(); ++it)
    {
        if (!*it) continue;
        ++nTotBodies;
        if ((*it)->nState == SM_BODY_STATE_RUNNING)
            ++nRunBodies;
    }

    int nShards = (int)g_ServerArchitecture.GetShardList()->size();
    char szSrv[24], szShd[24], szPlg[24];
    sprintf_s(szSrv, sizeof(szSrv), "%d/%d", nRunBodies, nTotBodies);
    sprintf_s(szShd, sizeof(szShd), "%d", nShards);
    sprintf_s(szPlg, sizeof(szPlg), "%u", (unsigned)vecNames.size());
    m_NavSidebar.SetStatusBadges(nTotBodies ? szSrv : "", nShards ? szShd : "", szPlg);
}

void CFrameWindow::SwitchWorkspace(int nNavId)
{
    m_nActiveNavId = nNavId;
    m_NavSidebar.SetActiveItem(nNavId);

    if (nNavId >= SM_PAGE_PLUGIN_BASE)
    {
        int nIdx = nNavId - SM_PAGE_PLUGIN_BASE;
        ShowWindow(m_DashboardView.GetHWnd(), SW_HIDE);
        ShowWindow(m_TabWindow.m_hWnd, SW_SHOW);

        int i = 0;
        SM_TAB_ITEM* pTarget = NULL;
        for (SMTabItemList::iterator it = m_TabWindow.m_listTab.begin();
             it != m_TabWindow.m_listTab.end(); ++it, ++i)
        {
            if (i == nIdx)
            {
                pTarget = *it;
                break;
            }
        }
        if (pTarget)
        {
            m_TabWindow.m_pSelected = pTarget;
            m_TabWindow.LayoutTabs();
            m_TabWindow.Redraw(RDW_INVALIDATE);
        }
    }
    else
    {
        ShowWindow(m_TabWindow.m_hWnd, SW_HIDE);
        ShowWindow(m_DashboardView.GetHWnd(), SW_SHOW);
        m_DashboardView.SetActivePage(nNavId);
    }

    RECT rc;
    GetClientRect(&rc);
    RECT rcBar = { 0, 0, rc.right - rc.left, SMC_TOPBAR_HEIGHT };
    InvalidateRect(m_hWnd, &rcBar, FALSE);
}

void CFrameWindow::ClearPlugins()
{
    m_listPlugin.clear();
}

bool CFrameWindow::LoadPlugins()
{
    if (m_bPluginsLoaded)
        return true;

    char szPattern[MAX_PATH];
    if (StringCchPrintfA(szPattern, MAX_PATH, ".\\SMPlugins\\*.dll") != S_OK)
        return false;
    WIN32_FIND_DATAA fd;
    HANDLE hFind = FindFirstFileA(szPattern, &fd);
    if (hFind == INVALID_HANDLE_VALUE)
    {
        m_bPluginsLoaded = true;
        SyncSidebarPluginsAndBadges();
        return true;
    }
    do
    {
        if (!strcmp(fd.cFileName, ".") || !strcmp(fd.cFileName, "..")
            || (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
            continue;
        char szName[MAX_PATH];
        _splitpath_s(fd.cFileName, NULL, 0, NULL, 0, szName, MAX_PATH, NULL, 0);
        char szSecurityDesc[MAX_PATH];
        sprintf_s(szSecurityDesc, MAX_PATH, "SMC_Plugin_%s", szName);
        if (!g_ServerArchitecture.HasPermission(szSecurityDesc) && strstr(fd.cFileName, "d.dll"))
        {
            szName[strlen(szName) - 1] = 0;
            sprintf_s(szSecurityDesc, MAX_PATH, "SMC_Plugin_%s", szName);
        }
        if (!g_ServerArchitecture.HasPermission(szSecurityDesc))
        {
            SMLog(SM_LOG_WARNING, "permission denied, plugin: %s, SecurityDesc: %s",
                  fd.cFileName, szSecurityDesc);
            continue;
        }
        char szPath[MAX_PATH];
        sprintf_s(szPath, MAX_PATH, ".\\SMPlugins\\%s", fd.cFileName);
        HMODULE hModule = LoadLibraryA(szPath);
        if (!hModule)
        {
            SMLog(SM_LOG_WARNING, "LoadLibrary failed for plugin: %s (err=%lu)",
                  fd.cFileName, (unsigned long)GetLastError());
            continue;
        }
        PFN_CREATE_PLUGIN pfnCreatePlugin =
            (PFN_CREATE_PLUGIN)GetProcAddress(hModule, SM_CREATE_PLUGIN_EXPORT);
        if (!pfnCreatePlugin)
        {
            FreeLibrary(hModule);
            continue;
        }
        sPluginCreateInfo info;
        info.hParent = m_TabWindow.m_hWnd;
        info.pNet = g_pSMNet;
        info.pArch = g_pServerArchitecture;
        info.pSetting = &g_SMCSetting;
        info.pszName = szName;
        info.pfnLog = g_pfnSMLog;
        info.hConsole = GetModuleHandleA(NULL);
        info.hPlugin = hModule;
        info.dwReserved = 0;
        info.pfnWireHandleFromPtr = BSWireHandle_FromPtr;
        info.pfnWireHandleToPtr = BSWireHandle_ToPtr;
        if (!pfnCreatePlugin(&info))
        {
            FreeLibrary(hModule);
            continue;
        }
        SMLog(SM_LOG_NOTIFY, "plugin loaded : ^4%s", fd.cFileName);
        g_SMAuditLog.Record("Plugins", "Load Plugin", fd.cFileName, 0, "Loaded", info.pszName ? info.pszName : szName);
        SM_PLUGIN* pPlugin = new SM_PLUGIN;
        pPlugin->hModule = hModule;
        pPlugin->pPlugin = info.pPlugin;
        pPlugin->strName = info.pszName ? info.pszName : szName;
        m_listPlugin.push_back(pPlugin);
        m_TabWindow.AddTab(pPlugin->strName.c_str(), info.pPlugin->GetHWnd());
    } while (FindNextFileA(hFind, &fd));
    FindClose(hFind);

    m_bPluginsLoaded = true;
    EnableMenuItem(GetMenu(m_hWnd), ID_APP_LOADPLUGINS, MF_GRAYED | MF_DISABLED);
    SyncSidebarPluginsAndBadges();
    return true;
}

LRESULT CFrameWindow::OnExit(WPARAM, LPARAM)
{
    PostMessageA(m_hWnd, WM_CLOSE, 0, 0);
    return 0;
}

LRESULT CFrameWindow::OnLoadPlugins(WPARAM, LPARAM)
{
    if (!g_SMCSetting.bLoggedIn || m_bPluginsLoaded)
        return 0;
    SMLog(SM_LOG_NOTIFY, "LoadPlugins...");
    LoadPlugins();
    SMLog(SM_LOG_NOTIFY, "Plugins loaded.");
    return 0;
}

LRESULT CFrameWindow::OnViewDashboard(WPARAM, LPARAM)
{
    SwitchWorkspace(SM_PAGE_DASHBOARD);
    return 0;
}

LRESULT CFrameWindow::OnViewToggleSidebar(WPARAM, LPARAM)
{
    m_bShowSidebar = !m_bShowSidebar;
    LayoutShell();
    return 0;
}

LRESULT CFrameWindow::OnViewToggleLog(WPARAM, LPARAM)
{
    m_bShowLog = !m_bShowLog;
    LayoutShell();
    return 0;
}

LRESULT CFrameWindow::OnViewPollTelemetry(WPARAM, LPARAM)
{
    m_DashboardView.PollAllTelemetry();
    return 0;
}

LRESULT CFrameWindow::OnViewRefresh(WPARAM, LPARAM)
{
    SyncSidebarPluginsAndBadges();
    m_DashboardView.RefreshLiveData();
    InvalidateRect(m_hWnd, NULL, FALSE);
    return 0;
}

LRESULT CFrameWindow::OnViewExportAudit(WPARAM, LPARAM)
{
    char szPath[MAX_PATH] = { 0 };
    if (g_SMAuditLog.ExportToFile(szPath, sizeof(szPath)))
    {
        char szMsg[MAX_PATH + 64];
        sprintf_s(szMsg, sizeof(szMsg), "Audit history exported to:\n%s", szPath);
        MessageBoxA(m_hWnd, szMsg, "OpenVSRO SMC", MB_ICONINFORMATION);
    }
    return 0;
}

LRESULT CFrameWindow::OnHelpAbout(WPARAM, LPARAM)
{
    char szAbout[512];
    sprintf_s(szAbout, sizeof(szAbout),
              "OpenVSRO Native Service Manager Console (vSRO 1.188)\n\n"
              "Protocol Version: %d\n"
              "Division Manager: %s:%u\n"
              "Loaded Native Plugins: %u\n"
              "Audit Entries (Session): %u\n\n"
              "100%% Native Win32 C++ — Full SMPlugins ABI Compatibility.",
              SMC_PROTOCOL_VERSION,
              g_SMCSetting.szDivisionManagerIP[0] ? g_SMCSetting.szDivisionManagerIP : "(unset)",
              (unsigned)g_SMCSetting.wDivisionManagerPort,
              (unsigned)m_listPlugin.size(),
              (unsigned)g_SMAuditLog.GetCount());
    MessageBoxA(m_hWnd, szAbout, "About OpenVSRO SMC", MB_ICONINFORMATION);
    return 0;
}

LRESULT CFrameWindow::OnSize(WPARAM, LPARAM)
{
    LayoutShell();
    return 0;
}

LRESULT CFrameWindow::OnPaint(WPARAM, LPARAM)
{
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(m_hWnd, &ps);
    RECT rc;
    GetClientRect(&rc);
    int nW = rc.right - rc.left;
    int nH = rc.bottom - rc.top;
    if (nW > 0 && nH > 0)
    {
        PaintTopBar(hdc, nW);
        // 1px horizontal divider above docked log console
        if (m_bShowLog)
        {
            int nSideW = m_bShowSidebar ? SMC_SIDEBAR_WIDTH : 0;
            int nLogH  = (SMC_LOG_HEIGHT > nH / 2) ? (nH / 2) : SMC_LOG_HEIGHT;
            RECT rcLogSep = { nSideW, nH - nLogH, nW, nH - nLogH + 1 };
            FillSolidRect(hdc, rcLogSep, CLR_BORDER);
        }
    }
    EndPaint(m_hWnd, &ps);
    return 0;
}

LRESULT CFrameWindow::OnTimer(WPARAM wParam, LPARAM)
{
    if (wParam == SMC_UI_TIMER_ID)
    {
        if (m_nActiveNavId < SM_PAGE_PLUGIN_BASE)
            m_DashboardView.RefreshLiveData();
        SyncSidebarPluginsAndBadges();
    }
    return 0;
}

LRESULT CFrameWindow::OnEraseBkgnd(WPARAM, LPARAM)
{
    return 1;
}

LRESULT CFrameWindow::OnNavSelect(WPARAM wParam, LPARAM)
{
    SwitchWorkspace((int)wParam);
    return 0;
}

LRESULT CFrameWindow::OnNotify(WPARAM wParam, LPARAM lParam)
{
    if (wParam != SMC_LOG_LIST_ID)
        return 0;
    NMHDR* pHdr = (NMHDR*)lParam;
    if (pHdr->code == NM_RCLICK)
    {
        CWin32Control_PopupMenu menu;
        menu.AppendItemF(MF_STRING, ID_LOG_SAVE_AND_CLEAR, "Save && Clear");
        menu.AppendItemF(MF_SEPARATOR, 0, "");
        menu.AppendItemF(MF_STRING, ID_LOG_SAVE, "Save");
        menu.AppendItemF(MF_STRING, ID_LOG_CLEAR, "Clear");
        switch (menu.TrackAtCursor(m_hWnd))
        {
        case ID_LOG_SAVE_AND_CLEAR:
            m_LogWindow.Save();
            m_LogWindow.Clear();
            break;
        case ID_LOG_SAVE:
            m_LogWindow.Save();
            break;
        case ID_LOG_CLEAR:
            m_LogWindow.Clear();
            break;
        }
        return 0;
    }
    if (pHdr->code != NM_CUSTOMDRAW)
        return 0;

    NMLVCUSTOMDRAW* pDraw = (NMLVCUSTOMDRAW*)lParam;
    DWORD dwStage = pDraw->nmcd.dwDrawStage;
    if (dwStage == CDDS_PREPAINT)
        return CDRF_NOTIFYITEMDRAW;
    if (dwStage == CDDS_ITEMPREPAINT)
        return CDRF_NOTIFYSUBITEMDRAW;
    if (dwStage != (CDDS_ITEMPREPAINT | CDDS_SUBITEM))
        return 0;

    char szText[512] = { 0 };
    LVITEMA item;
    memset(&item, 0, sizeof(item));
    item.mask = LVIF_TEXT | LVIF_PARAM;
    item.iItem = (int)pDraw->nmcd.dwItemSpec;
    item.iSubItem = pDraw->iSubItem;
    item.pszText = szText;
    item.cchTextMax = sizeof(szText);
    SendMessageA(m_LogWindow.m_hWnd, LVM_GETITEMA, 0, (LPARAM)&item);

    RECT rc;
    rc.top = item.iSubItem;
    rc.left = LVIR_BOUNDS;
    SendMessageA(m_LogWindow.m_hWnd, LVM_GETSUBITEMRECT, item.iItem, (LPARAM)&rc);

    bool bSel = SendMessageA(m_LogWindow.m_hWnd, LVM_GETITEMSTATE, item.iItem, LVIS_SELECTED) != 0;
    COLORREF clrBg = bSel ? CLR_BG_ACTIVE : (((item.iItem & 1) == 0) ? CLR_BG_SURFACE : CLR_BG_CARD);
    FillSolidRect(pDraw->nmcd.hdc, rc, clrBg);

    BYTE bySev = (BYTE)(item.lParam >> 24);
    COLORREF clrFg = CLR_TEXT_PRIMARY;
    if (pDraw->iSubItem == 0)
    {
        if (bySev == 0) clrFg = CLR_INFO;
        else if (bySev == 1) clrFg = CLR_WARNING;
        else if (bySev == 2) clrFg = CLR_DANGER;
        else clrFg = CLR_TEXT_SECONDARY;
    }
    else if (pDraw->iSubItem == 2)
    {
        clrFg = CLR_TEXT_MUTED;
    }
    else if (bySev == 2)
    {
        clrFg = CLR_DANGER;
    }
    else if (bySev == 1)
    {
        clrFg = CLR_WARNING;
    }

    char szClean[512];
    StripColorCodes(szText, szClean, sizeof(szClean));

    SetBkMode(pDraw->nmcd.hdc, TRANSPARENT);
    SetTextColor(pDraw->nmcd.hdc, clrFg);
    HGDIOBJ hOldFont = SelectObject(pDraw->nmcd.hdc, g_SMTheme.m_hFontMono);
    RECT rcPad = { rc.left + 6, rc.top, rc.right - 4, rc.bottom };
    DrawTextA(pDraw->nmcd.hdc, szClean, -1, &rcPad, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    SelectObject(pDraw->nmcd.hdc, hOldFont);
    return CDRF_SKIPDEFAULT;
}

LRESULT CFrameWindow::OnLog(WPARAM, LPARAM lParam)
{
    CMsg* pMsg = (CMsg*)lParam;
    DWORD dwFlags;
    std::string strText;
    *pMsg >> dwFlags;
    *pMsg >> strText;
    m_LogWindow.AddLog(dwFlags, strText.c_str());
    g_pBSNet->ReleaseMsg(pMsg);
    return 0;
}

LRESULT CFrameWindow::OnDispatch(WPARAM wParam, LPARAM lParam)
{
    if (wParam == 0)
    {
        CMsg* pMsg = (CMsg*)lParam;
        bool bHandled = false;
        for (SMPluginList::iterator it = m_listPlugin.begin(); it != m_listPlugin.end(); ++it)
        {
            if ((*it)->pPlugin->OnMsg(pMsg, NULL) && pMsg->GetOpcode() != 0xB203)
            {
                bHandled = true;
                break;
            }
        }
        if (pMsg->GetOpcode() == 0xB204)
        {
            g_ServerArchitecture.OnUserCount(pMsg);
            if (m_nActiveNavId == SM_PAGE_DASHBOARD || m_nActiveNavId == SM_PAGE_SHARDS)
                m_DashboardView.RefreshLiveData();
        }
        else if (!bHandled)
        {
            if (!m_DashboardView.HandleFallbackReply(pMsg))
            {
                pMsg->SkipRemaining();
                SMLog(SM_LOG_WARNING, "unhandled msg : ^20x%x", pMsg->GetOpcode());
            }
        }
        if (pMsg->GetUnreadSize())
        {
            pMsg->SkipRemaining();
            SMLog(SM_LOG_WARNING, "msg is not completely used : ^20x%x", pMsg->GetOpcode());
        }
        g_pSMNet->ReleaseMsg(pMsg);
        return 0;
    }
    if (wParam == 1)
    {
        CMassiveMsg* pMassive = (CMassiveMsg*)lParam;
        if (pMassive->m_wOpcode == 0x2005)
        {
            g_ServerArchitecture.OnServerStatus(pMassive);
            SyncSidebarPluginsAndBadges();
            if (m_nActiveNavId < SM_PAGE_PLUGIN_BASE)
                m_DashboardView.RefreshLiveData();
        }
        if (pMassive->m_wOpcode == 0x3306)
        {
            BYTE byResult;
            pMassive->Read(&byResult, 1);
            if (byResult == 1)
            {
                g_ServerArchitecture.ClearSecurityData();
                g_ServerArchitecture.ReadSecurityData(pMassive);
                g_SMAuditLog.Record("Security", "Live Permission Refresh", "GlobalManager", 0x3306, "Updated", "");
                if (m_nActiveNavId == SM_PAGE_SECURITY || m_nActiveNavId == SM_PAGE_CONFIG)
                    m_DashboardView.RefreshLiveData();
            }
            else
            {
                SMLog(SM_LOG_FATAL, "fresh security data failed ..!!");
            }
        }
        for (SMPluginList::iterator it = m_listPlugin.begin(); it != m_listPlugin.end(); ++it)
        {
            if ((*it)->pPlugin->OnMsg(NULL, pMassive))
                break;
        }
        pMassive->Free();
    }
    return 0;
}

LRESULT CFrameWindow::OnConnected(WPARAM wParam, LPARAM)
{
    if (wParam == 0)
    {
        m_bConnected = true;
        SMLog(SM_LOG_NOTIFY, "successfully connected to division manager");
        g_SMAuditLog.Record("Session", "Connected", g_SMCSetting.szDivisionManagerIP, 0x2001, "Online", "GlobalManager verified");
    }
    else
    {
        m_bConnected = false;
        SMLog(SM_LOG_FATAL, "peer is not a GlobalManager (handshake rejected)");
        g_SMAuditLog.Record("Session", "Handshake Rejected", g_SMCSetting.szDivisionManagerIP, 0x2001, "Rejected", "");
    }
    InvalidateRect(m_hWnd, NULL, FALSE);
    return 0;
}

LRESULT CFrameWindow::OnArchReady(WPARAM, LPARAM)
{
    g_SMAuditLog.Record("Session", "Architecture Ready", "DivisionManager", 0xB002, "Success", "Server topology loaded");

    // Automatically load all authorized native SMPlugins\*.dll once architecture is ready.
    LoadPlugins();

    SyncSidebarPluginsAndBadges();
    m_DashboardView.RefreshLiveData();
    m_DashboardView.PollAllTelemetry();
    InvalidateRect(m_hWnd, NULL, FALSE);
    return 0;
}

LRESULT CFrameWindow::OnDisconnected(WPARAM, LPARAM)
{
    m_bConnected = false;
    g_SMAuditLog.Record("Session", "Disconnected", g_SMCSetting.szDivisionManagerIP, 0x1002, "Offline", "Connection closed");
    InvalidateRect(m_hWnd, NULL, FALSE);
    m_DashboardView.RefreshLiveData();

    int nRes = MessageBoxA(m_hWnd,
                           "Disconnected from Division Manager.\n\n"
                           "Click YES to close SMC now, or NO to keep the console open\n"
                           "to inspect or export logs and audit history.",
                           "OpenVSRO SMC — Connection Lost",
                           MB_YESNO | MB_ICONWARNING);
    if (nRes == IDYES)
        PostMessageA(m_hWnd, WM_CLOSE, 0, 0);
    return 0;
}

LRESULT CFrameWindow::OnMeasureItem(WPARAM, LPARAM)
{
    return 0;
}

LRESULT CFrameWindow::OnDrawItem(WPARAM, LPARAM)
{
    return 0;
}

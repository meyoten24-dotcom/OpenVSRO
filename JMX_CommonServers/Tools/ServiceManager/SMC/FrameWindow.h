#pragma once

#include <windows.h>
#include <list>
#include <string>

#include "ServerFramework/Win32SizeRuler.h"
#include "Tools/ServiceManager/Framework/ISMPlugin.h"
#include "Tools/ServiceManager/Framework/TabWindow.h"
#include "LogWindow.h"
#include "SMDashboardView.h"
#include "SMNavSidebar.h"

// A loaded plugin.
struct SM_PLUGIN
{
    HMODULE     hModule;
    ISMPlugin*  pPlugin;
    std::string strName;
};

typedef std::list<SM_PLUGIN*> SMPluginList;

enum
{
    // A log line for the log list: lParam is a CMsg {DWORD flags, string text} (PostLog).
    WM_SM_LOG               = 0x800,
};

// Modernized native Win32 Operations Shell for OpenVSRO SMC.
// Preserves 100% compatibility with CTabWindow, SMPlugins\*.dll, ISMPlugin, ISMNet,
// ISMServerArchitecture, and sSMCSetting while adding a dark operations top bar,
// domain-grouped collapsible navigation sidebar, 11 real data-backed management views,
// filterable log console toolbar, automatic plugin discovery, and an operator audit log.
class CFrameWindow : public ServerFramework::CWin32SizeRuler
{
public:
    CFrameWindow();
    virtual ~CFrameWindow();

    bool Create(HINSTANCE hInstance);
    bool LoadPlugins();
    void ClearPlugins();

    static void __cdecl PostLog(DWORD dwFlags, const char* pszText);

    LRESULT OnExit(WPARAM wParam, LPARAM lParam);
    LRESULT OnLoadPlugins(WPARAM wParam, LPARAM lParam);
    LRESULT OnViewDashboard(WPARAM wParam, LPARAM lParam);
    LRESULT OnViewToggleSidebar(WPARAM wParam, LPARAM lParam);
    LRESULT OnViewToggleLog(WPARAM wParam, LPARAM lParam);
    LRESULT OnViewPollTelemetry(WPARAM wParam, LPARAM lParam);
    LRESULT OnViewRefresh(WPARAM wParam, LPARAM lParam);
    LRESULT OnViewExportAudit(WPARAM wParam, LPARAM lParam);
    LRESULT OnHelpAbout(WPARAM wParam, LPARAM lParam);

    LRESULT OnSize(WPARAM wParam, LPARAM lParam);
    LRESULT OnPaint(WPARAM wParam, LPARAM lParam);
    LRESULT OnTimer(WPARAM wParam, LPARAM lParam);
    LRESULT OnEraseBkgnd(WPARAM wParam, LPARAM lParam);
    LRESULT OnCtlColorEdit(WPARAM wParam, LPARAM lParam);
    LRESULT OnNotify(WPARAM wParam, LPARAM lParam);
    LRESULT OnNavSelect(WPARAM wParam, LPARAM lParam);
    LRESULT OnLog(WPARAM wParam, LPARAM lParam);
    LRESULT OnDispatch(WPARAM wParam, LPARAM lParam);
    LRESULT OnConnected(WPARAM wParam, LPARAM lParam);
    LRESULT OnDisconnected(WPARAM wParam, LPARAM lParam);
    LRESULT OnArchReady(WPARAM wParam, LPARAM lParam);
    LRESULT OnMeasureItem(WPARAM wParam, LPARAM lParam);
    LRESULT OnDrawItem(WPARAM wParam, LPARAM lParam);

    LRESULT OnLogFilterChanged(WPARAM wParam, LPARAM lParam);
    LRESULT OnLogSearchChanged(WPARAM wParam, LPARAM lParam);
    LRESULT OnLogSaveBtn(WPARAM wParam, LPARAM lParam);
    LRESULT OnLogClearBtn(WPARAM wParam, LPARAM lParam);

private:
    void LayoutShell();
    void PaintTopBar(HDC hdc, int nW);
    void PaintLogHeader(HDC hdc, int nX, int nY, int nW);
    void SyncSidebarPluginsAndBadges();
    void SwitchWorkspace(int nNavId);
    void ApplyLogFilter();

public:
    DWORD               m_dw8C;
    CTabWindow          m_TabWindow;
    CLogWindow          m_LogWindow;
    SMPluginList        m_listPlugin;

    CSMNavSidebar       m_NavSidebar;
    CSMDashboardView    m_DashboardView;

    // Docked log console filter toolbar controls
    HWND                m_hLogSevCombo;
    HWND                m_hLogSearchEdit;
    HWND                m_hBtnLogSave;
    HWND                m_hBtnLogClear;

    bool                m_bShowSidebar;
    bool                m_bShowLog;
    bool                m_bPluginsLoaded;
    bool                m_bConnected;
    int                 m_nActiveNavId;
};

extern HWND g_hFrameWnd;

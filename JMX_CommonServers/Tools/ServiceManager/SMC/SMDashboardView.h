#pragma once

#include <windows.h>
#include <commctrl.h>
#include <string>

#include "SMNavSidebar.h"

class CMsg;

// Multi-page native Win32 Operations Workspace for OpenVSRO SMC.
// Every metric, status, and control reads/writes real OpenVSRO server state via
// g_ServerArchitecture, g_pSMNet, and g_SMCSetting with permission checks and audit logging.
class CSMDashboardView
{
public:
    CSMDashboardView();
    ~CSMDashboardView();

    bool Create(HWND hParent, HINSTANCE hInstance, RECT rc);
    void Destroy();
    HWND GetHWnd() const { return m_hWnd; }

    void SetActivePage(int nPage);
    int  GetActivePage() const { return m_nPage; }
    void SetSelectedShardFilter(WORD wShardID);

    // Refreshes all visible tables, KPI cards, and badges from live g_ServerArchitecture.
    void RefreshLiveData();

    // Handles core management replies (0xB005..0xB012, 0xB202, 0xB205, 0xB308, 0x8004)
    // when no plugin consumed the message, keeping g_ServerArchitecture and audit log updated.
    bool HandleFallbackReply(CMsg* pMsg);

    // Trigger real telemetry polls (0x7005 Faculty Ping, 0x7009 Machine Status, 0x7012 Shard Service).
    void PollAllTelemetry();

private:
    void CreateControls();
    void LayoutControls(int nW, int nH);
    void UpdateControlVisibility();

    void PopulateServerList(HWND hList, const std::string& strFilter);
    void PopulateShardList();
    void PopulateMachineList();
    void PopulateSecurityList(const std::string& strFilter);
    void PopulateConfigList();
    void PopulateAuditList();
    void PopulateNoticeShards();
    void PopulateServerShardFilter();

    // Real permission-gated protocol actions
    void ActionPingAllBodies();
    void ActionPollMachines();
    void ActionQueryShardModes();
    void ActionRefreshArticles();
    void ActionRefreshFranchiseIP();

    void ActionSelectedBodyLaunch();
    void ActionSelectedBodyStop(bool bSaveUsers);
    void ActionSelectedBodyService(bool bStart);
    void ActionSelectedBodyPing();

    void ActionSelectedShardServiceType(BYTE byType);
    void ActionSelectedShardRename();
    void ActionSelectedShardMaxUser();

    void ActionSendBroadcastNotice();
    void ActionExportAudit();

    WORD GetSelectedBodyID(HWND hList) const;
    WORD GetSelectedShardID() const;

    void Paint(HDC hdc);
    void PaintDashboardCards(HDC hdc, int nW);
    LRESULT HandleListCustomDraw(NMLVCUSTOMDRAW* pDraw);

    static LRESULT CALLBACK WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
    LRESULT HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam);

private:
    HWND        m_hWnd;
    HWND        m_hParent;
    HINSTANCE   m_hInstance;
    int         m_nPage;
    WORD        m_wShardFilter; // 0 = All Shards

    // Dashboard controls
    HWND        m_hDashList;
    HWND        m_hBtnDashPingAll;
    HWND        m_hBtnDashPollMachines;
    HWND        m_hBtnDashQueryShards;
    HWND        m_hBtnDashRefreshArt;
    HWND        m_hBtnDashRefreshIP;

    // Server Processes page controls
    HWND        m_hSrvShardCombo;
    HWND        m_hSrvFilterEdit;
    HWND        m_hSrvList;
    HWND        m_hBtnSrvStart;
    HWND        m_hBtnSrvStop;
    HWND        m_hBtnSrvSaveStop;
    HWND        m_hBtnSrvInSvc;
    HWND        m_hBtnSrvOutSvc;
    HWND        m_hBtnSrvPing;

    // Shards & Live Config page controls
    HWND        m_hShardList;
    HWND        m_hBtnShardOperating;
    HWND        m_hBtnShardExamine;
    HWND        m_hBtnShardHidden;
    HWND        m_hEditShardName;
    HWND        m_hBtnShardApplyName;
    HWND        m_hEditShardMaxUser;
    HWND        m_hBtnShardApplyMax;

    // Machines page controls
    HWND        m_hMachList;
    HWND        m_hBtnMachPoll;

    // Broadcast Notice page controls
    HWND        m_hNoticeShardCombo;
    HWND        m_hNoticeTextEdit;
    HWND        m_hBtnNoticeSend;

    // Security & Permissions page controls
    HWND        m_hSecFilterEdit;
    HWND        m_hSecList;

    // Configuration Viewer page controls
    HWND        m_hCfgList;

    // Audit History page controls
    HWND        m_hAuditList;
    HWND        m_hBtnAuditExport;
    HWND        m_hBtnAuditClear;
};

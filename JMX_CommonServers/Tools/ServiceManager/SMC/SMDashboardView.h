#pragma once

#include <windows.h>
#include <commctrl.h>
#include <string>
#include <vector>

#include "SMNavSidebar.h"

class CMsg;

namespace ServerFramework
{
class CMassiveMsg;
}

struct SM_ONLINE_USER_ROW
{
    DWORD       dwIP;
    DWORD       dwJID;
    BYTE        byIPType;
    std::string strUserID;
    BYTE        byContentID;
    WORD        wShardID;
    SYSTEMTIME  stLogin;
};

struct SM_PLUGIN_INFO_ROW
{
    std::string strFileName;
    std::string strTabName;
    std::string strPermissionKey;
    std::string strStatus;      // "Loaded", "Denied", "Failed"
    int         nNavId;         // SM_PAGE_PLUGIN_BASE + idx, or -1
};

struct SM_SCHEDULE_DEFINE_ROW
{
    DWORD       dwDefineIdx;
    std::string strName;
    std::string strDescription;
};

struct SM_SCHEDULE_ENTRY_ROW
{
    DWORD       dwScheduleIdx;
    DWORD       dwDefineIdx;
    int         nType;
    int         nInterval;
    BYTE        byHour;
    BYTE        byMinute;
    BYTE        bySecond;
    int         nDuration;
    std::string strWindow;
    std::string strName;
    std::string strParam;
};

// Multi-page native Win32 Operations Workspace for OpenVSRO SMC (12 real pages).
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
    void SetPluginInventory(const std::vector<SM_PLUGIN_INFO_ROW>& vecPlugins);

    // Refreshes all visible tables, KPI cards, and badges from live g_ServerArchitecture.
    void RefreshLiveData();

    // Handles core management replies (0xB005..0xB012, 0xB201, 0xB202, 0xB205, 0xB308, 0x8004)
    // when no plugin consumed the message.
    bool HandleFallbackReply(CMsg* pMsg);
    // Handles massive management replies (0xB200 online user list) when no plugin consumed it.
    bool HandleFallbackMassiveReply(ServerFramework::CMassiveMsg* pMassive);

    // Trigger real telemetry polls (0x7005 Faculty Ping, 0x7009 Machine Status, 0x7012 Shard Service).
    void PollAllTelemetry();

private:
    void CreateControls();
    void LayoutControls(int nW, int nH);
    void UpdateControlVisibility();

    void PopulateServerList(HWND hList, const std::string& strFilter);
    void PopulateShardList();
    void PopulateMachineList();
    void PopulateTopologyList(const std::string& strFilter);
    void PopulateOnlineUsersList();
    void PopulatePluginsList();
    void PopulateSecurityList(const std::string& strFilter);
    void PopulateConfigList();
    void PopulateAuditList();
    void PopulateNoticeShards();
    void PopulateServerShardFilter();
    void PopulateEventShards();
    void PopulateEventDefinesList();
    void PopulateEventSchedulesList();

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
    void ActionBatchShardBodies(bool bStart);

    void ActionSelectedShardServiceType(BYTE byType);
    void ActionSelectedShardRename();
    void ActionSelectedShardMaxUser();

    void ActionQueryOnlineUsers();
    void ActionBanSelectedUser();
    void ActionLookupCharOnline();
    void ActionQueryEventDefines();
    void ActionQueryEventSchedules();
    void ActionDeleteSelectedSchedule();
    void ActionOpenSelectedPlugin();
    void ActionSaveServiceManagerCfg();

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
    HWND        m_hBtnSrvBatchStart;
    HWND        m_hBtnSrvBatchStop;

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

    // Topology & Cords page controls
    HWND        m_hTopoFilterEdit;
    HWND        m_hTopoList;

    // Online Users & Kick/Ban page controls (0x7200 / 0x7201 + 0x400A char lookup)
    HWND        m_hUserQueryEdit;
    HWND        m_hBtnUserQuery;
    HWND        m_hBtnUserBan;
    HWND        m_hUserCharEdit;
    HWND        m_hBtnUserCharCheck;
    HWND        m_hUserList;
    std::vector<SM_ONLINE_USER_ROW> m_vecOnlineUsers;

    // Events & Schedules page controls (0x4019 / 0x401A / 0x401B via 0x7203)
    HWND        m_hEvtShardCombo;
    HWND        m_hBtnEvtQueryDefs;
    HWND        m_hBtnEvtQueryScheds;
    HWND        m_hBtnEvtDeleteSched;
    HWND        m_hEvtDefList;
    HWND        m_hEvtSchedList;
    DWORD       m_dwEvtShardTime;
    std::vector<SM_SCHEDULE_DEFINE_ROW> m_vecEvtDefines;
    std::vector<SM_SCHEDULE_ENTRY_ROW>  m_vecEvtSchedules;

    // Plugin Manager page controls
    HWND        m_hPluginList;
    HWND        m_hBtnPluginOpen;
    std::vector<SM_PLUGIN_INFO_ROW> m_vecPluginInfo;

    // Broadcast Notice page controls
    HWND        m_hNoticeShardCombo;
    HWND        m_hNoticeTextEdit;
    HWND        m_hBtnNoticeSend;

    // Security & Permissions page controls
    HWND        m_hSecFilterEdit;
    HWND        m_hSecList;

    // Configuration Viewer & ServiceManager.cfg Editor page controls
    HWND        m_hCfgIpEdit;
    HWND        m_hCfgPortEdit;
    HWND        m_hCfgAutoStartChk;
    HWND        m_hBtnCfgSave;
    HWND        m_hCfgList;

    // Audit History page controls
    HWND        m_hAuditList;
    HWND        m_hBtnAuditExport;
    HWND        m_hBtnAuditClear;
};

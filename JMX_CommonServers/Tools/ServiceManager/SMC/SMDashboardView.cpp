#include "SMDashboardView.h"

#include <commctrl.h>
#include <sqltypes.h>
#include <cctype>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <vector>

#include "BSNet/Msg.h"
#include "Common/Framework/MassiveMsg.h"
#include "Tools/ServiceManager/Framework/SMCSetting.h"
#include "Tools/ServiceManager/Framework/SMLog.h"
#include "SMAuditLog.h"
#include "SMNet.h"
#include "SMTheme.h"
#include "ServerArchitecture.h"

using namespace SMCTheme;
using ServerFramework::CMassiveMsg;

extern sSMCSetting g_SMCSetting;

static const char s_szDashClass[] = "OpenVSRO_SMC_DashboardView";

// Verified native OpenVSRO SMC / GlobalManager / ShardManager opcodes
enum
{
    OP_FACULTY_REQ              = 0x7005,
    OP_LAUNCH_REQ               = 0x7006,
    OP_SHUTDOWN_REQ             = 0x7007,
    OP_SERVICE_REQ              = 0x7008,
    OP_MACHINE_STATUS_REQ       = 0x7009,
    OP_CHANGE_SHARD_DATA_REQ    = 0x7010,
    OP_SET_SHARD_SERVICE_REQ    = 0x7011,
    OP_QUERY_SHARD_SERVICE_REQ  = 0x7012,
    OP_QUERY_USER_REQ           = 0x7200,   // string wildcard (e.g. "*")
    OP_BAN_USER_REQ             = 0x7201,   // string userID (perm: ConcurrentUser_BAN)
    OP_REFRESH_ARTICLE_REQ      = 0x7202,
    OP_RELAY_SHARD_REQ          = 0x7203,
    OP_REFRESH_FRANCHISE_IP_REQ = 0x7205,
    OP_SHUTDOWN_SAVE_REQ        = 0x7308,
    OP_SHARD_NOTICE_REQ         = 0x4004,
    OP_SHARD_CHAR_JID_REQ       = 0x400A,
    OP_SHARD_SCHED_INIT_REQ     = 0x4019,
    OP_SHARD_SCHED_DEFINE_REQ   = 0x401A,
    OP_SHARD_SCHED_CHANGE_REQ   = 0x401B,

    OP_FACULTY_ACK              = 0xB005,
    OP_LAUNCH_ACK               = 0xB006,
    OP_SHUTDOWN_ACK             = 0xB007,
    OP_SERVICE_ACK              = 0xB008,
    OP_MACHINE_STATUS_ACK       = 0xB009,
    OP_CHANGE_SHARD_DATA_ACK    = 0xB010,
    OP_SET_SHARD_SERVICE_ACK    = 0xB011,
    OP_QUERY_SHARD_SERVICE_ACK  = 0xB012,
    OP_QUERY_USER_ACK           = 0xB200,   // massive
    OP_BAN_USER_ACK             = 0xB201,
    OP_REFRESH_ARTICLE_ACK      = 0xB202,
    OP_REFRESH_FRANCHISE_IP_ACK = 0xB205,
    OP_SHUTDOWN_SAVE_ACK        = 0xB308,
    OP_SHARD_NOTICE_ACK         = 0x8004,
    OP_SHARD_CHAR_JID_ACK       = 0x800A,   // massive via 0xB203
    OP_SHARD_SCHED_INIT_ACK     = 0x8019,   // massive via 0xB203
    OP_SHARD_SCHED_DEFINE_ACK   = 0x801A,   // massive via 0xB203
    OP_SHARD_SCHED_CHANGE_ACK   = 0x801B,   // massive via 0xB203

    SMC_CHAR_LOOKUP_TAG         = 0x53,     // Unique caller tag for SMC native 0x400A lookup
    SMC_SCHED_ROW_WIRE_BYTES    = 0x913,    // Exact SH_SCHEDULE_ROW wire size (AQScheduleJobs)
    SMC_SCHED_DEFINE_NAME_LEN   = 0x7C,
    SMC_SCHED_DEFINE_DESC_LEN   = 0x7D0,

    BODY_STATE_OFFLINE          = 0,
    BODY_STATE_STANDBY          = 4,
    BODY_STATE_RUNNING          = SM_BODY_STATE_RUNNING,
    BODY_STATE_CLOSED           = 6,
};

enum
{
    IDC_DASH_LIST               = 6001,
    IDC_DASH_PING_ALL           = 6002,
    IDC_DASH_POLL_MACHINES      = 6003,
    IDC_DASH_QUERY_SHARDS       = 6004,
    IDC_DASH_REFRESH_ART        = 6005,
    IDC_DASH_REFRESH_IP         = 6006,

    IDC_SRV_SHARD_COMBO         = 6100,
    IDC_SRV_FILTER              = 6101,
    IDC_SRV_LIST                = 6102,
    IDC_SRV_START               = 6103,
    IDC_SRV_STOP                = 6104,
    IDC_SRV_SAVESTOP            = 6105,
    IDC_SRV_INSVC               = 6106,
    IDC_SRV_OUTSVC              = 6107,
    IDC_SRV_PING                = 6108,
    IDC_SRV_BATCH_START         = 6109,
    IDC_SRV_BATCH_STOP          = 6110,

    IDC_SHARD_LIST              = 6201,
    IDC_SHARD_OPERATING         = 6202,
    IDC_SHARD_EXAMINE           = 6203,
    IDC_SHARD_HIDDEN            = 6204,
    IDC_SHARD_NAME_EDIT         = 6205,
    IDC_SHARD_APPLY_NAME        = 6206,
    IDC_SHARD_MAX_EDIT          = 6207,
    IDC_SHARD_APPLY_MAX         = 6208,

    IDC_MACH_LIST               = 6301,
    IDC_MACH_POLL               = 6302,

    IDC_NOTICE_SHARD_COMBO      = 6401,
    IDC_NOTICE_TEXT_EDIT        = 6402,
    IDC_NOTICE_SEND_BTN         = 6403,

    IDC_SEC_FILTER              = 6501,
    IDC_SEC_LIST                = 6502,

    IDC_CFG_LIST                = 6601,
    IDC_CFG_IP_EDIT             = 6602,
    IDC_CFG_PORT_EDIT           = 6603,
    IDC_CFG_AUTOSTART_CHK       = 6604,
    IDC_CFG_SAVE_BTN            = 6605,

    IDC_AUDIT_LIST              = 6701,
    IDC_AUDIT_EXPORT            = 6702,
    IDC_AUDIT_CLEAR             = 6703,

    IDC_TOPO_FILTER             = 6801,
    IDC_TOPO_LIST               = 6802,

    IDC_USER_QUERY_EDIT         = 6901,
    IDC_USER_QUERY_BTN          = 6902,
    IDC_USER_BAN_BTN            = 6903,
    IDC_USER_LIST               = 6904,
    IDC_USER_CHAR_EDIT          = 6905,
    IDC_USER_CHAR_BTN           = 6906,

    IDC_PLUGIN_LIST             = 7001,
    IDC_PLUGIN_OPEN_BTN         = 7002,

    IDC_EVT_SHARD_COMBO         = 7101,
    IDC_EVT_QUERY_DEFS_BTN      = 7102,
    IDC_EVT_QUERY_SCHEDS_BTN    = 7103,
    IDC_EVT_DEL_SCHED_BTN       = 7104,
    IDC_EVT_DEF_LIST            = 7105,
    IDC_EVT_SCHED_LIST          = 7106,
};

static const char* ScheduleTypeToName(int nType)
{
    switch (nType)
    {
    case 1:  return "Every Days";
    case 2:  return "Some Days";
    case 3:  return "Every Weeks";
    case 4:  return "Some Weeks";
    case 5:  return "Every Months (DOW)";
    case 6:  return "Every Months (Date)";
    case 7:  return "Some Months (DOW)";
    case 8:  return "Some Months (Date)";
    case 9:  return "Repeat Sometime";
    case 10: return "Once Date";
    default: return "Custom";
    }
}

static bool MatchFilterNoCase(const std::string& strText, const std::string& strNeedle)
{
    if (strNeedle.empty())
        return true;
    std::string a = strText;
    std::string b = strNeedle;
    for (size_t i = 0; i < a.size(); ++i) a[i] = (char)tolower((unsigned char)a[i]);
    for (size_t i = 0; i < b.size(); ++i) b[i] = (char)tolower((unsigned char)b[i]);
    return a.find(b) != std::string::npos;
}

static void ReadMassiveStdString(CMassiveMsg* pMassive, std::string& strOut)
{
    WORD wLen = 0;
    pMassive->Read(&wLen, 2);
    strOut.clear();
    if (wLen == 0)
        return;
    std::vector<char> buf((size_t)wLen + 1, 0);
    pMassive->Read(&buf[0], wLen);
    strOut.assign(&buf[0], wLen);
}

static const char* BodyStateToText(int nState)
{
    switch (nState)
    {
    case 0: return "Offline";
    case 1: return "Starting";
    case 2: return "Certifying";
    case 3: return "InitData";
    case 4: return "Standby";
    case 5: return "Running";
    case 6: return "Closed";
    default: return "Unknown";
    }
}

static const char* CordStatusToText(DWORD dwStatus)
{
    if (dwStatus == 0 || dwStatus == SM_CORD_STATUS_DOWN)
        return "Down";
    return "Connected";
}

static const char* ShardServiceTypeToText(BYTE byType)
{
    switch (byType)
    {
    case SM_SHARD_SERVICE_OPERATING: return "Operating";
    case SM_SHARD_SERVICE_EXAMINE:   return "Examine";
    case SM_SHARD_SERVICE_HIDDEN:    return "Hidden";
    default:                         return "Unknown";
    }
}

static void FormatIPv4(DWORD dwIP, char* pszOut, size_t cbOut)
{
    sprintf_s(pszOut, cbOut, "%u.%u.%u.%u",
              (unsigned)(dwIP & 0xFF),
              (unsigned)((dwIP >> 8) & 0xFF),
              (unsigned)((dwIP >> 16) & 0xFF),
              (unsigned)((dwIP >> 24) & 0xFF));
}

static void InsertLvCol(HWND hList, int nIdx, const char* pszTitle, int nWidth)
{
    LVCOLUMNA col;
    memset(&col, 0, sizeof(col));
    col.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_FMT;
    col.fmt = LVCFMT_LEFT;
    col.cx = nWidth;
    col.pszText = (LPSTR)pszTitle;
    SendMessageA(hList, LVM_INSERTCOLUMNA, nIdx, (LPARAM)&col);
}

static int InsertLvRow(HWND hList, int nRow, const char* pszCol0, LPARAM lParam)
{
    LVITEMA item;
    memset(&item, 0, sizeof(item));
    item.mask = LVIF_TEXT | LVIF_PARAM;
    item.iItem = nRow;
    item.iSubItem = 0;
    item.pszText = (LPSTR)(pszCol0 ? pszCol0 : "");
    item.lParam = lParam;
    return (int)SendMessageA(hList, LVM_INSERTITEMA, 0, (LPARAM)&item);
}

static void SetLvSubItem(HWND hList, int nRow, int nSub, const char* pszText)
{
    LVITEMA item;
    memset(&item, 0, sizeof(item));
    item.mask = LVIF_TEXT;
    item.iItem = nRow;
    item.iSubItem = nSub;
    item.pszText = (LPSTR)(pszText ? pszText : "");
    SendMessageA(hList, LVM_SETITEMA, 0, (LPARAM)&item);
}

static HWND MakeButton(HWND hParent, HINSTANCE hInst, int nId, const char* pszText)
{
    HWND hBtn = CreateWindowExA(0, "BUTTON", pszText,
                                WS_CHILD | BS_PUSHBUTTON | WS_TABSTOP,
                                0, 0, 110, 28, hParent, (HMENU)(INT_PTR)nId, hInst, NULL);
    SendMessageA(hBtn, WM_SETFONT, (WPARAM)g_SMTheme.m_hFontBody, TRUE);
    return hBtn;
}

static HWND MakeListView(HWND hParent, HINSTANCE hInst, int nId)
{
    HWND hList = CreateWindowExA(WS_EX_CLIENTEDGE, WC_LISTVIEWA, "",
                                 WS_CHILD | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
                                 0, 0, 100, 100, hParent, (HMENU)(INT_PTR)nId, hInst, NULL);
    StyleDarkListView(hList);
    return hList;
}

CSMDashboardView::CSMDashboardView()
    : m_hWnd(NULL),
      m_hParent(NULL),
      m_hInstance(NULL),
      m_nPage(SM_PAGE_DASHBOARD),
      m_wShardFilter(0),
      m_hDashList(NULL),
      m_hBtnDashPingAll(NULL),
      m_hBtnDashPollMachines(NULL),
      m_hBtnDashQueryShards(NULL),
      m_hBtnDashRefreshArt(NULL),
      m_hBtnDashRefreshIP(NULL),
      m_hSrvShardCombo(NULL),
      m_hSrvFilterEdit(NULL),
      m_hSrvList(NULL),
      m_hBtnSrvStart(NULL),
      m_hBtnSrvStop(NULL),
      m_hBtnSrvSaveStop(NULL),
      m_hBtnSrvInSvc(NULL),
      m_hBtnSrvOutSvc(NULL),
      m_hBtnSrvPing(NULL),
      m_hBtnSrvBatchStart(NULL),
      m_hBtnSrvBatchStop(NULL),
      m_hShardList(NULL),
      m_hBtnShardOperating(NULL),
      m_hBtnShardExamine(NULL),
      m_hBtnShardHidden(NULL),
      m_hEditShardName(NULL),
      m_hBtnShardApplyName(NULL),
      m_hEditShardMaxUser(NULL),
      m_hBtnShardApplyMax(NULL),
      m_hMachList(NULL),
      m_hBtnMachPoll(NULL),
      m_hTopoFilterEdit(NULL),
      m_hTopoList(NULL),
      m_hUserQueryEdit(NULL),
      m_hBtnUserQuery(NULL),
      m_hBtnUserBan(NULL),
      m_hUserCharEdit(NULL),
      m_hBtnUserCharCheck(NULL),
      m_hUserList(NULL),
      m_hEvtShardCombo(NULL),
      m_hBtnEvtQueryDefs(NULL),
      m_hBtnEvtQueryScheds(NULL),
      m_hBtnEvtDeleteSched(NULL),
      m_hEvtDefList(NULL),
      m_hEvtSchedList(NULL),
      m_dwEvtShardTime(0),
      m_hPluginList(NULL),
      m_hBtnPluginOpen(NULL),
      m_hNoticeShardCombo(NULL),
      m_hNoticeTextEdit(NULL),
      m_hBtnNoticeSend(NULL),
      m_hSecFilterEdit(NULL),
      m_hSecList(NULL),
      m_hCfgIpEdit(NULL),
      m_hCfgPortEdit(NULL),
      m_hCfgAutoStartChk(NULL),
      m_hBtnCfgSave(NULL),
      m_hCfgList(NULL),
      m_hAuditList(NULL),
      m_hBtnAuditExport(NULL),
      m_hBtnAuditClear(NULL)
{
}

CSMDashboardView::~CSMDashboardView()
{
    Destroy();
}

bool CSMDashboardView::Create(HWND hParent, HINSTANCE hInstance, RECT rc)
{
    m_hParent = hParent;
    m_hInstance = hInstance;

    WNDCLASSA wc;
    memset(&wc, 0, sizeof(wc));
    if (!GetClassInfoA(hInstance, s_szDashClass, &wc))
    {
        wc.style = CS_HREDRAW | CS_VREDRAW;
        wc.lpfnWndProc = CSMDashboardView::WndProc;
        wc.hInstance = hInstance;
        wc.hCursor = LoadCursorA(NULL, IDC_ARROW);
        wc.hbrBackground = NULL;
        wc.lpszClassName = s_szDashClass;
        if (!RegisterClassA(&wc))
            return false;
    }

    m_hWnd = CreateWindowExA(0, s_szDashClass, "",
                             WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN,
                             rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top,
                             hParent, NULL, hInstance, this);
    if (!m_hWnd)
        return false;

    CreateControls();
    UpdateControlVisibility();
    LayoutControls(rc.right - rc.left, rc.bottom - rc.top);
    RefreshLiveData();
    return true;
}

void CSMDashboardView::Destroy()
{
    if (IsWindow(m_hWnd))
        DestroyWindow(m_hWnd);
    m_hWnd = NULL;
}

void CSMDashboardView::CreateControls()
{
    // --- Page 0: Dashboard ---
    m_hBtnDashPingAll      = MakeButton(m_hWnd, m_hInstance, IDC_DASH_PING_ALL,      "Ping All (0x7005)");
    m_hBtnDashPollMachines = MakeButton(m_hWnd, m_hInstance, IDC_DASH_POLL_MACHINES, "Poll Machines (0x7009)");
    m_hBtnDashQueryShards  = MakeButton(m_hWnd, m_hInstance, IDC_DASH_QUERY_SHARDS,  "Query Shards (0x7012)");
    m_hBtnDashRefreshArt   = MakeButton(m_hWnd, m_hInstance, IDC_DASH_REFRESH_ART,   "Refresh Notices");
    m_hBtnDashRefreshIP    = MakeButton(m_hWnd, m_hInstance, IDC_DASH_REFRESH_IP,    "Refresh Franchise IP");

    m_hDashList = MakeListView(m_hWnd, m_hInstance, IDC_DASH_LIST);
    InsertLvCol(m_hDashList, 0, "Body ID",     70);
    InsertLvCol(m_hDashList, 1, "Module",     145);
    InsertLvCol(m_hDashList, 2, "Shard",      120);
    InsertLvCol(m_hDashList, 3, "Machine",    120);
    InsertLvCol(m_hDashList, 4, "Port",        65);
    InsertLvCol(m_hDashList, 5, "State",       85);
    InsertLvCol(m_hDashList, 6, "Cords Up/Dn", 95);
    InsertLvCol(m_hDashList, 7, "Latency",     95);

    // --- Page 1: Server Processes ---
    m_hSrvShardCombo = CreateWindowExA(0, "COMBOBOX", "",
                                       WS_CHILD | CBS_DROPDOWNLIST | WS_VSCROLL | WS_TABSTOP,
                                       0, 0, 150, 220, m_hWnd, (HMENU)(INT_PTR)IDC_SRV_SHARD_COMBO, m_hInstance, NULL);
    SendMessageA(m_hSrvShardCombo, WM_SETFONT, (WPARAM)g_SMTheme.m_hFontBody, TRUE);

    m_hSrvFilterEdit = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "",
                                       WS_CHILD | ES_AUTOHSCROLL,
                                       0, 0, 220, 26, m_hWnd, (HMENU)(INT_PTR)IDC_SRV_FILTER, m_hInstance, NULL);
    SendMessageA(m_hSrvFilterEdit, WM_SETFONT, (WPARAM)g_SMTheme.m_hFontBody, TRUE);
    SendMessageA(m_hSrvFilterEdit, 0x1501, FALSE, (LPARAM)L"Filter servers by module, machine, shard...");

    m_hBtnSrvStart    = MakeButton(m_hWnd, m_hInstance, IDC_SRV_START,    "Launch (0x7006)");
    m_hBtnSrvStop     = MakeButton(m_hWnd, m_hInstance, IDC_SRV_STOP,     "Stop (0x7007)");
    m_hBtnSrvSaveStop = MakeButton(m_hWnd, m_hInstance, IDC_SRV_SAVESTOP, "Save & Stop GS");
    m_hBtnSrvInSvc      = MakeButton(m_hWnd, m_hInstance, IDC_SRV_INSVC,       "In-Service");
    m_hBtnSrvOutSvc     = MakeButton(m_hWnd, m_hInstance, IDC_SRV_OUTSVC,      "Out-of-Service");
    m_hBtnSrvPing       = MakeButton(m_hWnd, m_hInstance, IDC_SRV_PING,        "Ping");
    m_hBtnSrvBatchStart = MakeButton(m_hWnd, m_hInstance, IDC_SRV_BATCH_START, "Start Shard");
    m_hBtnSrvBatchStop  = MakeButton(m_hWnd, m_hInstance, IDC_SRV_BATCH_STOP,  "Stop Shard");

    m_hSrvList = MakeListView(m_hWnd, m_hInstance, IDC_SRV_LIST);
    InsertLvCol(m_hSrvList, 0, "Body ID",     70);
    InsertLvCol(m_hSrvList, 1, "Module",     150);
    InsertLvCol(m_hSrvList, 2, "Shard",      120);
    InsertLvCol(m_hSrvList, 3, "Machine",    120);
    InsertLvCol(m_hSrvList, 4, "Port",        65);
    InsertLvCol(m_hSrvList, 5, "State",       85);
    InsertLvCol(m_hSrvList, 6, "Cords Up/Dn", 95);
    InsertLvCol(m_hSrvList, 7, "Latency",     95);

    // --- Page 2: Shards & Live Config ---
    m_hShardList = MakeListView(m_hWnd, m_hInstance, IDC_SHARD_LIST);
    InsertLvCol(m_hShardList, 0, "Shard ID",     75);
    InsertLvCol(m_hShardList, 1, "Shard Name",  155);
    InsertLvCol(m_hShardList, 2, "Online Users", 95);
    InsertLvCol(m_hShardList, 3, "MaxUser",      85);
    InsertLvCol(m_hShardList, 4, "Service Mode",105);
    InsertLvCol(m_hShardList, 5, "All Running",  95);
    InsertLvCol(m_hShardList, 6, "Manager Body",100);
    InsertLvCol(m_hShardList, 7, "Farm ID",      70);

    m_hBtnShardOperating = MakeButton(m_hWnd, m_hInstance, IDC_SHARD_OPERATING, "Set Operating");
    m_hBtnShardExamine   = MakeButton(m_hWnd, m_hInstance, IDC_SHARD_EXAMINE,   "Set Examine");
    m_hBtnShardHidden    = MakeButton(m_hWnd, m_hInstance, IDC_SHARD_HIDDEN,    "Set Hidden");

    m_hEditShardName = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "",
                                       WS_CHILD | ES_AUTOHSCROLL,
                                       0, 0, 150, 26, m_hWnd, (HMENU)(INT_PTR)IDC_SHARD_NAME_EDIT, m_hInstance, NULL);
    SendMessageA(m_hEditShardName, WM_SETFONT, (WPARAM)g_SMTheme.m_hFontBody, TRUE);
    SendMessageA(m_hEditShardName, 0x1501, FALSE, (LPARAM)L"New shard name (<=16)");
    m_hBtnShardApplyName = MakeButton(m_hWnd, m_hInstance, IDC_SHARD_APPLY_NAME, "Rename Shard");

    m_hEditShardMaxUser = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "",
                                          WS_CHILD | ES_AUTOHSCROLL | ES_NUMBER,
                                          0, 0, 100, 26, m_hWnd, (HMENU)(INT_PTR)IDC_SHARD_MAX_EDIT, m_hInstance, NULL);
    SendMessageA(m_hEditShardMaxUser, WM_SETFONT, (WPARAM)g_SMTheme.m_hFontBody, TRUE);
    SendMessageA(m_hEditShardMaxUser, 0x1501, FALSE, (LPARAM)L"MaxUser");
    m_hBtnShardApplyMax = MakeButton(m_hWnd, m_hInstance, IDC_SHARD_APPLY_MAX, "Set MaxUser");

    // --- Page 3: Machines Telemetry ---
    m_hBtnMachPoll = MakeButton(m_hWnd, m_hInstance, IDC_MACH_POLL, "Poll All Machines (0x7009)");
    m_hMachList = MakeListView(m_hWnd, m_hInstance, IDC_MACH_LIST);
    InsertLvCol(m_hMachList, 0, "Machine ID",  80);
    InsertLvCol(m_hMachList, 1, "Name",       135);
    InsertLvCol(m_hMachList, 2, "Public IP",  115);
    InsertLvCol(m_hMachList, 3, "Private IP", 115);
    InsertLvCol(m_hMachList, 4, "MM Body",     70);
    InsertLvCol(m_hMachList, 5, "MM State",    85);
    InsertLvCol(m_hMachList, 6, "PDH Metrics (adw[0..3])", 220);

    // --- Page 4: Broadcast Notice ---
    m_hNoticeShardCombo = CreateWindowExA(0, "COMBOBOX", "",
                                          WS_CHILD | CBS_DROPDOWNLIST | WS_VSCROLL | WS_TABSTOP,
                                          0, 0, 240, 220, m_hWnd, (HMENU)(INT_PTR)IDC_NOTICE_SHARD_COMBO, m_hInstance, NULL);
    SendMessageA(m_hNoticeShardCombo, WM_SETFONT, (WPARAM)g_SMTheme.m_hFontBody, TRUE);

    m_hNoticeTextEdit = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "",
                                        WS_CHILD | ES_MULTILINE | ES_AUTOVSCROLL | WS_VSCROLL | WS_TABSTOP,
                                        0, 0, 500, 120, m_hWnd, (HMENU)(INT_PTR)IDC_NOTICE_TEXT_EDIT, m_hInstance, NULL);
    SendMessageA(m_hNoticeTextEdit, WM_SETFONT, (WPARAM)g_SMTheme.m_hFontBody, TRUE);

    m_hBtnNoticeSend = MakeButton(m_hWnd, m_hInstance, IDC_NOTICE_SEND_BTN, "Send Live In-Game Notice (0x4004)");

    // --- Page 5: Security & Permissions ---
    m_hSecFilterEdit = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "",
                                       WS_CHILD | ES_AUTOHSCROLL,
                                       0, 0, 260, 26, m_hWnd, (HMENU)(INT_PTR)IDC_SEC_FILTER, m_hInstance, NULL);
    SendMessageA(m_hSecFilterEdit, WM_SETFONT, (WPARAM)g_SMTheme.m_hFontBody, TRUE);
    SendMessageA(m_hSecFilterEdit, 0x1501, FALSE, (LPARAM)L"Search security descriptions...");

    m_hSecList = MakeListView(m_hWnd, m_hInstance, IDC_SEC_LIST);
    InsertLvCol(m_hSecList, 0, "Desc ID",      70);
    InsertLvCol(m_hSecList, 1, "Permission Key", 230);
    InsertLvCol(m_hSecList, 2, "Status",       95);
    InsertLvCol(m_hSecList, 3, "Description", 360);

    // --- Page 6: Configuration Viewer ---
    // --- Page 6: ServiceManager.cfg Inspector & Safe Editor ---
    m_hCfgIpEdit = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT",
                                   g_SMCSetting.szDivisionManagerIP,
                                   WS_CHILD | ES_AUTOHSCROLL,
                                   0, 0, 175, 26, m_hWnd, (HMENU)(INT_PTR)IDC_CFG_IP_EDIT, m_hInstance, NULL);
    SendMessageA(m_hCfgIpEdit, WM_SETFONT, (WPARAM)g_SMTheme.m_hFontBody, TRUE);
    SendMessageA(m_hCfgIpEdit, 0x1501, FALSE, (LPARAM)L"DivisionManager IP");

    char szPortInit[16];
    sprintf_s(szPortInit, sizeof(szPortInit), "%u", (unsigned)g_SMCSetting.wDivisionManagerPort);
    m_hCfgPortEdit = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", szPortInit,
                                     WS_CHILD | ES_AUTOHSCROLL | ES_NUMBER,
                                     0, 0, 75, 26, m_hWnd, (HMENU)(INT_PTR)IDC_CFG_PORT_EDIT, m_hInstance, NULL);
    SendMessageA(m_hCfgPortEdit, WM_SETFONT, (WPARAM)g_SMTheme.m_hFontBody, TRUE);
    SendMessageA(m_hCfgPortEdit, 0x1501, FALSE, (LPARAM)L"Port");

    m_hCfgAutoStartChk = CreateWindowExA(0, "BUTTON", "ApplyAutoStartService",
                                         WS_CHILD | BS_AUTOCHECKBOX,
                                         0, 0, 165, 26, m_hWnd, (HMENU)(INT_PTR)IDC_CFG_AUTOSTART_CHK, m_hInstance, NULL);
    SendMessageA(m_hCfgAutoStartChk, WM_SETFONT, (WPARAM)g_SMTheme.m_hFontBody, TRUE);
    SendMessageA(m_hCfgAutoStartChk, BM_SETCHECK,
                 g_SMCSetting.bApplyAutoStartService ? BST_CHECKED : BST_UNCHECKED, 0);

    m_hBtnCfgSave = MakeButton(m_hWnd, m_hInstance, IDC_CFG_SAVE_BTN, "Save ServiceManager.cfg");

    m_hCfgList = MakeListView(m_hWnd, m_hInstance, IDC_CFG_LIST);
    InsertLvCol(m_hCfgList, 0, "Section",     150);
    InsertLvCol(m_hCfgList, 1, "Key",         210);
    InsertLvCol(m_hCfgList, 2, "Value",       360);
    InsertLvCol(m_hCfgList, 3, "Mutability",  130);

    // --- Page 7: Audit History ---
    m_hBtnAuditExport = MakeButton(m_hWnd, m_hInstance, IDC_AUDIT_EXPORT, "Export TSV");
    m_hBtnAuditClear  = MakeButton(m_hWnd, m_hInstance, IDC_AUDIT_CLEAR,  "Clear History");
    m_hAuditList = MakeListView(m_hWnd, m_hInstance, IDC_AUDIT_LIST);
    InsertLvCol(m_hAuditList, 0, "Timestamp", 135);
    InsertLvCol(m_hAuditList, 1, "Operator",   95);
    InsertLvCol(m_hAuditList, 2, "Module",    105);
    InsertLvCol(m_hAuditList, 3, "Action",    135);
    InsertLvCol(m_hAuditList, 4, "Target",    120);
    InsertLvCol(m_hAuditList, 5, "Opcode",     70);
    InsertLvCol(m_hAuditList, 6, "Result",     95);
    InsertLvCol(m_hAuditList, 7, "Details",   220);

    // --- Page 8: Topology & Inter-Server Cords ---
    m_hTopoFilterEdit = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "",
                                        WS_CHILD | ES_AUTOHSCROLL,
                                        0, 0, 260, 26, m_hWnd, (HMENU)(INT_PTR)IDC_TOPO_FILTER, m_hInstance, NULL);
    SendMessageA(m_hTopoFilterEdit, WM_SETFONT, (WPARAM)g_SMTheme.m_hFontBody, TRUE);
    SendMessageA(m_hTopoFilterEdit, 0x1501, FALSE, (LPARAM)L"Filter cords by module, status, or body ID...");

    m_hTopoList = MakeListView(m_hWnd, m_hInstance, IDC_TOPO_LIST);
    InsertLvCol(m_hTopoList, 0, "Cord ID",      75);
    InsertLvCol(m_hTopoList, 1, "From Body",   200);
    InsertLvCol(m_hTopoList, 2, "To Body",     200);
    InsertLvCol(m_hTopoList, 3, "Link Type",    90);
    InsertLvCol(m_hTopoList, 4, "Status",       95);
    InsertLvCol(m_hTopoList, 5, "Session ID",   95);

    // --- Page 9: Online Users & Kick/Ban (0x7200 / 0x7201) ---
    m_hUserQueryEdit = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "*",
                                       WS_CHILD | ES_AUTOHSCROLL,
                                       0, 0, 240, 26, m_hWnd, (HMENU)(INT_PTR)IDC_USER_QUERY_EDIT, m_hInstance, NULL);
    SendMessageA(m_hUserQueryEdit, WM_SETFONT, (WPARAM)g_SMTheme.m_hFontBody, TRUE);
    SendMessageA(m_hUserQueryEdit, 0x1501, FALSE, (LPARAM)L"UserID pattern (e.g. * or player)");

    m_hBtnUserQuery = MakeButton(m_hWnd, m_hInstance, IDC_USER_QUERY_BTN, "Query Online (0x7200)");
    m_hBtnUserBan   = MakeButton(m_hWnd, m_hInstance, IDC_USER_BAN_BTN,   "Kick / Ban User (0x7201)");

    m_hUserCharEdit = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "",
                                      WS_CHILD | ES_AUTOHSCROLL,
                                      0, 0, 175, 26, m_hWnd, (HMENU)(INT_PTR)IDC_USER_CHAR_EDIT, m_hInstance, NULL);
    SendMessageA(m_hUserCharEdit, WM_SETFONT, (WPARAM)g_SMTheme.m_hFontBody, TRUE);
    SendMessageA(m_hUserCharEdit, 0x1501, FALSE, (LPARAM)L"CharName online check...");
    m_hBtnUserCharCheck = MakeButton(m_hWnd, m_hInstance, IDC_USER_CHAR_BTN, "Find Char (0x400A)");

    m_hUserList = MakeListView(m_hWnd, m_hInstance, IDC_USER_LIST);
    InsertLvCol(m_hUserList, 0, "JID",          80);
    InsertLvCol(m_hUserList, 1, "Account ID",  160);
    InsertLvCol(m_hUserList, 2, "Shard",       140);
    InsertLvCol(m_hUserList, 3, "IP Address",  125);
    InsertLvCol(m_hUserList, 4, "Content ID",   85);
    InsertLvCol(m_hUserList, 5, "Login Time",  165);

    // --- Page 10: Plugin Manager ---
    m_hBtnPluginOpen = MakeButton(m_hWnd, m_hInstance, IDC_PLUGIN_OPEN_BTN, "Open Selected Plugin");
    m_hPluginList = MakeListView(m_hWnd, m_hInstance, IDC_PLUGIN_LIST);
    InsertLvCol(m_hPluginList, 0, "Plugin DLL",      185);
    InsertLvCol(m_hPluginList, 1, "Tab Name",        165);
    InsertLvCol(m_hPluginList, 2, "Permission Key",  225);
    InsertLvCol(m_hPluginList, 3, "Load Status",     110);

    // --- Page 11: Events & Schedules (0x4019 / 0x401A / 0x401B via 0x7203) ---
    m_hEvtShardCombo = CreateWindowExA(0, "COMBOBOX", "",
                                       WS_CHILD | CBS_DROPDOWNLIST | WS_VSCROLL,
                                       0, 0, 210, 220, m_hWnd, (HMENU)(INT_PTR)IDC_EVT_SHARD_COMBO, m_hInstance, NULL);
    SendMessageA(m_hEvtShardCombo, WM_SETFONT, (WPARAM)g_SMTheme.m_hFontBody, TRUE);
    m_hBtnEvtQueryDefs   = MakeButton(m_hWnd, m_hInstance, IDC_EVT_QUERY_DEFS_BTN,   "Load Event Defines (0x4019)");
    m_hBtnEvtQueryScheds = MakeButton(m_hWnd, m_hInstance, IDC_EVT_QUERY_SCHEDS_BTN, "Load Schedules (0x401A)");
    m_hBtnEvtDeleteSched = MakeButton(m_hWnd, m_hInstance, IDC_EVT_DEL_SCHED_BTN,    "Delete Schedule (0x401B)");

    m_hEvtDefList = MakeListView(m_hWnd, m_hInstance, IDC_EVT_DEF_LIST);
    InsertLvCol(m_hEvtDefList, 0, "Define ID",     75);
    InsertLvCol(m_hEvtDefList, 1, "Event Define", 210);
    InsertLvCol(m_hEvtDefList, 2, "Description",  420);

    m_hEvtSchedList = MakeListView(m_hWnd, m_hInstance, IDC_EVT_SCHED_LIST);
    InsertLvCol(m_hEvtSchedList, 0, "Sched ID",    70);
    InsertLvCol(m_hEvtSchedList, 1, "Type",       140);
    InsertLvCol(m_hEvtSchedList, 2, "Valid Window", 180);
    InsertLvCol(m_hEvtSchedList, 3, "Start / Dur", 130);
    InsertLvCol(m_hEvtSchedList, 4, "Param",      150);
    InsertLvCol(m_hEvtSchedList, 5, "Description", 220);
}

void CSMDashboardView::SetActivePage(int nPage)
{
    m_nPage = nPage;
    UpdateControlVisibility();
    RECT rc;
    GetClientRect(m_hWnd, &rc);
    LayoutControls(rc.right - rc.left, rc.bottom - rc.top);
    RefreshLiveData();
    InvalidateRect(m_hWnd, NULL, FALSE);
}

void CSMDashboardView::SetSelectedShardFilter(WORD wShardID)
{
    m_wShardFilter = wShardID;
    RefreshLiveData();
}

void CSMDashboardView::SetPluginInventory(const std::vector<SM_PLUGIN_INFO_ROW>& vecPlugins)
{
    m_vecPluginInfo = vecPlugins;
    if (m_nPage == SM_PAGE_PLUGINS)
        PopulatePluginsList();
}

void CSMDashboardView::UpdateControlVisibility()
{
    auto show = [](HWND h, bool b)
    {
        if (IsWindow(h))
            ShowWindow(h, b ? SW_SHOW : SW_HIDE);
    };

    bool p0 = (m_nPage == SM_PAGE_DASHBOARD);
    show(m_hDashList, p0);
    show(m_hBtnDashPingAll, p0);
    show(m_hBtnDashPollMachines, p0);
    show(m_hBtnDashQueryShards, p0);
    show(m_hBtnDashRefreshArt, p0);
    show(m_hBtnDashRefreshIP, p0);

    bool p1 = (m_nPage == SM_PAGE_SERVERS);
    show(m_hSrvShardCombo, p1);
    show(m_hSrvFilterEdit, p1);
    show(m_hSrvList, p1);
    show(m_hBtnSrvStart, p1);
    show(m_hBtnSrvStop, p1);
    show(m_hBtnSrvSaveStop, p1);
    show(m_hBtnSrvInSvc, p1);
    show(m_hBtnSrvOutSvc, p1);
    show(m_hBtnSrvPing, p1);
    show(m_hBtnSrvBatchStart, p1);
    show(m_hBtnSrvBatchStop, p1);

    bool p2 = (m_nPage == SM_PAGE_SHARDS);
    show(m_hShardList, p2);
    show(m_hBtnShardOperating, p2);
    show(m_hBtnShardExamine, p2);
    show(m_hBtnShardHidden, p2);
    show(m_hEditShardName, p2);
    show(m_hBtnShardApplyName, p2);
    show(m_hEditShardMaxUser, p2);
    show(m_hBtnShardApplyMax, p2);

    bool p3 = (m_nPage == SM_PAGE_MACHINES);
    show(m_hMachList, p3);
    show(m_hBtnMachPoll, p3);

    bool p4 = (m_nPage == SM_PAGE_NOTICE);
    show(m_hNoticeShardCombo, p4);
    show(m_hNoticeTextEdit, p4);
    show(m_hBtnNoticeSend, p4);

    bool p5 = (m_nPage == SM_PAGE_SECURITY);
    show(m_hSecFilterEdit, p5);
    show(m_hSecList, p5);

    bool p6 = (m_nPage == SM_PAGE_CONFIG);
    show(m_hCfgIpEdit, p6);
    show(m_hCfgPortEdit, p6);
    show(m_hCfgAutoStartChk, p6);
    show(m_hBtnCfgSave, p6);
    show(m_hCfgList, p6);

    bool p7 = (m_nPage == SM_PAGE_AUDIT);
    show(m_hAuditList, p7);
    show(m_hBtnAuditExport, p7);
    show(m_hBtnAuditClear, p7);

    bool p8 = (m_nPage == SM_PAGE_TOPOLOGY);
    show(m_hTopoFilterEdit, p8);
    show(m_hTopoList, p8);

    bool p9 = (m_nPage == SM_PAGE_USERS);
    show(m_hUserQueryEdit, p9);
    show(m_hBtnUserQuery, p9);
    show(m_hBtnUserBan, p9);
    show(m_hUserCharEdit, p9);
    show(m_hBtnUserCharCheck, p9);
    show(m_hUserList, p9);

    bool p10 = (m_nPage == SM_PAGE_PLUGINS);
    show(m_hPluginList, p10);
    show(m_hBtnPluginOpen, p10);

    bool p11 = (m_nPage == SM_PAGE_EVENTS);
    show(m_hEvtShardCombo, p11);
    show(m_hBtnEvtQueryDefs, p11);
    show(m_hBtnEvtQueryScheds, p11);
    show(m_hBtnEvtDeleteSched, p11);
    show(m_hEvtDefList, p11);
    show(m_hEvtSchedList, p11);
}

void CSMDashboardView::LayoutControls(int nW, int nH)
{
    if (nW <= 40 || nH <= 40)
        return;

    const int pad = 16;
    const int contentW = nW - pad * 2;

    if (m_nPage == SM_PAGE_DASHBOARD)
    {
        int nBtnY = 162;
        MoveWindow(m_hBtnDashPingAll,      pad,       nBtnY, 125, 28, TRUE);
        MoveWindow(m_hBtnDashPollMachines, pad + 133, nBtnY, 150, 28, TRUE);
        MoveWindow(m_hBtnDashQueryShards,  pad + 291, nBtnY, 145, 28, TRUE);
        MoveWindow(m_hBtnDashRefreshArt,   pad + 444, nBtnY, 120, 28, TRUE);
        MoveWindow(m_hBtnDashRefreshIP,    pad + 572, nBtnY, 140, 28, TRUE);

        int nListY = 202;
        MoveWindow(m_hDashList, pad, nListY, contentW, (nH - nListY - pad > 40) ? nH - nListY - pad : 40, TRUE);
    }
    else if (m_nPage == SM_PAGE_SERVERS)
    {
        MoveWindow(m_hSrvShardCombo, pad, 56, 138, 220, TRUE);
        MoveWindow(m_hSrvFilterEdit, pad + 144, 56, 165, 26, TRUE);
        int bx = pad + 315;
        MoveWindow(m_hBtnSrvStart,      bx,       55,  96, 28, TRUE);
        MoveWindow(m_hBtnSrvStop,       bx + 100, 55,  88, 28, TRUE);
        MoveWindow(m_hBtnSrvSaveStop,   bx + 192, 55, 102, 28, TRUE);
        MoveWindow(m_hBtnSrvInSvc,      bx + 298, 55,  78, 28, TRUE);
        MoveWindow(m_hBtnSrvOutSvc,     bx + 380, 55,  92, 28, TRUE);
        MoveWindow(m_hBtnSrvPing,       bx + 476, 55,  54, 28, TRUE);
        MoveWindow(m_hBtnSrvBatchStart, bx + 538, 55,  84, 28, TRUE);
        MoveWindow(m_hBtnSrvBatchStop,  bx + 626, 55,  82, 28, TRUE);

        int ly = 94;
        MoveWindow(m_hSrvList, pad, ly, contentW, (nH - ly - pad > 40) ? nH - ly - pad : 40, TRUE);
    }
    else if (m_nPage == SM_PAGE_SHARDS)
    {
        int nBtnY = 56;
        MoveWindow(m_hBtnShardOperating, pad,       nBtnY, 105, 28, TRUE);
        MoveWindow(m_hBtnShardExamine,   pad + 112, nBtnY, 100, 28, TRUE);
        MoveWindow(m_hBtnShardHidden,    pad + 219, nBtnY,  95, 28, TRUE);

        MoveWindow(m_hEditShardName,     pad + 330, nBtnY + 1, 150, 26, TRUE);
        MoveWindow(m_hBtnShardApplyName, pad + 486, nBtnY,     105, 28, TRUE);

        MoveWindow(m_hEditShardMaxUser,  pad + 606, nBtnY + 1,  85, 26, TRUE);
        MoveWindow(m_hBtnShardApplyMax,  pad + 697, nBtnY,      95, 28, TRUE);

        int ly = 96;
        MoveWindow(m_hShardList, pad, ly, contentW, (nH - ly - pad > 40) ? nH - ly - pad : 40, TRUE);
    }
    else if (m_nPage == SM_PAGE_MACHINES)
    {
        MoveWindow(m_hBtnMachPoll, pad, 56, 190, 28, TRUE);
        int ly = 96;
        MoveWindow(m_hMachList, pad, ly, contentW, (nH - ly - pad > 40) ? nH - ly - pad : 40, TRUE);
    }
    else if (m_nPage == SM_PAGE_NOTICE)
    {
        MoveWindow(m_hNoticeShardCombo, pad, 76, 280, 220, TRUE);
        int nEditW = (contentW > 640) ? 640 : contentW;
        MoveWindow(m_hNoticeTextEdit, pad, 134, nEditW, 130, TRUE);
        MoveWindow(m_hBtnNoticeSend, pad, 278, 250, 32, TRUE);
    }
    else if (m_nPage == SM_PAGE_SECURITY)
    {
        MoveWindow(m_hSecFilterEdit, pad, 56, 280, 26, TRUE);
        int ly = 94;
        MoveWindow(m_hSecList, pad, ly, contentW, (nH - ly - pad > 40) ? nH - ly - pad : 40, TRUE);
    }
    else if (m_nPage == SM_PAGE_CONFIG)
    {
        MoveWindow(m_hCfgIpEdit,       pad,       56, 175, 26, TRUE);
        MoveWindow(m_hCfgPortEdit,     pad + 183, 56,  75, 26, TRUE);
        MoveWindow(m_hCfgAutoStartChk, pad + 268, 56, 165, 26, TRUE);
        MoveWindow(m_hBtnCfgSave,      pad + 441, 55, 175, 28, TRUE);
        int ly = 94;
        MoveWindow(m_hCfgList, pad, ly, contentW, (nH - ly - pad > 40) ? nH - ly - pad : 40, TRUE);
    }
    else if (m_nPage == SM_PAGE_AUDIT)
    {
        MoveWindow(m_hBtnAuditExport, pad,       56, 120, 28, TRUE);
        MoveWindow(m_hBtnAuditClear,  pad + 128, 56, 120, 28, TRUE);
        int ly = 96;
        MoveWindow(m_hAuditList, pad, ly, contentW, (nH - ly - pad > 40) ? nH - ly - pad : 40, TRUE);
    }
    else if (m_nPage == SM_PAGE_TOPOLOGY)
    {
        MoveWindow(m_hTopoFilterEdit, pad, 56, 300, 26, TRUE);
        int ly = 94;
        MoveWindow(m_hTopoList, pad, ly, contentW, (nH - ly - pad > 40) ? nH - ly - pad : 40, TRUE);
    }
    else if (m_nPage == SM_PAGE_USERS)
    {
        MoveWindow(m_hUserQueryEdit,    pad,       56, 175, 26, TRUE);
        MoveWindow(m_hBtnUserQuery,     pad + 181, 55, 148, 28, TRUE);
        MoveWindow(m_hBtnUserBan,       pad + 335, 55, 155, 28, TRUE);
        MoveWindow(m_hUserCharEdit,     pad + 506, 56, 155, 26, TRUE);
        MoveWindow(m_hBtnUserCharCheck, pad + 667, 55, 132, 28, TRUE);
        int ly = 94;
        MoveWindow(m_hUserList, pad, ly, contentW, (nH - ly - pad > 40) ? nH - ly - pad : 40, TRUE);
    }
    else if (m_nPage == SM_PAGE_PLUGINS)
    {
        MoveWindow(m_hBtnPluginOpen, pad, 56, 165, 28, TRUE);
        int ly = 96;
        MoveWindow(m_hPluginList, pad, ly, contentW, (nH - ly - pad > 40) ? nH - ly - pad : 40, TRUE);
    }
    else if (m_nPage == SM_PAGE_EVENTS)
    {
        MoveWindow(m_hEvtShardCombo,     pad,       56, 195, 220, TRUE);
        MoveWindow(m_hBtnEvtQueryDefs,   pad + 203, 55, 180,  28, TRUE);
        MoveWindow(m_hBtnEvtQueryScheds, pad + 391, 55, 165,  28, TRUE);
        MoveWindow(m_hBtnEvtDeleteSched, pad + 564, 55, 170,  28, TRUE);

        int ly = 94;
        int nAvail = (nH - ly - pad > 120) ? (nH - ly - pad) : 120;
        int nTopH = (nAvail * 45) / 100;
        int nBotH = nAvail - nTopH - 10;
        MoveWindow(m_hEvtDefList,   pad, ly,            contentW, nTopH, TRUE);
        MoveWindow(m_hEvtSchedList, pad, ly + nTopH + 10, contentW, (nBotH > 40) ? nBotH : 40, TRUE);
    }
}

void CSMDashboardView::RefreshLiveData()
{
    if (!IsWindow(m_hWnd))
        return;

    if (m_nPage == SM_PAGE_DASHBOARD)
    {
        PopulateServerList(m_hDashList, "");
        InvalidateRect(m_hWnd, NULL, FALSE);
    }
    else if (m_nPage == SM_PAGE_SERVERS)
    {
        PopulateServerShardFilter();
        char szF[128] = { 0 };
        if (IsWindow(m_hSrvFilterEdit))
            GetWindowTextA(m_hSrvFilterEdit, szF, sizeof(szF));
        PopulateServerList(m_hSrvList, szF);
    }
    else if (m_nPage == SM_PAGE_SHARDS)
    {
        PopulateShardList();
    }
    else if (m_nPage == SM_PAGE_MACHINES)
    {
        PopulateMachineList();
    }
    else if (m_nPage == SM_PAGE_NOTICE)
    {
        PopulateNoticeShards();
    }
    else if (m_nPage == SM_PAGE_SECURITY)
    {
        char szF[128] = { 0 };
        if (IsWindow(m_hSecFilterEdit))
            GetWindowTextA(m_hSecFilterEdit, szF, sizeof(szF));
        PopulateSecurityList(szF);
    }
    else if (m_nPage == SM_PAGE_CONFIG)
    {
        PopulateConfigList();
    }
    else if (m_nPage == SM_PAGE_AUDIT)
    {
        PopulateAuditList();
    }
    else if (m_nPage == SM_PAGE_TOPOLOGY)
    {
        char szF[128] = { 0 };
        if (IsWindow(m_hTopoFilterEdit))
            GetWindowTextA(m_hTopoFilterEdit, szF, sizeof(szF));
        PopulateTopologyList(szF);
    }
    else if (m_nPage == SM_PAGE_USERS)
    {
        PopulateOnlineUsersList();
    }
    else if (m_nPage == SM_PAGE_PLUGINS)
    {
        PopulatePluginsList();
    }
    else if (m_nPage == SM_PAGE_EVENTS)
    {
        PopulateEventShards();
        PopulateEventDefinesList();
        PopulateEventSchedulesList();
    }
}

void CSMDashboardView::PopulateServerList(HWND hList, const std::string& strFilter)
{
    if (!IsWindow(hList))
        return;

    WORD wPrevSel = GetSelectedBodyID(hList);
    SendMessageA(hList, WM_SETREDRAW, FALSE, 0);
    SendMessageA(hList, LVM_DELETEALLITEMS, 0, 0);

    ServerBodyList* pBodies = g_ServerArchitecture.GetServerBodyList();
    int nRow = 0;
    int nRestoreIdx = -1;
    for (ServerBodyList::iterator it = pBodies->begin(); it != pBodies->end(); ++it)
    {
        SERVER_BODY* pBody = *it;
        if (!pBody)
            continue;
        if (m_wShardFilter != 0 && pBody->wShardID != m_wShardFilter)
            continue;

        CERT_MODULE*  pMod   = pBody->pModule;
        CERT_MACHINE* pMach  = pBody->pMachine;
        CERT_SHARD*   pShard = pBody->pShard;

        const char* pszMod   = pMod   ? pMod->szName   : "(unknown)";
        const char* pszMach  = pMach  ? pMach->szName  : "-";
        const char* pszShard = pShard ? pShard->szName : "(Division)";
        const char* pszState = BodyStateToText(pBody->nState);

        char szCombined[256];
        sprintf_s(szCombined, sizeof(szCombined), "%u %s %s %s %s",
                  (unsigned)pBody->wID, pszMod, pszShard, pszMach, pszState);
        if (!MatchFilterNoCase(szCombined, strFilter))
            continue;

        char szID[16], szPort[16], szCords[32], szLat[32];
        sprintf_s(szID, sizeof(szID), "%u", (unsigned)pBody->wID);
        sprintf_s(szPort, sizeof(szPort), "%u", (unsigned)pBody->wPort);

        DWORD nCords = 0, nUp = 0, nDown = 0;
        g_ServerArchitecture.CountServerCords(&pBody->wID, &nCords, &nUp, &nDown);
        sprintf_s(szCords, sizeof(szCords), "%lu / %lu", (unsigned long)nUp, (unsigned long)nDown);

        SM_SERVER_FACULTY* pFac = g_ServerArchitecture.GetServerFaculty(pBody->wID);
        if (pFac && (pFac->dwResponseTime > 0 || pFac->wPending > 0))
            sprintf_s(szLat, sizeof(szLat), "%lu ms (p:%u)", (unsigned long)pFac->dwResponseTime, (unsigned)pFac->wPending);
        else
            strcpy_s(szLat, sizeof(szLat), "--");

        int idx = InsertLvRow(hList, nRow, szID, (LPARAM)pBody->wID);
        SetLvSubItem(hList, idx, 1, pszMod);
        SetLvSubItem(hList, idx, 2, pszShard);
        SetLvSubItem(hList, idx, 3, pszMach);
        SetLvSubItem(hList, idx, 4, szPort);
        SetLvSubItem(hList, idx, 5, pszState);
        SetLvSubItem(hList, idx, 6, szCords);
        SetLvSubItem(hList, idx, 7, szLat);

        if (wPrevSel != 0 && pBody->wID == wPrevSel)
            nRestoreIdx = idx;
        ++nRow;
    }

    if (nRestoreIdx >= 0)
        ListView_SetItemState(hList, nRestoreIdx, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);

    SendMessageA(hList, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(hList, NULL, FALSE);
}

void CSMDashboardView::PopulateShardList()
{
    if (!IsWindow(m_hShardList))
        return;

    WORD wPrevSel = GetSelectedShardID();
    SendMessageA(m_hShardList, WM_SETREDRAW, FALSE, 0);
    SendMessageA(m_hShardList, LVM_DELETEALLITEMS, 0, 0);

    CertShardList* pShards = g_ServerArchitecture.GetShardList();
    int nRow = 0;
    int nRestoreIdx = -1;
    for (CertShardList::iterator it = pShards->begin(); it != pShards->end(); ++it)
    {
        CERT_SHARD* pShard = *it;
        if (!pShard)
            continue;

        SM_SHARD_STATUS* pSt = g_ServerArchitecture.GetShardStatus(pShard->wID);
        BYTE bySvc = g_ServerArchitecture.GetShardServiceType(pShard->wID);

        char szID[16], szUsers[24], szMax[24], szMgr[16], szFarm[16];
        sprintf_s(szID, sizeof(szID), "%u", (unsigned)pShard->wID);
        sprintf_s(szUsers, sizeof(szUsers), "%lu", pSt ? (unsigned long)pSt->dwUserCount : 0UL);
        sprintf_s(szMax, sizeof(szMax), "%u", (unsigned)pShard->w548);
        sprintf_s(szMgr, sizeof(szMgr), "%u", (unsigned)pShard->wManagerID);
        sprintf_s(szFarm, sizeof(szFarm), "%u", (unsigned)pShard->byFarmID);

        int idx = InsertLvRow(m_hShardList, nRow, szID, (LPARAM)pShard->wID);
        SetLvSubItem(m_hShardList, idx, 1, pShard->szName);
        SetLvSubItem(m_hShardList, idx, 2, szUsers);
        SetLvSubItem(m_hShardList, idx, 3, szMax);
        SetLvSubItem(m_hShardList, idx, 4, ShardServiceTypeToText(bySvc));
        SetLvSubItem(m_hShardList, idx, 5, (pSt && pSt->bAllRunning) ? "Yes" : "No");
        SetLvSubItem(m_hShardList, idx, 6, szMgr);
        SetLvSubItem(m_hShardList, idx, 7, szFarm);

        if (wPrevSel != 0 && pShard->wID == wPrevSel)
            nRestoreIdx = idx;
        ++nRow;
    }

    if (nRestoreIdx >= 0)
        ListView_SetItemState(m_hShardList, nRestoreIdx, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);

    SendMessageA(m_hShardList, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(m_hShardList, NULL, FALSE);
}

void CSMDashboardView::PopulateMachineList()
{
    if (!IsWindow(m_hMachList))
        return;

    SendMessageA(m_hMachList, WM_SETREDRAW, FALSE, 0);
    SendMessageA(m_hMachList, LVM_DELETEALLITEMS, 0, 0);

    CertMachineList* pMachs = g_ServerArchitecture.GetMachineList();
    int nRow = 0;
    for (CertMachineList::iterator it = pMachs->begin(); it != pMachs->end(); ++it)
    {
        CERT_MACHINE* pM = *it;
        if (!pM)
            continue;

        SERVER_BODY* pMM = g_ServerArchitecture.FindServerBody(pM->wMachineManagerID);
        SM_MACHINE_STATUS* pSt = g_ServerArchitecture.GetMachineStatus(pM->dwID);

        char szID[24], szMM[16], szMetrics[96];
        sprintf_s(szID, sizeof(szID), "%lu", (unsigned long)pM->dwID);
        sprintf_s(szMM, sizeof(szMM), "%u", (unsigned)pM->wMachineManagerID);
        if (pSt && (pSt->adw[0] || pSt->adw[1] || pSt->adw[2] || pSt->adw[3]))
            sprintf_s(szMetrics, sizeof(szMetrics), "CPU:%lu  Mem:%lu  NetIn:%lu  NetOut:%lu",
                      (unsigned long)pSt->adw[0], (unsigned long)pSt->adw[1],
                      (unsigned long)pSt->adw[2], (unsigned long)pSt->adw[3]);
        else
            strcpy_s(szMetrics, sizeof(szMetrics), "Not polled yet");

        int idx = InsertLvRow(m_hMachList, nRow, szID, (LPARAM)pM->dwID);
        SetLvSubItem(m_hMachList, idx, 1, pM->szName);
        SetLvSubItem(m_hMachList, idx, 2, pM->szPublicIP);
        SetLvSubItem(m_hMachList, idx, 3, pM->szPrivateIP);
        SetLvSubItem(m_hMachList, idx, 4, szMM);
        SetLvSubItem(m_hMachList, idx, 5, pMM ? BodyStateToText(pMM->nState) : "N/A");
        SetLvSubItem(m_hMachList, idx, 6, szMetrics);
        ++nRow;
    }

    SendMessageA(m_hMachList, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(m_hMachList, NULL, FALSE);
}

void CSMDashboardView::PopulateTopologyList(const std::string& strFilter)
{
    if (!IsWindow(m_hTopoList))
        return;

    SendMessageA(m_hTopoList, WM_SETREDRAW, FALSE, 0);
    SendMessageA(m_hTopoList, LVM_DELETEALLITEMS, 0, 0);

    ServerCordList* pCords = g_ServerArchitecture.GetServerCordList();
    int nRow = 0;
    for (ServerCordList::iterator it = pCords->begin(); it != pCords->end(); ++it)
    {
        SERVER_CORD* pCord = *it;
        if (!pCord)
            continue;

        SERVER_BODY* pFrom = g_ServerArchitecture.FindServerBody(pCord->wFromID);
        SERVER_BODY* pTo   = g_ServerArchitecture.FindServerBody(pCord->wToID);

        char szFrom[128], szTo[128], szId[24], szSess[24];
        sprintf_s(szId, sizeof(szId), "%lu", (unsigned long)pCord->dwID);
        sprintf_s(szFrom, sizeof(szFrom), "[%u] %s",
                  (unsigned)pCord->wFromID, (pFrom && pFrom->pModule) ? pFrom->pModule->szName : "?");
        sprintf_s(szTo, sizeof(szTo), "[%u] %s",
                  (unsigned)pCord->wToID, (pTo && pTo->pModule) ? pTo->pModule->szName : "?");
        const char* pszStatus = CordStatusToText(pCord->dwStatus);
        const char* pszType   = pCord->byPrivate ? "Private" : "Public";
        sprintf_s(szSess, sizeof(szSess), "%lu", (unsigned long)pCord->dwSessionID);

        std::string strCombined = std::string(szId) + " " + szFrom + " " + szTo + " " + pszStatus + " " + pszType;
        if (!MatchFilterNoCase(strCombined, strFilter))
            continue;

        int idx = InsertLvRow(m_hTopoList, nRow++, szId, (LPARAM)pCord->dwID);
        SetLvSubItem(m_hTopoList, idx, 1, szFrom);
        SetLvSubItem(m_hTopoList, idx, 2, szTo);
        SetLvSubItem(m_hTopoList, idx, 3, pszType);
        SetLvSubItem(m_hTopoList, idx, 4, pszStatus);
        SetLvSubItem(m_hTopoList, idx, 5, szSess);
    }

    SendMessageA(m_hTopoList, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(m_hTopoList, NULL, FALSE);
}

void CSMDashboardView::PopulateOnlineUsersList()
{
    if (!IsWindow(m_hUserList))
        return;

    SendMessageA(m_hUserList, WM_SETREDRAW, FALSE, 0);
    SendMessageA(m_hUserList, LVM_DELETEALLITEMS, 0, 0);

    for (size_t i = 0; i < m_vecOnlineUsers.size(); ++i)
    {
        const SM_ONLINE_USER_ROW& u = m_vecOnlineUsers[i];
        char szJID[24], szShard[64], szIP[32], szContent[16], szTime[64];
        sprintf_s(szJID, sizeof(szJID), "%lu", (unsigned long)u.dwJID);
        CERT_SHARD* pShard = g_ServerArchitecture.FindShard(u.wShardID);
        if (pShard)
            sprintf_s(szShard, sizeof(szShard), "[%u] %s", (unsigned)u.wShardID, pShard->szName);
        else
            sprintf_s(szShard, sizeof(szShard), "%u", (unsigned)u.wShardID);
        FormatIPv4(u.dwIP, szIP, sizeof(szIP));
        sprintf_s(szContent, sizeof(szContent), "%u", (unsigned)u.byContentID);
        sprintf_s(szTime, sizeof(szTime), "%04u-%02u-%02u %02u:%02u:%02u",
                  (unsigned)u.stLogin.wYear, (unsigned)u.stLogin.wMonth, (unsigned)u.stLogin.wDay,
                  (unsigned)u.stLogin.wHour, (unsigned)u.stLogin.wMinute, (unsigned)u.stLogin.wSecond);

        int idx = InsertLvRow(m_hUserList, (int)i, szJID, (LPARAM)i);
        SetLvSubItem(m_hUserList, idx, 1, u.strUserID.c_str());
        SetLvSubItem(m_hUserList, idx, 2, szShard);
        SetLvSubItem(m_hUserList, idx, 3, szIP);
        SetLvSubItem(m_hUserList, idx, 4, szContent);
        SetLvSubItem(m_hUserList, idx, 5, szTime);
    }

    SendMessageA(m_hUserList, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(m_hUserList, NULL, FALSE);
}

void CSMDashboardView::PopulatePluginsList()
{
    if (!IsWindow(m_hPluginList))
        return;

    SendMessageA(m_hPluginList, WM_SETREDRAW, FALSE, 0);
    SendMessageA(m_hPluginList, LVM_DELETEALLITEMS, 0, 0);

    for (size_t i = 0; i < m_vecPluginInfo.size(); ++i)
    {
        const SM_PLUGIN_INFO_ROW& r = m_vecPluginInfo[i];
        int idx = InsertLvRow(m_hPluginList, (int)i, r.strFileName.c_str(), (LPARAM)r.nNavId);
        SetLvSubItem(m_hPluginList, idx, 1, r.strTabName.c_str());
        SetLvSubItem(m_hPluginList, idx, 2, r.strPermissionKey.c_str());
        SetLvSubItem(m_hPluginList, idx, 3, r.strStatus.c_str());
    }

    SendMessageA(m_hPluginList, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(m_hPluginList, NULL, FALSE);
}

void CSMDashboardView::PopulateNoticeShards()
{
    if (!IsWindow(m_hNoticeShardCombo))
        return;

    LRESULT nPrev = SendMessageA(m_hNoticeShardCombo, CB_GETCURSEL, 0, 0);
    SendMessageA(m_hNoticeShardCombo, CB_RESETCONTENT, 0, 0);

    int idxAll = (int)SendMessageA(m_hNoticeShardCombo, CB_ADDSTRING, 0, (LPARAM)"All Running Shards");
    SendMessageA(m_hNoticeShardCombo, CB_SETITEMDATA, idxAll, 0);

    CertShardList* pShards = g_ServerArchitecture.GetShardList();
    for (CertShardList::iterator it = pShards->begin(); it != pShards->end(); ++it)
    {
        CERT_SHARD* pShard = *it;
        if (!pShard)
            continue;
        char szLabel[96];
        sprintf_s(szLabel, sizeof(szLabel), "[%u] %s", (unsigned)pShard->wID, pShard->szName);
        int idx = (int)SendMessageA(m_hNoticeShardCombo, CB_ADDSTRING, 0, (LPARAM)szLabel);
        SendMessageA(m_hNoticeShardCombo, CB_SETITEMDATA, idx, (LPARAM)pShard->wID);
    }

    if (nPrev != CB_ERR && nPrev < SendMessageA(m_hNoticeShardCombo, CB_GETCOUNT, 0, 0))
        SendMessageA(m_hNoticeShardCombo, CB_SETCURSEL, nPrev, 0);
    else
        SendMessageA(m_hNoticeShardCombo, CB_SETCURSEL, 0, 0);
}

void CSMDashboardView::PopulateServerShardFilter()
{
    if (!IsWindow(m_hSrvShardCombo))
        return;

    CertShardList* pShards = g_ServerArchitecture.GetShardList();
    int nExpected = 1 + (int)pShards->size();
    int nCurrent = (int)SendMessageA(m_hSrvShardCombo, CB_GETCOUNT, 0, 0);
    if (nCurrent == nExpected && nCurrent > 0)
        return;

    SendMessageA(m_hSrvShardCombo, CB_RESETCONTENT, 0, 0);
    int idxAll = (int)SendMessageA(m_hSrvShardCombo, CB_ADDSTRING, 0, (LPARAM)"All Shards");
    SendMessageA(m_hSrvShardCombo, CB_SETITEMDATA, idxAll, 0);

    int nSelIdx = 0;
    for (CertShardList::iterator it = pShards->begin(); it != pShards->end(); ++it)
    {
        CERT_SHARD* pShard = *it;
        if (!pShard)
            continue;
        char szLabel[96];
        sprintf_s(szLabel, sizeof(szLabel), "[%u] %s", (unsigned)pShard->wID, pShard->szName);
        int idx = (int)SendMessageA(m_hSrvShardCombo, CB_ADDSTRING, 0, (LPARAM)szLabel);
        SendMessageA(m_hSrvShardCombo, CB_SETITEMDATA, idx, (LPARAM)pShard->wID);
        if (m_wShardFilter != 0 && pShard->wID == m_wShardFilter)
            nSelIdx = idx;
    }
    SendMessageA(m_hSrvShardCombo, CB_SETCURSEL, nSelIdx, 0);
}

void CSMDashboardView::PopulateSecurityList(const std::string& strFilter)
{
    if (!IsWindow(m_hSecList))
        return;

    SendMessageA(m_hSecList, WM_SETREDRAW, FALSE, 0);
    SendMessageA(m_hSecList, LVM_DELETEALLITEMS, 0, 0);

    CertDataSettingList* pDescs = g_ServerArchitecture.GetSecurityDescList();
    int nRow = 0;
    for (CertDataSettingList::iterator it = pDescs->begin(); it != pDescs->end(); ++it)
    {
        CERT_DATA_SETTING* pD = *it;
        if (!pD)
            continue;

        bool bAllowed = g_ServerArchitecture.HasPermission(pD->szName);
        std::string strCombined = std::string(pD->szName) + " " + pD->szDesc + (bAllowed ? " GRANTED" : " DENIED");
        if (!MatchFilterNoCase(strCombined, strFilter))
            continue;

        char szID[24];
        sprintf_s(szID, sizeof(szID), "%lu", (unsigned long)pD->dwValue);
        int idx = InsertLvRow(m_hSecList, nRow, szID, (LPARAM)pD->dwValue);
        SetLvSubItem(m_hSecList, idx, 1, pD->szName);
        SetLvSubItem(m_hSecList, idx, 2, bAllowed ? "GRANTED" : "DENIED");
        SetLvSubItem(m_hSecList, idx, 3, pD->szDesc);
        ++nRow;
    }

    SendMessageA(m_hSecList, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(m_hSecList, NULL, FALSE);
}

void CSMDashboardView::PopulateConfigList()
{
    if (!IsWindow(m_hCfgList))
        return;

    SendMessageA(m_hCfgList, WM_SETREDRAW, FALSE, 0);
    SendMessageA(m_hCfgList, LVM_DELETEALLITEMS, 0, 0);

    int nRow = 0;
    auto addRow = [&](const char* pszSec, const char* pszKey, const char* pszVal, const char* pszMut)
    {
        int idx = InsertLvRow(m_hCfgList, nRow++, pszSec, 0);
        SetLvSubItem(m_hCfgList, idx, 1, pszKey);
        SetLvSubItem(m_hCfgList, idx, 2, pszVal);
        SetLvSubItem(m_hCfgList, idx, 3, pszMut);
    };

    char szPort[16];
    sprintf_s(szPort, sizeof(szPort), "%u", (unsigned)g_SMCSetting.wDivisionManagerPort);
    addRow("SMC", "DivisionManagerIP", g_SMCSetting.szDivisionManagerIP[0] ? g_SMCSetting.szDivisionManagerIP : "(unset)", "Restart Required");
    addRow("SMC", "DivisionManagerPort", szPort, "Restart Required");
    addRow("SMC", "ApplyAutoStartService", g_SMCSetting.bApplyAutoStartService ? "1 (Enabled)" : "0 (Disabled)", "Restart Required");
    addRow("SMC", "WorkingDirectory", g_SMCSetting.szCurrentDir, "Read-Only");
    addRow("Session", "OperatorUserID", g_SMCSetting.szUserID[0] ? g_SMCSetting.szUserID : "(unauthenticated)", "Session Runtime");

    char szGrp[64];
    CERT_DATA_GROUP* pGrp = g_ServerArchitecture.FindSecurityGroup(g_SMCSetting.bySecurityGroup);
    sprintf_s(szGrp, sizeof(szGrp), "%u (%s)", (unsigned)g_SMCSetting.bySecurityGroup, pGrp ? pGrp->szName : "Unknown");
    addRow("Session", "SecurityGroup", szGrp, "Live (0x3306)");
    addRow("Session", "Credentials", "[REDACTED - Never displayed]", "Protected");

    for (SMCSettingSectionMap::iterator itSec = g_SMCSetting.mapSection.begin();
         itSec != g_SMCSetting.mapSection.end(); ++itSec)
    {
        if (!itSec->second)
            continue;
        for (SMCSettingValueMap::iterator itVal = itSec->second->begin();
             itVal != itSec->second->end(); ++itVal)
        {
            addRow(itSec->first.c_str(), itVal->first.c_str(), itVal->second.c_str(), "ServiceManager.cfg");
        }
    }

    SendMessageA(m_hCfgList, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(m_hCfgList, NULL, FALSE);
}

void CSMDashboardView::PopulateAuditList()
{
    if (!IsWindow(m_hAuditList))
        return;

    std::vector<SM_AUDIT_ENTRY> vec;
    g_SMAuditLog.GetSnapshot(&vec);

    SendMessageA(m_hAuditList, WM_SETREDRAW, FALSE, 0);
    SendMessageA(m_hAuditList, LVM_DELETEALLITEMS, 0, 0);

    int nRow = 0;
    for (int i = (int)vec.size() - 1; i >= 0; --i)
    {
        const SM_AUDIT_ENTRY& e = vec[(size_t)i];
        char szOp[16];
        sprintf_s(szOp, sizeof(szOp), "0x%04X", (unsigned)e.wOpcode);
        int idx = InsertLvRow(m_hAuditList, nRow++, e.strTimestamp.c_str(), 0);
        SetLvSubItem(m_hAuditList, idx, 1, e.strOperator.c_str());
        SetLvSubItem(m_hAuditList, idx, 2, e.strModule.c_str());
        SetLvSubItem(m_hAuditList, idx, 3, e.strAction.c_str());
        SetLvSubItem(m_hAuditList, idx, 4, e.strTarget.c_str());
        SetLvSubItem(m_hAuditList, idx, 5, szOp);
        SetLvSubItem(m_hAuditList, idx, 6, e.strResult.c_str());
        SetLvSubItem(m_hAuditList, idx, 7, e.strDetails.c_str());
    }

    SendMessageA(m_hAuditList, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(m_hAuditList, NULL, FALSE);
}

WORD CSMDashboardView::GetSelectedBodyID(HWND hList) const
{
    if (!IsWindow(hList))
        return 0;
    int nSel = (int)SendMessageA(hList, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED);
    if (nSel < 0)
        return 0;
    LVITEMA item;
    memset(&item, 0, sizeof(item));
    item.mask = LVIF_PARAM;
    item.iItem = nSel;
    if (!SendMessageA(hList, LVM_GETITEMA, 0, (LPARAM)&item))
        return 0;
    return (WORD)item.lParam;
}

WORD CSMDashboardView::GetSelectedShardID() const
{
    if (!IsWindow(m_hShardList))
        return 0;
    int nSel = (int)SendMessageA(m_hShardList, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED);
    if (nSel < 0)
        return 0;
    LVITEMA item;
    memset(&item, 0, sizeof(item));
    item.mask = LVIF_PARAM;
    item.iItem = nSel;
    if (!SendMessageA(m_hShardList, LVM_GETITEMA, 0, (LPARAM)&item))
        return 0;
    return (WORD)item.lParam;
}

void CSMDashboardView::PollAllTelemetry()
{
    if (!g_pSMNet || !g_pSMNet->IsConnected())
        return;
    ActionQueryShardModes();
    ActionPingAllBodies();
    ActionPollMachines();
}

void CSMDashboardView::ActionPingAllBodies()
{
    if (!g_pSMNet || !g_pSMNet->IsConnected())
    {
        SMLog(SM_LOG_WARNING, "cannot ping bodies: not connected to division manager");
        return;
    }

    CERT_MODULE* pGM = g_ServerArchitecture.FindModuleByName("GlobalManager");
    CERT_MODULE* pCert = g_ServerArchitecture.FindModuleByName("Certification");
    CERT_MODULE* pMM = g_ServerArchitecture.FindModuleByName("MachineManager");
    int nSent = 0;

    ServerBodyList* pBodies = g_ServerArchitecture.GetServerBodyList();
    for (ServerBodyList::iterator it = pBodies->begin(); it != pBodies->end(); ++it)
    {
        SERVER_BODY* pBody = *it;
        if (!pBody)
            continue;
        if (pBody->pModule == pGM || pBody->pModule == pCert || pBody->pModule == pMM)
            continue;
        if (pBody->nState == BODY_STATE_RUNNING || pBody->nState == BODY_STATE_STANDBY)
        {
            SM_SERVER_FACULTY* pFac = g_ServerArchitecture.GetServerFaculty(pBody->wID);
            if (pFac)
                ++pFac->wPending;
            CMsg* pMsg = g_pSMNet->AllocMsg(OP_FACULTY_REQ);
            *pMsg << pBody->wID;
            g_pSMNet->SendMsg(pMsg);
            ++nSent;
        }
    }
    char szInfo[64];
    sprintf_s(szInfo, sizeof(szInfo), "%d running bodies pinged", nSent);
    g_SMAuditLog.Record("Infrastructure", "Ping All Bodies", "All", OP_FACULTY_REQ, "Sent", szInfo);
    RefreshLiveData();
}

void CSMDashboardView::ActionPollMachines()
{
    if (!g_pSMNet || !g_pSMNet->IsConnected())
        return;

    int nSent = 0;
    CertMachineList* pMachs = g_ServerArchitecture.GetMachineList();
    for (CertMachineList::iterator it = pMachs->begin(); it != pMachs->end(); ++it)
    {
        CERT_MACHINE* pM = *it;
        if (!pM)
            continue;
        SERVER_BODY* pMM = g_ServerArchitecture.FindServerBody(pM->wMachineManagerID);
        if (pMM && (pMM->nState == BODY_STATE_RUNNING || pMM->nState == BODY_STATE_STANDBY))
        {
            CMsg* pMsg = g_pSMNet->AllocMsg(OP_MACHINE_STATUS_REQ);
            *pMsg << pMM->wID;
            g_pSMNet->SendMsg(pMsg);
            ++nSent;
        }
    }
    char szInfo[64];
    sprintf_s(szInfo, sizeof(szInfo), "%d MachineManagers queried", nSent);
    g_SMAuditLog.Record("Machines", "Poll Telemetry", "All", OP_MACHINE_STATUS_REQ, "Sent", szInfo);
}

void CSMDashboardView::ActionQueryShardModes()
{
    if (!g_pSMNet || !g_pSMNet->IsConnected())
        return;
    g_pSMNet->SendMsg(g_pSMNet->AllocMsg(OP_QUERY_SHARD_SERVICE_REQ));
    g_SMAuditLog.Record("Shards", "Query Service Types", "All", OP_QUERY_SHARD_SERVICE_REQ, "Sent", "Requested shard modes");
}

void CSMDashboardView::ActionRefreshArticles()
{
    if (!g_pSMNet || !g_pSMNet->IsConnected())
        return;
    g_pSMNet->SendMsg(g_pSMNet->AllocMsg(OP_REFRESH_ARTICLE_REQ));
    g_SMAuditLog.Record("Operations", "Refresh Launcher Articles", "GlobalManager", OP_REFRESH_ARTICLE_REQ, "Sent", "");
    SMLog(SM_LOG_NOTIFY, "requested launcher article refresh (0x7202)");
}

void CSMDashboardView::ActionRefreshFranchiseIP()
{
    if (!g_pSMNet || !g_pSMNet->IsConnected())
        return;
    if (!g_ServerArchitecture.HasPermission("Refresh Franchise IP"))
    {
        SMLog(SM_LOG_WARNING, "permission denied: Refresh Franchise IP");
        g_SMAuditLog.Record("Security", "Refresh Franchise IP", "GlobalManager", OP_REFRESH_FRANCHISE_IP_REQ, "Denied", "Missing permission");
        return;
    }
    g_pSMNet->SendMsg(g_pSMNet->AllocMsg(OP_REFRESH_FRANCHISE_IP_REQ));
    g_SMAuditLog.Record("Operations", "Refresh Franchise IP", "GlobalManager", OP_REFRESH_FRANCHISE_IP_REQ, "Sent", "");
    SMLog(SM_LOG_NOTIFY, "requested franchise IP refresh (0x7205)");
}

void CSMDashboardView::ActionSelectedBodyLaunch()
{
    WORD wBodyID = GetSelectedBodyID(m_hSrvList);
    if (!wBodyID)
    {
        MessageBoxA(m_hWnd, "Select a server process first.", "Server Processes", MB_ICONINFORMATION);
        return;
    }
    if (!g_ServerArchitecture.HasPermission("ServerProcess_Launch_Shutdown") &&
        !g_ServerArchitecture.HasPermission("ServerProcess_All"))
    {
        SMLog(SM_LOG_WARNING, "permission denied: ServerProcess_Launch_Shutdown");
        g_SMAuditLog.Record("Servers", "Launch Process", "Body", OP_LAUNCH_REQ, "Denied", "Missing permission");
        return;
    }
    SERVER_BODY* pBody = g_ServerArchitecture.FindServerBody(wBodyID);
    if (!pBody)
        return;

    char szTarget[96];
    sprintf_s(szTarget, sizeof(szTarget), "%u:%s", (unsigned)wBodyID, pBody->pModule ? pBody->pModule->szName : "?");
    CMsg* pMsg = g_pSMNet->AllocMsg(OP_LAUNCH_REQ);
    *pMsg << wBodyID;
    g_pSMNet->SendMsg(pMsg);
    g_SMAuditLog.Record("Servers", "Launch Process", szTarget, OP_LAUNCH_REQ, "Sent", "");
    SMLog(SM_LOG_NOTIFY, "launch requested : ^3%s", szTarget);
}

void CSMDashboardView::ActionSelectedBodyStop(bool bSaveUsers)
{
    WORD wBodyID = GetSelectedBodyID(m_hSrvList);
    if (!wBodyID)
    {
        MessageBoxA(m_hWnd, "Select a server process first.", "Server Processes", MB_ICONINFORMATION);
        return;
    }
    if (!g_ServerArchitecture.HasPermission("ServerProcess_Launch_Shutdown") &&
        !g_ServerArchitecture.HasPermission("ServerProcess_All"))
    {
        SMLog(SM_LOG_WARNING, "permission denied: ServerProcess_Launch_Shutdown");
        g_SMAuditLog.Record("Servers", bSaveUsers ? "Save & Stop GS" : "Stop Process", "Body",
                            bSaveUsers ? OP_SHUTDOWN_SAVE_REQ : OP_SHUTDOWN_REQ, "Denied", "Missing permission");
        return;
    }
    SERVER_BODY* pBody = g_ServerArchitecture.FindServerBody(wBodyID);
    if (!pBody)
        return;

    char szPrompt[256];
    sprintf_s(szPrompt, sizeof(szPrompt), "%s server process %u (%s)?",
              bSaveUsers ? "Gracefully save users and shutdown" : "Shutdown",
              (unsigned)wBodyID, pBody->pModule ? pBody->pModule->szName : "?");
    if (MessageBoxA(m_hWnd, szPrompt, "Confirm Shutdown", MB_YESNO | MB_ICONWARNING) != IDYES)
        return;

    WORD wOp = bSaveUsers ? OP_SHUTDOWN_SAVE_REQ : OP_SHUTDOWN_REQ;
    CMsg* pMsg = g_pSMNet->AllocMsg(wOp);
    *pMsg << wBodyID;
    g_pSMNet->SendMsg(pMsg);

    char szTarget[96];
    sprintf_s(szTarget, sizeof(szTarget), "%u:%s", (unsigned)wBodyID, pBody->pModule ? pBody->pModule->szName : "?");
    g_SMAuditLog.Record("Servers", bSaveUsers ? "Save & Stop GS" : "Stop Process", szTarget, wOp, "Sent", "");
    SMLog(SM_LOG_NOTIFY, "shutdown requested (0x%04X) : ^3%s", (unsigned)wOp, szTarget);
}

void CSMDashboardView::ActionSelectedBodyService(bool bStart)
{
    WORD wBodyID = GetSelectedBodyID(m_hSrvList);
    if (!wBodyID)
    {
        MessageBoxA(m_hWnd, "Select a server process first.", "Server Processes", MB_ICONINFORMATION);
        return;
    }
    if (!g_ServerArchitecture.HasPermission("Service_Start_Stop") &&
        !g_ServerArchitecture.HasPermission("ServerProcess_All"))
    {
        SMLog(SM_LOG_WARNING, "permission denied: Service_Start_Stop");
        g_SMAuditLog.Record("Servers", bStart ? "Start Service" : "Stop Service", "Body", OP_SERVICE_REQ, "Denied", "Missing permission");
        return;
    }
    SERVER_BODY* pBody = g_ServerArchitecture.FindServerBody(wBodyID);
    if (!pBody)
        return;

    if (!bStart)
    {
        char szPrompt[256];
        sprintf_s(szPrompt, sizeof(szPrompt), "Take server %u (%s) OUT of service?",
                  (unsigned)wBodyID, pBody->pModule ? pBody->pModule->szName : "?");
        if (MessageBoxA(m_hWnd, szPrompt, "Confirm Service Stop", MB_YESNO | MB_ICONWARNING) != IDYES)
            return;
    }

    CMsg* pMsg = g_pSMNet->AllocMsg(OP_SERVICE_REQ);
    BYTE byOp = bStart ? 1 : 2;
    *pMsg << byOp;
    *pMsg << wBodyID;
    g_pSMNet->SendMsg(pMsg);

    char szTarget[96];
    sprintf_s(szTarget, sizeof(szTarget), "%u:%s", (unsigned)wBodyID, pBody->pModule ? pBody->pModule->szName : "?");
    g_SMAuditLog.Record("Servers", bStart ? "In-Service" : "Out-of-Service", szTarget, OP_SERVICE_REQ, "Sent", "");
    SMLog(SM_LOG_NOTIFY, "service %s requested : ^3%s", bStart ? "START" : "STOP", szTarget);
}

void CSMDashboardView::ActionSelectedBodyPing()
{
    WORD wBodyID = GetSelectedBodyID(m_hSrvList);
    if (!wBodyID || !g_pSMNet || !g_pSMNet->IsConnected())
        return;
    SM_SERVER_FACULTY* pFac = g_ServerArchitecture.GetServerFaculty(wBodyID);
    if (pFac)
        ++pFac->wPending;
    CMsg* pMsg = g_pSMNet->AllocMsg(OP_FACULTY_REQ);
    *pMsg << wBodyID;
    g_pSMNet->SendMsg(pMsg);
    char szTarget[32];
    sprintf_s(szTarget, sizeof(szTarget), "Body %u", (unsigned)wBodyID);
    g_SMAuditLog.Record("Servers", "Faculty Ping", szTarget, OP_FACULTY_REQ, "Sent", "");
}

void CSMDashboardView::ActionBatchShardBodies(bool bStart)
{
    if (!g_pSMNet || !g_pSMNet->IsConnected())
    {
        MessageBoxA(m_hWnd, "Not connected to DivisionManager.", "Batch Control", MB_ICONWARNING);
        return;
    }
    if (!g_ServerArchitecture.HasPermission("ServerProcess_Launch_Shutdown") &&
        !g_ServerArchitecture.HasPermission("ServerProcess_All"))
    {
        SMLog(SM_LOG_WARNING, "permission denied: ServerProcess_Launch_Shutdown");
        g_SMAuditLog.Record("Servers", bStart ? "Batch Start Shard" : "Batch Stop Shard",
                            "Shard", bStart ? OP_LAUNCH_REQ : OP_SHUTDOWN_REQ, "Denied", "Missing permission");
        return;
    }
    if (m_wShardFilter == 0)
    {
        MessageBoxA(m_hWnd,
                    "Select a specific Shard in the Shard Filter dropdown first.\n\n"
                    "Batch Start/Stop is restricted to a single shard at a time to prevent accidental farm-wide shutdowns.",
                    "Select Shard for Batch Operation", MB_ICONINFORMATION);
        return;
    }

    CERT_SHARD* pShard = g_ServerArchitecture.FindShard(m_wShardFilter);
    std::vector<SERVER_BODY*> vecTargets;
    ServerBodyList* pBodies = g_ServerArchitecture.GetServerBodyList();
    for (ServerBodyList::iterator it = pBodies->begin(); it != pBodies->end(); ++it)
    {
        SERVER_BODY* pB = *it;
        if (!pB || pB->wShardID != m_wShardFilter)
            continue;
        if (bStart && pB->nState != BODY_STATE_RUNNING)
            vecTargets.push_back(pB);
        else if (!bStart && pB->nState == BODY_STATE_RUNNING)
            vecTargets.push_back(pB);
    }

    if (vecTargets.empty())
    {
        MessageBoxA(m_hWnd,
                    bStart ? "All server processes in the selected shard are already running."
                           : "No running server processes found in the selected shard.",
                    "Batch Control", MB_ICONINFORMATION);
        return;
    }

    char szPrompt[384];
    sprintf_s(szPrompt, sizeof(szPrompt),
              "%s %u server process(es) belonging to shard %u (%s)?\n\n"
              "%s",
              bStart ? "LAUNCH" : "STOP",
              (unsigned)vecTargets.size(),
              (unsigned)m_wShardFilter,
              pShard ? pShard->szName : "?",
              bStart ? "Each offline/standby body will receive 0x7006."
                     : "Running SR_GameServer bodies will receive Save & Stop (0x7308); other bodies will receive 0x7007.");
    if (MessageBoxA(m_hWnd, szPrompt,
                    bStart ? "Confirm Batch Shard Launch" : "Confirm Batch Shard Stop",
                    MB_YESNO | (bStart ? MB_ICONQUESTION : MB_ICONWARNING)) != IDYES)
        return;

    int nSent = 0;
    for (size_t i = 0; i < vecTargets.size(); ++i)
    {
        SERVER_BODY* pB = vecTargets[i];
        WORD wOp = bStart ? (WORD)OP_LAUNCH_REQ : (WORD)OP_SHUTDOWN_REQ;
        if (!bStart && pB->pModule && !_stricmp(pB->pModule->szName, "SR_GameServer"))
            wOp = OP_SHUTDOWN_SAVE_REQ;

        // GlobalManager OnMsg_7006 / OnMsg_7007 / OnMsg_7308 each read strictly WORD wBodyID.
        CMsg* pMsg = g_pSMNet->AllocMsg(wOp);
        *pMsg << pB->wID;
        g_pSMNet->SendMsg(pMsg);
        ++nSent;
    }

    char szDetail[96];
    sprintf_s(szDetail, sizeof(szDetail), "%d process(es) queued", nSent);
    g_SMAuditLog.Record("Servers", bStart ? "Batch Start Shard" : "Batch Stop Shard",
                        pShard ? pShard->szName : "Shard",
                        bStart ? OP_LAUNCH_REQ : OP_SHUTDOWN_REQ, "Sent", szDetail);
    SMLog(SM_LOG_NOTIFY, "batch shard %s sent for ^4%s (%d bodies)",
          bStart ? "START" : "STOP", pShard ? pShard->szName : "?", nSent);
}

void CSMDashboardView::ActionSaveServiceManagerCfg()
{
    char szIP[MAX_PATH] = { 0 };
    char szPort[32] = { 0 };
    GetWindowTextA(m_hCfgIpEdit, szIP, sizeof(szIP));
    GetWindowTextA(m_hCfgPortEdit, szPort, sizeof(szPort));
    long lPort = atol(szPort);
    if (szIP[0] == 0 || strchr(szIP, '"') != NULL || strchr(szIP, '\r') != NULL || strchr(szIP, '\n') != NULL)
    {
        MessageBoxA(m_hWnd, "Enter a valid DivisionManager IP / hostname without quotes.", "Validation Error", MB_ICONWARNING);
        return;
    }
    if (lPort <= 0 || lPort > 65535)
    {
        MessageBoxA(m_hWnd, "DivisionManager port must be between 1 and 65535.", "Validation Error", MB_ICONWARNING);
        return;
    }
    bool bAutoStart = (SendMessageA(m_hCfgAutoStartChk, BM_GETCHECK, 0, 0) == BST_CHECKED);

    char szPrompt[384];
    sprintf_s(szPrompt, sizeof(szPrompt),
              "Save updated ServiceManager.cfg?\n\n"
              "  DivisionManager \"%s\", %ld\n"
              "  ApplyAutoStartService %d\n\n"
              "A backup copy (ServiceManager.cfg.bak) will be written first.\n"
              "Restart SMC for new DivisionManager host/port settings to take effect.",
              szIP, lPort, bAutoStart ? 1 : 0);
    if (MessageBoxA(m_hWnd, szPrompt, "Confirm Save ServiceManager.cfg", MB_YESNO | MB_ICONQUESTION) != IDYES)
        return;

    CopyFileA("ServiceManager.cfg", "ServiceManager.cfg.bak", FALSE);

    FILE* fp = NULL;
    if (fopen_s(&fp, "ServiceManager.cfg", "wb") != 0 || !fp)
    {
        MessageBoxA(m_hWnd, "Failed to write ServiceManager.cfg (check folder permissions).", "Save Failed", MB_ICONERROR);
        g_SMAuditLog.Record("Config", "Save ServiceManager.cfg", "ServiceManager.cfg", 0, "Failed", "Write error");
        return;
    }

    fprintf(fp, "SMC\r\n{\r\n");
    fprintf(fp, "\tDivisionManager \"%s\", %ld\r\n", szIP, lPort);
    fprintf(fp, "\tApplyAutoStartService %d\r\n", bAutoStart ? 1 : 0);
    fprintf(fp, "}\r\n");

    // Preserve all non-SMC plugin sections verbatim
    for (SMCSettingSectionMap::iterator itSec = g_SMCSetting.mapSection.begin();
         itSec != g_SMCSetting.mapSection.end(); ++itSec)
    {
        if (!itSec->second || !_stricmp(itSec->first.c_str(), "SMC"))
            continue;
        fprintf(fp, "\r\n%s\r\n{\r\n", itSec->first.c_str());
        for (SMCSettingValueMap::iterator itVal = itSec->second->begin();
             itVal != itSec->second->end(); ++itVal)
        {
            fprintf(fp, "\t%s %s\r\n", itVal->first.c_str(), itVal->second.c_str());
        }
        fprintf(fp, "}\r\n");
    }
    fclose(fp);

    strcpy_s(g_SMCSetting.szDivisionManagerIP, MAX_PATH, szIP);
    g_SMCSetting.wDivisionManagerPort = (WORD)lPort;
    g_SMCSetting.bApplyAutoStartService = bAutoStart ? 1 : 0;
    g_SMCSetting.SetValue("SMC", "ApplyAutoStartService", bAutoStart ? "1" : "0");

    char szDetail[160];
    sprintf_s(szDetail, sizeof(szDetail), "%s:%ld autoStart=%d (backup: .bak)", szIP, lPort, bAutoStart ? 1 : 0);
    g_SMAuditLog.Record("Config", "Save ServiceManager.cfg", "ServiceManager.cfg", 0, "Success", szDetail);
    SMLog(SM_LOG_NOTIFY, "ServiceManager.cfg saved (^4%s:%ld^0; backup written to ServiceManager.cfg.bak)", szIP, lPort);
    PopulateConfigList();
}

void CSMDashboardView::ActionSelectedShardServiceType(BYTE byType)
{
    WORD wShardID = GetSelectedShardID();
    if (!wShardID)
    {
        MessageBoxA(m_hWnd, "Select a shard first.", "Shards & Config", MB_ICONINFORMATION);
        return;
    }
    if (!g_ServerArchitecture.HasPermission("Change Shard ServiceType"))
    {
        SMLog(SM_LOG_WARNING, "permission denied: Change Shard ServiceType");
        g_SMAuditLog.Record("Shards", "Set Service Type", "Shard", OP_SET_SHARD_SERVICE_REQ, "Denied", "Missing permission");
        return;
    }
    CERT_SHARD* pShard = g_ServerArchitecture.FindShard(wShardID);
    char szPrompt[256];
    sprintf_s(szPrompt, sizeof(szPrompt), "Change shard %u (%s) service mode to '%s'?",
              (unsigned)wShardID, pShard ? pShard->szName : "?", ShardServiceTypeToText(byType));
    if (MessageBoxA(m_hWnd, szPrompt, "Confirm Shard Mode Change", MB_YESNO | MB_ICONQUESTION) != IDYES)
        return;

    CMsg* pMsg = g_pSMNet->AllocMsg(OP_SET_SHARD_SERVICE_REQ);
    *pMsg << wShardID;
    *pMsg << byType;
    g_pSMNet->SendMsg(pMsg);

    g_SMAuditLog.Record("Shards", "Set Service Type", pShard ? pShard->szName : "Shard",
                        OP_SET_SHARD_SERVICE_REQ, "Sent", ShardServiceTypeToText(byType));
}

void CSMDashboardView::ActionSelectedShardRename()
{
    WORD wShardID = GetSelectedShardID();
    if (!wShardID)
    {
        MessageBoxA(m_hWnd, "Select a shard first.", "Shards & Config", MB_ICONINFORMATION);
        return;
    }
    if (!g_ServerArchitecture.HasPermission("Change Shard Data"))
    {
        SMLog(SM_LOG_WARNING, "permission denied: Change Shard Data");
        g_SMAuditLog.Record("Shards", "Rename Shard", "Shard", OP_CHANGE_SHARD_DATA_REQ, "Denied", "Missing permission");
        return;
    }
    char szName[64] = { 0 };
    GetWindowTextA(m_hEditShardName, szName, sizeof(szName));
    size_t nLen = strlen(szName);
    if (nLen == 0 || nLen > 16)
    {
        MessageBoxA(m_hWnd, "Shard name must be 1 to 16 characters.", "Validation Error", MB_ICONWARNING);
        return;
    }
    std::string strNew(szName);
    CMsg* pMsg = g_pSMNet->AllocMsg(OP_CHANGE_SHARD_DATA_REQ);
    BYTE byChange = 0; // SC_CHANGE_SHARD_NAME (GlobalManager OnMsg_7010: 0 = rename, non-zero = MaxUser)
    *pMsg << wShardID;
    *pMsg << byChange;
    *pMsg << strNew;
    g_pSMNet->SendMsg(pMsg);
    g_SMAuditLog.Record("Shards", "Rename Shard", szName, OP_CHANGE_SHARD_DATA_REQ, "Sent", "0x7010 -> Cert 0x6310");
}

void CSMDashboardView::ActionSelectedShardMaxUser()
{
    WORD wShardID = GetSelectedShardID();
    if (!wShardID)
    {
        MessageBoxA(m_hWnd, "Select a shard first.", "Shards & Config", MB_ICONINFORMATION);
        return;
    }
    if (!g_ServerArchitecture.HasPermission("Change Shard Data"))
    {
        SMLog(SM_LOG_WARNING, "permission denied: Change Shard Data");
        g_SMAuditLog.Record("Shards", "Set MaxUser", "Shard", OP_CHANGE_SHARD_DATA_REQ, "Denied", "Missing permission");
        return;
    }
    char szVal[32] = { 0 };
    GetWindowTextA(m_hEditShardMaxUser, szVal, sizeof(szVal));
    long nVal = atol(szVal);
    if (nVal <= 0 || nVal > 65535)
    {
        MessageBoxA(m_hWnd, "MaxUser must be between 1 and 65535.", "Validation Error", MB_ICONWARNING);
        return;
    }
    WORD wMaxUser = (WORD)nVal;
    CMsg* pMsg = g_pSMNet->AllocMsg(OP_CHANGE_SHARD_DATA_REQ);
    BYTE byChange = 1; // SC_CHANGE_SHARD_MAX_USER (GlobalManager OnMsg_7010)
    *pMsg << wShardID;
    *pMsg << byChange;
    *pMsg << wMaxUser;
    g_pSMNet->SendMsg(pMsg);
    g_SMAuditLog.Record("Shards", "Set MaxUser", szVal, OP_CHANGE_SHARD_DATA_REQ, "Sent", "0x7010 -> Cert 0x6310");
}

void CSMDashboardView::ActionQueryOnlineUsers()
{
    if (!g_pSMNet || !g_pSMNet->IsConnected())
    {
        SMLog(SM_LOG_WARNING, "cannot query online users: not connected");
        return;
    }
    char szPattern[160] = { 0 };
    GetWindowTextA(m_hUserQueryEdit, szPattern, sizeof(szPattern));
    if (szPattern[0] == 0)
        strcpy_s(szPattern, sizeof(szPattern), "*");
    if (strlen(szPattern) > 128)
    {
        MessageBoxA(m_hWnd, "Query string must be 128 characters or fewer.", "Online Users", MB_ICONWARNING);
        return;
    }
    CMsg* pMsg = g_pSMNet->AllocMsg(OP_QUERY_USER_REQ);
    *pMsg << (const char*)szPattern;
    g_pSMNet->SendMsg(pMsg);
    g_SMAuditLog.Record("Administration", "Query Online Users", szPattern, OP_QUERY_USER_REQ, "Sent", "");
    SMLog(SM_LOG_NOTIFY, "queried online users : ^3%s", szPattern);
}

void CSMDashboardView::ActionBanSelectedUser()
{
    if (!g_pSMNet || !g_pSMNet->IsConnected())
    {
        SMLog(SM_LOG_WARNING, "cannot disconnect/ban user: not connected");
        return;
    }
    if (!g_ServerArchitecture.HasPermission("ConcurrentUser_BAN"))
    {
        SMLog(SM_LOG_WARNING, "permission denied: ConcurrentUser_BAN");
        g_SMAuditLog.Record("Administration", "Kick / Ban User", "Account", OP_BAN_USER_REQ, "Denied", "Missing ConcurrentUser_BAN");
        return;
    }

    std::string strUserID;
    int nSel = (int)SendMessageA(m_hUserList, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED);
    if (nSel >= 0)
    {
        char szBuf[160] = { 0 };
        LVITEMA item;
        memset(&item, 0, sizeof(item));
        item.iSubItem = 1;
        item.pszText = szBuf;
        item.cchTextMax = sizeof(szBuf);
        SendMessageA(m_hUserList, LVM_GETITEMTEXTA, nSel, (LPARAM)&item);
        strUserID = szBuf;
    }
    if (strUserID.empty())
    {
        MessageBoxA(m_hWnd, "Select an online account row first.", "Online Users", MB_ICONINFORMATION);
        return;
    }

    char szPrompt[256];
    sprintf_s(szPrompt, sizeof(szPrompt),
              "Disconnect / Ban online user '%s' via GlobalManager (0x7201)?\n\n"
              "This operation cannot be undone.", strUserID.c_str());
    if (MessageBoxA(m_hWnd, szPrompt, "Confirm User Disconnect / Ban", MB_YESNO | MB_ICONWARNING) != IDYES)
        return;

    CMsg* pMsg = g_pSMNet->AllocMsg(OP_BAN_USER_REQ);
    *pMsg << strUserID.c_str();
    g_pSMNet->SendMsg(pMsg);
    g_SMAuditLog.Record("Administration", "Kick / Ban User", strUserID.c_str(), OP_BAN_USER_REQ, "Sent", "");
    SMLog(SM_LOG_NOTIFY, "user disconnect/ban requested : ^3%s", strUserID.c_str());
}

void CSMDashboardView::ActionOpenSelectedPlugin()
{
    int nSel = (int)SendMessageA(m_hPluginList, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED);
    if (nSel < 0)
    {
        MessageBoxA(m_hWnd, "Select a loaded plugin first.", "Plugin Manager", MB_ICONINFORMATION);
        return;
    }
    LVITEMA item;
    memset(&item, 0, sizeof(item));
    item.mask = LVIF_PARAM;
    item.iItem = nSel;
    if (!SendMessageA(m_hPluginList, LVM_GETITEMA, 0, (LPARAM)&item))
        return;
    int nNavId = (int)item.lParam;
    if (nNavId < SM_PAGE_PLUGIN_BASE)
    {
        MessageBoxA(m_hWnd, "Selected plugin is not loaded (permission denied or load failed).",
                    "Plugin Manager", MB_ICONWARNING);
        return;
    }
    if (IsWindow(m_hParent))
        PostMessageA(m_hParent, WM_SM_NAV_SELECT, (WPARAM)nNavId, 0);
}

void CSMDashboardView::PopulateEventShards()
{
    if (!IsWindow(m_hEvtShardCombo))
        return;
    WORD wPrev = 0;
    LRESULT nPrev = SendMessageA(m_hEvtShardCombo, CB_GETCURSEL, 0, 0);
    if (nPrev != CB_ERR)
        wPrev = (WORD)SendMessageA(m_hEvtShardCombo, CB_GETITEMDATA, nPrev, 0);

    SendMessageA(m_hEvtShardCombo, CB_RESETCONTENT, 0, 0);
    int nSel = 0;
    int nIdx = 0;
    CertShardList* pShards = g_ServerArchitecture.GetShardList();
    for (CertShardList::iterator it = pShards->begin(); it != pShards->end(); ++it)
    {
        CERT_SHARD* pShard = *it;
        if (!pShard)
            continue;
        char szLabel[96];
        sprintf_s(szLabel, sizeof(szLabel), "Shard %u: %s", (unsigned)pShard->wID, pShard->szName);
        int pos = (int)SendMessageA(m_hEvtShardCombo, CB_ADDSTRING, 0, (LPARAM)szLabel);
        SendMessageA(m_hEvtShardCombo, CB_SETITEMDATA, pos, (LPARAM)pShard->wID);
        if (wPrev && pShard->wID == wPrev)
            nSel = nIdx;
        ++nIdx;
    }
    if (nIdx > 0)
        SendMessageA(m_hEvtShardCombo, CB_SETCURSEL, nSel, 0);
}

void CSMDashboardView::PopulateEventDefinesList()
{
    if (!IsWindow(m_hEvtDefList))
        return;
    SendMessageA(m_hEvtDefList, WM_SETREDRAW, FALSE, 0);
    SendMessageA(m_hEvtDefList, LVM_DELETEALLITEMS, 0, 0);
    for (size_t i = 0; i < m_vecEvtDefines.size(); ++i)
    {
        const SM_SCHEDULE_DEFINE_ROW& r = m_vecEvtDefines[i];
        char szId[16];
        sprintf_s(szId, sizeof(szId), "%lu", (unsigned long)r.dwDefineIdx);
        int idx = InsertLvRow(m_hEvtDefList, (int)i, szId, (LPARAM)r.dwDefineIdx);
        SetLvSubItem(m_hEvtDefList, idx, 1, r.strName.c_str());
        SetLvSubItem(m_hEvtDefList, idx, 2, r.strDescription.c_str());
    }
    SendMessageA(m_hEvtDefList, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(m_hEvtDefList, NULL, FALSE);
}

void CSMDashboardView::PopulateEventSchedulesList()
{
    if (!IsWindow(m_hEvtSchedList))
        return;
    SendMessageA(m_hEvtSchedList, WM_SETREDRAW, FALSE, 0);
    SendMessageA(m_hEvtSchedList, LVM_DELETEALLITEMS, 0, 0);
    for (size_t i = 0; i < m_vecEvtSchedules.size(); ++i)
    {
        const SM_SCHEDULE_ENTRY_ROW& r = m_vecEvtSchedules[i];
        char szId[16], szStartDur[48];
        sprintf_s(szId, sizeof(szId), "%lu", (unsigned long)r.dwScheduleIdx);
        sprintf_s(szStartDur, sizeof(szStartDur), "%02u:%02u:%02u / %ds",
                  (unsigned)r.byHour, (unsigned)r.byMinute, (unsigned)r.bySecond, r.nDuration);
        int idx = InsertLvRow(m_hEvtSchedList, (int)i, szId, (LPARAM)r.dwScheduleIdx);
        SetLvSubItem(m_hEvtSchedList, idx, 1, ScheduleTypeToName(r.nType));
        SetLvSubItem(m_hEvtSchedList, idx, 2, r.strWindow.c_str());
        SetLvSubItem(m_hEvtSchedList, idx, 3, szStartDur);
        SetLvSubItem(m_hEvtSchedList, idx, 4, r.strName.c_str());
        SetLvSubItem(m_hEvtSchedList, idx, 5, r.strParam.c_str());
    }
    SendMessageA(m_hEvtSchedList, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(m_hEvtSchedList, NULL, FALSE);
}

void CSMDashboardView::ActionLookupCharOnline()
{
    if (!g_pSMNet || !g_pSMNet->IsConnected())
    {
        SMLog(SM_LOG_WARNING, "cannot check character: not connected");
        return;
    }
    char szChar[64] = { 0 };
    GetWindowTextA(m_hUserCharEdit, szChar, sizeof(szChar));
    if (szChar[0] == 0)
    {
        MessageBoxA(m_hWnd, "Enter an exact character name to check across running shards.", "Character Lookup", MB_ICONINFORMATION);
        return;
    }

    int nSent = 0;
    CertShardList* pShards = g_ServerArchitecture.GetShardList();
    for (CertShardList::iterator it = pShards->begin(); it != pShards->end(); ++it)
    {
        CERT_SHARD* pShard = *it;
        if (!pShard)
            continue;
        SERVER_BODY* pMgr = g_ServerArchitecture.FindServerBody(pShard->wManagerID);
        if (!pMgr || pMgr->nState != BODY_STATE_RUNNING)
            continue;
        CMsg* pMsg = g_pSMNet->AllocMsg(OP_RELAY_SHARD_REQ);
        WORD wInner = OP_SHARD_CHAR_JID_REQ;
        BYTE byTag = SMC_CHAR_LOOKUP_TAG;
        *pMsg << pShard->wManagerID;
        *pMsg << wInner;
        *pMsg << byTag;
        *pMsg << (const char*)szChar;
        g_pSMNet->SendMsg(pMsg);
        ++nSent;
    }
    char szInfo[96];
    sprintf_s(szInfo, sizeof(szInfo), "Queried %d running shard(s)", nSent);
    g_SMAuditLog.Record("Administration", "Lookup Online Character", szChar, OP_SHARD_CHAR_JID_REQ,
                        nSent > 0 ? "Sent" : "No Running Shard", szInfo);
    SMLog(SM_LOG_NOTIFY, "character online lookup sent for ^3%s^0 (%s)", szChar, szInfo);
}

void CSMDashboardView::ActionQueryEventDefines()
{
    if (!g_pSMNet || !g_pSMNet->IsConnected())
    {
        SMLog(SM_LOG_WARNING, "cannot load event defines: not connected");
        return;
    }
    if (!g_ServerArchitecture.HasPermission("SMC_Plugin_SR_Scheduler") &&
        !g_ServerArchitecture.HasPermission("ServerProcess_All"))
    {
        SMLog(SM_LOG_WARNING, "permission denied: requires SMC_Plugin_SR_Scheduler");
        g_SMAuditLog.Record("Events", "Load Event Defines", "Shard", OP_SHARD_SCHED_INIT_REQ, "Denied", "Missing permission");
        return;
    }
    LRESULT nSel = SendMessageA(m_hEvtShardCombo, CB_GETCURSEL, 0, 0);
    if (nSel == CB_ERR)
    {
        MessageBoxA(m_hWnd, "Select a target shard first.", "Events & Schedules", MB_ICONINFORMATION);
        return;
    }
    WORD wShardID = (WORD)SendMessageA(m_hEvtShardCombo, CB_GETITEMDATA, nSel, 0);
    CERT_SHARD* pShard = g_ServerArchitecture.FindShard(wShardID);
    SERVER_BODY* pMgr = pShard ? g_ServerArchitecture.FindServerBody(pShard->wManagerID) : NULL;
    if (!pMgr || pMgr->nState != BODY_STATE_RUNNING)
    {
        MessageBoxA(m_hWnd, "Selected shard's SR_ShardManager is not running.", "Events & Schedules", MB_ICONWARNING);
        return;
    }
    m_vecEvtDefines.clear();
    m_vecEvtSchedules.clear();
    PopulateEventDefinesList();
    PopulateEventSchedulesList();

    CMsg* pMsg = g_pSMNet->AllocMsg(OP_RELAY_SHARD_REQ);
    WORD wInner = OP_SHARD_SCHED_INIT_REQ;
    *pMsg << pShard->wManagerID;
    *pMsg << wInner;
    g_pSMNet->SendMsg(pMsg);
    g_SMAuditLog.Record("Events", "Load Event Defines", pShard->szName, OP_SHARD_SCHED_INIT_REQ, "Sent", "0x7203 -> 0x4019");
}

void CSMDashboardView::ActionQueryEventSchedules()
{
    if (!g_pSMNet || !g_pSMNet->IsConnected())
        return;
    if (!g_ServerArchitecture.HasPermission("SMC_Plugin_SR_Scheduler") &&
        !g_ServerArchitecture.HasPermission("ServerProcess_All"))
    {
        SMLog(SM_LOG_WARNING, "permission denied: requires SMC_Plugin_SR_Scheduler");
        return;
    }
    LRESULT nSelShard = SendMessageA(m_hEvtShardCombo, CB_GETCURSEL, 0, 0);
    int nSelDef = (int)SendMessageA(m_hEvtDefList, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED);
    if (nSelShard == CB_ERR || nSelDef < 0)
    {
        MessageBoxA(m_hWnd, "Select both a shard and an event define row first.", "Events & Schedules", MB_ICONINFORMATION);
        return;
    }
    WORD wShardID = (WORD)SendMessageA(m_hEvtShardCombo, CB_GETITEMDATA, nSelShard, 0);
    CERT_SHARD* pShard = g_ServerArchitecture.FindShard(wShardID);
    if (!pShard)
        return;

    LVITEMA item;
    memset(&item, 0, sizeof(item));
    item.mask = LVIF_PARAM;
    item.iItem = nSelDef;
    if (!SendMessageA(m_hEvtDefList, LVM_GETITEMA, 0, (LPARAM)&item))
        return;
    DWORD dwDefineIdx = (DWORD)item.lParam;

    m_vecEvtSchedules.clear();
    PopulateEventSchedulesList();

    CMsg* pMsg = g_pSMNet->AllocMsg(OP_RELAY_SHARD_REQ);
    WORD wInner = OP_SHARD_SCHED_DEFINE_REQ;
    *pMsg << pShard->wManagerID;
    *pMsg << wInner;
    *pMsg << dwDefineIdx;
    g_pSMNet->SendMsg(pMsg);

    char szInfo[64];
    sprintf_s(szInfo, sizeof(szInfo), "DefineIdx=%lu", (unsigned long)dwDefineIdx);
    g_SMAuditLog.Record("Events", "Load Schedules", pShard->szName, OP_SHARD_SCHED_DEFINE_REQ, "Sent", szInfo);
}

void CSMDashboardView::ActionDeleteSelectedSchedule()
{
    if (!g_pSMNet || !g_pSMNet->IsConnected())
        return;
    if (!g_ServerArchitecture.HasPermission("SMC_Plugin_SR_Scheduler") &&
        !g_ServerArchitecture.HasPermission("ServerProcess_All"))
    {
        SMLog(SM_LOG_WARNING, "permission denied: requires SMC_Plugin_SR_Scheduler");
        g_SMAuditLog.Record("Events", "Delete Schedule", "Schedule", OP_SHARD_SCHED_CHANGE_REQ, "Denied", "Missing permission");
        return;
    }
    LRESULT nSelShard = SendMessageA(m_hEvtShardCombo, CB_GETCURSEL, 0, 0);
    int nSelDef = (int)SendMessageA(m_hEvtDefList, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED);
    int nSelSched = (int)SendMessageA(m_hEvtSchedList, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED);
    if (nSelShard == CB_ERR || nSelDef < 0 || nSelSched < 0)
    {
        MessageBoxA(m_hWnd, "Select a shard, event define, and schedule row to delete.", "Events & Schedules", MB_ICONINFORMATION);
        return;
    }
    WORD wShardID = (WORD)SendMessageA(m_hEvtShardCombo, CB_GETITEMDATA, nSelShard, 0);
    CERT_SHARD* pShard = g_ServerArchitecture.FindShard(wShardID);
    if (!pShard)
        return;

    LVITEMA itDef, itSch;
    memset(&itDef, 0, sizeof(itDef));
    memset(&itSch, 0, sizeof(itSch));
    itDef.mask = LVIF_PARAM; itDef.iItem = nSelDef;
    itSch.mask = LVIF_PARAM; itSch.iItem = nSelSched;
    if (!SendMessageA(m_hEvtDefList, LVM_GETITEMA, 0, (LPARAM)&itDef) ||
        !SendMessageA(m_hEvtSchedList, LVM_GETITEMA, 0, (LPARAM)&itSch))
        return;
    DWORD dwDefineIdx = (DWORD)itDef.lParam;
    DWORD dwSchedIdx  = (DWORD)itSch.lParam;

    char szPrompt[256];
    sprintf_s(szPrompt, sizeof(szPrompt),
              "Delete schedule #%lu (define #%lu) from shard %s via SR_ShardManager (0x401B)?",
              (unsigned long)dwSchedIdx, (unsigned long)dwDefineIdx, pShard->szName);
    if (MessageBoxA(m_hWnd, szPrompt, "Confirm Schedule Delete", MB_YESNO | MB_ICONWARNING) != IDYES)
        return;

    BYTE abyEmptyRow[SMC_SCHED_ROW_WIRE_BYTES];
    memset(abyEmptyRow, 0, sizeof(abyEmptyRow));
    CMsg* pMsg = g_pSMNet->AllocMsg(OP_RELAY_SHARD_REQ);
    WORD wInner = OP_SHARD_SCHED_CHANGE_REQ;
    BYTE byDelete = 1; // SH_CHANGE_DELETE
    *pMsg << pShard->wManagerID;
    *pMsg << wInner;
    *pMsg << byDelete;
    *pMsg << dwDefineIdx;
    *pMsg << dwSchedIdx;
    pMsg->WriteBytes(abyEmptyRow, (WORD)sizeof(abyEmptyRow));
    g_pSMNet->SendMsg(pMsg);

    char szInfo[64];
    sprintf_s(szInfo, sizeof(szInfo), "Define=%lu Sched=%lu", (unsigned long)dwDefineIdx, (unsigned long)dwSchedIdx);
    g_SMAuditLog.Record("Events", "Delete Schedule", pShard->szName, OP_SHARD_SCHED_CHANGE_REQ, "Sent", szInfo);
    SMLog(SM_LOG_NOTIFY, "schedule delete requested : ^3%s^0 (%s)", pShard->szName, szInfo);
}

void CSMDashboardView::ActionSendBroadcastNotice()
{
    if (!g_pSMNet || !g_pSMNet->IsConnected())
    {
        SMLog(SM_LOG_WARNING, "cannot send notice: not connected");
        return;
    }
    if (!g_ServerArchitecture.HasPermission("SMC_Plugin_SR_Notice") &&
        !g_ServerArchitecture.HasPermission("ServerProcess_All"))
    {
        SMLog(SM_LOG_WARNING, "permission denied: requires SMC_Plugin_SR_Notice");
        g_SMAuditLog.Record("Notice", "Broadcast In-Game Notice", "Shard", OP_SHARD_NOTICE_REQ, "Denied", "Missing permission");
        return;
    }

    char szText[1024] = { 0 };
    GetWindowTextA(m_hNoticeTextEdit, szText, sizeof(szText));
    if (szText[0] == 0)
    {
        MessageBoxA(m_hWnd, "Enter notice text to broadcast.", "Broadcast Notice", MB_ICONINFORMATION);
        return;
    }

    LRESULT nSel = SendMessageA(m_hNoticeShardCombo, CB_GETCURSEL, 0, 0);
    WORD wTargetShard = (nSel != CB_ERR) ? (WORD)SendMessageA(m_hNoticeShardCombo, CB_GETITEMDATA, nSel, 0) : 0;

    if (MessageBoxA(m_hWnd, "Broadcast this live in-game notice to players?", "Confirm Notice",
                    MB_YESNO | MB_ICONQUESTION) != IDYES)
        return;

    int nSent = 0;
    auto sendToShard = [&](CERT_SHARD* pShard)
    {
        if (!pShard)
            return;
        SERVER_BODY* pMgr = g_ServerArchitecture.FindServerBody(pShard->wManagerID);
        if (!pMgr || pMgr->nState != BODY_STATE_RUNNING)
        {
            SMLog(SM_LOG_WARNING, "skipping shard %s: shard manager not running", pShard->szName);
            return;
        }
        CMsg* pMsg = g_pSMNet->AllocMsg(OP_RELAY_SHARD_REQ);
        WORD wInner = OP_SHARD_NOTICE_REQ;
        *pMsg << pShard->wManagerID;
        *pMsg << wInner;
        *pMsg << (const char*)szText;
        g_pSMNet->SendMsg(pMsg);
        ++nSent;
    };

    if (wTargetShard == 0)
    {
        CertShardList* pShards = g_ServerArchitecture.GetShardList();
        for (CertShardList::iterator it = pShards->begin(); it != pShards->end(); ++it)
            sendToShard(*it);
    }
    else
    {
        sendToShard(g_ServerArchitecture.FindShard(wTargetShard));
    }

    char szDetails[128];
    sprintf_s(szDetails, sizeof(szDetails), "Delivered to %d shard manager(s)", nSent);
    g_SMAuditLog.Record("Notice", "Broadcast In-Game Notice", wTargetShard ? "Single Shard" : "All Shards",
                        OP_SHARD_NOTICE_REQ, nSent > 0 ? "Sent" : "No Running Shard", szDetails);
    SMLog(SM_LOG_NOTIFY, "in-game notice broadcast sent (%s)", szDetails);
}

void CSMDashboardView::ActionExportAudit()
{
    char szPath[MAX_PATH] = { 0 };
    if (g_SMAuditLog.ExportToFile(szPath, sizeof(szPath)))
    {
        char szMsg[MAX_PATH + 64];
        sprintf_s(szMsg, sizeof(szMsg), "Audit history exported to:\n%s", szPath);
        MessageBoxA(m_hWnd, szMsg, "Export Complete", MB_ICONINFORMATION);
    }
    else
    {
        MessageBoxA(m_hWnd, "Failed to export audit history file.", "Export Failed", MB_ICONERROR);
    }
}

bool CSMDashboardView::HandleFallbackMassiveReply(CMassiveMsg* pMassive)
{
    if (!pMassive)
        return false;

    if (pMassive->m_wOpcode == OP_SHARD_CHAR_JID_ACK)
    {
        BYTE byTag = 0;
        std::string strChar;
        DWORD dwJID = (DWORD)-1;
        pMassive->Read(&byTag, 1);
        ReadMassiveStdString(pMassive, strChar);
        pMassive->Read(&dwJID, 4);
        if (byTag == SMC_CHAR_LOOKUP_TAG)
        {
            char szRes[192];
            if (dwJID != (DWORD)-1)
            {
                sprintf_s(szRes, sizeof(szRes), "Character '%s' is ONLINE (JID=%lu)", strChar.c_str(), (unsigned long)dwJID);
                SMLog(SM_LOG_NOTIFY, "char lookup : ^4%s", szRes);
                g_SMAuditLog.Record("Administration", "Lookup Online Character", strChar.c_str(), OP_SHARD_CHAR_JID_ACK, "Online", szRes);
                if (m_nPage == SM_PAGE_USERS)
                    MessageBoxA(m_hWnd, szRes, "Character Online Lookup", MB_ICONINFORMATION);
            }
            else
            {
                sprintf_s(szRes, sizeof(szRes), "Character '%s' is OFFLINE on queried shard", strChar.c_str());
                SMLog(SM_LOG_NOTIFY, "char lookup : ^3%s", szRes);
                g_SMAuditLog.Record("Administration", "Lookup Online Character", strChar.c_str(), OP_SHARD_CHAR_JID_ACK, "Offline", szRes);
            }
        }
        return true;
    }

    if (pMassive->m_wOpcode == OP_SHARD_SCHED_INIT_ACK)
    {
        BYTE byResult = 0, byMore = 0;
        DWORD dwTime = 0;
        pMassive->Read(&byResult, 1);
        pMassive->Read(&dwTime, 4);
        pMassive->Read(&byMore, 1);
        m_dwEvtShardTime = dwTime;
        m_vecEvtDefines.clear();
        char szName[SMC_SCHED_DEFINE_NAME_LEN + 1];
        char szDesc[SMC_SCHED_DEFINE_DESC_LEN + 1];
        while (byMore)
        {
            SM_SCHEDULE_DEFINE_ROW row;
            memset(szName, 0, sizeof(szName));
            memset(szDesc, 0, sizeof(szDesc));
            pMassive->Read(&row.dwDefineIdx, 4);
            pMassive->Read(szName, SMC_SCHED_DEFINE_NAME_LEN);
            pMassive->Read(szDesc, SMC_SCHED_DEFINE_DESC_LEN);
            row.strName = szName;
            row.strDescription = szDesc;
            m_vecEvtDefines.push_back(row);
            pMassive->Read(&byMore, 1);
        }
        char szInfo[64];
        sprintf_s(szInfo, sizeof(szInfo), "%u event defines loaded", (unsigned)m_vecEvtDefines.size());
        SMLog(SM_LOG_NOTIFY, "event defines loaded : ^4%s", szInfo);
        g_SMAuditLog.Record("Events", "Event Defines Ack", "ShardManager", OP_SHARD_SCHED_INIT_ACK, "Success", szInfo);
        if (m_nPage == SM_PAGE_EVENTS)
            PopulateEventDefinesList();
        return true;
    }

    if (pMassive->m_wOpcode == OP_SHARD_SCHED_DEFINE_ACK)
    {
        BYTE byResult = 0, byMore = 0;
        pMassive->Read(&byResult, 1);
        pMassive->Read(&byMore, 1);
        m_vecEvtSchedules.clear();
        while (byMore)
        {
            SM_SCHEDULE_ENTRY_ROW row;
            TIMESTAMP_STRUCT tsBegin, tsEnd;
            BYTE byDOW = 0, byDay = 0, byWeek = 0, byMonth = 0;
            int nRepInt = 0, nRepLen = 0;
            char szName[257], szParam[2001];
            memset(&tsBegin, 0, sizeof(tsBegin));
            memset(&tsEnd, 0, sizeof(tsEnd));
            memset(szName, 0, sizeof(szName));
            memset(szParam, 0, sizeof(szParam));

            pMassive->Read(&row.dwScheduleIdx, 4);
            pMassive->Read(&row.dwDefineIdx, 4);
            pMassive->Read(&tsBegin, sizeof(tsBegin));
            pMassive->Read(&tsEnd, sizeof(tsEnd));
            pMassive->Read(&row.nType, 4);
            pMassive->Read(&row.nInterval, 4);
            pMassive->Read(&byDOW, 1);
            pMassive->Read(&byDay, 1);
            pMassive->Read(&byWeek, 1);
            pMassive->Read(&byMonth, 1);
            pMassive->Read(&row.byHour, 1);
            pMassive->Read(&row.byMinute, 1);
            pMassive->Read(&row.bySecond, 1);
            pMassive->Read(&row.nDuration, 4);
            pMassive->Read(&nRepInt, 4);
            pMassive->Read(&nRepLen, 4);
            pMassive->Read(szName, 256);
            pMassive->Read(szParam, 2000);

            char szWin[64];
            sprintf_s(szWin, sizeof(szWin), "%04d-%02d-%02d -> %04d-%02d-%02d",
                      (int)tsBegin.year, (int)tsBegin.month, (int)tsBegin.day,
                      (int)tsEnd.year, (int)tsEnd.month, (int)tsEnd.day);
            row.strWindow = szWin;
            row.strName = szName;
            row.strParam = szParam;
            m_vecEvtSchedules.push_back(row);
            pMassive->Read(&byMore, 1);
        }
        char szInfo[64];
        sprintf_s(szInfo, sizeof(szInfo), "%u schedule entries loaded", (unsigned)m_vecEvtSchedules.size());
        SMLog(SM_LOG_NOTIFY, "schedules loaded : ^4%s", szInfo);
        g_SMAuditLog.Record("Events", "Schedules Ack", "ShardManager", OP_SHARD_SCHED_DEFINE_ACK, "Success", szInfo);
        if (m_nPage == SM_PAGE_EVENTS)
            PopulateEventSchedulesList();
        return true;
    }

    if (pMassive->m_wOpcode == OP_SHARD_SCHED_CHANGE_ACK)
    {
        BYTE byRes = 0, byChange = 0;
        DWORD dwDef = 0, dwSched = 0;
        BYTE abyRow[SMC_SCHED_ROW_WIRE_BYTES];
        pMassive->Read(&byRes, 1);
        pMassive->Read(&byChange, 1);
        pMassive->Read(&dwDef, 4);
        pMassive->Read(&dwSched, 4);
        pMassive->Read(abyRow, sizeof(abyRow));
        char szInfo[64];
        sprintf_s(szInfo, sizeof(szInfo), "change=%u define=%lu sched=%lu", (unsigned)byChange, (unsigned long)dwDef, (unsigned long)dwSched);
        SMLog(SM_LOG_NOTIFY, "schedule change confirmed : ^4%s", szInfo);
        g_SMAuditLog.Record("Events", "Schedule Change Ack", "ShardManager", OP_SHARD_SCHED_CHANGE_ACK, byRes == 1 ? "Success" : "Failed", szInfo);
        if (m_nPage == SM_PAGE_EVENTS && byRes == 1)
            ActionQueryEventSchedules();
        return true;
    }

    if (pMassive->m_wOpcode != OP_QUERY_USER_ACK)
        return false;

    BYTE byResult = 0;
    pMassive->Read(&byResult, 1);
    if (byResult != 1)
    {
        BYTE byErr = 0;
        pMassive->Read(&byErr, 1);
        SMLog(SM_LOG_WARNING, "online user query failed (err=%u)", (unsigned)byErr);
        g_SMAuditLog.Record("Administration", "Online User Query Ack", "GlobalManager", OP_QUERY_USER_ACK, "Failed", "");
        return true;
    }

    m_vecOnlineUsers.clear();
    BYTE byMore = 0;
    pMassive->Read(&byMore, 1);
    while (byMore)
    {
        SM_ONLINE_USER_ROW row;
        memset(&row.stLogin, 0, sizeof(row.stLogin));
        pMassive->Read(&row.dwIP, 4);
        pMassive->Read(&row.dwJID, 4);
        pMassive->Read(&row.byIPType, 1);
        ReadMassiveStdString(pMassive, row.strUserID);
        pMassive->Read(&row.byContentID, 1);
        pMassive->Read(&row.wShardID, 2);
        pMassive->Read(&row.stLogin, sizeof(row.stLogin));
        pMassive->Read(&byMore, 1);
        m_vecOnlineUsers.push_back(row);
    }

    char szDetails[64];
    sprintf_s(szDetails, sizeof(szDetails), "%u online accounts returned", (unsigned)m_vecOnlineUsers.size());
    SMLog(SM_LOG_NOTIFY, "online user query completed : ^4%s", szDetails);
    g_SMAuditLog.Record("Administration", "Online User Query Ack", "GlobalManager", OP_QUERY_USER_ACK, "Success", szDetails);
    if (m_nPage == SM_PAGE_USERS)
        PopulateOnlineUsersList();
    return true;
}

bool CSMDashboardView::HandleFallbackReply(CMsg* pMsg)
{
    if (!pMsg)
        return false;
    WORD wOp = pMsg->GetOpcode();
    switch (wOp)
    {
    case OP_FACULTY_ACK:
    {
        BYTE byRes = 0;
        WORD wBody = 0;
        *pMsg >> byRes >> wBody;
        if (byRes == 1)
        {
            DWORD dwMs = 0;
            *pMsg >> dwMs;
            SM_SERVER_FACULTY* pFac = g_ServerArchitecture.GetServerFaculty(wBody);
            if (pFac)
            {
                pFac->dwResponseTime = dwMs;
                if (pFac->wPending > 0)
                    --pFac->wPending;
            }
        }
        RefreshLiveData();
        return true;
    }
    case OP_MACHINE_STATUS_ACK:
    {
        BYTE byRes = 0;
        WORD wMMBody = 0;
        *pMsg >> byRes;
        if (byRes == 1)
        {
            *pMsg >> wMMBody;
            DWORD adw[8] = { 0 };
            pMsg->ReadBytes(adw, sizeof(adw));
            SERVER_BODY* pMM = g_ServerArchitecture.FindServerBody(wMMBody);
            if (pMM)
            {
                SM_MACHINE_STATUS* pSt = g_ServerArchitecture.GetMachineStatus(pMM->dwMachineID);
                if (pSt)
                    memcpy(pSt->adw, adw, sizeof(adw));
            }
        }
        else
        {
            BYTE byErr = 0;
            *pMsg >> byErr >> wMMBody;
        }
        RefreshLiveData();
        return true;
    }
    case OP_QUERY_SHARD_SERVICE_ACK:
    {
        // GlobalManager OnMsg_7012: {BYTE result(1/2), (BYTE 1, WORD wShardID, BYTE byType)..., BYTE 0}
        BYTE byRes = 0;
        *pMsg >> byRes;
        if (byRes == 1)
        {
            BYTE byMore = 0;
            *pMsg >> byMore;
            while (byMore)
            {
                WORD wShardID = 0;
                BYTE byType = 0;
                *pMsg >> wShardID >> byType >> byMore;
                g_ServerArchitecture.SetShardServiceType(wShardID, byType);
            }
        }
        else
        {
            pMsg->SkipRemaining();
            SMLog(SM_LOG_WARNING, "query shard service types failed (0xB012)");
        }
        RefreshLiveData();
        return true;
    }
    case OP_SET_SHARD_SERVICE_ACK:
    {
        BYTE byRes = 0;
        *pMsg >> byRes;
        if (byRes == 1)
        {
            WORD wShardID = 0;
            BYTE byType = 0;
            *pMsg >> wShardID >> byType;
            g_ServerArchitecture.SetShardServiceType(wShardID, byType);
            SMLog(SM_LOG_NOTIFY, "shard %u service type updated to %s", (unsigned)wShardID, ShardServiceTypeToText(byType));
            g_SMAuditLog.Record("Shards", "Service Type Ack", "Shard", wOp, "Success", ShardServiceTypeToText(byType));
        }
        else
        {
            pMsg->SkipRemaining();
            SMLog(SM_LOG_WARNING, "shard service type update rejected by server");
            g_SMAuditLog.Record("Shards", "Service Type Ack", "Shard", wOp, "Failed", "Server refused");
        }
        RefreshLiveData();
        return true;
    }
    case OP_BAN_USER_ACK:
    {
        BYTE byRes = 0;
        *pMsg >> byRes;
        if (byRes == 1)
        {
            SMLog(SM_LOG_NOTIFY, "user disconnect/ban succeeded (0xB201)");
            g_SMAuditLog.Record("Administration", "Kick / Ban Ack", "Account", wOp, "Success", "");
        }
        else
        {
            BYTE byErr = 0;
            if (pMsg->GetUnreadSize() >= 1)
                *pMsg >> byErr;
            const char* pszErr = (byErr == 1) ? "User not found" : (byErr == 2 ? "Relay failed" : "Rejected");
            SMLog(SM_LOG_FATAL, "user disconnect/ban failed : ^2%s", pszErr);
            g_SMAuditLog.Record("Administration", "Kick / Ban Ack", "Account", wOp, "Failed", pszErr);
        }
        pMsg->SkipRemaining();
        return true;
    }
    case OP_CHANGE_SHARD_DATA_ACK:
    {
        // GlobalManager OnMsg_A310: {BYTE 2} or {BYTE 1, WORD wShardID, BYTE byType, (WORD wMaxUser | string strName)}
        BYTE byRes = 0;
        *pMsg >> byRes;
        if (byRes == 1)
        {
            WORD wShardID = 0;
            BYTE byType = 0;
            *pMsg >> wShardID >> byType;
            CERT_SHARD* pShard = g_ServerArchitecture.FindShard(wShardID);
            if (byType)
            {
                WORD wMaxUser = 0;
                *pMsg >> wMaxUser;
                if (pShard)
                    pShard->w548 = wMaxUser;
                char szDetail[64];
                sprintf_s(szDetail, sizeof(szDetail), "MaxUser -> %u", (unsigned)wMaxUser);
                SMLog(SM_LOG_NOTIFY, "shard %u MaxUser updated -> ^4%u", (unsigned)wShardID, (unsigned)wMaxUser);
                g_SMAuditLog.Record("Shards", "Shard Data Ack", pShard ? pShard->szName : "Shard", wOp, "Success", szDetail);
            }
            else
            {
                std::string strName;
                *pMsg >> strName;
                if (pShard && strName.size() < sizeof(pShard->szName))
                    strcpy_s(pShard->szName, sizeof(pShard->szName), strName.c_str());
                SMLog(SM_LOG_NOTIFY, "shard %u renamed -> ^4%s", (unsigned)wShardID, strName.c_str());
                g_SMAuditLog.Record("Shards", "Shard Data Ack", strName.c_str(), wOp, "Success", "Renamed");
            }
        }
        else
        {
            pMsg->SkipRemaining();
            SMLog(SM_LOG_WARNING, "change shard data rejected (0xB010)");
            g_SMAuditLog.Record("Shards", "Shard Data Ack", "Shard", wOp, "Failed", "Server refused");
        }
        RefreshLiveData();
        return true;
    }
    case OP_LAUNCH_ACK:
    case OP_SHUTDOWN_ACK:
    case OP_SHUTDOWN_SAVE_ACK:
    case OP_SERVICE_ACK:
    case OP_REFRESH_ARTICLE_ACK:
    case OP_REFRESH_FRANCHISE_IP_ACK:
    case OP_SHARD_NOTICE_ACK:
    {
        BYTE byRes = 0;
        if (pMsg->GetUnreadSize() >= 1)
            *pMsg >> byRes;
        pMsg->SkipRemaining();
        const char* pszStatus = (byRes == 1) ? "Success" : "Failed";
        SMLog(byRes == 1 ? SM_LOG_NOTIFY : SM_LOG_WARNING, "operation ack 0x%04X : %s", (unsigned)wOp, pszStatus);
        g_SMAuditLog.Record("CoreSMC", "Operation Reply", "DivisionManager", wOp, pszStatus, "");
        RefreshLiveData();
        return true;
    }
    default:
        return false;
    }
}

void CSMDashboardView::PaintDashboardCards(HDC hdc, int nW)
{
    const int pad = 16;
    const int gap = 12;
    const int cardH = 90;
    const int nCards = 6;
    int cardW = (nW - pad * 2 - gap * (nCards - 1)) / nCards;
    if (cardW < 100) cardW = 100;

    bool bConnected = (g_pSMNet && g_pSMNet->IsConnected() != 0);
    CERT_DIVISION* pDiv = g_ServerArchitecture.GetCurrentDivision();
    SM_DIVISION_STATUS* pDivSt = pDiv ? g_ServerArchitecture.GetDivisionStatus(pDiv->byID) : NULL;

    int nBodiesTotal = 0, nBodiesRunning = 0;
    DWORD dwLatSum = 0;
    int nLatCount = 0;
    ServerBodyList* pBodies = g_ServerArchitecture.GetServerBodyList();
    for (ServerBodyList::iterator it = pBodies->begin(); it != pBodies->end(); ++it)
    {
        SERVER_BODY* pB = *it;
        if (!pB) continue;
        ++nBodiesTotal;
        if (pB->nState == BODY_STATE_RUNNING)
            ++nBodiesRunning;
        SM_SERVER_FACULTY* pFac = g_ServerArchitecture.GetServerFaculty(pB->wID);
        if (pFac && pFac->dwResponseTime > 0)
        {
            dwLatSum += pFac->dwResponseTime;
            ++nLatCount;
        }
    }

    int nShardsTotal = 0, nShardsOp = 0;
    CertShardList* pShards = g_ServerArchitecture.GetShardList();
    for (CertShardList::iterator it = pShards->begin(); it != pShards->end(); ++it)
    {
        if (!*it) continue;
        ++nShardsTotal;
        if (g_ServerArchitecture.GetShardServiceType((*it)->wID) == SM_SHARD_SERVICE_OPERATING)
            ++nShardsOp;
    }

    int nMachTotal = 0, nMachOnline = 0;
    CertMachineList* pMachs = g_ServerArchitecture.GetMachineList();
    for (CertMachineList::iterator it = pMachs->begin(); it != pMachs->end(); ++it)
    {
        if (!*it) continue;
        ++nMachTotal;
        SERVER_BODY* pMM = g_ServerArchitecture.FindServerBody((*it)->wMachineManagerID);
        if (pMM && pMM->nState == BODY_STATE_RUNNING)
            ++nMachOnline;
    }

    char szUsers[32], szVisitors[48], szSvc[32], szShards[32], szMach[32], szLat[32];
    if (bConnected && pDivSt)
    {
        sprintf_s(szUsers, sizeof(szUsers), "%lu", (unsigned long)pDivSt->dwUserCount);
        sprintf_s(szVisitors, sizeof(szVisitors), "%lu", (unsigned long)pDivSt->dwDailyVisitors);
    }
    else
    {
        strcpy_s(szUsers, sizeof(szUsers), "--");
        strcpy_s(szVisitors, sizeof(szVisitors), "--");
    }

    char szTotSub[48];
    if (bConnected && pDivSt)
        sprintf_s(szTotSub, sizeof(szTotSub), "Total: %lu", (unsigned long)pDivSt->dwTotalVisitors);
    else
        strcpy_s(szTotSub, sizeof(szTotSub), "Not connected");

    if (nBodiesTotal > 0)
        sprintf_s(szSvc, sizeof(szSvc), "%d / %d", nBodiesRunning, nBodiesTotal);
    else
        strcpy_s(szSvc, sizeof(szSvc), "--");

    if (nShardsTotal > 0)
        sprintf_s(szShards, sizeof(szShards), "%d / %d", nShardsOp, nShardsTotal);
    else
        strcpy_s(szShards, sizeof(szShards), "--");

    if (nMachTotal > 0)
        sprintf_s(szMach, sizeof(szMach), "%d / %d", nMachOnline, nMachTotal);
    else
        strcpy_s(szMach, sizeof(szMach), "--");

    if (nLatCount > 0)
        sprintf_s(szLat, sizeof(szLat), "%lu ms", (unsigned long)(dwLatSum / (DWORD)nLatCount));
    else
        strcpy_s(szLat, sizeof(szLat), "Unpolled");

    int x = pad;
    int y = 56;
    RECT r0 = { x, y, x + cardW, y + cardH };
    DrawKpiCard(hdc, r0, "ONLINE PLAYERS", szUsers, bConnected ? "Live 0xB204 poll" : "Unavailable", CLR_ACCENT);

    x += cardW + gap;
    RECT r1 = { x, y, x + cardW, y + cardH };
    DrawKpiCard(hdc, r1, "DAILY VISITORS", szVisitors, szTotSub, CLR_INFO);

    x += cardW + gap;
    RECT r2 = { x, y, x + cardW, y + cardH };
    DrawKpiCard(hdc, r2, "SERVICES RUNNING", szSvc, "SM_BODY_STATE_RUNNING",
                (nBodiesTotal > 0 && nBodiesRunning == nBodiesTotal) ? CLR_SUCCESS : CLR_WARNING);

    x += cardW + gap;
    RECT r3 = { x, y, x + cardW, y + cardH };
    DrawKpiCard(hdc, r3, "SHARDS OPERATING", szShards, "Active shards", CLR_SUCCESS);

    x += cardW + gap;
    RECT r4 = { x, y, x + cardW, y + cardH };
    DrawKpiCard(hdc, r4, "MACHINES ONLINE", szMach, "MachineManagers", CLR_INFO);

    x += cardW + gap;
    RECT r5 = { x, y, x + cardW, y + cardH };
    DrawKpiCard(hdc, r5, "AVG LATENCY", szLat, nLatCount > 0 ? "Faculty 0xB005" : "Click Ping All", CLR_WARNING);
}

void CSMDashboardView::Paint(HDC hdc)
{
    RECT rc;
    GetClientRect(m_hWnd, &rc);
    int nW = rc.right - rc.left;
    int nH = rc.bottom - rc.top;
    if (nW <= 0 || nH <= 0)
        return;

    HDC hMemDC = CreateCompatibleDC(hdc);
    HBITMAP hBmp = CreateCompatibleBitmap(hdc, nW, nH);
    HGDIOBJ hOldBmp = SelectObject(hMemDC, hBmp);

    FillSolidRect(hMemDC, rc, CLR_BG_APP);

    const char* pszTitle = "Live Operations Dashboard";
    const char* pszSub   = "Real-time telemetry from DivisionManager (GlobalManager)";
    switch (m_nPage)
    {
    case SM_PAGE_SERVERS:  pszTitle = "Server Processes Control Hub";   pszSub = "Launch, shutdown, save-stop, service mode & latency checks"; break;
    case SM_PAGE_SHARDS:   pszTitle = "Shards & Live Configuration";    pszSub = "Live shard modes (0x7011), name & MaxUser updates (0x7010 -> Cert 0x6310)"; break;
    case SM_PAGE_MACHINES: pszTitle = "Machines Telemetry";             pszSub = "Physical/VM hosts and MachineManager PDH performance counters (0x7009)"; break;
    case SM_PAGE_NOTICE:   pszTitle = "Live In-Game Broadcast Notice";  pszSub = "Dispatches 0x7203 -> 0x4004 directly to running SR_ShardManager instances"; break;
    case SM_PAGE_SECURITY: pszTitle = "Security Groups & Permissions";  pszSub = "Authoritative permission matrix received from GlobalManager (0xB001 / 0x3306)"; break;
    case SM_PAGE_CONFIG:   pszTitle = "ServiceManager Configuration";   pszSub = "Loaded ServiceManager.cfg values and session metadata (credentials redacted)"; break;
    case SM_PAGE_AUDIT:    pszTitle = "Operator Audit History";         pszSub = "Chronological trail of all administrative actions sent during this session"; break;
    case SM_PAGE_TOPOLOGY: pszTitle = "Server Topology & Inter-Server Cords"; pszSub = "Live SERVER_CORD connectivity graph from 0xB002 / 0x2005"; break;
    case SM_PAGE_USERS:    pszTitle = "Online Users & Live Kick / Ban"; pszSub = "Query concurrent accounts (0x7200), disconnect/ban (0x7201) & character lookup (0x400A)"; break;
    case SM_PAGE_PLUGINS:  pszTitle = "Native Plugin Diagnostics";      pszSub = "Discovered SMPlugins\\*.dll modules, permission keys, and load status"; break;
    case SM_PAGE_EVENTS:   pszTitle = "Events & Live Shard Schedules";  pszSub = "Live _RefScheduleDefine & _Schedule management via SR_ShardManager (0x4019/0x401A/0x401B)"; break;
    }

    SetBkMode(hMemDC, TRANSPARENT);
    HGDIOBJ hOldFont = SelectObject(hMemDC, g_SMTheme.m_hFontTitle);
    SetTextColor(hMemDC, CLR_TEXT_PRIMARY);
    RECT rcTitle = { 16, 10, nW - 16, 34 };
    DrawTextA(hMemDC, pszTitle, -1, &rcTitle, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

    SelectObject(hMemDC, g_SMTheme.m_hFontSmall);
    SetTextColor(hMemDC, CLR_TEXT_SECONDARY);
    RECT rcSub = { 16, 33, nW - 16, 48 };
    DrawTextA(hMemDC, pszSub, -1, &rcSub, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

    if (m_nPage == SM_PAGE_DASHBOARD)
    {
        PaintDashboardCards(hMemDC, nW);
    }
    else if (m_nPage == SM_PAGE_NOTICE)
    {
        SelectObject(hMemDC, g_SMTheme.m_hFontBodyBold);
        SetTextColor(hMemDC, CLR_TEXT_SECONDARY);
        RECT r1 = { 16, 56, 300, 74 };
        DrawTextA(hMemDC, "Target Shard:", -1, &r1, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
        RECT r2 = { 16, 112, 300, 130 };
        DrawTextA(hMemDC, "Notice Message:", -1, &r2, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    }

    SelectObject(hMemDC, hOldFont);
    BitBlt(hdc, 0, 0, nW, nH, hMemDC, 0, 0, SRCCOPY);
    SelectObject(hMemDC, hOldBmp);
    DeleteObject(hBmp);
    DeleteDC(hMemDC);
}

LRESULT CSMDashboardView::HandleListCustomDraw(NMLVCUSTOMDRAW* pDraw)
{
    DWORD dwStage = pDraw->nmcd.dwDrawStage;
    if (dwStage == CDDS_PREPAINT)
        return CDRF_NOTIFYITEMDRAW;
    if (dwStage == CDDS_ITEMPREPAINT)
        return CDRF_NOTIFYSUBITEMDRAW;
    if (dwStage != (CDDS_ITEMPREPAINT | CDDS_SUBITEM))
        return CDRF_DODEFAULT;

    HWND hList = pDraw->nmcd.hdr.hwndFrom;
    int nRow = (int)pDraw->nmcd.dwItemSpec;
    bool bEven = ((nRow & 1) == 0);
    pDraw->clrTextBk = bEven ? CLR_BG_SURFACE : CLR_BG_CARD;
    pDraw->clrText = CLR_TEXT_PRIMARY;

    char szText[64] = { 0 };
    LVITEMA item;
    memset(&item, 0, sizeof(item));
    item.iSubItem = pDraw->iSubItem;
    item.pszText = szText;
    item.cchTextMax = sizeof(szText);
    SendMessageA(hList, LVM_GETITEMTEXTA, nRow, (LPARAM)&item);

    if (!_stricmp(szText, "Running") || !_stricmp(szText, "Operating") ||
        !_stricmp(szText, "GRANTED") || !_stricmp(szText, "Yes") ||
        !_stricmp(szText, "Success") || !_stricmp(szText, "Connected") ||
        !_stricmp(szText, "Loaded"))
    {
        pDraw->clrText = CLR_SUCCESS;
    }
    else if (!_stricmp(szText, "Standby") || !_stricmp(szText, "Examine") || !_stricmp(szText, "Sent"))
    {
        pDraw->clrText = CLR_WARNING;
    }
    else if (!_stricmp(szText, "Offline") || !_stricmp(szText, "Closed") ||
             !_stricmp(szText, "DENIED") || !_stricmp(szText, "Failed") ||
             !_stricmp(szText, "Hidden") || !_stricmp(szText, "Down"))
    {
        pDraw->clrText = CLR_DANGER;
    }
    return CDRF_NEWFONT;
}

LRESULT CALLBACK CSMDashboardView::WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    CSMDashboardView* pThis = NULL;
    if (uMsg == WM_NCCREATE)
    {
        CREATESTRUCTA* pCs = (CREATESTRUCTA*)lParam;
        pThis = (CSMDashboardView*)pCs->lpCreateParams;
        SetWindowLongPtrA(hWnd, GWLP_USERDATA, (LONG_PTR)pThis);
        pThis->m_hWnd = hWnd;
    }
    else
    {
        pThis = (CSMDashboardView*)GetWindowLongPtrA(hWnd, GWLP_USERDATA);
    }
    if (pThis)
        return pThis->HandleMessage(uMsg, wParam, lParam);
    return DefWindowProcA(hWnd, uMsg, wParam, lParam);
}

LRESULT CSMDashboardView::HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_SIZE:
        LayoutControls(LOWORD(lParam), HIWORD(lParam));
        InvalidateRect(m_hWnd, NULL, FALSE);
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(m_hWnd, &ps);
        Paint(hdc);
        EndPaint(m_hWnd, &ps);
        return 0;
    }
    case WM_CTLCOLOREDIT:
    {
        HDC hdcEdit = (HDC)wParam;
        SetTextColor(hdcEdit, CLR_TEXT_PRIMARY);
        SetBkColor(hdcEdit, CLR_BG_SURFACE);
        return (LRESULT)g_SMTheme.m_hBrSurface;
    }
    case WM_CTLCOLORSTATIC:
    case WM_CTLCOLORBTN:
    {
        HDC hdcCtrl = (HDC)wParam;
        SetTextColor(hdcCtrl, CLR_TEXT_PRIMARY);
        SetBkColor(hdcCtrl, CLR_BG_APP);
        return (LRESULT)g_SMTheme.m_hBrApp;
    }
    case WM_NOTIFY:
    {
        NMHDR* pHdr = (NMHDR*)lParam;
        if (pHdr && pHdr->code == NM_CUSTOMDRAW)
            return HandleListCustomDraw((NMLVCUSTOMDRAW*)lParam);
        if (pHdr && pHdr->code == NM_DBLCLK && pHdr->hwndFrom == m_hPluginList)
        {
            ActionOpenSelectedPlugin();
            return 0;
        }
        if (pHdr && pHdr->code == NM_DBLCLK && pHdr->hwndFrom == m_hEvtDefList)
        {
            ActionQueryEventSchedules();
            return 0;
        }
        break;
    }
    case WM_COMMAND:
    {
        WORD wId = LOWORD(wParam);
        WORD wCode = HIWORD(wParam);
        if (wCode == EN_CHANGE && (wId == IDC_SRV_FILTER || wId == IDC_SEC_FILTER || wId == IDC_TOPO_FILTER))
        {
            RefreshLiveData();
            return 0;
        }
        if (wCode == CBN_SELCHANGE && wId == IDC_SRV_SHARD_COMBO)
        {
            LRESULT nSel = SendMessageA(m_hSrvShardCombo, CB_GETCURSEL, 0, 0);
            if (nSel != CB_ERR)
                m_wShardFilter = (WORD)SendMessageA(m_hSrvShardCombo, CB_GETITEMDATA, nSel, 0);
            RefreshLiveData();
            return 0;
        }
        switch (wId)
        {
        case IDC_DASH_PING_ALL:      ActionPingAllBodies(); return 0;
        case IDC_DASH_POLL_MACHINES: ActionPollMachines(); return 0;
        case IDC_DASH_QUERY_SHARDS:  ActionQueryShardModes(); return 0;
        case IDC_DASH_REFRESH_ART:   ActionRefreshArticles(); return 0;
        case IDC_DASH_REFRESH_IP:    ActionRefreshFranchiseIP(); return 0;

        case IDC_SRV_START:          ActionSelectedBodyLaunch(); return 0;
        case IDC_SRV_STOP:           ActionSelectedBodyStop(false); return 0;
        case IDC_SRV_SAVESTOP:       ActionSelectedBodyStop(true); return 0;
        case IDC_SRV_INSVC:          ActionSelectedBodyService(true); return 0;
        case IDC_SRV_OUTSVC:         ActionSelectedBodyService(false); return 0;
        case IDC_SRV_PING:           ActionSelectedBodyPing(); return 0;
        case IDC_SRV_BATCH_START:    ActionBatchShardBodies(true); return 0;
        case IDC_SRV_BATCH_STOP:     ActionBatchShardBodies(false); return 0;

        case IDC_SHARD_OPERATING:    ActionSelectedShardServiceType(SM_SHARD_SERVICE_OPERATING); return 0;
        case IDC_SHARD_EXAMINE:      ActionSelectedShardServiceType(SM_SHARD_SERVICE_EXAMINE); return 0;
        case IDC_SHARD_HIDDEN:       ActionSelectedShardServiceType(SM_SHARD_SERVICE_HIDDEN); return 0;
        case IDC_SHARD_APPLY_NAME:   ActionSelectedShardRename(); return 0;
        case IDC_SHARD_APPLY_MAX:    ActionSelectedShardMaxUser(); return 0;

        case IDC_MACH_POLL:          ActionPollMachines(); return 0;
        case IDC_NOTICE_SEND_BTN:    ActionSendBroadcastNotice(); return 0;

        case IDC_USER_QUERY_BTN:     ActionQueryOnlineUsers(); return 0;
        case IDC_USER_BAN_BTN:       ActionBanSelectedUser(); return 0;
        case IDC_USER_CHAR_BTN:      ActionLookupCharOnline(); return 0;
        case IDC_EVT_QUERY_DEFS_BTN:   ActionQueryEventDefines(); return 0;
        case IDC_EVT_QUERY_SCHEDS_BTN: ActionQueryEventSchedules(); return 0;
        case IDC_EVT_DEL_SCHED_BTN:    ActionDeleteSelectedSchedule(); return 0;
        case IDC_PLUGIN_OPEN_BTN:    ActionOpenSelectedPlugin(); return 0;
        case IDC_CFG_SAVE_BTN:       ActionSaveServiceManagerCfg(); return 0;

        case IDC_AUDIT_EXPORT:       ActionExportAudit(); return 0;
        case IDC_AUDIT_CLEAR:        g_SMAuditLog.Clear(); RefreshLiveData(); return 0;
        }
        break;
    }
    }
    return DefWindowProcA(m_hWnd, uMsg, wParam, lParam);
}

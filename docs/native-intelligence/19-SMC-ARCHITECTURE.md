# 19 — Original Native OpenVSRO SMC Complete Architecture Audit

**Target Application:** `JMX_CommonServers/Tools/ServiceManager/SMC/` (`smc.exe`), `Framework/`, `CommonGuiControl/`, and 16 `Plugins/*.dll`.
**Project File:** `ide/SMC.vcxproj` + `targets.py` (`smc`, `smc_all`).

## 1. Source Component Inventory

- **Core Executable (`SMC/`, 16 files):** `WinMain.cpp`, `FrameWindow.h/.cpp`, `LoginDlg.h/.cpp`, `LogWindow.h/.cpp`, `ServerArchitecture.h/.cpp`, `SMNet.h/.cpp`, `SMProcess.h/.cpp`, `SMCSetting.cpp`, `SMC.rc`, `resource.h`.
- **Plugin Framework (`Framework/`, 11 files):** `ISMPlugin.h`, `ISMNet.h`, `ISMServerArchitecture.h`, `SMCSetting.h`, `SMLog.h/.cpp`, `TabItem.h`, `TabWindow.h/.cpp`, `WindowClass.h/.cpp`.
- **Shared GUI DLL (`CommonGuiControl/`, 7 files):** `AlarmWindow.h/.cpp`, `CommonGuiControl.def` (exports `CAlarmWindow` by ordinal).
- **16 Native Plugins (`Plugins/`, ~290 files):** `ServerControl`, `Security`, `Notice`, `SR_Notice`, `SR_Scheduler`, `SR_UserData`, `SR_UserEdit`, `SR_UserLog`, `SR_UserPunishment` (+ `MailSender.dll`), `SR_Statistics`, `UserControl`, `UserStatistics`, `ConcurrentUserLog`, `IPBlock`, `CAS`, `ModulePatch` (+ `VerData.dll`), plus shared `Plugins/Common/`.

## 2. Native Execution & Message Flow

```mermaid
sequenceDiagram
    participant Op as Operator
    participant Win as WinMain / CLoginDlg
    participant Frame as CFrameWindow (UI Thread)
    participant Net as CSMNet / CSMProcess (BSNet Worker)
    participant GM as GlobalManager (TCP 15880)
    participant Shard as SR_ShardManager
    participant Plug as SMPlugins/*.dll (ISMPlugin)

    Op->>Win: Launch smc.exe 1 & Enter UserID/PW/SSNumber2
    Win->>Frame: Create() -> g_SMNet.Start(m_hWnd)
    Net->>GM: Connect + BSNet DH/Blowfish Handshake
    Net->>GM: 0x2001 {"ServiceManager", 0}
    GM-->>Net: 0x2001 {"GlobalManager", ...}
    Net->>GM: 0x7001 {UserID, MD5(PW), MD5(SS2), Version=24}
    GM-->>Net: 0xB001 (Massive: SecGroup, DivisionID, SecTables)
    Net->>GM: 0x7002 (Request Architecture)
    GM-->>Net: 0xB002 (Massive: Modules/Divisions/Farms/Shards/Machines/Bodies/Cords)
    loop Every 1666ms (OnTimer 0x2007)
        Net->>GM: 0x7204 (Poll User Counts) + 0x2002 KeepAlive (5000ms)
        GM-->>Frame: 0xB204 -> g_ServerArchitecture.OnUserCount()
    end
    GM-->>Frame: 0x2005 (Live Body/Cord Status) & 0x3306 (Security Refresh)
    Frame->>Plug: LoadPlugins() -> CreatePlugin(&sPluginCreateInfo)
    Plug->>Net: SendMsg() or SendMsgToShardManager(0x7203)
    Net->>GM: Forward 0x7203 -> Shard (0x4xxx)
    Shard-->>GM: Reply 0x8xxx -> 0xB203
    Net-->>Frame: WM_SM_DISPATCH -> ISMPlugin::OnMsg()
```

## 3. Identified Original SMC UX & Operational Deficiencies (Pre-Transformation)

1. **Manual Plugin Loading:** Operators had to click `Application > LoadPlugins` after login; plugins did not auto-load on `0xB002` completion.
2. **No Dashboard or Live Infrastructure Overview:** No consolidated view of Division/Farm/Shard/Machine/Process health, live concurrent user counts, daily/total visitors, response latency (`SM_SERVER_FACULTY`), or cord link health (`CountServerCords`).
3. **Flat Yellow Tab Strip (`CTabWindow`):** Cramped single-row yellow tabs become unreadable when 10–16 plugins are loaded; no categorized sidebar, no search/filter, no status badges.
4. **No Quick Operational Controls in Core Frame:** Launching/stopping/in-service/out-of-service, faculty pings, machine status polling, shard service type toggles, or live broadcast notices required digging into nested plugin dialogs.
5. **Plain Log Pane (`CLogWindow`):** No severity filtering (All / Notify / Warning / Fatal), no search box, no pause/auto-scroll toggle, no operator audit history separation.
6. **Hard Modal Disconnect Crash-Exit:** `OnDisconnected` immediately popped a blocking `MessageBoxA` and terminated `smc.exe` without showing connection diagnostics or offering clean review of logs.
7. **Empty Placeholder Menus:** `SMC.rc` had dead top-level menu items `&View` (`-1`) and `&Help` (`-1`) that did nothing.

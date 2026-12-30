# 34 — Native OpenVSRO SMC Redesign & Implementation Report (Phases 13–16)

> **Evidence Status**: All SMC code changes were implemented directly inside the original native Win32 C++ SMC (`JMX_CommonServers/Tools/ServiceManager/SMC/`) and synchronized into `targets.py`, `ide/SMC.vcxproj`, and `ide/SMC.vcxproj.filters`. Windows MSVC v145 x64 compilation (`build.cmd smc_all`) was **VERIFIED PASSING** via GitHub Actions (`windows-2025`, 0 errors, 0 warnings across all SMC files; initial release `v0.0.1` run `#52612083221` + subsequent CI run for the Phase 14b operational expansion). Live runtime execution against a running OpenVSRO server farm and SQL Server (`127.0.0.1:1433`) remains `BLOCKED` in this Linux sandbox.

---

## 1. Design Principles & Non-Negotiable Constraints Honored

1. **Original Native Desktop SMC Only**: All upgrades live directly inside `JMX_CommonServers/Tools/ServiceManager/SMC/`. No web/Electron/Blazor replacement or external SMC repository was introduced.
2. **100% Native Plugin ABI Preservation**: Zero files inside `JMX_CommonServers/Tools/ServiceManager/Framework/` were modified. `ISMPlugin` (5 slots), `ISMNet` (13 slots), `ISMServerArchitecture` (35 slots), `sPluginCreateInfo` (including `pfnWireHandleFromPtr`/`pfnWireHandleToPtr`), `sSMCSetting` (`0x530` B), `CTabWindow`, and `SM_CREATE_PLUGIN_EXPORT` remain 100% compatible with all 16 existing native `SMPlugins\*.dll` plugins.
3. **Zero Placeholders or Fake Metrics**: Every KPI card, server row, cord row, shard row, machine counter, online account row, plugin row, permission row, and control button reads/writes real `g_ServerArchitecture`, `g_pSMNet`, and `g_SMCSetting` data or explicitly displays `--` / `Unpolled` / `Not connected`.
4. **Backend Permission Enforcement & Credential Hygiene**: Every administrative button checks `g_ServerArchitecture.HasPermission(...)` before sending a packet and logs denied attempts to `g_SMAuditLog`. Passwords, MD5 hashes, and `SSNumber2` are never rendered in the Configuration Viewer or written to logs/exports (`[REDACTED - Never displayed]`).

---

## 2. Implemented Files & Component Architecture

### New Native Modules (`JMX_CommonServers/Tools/ServiceManager/SMC/`)

| File | Responsibility |
|---|---|
| `SMTheme.h` / `SMTheme.cpp` | Dark Operations GDI visual design system (`#0F172A` shell, `#111827` sidebar, `#1E293B` elevated cards, semantic Cobalt/Emerald/Amber/Crimson accents), ClearType `Segoe UI` + `Consolas` font hierarchy, `_WIN32_WINNT=0x0500` guards, double-buffered KPI card, rounded card, status pill, and dark `ListView` styling helpers. |
| `SMAuditLog.h` / `SMAuditLog.cpp` | Thread-safe (`CRITICAL_SECTION`) operator management audit trail recording `{Timestamp, Operator, Module, Action, Target, Opcode, Result, Details}` up to 5,000 session entries with one-click TSV export (`SMCAuditHistory_[YYYY-MM-DD HH-MM-SS].tsv`). |
| `SMNavSidebar.h` / `SMNavSidebar.cpp` | Double-buffered custom-drawn collapsible navigation rail (`236px` wide) with live case-insensitive search filter, **6 operational categories** (`OVERVIEW`, `INFRASTRUCTURE`, `EVENTS & NOTICES`, `ADMINISTRATION`, `MONITORING & LOGS`, `SECURITY & SYSTEM`), live operational badges (servers, shards, cords, plugins), and domain-grouped auto-discovery of authorized `SMPlugins\*.dll` modules. |
| `SMDashboardView.h` / `SMDashboardView.cpp` | **11-page native Win32 Operations Workspace** with live data, custom-drawn semantic color-coded `ListView` rows, shard/text filters, confirmation prompts for destructive actions, permission gates, and fallback reply handlers (`HandleFallbackReply` + `HandleFallbackMassiveReply`) when no plugin consumes core opcodes. |

### Upgraded Existing Native Files

| File | Improvements |
|---|---|
| `FrameWindow.h` / `FrameWindow.cpp` | Upgraded 1024×768 legacy split frame to 1360×840 Dark Operations Shell: custom 44px top header bar (brand mark, live breadcrumb, Warning/Fatal alert pill, Division pill, Operator + SecurityGroup pill, real `CONNECTED`/`OFFLINE` pill), collapsible left `CSMNavSidebar`, unified center workspace seamlessly switching between `CSMDashboardView` and `CTabWindow` (for native plugins), docked collapsible bottom `CLogWindow` with a 30px filter toolbar (`All Levels`/`Notify`/`Warnings`/`Fatal`, live search box, `Save Log`, `Clear`), automatic authorized plugin loading on `WM_SM_ARCH_READY`, 2-second live UI refresh timer, working `View` and `Help` menus, and graceful disconnect handling. |
| `LogWindow.h` / `LogWindow.cpp` | Added backing `SM_LOG_ENTRY` ring buffer (up to 4,000 entries), live severity + substring filtering (`SetFilter`), warning/fatal counters (`GetWarningCount`/`GetFatalCount`), dark `Consolas` monospace styling, fixed `"warnning"` typo to `"warning"`, and clean `^0..^9` color stripping in `CFrameWindow::OnNotify`. |
| `SMProcess.h` / `SMProcess.cpp` | Added `WM_SM_ARCH_READY` (`0x4F3`), posted immediately after `g_ServerArchitecture.Build(pMassive)` completes in `OnMsg_B002`, triggering automatic plugin discovery, initial telemetry poll, and dashboard population without changing any wire bytes. |
| `resource.h` / `SMC.rc` | Replaced inert `&View` and `&Help` menu stubs with functional popups (`Live Dashboard`, `Toggle Navigation Sidebar`, `Toggle Log Console`, `Poll Live Telemetry Now`, `Refresh Current View`, `Export Audit History...`, `About OpenVSRO SMC...`) and upgraded `IDD_LOGIN` to clean `Segoe UI` layout while preserving all existing control IDs. |
| `targets.py`, `ide/SMC.vcxproj`, `ide/SMC.vcxproj.filters` | Registered `SMTheme.cpp/.h`, `SMAuditLog.cpp/.h`, `SMNavSidebar.cpp/.h`, and `SMDashboardView.cpp/.h` in both Ninja (`targets.py`) and Visual Studio (`ide/SMC.vcxproj` + `.filters`). |

---

## 3. Built-In Native Workspace Pages (12 Pages) & Real Protocol Wiring

| # | Page | Real Data Source | Real Control Actions & Verified Wire Opcodes |
|---|---|---|---|
| **0** | **Live Dashboard** | `GetDivisionStatus`, `GetServerBodyList`, `GetShardList`, `GetMachineList`, `GetServerFaculty` (`0xB204`, `0x2005`, `0xB005`) | 6 live KPI cards + quick actions: Ping All (`0x7005`), Poll Machines (`0x7009`), Query Shards (`0x7012`), Refresh Launcher Notices (`0x7202`), Refresh Franchise IP (`0x7205`, permission `Refresh Franchise IP`). |
| **1** | **Server Processes** | `GetServerBodyList` + `CountServerCords` + `GetServerFaculty` | Shard dropdown + live text filter; Launch (`0x7006`), Stop (`0x7007`), Save & Stop GS (`0x7308`), In-Service (`0x7008` op=1), Out-of-Service (`0x7008` op=2), Ping Body (`0x7005`), plus single-shard batch **Start Shard** / **Stop Shard** (uses `0x7308` for `SR_GameServer` bodies). Gated by `ServerProcess_Launch_Shutdown` / `Service_Start_Stop` / `ServerProcess_All`. |
| **2** | **Shards & Config** | `GetShardList`, `GetShardStatus`, `GetShardServiceType` | Set Operating/Examine/Hidden (`0x7011`, permission `Change Shard ServiceType`), Rename Shard (`0x7010` `byType=0`, <=16 chars) and Set MaxUser (`0x7010` `byType=1`, 1..65535, permission `Change Shard Data` -> Cert `0x6310`). |
| **3** | **Machines Telemetry** | `GetMachineList`, `FindServerBody(wMachineManagerID)`, `GetMachineStatus` | Poll All Machines (`0x7009` with `pMM->wID` -> `0xB009` `adw[8]` PDH counters). |
| **4** | **Broadcast Notice** | `GetShardList` + `FindServerBody(wManagerID)` | Target Single or All Running Shards -> `0x7203` relay wrapping `0x4004` to `SR_ShardManager` (gated by `SMC_Plugin_SR_Notice` / `ServerProcess_All`). |
| **5** | **Security & Roles** | `GetSecurityDescList` + `HasPermission` (`0xB001` / `0x3306`) | Live search filter showing exact `GRANTED` / `DENIED` status for every security description in the current operator's group. |
| **6** | **Configuration** | `g_SMCSetting` (`ServiceManager.cfg`) + `FindSecurityGroup` | Live configuration inspector & validated `ServiceManager.cfg` editor (`DivisionManagerIP`, `Port`, `ApplyAutoStartService`) with automatic `.bak` backup, verbatim preservation of non-SMC plugin sections, audit logging, and redacted credentials. |
| **7** | **Audit History** | `g_SMAuditLog` | Reverse-chronological table of all session operations, results, and opcodes + `Export TSV` and `Clear History`. |
| **8** | **Topology & Cords** | `GetServerCordList` + `FindServerBody` (`0xB002` / `0x2005`) | Searchable live table of every inter-server `SERVER_CORD` (`Cord ID`, `From Body`, `To Body`, `Public`/`Private`, `Connected`/`Down`, `Session ID`). |
| **9** | **Online Users & Kick** | GlobalManager `0x7200` -> massive `0xB200`; ShardManager `0x7203` -> `0x400A` -> massive `0x800A` | Wildcard query (`*` or username) listing live concurrent accounts (`JID`, `Account ID`, `Shard`, `IP`, `Content ID`, `Login Time`), permission-gated `Kick / Ban User` (`0x7201` -> `0xB201`, `ConcurrentUser_BAN`), and live cross-shard online Character Name -> JID lookup (`0x400A` tag `0x53`). |
| **10** | **Plugin Manager** | `SMPlugins\*.dll` scan during `LoadPlugins()` | Diagnostic inventory of every discovered plugin DLL, tab name, `SMC_Plugin_<name>` permission key, and `Loaded` / `DENIED` / `Failed` status, plus double-click or button launch into the plugin's native `CTabWindow` view. |
| **11** | **Events & Schedules** | `SR_ShardManager` via `0x7203` -> `0x4019` (`_RefScheduleDefine`), `0x401A` (`_Schedule`), `0x401B` (`SH_CHANGE_DELETE`) | Live shard event define explorer, active schedule inspector (valid window, rule type, start/duration, params), and confirmed live schedule deletion (`SMC_Plugin_SR_Scheduler` / `ServerProcess_All`), mirrored non-destructively alongside `SR_Scheduler.dll`. |
| **—** | **Native Plugins (`SMPlugins\*.dll`)** | `CTabWindow` host (`SM_PAGE_PLUGIN_BASE + idx`) | Auto-classified into their matching operational sidebar categories (`ServerControl`, `ModulePatch`, `Notice`, `SR_Notice`, `SR_Scheduler`, `UserControl`, `SR_UserEdit`, `SR_UserData`, `SR_UserPunishment`, `CAS`, `SR_Statistics`, `SR_UserLog`, `UserStatistics`, `ConcurrentUserLog`, `Security`, `IPBlock`). |

---

## 4. Verification Summary

| Check | Status | Details |
|---|---|---|
| `targets.py` Python AST & `ide/SMC.vcxproj*` XML | **PASSED** | Clean parse; all 4 new `.cpp`/`.h` pairs registered in Ninja and Visual Studio projects. |
| Header `#include` resolution, unique handlers & symbol cross-check | **PASSED** | All 16 SMC files checked (`0` errors). |
| `python3 -I tools/check_reinvention.py` | **PASSED** | `check_reinvention: clean`. |
| Framework ABI untouched (`git diff Framework/`) | **PASSED** | `0` modified lines in `JMX_CommonServers/Tools/ServiceManager/Framework/`. |
| **Automated Native Unit Tests (`tests/SMCCoreTest.cpp`)** | **PASSED (Linux CI)** | Compiles and runs on GitHub Actions `ubuntu-latest` GCC 14 (`ninja -f build/linux/build.ninja servers tests`), testing wire struct sizes, `0xB001`/`0xB002`/`0x2005`/`0xB204`, `CSMAuditLog` TSV export, `0x7010`/`0xB012` framing, and `0xB200`/`0x800A`/`0x8019` `CMassiveMsg::AppendFrom` dual-consumer mirroring. |
| **Windows MSVC v145 CI Build (`build.cmd smc_all`)** | **PASSED (CI)** | Verified on GitHub Actions `windows-2025` runner (MSVC v145 x64 C++20 `/W3`, `0` errors & `0` SMC warnings across `smc.exe` + all `16` `SMPlugins\*.dll`; Releases `v0.0.1`..`v0.0.4`+). |
| Live Runtime & SQL Server Integration Test | **BLOCKED** | No live `GlobalManager`/`SR_ShardManager` or SQL Server at `127.0.0.1:1433` in Linux sandbox. |

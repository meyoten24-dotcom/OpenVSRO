# 21 — Premium Native OpenVSRO SMC Transformation Specification

**Target:** Original native Win32 C++ `JMX_CommonServers/Tools/ServiceManager/SMC/` (`smc.exe`), preserving 100% ABI compatibility with `ISMPlugin`, `ISMNet`, `ISMServerArchitecture`, `sSMCSetting`, `sPluginCreateInfo`, and all 16 `SMPlugins/*.dll`.

## 1. Visual Design System (Commercial-Grade Dark Operations Theme)

- **Native Win32 + Custom GDI Double-Buffered Drawing** (zero webviews, zero Electron, zero external DLL dependencies beyond standard `gdi32`/`user32`/`comctl32`):
  - **Canvas / Surface Palette:**
    - App Shell Background: `#0F172A` (Deep Slate Navy)
    - Sidebar & Top Toolbar: `#111827` / `#1E293B` (Elevated Charcoal Slate)
    - Card / Panel Surface: `#1E293B` with `#334155` 1px crisp borders
    - Primary Text: `#F8FAFC`, Secondary Text: `#94A3B8`, Muted: `#64748B`
    - Brand Accent: `#3B82F6` (Electric Cobalt) / Hover `#2563EB`
    - Semantic Status Colors: Running/Online `#22C55E` (Emerald), Warning/Examine `#F59E0B` (Amber), Fatal/Stopped/Down `#EF4444` (Crimson), Info/Relay `#38BDF8` (Sky).
  - **Typography:** Crisp `"Segoe UI"` (falling back to locale font) with ClearType (`CLEARTYPE_QUALITY`), distinct hierarchy (18px page header, 13px section titles, 11px body/tables, 10px badges/monospace telemetry).

## 2. Main Application Shell Layout (`1360x840` resizable)

```text
+---------------------------------------------------------------------------------------------------+
| [OPENVSRO SMC]  Division: <Name> | Shard: [All / Selector v] | ● Connected (15880) | Op: <UserID> |
| Breadcrumb: Infrastructure > Dashboard       [Search modules / servers...]  [Ping All] [Reload]   |
+-------------------------+-------------------------------------------------------------------------+
| NAVIGATION SIDEBAR      | MAIN WORKSPACE (Switches seamlessly between Native Views & Plugin HWNDs)|
| [Filter navigation...]  |                                                                         |
|                         |  [VIEW 1: LIVE OPERATIONS DASHBOARD]                                    |
| > OVERVIEW              |   KPI Cards: Online Players | Daily/Total Visitors | Services Up/Total  |
|   * Dashboard           |              Machines Online | Shards Operating | Avg Faculty Latency   |
|   * Server Control Hub  |   Live Server Process Table (BodyID, Module, Machine, Shard, State,     |
|   * Shards & Config     |   Cords Up/Down, Latency ms) + One-Click Actions (Permission-Gated):    |
|   * Machines Telemetry  |   [Start Process 0x7006] [Stop 0x7007] [Graceful Save 0x7308]           |
|                         |   [In-Service 0x7008] [Out-of-Service 0x7008] [Ping 0x7005]             |
| > LIVE GAMEPLAY & OPS   |                                                                         |
|   * Quick Notice (0x4004|  [VIEW 2: SHARDS & LIVE CONFIGURATION]                                  |
|   * Suspected Users     |   Real Shard Table (Name, MaxUser, Users, ServiceType, ManagerBody)     |
|   * ServiceManager.cfg  |   Live Editors: Set Operating/Examine/Hidden (0x7011), Rename/MaxUser   |
|                         |   (0x7010), Refresh Articles (0x7202), Refresh Franchise IP (0x7205)    |
| > NATIVE PLUGINS (AUTO) |                                                                         |
|   * ServerControl       |  [VIEW 3: QUICK GAMEPLAY & ADMIN TOOLS]                                 |
|   * Security            |   Send Live In-Game Shard Notice (0x7203 -> 0x4004)                     |
|   * SR_Scheduler        |   Suspected User Monitor & Query (0x7203 -> 0x4014)                     |
|   * SR_UserData / Edit  |   Security Permissions Inspector (Real _SecurityDescription* tables)    |
|   * SR_UserPunishment   |   ServiceManager.cfg Live Viewer                                        |
|   * Notice / SR_Notice  |                                                                         |
|   * CAS / IPBlock / ... |  [VIEW 4: HOSTED NATIVE PLUGIN WORKSPACE]                               |
|                         |   Seamlessly embeds any loaded ISMPlugin::GetHWnd() full-bleed inside   |
| > DIAGNOSTICS           |   the workspace while preserving m_TabWindow as parent for 100% ABI!    |
|   * Activity & Audit    |                                                                         |
+-------------------------+-------------------------------------------------------------------------+
| LOG CONSOLE [All | Notify | Warning | Fatal] [Filter text...] [Save] [Clear] [Export Audit]       |
|  16:40:12  NOTIFY   Connected to GlobalManager 192.168.1.121:15880 (Division: SRO_Main)           |
+---------------------------------------------------------------------------------------------------+
```

## 3. Strictly Real Operations — Zero Fake Data

- Every KPI card reads live `g_ServerArchitecture` state (`SM_DIVISION_STATUS`, `SM_SHARD_STATUS`, `SM_SERVER_FACULTY`, `SM_MACHINE_STATUS`, `SERVER_BODY`, `SERVER_CORD`). When disconnected or not yet polled, displays `"Unavailable"` / `"--"`.
- Every action button enforces `g_ServerArchitecture.HasPermission(...)` **both** visually AND before packet dispatch (and backend GlobalManager/ShardManager still enforces authoritative authorization!):
  - Process Launch / Stop / Save-Shutdown (`0x7006` / `0x7007` / `0x7308`): checks `ServerProcess_Launch_Shutdown` or `ServerProcess_All`, requires confirmation dialog for dangerous stops.
  - Service In / Out (`0x7008`): checks `Service_Start_Stop` or `ServerProcess_All`.
  - Shard Service Type (`0x7011`) & Shard Data (`0x7010`): checks `Change Shard ServiceType` / `Change Shard Data`.
  - Refresh Franchise IP (`0x7205`): checks `Refresh Franchise IP`.
  - Live In-Game Shard Notice (`0x7203` → `0x4004`): requires connected shard + operator confirmation.
- Every operator action is recorded in a structured **Operator Audit History** (`CAuditLog`: timestamp, operator `szUserID`, module, action, target, opcode, result) exportable to TSV/CSV.
- **Auto-Load Plugins on `0xB002`:** Automatically loads all authorized `SMPlugins/*.dll` upon architecture receipt (while keeping manual `Application > LoadPlugins` menu working if re-triggered).

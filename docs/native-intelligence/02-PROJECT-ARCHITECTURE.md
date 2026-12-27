# 02 — Complete Project Architecture (Startup to Shutdown)

**Authoritative Target:** OpenVSRO vSRO 1.188 (x64, MSVC v145 / Visual Studio 2026, C++20, static CRT `/MT`).
**Evidence Basis:** Source-verified across `JMX_Library/`, `JMX_ServerFramework/`, `JMX_CommonServers/`, `SilkroadOnline/`, `Common/Framework/`, `targets.py`, and `JMX_ServerFramework/FRAMEWORK.md`.

## 1. End-to-End Ecosystem Topology

```mermaid
flowchart TB
    subgraph ClientTier["Client Tier (SilkroadOnline/Client)"]
        Launcher["Silkroad.exe (Launcher)"]
        Replacer["Replacer.exe (Patcher)"]
        Client["sro_client.exe (Native DX9 Client)"]
        GFX["GFXFileManager.dll (PK2 VFS)"]
        Launcher --> GFX
        Client --> GFX
        Launcher -. spawns .-> Replacer
        Launcher -. launches .-> Client
    end
    subgraph MgmtTier["Management Tier (ServiceManager)"]
        SMC["smc.exe (Native Win32 Console)"]
        CGUI["CommonGuiControl.dll"]
        Plugins["SMPlugins/*.dll (16 Native Plugins)"]
        SMC --> CGUI
        SMC --> Plugins
    end
    subgraph CoreInfra["Core Farm Infrastructure"]
        Cert["CertificationServer.exe"]
        Global["GlobalManager.exe (DivisionMgr)"]
        Machine["MachineManager.exe"]
        Farm["FarmManager.exe"]
        Gateway["GatewayServer.exe"]
        Download["DownloadServer.exe"]
        Agent["AgentServer.exe"]
    end
    subgraph GameTier["Gameplay Tier"]
        Shard["SR_ShardManager.exe"]
        Game["SR_GameServer.exe"]
    end
    subgraph DBTier["SQL Server Databases (ODBC)"]
        DBCert[("Certification DB")]
        DBAcc[("SRO_VT_ACCOUNT")]
        DBShard[("SRO_VT_SHARD")]
        DBLog[("SRO_VT_SHARDLOG")]
    end
    Cert --> DBCert
    Cert --> DBAcc
    Global --> Cert
    Global --> DBAcc
    Gateway --> DBAcc
    Shard --> DBShard
    Shard --> DBLog
    Game --> DBShard
    Game --> DBLog
    SMC <== "TCP 15880 (0x7001/0xB001, 0x7203 Relay)" ==> Global
    Global <--> Machine
    Global <--> Farm
    Global <--> Gateway
    Global <--> Download
    Farm <--> Shard
    Farm <--> Agent
    Shard <--> Game
    Agent <--> Game
    Launcher <--> Gateway
    Launcher <--> Download
    Client <--> Gateway
    Client <--> Agent
```

## 2. Authoritative Process Catalog

| Process Executable | Source Root | Entry Point | Core App / Process Classes | Network Role | Database Role |
|---|---|---|---|---|---|
| `CertificationServer.exe` | `JMX_CommonServers/CertificationServer/` | `WinMain` | `CCertificationApp`, `CCertificationMainProcess`, `CCertDB`, `CBillingHttpServer` | Cert root listener + HTTP billing | `Certification` DB (9 tables) + `Account` DB (`_GetSilkDataForGameServer`) |
| `GlobalManager.exe` | `JMX_CommonServers/GlobalManager/` | `WinMain` | `CGlobalManagerApp`, `CGlobalManagerMainProcess`, `CBillingMgr`, `CIOCP` | DivisionManager (`15880` for SMC) | Account DB (42 SQL objs: SMC auth, Security, Notices, Punishments, IPBlock, CAS) |
| `MachineManager.exe` | `JMX_CommonServers/MachineManager/` | `WinMain` | `CMachineManagerApp`, `CMachineManagerMainProcess`, `CPerfCounter` | Launches/stops local EXEs, PDH perf counters | None |
| `FarmManager.exe` | `JMX_CommonServers/FarmManager/` | `WinMain` | `CFarmManagerApp`, `CFarmManagerMainProcess`, `CUdpPingServer` (15850) | Coordinates Shard + Agents | None |
| `GatewayServer.exe` | `JMX_CommonServers/GatewayServer/` | `WinMain` | `CGatewayServerApp`, `CGatewayMainProcess`, `CCertifyDB`, `CIBUVProcess` | Client login (`15779`), IBUV captcha, UDP ping (15851) | Account DB (`_CertifyUser`, login checks) |
| `DownloadServer.exe` | `JMX_CommonServers/DownloadServer/` | `WinMain` | `CDownloadServerApp`, `CDownloadMainProcess` | Streams patch chunks to launcher | None |
| `AgentServer.exe` | `JMX_CommonServers/AgentServer/` | `WinMain` | `CAgentServerApp`, `CAgentMainProcess`, `CXTrap` | Client world gateway (`15884`), Blowfish crypto, Shard/GS router | None |
| `SR_ShardManager.exe` | `SilkroadOnline/Server/SR_ShardManager/` | `WinMain` | `CShardManagerApp`, `CMainProcess`, `CShardDB`, `CGuildManager`, `CShard_ScheduleManager` | Authoritative persistence & SMC `0x4xxx` relay target | Shard DB & ShardLog DB (114 ref + 59 instance tables + 78 SQL calls) |
| `SR_GameServer.exe` | `SilkroadOnline/Server/SR_GameServer/` | `WinMain` | `CGameServerApp`, `CGame`, `CRegionManager`, `CGObjPC/Mob/NPC/COS`, `CSkillManager`, `CQuestManager`, `CSiegeFortressManager`, `COpenMarketMgr` | Real-time world simulation, combat, AI, 349 Quests, Lua 5.1 | Shard DB & ShardLog DB (69 SQL calls) |
| `sro_client.exe` | `SilkroadOnline/Client/client/` | `WinMain` | `CGame`, `CGFXMainFrame`, `CClientNet`, `CInterface`, `SWorld`, 423 UI classes | Gateway -> Agent client | PK2 VFS via `GFXFileManager.dll` |
| `Silkroad.exe` | `SilkroadOnline/Client/Launcher/` | `WinMain` (MFC) | `CLauncherApp`, `CLauncherDlg`, `CClientNet` | Gateway + DownloadServer patching | PK2 archives + `silkcfg.dat` |
| `Replacer.exe` | `SilkroadOnline/Client/Replacer/` | `WinMain` | Patch replacer | Local file & PK2 update | PK2 version bump |
| `smc.exe` | `JMX_CommonServers/Tools/ServiceManager/SMC/` | `WinMain` | `CFrameWindow`, `CLoginDlg`, `CLogWindow`, `CServerArchitecture`, `CSMNet`, `CSMProcess`, `CTabWindow` | DivisionManager client (`15880`), hosts 16 `SMPlugins/*.dll` | Indirect via GlobalManager & ShardManager |

## 3. Unified Server Lifecycle (`ServerFramework::CServerApp`)

1. `WinMain` sets `g_ServerModule`, installs SEH translator (`BSInstallSETranslator`), acquires single-instance semaphore `Global\<Module>`.
2. `ServerConfig_Load` reads `Server.cfg` (`Common` + `<Module>` blocks).
3. Creates `CServerFrameWindow` (window mode) or `CServerConsole` (`-console` / `NO_UI=1`) + IOCP message loop.
4. `CServerApp::InitNetEngine` starts Asio I/O workers (`BSNet`) and named `CChunkAllocatorMT` pools.
5. Registers `CServerProcessMain` (`0xFFFF` opcode table), `CServerProcessOverlap` (`COverlapJob`), `CServerProcessCert`.
6. Certifies with `CertificationServer`, downloads topology, opens `SERVER_CORD` links, runs `0x200C` local data init, enters `SM_BODY_STATE_RUNNING (5)`.
7. Shutdown via `WM_CLOSE`, `quit`, `Ctrl+C`, `ServerStop_Request` named event, or SMC `0x7007`/`0x7308`.

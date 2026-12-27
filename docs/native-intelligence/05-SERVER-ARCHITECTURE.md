# 05 — Complete Server-Side Architecture Audit

**Evidence Basis:** Source-verified across all 9 server executables in `JMX_CommonServers/` and `SilkroadOnline/Server/` plus `JMX_ServerFramework/ServerFramework/`.

## 1. Server Boot & Certification Flow

```mermaid
sequenceDiagram
    participant Cert as CertificationServer
    participant Global as GlobalManager (DivisionMgr)
    participant Mach as MachineManager
    participant Farm as FarmManager
    participant GW as GatewayServer
    participant DL as DownloadServer
    participant Shard as SR_ShardManager
    participant Agent as AgentServer
    participant GS as SR_GameServer

    Global->>Cert: Connect & Certify (0x6003 / 0xA003)
    Cert-->>Global: Division/Farm/Shard/Machine/Body/Cord Topology
    Mach->>Global: Connect (ServerCord)
    GW->>Global: Connect (ServerCord)
    DL->>Global: Connect (ServerCord)
    Farm->>Global: Connect (ServerCord)
    Shard->>Farm: Connect (ServerCord)
    Agent->>Farm: Connect (ServerCord)
    GS->>Shard: Connect (ServerCord)
    GS->>Agent: Connect (ServerCord)
    Note over Cert,GS: Local Data Init (0x200C) -> Running (5) -> SMC Service Start (0x7008)
```

## 2. Extracted Server Message Handler Counts

| Server Component | Registered / Switch-Case Handlers |
|---|---:|
| `JMX_CommonServers/CertificationServer` | 2 |
| `JMX_CommonServers/GlobalManager` | 61 |
| `JMX_CommonServers/GatewayServer` | 21 |
| `JMX_CommonServers/DownloadServer` | 5 |
| `JMX_CommonServers/FarmManager` | 0 |
| `JMX_CommonServers/MachineManager` | 3 |
| `JMX_CommonServers/AgentServer` | 25 |
| `SilkroadOnline/Server/SR_ShardManager` | 22 |
| `SilkroadOnline/Server/SR_GameServer` | 95 |
| `JMX_ServerFramework/ServerFramework` | 27 |

## 3. Per-Process Responsibilities

- **CertificationServer (`20 files`):** Root topology authority (`CertDB.cpp`: 9 tables), shard update handler (`0x6310` → `UPDATE Shard`), embedded HTTP billing (`_GetSilkDataForGameServer`, `SilkDataHashKey`).
- **GlobalManager (`41 files`):** DivisionManager (`15880` for SMC), 61 message handlers (SMC auth `0x7001`, architecture `0x7002`, process launch/stop `0x7006`/`0x7007`/`0x7308`, service mode `0x7008`, faculty ping `0x7005`, machine status `0x7009`, shard config `0x7010`–`0x7012`, shard relay `0x7203`, user counts `0x7204`, notices `0x7206`–`0x7209`, security CRUD + `0x3306` push, IPBlock, CAS, Punishments, UserControl), Account DB IOCP worker (42 SQL objs), Billing (`BaseBillingMgr`).
- **MachineManager (`7 files`):** Launches EXEs (`CreateProcessA`), graceful stop (`ServerStop_Request` event, 120s timeout), PDH CPU/RAM/Network counters (`PerfCounter.cpp`).
- **FarmManager (`6 files`):** Coordinates ShardManager & AgentServers; UDP Ping server on port `15850`.
- **GatewayServer (`26 files`):** Client login (`15779`), UDP Ping (`15851`), patch check, IBUV captcha (`ImageTrans.dll`, toggleable via `IBUVEnabled "0"`), Account DB auth (`_CertifyUser`, `CertifyUserKey`).
- **DownloadServer (`5 files`):** Streams binary patch files to `Silkroad.exe`.
- **AgentServer (`12 files`):** Client world proxy (`15884`), Blowfish crypto, seamless GameServer handoff, optional XTrap (`AGENT_XTRAP_DETECTION_OFF=1`).
- **SR_ShardManager (`109 files`):** Authoritative Shard DB & ShardLog DB persistence (`CShardDB`: 114 ref tables + 59 instance tables + 78 SQL calls), Guilds, Academies, `CShard_ScheduleManager` (`NewSchedule`), Unique Monsters, Siege Fortress persistence, Suspected Users, Silk CGI (`CgiCallForMuiltiFarmMgr`), Guild Crest FTP (`CSimpleFTP`), SMC `0x4xxx` relay target.
- **SR_GameServer (`786 files`):** Real-time MMO simulation: `CGame` tick loop + watchdog, `CRegionManager`, `CGameWorldMgr`, `CGObj*` entities, `CSkillManager`, 20+ `AI*` modules + `NavMesh_new`, 349 `Quest/` files + Lua 5.1 (`CNormalEvent`), `CSiegeFortressManager`, `CBattleArenaManager`, `COpenMarketMgr`, `GAlchemy`, `GExchange`, `GStall`, 35 GM commands (`GObjPC_MsgHandler_SpecialCommand.cpp`).

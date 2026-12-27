# 20 — Complete SMC Management Capability Catalog

## 1. Core `smc.exe` Built-In Protocol Operations

| Operation | Opcode(s) | Handler / Source | Backend Target | Status |
|---|---|---|---|---|
| DivisionManager Handshake & Auth | `0x2001`, `0x7001`/`0xB001` | `CSMProcess::OnMsg_2001`, `OnMsg_B001` | GlobalManager | Implemented |
| Topology Download | `0x7002`/`0xB002` | `CSMProcess::OnMsg_B002`, `CServerArchitecture::Build` | GlobalManager | Implemented |
| Live Body & Cord Status | `0x2005` (Massive) | `CFrameWindow::OnDispatch` → `OnServerStatus` | GlobalManager | Implemented |
| Live Security Refresh | `0x3306` (Massive) | `CFrameWindow::OnDispatch` → `ReadSecurityData` | GlobalManager | Implemented |
| Concurrent User Telemetry | `0x7204`/`0xB204` | `CSMProcess::OnTimer`, `OnUserCount` | GlobalManager | Implemented |
| ShardManager Relay | `0x7203`/`0xB203` | `CSMNet::SendMsgToShardManager`, `CSMProcess::OnMsg_B203` | GlobalManager → SR_ShardManager | Implemented |
| Keep-Alive Heartbeat | `0x2002` | `CSMProcess::OnTimer` (5000ms) | GlobalManager | Implemented |

## 2. All 16 Native SMC Plugins (`JMX_CommonServers/Tools/ServiceManager/Plugins/`)

| Plugin DLL | Tab Name | Files | Verified Opcodes | Required Permission(s) |
|---|---|---:|---|---|
| `CAS` | `CAS` | 22 | `0X3414, 0X3415, 0X3417, 0X4009, 0X400A, 0X7203, 0X7413, 0X7416` | `CAS_SetItemUnable, CAS_Statistics` |
| `ConcurrentUserLog` | `ConcurrentUserLog` | 6 | `0X7412, 0XB412` | `SMC_Plugin_ConcurrentUserLog` |
| `IPBlock` | `Login IP` | 10 | `Internal/Shared` | `SMC_Plugin_IPBlock` |
| `ModulePatch` | `ModulePatch` | 23 | `0X1004, 0X3101, 0X7003, 0XB003` | `SMC_Plugin_ModulePatch` |
| `Notice` | `Notice` | 6 | `0X7206, 0X7207, 0X7208, 0X7209, 0XB206, 0XB207, 0XB208, 0XB209` | `SMC_Plugin_Notice` |
| `SR_Notice` | `SR_Notice` | 6 | `0X4004, 0X7203, 0X8004` | `SMC_Plugin_SR_Notice` |
| `SR_Scheduler` | `SR_Scheduler` | 12 | `0X4019, 0X401A, 0X401B, 0X4020, 0X8019, 0X801A, 0X801B, 0X8020` | `SMC_Plugin_SR_Scheduler` |
| `SR_Statistics` | `SR_Statistics` | 9 | `Internal/Shared` | `Shard_Statistics` |
| `SR_UserData` | `SR_UserData` | 63 | `0X4001, 0X4002, 0X4008, 0X400C, 0X4010, 0X7203, 0X8002, 0X8008` | `SMC_Plugin_SR_UserData` |
| `SR_UserEdit` | `SR_UserEdit` | 61 | `0X4007, 0X7203, 0X7411, 0X8007, 0XB203, 0XB411` | `SMC_Plugin_SR_UserEdit` |
| `SR_UserLog` | `SR_UserLog` | 19 | `Internal/Shared` | `SMC_Plugin_SR_UserLog` |
| `SR_UserPunishment` | `SR_UserPunishment` | 19 | `0X7405, 0X7407, 0X7408, 0XB406, 0XB407, 0XB408, 0XC800` | `Punishment` |
| `Security` | `Security` | 12 | `0X3306, 0X7300, 0X7301, 0X7304, 0X7305, 0X7307, 0X7400, 0X7401` | `SMC_Plugin_Security` |
| `ServerControl` | `ServerControl` | 25 | `0X1001, 0X2005, 0X4014, 0X7005, 0X7006, 0X7007, 0X7008, 0X7009` | `Change Shard Data, Change Shard ServiceType, Detail_Statistics, Refresh Franchise IP, ServerProcess_All, ServerProcess_Launch_Shutdown, Service_Start_Stop` |
| `UserControl` | `UserControl` | 10 | `0X7200, 0X7201, 0XB200, 0XB201, 0XB41D` | `ConcurrentUser_BAN` |
| `UserStatistics` | `UserStatistics` | 6 | `Internal/Shared` | `Detail_Statistics` |

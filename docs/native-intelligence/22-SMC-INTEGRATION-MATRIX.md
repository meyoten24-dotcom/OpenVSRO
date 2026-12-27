# 22 — SMC Real Management Integration Matrix

| System / Capability | Existing Native Backend | Runtime Control | DB Control | Protocol Opcode(s) | SMC Surface | Permission | Restart Required | Status |
|---|---|---|---|---|---|---|---|---|
| **Server Process Lifecycle (Start/Stop/Save)** | GlobalManager + MachineManager | Yes (Live) | No | `0x7006`, `0x7007`, `0x7308` | Dashboard + Server Control Hub + `ServerControl.dll` | `ServerProcess_Launch_Shutdown` / `ServerProcess_All` | No | Implemented (Real) |
| **Server Service Mode (In / Out)** | GlobalManager + Target Server | Yes (Live) | No | `0x7008` / `0xB008` | Dashboard + Server Control Hub + `ServerControl.dll` | `Service_Start_Stop` / `ServerProcess_All` | No | Implemented (Real) |
| **Faculty Latency Ping & Health** | GlobalManager + All Bodies | Yes (Live) | No | `0x7005` / `0xB005` | Dashboard + Server Control Hub + `ServerControl.dll` | Logged-in SMC | No | Implemented (Real) |
| **Machine Performance Telemetry** | GlobalManager + MachineManager PDH | Yes (Live) | No | `0x7009` / `0xB009` | Machines View + `ServerControl.dll` | Logged-in SMC | No | Implemented (Real) |
| **Shard Name & MaxUser Live Config** | GlobalManager → CertificationServer | Yes (Live) | `UPDATE Shard` | `0x7010` / `0xB010` → `0x6310` | Shards & Config View + `ServerControl.dll` | `Change Shard Data` | No | Implemented (Real) |
| **Shard Service Type (Operating/Examine/Hidden)** | GlobalManager + Farm/Gateway | Yes (Live) | Runtime | `0x7011`, `0x7012` | Shards & Config View + `ServerControl.dll` | `Change Shard ServiceType` | No | Implemented (Real) |
| **Live In-Game Shard Broadcast Notice** | GlobalManager → SR_ShardManager → GS | Yes (Live) | No | `0x7203` → `0x4004` | Quick Notice View + `SR_Notice.dll` | `SMC_Plugin_SR_Notice` / Operator | No | Implemented (Real) |
| **Launcher Notices CRUD & Refresh** | GlobalManager (`_Notice`) | Yes (Live) | `_Notice` | `0x7206`–`0x7209`, `0x7202` | `Notice.dll` + Shards View Refresh | `SMC_Plugin_Notice` | No | Implemented (Real) |
| **Event & Gameplay Schedules** | SR_ShardManager (`NewSchedule`) | Yes (Live) | `_Schedule`, `_LogSchedule` | `0x7203` → `0x4019`–`0x4020` | `SR_Scheduler.dll` | `SMC_Plugin_SR_Scheduler` | No | Implemented (Real) |
| **Character Inspection & Live Editing** | SR_ShardManager (`_SMC_EDIT_*`) | Yes (Live) | `_Char`, `_Items`, `_CharTrijob` | `0x7203` → `0x40xx` | `SR_UserData.dll`, `SR_UserEdit.dll` | `SMC_Plugin_SR_UserData/Edit` | No | Implemented (Real) |
| **Account Ban / Kick / Punishment** | GlobalManager (`_Punishment`, `_BlockedUser`) | Yes (Live) | `_Punishment`, `_BlockedUser` | `UserControl` / `SR_UserPunishment` | `UserControl.dll`, `SR_UserPunishment.dll` | `ConcurrentUser_BAN`, `Punishment` | No | Implemented (Real) |
| **Security Groups, Roles & Permissions** | GlobalManager (`_SecurityDescription*`) | Yes (Live `0x3306`) | `_SecurityDescription*` | `Security.dll` + `0x3306` | Security Inspector + `Security.dll` | `SMC_Plugin_Security` | No | Implemented (Real) |
| **IP Block & Franchise IP Refresh** | GlobalManager (`_PrivilegedIP`) | Yes (Live) | Account DB | `0x7205`, `IPBlock.dll` | Shards View + `IPBlock.dll` | `Refresh Franchise IP`, `SMC_Plugin_IPBlock` | No | Implemented (Real) |
| **CAS Customer Assistance Tickets** | GlobalManager (CAS DB) | Yes (Live) | CAS tables | `CAS.dll` | `CAS.dll` | `CAS_SetItemUnable`, `CAS_Statistics` | No | Implemented (Real) |
| **Module / Client Patch Distribution** | GlobalManager + DownloadServer | Yes (Live) | `VerData.dll` | `ModulePatch.dll` | `ModulePatch.dll` | `SMC_Plugin_ModulePatch` | Client Patch | Implemented (Real) |
| **Suspected User Monitoring** | SR_ShardManager (`CSuspectedUserManager`) | Yes (Live) | Runtime | `0x7203` → `0x4014`/`0x8014` | Suspected Users View + `ServerControl.dll` | `SMC_Plugin_ServerControl` | No | Implemented (Real) |
| **Static Reference Data (`_Ref*` Tables)** | SR_ShardManager / SR_GameServer | **No** (Boot-only) | `_Ref*` | None (Not supported live) | Documented as Restart Required | DBA | **Yes** | Not Supported Live |

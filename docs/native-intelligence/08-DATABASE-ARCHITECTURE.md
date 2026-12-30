# 08 — Complete Database Architecture Audit

**Verification Status:**
- **Source-Verified:** Every ODBC connection, table registration, direct query, and stored procedure call across all C++ sources + all **11** SQL hotfix scripts in `sql/`.
- **Live SQL Server 2025 Express CI (`BLK-01` — RESOLVED):** Verified live on `windows-2025` SQL Server 2025 Express (`17.0.1000.7`, `127.0.0.1:1433`) via `tests/ci/run_windows_sql_farm_ci.ps1` + `tests/ci/bootstrap_sql.sql` (all 4 databases bootstrapped, 11/11 `sql/SQL-*.sql` applied 2× idempotently, 11/11 live functional T-SQL checks passed, live 6-server farm + native `smc.exe` verified in Release `v0.0.7` / `v0.0.8`).
- **Commercial vSRO 1.188 `.bak` Backup Set — AUDITED (100% Schema + T-SQL Decoded):** All 4 commercial SQL Server 2022 (`MSSQL16.VSRO_TESTIN`) uncompressed backups (`SRO_CERTIFICATION.bak`, `SRO_VT_ACCOUNT.bak`, `SRO_VT_LOG.bak`, `SRO_VT_SHARD.bak`, `93.25 MiB` total) were parsed directly from verbatim 8 KB MDF pages with torn-page bit restoration and inline/TextMix/TextTree LOB resolution (`276` total tables / `273` game tables, `526` total stored procedures / `433` game procedures with **100% T-SQL bodies decoded**, `2` views, `1` trigger, `17` scalar functions, `116` foreign keys). Complete schema-only inventory saved in `inventory/live_db_audit.json` (zero credentials, PII, or `.bak` binaries committed).

---

## 1. Logical & Physical Databases (vSRO 1.188)

| Logical DB | Backup Size / 8 KB Pages | Game Tables (+`dtproperties`) | Game Procs (+`dt_*`) | Views / Triggers / Funcs / FKs | Total Rows | Consumers & ODBC Pooling |
|---|---|---|---|---|---|---|
| **`SRO_CERTIFICATION`** | `5.21 MiB` / `438` pages | **9** (0) | **0** (0) | 0 / 0 / 0 / **15** | `90` | `CertificationServer` (`CertDB.cpp`, 30 conns) |
| **`SRO_VT_ACCOUNT`** | `13.40 MiB` / `1,594` pages | **49** (+1) | **66** (+31) | **1** / **1** / **8** / 0 | `59,788` | `CertificationServer`, `GlobalManager` (4), `GatewayServer` (30) |
| **`SRO_VT_SHARD`** | `70.85 MiB` / `8,922` pages | **209** (+1) | **352** (+31) | **1** / 0 / **9** / **101** | `194,447` | `SR_ShardManager`, `SR_GameServer` (`CShardDB` + `CTableKeeper`) |
| **`SRO_VT_LOG`** (`SHARDLOG`) | `3.78 MiB` / `416` pages | **6** (+1) | **15** (+31) | 0 / 0 / 0 / 0 | `0` | `SR_ShardManager`, `SR_GameServer` (`CShardDB::m_pLogSession`) |
| **Total** | **`93.25 MiB` / `11,370` pages** | **273** (+3) | **433** (+93) | **2 / 1 / 17 / 116** | **`254,325`** | — |

> **Historical SQL Server 2000 Provenance:** `SRO_VT_ACCOUNT`, `SRO_VT_SHARD`, and `SRO_VT_LOG` each retain the 31 legacy SQL Server 2000 Enterprise Manager `dt_*` diagram/source-control stored procedures (`93` total) and `dtproperties` table (`3` total), confirming authentic VDC-Net2E Vietnam SRO (`vSRO 1.188`) provenance subsequently upgraded to SQL Server 2022 (`MSSQL16`).

---

## 2. Repository SQL Hotfix Scripts (`sql/`) vs. Real Commercial `.bak` Audit

Every single one of the **11** OpenVSRO `sql/SQL-*.sql` scripts is **required** when restoring this commercial vSRO 1.188 backup set:

| Script | Target DB | Object | Status in Commercial `.bak` | Root Cause & Action Required |
|---|---|---|---|---|
| `SQL-001_shard_ExistsServiceOffRentItem.sql` | `SRO_VT_SHARD` | `_ExistsServiceOffRentItem` (SP) | **MISSING** | Shipped in Account DB instead of Shard DB — **Apply before boot** |
| `SQL-002_account_WriteOutResetPlayTime.sql` | `SRO_VT_ACCOUNT` | `_WriteOutResetPlayTime` (TBL) | **EXISTS, EMPTY (0 rows)** | Missing seed row (`LatestResetTime = 1`) — **Apply before boot** |
| `SQL-003_account_sr_member1.sql` | `SRO_VT_ACCOUNT` | `sr_member1` (View) | **MISSING** | Required by `_RegisterPunishment` / `_UpdatePunishment` — **Apply before boot** |
| `SQL-005_shard_SMC_EDIT_TRIJOB.sql` | `SRO_VT_SHARD` | `_SMC_EDIT_TRIJOB` (SP) | **BUGGY ORIGINAL** | Verified verbatim: `SELECT CharID FROM _Char` omits `@CharID =` leaving `@CharID` `NULL` — **Apply before boot** |
| `SQL-007_shard_ClearCOSInvItems.sql` | `SRO_VT_SHARD` | `_ClearCOSInvItems` (SP) | **BUGGY ORIGINAL** | Verified verbatim: lacks `SET NOCOUNT ON`, causing ODBC `SQL_NO_DATA` logout — **Apply before boot** |
| `SQL-008_shard_DeleteGPHistory.sql` | `SRO_VT_SHARD` | `_DeleteGPHistory` (SP) | **BUGGY ORIGINAL** | Verified verbatim: `DECLARE @CurCount TINYINT` overflows at >255 GP rows — **Apply before boot** |
| `SQL-009_shard_InsertSchedule_AllShard.sql` | `SRO_VT_SHARD` | `_InsertSchedule_AllShard` (SP) | **MISSING** | Required by `AQScheduleJobs.cpp` / SMC Events & Schedules — **Apply before boot** |
| `SQL-010_shard_SMC_DEL_TimedJob.sql` | `SRO_VT_SHARD` | `_SMC_DEL_TimedJob` (SP) | **MISSING** | Required by `CharDataEditor.cpp` (`SR_UserEdit`) — **Apply before boot** |
| `SQL-011_shard_SMC_EDIT_GUILDNICK.sql` | `SRO_VT_SHARD` | `_SMC_EDIT_GUILDNICK` (SP) | **MISSING** | Required by `CharDataEditor.cpp` (`SR_UserEdit`) — **Apply before boot** |
| `SQL-012_account_GetUserSecurityGroup.sql` | `SRO_VT_ACCOUNT` | `_GetUserSecurityGroup` (SP) | **MISSING** | Required by `GatewayServer/CertifyDB.cpp` — **Apply before boot** |
| `SQL-013_account_CertifyTB_User_Portal.sql` | `SRO_VT_ACCOUNT` | `_CertifyTB_User_Portal` (SP) | **MISSING** | Required by `GatewayServer/CertifyDB.cpp` — **Apply before boot** |

---

## 3. Verified `SRO_CERTIFICATION` Reference Topology (From Real `.bak`)

- **Division (`1` row):** `ID=22`, `Name='SRO_Vietnam_TestLocal'`, `DBConfig` -> `SRO_VT_ACCOUNT` (15 FKs across the 9 certification tables).
- **Farm (`1` row):** `ID=20`, `DivisionID=22`, `Name='SRO_VDC-Net2E_TestIn'`.
- **Shard (`1` row):** `ID=3`, `FarmID=20`, `ContentID=22`, `Name='vSRO TestIn'`, `MaxUser=1000`, `ShardManagerID=7`, `DBConfig` -> `SRO_VT_SHARD`, `LogDBConfig` -> `SRO_VT_LOG`.
- **Modules (`17` rows):** `1=Certification`, `2=GlobalManager`, `3=DownloadServer`, `4=GatewayServer`, `5=FarmManager`, `6=AgentServer`, `7=SR_ShardManager`, `8=SR_GameServer`, `9=SR_Client`, `10=ServiceManager`, `11=MachineManager`, `12=JmxMsgSvr`, `13=JmxMessenger`, `14=SMC`, `15..17=CPRJ_*`.
- **ServerBody (`9` rows, confirming `CertArch.cpp:546-556`):**
  - `ID=1`: `Certification` (`ModuleID=1`, **`DivisionID=0, FarmID=0, ShardID=0`**, `BindPort=32000`)
  - `ID=2`: `GlobalManager` (`ModuleID=2`, `DivisionID=22`, `BindPort=15880`)
  - `ID=3`: `MachineManager` (`ModuleID=11`, `DivisionID=22`, `BindPort=25880`)
  - `ID=4`: `GatewayServer` (`ModuleID=4`, `DivisionID=22`, `BindPort=15779`)
  - `ID=5`: `DownloadServer` (`ModuleID=3`, `DivisionID=22`, `BindPort=15881`)
  - `ID=6`: `FarmManager` (`ModuleID=5`, `DivisionID=22, FarmID=20`, `BindPort=15882`)
  - `ID=7`: `SR_ShardManager` (`ModuleID=7`, `ShardID=3`, `BindPort=15883`)
  - `ID=8`: `AgentServer` (`ModuleID=6`, `ShardID=3`, `BindPort=15884`)
  - `ID=9`: `SR_GameServer` (`ModuleID=8`, `ShardID=3`, `BindPort=15885`)
- **ServerCord (`11` rows):** `2->1`, `3->2`, `4->2`, `5->2`, `6->2`, `7->6`, `8->6`, `8->7`, `8->9`, `9->6`, `9->7`.
- **Deployment Note on Restore:** Update `ServerMachine.{PublicIP,PrivateIP}` (shipped as `192.168.1.121`), `Division.DBConfig`, `Shard.{DBConfig,LogDBConfig}` (shipped pointing at `.\VSRO_TESTIN`), and run all 11 `sql/SQL-*.sql` scripts before starting `CertificationServer`.

---

## 4. Data Mutability vs Runtime Semantics

- **Restart-Required (Cached at Boot):** All `_Ref*` / `Tab_Ref*` tables loaded into `CReferenceData` (`_RefObjCommon`: `35,818` rows, `_RefSkill`: `33,787` rows, `_RefObjItem`: `21,332` rows, `Tab_RefNest`: `16,563` rows, `_RefObjChar`: `14,405` rows, `_RefSiegeFortressGuard`: `11,200` rows, `_RefDropItemAssign`: `8,966` rows, `_RefRegion`: `2,462` rows).
- **Live Server-Synchronized:** Shard Name/MaxUser (`0x7010` → Cert `0x6310`), Security Groups/Permissions (`Security` → `0x3306`; `_SecurityDescription`=`35`, `_SecurityDescriptionGroup`=`8`, `_SecurityDescriptionGroupAssign`=`94`), Schedules (`SR_Scheduler` → `0x7203`), Launcher Notices (`0x7206`–`0x7209` + `0x7202`), Punishments, IP Blocks, Online Character/Item/Trijob edits via `SR_UserEdit` (`0x7203`). Never directly UPDATE `_Char`/`_Items` for online players.
- **Exact ODBC Width Contract (`CDBQuery::Fetch` uses `SQL_C_BINARY`):** Verified exact widths on the real `.bak` match C++ bindings (`SRO_CERTIFICATION` `Division/Farm/Shard/ServerMachine.Name = varchar(32)`, `DBConfig = varchar(256)`, `PublicIP/PrivateIP = varchar(16)`, `Module/Content.Name = varchar(64)`; `SRO_VT_ACCOUNT._SMCLog.Catagory` retains Joymax's original spelling).

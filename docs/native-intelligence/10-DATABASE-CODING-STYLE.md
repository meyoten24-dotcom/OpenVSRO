# 10 — Database Coding Style & SQL Conventions

**Evidence Basis:** All 11 `sql/SQL-*.sql` scripts, `ServerCommon/RefRecords.h`, `InstanceRecords.h`, `ShardDB.cpp`, `BSLib/DB/{Database,DBQuery}.cpp`, live SQL Server 2025 Express CI (`17.0.1000.7`), and full 8 KB page-level audit of all **273 authentic game tables** and **433 authentic game stored procedures** across the 4 commercial vSRO 1.188 `.bak` backups (`inventory/live_db_audit.json`).

---

## 1. Naming Conventions (Verified Across 273 Tables & 433 SPs)
- **Reference Tables (`SRO_VT_SHARD`):** `_Ref<System>` (e.g., `_RefObjCommon`, `_RefSkill`, `_RefShopGoods`) or `Tab_Ref<System>` (`Tab_RefNest`, `Tab_RefTactics`, `Tab_RefHive`, `Tab_RefRanking_*`). Boot-cached into `CReferenceData`; active rows gated by `Service TINYINT` (`1` = active, `0` = disabled).
- **Runtime / Instance Tables:** `_<Entity>` (`_Char`, `_Items`, `_Inventory`, `_Guild`, `_TimedJob`, `_Schedule`, `_SMCLog`, `_Punishment`) or `TB_*` / `SK_*` / `SR_*` in `SRO_VT_ACCOUNT` (`TB_User`, `SK_Silk`, `SR_ShardCharNames`).
- **Log Tables (`SRO_VT_LOG`):** `_Log<Domain>` (`_LogCashItem`, `_LogEventChar`, `_LogEventItem`, `_LogEventSiegeFortress`, `_LogSchedule`, `_LogServerEvent`).
- **Stored Procedures:**
  - General / runtime: `_<Action><Entity>` (`_AddTimedJob`, `_CertifyUser`, `_DeleteGPHistory`, `_InsertSchedule_AllShard`)
  - Storage / item mutations: `_STRG_<Action>` (`_STRG_MOVE_ITEM`, `_STRG_ADD_PACKAGEITEM_CORE`)
  - SMC live editing: `_SMC_<Action>` (`_SMC_EDIT_TRIJOB`, `_SMC_DEL_TimedJob`, `_SMC_EDIT_GUILDNICK`, `_SMC_ADD_ITEM`)
  - Spawn / editor tools: `SP_<Action>Ref*` (`SP_InsertRefNest`, `SP_UpdateRefTactics`)

## 2. Mandatory T-SQL Runtime Rules (Preventing Real vSRO Production Bugs)
1. **Always begin stored procedures with `SET NOCOUNT ON;`:** Without it, intermediate `UPDATE`/`INSERT` row-count tokens cause `CDBQuery` ODBC bindings to treat empty intermediate results as `SQL_NO_DATA` and drop player sessions (proven by `SQL-007` on `_ClearCOSInvItems`).
2. **Assign variables explicitly (`SELECT @Var = Col`), never bare `SELECT Col`:** Omitting `@CharID =` leaves `@CharID = NULL` and causes silent `-2` failures (proven verbatim in Joymax's `_SMC_EDIT_TRIJOB`, fixed by `SQL-005`).
3. **Never use `TINYINT` for row counters or loop indices:** Use `INT` or `BIGINT` (`SQL-008` fixes `@CurCount TINYINT` overflow in `_DeleteGPHistory` once a guild exceeds 255 GP rows).
4. **Match `VARCHAR(N)` column widths byte-for-byte with C++ structs:** `CDBQuery::Fetch` binds character fields with `SQL_C_BINARY` and advances the destination struct cursor by the exact declared SQL column width (`DBQuery.cpp`). Changing `VARCHAR(32)` to `VARCHAR(64)` without matching C++ struct changes corrupts every subsequent column in the row!
5. **Preserve historical column spelling when existing C++ binds it:** e.g. `SRO_VT_ACCOUNT.dbo._SMCLog.Catagory` (not `Category`), `dbo._QueryActivePunishmet` (missing `n`).
6. **Use `WITH (NOLOCK)` on read-only lookups** inside game-loop and SMC query procedures to avoid blocking shard persistence threads.
7. **Return-code convention:** `ExecDirectWithReturnValue` binds param 1 as `DBEXEC_RETURN_INT` (`2`) or `BIGINT` (`4`); negative values (`-1`, `-2`, …) indicate failure, `>= 0` indicates success. SMC edit procs (`_SMC_EDIT_*`, `_SMC_DEL_*`) return a single scalar resultset (`SELECT -1` = not found, `SELECT -2` = update/delete failed, `SELECT 1` = success).

## 3. Idempotent SQL Server 2008–2025 DDL Pattern
- Avoid `CREATE OR ALTER` or `DROP ... IF EXISTS` if maintaining SQL Server 2008+ compatibility.
- **Hotfix overwrite pattern (`SQL-001`..`SQL-008`):**
  ```sql
  IF OBJECT_ID('dbo._ProcName', 'P') IS NOT NULL DROP PROCEDURE [dbo].[_ProcName]
  GO
  CREATE PROCEDURE [dbo].[_ProcName] ...
  ```
- **Preserve-if-present pattern (`SQL-009`..`SQL-013`):**
  ```sql
  IF OBJECT_ID(N'[dbo].[_ProcName]', N'P') IS NOT NULL
      SET NOEXEC ON;
  GO
  CREATE PROCEDURE [dbo].[_ProcName] ...
  GO
  SET NOEXEC OFF;
  GO
  ```
- **Collation safety on SQL Server 2022/2025:** Always apply `COLLATE DATABASE_DEFAULT` when joining user tables against `sys.*` catalog views (`Msg 451` prevention).
- **SQL Injection Guard:** `CShardDB::CheckSqlInjection` blocks `--`, `'`, `"`, `/*`, `*/`, `%%`, `;`, and 45+ table prefixes; always prefer parameterized `ExecDirectWithParams` for new queries.

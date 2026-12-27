# 10 — Database Coding Style & SQL Conventions

**Evidence Basis:** `sql/*.sql`, `ServerCommon/RefRecords.h`, `InstanceRecords.h`, `ShardDB.cpp`, `BSLib/DB/Database.cpp`.

1. **Table Prefixes:** `_Ref*` / `Tab_Ref*` (reference), `_*` / `TB_*` (runtime), `_Log*` (logs).
2. **SP Prefixes:** `_<Action><Entity>` or `_SMC_<Action>`.
3. **Mandatory `SET NOCOUNT ON`:** Prevents ODBC `SQL_NO_DATA` false errors (`SQL-007`).
4. **Wide Counters:** Use `INT`/`BIGINT`, never `TINYINT` (`SQL-008`).
5. **SQL Server 2008+ DDL:** Use `IF EXISTS (SELECT 1 FROM sys.objects ...) DROP ...` instead of `DROP ... IF EXISTS`.
6. **Return Codes:** `ExecDirectWithReturnValue` binds param 1 as `DBEXEC_RETURN_INT` (2) or `BIGINT` (4); negative = error, `>= 0` = success.
7. **Injection Guard:** `CShardDB::CheckSqlInjection` blocks `--`, `'`, `"`, `/*`, `*/`, `%%`, `;`, and 45+ internal table prefixes; always prefer `ExecDirectWithParams`.
8. **Active Flag:** Reference rows use `Service TINYINT` (`1` active, `0` disabled).

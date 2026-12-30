# 33 — Mandatory Future Development Contract & Implementation Guidelines

Every future OpenVSRO developer or coding agent MUST execute this 10-point contract (PART 30) before and after modifying code:

## 1. Pre-Implementation Discovery
1. Read `00-AUDIT-STATUS.md`, `04-NATIVE-CODING-STYLE.md`, `10-DATABASE-CODING-STYLE.md`, and the domain audit doc (`05`, `06`, `08`, `12`, `14`, `15`, `16`, `17`, `18`, `19`, `27`, `29`).
2. Identify the closest existing native feature in `25-FEATURE-CATALOG.md` and trace its real source files, database objects (`11-SOURCE-DB-MAPPING.md`, `inventory/live_db_audit.json`), packets (`13-PACKET-CATALOG.md`), and client `.pk2` resources (`16-CLIENT-RESOURCE-SYSTEM.md`, `inventory/pk2_client_audit.json`).
3. Reuse existing native managers (`CShardDB`, `CReferenceData`, `CQuestManager`, `CSkillManager`, `CShard_ScheduleManager`, `CServerProcessMain`, `CInterface`, `ISMNet`, `ISMServerArchitecture`) — never build isolated parallel subsystems without written justification.

## 2. Native Code, Wire, DB & ABI Discipline
4. **Preserve vSRO 1.188 compatibility:** Keep `#pragma pack(push, N)` + `BS_WIRE_ASSERT(sizeof(T) == ...)` on every wire/file/DB struct; never change `VARCHAR(N)` column widths without matching `CDBQuery` `SQL_C_BINARY` struct widths.
5. **Preserve 64-bit & STL conventions:** Use `DWORD_PTR`/`INT_PTR` (zero `C4302`/`C4311`/`C4312`), use `PoolStl.h` (`LString`/`LVector`/`LMap`) in client code, include `<winsock2.h>` before `<windows.h>`, and run `python3 -I tools/check_reinvention.py`.
6. **Preserve SQL Server 2008–2025 conventions:** Every stored procedure MUST start with `SET NOCOUNT ON;`, use `INT`/`BIGINT` counters (never `TINYINT`), assign `@Var = Col` explicitly, and follow idempotent DDL (`IF OBJECT_ID(...)`).
7. **NEVER break the `SMPlugins\*.dll` ABI:** Do not modify `JMX_CommonServers/Tools/ServiceManager/Framework/` (`ISMPlugin`, `ISMNet`, `ISMServerArchitecture`, `sSMCSetting`). Keep `m_TabWindow` as plugin HWND parent, enforce backend `_SecurityDescription` permissions, and record operator mutations in `SMAuditLog` + `_SMCLog`.

## 3. Build Sync, Testing & Documentation Reconciliation
8. Register every new `.cpp` file in `targets.py` (and `Platform/Linux/build.py` if cross-platform/unit-tested) and run `python tools/gen_ide_projects.py` to keep `OpenVSRO.sln` and all 46 `ide/*.vcxproj` files synchronized.
9. Validate every change across the verification suite:
   - **Static / Python:** `python3 -I tools/check_reinvention.py`, `python3 -m py_compile targets.py tools/gen_ninja.py`
   - **Linux CI (`Platform/Linux/build.py`):** `StlChecks`, `ThreadDep`, `LockFree`, `ChunkPool`, `CrtRuntime`, `SMCCoreTest`
   - **Windows CI (`build.cmd`):** `build.cmd WIRE_CHECK=1`, `tools/check_packets.py`, `tools/check_layouts.py`, `build.cmd NO_UI=1` + `tools/check_imports.py`, and `build.cmd smc_all` (runs `win_sql_farm_test`: SQL Server 2025 Express + 11/11 `sql/SQL-*.sql` + 6-server live farm + native `smc.exe 1` GUI smoke test).
10. Update `00-AUDIT-STATUS.md`, `25-FEATURE-CATALOG.md`, `26-DEPENDENCY-MATRIX.md`, `22-SMC-INTEGRATION-MATRIX.md`, and the relevant domain document in the same change.

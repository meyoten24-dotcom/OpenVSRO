# 32 — Unknown, Unverified, and Environment-Blocked Items

> **Policy**: Zero fabricated runtime facts. Every item that could not be observed directly in this environment is explicitly documented here with exact root cause and reproducible Windows verification steps.

---

## 1. Environment Blockers (`BLOCKED`) & Resolved Blockers

| ID | Capability | Status | Exact Details / Next Verification Step |
|---|---|---|---|
| **BLK-01** | **Live SQL Server Schema & Stored Procedure Inspection** (`127.0.0.1:1433`, `sa`/`123123`) | **`BLOCKED`** | Linux sandbox has no SQL Server on TCP `1433`, no `sqlcmd`/ODBC SQL Server driver, and no `.bak`/`.mdf` files in repo. Run SQL catalog queries against `SRO_VT_ACCOUNT`, `SRO_VT_SHARD`, `SRO_VT_SHARDLOG`, and `Certification` on the Windows SQL Server host to reconcile live `sys.tables`, `sys.columns`, `sys.procedures`, `sys.triggers`, and `sys.indexes` against our source-extracted schema in `09-DATABASE-OBJECT-CATALOG.md` and `11-SOURCE-DB-MAPPING.md`. |
| **BLK-02** | **Native Windows Compilation of `smc.exe` & `SMPlugins\*.dll`** | **RESOLVED (CI PASSED)** | Verified via GitHub Actions `Build` workflow on `windows-2025` (MSVC v145 x64 C++20 `/MT` `/W3` `/D_WIN32_WINNT=0x0500`): `build.cmd smc_all` succeeded with `0` errors and `0` warnings across all new/modified SMC files, producing `smc.exe`, `CommonGuiControl.dll`, `VerData.dll`, `MailSender.dll`, and all 16 `SMPlugins\*.dll` (Release `v0.0.1` + latest CI build). |
| **BLK-03** | **Live SMC-to-GlobalManager / ShardManager Runtime Verification** | **`BLOCKED`** | Requires a live Windows OpenVSRO server farm (`Certification`, `GlobalManager`, `MachineManager`, `SR_ShardManager`, `SR_GameServer`, SQL Server). Download the release `OpenVSRO-SMC-*.zip`, configure `ServiceManager.cfg`, run `smc.exe 1`, log in, and verify all 12 built-in pages (including Events & Schedules `0x4019`–`0x401B` and Character Online Lookup `0x400A`), the filterable log console toolbar, domain-grouped `SMPlugins\*.dll` tabs, live `0x7200`/`0x7201` user queries, `0x7005`–`0x7012` server/shard controls, `0x7203->0x4004` notice broadcast, and TSV audit export. |
| **BLK-04** | **Commercial Client `.pk2` Archive Inspection (`Media`/`Data`/`Map`/`Music`/`Particles`)** | **RESOLVED (VERIFIED)** | Downloaded and decrypted the official `VSRO_Client.rar` vSRO 1.188 client distribution (`SV.T` decrypted via BSNet `CBlowFish` = `188`; `DIVISIONINFO.TXT` locale `22` / `DIV01` / port `15779`) using OpenVSRO's own `GFXFileManager/CBlowFish.cpp` (`key = "169841"`). Audited all **`86,657` files (`3.63 GiB`)** across all 5 `.pk2` archives, reconciled `155` `server_dep/silkroad/textdata/*.txt` tables, `22` `config/define.txt` flags, `47` `config/command.txt` commands, and `247` `resinfo/*.txt` UI layouts (`3,740` widgets; `209/220` classes matched in `SilkroadOnline/Client/client/*.h`; `810/858` C++ path literals matched). Recorded in `16-CLIENT-RESOURCE-SYSTEM.md` and `inventory/pk2_client_audit.json`. |

---

## 2. Source-Verified vs. Runtime-Unverified Distinction

- **Source-, PK2- & CI-Verified**:
  - All `5,217` repository files, all C++ server/client/SMC classes, all `461` named opcodes, all `16` SMC plugins, all `114` `RefRecords` + `59` `InstanceRecords` + `123+` stored procedure names referenced in C++ ODBC calls, and all `6` SQL scripts in `repo/sql/`.
  - All **`86,657` commercial vSRO 1.188 client `.pk2` files** (`Media.pk2`, `Data.pk2`, `Map.pk2`, `Music.pk2`, `Particles.pk2`, `SV.T = 188`, `155` `textdata/*.txt` tables, `247` `resinfo/*.txt` UI layouts, `22` `define.txt` flags, `47` `command.txt` commands) in `16-CLIENT-RESOURCE-SYSTEM.md` and `inventory/pk2_client_audit.json`.
  - Native Windows x64 MSVC v145 compilation and linking of `smc.exe` + all 16 `SMPlugins\*.dll` via GitHub Actions `build (smc_all)`, plus automated Linux GCC 14 `tests/SMCCoreTest` (`11/11` CI jobs GREEN).
- **Runtime-Unverified (`UNVERIFIED` until BLK-01 & BLK-03 execute on Windows)**:
  - Exact SQL Server column data types, nullability, default constraints, foreign keys, non-clustered indexes, and internal T-SQL bodies of stored procedures/triggers not present in `repo/sql/`.
  - Live PDH counter mapping of `SM_MACHINE_STATUS::adw[0..7]` on a specific Windows Server locale (currently rendered in `Machines Telemetry` using `adw[0..3]` returned by `MachineManager` `0xB009`).
  - Live High-DPI (>100% Windows scaling) visual polish and end-to-end live farm runtime smoke test of `smc.exe 1`.

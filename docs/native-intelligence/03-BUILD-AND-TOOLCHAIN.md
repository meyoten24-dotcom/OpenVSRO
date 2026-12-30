# 03 — Build System & Toolchain Audit

**Evidence Files:** `build.cmd`, `targets.py`, `OpenVSRO.sln`, `ide/*.vcxproj` (46 projects), `ide/OpenVSRO.props`, `tools/gen_ninja.py`, `tools/gen_ide_projects.py`, `tools/unity.py`, `tools/gen_stl.py`, `toolchain/env.cmd`, `Platform/Linux/build.py`, `.github/workflows/build.yml`, `docs/INSTALL.md`, `docs/MODERNIZE.md`, `docs/LINUX.md`.

---

## 1. Windows Native Toolchain (Primary Target)
- **Compiler:** Visual Studio 2026 — MSVC v145 (`cl.exe 19.5x`), **x64 only**, `/std:c++20` (`/permissive-`), static CRT `/MT`, warning level `/W3`, forced include `/FI BSLib\Toolset.h`, `/D_WIN32_WINNT=0x0500`.
- **Exceptions, Security & ABI:** `/EHa` (SEH-to-C++ catchable AVs via `_set_se_translator`), `/Zc:implicitNoexcept-`, `/GS`, `/NXCOMPAT`, `/DYNAMICBASE:NO`, `_ITERATOR_DEBUG_LEVEL=1` via `tools/gen_stl.py` + `BSLib/Toolset.h`, `legacy_stdio_float_rounding.obj`.
- **Build Engine:** `build.cmd` → `toolchain/env.cmd` → `tools/gen_ninja.py` (reads `targets.py`, emits `build/build.ninja` + `compile_commands.json` + unity batches via `tools/unity.py`) → `toolchain/ninja/ninja.exe`.
- **IDE Sync:** `python tools/gen_ide_projects.py` regenerates `OpenVSRO.sln` and all 46 `ide/*.vcxproj` + `.filters` Makefile projects directly from `targets.py`.
- **Verification Switches:** `WIRE_CHECK=1` (enables `BS_WIRE_ASSERT` layout validation), `NO_UI=1` (headless server console builds verified by `tools/check_imports.py`).

## 2. Build Targets (`targets.py`)
| Target | Outputs | Notes |
|---|---|---|
| `all` | `BSLib`, `BSNet`, `ServerFramework`, `SharedStl` | Core static libraries |
| `servers` | `CertificationServer`, `GlobalManager`, `MachineManager`, `DownloadServer`, `GatewayServer`, `FarmManager`, `AgentServer`, `SR_ShardManager`, `ImageTrans.dll`, `ServerFrameworkRes.dll` | All non-GameServer services |
| `gameserver` | `SR_GameServer.exe` | World simulation server |
| `gfxfilemanager` | `GFXFileManager.dll` | `.pk2` Blowfish archive & file layer |
| `client` / `client_lib` | `sro_client.exe` | Requires `toolchain/d3dx` |
| `launcher` / `replacer` | `Silkroad.exe` (MFC), `Replacer.exe` | Client patcher / launcher |
| `smc` / `smc_all` | `smc.exe`, `CommonGuiControl.dll`, `VerData.dll`, `MailSender.dll`, all `16` `SMPlugins\*.dll`, plus `win_sql_farm_test` | Native Win32 Dark Operations SMC + live Windows SQL/Farm/GUI CI check |
| `tests` / `gamemath` | `StlChecks`, `ThreadDep`, `LockFree`, `ChunkPool`, `CrtRuntime`, `GameMath` | DB-free native C++ unit tests |

## 3. Linux Native Toolchain & CI (`Platform/Linux/build.py`)
- **Compiler:** GCC 14 (`g++-14`) + Ninja on Ubuntu (`linux` CI job in `.github/workflows/build.yml`).
- **Built & Executed in CI:** Core Linux-ported libraries + unit tests (`StlChecks`, `ThreadDep`, `LockFree`, `ChunkPool`, `CrtRuntime`, and **`SMCCoreTest`** testing production `ServerArchitecture.cpp`, `SMAuditLog.cpp`, `SMCSetting.cpp`, `SMLog.cpp`, `MassiveMsg.cpp`, and `BSNet`).

## 4. Verified CI Pipeline (`.github/workflows/build.yml` — 11/11 Jobs GREEN)
- **Matrix:** `version`, `toolchain`, `linux` (`SMCCoreTest`), `build (replacer)`, `build (launcher)`, `build (gfxfilemanager)`, `build (servers)`, `build (smc_all)` (includes `win_sql_farm_test`: SQL Server 2025 Express + 11/11 `sql/SQL-*.sql` + 6-server live farm + native `smc.exe 1` GUI smoke test), `build (client)`, `build (gameserver)`, and `release` (Releases `v0.0.1`..`v0.0.9`).
- **Local Pre-Push Validation:** `python3 -m py_compile targets.py tools/gen_ninja.py`, `python3 -I tools/check_reinvention.py`, and `python3 -c "import tools.gen_ninja as g; print(len(g.describe([])))"`.

# 03 — Build System & Toolchain Audit

**Evidence Files:** `build.cmd`, `targets.py`, `OpenVSRO.sln`, `ide/*.vcxproj` (46 projects), `ide/OpenVSRO.props`, `tools/gen_ninja.py`, `tools/gen_ide_projects.py`, `tools/unity.py`, `tools/gen_stl.py`, `toolchain/env.cmd`, `docs/INSTALL.md`, `docs/MODERNIZE.md`, `docs/LINUX.md`.

## 1. Compiler & Platform Target
- **Compiler:** Visual Studio 2026 — MSVC v145 (`cl.exe 19.5x`), **x64 only**, `/std:c++20` (`/permissive-`), static CRT `/MT`.
- **Exceptions & Safety:** `/EHa` (SEH-to-C++ catchable AVs via `_set_se_translator`), `/Zc:implicitNoexcept-`, `/GS`, `/NXCOMPAT`, `/DYNAMICBASE:NO`, `_ITERATOR_DEBUG_LEVEL=1` via `tools/gen_stl.py` + `BSLib/Toolset.h`, `legacy_stdio_float_rounding.obj`.
- **Build Engine:** `build.cmd` → `toolchain/env.cmd` → `tools/gen_ninja.py` (reads `targets.py`, emits `build/build.ninja` + `compile_commands.json` + unity batches via `tools/unity.py`) → `toolchain/ninja/ninja.exe`.
- **IDE Sync:** `python tools/gen_ide_projects.py` regenerates `OpenVSRO.sln` and all 46 `ide/*.vcxproj` + `.filters` Makefile projects from `targets.py`.

## 2. Build Targets (`targets.py`)
- `all`: Core static libs (`BSLib`, `BSNet`, `ServerFramework`, `SharedStl`)
- `servers`: `GatewayServer`, `DownloadServer`, `MachineManager`, `CertificationServer`, `FarmManager`, `AgentServer`, `GlobalManager`, `SR_ShardManager`, `ImageTrans.dll`, `ServerFrameworkRes.dll`
- `gameserver`: `SR_GameServer.exe`
- `gfxfilemanager`: `GFXFileManager.dll`
- `client` / `client_lib`: `sro_client.exe` (requires `toolchain/d3dx`)
- `launcher` / `replacer`: `Silkroad.exe` (requires MFC), `Replacer.exe`
- `smc_all`: `smc.exe`, `CommonGuiControl.dll`, `VerData.dll`, `MailSender.dll`, and all 16 `SMPlugins/*.dll` (`smc` builds `smc.exe` alone)
- `tests` / `gamemath`: DB-free unit tests (`StlChecks`, `ThreadDep`, `LockFree`, `ChunkPool`, `CrtRuntime`, `GameMath`)

## 3. Sandbox Build Constraint
- **Linux x86_64 Sandbox:** Native Win32 MSVC compilation is **BLOCKED** here (no `cl.exe` / Windows SDK; `docs/LINUX.md` confirms nothing builds on Linux yet).
- **Verified Locally:** `targets.py`, `tools/gen_ide_projects.py`, `tools/gen_ninja.py`, and `tools/check_reinvention.py` execute cleanly on Python 3.

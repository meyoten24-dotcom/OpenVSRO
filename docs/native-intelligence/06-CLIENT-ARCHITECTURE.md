# 06 — Native Client Architecture Audit

**Evidence Basis:** Source-verified across 2,424 files in `SilkroadOnline/Client/` (`client/`: 2,272, `Launcher/`: 75, `Landscape/`: 66, `Replacer/`: 11), `JMX_Library/gfx/` (88), `GFXFileManager/` (6), `EngineCommon/` (9), `Common/Framework/` (14).

## 1. Sub-Projects
- `sro_client.exe` (`SilkroadOnline/Client/client/`): D3DX9_43 3D client, `CGWndBase`/`CIF*`/`CNIF*` UI (423 classes), 53 PK2 data-table readers (`Data/`), `CClientNet : CClientNetBase`, `CIFConsole` GM console, Ogg Vorbis sound.
- `Landscape` (`SilkroadOnline/Client/Landscape/`): Terrain, `MapEngine/`, heightfields, water reflections, fog, `SWorld` culling.
- `GFXMainFrame` (`JMX_Library/gfx/gfxmainframe/`): D3D9 device, `CProcess` state machine (Login / CharSelect / World), input/IME, camera, text.
- `GFXFileManager.dll` (`JMX_Library/GFXFileManager/`): Blowfish PK2 VFS (`169841`, `IFileManager`, `CJArchiveFm`).
- `Silkroad.exe` (`Launcher/`, MFC) & `Replacer.exe` (`Replacer/`): Launcher, auto-patcher, `silkcfg.dat`, PK2 version updater.

## 2. Execution Flow
```mermaid
flowchart TB
    WinMain["WinMain (SRO_Client.cpp)"] --> FM["GFXFileManager.dll (PK2 Archives)"]
    FM --> Data["Data/* (53 Table Readers)"]
    Data --> MF["CGFXMainFrame (D3D9, Audio, Input)"]
    MF --> Proc["CProcess (Login / CharSelect / World)"]
    Proc --> Net["CClientNet (Gateway -> Agent Blowfish TCP)"]
    Proc --> World["SWorld + Landscape/MapEngine"]
    Proc --> UI["CInterface + CGWndBase (423 UI Classes)"]
```

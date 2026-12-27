# 01 — Complete Repository Inventory & Coverage Reconciliation

**Target Version:** OpenVSRO vSRO 1.188 (Git HEAD `26961b4d`)
**Audit Date:** 2026-12-27
**Machine-Readable Artifacts:** `inventory/files.json`, `inventory/files.csv` (5,217 files), `inventory/directories.json` (133 dirs), `inventory/binaries.json` (33 binaries).

## 1. Coverage Reconciliation Summary

| Metric | Count | Status |
|---|---:|---|
| Total Directories Discovered (incl. root `.`) | 133 | 100% Inventoried |
| Total Files Discovered (excl. `.git/`) | 5,217 | 100% Classified |
| First-Party Repository Files | 4,338 | Automated Extraction + Targeted Deep Review |
| Third-Party Library Files (`ThirdParty/`) | 879 | Classified & Dependency-Mapped |
| Binary Files | 33 | Metadata & SHA-256 Verified; Internals Uninspected |
| SQL Scripts (`sql/*.sql`) | 6 | 100% Inspected |
| Database Backups (`.bak`, `.mdf`, `.ldf`) | 0 | NOT PRESENT in repo (`README.md`) |

## 2. Files by Component

| Component | File Count |
|---|---:|
| `Client-client` | 2272 |
| `Server-SR_GameServer` | 786 |
| `ThirdParty-asio-1.40.0` | 685 |
| `Server-SR_ShardManager` | 109 |
| `Build-IDE` | 93 |
| `Lib-gfx` | 88 |
| `Lib-BSLib` | 76 |
| `Client-Launcher` | 75 |
| `Client-Landscape` | 66 |
| `SMC-Plugin-SR_UserData` | 63 |
| `SMC-Plugin-SR_UserEdit` | 61 |
| `ThirdParty-jpeg-6b` | 61 |
| `ServerFramework` | 60 |
| `ThirdParty-lua-5.1` | 56 |
| `Lib-BSNet` | 52 |
| `Server-ServerCommon` | 51 |
| `ThirdParty-libvorbis-1.2.0` | 44 |
| `Server-GlobalManager` | 41 |
| `ThirdParty-zlib-1.1.4` | 27 |
| `Server-GatewayServer` | 26 |
| `SMC-Plugin-ServerControl` | 25 |
| `SMC-Plugin-ModulePatch` | 23 |
| `Lib-NavMesh_new` | 23 |
| `SMC-Plugin-CAS` | 22 |
| `Server-CertificationServer` | 20 |
| `Build-Tools` | 20 |
| `SMC-Plugin-SR_UserLog` | 19 |
| `SMC-Plugin-SR_UserPunishment` | 19 |
| `Tests` | 17 |
| `SMC-Core` | 16 |
| `Documentation` | 16 |
| `Common-Framework` | 14 |
| `SMC-Plugin-Common` | 13 |
| `Server-AgentServer` | 12 |
| `SMC-Plugin-SR_Scheduler` | 12 |
| `SMC-Plugin-Security` | 12 |
| `SMC-Framework` | 11 |
| `Client-Replacer` | 11 |
| `SMC-Plugin-IPBlock` | 10 |
| `SMC-Plugin-UserControl` | 10 |
| `SMC-Plugin-SR_Statistics` | 9 |
| `Lib-EngineCommon` | 9 |
| `Server-MachineManager` | 7 |
| `SMC-CommonGuiControl` | 7 |
| `Database-SQL` | 7 |
| `Root-Build` | 6 |
| `Server-FarmManager` | 6 |
| `SMC-Plugin-ConcurrentUserLog` | 6 |
| `SMC-Plugin-Notice` | 6 |
| `SMC-Plugin-SR_Notice` | 6 |
| `SMC-Plugin-UserStatistics` | 6 |
| `Lib-GFXFileManager` | 6 |
| `ThirdParty-libogg-1.1.3` | 6 |
| `Server-DownloadServer` | 5 |
| `Build-Toolchain` | 5 |
| `CI-Workflows` | 3 |

## 3. Files by Type

| File Type | File Count |
|---|---:|
| C/C++ Header | 3038 |
| C/C++ Source | 1940 |
| Visual Studio Project | 94 |
| Documentation/Data | 27 |
| Python Script | 27 |
| Binary Resource | 27 |
| Win32 Resource Script | 23 |
| Text/Other | 14 |
| Binary | 6 |
| SQL Script | 6 |
| Build/Shell Script | 5 |
| Configuration | 5 |
| Module Definition | 5 |

## 4. Complete Binary File Metadata Registry

| Relative Path | Component | Detected Type | Size (Bytes) | SHA-256 Prefix | Review State |
|---|---|---|---:|---|---|
| `JMX_CommonServers/CertificationServer/res/overlay.ico` | `Server-CertificationServer` | Windows Icon (ICO) | 3,638 | `a25e7adeb04b7c97...` | Uninspected internals (metadata verified) |
| `JMX_CommonServers/CertificationServer/res/state0.ico` | `Server-CertificationServer` | Windows Icon (ICO) | 3,638 | `90728d7253afb8e8...` | Uninspected internals (metadata verified) |
| `JMX_CommonServers/CertificationServer/res/state1.ico` | `Server-CertificationServer` | Windows Icon (ICO) | 3,638 | `19dddc831bf794c7...` | Uninspected internals (metadata verified) |
| `JMX_CommonServers/CertificationServer/res/state2.ico` | `Server-CertificationServer` | Windows Icon (ICO) | 3,638 | `6b9fafde45345398...` | Uninspected internals (metadata verified) |
| `JMX_CommonServers/CertificationServer/res/state3.ico` | `Server-CertificationServer` | Windows Icon (ICO) | 3,638 | `03ddb8d9b4559e3f...` | Uninspected internals (metadata verified) |
| `JMX_CommonServers/CertificationServer/res/state4.ico` | `Server-CertificationServer` | Windows Icon (ICO) | 3,638 | `b66a875a3edd11af...` | Uninspected internals (metadata verified) |
| `JMX_CommonServers/CertificationServer/res/state5.ico` | `Server-CertificationServer` | Windows Icon (ICO) | 4,398 | `e9ebd3f2dc366b02...` | Uninspected internals (metadata verified) |
| `JMX_CommonServers/CertificationServer/res/state6.ico` | `Server-CertificationServer` | Windows Icon (ICO) | 3,638 | `4b394ead1a3ed320...` | Uninspected internals (metadata verified) |
| `JMX_CommonServers/CertificationServer/res/state7.ico` | `Server-CertificationServer` | Windows Icon (ICO) | 3,638 | `fc36cef04d9ecffe...` | Uninspected internals (metadata verified) |
| `JMX_CommonServers/CertificationServer/res/state8.ico` | `Server-CertificationServer` | Windows Icon (ICO) | 3,638 | `a210e48c3afa14a5...` | Uninspected internals (metadata verified) |
| `JMX_CommonServers/GatewayServer/ImageTrans/res/ImageTrans.tlb` | `Server-GatewayServer` | Binary (magic=4d53465402000100) | 2,480 | `9ac554a8ab6782eb...` | Uninspected internals (metadata verified) |
| `JMX_CommonServers/GatewayServer/ImageTrans/res/glyphs.bin` | `Server-GatewayServer` | Binary (magic=0000000001000000) | 12,058,624 | `8b157c54cfb76177...` | Uninspected internals (metadata verified) |
| `JMX_CommonServers/Tools/ServiceManager/CommonGuiControl/resources/102.wav` | `SMC-CommonGuiControl` | Binary (magic=52494646666a0100) | 92,782 | `9ba4f45ddef1542b...` | Uninspected internals (metadata verified) |
| `JMX_CommonServers/Tools/ServiceManager/CommonGuiControl/resources/103.wav` | `SMC-CommonGuiControl` | Binary (magic=5249464670b00600) | 438,392 | `0d33440f3daf79f4...` | Uninspected internals (metadata verified) |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/ModulePatch/resources/101.ico` | `SMC-Plugin-ModulePatch` | Windows Icon (ICO) | 1,406 | `d2fdea8b92fc908f...` | Uninspected internals (metadata verified) |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/ModulePatch/resources/102.ico` | `SMC-Plugin-ModulePatch` | Windows Icon (ICO) | 1,406 | `703384aea263ba32...` | Uninspected internals (metadata verified) |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/ModulePatch/resources/103.bmp` | `SMC-Plugin-ModulePatch` | Windows Bitmap (BMP) | 1,014 | `9bdf3bc15000752e...` | Uninspected internals (metadata verified) |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/res/102.ico` | `SMC-Plugin-ServerControl` | Windows Icon (ICO) | 3,638 | `a25e7adeb04b7c97...` | Uninspected internals (metadata verified) |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/res/103.ico` | `SMC-Plugin-ServerControl` | Windows Icon (ICO) | 3,638 | `90728d7253afb8e8...` | Uninspected internals (metadata verified) |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/res/104.ico` | `SMC-Plugin-ServerControl` | Windows Icon (ICO) | 3,638 | `03ddb8d9b4559e3f...` | Uninspected internals (metadata verified) |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/res/105.ico` | `SMC-Plugin-ServerControl` | Windows Icon (ICO) | 3,638 | `a210e48c3afa14a5...` | Uninspected internals (metadata verified) |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/res/106.ico` | `SMC-Plugin-ServerControl` | Windows Icon (ICO) | 3,638 | `4b394ead1a3ed320...` | Uninspected internals (metadata verified) |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/res/107.ico` | `SMC-Plugin-ServerControl` | Windows Icon (ICO) | 3,638 | `19dddc831bf794c7...` | Uninspected internals (metadata verified) |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/res/108.ico` | `SMC-Plugin-ServerControl` | Windows Icon (ICO) | 4,398 | `e9ebd3f2dc366b02...` | Uninspected internals (metadata verified) |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/res/109.ico` | `SMC-Plugin-ServerControl` | Windows Icon (ICO) | 3,638 | `6b9fafde45345398...` | Uninspected internals (metadata verified) |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/res/110.ico` | `SMC-Plugin-ServerControl` | Windows Icon (ICO) | 3,638 | `b66a875a3edd11af...` | Uninspected internals (metadata verified) |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/res/114.ico` | `SMC-Plugin-ServerControl` | Windows Icon (ICO) | 1,406 | `a2bf675784c44814...` | Uninspected internals (metadata verified) |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/res/115.ico` | `SMC-Plugin-ServerControl` | Windows Icon (ICO) | 1,406 | `b090e268de48b6a2...` | Uninspected internals (metadata verified) |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/res/122.wav` | `SMC-Plugin-ServerControl` | Binary (magic=52494646666a0100) | 92,782 | `9ba4f45ddef1542b...` | Uninspected internals (metadata verified) |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/res/123.wav` | `SMC-Plugin-ServerControl` | Binary (magic=5249464670b00600) | 438,392 | `0d33440f3daf79f4...` | Uninspected internals (metadata verified) |
| `SilkroadOnline/Client/Launcher/res/Silkroad.res` | `Client-Launcher` | Win32 Compiled Resource (.res) | 15,616 | `50d1caebe5d9cde4...` | Uninspected internals (metadata verified) |
| `SilkroadOnline/Client/Replacer/Replacer.ico` | `Client-Replacer` | Windows Icon (ICO) | 2,238 | `bfdda869305d3bad...` | Uninspected internals (metadata verified) |
| `SilkroadOnline/Client/client/res/sro_client.res` | `Client-client` | Win32 Compiled Resource (.res) | 45,580 | `3b3f52b5c9ca1a47...` | Uninspected internals (metadata verified) |

## 5. Complete Directory Coverage Table (133 Directories)

| Directory | Component | Direct Files | Recursive Files | Status |
|---|---|---:|---:|---|
| `.` | `Root` | 6 | 5217 | Inventoried |
| `.github` | `CI-Workflows` | 0 | 3 | Inventoried |
| `.github/workflows` | `CI-Workflows` | 3 | 3 | Inventoried |
| `Common` | `Common-Framework` | 0 | 14 | Inventoried |
| `Common/Framework` | `Common-Framework` | 14 | 14 | Inventoried |
| `JMX_CommonServers` | `Server` | 0 | 473 | Inventoried |
| `JMX_CommonServers/AgentServer` | `Server-AgentServer` | 12 | 12 | Inventoried |
| `JMX_CommonServers/CertificationServer` | `Server-CertificationServer` | 9 | 20 | Inventoried |
| `JMX_CommonServers/CertificationServer/res` | `Server-CertificationServer` | 11 | 11 | Inventoried |
| `JMX_CommonServers/DownloadServer` | `Server-DownloadServer` | 5 | 5 | Inventoried |
| `JMX_CommonServers/FarmManager` | `Server-FarmManager` | 6 | 6 | Inventoried |
| `JMX_CommonServers/GatewayServer` | `Server-GatewayServer` | 20 | 26 | Inventoried |
| `JMX_CommonServers/GatewayServer/ImageTrans` | `Server-GatewayServer` | 3 | 6 | Inventoried |
| `JMX_CommonServers/GatewayServer/ImageTrans/res` | `Server-GatewayServer` | 3 | 3 | Inventoried |
| `JMX_CommonServers/GlobalManager` | `Server-GlobalManager` | 32 | 41 | Inventoried |
| `JMX_CommonServers/GlobalManager/Billing` | `Server-GlobalManager` | 9 | 9 | Inventoried |
| `JMX_CommonServers/MachineManager` | `Server-MachineManager` | 7 | 7 | Inventoried |
| `JMX_CommonServers/Tools` | `Server-Tools` | 0 | 356 | Inventoried |
| `JMX_CommonServers/Tools/ServiceManager` | `SMC` | 0 | 356 | Inventoried |
| `JMX_CommonServers/Tools/ServiceManager/CommonGuiControl` | `SMC-CommonGuiControl` | 5 | 7 | Inventoried |
| `JMX_CommonServers/Tools/ServiceManager/CommonGuiControl/resources` | `SMC-CommonGuiControl` | 2 | 2 | Inventoried |
| `JMX_CommonServers/Tools/ServiceManager/Framework` | `SMC-Framework` | 11 | 11 | Inventoried |
| `JMX_CommonServers/Tools/ServiceManager/Plugins` | `SMC-Plugins` | 0 | 322 | Inventoried |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/CAS` | `SMC-Plugin-CAS` | 22 | 22 | Inventoried |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/Common` | `SMC-Plugin-Common` | 13 | 13 | Inventoried |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/ConcurrentUserLog` | `SMC-Plugin-ConcurrentUserLog` | 6 | 6 | Inventoried |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/IPBlock` | `SMC-Plugin-IPBlock` | 10 | 10 | Inventoried |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/ModulePatch` | `SMC-Plugin-ModulePatch` | 16 | 23 | Inventoried |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/ModulePatch/VerData` | `SMC-Plugin-ModulePatch` | 4 | 4 | Inventoried |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/ModulePatch/resources` | `SMC-Plugin-ModulePatch` | 3 | 3 | Inventoried |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/Notice` | `SMC-Plugin-Notice` | 6 | 6 | Inventoried |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/SR_Notice` | `SMC-Plugin-SR_Notice` | 6 | 6 | Inventoried |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/SR_Scheduler` | `SMC-Plugin-SR_Scheduler` | 12 | 12 | Inventoried |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/SR_Statistics` | `SMC-Plugin-SR_Statistics` | 9 | 9 | Inventoried |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserData` | `SMC-Plugin-SR_UserData` | 63 | 63 | Inventoried |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserEdit` | `SMC-Plugin-SR_UserEdit` | 61 | 61 | Inventoried |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserLog` | `SMC-Plugin-SR_UserLog` | 19 | 19 | Inventoried |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserPunishment` | `SMC-Plugin-SR_UserPunishment` | 16 | 19 | Inventoried |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserPunishment/MailSender` | `SMC-Plugin-SR_UserPunishment` | 3 | 3 | Inventoried |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/Security` | `SMC-Plugin-Security` | 12 | 12 | Inventoried |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl` | `SMC-Plugin-ServerControl` | 12 | 25 | Inventoried |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/res` | `SMC-Plugin-ServerControl` | 13 | 13 | Inventoried |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/UserControl` | `SMC-Plugin-UserControl` | 10 | 10 | Inventoried |
| `JMX_CommonServers/Tools/ServiceManager/Plugins/UserStatistics` | `SMC-Plugin-UserStatistics` | 6 | 6 | Inventoried |
| `JMX_CommonServers/Tools/ServiceManager/SMC` | `SMC-Core` | 16 | 16 | Inventoried |
| `JMX_Library` | `Library` | 0 | 254 | Inventoried |
| `JMX_Library/BSLib` | `Lib-BSLib` | 28 | 76 | Inventoried |
| `JMX_Library/BSLib/DB` | `Lib-BSLib` | 6 | 6 | Inventoried |
| `JMX_Library/BSLib/NewSchedule` | `Lib-BSLib` | 6 | 6 | Inventoried |
| `JMX_Library/BSLib/Util` | `Lib-BSLib` | 12 | 12 | Inventoried |
| `JMX_Library/BSLib/file` | `Lib-BSLib` | 10 | 10 | Inventoried |
| `JMX_Library/BSLib/thread` | `Lib-BSLib` | 14 | 14 | Inventoried |
| `JMX_Library/BSNet` | `Lib-BSNet` | 41 | 52 | Inventoried |
| `JMX_Library/BSNet/security` | `Lib-BSNet` | 11 | 11 | Inventoried |
| `JMX_Library/EngineCommon` | `Lib-EngineCommon` | 9 | 9 | Inventoried |
| `JMX_Library/GFXFileManager` | `Lib-GFXFileManager` | 6 | 6 | Inventoried |
| `JMX_Library/NavMesh_new` | `Lib-NavMesh_new` | 23 | 23 | Inventoried |
| `JMX_Library/gfx` | `Lib-gfx` | 0 | 88 | Inventoried |
| `JMX_Library/gfx/GFXFileManager` | `Lib-gfx` | 48 | 48 | Inventoried |
| `JMX_Library/gfx/gfxmainframe` | `Lib-gfx` | 40 | 40 | Inventoried |
| `JMX_ServerFramework` | `ServerFramework` | 1 | 60 | Inventoried |
| `JMX_ServerFramework/ServerFramework` | `ServerFramework` | 59 | 59 | Inventoried |
| `SilkroadOnline` | `SilkroadOnline` | 0 | 3370 | Inventoried |
| `SilkroadOnline/Client` | `SilkroadOnline` | 0 | 2424 | Inventoried |
| `SilkroadOnline/Client/Landscape` | `Client-Landscape` | 0 | 66 | Inventoried |
| `SilkroadOnline/Client/Landscape/MapEngine` | `Client-Landscape` | 66 | 66 | Inventoried |
| `SilkroadOnline/Client/Launcher` | `Client-Launcher` | 74 | 75 | Inventoried |
| `SilkroadOnline/Client/Launcher/res` | `Client-Launcher` | 1 | 1 | Inventoried |
| `SilkroadOnline/Client/Replacer` | `Client-Replacer` | 11 | 11 | Inventoried |
| `SilkroadOnline/Client/client` | `Client-client` | 2168 | 2272 | Inventoried |
| `SilkroadOnline/Client/client/Data` | `Client-client` | 103 | 103 | Inventoried |
| `SilkroadOnline/Client/client/res` | `Client-client` | 1 | 1 | Inventoried |
| `SilkroadOnline/Server` | `SilkroadOnline` | 0 | 946 | Inventoried |
| `SilkroadOnline/Server/SR_GameServer` | `Server-SR_GameServer` | 431 | 786 | Inventoried |
| `SilkroadOnline/Server/SR_GameServer/Object` | `Server-SR_GameServer` | 4 | 4 | Inventoried |
| `SilkroadOnline/Server/SR_GameServer/Quest` | `Server-SR_GameServer` | 349 | 349 | Inventoried |
| `SilkroadOnline/Server/SR_GameServer/skill` | `Server-SR_GameServer` | 2 | 2 | Inventoried |
| `SilkroadOnline/Server/SR_ShardManager` | `Server-SR_ShardManager` | 109 | 109 | Inventoried |
| `SilkroadOnline/Server/ServerCommon` | `Server-ServerCommon` | 51 | 51 | Inventoried |
| `ThirdParty` | `ThirdParty` | 0 | 879 | Inventoried |
| `ThirdParty/asio-1.40.0` | `ThirdParty-asio-1.40.0` | 2 | 685 | Inventoried |
| `ThirdParty/asio-1.40.0/include` | `ThirdParty-asio-1.40.0` | 1 | 683 | Inventoried |
| `ThirdParty/asio-1.40.0/include/asio` | `ThirdParty-asio-1.40.0` | 145 | 682 | Inventoried |
| `ThirdParty/asio-1.40.0/include/asio/detail` | `ThirdParty-asio-1.40.0` | 260 | 327 | Inventoried |
| `ThirdParty/asio-1.40.0/include/asio/detail/impl` | `ThirdParty-asio-1.40.0` | 67 | 67 | Inventoried |
| `ThirdParty/asio-1.40.0/include/asio/execution` | `ThirdParty-asio-1.40.0` | 16 | 16 | Inventoried |
| `ThirdParty/asio-1.40.0/include/asio/experimental` | `ThirdParty-asio-1.40.0` | 17 | 27 | Inventoried |
| `ThirdParty/asio-1.40.0/include/asio/experimental/detail` | `ThirdParty-asio-1.40.0` | 3 | 3 | Inventoried |
| `ThirdParty/asio-1.40.0/include/asio/experimental/impl` | `ThirdParty-asio-1.40.0` | 7 | 7 | Inventoried |
| `ThirdParty/asio-1.40.0/include/asio/generic` | `ThirdParty-asio-1.40.0` | 5 | 7 | Inventoried |
| `ThirdParty/asio-1.40.0/include/asio/generic/detail` | `ThirdParty-asio-1.40.0` | 1 | 2 | Inventoried |
| `ThirdParty/asio-1.40.0/include/asio/generic/detail/impl` | `ThirdParty-asio-1.40.0` | 1 | 1 | Inventoried |
| `ThirdParty/asio-1.40.0/include/asio/impl` | `ThirdParty-asio-1.40.0` | 50 | 50 | Inventoried |
| `ThirdParty/asio-1.40.0/include/asio/ip` | `ThirdParty-asio-1.40.0` | 25 | 40 | Inventoried |
| `ThirdParty/asio-1.40.0/include/asio/ip/detail` | `ThirdParty-asio-1.40.0` | 2 | 3 | Inventoried |
| `ThirdParty/asio-1.40.0/include/asio/ip/detail/impl` | `ThirdParty-asio-1.40.0` | 1 | 1 | Inventoried |
| `ThirdParty/asio-1.40.0/include/asio/ip/impl` | `ThirdParty-asio-1.40.0` | 12 | 12 | Inventoried |
| `ThirdParty/asio-1.40.0/include/asio/local` | `ThirdParty-asio-1.40.0` | 5 | 7 | Inventoried |
| `ThirdParty/asio-1.40.0/include/asio/local/detail` | `ThirdParty-asio-1.40.0` | 1 | 2 | Inventoried |
| `ThirdParty/asio-1.40.0/include/asio/local/detail/impl` | `ThirdParty-asio-1.40.0` | 1 | 1 | Inventoried |
| `ThirdParty/asio-1.40.0/include/asio/posix` | `ThirdParty-asio-1.40.0` | 5 | 5 | Inventoried |
| `ThirdParty/asio-1.40.0/include/asio/ssl` | `ThirdParty-asio-1.40.0` | 8 | 27 | Inventoried |
| `ThirdParty/asio-1.40.0/include/asio/ssl/detail` | `ThirdParty-asio-1.40.0` | 12 | 14 | Inventoried |
| `ThirdParty/asio-1.40.0/include/asio/ssl/detail/impl` | `ThirdParty-asio-1.40.0` | 2 | 2 | Inventoried |
| `ThirdParty/asio-1.40.0/include/asio/ssl/impl` | `ThirdParty-asio-1.40.0` | 5 | 5 | Inventoried |
| `ThirdParty/asio-1.40.0/include/asio/traits` | `ThirdParty-asio-1.40.0` | 14 | 14 | Inventoried |
| `ThirdParty/asio-1.40.0/include/asio/ts` | `ThirdParty-asio-1.40.0` | 8 | 8 | Inventoried |
| `ThirdParty/asio-1.40.0/include/asio/windows` | `ThirdParty-asio-1.40.0` | 9 | 9 | Inventoried |
| `ThirdParty/jpeg-6b` | `ThirdParty-jpeg-6b` | 61 | 61 | Inventoried |
| `ThirdParty/libogg-1.1.3` | `ThirdParty-libogg-1.1.3` | 2 | 6 | Inventoried |
| `ThirdParty/libogg-1.1.3/include` | `ThirdParty-libogg-1.1.3` | 0 | 2 | Inventoried |
| `ThirdParty/libogg-1.1.3/include/ogg` | `ThirdParty-libogg-1.1.3` | 2 | 2 | Inventoried |
| `ThirdParty/libogg-1.1.3/src` | `ThirdParty-libogg-1.1.3` | 2 | 2 | Inventoried |
| `ThirdParty/libvorbis-1.2.0` | `ThirdParty-libvorbis-1.2.0` | 2 | 44 | Inventoried |
| `ThirdParty/libvorbis-1.2.0/include` | `ThirdParty-libvorbis-1.2.0` | 0 | 2 | Inventoried |
| `ThirdParty/libvorbis-1.2.0/include/vorbis` | `ThirdParty-libvorbis-1.2.0` | 2 | 2 | Inventoried |
| `ThirdParty/libvorbis-1.2.0/lib` | `ThirdParty-libvorbis-1.2.0` | 40 | 40 | Inventoried |
| `ThirdParty/lua-5.1` | `ThirdParty-lua-5.1` | 1 | 56 | Inventoried |
| `ThirdParty/lua-5.1/src` | `ThirdParty-lua-5.1` | 55 | 55 | Inventoried |
| `ThirdParty/zlib-1.1.4` | `ThirdParty-zlib-1.1.4` | 27 | 27 | Inventoried |
| `docs` | `Documentation` | 7 | 16 | Inventoried |
| `docs/hotfixes` | `Documentation` | 7 | 7 | Inventoried |
| `docs/native-intelligence` | `Documentation` | 0 | 0 | Inventoried |
| `docs/native-intelligence/inventory` | `Documentation` | 2 | 0 | Inventoried |
| `docs/original-bugs` | `Documentation` | 2 | 2 | Inventoried |
| `ide` | `Build-IDE` | 93 | 93 | Inventoried |
| `sql` | `Database-SQL` | 7 | 7 | Inventoried |
| `tests` | `Tests` | 14 | 17 | Inventoried |
| `tests/expected` | `Tests` | 3 | 3 | Inventoried |
| `toolchain` | `Build-Toolchain` | 4 | 5 | Inventoried |
| `toolchain/test` | `Build-Toolchain` | 1 | 1 | Inventoried |
| `tools` | `Build-Tools` | 19 | 20 | Inventoried |
| `tools/Release` | `Build-Tools` | 1 | 1 | Inventoried |

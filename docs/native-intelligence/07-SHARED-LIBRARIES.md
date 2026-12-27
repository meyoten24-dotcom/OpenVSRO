# 07 — Shared Libraries & Frameworks Audit

**Evidence Basis:** `JMX_Library/` (`BSLib`: 76, `BSNet`: 52, `EngineCommon`: 9, `GFXFileManager`: 6, `NavMesh_new`: 23, `gfx`: 88), `JMX_ServerFramework/` (60), `Common/Framework/` (14), `ThirdParty/` (879).

- **`JMX_Library/BSLib` (76 files):** ODBC DB layer (`CDatabase`, `CDBSessionMgr`, `CDBQuery`, `CDBTable`, `CDBRecord`, `CDBRecStream`, `CCustomAllocator`), Threading (`CCriticalSectionBS`, `CTask`, `CServiceObject`, `CScriptState` Lua wrapper), `NewSchedule` (10 schedule rule types + `CScheduleManager` + `CScheduleExecutor`), Memory/STL (`CChunkAllocatorMT/ST`, `PoolStl.h`, `PointerMap/List`, `SharedStl.h`, `StdextHash.h`, `Toolset.h`, `WirePtr.h`), `CStringCheck` name filter, `CDateTime`/`CTimeSpan`, `BSDebug` minidumps & Kestrel crash intake.
- **`JMX_Library/BSNet` (52 files):** `IBSNet` (42 slots), `CNetEngine` over Asio 1.40.0 (`NetSocket.cpp`), `CSessionTable`, `CMsg`/`CMsgPool`, `CQueMT`, `CUdpPingServer`, `BlowFish`/`MD5`/DH key exchange (`security/`).
- **`JMX_ServerFramework/ServerFramework` (60 files):** Unified August 2011 framework (`FRAMEWORK.md`): `CServerApp`, `CServerProcessMain/Overlap/Cert`, `COverlapJob`, `ServerConfig`, `CertData.h`, `ServerBody.h`, `CServerFrameWindow`, `CServerConsole` (`NO_UI=1`), `CWin32SizeRuler`, `CWin32Dialog`, `CWin32PopupMenu`, `GdiUtil`, `CSimpleFTP`, `CrashDump`.
- **`Common/Framework` (14 files):** `CMassiveMsg` (`0x600D`), `CClientNetBase`, `CClientNetDataBase`, `CClientProcessBase`.
- **`JMX_Library/NavMesh_new` (23 files) & `EngineCommon` (9 files):** `.nvm` navigation mesh (`CNavMesh`, `CRefBlock`, `MapLoader`), `CMemPool`, `CAllocPool`.
- **`ThirdParty/` (879 files):** `asio-1.40.0` (685), `jpeg-6b` (61), `lua-5.1` (56), `libvorbis-1.2.0` + `libogg-1.1.3` (50), `zlib-1.1.4` (27).

# 04 — Native OpenVSRO C/C++ Coding Style Guide

**Evidence Basis:** Direct inspection of `JMX_Library/`, `JMX_ServerFramework/`, `SilkroadOnline/`, `JMX_CommonServers/Tools/ServiceManager/`, and `docs/PORTING_RULES.md`.

## 1. Naming Conventions
| Construct | Convention | Verified Examples |
|---|---|---|
| Classes | `C` + PascalCase | `CServerApp`, `CFrameWindow`, `CGObjPC`, `CSkillManager`, `CNetEngine`, `CDBTable` |
| Abstract Interfaces | `I` + `__declspec(novtable)` struct | `ISMPlugin`, `ISMNet`, `ISMServerArchitecture`, `IBSNet`, `IFileManager`, `ISchedule` |
| Client UI Windows | `CIF` / `CNIF` / `CGWnd` | `CIFMainPopup`, `CIFInventory`, `CNIFWorldMap`, `CGWndBase`, `CIFConsole` |
| Wire/DB Structs | `ALL_CAPS_SNAKE` or `s`/`S` + PascalCase | `SERVER_BODY`, `CERT_SHARD`, `SM_SERVER_FACULTY`, `sPluginCreateInfo`, `sSMCSetting` |
| Members | `m_` + Hungarian prefix | `m_hWnd`, `m_pNet`, `m_dwSessionID`, `m_wOpcode`, `m_bySecurityGroup`, `m_bConnected`, `m_strName`, `m_listPlugin`, `m_mapShard` |
| Globals / Statics | `g_` / `s_` / `ms_` | `g_SMNet`, `g_pSMNet`, `g_ServerArchitecture`, `g_SMCSetting`, `s_ShardDB`, `CSingletonT<T>::ms_pInstance` |
| Function Pointers | `PFN_` / `pfn` | `PFN_CREATE_PLUGIN`, `PFN_SM_LOG`, `PFN_SM_MSG_HANDLER` |
| Message Handlers | `OnMsg_<HEX>` / `On<Event>` | `OnMsg_2001`, `OnMsg_B001`, `OnSessionHandshaked`, `OnDispatch`, `OnNotify` |

## 2. Memory, 64-Bit & Wire Discipline
- Never use raw offset pointer arithmetic (`*(DWORD*)((BYTE*)p + 0x1C)`). Keep original 32-bit offsets in comments only.
- Use `DWORD_PTR` / `INT_PTR` / `WPARAM` / `LPARAM` for pointer-carrying values (zero `C4302`/`C4311`/`C4312`).
- Protect all wire/file/DB structs with `#pragma pack(push, N)` + `BS_WIRE_ASSERT(sizeof(T) == ...)`.
- Use native pools: `CChunkAllocatorMT/ST`, `CMsgPool` (`AllocMsg`/`ReleaseMsg`), `CMassiveMsg::Alloc`/`Free`, Client `LVector`/`LList`/`LMap`/`LHashMap`/`LString`/`LWString` (`PoolStl.h`) & `CMemPool` (`MemPool.h`), `BSLib/StdextHash.h` for `stdext::hash_map`/`hash_set`.
- Use `<winsock2.h>` before `<windows.h>`, CRT safe strings (`strcpy_s`, `sprintf_s`, `StringCchPrintfA`), and post Win32 UI updates onto the UI thread (`PostMessageA`).
- Never include another executable's headers across projects (`docs/PORTING_RULES.md`).

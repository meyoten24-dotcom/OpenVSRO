# 23 — Native SMC Plugin Architecture & Extension Guide

**Contract Headers:** `JMX_CommonServers/Tools/ServiceManager/Framework/` (`ISMPlugin.h`, `ISMNet.h`, `ISMServerArchitecture.h`, `SMCSetting.h`, `SMLog.h`).

## 1. Binary ABI Contract (MUST NOT BREAK)

- **Exported Entry Point:** `bool __cdecl CreatePlugin(sPluginCreateInfo* pInfo)` exported as `?CreatePlugin@@YA_NPAUsPluginCreateInfo@@@Z` (`SM_CREATE_PLUGIN_EXPORT`).
- **Discovery & Authorization:** `CFrameWindow::LoadPlugins()` scans `.\SMPlugins\*.dll`, checks `g_ServerArchitecture.HasPermission("SMC_Plugin_<stem>")`, calls `CreatePlugin(&info)` passing `hParent = m_TabWindow.m_hWnd`, `pNet = g_pSMNet`, `pArch = g_pServerArchitecture`, `pSetting = &g_SMCSetting`, `pfnLog = g_pfnSMLog`.
- **Vtable Stability:**
  - `ISMPlugin` (5 slots): `Create` (0), `Destroy` (1), `GetHWnd` (2), `OnMsg` (3), `~ISMPlugin` (4).
  - `ISMNet` (13 slots): `Start`..`GetDivisionManagerSessionID`.
  - `ISMServerArchitecture` (35 slots): `FindModuleByName`..`CollectServerCords`.
  - `sSMCSetting` (`0x530` bytes): fixed field offsets read directly by original plugins (`szCurrentDir`, `bApplyAutoStartService`, `szUserID`, `bySecurityGroup`, `bLoggedIn`).

## 2. How to Add a New Native SMC Management Plugin

1. Create `JMX_CommonServers/Tools/ServiceManager/Plugins/<MyPlugin>/` with a class implementing `ISMPlugin`.
2. Export `CreatePlugin(sPluginCreateInfo* pInfo)` storing `pInfo->pNet`, `pInfo->pArch`, `pInfo->pSetting`, `pInfo->pfnLog`; create a child Win32 window under `pInfo->hParent`; assign `pInfo->pPlugin = pObj` and `strcpy_s(pInfo->pszName, MAX_PATH, "MyModule")`.
3. Communicate with GlobalManager via `pNet->SendMsg(pNet->AllocMsg(wOp))` or with ShardManager via `pNet->SendMsgToShardManager(wShardID, pMsg)` (`0x7203`). Handle replies in `ISMPlugin::OnMsg(CMsg*, CMassiveMsg*)`.
4. Add `"SMC_Plugin_<MyPlugin>"` to `_SecurityDescription` and assign to authorized operator groups in `_SecurityDescriptionGroupAssign`.
5. Register the plugin tuple in `targets.py` (`plugins = [...]`) and regenerate IDE projects via `python tools/gen_ide_projects.py`.

# 24 — Configuration Systems Audit

## 1. Authoritative Configuration Files

| File | Consumer(s) | Parser Location | Key Directives |
|---|---|---|---|
| `Server.cfg` | All 9 server executables | `JMX_ServerFramework/ServerFramework/ServerConfig.cpp` | `Certification "<ip>",<port>`, `PublicIP`, `ServerUI "window"\|"console"`, `IBUVEnabled "0"\|"1"`, `SilkDataHashKey`, `CertifyUserKey`, `ShutdownProcessTimeout`, `MsgCountOfDumpTrigger`, `MsgDumpTriggerElapseTick`, `CrashReportURL`, `CrashReportEnvironment`, `CertificationDBConfig`, `AccountDBConfig`, `BillingIP`, `BillingPort`, `BillingWhitelistIPs` |
| `ServiceManager.cfg` | `smc.exe` & Plugins | `JMX_CommonServers/Tools/ServiceManager/SMC/WinMain.cpp` (`LoadSetting`) | `SMC { DivisionManager "<ip>",<port>; ApplyAutoStartService 0\|1 }`, `ModulePatch { SrcPath; DestPath }`, arbitrary `<Section> { <Key> <Value> }` loaded into `g_SMCSetting.mapSection` |
| `SMC_ServerControl.cfg` | `ServerControl.dll` | `Plugins/ServerControl/` | Architecture node layout positions & auto-start service list |
| `SMC_Punishment.cfg` | `SR_UserPunishment.dll` | `Plugins/SR_UserPunishment/` | Punishment templates & SMTP/MailSender parameters |
| `Setting\CrashReport.ini` | `sro_client.exe`, `Silkroad.exe` | `BSLib/BSDebug.cpp` | `[CrashReport] URL=off\|<url>, Environment=production` |
| `silkcfg.dat` / `type.txt` | `sro_client.exe`, `Silkroad.exe` | `Client/` | Display resolution, graphics quality, language string |
| `Setting\gmwpfort.dat` | `sro_client.exe`, `SR_UserEdit.dll` | `CIFConsole.cpp`, `SR_UserEdit` | GM teleport waypoints (located via `HKLM\SOFTWARE\Joymax\Silkroad\InstallPath`) |

## 2. Extracted Code-Level Configuration Keys (34 Keys)

| Configuration Key | Source Evidence |
|---|---|
| `, ` | `SilkroadOnline/Client/Launcher/BSClientApp.cpp:49, SilkroadOnline/Client/Launcher/BSClientApp.cpp:50, SilkroadOnline/Client/client/client.cpp:324` |
| `./billing.ini` | `JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.cpp:170, JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.cpp:171, JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.cpp:172` |
| `AccountDBConfig` | `JMX_CommonServers/GatewayServer/GatewayServer.cpp:273, JMX_CommonServers/GatewayServer/GatewayServer.cpp:305, JMX_CommonServers/GlobalManager/GlobalManager.cpp:318` |
| `AutomatedPunisher` | `JMX_CommonServers/GlobalManager/GlobalManager.cpp:102` |
| `CertifyUserKey` | `JMX_CommonServers/GatewayServer/CertifyDB.cpp:26` |
| `CountryCodeFile` | `JMX_CommonServers/GlobalManager/GlobalManagerSlave.cpp:253` |
| `IBUVCharacterSet` | `JMX_CommonServers/GatewayServer/GatewayServer.cpp:415` |
| `IBUVEnabled` | `JMX_CommonServers/GatewayServer/GatewayServer.cpp:392` |
| `IBUVFailureBlockTimeMin` | `JMX_CommonServers/GlobalManager/GlobalManager.cpp:108` |
| `IBUVFailureIPExpirySeconds` | `JMX_CommonServers/GatewayServer/GatewayServer.cpp:457` |
| `IBUVFailureIPTolerance` | `JMX_CommonServers/GatewayServer/GatewayServer.cpp:451` |
| `IBUVFailureTolerance` | `JMX_CommonServers/GlobalManager/GlobalManager.cpp:107` |
| `IBUVPunishmentDescription` | `JMX_CommonServers/GlobalManager/GlobalManager.cpp:110` |
| `IBUVPunishmentGuide` | `JMX_CommonServers/GlobalManager/GlobalManager.cpp:109` |
| `IBUVQueuePrepareRatio` | `JMX_CommonServers/GatewayServer/GatewayServer.cpp:409` |
| `IBUVQueueReserveCount` | `JMX_CommonServers/GatewayServer/GatewayServer.cpp:403` |
| `IBUVStringSize` | `JMX_CommonServers/GatewayServer/GatewayServer.cpp:434` |
| `LoginFailureBlockTimeMin` | `JMX_CommonServers/GlobalManager/GlobalManager.cpp:104` |
| `LoginFailureTolerance` | `JMX_CommonServers/GlobalManager/GlobalManager.cpp:103` |
| `LoginPunishmentDescription` | `JMX_CommonServers/GlobalManager/GlobalManager.cpp:106` |
| `LoginPunishmentGuide` | `JMX_CommonServers/GlobalManager/GlobalManager.cpp:105` |
| `MOTPFailureBlockTimeMin` | `JMX_CommonServers/GlobalManager/GlobalManager.cpp:112` |
| `MOTPFailureTolerance` | `JMX_CommonServers/GlobalManager/GlobalManager.cpp:111` |
| `MOTPPunishmentDescription` | `JMX_CommonServers/GlobalManager/GlobalManager.cpp:114` |
| `MOTPPunishmentGuide` | `JMX_CommonServers/GlobalManager/GlobalManager.cpp:113` |
| `MaxUserForNonePCBangIP` | `JMX_CommonServers/GlobalManager/GlobalManager.cpp:306` |
| `MsgCountOfDumpTrigger` | `JMX_ServerFramework/ServerFramework/MonitorGraph.cpp:62` |
| `MsgDumpTriggerElapseTick` | `JMX_ServerFramework/ServerFramework/MonitorGraph.cpp:65` |
| `RIRFileNum` | `JMX_CommonServers/GlobalManager/GlobalManagerSlave.cpp:260` |
| `SilkDBConfig` | `JMX_CommonServers/GlobalManager/GlobalManager.cpp:352` |
| `SilkDataHashKey` | `SilkroadOnline/Server/ServerCommon/CgiCallForMuiltiFarmMgr.cpp:24` |
| `traffic_filter_activity` | `JMX_CommonServers/AgentServer/User.cpp:100` |
| `traffic_filter_check_perid` | `JMX_CommonServers/AgentServer/User.cpp:111` |
| `traffic_filter_packet_count` | `JMX_CommonServers/AgentServer/User.cpp:108` |

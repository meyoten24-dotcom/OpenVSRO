# 13 — Source-Verified Packet & Opcode Catalog (461 Named Opcodes)

| Opcode | Symbol Name(s) | Source Location(s) | Verified Semantics / Notes |
|---|---|---|---|
| `0X0002` | `STRUCT_OPEN, EDIT_STYLE_NOTIFY_KEYS` | `SilkroadOnline/Client/client/CICATStruct.h, SilkroadOnline/Client/client/CIFEdit.h` | spawns playing animation 61 instead of 0 / Tab / Esc / Enter go to the parent |
| `0X0100` | `EDIT_STYLE_NOTIFY_ALL` | `SilkroadOnline/Client/client/CIFEdit.h, SilkroadOnline/Client/client/CNIFEdit.h` | every key message goes to the parent |
| `0X0C05` | `GAME_NOTIFY_UNIQUE_APPEAR` | `SilkroadOnline/Client/client/NetProcessInInner.cpp` | a unique monster appeared (its ref ID) |
| `0X0C06` | `GAME_NOTIFY_UNIQUE_KILLED` | `SilkroadOnline/Client/client/NetProcessInInner.cpp` | a unique monster was killed (ref ID, killer name) |
| `0X0C07` | `GAME_NOTIFY_BADGE_GAIN` | `SilkroadOnline/Client/client/NetProcessInInner.cpp` | the 2005 event badge (kind, name) |
| `0X0C0A` | `GAME_NOTIFY_SPECIALTY_CLOSE` | `SilkroadOnline/Client/client/NetProcessInInner.cpp` | the trade goods store closes (then the default) |
| `0X0C10` | `GAME_NOTIFY_TELEPORT_OPEN` | `SilkroadOnline/Client/client/NetProcessInInner.cpp` | the Qin-Shi tomb floor 4 teleport |
| `0X0C11` | `GAME_NOTIFY_TELEPORT_CLOSE` | `SilkroadOnline/Client/client/NetProcessInInner.cpp` | — |
| `0X0C12` | `GAME_NOTIFY_ROC_APPEAR` | `SilkroadOnline/Client/client/NetProcessInInner.cpp` | the Roc quest |
| `0X0C13` | `GAME_NOTIFY_ROC_DISAPPEAR` | `SilkroadOnline/Client/client/NetProcessInInner.cpp` | — |
| `0X0C14` | `GAME_NOTIFY_ROC_BERSERKER` | `SilkroadOnline/Client/client/NetProcessInInner.cpp` | a count (0 start, 0xFF again) |
| `0X0C15` | `GAME_NOTIFY_ROC_BYEBYE` | `SilkroadOnline/Client/client/NetProcessInInner.cpp` | a count |
| `0X0C16` | `GAME_NOTIFY_TEXT_KEY` | `SilkroadOnline/Client/client/NetProcessInInner.cpp` | a text key (narrow) |
| `0X0C17` | `GAME_NOTIFY_SHRINE_ENTRANCE` | `SilkroadOnline/Client/client/NetProcessInInner.cpp` | the Egypt shrine opens (shrine, count) |
| `0X0C18` | `GAME_NOTIFY_SHRINE_UNION` | `SilkroadOnline/Client/client/NetProcessInInner.cpp` | the union of a shrine (shrine, union, schedules) |
| `0X0C19` | `GAME_NOTIFY_SHRINE_UNION_KIND` | `SilkroadOnline/Client/client/NetProcessInInner.cpp` | only the union kind of a shrine |
| `0X0C1A` | `GAME_NOTIFY_DUNGEON_DESTROY` | `SilkroadOnline/Client/client/NetProcessInInner.cpp` | the Egypt dungeon closes (minutes) |
| `0X0C1B` | `GAME_NOTIFY_TOMB_CONDITION` | `SilkroadOnline/Client/client/NetProcessInInner.cpp` | the pharaoh tomb's entrance condition (game world) |
| `0X0C1C` | `GAME_NOTIFY_SERVER_TEXT` | `SilkroadOnline/Client/client/NetProcessInInner.cpp` | a text key for the notice (1) / system messages (2) |
| `0X0FF1` | `MSG_CONNECT_RESULT` | `SilkroadOnline/Client/client/CPSQuickStart.h, SilkroadOnline/Client/client/CPSRestart.h` | gateway connection result: dword result, dword detail / network-layer notifications: dword |
| `0X0FF2` | `MSG_SHARD_LIST, MSG_NOTIFY_FF2` | `SilkroadOnline/Client/client/CPSQuickStart.h, SilkroadOnline/Client/client/CPSRestart.h` | the shard list arrived: two dwords / read and ignored / the shard list (0xA101) arrived |
| `0X0FF3` | `MSG_LOGIN_RESULT, MSG_RECONNECT_RESULT` | `SilkroadOnline/Client/client/CPSQuickStart.h, SilkroadOnline/Client/client/CPSRestart.h` | login result: dword sub-result, dword result / detail 1: the agent server accepted the rec |
| `0X0FFC` | `MSG_SERVER_NOTICE` | `SilkroadOnline/Client/client/CPSQuickStart.h, SilkroadOnline/Client/client/CPSRestart.h` | a server notice (HandleDisconnect) |
| `0X1000` | `CMD_ADVANCE_MUSIC` | `SilkroadOnline/Client/client/CGame.h` | OnInputEvent: the queued command message |
| `0X1001` | `CLIENT_MSG_SESSION_CREATED, SESSION_EVENT_CONNECTED, SOCK_OP_FILE_DATA` | `Common/Framework/ClientProcessBase.h, JMX_Library/BSNet/Session.h` | parameter: socket role (0 accepted, 1 connected) |
| `0X1002` | `CLIENT_MSG_SESSION_CLOSED, SESSION_EVENT_CLOSED, MSG_CONFIRM_CODE` | `Common/Framework/ClientProcessBase.h, JMX_Library/BSNet/Session.h` | parameter: the socket's close state or the reason / the confirmation-code picture arrived |
| `0X1003` | `CLIENT_MSG_SESSION_READY, SESSION_EVENT_HANDSHAKED, MSG_CONFIRM_CODE_RESULT` | `Common/Framework/ClientProcessBase.h, JMX_Library/BSNet/Session.h` | parameter: 6 / the confirmation-code answer was checked |
| `0X1004` | `CLIENT_MSG_FILE_PROGRESS, SESSION_EVENT_FILE_PROGRESS` | `Common/Framework/ClientProcessBase.h, JMX_Library/BSNet/Session.h` | parameter: bytes received so far |
| `0X1005` | `CLIENT_MSG_FILE_DONE, SESSION_EVENT_FILE_DONE` | `Common/Framework/ClientProcessBase.h, JMX_Library/BSNet/Session.h` | parameter: the IFile* |
| `0X1006` | `CLIENT_MSG_FILE_FAILED, SESSION_EVENT_FILE_FAILED` | `Common/Framework/ClientProcessBase.h, JMX_Library/BSNet/Session.h` | parameter: 0 |
| `0X13F2` | `CLIENT_WM_SHARD_LIST` | `Common/Framework/ClientProcessBase.h` | — |
| `0X2001` | `CLIENT_MSG_IDENTITY` | `Common/Framework/ClientProcessBase.h` | both directions |
| `0X2002` | `CLIENT_MSG_KEEP_ALIVE` | `Common/Framework/ClientProcessBase.h` | — |
| `0X2005` | `SC_OP_SERVER_STATUS, SERVER_STATUS_OPCODE` | `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/ServerControlWindow.h, JMX_ServerFramework/ServerFramework/ServerBody.h` | a body changed state (the console handles it |
| `0X2007` | `SERVER_MSG_TIMER_TICK` | `JMX_ServerFramework/ServerFramework/ServerProcess.h` | posted by the 1 s timer queue timer |
| `0X200E` | `CLIENT_MSG_PEER_JOINED` | `Common/Framework/ClientProcessBase.h` | — |
| `0X200F` | `CLIENT_MSG_PEER_LEFT` | `Common/Framework/ClientProcessBase.h` | — |
| `0X2012` | `CLIENT_MSG_PEER_SETUP` | `Common/Framework/ClientProcessBase.h` | — |
| `0X2013` | `CLIENT_MSG_PEER_HELLO` | `Common/Framework/ClientProcessBase.h` | also sent by CClientNetBase::SendPeerHello |
| `0X2113` | `AGENT_MSG_XTRAP` | `JMX_CommonServers/AgentServer/AgentMainProcess.h` | {BYTE 1, BYTE 1, 1024} / {BYTE 2, BYTE 2, 1024} |
| `0X2206` | `AGENT_MSG_KICK_USERS, MSG_SHARD_AGENT_KICK` | `JMX_CommonServers/AgentServer/AgentMainProcess.h, SilkroadOnline/Server/SR_ShardManager/ClientManagerWorld1.cpp` | WORD n, n * DWORD session / to the agent: WORD count, DWORD client sessions |
| `0X2209` | `AGENT_MSG_RELAY_TO_CLIENT` | `JMX_CommonServers/AgentServer/AgentMainProcess.h` | DWORD session, WORD opcode, data |
| `0X220A` | `AGENT_MSG_RELAY_TO_SESSIONS, MSG_MULTI_CLIENT` | `JMX_CommonServers/AgentServer/AgentMainProcess.h, SilkroadOnline/Server/SR_GameServer/AgentMsg.h` | data, n * DWORD session, WORD n, WORD opcode / payload, DWORD client[n], WORD n, WORD opco |
| `0X220E` | `AGENT_MSG_RELAY_MULTI_DATA, MSG_CLIENT_LIST` | `JMX_CommonServers/AgentServer/AgentMainProcess.h, SilkroadOnline/Server/SR_GameServer/AgentMsg.h` | data for the list of 0x220F / payload, for the clients of the 0x220F lists before |
| `0X220F` | `AGENT_MSG_RELAY_MULTI_LIST, MSG_CLIENT_LIST_ADD` | `JMX_CommonServers/AgentServer/AgentMainProcess.h, SilkroadOnline/Server/SR_GameServer/AgentMsg.h` | WORD opcode, WORD n, n * DWORD session / WORD opcode, WORD n, DWORD client[n] (n <= 1019) |
| `0X231F` | `GM_MSG_PLAYTIME_RESET` | `JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.h` | WORD seconds since midnight |
| `0X2320` | `GM_MSG_PLAYTIME_RESTART, MSG_SHARD_START_PLAY_TIME` | `JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.h, SilkroadOnline/Server/SR_ShardManager/ClientManagerWorld1.cpp` | DWORD JID / to the global manager: DWORD JID |
| `0X2322` | `IBUV_MSG_IMAGE_TO_USER, GATEWAY_MSG_CONFIRM_CODE` | `JMX_CommonServers/GatewayServer/IBUVProcess.h, SilkroadOnline/Client/client/ClientProcess.h` | {BYTE, WORD size, image} / the confirmation-code picture |
| `0X2327` | `GM_MSG_BROADCAST_TO_SHARDS, MSG_SHARD_RELAY_TO_GLOBAL` | `JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.h, SilkroadOnline/Server/SR_ShardManager/MainProcessWorld1.cpp` | WORD opcode, data |
| `0X2F01` | `CLIENT_MSG_CONNECT_DOWNLOAD` | `Common/Framework/ClientProcessBase.h` | CClientNetBase::PostConnectDownload |
| `0X2F02` | `CLIENT_MSG_CANCEL_DOWNLOAD` | `Common/Framework/ClientProcessBase.h` | CClientNetBase::PostCancelDownload |
| `0X2F03` | `CLIENT_MSG_TIMER` | `Common/Framework/ClientProcessBase.h` | posted by the multimedia timer |
| `0X3012` | `GS_MSG_READY_TO_PLAY` | `SilkroadOnline/Server/SR_GameServer/MainProcess.h` | DWORD JID (trailing) |
| `0X306E` | `OPCODE_PARTY_MATCH_JOIN_ANSWER` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X3080` | `OPCODE_ANSWER_3080` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | the answer of a request box {1, answer} |
| `0X3122` | `MSG_SHARD_PLAY_TIME` | `SilkroadOnline/Server/SR_ShardManager/ClientManagerWorld1.cpp` | to the game server: DWORD JID, WORD play time |
| `0X3303` | `OPCODE_FRIEND_REQUEST_REPLY` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X3306` | `SEC_OP_SECURITY_DATA` | `JMX_CommonServers/Tools/ServiceManager/Plugins/Security/SecurityDescriptionWindow.h` | massive; the console's architecture reads it |
| `0X3414` | `CAS_OP_UPDATE_ITEM_REQ` | `JMX_CommonServers/Tools/ServiceManager/Plugins/CAS/CASUtil.h` | massive {BYTE update, DWORD serial, ...} |
| `0X3415` | `CAS_OP_UPDATE_ITEM_NOTIFY` | `JMX_CommonServers/Tools/ServiceManager/Plugins/CAS/CASUtil.h` | massive {BYTE update, BYTE result, ...} |
| `0X3417` | `CAS_MSG_USER, CAS_OP_GMCALL_NOTIFY` | `JMX_CommonServers/GlobalManager/CASChat.cpp, JMX_CommonServers/Tools/ServiceManager/Plugins/CAS/CASUtil.h` | to the user's session / BYTE event, DWORD session, [text] |
| `0X347F` | `OPCODE_PARTY_MATCH_JOIN_REPLY` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X34A9` | `OPCODE_GRANT_MAGIC_ATTRIBUTE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X34B1` | `OP_FLAGWORLD_NOTICE` | `SilkroadOnline/Server/SR_ShardManager/FlagWorld.cpp` | to the game servers |
| `0X34B5` | `GS_MSG_RESET_CLIENT` | `SilkroadOnline/Server/SR_GameServer/MainProcess.h` | WORD region (the player left the world) |
| `0X34B6` | `GS_MSG_RESET_CLIENT_ACK` | `SilkroadOnline/Server/SR_GameServer/MainProcess.h` | DWORD JID |
| `0X34BB` | `MSG_SHARD_UNIQUE_SPAWN` | `SilkroadOnline/Server/SR_ShardManager/MainProcessWorld1.cpp` | — |
| `0X34D2` | `OP_BATTLEARENA_NOTICE` | `SilkroadOnline/Server/SR_ShardManager/BattleArena.cpp` | to the game servers |
| `0X34F2` | `MSG_SHARD_SERVER_EVENT` | `SilkroadOnline/Server/SR_ShardManager/ServerEventMgr.h` | — |
| `0X34FE` | `MSG_SHARD_SCHEDULE_NOTIFY` | `SilkroadOnline/Server/SR_ShardManager/ShardSchedule.h` | — |
| `0X3510` | `GS_MSG_OPEN_MARKET` | `SilkroadOnline/Server/SR_GameServer/MainProcess.h` | DWORD JID |
| `0X3542` | `MSG_SHARD_SIEGE_FORTRESS_INTRODUCTION` | `SilkroadOnline/Server/SR_ShardManager/SiegeDataUpdaterWorld1.cpp` | — |
| `0X3809` | `MSG_SHARD_WEATHER` | `SilkroadOnline/Server/SR_ShardManager/MainProcessWorld1.cpp` | — |
| `0X380E` | `CREST_MSG_UPLOAD, SHARD_MSG_DELETED_CHAR, SHARD_MAINTAINER_MSG` | `SilkroadOnline/Server/SR_ShardManager/CrestUploader.h, SilkroadOnline/Server/SR_ShardManager/MainProcess.h` | to the shard maintainer: WORD type, ... |
| `0X3833` | `SHARD_MSG_CALLUSER_RESULT` | `SilkroadOnline/Server/SR_ShardManager/CallUserMgr.cpp` | — |
| `0X385F` | `OP_SIEGE_FORTRESS` | `SilkroadOnline/Server/SR_ShardManager/SiegeFortress.cpp` | — |
| `0X3864` | `MSG_PARTY_NOTIFY` | `SilkroadOnline/Server/SR_ShardManager/PartyManager.h` | — |
| `0X386F` | `MSG_PARTY_MATCH_EXPIRED` | `SilkroadOnline/Server/SR_ShardManager/PartyManager.h` | — |
| `0X38F5` | `GUILD_MSG_NOTIFY, GUILD_MSG_NOTIFY_WORLD1` | `SilkroadOnline/Server/SR_ShardManager/Guild.h, SilkroadOnline/Server/SR_ShardManager/GuildSiegeAuthority.cpp` | shard -> game servers: BYTE subtype, ... |
| `0X3908` | `MSG_VOTE_NOTIFY` | `SilkroadOnline/Server/SR_ShardManager/Vote.h` | — |
| `0X3B07` | `MSG_MESSENGER_NOTIFY` | `SilkroadOnline/Server/SR_ShardManager/Messenger.h` | — |
| `0X3C01` | `SHARD_MSG_AUTHORIZE_FAILED` | `SilkroadOnline/Server/SR_ShardManager/MainProcess.h` | DWORD JID, WORD opcode, WORD error |
| `0X3C06` | `GS_MSG_SHARD_INFO, SHARD_MSG_SHARD_INFO` | `SilkroadOnline/Server/SR_GameServer/MainProcess.h, SilkroadOnline/Server/SR_ShardManager/MainProcess.h` | sShardInfo / sShardInfo to every game server |
| `0X3C15` | `OP_GAMEWORLD_STATE` | `SilkroadOnline/Server/SR_ShardManager/GameWorld.cpp` | 1 opened, 2 banned, 3 closed |
| `0X3C80` | `MSG_TRAINING_CAMP_NOTIFY` | `SilkroadOnline/Server/SR_ShardManager/TrainingCamp.h` | — |
| `0X3CC3` | `MSG_SHARD_SUSPECTED_USER` | `SilkroadOnline/Server/SR_ShardManager/MainProcessWorld1.cpp` | — |
| `0X3CE8` | `OP_GAMEWORLD_REMAIN_TIME` | `SilkroadOnline/Server/SR_ShardManager/GameWorld.cpp` | — |
| `0X3D02` | `GS_MSG_RELAY_TO_CLIENT` | `SilkroadOnline/Server/SR_GameServer/MainProcess.h` | DWORD JID, WORD opcode, payload |
| `0X4000` | `MSG_OP_REQ` | `JMX_Library/BSNet/Msg.h` | — |
| `0X4001` | `UD_ITEM_LOG_REQUEST` | `JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserData/UserDataUtil.h` | history of an item serial (answer 0x8001 not handled) |
| `0X4002` | `UD_CHARACTER_REQUEST` | `JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserData/UserDataUtil.h` | BYTE kind, the data of a character |
| `0X4004` | `SR_NOTICE_OP_NOTICE_REQ` | `JMX_CommonServers/Tools/ServiceManager/Plugins/SR_Notice/MainWindow.h` | string notice (the division manager adds the |
| `0X4007` | `OP_EDIT_CHARACTER` | `JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserEdit/CharNameChangeWindow.cpp, JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserEdit/CharPKWindow.cpp` | — |
| `0X4008` | `UD_USER_REQUEST` | `JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserData/UserDataUtil.h` | BYTE kind, the users and characters |
| `0X4009` | `CAS_OP_CHAR_ONLINE_STATUS_REQ` | `JMX_CommonServers/Tools/ServiceManager/Plugins/CAS/CASUtil.h` | string character |
| `0X400A` | `CAS_OP_ONLINE_CHAR_JID_REQ, MSG_MOUSE_LEAVE` | `JMX_CommonServers/Tools/ServiceManager/Plugins/CAS/CASUtil.h, SilkroadOnline/Client/client/CIFPageManager.h` | BYTE who asks, string character |
| `0X400B` | `WND_MSG_STYLE_CHANGED` | `SilkroadOnline/Client/client/CIFEdit.cpp, SilkroadOnline/Client/client/CNIFEdit.cpp` | — |
| `0X400C` | `UD_RANKING_REQUEST` | `JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserData/UserDataUtil.h` | BYTE job, BYTE kind of the trijob ranking |
| `0X4010` | `UD_SIEGE_REQUEST` | `JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserData/UserDataUtil.h` | the siege fortress data |
| `0X4014` | `SC_OP_SUSPECTED_USER_REQ` | `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/ServerControlWindow.h` | relayed to the shard manager (0x7203) |
| `0X4019` | `SH_OP_SCHEDULE_INIT` | `JMX_CommonServers/Tools/ServiceManager/Plugins/SR_Scheduler/ScheduleData.h` | — |
| `0X401A` | `SH_OP_SCHEDULE_DEFINE` | `JMX_CommonServers/Tools/ServiceManager/Plugins/SR_Scheduler/ScheduleData.h` | — |
| `0X401B` | `SH_OP_SCHEDULE_CHANGE` | `JMX_CommonServers/Tools/ServiceManager/Plugins/SR_Scheduler/ScheduleData.h` | — |
| `0X4020` | `SH_OP_SCHEDULE_LOG` | `JMX_CommonServers/Tools/ServiceManager/Plugins/SR_Scheduler/ScheduleData.h` | — |
| `0X5000` | `SOCK_OP_HANDSHAKE` | `JMX_Library/BSNet/SockStream.h` | — |
| `0X5409` | `ENCHANT_ERR_MAGOPT_UNAVAILABLE` | `SilkroadOnline/Server/SR_GameServer/Enchant_EnchantAvatarItem.h` | the magic option does not apply to the target |
| `0X5426` | `REINFORCE_ERR_HAS_OPTION` | `SilkroadOnline/Server/SR_GameServer/Enchant_Reinforce.cpp` | the item has a type 2 binding option |
| `0X6004` | `FILETRANS_OPCODE_REQ` | `JMX_ServerFramework/ServerFramework/FileTransMgr.h` | — |
| `0X6008` | `SERVER_MSG_RELAY_REQ` | `JMX_ServerFramework/ServerFramework/ServerProcess.h` | — |
| `0X6009` | `SERVER_MSG_OVERLAP_JOB_REQ` | `JMX_ServerFramework/ServerFramework/ServerProcess.h` | — |
| `0X600D` | `CLIENT_MSG_MASSIVE, MASSIVE_MSG_OPCODE` | `Common/Framework/ClientProcessBase.h, Common/Framework/MassiveMsg.h` | — |
| `0X6011` | `CLIENT_MSG_PEER_SETUP_ACK` | `Common/Framework/ClientProcessBase.h` | datagram to the server |
| `0X6100` | `GATEWAY_MSG_PATCH_REQ, GATEWAY_MSG_VERSION_REQ` | `Common/Framework/ClientProcessBase.h, JMX_CommonServers/GatewayServer/GatewayMainProcess.h` | BYTE content, string module, DWORD version |
| `0X6101` | `GATEWAY_MSG_SHARD_LIST_REQ` | `Common/Framework/ClientNetBase.h, JMX_CommonServers/GatewayServer/GatewayMainProcess.h` | — |
| `0X6102` | `GATEWAY_MSG_LOGIN_REQ` | `Common/Framework/ClientNetBase.h, JMX_CommonServers/GatewayServer/GatewayMainProcess.h` | the certification part |
| `0X6103` | `AGENT_MSG_LOGIN_REQ` | `Common/Framework/ClientProcessBase.h, JMX_CommonServers/AgentServer/AgentMainProcess.h` | DWORD token, string ID, string password, |
| `0X6104` | `GATEWAY_MSG_NOTICE_REQ` | `Common/Framework/ClientProcessBase.h, JMX_CommonServers/GatewayServer/GatewayMainProcess.h` | [BYTE article type] |
| `0X6105` | `GATEWAY_MSG_SHARD_USERS` | `JMX_CommonServers/GatewayServer/GatewayMainProcess.h` | BYTE n, n * (WORD shard, WORD users) |
| `0X6106` | `GATEWAY_MSG_SHARD_LIST_PING_REQ, GATEWAY_MSG_FARM_MANAGER_REQ` | `Common/Framework/ClientNetBase.h, JMX_CommonServers/GatewayServer/GatewayMainProcess.h` | — |
| `0X6111` | `GATEWAY_MSG_VALIDATION_FAIL_REQ, GM_MSG_VALIDATION_FAILED_REQ` | `JMX_CommonServers/GatewayServer/GatewayMainProcess.h, JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.h` | relayed to the GlobalManager / string account, BYTE check |
| `0X6112` | `GATEWAY_MSG_VALIDATION_OK_REQ, GM_MSG_VALIDATION_PASSED_REQ` | `JMX_CommonServers/GatewayServer/GatewayMainProcess.h, JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.h` | string account |
| `0X6200` | `GATEWAY_MSG_LOGIN_GRANT_REQ, GM_MSG_USER_CHECK_REQ` | `JMX_CommonServers/GatewayServer/UserCertifier.h, JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.h` | DWORD IP, DWORD JID, BYTE |
| `0X6201` | `AGENT_MSG_USER_LOGIN_REQ, GM_MSG_USER_LOGIN_REQ` | `JMX_CommonServers/AgentServer/AgentMainProcess.h, JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.h` | relayed, context = session |
| `0X6202` | `AGENT_MSG_USER_LOGOUT, GM_MSG_USER_LOGOUT_REQ` | `JMX_CommonServers/AgentServer/AgentMainProcess.h, JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.h` | massive: WORD n, n * DWORD JID |
| `0X6203` | `AGENT_MSG_TOKEN_REQ, GATEWAY_MSG_AGENT_LOGIN_REQ` | `JMX_CommonServers/AgentServer/AgentMainProcess.h, JMX_CommonServers/GatewayServer/GatewayMainProcess.h` | relayed to the AgentServer |
| `0X6204` | `AGENT_MSG_SHARD_LOGIN_REQ, SHARD_MSG_PREPARE_USER_REQ` | `JMX_CommonServers/AgentServer/AgentMainProcess.h, SilkroadOnline/Server/SR_ShardManager/MainProcess.h` | relayed to the user's home body / relayed from the agent: the login data |
| `0X6205` | `AGENT_MSG_SHARD_LOGOUT, SHARD_MSG_USER_LOGOUT_REQ` | `JMX_CommonServers/AgentServer/AgentMainProcess.h, SilkroadOnline/Server/SR_ShardManager/MainProcess.h` | DWORD JID, relayed / DWORD JID (trailing) |
| `0X6207` | `AGENT_MSG_MOVE_USER_REQ, SHARD_MSG_SWITCH_SESSION_REQ` | `JMX_CommonServers/AgentServer/AgentMainProcess.h, SilkroadOnline/Server/SR_ShardManager/MainProcess.h` | relayed: DWORD session, DWORD JID, WORD body / DWORD session, DWORD JID, WORD body |
| `0X6208` | `AGENT_MSG_MOVE_TARGET_REQ, GS_MSG_SWITCH_SESSION_REQ` | `JMX_CommonServers/AgentServer/AgentMainProcess.h, SilkroadOnline/Server/SR_GameServer/MainProcess.h` | relayed to the new body, context = request / DWORD JID, DWORD agent session |
| `0X620B` | `GM_MSG_CHECK_CHAR_NAME_REQ` | `JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.h` | — |
| `0X620C` | `GM_MSG_SHARD_USERS_REQ` | `JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.h` | massive: WORD shard, WORD n, n users |
| `0X620D` | `AGENT_MSG_BAN_USER_REQ` | `JMX_CommonServers/AgentServer/AgentMainProcess.h` | relayed: DWORD JID |
| `0X620E` | `GM_MSG_CHAR_CREATE_REQ, SHARD_MSG_CHAR_CREATE_REQ` | `JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.h, SilkroadOnline/Server/SR_ShardManager/MainProcess.h` | WORD shard, DWORD JID, string name |
| `0X620F` | `GM_MSG_CHAR_DELETE_REQ` | `JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.h` | — |
| `0X6210` | `GM_MSG_CHAR_RENAME_REQ, SHARD_MSG_CHAR_RENAMED` | `JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.h, SilkroadOnline/Server/SR_ShardManager/MainProcessEvent.cpp` | to the GlobalManager |
| `0X6301` | `MACHINE_MSG_START_PROCESS_REQ` | `JMX_CommonServers/MachineManager/MachineManagerMainProcess.h` | BYTE module ID |
| `0X6302` | `MACHINE_MSG_STOP_PROCESS_REQ` | `JMX_CommonServers/MachineManager/MachineManagerMainProcess.h` | BYTE module ID |
| `0X6304` | `MACHINE_MSG_PERF_STATS_REQ` | `JMX_CommonServers/MachineManager/MachineManagerMainProcess.h` | — |
| `0X6305` | `DOWNLOAD_MSG_PATCH_RELAY_REQ` | `JMX_CommonServers/DownloadServer/DownloadServerMainProcess.h` | massive: WORD n, n * MODULE_VERSION_FILE |
| `0X6306` | `DOWNLOAD_MSG_PATCH_RESET, FARM_MSG_PATCH_RESET, GM_MSG_MODULE_VERSION_REQ` | `JMX_CommonServers/DownloadServer/DownloadServerMainProcess.h, JMX_CommonServers/FarmManager/FarmManagerMainProcess.h` | to the GlobalManager when the cord is up |
| `0X6307` | `GATEWAY_MSG_RELOAD_ARTICLE_REQ` | `JMX_CommonServers/GatewayServer/GatewayMainProcess.h` | relayed |
| `0X6308` | `DOWNLOAD_MSG_PATCH_DONE_REQ, GATEWAY_MSG_PATCH_DONE_REQ` | `JMX_CommonServers/DownloadServer/DownloadServerMainProcess.h, JMX_CommonServers/GatewayServer/GatewayMainProcess.h` | relayed |
| `0X6310` | `CERT_MSG_SHARD_UPDATE_REQ` | `JMX_CommonServers/CertificationServer/CertificationMainProcess.h` | {WORD shard, BYTE type, string name | short max user} |
| `0X6312` | `GATEWAY_MSG_SHARD_SERVICE_REQ` | `JMX_CommonServers/GatewayServer/GatewayMainProcess.h` | relayed, WORD shard (0: all) |
| `0X6315` | `CAS_MSG_RELAY` | `JMX_CommonServers/GlobalManager/CASChat.cpp` | to the user's body (relayed, context = owner key) |
| `0X6318` | `GM_MSG_PUNISHMENT_REQ, SHARD_MSG_USER_INFO_REQ` | `JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.h, SilkroadOnline/Server/SR_ShardManager/MainProcess.h` | DWORD JID / DWORD JID, to the GlobalManager |
| `0X6319` | `GM_MSG_SLAVE_JOB` | `JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.h` | — |
| `0X631A` | `GM_MSG_SILK_HISTORY_REQ` | `JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.h` | — |
| `0X631C` | `CERT_MSG_RELAY_NO_REPLY, GM_MSG_DIVISION_NOTIFY` | `JMX_CommonServers/CertificationServer/CertificationMainProcess.h, JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.h` | relayed without an answer |
| `0X6321` | `IBUV_MSG_IMAGE_REQ` | `JMX_CommonServers/GatewayServer/IBUVProcess.h` | {context pointer} |
| `0X6323` | `GATEWAY_MSG_IBUV_ANSWER_REQ, GATEWAY_MSG_STRING_REQ` | `JMX_CommonServers/GatewayServer/GatewayMainProcess.h, SilkroadOnline/Client/client/ClientNet.h` | the certification part / CClientNet::SendStringRequest |
| `0X6900` | `GM_MSG_BILLING_6900_REQ, SHARD_MSG_START_PLAYTIME` | `JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.h, SilkroadOnline/Server/SR_ShardManager/MainProcess.h` | DWORD JID / DWORD JID, to the GlobalManager |
| `0X6902` | `CLIENT_MSG_6902, AGENT_MSG_BILLING_NOTICE, AGENT_MSG_BILLING_NOTICE_REQ` | `Common/Framework/ClientProcessBase.h, JMX_CommonServers/AgentServer/AgentMainProcess.h` | to the client: BYTE, BYTE, DWORD / relayed: DWORD JID, BYTE, BYTE, DWORD |
| `0X6903` | `GS_MSG_SET_PC_VALUE` | `SilkroadOnline/Server/SR_GameServer/MainProcess.h` | DWORD JID, DWORD (CGObjPC + 0x2300) |
| `0X6904` | `GM_MSG_BILLING_6904_REQ` | `JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.h` | — |
| `0X6905` | `AGENT_MSG_BILLING_BAN_REQ` | `JMX_CommonServers/AgentServer/AgentMainProcess.h` | relayed: DWORD JID |
| `0X7001` | `OPCODE_JOIN, SHARD_MSG_SELECT_CHAR_REQ` | `SilkroadOnline/Client/client/CPSCharacterSelect.cpp, SilkroadOnline/Client/client/CPSQuickStart.h` | string name |
| `0X7002` | `MSG_KICK` | `tests/NetBench.cpp` | in the process only |
| `0X7003` | `RequestVersions, MSG_LAST` | `JMX_CommonServers/Tools/ServiceManager/Plugins/ModulePatch/ModulePatchWindow.cpp, tests/NetBench.cpp` | to the server: send LAST_COUNT of them, then close |
| `0X7004` | `MSG_DATAGRAM` | `tests/NetBench.cpp` | — |
| `0X7005` | `SC_OP_FACULTY_REQ, OPCODE_RESTART, GS_MSG_LOGOUT_LOBBY_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/ServerControlWindow.h, SilkroadOnline/Client/client/InterfaceNetSender.cpp` | ping of a body / DWORD JID, BYTE 4 (the player was in the lobby) / DWORD JID, BYTE migrati |
| `0X7006` | `SC_OP_LAUNCH_REQ, OPCODE_RESTART_CANCEL` | `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/ServerControlWindow.h, SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7007` | `SC_OP_SHUTDOWN_REQ, OPCODE_CHARACTER` | `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/ServerControlWindow.h, SilkroadOnline/Client/client/CPSCharacterCreateChina.cpp` | BYTE action (1 create .. 5 restore) |
| `0X7008` | `SC_OP_SERVICE_REQ` | `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/ServerControlWindow.h` | start / stop service |
| `0X7009` | `SC_OP_MACHINE_STATUS_REQ` | `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/ServerControlWindow.h` | — |
| `0X7010` | `SC_OP_CHANGE_SHARD_DATA_REQ` | `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/ServerControlWindow.h` | — |
| `0X7011` | `SC_OP_SET_SHARD_SERVICE_REQ` | `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/ServerControlWindow.h` | — |
| `0X7012` | `SC_OP_QUERY_SHARD_SERVICE_REQ` | `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/ServerControlWindow.h` | — |
| `0X7031` | `OPCODE_REQUEST_7031` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7034` | `OPCODE_ITEM_OPERATION` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7046` | `OPCODE_NPC_CLOSE` | `SilkroadOnline/Client/client/CNIFQuestReward.cpp` | CGInterface::SendNpcCloseRequest |
| `0X704F` | `OPCODE_REQUEST_704F` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X705A` | `OPCODE_TELEPORT` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X705B` | `OPCODE_TELEPORT_CANCEL` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X705D` | `OPCODE_FORTRESS_RETURN` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X705E` | `OPCODE_UI_EVENT` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7060` | `OPCODE_PARTY_CREATE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7061` | `OPCODE_PARTY_LEAVE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7062` | `OPCODE_PARTY_INVITE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7063` | `OPCODE_PARTY_BAN` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7069` | `OPCODE_PARTY_MATCH_REGISTER` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X706A` | `OPCODE_PARTY_MATCH_UPDATE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X706B` | `OPCODE_PARTY_MATCH_DELETE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X706C` | `OPCODE_PARTY_MATCH_LIST` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X706D` | `OPCODE_PARTY_MATCH_JOIN, MSG_PARTY_MATCH_JOIN_REQ` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp, SilkroadOnline/Server/SR_ShardManager/PartyManager.h` | — |
| `0X7074` | `OPCODE_ITEM_ACTION` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7081` | `OPCODE_EXCHANGE_REQUEST` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7082` | `OPCODE_EXCHANGE_LOCK` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7083` | `OPCODE_EXCHANGE_AGREE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7084` | `OPCODE_EXCHANGE_CANCEL` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X70A1` | `OPCODE_SKILL_LEARN` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X70A2` | `OPCODE_MASTERY_LEVEL_UP` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X70A7` | `OPCODE_HWAN_RELEASE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X70B1` | `OPCODE_STALL_OPEN` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X70B2` | `OPCODE_STALL_CLOSE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X70B3` | `OPCODE_STALL_VISIT` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X70B4` | `OPCODE_STALL_BUY` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X70B5` | `OPCODE_STALL_LEAVE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X70BA` | `OPCODE_STALL_UPDATE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X70C6` | `OPCODE_COS_CLEAN` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X70C7` | `OPCODE_NPC_70C7` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X70CB` | `OPCODE_REQUEST_70CB` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X70D8` | `OPCODE_REQUEST_70D8` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X70D9` | `OPCODE_REQUEST_70D9` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X70DB` | `OPCODE_REQUEST_70DB` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X70E1` | `OPCODE_JOB_JOIN` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X70E2` | `OPCODE_JOB_WITHDRAW` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X70E3` | `OPCODE_JOB_ALIAS` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X70E4` | `OPCODE_JOB_RANK` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X70E5` | `OPCODE_JOB_OUTCOME` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X70E6` | `OPCODE_JOB_INFO_OLD` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X70EA` | `OPCODE_GUIDE_SHOWN_MASK` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X70ED` | `OPCODE_WINTER_EVENT_EXCHANGE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X70F0` | `OPCODE_GUILD_CREATE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X70F1` | `OPCODE_GUILD_DISBAND` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X70F2` | `OPCODE_GUILD_LEAVE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X70F3` | `OPCODE_GUILD_INVITE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X70F4` | `OPCODE_GUILD_EXPEL` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X70F9` | `OPCODE_GUILD_NOTICE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X70FA` | `OPCODE_REQUEST_70FA` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X70FB` | `OPCODE_ALLIANCE_INVITE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X70FC` | `OPCODE_ALLIANCE_LEAVE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X70FD` | `OPCODE_ALLIANCE_EXPEL` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X70FF` | `OPCODE_REQUEST_70FF` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7103` | `OPCODE_GUILD_MASTER_RELEASE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7105` | `OPCODE_GUILD_MASTER_LEAVE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7106` | `OPCODE_GUILD_MASTER_RELEASE_VOTE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7107` | `OPCODE_REQUEST_7107` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7110` | `OPCODE_GUILD_WAR_REQUEST` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7112` | `OPCODE_END_GUILD_WAR` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7113` | `OPCODE_GUILD_WAR_COMP_ACCEPT` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7114` | `OPCODE_GUILD_WAR_COMPENSATION` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7116` | `OPCODE_REQUEST_7116` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7121` | `OPCODE_ITEM_MALL_STOCK` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7150` | `OPCODE_REINFORCE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | elixir |
| `0X7151` | `OPCODE_REINFORCE_STONE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | attribute / magic stone |
| `0X7155` | `OPCODE_ALCHEMY_PROCESS` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | decomposition / manufacturing |
| `0X7157` | `OPCODE_DISMANTLE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X715F` | `OPCODE_REVERSE_RETURN` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7160` | `OPCODE_ITEM_STATE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X716A` | `OPCODE_SOCKET` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7200` | `UC_OP_QUERY_USER_REQ` | `JMX_CommonServers/Tools/ServiceManager/Plugins/UserControl/UserControlWindow.h` | string user ID (the GlobalManager's wildcards, "*" all) |
| `0X7201` | `UC_OP_BAN_USER_REQ` | `JMX_CommonServers/Tools/ServiceManager/Plugins/UserControl/UserControlWindow.h` | string user ID |
| `0X7202` | `SC_OP_REFRESH_ARTICLE_REQ, OPCODE_SKILL_WITHDRAW` | `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/ServerControlWindow.h, SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7203` | `CAS_OP_RELAY_TO_BODY, SR_NOTICE_OP_RELAY_REQ, OP_RELAY_TO_BODY` | `JMX_CommonServers/Tools/ServiceManager/Plugins/CAS/CASUtil.h, JMX_CommonServers/Tools/ServiceManager/Plugins/SR_Notice/MainWindow.h` | WORD body, WORD opcode, the body's message |
| `0X7205` | `SC_OP_REFRESH_FRANCHISE_IP_REQ` | `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/ServerControlWindow.h` | — |
| `0X7206` | `NOTICE_OP_QUERY_ARTICLE_REQ` | `JMX_CommonServers/Tools/ServiceManager/Plugins/Notice/MainWindow.h` | BYTE content |
| `0X7207` | `NOTICE_OP_ADD_ARTICLE_REQ` | `JMX_CommonServers/Tools/ServiceManager/Plugins/Notice/MainWindow.h` | BYTE content, subject, article |
| `0X7208` | `NOTICE_OP_DELETE_ARTICLE_REQ` | `JMX_CommonServers/Tools/ServiceManager/Plugins/Notice/MainWindow.h` | DWORD article |
| `0X7209` | `NOTICE_OP_EDIT_ARTICLE_REQ` | `JMX_CommonServers/Tools/ServiceManager/Plugins/Notice/MainWindow.h` | DWORD article, subject, article |
| `0X7250` | `OPCODE_GUILD_STORAGE_OPEN` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7251` | `OPCODE_GUILD_STORAGE_CLOSE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7252` | `OPCODE_GUILD_STORAGE_CONTENTS` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7256` | `OPCODE_GUILD_NICKNAME` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7258` | `OPCODE_REQUEST_7258` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X725A` | `OPCODE_REQUEST_725A` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7300` | `SEC_OP_ADD_DESC_REQ` | `JMX_CommonServers/Tools/ServiceManager/Plugins/Security/SecurityDescriptionWindow.h` | string name, string description |
| `0X7301` | `SEC_OP_DELETE_DESC_REQ` | `JMX_CommonServers/Tools/ServiceManager/Plugins/Security/SecurityDescriptionWindow.h` | DWORD description ID |
| `0X7302` | `OPCODE_FRIEND_REQUEST, MSG_FRIEND_ADD_REQ` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp, SilkroadOnline/Server/SR_ShardManager/Messenger.h` | — |
| `0X7304` | `SEC_OP_ADD_ASSIGN_REQ, OPCODE_DELETE_FRIEND` | `JMX_CommonServers/Tools/ServiceManager/Plugins/Security/SecurityDescriptionWindow.h, SilkroadOnline/Client/client/InterfaceNetSender.cpp` | BYTE group ID, DWORD description ID |
| `0X7305` | `SEC_OP_DELETE_ASSIGN_REQ` | `JMX_CommonServers/Tools/ServiceManager/Plugins/Security/SecurityDescriptionWindow.h` | BYTE group ID, DWORD description ID |
| `0X7307` | `SEC_OP_MODIFY_DESC_REQ` | `JMX_CommonServers/Tools/ServiceManager/Plugins/Security/SecurityDescriptionWindow.h` | DWORD description ID, string description |
| `0X7308` | `SC_OP_SHUTDOWN_SAVE_REQ, OPCODE_LETTER_READ` | `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/ServerControlWindow.h, SilkroadOnline/Client/client/InterfaceNetSender.cpp` | shutdown of a game server (saves the users) |
| `0X7309` | `OPCODE_LETTER_SEND` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X730A` | `OPCODE_LETTER_DELETE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X730B` | `OPCODE_LETTER_LIST` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X730C` | `OPCODE_MULTI_LETTER_SEND` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X730D` | `OPCODE_CHAT_BLOCK` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7400` | `SEC_OP_QUERY_USER_REQ` | `JMX_CommonServers/Tools/ServiceManager/Plugins/Security/UserSecurityGroupWindow.h` | string pattern of _QueryUser |
| `0X7401` | `SEC_OP_ADD_USER_REQ` | `JMX_CommonServers/Tools/ServiceManager/Plugins/Security/UserSecurityGroupWindow.h` | SEC_SMC_USER |
| `0X7402` | `SEC_OP_DELETE_USER_REQ` | `JMX_CommonServers/Tools/ServiceManager/Plugins/Security/UserSecurityGroupWindow.h` | DWORD serial |
| `0X7403` | `SEC_OP_MODIFY_USER_REQ` | `JMX_CommonServers/Tools/ServiceManager/Plugins/Security/UserSecurityGroupWindow.h` | SEC_SMC_USER |
| `0X7405` | `UP_OP_QUERY_ACCOUNT_REQ` | `JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserPunishment/UserListWindow.h` | BYTE query; 1: string user ID |
| `0X7407` | `UP_OP_QUERY_PUNISHMENT_REQ` | `JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserPunishment/PunishmentWindow.h` | string user ID |
| `0X7408` | `UP_OP_PUNISHMENT_JOB_REQ` | `JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserPunishment/PunishmentWindow.h` | massive, sent to the division manager's session |
| `0X7411` | `OP_QUERY_ACCOUNT` | `JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserEdit/CharNameChangeWindow.cpp` | — |
| `0X7412` | `CUL_OP_QUERY_LOG` | `JMX_CommonServers/Tools/ServiceManager/Plugins/ConcurrentUserLog/MainWindow.h` | — |
| `0X7413` | `CAS_OP_QUERY_WAIT_LIST_REQ` | `JMX_CommonServers/Tools/ServiceManager/Plugins/CAS/CASUtil.h` | BYTE 0 |
| `0X7416` | `CAS_OP_GMCALL_REQ` | `JMX_CommonServers/Tools/ServiceManager/Plugins/CAS/CASUtil.h` | BYTE operation, DWORD JID or session, [text] |
| `0X7418` | `CAS_OP_SAVE_CHAT_LOG_REQ` | `JMX_CommonServers/Tools/ServiceManager/Plugins/CAS/CASUtil.h` | massive |
| `0X7419` | `CAS_OP_SEARCH_REQ` | `JMX_CommonServers/Tools/ServiceManager/Plugins/CAS/CASUtil.h` | — |
| `0X741A` | `CAS_OP_STATISTICS_REQ` | `JMX_CommonServers/Tools/ServiceManager/Plugins/CAS/CASUtil.h` | — |
| `0X741B` | `CAS_OP_GMCALL_SEARCH_REQ` | `JMX_CommonServers/Tools/ServiceManager/Plugins/CAS/CASUtil.h` | — |
| `0X7420` | `OPCODE_REQUEST_7420` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7450` | `OPCODE_RENAME, SHARD_MSG_RENAME_REQ` | `SilkroadOnline/Client/client/CPSCharacterSelect.cpp, SilkroadOnline/Server/SR_ShardManager/MainProcessEvent.cpp` | BYTE type, ..., DWORD JID (trailing) |
| `0X7461` | `OPCODE_STALL_NETWORK_SEARCH` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7462` | `OPCODE_STALL_NETWORK_CANCEL` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7463` | `OPCODE_STALL_NETWORK_BUY` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7470` | `OPCODE_TC_OPEN` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7471` | `OPCODE_TC_DISSOLVE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7472` | `OPCODE_TC_PROPOSAL` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7473` | `OPCODE_TC_BAN` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7474` | `OPCODE_TC_LEAVE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7475` | `OPCODE_TC_GRADUATE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7476` | `OPCODE_TC_FORCE_GRADUATION` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7477` | `OPCODE_TC_NOTICE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7478` | `OPCODE_TC_RANKING` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X747A` | `OPCODE_MENTOR_MATCH_REGISTER` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X747B` | `OPCODE_MENTOR_MATCH_UPDATE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X747C` | `OPCODE_MENTOR_MATCH_DELETE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X747D` | `OPCODE_MENTOR_MATCH_LIST` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X747E` | `OPCODE_MENTOR_MATCH_JOIN, MSG_TRAINING_CAMP_APPLY_REQ` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp, SilkroadOnline/Server/SR_ShardManager/TrainingCamp.h` | — |
| `0X74B7` | `OP_FLAGWORLD_LEVEL_REQ` | `SilkroadOnline/Server/SR_ShardManager/FlagWorld.cpp` | — |
| `0X74D1` | `OP_BATTLEARENA_CHECK` | `SilkroadOnline/Server/SR_ShardManager/BattleArena.cpp` | to one game server, answered with 0xB4D1 |
| `0X74D3` | `OPCODE_ARENA_JOIN` | `SilkroadOnline/Client/client/CNIFBattleArenaRuleWnd.cpp` | — |
| `0X74D4` | `OPCODE_REQUEST_74D4` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X74DF` | `OPCODE_REPUTATION_74DF` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X74E0` | `OPCODE_SHRINE_STATE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7501` | `OPCODE_GUILD_GP_HISTORY` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7506` | `OPCODE_ITEM_DETAILS` | `SilkroadOnline/Client/client/CNIFOpenMarketRegistrationSlot.h, SilkroadOnline/Client/client/CNIFOpenMarketSearchSlot.h` | — |
| `0X7507` | `OPCODE_OPEN_MARKET_CLOSE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7508` | `OPCODE_REGISTER` | `SilkroadOnline/Client/client/CNIFOpenMarketRegistrationWnd.h` | — |
| `0X7509` | `OPCODE_CANCEL` | `SilkroadOnline/Client/client/CNIFOpenMarketRegistrationWnd.h` | — |
| `0X750A` | `OPCODE_OPEN_MARKET_BUY` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X750B` | `OPCODE_SETTLE` | `SilkroadOnline/Client/client/CNIFOpenMarketBalanceWnd.h` | — |
| `0X750C` | `OPCODE_OPEN_MARKET_SEARCH` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7515` | `OPCODE_QUEST_REWARD_SELECTION` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7516` | `OPCODE_FREE_PVP_CAPE` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7519` | `OPCODE_PARTY_SUMMON_BY_NPC` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X751A` | `OPCODE_PARTY_SUMMON` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X751C` | `OPCODE_PARTY_SUMMON_REPLY` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X751D` | `OPCODE_DUNGEON_EXIT` | `SilkroadOnline/Client/client/InterfaceNetSender.cpp` | — |
| `0X7802` | `GS_MSG_PREPARE_USER_REQ, SHARD_MSG_ENTER_GAME_REQ` | `SilkroadOnline/Server/SR_GameServer/MainProcess.h, SilkroadOnline/Server/SR_ShardManager/MainProcess.h` | BYTE mode, the login data (CLobby) / BYTE mode, sUserLoginInfo, ... |
| `0X7803` | `GS_MSG_ENTER_GAME_REQ, MSG_SHARD_GS_SWITCH_SESSION` | `SilkroadOnline/Server/SR_GameServer/MainProcess.h, SilkroadOnline/Server/SR_ShardManager/ClientManagerWorld1.cpp` | DWORD JID, WORD / to the game server: DWORD JID, WORD play time |
| `0X7804` | `GS_MSG_LOGOUT_REQ, MSG_SHARD_GS_LOGOUT_USER` | `SilkroadOnline/Server/SR_GameServer/MainProcess.h, SilkroadOnline/Server/SR_ShardManager/ClientManagerWorld1.cpp` | DWORD JID / to the game server: DWORD JID |
| `0X78F7` | `GUILD_MSG_REQUEST` | `SilkroadOnline/Server/SR_ShardManager/Guild.h` | game server -> shard: BYTE subtype, ... |
| `0X78FE` | `GUILD_MSG_GS_NOTIFY` | `SilkroadOnline/Server/SR_ShardManager/Guild.h` | game server -> shard: BYTE subtype, ... |
| `0X791F` | `ONE_BY_ONE_MSG_REQUEST` | `SilkroadOnline/Server/SR_ShardManager/OneByOneProcessor.cpp, SilkroadOnline/Server/SR_ShardManager/OneByOneProcessorMain.cpp` | — |
| `0X7C00` | `SHARD_MSG_AUTHORIZE_REQ` | `SilkroadOnline/Server/SR_ShardManager/MainProcess.h` | DWORD JID, WORD opcode, ... |
| `0X7C85` | `SHARD_MSG_MENTOR_EXP_BUFF` | `SilkroadOnline/Server/SR_ShardManager/MainProcess.h` | — |
| `0X7D1B` | `MSG_PARTY_MATCH_INVITE_REQ` | `SilkroadOnline/Server/SR_ShardManager/PartyManager.h` | — |
| `0X7FFF` | `MSG_SIZE_MASK` | `JMX_Library/BSNet/Msg.h` | — |
| `0X8000` | `MSG_ENCRYPTED, MSG_OP_ACK` | `JMX_Library/BSNet/Msg.h` | — |
| `0X8001` | `AQ_OPCODE_LOG_SELECT` | `SilkroadOnline/Server/SR_ShardManager/AQLogSelector.h` | — |
| `0X8002` | `AQ_OPCODE_CHAR_DATA_SELECT` | `SilkroadOnline/Server/SR_ShardManager/AdminQueryJobs.h` | — |
| `0X8004` | `SR_NOTICE_OP_NOTICE_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/SR_Notice/MainWindow.h` | BYTE result, WORD shard, string notice if 1 |
| `0X8005` | `AQ_OPCODE_STATISTICS` | `SilkroadOnline/Server/SR_ShardManager/AQStatementJobs.h` | — |
| `0X8007` | `OP_EDIT_REPLY, AQ_OPCODE_CHAR_DATA_EDIT` | `JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserEdit/MainWindow.cpp, SilkroadOnline/Server/SR_ShardManager/AdminQueryJobs.h` | respuesta de los editores (0x4007 relevado por 0x7203) |
| `0X8008` | `AQ_OPCODE_USER_DATA_SELECT` | `SilkroadOnline/Server/SR_ShardManager/AQStatementJobs.h` | — |
| `0X8009` | `CAS_OP_CHAR_ONLINE_STATUS_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/CAS/CASUtil.h` | massive {string character, BYTE online} |
| `0X800A` | `CAS_OP_ONLINE_CHAR_JID_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/CAS/CASUtil.h` | massive {BYTE who asks, string, DWORD JID} |
| `0X800C` | `AQ_OPCODE_TRIJOB_RANKING` | `SilkroadOnline/Server/SR_ShardManager/AQStatementJobs.h` | — |
| `0X800E` | `AQ_OPCODE_SIEGE_LOG_SELECT` | `SilkroadOnline/Server/SR_ShardManager/AQSiegeJobs.h` | — |
| `0X8010` | `AQ_OPCODE_SIEGE_DATA_SELECT` | `SilkroadOnline/Server/SR_ShardManager/AQSiegeJobs.h` | — |
| `0X8014` | `SC_OP_SUSPECTED_USER_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/ServerControlWindow.h` | — |
| `0X8018` | `AQ_OPCODE_SERVER_EVENT_LOG` | `SilkroadOnline/Server/SR_ShardManager/AQServerEvent.h` | — |
| `0X8019` | `SH_OP_SCHEDULE_INIT_ACK, AQ_OPCODE_SCHEDULE_INIT` | `JMX_CommonServers/Tools/ServiceManager/Plugins/SR_Scheduler/ScheduleData.h, SilkroadOnline/Server/SR_ShardManager/AQScheduleJobs.h` | — |
| `0X801A` | `SH_OP_SCHEDULE_DEFINE_ACK, AQ_OPCODE_SCHEDULE_DEFINE` | `JMX_CommonServers/Tools/ServiceManager/Plugins/SR_Scheduler/ScheduleData.h, SilkroadOnline/Server/SR_ShardManager/AQScheduleJobs.h` | — |
| `0X801B` | `SH_OP_SCHEDULE_CHANGE_ACK, AQ_OPCODE_SCHEDULE_CHANGE` | `JMX_CommonServers/Tools/ServiceManager/Plugins/SR_Scheduler/ScheduleData.h, SilkroadOnline/Server/SR_ShardManager/AQScheduleJobs.h` | — |
| `0X801F` | `AQ_OPCODE_SIEGE_DATA_UPDATE` | `SilkroadOnline/Server/SR_ShardManager/AdminQueryJobs.h` | — |
| `0X8020` | `SH_OP_SCHEDULE_LOG_ACK, AQ_OPCODE_SCHEDULE_LOG` | `JMX_CommonServers/Tools/ServiceManager/Plugins/SR_Scheduler/ScheduleData.h, SilkroadOnline/Server/SR_ShardManager/AQScheduleJobs.h` | — |
| `0X8022` | `AQ_OPCODE_STANDARD_SCHEDULE_INFO` | `SilkroadOnline/Server/SR_ShardManager/AQScheduleJobs.h` | — |
| `0X8023` | `AQ_OPCODE_SCHEDULE_CHANGE_STANDARD` | `SilkroadOnline/Server/SR_ShardManager/AQScheduleJobs.h` | — |
| `0X8074` | `CMD_MSGBOX_OK` | `SilkroadOnline/Client/client/CIFMessageBox.h` | — |
| `0X8075` | `CMD_MSGBOX_ANSWER` | `SilkroadOnline/Client/client/CIFMessageBox.h` | — |
| `0X8076` | `CMD_MSGBOX_SECOND` | `SilkroadOnline/Client/client/CIFMessageBox.h` | — |
| `0X8077` | `CMD_MSGBOX_YES, CMD_RESULT` | `SilkroadOnline/Client/client/CIFMessageBox.h, SilkroadOnline/Client/client/CIFSimpleMsgBox.h` | to the parent: (this box, the control id) |
| `0X807A` | `CMD_ITEM_SELECTED` | `SilkroadOnline/Client/client/CIFButtonPopup.h` | command sent to the parent (wParam = the button's value) |
| `0X9000` | `SOCK_OP_HANDSHAKE_ACCEPT` | `JMX_Library/BSNet/SockStream.h` | — |
| `0XA004` | `CLIENT_MSG_FILE_ACK, FILETRANS_OPCODE_ACK` | `Common/Framework/ClientProcessBase.h, JMX_ServerFramework/ServerFramework/FileTransMgr.h` | — |
| `0XA008` | `SERVER_MSG_RELAY_ACK` | `JMX_ServerFramework/ServerFramework/ServerProcess.h` | — |
| `0XA009` | `SERVER_MSG_OVERLAP_JOB_ACK` | `JMX_ServerFramework/ServerFramework/ServerProcess.h` | — |
| `0XA100` | `GATEWAY_MSG_PATCH_ACK, GATEWAY_MSG_VERSION_ACK` | `Common/Framework/ClientProcessBase.h, JMX_CommonServers/GatewayServer/GatewayMainProcess.h` | massive |
| `0XA101` | `GATEWAY_MSG_SHARD_LIST_ACK` | `Common/Framework/ClientProcessBase.h, JMX_CommonServers/GatewayServer/GatewayMainProcess.h` | — |
| `0XA102` | `GATEWAY_MSG_LOGIN_ACK` | `Common/Framework/ClientProcessBase.h, JMX_CommonServers/GatewayServer/GatewayMainProcess.h` | — |
| `0XA103` | `AGENT_MSG_LOGIN_ACK` | `Common/Framework/ClientProcessBase.h, JMX_CommonServers/AgentServer/AgentMainProcess.h` | {1} or {2, error} |
| `0XA104` | `GATEWAY_MSG_NOTICE_ACK` | `Common/Framework/ClientProcessBase.h, JMX_CommonServers/GatewayServer/GatewayMainProcess.h` | massive |
| `0XA106` | `GATEWAY_MSG_FARM_MANAGER_ACK, MSG_PING_SERVER_LIST` | `JMX_CommonServers/GatewayServer/GatewayMainProcess.h, SilkroadOnline/Client/client/CPSTitle.h` | the gateway's ping server list (the packet itself) |
| `0XA111` | `GATEWAY_MSG_VALIDATION_FAIL_ACK, GM_MSG_VALIDATION_FAILED_ACK` | `JMX_CommonServers/GatewayServer/GatewayMainProcess.h, JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.h` | — |
| `0XA112` | `GATEWAY_MSG_VALIDATION_OK_ACK, GM_MSG_VALIDATION_PASSED_ACK` | `JMX_CommonServers/GatewayServer/GatewayMainProcess.h, JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.h` | — |
| `0XA200` | `GATEWAY_MSG_FIND_USER_ACK, GM_MSG_USER_CHECK_ACK` | `JMX_CommonServers/GatewayServer/GatewayMainProcess.h, JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.h` | GlobalManager, relay answer / {JID, 1} or {JID, 2, error} |
| `0XA201` | `AGENT_MSG_USER_LOGIN_ACK, GM_MSG_USER_LOGIN_ACK` | `JMX_CommonServers/AgentServer/AgentMainProcess.h, JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.h` | {JID, 1, IP type, WORD play time} or |
| `0XA202` | `AGENT_MSG_USER_LOGOUT_ACK, GM_MSG_USER_LOGOUT_ACK` | `JMX_CommonServers/AgentServer/AgentMainProcess.h, JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.h` | massive: WORD |
| `0XA203` | `AGENT_MSG_TOKEN_ACK, GATEWAY_MSG_LOGIN_GRANTED_ACK` | `JMX_CommonServers/AgentServer/AgentMainProcess.h, JMX_CommonServers/GatewayServer/GatewayMainProcess.h` | {1, DWORD token, WORD body} or {2} / the certification part |
| `0XA204` | `AGENT_MSG_SHARD_LOGIN_ACK, SHARD_MSG_PREPARE_USER_ACK` | `JMX_CommonServers/AgentServer/AgentMainProcess.h, SilkroadOnline/Server/SR_ShardManager/MainProcess.h` | {2, BYTE error} (OK answers come from 0x6318) |
| `0XA205` | `AGENT_MSG_SHARD_LOGOUT_ACK, SHARD_MSG_USER_LOGOUT_ACK` | `JMX_CommonServers/AgentServer/AgentMainProcess.h, SilkroadOnline/Server/SR_ShardManager/MainProcess.h` | — |
| `0XA207` | `AGENT_MSG_MOVE_USER_ACK` | `JMX_CommonServers/AgentServer/AgentMainProcess.h` | {DWORD JID, 1} or {DWORD JID, 2, error} |
| `0XA208` | `AGENT_MSG_MOVE_TARGET_ACK, GS_MSG_SWITCH_SESSION_ACK` | `JMX_CommonServers/AgentServer/AgentMainProcess.h, SilkroadOnline/Server/SR_GameServer/MainProcess.h` | BYTE 1 / 2 |
| `0XA20C` | `GM_MSG_SHARD_USERS_ACK` | `JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.h` | — |
| `0XA20D` | `AGENT_MSG_BAN_USER_ACK` | `JMX_CommonServers/AgentServer/AgentMainProcess.h` | — |
| `0XA20E` | `GM_MSG_CHAR_CREATE_ACK` | `JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.h` | — |
| `0XA20F` | `GM_MSG_CHAR_DELETE_ACK` | `JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.h` | — |
| `0XA210` | `GM_MSG_CHAR_RENAME_ACK` | `JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.h` | — |
| `0XA301` | `MACHINE_MSG_START_PROCESS_ACK` | `JMX_CommonServers/MachineManager/MachineManagerMainProcess.h` | BYTE 1, or BYTE 2 + BYTE error |
| `0XA302` | `MACHINE_MSG_STOP_PROCESS_ACK` | `JMX_CommonServers/MachineManager/MachineManagerMainProcess.h` | BYTE 1, or BYTE 2 + BYTE error |
| `0XA304` | `MACHINE_MSG_PERF_STATS_ACK` | `JMX_CommonServers/MachineManager/MachineManagerMainProcess.h` | BYTE 1, 2 * (value, min, max, mean) |
| `0XA305` | `DOWNLOAD_MSG_PATCH_RELAY_ACK` | `JMX_CommonServers/DownloadServer/DownloadServerMainProcess.h` | BYTE 1 |
| `0XA306` | `DOWNLOAD_MSG_MODULE_VERSION_ACK, GATEWAY_MSG_MODULE_VERSION_ACK` | `JMX_CommonServers/DownloadServer/DownloadServerMainProcess.h, JMX_CommonServers/GatewayServer/GatewayMainProcess.h` | massive, from the DivisionManager |
| `0XA307` | `GATEWAY_MSG_RELOAD_ARTICLE_ACK` | `JMX_CommonServers/GatewayServer/GatewayMainProcess.h` | — |
| `0XA309` | `DOWNLOAD_MSG_PATCH_DONE_ACK, GATEWAY_MSG_PATCH_DONE_ACK` | `JMX_CommonServers/DownloadServer/DownloadServerMainProcess.h, JMX_CommonServers/GatewayServer/GatewayMainProcess.h` | BYTE 1 |
| `0XA310` | `CERT_MSG_SHARD_UPDATE_ACK` | `JMX_CommonServers/CertificationServer/CertificationMainProcess.h` | {BYTE result, WORD shard, BYTE type, the value} |
| `0XA312` | `GATEWAY_MSG_SHARD_SERVICE_ACK` | `JMX_CommonServers/GatewayServer/GatewayMainProcess.h` | — |
| `0XA318` | `GM_MSG_PUNISHMENT_ACK` | `JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.h` | JID, 0x110 bytes |
| `0XA31C` | `GM_MSG_SILK_HISTORY_PARAM` | `JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.h` | — |
| `0XA321` | `GATEWAY_MSG_IBUV_ACK, IBUV_MSG_IMAGE_ACK` | `JMX_CommonServers/GatewayServer/GatewayMainProcess.h, JMX_CommonServers/GatewayServer/IBUVProcess.h` | the certification part / {context pointer, BYTE result, (1:) image} |
| `0XA323` | `GATEWAY_MSG_IBUV_ANSWER_ACK, GATEWAY_MSG_CONFIRM_CODE_ACK` | `JMX_CommonServers/GatewayServer/GatewayMainProcess.h, SilkroadOnline/Client/client/ClientProcess.h` | answer to the code of 0x6323 |
| `0XA900` | `GM_MSG_BILLING_6900_ACK` | `JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.h` | — |
| `0XA902` | `AGENT_MSG_BILLING_NOTICE_ACK` | `JMX_CommonServers/AgentServer/AgentMainProcess.h` | — |
| `0XA904` | `GM_MSG_BILLING_6904_ACK` | `JMX_CommonServers/GlobalManager/GlobalManagerMainProcess.h` | — |
| `0XA905` | `AGENT_MSG_BILLING_BAN_ACK` | `JMX_CommonServers/AgentServer/AgentMainProcess.h` | — |
| `0XB001` | `OPCODE_JOIN_ACK, GS_MSG_CHAR_DATA_BEGIN` | `SilkroadOnline/Client/client/CPSCharacterSelect.cpp, SilkroadOnline/Client/client/CPSQuickStart.h` | BYTE 1, to the client of a login (mode 1) / {2, WORD error} |
| `0XB002` | `GS_MSG_PREPARE_USER_ACK, SHARD_MSG_PREPARE_USER_GS_ACK` | `SilkroadOnline/Server/SR_GameServer/MainProcess.h, SilkroadOnline/Server/SR_ShardManager/MainProcess.h` | DWORD JID, BYTE 2, WORD error / DWORD JID, BYTE result, ... |
| `0XB003` | `GS_MSG_ENTER_GAME_ACK, SHARD_MSG_ENTER_GAME_ACK` | `SilkroadOnline/Server/SR_GameServer/MainProcess.h, SilkroadOnline/Server/SR_ShardManager/MainProcess.h` | DWORD JID, {BYTE 1, BYTE mode} / {2, WORD} / DWORD JID, BYTE result, ... |
| `0XB004` | `GS_MSG_LOGOUT_ACK, SHARD_MSG_LOGOUT_GS_ACK` | `SilkroadOnline/Server/SR_GameServer/MainProcess.h, SilkroadOnline/Server/SR_ShardManager/MainProcess.h` | DWORD JID, BYTE 1 |
| `0XB005` | `SC_OP_FACULTY_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/ServerControlWindow.h` | — |
| `0XB006` | `SC_OP_LAUNCH_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/ServerControlWindow.h` | — |
| `0XB007` | `SC_OP_SHUTDOWN_ACK, OPCODE_CHARACTER_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/ServerControlWindow.h, SilkroadOnline/Client/client/CPSCharacterCreateChina.cpp` | BYTE action, {1} or {2, WORD error} |
| `0XB008` | `SC_OP_SERVICE_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/ServerControlWindow.h` | — |
| `0XB009` | `SC_OP_MACHINE_STATUS_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/ServerControlWindow.h` | — |
| `0XB010` | `SC_OP_CHANGE_SHARD_DATA_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/ServerControlWindow.h` | — |
| `0XB011` | `SC_OP_SET_SHARD_SERVICE_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/ServerControlWindow.h` | — |
| `0XB012` | `SC_OP_QUERY_SHARD_SERVICE_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/ServerControlWindow.h` | — |
| `0XB0A1` | `wOpcode` | `SilkroadOnline/Server/SR_GameServer/ZoeZoeRnd.cpp` | — |
| `0XB0A2` | `wOpcode` | `SilkroadOnline/Server/SR_GameServer/ZoeZoeRnd.cpp` | — |
| `0XB200` | `UC_OP_QUERY_USER_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/UserControl/UserControlWindow.h` | massive |
| `0XB201` | `UC_OP_BAN_USER_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/UserControl/UserControlWindow.h` | — |
| `0XB202` | `SC_OP_REFRESH_ARTICLE_ACK, wOpcode` | `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/ServerControlWindow.h, SilkroadOnline/Server/SR_GameServer/ZoeZoeRnd.cpp` | — |
| `0XB203` | `CAS_OP_RELAYED, OP_RELAY_ACK, wOpcode` | `JMX_CommonServers/Tools/ServiceManager/Plugins/CAS/CASUtil.h, JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserEdit/MainWindow.cpp` | skipped / petición relevada sin manejador en el gestor |
| `0XB205` | `SC_OP_REFRESH_FRANCHISE_IP_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/ServerControlWindow.h` | — |
| `0XB206` | `NOTICE_OP_QUERY_ARTICLE_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/Notice/MainWindow.h` | massive |
| `0XB207` | `NOTICE_OP_ADD_ARTICLE_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/Notice/MainWindow.h` | — |
| `0XB208` | `NOTICE_OP_DELETE_ARTICLE_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/Notice/MainWindow.h` | — |
| `0XB209` | `NOTICE_OP_EDIT_ARTICLE_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/Notice/MainWindow.h` | — |
| `0XB250` | `wOpcode` | `SilkroadOnline/Server/SR_GameServer/Guild.cpp` | — |
| `0XB251` | `wOpcode` | `SilkroadOnline/Server/SR_GameServer/Guild.cpp` | — |
| `0XB300` | `SEC_OP_ADD_DESC_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/Security/SecurityDescriptionWindow.h` | — |
| `0XB301` | `SEC_OP_DELETE_DESC_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/Security/SecurityDescriptionWindow.h` | — |
| `0XB302` | `SEC_OP_ADD_GROUP_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/Security/SecurityDescriptionWindow.h` | never asked for: adding a group is blocked |
| `0XB303` | `SEC_OP_DELETE_GROUP_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/Security/SecurityDescriptionWindow.h` | never asked for: deleting a group is blocked |
| `0XB304` | `SEC_OP_ADD_ASSIGN_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/Security/SecurityDescriptionWindow.h` | — |
| `0XB305` | `SEC_OP_DELETE_ASSIGN_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/Security/SecurityDescriptionWindow.h` | — |
| `0XB307` | `SEC_OP_MODIFY_DESC_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/Security/SecurityDescriptionWindow.h` | — |
| `0XB308` | `SC_OP_SHUTDOWN_SAVE_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/ServerControl/ServerControlWindow.h` | — |
| `0XB400` | `SEC_OP_QUERY_USER_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/Security/UserSecurityGroupWindow.h` | massive |
| `0XB401` | `SEC_OP_ADD_USER_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/Security/UserSecurityGroupWindow.h` | BYTE result; 2: BYTE error |
| `0XB402` | `SEC_OP_DELETE_USER_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/Security/UserSecurityGroupWindow.h` | — |
| `0XB403` | `SEC_OP_MODIFY_USER_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/Security/UserSecurityGroupWindow.h` | — |
| `0XB406` | `UP_OP_QUERY_ACCOUNT_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserPunishment/UserListWindow.h` | massive |
| `0XB407` | `UP_OP_QUERY_PUNISHMENT_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserPunishment/PunishmentWindow.h` | massive |
| `0XB408` | `UP_OP_PUNISHMENT_JOB_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserPunishment/PunishmentWindow.h` | — |
| `0XB411` | `OP_ACCOUNT_REPLY` | `JMX_CommonServers/Tools/ServiceManager/Plugins/SR_UserEdit/MainWindow.cpp` | JID de la cuenta (respuesta de 0x7411) |
| `0XB412` | `CUL_OP_QUERY_LOG_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/ConcurrentUserLog/MainWindow.h` | — |
| `0XB413` | `CAS_OP_QUERY_WAIT_LIST_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/CAS/CASUtil.h` | massive |
| `0XB416` | `CAS_OP_GMCALL_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/CAS/CASUtil.h` | BYTE operation, BYTE result, ... |
| `0XB418` | `CAS_OP_SAVE_CHAT_LOG_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/CAS/CASUtil.h` | BYTE result, WORD shard, string character |
| `0XB419` | `CAS_OP_SEARCH_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/CAS/CASUtil.h` | massive |
| `0XB41A` | `CAS_OP_STATISTICS_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/CAS/CASUtil.h` | massive |
| `0XB41B` | `CAS_OP_GMCALL_SEARCH_ACK` | `JMX_CommonServers/Tools/ServiceManager/Plugins/CAS/CASUtil.h` | massive |
| `0XB41D` | `UC_OP_IGNORED` | `JMX_CommonServers/Tools/ServiceManager/Plugins/UserControl/UserControlWindow.h` | — |
| `0XB450` | `OPCODE_RENAME_ACK, SHARD_MSG_RENAME_ACK` | `SilkroadOnline/Client/client/CPSCharacterSelect.cpp, SilkroadOnline/Server/SR_ShardManager/MainProcessEvent.cpp` | BYTE type, {1} or {2, WORD error} |
| `0XB483` | `SHARD_MSG_MENTOR_EXP_BUFF_ACK` | `SilkroadOnline/Server/SR_ShardManager/MainProcess.h` | — |
| `0XB4B0` | `OP_FLAGWORLD_REGISTER_ACK` | `SilkroadOnline/Server/SR_ShardManager/FlagWorld.cpp` | — |
| `0XB4D0` | `OP_BATTLEARENA_REGISTER_ACK` | `SilkroadOnline/Server/SR_ShardManager/BattleArena.cpp` | — |
| `0XB808` | `SHARD_MSG_RELAY_TO_CLIENTS` | `SilkroadOnline/Server/SR_ShardManager/MainProcess.h` | WORD inner opcode, data, to the game servers |
| `0XB866` | `MSG_PARTY_ACK` | `SilkroadOnline/Server/SR_ShardManager/PartyManager.h` | — |
| `0XB8F7` | `GUILD_MSG_ACK, GUILD_MSG_ACK_WORLD1` | `SilkroadOnline/Server/SR_ShardManager/Guild.h, SilkroadOnline/Server/SR_ShardManager/GuildSiegeAuthority.cpp` | shard -> game server: DWORD request ID, BYTE result, ... |
| `0XB91F` | `ONE_BY_ONE_MSG_RESULT` | `SilkroadOnline/Server/SR_ShardManager/OneByOneProcessor.cpp, SilkroadOnline/Server/SR_ShardManager/OneByOneProcessorMain.cpp` | — |
| `0XBB06` | `MSG_MESSENGER_ACK` | `SilkroadOnline/Server/SR_ShardManager/Messenger.h` | — |
| `0XBC10` | `OP_GAMEWORLD_LIST_ACK` | `SilkroadOnline/Server/SR_ShardManager/GameWorld.cpp` | — |
| `0XBC14` | `OP_GAMEWORLD_OPEN_ACK` | `SilkroadOnline/Server/SR_ShardManager/GameWorld.cpp` | — |
| `0XBC80` | `MSG_TRAINING_CAMP_ACK` | `SilkroadOnline/Server/SR_ShardManager/TrainingCamp.h` | — |

# Flow 06 — In-Game GM Console Command Execution & Cross-GS Shard Relay

> **Evidence Status**: Verified directly from `SilkroadOnline/Client/client/CIFConsole.{h,cpp}`, `SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler_SpecialCommand.{h,cpp}`, `SilkroadOnline/Server/SR_GameServer/Game.{h,cpp}`, and `SilkroadOnline/Server/SR_GameServer/ED_Job.h`.

## 1. End-to-End Execution Sequence

```mermaid
sequenceDiagram
    participant Client as Client (CIFConsole ~130 commands)
    participant GS as Local SR_GameServer (CGObjPC)
    participant Shard as SR_ShardManager
    participant TargetGS as Target SR_GameServer (CGame)

    Client->>GS: 0x7010 GMCommandReq {WORD cmdID, args...}
    GS->>GS: CGObjPC::OnGMCommandReq -> Verify GM authority & GMsgFilterRule
    GS->>GS: CGObjPC::LogGMCommand (audit trail)
    alt Local GameServer target (spawn, teleport, invisible, item, event daemon job)
        GS->>GS: Execute command directly on local world / ED_Job (cmd 21)
        GS-->>Client: 0xB010 GMCommandAck {1, cmdID, ...} or {2, errCode}
    else Target player resides on another SR_GameServer
        GS->>Shard: 0x7808 GMRelay {0x7010, JID, cmdID, args...}
        Shard->>TargetGS: 0x780B Forwarded GM Command
        TargetGS->>TargetGS: CGame::OnGMCommand(pMsg) (FindUser / ToTown / Ban / etc.)
        TargetGS-->>Shard: Result notification
        Shard-->>GS: Relay completion
        GS-->>Client: 0xB010 GMCommandAck
    end
```

## 2. Verified Source Anchors

| Stage | Verified File & Symbol |
|---|---|
| Client GM Console | `SilkroadOnline/Client/client/CIFConsole.{h,cpp}` — `OPCODE_GM_COMMAND = 0x7010` (~130 built-in GM/debug commands) |
| GameServer Handler | `SilkroadOnline/Server/SR_GameServer/Object/GObjPC_MsgHandler.cpp` (`PC_MSG_HANDLER(0x7010, OnGMCommandReq)`) & `GObjPC_MsgHandler_SpecialCommand.{h,cpp}` |
| Cross-GS Shard Relay | `GM_RELAY_KIND = 0x7010` wrapped in `0x7808` -> `SR_ShardManager` -> `0x780B` -> `CGame::OnGMCommand` (`Game.cpp:1215`) |
| Event Daemon Jobs | `SilkroadOnline/Server/SR_GameServer/ED_Job.h` — GM command `21` (`0x7010`) registers/controls named Event Daemon jobs |
| Audit Logging | `CGObjPC::LogGMCommand` (writes operator GM command execution log) |

# Flow 05 — SMC Server Control, Live Shard Update & ShardManager Relay

```mermaid
sequenceDiagram
    participant Op as Operator (smc.exe CFrameWindow)
    participant Net as CSMNet / CSMProcess
    participant GM as GlobalManager (15880)
    participant Cert as CertificationServer
    participant MM as MachineManager
    participant Sh as SR_ShardManager

    Op->>Net: Click [Start Process] (Checks HasPermission("ServerProcess_Launch_Shutdown"))
    Net->>GM: 0x7006 {WORD wBodyID}
    GM->>MM: Forward Launch Request -> CreateProcessA()
    MM-->>GM: Launch Ack -> 0xB006
    GM-->>Op: 0x2005 Massive (SERVER_BODY::nState = 5)
    Op->>Net: Update Shard MaxUser (Checks HasPermission("Change Shard Data"))
    Net->>GM: 0x7010 {WORD wShardID, BYTE type=2, WORD maxUser}
    GM->>Cert: 0x6310 CERT_MSG_SHARD_UPDATE_REQ -> UPDATE Shard SET MaxUser
    Cert-->>GM: 0xA310 Ack -> 0xB010
    Op->>Net: Send Live In-Game Notice (0x7203 -> 0x4004)
    Net->>GM: 0x7203 {wManagerBodyID, 0x4004, msg}
    GM->>Sh: Deliver 0x4004 -> Broadcast to All GameServers
    Sh-->>GM: 0x8004 -> 0xB203 Unwrapped by CSMProcess::OnMsg_B203
```

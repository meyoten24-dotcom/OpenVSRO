# Flow 03 — Combat, Skill Casting, Auto-Command Queue & Mob AI Response

> **Evidence Status**: Verified directly from `SilkroadOnline/Server/SR_GameServer/` (`GObjChar_2.cpp`, `GCharAutoCommandActor.{h,cpp}`, `skill/SkillGlobal.cpp`, `TJ_SkillKeeper.{h,cpp}`, `ZoeZoeRnd.cpp`, `AIState_BATTLE.{h,cpp}`, `AITactics.cpp`) and `SilkroadOnline/Client/client/`.

## 1. End-to-End Execution Sequence

```mermaid
sequenceDiagram
    participant Client as Client (sro_client)
    participant GS as SR_GameServer (CGObjPC / CGObjChar)
    participant AutoCmd as GCharAutoCommandActor
    participant Skill as SkillGlobal / TJ_SkillKeeper
    participant MobAI as CGObjMob (CAIState_BATTLE)

    Client->>GS: 0x7074 AutoCommandReq (kind: normal attack / skill / cancel, skillID, targetID)
    GS->>GS: GMsgFilterRule check + CSuspectUserManager::LogPacket if malformed
    GS->>AutoCmd: CGObjChar::OnAutoCommandRequest (slot 385) -> queue/start sAutoCommand
    AutoCmd-->>Client: 0xB074 AutoCommandAck (result, count, error)
    AutoCmd->>Skill: Validate range, MP, weapon, cooldown, mastery & state
    alt Out of attack / cast range
        AutoCmd->>GS: Compute chase destination (CRegionManagerBody movement)
    end
    Skill-->>Client: 0xB070 SkillActionCast (broadcast to region observers via CPublisher)
    Note over Skill: Casting timer / projectile flight time elapses
    Skill->>MobAI: Apply physical/magical damage, crit, status effects, threat/aggro
    Skill-->>Client: 0xB071 SkillActionHit / 0xB072 SkillEnd (broadcast to region)
    MobAI->>MobAI: AI::CTactics transitions to CAIState_BATTLE::Enter() -> Update()
    alt Mob HP reaches 0
        MobAI->>GS: Award EXP/SP, roll monster drops, trigger quest kill counters (CSiegeFortressMgr / Quest)
        MobAI->>MobAI: CAIState_BATTLE::Leave() -> Death / Respawn timer
    end
```

## 2. Verified Source Anchors

| Stage | Verified File & Symbol |
|---|---|
| Opcode Registration | `SilkroadOnline/Server/SR_GameServer/GObjChar_2.cpp` — `RegisterCharMsgHandler(0x7074, &CGObjChar::OnAutoCommandRequest)` |
| Packet Rate / State Gate | `SilkroadOnline/Server/SR_GameServer/GMsgFilterRule.cpp` (`0x7074` whitelist per character state) & `CSuspectUserManager::LogPacket` |
| Auto-Command Actor | `SilkroadOnline/Server/SR_GameServer/GCharAutoCommandActor.{h,cpp}` — queues normal attack, skill cast, buff cancel; replies `0xB074` |
| Skill Execution & Region Broadcast | `SilkroadOnline/Server/SR_GameServer/skill/SkillGlobal.cpp`, `TJ_SkillKeeper.{h,cpp}`, `ZoeZoeRnd.cpp` — broadcasts `0xB070` (cast), `0xB071` (hit/projectile impact), `0xB072` (skill end/cancel) |
| Mob Battle AI | `SilkroadOnline/Server/SR_GameServer/AIState_BATTLE.{h,cpp}`, `AITactics.cpp` — `CAIState_BATTLE::Enter`, `Update`, `Leave`, `OnCSNM02`/`14`/`20`/`25`, `OnAIEvent40` |

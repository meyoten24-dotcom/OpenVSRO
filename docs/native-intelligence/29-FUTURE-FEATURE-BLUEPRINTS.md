# 29 — Reusable Future Feature Implementation Blueprints

Every blueprint strictly reuses verified OpenVSRO native managers, wire conventions, DB conventions, client UI patterns, and SMC management contracts.

## Blueprint 1 — Daily Rewards / Login Streak System
1. **Closest Existing Feature:** Event Guide (`0x70EA`/`0xB0EA`) + `_TimedJob` + `CGItemManager` reward grant.
2. **Server Projects:** `ServerCommon` (row struct), `SR_ShardManager` (SP persistence), `SR_GameServer` (`CGObjPC` handler + `CDateTime` day check).
3. **Database:** Add `_RefDailyReward` (`Service`, `DayIndex`, `RefItemCodeName`, `Amount`) & `_CharDailyReward` (`CharID`, `LastClaimDate`, `StreakCount`) + `_ClaimDailyReward` SP (`SET NOCOUNT ON`, return code via `ExecDirectWithReturnValue`).
4. **Network:** Allocate unused C2S/S2C pair (e.g. `0x7901`/`0xB901`) via `CGObjPC::DispatchMsg`; update `PacketTypes.txt` via `check_packets.py --update`.
5. **Client UI:** `CIFDailyReward : CIFMainFrame` (`SilkroadOnline/Client/client/`), register side button in `CIFUnderMenuBar`, use `LString`/`LVector` (`PoolStl.h`), localized strings via `CTextStringManager`.
6. **SMC Management:** Live enable/disable via `NewSchedule` (`_RefScheduleDefine` + `SR_Scheduler.dll`) or custom `0x4xxx` ShardManager relay opcode + SMC plugin/panel with `"SMC_Plugin_DailyReward"` permission.

## Blueprint 2 — Battle Pass / Seasonal Progression
1. **Closest Existing Feature:** `CQuestManager` (objective counters in `_CharQuest`) + `CShard_ScheduleManager` (season start/end window) + `CgiCallForMuiltiFarmMgr` (Silk unlock).
2. **Database:** `_RefBattlePassSeason`, `_RefBattlePassTier`, `_CharBattlePass` (`CharID`, `SeasonID`, `Points`, `IsPremium`, `ClaimedMask`).
3. **Runtime Integration:** Hook kill/quest/arena completion in `CGObjPC` to increment season points; schedule activation via `IScheduleJob` so SMC `SR_Scheduler` controls season windows live.

## Blueprint 3 — Player Dashboard / In-Game Live Stats Window
1. **Closest Existing Feature:** `CIFCharInfo` + `CIFOpenMarket` (`0x750E`/`0xB50E` request-response table pattern).
2. **Implementation:** `CIFPlayerDashboard : CIFMainFrame` sends lightweight query packet to `SR_GameServer` returning real `CGObjPC` stats, active `NewSchedule` event timers (`CShard_ScheduleManager`), and Battle Arena / Fortress schedules.

## Blueprint 4 — New World Event & Custom Boss AI
1. **Closest Existing Feature:** `CNormalEvent` (Lua 5.1) + `AISTATE_CUSTOM_SPAWN_SUMMON_SHYTAN` (`CAIState`) + `CShard_ScheduleManager`.
2. **Implementation:** Register `IScheduleJob` in `SR_ShardManager`, spawn boss via `CAINest`/`CAIHive` using custom `CAIState` subclass, announce globally via `0x4004` notice broadcast, control schedule live from SMC `SR_Scheduler`.

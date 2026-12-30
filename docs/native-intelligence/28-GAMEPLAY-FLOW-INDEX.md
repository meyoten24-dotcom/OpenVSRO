# 28 — End-to-End Gameplay Execution Flow Index

Detailed Mermaid sequence diagrams and verified source symbol traces are saved in `docs/native-intelligence/flows/`:

1. `flows/01-LOGIN-AND-WORLD-ENTRY.md` — Client → GatewayServer (`_CertifyUser`, IBUV) → AgentServer → SR_ShardManager → SR_GameServer (`CLobby`, `0x3013`, `0x30C8` COS restore, `0x70EA`/`0xB0EA` Event Guide).
2. `flows/02-NPC-SHOP-BUY-AND-ITEM-PERSISTENCE.md` — `CIFShop` → `0x7045`/`0x7034` → `CGObjPC::StorageOp_BuyItem` → `FindInteractionNPC` (`CPublisher::m_setObservers`) → `CGItemManager` → `SR_ShardManager` (`_Items`, `_Inventory`).
3. `flows/03-COMBAT-SKILL-AND-AI-RESPONSE.md` — `CIFActionWnd` → `0x7074` → `CGObjPC::Attack` / `CSkillManager` → `SkillAction_CalcMoveDest` → `CRegionManagerBody::ResolveMove` → `CGObjMob` (`AIState_BATTLE`) → Damage & Drop (`CMonsterDropManager`).
4. `flows/04-OPEN-MARKET-CONSIGNMENT.md` — `CIFOpenMarket` → `0x750E` → `CGObjPC::DispatchMsg` (`CSuspectUserManager`) → `COpenMarketMgr` → ShardDB (`_OpenMarket`) → `0xB50E`.
5. `flows/05-SMC-SERVER-CONTROL-AND-SHARD-RELAY.md` — `smc.exe` (`CFrameWindow` / `CSMNet`) → GlobalManager (`0x7006`/`0x7008`/`0x7010`/`0x7203`) → MachineManager / CertificationServer (`0x6310`) / SR_ShardManager (`0x4004`, `0x4019`) → `0x2005` / `0xB203` confirmation.
6. `flows/06-GM-CONSOLE-AND-SHARD-RELAY.md` — `CIFConsole` (`0x7010`) → `CGObjPC::OnGMCommandReq` (`LogGMCommand`, `ED_Job`) → cross-GS `0x7808` → `SR_ShardManager` → `0x780B` → `CGame::OnGMCommand` → `0xB010`.

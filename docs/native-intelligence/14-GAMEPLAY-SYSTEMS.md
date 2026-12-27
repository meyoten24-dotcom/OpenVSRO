# 14 — Complete Gameplay Systems Reverse Engineering Audit

**Evidence Basis:** Source-verified across `SR_GameServer` (786 files, 433 classes), `SR_ShardManager` (109 files, 72 classes), `ServerCommon` (51 files), and `Client` (2,272 files).

| Domain | Server Classes | Primary DB Tables | Client UI |
|---|---|---|---|
| **Character** | `CGObjPC`, `CGObjChar`, `CLobby`, `CShardDB` | `_Char`, `_User`, `_DeletedChar`, `_CharNameList`, `_ClientConfig` | `CIFCharInfo`, `CIFCreateCharacter`, `CIFSelectCharacter` |
| **Items & Storage** | `CGItem`, `CGItemEquip`, `CGItemExpendable`, `CGItemCOSSummoner`, `GMagicCubeStorageOP` | `_Items`, `_Inventory`, `_Chest`, `_ItemPool`, `_RentItemInfo`, `_BindingOptionWithItem`, `_InventoryForMagicCube` | `CIFInventory`, `CIFStorage`, `CIFEquipment` |
| **Alchemy** | `GAlchemy`, `CGItemEquip` | `_Items`, `_RefMagicOpt`, `_RefMagicOptGroup` | `CIFAlchemy` |
| **Combat & Skills** | `CSkillManager`, `CGSkill`, `SkillAction_*`, `CSkillParasite` | `_CharSkill`, `_CharSkillMastery`, `_TimedJob`, `_RefSkill` | `CIFSkill`, `CIFTargetWindow`, `CIFBuffViewer` |
| **World & Teleport** | `CRegionManager`, `CGameWorldMgr`, `CGObjPC::OnTeleportRequest`, `CNavMesh` | `_RefRegion`, `_RefTeleport`, `_RefTeleLink`, `_RefGame_World_Config` | `CNIFWorldMap`, `CIFMiniMap`, `CIFTeleport` |
| **NPC & Shops** | `CGObjNPC`, `CGObjPC::StorageOp_BuyItem`, `FindInteractionNPC` | `_RefObjChar`, `_RefShop`, `_RefShopGoods`, `_RefPackageItem`, `_ShopItemStockQuantity` | `CIFNPCWindow`, `CIFShop` |
| **Quests & Lua Events** | `CQuestManager`, `Quest/*` (349 files), `CNormalEvent`, `CEventDaemonMgr`, `CScriptState` | `_CharQuest`, `_RefQuest`, `_RefQuestReward*` | `CIFQuest` |
| **Social** | `CPartyManager`, `CGuildManager`, `CAlliedClans`, `CAcademyManager`, `CFriend`, `CMemo` | `_Guild`, `_GuildMember`, `_GuildWar`, `_AlliedClans`, `_TrainingCamp`, `_Friend`, `_Memo` | `CNIFCommunityWnd`, `CIFParty`, `CIFGuild`, `CIFChatViewer` |
| **Economy & Job** | `GExchange`, `GStall`, `COpenMarketMgr` (`0x750E`), `CTriJob` | `_OpenMarket`, `_CharTrijob`, `_TrijobRewards`, `_TradeBagInventory`, `_ItemQuotation` | `CIFExchange`, `CIFStall`, `CIFOpenMarket` |
| **Pets / COS** | `CGObjCOS`, `CGObjPC_COSManager`, `CGItemCOSSummoner` (`0x30C8`) | `_CharCOS`, `_InvCOS`, `_EquipInvCOS` | `CIFCOSWindow` |
| **Siege Fortress** | `CSiegeFortressManager`, `CSiegeFortress` | `_SiegeFortress*`, `_RefSiegeFortress*` | `CIFFortressWar` |
| **Battle Arena** | `CBattleArenaManager`, `BattleArenaInfoFlag/Occupy/Point` | `_RefEventZone`, `_Schedule`, `_RefScheduleDefine` | `CIFBattleArena` |
| **Drops & Gacha** | `CMonsterDropManager`, `GItemDrop` | `_RefDrop*`, `_RefMonster_AssignedItemDrop`, `_RefGacha*` | `CGObjItem` |

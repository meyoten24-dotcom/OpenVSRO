# 09 — Source-Verified Database Object Catalog

**Totals:** 9 Certification Tables + 114 Reference Tables + 59 Instance Tables + 122 Stored Procedures + 59 Direct-Queried Tables.

## 1. Certification Tables (9)
`Module`, `Content`, `Division`, `Farm`, `FarmContent`, `Shard`, `ServerMachine`, `ServerBody`, `ServerCord`.

## 2. Shard Reference Tables (114)

| # | Table Name | Database | Category |
|---:|---|---|---|
| 1 | `_REFREGION` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 2 | `_REFLEVEL` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 3 | `_REFCLIMATE` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 4 | `_REFREGIONBINDASSOCSERVER` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 5 | `_REFCHARGEN` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 6 | `_REFOBJCOMMON` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 7 | `_REFOBJITEM` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 8 | `_REFOBJCHAR` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 9 | `_REFOBJSTRUCT` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 10 | `_REFOBJCHAREXTRASKILL` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 11 | `_REFSKILL` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 12 | `_REFSKILLMASTERY` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 13 | `_REFMAGICOPT` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 14 | `_REFMAGICOPTASSIGN` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 15 | `_REFMAGICOPTGROUP` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 16 | `_REFSETITEMGROUP` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 17 | `_REFABILITYBYITEMOPTLEVEL` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 18 | `_REFMAGICOPTBYITEMOPTLEVEL` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 19 | `_REFSKILLBYITEMOPTLEVEL` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 20 | `_REFALCHEMYMERIT` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 21 | `_REFHWANLEVEL` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 22 | `_REFTELEPORT` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 23 | `_REFTELELINK` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 24 | `_REFOPTIONALTELEPORT` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 25 | `_REFEVENTZONE` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 26 | `_REFEVENT` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 27 | `_REFCHARDEFAULT_QUEST` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 28 | `_REFQUEST` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 29 | `_RefQuestReward` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 30 | `_RefQuestRewardItems` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 31 | `_RefEventReward` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 32 | `_RefEventRewardItems` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 33 | `_REFGAME_WORLD` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 34 | `_REFGAMEWORLDNPC` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 35 | `_REFGAME_WORLD_CONFIG` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 36 | `_REFINSTANCE_WORLD_REGION` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 37 | `_REFINSTANCE_WORLD_START_POS` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 38 | `_REFSHARDCONTENTCONFIG` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 39 | `_RefUIString_Mt` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 40 | `_RefServerEvent` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 41 | `_RefServerEventReward` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 42 | `_RefServerEventReward_ExpUPForPlayers` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 43 | `_RefServerEventReward_SpawnMonster` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 44 | `_RefRentItem` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 45 | `_RefCollectionBook_Theme` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 46 | `_RefCollectionBook_Item` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 47 | `_REFGACHACODE` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 48 | `_REFGACHAITEMSET` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 49 | `_REFGACHANPCMAP` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 50 | `_REFSHOPOBJECT` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 51 | `_REFSHOPTABGROUP` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 52 | `_REFSHOPGROUP` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 53 | `_REFMAPPINGSHOPGROUP` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 54 | `_REFTREATITEMOFSHOP` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 55 | `_REFACCESSPERMISSIONOFSHOP` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 56 | `_REFREWARDPOLICYTOSELLPACKAGEITEM` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 57 | `_REFREWARDPOLICYTOBUYSCRAPITEM` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 58 | `_REFCONDITIONTOSELLPACKAGEITEM` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 59 | `_REFCONDITIONTOBUYSCRAPITEM` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 60 | `_REFREWARDPOLICYTOSELLSCRAPITEM` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 61 | `_REFCONDITIONTOSELLSCRAPITEM` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 62 | `_REFPRICEPOLICYOFITEM` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 63 | `_REFPACKAGEITEM` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 64 | `_REFSCRAPOFPACKAGEITEM` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 65 | `_REFMAPPINGSHOPWITHTAB` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 66 | `_REFSHOPGOODS` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 67 | `_REFSHOPTAB` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 68 | `_REFSHOP` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 69 | `_REFSHOPITEMSTOCKPERIOD` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 70 | `_REFMONSTER_ASSIGNEDITEMDROP` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 71 | `_REFCUSTOMIZINGRESERVEDITEMDROPFORMONSTER` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 72 | `_REFMONSTER_ASSIGNEDITEMRNDDROP` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 73 | `_REFDROPITEMGROUP` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 74 | `_REFDROPGOLD` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 75 | `_REFDROPOPTLVLSEL` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 76 | `_REFDROPCLASSSEL_EQUIP` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 77 | `_REFDROPCLASSSEL_RAREEQUIP` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 78 | `_REFDROPCLASSSEL_RECOVER` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 79 | `_REFDROPCLASSSEL_CURE` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 80 | `_REFDROPCLASSSEL_AMMO` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 81 | `_REFDROPCLASSSEL_SCROLL` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 82 | `_REFDROPCLASSSEL_REINFORCE` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 83 | `_REFDROPCLASSSEL_ALCHEMY_TABLET` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 84 | `_REFDROPCLASSSEL_ALCHEMY_MAGICSTONE` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 85 | `_REFDROPCLASSSEL_ALCHEMY_ATTRSTONE` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 86 | `_REFDROPITEMASSIGN` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 87 | `_REFSIEGEFORTRESS` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 88 | `_REFSIEGEFORTRESSGUARD` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 89 | `_REFSIEGEFORTRESSITEMFORGE` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 90 | `_REFSIEGEFORTRESSBATTLERANK` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 91 | `_REFSIEGESTRUCTUPGRADE` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 92 | `_REFSIEGELVLSUMMONMONSTER` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 93 | `_REFSIEGEFORTRESSREWARDS` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 94 | `_REFSIEGEBLESSBUFF` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 95 | `_REFSIEGEDUNGEON` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 96 | `_REFSIEGEQUEST` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 97 | `_REFSIEGEQUESTREWARD` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 98 | `_RefGameWorldBindTriggerCategory` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 99 | `_RefTriggerCategory` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 100 | `_RefTriggerCategoryBindTrigger` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 101 | `_RefTrigger` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 102 | `_RefTriggerVariable` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 103 | `_RefTriggerBindEvent` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 104 | `_RefTriggerBindCondition` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 105 | `_RefTriggerBindAction` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 106 | `_RefTriggerCommon` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 107 | `_RefTriggerEvent` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 108 | `_RefTriggerCondition` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 109 | `_RefTriggerAction` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 110 | `_RefTriggerConditionParam` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 111 | `_RefTriggerActionParam` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 112 | `_RefGameWorldBindGameWorldGroup` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 113 | `_RefGameWorldGroup` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |
| 114 | `_RefGameWorldGroup_Config` | `SRO_VT_SHARD` | Reference (`RefRecords.cpp`) |

## 3. Shard Runtime Instance Tables (59)

| # | Table Name | Database | Category |
|---:|---|---|---|
| 1 | `_USER` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 2 | `_CHAR` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 3 | `_CHARCOS` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 4 | `_STRUCT` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 5 | `_DUMMY` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 6 | `_EVENTDAEMON` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 7 | `_INVENTORY` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 8 | `_INVENTORYFORAVATAR` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 9 | `_INVENTORYFORLINKEDSTORAGE` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 10 | `_CHEST` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 11 | `_INVCOS` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 12 | `_GUILDCHEST` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 13 | `_ITEMQUOTATION` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 14 | `_CHARSKILL` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 15 | `_CHARSKILLMASTERY` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 16 | `_CHARQUEST` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 17 | `_STATICAVATAR` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 18 | `_CharInstanceWorldData` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 19 | `_CharTrijob` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 20 | `_CharTrijobSafeTrade` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 21 | `_ClientConfig` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 22 | `_BlockedWhisperers` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 23 | `_DELETEDCHAR` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 24 | `_CharCollectionBook` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 25 | `_AssociationReputation` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 26 | `_ChestInfo` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 27 | `_BindingOptionWithItem` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 28 | `_RentItemInfo` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 29 | `_ITEMS` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 30 | `_TIMEDJOB` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 31 | `_TIMEDJOBFORPET` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 32 | `_GUILD` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 33 | `_GUILDMEMBER` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 34 | `_ALLIEDCLANS` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 35 | `_GUILDWAR` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 36 | `_GPHistory` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 37 | `_Friend` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 38 | `_Memo` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 39 | `_TRAININGCAMP` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 40 | `_TRAININGCAMPMEMBER` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 41 | `_TRAININGCAMPHONORRANK` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 42 | `_TRAININGCAMPBUFFSTATUS` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 43 | `_SiegeFortress` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 44 | `_SiegeFortressObject` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 45 | `_SIEGEFORTRESSSTRUCT` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 46 | `_SiegeFortressItemForge` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 47 | `_SiegeFortressRequest` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 48 | `_SiegeFortressBattleRecord` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 49 | `_SiegeFortressStoneState` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 50 | `_OpenMarket` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 51 | `_FleaMarketNetwork` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 52 | `_ShopItemStockQuantity` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 53 | `_ServerEvent` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 54 | `_ServerEventReward` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 55 | `_LOGEVENTCHAR` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 56 | `_LOGEVENTITEM` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 57 | `_LOGEVENTSIEGEFORTRESS` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 58 | `_LOGSERVEREVENT` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |
| 59 | `_LogSchedule` | `SRO_VT_SHARD` | Runtime Instance (`InstanceRecords.cpp`) |

## 4. Source-Referenced Stored Procedures (122)

- `_ADDLOGCHAR`
- `_ADDLOGITEM`
- `_ADDLOGSIEGEFORTRESS`
- `_AddArticleData`
- `_AddCollectionBook_Item`
- `_AddCurrentUserCount`
- `_AddFlagEventParticipant`
- `_AddGPHistory`
- `_AddLogChar`
- `_AddLogSchedule`
- `_AddLogServerEvent`
- `_AddLoginHistory`
- `_AddTimedJob`
- `_AddTrijobReward`
- `_AddUser`
- `_CASHITEM_STATISTIC`
- `_CertifyTB_User`
- `_CertifyTB_User_Portal`
- `_CertifyUser`
- `_CertifyUser_For_SMC`
- `_CertifyUser_SU`
- `_CheckCharName`
- `_DeleteArticleData`
- `_DeleteOldTrijobData`
- `_DeleteUser`
- `_EditCharPK`
- `_EditCharStat`
- `_EditGuildStat`
- `_EditUser`
- `_ForceDeleteCharacter`
- `_GET_GUILD_GOLD`
- `_GET_USER_GOLD`
- `_GUILD_REFRESHMEMBERSTATUS`
- `_GameWorldInitialize`
- `_GetArticleData`
- `_GetAvatarInventoryItem`
- `_GetAvatarInventoryItemBySerial`
- `_GetChestItem`
- `_GetChestItemBySerial`
- `_GetConcurrentUserLog`
- `_GetGuildChestItem`
- `_GetGuildChestItemBySerial`
- `_GetInventoryItem`
- `_GetInventoryItemBySerial`
- `_GetNPCPosByCodename`
- `_GetOldTrijobData`
- `_GetSMLog`
- `_GetSilkHistory`
- `_GetUserInfo`
- `_GetUserJID`
- `_GetUserSecurityGroup`
- `_IPStatistics`
- `_InsertEndQuestinCharByName`
- `_InsertQuestinCharByName`
- `_InsertSchedule`
- `_InsertSchedule_AllShard`
- `_ManageShardCharName`
- `_Memo_Delete`
- `_ModifyCharPos`
- `_OPEN_MARKET_STATISTIC`
- `_QueryActivePunishmet`
- `_QueryBlockGuide`
- `_QueryCharName`
- `_QueryCharOwnedUser`
- `_QueryOldTrijobInfo`
- `_QueryStatics_CharLastLogout`
- `_QueryStatics_GoldAmount`
- `_QueryStatics_GoldAmount_Level`
- `_QueryStatics_Guild`
- `_QueryStatics_LevelDistribution`
- `_QueryStatics_UserGoldRanking`
- `_QueryUser`
- `_QueryUserByUserID`
- `_Query_Statistics_RentItem`
- `_RegisterAutomatedPunishment`
- `_RegisterPunishment`
- `_RemoveQuestByCharName`
- `_RenameCharNameByID`
- `_RenameGuildName`
- `_ResetQuestByCharName`
- `_SMC_ADD_ITEM`
- `_SMC_DEL_ITEM`
- `_SMC_DEL_TRAINING_CAMP`
- `_SMC_DEL_TRAINING_CAMP_MEMBER`
- `_SMC_DEL_TimedJob`
- `_SMC_EDIT_GUILDGOLD`
- `_SMC_EDIT_GUILDNICK`
- `_SMC_EDIT_ITEM`
- `_SMC_EDIT_TRAINING_CAMP`
- `_SMC_EDIT_TRAINING_CAMP_MEMBER`
- `_SMC_EDIT_TRIJOB`
- `_SMC_EDIT_TRIJOBNICK`
- `_SMC_EDIT_USERGOLD`
- `_SMC_GOLD_INCREMENT_BY_TRADE`
- `_SMC_UPDATE_COLLECTION_BOOK`
- `_STRG_ADD_ALCHEMYSTONE`
- `_STRG_ADD_EQUIP_NORMAL`
- `_STRG_ADD_EXPENDABLE`
- `_STRG_ADD_ITEM_MAGIC`
- `_STRG_ADD_LINKED_STORAGE`
- `_STRG_ADD_PACKAGEITEM`
- `_STRG_ADD_PACKAGEITEM_WITH_STOCKQUANTITY`
- `_STRG_ADD_SPECIALTY`
- `_STRG_BUY_CASHITEM_EQUIP_NORMAL`
- `_STRG_BUY_CASHITEM_EXP`
- `_STRG_RESTORE_SOLDITEM_ALCHEMYSTONE`
- `_STRG_RESTORE_SOLDITEM_EQUIP_NORMAL`
- `_STRG_RESTORE_SOLDITEM_EXPENDABLE`
- `_STRG_RESTORE_SOLDITEM_ITEM_MAGIC`
- `_STRG_RESTORE_SOLDITEM_SPECIALTY`
- `_STRG_SPLIT_ITEM`
- `_SiegeFortressCollectForgedItem`
- `_SiegeFortressStatusUpdateForWeb`
- `_SomeProc`
- `_TRAINING_CAMP_REFRESHMEMBERSTATUS`
- `_TrainingCampRanking`
- `_UpdateArticleData`
- `_UpdateAssociationReputation`
- `_UpdatePunishment`
- `_ViewContentUser`
- `_quest_manage`
- `_skill_manage`

## 5. Direct-Queried SQL Tables & Views

- `SK_SilkChange_BY_Web`
- `SK_gamebang_ip`
- `TB_USER`
- `TB_User`
- `_Binding`
- `_BindingOpt`
- `_BindingOptionWi`
- `_CHAR`
- `_CHARCOS`
- `_CHEST`
- `_Char`
- `_CharCOS`
- `_CharCollectionBook`
- `_CharTrijob`
- `_Chest`
- `_DeletedChar`
- `_GPHistory`
- `_GUILDCHEST`
- `_Guild`
- `_GuildChest`
- `_INVCOS`
- `_INVENTORY`
- `_INVENTORYFORAVATAR`
- `_INVENTORYFORLINKEDSTORAGE`
- `_ITEMS`
- `_InvCOS`
- `_Inventory`
- `_InventoryForAvatar`
- `_LogSchedule`
- `_LogServerEvent`
- `_ModuleVersion`
- `_ModuleVersionFile`
- `_Notice`
- `_OpenMarket`
- `_PrivilegedIP`
- `_Punishment`
- `_RefScheduleDefine`
- `_RentItemIn`
- `_RentItemInfo`
- `_Schedule`
- `_SecurityDescription`
- `_SecurityDescriptionGroup`
- `_SecurityDescriptionGroupAssign`
- `_Shard`
- `_ShardService`
- `_SiegeFortress`
- `_SiegeFortressBattleRecord`
- `_SiegeFortressItemForge`
- `_SiegeFortressObject`
- `_SiegeFortressStoneState`
- `_SiegeFortressStruct`
- `_TrijobRewards`
- `_User`
- `_WriteOutResetPlayTime`
- `_char`
- `_guild`
- `_guildmember`
- `_timedjob`
- `sr_member1`

---

## 6. Commercial vSRO 1.188 Backup Reconciliation (`inventory/live_db_audit.json`)

Direct 8 KB page-level catalog extraction across the 4 real SQL Server 2022 (`MSSQL16.VSRO_TESTIN`) `.bak` databases confirms **100% presence** of every C++ reference/instance/certification/account/log table and exposes the full live object inventory:

| Database | Total Tables (`Game` + `dtproperties`) | Total Procs (`Game` + `dt_*`) | Views | Triggers | Scalar Functions | Foreign Keys | Total Rows |
|---|---:|---:|---:|---:|---:|---:|---:|
| `SRO_CERTIFICATION` | 9 (`9` + `0`) | 0 (`0` + `0`) | 0 | 0 | 0 | 15 | 90 |
| `SRO_VT_ACCOUNT` | 50 (`49` + `1`) | 97 (`66` + `31`) | 1 (`VIEW1`) | 1 (`trgPaygate_Trans_Log` on `tb_paygate_trans`) | 8 | 0 | 59,788 |
| `SRO_VT_SHARD` | 210 (`209` + `1`) | 383 (`352` + `31`) | 1 (`TimItemOnChar`) | 0 | 9 | 101 | 194,447 |
| `SRO_VT_LOG` | 7 (`6` + `1`) | 46 (`15` + `31`) | 0 | 0 | 0 | 0 | 0 |
| **Total** | **276 (`273` + `3`)** | **526 (`433` + `93`)** | **2** | **1** | **17** | **116** | **254,325** |

### Top Populated Tables Verified in the Real vSRO 1.188 Backups
- **`SRO_VT_ACCOUNT`:** `_ModuleVersionFile` (`59,319` rows), `_ModuleVersion` (`166`), `_SecurityDescriptionGroupAssign` (`94`), `_SMCLog` (`67`), `TB_Ref_ItemName` (`67`), `_SecurityDescription` (`35`), `_ShardCurrentUser` (`17`), `_SecurityDescriptionGroup` (`8`), `SK_SilkGoods` (`5`), `_PrivilegedIP` (`2`).
- **`SRO_VT_SHARD`:** `_RefObjCommon` (`35,818` rows, 58 cols), `_RefSkill` (`33,787`, 118 cols), `_RefObjItem` (`21,332`, 105 cols), `Tab_RefNest` (`16,563`, 17 cols), `_RefObjChar` (`14,405`, 81 cols), `_RefSiegeFortressGuard` (`11,200`, 3 cols), `_RefDropItemAssign` (`8,966`, 6 cols), `_RefInstance_World_Region` (`4,754`, 2 cols), `_RefGachaItemSet` (`3,888`, 15 cols), `_RefTriggerActionParam` (`3,243`, 6 cols), `_RefPricePolicyOfItem` (`3,113`, 14 cols), `_RefShopGoods` (`2,874`, 13 cols), `_Log_SEEK_N_DESTROY_ITEM_FAST` (`2,503`, 8 cols), `_RefRegion` (`2,462`, 21 cols), `_RefTriggerAction` (`2,219`, 5 cols).
- **`SRO_VT_LOG` (`6` game tables):** `_LogCashItem`, `_LogEventChar`, `_LogEventItem`, `_LogEventSiegeFortress`, `_LogSchedule`, `_LogServerEvent` (all `0` rows in clean backup; paired with `15` log/reporting stored procedures).
- **Views, Triggers & Functions Not Referenced by C++:**
  - `SRO_VT_ACCOUNT.dbo.VIEW1` (2008-03-23 VDC-Net2E silk package sales summary), `trgPaygate_Trans_Log` (`FOR INSERT` trigger on `tb_paygate_trans` updating `tb_partnerInfo.balance`), and 8 helper functions (`checkAuthUserPass`, `checkAuthUserPass1`, `getSilkGift`, `getSilkOwn`, `getSilkPoint`, `getUserJID`, `make_ip`, `split_ip`), plus VTC/VDC-Net2E billing procedures (`CGI_VTCWebPurchaseSilk`, `CGI_SubtractSilk_VAS`, `CGI_WebPurchaseSilk`, `CGI_WebGetTotalSilk`, `CGI_WebRefundSilk`, `pg_*`, `usp_*`).
  - `SRO_VT_SHARD.dbo.TimItemOnChar` (Vietnamese operator inventory inspection view), 9 helper functions (`CalcWithdrwaGold_Skill_n_Mastery`, `FN_*FromString`), `SP_*Ref*` spawn-tool procedures, and operator utilities (`InitializeShardDB`, `DeleteDuplicatedItem`, `Find_Charname`, `Find_ItemChest`, `ItemOnChar_TNET`, `TimItemChest_TNET`, `CompansateItemSellingPriceByRefItemID`).

See `inventory/live_db_audit.json` for exact per-column SQL data types, nullability, identity flags, defaults, indexes, and foreign keys for all **276 tables** and all **526 stored procedures**.


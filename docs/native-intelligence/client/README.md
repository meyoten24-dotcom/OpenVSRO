# Native Client Subsystems & Data Readers Index

- **Verified Client UI Classes**: `423` (see `../15-CLIENT-UI-ARCHITECTURE.md`)
- **Verified PK2 / Data Readers**: `53` (see `../16-CLIENT-RESOURCE-SYSTEM.md`)
- **Verified Commercial vSRO 1.188 PK2 Audit (`BLK-04` RESOLVED)**: `86,657` files (`3.63 GiB`) across `Media.pk2` (`19,499`), `Data.pk2` (`49,467`), `Map.pk2` (`14,354`), `Music.pk2` (`45`), `Particles.pk2` (`3,292`); `SV.T = 188`; `247` `resinfo/*.txt` UI files (`3,740` widgets; `209/220` classes matched in `SilkroadOnline/Client/client/*.h`); `155` `textdata/*.txt` tables; `22` `config/define.txt` flags; `47` `config/command.txt` commands (`../inventory/pk2_client_audit.json`).
- **Primary Client Source Directory**: `SilkroadOnline/Client/client/` (`client.exe` + `Landscape`, `Launcher`, `Replacer`)

## Verified Client Data Readers (Sampled & Indexed)

| # | Reader Class / Source |
|---|---|
| 1 | `{"file": "ActionWndData.h", "classes": ["SActionWndRecord", "CStringProcessW", "STRING_SEPARATORS_W", "CActionWndData"], "resources": []}` |
| 2 | `{"file": "CCharacterData.h", "classes": ["CStringProcessW", "STRING_SEPARATORS_W", "SCharacterRecord", "CCharacterData"], "resources": []}` |
| 3 | `{"file": "CItemData.h", "classes": ["CStringProcessW", "STRING_SEPARATORS_W", "SItemReferenceEntry", "SItemRecord", "CItemData"], "resources": []}` |
| 4 | `{"file": "CRefAccessPermissionOfShop.h", "classes": ["SRefAccessPermissionOfShop", "CStringProcessW", "STRING_SEPARATORS_W", "CRefAccessPermissionOfShop"], "resources": []}` |
| 5 | `{"file": "CRefConditionToBuyScrapItem.h", "classes": ["SRefConditionToBuyScrapItem", "CStringProcessW", "STRING_SEPARATORS_W", "CRefConditionToBuyScrapItem"], "resources": []}` |
| 6 | `{"file": "CRefConditionToSellPackageItem.h", "classes": ["SRefConditionToSellPackageItem", "CStringProcessW", "STRING_SEPARATORS_W", "CRefConditionToSellPackageItem"], "resources": []}` |
| 7 | `{"file": "CRefConditionToSellScrapItem.h", "classes": ["SRefConditionToSellScrapItem", "CStringProcessW", "STRING_SEPARATORS_W", "CRefConditionToSellScrapItem"], "resources": []}` |
| 8 | `{"file": "CRefMappingShopGroup.h", "classes": ["CStringProcessW", "STRING_SEPARATORS_W", "CRefMappingShopGroup"], "resources": []}` |
| 9 | `{"file": "CRefMappingShopWithTabData.h", "classes": ["SRefMappingShopWithTabData", "CStringProcessW", "STRING_SEPARATORS_W", "CRefMappingShopWithTabData"], "resources": []}` |
| 10 | `{"file": "CRefPackageItemData.h", "classes": ["CRefScrapOfPackageItemData", "CRefPricePolicyOfItem", "CStringProcessW", "STRING_SEPARATORS_W", "SRefPackageItemData"], "resources": []}` |
| 11 | `{"file": "CRefPricePolicyOfItem.h", "classes": ["SRefPricePolicyOfItem", "CStringProcessW", "STRING_SEPARATORS_W", "CRefPricePolicyOfItem"], "resources": []}` |
| 12 | `{"file": "CRefRewardPolicyToBuyScrapItem.h", "classes": ["SRefRewardPolicyToBuyScrapItem", "CStringProcessW", "STRING_SEPARATORS_W", "CRefRewardPolicyToBuyScrapItem"], "resources": []}` |
| 13 | `{"file": "CRefRewardPolicyToSellPackageItem.h", "classes": ["SRefRewardPolicyToSellPackageItem", "CStringProcessW", "STRING_SEPARATORS_W", "CRefRewardPolicyToSellPackageItem"], "resources": []}` |
| 14 | `{"file": "CRefRewardPolicyToSellScrapItem.h", "classes": ["SRefRewardPolicyToSellScrapItem", "CStringProcessW", "STRING_SEPARATORS_W", "CRefRewardPolicyToSellScrapItem"], "resources": []}` |
| 15 | `{"file": "CRefScrapOfPackageItemData.h", "classes": ["SRefScrapOfPackageItemData", "CStringProcessW", "STRING_SEPARATORS_W", "CRefScrapOfPackageItemData"], "resources": []}` |
| 16 | `{"file": "CRefShopGoodsData.h", "classes": ["CSOPackageItem", "CStringProcessW", "STRING_SEPARATORS_W", "SRefShopGoodsData", "CRefShopGoodsData"], "resources": []}` |
| 17 | `{"file": "CRefShopGroupData.h", "classes": ["CRefShopdata", "CStringProcessW", "STRING_SEPARATORS_W", "CRefShopGroupData"], "resources": []}` |
| 18 | `{"file": "CRefShopTabData.h", "classes": ["CSOPackageItem", "SRefShopTabData", "CStringProcessW", "STRING_SEPARATORS_W", "CRefPackageItemData"], "resources": []}` |
| 19 | `{"file": "CRefShopTabGroupData.h", "classes": ["CRefShopTabData", "SRefShopTabGroupData", "CStringProcessW", "STRING_SEPARATORS_W", "CRefShopTabGroupData"], "resources": []}` |
| 20 | `{"file": "CRefShopdata.h", "classes": ["CRefShopTabGroupData", "CStringProcessW", "STRING_SEPARATORS_W", "SRefShopData", "CRefShopdata"], "resources": []}` |
| 21 | `{"file": "CRefTreatItemOfShop.h", "classes": ["SRefTreatItemOfShop", "CStringProcessW", "STRING_SEPARATORS_W", "CRefTreatItemOfShop"], "resources": []}` |
| 22 | `{"file": "CShopItemData.h", "classes": ["CSOItem", "CStringProcessW", "STRING_SEPARATORS_W", "SShopItemData", "CShopItemData"], "resources": []}` |
| 23 | `{"file": "CShopItemStockPeriod.h", "classes": ["SShopItemStockPeriod", "tm", "tm", "CStringProcessW", "STRING_SEPARATORS_W"], "resources": []}` |
| 24 | `{"file": "CShopItemStockQuantity.h", "classes": ["SShopItemStockQuantity", "CStringProcessW", "STRING_SEPARATORS_W", "CShopItemStockQuantity"], "resources": []}` |
| 25 | `{"file": "CSkillData.h", "classes": ["CStringProcessW", "STRING_SEPARATORS_W", "SSkillTooltipInfo", "SSkillRecord", "SSkillParamPointers"], "resources": []}` |
| 26 | `{"file": "CTeleportBuilding.h", "classes": ["CStringProcessW", "STRING_SEPARATORS_W", "STeleportBuildingRecord", "CTeleportBuilding"], "resources": []}` |
| 27 | `{"file": "DropGoldData.h", "classes": ["SDropGoldRecord", "CStringProcessW", "STRING_SEPARATORS_W", "CDropGoldData"], "resources": []}` |
| 28 | `{"file": "EventData.h", "classes": ["CStringProcessW", "STRING_SEPARATORS_W", "SEventData"], "resources": []}` |
| 29 | `{"file": "GameGuideData.h", "classes": ["SGameGuideRecord", "CStringProcessW", "STRING_SEPARATORS_W", "CGameGuideData"], "resources": []}` |
| 30 | `{"file": "GameWorldConfigData.h", "classes": ["CStringProcessW", "STRING_SEPARATORS_W", "SGameWorldConfigData"], "resources": []}` |
| 31 | `{"file": "GameWorldData.h", "classes": ["CStringProcessW", "STRING_SEPARATORS_W", "SGameWorldData"], "resources": []}` |
| 32 | `{"file": "GhachaNpcData.h", "classes": ["CStringProcessW", "STRING_SEPARATORS_W", "CGhachaNpcData"], "resources": []}` |
| 33 | `{"file": "LevelData.h", "classes": ["SLevelRecord", "CStringProcessW", "STRING_SEPARATORS_W", "CLevelData"], "resources": []}` |
| 34 | `{"file": "LevelGoldData.h", "classes": ["SLevelGoldRecord", "CStringProcessW", "STRING_SEPARATORS_W", "CLevelGoldData"], "resources": []}` |
| 35 | `{"file": "MagicOptionData.h", "classes": ["SMagicOptionRecord", "CStringProcessW", "STRING_SEPARATORS_W", "CMagicOptionData"], "resources": []}` |
| 36 | `{"file": "MallItemMenuListData.h", "classes": ["SMallItemMenuListRecord", "CStringProcessW", "STRING_SEPARATORS_W", "CMallItemMenuListData"], "resources": []}` |
| 37 | `{"file": "MasteryData.h", "classes": ["SMasteryRecord", "CStringProcessW", "STRING_SEPARATORS_W", "CMasteryData"], "resources": []}` |
| 38 | `{"file": "MessageTipData.h", "classes": ["SMessageTipRecord", "CStringProcess", "STRING_SEPARATORS", "CMessageTipData"], "resources": []}` |
| 39 | `{"file": "NPCChatData.h", "classes": ["SNPCChatRecord", "CStringProcessW", "STRING_SEPARATORS_W", "CNPCChatData"], "resources": []}` |
| 40 | `{"file": "NPCPosData.h", "classes": ["CStringProcessW", "STRING_SEPARATORS_W", "CNPCPosData"], "resources": []}` |
| 41 | `{"file": "RefShopLookups.h", "classes": ["CQuestData", "CWorldMapGuideDataManager", "STeleportBuildingRecord", "STypeID", "SEventZoneRecord"], "resources": []}` |
| 42 | `{"file": "SItemExtraData.h", "classes": ["SItemExtraData"], "resources": []}` |
| 43 | `{"file": "SNpcCustomizationRecord.h", "classes": ["CStringProcessW", "STRING_SEPARATORS_W", "SNpcCustomizationRecord"], "resources": []}` |
| 44 | `{"file": "SObjectDefinition.h", "classes": ["CStringProcessW", "STRING_SEPARATORS_W", "SObjectDefinition"], "resources": []}` |
| 45 | `{"file": "SPackagePaymentData.h", "classes": ["SPackagePaymentData"], "resources": []}` |
| 46 | `{"file": "SSkillTooltipInfo.h", "classes": ["SSkillTooltipInfo"], "resources": []}` |
| 47 | `{"file": "SSkillTooltipRow.h", "classes": ["SSkillTooltipRow"], "resources": []}` |
| 48 | `{"file": "ShopGroupData.h", "classes": ["SShopGroupRecord", "CStringProcessW", "STRING_SEPARATORS_W", "CShopGroupData"], "resources": []}` |
| 49 | `{"file": "ShopTabData.h", "classes": ["SShopTabRecord", "CStringProcessW", "STRING_SEPARATORS_W", "CShopTabData"], "resources": []}` |
| 50 | `{"file": "SkillGroupData.h", "classes": ["SSkillGroupRecord", "CStringProcessW", "STRING_SEPARATORS_W", "CSkillGroupData"], "resources": []}` |
| 51 | `{"file": "SpecialItemSet.h", "classes": [], "resources": []}` |
| 52 | `{"file": "StallNetworkData.h", "classes": ["CStringProcessW", "STRING_SEPARATORS_W", "CStallNetworkData"], "resources": []}` |
| 53 | `{"file": "TeleportData.h", "classes": ["STeleportRecord", "CStringProcessW", "STRING_SEPARATORS_W", "CTeleportData"], "resources": []}` |

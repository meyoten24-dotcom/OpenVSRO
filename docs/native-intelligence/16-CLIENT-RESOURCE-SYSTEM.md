# 16 — Native Client Resource & PK2 Data Table System

**PK2 VFS:** `GFXFileManager.dll` (`IFileManager`, `CPFileManager`, `CJArchiveFm`, Blowfish key `"169841"`, container version `0x01000002`, header signature `"JoyMax File Manager!\n"`) mounts `Media.pk2`, `Data.pk2`, `Map.pk2`, `Music.pk2`, and `Particles.pk2`.

---

## 1. Live Commercial vSRO 1.188 PK2 Archive Audit (Verified via Native `CBlowFish`)

All 5 commercial client `.pk2` containers from `VSRO_Client.rar` were decrypted and audited end-to-end using OpenVSRO's own `JMX_Library/gfx/GFXFileManager/CBlowFish.cpp` (`key = "169841"`) and `JMX_Library/BSNet/security/BlowFish.cpp` (for `SV.T`, `key = "SILKROADVERSION"`). Full machine-readable dataset: `inventory/pk2_client_audit.json`.

### 1.1 Root Client Identity & Bootstrap Metadata (`Media.pk2`)
- **`SV.T`** (decrypted via BSNet `CBlowFish`, 8-byte key `"SILKROADVERSION"`): **`188`** (vSRO 1.188)
- **`Type.txt`**: `Language = "English"`, `Country = "Vietnam"`, `GameType = "Silkroad_TestIn"`
- **`DIVISIONINFO.TXT`**: `Locale = 22` (Vietnam/vSRO), 1 division `"DIV01"` → Gateway `192.168.1.121`
- **`GATEPORT.TXT`**: `15779`

### 1.2 Complete 5-Archive Inventory (`86,657` Files / `3.63 GiB` Decrypted Payload)

| Archive | Disk Size | Version / Cipher | Directories | Files | Payload Size | Primary Contents |
|---|---:|---|---:|---:|---:|---|
| **`Media.pk2`** | `732,082,176 B` (699 MiB) | `0x01000002` / Blowfish | `133` | `19,499` | `701,211,804 B` | `interface/` (`7,785`), `minimap/` (`4,482`), `minimap_d/` (`2,120`), `icon/` (`4,067`), `icon64/` (`425`), `resinfo/` (`247` UI layouts), `server_dep/` (`161` tables/events), `res_ui/` (`42` `.2dt`), `script/` (`20`), `config/` (`7`), `fonts/` (`6`) |
| **`Data.pk2`** | `2,136,580,096 B` (2.0 GiB) | `0x01000002` / Blowfish | `1,993` | `49,467` | `2,126,129,628 B` | `prim/` (`38,610` `.bms`/`.bmt`/`.ban`/`.bsk`/`.ddj`/`.wav`), `res/` (`5,554` `.bsr`), `navmesh/` (`5,063` including `5,040` `.nvm`), `shader/` (`73` `.vsh`/`.psh`/`.c`), `compound/` (`68` `.cpd`), `water/` (`30`), `dungeon/` (`22` `.dof`) |
| **`Map.pk2`** | `929,021,952 B` (886 MiB) | `0x01000002` / Blowfish | `89` | `14,354` | `925,876,557 B` | Region folders (`0..127` terrain/object `.o2`/`.m`/`.t` chunks) + root `mapinfo.mfo`, `environment.ifo`, `tile2d.ifo`, `tile3d.ifo`, `object.ifo`, `objectstring.ifo`, `config.ifo`, `camera_path.txt` |
| **`Music.pk2`** | `62,140,416 B` (60 MiB) | `0x01000002` / Blowfish | `0` | `45` | `60,069,905 B` | `45` `.ogg` Vorbis BGM tracks (root) |
| **`Particles.pk2`** | `81,129,472 B` (78 MiB) | `0x01000002` / Blowfish | `26` | `3,292` | `80,134,573 B` | `2,086` `.efp` particle scripts, `868` `.ddj` textures, `233` `.bms` meshes, `102` `.ban` animations (`skill/`, `monster/`, `system/`, `dun/`, `map/`, `battle/`, `hiteffect/`) |
| **TOTAL** | **`3,940,954,112 B`** | **Blowfish `"169841"`** | **`2,241`** | **`86,657`** | **`3,893,422,467 B`** | **100% decrypted & reconciled** |

### 1.3 Verified `Media.pk2/server_dep/silkroad/textdata/` Data Table Counts (`155` Files)

| Table Group | Files | Active Rows | Format |
|---|---:|---:|---|
| `characterdata_*.txt` (`5000..45000`) | 9 | `13,713` | UTF-16LE TSV (`_RefObjCommon` + `_RefObjChar`) |
| `itemdata_*.txt` (`5000..45000`) | 9 | `11,923` | UTF-16LE TSV (`_RefObjCommon` + `_RefObjItem`) |
| `skilldata_*.txt` (`5000..35000` + `*enc.txt`) | 15 | `663,749` | UTF-16LE TSV + encrypted mirrors (`_RefSkill`) |
| `skilleffect.txt` / `skillgroup.txt` / `skillmasterydata.txt` | 3 | `8,684` / `107` / `22` | UTF-16LE TSV |
| `leveldata.txt` | 1 | `139` (`Lv 2..140`) | UTF-16LE TSV (`_RefLevel`) |
| `magicoption.txt` | 1 | `391` | UTF-16LE TSV (`_RefMagicOpt`) |
| `questdata.txt` + `textquest_*.txt` | 4 | `712` / `24,344` | UTF-16LE TSV |
| `refshopgoods.txt` / `refshoptab*.txt` / `refpricepolicyofitem.txt` | 4 | `2,293` / `294` / `2,868` | UTF-16LE TSV (Renewal Shop system) |
| `teleportbuilding.txt` / `teleportdata.txt` / `teleportlink.txt` | 3 | `59` / `199` / `238` | UTF-16LE TSV |
| `gameworlddata.txt` / `gameworldconfigdata.txt` | 2 | `94` / `634` | UTF-16LE TSV |
| `gachaitemset.txt` / `collectionbook_*.txt` | 3 | `3,344` / `36` | UTF-16LE TSV |
| `textuisystem.txt` / `textdata_object.txt` / `textdata_equip&skill.txt` | 3 | `6,266` / `12,393` / `9,586` | UTF-16LE TSV |
| `eventzonedata.txt` / `eventdata.txt` + `event/*.txt` (6 files) | 8 | `286` / `1` | UTF-16LE TSV & event UI descriptors |

### 1.4 Verified `Media.pk2/config/` Feature Flags, Slash Commands & `resinfo/` UI Parity
- **`config/define.txt` (`22` Active Client Feature Flags)**: `WHISPER_BLOCKING_SYSTEM`, `ITEM_MALL_ADD_TABS`, `HISTORY_FOR_BUYING_SILK`, `RENEWAL_SHOP_SYSTEM`, `EUROPE_SYSTEM`, `RESTORE_SOLDITEM_INSHOP`, `APPLY_MENTOR_SYSTEM`, `APPLY_AVATAR_SYSTEM`, `IMAGE_BASED_USER_VALIDATION`, `PET_SKILL_ITEM`, `APPLY_SIEGE_FORTRESS_SYSTEM`, `AVATAR_SPECIAL_ITEM`, `APPLY_UI_4TH`, `GACHA_SECOND_VER`, `UI_UPDATE_2009_FIRST`, `APPLY_EXCHANGE_UPDATE_1TH`, `NEW_ITEMMALL`, `TRIJOB_SYSTEM_IMPROVEMENT`, `CHATTING_BLOCKING_SYSTEM`, `SIEGE_FORTRESS_SYSTEM_IMPROVEMENT_1`, `RENEWAL_NEWBIE_SUPPORT`, `ADD_HELPWND_EXTEND`.
- **`config/command.txt` (`47` Client Debug/GM Slash Commands)**: IDs `0..603` (`/PlayerCount`, `/Debug`, `/Pos`, `/time`, `/day`, `/night`, `/rain`, `/snow`, `/showme`, `/hideme`, `/uioff`, `/uion`, `/wire`, `/lod`, `/Item %d`, `/setfov %d`, `/setspeed %d`, `/equip %d`, `/makeobj %d`, `/snd %s`, etc.).
- **`resinfo/*.txt` ↔ OpenVSRO Client C++ UI Reconciliation**: `247` UI layout files declare **`3,740` widgets** across **`220` unique UI classes**, of which **`209 / 220` (`95.0%`)** match exact class names in `SilkroadOnline/Client/client/*.h` (the remaining 11 are legacy pre-renewal Guild/Letter/War layout descriptors still shipping in `resinfo/`).
- **Client C++ Resource String Cross-Check**: Of `858` unique resource path literals in `SilkroadOnline/Client/client/*.{h,cpp}`, **`810` (`94.4%`)** resolve directly inside the 5 audited `.pk2` archives (the remaining 48 are dynamic suffix fragments such as `_off.ddj`, `_on.ddj`, `_f.bsr`, and local runtime logs).

---

## 2. Complete Client Data Readers (53 Files in `SilkroadOnline/Client/client/Data/`)

| Header | Classes / Structs | Referenced Resource Files |
|---|---|---|
| `Data/ActionWndData.h` | `SActionWndRecord, CStringProcessW, STRING_SEPARATORS_W` | `` |
| `Data/CCharacterData.h` | `CStringProcessW, STRING_SEPARATORS_W, SCharacterRecord` | `` |
| `Data/CItemData.h` | `CStringProcessW, STRING_SEPARATORS_W, SItemReferenceEntry` | `` |
| `Data/CRefAccessPermissionOfShop.h` | `SRefAccessPermissionOfShop, CStringProcessW, STRING_SEPARATORS_W` | `` |
| `Data/CRefConditionToBuyScrapItem.h` | `SRefConditionToBuyScrapItem, CStringProcessW, STRING_SEPARATORS_W` | `` |
| `Data/CRefConditionToSellPackageItem.h` | `SRefConditionToSellPackageItem, CStringProcessW, STRING_SEPARATORS_W` | `` |
| `Data/CRefConditionToSellScrapItem.h` | `SRefConditionToSellScrapItem, CStringProcessW, STRING_SEPARATORS_W` | `` |
| `Data/CRefMappingShopGroup.h` | `CStringProcessW, STRING_SEPARATORS_W, CRefMappingShopGroup` | `` |
| `Data/CRefMappingShopWithTabData.h` | `SRefMappingShopWithTabData, CStringProcessW, STRING_SEPARATORS_W` | `` |
| `Data/CRefPackageItemData.h` | `CRefScrapOfPackageItemData, CRefPricePolicyOfItem, CStringProcessW` | `` |
| `Data/CRefPricePolicyOfItem.h` | `SRefPricePolicyOfItem, CStringProcessW, STRING_SEPARATORS_W` | `` |
| `Data/CRefRewardPolicyToBuyScrapItem.h` | `SRefRewardPolicyToBuyScrapItem, CStringProcessW, STRING_SEPARATORS_W` | `` |
| `Data/CRefRewardPolicyToSellPackageItem.h` | `SRefRewardPolicyToSellPackageItem, CStringProcessW, STRING_SEPARATORS_W` | `` |
| `Data/CRefRewardPolicyToSellScrapItem.h` | `SRefRewardPolicyToSellScrapItem, CStringProcessW, STRING_SEPARATORS_W` | `` |
| `Data/CRefScrapOfPackageItemData.h` | `SRefScrapOfPackageItemData, CStringProcessW, STRING_SEPARATORS_W` | `` |
| `Data/CRefShopGoodsData.h` | `CSOPackageItem, CStringProcessW, STRING_SEPARATORS_W` | `` |
| `Data/CRefShopGroupData.h` | `CRefShopdata, CStringProcessW, STRING_SEPARATORS_W` | `` |
| `Data/CRefShopTabData.h` | `CSOPackageItem, SRefShopTabData, CStringProcessW` | `` |
| `Data/CRefShopTabGroupData.h` | `CRefShopTabData, SRefShopTabGroupData, CStringProcessW` | `` |
| `Data/CRefShopdata.h` | `CRefShopTabGroupData, CStringProcessW, STRING_SEPARATORS_W` | `` |
| `Data/CRefTreatItemOfShop.h` | `SRefTreatItemOfShop, CStringProcessW, STRING_SEPARATORS_W` | `` |
| `Data/CShopItemData.h` | `CSOItem, CStringProcessW, STRING_SEPARATORS_W` | `` |
| `Data/CShopItemStockPeriod.h` | `SShopItemStockPeriod, tm, tm` | `` |
| `Data/CShopItemStockQuantity.h` | `SShopItemStockQuantity, CStringProcessW, STRING_SEPARATORS_W` | `` |
| `Data/CSkillData.h` | `CStringProcessW, STRING_SEPARATORS_W, SSkillTooltipInfo` | `` |
| `Data/CTeleportBuilding.h` | `CStringProcessW, STRING_SEPARATORS_W, STeleportBuildingRecord` | `` |
| `Data/DropGoldData.h` | `SDropGoldRecord, CStringProcessW, STRING_SEPARATORS_W` | `` |
| `Data/EventData.h` | `CStringProcessW, STRING_SEPARATORS_W, SEventData` | `` |
| `Data/GameGuideData.h` | `SGameGuideRecord, CStringProcessW, STRING_SEPARATORS_W` | `` |
| `Data/GameWorldConfigData.h` | `CStringProcessW, STRING_SEPARATORS_W, SGameWorldConfigData` | `` |
| `Data/GameWorldData.h` | `CStringProcessW, STRING_SEPARATORS_W, SGameWorldData` | `` |
| `Data/GhachaNpcData.h` | `CStringProcessW, STRING_SEPARATORS_W, CGhachaNpcData` | `` |
| `Data/LevelData.h` | `SLevelRecord, CStringProcessW, STRING_SEPARATORS_W` | `` |
| `Data/LevelGoldData.h` | `SLevelGoldRecord, CStringProcessW, STRING_SEPARATORS_W` | `` |
| `Data/MagicOptionData.h` | `SMagicOptionRecord, CStringProcessW, STRING_SEPARATORS_W` | `` |
| `Data/MallItemMenuListData.h` | `SMallItemMenuListRecord, CStringProcessW, STRING_SEPARATORS_W` | `` |
| `Data/MasteryData.h` | `SMasteryRecord, CStringProcessW, STRING_SEPARATORS_W` | `` |
| `Data/MessageTipData.h` | `SMessageTipRecord, CStringProcess, STRING_SEPARATORS` | `` |
| `Data/NPCChatData.h` | `SNPCChatRecord, CStringProcessW, STRING_SEPARATORS_W` | `` |
| `Data/NPCPosData.h` | `CStringProcessW, STRING_SEPARATORS_W, CNPCPosData` | `` |
| `Data/RefShopLookups.h` | `CQuestData, CWorldMapGuideDataManager, STeleportBuildingRecord` | `` |
| `Data/SItemExtraData.h` | `SItemExtraData` | `` |
| `Data/SNpcCustomizationRecord.h` | `CStringProcessW, STRING_SEPARATORS_W, SNpcCustomizationRecord` | `` |
| `Data/SObjectDefinition.h` | `CStringProcessW, STRING_SEPARATORS_W, SObjectDefinition` | `` |
| `Data/SPackagePaymentData.h` | `SPackagePaymentData` | `` |
| `Data/SSkillTooltipInfo.h` | `SSkillTooltipInfo` | `` |
| `Data/SSkillTooltipRow.h` | `SSkillTooltipRow` | `` |
| `Data/ShopGroupData.h` | `SShopGroupRecord, CStringProcessW, STRING_SEPARATORS_W` | `` |
| `Data/ShopTabData.h` | `SShopTabRecord, CStringProcessW, STRING_SEPARATORS_W` | `` |
| `Data/SkillGroupData.h` | `SSkillGroupRecord, CStringProcessW, STRING_SEPARATORS_W` | `` |
| `Data/SpecialItemSet.h` | `` | `` |
| `Data/StallNetworkData.h` | `CStringProcessW, STRING_SEPARATORS_W, CStallNetworkData` | `` |
| `Data/TeleportData.h` | `STeleportRecord, CStringProcessW, STRING_SEPARATORS_W` | `` |

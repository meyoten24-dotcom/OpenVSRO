# 15 — Native Client UI Architecture & Style Guide

**Evidence Basis:** Source-verified across all 423 UI classes in `SilkroadOnline/Client/client/`.

| UI Family | Class Count |
|---|---:|
| CIF* (Classic Interface) | 289 |
| CNIF* (New Interface) | 121 |
| Other CG*/CSRO* | 11 |
| CGWnd* (Base Framework) | 2 |

## Native Window Creation Pattern
1. Derive from `CIFMainFrame` or `CIFWnd` (root `CGWndBase`, `GWndBase.h`).
2. Create child controls (`CIFButton`, `CIFStatic`, `CIFEdit`, `CIFListCtrl`, `CIFSlotWithHelp`) in `OnCreate(long ln)` using `resinfo/if*.txt`.
3. Resolve strings via `CTextStringManager` (`TSM_GETTEXTPTR`).
4. Handle clicks via `WndProc` / `ON_COMMAND`, send packets via `CClientNet::SendMsg`, update UI on `CProcess::OnNetMsg`.
5. Register `.cpp` in `targets.py` (`CLIENT`) and run `python tools/gen_ide_projects.py`.

## Verified UI Classes (First 80 of 423; full JSON in `inventory/deep_extraction.json`)

| Class | Base Class(es) | Source File |
|---|---|---|
| `CGEffSound` | `public CGObj` | `SilkroadOnline/Client/client/CGEffSound.h` |
| `CGEffSoundBody` | `public CGEffSound` | `SilkroadOnline/Client/client/CGEffSoundBody.h` |
| `CGFXMainFrame` | `public CObjChild, public CMsgHandler` | `SilkroadOnline/Client/client/CGFXMainFrame.h` |
| `CGFXVideo3d` | `public CD3DApplication` | `SilkroadOnline/Client/client/CGFXVideo3d.h` |
| `CGIGInterface` | `public CGWnd` | `SilkroadOnline/Client/client/CGIGInterface.h` |
| `CGInterface` | `public CIFWnd` | `SilkroadOnline/Client/client/CGInterface.h` |
| `CGObj` | `public CObjChild` | `SilkroadOnline/Client/client/CGObj.h` |
| `CGScript` | `public CGWnd` | `SilkroadOnline/Client/client/CGScript.h` |
| `CGWeatherManager` | `public CIEntity` | `SilkroadOnline/Client/client/CGWeatherManager.h` |
| `CGWnd` | `public CGWndBase` | `SilkroadOnline/Client/client/CGWnd.h` |
| `CGWndBase` | `public CObjChild` | `SilkroadOnline/Client/client/CGWndBase.h` |
| `CGWorld` | `public CGObj` | `SilkroadOnline/Client/client/CGWorld.h` |
| `CGame` | `public CGFXMainFrame` | `SilkroadOnline/Client/client/CGame.h` |
| `CIFAction` | `public CIFWnd` | `SilkroadOnline/Client/client/CIFAction.h` |
| `CIFAlchemyBox` | `public CIFWnd` | `SilkroadOnline/Client/client/CIFAlchemyBox.h` |
| `CIFAlchemyEnchantMagic` | `public CIFWnd` | `SilkroadOnline/Client/client/CIFAlchemyEnchantMagic.h` |
| `CIFAlchemyProcess` | `public CIFWnd` | `SilkroadOnline/Client/client/CIFAlchemyProcess.h` |
| `CIFAlchemyReinforce` | `public CIFWnd` | `SilkroadOnline/Client/client/CIFAlchemyReinforce.h` |
| `CIFAllianceGuildSlot` | `public CIFBarWnd` | `SilkroadOnline/Client/client/CIFAllianceGuildSlot.h` |
| `CIFApprenticeShip` | `public CIFWnd` | `SilkroadOnline/Client/client/CIFApprenticeShip.h` |
| `CIFApprenticeShipHonorRanking` | `public CIFMainFrame` | `SilkroadOnline/Client/client/CIFApprenticeShipHonorRanking.h` |
| `CIFApprenticeShipHonorSlot` | `public CIFBarWnd` | `SilkroadOnline/Client/client/CIFApprenticeShipHonorSlot.h` |
| `CIFApprenticeShipJudge` | `public CIFMainFrame` | `SilkroadOnline/Client/client/CIFApprenticeShipJudge.h` |
| `CIFApprenticeShipSlot` | `public CIFWnd` | `SilkroadOnline/Client/client/CIFApprenticeShipSlot.h` |
| `CIFAutoPotion` | `public CIFMainFrame` | `SilkroadOnline/Client/client/CIFAutoPotion.h` |
| `CIFAutoPotionSlot` | `public CIFWnd` | `SilkroadOnline/Client/client/CIFAutoPotionSlot.h` |
| `CIFBarWnd` | `public CIFWnd` | `SilkroadOnline/Client/client/CIFBarWnd.h` |
| `CIFBlocking` | `public CIFFrame` | `SilkroadOnline/Client/client/CIFBlocking.h` |
| `CIFBltImage` | `public CIFWnd` | `SilkroadOnline/Client/client/CIFBltImage.h` |
| `CIFBubbleWindow` | `public CIFStatic` | `SilkroadOnline/Client/client/CIFBubbleWindow.h` |
| `CIFBuffViewer` | `public CIFWnd` | `SilkroadOnline/Client/client/CIFBuffViewer.h` |
| `CIFButton` | `public CIFStatic` | `SilkroadOnline/Client/client/CIFButton.h` |
| `CIFButtonPopup` | `public CIFStatic` | `SilkroadOnline/Client/client/CIFButtonPopup.h` |
| `CIFButtonTree` | `public CIFButton` | `SilkroadOnline/Client/client/CIFButtonTree.h` |
| `CIFCASChatView` | `public CIFFrame` | `SilkroadOnline/Client/client/CIFCASChatView.h` |
| `CIFCASRequestHelp` | `public CIFFrame` | `SilkroadOnline/Client/client/CIFCASRequestHelp.h` |
| `CIFCASRequestResult` | `public CIFFrame` | `SilkroadOnline/Client/client/CIFCASRequestResult.h` |
| `CIFCASRequestService` | `public CIFMainFrame` | `SilkroadOnline/Client/client/CIFCASRequestService.h` |
| `CIFCASResultSlot` | `public CIFWnd` | `SilkroadOnline/Client/client/CIFCASResultSlot.h` |
| `CIFCASUserAnswer` | `public CIFFrame` | `SilkroadOnline/Client/client/CIFCASUserAnswer.h` |
| `CIFCOS` | `public CIFMainFrame` | `SilkroadOnline/Client/client/CIFCOS.h` |
| `CIFCOSCommand` | `public CIFWnd` | `SilkroadOnline/Client/client/CIFCOSCommand.h` |
| `CIFCOSInfo` | `public CIFWnd` | `SilkroadOnline/Client/client/CIFCOSInfo.h` |
| `CIFCOSInventory` | `public CIFFrame` | `SilkroadOnline/Client/client/CIFCOSInventory.h` |
| `CIFCOSManager` | `public CIFWnd` | `SilkroadOnline/Client/client/CIFCOSManager.h` |
| `CIFCOSSetup` | `public CIFWnd` | `SilkroadOnline/Client/client/CIFCOSSetup.h` |
| `CIFCOSStatus` | `public CIFWnd` | `SilkroadOnline/Client/client/CIFCOSStatus.h` |
| `CIFCameraDataMainWnd` | `public CIFWnd` | `SilkroadOnline/Client/client/CIFCameraDataMainWnd.h` |
| `CIFCameraDataWnd` | `public CIFWnd` | `SilkroadOnline/Client/client/CIFCameraDataWnd.h` |
| `CIFChangePlayerModel` | `public CIFFrame` | `SilkroadOnline/Client/client/CIFChangePlayerModel.h` |
| `CIFCharacterWnd` | `public CCObjCharacter, public CIFWnd` | `SilkroadOnline/Client/client/CIFCharacterWnd.h` |
| `CIFChatBubbleWindow` | `public CIFStatic` | `SilkroadOnline/Client/client/CIFChatBubbleWindow.h` |
| `CIFChatModeViewer` | `public CIFWnd` | `SilkroadOnline/Client/client/CIFChatModeViewer.h` |
| `CIFChatModule` | `public CIFFrame` | `SilkroadOnline/Client/client/CIFChatModule.h` |
| `CIFChatOptionBoard` | `public CIFWnd` | `SilkroadOnline/Client/client/CIFChatOptionBoard.h` |
| `CIFChatViewer` | `public CIFWnd` | `SilkroadOnline/Client/client/CIFChatViewer.h` |
| `CIFChattingBlocking` | `public CIFFrame` | `SilkroadOnline/Client/client/CIFChattingBlocking.h` |
| `CIFChattingBlockingSlot` | `public CIFWnd` | `SilkroadOnline/Client/client/CIFChattingBlockingSlot.h` |
| `CIFCheckBox` | `public CIFWnd` | `SilkroadOnline/Client/client/CIFCheckBox.h` |
| `CIFCheckConfirmWnd` | `public CIFMainFrame` | `SilkroadOnline/Client/client/CIFCheckConfirmWnd.h` |
| `CIFCloseButton` | `public CIFButton` | `SilkroadOnline/Client/client/CIFCloseButton.h` |
| `CIFComboBox` | `public CIFStatic` | `SilkroadOnline/Client/client/CIFComboBox.h` |
| `CIFCommunity` | `public CIFMainFrame` | `SilkroadOnline/Client/client/CIFCommunity.h` |
| `CIFCompositeItemWnd` | `public CIFMainFrame` | `SilkroadOnline/Client/client/CIFCompositeItemWnd.h` |
| `CIFConfirmReputationGuide` | `public CIFDecoratedStatic` | `SilkroadOnline/Client/client/CIFConfirmReputationGuide.h` |
| `CIFConfirmbox` | `public CIFStatic` | `SilkroadOnline/Client/client/CIFConfirmbox.h` |
| `CIFConsole` | `public CIFWnd` | `SilkroadOnline/Client/client/CIFConsole.h` |
| `CIFConsoleObj` | `public CIObject` | `SilkroadOnline/Client/client/CIFConsoleObj.h` |
| `CIFContributionSlot` | `public CIFBarWnd` | `SilkroadOnline/Client/client/CIFContributionSlot.h` |
| `CIFCosInfoSlot` | `public CIFWnd` | `SilkroadOnline/Client/client/CIFCosInfoSlot.h` |
| `CIFDecoratedStatic` | `public CIFStatic` | `SilkroadOnline/Client/client/CIFDecoratedStatic.h` |
| `CIFDelayGaugeBoard` | `public CIFWnd` | `SilkroadOnline/Client/client/CIFDelayGaugeBoard.h` |
| `CIFDelayInfo` | `public CIFWnd` | `SilkroadOnline/Client/client/CIFDelayInfo.h` |
| `CIFDragableArea` | `public CIFWnd` | `SilkroadOnline/Client/client/CIFDragableArea.h` |
| `CIFDraggedStatic` | `public CIFStatic` | `SilkroadOnline/Client/client/CIFDraggedStatic.h` |
| `CIFDropDownButton` | `public CIFButton` | `SilkroadOnline/Client/client/CIFDropDownButton.h` |
| `CIFDurabilityErr` | `public CIFWnd` | `SilkroadOnline/Client/client/CIFDurabilityErr.h` |
| `CIFEInputChatBox` | `public CIFEdit` | `SilkroadOnline/Client/client/CIFEInputChatBox.h` |
| `CIFEdit` | `public CIFStatic` | `SilkroadOnline/Client/client/CIFEdit.h` |
| `CIFEquipSkillSlotWnd` | `public CIFWnd` | `SilkroadOnline/Client/client/CIFEquipSkillSlotWnd.h` |

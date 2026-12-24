// Functions of shared/formulas/MenuGamesettings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <new>

// @f4 0x142a49dd0
namespace ns_init_sNo {
// src: PC_PDB_2019 0x142a49dd0: sNo. One definition, two functions: its dynamic initializer 0x142a49dd0 and its atexit
// destructor 0x142bb0ef0.
SettingT<GameSettingCollection> sNo("sNo", "No");
}   // namespace ns_init_sNo

// @f4 0x142a49e30
namespace ns_init_sNoAmmo {
// src: PC_PDB_2019 0x142a49e30: sNoAmmo. One definition, two functions: its dynamic initializer 0x142a49e30 and its atexit
// destructor 0x142bb0f30.
SettingT<GameSettingCollection> sNoAmmo("sNoAmmo", "Missing required ammo.");
}   // namespace ns_init_sNoAmmo

// @f4 0x142a49e90
namespace ns_init_sNoChildUse {
// src: PC_PDB_2019 0x142a49e90: sNoChildUse. One definition, two functions: its dynamic initializer 0x142a49e90 and its atexit
// destructor 0x142bb0f70.
SettingT<GameSettingCollection> sNoChildUse("sNoChildUse", "Children cannot use that.");
}   // namespace ns_init_sNoChildUse

// @f4 0x142a49ef0
namespace ns_init_sNoEatItem {
// src: PC_PDB_2019 0x142a49ef0: sNoEatItem. One definition, two functions: its dynamic initializer 0x142a49ef0 and its atexit
// destructor 0x142bb0fb0.
SettingT<GameSettingCollection> sNoEatItem("sNoEatItem", "You shouldn't eat that.");
}   // namespace ns_init_sNoEatItem

// @f4 0x142a49f50
namespace ns_init_sNoEatQuestItem {
// src: PC_PDB_2019 0x142a49f50: sNoEatQuestItem. One definition, two functions: its dynamic initializer 0x142a49f50 and its atexit
// destructor 0x142bb0ff0.
SettingT<GameSettingCollection> sNoEatQuestItem("sNoEatQuestItem", "You can not eat quest items.");
}   // namespace ns_init_sNoEatQuestItem

// @f4 0x142a49fb0
namespace ns_init_sNoFastTravelAlarm {
// src: PC_PDB_2019 0x142a49fb0: sNoFastTravelAlarm. One definition, two functions: its dynamic initializer 0x142a49fb0 and its atexit
// destructor 0x142bb1030.
SettingT<GameSettingCollection> sNoFastTravelAlarm("sNoFastTravelAlarm", "You cannot fast travel while guards are pursuing you.");
}   // namespace ns_init_sNoFastTravelAlarm

// @f4 0x142a4a010
namespace ns_init_sNoFastTravelCell {
// src: PC_PDB_2019 0x142a4a010: sNoFastTravelCell. One definition, two functions: its dynamic initializer 0x142a4a010 and its atexit
// destructor 0x142bb1070.
SettingT<GameSettingCollection> sNoFastTravelCell("sNoFastTravelCell", "You cannot fast travel from this location.");
}   // namespace ns_init_sNoFastTravelCell

// @f4 0x142a4a070
namespace ns_init_sNoFastTravelCombat {
// src: PC_PDB_2019 0x142a4a070: sNoFastTravelCombat. One definition, two functions: its dynamic initializer 0x142a4a070 and its atexit
// destructor 0x142bb10b0.
SettingT<GameSettingCollection> sNoFastTravelCombat("sNoFastTravelCombat", "You cannot fast travel during combat!");
}   // namespace ns_init_sNoFastTravelCombat

// @f4 0x142a4a0d0
namespace ns_init_sNoFastTravelDefault {
// src: PC_PDB_2019 0x142a4a0d0: sNoFastTravelDefault. One definition, two functions: its dynamic initializer 0x142a4a0d0 and its atexit
// destructor 0x142bb10f0.
SettingT<GameSettingCollection> sNoFastTravelDefault("sNoFastTravelDefault", "You cannot fast travel at this time.");
}   // namespace ns_init_sNoFastTravelDefault

// @f4 0x142a4a130
namespace ns_init_sNoFastTravelHostileActorsNear {
// src: PC_PDB_2019 0x142a4a130: sNoFastTravelHostileActorsNear. One definition, two functions: its dynamic initializer 0x142a4a130 and its atexit
// destructor 0x142bb1130.
SettingT<GameSettingCollection> sNoFastTravelHostileActorsNear("sNoFastTravelHostileActorsNear", "You cannot fast travel when enemies are nearby.");
}   // namespace ns_init_sNoFastTravelHostileActorsNear

// @f4 0x142a4a190
namespace ns_init_sNoFastTravelInAir {
// src: PC_PDB_2019 0x142a4a190: sNoFastTravelInAir. One definition, two functions: its dynamic initializer 0x142a4a190 and its atexit
// destructor 0x142bb1170.
SettingT<GameSettingCollection> sNoFastTravelInAir("sNoFastTravelInAir", "You can't fast travel while jumping or falling.");
}   // namespace ns_init_sNoFastTravelInAir

// @f4 0x142a4a1f0
namespace ns_init_sNoFastTravelOverencumbered {
// src: PC_PDB_2019 0x142a4a1f0: sNoFastTravelOverencumbered. One definition, two functions: its dynamic initializer 0x142a4a1f0 and its atexit
// destructor 0x142bb11b0.
SettingT<GameSettingCollection> sNoFastTravelOverencumbered("sNoFastTravelOverencumbered", "You cannot fast travel while overencumbered.");
}   // namespace ns_init_sNoFastTravelOverencumbered

// @f4 0x142a4a250
namespace ns_init_sNoFastTravelScriptBlock {
// src: PC_PDB_2019 0x142a4a250: sNoFastTravelScriptBlock. One definition, two functions: its dynamic initializer 0x142a4a250 and its atexit
// destructor 0x142bb11f0.
SettingT<GameSettingCollection> sNoFastTravelScriptBlock("sNoFastTravelScriptBlock", "Fast travel is currently unavailable from this location.");
}   // namespace ns_init_sNoFastTravelScriptBlock

// @f4 0x142a4a2b0
namespace ns_init_sNoFastTravelSurvivalMode {
// src: PC_PDB_2019 0x142a4a2b0: sNoFastTravelSurvivalMode. One definition, two functions: its dynamic initializer 0x142a4a2b0 and its atexit
// destructor 0x142bb1230.
SettingT<GameSettingCollection> sNoFastTravelSurvivalMode("sNoFastTravelSurvivalMode", "You cannot fast travel to this location.");
}   // namespace ns_init_sNoFastTravelSurvivalMode

// @f4 0x142a4a310
namespace ns_init_sNoFastTravelSurvivalModeOfferToPlaceMarker {
// src: PC_PDB_2019 0x142a4a310: sNoFastTravelSurvivalModeOfferToPlaceMarker. One definition, two functions: its dynamic initializer 0x142a4a310 and its atexit
// destructor 0x142bb1270.
SettingT<GameSettingCollection> sNoFastTravelSurvivalModeOfferToPlaceMarker("sNoFastTravelSurvivalModeOfferToPlaceMarker", "You cannot fast travel to this location. Place marker?");
}   // namespace ns_init_sNoFastTravelSurvivalModeOfferToPlaceMarker

// @f4 0x142a4a370
namespace ns_init_sNoFastTravelUndiscovered {
// src: PC_PDB_2019 0x142a4a370: sNoFastTravelUndiscovered. One definition, two functions: its dynamic initializer 0x142a4a370 and its atexit
// destructor 0x142bb12b0.
SettingT<GameSettingCollection> sNoFastTravelUndiscovered("sNoFastTravelUndiscovered", "You have not discovered this location yet.");
}   // namespace ns_init_sNoFastTravelUndiscovered

// @f4 0x142a4a3d0
namespace ns_init_sNoFastTravelVertibirdExterior {
// src: PC_PDB_2019 0x142a4a3d0: sNoFastTravelVertibirdExterior. One definition, two functions: its dynamic initializer 0x142a4a3d0 and its atexit
// destructor 0x142bb12f0.
SettingT<GameSettingCollection> sNoFastTravelVertibirdExterior("sNoFastTravelVertibirdExterior", "You can only travel to an exterior location on a Vertibird.");
}   // namespace ns_init_sNoFastTravelVertibirdExterior

// @f4 0x142a4a430
namespace ns_init_sNoItemsToRepair {
// src: PC_PDB_2019 0x142a4a430: sNoItemsToRepair. One definition, two functions: its dynamic initializer 0x142a4a430 and its atexit
// destructor 0x142bb1330.
SettingT<GameSettingCollection> sNoItemsToRepair("sNoItemsToRepair", "No items to repair");
}   // namespace ns_init_sNoItemsToRepair

// @f4 0x142a4a490
namespace ns_init_sNoJumpWarning {
// src: PC_PDB_2019 0x142a4a490: sNoJumpWarning. One definition, two functions: its dynamic initializer 0x142a4a490 and its atexit
// destructor 0x142bb1370.
SettingT<GameSettingCollection> sNoJumpWarning("sNoJumpWarning", "You can not drop objects while in the air.");
}   // namespace ns_init_sNoJumpWarning

// @f4 0x142a4a4f0
namespace ns_init_sNoKeyDropWarning {
// src: PC_PDB_2019 0x142a4a4f0: sNoKeyDropWarning. One definition, two functions: its dynamic initializer 0x142a4a4f0 and its atexit
// destructor 0x142bb13b0.
SettingT<GameSettingCollection> sNoKeyDropWarning("sNoKeyDropWarning", "You cannot drop keys.");
}   // namespace ns_init_sNoKeyDropWarning

// @f4 0x142a4a550
namespace ns_init_sNoLockPickIfCrimeAlert {
// src: PC_PDB_2019 0x142a4a550: sNoLockPickIfCrimeAlert. One definition, two functions: its dynamic initializer 0x142a4a550 and its atexit
// destructor 0x142bb13f0.
SettingT<GameSettingCollection> sNoLockPickIfCrimeAlert("sNoLockPickIfCrimeAlert", "You can't pick a lock while being pursued by guards.");
}   // namespace ns_init_sNoLockPickIfCrimeAlert

// @f4 0x142a4a5b0
namespace ns_init_sNoMoreFollowers {
// src: PC_PDB_2019 0x142a4a5b0: sNoMoreFollowers. One definition, two functions: its dynamic initializer 0x142a4a5b0 and its atexit
// destructor 0x142bb1430.
SettingT<GameSettingCollection> sNoMoreFollowers("sNoMoreFollowers", "You have too many followers.");
}   // namespace ns_init_sNoMoreFollowers

// @f4 0x142a4a610
namespace ns_init_sNoNeedToRepairMessage {
// src: PC_PDB_2019 0x142a4a610: sNoNeedToRepairMessage. One definition, two functions: its dynamic initializer 0x142a4a610 and its atexit
// destructor 0x142bb1470.
SettingT<GameSettingCollection> sNoNeedToRepairMessage("sNoNeedToRepairMessage", "This item does not need to be repaired.");
}   // namespace ns_init_sNoNeedToRepairMessage

// @f4 0x142a4a670
namespace ns_init_sNoPickpocketAgain {
// src: PC_PDB_2019 0x142a4a670: sNoPickpocketAgain. One definition, two functions: its dynamic initializer 0x142a4a670 and its atexit
// destructor 0x142bb14b0.
SettingT<GameSettingCollection> sNoPickpocketAgain("sNoPickPocketAgain", " has already caught you.");
}   // namespace ns_init_sNoPickpocketAgain

// @f4 0x142a4a6d0
namespace ns_init_sNoRepairHostileActorsNear {
// src: PC_PDB_2019 0x142a4a6d0: sNoRepairHostileActorsNear. One definition, two functions: its dynamic initializer 0x142a4a6d0 and its atexit
// destructor 0x142bb14f0.
SettingT<GameSettingCollection> sNoRepairHostileActorsNear("sNoRepairHostileActorsNear", "You cannot repair items when enemies are nearby.");
}   // namespace ns_init_sNoRepairHostileActorsNear

// @f4 0x142a4a730
namespace ns_init_sNoRepairInCombat {
// src: PC_PDB_2019 0x142a4a730: sNoRepairInCombat. One definition, two functions: its dynamic initializer 0x142a4a730 and its atexit
// destructor 0x142bb1530.
SettingT<GameSettingCollection> sNoRepairInCombat("sNoRepairInCombat", "You cannot repair items while in combat.");
}   // namespace ns_init_sNoRepairInCombat

// @f4 0x142a4a790
namespace ns_init_sNoRestart {
// src: PC_PDB_2019 0x142a4a790: sNoRestart. One definition, two functions: its dynamic initializer 0x142a4a790 and its atexit
// destructor 0x142bb1570.
SettingT<GameSettingCollection> sNoRestart("sNoRestart", "No, keep playing.");
}   // namespace ns_init_sNoRestart

// @f4 0x142a4a7f0
namespace ns_init_sNoSitOnOwnedFurniture {
// src: PC_PDB_2019 0x142a4a7f0: sNoSitOnOwnedFurniture. One definition, two functions: its dynamic initializer 0x142a4a7f0 and its atexit
// destructor 0x142bb15b0.
SettingT<GameSettingCollection> sNoSitOnOwnedFurniture("sNoSitOnOwnedFurniture", "You cannot sit on owned furniture.");
}   // namespace ns_init_sNoSitOnOwnedFurniture

// @f4 0x142a4a850
namespace ns_init_sNoSleepDefault {
// src: PC_PDB_2019 0x142a4a850: sNoSleepDefault. One definition, two functions: its dynamic initializer 0x142a4a850 and its atexit
// destructor 0x142bb15f0.
SettingT<GameSettingCollection> sNoSleepDefault("sNoSleepDefault", "You cannot sleep at this time.");
}   // namespace ns_init_sNoSleepDefault

// @f4 0x142a4a8b0
namespace ns_init_sNoSleepHostileActorsNear {
// src: PC_PDB_2019 0x142a4a8b0: sNoSleepHostileActorsNear. One definition, two functions: its dynamic initializer 0x142a4a8b0 and its atexit
// destructor 0x142bb1630.
SettingT<GameSettingCollection> sNoSleepHostileActorsNear("sNoSleepHostileActorsNear", "You cannot sleep when enemies are nearby.");
}   // namespace ns_init_sNoSleepHostileActorsNear

// @f4 0x142a4a910
namespace ns_init_sNoSleepInAir {
// src: PC_PDB_2019 0x142a4a910: sNoSleepInAir. One definition, two functions: its dynamic initializer 0x142a4a910 and its atexit
// destructor 0x142bb1670.
SettingT<GameSettingCollection> sNoSleepInAir("sNoSleepInAir", "You cannot sleep in the air.");
}   // namespace ns_init_sNoSleepInAir

// @f4 0x142a4a970
namespace ns_init_sNoSleepInCell {
// src: PC_PDB_2019 0x142a4a970: sNoSleepInCell. One definition, two functions: its dynamic initializer 0x142a4a970 and its atexit
// destructor 0x142bb16b0.
SettingT<GameSettingCollection> sNoSleepInCell("sNoSleepInCell", "You cannot sleep in this location.");
}   // namespace ns_init_sNoSleepInCell

// @f4 0x142a4a9d0
namespace ns_init_sNoSleepInOwnedBed {
// src: PC_PDB_2019 0x142a4a9d0: sNoSleepInOwnedBed. One definition, two functions: its dynamic initializer 0x142a4a9d0 and its atexit
// destructor 0x142bb16f0.
SettingT<GameSettingCollection> sNoSleepInOwnedBed("sNoSleepInOwnedBed", "You cannot sleep in an owned bed.");
}   // namespace ns_init_sNoSleepInOwnedBed

// @f4 0x142a4aa30
namespace ns_init_sNoSleepTakingHealthDamage {
// src: PC_PDB_2019 0x142a4aa30: sNoSleepTakingHealthDamage. One definition, two functions: its dynamic initializer 0x142a4aa30 and its atexit
// destructor 0x142bb1730.
SettingT<GameSettingCollection> sNoSleepTakingHealthDamage("sNoSleepTakingHealthDamage", "You cannot sleep while taking health damage.");
}   // namespace ns_init_sNoSleepTakingHealthDamage

// @f4 0x142a4aa90
namespace ns_init_sNoSleepTakingRadDamage {
// src: PC_PDB_2019 0x142a4aa90: sNoSleepTakingRadDamage. One definition, two functions: its dynamic initializer 0x142a4aa90 and its atexit
// destructor 0x142bb1770.
SettingT<GameSettingCollection> sNoSleepTakingRadDamage("sNoSleepTakingRadDamage", "You cannot sleep while taking radiation damage.");
}   // namespace ns_init_sNoSleepTakingRadDamage

// @f4 0x142a4aaf0
namespace ns_init_sNoSleepTrespass {
// src: PC_PDB_2019 0x142a4aaf0: sNoSleepTrespass. One definition, two functions: its dynamic initializer 0x142a4aaf0 and its atexit
// destructor 0x142bb17b0.
SettingT<GameSettingCollection> sNoSleepTrespass("sNoSleepTrespass", "You cannot sleep while trespassing.");
}   // namespace ns_init_sNoSleepTrespass

// @f4 0x142a4ab50
namespace ns_init_sNoSleepWarnToLeave {
// src: PC_PDB_2019 0x142a4ab50: sNoSleepWarnToLeave. One definition, two functions: its dynamic initializer 0x142a4ab50 and its atexit
// destructor 0x142bb17f0.
SettingT<GameSettingCollection> sNoSleepWarnToLeave("sNoSleepWarnToLeave", "You cannot sleep while being asked to leave.");
}   // namespace ns_init_sNoSleepWarnToLeave

// @f4 0x142a4abb0
namespace ns_init_sNoSleepWhileAlarm {
// src: PC_PDB_2019 0x142a4abb0: sNoSleepWhileAlarm. One definition, two functions: its dynamic initializer 0x142a4abb0 and its atexit
// destructor 0x142bb1830.
SettingT<GameSettingCollection> sNoSleepWhileAlarm("sNoSleepWhileAlarm", "You cannot sleep while guards are pursuing you.");
}   // namespace ns_init_sNoSleepWhileAlarm

// @f4 0x142a4ac10
namespace ns_init_sNoSpareParts {
// src: PC_PDB_2019 0x142a4ac10: sNoSpareParts. One definition, two functions: its dynamic initializer 0x142a4ac10 and its atexit
// destructor 0x142bb1870.
SettingT<GameSettingCollection> sNoSpareParts("sNoSpareParts", "NO USABLE SPARE PARTS");
}   // namespace ns_init_sNoSpareParts

// @f4 0x142a4ac70
namespace ns_init_sNoTalkFleeing {
// src: PC_PDB_2019 0x142a4ac70: sNoTalkFleeing. One definition, two functions: its dynamic initializer 0x142a4ac70 and its atexit
// destructor 0x142bb18b0.
SettingT<GameSettingCollection> sNoTalkFleeing("sNoTalkFleeing", " is fleeing for their life.");
}   // namespace ns_init_sNoTalkFleeing

// @f4 0x142a4acd0
namespace ns_init_sNoTalkUnConscious {
// src: PC_PDB_2019 0x142a4acd0: sNoTalkUnConscious. One definition, two functions: its dynamic initializer 0x142a4acd0 and its atexit
// destructor 0x142bb18f0.
SettingT<GameSettingCollection> sNoTalkUnConscious("sNoTalkUnConscious", " is unconscious.");
}   // namespace ns_init_sNoTalkUnConscious

// @f4 0x142a4ad30
namespace ns_init_sNoWaitDefault {
// src: PC_PDB_2019 0x142a4ad30: sNoWaitDefault. One definition, two functions: its dynamic initializer 0x142a4ad30 and its atexit
// destructor 0x142bb1930.
SettingT<GameSettingCollection> sNoWaitDefault("sNoWaitDefault", "You cannot wait at this time.");
}   // namespace ns_init_sNoWaitDefault

// @f4 0x142a4ad90
namespace ns_init_sNoWaitHostileActorsNear {
// src: PC_PDB_2019 0x142a4ad90: sNoWaitHostileActorsNear. One definition, two functions: its dynamic initializer 0x142a4ad90 and its atexit
// destructor 0x142bb1970.
SettingT<GameSettingCollection> sNoWaitHostileActorsNear("sNoWaitHostileActorsNear", "You cannot wait when enemies are nearby.");
}   // namespace ns_init_sNoWaitHostileActorsNear

// @f4 0x142a4adf0
namespace ns_init_sNoWaitInAir {
// src: PC_PDB_2019 0x142a4adf0: sNoWaitInAir. One definition, two functions: its dynamic initializer 0x142a4adf0 and its atexit
// destructor 0x142bb19b0.
SettingT<GameSettingCollection> sNoWaitInAir("sNoWaitInAir", "You cannot wait in the air.");
}   // namespace ns_init_sNoWaitInAir

// @f4 0x142a4ae50
namespace ns_init_sNoWaitInCell {
// src: PC_PDB_2019 0x142a4ae50: sNoWaitInCell. One definition, two functions: its dynamic initializer 0x142a4ae50 and its atexit
// destructor 0x142bb19f0.
SettingT<GameSettingCollection> sNoWaitInCell("sNoWaitInCell", "You cannot wait in this location.");
}   // namespace ns_init_sNoWaitInCell

// @f4 0x142a4aeb0
namespace ns_init_sNoWaitTakingHealthDamage {
// src: PC_PDB_2019 0x142a4aeb0: sNoWaitTakingHealthDamage. One definition, two functions: its dynamic initializer 0x142a4aeb0 and its atexit
// destructor 0x142bb1a30.
SettingT<GameSettingCollection> sNoWaitTakingHealthDamage("sNoWaitTakingHealthDamage", "You cannot wait while taking health damage.");
}   // namespace ns_init_sNoWaitTakingHealthDamage

// @f4 0x142a4af10
namespace ns_init_sNoWaitTakingRadDamage {
// src: PC_PDB_2019 0x142a4af10: sNoWaitTakingRadDamage. One definition, two functions: its dynamic initializer 0x142a4af10 and its atexit
// destructor 0x142bb1a70.
SettingT<GameSettingCollection> sNoWaitTakingRadDamage("sNoWaitTakingRadDamage", "You cannot wait while taking radiation damage.");
}   // namespace ns_init_sNoWaitTakingRadDamage

// @f4 0x142a4af70
namespace ns_init_sNoWaitTrespass {
// src: PC_PDB_2019 0x142a4af70: sNoWaitTrespass. One definition, two functions: its dynamic initializer 0x142a4af70 and its atexit
// destructor 0x142bb1ab0.
SettingT<GameSettingCollection> sNoWaitTrespass("sNoWaitTrespass", "You cannot wait while trespassing.");
}   // namespace ns_init_sNoWaitTrespass

// @f4 0x142a4afd0
namespace ns_init_sNoWaitWarnToLeave {
// src: PC_PDB_2019 0x142a4afd0: sNoWaitWarnToLeave. One definition, two functions: its dynamic initializer 0x142a4afd0 and its atexit
// destructor 0x142bb1af0.
SettingT<GameSettingCollection> sNoWaitWarnToLeave("sNoWaitWarnToLeave", "You cannot wait while being asked to leave.");
}   // namespace ns_init_sNoWaitWarnToLeave

// @f4 0x142a4b030
namespace ns_init_sNoWaitWhileAlarm {
// src: PC_PDB_2019 0x142a4b030: sNoWaitWhileAlarm. One definition, two functions: its dynamic initializer 0x142a4b030 and its atexit
// destructor 0x142bb1b30.
SettingT<GameSettingCollection> sNoWaitWhileAlarm("sNoWaitWhileAlarm", "You cannot wait while guards are pursuing you.");
}   // namespace ns_init_sNoWaitWhileAlarm

// @f4 0x142a4b090
namespace ns_init_sNone {
// src: PC_PDB_2019 0x142a4b090: sNone. One definition, two functions: its dynamic initializer 0x142a4b090 and its atexit
// destructor 0x142bb1b70.
SettingT<GameSettingCollection> sNone("sNone", "None");
}   // namespace ns_init_sNone

// @f4 0x142a4b0f0
namespace ns_init_sNotAllowedToUseAutoDoorsWhileonHorse {
// src: PC_PDB_2019 0x142a4b0f0: sNotAllowedToUseAutoDoorsWhileonHorse. One definition, two functions: its dynamic initializer 0x142a4b0f0 and its atexit
// destructor 0x142bb1bb0.
SettingT<GameSettingCollection> sNotAllowedToUseAutoDoorsWhileonHorse("sNotAllowedToUseAutoDoorsWhileonHorse", "Dismount Horse before going through door.");
}   // namespace ns_init_sNotAllowedToUseAutoDoorsWhileonHorse

// @f4 0x142a4b150
namespace ns_init_sNotEnoughRoomWarning {
// src: PC_PDB_2019 0x142a4b150: sNotEnoughRoomWarning. One definition, two functions: its dynamic initializer 0x142a4b150 and its atexit
// destructor 0x142bb1bf0.
SettingT<GameSettingCollection> sNotEnoughRoomWarning("sNotEnoughRoomWarning", "You do not have enough room to drop this object.");
}   // namespace ns_init_sNotEnoughRoomWarning

// @f4 0x142a4b1b0
namespace ns_init_sNotEnoughVendorGold {
// src: PC_PDB_2019 0x142a4b1b0: sNotEnoughVendorGold. One definition, two functions: its dynamic initializer 0x142a4b1b0 and its atexit
// destructor 0x142bb1c30.
SettingT<GameSettingCollection> sNotEnoughVendorGold("sNotEnoughVendorGold", "Transaction value: %d gold.\nVendor only has %d gold.");
}   // namespace ns_init_sNotEnoughVendorGold

// @f4 0x142a4b210
namespace ns_init_sNoviceDisplayName {
// src: PC_PDB_2019 0x142a4b210: sNoviceDisplayName. One definition, two functions: its dynamic initializer 0x142a4b210 and its atexit
// destructor 0x142bb1c70.
SettingT<GameSettingCollection> sNoviceDisplayName("sNoviceDisplayName", "Novice");
}   // namespace ns_init_sNoviceDisplayName

// @f4 0x142a4b270
namespace ns_init_sNumberAbbrev {
// src: PC_PDB_2019 0x142a4b270: sNumberAbbrev. One definition, two functions: its dynamic initializer 0x142a4b270 and its atexit
// destructor 0x142bb1cb0.
SettingT<GameSettingCollection> sNumberAbbrev("sNumberAbbrev", "No.");
}   // namespace ns_init_sNumberAbbrev

// @f4 0x142a4b2d0
namespace ns_init_sObjectInUse {
// src: PC_PDB_2019 0x142a4b2d0: sObjectInUse. One definition, two functions: its dynamic initializer 0x142a4b2d0 and its atexit
// destructor 0x142bb1cf0.
SettingT<GameSettingCollection> sObjectInUse("sObjectInUse", "This object is already in use by someone else.");
}   // namespace ns_init_sObjectInUse

// @f4 0x142a4b330
namespace ns_init_sOf {
// src: PC_PDB_2019 0x142a4b330: sOf. One definition, two functions: its dynamic initializer 0x142a4b330 and its atexit
// destructor 0x142bb1d30.
SettingT<GameSettingCollection> sOf("sOf", " of ");
}   // namespace ns_init_sOf

// @f4 0x142a4b390
namespace ns_init_sOff {
// src: PC_PDB_2019 0x142a4b390: sOff. One definition, two functions: its dynamic initializer 0x142a4b390 and its atexit
// destructor 0x142bb1d70.
SettingT<GameSettingCollection> sOff("sOff", "OFF");
}   // namespace ns_init_sOff

// @f4 0x142a4b3f0
namespace ns_init_sOk {
// src: PC_PDB_2019 0x142a4b3f0: sOk. One definition, two functions: its dynamic initializer 0x142a4b3f0 and its atexit
// destructor 0x142bb1db0.
SettingT<GameSettingCollection> sOk("sOk", "OK");
}   // namespace ns_init_sOk

// @f4 0x142a4b450
namespace ns_init_sOn {
// src: PC_PDB_2019 0x142a4b450: sOn. One definition, two functions: its dynamic initializer 0x142a4b450 and its atexit
// destructor 0x142bb1df0.
SettingT<GameSettingCollection> sOn("sOn", "ON");
}   // namespace ns_init_sOn

// @f4 0x142a4b4b0
namespace ns_init_sOpen {
// src: PC_PDB_2019 0x142a4b4b0: sOpen. One definition, two functions: its dynamic initializer 0x142a4b4b0 and its atexit
// destructor 0x142bb1e30.
SettingT<GameSettingCollection> sOpen("sOpen", "Open");
}   // namespace ns_init_sOpen

// @f4 0x142a4b510
namespace ns_init_sOpenWithKey {
// src: PC_PDB_2019 0x142a4b510: sOpenWithKey. One definition, two functions: its dynamic initializer 0x142a4b510 and its atexit
// destructor 0x142bb1e70.
SettingT<GameSettingCollection> sOpenWithKey("sOpenWithKey", "Unlocked with %s.");
}   // namespace ns_init_sOpenWithKey

// @f4 0x142a4b570
namespace ns_init_sOpenedContainer {
// src: PC_PDB_2019 0x142a4b570: sOpenedContainer. One definition, two functions: its dynamic initializer 0x142a4b570 and its atexit
// destructor 0x142bb1eb0.
SettingT<GameSettingCollection> sOpenedContainer("sOpenedContainer", "Opened the container with a key.");
}   // namespace ns_init_sOpenedContainer

// @f4 0x142a4b5d0
namespace ns_init_sOptional {
// src: PC_PDB_2019 0x142a4b5d0: sOptional. One definition, two functions: its dynamic initializer 0x142a4b5d0 and its atexit
// destructor 0x142bb1ef0.
SettingT<GameSettingCollection> sOptional("sOptional", "Optional");
}   // namespace ns_init_sOptional

// @f4 0x142a4b630
namespace ns_init_sOr {
// src: PC_PDB_2019 0x142a4b630: sOr. One definition, two functions: its dynamic initializer 0x142a4b630 and its atexit
// destructor 0x142bb1f30.
SettingT<GameSettingCollection> sOr("sOr", "OR");
}   // namespace ns_init_sOr

// @f4 0x142a4b690
namespace ns_init_sOrcish {
// src: PC_PDB_2019 0x142a4b690: sOrcish. One definition, two functions: its dynamic initializer 0x142a4b690 and its atexit
// destructor 0x142bb1f70.
SettingT<GameSettingCollection> sOrcish("sOrcish", "ORCISH");
}   // namespace ns_init_sOrcish

// @f4 0x142a4b6f0
namespace ns_init_sOutOfLockpicks {
// src: PC_PDB_2019 0x142a4b6f0: sOutOfLockpicks. One definition, two functions: its dynamic initializer 0x142a4b6f0 and its atexit
// destructor 0x142bb1fb0.
SettingT<GameSettingCollection> sOutOfLockpicks("sOutOfLockpicks", "You are out of lockpicks.");
}   // namespace ns_init_sOutOfLockpicks

// @f4 0x142a4b750
namespace ns_init_sOutOfUserDiskSpace {
// src: PC_PDB_2019 0x142a4b750: sOutOfUserDiskSpace. One definition, two functions: its dynamic initializer 0x142a4b750 and its atexit
// destructor 0x142bb1ff0.
SettingT<GameSettingCollection> sOutOfUserDiskSpace("sOutOfUserDiskSpace", "The maximum number of saves has been reached. Please delete older saves in order to be able to create a new one.");
}   // namespace ns_init_sOutOfUserDiskSpace

// @f4 0x142a4b7b0
namespace ns_init_sOverEncumbered {
// src: PC_PDB_2019 0x142a4b7b0: sOverEncumbered. One definition, two functions: its dynamic initializer 0x142a4b7b0 and its atexit
// destructor 0x142bb2030.
SettingT<GameSettingCollection> sOverEncumbered("sOverEncumbered", "You are carrying too much to be able to run.");
}   // namespace ns_init_sOverEncumbered

// @f4 0x142a4b810
namespace ns_init_sOwned {
// src: PC_PDB_2019 0x142a4b810: sOwned. One definition, two functions: its dynamic initializer 0x142a4b810 and its atexit
// destructor 0x142bb2070.
SettingT<GameSettingCollection> sOwned("sOwned", "Owned");
}   // namespace ns_init_sOwned

// @f4 0x142a4b870
namespace ns_init_sPADisallowed {
// src: PC_PDB_2019 0x142a4b870: sPADisallowed. One definition, two functions: its dynamic initializer 0x142a4b870 and its atexit
// destructor 0x142bb20b0.
SettingT<GameSettingCollection> sPADisallowed("sPADisallowed", "You can't do that while in Power Armor.");
}   // namespace ns_init_sPADisallowed

// @f4 0x142a4b8d0
namespace ns_init_sPANoPowerExitPrompt {
// src: PC_PDB_2019 0x142a4b8d0: sPANoPowerExitPrompt. One definition, two functions: its dynamic initializer 0x142a4b8d0 and its atexit
// destructor 0x142bb20f0.
SettingT<GameSettingCollection> sPANoPowerExitPrompt("sPANoPowerExitPrompt", "No Power. Hold [Activate] to Exit.");
}   // namespace ns_init_sPANoPowerExitPrompt

// @f4 0x142a4b930
namespace ns_init_sPARequired {
// src: PC_PDB_2019 0x142a4b930: sPARequired. One definition, two functions: its dynamic initializer 0x142a4b930 and its atexit
// destructor 0x142bb2130.
SettingT<GameSettingCollection> sPARequired("sPARequred", "You must be in Power Armor to use this.");
}   // namespace ns_init_sPARequired

// @f4 0x142a4b990
namespace ns_init_sPCRelationshipNegativeChangeText {
// src: PC_PDB_2019 0x142a4b990: sPCRelationshipNegativeChangeText. One definition, two functions: its dynamic initializer 0x142a4b990 and its atexit
// destructor 0x142bb2170.
SettingT<GameSettingCollection> sPCRelationshipNegativeChangeText("sPCRelationshipNegativeChangeText", " is no longer your ");
}   // namespace ns_init_sPCRelationshipNegativeChangeText

// @f4 0x142a4b9f0
namespace ns_init_sPCRelationshipPositiveChangeText {
// src: PC_PDB_2019 0x142a4b9f0: sPCRelationshipPositiveChangeText. One definition, two functions: its dynamic initializer 0x142a4b9f0 and its atexit
// destructor 0x142bb21b0.
SettingT<GameSettingCollection> sPCRelationshipPositiveChangeText("sPCRelationshipPositiveChangeText", " is now your ");
}   // namespace ns_init_sPCRelationshipPositiveChangeText

// @f4 0x142a4ba50
namespace ns_init_sPerkAdded {
// src: PC_PDB_2019 0x142a4ba50: sPerkAdded. One definition, two functions: its dynamic initializer 0x142a4ba50 and its atexit
// destructor 0x142bb21f0.
SettingT<GameSettingCollection> sPerkAdded("sPerkAdded", "%s Added");
}   // namespace ns_init_sPerkAdded

// @f4 0x142a4bab0
namespace ns_init_sPickpocket {
// src: PC_PDB_2019 0x142a4bab0: sPickpocket. One definition, two functions: its dynamic initializer 0x142a4bab0 and its atexit
// destructor 0x142bb2230.
SettingT<GameSettingCollection> sPickpocket("sPickpocket", "Pickpocket");
}   // namespace ns_init_sPickpocket

// @f4 0x142a4bb10
namespace ns_init_sPickpocketFail {
// src: PC_PDB_2019 0x142a4bb10: sPickpocketFail. One definition, two functions: its dynamic initializer 0x142a4bb10 and its atexit
// destructor 0x142bb2270.
SettingT<GameSettingCollection> sPickpocketFail("sPickpocketFail", "You've been caught pickpocketing.");
}   // namespace ns_init_sPickpocketFail

// @f4 0x142a4bb70
namespace ns_init_sPipboyUnavailable {
// src: PC_PDB_2019 0x142a4bb70: sPipboyUnavailable. One definition, two functions: its dynamic initializer 0x142a4bb70 and its atexit
// destructor 0x142bb22b0.
SettingT<GameSettingCollection> sPipboyUnavailable("sPipboyUnavailable", "The Pip-Boy is unavailable.");
}   // namespace ns_init_sPipboyUnavailable

// @f4 0x142a4bbd0
namespace ns_init_sPlayTape {
// src: PC_PDB_2019 0x142a4bbd0: sPlayTape. One definition, two functions: its dynamic initializer 0x142a4bbd0 and its atexit
// destructor 0x142bb22f0.
SettingT<GameSettingCollection> sPlayTape("sPlayTape", "Play Tape");
}   // namespace ns_init_sPlayTape

// @f4 0x142a4bc30
namespace ns_init_sPlayTime {
// src: PC_PDB_2019 0x142a4bc30: sPlayTime. One definition, two functions: its dynamic initializer 0x142a4bc30 and its atexit
// destructor 0x142bb2330.
SettingT<GameSettingCollection> sPlayTime("sPlayTime", "Play Time");
}   // namespace ns_init_sPlayTime

// @f4 0x142a4bc90
namespace ns_init_sPlayerDisarmedMessage {
// src: PC_PDB_2019 0x142a4bc90: sPlayerDisarmedMessage. One definition, two functions: its dynamic initializer 0x142a4bc90 and its atexit
// destructor 0x142bb2370.
SettingT<GameSettingCollection> sPlayerDisarmedMessage("sPlayerDisarmedMessage", "You have been disarmed!");
}   // namespace ns_init_sPlayerDisarmedMessage

// @f4 0x142a4bcf0
namespace ns_init_sPlayerLeavingBorderRegion {
// src: PC_PDB_2019 0x142a4bcf0: sPlayerLeavingBorderRegion. One definition, two functions: its dynamic initializer 0x142a4bcf0 and its atexit
// destructor 0x142bb23b0.
SettingT<GameSettingCollection> sPlayerLeavingBorderRegion("sPlayerLeavingBorderRegion", "You cannot go that way.");
}   // namespace ns_init_sPlayerLeavingBorderRegion

// @f4 0x142a4bd50
namespace ns_init_sPlayerSetMarkerName {
// src: PC_PDB_2019 0x142a4bd50: sPlayerSetMarkerName. One definition, two functions: its dynamic initializer 0x142a4bd50 and its atexit
// destructor 0x142bb23f0.
SettingT<GameSettingCollection> sPlayerSetMarkerName("sPlayerSetMarkerName", "Custom Destination");
}   // namespace ns_init_sPlayerSetMarkerName

// @f4 0x142a4bdb0
namespace ns_init_sPleaseWaitHolotape {
// src: PC_PDB_2019 0x142a4bdb0: sPleaseWaitHolotape. One definition, two functions: its dynamic initializer 0x142a4bdb0 and its atexit
// destructor 0x142bb2430.
SettingT<GameSettingCollection> sPleaseWaitHolotape("sPleaseWaitHolotape", "Loading holotape.  Please wait...");
}   // namespace ns_init_sPleaseWaitHolotape

// @f4 0x142a4be10
namespace ns_init_sPleaseWaitLogin {
// src: PC_PDB_2019 0x142a4be10: sPleaseWaitLogin. One definition, two functions: its dynamic initializer 0x142a4be10 and its atexit
// destructor 0x142bb2470.
SettingT<GameSettingCollection> sPleaseWaitLogin("sPleaseWaitLogin", "Accessing system.  Please wait...");
}   // namespace ns_init_sPleaseWaitLogin

// @f4 0x142a4be70
namespace ns_init_sPoisonAlreadyPoisonedMessage {
// src: PC_PDB_2019 0x142a4be70: sPoisonAlreadyPoisonedMessage. One definition, two functions: its dynamic initializer 0x142a4be70 and its atexit
// destructor 0x142bb24b0.
SettingT<GameSettingCollection> sPoisonAlreadyPoisonedMessage("sPoisonAlreadyPoisonedMessage", "The current weapon is already poisoned.");
}   // namespace ns_init_sPoisonAlreadyPoisonedMessage

// @f4 0x142a4bed0
namespace ns_init_sPoisonBowConfirmMessage {
// src: PC_PDB_2019 0x142a4bed0: sPoisonBowConfirmMessage. One definition, two functions: its dynamic initializer 0x142a4bed0 and its atexit
// destructor 0x142bb24f0.
SettingT<GameSettingCollection> sPoisonBowConfirmMessage("sPoisonBowConfirmMessage", "Do you want to poison your next shot with the ");
}   // namespace ns_init_sPoisonBowConfirmMessage

// @f4 0x142a4bf30
namespace ns_init_sPoisonConfirmMessage {
// src: PC_PDB_2019 0x142a4bf30: sPoisonConfirmMessage. One definition, two functions: its dynamic initializer 0x142a4bf30 and its atexit
// destructor 0x142bb2530.
SettingT<GameSettingCollection> sPoisonConfirmMessage("sPoisonConfirmMessage", "Do you want to poison the ");
}   // namespace ns_init_sPoisonConfirmMessage

// @f4 0x142a4bf90
namespace ns_init_sPoisonNoWeaponMessage {
// src: PC_PDB_2019 0x142a4bf90: sPoisonNoWeaponMessage. One definition, two functions: its dynamic initializer 0x142a4bf90 and its atexit
// destructor 0x142bb2570.
SettingT<GameSettingCollection> sPoisonNoWeaponMessage("sPoisonNoWeaponMessage", "You must first equip a weapon to poison it.");
}   // namespace ns_init_sPoisonNoWeaponMessage

// @f4 0x142a4bff0
namespace ns_init_sPoisonUnableToPoison {
// src: PC_PDB_2019 0x142a4bff0: sPoisonUnableToPoison. One definition, two functions: its dynamic initializer 0x142a4bff0 and its atexit
// destructor 0x142bb25b0.
SettingT<GameSettingCollection> sPoisonUnableToPoison("sPoisonUnableToPoison", "Current weapon cannot be poisoned.");
}   // namespace ns_init_sPoisonUnableToPoison

// @f4 0x142a4c050
namespace ns_init_sPoisoned {
// src: PC_PDB_2019 0x142a4c050: sPoisoned. One definition, two functions: its dynamic initializer 0x142a4c050 and its atexit
// destructor 0x142bb25f0.
SettingT<GameSettingCollection> sPoisoned("sPoisoned", "You have been poisoned.");
}   // namespace ns_init_sPoisoned

// @f4 0x142a4c0b0
namespace ns_init_sPotionCreationFailed {
// src: PC_PDB_2019 0x142a4c0b0: sPotionCreationFailed. One definition, two functions: its dynamic initializer 0x142a4c0b0 and its atexit
// destructor 0x142bb2630.
SettingT<GameSettingCollection> sPotionCreationFailed("sPotionCreationFailed", "Potion creation failed");
}   // namespace ns_init_sPotionCreationFailed

// @f4 0x142a4c110
namespace ns_init_sPotions {
// src: PC_PDB_2019 0x142a4c110: sPotions. One definition, two functions: its dynamic initializer 0x142a4c110 and its atexit
// destructor 0x142bb2670.
SettingT<GameSettingCollection> sPotions("sPotions", "POTIONS");
}   // namespace ns_init_sPotions

// @f4 0x142a4c170
namespace ns_init_sPowerArmorNoBatteryMessage {
// src: PC_PDB_2019 0x142a4c170: sPowerArmorNoBatteryMessage. One definition, two functions: its dynamic initializer 0x142a4c170 and its atexit
// destructor 0x142bb26b0.
SettingT<GameSettingCollection> sPowerArmorNoBatteryMessage("sNoBatteryMessage", "Power armor requires a fusion cell to use.");
}   // namespace ns_init_sPowerArmorNoBatteryMessage

// @f4 0x142a4c1d0
namespace ns_init_sPowers {
// src: PC_PDB_2019 0x142a4c1d0: sPowers. One definition, two functions: its dynamic initializer 0x142a4c1d0 and its atexit
// destructor 0x142bb26f0.
SettingT<GameSettingCollection> sPowers("sPowers", "POWERS");
}   // namespace ns_init_sPowers

// @f4 0x142a4c230
namespace ns_init_sPresenceInMenu {
// src: PC_PDB_2019 0x142a4c230: sPresenceInMenu. One definition, two functions: its dynamic initializer 0x142a4c230 and its atexit
// destructor 0x142bb2730.
SettingT<GameSettingCollection> sPresenceInMenu("sPresenceInMenu", "In Menu");
}   // namespace ns_init_sPresenceInMenu

// @f4 0x142a4c290
namespace ns_init_sPresencePlayingLevel {
// src: PC_PDB_2019 0x142a4c290: sPresencePlayingLevel. One definition, two functions: its dynamic initializer 0x142a4c290 and its atexit
// destructor 0x142bb2770.
SettingT<GameSettingCollection> sPresencePlayingLevel("sPresencePlayingLevel", "Level: %d");
}   // namespace ns_init_sPresencePlayingLevel

// @f4 0x142a4c2f0
namespace ns_init_sPrevious {
// src: PC_PDB_2019 0x142a4c2f0: sPrevious. One definition, two functions: its dynamic initializer 0x142a4c2f0 and its atexit
// destructor 0x142bb27b0.
SettingT<GameSettingCollection> sPrevious("sPrevious", "Previous");
}   // namespace ns_init_sPrevious

// @f4 0x142a4c350
namespace ns_init_sPreviousSelection {
// src: PC_PDB_2019 0x142a4c350: sPreviousSelection. One definition, two functions: its dynamic initializer 0x142a4c350 and its atexit
// destructor 0x142bb27f0.
SettingT<GameSettingCollection> sPreviousSelection("sPreviousSelection", "Previous Selection");
}   // namespace ns_init_sPreviousSelection

// @f4 0x142a4c3b0
namespace ns_init_sPrisoner {
// src: PC_PDB_2019 0x142a4c3b0: sPrisoner. One definition, two functions: its dynamic initializer 0x142a4c3b0 and its atexit
// destructor 0x142bb2830.
SettingT<GameSettingCollection> sPrisoner("sPrisoner", "Prisoner");
}   // namespace ns_init_sPrisoner

// @f4 0x142a4c410
namespace ns_init_sQuantity {
// src: PC_PDB_2019 0x142a4c410: sQuantity. One definition, two functions: its dynamic initializer 0x142a4c410 and its atexit
// destructor 0x142bb2870.
SettingT<GameSettingCollection> sQuantity("sQuantity", "Quantity");
}   // namespace ns_init_sQuantity

// @f4 0x142a4c470
namespace ns_init_sQuestAdded {
// src: PC_PDB_2019 0x142a4c470: sQuestAdded. One definition, two functions: its dynamic initializer 0x142a4c470 and its atexit
// destructor 0x142bb28b0.
SettingT<GameSettingCollection> sQuestAdded("sQuestAddedText", "Quest added");
}   // namespace ns_init_sQuestAdded

// @f4 0x142a4c4d0
namespace ns_init_sQuestCompleted {
// src: PC_PDB_2019 0x142a4c4d0: sQuestCompleted. One definition, two functions: its dynamic initializer 0x142a4c4d0 and its atexit
// destructor 0x142bb28f0.
SettingT<GameSettingCollection> sQuestCompleted("sQuestCompletedText", "Quest completed");
}   // namespace ns_init_sQuestCompleted

// @f4 0x142a4c530
namespace ns_init_sQuestFailed {
// src: PC_PDB_2019 0x142a4c530: sQuestFailed. One definition, two functions: its dynamic initializer 0x142a4c530 and its atexit
// destructor 0x142bb2930.
SettingT<GameSettingCollection> sQuestFailed("sQuestFailed", "Quest FAILED");
}   // namespace ns_init_sQuestFailed

// @f4 0x142a4c590
namespace ns_init_sQuestTitle {
// src: PC_PDB_2019 0x142a4c590: sQuestTitle. One definition, two functions: its dynamic initializer 0x142a4c590 and its atexit
// destructor 0x142bb2970.
SettingT<GameSettingCollection> sQuestTitle("sQuestTitle", "QUESTS");
}   // namespace ns_init_sQuestTitle

// @f4 0x142a4c5f0
namespace ns_init_sQuestUpdated {
// src: PC_PDB_2019 0x142a4c5f0: sQuestUpdated. One definition, two functions: its dynamic initializer 0x142a4c5f0 and its atexit
// destructor 0x142bb29b0.
SettingT<GameSettingCollection> sQuestUpdated("sQuestUpdatedText", "Quest updated");
}   // namespace ns_init_sQuestUpdated

// @f4 0x142a4c650
namespace ns_init_sQuickLoading {
// src: PC_PDB_2019 0x142a4c650: sQuickLoading. One definition, two functions: its dynamic initializer 0x142a4c650 and its atexit
// destructor 0x142bb29f0.
SettingT<GameSettingCollection> sQuickLoading("sQuickLoading", "Quickloading...");
}   // namespace ns_init_sQuickLoading

// @f4 0x142a4c6b0
namespace ns_init_sQuickSaving {
// src: PC_PDB_2019 0x142a4c6b0: sQuickSaving. One definition, two functions: its dynamic initializer 0x142a4c6b0 and its atexit
// destructor 0x142bb2a30.
SettingT<GameSettingCollection> sQuickSaving("sQuickSaving", "Quicksaving...");
}   // namespace ns_init_sQuickSaving

// @f4 0x142a4c710
namespace ns_init_sQuicksaveAbbrev {
// src: PC_PDB_2019 0x142a4c710: sQuicksaveAbbrev. One definition, two functions: its dynamic initializer 0x142a4c710 and its atexit
// destructor 0x142bb2a70.
SettingT<GameSettingCollection> sQuicksaveAbbrev("sQuicksaveAbbrev", "QUICK");
}   // namespace ns_init_sQuicksaveAbbrev

// @f4 0x142a4c770
namespace ns_init_sQuitAlchemy {
// src: PC_PDB_2019 0x142a4c770: sQuitAlchemy. One definition, two functions: its dynamic initializer 0x142a4c770 and its atexit
// destructor 0x142bb2ab0.
SettingT<GameSettingCollection> sQuitAlchemy("sQuitAlchemy", "Quit alchemy?");
}   // namespace ns_init_sQuitAlchemy

// @f4 0x142a4c7d0
namespace ns_init_sQuitEnchanting {
// src: PC_PDB_2019 0x142a4c7d0: sQuitEnchanting. One definition, two functions: its dynamic initializer 0x142a4c7d0 and its atexit
// destructor 0x142bb2af0.
SettingT<GameSettingCollection> sQuitEnchanting("sQuitEnchanting", "Quit enchanting?");
}   // namespace ns_init_sQuitEnchanting

// @f4 0x142a4c830
namespace ns_init_sRSMAge {
// src: PC_PDB_2019 0x142a4c830: sRSMAge. One definition, two functions: its dynamic initializer 0x142a4c830 and its atexit
// destructor 0x142bb2b30.
SettingT<GameSettingCollection> sRSMAge("sRSMAge", "Age");
}   // namespace ns_init_sRSMAge

// @f4 0x142a4c890
namespace ns_init_sRSMBody {
// src: PC_PDB_2019 0x142a4c890: sRSMBody. One definition, two functions: its dynamic initializer 0x142a4c890 and its atexit
// destructor 0x142bb2b70.
SettingT<GameSettingCollection> sRSMBody("sRSMBody", "Body");
}   // namespace ns_init_sRSMBody

// @f4 0x142a4c8f0
namespace ns_init_sRSMBrow {
// src: PC_PDB_2019 0x142a4c8f0: sRSMBrow. One definition, two functions: its dynamic initializer 0x142a4c8f0 and its atexit
// destructor 0x142bb2bb0.
SettingT<GameSettingCollection> sRSMBrow("sRSMBrow", "Brow");
}   // namespace ns_init_sRSMBrow

// @f4 0x142a4c950
namespace ns_init_sRSMBrowForward {
// src: PC_PDB_2019 0x142a4c950: sRSMBrowForward. One definition, two functions: its dynamic initializer 0x142a4c950 and its atexit
// destructor 0x142bb2bf0.
SettingT<GameSettingCollection> sRSMBrowForward("sRSMBrowForward", "Brow Forward");
}   // namespace ns_init_sRSMBrowForward

// @f4 0x142a4c9b0
namespace ns_init_sRSMBrowHeight {
// src: PC_PDB_2019 0x142a4c9b0: sRSMBrowHeight. One definition, two functions: its dynamic initializer 0x142a4c9b0 and its atexit
// destructor 0x142bb2c30.
SettingT<GameSettingCollection> sRSMBrowHeight("sRSMBrowHeight", "Brow Height");
}   // namespace ns_init_sRSMBrowHeight

// @f4 0x142a4ca10
namespace ns_init_sRSMBrowTypes {
// src: PC_PDB_2019 0x142a4ca10: sRSMBrowTypes. One definition, two functions: its dynamic initializer 0x142a4ca10 and its atexit
// destructor 0x142bb2c70.
SettingT<GameSettingCollection> sRSMBrowTypes("sRSMBrowTypes", "Brow Type");
}   // namespace ns_init_sRSMBrowTypes

// @f4 0x142a4ca70
namespace ns_init_sRSMBrowWidth {
// src: PC_PDB_2019 0x142a4ca70: sRSMBrowWidth. One definition, two functions: its dynamic initializer 0x142a4ca70 and its atexit
// destructor 0x142bb2cb0.
SettingT<GameSettingCollection> sRSMBrowWidth("sRSMBrowWidth", "Brow Width");
}   // namespace ns_init_sRSMBrowWidth

// @f4 0x142a4cad0
namespace ns_init_sRSMCheekColor {
// src: PC_PDB_2019 0x142a4cad0: sRSMCheekColor. One definition, two functions: its dynamic initializer 0x142a4cad0 and its atexit
// destructor 0x142bb2cf0.
SettingT<GameSettingCollection> sRSMCheekColor("sRSMCheekColor", "Cheek Color");
}   // namespace ns_init_sRSMCheekColor

// @f4 0x142a4cb30
namespace ns_init_sRSMCheekColorLower {
// src: PC_PDB_2019 0x142a4cb30: sRSMCheekColorLower. One definition, two functions: its dynamic initializer 0x142a4cb30 and its atexit
// destructor 0x142bb2d30.
SettingT<GameSettingCollection> sRSMCheekColorLower("sRSMCheekColorLower", "Cheek Color Lower");
}   // namespace ns_init_sRSMCheekColorLower

// @f4 0x142a4cb90
namespace ns_init_sRSMCheekboneHeight {
// src: PC_PDB_2019 0x142a4cb90: sRSMCheekboneHeight. One definition, two functions: its dynamic initializer 0x142a4cb90 and its atexit
// destructor 0x142bb2d70.
SettingT<GameSettingCollection> sRSMCheekboneHeight("sRSMCheekboneHeight", "Cheekbone Height");
}   // namespace ns_init_sRSMCheekboneHeight

// @f4 0x142a4cbf0
namespace ns_init_sRSMCheekboneWidth {
// src: PC_PDB_2019 0x142a4cbf0: sRSMCheekboneWidth. One definition, two functions: its dynamic initializer 0x142a4cbf0 and its atexit
// destructor 0x142bb2db0.
SettingT<GameSettingCollection> sRSMCheekboneWidth("sRSMCheekboneWidth", "Cheekbone Width");
}   // namespace ns_init_sRSMCheekboneWidth

// @f4 0x142a4cc50
namespace ns_init_sRSMChinColor {
// src: PC_PDB_2019 0x142a4cc50: sRSMChinColor. One definition, two functions: its dynamic initializer 0x142a4cc50 and its atexit
// destructor 0x142bb2df0.
SettingT<GameSettingCollection> sRSMChinColor("sRSMChinColor", "Chin Color");
}   // namespace ns_init_sRSMChinColor

// @f4 0x142a4ccb0
namespace ns_init_sRSMChinForward {
// src: PC_PDB_2019 0x142a4ccb0: sRSMChinForward. One definition, two functions: its dynamic initializer 0x142a4ccb0 and its atexit
// destructor 0x142bb2e30.
SettingT<GameSettingCollection> sRSMChinForward("sRSMChinForward", "Chin Forward");
}   // namespace ns_init_sRSMChinForward

// @f4 0x142a4cd10
namespace ns_init_sRSMChinLength {
// src: PC_PDB_2019 0x142a4cd10: sRSMChinLength. One definition, two functions: its dynamic initializer 0x142a4cd10 and its atexit
// destructor 0x142bb2e70.
SettingT<GameSettingCollection> sRSMChinLength("sRSMChinLength", "Chin Length");
}   // namespace ns_init_sRSMChinLength

// @f4 0x142a4cd70
namespace ns_init_sRSMChinWidth {
// src: PC_PDB_2019 0x142a4cd70: sRSMChinWidth. One definition, two functions: its dynamic initializer 0x142a4cd70 and its atexit
// destructor 0x142bb2eb0.
SettingT<GameSettingCollection> sRSMChinWidth("sRSMChinWidth", "Chin Width");
}   // namespace ns_init_sRSMChinWidth

// @f4 0x142a4cdd0
namespace ns_init_sRSMComplexion {
// src: PC_PDB_2019 0x142a4cdd0: sRSMComplexion. One definition, two functions: its dynamic initializer 0x142a4cdd0 and its atexit
// destructor 0x142bb2ef0.
SettingT<GameSettingCollection> sRSMComplexion("sRSMComplexion", "Complexion");
}   // namespace ns_init_sRSMComplexion

// @f4 0x142a4ce30
namespace ns_init_sRSMComplexionColor {
// src: PC_PDB_2019 0x142a4ce30: sRSMComplexionColor. One definition, two functions: its dynamic initializer 0x142a4ce30 and its atexit
// destructor 0x142bb2f30.
SettingT<GameSettingCollection> sRSMComplexionColor("sRSMComplexionColor", "Complexion Color");
}   // namespace ns_init_sRSMComplexionColor

// @f4 0x142a4ce90
namespace ns_init_sRSMConfirm {
// src: PC_PDB_2019 0x142a4ce90: sRSMConfirm. One definition, two functions: its dynamic initializer 0x142a4ce90 and its atexit
// destructor 0x142bb2f70.
SettingT<GameSettingCollection> sRSMConfirm("sRSMConfirm", "Are you sure you want to be this character?");
}   // namespace ns_init_sRSMConfirm

// @f4 0x142a4cef0
namespace ns_init_sRSMConfirmDestruction {
// src: PC_PDB_2019 0x142a4cef0: sRSMConfirmDestruction. One definition, two functions: its dynamic initializer 0x142a4cef0 and its atexit
// destructor 0x142bb2fb0.
SettingT<GameSettingCollection> sRSMConfirmDestruction("sRSMConfirmDestruction", "Change preset and lose your changes?");
}   // namespace ns_init_sRSMConfirmDestruction

// @f4 0x142a4cf50
namespace ns_init_sRSMDirt {
// src: PC_PDB_2019 0x142a4cf50: sRSMDirt. One definition, two functions: its dynamic initializer 0x142a4cf50 and its atexit
// destructor 0x142bb2ff0.
SettingT<GameSettingCollection> sRSMDirt("sRSMDirt", "Dirt");
}   // namespace ns_init_sRSMDirt

// @f4 0x142a4cfb0
namespace ns_init_sRSMDirtColor {
// src: PC_PDB_2019 0x142a4cfb0: sRSMDirtColor. One definition, two functions: its dynamic initializer 0x142a4cfb0 and its atexit
// destructor 0x142bb3030.
SettingT<GameSettingCollection> sRSMDirtColor("sRSMDirtColor", "Dirt Color");
}   // namespace ns_init_sRSMDirtColor

// @f4 0x142a4d010
namespace ns_init_sRSMEyeColor {
// src: PC_PDB_2019 0x142a4d010: sRSMEyeColor. One definition, two functions: its dynamic initializer 0x142a4d010 and its atexit
// destructor 0x142bb3070.
SettingT<GameSettingCollection> sRSMEyeColor("sRSMEyeColor", "Eye Color");
}   // namespace ns_init_sRSMEyeColor

// @f4 0x142a4d070
namespace ns_init_sRSMEyeDepth {
// src: PC_PDB_2019 0x142a4d070: sRSMEyeDepth. One definition, two functions: its dynamic initializer 0x142a4d070 and its atexit
// destructor 0x142bb30b0.
SettingT<GameSettingCollection> sRSMEyeDepth("sRSMEyeDepth", "Eye Depth");
}   // namespace ns_init_sRSMEyeDepth

// @f4 0x142a4d0d0
namespace ns_init_sRSMEyeHeight {
// src: PC_PDB_2019 0x142a4d0d0: sRSMEyeHeight. One definition, two functions: its dynamic initializer 0x142a4d0d0 and its atexit
// destructor 0x142bb30f0.
SettingT<GameSettingCollection> sRSMEyeHeight("sRSMEyeHeight", "Eye Height");
}   // namespace ns_init_sRSMEyeHeight

// @f4 0x142a4d130
namespace ns_init_sRSMEyeSocketLowerColor {
// src: PC_PDB_2019 0x142a4d130: sRSMEyeSocketLowerColor. One definition, two functions: its dynamic initializer 0x142a4d130 and its atexit
// destructor 0x142bb3130.
SettingT<GameSettingCollection> sRSMEyeSocketLowerColor("sRSMEyeSocketLowerColor", "Eye Tint");
}   // namespace ns_init_sRSMEyeSocketLowerColor

// @f4 0x142a4d190
namespace ns_init_sRSMEyeSocketUpperColor {
// src: PC_PDB_2019 0x142a4d190: sRSMEyeSocketUpperColor. One definition, two functions: its dynamic initializer 0x142a4d190 and its atexit
// destructor 0x142bb3170.
SettingT<GameSettingCollection> sRSMEyeSocketUpperColor("sRSMEyeSocketUpperColor", "Eye Shadow");
}   // namespace ns_init_sRSMEyeSocketUpperColor

// @f4 0x142a4d1f0
namespace ns_init_sRSMEyeTypes {
// src: PC_PDB_2019 0x142a4d1f0: sRSMEyeTypes. One definition, two functions: its dynamic initializer 0x142a4d1f0 and its atexit
// destructor 0x142bb31b0.
SettingT<GameSettingCollection> sRSMEyeTypes("sRSMEyeTypes", "Eye Shape");
}   // namespace ns_init_sRSMEyeTypes

// @f4 0x142a4d250
namespace ns_init_sRSMEyeWidth {
// src: PC_PDB_2019 0x142a4d250: sRSMEyeWidth. One definition, two functions: its dynamic initializer 0x142a4d250 and its atexit
// destructor 0x142bb31f0.
SettingT<GameSettingCollection> sRSMEyeWidth("sRSMEyeWidth", "Eye Width");
}   // namespace ns_init_sRSMEyeWidth

// @f4 0x142a4d2b0
namespace ns_init_sRSMEyelinerColor {
// src: PC_PDB_2019 0x142a4d2b0: sRSMEyelinerColor. One definition, two functions: its dynamic initializer 0x142a4d2b0 and its atexit
// destructor 0x142bb3230.
SettingT<GameSettingCollection> sRSMEyelinerColor("sRSMEyelinerColor", "Eyeliner Color");
}   // namespace ns_init_sRSMEyelinerColor

// @f4 0x142a4d310
namespace ns_init_sRSMEyes {
// src: PC_PDB_2019 0x142a4d310: sRSMEyes. One definition, two functions: its dynamic initializer 0x142a4d310 and its atexit
// destructor 0x142bb3270.
SettingT<GameSettingCollection> sRSMEyes("sRSMEyes", "Eyes");
}   // namespace ns_init_sRSMEyes

// @f4 0x142a4d370
namespace ns_init_sRSMFace {
// src: PC_PDB_2019 0x142a4d370: sRSMFace. One definition, two functions: its dynamic initializer 0x142a4d370 and its atexit
// destructor 0x142bb32b0.
SettingT<GameSettingCollection> sRSMFace("sRSMFace", "Face");
}   // namespace ns_init_sRSMFace

// @f4 0x142a4d3d0
namespace ns_init_sRSMFacialHairColorPresets {
// src: PC_PDB_2019 0x142a4d3d0: sRSMFacialHairColorPresets. One definition, two functions: its dynamic initializer 0x142a4d3d0 and its atexit
// destructor 0x142bb32f0.
SettingT<GameSettingCollection> sRSMFacialHairColorPresets("sRSMFacialHairColorPresets", "Facial Hair Color");
}   // namespace ns_init_sRSMFacialHairColorPresets

// @f4 0x142a4d430
namespace ns_init_sRSMFacialHairPresets {
// src: PC_PDB_2019 0x142a4d430: sRSMFacialHairPresets. One definition, two functions: its dynamic initializer 0x142a4d430 and its atexit
// destructor 0x142bb3330.
SettingT<GameSettingCollection> sRSMFacialHairPresets("sRSMFacialHairPresets", "Facial Hair");
}   // namespace ns_init_sRSMFacialHairPresets

// @f4 0x142a4d490
namespace ns_init_sRSMForeheadColor {
// src: PC_PDB_2019 0x142a4d490: sRSMForeheadColor. One definition, two functions: its dynamic initializer 0x142a4d490 and its atexit
// destructor 0x142bb3370.
SettingT<GameSettingCollection> sRSMForeheadColor("sRSMForeheadColor", "Forehead Color");
}   // namespace ns_init_sRSMForeheadColor

// @f4 0x142a4d4f0
namespace ns_init_sRSMHair {
// src: PC_PDB_2019 0x142a4d4f0: sRSMHair. One definition, two functions: its dynamic initializer 0x142a4d4f0 and its atexit
// destructor 0x142bb33b0.
SettingT<GameSettingCollection> sRSMHair("sRSMHair", "Hair");
}   // namespace ns_init_sRSMHair

// @f4 0x142a4d550
namespace ns_init_sRSMHairColorPresets {
// src: PC_PDB_2019 0x142a4d550: sRSMHairColorPresets. One definition, two functions: its dynamic initializer 0x142a4d550 and its atexit
// destructor 0x142bb33f0.
SettingT<GameSettingCollection> sRSMHairColorPresets("sRSMHairColorPresets", "Hair Color");
}   // namespace ns_init_sRSMHairColorPresets

// @f4 0x142a4d5b0
namespace ns_init_sRSMHairPresets {
// src: PC_PDB_2019 0x142a4d5b0: sRSMHairPresets. One definition, two functions: its dynamic initializer 0x142a4d5b0 and its atexit
// destructor 0x142bb3430.
SettingT<GameSettingCollection> sRSMHairPresets("sRSMHairPresets", "Hair");
}   // namespace ns_init_sRSMHairPresets

// @f4 0x142a4d610
namespace ns_init_sRSMHead {
// src: PC_PDB_2019 0x142a4d610: sRSMHead. One definition, two functions: its dynamic initializer 0x142a4d610 and its atexit
// destructor 0x142bb3470.
SettingT<GameSettingCollection> sRSMHead("sRSMHead", "Head");
}   // namespace ns_init_sRSMHead

// @f4 0x142a4d670
namespace ns_init_sRSMHeadPresets {
// src: PC_PDB_2019 0x142a4d670: sRSMHeadPresets. One definition, two functions: its dynamic initializer 0x142a4d670 and its atexit
// destructor 0x142bb34b0.
SettingT<GameSettingCollection> sRSMHeadPresets("sRSMHeadPresets", "Presets");
}   // namespace ns_init_sRSMHeadPresets

// @f4 0x142a4d6d0
namespace ns_init_sRSMJawForward {
// src: PC_PDB_2019 0x142a4d6d0: sRSMJawForward. One definition, two functions: its dynamic initializer 0x142a4d6d0 and its atexit
// destructor 0x142bb34f0.
SettingT<GameSettingCollection> sRSMJawForward("sRSMJawForward", "Jaw Forward");
}   // namespace ns_init_sRSMJawForward

// @f4 0x142a4d730
namespace ns_init_sRSMJawHeight {
// src: PC_PDB_2019 0x142a4d730: sRSMJawHeight. One definition, two functions: its dynamic initializer 0x142a4d730 and its atexit
// destructor 0x142bb3530.
SettingT<GameSettingCollection> sRSMJawHeight("sRSMJawHeight", "Jaw Height");
}   // namespace ns_init_sRSMJawHeight

// @f4 0x142a4d790
namespace ns_init_sRSMJawWidth {
// src: PC_PDB_2019 0x142a4d790: sRSMJawWidth. One definition, two functions: its dynamic initializer 0x142a4d790 and its atexit
// destructor 0x142bb3570.
SettingT<GameSettingCollection> sRSMJawWidth("sRSMJawWidth", "Jaw Width");
}   // namespace ns_init_sRSMJawWidth

// @f4 0x142a4d7f0
namespace ns_init_sRSMLaughLines {
// src: PC_PDB_2019 0x142a4d7f0: sRSMLaughLines. One definition, two functions: its dynamic initializer 0x142a4d7f0 and its atexit
// destructor 0x142bb35b0.
SettingT<GameSettingCollection> sRSMLaughLines("sRSMLaughLines", "Laugh Lines");
}   // namespace ns_init_sRSMLaughLines

// @f4 0x142a4d850
namespace ns_init_sRSMLipColor {
// src: PC_PDB_2019 0x142a4d850: sRSMLipColor. One definition, two functions: its dynamic initializer 0x142a4d850 and its atexit
// destructor 0x142bb35f0.
SettingT<GameSettingCollection> sRSMLipColor("sRSMLipColor", "Lip Color");
}   // namespace ns_init_sRSMLipColor

// @f4 0x142a4d8b0
namespace ns_init_sRSMMouth {
// src: PC_PDB_2019 0x142a4d8b0: sRSMMouth. One definition, two functions: its dynamic initializer 0x142a4d8b0 and its atexit
// destructor 0x142bb3630.
SettingT<GameSettingCollection> sRSMMouth("sRSMMouth", "Mouth");
}   // namespace ns_init_sRSMMouth

// @f4 0x142a4d910
namespace ns_init_sRSMMouthForward {
// src: PC_PDB_2019 0x142a4d910: sRSMMouthForward. One definition, two functions: its dynamic initializer 0x142a4d910 and its atexit
// destructor 0x142bb3670.
SettingT<GameSettingCollection> sRSMMouthForward("sRSMMouthForward", "Mouth Forward");
}   // namespace ns_init_sRSMMouthForward

// @f4 0x142a4d970
namespace ns_init_sRSMMouthHeight {
// src: PC_PDB_2019 0x142a4d970: sRSMMouthHeight. One definition, two functions: its dynamic initializer 0x142a4d970 and its atexit
// destructor 0x142bb36b0.
SettingT<GameSettingCollection> sRSMMouthHeight("sRSMMouthHeight", "Mouth Height");
}   // namespace ns_init_sRSMMouthHeight

// @f4 0x142a4d9d0
namespace ns_init_sRSMMouthTypes {
// src: PC_PDB_2019 0x142a4d9d0: sRSMMouthTypes. One definition, two functions: its dynamic initializer 0x142a4d9d0 and its atexit
// destructor 0x142bb36f0.
SettingT<GameSettingCollection> sRSMMouthTypes("sRSMMouthTypes", "Mouth Shape");
}   // namespace ns_init_sRSMMouthTypes

// @f4 0x142a4da30
namespace ns_init_sRSMName {
// src: PC_PDB_2019 0x142a4da30: sRSMName. One definition, two functions: its dynamic initializer 0x142a4da30 and its atexit
// destructor 0x142bb3730.
SettingT<GameSettingCollection> sRSMName("sRSMName", "Name");
}   // namespace ns_init_sRSMName

// @f4 0x142a4da90
namespace ns_init_sRSMNameWarning {
// src: PC_PDB_2019 0x142a4da90: sRSMNameWarning. One definition, two functions: its dynamic initializer 0x142a4da90 and its atexit
// destructor 0x142bb3770.
SettingT<GameSettingCollection> sRSMNameWarning("sRSMNameWarning", "Rename character.");
}   // namespace ns_init_sRSMNameWarning

// @f4 0x142a4daf0
namespace ns_init_sRSMNeckColor {
// src: PC_PDB_2019 0x142a4daf0: sRSMNeckColor. One definition, two functions: its dynamic initializer 0x142a4daf0 and its atexit
// destructor 0x142bb37b0.
SettingT<GameSettingCollection> sRSMNeckColor("sRSMNeckColor", "Neck Color");
}   // namespace ns_init_sRSMNeckColor

// @f4 0x142a4db50
namespace ns_init_sRSMNoseColor {
// src: PC_PDB_2019 0x142a4db50: sRSMNoseColor. One definition, two functions: its dynamic initializer 0x142a4db50 and its atexit
// destructor 0x142bb37f0.
SettingT<GameSettingCollection> sRSMNoseColor("sRSMNoseColor", "Nose Color");
}   // namespace ns_init_sRSMNoseColor

// @f4 0x142a4dbb0
namespace ns_init_sRSMNoseHeight {
// src: PC_PDB_2019 0x142a4dbb0: sRSMNoseHeight. One definition, two functions: its dynamic initializer 0x142a4dbb0 and its atexit
// destructor 0x142bb3830.
SettingT<GameSettingCollection> sRSMNoseHeight("sRSMNoseHeight", "Nose Height");
}   // namespace ns_init_sRSMNoseHeight

// @f4 0x142a4dc10
namespace ns_init_sRSMNoseLength {
// src: PC_PDB_2019 0x142a4dc10: sRSMNoseLength. One definition, two functions: its dynamic initializer 0x142a4dc10 and its atexit
// destructor 0x142bb3870.
SettingT<GameSettingCollection> sRSMNoseLength("sRSMNoseLength", "Nose Length");
}   // namespace ns_init_sRSMNoseLength

// @f4 0x142a4dc70
namespace ns_init_sRSMNoseTypes {
// src: PC_PDB_2019 0x142a4dc70: sRSMNoseTypes. One definition, two functions: its dynamic initializer 0x142a4dc70 and its atexit
// destructor 0x142bb38b0.
SettingT<GameSettingCollection> sRSMNoseTypes("sRSMNoseTypes", "Nose Type");
}   // namespace ns_init_sRSMNoseTypes

// @f4 0x142a4dcd0
namespace ns_init_sRSMPaint {
// src: PC_PDB_2019 0x142a4dcd0: sRSMPaint. One definition, two functions: its dynamic initializer 0x142a4dcd0 and its atexit
// destructor 0x142bb38f0.
SettingT<GameSettingCollection> sRSMPaint("sRSMPaint", "War Paint");
}   // namespace ns_init_sRSMPaint

// @f4 0x142a4dd30
namespace ns_init_sRSMPaintColor {
// src: PC_PDB_2019 0x142a4dd30: sRSMPaintColor. One definition, two functions: its dynamic initializer 0x142a4dd30 and its atexit
// destructor 0x142bb3930.
SettingT<GameSettingCollection> sRSMPaintColor("sRSMPaintColor", "War Paint Color");
}   // namespace ns_init_sRSMPaintColor

// @f4 0x142a4dd90
namespace ns_init_sRSMRace {
// src: PC_PDB_2019 0x142a4dd90: sRSMRace. One definition, two functions: its dynamic initializer 0x142a4dd90 and its atexit
// destructor 0x142bb3970.
SettingT<GameSettingCollection> sRSMRace("sRSMRace", "Race");
}   // namespace ns_init_sRSMRace

// @f4 0x142a4ddf0
namespace ns_init_sRSMScars {
// src: PC_PDB_2019 0x142a4ddf0: sRSMScars. One definition, two functions: its dynamic initializer 0x142a4ddf0 and its atexit
// destructor 0x142bb39b0.
SettingT<GameSettingCollection> sRSMScars("sRSMScars", "Scars");
}   // namespace ns_init_sRSMScars

// @f4 0x142a4de50
namespace ns_init_sRSMSex {
// src: PC_PDB_2019 0x142a4de50: sRSMSex. One definition, two functions: its dynamic initializer 0x142a4de50 and its atexit
// destructor 0x142bb39f0.
SettingT<GameSettingCollection> sRSMSex("sRSMSex", "Sex");
}   // namespace ns_init_sRSMSex

// @f4 0x142a4deb0
namespace ns_init_sRSMSkinColor {
// src: PC_PDB_2019 0x142a4deb0: sRSMSkinColor. One definition, two functions: its dynamic initializer 0x142a4deb0 and its atexit
// destructor 0x142bb3a30.
SettingT<GameSettingCollection> sRSMSkinColor("sRSMSkinColor", "Skin Tone");
}   // namespace ns_init_sRSMSkinColor

// @f4 0x142a4df10
namespace ns_init_sRSMTone {
// src: PC_PDB_2019 0x142a4df10: sRSMTone. One definition, two functions: its dynamic initializer 0x142a4df10 and its atexit
// destructor 0x142bb3a70.
SettingT<GameSettingCollection> sRSMTone("sRSMTone", "Skin Tone");
}   // namespace ns_init_sRSMTone

// @f4 0x142a4df70
namespace ns_init_sRSMWeight {
// src: PC_PDB_2019 0x142a4df70: sRSMWeight. One definition, two functions: its dynamic initializer 0x142a4df70 and its atexit
// destructor 0x142bb3ab0.
SettingT<GameSettingCollection> sRSMWeight("sRSMWeight", "Weight");
}   // namespace ns_init_sRSMWeight

// @f4 0x142a4dfd0
namespace ns_init_sRadSoundTierThresholds {
// src: PC_PDB_2019 0x142a4dfd0: sRadSoundTierThresholds. One definition, two functions: its dynamic initializer 0x142a4dfd0 and its atexit
// destructor 0x142bb3af0.
SettingT<GameSettingCollection> sRadSoundTierThresholds("sRadSoundTierThresholds", "1,5,10,17,25,35");
}   // namespace ns_init_sRadSoundTierThresholds

// @f4 0x142a4e030
namespace ns_init_sRadioSignalLost {
// src: PC_PDB_2019 0x142a4e030: sRadioSignalLost. One definition, two functions: its dynamic initializer 0x142a4e030 and its atexit
// destructor 0x142bb3b30.
SettingT<GameSettingCollection> sRadioSignalLost("sRadioSignalLost", "%s signal lost.");
}   // namespace ns_init_sRadioSignalLost

// @f4 0x142a4e090
namespace ns_init_sRadioStationDefaultName {
// src: PC_PDB_2019 0x142a4e090: sRadioStationDefaultName. One definition, two functions: its dynamic initializer 0x142a4e090 and its atexit
// destructor 0x142bb3b70.
SettingT<GameSettingCollection> sRadioStationDefaultName("sRadioStationDefaultName", "Radio");
}   // namespace ns_init_sRadioStationDefaultName

// @f4 0x142a4e0f0
namespace ns_init_sRadioStationDiscovered {
// src: PC_PDB_2019 0x142a4e0f0: sRadioStationDiscovered. One definition, two functions: its dynamic initializer 0x142a4e0f0 and its atexit
// destructor 0x142bb3bb0.
SettingT<GameSettingCollection> sRadioStationDiscovered("sRadioStationDiscovered", "%s signal found.");
}   // namespace ns_init_sRadioStationDiscovered

// @f4 0x142a4e150
namespace ns_init_sRangeText {
// src: PC_PDB_2019 0x142a4e150: sRangeText. One definition, two functions: its dynamic initializer 0x142a4e150 and its atexit
// destructor 0x142bb3bf0.
SettingT<GameSettingCollection> sRangeText("sRangeText", "Range");
}   // namespace ns_init_sRangeText

// @f4 0x142a4e1b0
namespace ns_init_sRanksText {
// src: PC_PDB_2019 0x142a4e1b0: sRanksText. One definition, two functions: its dynamic initializer 0x142a4e1b0 and its atexit
// destructor 0x142bb3c30.
SettingT<GameSettingCollection> sRanksText("sRanksText", "Ranks");
}   // namespace ns_init_sRanksText

// @f4 0x142a4e210
namespace ns_init_sRead {
// src: PC_PDB_2019 0x142a4e210: sRead. One definition, two functions: its dynamic initializer 0x142a4e210 and its atexit
// destructor 0x142bb3c70.
SettingT<GameSettingCollection> sRead("sRead", "Read");
}   // namespace ns_init_sRead

// @f4 0x142a4e270
namespace ns_init_sRemoteActivation {
// src: PC_PDB_2019 0x142a4e270: sRemoteActivation. One definition, two functions: its dynamic initializer 0x142a4e270 and its atexit
// destructor 0x142bb3cb0.
SettingT<GameSettingCollection> sRemoteActivation("sRemoteActivation", "This object is activated from somewhere else.");
}   // namespace ns_init_sRemoteActivation

// @f4 0x142a4e2d0
namespace ns_init_sRemove {
// src: PC_PDB_2019 0x142a4e2d0: sRemove. One definition, two functions: its dynamic initializer 0x142a4e2d0 and its atexit
// destructor 0x142bb3cf0.
SettingT<GameSettingCollection> sRemove("sRemove", "Remove");
}   // namespace ns_init_sRemove

// @f4 0x142a4e330
namespace ns_init_sRemoveCrimeGold {
// src: PC_PDB_2019 0x142a4e330: sRemoveCrimeGold. One definition, two functions: its dynamic initializer 0x142a4e330 and its atexit
// destructor 0x142bb3d30.
SettingT<GameSettingCollection> sRemoveCrimeGold("sRemoveCrimeGold", "crimegold removed from");
}   // namespace ns_init_sRemoveCrimeGold

// @f4 0x142a4e390
namespace ns_init_sRemoveItemfromInventory {
// src: PC_PDB_2019 0x142a4e390: sRemoveItemfromInventory. One definition, two functions: its dynamic initializer 0x142a4e390 and its atexit
// destructor 0x142bb3d70.
SettingT<GameSettingCollection> sRemoveItemfromInventory("sRemoveItemfromInventory", "Removed");
}   // namespace ns_init_sRemoveItemfromInventory

// @f4 0x142a4e3f0
namespace ns_init_sRenameItem {
// src: PC_PDB_2019 0x142a4e3f0: sRenameItem. One definition, two functions: its dynamic initializer 0x142a4e3f0 and its atexit
// destructor 0x142bb3db0.
SettingT<GameSettingCollection> sRenameItem("sRenameItem", "Rename Item");
}   // namespace ns_init_sRenameItem

// @f4 0x142a4e450
namespace ns_init_sRepair {
// src: PC_PDB_2019 0x142a4e450: sRepair. One definition, two functions: its dynamic initializer 0x142a4e450 and its atexit
// destructor 0x142bb3df0.
SettingT<GameSettingCollection> sRepair("sRepair", "REPAIR");
}   // namespace ns_init_sRepair

// @f4 0x142a4e4b0
namespace ns_init_sRepairAllItems {
// src: PC_PDB_2019 0x142a4e4b0: sRepairAllItems. One definition, two functions: its dynamic initializer 0x142a4e4b0 and its atexit
// destructor 0x142bb3e30.
SettingT<GameSettingCollection> sRepairAllItems("sRepairAllItems", "Repair All (%d)");
}   // namespace ns_init_sRepairAllItems

// @f4 0x142a4e510
namespace ns_init_sRepairCost {
// src: PC_PDB_2019 0x142a4e510: sRepairCost. One definition, two functions: its dynamic initializer 0x142a4e510 and its atexit
// destructor 0x142bb3e70.
SettingT<GameSettingCollection> sRepairCost("sRepairCost", "Cost: %d caps");
}   // namespace ns_init_sRepairCost

// @f4 0x142a4e570
namespace ns_init_sRepairItem {
// src: PC_PDB_2019 0x142a4e570: sRepairItem. One definition, two functions: its dynamic initializer 0x142a4e570 and its atexit
// destructor 0x142bb3eb0.
SettingT<GameSettingCollection> sRepairItem("sRepairItem", "Repair");
}   // namespace ns_init_sRepairItem

// @f4 0x142a4e5d0
namespace ns_init_sRepairServicesTitle {
// src: PC_PDB_2019 0x142a4e5d0: sRepairServicesTitle. One definition, two functions: its dynamic initializer 0x142a4e5d0 and its atexit
// destructor 0x142bb3ef0.
SettingT<GameSettingCollection> sRepairServicesTitle("sRepairServicesTitle", "Repair Services");
}   // namespace ns_init_sRepairServicesTitle

// @f4 0x142a4e630
namespace ns_init_sRepairSkill {
// src: PC_PDB_2019 0x142a4e630: sRepairSkill. One definition, two functions: its dynamic initializer 0x142a4e630 and its atexit
// destructor 0x142bb3f30.
SettingT<GameSettingCollection> sRepairSkill("sRepairSkill", "Repair Skill");
}   // namespace ns_init_sRepairSkill

// @f4 0x142a4e690
namespace ns_init_sRepairSkillTooLow {
// src: PC_PDB_2019 0x142a4e690: sRepairSkillTooLow. One definition, two functions: its dynamic initializer 0x142a4e690 and its atexit
// destructor 0x142bb3f70.
SettingT<GameSettingCollection> sRepairSkillTooLow("sRepairSkillTooLow", "%d%s REPAIR SKILL NEEDED");
}   // namespace ns_init_sRepairSkillTooLow

// @f4 0x142a4e6f0
namespace ns_init_sRequiredComponents {
// src: PC_PDB_2019 0x142a4e6f0: sRequiredComponents. One definition, two functions: its dynamic initializer 0x142a4e6f0 and its atexit
// destructor 0x142bb3fb0.
SettingT<GameSettingCollection> sRequiredComponents("sRequiredComponents", "Required Components");
}   // namespace ns_init_sRequiredComponents

// @f4 0x142a4e750
namespace ns_init_sRequirements {
// src: PC_PDB_2019 0x142a4e750: sRequirements. One definition, two functions: its dynamic initializer 0x142a4e750 and its atexit
// destructor 0x142bb3ff0.
SettingT<GameSettingCollection> sRequirements("sRequirements", "Requirements");
}   // namespace ns_init_sRequirements

// @f4 0x142a4e7b0
namespace ns_init_sRequirementsNone {
// src: PC_PDB_2019 0x142a4e7b0: sRequirementsNone. One definition, two functions: its dynamic initializer 0x142a4e7b0 and its atexit
// destructor 0x142bb4030.
SettingT<GameSettingCollection> sRequirementsNone("sRequirementsNone", "none");
}   // namespace ns_init_sRequirementsNone

// @f4 0x142a4e810
namespace ns_init_sRequirementsText {
// src: PC_PDB_2019 0x142a4e810: sRequirementsText. One definition, two functions: its dynamic initializer 0x142a4e810 and its atexit
// destructor 0x142bb4070.
SettingT<GameSettingCollection> sRequirementsText("sRequirementsText", "Requires: ");
}   // namespace ns_init_sRequirementsText

// @f4 0x142a4e870
namespace ns_init_sRestartBecauseContentRemoved {
// src: PC_PDB_2019 0x142a4e870: sRestartBecauseContentRemoved. One definition, two functions: its dynamic initializer 0x142a4e870 and its atexit
// destructor 0x142bb40b0.
SettingT<GameSettingCollection> sRestartBecauseContentRemoved("sRestartBecauseContentRemoved", "The game must restart now because downloaded content has been removed.");
}   // namespace ns_init_sRestartBecauseContentRemoved

// @f4 0x142a4e8d0
namespace ns_init_sRestartSignedOut {
// src: PC_PDB_2019 0x142a4e8d0: sRestartSignedOut. One definition, two functions: its dynamic initializer 0x142a4e8d0 and its atexit
// destructor 0x142bb40f0.
SettingT<GameSettingCollection> sRestartSignedOut("sRestartSignedOut", "You have signed out of your profile and will now be returned to the main menu.");
}   // namespace ns_init_sRestartSignedOut

// @f4 0x142a4e930
namespace ns_init_sRestartToUseNewContent {
// src: PC_PDB_2019 0x142a4e930: sRestartToUseNewContent. One definition, two functions: its dynamic initializer 0x142a4e930 and its atexit
// destructor 0x142bb4130.
SettingT<GameSettingCollection> sRestartToUseNewContent("sRestartToUseNewContent", "New content has been added.  You will need to restart to use this content.  All unsaved progress will be lost.");
}   // namespace ns_init_sRestartToUseNewContent

// @f4 0x142a4e990
namespace ns_init_sRestartToUseProfileContent {
// src: PC_PDB_2019 0x142a4e990: sRestartToUseProfileContent. One definition, two functions: its dynamic initializer 0x142a4e990 and its atexit
// destructor 0x142bb4170.
SettingT<GameSettingCollection> sRestartToUseProfileContent("sRestartToUseProfileContent", "In order to use the downloaded content associated with this profile, you will need to restart.");
}   // namespace ns_init_sRestartToUseProfileContent

// @f4 0x142a4e9f0
namespace ns_init_sRestoration {
// src: PC_PDB_2019 0x142a4e9f0: sRestoration. One definition, two functions: its dynamic initializer 0x142a4e9f0 and its atexit
// destructor 0x142bb41b0.
SettingT<GameSettingCollection> sRestoration("sRestoration", "RESTORATION");
}   // namespace ns_init_sRestoration

// @f4 0x142a4ea50
namespace ns_init_sReturn {
// src: PC_PDB_2019 0x142a4ea50: sReturn. One definition, two functions: its dynamic initializer 0x142a4ea50 and its atexit
// destructor 0x142bb41f0.
SettingT<GameSettingCollection> sReturn("sReturn", "Return");
}   // namespace ns_init_sReturn

// @f4 0x142a4eab0
namespace ns_init_sRewardXP {
// src: PC_PDB_2019 0x142a4eab0: sRewardXP. One definition, two functions: its dynamic initializer 0x142a4eab0 and its atexit
// destructor 0x142bb4230.
SettingT<GameSettingCollection> sRewardXP("sRewardXP", "Experience Points Earned");
}   // namespace ns_init_sRewardXP

// @f4 0x142a4eb10
namespace ns_init_sRewardXPIcon {
// src: PC_PDB_2019 0x142a4eb10: sRewardXPIcon. One definition, two functions: its dynamic initializer 0x142a4eb10 and its atexit
// destructor 0x142bb4270.
SettingT<GameSettingCollection> sRewardXPIcon("sRewardXPIcon", "Interface\\Shared\\Messages\\glow_XP_Gain.dds");
}   // namespace ns_init_sRewardXPIcon

// @f4 0x142a4eb70
namespace ns_init_sRide {
// src: PC_PDB_2019 0x142a4eb70: sRide. One definition, two functions: its dynamic initializer 0x142a4eb70 and its atexit
// destructor 0x142bb42b0.
SettingT<GameSettingCollection> sRide("sRide", "Ride");
}   // namespace ns_init_sRide

// @f4 0x142a4ebd0
namespace ns_init_sSaveFailed {
// src: PC_PDB_2019 0x142a4ebd0: sSaveFailed. One definition, two functions: its dynamic initializer 0x142a4ebd0 and its atexit
// destructor 0x142bb42f0.
SettingT<GameSettingCollection> sSaveFailed("sSaveFailed", "Save failed.");
}   // namespace ns_init_sSaveFailed

// @f4 0x142a4ec30
namespace ns_init_sSaveGameContentIsMissing {
// src: PC_PDB_2019 0x142a4ec30: sSaveGameContentIsMissing. One definition, two functions: its dynamic initializer 0x142a4ec30 and its atexit
// destructor 0x142bb4330.
SettingT<GameSettingCollection> sSaveGameContentIsMissing("sSaveGameContentIsMissing", "This save relies on content that is no longer present. Some objects may no longer be available. Continue Loading?");
}   // namespace ns_init_sSaveGameContentIsMissing

// @f4 0x142a4ec90
namespace ns_init_sSaveGameCorrupt {
// src: PC_PDB_2019 0x142a4ec90: sSaveGameCorrupt. One definition, two functions: its dynamic initializer 0x142a4ec90 and its atexit
// destructor 0x142bb4370.
SettingT<GameSettingCollection> sSaveGameCorrupt("sSaveGameCorrupt", "SAVE CORRUPT");
}   // namespace ns_init_sSaveGameCorrupt

// @f4 0x142a4ecf0
namespace ns_init_sSaveGameCorruptMenuMessage {
// src: PC_PDB_2019 0x142a4ecf0: sSaveGameCorruptMenuMessage. One definition, two functions: its dynamic initializer 0x142a4ecf0 and its atexit
// destructor 0x142bb43b0.
SettingT<GameSettingCollection> sSaveGameCorruptMenuMessage("sSaveGameCorruptMenuMessage", "The save game is corrupt and cannot be loaded.");
}   // namespace ns_init_sSaveGameCorruptMenuMessage

// @f4 0x142a4ed50
namespace ns_init_sSaveGameIsCorrupt {
// src: PC_PDB_2019 0x142a4ed50: sSaveGameIsCorrupt. One definition, two functions: its dynamic initializer 0x142a4ed50 and its atexit
// destructor 0x142bb43f0.
SettingT<GameSettingCollection> sSaveGameIsCorrupt("sSaveGameIsCorrupt", "The save game is corrupt.  Returning to game.");
}   // namespace ns_init_sSaveGameIsCorrupt

// @f4 0x142a4edb0
namespace ns_init_sSaveGameNoLongerAvailable {
// src: PC_PDB_2019 0x142a4edb0: sSaveGameNoLongerAvailable. One definition, two functions: its dynamic initializer 0x142a4edb0 and its atexit
// destructor 0x142bb4430.
SettingT<GameSettingCollection> sSaveGameNoLongerAvailable("sSaveGameNoLongerAvailable", "The save game is no longer available.  Returning to game.");
}   // namespace ns_init_sSaveGameNoLongerAvailable

// @f4 0x142a4ee10
namespace ns_init_sSaveGameNoMasterFilesFound {
// src: PC_PDB_2019 0x142a4ee10: sSaveGameNoMasterFilesFound. One definition, two functions: its dynamic initializer 0x142a4ee10 and its atexit
// destructor 0x142bb4470.
SettingT<GameSettingCollection> sSaveGameNoMasterFilesFound("sSaveGameNoMasterFilesFound", "None of the master files used in this save game are loaded.  Returning to game.");
}   // namespace ns_init_sSaveGameNoMasterFilesFound

// @f4 0x142a4ee70
namespace ns_init_sSaveGameOldVersion {
// src: PC_PDB_2019 0x142a4ee70: sSaveGameOldVersion. One definition, two functions: its dynamic initializer 0x142a4ee70 and its atexit
// destructor 0x142bb44b0.
SettingT<GameSettingCollection> sSaveGameOldVersion("sSaveGameOldVersion", "SAVE OBSOLETE");
}   // namespace ns_init_sSaveGameOldVersion

// @f4 0x142a4eed0
namespace ns_init_sSaveNotAvailable {
// src: PC_PDB_2019 0x142a4eed0: sSaveNotAvailable. One definition, two functions: its dynamic initializer 0x142a4eed0 and its atexit
// destructor 0x142bb44f0.
SettingT<GameSettingCollection> sSaveNotAvailable("sSaveNotAvailable", "No valid save game found.");
}   // namespace ns_init_sSaveNotAvailable

// @f4 0x142a4ef30
namespace ns_init_sSaveOverSaveGame {
// src: PC_PDB_2019 0x142a4ef30: sSaveOverSaveGame. One definition, two functions: its dynamic initializer 0x142a4ef30 and its atexit
// destructor 0x142bb4530.
SettingT<GameSettingCollection> sSaveOverSaveGame("sSaveOverSaveGame", "Are you sure you want to overwrite this save game?");
}   // namespace ns_init_sSaveOverSaveGame

// @f4 0x142a4ef90
namespace ns_init_sSaveSuccessful {
// src: PC_PDB_2019 0x142a4ef90: sSaveSuccessful. One definition, two functions: its dynamic initializer 0x142a4ef90 and its atexit
// destructor 0x142bb4570.
SettingT<GameSettingCollection> sSaveSuccessful("sSaveSuccessful", "Save successful.");
}   // namespace ns_init_sSaveSuccessful

// @f4 0x142a4eff0
namespace ns_init_sSceneBlockingActorActivation {
// src: PC_PDB_2019 0x142a4eff0: sSceneBlockingActorActivation. One definition, two functions: its dynamic initializer 0x142a4eff0 and its atexit
// destructor 0x142bb45b0.
SettingT<GameSettingCollection> sSceneBlockingActorActivation("sSceneBlockingActorActivation", "This person is in a conversation.");
}   // namespace ns_init_sSceneBlockingActorActivation

// @f4 0x142a4f050
namespace ns_init_sScrapItem {
// src: PC_PDB_2019 0x142a4f050: sScrapItem. One definition, two functions: its dynamic initializer 0x142a4f050 and its atexit
// destructor 0x142bb45f0.
SettingT<GameSettingCollection> sScrapItem("sScrapItem", "Scrap item?");
}   // namespace ns_init_sScrapItem

// @f4 0x142a4f0b0
namespace ns_init_sScrollEquipped {
// src: PC_PDB_2019 0x142a4f0b0: sScrollEquipped. One definition, two functions: its dynamic initializer 0x142a4f0b0 and its atexit
// destructor 0x142bb4630.
SettingT<GameSettingCollection> sScrollEquipped("sScrollEquipped", " equipped.");
}   // namespace ns_init_sScrollEquipped

// @f4 0x142a4f110
namespace ns_init_sScrolls {
// src: PC_PDB_2019 0x142a4f110: sScrolls. One definition, two functions: its dynamic initializer 0x142a4f110 and its atexit
// destructor 0x142bb4670.
SettingT<GameSettingCollection> sScrolls("sScrolls", "SCROLLS");
}   // namespace ns_init_sScrolls

// @f4 0x142a4f170
namespace ns_init_sSearch {
// src: PC_PDB_2019 0x142a4f170: sSearch. One definition, two functions: its dynamic initializer 0x142a4f170 and its atexit
// destructor 0x142bb46b0.
SettingT<GameSettingCollection> sSearch("sSearch", "Search");
}   // namespace ns_init_sSearch

// @f4 0x142a4f1d0
namespace ns_init_sSelect {
// src: PC_PDB_2019 0x142a4f1d0: sSelect. One definition, two functions: its dynamic initializer 0x142a4f1d0 and its atexit
// destructor 0x142bb46f0.
SettingT<GameSettingCollection> sSelect("sSelect", "Select");
}   // namespace ns_init_sSelect

// @f4 0x142a4f230
namespace ns_init_sSelectBotToMod {
// src: PC_PDB_2019 0x142a4f230: sSelectBotToMod. One definition, two functions: its dynamic initializer 0x142a4f230 and its atexit
// destructor 0x142bb4730.
SettingT<GameSettingCollection> sSelectBotToMod("sSelectBotToMod", "Select Bot:");
}   // namespace ns_init_sSelectBotToMod

// @f4 0x142a4f290
namespace ns_init_sSelectItemToRepair {
// src: PC_PDB_2019 0x142a4f290: sSelectItemToRepair. One definition, two functions: its dynamic initializer 0x142a4f290 and its atexit
// destructor 0x142bb4770.
SettingT<GameSettingCollection> sSelectItemToRepair("sSelectItemToRepair", "CHOOSE ITEM TO REPAIR WITH");
}   // namespace ns_init_sSelectItemToRepair

// @f4 0x142a4f2f0
namespace ns_init_sSelfRange {
// src: PC_PDB_2019 0x142a4f2f0: sSelfRange. One definition, two functions: its dynamic initializer 0x142a4f2f0 and its atexit
// destructor 0x142bb47b0.
SettingT<GameSettingCollection> sSelfRange("sSelfRange", "Self");
}   // namespace ns_init_sSelfRange

// @f4 0x142a4f350
namespace ns_init_sServeSentenceQuestion {
// src: PC_PDB_2019 0x142a4f350: sServeSentenceQuestion. One definition, two functions: its dynamic initializer 0x142a4f350 and its atexit
// destructor 0x142bb47f0.
SettingT<GameSettingCollection> sServeSentenceQuestion("sServeSentenceQuestion", "Do you want to serve your time in jail?");
}   // namespace ns_init_sServeSentenceQuestion

// @f4 0x142a4f3b0
namespace ns_init_sServeTimeQuestion {
// src: PC_PDB_2019 0x142a4f3b0: sServeTimeQuestion. One definition, two functions: its dynamic initializer 0x142a4f3b0 and its atexit
// destructor 0x142bb4830.
SettingT<GameSettingCollection> sServeTimeQuestion("sServeTimeQuestion", "Do you just want to serve your time?");
}   // namespace ns_init_sServeTimeQuestion

// @f4 0x142a4f410
namespace ns_init_sSexFemale {
// src: PC_PDB_2019 0x142a4f410: sSexFemale. One definition, two functions: its dynamic initializer 0x142a4f410 and its atexit
// destructor 0x142bb4870.
SettingT<GameSettingCollection> sSexFemale("sSexFemale", "female");
}   // namespace ns_init_sSexFemale

// @f4 0x142a4f470
namespace ns_init_sSexFemalePossessive {
// src: PC_PDB_2019 0x142a4f470: sSexFemalePossessive. One definition, two functions: its dynamic initializer 0x142a4f470 and its atexit
// destructor 0x142bb48b0.
SettingT<GameSettingCollection> sSexFemalePossessive("sSexFemalePossessive", "her");
}   // namespace ns_init_sSexFemalePossessive

// @f4 0x142a4f4d0
namespace ns_init_sSexFemalePronoun {
// src: PC_PDB_2019 0x142a4f4d0: sSexFemalePronoun. One definition, two functions: its dynamic initializer 0x142a4f4d0 and its atexit
// destructor 0x142bb48f0.
SettingT<GameSettingCollection> sSexFemalePronoun("sSexFemalePronoun", "she");
}   // namespace ns_init_sSexFemalePronoun

// @f4 0x142a4f530
namespace ns_init_sSexMale {
// src: PC_PDB_2019 0x142a4f530: sSexMale. One definition, two functions: its dynamic initializer 0x142a4f530 and its atexit
// destructor 0x142bb4930.
SettingT<GameSettingCollection> sSexMale("sSexMale", "male");
}   // namespace ns_init_sSexMale

// @f4 0x142a4f590
namespace ns_init_sSexMalePossessive {
// src: PC_PDB_2019 0x142a4f590: sSexMalePossessive. One definition, two functions: its dynamic initializer 0x142a4f590 and its atexit
// destructor 0x142bb4970.
SettingT<GameSettingCollection> sSexMalePossessive("sSexMalePossessive", "his");
}   // namespace ns_init_sSexMalePossessive

// @f4 0x142a4f5f0
namespace ns_init_sSexMalePronoun {
// src: PC_PDB_2019 0x142a4f5f0: sSexMalePronoun. One definition, two functions: its dynamic initializer 0x142a4f5f0 and its atexit
// destructor 0x142bb49b0.
SettingT<GameSettingCollection> sSexMalePronoun("sSexMalePronoun", "he");
}   // namespace ns_init_sSexMalePronoun

// @f4 0x142a4f650
namespace ns_init_sShoutAdded {
// src: PC_PDB_2019 0x142a4f650: sShoutAdded. One definition, two functions: its dynamic initializer 0x142a4f650 and its atexit
// destructor 0x142bb49f0.
SettingT<GameSettingCollection> sShoutAdded("sShoutAdded", "Word of Power Learned");
}   // namespace ns_init_sShoutAdded

// @f4 0x142a4f6b0
namespace ns_init_sShouts {
// src: PC_PDB_2019 0x142a4f6b0: sShouts. One definition, two functions: its dynamic initializer 0x142a4f6b0 and its atexit
// destructor 0x142bb4a30.
SettingT<GameSettingCollection> sShouts("sShouts", "SHOUTS");
}   // namespace ns_init_sShouts

// @f4 0x142a4f710
namespace ns_init_sSit {
// src: PC_PDB_2019 0x142a4f710: sSit. One definition, two functions: its dynamic initializer 0x142a4f710 and its atexit
// destructor 0x142bb4a70.
SettingT<GameSettingCollection> sSit("sSit", "Sit");
}   // namespace ns_init_sSit

// @f4 0x142a4f770
namespace ns_init_sSkillIncreased {
// src: PC_PDB_2019 0x142a4f770: sSkillIncreased. One definition, two functions: its dynamic initializer 0x142a4f770 and its atexit
// destructor 0x142bb4ab0.
SettingT<GameSettingCollection> sSkillIncreased("sSkillIncreased", "%s Increased to %i");
}   // namespace ns_init_sSkillIncreased

// @f4 0x142a4f7d0
namespace ns_init_sSmall {
// src: PC_PDB_2019 0x142a4f7d0: sSmall. One definition, two functions: its dynamic initializer 0x142a4f7d0 and its atexit
// destructor 0x142bb4af0.
SettingT<GameSettingCollection> sSmall("sSmall", "Small");
}   // namespace ns_init_sSmall

// @f4 0x142a4f830
namespace ns_init_sSmithingConfirm {
// src: PC_PDB_2019 0x142a4f830: sSmithingConfirm. One definition, two functions: its dynamic initializer 0x142a4f830 and its atexit
// destructor 0x142bb4b30.
SettingT<GameSettingCollection> sSmithingConfirm("sSmithingConfirm", "Do you want to improve this item?");
}   // namespace ns_init_sSmithingConfirm

// @f4 0x142a4f890
namespace ns_init_sSmithingMenuDescription {
// src: PC_PDB_2019 0x142a4f890: sSmithingMenuDescription. One definition, two functions: its dynamic initializer 0x142a4f890 and its atexit
// destructor 0x142bb4b70.
SettingT<GameSettingCollection> sSmithingMenuDescription("sSmithingMenuDescription", "Choose an item to improve");
}   // namespace ns_init_sSmithingMenuDescription

// @f4 0x142a4f8f0
namespace ns_init_sSneakAttack {
// src: PC_PDB_2019 0x142a4f8f0: sSneakAttack. One definition, two functions: its dynamic initializer 0x142a4f8f0 and its atexit
// destructor 0x142bb4bb0.
SettingT<GameSettingCollection> sSneakAttack("sSneakAttack", "Sneak Attack on");
}   // namespace ns_init_sSneakAttack

// @f4 0x142a4f950
namespace ns_init_sSneakCaution {
// src: PC_PDB_2019 0x142a4f950: sSneakCaution. One definition, two functions: its dynamic initializer 0x142a4f950 and its atexit
// destructor 0x142bb4bf0.
SettingT<GameSettingCollection> sSneakCaution("sSneakCaution", "CAUTION");
}   // namespace ns_init_sSneakCaution

// @f4 0x142a4f9b0
namespace ns_init_sSneakDanger {
// src: PC_PDB_2019 0x142a4f9b0: sSneakDanger. One definition, two functions: its dynamic initializer 0x142a4f9b0 and its atexit
// destructor 0x142bb4c30.
SettingT<GameSettingCollection> sSneakDanger("sSneakDanger", "DANGER");
}   // namespace ns_init_sSneakDanger

// @f4 0x142a4fa10
namespace ns_init_sSneakDetected {
// src: PC_PDB_2019 0x142a4fa10: sSneakDetected. One definition, two functions: its dynamic initializer 0x142a4fa10 and its atexit
// destructor 0x142bb4c70.
SettingT<GameSettingCollection> sSneakDetected("sSneakDetected", "DETECTED");
}   // namespace ns_init_sSneakDetected

// @f4 0x142a4fa70
namespace ns_init_sSneakHidden {
// src: PC_PDB_2019 0x142a4fa70: sSneakHidden. One definition, two functions: its dynamic initializer 0x142a4fa70 and its atexit
// destructor 0x142bb4cb0.
SettingT<GameSettingCollection> sSneakHidden("sSneakHidden", "HIDDEN");
}   // namespace ns_init_sSneakHidden

// @f4 0x142a4fad0
namespace ns_init_sSortMethod {
// src: PC_PDB_2019 0x142a4fad0: sSortMethod. One definition, two functions: its dynamic initializer 0x142a4fad0 and its atexit
// destructor 0x142bb4cf0.
SettingT<GameSettingCollection> sSortMethod("sSortMethod", "Sort");
}   // namespace ns_init_sSortMethod

// @f4 0x142a4fb30
namespace ns_init_sSoulCaptured {
// src: PC_PDB_2019 0x142a4fb30: sSoulCaptured. One definition, two functions: its dynamic initializer 0x142a4fb30 and its atexit
// destructor 0x142bb4d30.
SettingT<GameSettingCollection> sSoulCaptured("sSoulCaptured", "You have captured a soul!");
}   // namespace ns_init_sSoulCaptured

// @f4 0x142a4fb90
namespace ns_init_sSoulGem {
// src: PC_PDB_2019 0x142a4fb90: sSoulGem. One definition, two functions: its dynamic initializer 0x142a4fb90 and its atexit
// destructor 0x142bb4d70.
SettingT<GameSettingCollection> sSoulGem("sSoulGem", "Soul Gem");
}   // namespace ns_init_sSoulGem

// @f4 0x142a4fbf0
namespace ns_init_sSoulGemTooSmall {
// src: PC_PDB_2019 0x142a4fbf0: sSoulGemTooSmall. One definition, two functions: its dynamic initializer 0x142a4fbf0 and its atexit
// destructor 0x142bb4db0.
SettingT<GameSettingCollection> sSoulGemTooSmall("sSoulGemTooSmall", "There is no Soul Gem large enough to capture the soul.");
}   // namespace ns_init_sSoulGemTooSmall

// @f4 0x142a4fc50
namespace ns_init_sSoulGems {
// src: PC_PDB_2019 0x142a4fc50: sSoulGems. One definition, two functions: its dynamic initializer 0x142a4fc50 and its atexit
// destructor 0x142bb4df0.
SettingT<GameSettingCollection> sSoulGems("sSoulGems", "SOUL GEMS");
}   // namespace ns_init_sSoulGems

// @f4 0x142a4fcb0
namespace ns_init_sSpace {
// src: PC_PDB_2019 0x142a4fcb0: sSpace. One definition, two functions: its dynamic initializer 0x142a4fcb0 and its atexit
// destructor 0x142bb4e30.
SettingT<GameSettingCollection> sSpace("sSpace", " ");
}   // namespace ns_init_sSpace

// @f4 0x142a4fd10
namespace ns_init_sSpeechChallengeFailed {
// src: PC_PDB_2019 0x142a4fd10: sSpeechChallengeFailed. One definition, two functions: its dynamic initializer 0x142a4fd10 and its atexit
// destructor 0x142bb4e70.
SettingT<GameSettingCollection> sSpeechChallengeFailed("sSpeechChallengeFailed", "Persuasion Attempt Failed");
}   // namespace ns_init_sSpeechChallengeFailed

// @f4 0x142a4fd70
namespace ns_init_sSpellAdded {
// src: PC_PDB_2019 0x142a4fd70: sSpellAdded. One definition, two functions: its dynamic initializer 0x142a4fd70 and its atexit
// destructor 0x142bb4eb0.
SettingT<GameSettingCollection> sSpellAdded("sSpellAdded", "New Spell Learned");
}   // namespace ns_init_sSpellAdded

// @f4 0x142a4fdd0
namespace ns_init_sStatsPlayerAP {
// src: PC_PDB_2019 0x142a4fdd0: sStatsPlayerAP. One definition, two functions: its dynamic initializer 0x142a4fdd0 and its atexit
// destructor 0x142bb4ef0.
SettingT<GameSettingCollection> sStatsPlayerAP("sStatsPlayerAP", "AP");
}   // namespace ns_init_sStatsPlayerAP

// @f4 0x142a4fe30
namespace ns_init_sStatsPlayerHealth {
// src: PC_PDB_2019 0x142a4fe30: sStatsPlayerHealth. One definition, two functions: its dynamic initializer 0x142a4fe30 and its atexit
// destructor 0x142bb4f30.
SettingT<GameSettingCollection> sStatsPlayerHealth("sStatsPlayerHealth", "HP");
}   // namespace ns_init_sStatsPlayerHealth

// @f4 0x142a4fe90
namespace ns_init_sStatsPlayerLevel {
// src: PC_PDB_2019 0x142a4fe90: sStatsPlayerLevel. One definition, two functions: its dynamic initializer 0x142a4fe90 and its atexit
// destructor 0x142bb4f70.
SettingT<GameSettingCollection> sStatsPlayerLevel("sStatsPlayerLevel", "Level");
}   // namespace ns_init_sStatsPlayerLevel

// @f4 0x142a4fef0
namespace ns_init_sStatsPlayerXP {
// src: PC_PDB_2019 0x142a4fef0: sStatsPlayerXP. One definition, two functions: its dynamic initializer 0x142a4fef0 and its atexit
// destructor 0x142bb4fb0.
SettingT<GameSettingCollection> sStatsPlayerXP("sStatsPlayerXP", "XP");
}   // namespace ns_init_sStatsPlayerXP

// @f4 0x142a4ff50
namespace ns_init_sSteal {
// src: PC_PDB_2019 0x142a4ff50: sSteal. One definition, two functions: its dynamic initializer 0x142a4ff50 and its atexit
// destructor 0x142bb4ff0.
SettingT<GameSettingCollection> sSteal("sSteal", "Steal");
}   // namespace ns_init_sSteal

// @f4 0x142a4ffb0
namespace ns_init_sStealAttack {
// src: PC_PDB_2019 0x142a4ffb0: sStealAttack. One definition, two functions: its dynamic initializer 0x142a4ffb0 and its atexit
// destructor 0x142bb5030.
SettingT<GameSettingCollection> sStealAttack("sStealAttack", "You've been caught stealing. The owner is now hostile.");
}   // namespace ns_init_sStealAttack

// @f4 0x142a50010
namespace ns_init_sStealFrom {
// src: PC_PDB_2019 0x142a50010: sStealFrom. One definition, two functions: its dynamic initializer 0x142a50010 and its atexit
// destructor 0x142bb5070.
SettingT<GameSettingCollection> sStealFrom("sStealFrom", "Steal from");
}   // namespace ns_init_sStealFrom

// @f4 0x142a50070
namespace ns_init_sStealHorse {
// src: PC_PDB_2019 0x142a50070: sStealHorse. One definition, two functions: its dynamic initializer 0x142a50070 and its atexit
// destructor 0x142bb50b0.
SettingT<GameSettingCollection> sStealHorse("sStealHorse", "Do you want to steal this horse?");
}   // namespace ns_init_sStealHorse

// @f4 0x142a500d0
namespace ns_init_sStealTakeBack {
// src: PC_PDB_2019 0x142a500d0: sStealTakeBack. One definition, two functions: its dynamic initializer 0x142a500d0 and its atexit
// destructor 0x142bb50f0.
SettingT<GameSettingCollection> sStealTakeBack("sStealTakeBack", "You've been caught stealing. The owner will try to take the item back.");
}   // namespace ns_init_sStealTakeBack

// @f4 0x142a50130
namespace ns_init_sSteel {
// src: PC_PDB_2019 0x142a50130: sSteel. One definition, two functions: its dynamic initializer 0x142a50130 and its atexit
// destructor 0x142bb5130.
SettingT<GameSettingCollection> sSteel("sSteel", "STEEL");
}   // namespace ns_init_sSteel

// @f4 0x142a50190
namespace ns_init_sStopTape {
// src: PC_PDB_2019 0x142a50190: sStopTape. One definition, two functions: its dynamic initializer 0x142a50190 and its atexit
// destructor 0x142bb5170.
SettingT<GameSettingCollection> sStopTape("sStopTape", "Stop Tape");
}   // namespace ns_init_sStopTape

// @f4 0x142a501f0
namespace ns_init_sStudded {
// src: PC_PDB_2019 0x142a501f0: sStudded. One definition, two functions: its dynamic initializer 0x142a501f0 and its atexit
// destructor 0x142bb51b0.
SettingT<GameSettingCollection> sStudded("sStudded", "STUDDED");
}   // namespace ns_init_sStudded

// @f4 0x142a50250
namespace ns_init_sSuccessfulSneakAttackEnd {
// src: PC_PDB_2019 0x142a50250: sSuccessfulSneakAttackEnd. One definition, two functions: its dynamic initializer 0x142a50250 and its atexit
// destructor 0x142bb51f0.
SettingT<GameSettingCollection> sSuccessfulSneakAttackEnd("sSuccessfulSneakAttackEnd", "X damage!");
}   // namespace ns_init_sSuccessfulSneakAttackEnd

// @f4 0x142a502b0
namespace ns_init_sSuccessfulSneakAttackMain {
// src: PC_PDB_2019 0x142a502b0: sSuccessfulSneakAttackMain. One definition, two functions: its dynamic initializer 0x142a502b0 and its atexit
// destructor 0x142bb5230.
SettingT<GameSettingCollection> sSuccessfulSneakAttackMain("sSuccessfulSneakAttackMain", "Sneak attack for ");
}   // namespace ns_init_sSuccessfulSneakAttackMain

// @f4 0x142a50310
namespace ns_init_sSurvivalString {
// src: PC_PDB_2019 0x142a50310: sSurvivalString. One definition, two functions: its dynamic initializer 0x142a50310 and its atexit
// destructor 0x142bb5270.
SettingT<GameSettingCollection> sSurvivalString("sSurvivalString", "Survival");
}   // namespace ns_init_sSurvivalString

// @f4 0x142a50370
namespace ns_init_sTake {
// src: PC_PDB_2019 0x142a50370: sTake. One definition, two functions: its dynamic initializer 0x142a50370 and its atexit
// destructor 0x142bb52b0.
SettingT<GameSettingCollection> sTake("sTake", "Take");
}   // namespace ns_init_sTake

// @f4 0x142a503d0
namespace ns_init_sTakeAll {
// src: PC_PDB_2019 0x142a503d0: sTakeAll. One definition, two functions: its dynamic initializer 0x142a503d0 and its atexit
// destructor 0x142bb52f0.
SettingT<GameSettingCollection> sTakeAll("sTakeAll", "Take All");
}   // namespace ns_init_sTakeAll

// @f4 0x142a50430
namespace ns_init_sTalk {
// src: PC_PDB_2019 0x142a50430: sTalk. One definition, two functions: its dynamic initializer 0x142a50430 and its atexit
// destructor 0x142bb5330.
SettingT<GameSettingCollection> sTalk("sTalk", "Talk");
}   // namespace ns_init_sTalk

// @f4 0x142a50490
namespace ns_init_sTargetRange {
// src: PC_PDB_2019 0x142a50490: sTargetRange. One definition, two functions: its dynamic initializer 0x142a50490 and its atexit
// destructor 0x142bb5370.
SettingT<GameSettingCollection> sTargetRange("sTargetRange", "Target");
}   // namespace ns_init_sTargetRange

// @f4 0x142a504f0
namespace ns_init_sTeammateCantGiveOutfit {
// src: PC_PDB_2019 0x142a504f0: sTeammateCantGiveOutfit. One definition, two functions: its dynamic initializer 0x142a504f0 and its atexit
// destructor 0x142bb53b0.
SettingT<GameSettingCollection> sTeammateCantGiveOutfit("sTeammateCantGiveOutfit", "Your teammate already owns that armor.");
}   // namespace ns_init_sTeammateCantGiveOutfit

// @f4 0x142a50550
namespace ns_init_sTeammateCantTakeOutfit {
// src: PC_PDB_2019 0x142a50550: sTeammateCantTakeOutfit. One definition, two functions: its dynamic initializer 0x142a50550 and its atexit
// destructor 0x142bb53f0.
SettingT<GameSettingCollection> sTeammateCantTakeOutfit("sTeammateCantTakeOutfit", "You can't take your teammate's starting armor.");
}   // namespace ns_init_sTeammateCantTakeOutfit

// @f4 0x142a505b0
namespace ns_init_sTeammateOverencumbered {
// src: PC_PDB_2019 0x142a505b0: sTeammateOverencumbered. One definition, two functions: its dynamic initializer 0x142a505b0 and its atexit
// destructor 0x142bb5430.
SettingT<GameSettingCollection> sTeammateOverencumbered("sTeammateOverencumbered", "can't carry any more.");
}   // namespace ns_init_sTeammateOverencumbered

// @f4 0x142a50610
namespace ns_init_sTerminalChooseHolotape {
// src: PC_PDB_2019 0x142a50610: sTerminalChooseHolotape. One definition, two functions: its dynamic initializer 0x142a50610 and its atexit
// destructor 0x142bb5470.
SettingT<GameSettingCollection> sTerminalChooseHolotape("sTerminalChooseHolotape", "Choose Holotape To Load");
}   // namespace ns_init_sTerminalChooseHolotape

// @f4 0x142a50670
namespace ns_init_sTerminalLoadHolotape {
// src: PC_PDB_2019 0x142a50670: sTerminalLoadHolotape. One definition, two functions: its dynamic initializer 0x142a50670 and its atexit
// destructor 0x142bb54b0.
SettingT<GameSettingCollection> sTerminalLoadHolotape("sTerminalLoadHolotape", "Load Holotape");
}   // namespace ns_init_sTerminalLoadHolotape

// @f4 0x142a506d0
namespace ns_init_sTerminalLockout {
// src: PC_PDB_2019 0x142a506d0: sTerminalLockout. One definition, two functions: its dynamic initializer 0x142a506d0 and its atexit
// destructor 0x142bb54f0.
SettingT<GameSettingCollection> sTerminalLockout("sTerminalLockout", "This terminal has locked you out.");
}   // namespace ns_init_sTerminalLockout

// @f4 0x142a50730
namespace ns_init_sTerminalLogin {
// src: PC_PDB_2019 0x142a50730: sTerminalLogin. One definition, two functions: its dynamic initializer 0x142a50730 and its atexit
// destructor 0x142bb5530.
SettingT<GameSettingCollection> sTerminalLogin("sTerminalLogin", "LOGIN ADMIN");
}   // namespace ns_init_sTerminalLogin

// @f4 0x142a50790
namespace ns_init_sTerminalNoHolotapes {
// src: PC_PDB_2019 0x142a50790: sTerminalNoHolotapes. One definition, two functions: its dynamic initializer 0x142a50790 and its atexit
// destructor 0x142bb5570.
SettingT<GameSettingCollection> sTerminalNoHolotapes("sTerminalNoHolotapes", "You have no holotapes in your inventory.");
}   // namespace ns_init_sTerminalNoHolotapes

// @f4 0x142a507f0
namespace ns_init_sTerminalPasswordRequired {
// src: PC_PDB_2019 0x142a507f0: sTerminalPasswordRequired. One definition, two functions: its dynamic initializer 0x142a507f0 and its atexit
// destructor 0x142bb55b0.
SettingT<GameSettingCollection> sTerminalPasswordRequired("sTerminalPasswordRequired", "Password Required");
}   // namespace ns_init_sTerminalPasswordRequired

// @f4 0x142a50850
namespace ns_init_sTo {
// src: PC_PDB_2019 0x142a50850: sTo. One definition, two functions: its dynamic initializer 0x142a50850 and its atexit
// destructor 0x142bb55f0.
SettingT<GameSettingCollection> sTo("sTo", "To");
}   // namespace ns_init_sTo

// @f4 0x142a508b0
namespace ns_init_sTouchRange {
// src: PC_PDB_2019 0x142a508b0: sTouchRange. One definition, two functions: its dynamic initializer 0x142a508b0 and its atexit
// destructor 0x142bb5630.
SettingT<GameSettingCollection> sTouchRange("sTouchRange", "Strike");
}   // namespace ns_init_sTouchRange

// @f4 0x142a50910
namespace ns_init_sTrespassing {
// src: PC_PDB_2019 0x142a50910: sTrespassing. One definition, two functions: its dynamic initializer 0x142a50910 and its atexit
// destructor 0x142bb5670.
SettingT<GameSettingCollection> sTrespassing("sTrespassing", "You're currently trespassing. Owner will become hostile if you stay.");
}   // namespace ns_init_sTrespassing

// @f4 0x142a50970
namespace ns_init_sUnequipItemOnPlayer {
// src: PC_PDB_2019 0x142a50970: sUnequipItemOnPlayer. One definition, two functions: its dynamic initializer 0x142a50970 and its atexit
// destructor 0x142bb56b0.
SettingT<GameSettingCollection> sUnequipItemOnPlayer("sUnequipItemOnPlayer", "was unequipped");
}   // namespace ns_init_sUnequipItemOnPlayer

// @f4 0x142a509d0
namespace ns_init_sUnlock {
// src: PC_PDB_2019 0x142a509d0: sUnlock. One definition, two functions: its dynamic initializer 0x142a509d0 and its atexit
// destructor 0x142bb56f0.
SettingT<GameSettingCollection> sUnlock("sUnlock", "Unlock");
}   // namespace ns_init_sUnlock

// @f4 0x142a50a30
namespace ns_init_sUse {
// src: PC_PDB_2019 0x142a50a30: sUse. One definition, two functions: its dynamic initializer 0x142a50a30 and its atexit
// destructor 0x142bb5730.
SettingT<GameSettingCollection> sUse("sUse", "Use");
}   // namespace ns_init_sUse

// @f4 0x142a50a90
namespace ns_init_sVATSMessageLowAP {
// src: PC_PDB_2019 0x142a50a90: sVATSMessageLowAP. One definition, two functions: its dynamic initializer 0x142a50a90 and its atexit
// destructor 0x142bb5770.
SettingT<GameSettingCollection> sVATSMessageLowAP("sVATSMessageLowAP", "Not enough AP.");
}   // namespace ns_init_sVATSMessageLowAP

// @f4 0x142a50af0
namespace ns_init_sVATSMessageNoAmmo {
// src: PC_PDB_2019 0x142a50af0: sVATSMessageNoAmmo. One definition, two functions: its dynamic initializer 0x142a50af0 and its atexit
// destructor 0x142bb57b0.
SettingT<GameSettingCollection> sVATSMessageNoAmmo("sVATSMessageNoAmmo", "You don't have enough ammo.");
}   // namespace ns_init_sVATSMessageNoAmmo

// @f4 0x142a50b50
namespace ns_init_sVATSMessageZeroChance {
// src: PC_PDB_2019 0x142a50b50: sVATSMessageZeroChance. One definition, two functions: its dynamic initializer 0x142a50b50 and its atexit
// destructor 0x142bb57f0.
SettingT<GameSettingCollection> sVATSMessageZeroChance("sVATSMessageZeroChance", "You have zero chance to hit.");
}   // namespace ns_init_sVATSMessageZeroChance

// @f4 0x142a50bb0
namespace ns_init_sVATSMsgRemoveMeleeCommand {
// src: PC_PDB_2019 0x142a50bb0: sVATSMsgRemoveMeleeCommand. One definition, two functions: its dynamic initializer 0x142a50bb0 and its atexit
// destructor 0x142bb5830.
SettingT<GameSettingCollection> sVATSMsgRemoveMeleeCommand("sVATSMsgRemoveMeleeCommand", "Melee target out of range. Removing attack commands.");
}   // namespace ns_init_sVATSMsgRemoveMeleeCommand

// @f4 0x142a50c10
namespace ns_init_sVATSRestrictedTarget {
// src: PC_PDB_2019 0x142a50c10: sVATSRestrictedTarget. One definition, two functions: its dynamic initializer 0x142a50c10 and its atexit
// destructor 0x142bb5870.
SettingT<GameSettingCollection> sVATSRestrictedTarget("sVATSFollowerTarget", "Invalid Target.");
}   // namespace ns_init_sVATSRestrictedTarget

// @f4 0x142a50c70
namespace ns_init_sVDSGManual {
// src: PC_PDB_2019 0x142a50c70: sVDSGManual. One definition, two functions: its dynamic initializer 0x142a50c70 and its atexit
// destructor 0x142bb58b0.
SettingT<GameSettingCollection> sVDSGManual("sVDSGManual", "VDSG MANUAL");
}   // namespace ns_init_sVDSGManual

// @f4 0x142a50cd0
namespace ns_init_sVDSGPlate {
// src: PC_PDB_2019 0x142a50cd0: sVDSGPlate. One definition, two functions: its dynamic initializer 0x142a50cd0 and its atexit
// destructor 0x142bb58f0.
SettingT<GameSettingCollection> sVDSGPlate("sVDSGPlate", "VDSG Plate");
}   // namespace ns_init_sVDSGPlate

// @f4 0x142a50d30
namespace ns_init_sValue {
// src: PC_PDB_2019 0x142a50d30: sValue. One definition, two functions: its dynamic initializer 0x142a50d30 and its atexit
// destructor 0x142bb5930.
SettingT<GameSettingCollection> sValue("sValue", "Value");
}   // namespace ns_init_sValue

// @f4 0x142a50d90
namespace ns_init_sVatsAimed {
// src: PC_PDB_2019 0x142a50d90: sVatsAimed. One definition, two functions: its dynamic initializer 0x142a50d90 and its atexit
// destructor 0x142bb5970.
SettingT<GameSettingCollection> sVatsAimed("sVatsAimed", "Aimed");
}   // namespace ns_init_sVatsAimed

// @f4 0x142a50df0
namespace ns_init_sVatsAiming {
// src: PC_PDB_2019 0x142a50df0: sVatsAiming. One definition, two functions: its dynamic initializer 0x142a50df0 and its atexit
// destructor 0x142bb59b0.
SettingT<GameSettingCollection> sVatsAiming("sVatsAiming", "Aiming");
}   // namespace ns_init_sVatsAiming

// @f4 0x142a50e50
namespace ns_init_sVatsBodyPart {
// src: PC_PDB_2019 0x142a50e50: sVatsBodyPart. One definition, two functions: its dynamic initializer 0x142a50e50 and its atexit
// destructor 0x142bb59f0.
SettingT<GameSettingCollection> sVatsBodyPart("sVatsBodyPart", "Body Part");
}   // namespace ns_init_sVatsBodyPart

// @f4 0x142a50eb0
namespace ns_init_sVatsSelect {
// src: PC_PDB_2019 0x142a50eb0: sVatsSelect. One definition, two functions: its dynamic initializer 0x142a50eb0 and its atexit
// destructor 0x142bb5a30.
SettingT<GameSettingCollection> sVatsSelect("sVatsSelect", "Select");
}   // namespace ns_init_sVatsSelect

// @f4 0x142a50f10
namespace ns_init_sVatsTarget {
// src: PC_PDB_2019 0x142a50f10: sVatsTarget. One definition, two functions: its dynamic initializer 0x142a50f10 and its atexit
// destructor 0x142bb5a70.
SettingT<GameSettingCollection> sVatsTarget("sVatsTarget", "Target");
}   // namespace ns_init_sVatsTarget

// @f4 0x142a50f70
namespace ns_init_sWNPCConfirmCaravan {
// src: PC_PDB_2019 0x142a50f70: sWNPCConfirmCaravan. One definition, two functions: its dynamic initializer 0x142a50f70 and its atexit
// destructor 0x142bb5ab0.
SettingT<GameSettingCollection> sWNPCConfirmCaravan("sWorkshopNPCConfirmCaravan", "Assign caravan to %s?");
}   // namespace ns_init_sWNPCConfirmCaravan

// @f4 0x142a50fd0
namespace ns_init_sWNPCConfirmDefault {
// src: PC_PDB_2019 0x142a50fd0: sWNPCConfirmDefault. One definition, two functions: its dynamic initializer 0x142a50fd0 and its atexit
// destructor 0x142bb5af0.
SettingT<GameSettingCollection> sWNPCConfirmDefault("sWorkshopNPCConfirmDefault", "Confirm travel?");
}   // namespace ns_init_sWNPCConfirmDefault

// @f4 0x142a51030
namespace ns_init_sWNPCConfirmNewHome {
// src: PC_PDB_2019 0x142a51030: sWNPCConfirmNewHome. One definition, two functions: its dynamic initializer 0x142a51030 and its atexit
// destructor 0x142bb5b30.
SettingT<GameSettingCollection> sWNPCConfirmNewHome("sWorkshopNPCConfirmNewHome", "Set %s as new home?");
}   // namespace ns_init_sWNPCConfirmNewHome

// @f4 0x142a51090
namespace ns_init_sWNPCSendTo {
// src: PC_PDB_2019 0x142a51090: sWNPCSendTo. One definition, two functions: its dynamic initializer 0x142a51090 and its atexit
// destructor 0x142bb5b70.
SettingT<GameSettingCollection> sWNPCSendTo("sWNPCSendTo", "SEND %s TO");
}   // namespace ns_init_sWNPCSendTo

// @f4 0x142a510f0
namespace ns_init_sWaitHere {
// src: PC_PDB_2019 0x142a510f0: sWaitHere. One definition, two functions: its dynamic initializer 0x142a510f0 and its atexit
// destructor 0x142bb5bb0.
SettingT<GameSettingCollection> sWaitHere("sWaitHere", "Wait Here");
}   // namespace ns_init_sWaitHere

// @f4 0x142a51150
namespace ns_init_sWeaponBreak {
// src: PC_PDB_2019 0x142a51150: sWeaponBreak. One definition, two functions: its dynamic initializer 0x142a51150 and its atexit
// destructor 0x142bb5bf0.
SettingT<GameSettingCollection> sWeaponBreak("sWeaponBreak", "Your weapon has broken.");
}   // namespace ns_init_sWeaponBreak

// @f4 0x142a511b0
namespace ns_init_sWeaponEnchantments {
// src: PC_PDB_2019 0x142a511b0: sWeaponEnchantments. One definition, two functions: its dynamic initializer 0x142a511b0 and its atexit
// destructor 0x142bb5c30.
SettingT<GameSettingCollection> sWeaponEnchantments("sWeaponEnchantments", "WEAPON ENCHANTMENTS");
}   // namespace ns_init_sWeaponEnchantments

// @f4 0x142a51210
namespace ns_init_sWeaponSmithing {
// src: PC_PDB_2019 0x142a51210: sWeaponSmithing. One definition, two functions: its dynamic initializer 0x142a51210 and its atexit
// destructor 0x142bb5c70.
SettingT<GameSettingCollection> sWeaponSmithing("sWeaponSmithing", "Weapon Smithing");
}   // namespace ns_init_sWeaponSmithing

// @f4 0x142a51270
namespace ns_init_sWeapons {
// src: PC_PDB_2019 0x142a51270: sWeapons. One definition, two functions: its dynamic initializer 0x142a51270 and its atexit
// destructor 0x142bb5cb0.
SettingT<GameSettingCollection> sWeapons("sWeapons", "WEAPONS");
}   // namespace ns_init_sWeapons

// @f4 0x142a512d0
namespace ns_init_sWeight {
// src: PC_PDB_2019 0x142a512d0: sWeight. One definition, two functions: its dynamic initializer 0x142a512d0 and its atexit
// destructor 0x142bb5cf0.
SettingT<GameSettingCollection> sWeight("sWeight", "Weight");
}   // namespace ns_init_sWeight

// @f4 0x142a51330
namespace ns_init_sWitnessKilled {
// src: PC_PDB_2019 0x142a51330: sWitnessKilled. One definition, two functions: its dynamic initializer 0x142a51330 and its atexit
// destructor 0x142bb5d30.
SettingT<GameSettingCollection> sWitnessKilled("sWitnessKilled", "Last witness killed.");
}   // namespace ns_init_sWitnessKilled

// @f4 0x142a51390
namespace ns_init_sWood {
// src: PC_PDB_2019 0x142a51390: sWood. One definition, two functions: its dynamic initializer 0x142a51390 and its atexit
// destructor 0x142bb5d70.
SettingT<GameSettingCollection> sWood("sWood", "WOOD");
}   // namespace ns_init_sWood

// @f4 0x142a513f0
namespace ns_init_sWorkshopAutExitCanceledMessage {
// src: PC_PDB_2019 0x142a513f0: sWorkshopAutExitCanceledMessage. One definition, two functions: its dynamic initializer 0x142a513f0 and its atexit
// destructor 0x142bb5db0.
SettingT<GameSettingCollection> sWorkshopAutExitCanceledMessage("sWorkshopAutExitCanceledMessage", "Workshop auto exit canceled.");
}   // namespace ns_init_sWorkshopAutExitCanceledMessage

// @f4 0x142a51450
namespace ns_init_sWorkshopCanBuildNoMore {
// src: PC_PDB_2019 0x142a51450: sWorkshopCanBuildNoMore. One definition, two functions: its dynamic initializer 0x142a51450 and its atexit
// destructor 0x142bb5df0.
SettingT<GameSettingCollection> sWorkshopCanBuildNoMore("sWorkshopCanBuildNoMore", "Nothing more can be built.");
}   // namespace ns_init_sWorkshopCanBuildNoMore

// @f4 0x142a514b0
namespace ns_init_sWorkshopLeaveWorkshopModeMessage {
// src: PC_PDB_2019 0x142a514b0: sWorkshopLeaveWorkshopModeMessage. One definition, two functions: its dynamic initializer 0x142a514b0 and its atexit
// destructor 0x142bb5e30.
SettingT<GameSettingCollection> sWorkshopLeaveWorkshopModeMessage("sWorkshopLeaveWorkshopModeMessage", "Leaving Workshop mode.");
}   // namespace ns_init_sWorkshopLeaveWorkshopModeMessage

// @f4 0x142a51510
namespace ns_init_sWorkshopMenuPromptText {
// src: PC_PDB_2019 0x142a51510: sWorkshopMenuPromptText. One definition, two functions: its dynamic initializer 0x142a51510 and its atexit
// destructor 0x142bb5e70.
SettingT<GameSettingCollection> sWorkshopMenuPromptText("sWorkshopMenuPromptText", "Hold [TogglePOV] to open Workshop menu.");
}   // namespace ns_init_sWorkshopMenuPromptText

// @f4 0x142a51570
namespace ns_init_sWorkshopNPCCaravanFail {
// src: PC_PDB_2019 0x142a51570: sWorkshopNPCCaravanFail. One definition, two functions: its dynamic initializer 0x142a51570 and its atexit
// destructor 0x142bb5eb0.
SettingT<GameSettingCollection> sWorkshopNPCCaravanFail("sWorkshopNPCCaravanFail", "This person cannot be assigned to a caravan.");
}   // namespace ns_init_sWorkshopNPCCaravanFail

// @f4 0x142a515d0
namespace ns_init_sWorkshopNPCCommandFail {
// src: PC_PDB_2019 0x142a515d0: sWorkshopNPCCommandFail. One definition, two functions: its dynamic initializer 0x142a515d0 and its atexit
// destructor 0x142bb5ef0.
SettingT<GameSettingCollection> sWorkshopNPCCommandFail("sWorkshopNPCCommandFail", "This person cannot be commanded by you.");
}   // namespace ns_init_sWorkshopNPCCommandFail

// @f4 0x142a51630
namespace ns_init_sWorkshopNPCMoveFail {
// src: PC_PDB_2019 0x142a51630: sWorkshopNPCMoveFail. One definition, two functions: its dynamic initializer 0x142a51630 and its atexit
// destructor 0x142bb5f30.
SettingT<GameSettingCollection> sWorkshopNPCMoveFail("sWorkshopNPCMoveFail", "This person cannot be moved from this settlement.");
}   // namespace ns_init_sWorkshopNPCMoveFail

// @f4 0x142a51690
namespace ns_init_sWorkshopNotEnoughCopper {
// src: PC_PDB_2019 0x142a51690: sWorkshopNotEnoughCopper. One definition, two functions: its dynamic initializer 0x142a51690 and its atexit
// destructor 0x142bb5f70.
SettingT<GameSettingCollection> sWorkshopNotEnoughCopper("sWorkshopNotEnoughCopper", "You lack the required copper to string wire.");
}   // namespace ns_init_sWorkshopNotEnoughCopper

// @f4 0x142a516f0
namespace ns_init_sWorkshopOutsideBuildableAreaMessage {
// src: PC_PDB_2019 0x142a516f0: sWorkshopOutsideBuildableAreaMessage. One definition, two functions: its dynamic initializer 0x142a516f0 and its atexit
// destructor 0x142bb5fb0.
SettingT<GameSettingCollection> sWorkshopOutsideBuildableAreaMessage("sWorkshopOutsideBuildableAreaMessage", "Outside buildable area. Workshop Auto exit in %.0fs.");
}   // namespace ns_init_sWorkshopOutsideBuildableAreaMessage

// @f4 0x142a51750
namespace ns_init_sWorkshopThousandsAbbreviation {
// src: PC_PDB_2019 0x142a51750: sWorkshopThousandsAbbreviation. One definition, two functions: its dynamic initializer 0x142a51750 and its atexit
// destructor 0x142bb5ff0.
SettingT<GameSettingCollection> sWorkshopThousandsAbbreviation("sWorkshopThousandsAbbreviation", "K");
}   // namespace ns_init_sWorkshopThousandsAbbreviation

// @f4 0x142a517b0
namespace ns_init_sYes {
// src: PC_PDB_2019 0x142a517b0: sYes. One definition, two functions: its dynamic initializer 0x142a517b0 and its atexit
// destructor 0x142bb6030.
SettingT<GameSettingCollection> sYes("sYes", "Yes");
}   // namespace ns_init_sYes

// @f4 0x142a51810
namespace ns_init_sYesRestart {
// src: PC_PDB_2019 0x142a51810: sYesRestart. One definition, two functions: its dynamic initializer 0x142a51810 and its atexit
// destructor 0x142bb6070.
SettingT<GameSettingCollection> sYesRestart("sYesRestart", "Yes, restart the game.");
}   // namespace ns_init_sYesRestart

// @f4 0x142a51870
namespace ns_init_sYour {
// src: PC_PDB_2019 0x142a51870: sYour. One definition, two functions: its dynamic initializer 0x142a51870 and its atexit
// destructor 0x142bb60b0.
SettingT<GameSettingCollection> sYour("sYour", "Your");
}   // namespace ns_init_sYour

// @f4 0x142a518d0
namespace ns_init_uPerkVaultBoyCooldownTimeMS {
// src: PC_PDB_2019 0x142a518d0: uPerkVaultBoyCooldownTimeMS. One definition, two functions: its dynamic initializer 0x142a518d0 and its atexit
// destructor 0x142bb60f0.
SettingT<GameSettingCollection> uPerkVaultBoyCooldownTimeMS("uPerkVaultBoyCooldownTimeMS:Interface", 1000u);
}   // namespace ns_init_uPerkVaultBoyCooldownTimeMS

// @f4 0x142a51930
namespace ns_init_uSPECIALPoints {
// src: PC_PDB_2019 0x142a51930: uSPECIALPoints. One definition, two functions: its dynamic initializer 0x142a51930 and its atexit
// destructor 0x142bb6130.
SettingT<GameSettingCollection> uSPECIALPoints("uSPECIALPoints", 35u);
}   // namespace ns_init_uSPECIALPoints

// @f4 0x142ba9b30
namespace ns_atexit_bEnableConsoleMenuDuringSurvival {
// src: PC_PDB_2019 0x142a3ec20: bEnableConsoleMenuDuringSurvival. One definition, two functions: its dynamic initializer 0x142a3ec20 and its atexit
// destructor 0x142ba9b30.
SettingT<GameSettingCollection> bEnableConsoleMenuDuringSurvival("bEnableConsoleMenuDuringSurvival", false);
}   // namespace ns_atexit_bEnableConsoleMenuDuringSurvival

// @f4 0x142ba9b70
namespace ns_atexit_fArbUnits {
// src: PC_PDB_2019 0x142a3ec80: fArbUnits. One definition, two functions: its dynamic initializer 0x142a3ec80 and its atexit
// destructor 0x142ba9b70.
SettingT<GameSettingCollection> fArbUnits("fArbUnits", 100.0f);
}   // namespace ns_atexit_fArbUnits

// @f4 0x142ba9bb0
namespace ns_atexit_fCookingExpBase {
// src: PC_PDB_2019 0x142a3ecf0: fCookingExpBase. One definition, two functions: its dynamic initializer 0x142a3ecf0 and its atexit
// destructor 0x142ba9bb0.
SettingT<GameSettingCollection> fCookingExpBase("fCookingExpBase", 0.0f);
}   // namespace ns_atexit_fCookingExpBase

// @f4 0x142ba9bf0
namespace ns_atexit_fCookingExpMax {
// src: PC_PDB_2019 0x142a3ed60: fCookingExpMax. One definition, two functions: its dynamic initializer 0x142a3ed60 and its atexit
// destructor 0x142ba9bf0.
SettingT<GameSettingCollection> fCookingExpMax("fCookingExpMax", 200.0f);
}   // namespace ns_atexit_fCookingExpMax

// @f4 0x142ba9c30
namespace ns_atexit_fCookingExpMult {
// src: PC_PDB_2019 0x142a3edd0: fCookingExpMult. One definition, two functions: its dynamic initializer 0x142a3edd0 and its atexit
// destructor 0x142ba9c30.
SettingT<GameSettingCollection> fCookingExpMult("fCookingExpMult", 0.5f);
}   // namespace ns_atexit_fCookingExpMult

// @f4 0x142ba9c70
namespace ns_atexit_fCreditsScrollSpeed {
// src: PC_PDB_2019 0x142a3ee40: fCreditsScrollSpeed. One definition, two functions: its dynamic initializer 0x142a3ee40 and its atexit
// destructor 0x142ba9c70.
SettingT<GameSettingCollection> fCreditsScrollSpeed("fCreditsScrollSpeed", 1.0f);
}   // namespace ns_atexit_fCreditsScrollSpeed

// @f4 0x142ba9cb0
namespace ns_atexit_fDialogFocalDepthRange {
// src: PC_PDB_2019 0x142a3eeb0: fDialogFocalDepthRange. One definition, two functions: its dynamic initializer 0x142a3eeb0 and its atexit
// destructor 0x142ba9cb0.
SettingT<GameSettingCollection> fDialogFocalDepthRange("fDialogFocalDepthRange", 300.0f);
}   // namespace ns_atexit_fDialogFocalDepthRange

// @f4 0x142ba9cf0
namespace ns_atexit_fDialogFocalDepthStrength {
// src: PC_PDB_2019 0x142a3ef20: fDialogFocalDepthStrength. One definition, two functions: its dynamic initializer 0x142a3ef20 and its atexit
// destructor 0x142ba9cf0.
SettingT<GameSettingCollection> fDialogFocalDepthStrength("fDialogFocalDepthStrength", 0.65f);
}   // namespace ns_atexit_fDialogFocalDepthStrength

// @f4 0x142ba9d30
namespace ns_atexit_fDialogSpeechDelaySeconds {
// src: PC_PDB_2019 0x142a3ef90: fDialogSpeechDelaySeconds. One definition, two functions: its dynamic initializer 0x142a3ef90 and its atexit
// destructor 0x142ba9d30.
SettingT<GameSettingCollection> fDialogSpeechDelaySeconds("fDialogSpeechDelaySeconds", 2.0f);
}   // namespace ns_atexit_fDialogSpeechDelaySeconds

// @f4 0x142ba9d70
namespace ns_atexit_fDialogZoomInSeconds {
// src: PC_PDB_2019 0x142a3f000: fDialogZoomInSeconds. One definition, two functions: its dynamic initializer 0x142a3f000 and its atexit
// destructor 0x142ba9d70.
SettingT<GameSettingCollection> fDialogZoomInSeconds("fDialogZoomInSeconds", 1.5f);
}   // namespace ns_atexit_fDialogZoomInSeconds

// @f4 0x142ba9db0
namespace ns_atexit_fDialogZoomOutSeconds {
// src: PC_PDB_2019 0x142a3f070: fDialogZoomOutSeconds. One definition, two functions: its dynamic initializer 0x142a3f070 and its atexit
// destructor 0x142ba9db0.
SettingT<GameSettingCollection> fDialogZoomOutSeconds("fDialogZoomOutSeconds", 0.5f);
}   // namespace ns_atexit_fDialogZoomOutSeconds

// @f4 0x142ba9df0
namespace ns_atexit_fDoorMarkerDisplayHeight {
// src: PC_PDB_2019 0x142a3f0e0: fDoorMarkerDisplayHeight. One definition, two functions: its dynamic initializer 0x142a3f0e0 and its atexit
// destructor 0x142ba9df0.
SettingT<GameSettingCollection> fDoorMarkerDisplayHeight("fDoorMarkerDisplayHeight:Interface", 64.0f);
}   // namespace ns_atexit_fDoorMarkerDisplayHeight

// @f4 0x142ba9e30
namespace ns_atexit_fDoorMarkerHeightDiffLimit {
// src: PC_PDB_2019 0x142a3f150: fDoorMarkerHeightDiffLimit. One definition, two functions: its dynamic initializer 0x142a3f150 and its atexit
// destructor 0x142ba9e30.
SettingT<GameSettingCollection> fDoorMarkerHeightDiffLimit("fDoorMarkerHeightDiffLimit:Interface", 1024.0f);
}   // namespace ns_atexit_fDoorMarkerHeightDiffLimit

// @f4 0x142ba9e70
namespace ns_atexit_fFloatQuestMarkerFloatHeight {
// src: PC_PDB_2019 0x142a3f1c0: fFloatQuestMarkerFloatHeight. One definition, two functions: its dynamic initializer 0x142a3f1c0 and its atexit
// destructor 0x142ba9e70.
SettingT<GameSettingCollection> fFloatQuestMarkerFloatHeight("fFloatQuestMarkerFloatHeight", 20.0f);
}   // namespace ns_atexit_fFloatQuestMarkerFloatHeight

// @f4 0x142ba9eb0
namespace ns_atexit_fFloatQuestMarkerMaxDistance {
// src: PC_PDB_2019 0x142a3f230: fFloatQuestMarkerMaxDistance. One definition, two functions: its dynamic initializer 0x142a3f230 and its atexit
// destructor 0x142ba9eb0.
SettingT<GameSettingCollection> fFloatQuestMarkerMaxDistance("fFloatQuestMarkerMaxDistance", 2000.0f);
}   // namespace ns_atexit_fFloatQuestMarkerMaxDistance

// @f4 0x142ba9ef0
namespace ns_atexit_fFloatQuestMarkerMinDistance {
// src: PC_PDB_2019 0x142a3f2a0: fFloatQuestMarkerMinDistance. One definition, two functions: its dynamic initializer 0x142a3f2a0 and its atexit
// destructor 0x142ba9ef0.
SettingT<GameSettingCollection> fFloatQuestMarkerMinDistance("fFloatQuestMarkerMinDistance", 1000.0f);
}   // namespace ns_atexit_fFloatQuestMarkerMinDistance

// @f4 0x142ba9f30
namespace ns_atexit_fHUDCompassLocationMaxDist {
// src: PC_PDB_2019 0x142a3f310: fHUDCompassLocationMaxDist. One definition, two functions: its dynamic initializer 0x142a3f310 and its atexit
// destructor 0x142ba9f30.
SettingT<GameSettingCollection> fHUDCompassLocationMaxDist("fHUDCompassLocationMaxDist", 8000.0f);
}   // namespace ns_atexit_fHUDCompassLocationMaxDist

// @f4 0x142ba9f70
namespace ns_atexit_fLoadingWheelScale {
// src: PC_PDB_2019 0x142a3f380: fLoadingWheelScale. One definition, two functions: its dynamic initializer 0x142a3f380 and its atexit
// destructor 0x142ba9f70.
SettingT<GameSettingCollection> fLoadingWheelScale("fLoadingWheelScale", 2.0f);
}   // namespace ns_atexit_fLoadingWheelScale

// @f4 0x142ba9fb0
namespace ns_atexit_fMapMarkerMaxPercentSize {
// src: PC_PDB_2019 0x142a3f3f0: fMapMarkerMaxPercentSize. One definition, two functions: its dynamic initializer 0x142a3f3f0 and its atexit
// destructor 0x142ba9fb0.
SettingT<GameSettingCollection> fMapMarkerMaxPercentSize("fMapMarkerMaxPercentSize", 130.0f);
}   // namespace ns_atexit_fMapMarkerMaxPercentSize

// @f4 0x142ba9ff0
namespace ns_atexit_fMapMarkerMinFadeAlpha {
// src: PC_PDB_2019 0x142a3f460: fMapMarkerMinFadeAlpha. One definition, two functions: its dynamic initializer 0x142a3f460 and its atexit
// destructor 0x142ba9ff0.
SettingT<GameSettingCollection> fMapMarkerMinFadeAlpha("fMapMarkerMinFadeAlpha", 40.0f);
}   // namespace ns_atexit_fMapMarkerMinFadeAlpha

// @f4 0x142baa030
namespace ns_atexit_fMapMarkerMinPercentSize {
// src: PC_PDB_2019 0x142a3f4d0: fMapMarkerMinPercentSize. One definition, two functions: its dynamic initializer 0x142a3f4d0 and its atexit
// destructor 0x142baa030.
SettingT<GameSettingCollection> fMapMarkerMinPercentSize("fMapMarkerMinPercentSize", 90.0f);
}   // namespace ns_atexit_fMapMarkerMinPercentSize

// @f4 0x142baa070
namespace ns_atexit_fMaxSellMult {
// src: PC_PDB_2019 0x142a3f540: fMaxSellMult. One definition, two functions: its dynamic initializer 0x142a3f540 and its atexit
// destructor 0x142baa070.
SettingT<GameSettingCollection> fMaxSellMult("fMaxSellMult", 1.0f);
}   // namespace ns_atexit_fMaxSellMult

// @f4 0x142baa0b0
namespace ns_atexit_fMinBuyMult {
// src: PC_PDB_2019 0x142a3f5b0: fMinBuyMult. One definition, two functions: its dynamic initializer 0x142a3f5b0 and its atexit
// destructor 0x142baa0b0.
SettingT<GameSettingCollection> fMinBuyMult("fMinBuyMult", 1.0f);
}   // namespace ns_atexit_fMinBuyMult

// @f4 0x142baa0f0
namespace ns_atexit_fPerceptionCompassBase {
// src: PC_PDB_2019 0x142a3f620: fPerceptionCompassBase. One definition, two functions: its dynamic initializer 0x142a3f620 and its atexit
// destructor 0x142baa0f0.
SettingT<GameSettingCollection> fPerceptionCompassBase("fPerceptionCompassBase", 768.0f);
}   // namespace ns_atexit_fPerceptionCompassBase

// @f4 0x142baa130
namespace ns_atexit_fPerceptionCompassMult {
// src: PC_PDB_2019 0x142a3f690: fPerceptionCompassMult. One definition, two functions: its dynamic initializer 0x142a3f690 and its atexit
// destructor 0x142baa130.
SettingT<GameSettingCollection> fPerceptionCompassMult("fPerceptionCompassMult", 128.0f);
}   // namespace ns_atexit_fPerceptionCompassMult

// @f4 0x142baa170
namespace ns_atexit_fPipboyRotationInputScalar {
// src: PC_PDB_2019 0x142a3f700: fPipboyRotationInputScalar. One definition, two functions: its dynamic initializer 0x142a3f700 and its atexit
// destructor 0x142baa170.
SettingT<GameSettingCollection> fPipboyRotationInputScalar("fPipboyRoationInputScalar", 2.5f);
}   // namespace ns_atexit_fPipboyRotationInputScalar

// @f4 0x142baa1b0
namespace ns_atexit_fPotentialVassalDistance {
// src: PC_PDB_2019 0x142a3f770: fPotentialVassalDistance. One definition, two functions: its dynamic initializer 0x142a3f770 and its atexit
// destructor 0x142baa1b0.
SettingT<GameSettingCollection> fPotentialVassalDistance("fPotentialVassalDistance", 50000.0f);
}   // namespace ns_atexit_fPotentialVassalDistance

// @f4 0x142baa1f0
namespace ns_atexit_fQuestCinematicCharacterFadeIn {
// src: PC_PDB_2019 0x142a3f7e0: fQuestCinematicCharacterFadeIn. One definition, two functions: its dynamic initializer 0x142a3f7e0 and its atexit
// destructor 0x142baa1f0.
SettingT<GameSettingCollection> fQuestCinematicCharacterFadeIn("fQuestCinematicCharacterFadeIn", 2.0f);
}   // namespace ns_atexit_fQuestCinematicCharacterFadeIn

// @f4 0x142baa230
namespace ns_atexit_fQuestCinematicCharacterFadeInDelay {
// src: PC_PDB_2019 0x142a3f850: fQuestCinematicCharacterFadeInDelay. One definition, two functions: its dynamic initializer 0x142a3f850 and its atexit
// destructor 0x142baa230.
SettingT<GameSettingCollection> fQuestCinematicCharacterFadeInDelay("fQuestCinematicCharacterFadeInDelay", 0.1f);
}   // namespace ns_atexit_fQuestCinematicCharacterFadeInDelay

// @f4 0x142baa270
namespace ns_atexit_fQuestCinematicCharacterFadeOut {
// src: PC_PDB_2019 0x142a3f8c0: fQuestCinematicCharacterFadeOut. One definition, two functions: its dynamic initializer 0x142a3f8c0 and its atexit
// destructor 0x142baa270.
SettingT<GameSettingCollection> fQuestCinematicCharacterFadeOut("fQuestCinematicCharacterFadeOut", 2.0f);
}   // namespace ns_atexit_fQuestCinematicCharacterFadeOut

// @f4 0x142baa2b0
namespace ns_atexit_fQuestCinematicCharacterRemain {
// src: PC_PDB_2019 0x142a3f930: fQuestCinematicCharacterRemain. One definition, two functions: its dynamic initializer 0x142a3f930 and its atexit
// destructor 0x142baa2b0.
SettingT<GameSettingCollection> fQuestCinematicCharacterRemain("fQuestCinematicCharacterRemain", 4.0f);
}   // namespace ns_atexit_fQuestCinematicCharacterRemain

// @f4 0x142baa2f0
namespace ns_atexit_fQuestCinematicObjectiveFadeIn {
// src: PC_PDB_2019 0x142a3f9a0: fQuestCinematicObjectiveFadeIn. One definition, two functions: its dynamic initializer 0x142a3f9a0 and its atexit
// destructor 0x142baa2f0.
SettingT<GameSettingCollection> fQuestCinematicObjectiveFadeIn("fQuestCinematicObjectiveFadeIn", 0.5f);
}   // namespace ns_atexit_fQuestCinematicObjectiveFadeIn

// @f4 0x142baa330
namespace ns_atexit_fQuestCinematicObjectiveFadeInDelay {
// src: PC_PDB_2019 0x142a3fa10: fQuestCinematicObjectiveFadeInDelay. One definition, two functions: its dynamic initializer 0x142a3fa10 and its atexit
// destructor 0x142baa330.
SettingT<GameSettingCollection> fQuestCinematicObjectiveFadeInDelay("fQuestCinematicObjectiveFadeInDelay", 1.0f);
}   // namespace ns_atexit_fQuestCinematicObjectiveFadeInDelay

// @f4 0x142baa370
namespace ns_atexit_fQuestCinematicObjectiveFadeOut {
// src: PC_PDB_2019 0x142a3fa80: fQuestCinematicObjectiveFadeOut. One definition, two functions: its dynamic initializer 0x142a3fa80 and its atexit
// destructor 0x142baa370.
SettingT<GameSettingCollection> fQuestCinematicObjectiveFadeOut("fQuestCinematicObjectiveFadeOut", 0.5f);
}   // namespace ns_atexit_fQuestCinematicObjectiveFadeOut

// @f4 0x142baa3b0
namespace ns_atexit_fQuestCinematicObjectivePauseTime {
// src: PC_PDB_2019 0x142a3faf0: fQuestCinematicObjectivePauseTime. One definition, two functions: its dynamic initializer 0x142a3faf0 and its atexit
// destructor 0x142baa3b0.
SettingT<GameSettingCollection> fQuestCinematicObjectivePauseTime("fQuestCinematicObjectivePauseTime", 3.0f);
}   // namespace ns_atexit_fQuestCinematicObjectivePauseTime

// @f4 0x142baa3f0
namespace ns_atexit_fQuestCinematicObjectiveScrollTime {
// src: PC_PDB_2019 0x142a3fb60: fQuestCinematicObjectiveScrollTime. One definition, two functions: its dynamic initializer 0x142a3fb60 and its atexit
// destructor 0x142baa3f0.
SettingT<GameSettingCollection> fQuestCinematicObjectiveScrollTime("fQuestCinematicObjectiveScrollTime", 0.5f);
}   // namespace ns_atexit_fQuestCinematicObjectiveScrollTime

// @f4 0x142baa430
namespace ns_atexit_fQuestMarkerFullSizeDistance {
// src: PC_PDB_2019 0x142a3fbd0: fQuestMarkerFullSizeDistance. One definition, two functions: its dynamic initializer 0x142a3fbd0 and its atexit
// destructor 0x142baa430.
SettingT<GameSettingCollection> fQuestMarkerFullSizeDistance("fQuestMarkerFullSizeDistance", 100.0f);
}   // namespace ns_atexit_fQuestMarkerFullSizeDistance

// @f4 0x142baa470
namespace ns_atexit_fQuestMarkerMaxPercentSize {
// src: PC_PDB_2019 0x142a3fc40: fQuestMarkerMaxPercentSize. One definition, two functions: its dynamic initializer 0x142a3fc40 and its atexit
// destructor 0x142baa470.
SettingT<GameSettingCollection> fQuestMarkerMaxPercentSize("fMapQuestMarkerMaxPercentSize", 100.0f);
}   // namespace ns_atexit_fQuestMarkerMaxPercentSize

// @f4 0x142baa4b0
namespace ns_atexit_fQuestMarkerMinFadeAlpha {
// src: PC_PDB_2019 0x142a3fcb0: fQuestMarkerMinFadeAlpha. One definition, two functions: its dynamic initializer 0x142a3fcb0 and its atexit
// destructor 0x142baa4b0.
SettingT<GameSettingCollection> fQuestMarkerMinFadeAlpha("fQuestMarkerMinFadeAlpha", 90.0f);
}   // namespace ns_atexit_fQuestMarkerMinFadeAlpha

// @f4 0x142baa4f0
namespace ns_atexit_fQuestMarkerMinPercentSize {
// src: PC_PDB_2019 0x142a3fd20: fQuestMarkerMinPercentSize. One definition, two functions: its dynamic initializer 0x142a3fd20 and its atexit
// destructor 0x142baa4f0.
SettingT<GameSettingCollection> fQuestMarkerMinPercentSize("fQuestMarkerMinPercentSize", 67.0f);
}   // namespace ns_atexit_fQuestMarkerMinPercentSize

// @f4 0x142baa530
namespace ns_atexit_fQuestMarkerMinSizeDistance {
// src: PC_PDB_2019 0x142a3fd90: fQuestMarkerMinSizeDistance. One definition, two functions: its dynamic initializer 0x142a3fd90 and its atexit
// destructor 0x142baa530.
SettingT<GameSettingCollection> fQuestMarkerMinSizeDistance("fQuestMarkerMinSizeDistance", 150.0f);
}   // namespace ns_atexit_fQuestMarkerMinSizeDistance

// @f4 0x142baa570
namespace ns_atexit_fQuestMarkerZDiffThreshold {
// src: PC_PDB_2019 0x142a3fe00: fQuestMarkerZDiffThreshold. One definition, two functions: its dynamic initializer 0x142a3fe00 and its atexit
// destructor 0x142baa570.
SettingT<GameSettingCollection> fQuestMarkerZDiffThreshold("fQuestMarkerZDiffThreshold:Interface", 250.0f);
}   // namespace ns_atexit_fQuestMarkerZDiffThreshold

// @f4 0x142baa5b0
namespace ns_atexit_fRobotExpBase {
// src: PC_PDB_2019 0x142a3fe70: fRobotExpBase. One definition, two functions: its dynamic initializer 0x142a3fe70 and its atexit
// destructor 0x142baa5b0.
SettingT<GameSettingCollection> fRobotExpBase("fRobotExpBase", 0.0f);
}   // namespace ns_atexit_fRobotExpBase

// @f4 0x142baa5f0
namespace ns_atexit_fRobotExpMax {
// src: PC_PDB_2019 0x142a3fee0: fRobotExpMax. One definition, two functions: its dynamic initializer 0x142a3fee0 and its atexit
// destructor 0x142baa5f0.
SettingT<GameSettingCollection> fRobotExpMax("fRobotExpMax", 200.0f);
}   // namespace ns_atexit_fRobotExpMax

// @f4 0x142baa630
namespace ns_atexit_fRobotExpMult {
// src: PC_PDB_2019 0x142a3ff50: fRobotExpMult. One definition, two functions: its dynamic initializer 0x142a3ff50 and its atexit
// destructor 0x142baa630.
SettingT<GameSettingCollection> fRobotExpMult("fRobotExpMult", 0.5f);
}   // namespace ns_atexit_fRobotExpMult

// @f4 0x142baa670
namespace ns_atexit_fScopeEnteringFadeInSec {
// src: PC_PDB_2019 0x142a3ffc0: fScopeEnteringFadeInSec. One definition, two functions: its dynamic initializer 0x142a3ffc0 and its atexit
// destructor 0x142baa670.
SettingT<GameSettingCollection> fScopeEnteringFadeInSec("fScopeEnteringFadeInSec", 0.25f);
}   // namespace ns_atexit_fScopeEnteringFadeInSec

// @f4 0x142baa6b0
namespace ns_atexit_fScopeEnteringFadeOutSec {
// src: PC_PDB_2019 0x142a40030: fScopeEnteringFadeOutSec. One definition, two functions: its dynamic initializer 0x142a40030 and its atexit
// destructor 0x142baa6b0.
SettingT<GameSettingCollection> fScopeEnteringFadeOutSec("fScopeEnteringFadeOutSec", 0.75f);
}   // namespace ns_atexit_fScopeEnteringFadeOutSec

// @f4 0x142baa6f0
namespace ns_atexit_fScopeExitingFadeInSec {
// src: PC_PDB_2019 0x142a400a0: fScopeExitingFadeInSec. One definition, two functions: its dynamic initializer 0x142a400a0 and its atexit
// destructor 0x142baa6f0.
SettingT<GameSettingCollection> fScopeExitingFadeInSec("fScopeExitingFadeInSec", 0.25f);
}   // namespace ns_atexit_fScopeExitingFadeInSec

// @f4 0x142baa730
namespace ns_atexit_fScopeExitingFadeOutSec {
// src: PC_PDB_2019 0x142a40110: fScopeExitingFadeOutSec. One definition, two functions: its dynamic initializer 0x142a40110 and its atexit
// destructor 0x142baa730.
SettingT<GameSettingCollection> fScopeExitingFadeOutSec("fScopeExitingFadeOutSec", 0.25f);
}   // namespace ns_atexit_fScopeExitingFadeOutSec

// @f4 0x142baa770
namespace ns_atexit_fSneakNoticeMin {
// src: PC_PDB_2019 0x142a40180: fSneakNoticeMin. One definition, two functions: its dynamic initializer 0x142a40180 and its atexit
// destructor 0x142baa770.
SettingT<GameSettingCollection> fSneakNoticeMin("fSneakNoticeMin", -20.0f);
}   // namespace ns_atexit_fSneakNoticeMin

// @f4 0x142baa7b0
namespace ns_atexit_fSubtitleSpeechDelay {
// src: PC_PDB_2019 0x142a401f0: fSubtitleSpeechDelay. One definition, two functions: its dynamic initializer 0x142a401f0 and its atexit
// destructor 0x142baa7b0.
SettingT<GameSettingCollection> fSubtitleSpeechDelay("fSubtitleSpeechDelay", 1.5f);
}   // namespace ns_atexit_fSubtitleSpeechDelay

// @f4 0x142baa7f0
namespace ns_atexit_fSurvivalCompassLocationMaxDist {
// src: PC_PDB_2019 0x142a40260: fSurvivalCompassLocationMaxDist. One definition, two functions: its dynamic initializer 0x142a40260 and its atexit
// destructor 0x142baa7f0.
SettingT<GameSettingCollection> fSurvivalCompassLocationMaxDist("fSurvivalCompassLocationMaxDist", 5000.0f);
}   // namespace ns_atexit_fSurvivalCompassLocationMaxDist

// @f4 0x142baa830
namespace ns_atexit_fSurvivalPerceptionCompassBase {
// src: PC_PDB_2019 0x142a402d0: fSurvivalPerceptionCompassBase. One definition, two functions: its dynamic initializer 0x142a402d0 and its atexit
// destructor 0x142baa830.
SettingT<GameSettingCollection> fSurvivalPerceptionCompassBase("fSurvivalPerceptionCompassBase", 0.0f);
}   // namespace ns_atexit_fSurvivalPerceptionCompassBase

// @f4 0x142baa870
namespace ns_atexit_fSurvivalPerceptionCompassMult {
// src: PC_PDB_2019 0x142a40340: fSurvivalPerceptionCompassMult. One definition, two functions: its dynamic initializer 0x142a40340 and its atexit
// destructor 0x142baa870.
SettingT<GameSettingCollection> fSurvivalPerceptionCompassMult("fSurvivalPerceptionCompassMult", 0.0f);
}   // namespace ns_atexit_fSurvivalPerceptionCompassMult

// @f4 0x142baa8b0
namespace ns_atexit_fTerminalHoldButtonClose {
// src: PC_PDB_2019 0x142a403b0: fTerminalHoldButtonClose. One definition, two functions: its dynamic initializer 0x142a403b0 and its atexit
// destructor 0x142baa8b0.
SettingT<GameSettingCollection> fTerminalHoldButtonClose("fTerminalHoldButtonClose", 0.5f);
}   // namespace ns_atexit_fTerminalHoldButtonClose

// @f4 0x142baa8f0
namespace ns_atexit_fVATSCamZoomInTime {
// src: PC_PDB_2019 0x142a40420: fVATSCamZoomInTime. One definition, two functions: its dynamic initializer 0x142a40420 and its atexit
// destructor 0x142baa8f0.
SettingT<GameSettingCollection> fVATSCamZoomInTime("fVATSCamZoomInTime", 0.75f);
}   // namespace ns_atexit_fVATSCamZoomInTime

// @f4 0x142baa930
namespace ns_atexit_fVATSCriticalChargeLimit {
// src: PC_PDB_2019 0x142a40490: fVATSCriticalChargeLimit. One definition, two functions: its dynamic initializer 0x142a40490 and its atexit
// destructor 0x142baa930.
SettingT<GameSettingCollection> fVATSCriticalChargeLimit("fVATSCriticalChargeLimit", 100.0f);
}   // namespace ns_atexit_fVATSCriticalChargeLimit

// @f4 0x142baa970
namespace ns_atexit_fVATSLimbSelectCamPanTime {
// src: PC_PDB_2019 0x142a40500: fVATSLimbSelectCamPanTime. One definition, two functions: its dynamic initializer 0x142a40500 and its atexit
// destructor 0x142baa970.
SettingT<GameSettingCollection> fVATSLimbSelectCamPanTime("fVATSLimbSelectCamPanTime", 0.3f);
}   // namespace ns_atexit_fVATSLimbSelectCamPanTime

// @f4 0x142baa9b0
namespace ns_atexit_fVATSMaxEngageDistance {
// src: PC_PDB_2019 0x142a40570: fVATSMaxEngageDistance. One definition, two functions: its dynamic initializer 0x142a40570 and its atexit
// destructor 0x142baa9b0.
SettingT<GameSettingCollection> fVATSMaxEngageDistance("fVATSMaxEngageDistance", 5000.0f);
}   // namespace ns_atexit_fVATSMaxEngageDistance

// @f4 0x142baa9f0
namespace ns_atexit_fVATSTargetSelectCamPanTime {
// src: PC_PDB_2019 0x142a405e0: fVATSTargetSelectCamPanTime. One definition, two functions: its dynamic initializer 0x142a405e0 and its atexit
// destructor 0x142baa9f0.
SettingT<GameSettingCollection> fVATSTargetSelectCamPanTime("fVATSTargetSelectCamPanTime", 0.75f);
}   // namespace ns_atexit_fVATSTargetSelectCamPanTime

// @f4 0x142baaa30
namespace ns_atexit_fVATSTimeMultEnter {
// src: PC_PDB_2019 0x142a40650: fVATSTimeMultEnter. One definition, two functions: its dynamic initializer 0x142a40650 and its atexit
// destructor 0x142baaa30.
SettingT<GameSettingCollection> fVATSTimeMultEnter("fVATSTimeMultEnter", 1.0f);
}   // namespace ns_atexit_fVATSTimeMultEnter

// @f4 0x142baaa70
namespace ns_atexit_fVATSTimeMultExit {
// src: PC_PDB_2019 0x142a406c0: fVATSTimeMultExit. One definition, two functions: its dynamic initializer 0x142a406c0 and its atexit
// destructor 0x142baaa70.
SettingT<GameSettingCollection> fVATSTimeMultExit("fVATSTimeMultExit", 1.0f);
}   // namespace ns_atexit_fVATSTimeMultExit

// @f4 0x142baaab0
namespace ns_atexit_fVATSTimeMultTargetSelect {
// src: PC_PDB_2019 0x142a40730: fVATSTimeMultTargetSelect. One definition, two functions: its dynamic initializer 0x142a40730 and its atexit
// destructor 0x142baaab0.
SettingT<GameSettingCollection> fVATSTimeMultTargetSelect("fVATSTimeMultTargetSelect", 0.08f);
}   // namespace ns_atexit_fVATSTimeMultTargetSelect

// @f4 0x142baaaf0
namespace ns_atexit_fWorkbenchExperienceBase {
// src: PC_PDB_2019 0x142a407a0: fWorkbenchExperienceBase. One definition, two functions: its dynamic initializer 0x142a407a0 and its atexit
// destructor 0x142baaaf0.
SettingT<GameSettingCollection> fWorkbenchExperienceBase("fWorkbenchExperienceBase", 0.0f);
}   // namespace ns_atexit_fWorkbenchExperienceBase

// @f4 0x142baab30
namespace ns_atexit_fWorkbenchExperienceMax {
// src: PC_PDB_2019 0x142a40810: fWorkbenchExperienceMax. One definition, two functions: its dynamic initializer 0x142a40810 and its atexit
// destructor 0x142baab30.
SettingT<GameSettingCollection> fWorkbenchExperienceMax("fWorkbenchExperienceMax", 200.0f);
}   // namespace ns_atexit_fWorkbenchExperienceMax

// @f4 0x142baab70
namespace ns_atexit_fWorkbenchExperienceMult {
// src: PC_PDB_2019 0x142a40880: fWorkbenchExperienceMult. One definition, two functions: its dynamic initializer 0x142a40880 and its atexit
// destructor 0x142baab70.
SettingT<GameSettingCollection> fWorkbenchExperienceMult("fWorkbenchExperienceMult", 0.5f);
}   // namespace ns_atexit_fWorkbenchExperienceMult

// @f4 0x142baabb0
namespace ns_atexit_iAllowAlchemyDuringCombat {
// src: PC_PDB_2019 0x142a408f0: iAllowAlchemyDuringCombat. One definition, two functions: its dynamic initializer 0x142a408f0 and its atexit
// destructor 0x142baabb0.
SettingT<GameSettingCollection> iAllowAlchemyDuringCombat("iAllowAlchemyDuringCombat", 0);
}   // namespace ns_atexit_iAllowAlchemyDuringCombat

// @f4 0x142baabf0
namespace ns_atexit_iAllowRechargeDuringCombat {
// src: PC_PDB_2019 0x142a40950: iAllowRechargeDuringCombat. One definition, two functions: its dynamic initializer 0x142a40950 and its atexit
// destructor 0x142baabf0.
SettingT<GameSettingCollection> iAllowRechargeDuringCombat("iAllowRechargeDuringCombat", 1);
}   // namespace ns_atexit_iAllowRechargeDuringCombat

// @f4 0x142baac30
namespace ns_atexit_iAllowRepairDuringCombat {
// src: PC_PDB_2019 0x142a409b0: iAllowRepairDuringCombat. One definition, two functions: its dynamic initializer 0x142a409b0 and its atexit
// destructor 0x142baac30.
SettingT<GameSettingCollection> iAllowRepairDuringCombat("iAllowRepairDuringCombat", 0);
}   // namespace ns_atexit_iAllowRepairDuringCombat

// @f4 0x142baac70
namespace ns_atexit_iFeaturedItemMessageWaitTime {
// src: PC_PDB_2019 0x142a40a10: iFeaturedItemMessageWaitTime. One definition, two functions: its dynamic initializer 0x142a40a10 and its atexit
// destructor 0x142baac70.
SettingT<GameSettingCollection> iFeaturedItemMessageWaitTime("iFeaturedItemMessageWaitTime", 1500);
}   // namespace ns_atexit_iFeaturedItemMessageWaitTime

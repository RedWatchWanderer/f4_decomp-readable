// Functions of shared/formulas/MenuGamesettings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bb10b0
namespace ns_atexit_sNoFastTravelCombat {
// src: PC_PDB_2019 0x142a4a070: sNoFastTravelCombat. One definition, two functions: its dynamic initializer 0x142a4a070 and its atexit
// destructor 0x142bb10b0.
SettingT<GameSettingCollection> sNoFastTravelCombat("sNoFastTravelCombat", "You cannot fast travel during combat!");
}   // namespace ns_atexit_sNoFastTravelCombat

// @f4 0x142bb10f0
namespace ns_atexit_sNoFastTravelDefault {
// src: PC_PDB_2019 0x142a4a0d0: sNoFastTravelDefault. One definition, two functions: its dynamic initializer 0x142a4a0d0 and its atexit
// destructor 0x142bb10f0.
SettingT<GameSettingCollection> sNoFastTravelDefault("sNoFastTravelDefault", "You cannot fast travel at this time.");
}   // namespace ns_atexit_sNoFastTravelDefault

// @f4 0x142bb1130
namespace ns_atexit_sNoFastTravelHostileActorsNear {
// src: PC_PDB_2019 0x142a4a130: sNoFastTravelHostileActorsNear. One definition, two functions: its dynamic initializer 0x142a4a130 and its atexit
// destructor 0x142bb1130.
SettingT<GameSettingCollection> sNoFastTravelHostileActorsNear("sNoFastTravelHostileActorsNear", "You cannot fast travel when enemies are nearby.");
}   // namespace ns_atexit_sNoFastTravelHostileActorsNear

// @f4 0x142bb1170
namespace ns_atexit_sNoFastTravelInAir {
// src: PC_PDB_2019 0x142a4a190: sNoFastTravelInAir. One definition, two functions: its dynamic initializer 0x142a4a190 and its atexit
// destructor 0x142bb1170.
SettingT<GameSettingCollection> sNoFastTravelInAir("sNoFastTravelInAir", "You can't fast travel while jumping or falling.");
}   // namespace ns_atexit_sNoFastTravelInAir

// @f4 0x142bb11b0
namespace ns_atexit_sNoFastTravelOverencumbered {
// src: PC_PDB_2019 0x142a4a1f0: sNoFastTravelOverencumbered. One definition, two functions: its dynamic initializer 0x142a4a1f0 and its atexit
// destructor 0x142bb11b0.
SettingT<GameSettingCollection> sNoFastTravelOverencumbered("sNoFastTravelOverencumbered", "You cannot fast travel while overencumbered.");
}   // namespace ns_atexit_sNoFastTravelOverencumbered

// @f4 0x142bb11f0
namespace ns_atexit_sNoFastTravelScriptBlock {
// src: PC_PDB_2019 0x142a4a250: sNoFastTravelScriptBlock. One definition, two functions: its dynamic initializer 0x142a4a250 and its atexit
// destructor 0x142bb11f0.
SettingT<GameSettingCollection> sNoFastTravelScriptBlock("sNoFastTravelScriptBlock", "Fast travel is currently unavailable from this location.");
}   // namespace ns_atexit_sNoFastTravelScriptBlock

// @f4 0x142bb1230
namespace ns_atexit_sNoFastTravelSurvivalMode {
// src: PC_PDB_2019 0x142a4a2b0: sNoFastTravelSurvivalMode. One definition, two functions: its dynamic initializer 0x142a4a2b0 and its atexit
// destructor 0x142bb1230.
SettingT<GameSettingCollection> sNoFastTravelSurvivalMode("sNoFastTravelSurvivalMode", "You cannot fast travel to this location.");
}   // namespace ns_atexit_sNoFastTravelSurvivalMode

// @f4 0x142bb1270
namespace ns_atexit_sNoFastTravelSurvivalModeOfferToPlaceMarker {
// src: PC_PDB_2019 0x142a4a310: sNoFastTravelSurvivalModeOfferToPlaceMarker. One definition, two functions: its dynamic initializer 0x142a4a310 and its atexit
// destructor 0x142bb1270.
SettingT<GameSettingCollection> sNoFastTravelSurvivalModeOfferToPlaceMarker("sNoFastTravelSurvivalModeOfferToPlaceMarker", "You cannot fast travel to this location. Place marker?");
}   // namespace ns_atexit_sNoFastTravelSurvivalModeOfferToPlaceMarker

// @f4 0x142bb12b0
namespace ns_atexit_sNoFastTravelUndiscovered {
// src: PC_PDB_2019 0x142a4a370: sNoFastTravelUndiscovered. One definition, two functions: its dynamic initializer 0x142a4a370 and its atexit
// destructor 0x142bb12b0.
SettingT<GameSettingCollection> sNoFastTravelUndiscovered("sNoFastTravelUndiscovered", "You have not discovered this location yet.");
}   // namespace ns_atexit_sNoFastTravelUndiscovered

// @f4 0x142bb12f0
namespace ns_atexit_sNoFastTravelVertibirdExterior {
// src: PC_PDB_2019 0x142a4a3d0: sNoFastTravelVertibirdExterior. One definition, two functions: its dynamic initializer 0x142a4a3d0 and its atexit
// destructor 0x142bb12f0.
SettingT<GameSettingCollection> sNoFastTravelVertibirdExterior("sNoFastTravelVertibirdExterior", "You can only travel to an exterior location on a Vertibird.");
}   // namespace ns_atexit_sNoFastTravelVertibirdExterior

// @f4 0x142bb1330
namespace ns_atexit_sNoItemsToRepair {
// src: PC_PDB_2019 0x142a4a430: sNoItemsToRepair. One definition, two functions: its dynamic initializer 0x142a4a430 and its atexit
// destructor 0x142bb1330.
SettingT<GameSettingCollection> sNoItemsToRepair("sNoItemsToRepair", "No items to repair");
}   // namespace ns_atexit_sNoItemsToRepair

// @f4 0x142bb1370
namespace ns_atexit_sNoJumpWarning {
// src: PC_PDB_2019 0x142a4a490: sNoJumpWarning. One definition, two functions: its dynamic initializer 0x142a4a490 and its atexit
// destructor 0x142bb1370.
SettingT<GameSettingCollection> sNoJumpWarning("sNoJumpWarning", "You can not drop objects while in the air.");
}   // namespace ns_atexit_sNoJumpWarning

// @f4 0x142bb13b0
namespace ns_atexit_sNoKeyDropWarning {
// src: PC_PDB_2019 0x142a4a4f0: sNoKeyDropWarning. One definition, two functions: its dynamic initializer 0x142a4a4f0 and its atexit
// destructor 0x142bb13b0.
SettingT<GameSettingCollection> sNoKeyDropWarning("sNoKeyDropWarning", "You cannot drop keys.");
}   // namespace ns_atexit_sNoKeyDropWarning

// @f4 0x142bb13f0
namespace ns_atexit_sNoLockPickIfCrimeAlert {
// src: PC_PDB_2019 0x142a4a550: sNoLockPickIfCrimeAlert. One definition, two functions: its dynamic initializer 0x142a4a550 and its atexit
// destructor 0x142bb13f0.
SettingT<GameSettingCollection> sNoLockPickIfCrimeAlert("sNoLockPickIfCrimeAlert", "You can't pick a lock while being pursued by guards.");
}   // namespace ns_atexit_sNoLockPickIfCrimeAlert

// @f4 0x142bb1430
namespace ns_atexit_sNoMoreFollowers {
// src: PC_PDB_2019 0x142a4a5b0: sNoMoreFollowers. One definition, two functions: its dynamic initializer 0x142a4a5b0 and its atexit
// destructor 0x142bb1430.
SettingT<GameSettingCollection> sNoMoreFollowers("sNoMoreFollowers", "You have too many followers.");
}   // namespace ns_atexit_sNoMoreFollowers

// @f4 0x142bb1470
namespace ns_atexit_sNoNeedToRepairMessage {
// src: PC_PDB_2019 0x142a4a610: sNoNeedToRepairMessage. One definition, two functions: its dynamic initializer 0x142a4a610 and its atexit
// destructor 0x142bb1470.
SettingT<GameSettingCollection> sNoNeedToRepairMessage("sNoNeedToRepairMessage", "This item does not need to be repaired.");
}   // namespace ns_atexit_sNoNeedToRepairMessage

// @f4 0x142bb14b0
namespace ns_atexit_sNoPickpocketAgain {
// src: PC_PDB_2019 0x142a4a670: sNoPickpocketAgain. One definition, two functions: its dynamic initializer 0x142a4a670 and its atexit
// destructor 0x142bb14b0.
SettingT<GameSettingCollection> sNoPickpocketAgain("sNoPickPocketAgain", " has already caught you.");
}   // namespace ns_atexit_sNoPickpocketAgain

// @f4 0x142bb14f0
namespace ns_atexit_sNoRepairHostileActorsNear {
// src: PC_PDB_2019 0x142a4a6d0: sNoRepairHostileActorsNear. One definition, two functions: its dynamic initializer 0x142a4a6d0 and its atexit
// destructor 0x142bb14f0.
SettingT<GameSettingCollection> sNoRepairHostileActorsNear("sNoRepairHostileActorsNear", "You cannot repair items when enemies are nearby.");
}   // namespace ns_atexit_sNoRepairHostileActorsNear

// @f4 0x142bb1530
namespace ns_atexit_sNoRepairInCombat {
// src: PC_PDB_2019 0x142a4a730: sNoRepairInCombat. One definition, two functions: its dynamic initializer 0x142a4a730 and its atexit
// destructor 0x142bb1530.
SettingT<GameSettingCollection> sNoRepairInCombat("sNoRepairInCombat", "You cannot repair items while in combat.");
}   // namespace ns_atexit_sNoRepairInCombat

// @f4 0x142bb1570
namespace ns_atexit_sNoRestart {
// src: PC_PDB_2019 0x142a4a790: sNoRestart. One definition, two functions: its dynamic initializer 0x142a4a790 and its atexit
// destructor 0x142bb1570.
SettingT<GameSettingCollection> sNoRestart("sNoRestart", "No, keep playing.");
}   // namespace ns_atexit_sNoRestart

// @f4 0x142bb15b0
namespace ns_atexit_sNoSitOnOwnedFurniture {
// src: PC_PDB_2019 0x142a4a7f0: sNoSitOnOwnedFurniture. One definition, two functions: its dynamic initializer 0x142a4a7f0 and its atexit
// destructor 0x142bb15b0.
SettingT<GameSettingCollection> sNoSitOnOwnedFurniture("sNoSitOnOwnedFurniture", "You cannot sit on owned furniture.");
}   // namespace ns_atexit_sNoSitOnOwnedFurniture

// @f4 0x142bb15f0
namespace ns_atexit_sNoSleepDefault {
// src: PC_PDB_2019 0x142a4a850: sNoSleepDefault. One definition, two functions: its dynamic initializer 0x142a4a850 and its atexit
// destructor 0x142bb15f0.
SettingT<GameSettingCollection> sNoSleepDefault("sNoSleepDefault", "You cannot sleep at this time.");
}   // namespace ns_atexit_sNoSleepDefault

// @f4 0x142bb1630
namespace ns_atexit_sNoSleepHostileActorsNear {
// src: PC_PDB_2019 0x142a4a8b0: sNoSleepHostileActorsNear. One definition, two functions: its dynamic initializer 0x142a4a8b0 and its atexit
// destructor 0x142bb1630.
SettingT<GameSettingCollection> sNoSleepHostileActorsNear("sNoSleepHostileActorsNear", "You cannot sleep when enemies are nearby.");
}   // namespace ns_atexit_sNoSleepHostileActorsNear

// @f4 0x142bb1670
namespace ns_atexit_sNoSleepInAir {
// src: PC_PDB_2019 0x142a4a910: sNoSleepInAir. One definition, two functions: its dynamic initializer 0x142a4a910 and its atexit
// destructor 0x142bb1670.
SettingT<GameSettingCollection> sNoSleepInAir("sNoSleepInAir", "You cannot sleep in the air.");
}   // namespace ns_atexit_sNoSleepInAir

// @f4 0x142bb16b0
namespace ns_atexit_sNoSleepInCell {
// src: PC_PDB_2019 0x142a4a970: sNoSleepInCell. One definition, two functions: its dynamic initializer 0x142a4a970 and its atexit
// destructor 0x142bb16b0.
SettingT<GameSettingCollection> sNoSleepInCell("sNoSleepInCell", "You cannot sleep in this location.");
}   // namespace ns_atexit_sNoSleepInCell

// @f4 0x142bb16f0
namespace ns_atexit_sNoSleepInOwnedBed {
// src: PC_PDB_2019 0x142a4a9d0: sNoSleepInOwnedBed. One definition, two functions: its dynamic initializer 0x142a4a9d0 and its atexit
// destructor 0x142bb16f0.
SettingT<GameSettingCollection> sNoSleepInOwnedBed("sNoSleepInOwnedBed", "You cannot sleep in an owned bed.");
}   // namespace ns_atexit_sNoSleepInOwnedBed

// @f4 0x142bb1730
namespace ns_atexit_sNoSleepTakingHealthDamage {
// src: PC_PDB_2019 0x142a4aa30: sNoSleepTakingHealthDamage. One definition, two functions: its dynamic initializer 0x142a4aa30 and its atexit
// destructor 0x142bb1730.
SettingT<GameSettingCollection> sNoSleepTakingHealthDamage("sNoSleepTakingHealthDamage", "You cannot sleep while taking health damage.");
}   // namespace ns_atexit_sNoSleepTakingHealthDamage

// @f4 0x142bb1770
namespace ns_atexit_sNoSleepTakingRadDamage {
// src: PC_PDB_2019 0x142a4aa90: sNoSleepTakingRadDamage. One definition, two functions: its dynamic initializer 0x142a4aa90 and its atexit
// destructor 0x142bb1770.
SettingT<GameSettingCollection> sNoSleepTakingRadDamage("sNoSleepTakingRadDamage", "You cannot sleep while taking radiation damage.");
}   // namespace ns_atexit_sNoSleepTakingRadDamage

// @f4 0x142bb17b0
namespace ns_atexit_sNoSleepTrespass {
// src: PC_PDB_2019 0x142a4aaf0: sNoSleepTrespass. One definition, two functions: its dynamic initializer 0x142a4aaf0 and its atexit
// destructor 0x142bb17b0.
SettingT<GameSettingCollection> sNoSleepTrespass("sNoSleepTrespass", "You cannot sleep while trespassing.");
}   // namespace ns_atexit_sNoSleepTrespass

// @f4 0x142bb17f0
namespace ns_atexit_sNoSleepWarnToLeave {
// src: PC_PDB_2019 0x142a4ab50: sNoSleepWarnToLeave. One definition, two functions: its dynamic initializer 0x142a4ab50 and its atexit
// destructor 0x142bb17f0.
SettingT<GameSettingCollection> sNoSleepWarnToLeave("sNoSleepWarnToLeave", "You cannot sleep while being asked to leave.");
}   // namespace ns_atexit_sNoSleepWarnToLeave

// @f4 0x142bb1830
namespace ns_atexit_sNoSleepWhileAlarm {
// src: PC_PDB_2019 0x142a4abb0: sNoSleepWhileAlarm. One definition, two functions: its dynamic initializer 0x142a4abb0 and its atexit
// destructor 0x142bb1830.
SettingT<GameSettingCollection> sNoSleepWhileAlarm("sNoSleepWhileAlarm", "You cannot sleep while guards are pursuing you.");
}   // namespace ns_atexit_sNoSleepWhileAlarm

// @f4 0x142bb1870
namespace ns_atexit_sNoSpareParts {
// src: PC_PDB_2019 0x142a4ac10: sNoSpareParts. One definition, two functions: its dynamic initializer 0x142a4ac10 and its atexit
// destructor 0x142bb1870.
SettingT<GameSettingCollection> sNoSpareParts("sNoSpareParts", "NO USABLE SPARE PARTS");
}   // namespace ns_atexit_sNoSpareParts

// @f4 0x142bb18b0
namespace ns_atexit_sNoTalkFleeing {
// src: PC_PDB_2019 0x142a4ac70: sNoTalkFleeing. One definition, two functions: its dynamic initializer 0x142a4ac70 and its atexit
// destructor 0x142bb18b0.
SettingT<GameSettingCollection> sNoTalkFleeing("sNoTalkFleeing", " is fleeing for their life.");
}   // namespace ns_atexit_sNoTalkFleeing

// @f4 0x142bb18f0
namespace ns_atexit_sNoTalkUnConscious {
// src: PC_PDB_2019 0x142a4acd0: sNoTalkUnConscious. One definition, two functions: its dynamic initializer 0x142a4acd0 and its atexit
// destructor 0x142bb18f0.
SettingT<GameSettingCollection> sNoTalkUnConscious("sNoTalkUnConscious", " is unconscious.");
}   // namespace ns_atexit_sNoTalkUnConscious

// @f4 0x142bb1930
namespace ns_atexit_sNoWaitDefault {
// src: PC_PDB_2019 0x142a4ad30: sNoWaitDefault. One definition, two functions: its dynamic initializer 0x142a4ad30 and its atexit
// destructor 0x142bb1930.
SettingT<GameSettingCollection> sNoWaitDefault("sNoWaitDefault", "You cannot wait at this time.");
}   // namespace ns_atexit_sNoWaitDefault

// @f4 0x142bb1970
namespace ns_atexit_sNoWaitHostileActorsNear {
// src: PC_PDB_2019 0x142a4ad90: sNoWaitHostileActorsNear. One definition, two functions: its dynamic initializer 0x142a4ad90 and its atexit
// destructor 0x142bb1970.
SettingT<GameSettingCollection> sNoWaitHostileActorsNear("sNoWaitHostileActorsNear", "You cannot wait when enemies are nearby.");
}   // namespace ns_atexit_sNoWaitHostileActorsNear

// @f4 0x142bb19b0
namespace ns_atexit_sNoWaitInAir {
// src: PC_PDB_2019 0x142a4adf0: sNoWaitInAir. One definition, two functions: its dynamic initializer 0x142a4adf0 and its atexit
// destructor 0x142bb19b0.
SettingT<GameSettingCollection> sNoWaitInAir("sNoWaitInAir", "You cannot wait in the air.");
}   // namespace ns_atexit_sNoWaitInAir

// @f4 0x142bb19f0
namespace ns_atexit_sNoWaitInCell {
// src: PC_PDB_2019 0x142a4ae50: sNoWaitInCell. One definition, two functions: its dynamic initializer 0x142a4ae50 and its atexit
// destructor 0x142bb19f0.
SettingT<GameSettingCollection> sNoWaitInCell("sNoWaitInCell", "You cannot wait in this location.");
}   // namespace ns_atexit_sNoWaitInCell

// @f4 0x142bb1a30
namespace ns_atexit_sNoWaitTakingHealthDamage {
// src: PC_PDB_2019 0x142a4aeb0: sNoWaitTakingHealthDamage. One definition, two functions: its dynamic initializer 0x142a4aeb0 and its atexit
// destructor 0x142bb1a30.
SettingT<GameSettingCollection> sNoWaitTakingHealthDamage("sNoWaitTakingHealthDamage", "You cannot wait while taking health damage.");
}   // namespace ns_atexit_sNoWaitTakingHealthDamage

// @f4 0x142bb1a70
namespace ns_atexit_sNoWaitTakingRadDamage {
// src: PC_PDB_2019 0x142a4af10: sNoWaitTakingRadDamage. One definition, two functions: its dynamic initializer 0x142a4af10 and its atexit
// destructor 0x142bb1a70.
SettingT<GameSettingCollection> sNoWaitTakingRadDamage("sNoWaitTakingRadDamage", "You cannot wait while taking radiation damage.");
}   // namespace ns_atexit_sNoWaitTakingRadDamage

// @f4 0x142bb1ab0
namespace ns_atexit_sNoWaitTrespass {
// src: PC_PDB_2019 0x142a4af70: sNoWaitTrespass. One definition, two functions: its dynamic initializer 0x142a4af70 and its atexit
// destructor 0x142bb1ab0.
SettingT<GameSettingCollection> sNoWaitTrespass("sNoWaitTrespass", "You cannot wait while trespassing.");
}   // namespace ns_atexit_sNoWaitTrespass

// @f4 0x142bb1af0
namespace ns_atexit_sNoWaitWarnToLeave {
// src: PC_PDB_2019 0x142a4afd0: sNoWaitWarnToLeave. One definition, two functions: its dynamic initializer 0x142a4afd0 and its atexit
// destructor 0x142bb1af0.
SettingT<GameSettingCollection> sNoWaitWarnToLeave("sNoWaitWarnToLeave", "You cannot wait while being asked to leave.");
}   // namespace ns_atexit_sNoWaitWarnToLeave

// @f4 0x142bb1b30
namespace ns_atexit_sNoWaitWhileAlarm {
// src: PC_PDB_2019 0x142a4b030: sNoWaitWhileAlarm. One definition, two functions: its dynamic initializer 0x142a4b030 and its atexit
// destructor 0x142bb1b30.
SettingT<GameSettingCollection> sNoWaitWhileAlarm("sNoWaitWhileAlarm", "You cannot wait while guards are pursuing you.");
}   // namespace ns_atexit_sNoWaitWhileAlarm

// @f4 0x142bb1b70
namespace ns_atexit_sNone {
// src: PC_PDB_2019 0x142a4b090: sNone. One definition, two functions: its dynamic initializer 0x142a4b090 and its atexit
// destructor 0x142bb1b70.
SettingT<GameSettingCollection> sNone("sNone", "None");
}   // namespace ns_atexit_sNone

// @f4 0x142bb1bb0
namespace ns_atexit_sNotAllowedToUseAutoDoorsWhileonHorse {
// src: PC_PDB_2019 0x142a4b0f0: sNotAllowedToUseAutoDoorsWhileonHorse. One definition, two functions: its dynamic initializer 0x142a4b0f0 and its atexit
// destructor 0x142bb1bb0.
SettingT<GameSettingCollection> sNotAllowedToUseAutoDoorsWhileonHorse("sNotAllowedToUseAutoDoorsWhileonHorse", "Dismount Horse before going through door.");
}   // namespace ns_atexit_sNotAllowedToUseAutoDoorsWhileonHorse

// @f4 0x142bb1bf0
namespace ns_atexit_sNotEnoughRoomWarning {
// src: PC_PDB_2019 0x142a4b150: sNotEnoughRoomWarning. One definition, two functions: its dynamic initializer 0x142a4b150 and its atexit
// destructor 0x142bb1bf0.
SettingT<GameSettingCollection> sNotEnoughRoomWarning("sNotEnoughRoomWarning", "You do not have enough room to drop this object.");
}   // namespace ns_atexit_sNotEnoughRoomWarning

// @f4 0x142bb1c30
namespace ns_atexit_sNotEnoughVendorGold {
// src: PC_PDB_2019 0x142a4b1b0: sNotEnoughVendorGold. One definition, two functions: its dynamic initializer 0x142a4b1b0 and its atexit
// destructor 0x142bb1c30.
SettingT<GameSettingCollection> sNotEnoughVendorGold("sNotEnoughVendorGold", "Transaction value: %d gold.\nVendor only has %d gold.");
}   // namespace ns_atexit_sNotEnoughVendorGold

// @f4 0x142bb1c70
namespace ns_atexit_sNoviceDisplayName {
// src: PC_PDB_2019 0x142a4b210: sNoviceDisplayName. One definition, two functions: its dynamic initializer 0x142a4b210 and its atexit
// destructor 0x142bb1c70.
SettingT<GameSettingCollection> sNoviceDisplayName("sNoviceDisplayName", "Novice");
}   // namespace ns_atexit_sNoviceDisplayName

// @f4 0x142bb1cb0
namespace ns_atexit_sNumberAbbrev {
// src: PC_PDB_2019 0x142a4b270: sNumberAbbrev. One definition, two functions: its dynamic initializer 0x142a4b270 and its atexit
// destructor 0x142bb1cb0.
SettingT<GameSettingCollection> sNumberAbbrev("sNumberAbbrev", "No.");
}   // namespace ns_atexit_sNumberAbbrev

// @f4 0x142bb1cf0
namespace ns_atexit_sObjectInUse {
// src: PC_PDB_2019 0x142a4b2d0: sObjectInUse. One definition, two functions: its dynamic initializer 0x142a4b2d0 and its atexit
// destructor 0x142bb1cf0.
SettingT<GameSettingCollection> sObjectInUse("sObjectInUse", "This object is already in use by someone else.");
}   // namespace ns_atexit_sObjectInUse

// @f4 0x142bb1d30
namespace ns_atexit_sOf {
// src: PC_PDB_2019 0x142a4b330: sOf. One definition, two functions: its dynamic initializer 0x142a4b330 and its atexit
// destructor 0x142bb1d30.
SettingT<GameSettingCollection> sOf("sOf", " of ");
}   // namespace ns_atexit_sOf

// @f4 0x142bb1d70
namespace ns_atexit_sOff {
// src: PC_PDB_2019 0x142a4b390: sOff. One definition, two functions: its dynamic initializer 0x142a4b390 and its atexit
// destructor 0x142bb1d70.
SettingT<GameSettingCollection> sOff("sOff", "OFF");
}   // namespace ns_atexit_sOff

// @f4 0x142bb1db0
namespace ns_atexit_sOk {
// src: PC_PDB_2019 0x142a4b3f0: sOk. One definition, two functions: its dynamic initializer 0x142a4b3f0 and its atexit
// destructor 0x142bb1db0.
SettingT<GameSettingCollection> sOk("sOk", "OK");
}   // namespace ns_atexit_sOk

// @f4 0x142bb1df0
namespace ns_atexit_sOn {
// src: PC_PDB_2019 0x142a4b450: sOn. One definition, two functions: its dynamic initializer 0x142a4b450 and its atexit
// destructor 0x142bb1df0.
SettingT<GameSettingCollection> sOn("sOn", "ON");
}   // namespace ns_atexit_sOn

// @f4 0x142bb1e30
namespace ns_atexit_sOpen {
// src: PC_PDB_2019 0x142a4b4b0: sOpen. One definition, two functions: its dynamic initializer 0x142a4b4b0 and its atexit
// destructor 0x142bb1e30.
SettingT<GameSettingCollection> sOpen("sOpen", "Open");
}   // namespace ns_atexit_sOpen

// @f4 0x142bb1e70
namespace ns_atexit_sOpenWithKey {
// src: PC_PDB_2019 0x142a4b510: sOpenWithKey. One definition, two functions: its dynamic initializer 0x142a4b510 and its atexit
// destructor 0x142bb1e70.
SettingT<GameSettingCollection> sOpenWithKey("sOpenWithKey", "Unlocked with %s.");
}   // namespace ns_atexit_sOpenWithKey

// @f4 0x142bb1eb0
namespace ns_atexit_sOpenedContainer {
// src: PC_PDB_2019 0x142a4b570: sOpenedContainer. One definition, two functions: its dynamic initializer 0x142a4b570 and its atexit
// destructor 0x142bb1eb0.
SettingT<GameSettingCollection> sOpenedContainer("sOpenedContainer", "Opened the container with a key.");
}   // namespace ns_atexit_sOpenedContainer

// @f4 0x142bb1ef0
namespace ns_atexit_sOptional {
// src: PC_PDB_2019 0x142a4b5d0: sOptional. One definition, two functions: its dynamic initializer 0x142a4b5d0 and its atexit
// destructor 0x142bb1ef0.
SettingT<GameSettingCollection> sOptional("sOptional", "Optional");
}   // namespace ns_atexit_sOptional

// @f4 0x142bb1f30
namespace ns_atexit_sOr {
// src: PC_PDB_2019 0x142a4b630: sOr. One definition, two functions: its dynamic initializer 0x142a4b630 and its atexit
// destructor 0x142bb1f30.
SettingT<GameSettingCollection> sOr("sOr", "OR");
}   // namespace ns_atexit_sOr

// @f4 0x142bb1f70
namespace ns_atexit_sOrcish {
// src: PC_PDB_2019 0x142a4b690: sOrcish. One definition, two functions: its dynamic initializer 0x142a4b690 and its atexit
// destructor 0x142bb1f70.
SettingT<GameSettingCollection> sOrcish("sOrcish", "ORCISH");
}   // namespace ns_atexit_sOrcish

// @f4 0x142bb1fb0
namespace ns_atexit_sOutOfLockpicks {
// src: PC_PDB_2019 0x142a4b6f0: sOutOfLockpicks. One definition, two functions: its dynamic initializer 0x142a4b6f0 and its atexit
// destructor 0x142bb1fb0.
SettingT<GameSettingCollection> sOutOfLockpicks("sOutOfLockpicks", "You are out of lockpicks.");
}   // namespace ns_atexit_sOutOfLockpicks

// @f4 0x142bb1ff0
namespace ns_atexit_sOutOfUserDiskSpace {
// src: PC_PDB_2019 0x142a4b750: sOutOfUserDiskSpace. One definition, two functions: its dynamic initializer 0x142a4b750 and its atexit
// destructor 0x142bb1ff0.
SettingT<GameSettingCollection> sOutOfUserDiskSpace("sOutOfUserDiskSpace", "The maximum number of saves has been reached. Please delete older saves in order to be able to create a new one.");
}   // namespace ns_atexit_sOutOfUserDiskSpace

// @f4 0x142bb2030
namespace ns_atexit_sOverEncumbered {
// src: PC_PDB_2019 0x142a4b7b0: sOverEncumbered. One definition, two functions: its dynamic initializer 0x142a4b7b0 and its atexit
// destructor 0x142bb2030.
SettingT<GameSettingCollection> sOverEncumbered("sOverEncumbered", "You are carrying too much to be able to run.");
}   // namespace ns_atexit_sOverEncumbered

// @f4 0x142bb2070
namespace ns_atexit_sOwned {
// src: PC_PDB_2019 0x142a4b810: sOwned. One definition, two functions: its dynamic initializer 0x142a4b810 and its atexit
// destructor 0x142bb2070.
SettingT<GameSettingCollection> sOwned("sOwned", "Owned");
}   // namespace ns_atexit_sOwned

// @f4 0x142bb20b0
namespace ns_atexit_sPADisallowed {
// src: PC_PDB_2019 0x142a4b870: sPADisallowed. One definition, two functions: its dynamic initializer 0x142a4b870 and its atexit
// destructor 0x142bb20b0.
SettingT<GameSettingCollection> sPADisallowed("sPADisallowed", "You can't do that while in Power Armor.");
}   // namespace ns_atexit_sPADisallowed

// @f4 0x142bb20f0
namespace ns_atexit_sPANoPowerExitPrompt {
// src: PC_PDB_2019 0x142a4b8d0: sPANoPowerExitPrompt. One definition, two functions: its dynamic initializer 0x142a4b8d0 and its atexit
// destructor 0x142bb20f0.
SettingT<GameSettingCollection> sPANoPowerExitPrompt("sPANoPowerExitPrompt", "No Power. Hold [Activate] to Exit.");
}   // namespace ns_atexit_sPANoPowerExitPrompt

// @f4 0x142bb2130
namespace ns_atexit_sPARequired {
// src: PC_PDB_2019 0x142a4b930: sPARequired. One definition, two functions: its dynamic initializer 0x142a4b930 and its atexit
// destructor 0x142bb2130.
SettingT<GameSettingCollection> sPARequired("sPARequred", "You must be in Power Armor to use this.");
}   // namespace ns_atexit_sPARequired

// @f4 0x142bb2170
namespace ns_atexit_sPCRelationshipNegativeChangeText {
// src: PC_PDB_2019 0x142a4b990: sPCRelationshipNegativeChangeText. One definition, two functions: its dynamic initializer 0x142a4b990 and its atexit
// destructor 0x142bb2170.
SettingT<GameSettingCollection> sPCRelationshipNegativeChangeText("sPCRelationshipNegativeChangeText", " is no longer your ");
}   // namespace ns_atexit_sPCRelationshipNegativeChangeText

// @f4 0x142bb21b0
namespace ns_atexit_sPCRelationshipPositiveChangeText {
// src: PC_PDB_2019 0x142a4b9f0: sPCRelationshipPositiveChangeText. One definition, two functions: its dynamic initializer 0x142a4b9f0 and its atexit
// destructor 0x142bb21b0.
SettingT<GameSettingCollection> sPCRelationshipPositiveChangeText("sPCRelationshipPositiveChangeText", " is now your ");
}   // namespace ns_atexit_sPCRelationshipPositiveChangeText

// @f4 0x142bb21f0
namespace ns_atexit_sPerkAdded {
// src: PC_PDB_2019 0x142a4ba50: sPerkAdded. One definition, two functions: its dynamic initializer 0x142a4ba50 and its atexit
// destructor 0x142bb21f0.
SettingT<GameSettingCollection> sPerkAdded("sPerkAdded", "%s Added");
}   // namespace ns_atexit_sPerkAdded

// @f4 0x142bb2230
namespace ns_atexit_sPickpocket {
// src: PC_PDB_2019 0x142a4bab0: sPickpocket. One definition, two functions: its dynamic initializer 0x142a4bab0 and its atexit
// destructor 0x142bb2230.
SettingT<GameSettingCollection> sPickpocket("sPickpocket", "Pickpocket");
}   // namespace ns_atexit_sPickpocket

// @f4 0x142bb2270
namespace ns_atexit_sPickpocketFail {
// src: PC_PDB_2019 0x142a4bb10: sPickpocketFail. One definition, two functions: its dynamic initializer 0x142a4bb10 and its atexit
// destructor 0x142bb2270.
SettingT<GameSettingCollection> sPickpocketFail("sPickpocketFail", "You've been caught pickpocketing.");
}   // namespace ns_atexit_sPickpocketFail

// @f4 0x142bb22b0
namespace ns_atexit_sPipboyUnavailable {
// src: PC_PDB_2019 0x142a4bb70: sPipboyUnavailable. One definition, two functions: its dynamic initializer 0x142a4bb70 and its atexit
// destructor 0x142bb22b0.
SettingT<GameSettingCollection> sPipboyUnavailable("sPipboyUnavailable", "The Pip-Boy is unavailable.");
}   // namespace ns_atexit_sPipboyUnavailable

// @f4 0x142bb22f0
namespace ns_atexit_sPlayTape {
// src: PC_PDB_2019 0x142a4bbd0: sPlayTape. One definition, two functions: its dynamic initializer 0x142a4bbd0 and its atexit
// destructor 0x142bb22f0.
SettingT<GameSettingCollection> sPlayTape("sPlayTape", "Play Tape");
}   // namespace ns_atexit_sPlayTape

// @f4 0x142bb2330
namespace ns_atexit_sPlayTime {
// src: PC_PDB_2019 0x142a4bc30: sPlayTime. One definition, two functions: its dynamic initializer 0x142a4bc30 and its atexit
// destructor 0x142bb2330.
SettingT<GameSettingCollection> sPlayTime("sPlayTime", "Play Time");
}   // namespace ns_atexit_sPlayTime

// @f4 0x142bb2370
namespace ns_atexit_sPlayerDisarmedMessage {
// src: PC_PDB_2019 0x142a4bc90: sPlayerDisarmedMessage. One definition, two functions: its dynamic initializer 0x142a4bc90 and its atexit
// destructor 0x142bb2370.
SettingT<GameSettingCollection> sPlayerDisarmedMessage("sPlayerDisarmedMessage", "You have been disarmed!");
}   // namespace ns_atexit_sPlayerDisarmedMessage

// @f4 0x142bb23b0
namespace ns_atexit_sPlayerLeavingBorderRegion {
// src: PC_PDB_2019 0x142a4bcf0: sPlayerLeavingBorderRegion. One definition, two functions: its dynamic initializer 0x142a4bcf0 and its atexit
// destructor 0x142bb23b0.
SettingT<GameSettingCollection> sPlayerLeavingBorderRegion("sPlayerLeavingBorderRegion", "You cannot go that way.");
}   // namespace ns_atexit_sPlayerLeavingBorderRegion

// @f4 0x142bb23f0
namespace ns_atexit_sPlayerSetMarkerName {
// src: PC_PDB_2019 0x142a4bd50: sPlayerSetMarkerName. One definition, two functions: its dynamic initializer 0x142a4bd50 and its atexit
// destructor 0x142bb23f0.
SettingT<GameSettingCollection> sPlayerSetMarkerName("sPlayerSetMarkerName", "Custom Destination");
}   // namespace ns_atexit_sPlayerSetMarkerName

// @f4 0x142bb2430
namespace ns_atexit_sPleaseWaitHolotape {
// src: PC_PDB_2019 0x142a4bdb0: sPleaseWaitHolotape. One definition, two functions: its dynamic initializer 0x142a4bdb0 and its atexit
// destructor 0x142bb2430.
SettingT<GameSettingCollection> sPleaseWaitHolotape("sPleaseWaitHolotape", "Loading holotape.  Please wait...");
}   // namespace ns_atexit_sPleaseWaitHolotape

// @f4 0x142bb2470
namespace ns_atexit_sPleaseWaitLogin {
// src: PC_PDB_2019 0x142a4be10: sPleaseWaitLogin. One definition, two functions: its dynamic initializer 0x142a4be10 and its atexit
// destructor 0x142bb2470.
SettingT<GameSettingCollection> sPleaseWaitLogin("sPleaseWaitLogin", "Accessing system.  Please wait...");
}   // namespace ns_atexit_sPleaseWaitLogin

// @f4 0x142bb24b0
namespace ns_atexit_sPoisonAlreadyPoisonedMessage {
// src: PC_PDB_2019 0x142a4be70: sPoisonAlreadyPoisonedMessage. One definition, two functions: its dynamic initializer 0x142a4be70 and its atexit
// destructor 0x142bb24b0.
SettingT<GameSettingCollection> sPoisonAlreadyPoisonedMessage("sPoisonAlreadyPoisonedMessage", "The current weapon is already poisoned.");
}   // namespace ns_atexit_sPoisonAlreadyPoisonedMessage

// @f4 0x142bb24f0
namespace ns_atexit_sPoisonBowConfirmMessage {
// src: PC_PDB_2019 0x142a4bed0: sPoisonBowConfirmMessage. One definition, two functions: its dynamic initializer 0x142a4bed0 and its atexit
// destructor 0x142bb24f0.
SettingT<GameSettingCollection> sPoisonBowConfirmMessage("sPoisonBowConfirmMessage", "Do you want to poison your next shot with the ");
}   // namespace ns_atexit_sPoisonBowConfirmMessage

// @f4 0x142bb2530
namespace ns_atexit_sPoisonConfirmMessage {
// src: PC_PDB_2019 0x142a4bf30: sPoisonConfirmMessage. One definition, two functions: its dynamic initializer 0x142a4bf30 and its atexit
// destructor 0x142bb2530.
SettingT<GameSettingCollection> sPoisonConfirmMessage("sPoisonConfirmMessage", "Do you want to poison the ");
}   // namespace ns_atexit_sPoisonConfirmMessage

// @f4 0x142bb2570
namespace ns_atexit_sPoisonNoWeaponMessage {
// src: PC_PDB_2019 0x142a4bf90: sPoisonNoWeaponMessage. One definition, two functions: its dynamic initializer 0x142a4bf90 and its atexit
// destructor 0x142bb2570.
SettingT<GameSettingCollection> sPoisonNoWeaponMessage("sPoisonNoWeaponMessage", "You must first equip a weapon to poison it.");
}   // namespace ns_atexit_sPoisonNoWeaponMessage

// @f4 0x142bb25b0
namespace ns_atexit_sPoisonUnableToPoison {
// src: PC_PDB_2019 0x142a4bff0: sPoisonUnableToPoison. One definition, two functions: its dynamic initializer 0x142a4bff0 and its atexit
// destructor 0x142bb25b0.
SettingT<GameSettingCollection> sPoisonUnableToPoison("sPoisonUnableToPoison", "Current weapon cannot be poisoned.");
}   // namespace ns_atexit_sPoisonUnableToPoison

// @f4 0x142bb25f0
namespace ns_atexit_sPoisoned {
// src: PC_PDB_2019 0x142a4c050: sPoisoned. One definition, two functions: its dynamic initializer 0x142a4c050 and its atexit
// destructor 0x142bb25f0.
SettingT<GameSettingCollection> sPoisoned("sPoisoned", "You have been poisoned.");
}   // namespace ns_atexit_sPoisoned

// @f4 0x142bb2630
namespace ns_atexit_sPotionCreationFailed {
// src: PC_PDB_2019 0x142a4c0b0: sPotionCreationFailed. One definition, two functions: its dynamic initializer 0x142a4c0b0 and its atexit
// destructor 0x142bb2630.
SettingT<GameSettingCollection> sPotionCreationFailed("sPotionCreationFailed", "Potion creation failed");
}   // namespace ns_atexit_sPotionCreationFailed

// @f4 0x142bb2670
namespace ns_atexit_sPotions {
// src: PC_PDB_2019 0x142a4c110: sPotions. One definition, two functions: its dynamic initializer 0x142a4c110 and its atexit
// destructor 0x142bb2670.
SettingT<GameSettingCollection> sPotions("sPotions", "POTIONS");
}   // namespace ns_atexit_sPotions

// @f4 0x142bb26b0
namespace ns_atexit_sPowerArmorNoBatteryMessage {
// src: PC_PDB_2019 0x142a4c170: sPowerArmorNoBatteryMessage. One definition, two functions: its dynamic initializer 0x142a4c170 and its atexit
// destructor 0x142bb26b0.
SettingT<GameSettingCollection> sPowerArmorNoBatteryMessage("sNoBatteryMessage", "Power armor requires a fusion cell to use.");
}   // namespace ns_atexit_sPowerArmorNoBatteryMessage

// @f4 0x142bb26f0
namespace ns_atexit_sPowers {
// src: PC_PDB_2019 0x142a4c1d0: sPowers. One definition, two functions: its dynamic initializer 0x142a4c1d0 and its atexit
// destructor 0x142bb26f0.
SettingT<GameSettingCollection> sPowers("sPowers", "POWERS");
}   // namespace ns_atexit_sPowers

// @f4 0x142bb2730
namespace ns_atexit_sPresenceInMenu {
// src: PC_PDB_2019 0x142a4c230: sPresenceInMenu. One definition, two functions: its dynamic initializer 0x142a4c230 and its atexit
// destructor 0x142bb2730.
SettingT<GameSettingCollection> sPresenceInMenu("sPresenceInMenu", "In Menu");
}   // namespace ns_atexit_sPresenceInMenu

// @f4 0x142bb2770
namespace ns_atexit_sPresencePlayingLevel {
// src: PC_PDB_2019 0x142a4c290: sPresencePlayingLevel. One definition, two functions: its dynamic initializer 0x142a4c290 and its atexit
// destructor 0x142bb2770.
SettingT<GameSettingCollection> sPresencePlayingLevel("sPresencePlayingLevel", "Level: %d");
}   // namespace ns_atexit_sPresencePlayingLevel

// @f4 0x142bb27b0
namespace ns_atexit_sPrevious {
// src: PC_PDB_2019 0x142a4c2f0: sPrevious. One definition, two functions: its dynamic initializer 0x142a4c2f0 and its atexit
// destructor 0x142bb27b0.
SettingT<GameSettingCollection> sPrevious("sPrevious", "Previous");
}   // namespace ns_atexit_sPrevious

// @f4 0x142bb27f0
namespace ns_atexit_sPreviousSelection {
// src: PC_PDB_2019 0x142a4c350: sPreviousSelection. One definition, two functions: its dynamic initializer 0x142a4c350 and its atexit
// destructor 0x142bb27f0.
SettingT<GameSettingCollection> sPreviousSelection("sPreviousSelection", "Previous Selection");
}   // namespace ns_atexit_sPreviousSelection

// @f4 0x142bb2830
namespace ns_atexit_sPrisoner {
// src: PC_PDB_2019 0x142a4c3b0: sPrisoner. One definition, two functions: its dynamic initializer 0x142a4c3b0 and its atexit
// destructor 0x142bb2830.
SettingT<GameSettingCollection> sPrisoner("sPrisoner", "Prisoner");
}   // namespace ns_atexit_sPrisoner

// @f4 0x142bb2870
namespace ns_atexit_sQuantity {
// src: PC_PDB_2019 0x142a4c410: sQuantity. One definition, two functions: its dynamic initializer 0x142a4c410 and its atexit
// destructor 0x142bb2870.
SettingT<GameSettingCollection> sQuantity("sQuantity", "Quantity");
}   // namespace ns_atexit_sQuantity

// @f4 0x142bb28b0
namespace ns_atexit_sQuestAdded {
// src: PC_PDB_2019 0x142a4c470: sQuestAdded. One definition, two functions: its dynamic initializer 0x142a4c470 and its atexit
// destructor 0x142bb28b0.
SettingT<GameSettingCollection> sQuestAdded("sQuestAddedText", "Quest added");
}   // namespace ns_atexit_sQuestAdded

// @f4 0x142bb28f0
namespace ns_atexit_sQuestCompleted {
// src: PC_PDB_2019 0x142a4c4d0: sQuestCompleted. One definition, two functions: its dynamic initializer 0x142a4c4d0 and its atexit
// destructor 0x142bb28f0.
SettingT<GameSettingCollection> sQuestCompleted("sQuestCompletedText", "Quest completed");
}   // namespace ns_atexit_sQuestCompleted

// @f4 0x142bb2930
namespace ns_atexit_sQuestFailed {
// src: PC_PDB_2019 0x142a4c530: sQuestFailed. One definition, two functions: its dynamic initializer 0x142a4c530 and its atexit
// destructor 0x142bb2930.
SettingT<GameSettingCollection> sQuestFailed("sQuestFailed", "Quest FAILED");
}   // namespace ns_atexit_sQuestFailed

// @f4 0x142bb2970
namespace ns_atexit_sQuestTitle {
// src: PC_PDB_2019 0x142a4c590: sQuestTitle. One definition, two functions: its dynamic initializer 0x142a4c590 and its atexit
// destructor 0x142bb2970.
SettingT<GameSettingCollection> sQuestTitle("sQuestTitle", "QUESTS");
}   // namespace ns_atexit_sQuestTitle

// @f4 0x142bb29b0
namespace ns_atexit_sQuestUpdated {
// src: PC_PDB_2019 0x142a4c5f0: sQuestUpdated. One definition, two functions: its dynamic initializer 0x142a4c5f0 and its atexit
// destructor 0x142bb29b0.
SettingT<GameSettingCollection> sQuestUpdated("sQuestUpdatedText", "Quest updated");
}   // namespace ns_atexit_sQuestUpdated

// @f4 0x142bb29f0
namespace ns_atexit_sQuickLoading {
// src: PC_PDB_2019 0x142a4c650: sQuickLoading. One definition, two functions: its dynamic initializer 0x142a4c650 and its atexit
// destructor 0x142bb29f0.
SettingT<GameSettingCollection> sQuickLoading("sQuickLoading", "Quickloading...");
}   // namespace ns_atexit_sQuickLoading

// @f4 0x142bb2a30
namespace ns_atexit_sQuickSaving {
// src: PC_PDB_2019 0x142a4c6b0: sQuickSaving. One definition, two functions: its dynamic initializer 0x142a4c6b0 and its atexit
// destructor 0x142bb2a30.
SettingT<GameSettingCollection> sQuickSaving("sQuickSaving", "Quicksaving...");
}   // namespace ns_atexit_sQuickSaving

// @f4 0x142bb2a70
namespace ns_atexit_sQuicksaveAbbrev {
// src: PC_PDB_2019 0x142a4c710: sQuicksaveAbbrev. One definition, two functions: its dynamic initializer 0x142a4c710 and its atexit
// destructor 0x142bb2a70.
SettingT<GameSettingCollection> sQuicksaveAbbrev("sQuicksaveAbbrev", "QUICK");
}   // namespace ns_atexit_sQuicksaveAbbrev

// @f4 0x142bb2ab0
namespace ns_atexit_sQuitAlchemy {
// src: PC_PDB_2019 0x142a4c770: sQuitAlchemy. One definition, two functions: its dynamic initializer 0x142a4c770 and its atexit
// destructor 0x142bb2ab0.
SettingT<GameSettingCollection> sQuitAlchemy("sQuitAlchemy", "Quit alchemy?");
}   // namespace ns_atexit_sQuitAlchemy

// @f4 0x142bb2af0
namespace ns_atexit_sQuitEnchanting {
// src: PC_PDB_2019 0x142a4c7d0: sQuitEnchanting. One definition, two functions: its dynamic initializer 0x142a4c7d0 and its atexit
// destructor 0x142bb2af0.
SettingT<GameSettingCollection> sQuitEnchanting("sQuitEnchanting", "Quit enchanting?");
}   // namespace ns_atexit_sQuitEnchanting

// @f4 0x142bb2b30
namespace ns_atexit_sRSMAge {
// src: PC_PDB_2019 0x142a4c830: sRSMAge. One definition, two functions: its dynamic initializer 0x142a4c830 and its atexit
// destructor 0x142bb2b30.
SettingT<GameSettingCollection> sRSMAge("sRSMAge", "Age");
}   // namespace ns_atexit_sRSMAge

// @f4 0x142bb2b70
namespace ns_atexit_sRSMBody {
// src: PC_PDB_2019 0x142a4c890: sRSMBody. One definition, two functions: its dynamic initializer 0x142a4c890 and its atexit
// destructor 0x142bb2b70.
SettingT<GameSettingCollection> sRSMBody("sRSMBody", "Body");
}   // namespace ns_atexit_sRSMBody

// @f4 0x142bb2bb0
namespace ns_atexit_sRSMBrow {
// src: PC_PDB_2019 0x142a4c8f0: sRSMBrow. One definition, two functions: its dynamic initializer 0x142a4c8f0 and its atexit
// destructor 0x142bb2bb0.
SettingT<GameSettingCollection> sRSMBrow("sRSMBrow", "Brow");
}   // namespace ns_atexit_sRSMBrow

// @f4 0x142bb2bf0
namespace ns_atexit_sRSMBrowForward {
// src: PC_PDB_2019 0x142a4c950: sRSMBrowForward. One definition, two functions: its dynamic initializer 0x142a4c950 and its atexit
// destructor 0x142bb2bf0.
SettingT<GameSettingCollection> sRSMBrowForward("sRSMBrowForward", "Brow Forward");
}   // namespace ns_atexit_sRSMBrowForward

// @f4 0x142bb2c30
namespace ns_atexit_sRSMBrowHeight {
// src: PC_PDB_2019 0x142a4c9b0: sRSMBrowHeight. One definition, two functions: its dynamic initializer 0x142a4c9b0 and its atexit
// destructor 0x142bb2c30.
SettingT<GameSettingCollection> sRSMBrowHeight("sRSMBrowHeight", "Brow Height");
}   // namespace ns_atexit_sRSMBrowHeight

// @f4 0x142bb2c70
namespace ns_atexit_sRSMBrowTypes {
// src: PC_PDB_2019 0x142a4ca10: sRSMBrowTypes. One definition, two functions: its dynamic initializer 0x142a4ca10 and its atexit
// destructor 0x142bb2c70.
SettingT<GameSettingCollection> sRSMBrowTypes("sRSMBrowTypes", "Brow Type");
}   // namespace ns_atexit_sRSMBrowTypes

// @f4 0x142bb2cb0
namespace ns_atexit_sRSMBrowWidth {
// src: PC_PDB_2019 0x142a4ca70: sRSMBrowWidth. One definition, two functions: its dynamic initializer 0x142a4ca70 and its atexit
// destructor 0x142bb2cb0.
SettingT<GameSettingCollection> sRSMBrowWidth("sRSMBrowWidth", "Brow Width");
}   // namespace ns_atexit_sRSMBrowWidth

// @f4 0x142bb2cf0
namespace ns_atexit_sRSMCheekColor {
// src: PC_PDB_2019 0x142a4cad0: sRSMCheekColor. One definition, two functions: its dynamic initializer 0x142a4cad0 and its atexit
// destructor 0x142bb2cf0.
SettingT<GameSettingCollection> sRSMCheekColor("sRSMCheekColor", "Cheek Color");
}   // namespace ns_atexit_sRSMCheekColor

// @f4 0x142bb2d30
namespace ns_atexit_sRSMCheekColorLower {
// src: PC_PDB_2019 0x142a4cb30: sRSMCheekColorLower. One definition, two functions: its dynamic initializer 0x142a4cb30 and its atexit
// destructor 0x142bb2d30.
SettingT<GameSettingCollection> sRSMCheekColorLower("sRSMCheekColorLower", "Cheek Color Lower");
}   // namespace ns_atexit_sRSMCheekColorLower

// @f4 0x142bb2d70
namespace ns_atexit_sRSMCheekboneHeight {
// src: PC_PDB_2019 0x142a4cb90: sRSMCheekboneHeight. One definition, two functions: its dynamic initializer 0x142a4cb90 and its atexit
// destructor 0x142bb2d70.
SettingT<GameSettingCollection> sRSMCheekboneHeight("sRSMCheekboneHeight", "Cheekbone Height");
}   // namespace ns_atexit_sRSMCheekboneHeight

// @f4 0x142bb2db0
namespace ns_atexit_sRSMCheekboneWidth {
// src: PC_PDB_2019 0x142a4cbf0: sRSMCheekboneWidth. One definition, two functions: its dynamic initializer 0x142a4cbf0 and its atexit
// destructor 0x142bb2db0.
SettingT<GameSettingCollection> sRSMCheekboneWidth("sRSMCheekboneWidth", "Cheekbone Width");
}   // namespace ns_atexit_sRSMCheekboneWidth

// @f4 0x142bb2df0
namespace ns_atexit_sRSMChinColor {
// src: PC_PDB_2019 0x142a4cc50: sRSMChinColor. One definition, two functions: its dynamic initializer 0x142a4cc50 and its atexit
// destructor 0x142bb2df0.
SettingT<GameSettingCollection> sRSMChinColor("sRSMChinColor", "Chin Color");
}   // namespace ns_atexit_sRSMChinColor

// @f4 0x142bb2e30
namespace ns_atexit_sRSMChinForward {
// src: PC_PDB_2019 0x142a4ccb0: sRSMChinForward. One definition, two functions: its dynamic initializer 0x142a4ccb0 and its atexit
// destructor 0x142bb2e30.
SettingT<GameSettingCollection> sRSMChinForward("sRSMChinForward", "Chin Forward");
}   // namespace ns_atexit_sRSMChinForward

// @f4 0x142bb2e70
namespace ns_atexit_sRSMChinLength {
// src: PC_PDB_2019 0x142a4cd10: sRSMChinLength. One definition, two functions: its dynamic initializer 0x142a4cd10 and its atexit
// destructor 0x142bb2e70.
SettingT<GameSettingCollection> sRSMChinLength("sRSMChinLength", "Chin Length");
}   // namespace ns_atexit_sRSMChinLength

// @f4 0x142bb2eb0
namespace ns_atexit_sRSMChinWidth {
// src: PC_PDB_2019 0x142a4cd70: sRSMChinWidth. One definition, two functions: its dynamic initializer 0x142a4cd70 and its atexit
// destructor 0x142bb2eb0.
SettingT<GameSettingCollection> sRSMChinWidth("sRSMChinWidth", "Chin Width");
}   // namespace ns_atexit_sRSMChinWidth

// @f4 0x142bb2ef0
namespace ns_atexit_sRSMComplexion {
// src: PC_PDB_2019 0x142a4cdd0: sRSMComplexion. One definition, two functions: its dynamic initializer 0x142a4cdd0 and its atexit
// destructor 0x142bb2ef0.
SettingT<GameSettingCollection> sRSMComplexion("sRSMComplexion", "Complexion");
}   // namespace ns_atexit_sRSMComplexion

// @f4 0x142bb2f30
namespace ns_atexit_sRSMComplexionColor {
// src: PC_PDB_2019 0x142a4ce30: sRSMComplexionColor. One definition, two functions: its dynamic initializer 0x142a4ce30 and its atexit
// destructor 0x142bb2f30.
SettingT<GameSettingCollection> sRSMComplexionColor("sRSMComplexionColor", "Complexion Color");
}   // namespace ns_atexit_sRSMComplexionColor

// @f4 0x142bb2f70
namespace ns_atexit_sRSMConfirm {
// src: PC_PDB_2019 0x142a4ce90: sRSMConfirm. One definition, two functions: its dynamic initializer 0x142a4ce90 and its atexit
// destructor 0x142bb2f70.
SettingT<GameSettingCollection> sRSMConfirm("sRSMConfirm", "Are you sure you want to be this character?");
}   // namespace ns_atexit_sRSMConfirm

// @f4 0x142bb2fb0
namespace ns_atexit_sRSMConfirmDestruction {
// src: PC_PDB_2019 0x142a4cef0: sRSMConfirmDestruction. One definition, two functions: its dynamic initializer 0x142a4cef0 and its atexit
// destructor 0x142bb2fb0.
SettingT<GameSettingCollection> sRSMConfirmDestruction("sRSMConfirmDestruction", "Change preset and lose your changes?");
}   // namespace ns_atexit_sRSMConfirmDestruction

// @f4 0x142bb2ff0
namespace ns_atexit_sRSMDirt {
// src: PC_PDB_2019 0x142a4cf50: sRSMDirt. One definition, two functions: its dynamic initializer 0x142a4cf50 and its atexit
// destructor 0x142bb2ff0.
SettingT<GameSettingCollection> sRSMDirt("sRSMDirt", "Dirt");
}   // namespace ns_atexit_sRSMDirt

// @f4 0x142bb3030
namespace ns_atexit_sRSMDirtColor {
// src: PC_PDB_2019 0x142a4cfb0: sRSMDirtColor. One definition, two functions: its dynamic initializer 0x142a4cfb0 and its atexit
// destructor 0x142bb3030.
SettingT<GameSettingCollection> sRSMDirtColor("sRSMDirtColor", "Dirt Color");
}   // namespace ns_atexit_sRSMDirtColor

// @f4 0x142bb3070
namespace ns_atexit_sRSMEyeColor {
// src: PC_PDB_2019 0x142a4d010: sRSMEyeColor. One definition, two functions: its dynamic initializer 0x142a4d010 and its atexit
// destructor 0x142bb3070.
SettingT<GameSettingCollection> sRSMEyeColor("sRSMEyeColor", "Eye Color");
}   // namespace ns_atexit_sRSMEyeColor

// @f4 0x142bb30b0
namespace ns_atexit_sRSMEyeDepth {
// src: PC_PDB_2019 0x142a4d070: sRSMEyeDepth. One definition, two functions: its dynamic initializer 0x142a4d070 and its atexit
// destructor 0x142bb30b0.
SettingT<GameSettingCollection> sRSMEyeDepth("sRSMEyeDepth", "Eye Depth");
}   // namespace ns_atexit_sRSMEyeDepth

// @f4 0x142bb30f0
namespace ns_atexit_sRSMEyeHeight {
// src: PC_PDB_2019 0x142a4d0d0: sRSMEyeHeight. One definition, two functions: its dynamic initializer 0x142a4d0d0 and its atexit
// destructor 0x142bb30f0.
SettingT<GameSettingCollection> sRSMEyeHeight("sRSMEyeHeight", "Eye Height");
}   // namespace ns_atexit_sRSMEyeHeight

// @f4 0x142bb3130
namespace ns_atexit_sRSMEyeSocketLowerColor {
// src: PC_PDB_2019 0x142a4d130: sRSMEyeSocketLowerColor. One definition, two functions: its dynamic initializer 0x142a4d130 and its atexit
// destructor 0x142bb3130.
SettingT<GameSettingCollection> sRSMEyeSocketLowerColor("sRSMEyeSocketLowerColor", "Eye Tint");
}   // namespace ns_atexit_sRSMEyeSocketLowerColor

// @f4 0x142bb3170
namespace ns_atexit_sRSMEyeSocketUpperColor {
// src: PC_PDB_2019 0x142a4d190: sRSMEyeSocketUpperColor. One definition, two functions: its dynamic initializer 0x142a4d190 and its atexit
// destructor 0x142bb3170.
SettingT<GameSettingCollection> sRSMEyeSocketUpperColor("sRSMEyeSocketUpperColor", "Eye Shadow");
}   // namespace ns_atexit_sRSMEyeSocketUpperColor

// @f4 0x142bb31b0
namespace ns_atexit_sRSMEyeTypes {
// src: PC_PDB_2019 0x142a4d1f0: sRSMEyeTypes. One definition, two functions: its dynamic initializer 0x142a4d1f0 and its atexit
// destructor 0x142bb31b0.
SettingT<GameSettingCollection> sRSMEyeTypes("sRSMEyeTypes", "Eye Shape");
}   // namespace ns_atexit_sRSMEyeTypes

// @f4 0x142bb31f0
namespace ns_atexit_sRSMEyeWidth {
// src: PC_PDB_2019 0x142a4d250: sRSMEyeWidth. One definition, two functions: its dynamic initializer 0x142a4d250 and its atexit
// destructor 0x142bb31f0.
SettingT<GameSettingCollection> sRSMEyeWidth("sRSMEyeWidth", "Eye Width");
}   // namespace ns_atexit_sRSMEyeWidth

// @f4 0x142bb3230
namespace ns_atexit_sRSMEyelinerColor {
// src: PC_PDB_2019 0x142a4d2b0: sRSMEyelinerColor. One definition, two functions: its dynamic initializer 0x142a4d2b0 and its atexit
// destructor 0x142bb3230.
SettingT<GameSettingCollection> sRSMEyelinerColor("sRSMEyelinerColor", "Eyeliner Color");
}   // namespace ns_atexit_sRSMEyelinerColor

// @f4 0x142bb3270
namespace ns_atexit_sRSMEyes {
// src: PC_PDB_2019 0x142a4d310: sRSMEyes. One definition, two functions: its dynamic initializer 0x142a4d310 and its atexit
// destructor 0x142bb3270.
SettingT<GameSettingCollection> sRSMEyes("sRSMEyes", "Eyes");
}   // namespace ns_atexit_sRSMEyes

// @f4 0x142bb32b0
namespace ns_atexit_sRSMFace {
// src: PC_PDB_2019 0x142a4d370: sRSMFace. One definition, two functions: its dynamic initializer 0x142a4d370 and its atexit
// destructor 0x142bb32b0.
SettingT<GameSettingCollection> sRSMFace("sRSMFace", "Face");
}   // namespace ns_atexit_sRSMFace

// @f4 0x142bb32f0
namespace ns_atexit_sRSMFacialHairColorPresets {
// src: PC_PDB_2019 0x142a4d3d0: sRSMFacialHairColorPresets. One definition, two functions: its dynamic initializer 0x142a4d3d0 and its atexit
// destructor 0x142bb32f0.
SettingT<GameSettingCollection> sRSMFacialHairColorPresets("sRSMFacialHairColorPresets", "Facial Hair Color");
}   // namespace ns_atexit_sRSMFacialHairColorPresets

// @f4 0x142bb3330
namespace ns_atexit_sRSMFacialHairPresets {
// src: PC_PDB_2019 0x142a4d430: sRSMFacialHairPresets. One definition, two functions: its dynamic initializer 0x142a4d430 and its atexit
// destructor 0x142bb3330.
SettingT<GameSettingCollection> sRSMFacialHairPresets("sRSMFacialHairPresets", "Facial Hair");
}   // namespace ns_atexit_sRSMFacialHairPresets

// @f4 0x142bb3370
namespace ns_atexit_sRSMForeheadColor {
// src: PC_PDB_2019 0x142a4d490: sRSMForeheadColor. One definition, two functions: its dynamic initializer 0x142a4d490 and its atexit
// destructor 0x142bb3370.
SettingT<GameSettingCollection> sRSMForeheadColor("sRSMForeheadColor", "Forehead Color");
}   // namespace ns_atexit_sRSMForeheadColor

// @f4 0x142bb33b0
namespace ns_atexit_sRSMHair {
// src: PC_PDB_2019 0x142a4d4f0: sRSMHair. One definition, two functions: its dynamic initializer 0x142a4d4f0 and its atexit
// destructor 0x142bb33b0.
SettingT<GameSettingCollection> sRSMHair("sRSMHair", "Hair");
}   // namespace ns_atexit_sRSMHair

// @f4 0x142bb33f0
namespace ns_atexit_sRSMHairColorPresets {
// src: PC_PDB_2019 0x142a4d550: sRSMHairColorPresets. One definition, two functions: its dynamic initializer 0x142a4d550 and its atexit
// destructor 0x142bb33f0.
SettingT<GameSettingCollection> sRSMHairColorPresets("sRSMHairColorPresets", "Hair Color");
}   // namespace ns_atexit_sRSMHairColorPresets

// @f4 0x142bb3430
namespace ns_atexit_sRSMHairPresets {
// src: PC_PDB_2019 0x142a4d5b0: sRSMHairPresets. One definition, two functions: its dynamic initializer 0x142a4d5b0 and its atexit
// destructor 0x142bb3430.
SettingT<GameSettingCollection> sRSMHairPresets("sRSMHairPresets", "Hair");
}   // namespace ns_atexit_sRSMHairPresets

// @f4 0x142bb3470
namespace ns_atexit_sRSMHead {
// src: PC_PDB_2019 0x142a4d610: sRSMHead. One definition, two functions: its dynamic initializer 0x142a4d610 and its atexit
// destructor 0x142bb3470.
SettingT<GameSettingCollection> sRSMHead("sRSMHead", "Head");
}   // namespace ns_atexit_sRSMHead

// @f4 0x142bb34b0
namespace ns_atexit_sRSMHeadPresets {
// src: PC_PDB_2019 0x142a4d670: sRSMHeadPresets. One definition, two functions: its dynamic initializer 0x142a4d670 and its atexit
// destructor 0x142bb34b0.
SettingT<GameSettingCollection> sRSMHeadPresets("sRSMHeadPresets", "Presets");
}   // namespace ns_atexit_sRSMHeadPresets

// @f4 0x142bb34f0
namespace ns_atexit_sRSMJawForward {
// src: PC_PDB_2019 0x142a4d6d0: sRSMJawForward. One definition, two functions: its dynamic initializer 0x142a4d6d0 and its atexit
// destructor 0x142bb34f0.
SettingT<GameSettingCollection> sRSMJawForward("sRSMJawForward", "Jaw Forward");
}   // namespace ns_atexit_sRSMJawForward

// @f4 0x142bb3530
namespace ns_atexit_sRSMJawHeight {
// src: PC_PDB_2019 0x142a4d730: sRSMJawHeight. One definition, two functions: its dynamic initializer 0x142a4d730 and its atexit
// destructor 0x142bb3530.
SettingT<GameSettingCollection> sRSMJawHeight("sRSMJawHeight", "Jaw Height");
}   // namespace ns_atexit_sRSMJawHeight

// @f4 0x142bb3570
namespace ns_atexit_sRSMJawWidth {
// src: PC_PDB_2019 0x142a4d790: sRSMJawWidth. One definition, two functions: its dynamic initializer 0x142a4d790 and its atexit
// destructor 0x142bb3570.
SettingT<GameSettingCollection> sRSMJawWidth("sRSMJawWidth", "Jaw Width");
}   // namespace ns_atexit_sRSMJawWidth

// @f4 0x142bb35b0
namespace ns_atexit_sRSMLaughLines {
// src: PC_PDB_2019 0x142a4d7f0: sRSMLaughLines. One definition, two functions: its dynamic initializer 0x142a4d7f0 and its atexit
// destructor 0x142bb35b0.
SettingT<GameSettingCollection> sRSMLaughLines("sRSMLaughLines", "Laugh Lines");
}   // namespace ns_atexit_sRSMLaughLines

// @f4 0x142bb35f0
namespace ns_atexit_sRSMLipColor {
// src: PC_PDB_2019 0x142a4d850: sRSMLipColor. One definition, two functions: its dynamic initializer 0x142a4d850 and its atexit
// destructor 0x142bb35f0.
SettingT<GameSettingCollection> sRSMLipColor("sRSMLipColor", "Lip Color");
}   // namespace ns_atexit_sRSMLipColor

// @f4 0x142bb3630
namespace ns_atexit_sRSMMouth {
// src: PC_PDB_2019 0x142a4d8b0: sRSMMouth. One definition, two functions: its dynamic initializer 0x142a4d8b0 and its atexit
// destructor 0x142bb3630.
SettingT<GameSettingCollection> sRSMMouth("sRSMMouth", "Mouth");
}   // namespace ns_atexit_sRSMMouth

// @f4 0x142bb3670
namespace ns_atexit_sRSMMouthForward {
// src: PC_PDB_2019 0x142a4d910: sRSMMouthForward. One definition, two functions: its dynamic initializer 0x142a4d910 and its atexit
// destructor 0x142bb3670.
SettingT<GameSettingCollection> sRSMMouthForward("sRSMMouthForward", "Mouth Forward");
}   // namespace ns_atexit_sRSMMouthForward

// @f4 0x142bb36b0
namespace ns_atexit_sRSMMouthHeight {
// src: PC_PDB_2019 0x142a4d970: sRSMMouthHeight. One definition, two functions: its dynamic initializer 0x142a4d970 and its atexit
// destructor 0x142bb36b0.
SettingT<GameSettingCollection> sRSMMouthHeight("sRSMMouthHeight", "Mouth Height");
}   // namespace ns_atexit_sRSMMouthHeight

// @f4 0x142bb36f0
namespace ns_atexit_sRSMMouthTypes {
// src: PC_PDB_2019 0x142a4d9d0: sRSMMouthTypes. One definition, two functions: its dynamic initializer 0x142a4d9d0 and its atexit
// destructor 0x142bb36f0.
SettingT<GameSettingCollection> sRSMMouthTypes("sRSMMouthTypes", "Mouth Shape");
}   // namespace ns_atexit_sRSMMouthTypes

// @f4 0x142bb3730
namespace ns_atexit_sRSMName {
// src: PC_PDB_2019 0x142a4da30: sRSMName. One definition, two functions: its dynamic initializer 0x142a4da30 and its atexit
// destructor 0x142bb3730.
SettingT<GameSettingCollection> sRSMName("sRSMName", "Name");
}   // namespace ns_atexit_sRSMName

// @f4 0x142bb3770
namespace ns_atexit_sRSMNameWarning {
// src: PC_PDB_2019 0x142a4da90: sRSMNameWarning. One definition, two functions: its dynamic initializer 0x142a4da90 and its atexit
// destructor 0x142bb3770.
SettingT<GameSettingCollection> sRSMNameWarning("sRSMNameWarning", "Rename character.");
}   // namespace ns_atexit_sRSMNameWarning

// @f4 0x142bb37b0
namespace ns_atexit_sRSMNeckColor {
// src: PC_PDB_2019 0x142a4daf0: sRSMNeckColor. One definition, two functions: its dynamic initializer 0x142a4daf0 and its atexit
// destructor 0x142bb37b0.
SettingT<GameSettingCollection> sRSMNeckColor("sRSMNeckColor", "Neck Color");
}   // namespace ns_atexit_sRSMNeckColor

// @f4 0x142bb37f0
namespace ns_atexit_sRSMNoseColor {
// src: PC_PDB_2019 0x142a4db50: sRSMNoseColor. One definition, two functions: its dynamic initializer 0x142a4db50 and its atexit
// destructor 0x142bb37f0.
SettingT<GameSettingCollection> sRSMNoseColor("sRSMNoseColor", "Nose Color");
}   // namespace ns_atexit_sRSMNoseColor

// @f4 0x142bb3830
namespace ns_atexit_sRSMNoseHeight {
// src: PC_PDB_2019 0x142a4dbb0: sRSMNoseHeight. One definition, two functions: its dynamic initializer 0x142a4dbb0 and its atexit
// destructor 0x142bb3830.
SettingT<GameSettingCollection> sRSMNoseHeight("sRSMNoseHeight", "Nose Height");
}   // namespace ns_atexit_sRSMNoseHeight

// @f4 0x142bb3870
namespace ns_atexit_sRSMNoseLength {
// src: PC_PDB_2019 0x142a4dc10: sRSMNoseLength. One definition, two functions: its dynamic initializer 0x142a4dc10 and its atexit
// destructor 0x142bb3870.
SettingT<GameSettingCollection> sRSMNoseLength("sRSMNoseLength", "Nose Length");
}   // namespace ns_atexit_sRSMNoseLength

// @f4 0x142bb38b0
namespace ns_atexit_sRSMNoseTypes {
// src: PC_PDB_2019 0x142a4dc70: sRSMNoseTypes. One definition, two functions: its dynamic initializer 0x142a4dc70 and its atexit
// destructor 0x142bb38b0.
SettingT<GameSettingCollection> sRSMNoseTypes("sRSMNoseTypes", "Nose Type");
}   // namespace ns_atexit_sRSMNoseTypes

// @f4 0x142bb38f0
namespace ns_atexit_sRSMPaint {
// src: PC_PDB_2019 0x142a4dcd0: sRSMPaint. One definition, two functions: its dynamic initializer 0x142a4dcd0 and its atexit
// destructor 0x142bb38f0.
SettingT<GameSettingCollection> sRSMPaint("sRSMPaint", "War Paint");
}   // namespace ns_atexit_sRSMPaint

// @f4 0x142bb3930
namespace ns_atexit_sRSMPaintColor {
// src: PC_PDB_2019 0x142a4dd30: sRSMPaintColor. One definition, two functions: its dynamic initializer 0x142a4dd30 and its atexit
// destructor 0x142bb3930.
SettingT<GameSettingCollection> sRSMPaintColor("sRSMPaintColor", "War Paint Color");
}   // namespace ns_atexit_sRSMPaintColor

// @f4 0x142bb3970
namespace ns_atexit_sRSMRace {
// src: PC_PDB_2019 0x142a4dd90: sRSMRace. One definition, two functions: its dynamic initializer 0x142a4dd90 and its atexit
// destructor 0x142bb3970.
SettingT<GameSettingCollection> sRSMRace("sRSMRace", "Race");
}   // namespace ns_atexit_sRSMRace

// @f4 0x142bb39b0
namespace ns_atexit_sRSMScars {
// src: PC_PDB_2019 0x142a4ddf0: sRSMScars. One definition, two functions: its dynamic initializer 0x142a4ddf0 and its atexit
// destructor 0x142bb39b0.
SettingT<GameSettingCollection> sRSMScars("sRSMScars", "Scars");
}   // namespace ns_atexit_sRSMScars

// @f4 0x142bb39f0
namespace ns_atexit_sRSMSex {
// src: PC_PDB_2019 0x142a4de50: sRSMSex. One definition, two functions: its dynamic initializer 0x142a4de50 and its atexit
// destructor 0x142bb39f0.
SettingT<GameSettingCollection> sRSMSex("sRSMSex", "Sex");
}   // namespace ns_atexit_sRSMSex

// @f4 0x142bb3a30
namespace ns_atexit_sRSMSkinColor {
// src: PC_PDB_2019 0x142a4deb0: sRSMSkinColor. One definition, two functions: its dynamic initializer 0x142a4deb0 and its atexit
// destructor 0x142bb3a30.
SettingT<GameSettingCollection> sRSMSkinColor("sRSMSkinColor", "Skin Tone");
}   // namespace ns_atexit_sRSMSkinColor

// @f4 0x142bb3a70
namespace ns_atexit_sRSMTone {
// src: PC_PDB_2019 0x142a4df10: sRSMTone. One definition, two functions: its dynamic initializer 0x142a4df10 and its atexit
// destructor 0x142bb3a70.
SettingT<GameSettingCollection> sRSMTone("sRSMTone", "Skin Tone");
}   // namespace ns_atexit_sRSMTone

// @f4 0x142bb3ab0
namespace ns_atexit_sRSMWeight {
// src: PC_PDB_2019 0x142a4df70: sRSMWeight. One definition, two functions: its dynamic initializer 0x142a4df70 and its atexit
// destructor 0x142bb3ab0.
SettingT<GameSettingCollection> sRSMWeight("sRSMWeight", "Weight");
}   // namespace ns_atexit_sRSMWeight

// @f4 0x142bb3af0
namespace ns_atexit_sRadSoundTierThresholds {
// src: PC_PDB_2019 0x142a4dfd0: sRadSoundTierThresholds. One definition, two functions: its dynamic initializer 0x142a4dfd0 and its atexit
// destructor 0x142bb3af0.
SettingT<GameSettingCollection> sRadSoundTierThresholds("sRadSoundTierThresholds", "1,5,10,17,25,35");
}   // namespace ns_atexit_sRadSoundTierThresholds

// @f4 0x142bb3b30
namespace ns_atexit_sRadioSignalLost {
// src: PC_PDB_2019 0x142a4e030: sRadioSignalLost. One definition, two functions: its dynamic initializer 0x142a4e030 and its atexit
// destructor 0x142bb3b30.
SettingT<GameSettingCollection> sRadioSignalLost("sRadioSignalLost", "%s signal lost.");
}   // namespace ns_atexit_sRadioSignalLost

// @f4 0x142bb3b70
namespace ns_atexit_sRadioStationDefaultName {
// src: PC_PDB_2019 0x142a4e090: sRadioStationDefaultName. One definition, two functions: its dynamic initializer 0x142a4e090 and its atexit
// destructor 0x142bb3b70.
SettingT<GameSettingCollection> sRadioStationDefaultName("sRadioStationDefaultName", "Radio");
}   // namespace ns_atexit_sRadioStationDefaultName

// @f4 0x142bb3bb0
namespace ns_atexit_sRadioStationDiscovered {
// src: PC_PDB_2019 0x142a4e0f0: sRadioStationDiscovered. One definition, two functions: its dynamic initializer 0x142a4e0f0 and its atexit
// destructor 0x142bb3bb0.
SettingT<GameSettingCollection> sRadioStationDiscovered("sRadioStationDiscovered", "%s signal found.");
}   // namespace ns_atexit_sRadioStationDiscovered

// @f4 0x142bb3bf0
namespace ns_atexit_sRangeText {
// src: PC_PDB_2019 0x142a4e150: sRangeText. One definition, two functions: its dynamic initializer 0x142a4e150 and its atexit
// destructor 0x142bb3bf0.
SettingT<GameSettingCollection> sRangeText("sRangeText", "Range");
}   // namespace ns_atexit_sRangeText

// @f4 0x142bb3c30
namespace ns_atexit_sRanksText {
// src: PC_PDB_2019 0x142a4e1b0: sRanksText. One definition, two functions: its dynamic initializer 0x142a4e1b0 and its atexit
// destructor 0x142bb3c30.
SettingT<GameSettingCollection> sRanksText("sRanksText", "Ranks");
}   // namespace ns_atexit_sRanksText

// @f4 0x142bb3c70
namespace ns_atexit_sRead {
// src: PC_PDB_2019 0x142a4e210: sRead. One definition, two functions: its dynamic initializer 0x142a4e210 and its atexit
// destructor 0x142bb3c70.
SettingT<GameSettingCollection> sRead("sRead", "Read");
}   // namespace ns_atexit_sRead

// @f4 0x142bb3cb0
namespace ns_atexit_sRemoteActivation {
// src: PC_PDB_2019 0x142a4e270: sRemoteActivation. One definition, two functions: its dynamic initializer 0x142a4e270 and its atexit
// destructor 0x142bb3cb0.
SettingT<GameSettingCollection> sRemoteActivation("sRemoteActivation", "This object is activated from somewhere else.");
}   // namespace ns_atexit_sRemoteActivation

// @f4 0x142bb3cf0
namespace ns_atexit_sRemove {
// src: PC_PDB_2019 0x142a4e2d0: sRemove. One definition, two functions: its dynamic initializer 0x142a4e2d0 and its atexit
// destructor 0x142bb3cf0.
SettingT<GameSettingCollection> sRemove("sRemove", "Remove");
}   // namespace ns_atexit_sRemove

// @f4 0x142bb3d30
namespace ns_atexit_sRemoveCrimeGold {
// src: PC_PDB_2019 0x142a4e330: sRemoveCrimeGold. One definition, two functions: its dynamic initializer 0x142a4e330 and its atexit
// destructor 0x142bb3d30.
SettingT<GameSettingCollection> sRemoveCrimeGold("sRemoveCrimeGold", "crimegold removed from");
}   // namespace ns_atexit_sRemoveCrimeGold

// @f4 0x142bb3d70
namespace ns_atexit_sRemoveItemfromInventory {
// src: PC_PDB_2019 0x142a4e390: sRemoveItemfromInventory. One definition, two functions: its dynamic initializer 0x142a4e390 and its atexit
// destructor 0x142bb3d70.
SettingT<GameSettingCollection> sRemoveItemfromInventory("sRemoveItemfromInventory", "Removed");
}   // namespace ns_atexit_sRemoveItemfromInventory

// @f4 0x142bb3db0
namespace ns_atexit_sRenameItem {
// src: PC_PDB_2019 0x142a4e3f0: sRenameItem. One definition, two functions: its dynamic initializer 0x142a4e3f0 and its atexit
// destructor 0x142bb3db0.
SettingT<GameSettingCollection> sRenameItem("sRenameItem", "Rename Item");
}   // namespace ns_atexit_sRenameItem

// @f4 0x142bb3df0
namespace ns_atexit_sRepair {
// src: PC_PDB_2019 0x142a4e450: sRepair. One definition, two functions: its dynamic initializer 0x142a4e450 and its atexit
// destructor 0x142bb3df0.
SettingT<GameSettingCollection> sRepair("sRepair", "REPAIR");
}   // namespace ns_atexit_sRepair

// @f4 0x142bb3e30
namespace ns_atexit_sRepairAllItems {
// src: PC_PDB_2019 0x142a4e4b0: sRepairAllItems. One definition, two functions: its dynamic initializer 0x142a4e4b0 and its atexit
// destructor 0x142bb3e30.
SettingT<GameSettingCollection> sRepairAllItems("sRepairAllItems", "Repair All (%d)");
}   // namespace ns_atexit_sRepairAllItems

// @f4 0x142bb3e70
namespace ns_atexit_sRepairCost {
// src: PC_PDB_2019 0x142a4e510: sRepairCost. One definition, two functions: its dynamic initializer 0x142a4e510 and its atexit
// destructor 0x142bb3e70.
SettingT<GameSettingCollection> sRepairCost("sRepairCost", "Cost: %d caps");
}   // namespace ns_atexit_sRepairCost

// @f4 0x142bb3eb0
namespace ns_atexit_sRepairItem {
// src: PC_PDB_2019 0x142a4e570: sRepairItem. One definition, two functions: its dynamic initializer 0x142a4e570 and its atexit
// destructor 0x142bb3eb0.
SettingT<GameSettingCollection> sRepairItem("sRepairItem", "Repair");
}   // namespace ns_atexit_sRepairItem

// @f4 0x142bb3ef0
namespace ns_atexit_sRepairServicesTitle {
// src: PC_PDB_2019 0x142a4e5d0: sRepairServicesTitle. One definition, two functions: its dynamic initializer 0x142a4e5d0 and its atexit
// destructor 0x142bb3ef0.
SettingT<GameSettingCollection> sRepairServicesTitle("sRepairServicesTitle", "Repair Services");
}   // namespace ns_atexit_sRepairServicesTitle

// @f4 0x142bb3f30
namespace ns_atexit_sRepairSkill {
// src: PC_PDB_2019 0x142a4e630: sRepairSkill. One definition, two functions: its dynamic initializer 0x142a4e630 and its atexit
// destructor 0x142bb3f30.
SettingT<GameSettingCollection> sRepairSkill("sRepairSkill", "Repair Skill");
}   // namespace ns_atexit_sRepairSkill

// @f4 0x142bb3f70
namespace ns_atexit_sRepairSkillTooLow {
// src: PC_PDB_2019 0x142a4e690: sRepairSkillTooLow. One definition, two functions: its dynamic initializer 0x142a4e690 and its atexit
// destructor 0x142bb3f70.
SettingT<GameSettingCollection> sRepairSkillTooLow("sRepairSkillTooLow", "%d%s REPAIR SKILL NEEDED");
}   // namespace ns_atexit_sRepairSkillTooLow

// @f4 0x142bb3fb0
namespace ns_atexit_sRequiredComponents {
// src: PC_PDB_2019 0x142a4e6f0: sRequiredComponents. One definition, two functions: its dynamic initializer 0x142a4e6f0 and its atexit
// destructor 0x142bb3fb0.
SettingT<GameSettingCollection> sRequiredComponents("sRequiredComponents", "Required Components");
}   // namespace ns_atexit_sRequiredComponents

// @f4 0x142bb3ff0
namespace ns_atexit_sRequirements {
// src: PC_PDB_2019 0x142a4e750: sRequirements. One definition, two functions: its dynamic initializer 0x142a4e750 and its atexit
// destructor 0x142bb3ff0.
SettingT<GameSettingCollection> sRequirements("sRequirements", "Requirements");
}   // namespace ns_atexit_sRequirements

// @f4 0x142bb4030
namespace ns_atexit_sRequirementsNone {
// src: PC_PDB_2019 0x142a4e7b0: sRequirementsNone. One definition, two functions: its dynamic initializer 0x142a4e7b0 and its atexit
// destructor 0x142bb4030.
SettingT<GameSettingCollection> sRequirementsNone("sRequirementsNone", "none");
}   // namespace ns_atexit_sRequirementsNone

// @f4 0x142bb4070
namespace ns_atexit_sRequirementsText {
// src: PC_PDB_2019 0x142a4e810: sRequirementsText. One definition, two functions: its dynamic initializer 0x142a4e810 and its atexit
// destructor 0x142bb4070.
SettingT<GameSettingCollection> sRequirementsText("sRequirementsText", "Requires: ");
}   // namespace ns_atexit_sRequirementsText

// @f4 0x142bb40b0
namespace ns_atexit_sRestartBecauseContentRemoved {
// src: PC_PDB_2019 0x142a4e870: sRestartBecauseContentRemoved. One definition, two functions: its dynamic initializer 0x142a4e870 and its atexit
// destructor 0x142bb40b0.
SettingT<GameSettingCollection> sRestartBecauseContentRemoved("sRestartBecauseContentRemoved", "The game must restart now because downloaded content has been removed.");
}   // namespace ns_atexit_sRestartBecauseContentRemoved

// @f4 0x142bb40f0
namespace ns_atexit_sRestartSignedOut {
// src: PC_PDB_2019 0x142a4e8d0: sRestartSignedOut. One definition, two functions: its dynamic initializer 0x142a4e8d0 and its atexit
// destructor 0x142bb40f0.
SettingT<GameSettingCollection> sRestartSignedOut("sRestartSignedOut", "You have signed out of your profile and will now be returned to the main menu.");
}   // namespace ns_atexit_sRestartSignedOut

// @f4 0x142bb4130
namespace ns_atexit_sRestartToUseNewContent {
// src: PC_PDB_2019 0x142a4e930: sRestartToUseNewContent. One definition, two functions: its dynamic initializer 0x142a4e930 and its atexit
// destructor 0x142bb4130.
SettingT<GameSettingCollection> sRestartToUseNewContent("sRestartToUseNewContent", "New content has been added.  You will need to restart to use this content.  All unsaved progress will be lost.");
}   // namespace ns_atexit_sRestartToUseNewContent

// @f4 0x142bb4170
namespace ns_atexit_sRestartToUseProfileContent {
// src: PC_PDB_2019 0x142a4e990: sRestartToUseProfileContent. One definition, two functions: its dynamic initializer 0x142a4e990 and its atexit
// destructor 0x142bb4170.
SettingT<GameSettingCollection> sRestartToUseProfileContent("sRestartToUseProfileContent", "In order to use the downloaded content associated with this profile, you will need to restart.");
}   // namespace ns_atexit_sRestartToUseProfileContent

// @f4 0x142bb41b0
namespace ns_atexit_sRestoration {
// src: PC_PDB_2019 0x142a4e9f0: sRestoration. One definition, two functions: its dynamic initializer 0x142a4e9f0 and its atexit
// destructor 0x142bb41b0.
SettingT<GameSettingCollection> sRestoration("sRestoration", "RESTORATION");
}   // namespace ns_atexit_sRestoration

// @f4 0x142bb41f0
namespace ns_atexit_sReturn {
// src: PC_PDB_2019 0x142a4ea50: sReturn. One definition, two functions: its dynamic initializer 0x142a4ea50 and its atexit
// destructor 0x142bb41f0.
SettingT<GameSettingCollection> sReturn("sReturn", "Return");
}   // namespace ns_atexit_sReturn

// @f4 0x142bb4230
namespace ns_atexit_sRewardXP {
// src: PC_PDB_2019 0x142a4eab0: sRewardXP. One definition, two functions: its dynamic initializer 0x142a4eab0 and its atexit
// destructor 0x142bb4230.
SettingT<GameSettingCollection> sRewardXP("sRewardXP", "Experience Points Earned");
}   // namespace ns_atexit_sRewardXP

// @f4 0x142bb4270
namespace ns_atexit_sRewardXPIcon {
// src: PC_PDB_2019 0x142a4eb10: sRewardXPIcon. One definition, two functions: its dynamic initializer 0x142a4eb10 and its atexit
// destructor 0x142bb4270.
SettingT<GameSettingCollection> sRewardXPIcon("sRewardXPIcon", "Interface\\Shared\\Messages\\glow_XP_Gain.dds");
}   // namespace ns_atexit_sRewardXPIcon

// @f4 0x142bb42b0
namespace ns_atexit_sRide {
// src: PC_PDB_2019 0x142a4eb70: sRide. One definition, two functions: its dynamic initializer 0x142a4eb70 and its atexit
// destructor 0x142bb42b0.
SettingT<GameSettingCollection> sRide("sRide", "Ride");
}   // namespace ns_atexit_sRide

// @f4 0x142bb42f0
namespace ns_atexit_sSaveFailed {
// src: PC_PDB_2019 0x142a4ebd0: sSaveFailed. One definition, two functions: its dynamic initializer 0x142a4ebd0 and its atexit
// destructor 0x142bb42f0.
SettingT<GameSettingCollection> sSaveFailed("sSaveFailed", "Save failed.");
}   // namespace ns_atexit_sSaveFailed

// @f4 0x142bb4330
namespace ns_atexit_sSaveGameContentIsMissing {
// src: PC_PDB_2019 0x142a4ec30: sSaveGameContentIsMissing. One definition, two functions: its dynamic initializer 0x142a4ec30 and its atexit
// destructor 0x142bb4330.
SettingT<GameSettingCollection> sSaveGameContentIsMissing("sSaveGameContentIsMissing", "This save relies on content that is no longer present. Some objects may no longer be available. Continue Loading?");
}   // namespace ns_atexit_sSaveGameContentIsMissing

// @f4 0x142bb4370
namespace ns_atexit_sSaveGameCorrupt {
// src: PC_PDB_2019 0x142a4ec90: sSaveGameCorrupt. One definition, two functions: its dynamic initializer 0x142a4ec90 and its atexit
// destructor 0x142bb4370.
SettingT<GameSettingCollection> sSaveGameCorrupt("sSaveGameCorrupt", "SAVE CORRUPT");
}   // namespace ns_atexit_sSaveGameCorrupt

// @f4 0x142bb43b0
namespace ns_atexit_sSaveGameCorruptMenuMessage {
// src: PC_PDB_2019 0x142a4ecf0: sSaveGameCorruptMenuMessage. One definition, two functions: its dynamic initializer 0x142a4ecf0 and its atexit
// destructor 0x142bb43b0.
SettingT<GameSettingCollection> sSaveGameCorruptMenuMessage("sSaveGameCorruptMenuMessage", "The save game is corrupt and cannot be loaded.");
}   // namespace ns_atexit_sSaveGameCorruptMenuMessage

// @f4 0x142bb43f0
namespace ns_atexit_sSaveGameIsCorrupt {
// src: PC_PDB_2019 0x142a4ed50: sSaveGameIsCorrupt. One definition, two functions: its dynamic initializer 0x142a4ed50 and its atexit
// destructor 0x142bb43f0.
SettingT<GameSettingCollection> sSaveGameIsCorrupt("sSaveGameIsCorrupt", "The save game is corrupt.  Returning to game.");
}   // namespace ns_atexit_sSaveGameIsCorrupt

// @f4 0x142bb4430
namespace ns_atexit_sSaveGameNoLongerAvailable {
// src: PC_PDB_2019 0x142a4edb0: sSaveGameNoLongerAvailable. One definition, two functions: its dynamic initializer 0x142a4edb0 and its atexit
// destructor 0x142bb4430.
SettingT<GameSettingCollection> sSaveGameNoLongerAvailable("sSaveGameNoLongerAvailable", "The save game is no longer available.  Returning to game.");
}   // namespace ns_atexit_sSaveGameNoLongerAvailable

// @f4 0x142bb4470
namespace ns_atexit_sSaveGameNoMasterFilesFound {
// src: PC_PDB_2019 0x142a4ee10: sSaveGameNoMasterFilesFound. One definition, two functions: its dynamic initializer 0x142a4ee10 and its atexit
// destructor 0x142bb4470.
SettingT<GameSettingCollection> sSaveGameNoMasterFilesFound("sSaveGameNoMasterFilesFound", "None of the master files used in this save game are loaded.  Returning to game.");
}   // namespace ns_atexit_sSaveGameNoMasterFilesFound

// @f4 0x142bb44b0
namespace ns_atexit_sSaveGameOldVersion {
// src: PC_PDB_2019 0x142a4ee70: sSaveGameOldVersion. One definition, two functions: its dynamic initializer 0x142a4ee70 and its atexit
// destructor 0x142bb44b0.
SettingT<GameSettingCollection> sSaveGameOldVersion("sSaveGameOldVersion", "SAVE OBSOLETE");
}   // namespace ns_atexit_sSaveGameOldVersion

// @f4 0x142bb44f0
namespace ns_atexit_sSaveNotAvailable {
// src: PC_PDB_2019 0x142a4eed0: sSaveNotAvailable. One definition, two functions: its dynamic initializer 0x142a4eed0 and its atexit
// destructor 0x142bb44f0.
SettingT<GameSettingCollection> sSaveNotAvailable("sSaveNotAvailable", "No valid save game found.");
}   // namespace ns_atexit_sSaveNotAvailable

// @f4 0x142bb4530
namespace ns_atexit_sSaveOverSaveGame {
// src: PC_PDB_2019 0x142a4ef30: sSaveOverSaveGame. One definition, two functions: its dynamic initializer 0x142a4ef30 and its atexit
// destructor 0x142bb4530.
SettingT<GameSettingCollection> sSaveOverSaveGame("sSaveOverSaveGame", "Are you sure you want to overwrite this save game?");
}   // namespace ns_atexit_sSaveOverSaveGame

// @f4 0x142bb4570
namespace ns_atexit_sSaveSuccessful {
// src: PC_PDB_2019 0x142a4ef90: sSaveSuccessful. One definition, two functions: its dynamic initializer 0x142a4ef90 and its atexit
// destructor 0x142bb4570.
SettingT<GameSettingCollection> sSaveSuccessful("sSaveSuccessful", "Save successful.");
}   // namespace ns_atexit_sSaveSuccessful

// @f4 0x142bb45b0
namespace ns_atexit_sSceneBlockingActorActivation {
// src: PC_PDB_2019 0x142a4eff0: sSceneBlockingActorActivation. One definition, two functions: its dynamic initializer 0x142a4eff0 and its atexit
// destructor 0x142bb45b0.
SettingT<GameSettingCollection> sSceneBlockingActorActivation("sSceneBlockingActorActivation", "This person is in a conversation.");
}   // namespace ns_atexit_sSceneBlockingActorActivation

// @f4 0x142bb45f0
namespace ns_atexit_sScrapItem {
// src: PC_PDB_2019 0x142a4f050: sScrapItem. One definition, two functions: its dynamic initializer 0x142a4f050 and its atexit
// destructor 0x142bb45f0.
SettingT<GameSettingCollection> sScrapItem("sScrapItem", "Scrap item?");
}   // namespace ns_atexit_sScrapItem

// @f4 0x142bb4630
namespace ns_atexit_sScrollEquipped {
// src: PC_PDB_2019 0x142a4f0b0: sScrollEquipped. One definition, two functions: its dynamic initializer 0x142a4f0b0 and its atexit
// destructor 0x142bb4630.
SettingT<GameSettingCollection> sScrollEquipped("sScrollEquipped", " equipped.");
}   // namespace ns_atexit_sScrollEquipped

// @f4 0x142bb4670
namespace ns_atexit_sScrolls {
// src: PC_PDB_2019 0x142a4f110: sScrolls. One definition, two functions: its dynamic initializer 0x142a4f110 and its atexit
// destructor 0x142bb4670.
SettingT<GameSettingCollection> sScrolls("sScrolls", "SCROLLS");
}   // namespace ns_atexit_sScrolls

// @f4 0x142bb46b0
namespace ns_atexit_sSearch {
// src: PC_PDB_2019 0x142a4f170: sSearch. One definition, two functions: its dynamic initializer 0x142a4f170 and its atexit
// destructor 0x142bb46b0.
SettingT<GameSettingCollection> sSearch("sSearch", "Search");
}   // namespace ns_atexit_sSearch

// @f4 0x142bb46f0
namespace ns_atexit_sSelect {
// src: PC_PDB_2019 0x142a4f1d0: sSelect. One definition, two functions: its dynamic initializer 0x142a4f1d0 and its atexit
// destructor 0x142bb46f0.
SettingT<GameSettingCollection> sSelect("sSelect", "Select");
}   // namespace ns_atexit_sSelect

// @f4 0x142bb4730
namespace ns_atexit_sSelectBotToMod {
// src: PC_PDB_2019 0x142a4f230: sSelectBotToMod. One definition, two functions: its dynamic initializer 0x142a4f230 and its atexit
// destructor 0x142bb4730.
SettingT<GameSettingCollection> sSelectBotToMod("sSelectBotToMod", "Select Bot:");
}   // namespace ns_atexit_sSelectBotToMod

// @f4 0x142bb4770
namespace ns_atexit_sSelectItemToRepair {
// src: PC_PDB_2019 0x142a4f290: sSelectItemToRepair. One definition, two functions: its dynamic initializer 0x142a4f290 and its atexit
// destructor 0x142bb4770.
SettingT<GameSettingCollection> sSelectItemToRepair("sSelectItemToRepair", "CHOOSE ITEM TO REPAIR WITH");
}   // namespace ns_atexit_sSelectItemToRepair

// @f4 0x142bb47b0
namespace ns_atexit_sSelfRange {
// src: PC_PDB_2019 0x142a4f2f0: sSelfRange. One definition, two functions: its dynamic initializer 0x142a4f2f0 and its atexit
// destructor 0x142bb47b0.
SettingT<GameSettingCollection> sSelfRange("sSelfRange", "Self");
}   // namespace ns_atexit_sSelfRange

// @f4 0x142bb47f0
namespace ns_atexit_sServeSentenceQuestion {
// src: PC_PDB_2019 0x142a4f350: sServeSentenceQuestion. One definition, two functions: its dynamic initializer 0x142a4f350 and its atexit
// destructor 0x142bb47f0.
SettingT<GameSettingCollection> sServeSentenceQuestion("sServeSentenceQuestion", "Do you want to serve your time in jail?");
}   // namespace ns_atexit_sServeSentenceQuestion

// @f4 0x142bb4830
namespace ns_atexit_sServeTimeQuestion {
// src: PC_PDB_2019 0x142a4f3b0: sServeTimeQuestion. One definition, two functions: its dynamic initializer 0x142a4f3b0 and its atexit
// destructor 0x142bb4830.
SettingT<GameSettingCollection> sServeTimeQuestion("sServeTimeQuestion", "Do you just want to serve your time?");
}   // namespace ns_atexit_sServeTimeQuestion

// @f4 0x142bb4870
namespace ns_atexit_sSexFemale {
// src: PC_PDB_2019 0x142a4f410: sSexFemale. One definition, two functions: its dynamic initializer 0x142a4f410 and its atexit
// destructor 0x142bb4870.
SettingT<GameSettingCollection> sSexFemale("sSexFemale", "female");
}   // namespace ns_atexit_sSexFemale

// @f4 0x142bb48b0
namespace ns_atexit_sSexFemalePossessive {
// src: PC_PDB_2019 0x142a4f470: sSexFemalePossessive. One definition, two functions: its dynamic initializer 0x142a4f470 and its atexit
// destructor 0x142bb48b0.
SettingT<GameSettingCollection> sSexFemalePossessive("sSexFemalePossessive", "her");
}   // namespace ns_atexit_sSexFemalePossessive

// @f4 0x142bb48f0
namespace ns_atexit_sSexFemalePronoun {
// src: PC_PDB_2019 0x142a4f4d0: sSexFemalePronoun. One definition, two functions: its dynamic initializer 0x142a4f4d0 and its atexit
// destructor 0x142bb48f0.
SettingT<GameSettingCollection> sSexFemalePronoun("sSexFemalePronoun", "she");
}   // namespace ns_atexit_sSexFemalePronoun

// @f4 0x142bb4930
namespace ns_atexit_sSexMale {
// src: PC_PDB_2019 0x142a4f530: sSexMale. One definition, two functions: its dynamic initializer 0x142a4f530 and its atexit
// destructor 0x142bb4930.
SettingT<GameSettingCollection> sSexMale("sSexMale", "male");
}   // namespace ns_atexit_sSexMale

// @f4 0x142bb4970
namespace ns_atexit_sSexMalePossessive {
// src: PC_PDB_2019 0x142a4f590: sSexMalePossessive. One definition, two functions: its dynamic initializer 0x142a4f590 and its atexit
// destructor 0x142bb4970.
SettingT<GameSettingCollection> sSexMalePossessive("sSexMalePossessive", "his");
}   // namespace ns_atexit_sSexMalePossessive

// @f4 0x142bb49b0
namespace ns_atexit_sSexMalePronoun {
// src: PC_PDB_2019 0x142a4f5f0: sSexMalePronoun. One definition, two functions: its dynamic initializer 0x142a4f5f0 and its atexit
// destructor 0x142bb49b0.
SettingT<GameSettingCollection> sSexMalePronoun("sSexMalePronoun", "he");
}   // namespace ns_atexit_sSexMalePronoun

// @f4 0x142bb49f0
namespace ns_atexit_sShoutAdded {
// src: PC_PDB_2019 0x142a4f650: sShoutAdded. One definition, two functions: its dynamic initializer 0x142a4f650 and its atexit
// destructor 0x142bb49f0.
SettingT<GameSettingCollection> sShoutAdded("sShoutAdded", "Word of Power Learned");
}   // namespace ns_atexit_sShoutAdded

// @f4 0x142bb4a30
namespace ns_atexit_sShouts {
// src: PC_PDB_2019 0x142a4f6b0: sShouts. One definition, two functions: its dynamic initializer 0x142a4f6b0 and its atexit
// destructor 0x142bb4a30.
SettingT<GameSettingCollection> sShouts("sShouts", "SHOUTS");
}   // namespace ns_atexit_sShouts

// @f4 0x142bb4a70
namespace ns_atexit_sSit {
// src: PC_PDB_2019 0x142a4f710: sSit. One definition, two functions: its dynamic initializer 0x142a4f710 and its atexit
// destructor 0x142bb4a70.
SettingT<GameSettingCollection> sSit("sSit", "Sit");
}   // namespace ns_atexit_sSit

// @f4 0x142bb4ab0
namespace ns_atexit_sSkillIncreased {
// src: PC_PDB_2019 0x142a4f770: sSkillIncreased. One definition, two functions: its dynamic initializer 0x142a4f770 and its atexit
// destructor 0x142bb4ab0.
SettingT<GameSettingCollection> sSkillIncreased("sSkillIncreased", "%s Increased to %i");
}   // namespace ns_atexit_sSkillIncreased

// @f4 0x142bb4af0
namespace ns_atexit_sSmall {
// src: PC_PDB_2019 0x142a4f7d0: sSmall. One definition, two functions: its dynamic initializer 0x142a4f7d0 and its atexit
// destructor 0x142bb4af0.
SettingT<GameSettingCollection> sSmall("sSmall", "Small");
}   // namespace ns_atexit_sSmall

// @f4 0x142bb4b30
namespace ns_atexit_sSmithingConfirm {
// src: PC_PDB_2019 0x142a4f830: sSmithingConfirm. One definition, two functions: its dynamic initializer 0x142a4f830 and its atexit
// destructor 0x142bb4b30.
SettingT<GameSettingCollection> sSmithingConfirm("sSmithingConfirm", "Do you want to improve this item?");
}   // namespace ns_atexit_sSmithingConfirm

// @f4 0x142bb4b70
namespace ns_atexit_sSmithingMenuDescription {
// src: PC_PDB_2019 0x142a4f890: sSmithingMenuDescription. One definition, two functions: its dynamic initializer 0x142a4f890 and its atexit
// destructor 0x142bb4b70.
SettingT<GameSettingCollection> sSmithingMenuDescription("sSmithingMenuDescription", "Choose an item to improve");
}   // namespace ns_atexit_sSmithingMenuDescription

// @f4 0x142bb4bb0
namespace ns_atexit_sSneakAttack {
// src: PC_PDB_2019 0x142a4f8f0: sSneakAttack. One definition, two functions: its dynamic initializer 0x142a4f8f0 and its atexit
// destructor 0x142bb4bb0.
SettingT<GameSettingCollection> sSneakAttack("sSneakAttack", "Sneak Attack on");
}   // namespace ns_atexit_sSneakAttack

// @f4 0x142bb4bf0
namespace ns_atexit_sSneakCaution {
// src: PC_PDB_2019 0x142a4f950: sSneakCaution. One definition, two functions: its dynamic initializer 0x142a4f950 and its atexit
// destructor 0x142bb4bf0.
SettingT<GameSettingCollection> sSneakCaution("sSneakCaution", "CAUTION");
}   // namespace ns_atexit_sSneakCaution

// @f4 0x142bb4c30
namespace ns_atexit_sSneakDanger {
// src: PC_PDB_2019 0x142a4f9b0: sSneakDanger. One definition, two functions: its dynamic initializer 0x142a4f9b0 and its atexit
// destructor 0x142bb4c30.
SettingT<GameSettingCollection> sSneakDanger("sSneakDanger", "DANGER");
}   // namespace ns_atexit_sSneakDanger

// @f4 0x142bb4c70
namespace ns_atexit_sSneakDetected {
// src: PC_PDB_2019 0x142a4fa10: sSneakDetected. One definition, two functions: its dynamic initializer 0x142a4fa10 and its atexit
// destructor 0x142bb4c70.
SettingT<GameSettingCollection> sSneakDetected("sSneakDetected", "DETECTED");
}   // namespace ns_atexit_sSneakDetected

// @f4 0x142bb4cb0
namespace ns_atexit_sSneakHidden {
// src: PC_PDB_2019 0x142a4fa70: sSneakHidden. One definition, two functions: its dynamic initializer 0x142a4fa70 and its atexit
// destructor 0x142bb4cb0.
SettingT<GameSettingCollection> sSneakHidden("sSneakHidden", "HIDDEN");
}   // namespace ns_atexit_sSneakHidden

// @f4 0x142bb4cf0
namespace ns_atexit_sSortMethod {
// src: PC_PDB_2019 0x142a4fad0: sSortMethod. One definition, two functions: its dynamic initializer 0x142a4fad0 and its atexit
// destructor 0x142bb4cf0.
SettingT<GameSettingCollection> sSortMethod("sSortMethod", "Sort");
}   // namespace ns_atexit_sSortMethod

// @f4 0x142bb4d30
namespace ns_atexit_sSoulCaptured {
// src: PC_PDB_2019 0x142a4fb30: sSoulCaptured. One definition, two functions: its dynamic initializer 0x142a4fb30 and its atexit
// destructor 0x142bb4d30.
SettingT<GameSettingCollection> sSoulCaptured("sSoulCaptured", "You have captured a soul!");
}   // namespace ns_atexit_sSoulCaptured

// @f4 0x142bb4d70
namespace ns_atexit_sSoulGem {
// src: PC_PDB_2019 0x142a4fb90: sSoulGem. One definition, two functions: its dynamic initializer 0x142a4fb90 and its atexit
// destructor 0x142bb4d70.
SettingT<GameSettingCollection> sSoulGem("sSoulGem", "Soul Gem");
}   // namespace ns_atexit_sSoulGem

// @f4 0x142bb4db0
namespace ns_atexit_sSoulGemTooSmall {
// src: PC_PDB_2019 0x142a4fbf0: sSoulGemTooSmall. One definition, two functions: its dynamic initializer 0x142a4fbf0 and its atexit
// destructor 0x142bb4db0.
SettingT<GameSettingCollection> sSoulGemTooSmall("sSoulGemTooSmall", "There is no Soul Gem large enough to capture the soul.");
}   // namespace ns_atexit_sSoulGemTooSmall

// @f4 0x142bb4df0
namespace ns_atexit_sSoulGems {
// src: PC_PDB_2019 0x142a4fc50: sSoulGems. One definition, two functions: its dynamic initializer 0x142a4fc50 and its atexit
// destructor 0x142bb4df0.
SettingT<GameSettingCollection> sSoulGems("sSoulGems", "SOUL GEMS");
}   // namespace ns_atexit_sSoulGems

// @f4 0x142bb4e30
namespace ns_atexit_sSpace {
// src: PC_PDB_2019 0x142a4fcb0: sSpace. One definition, two functions: its dynamic initializer 0x142a4fcb0 and its atexit
// destructor 0x142bb4e30.
SettingT<GameSettingCollection> sSpace("sSpace", " ");
}   // namespace ns_atexit_sSpace

// @f4 0x142bb4e70
namespace ns_atexit_sSpeechChallengeFailed {
// src: PC_PDB_2019 0x142a4fd10: sSpeechChallengeFailed. One definition, two functions: its dynamic initializer 0x142a4fd10 and its atexit
// destructor 0x142bb4e70.
SettingT<GameSettingCollection> sSpeechChallengeFailed("sSpeechChallengeFailed", "Persuasion Attempt Failed");
}   // namespace ns_atexit_sSpeechChallengeFailed

// @f4 0x142bb4eb0
namespace ns_atexit_sSpellAdded {
// src: PC_PDB_2019 0x142a4fd70: sSpellAdded. One definition, two functions: its dynamic initializer 0x142a4fd70 and its atexit
// destructor 0x142bb4eb0.
SettingT<GameSettingCollection> sSpellAdded("sSpellAdded", "New Spell Learned");
}   // namespace ns_atexit_sSpellAdded

// @f4 0x142bb4ef0
namespace ns_atexit_sStatsPlayerAP {
// src: PC_PDB_2019 0x142a4fdd0: sStatsPlayerAP. One definition, two functions: its dynamic initializer 0x142a4fdd0 and its atexit
// destructor 0x142bb4ef0.
SettingT<GameSettingCollection> sStatsPlayerAP("sStatsPlayerAP", "AP");
}   // namespace ns_atexit_sStatsPlayerAP

// @f4 0x142bb4f30
namespace ns_atexit_sStatsPlayerHealth {
// src: PC_PDB_2019 0x142a4fe30: sStatsPlayerHealth. One definition, two functions: its dynamic initializer 0x142a4fe30 and its atexit
// destructor 0x142bb4f30.
SettingT<GameSettingCollection> sStatsPlayerHealth("sStatsPlayerHealth", "HP");
}   // namespace ns_atexit_sStatsPlayerHealth

// @f4 0x142bb4f70
namespace ns_atexit_sStatsPlayerLevel {
// src: PC_PDB_2019 0x142a4fe90: sStatsPlayerLevel. One definition, two functions: its dynamic initializer 0x142a4fe90 and its atexit
// destructor 0x142bb4f70.
SettingT<GameSettingCollection> sStatsPlayerLevel("sStatsPlayerLevel", "Level");
}   // namespace ns_atexit_sStatsPlayerLevel

// @f4 0x142bb4fb0
namespace ns_atexit_sStatsPlayerXP {
// src: PC_PDB_2019 0x142a4fef0: sStatsPlayerXP. One definition, two functions: its dynamic initializer 0x142a4fef0 and its atexit
// destructor 0x142bb4fb0.
SettingT<GameSettingCollection> sStatsPlayerXP("sStatsPlayerXP", "XP");
}   // namespace ns_atexit_sStatsPlayerXP

// @f4 0x142bb4ff0
namespace ns_atexit_sSteal {
// src: PC_PDB_2019 0x142a4ff50: sSteal. One definition, two functions: its dynamic initializer 0x142a4ff50 and its atexit
// destructor 0x142bb4ff0.
SettingT<GameSettingCollection> sSteal("sSteal", "Steal");
}   // namespace ns_atexit_sSteal

// @f4 0x142bb5030
namespace ns_atexit_sStealAttack {
// src: PC_PDB_2019 0x142a4ffb0: sStealAttack. One definition, two functions: its dynamic initializer 0x142a4ffb0 and its atexit
// destructor 0x142bb5030.
SettingT<GameSettingCollection> sStealAttack("sStealAttack", "You've been caught stealing. The owner is now hostile.");
}   // namespace ns_atexit_sStealAttack

// @f4 0x142bb5070
namespace ns_atexit_sStealFrom {
// src: PC_PDB_2019 0x142a50010: sStealFrom. One definition, two functions: its dynamic initializer 0x142a50010 and its atexit
// destructor 0x142bb5070.
SettingT<GameSettingCollection> sStealFrom("sStealFrom", "Steal from");
}   // namespace ns_atexit_sStealFrom

// @f4 0x142bb50b0
namespace ns_atexit_sStealHorse {
// src: PC_PDB_2019 0x142a50070: sStealHorse. One definition, two functions: its dynamic initializer 0x142a50070 and its atexit
// destructor 0x142bb50b0.
SettingT<GameSettingCollection> sStealHorse("sStealHorse", "Do you want to steal this horse?");
}   // namespace ns_atexit_sStealHorse

// @f4 0x142bb50f0
namespace ns_atexit_sStealTakeBack {
// src: PC_PDB_2019 0x142a500d0: sStealTakeBack. One definition, two functions: its dynamic initializer 0x142a500d0 and its atexit
// destructor 0x142bb50f0.
SettingT<GameSettingCollection> sStealTakeBack("sStealTakeBack", "You've been caught stealing. The owner will try to take the item back.");
}   // namespace ns_atexit_sStealTakeBack

// @f4 0x142bb5130
namespace ns_atexit_sSteel {
// src: PC_PDB_2019 0x142a50130: sSteel. One definition, two functions: its dynamic initializer 0x142a50130 and its atexit
// destructor 0x142bb5130.
SettingT<GameSettingCollection> sSteel("sSteel", "STEEL");
}   // namespace ns_atexit_sSteel

// @f4 0x142bb5170
namespace ns_atexit_sStopTape {
// src: PC_PDB_2019 0x142a50190: sStopTape. One definition, two functions: its dynamic initializer 0x142a50190 and its atexit
// destructor 0x142bb5170.
SettingT<GameSettingCollection> sStopTape("sStopTape", "Stop Tape");
}   // namespace ns_atexit_sStopTape

// @f4 0x142bb51b0
namespace ns_atexit_sStudded {
// src: PC_PDB_2019 0x142a501f0: sStudded. One definition, two functions: its dynamic initializer 0x142a501f0 and its atexit
// destructor 0x142bb51b0.
SettingT<GameSettingCollection> sStudded("sStudded", "STUDDED");
}   // namespace ns_atexit_sStudded

// @f4 0x142bb51f0
namespace ns_atexit_sSuccessfulSneakAttackEnd {
// src: PC_PDB_2019 0x142a50250: sSuccessfulSneakAttackEnd. One definition, two functions: its dynamic initializer 0x142a50250 and its atexit
// destructor 0x142bb51f0.
SettingT<GameSettingCollection> sSuccessfulSneakAttackEnd("sSuccessfulSneakAttackEnd", "X damage!");
}   // namespace ns_atexit_sSuccessfulSneakAttackEnd

// @f4 0x142bb5230
namespace ns_atexit_sSuccessfulSneakAttackMain {
// src: PC_PDB_2019 0x142a502b0: sSuccessfulSneakAttackMain. One definition, two functions: its dynamic initializer 0x142a502b0 and its atexit
// destructor 0x142bb5230.
SettingT<GameSettingCollection> sSuccessfulSneakAttackMain("sSuccessfulSneakAttackMain", "Sneak attack for ");
}   // namespace ns_atexit_sSuccessfulSneakAttackMain

// @f4 0x142bb5270
namespace ns_atexit_sSurvivalString {
// src: PC_PDB_2019 0x142a50310: sSurvivalString. One definition, two functions: its dynamic initializer 0x142a50310 and its atexit
// destructor 0x142bb5270.
SettingT<GameSettingCollection> sSurvivalString("sSurvivalString", "Survival");
}   // namespace ns_atexit_sSurvivalString

// @f4 0x142bb52b0
namespace ns_atexit_sTake {
// src: PC_PDB_2019 0x142a50370: sTake. One definition, two functions: its dynamic initializer 0x142a50370 and its atexit
// destructor 0x142bb52b0.
SettingT<GameSettingCollection> sTake("sTake", "Take");
}   // namespace ns_atexit_sTake

// @f4 0x142bb52f0
namespace ns_atexit_sTakeAll {
// src: PC_PDB_2019 0x142a503d0: sTakeAll. One definition, two functions: its dynamic initializer 0x142a503d0 and its atexit
// destructor 0x142bb52f0.
SettingT<GameSettingCollection> sTakeAll("sTakeAll", "Take All");
}   // namespace ns_atexit_sTakeAll

// @f4 0x142bb5330
namespace ns_atexit_sTalk {
// src: PC_PDB_2019 0x142a50430: sTalk. One definition, two functions: its dynamic initializer 0x142a50430 and its atexit
// destructor 0x142bb5330.
SettingT<GameSettingCollection> sTalk("sTalk", "Talk");
}   // namespace ns_atexit_sTalk

// @f4 0x142bb5370
namespace ns_atexit_sTargetRange {
// src: PC_PDB_2019 0x142a50490: sTargetRange. One definition, two functions: its dynamic initializer 0x142a50490 and its atexit
// destructor 0x142bb5370.
SettingT<GameSettingCollection> sTargetRange("sTargetRange", "Target");
}   // namespace ns_atexit_sTargetRange

// @f4 0x142bb53b0
namespace ns_atexit_sTeammateCantGiveOutfit {
// src: PC_PDB_2019 0x142a504f0: sTeammateCantGiveOutfit. One definition, two functions: its dynamic initializer 0x142a504f0 and its atexit
// destructor 0x142bb53b0.
SettingT<GameSettingCollection> sTeammateCantGiveOutfit("sTeammateCantGiveOutfit", "Your teammate already owns that armor.");
}   // namespace ns_atexit_sTeammateCantGiveOutfit

// @f4 0x142bb53f0
namespace ns_atexit_sTeammateCantTakeOutfit {
// src: PC_PDB_2019 0x142a50550: sTeammateCantTakeOutfit. One definition, two functions: its dynamic initializer 0x142a50550 and its atexit
// destructor 0x142bb53f0.
SettingT<GameSettingCollection> sTeammateCantTakeOutfit("sTeammateCantTakeOutfit", "You can't take your teammate's starting armor.");
}   // namespace ns_atexit_sTeammateCantTakeOutfit

// @f4 0x142bb5430
namespace ns_atexit_sTeammateOverencumbered {
// src: PC_PDB_2019 0x142a505b0: sTeammateOverencumbered. One definition, two functions: its dynamic initializer 0x142a505b0 and its atexit
// destructor 0x142bb5430.
SettingT<GameSettingCollection> sTeammateOverencumbered("sTeammateOverencumbered", "can't carry any more.");
}   // namespace ns_atexit_sTeammateOverencumbered

// @f4 0x142bb5470
namespace ns_atexit_sTerminalChooseHolotape {
// src: PC_PDB_2019 0x142a50610: sTerminalChooseHolotape. One definition, two functions: its dynamic initializer 0x142a50610 and its atexit
// destructor 0x142bb5470.
SettingT<GameSettingCollection> sTerminalChooseHolotape("sTerminalChooseHolotape", "Choose Holotape To Load");
}   // namespace ns_atexit_sTerminalChooseHolotape

// @f4 0x142bb54b0
namespace ns_atexit_sTerminalLoadHolotape {
// src: PC_PDB_2019 0x142a50670: sTerminalLoadHolotape. One definition, two functions: its dynamic initializer 0x142a50670 and its atexit
// destructor 0x142bb54b0.
SettingT<GameSettingCollection> sTerminalLoadHolotape("sTerminalLoadHolotape", "Load Holotape");
}   // namespace ns_atexit_sTerminalLoadHolotape

// @f4 0x142bb54f0
namespace ns_atexit_sTerminalLockout {
// src: PC_PDB_2019 0x142a506d0: sTerminalLockout. One definition, two functions: its dynamic initializer 0x142a506d0 and its atexit
// destructor 0x142bb54f0.
SettingT<GameSettingCollection> sTerminalLockout("sTerminalLockout", "This terminal has locked you out.");
}   // namespace ns_atexit_sTerminalLockout

// @f4 0x142bb5530
namespace ns_atexit_sTerminalLogin {
// src: PC_PDB_2019 0x142a50730: sTerminalLogin. One definition, two functions: its dynamic initializer 0x142a50730 and its atexit
// destructor 0x142bb5530.
SettingT<GameSettingCollection> sTerminalLogin("sTerminalLogin", "LOGIN ADMIN");
}   // namespace ns_atexit_sTerminalLogin

// @f4 0x142bb5570
namespace ns_atexit_sTerminalNoHolotapes {
// src: PC_PDB_2019 0x142a50790: sTerminalNoHolotapes. One definition, two functions: its dynamic initializer 0x142a50790 and its atexit
// destructor 0x142bb5570.
SettingT<GameSettingCollection> sTerminalNoHolotapes("sTerminalNoHolotapes", "You have no holotapes in your inventory.");
}   // namespace ns_atexit_sTerminalNoHolotapes

// @f4 0x142bb55b0
namespace ns_atexit_sTerminalPasswordRequired {
// src: PC_PDB_2019 0x142a507f0: sTerminalPasswordRequired. One definition, two functions: its dynamic initializer 0x142a507f0 and its atexit
// destructor 0x142bb55b0.
SettingT<GameSettingCollection> sTerminalPasswordRequired("sTerminalPasswordRequired", "Password Required");
}   // namespace ns_atexit_sTerminalPasswordRequired

// @f4 0x142bb55f0
namespace ns_atexit_sTo {
// src: PC_PDB_2019 0x142a50850: sTo. One definition, two functions: its dynamic initializer 0x142a50850 and its atexit
// destructor 0x142bb55f0.
SettingT<GameSettingCollection> sTo("sTo", "To");
}   // namespace ns_atexit_sTo

// @f4 0x142bb5630
namespace ns_atexit_sTouchRange {
// src: PC_PDB_2019 0x142a508b0: sTouchRange. One definition, two functions: its dynamic initializer 0x142a508b0 and its atexit
// destructor 0x142bb5630.
SettingT<GameSettingCollection> sTouchRange("sTouchRange", "Strike");
}   // namespace ns_atexit_sTouchRange

// @f4 0x142bb5670
namespace ns_atexit_sTrespassing {
// src: PC_PDB_2019 0x142a50910: sTrespassing. One definition, two functions: its dynamic initializer 0x142a50910 and its atexit
// destructor 0x142bb5670.
SettingT<GameSettingCollection> sTrespassing("sTrespassing", "You're currently trespassing. Owner will become hostile if you stay.");
}   // namespace ns_atexit_sTrespassing

// @f4 0x142bb56b0
namespace ns_atexit_sUnequipItemOnPlayer {
// src: PC_PDB_2019 0x142a50970: sUnequipItemOnPlayer. One definition, two functions: its dynamic initializer 0x142a50970 and its atexit
// destructor 0x142bb56b0.
SettingT<GameSettingCollection> sUnequipItemOnPlayer("sUnequipItemOnPlayer", "was unequipped");
}   // namespace ns_atexit_sUnequipItemOnPlayer

// @f4 0x142bb56f0
namespace ns_atexit_sUnlock {
// src: PC_PDB_2019 0x142a509d0: sUnlock. One definition, two functions: its dynamic initializer 0x142a509d0 and its atexit
// destructor 0x142bb56f0.
SettingT<GameSettingCollection> sUnlock("sUnlock", "Unlock");
}   // namespace ns_atexit_sUnlock

// @f4 0x142bb5730
namespace ns_atexit_sUse {
// src: PC_PDB_2019 0x142a50a30: sUse. One definition, two functions: its dynamic initializer 0x142a50a30 and its atexit
// destructor 0x142bb5730.
SettingT<GameSettingCollection> sUse("sUse", "Use");
}   // namespace ns_atexit_sUse

// @f4 0x142bb5770
namespace ns_atexit_sVATSMessageLowAP {
// src: PC_PDB_2019 0x142a50a90: sVATSMessageLowAP. One definition, two functions: its dynamic initializer 0x142a50a90 and its atexit
// destructor 0x142bb5770.
SettingT<GameSettingCollection> sVATSMessageLowAP("sVATSMessageLowAP", "Not enough AP.");
}   // namespace ns_atexit_sVATSMessageLowAP

// @f4 0x142bb57b0
namespace ns_atexit_sVATSMessageNoAmmo {
// src: PC_PDB_2019 0x142a50af0: sVATSMessageNoAmmo. One definition, two functions: its dynamic initializer 0x142a50af0 and its atexit
// destructor 0x142bb57b0.
SettingT<GameSettingCollection> sVATSMessageNoAmmo("sVATSMessageNoAmmo", "You don't have enough ammo.");
}   // namespace ns_atexit_sVATSMessageNoAmmo

// @f4 0x142bb57f0
namespace ns_atexit_sVATSMessageZeroChance {
// src: PC_PDB_2019 0x142a50b50: sVATSMessageZeroChance. One definition, two functions: its dynamic initializer 0x142a50b50 and its atexit
// destructor 0x142bb57f0.
SettingT<GameSettingCollection> sVATSMessageZeroChance("sVATSMessageZeroChance", "You have zero chance to hit.");
}   // namespace ns_atexit_sVATSMessageZeroChance

// @f4 0x142bb5830
namespace ns_atexit_sVATSMsgRemoveMeleeCommand {
// src: PC_PDB_2019 0x142a50bb0: sVATSMsgRemoveMeleeCommand. One definition, two functions: its dynamic initializer 0x142a50bb0 and its atexit
// destructor 0x142bb5830.
SettingT<GameSettingCollection> sVATSMsgRemoveMeleeCommand("sVATSMsgRemoveMeleeCommand", "Melee target out of range. Removing attack commands.");
}   // namespace ns_atexit_sVATSMsgRemoveMeleeCommand

// @f4 0x142bb5870
namespace ns_atexit_sVATSRestrictedTarget {
// src: PC_PDB_2019 0x142a50c10: sVATSRestrictedTarget. One definition, two functions: its dynamic initializer 0x142a50c10 and its atexit
// destructor 0x142bb5870.
SettingT<GameSettingCollection> sVATSRestrictedTarget("sVATSFollowerTarget", "Invalid Target.");
}   // namespace ns_atexit_sVATSRestrictedTarget

// @f4 0x142bb58b0
namespace ns_atexit_sVDSGManual {
// src: PC_PDB_2019 0x142a50c70: sVDSGManual. One definition, two functions: its dynamic initializer 0x142a50c70 and its atexit
// destructor 0x142bb58b0.
SettingT<GameSettingCollection> sVDSGManual("sVDSGManual", "VDSG MANUAL");
}   // namespace ns_atexit_sVDSGManual

// @f4 0x142bb58f0
namespace ns_atexit_sVDSGPlate {
// src: PC_PDB_2019 0x142a50cd0: sVDSGPlate. One definition, two functions: its dynamic initializer 0x142a50cd0 and its atexit
// destructor 0x142bb58f0.
SettingT<GameSettingCollection> sVDSGPlate("sVDSGPlate", "VDSG Plate");
}   // namespace ns_atexit_sVDSGPlate

// @f4 0x142bb5930
namespace ns_atexit_sValue {
// src: PC_PDB_2019 0x142a50d30: sValue. One definition, two functions: its dynamic initializer 0x142a50d30 and its atexit
// destructor 0x142bb5930.
SettingT<GameSettingCollection> sValue("sValue", "Value");
}   // namespace ns_atexit_sValue

// @f4 0x142bb5970
namespace ns_atexit_sVatsAimed {
// src: PC_PDB_2019 0x142a50d90: sVatsAimed. One definition, two functions: its dynamic initializer 0x142a50d90 and its atexit
// destructor 0x142bb5970.
SettingT<GameSettingCollection> sVatsAimed("sVatsAimed", "Aimed");
}   // namespace ns_atexit_sVatsAimed

// @f4 0x142bb59b0
namespace ns_atexit_sVatsAiming {
// src: PC_PDB_2019 0x142a50df0: sVatsAiming. One definition, two functions: its dynamic initializer 0x142a50df0 and its atexit
// destructor 0x142bb59b0.
SettingT<GameSettingCollection> sVatsAiming("sVatsAiming", "Aiming");
}   // namespace ns_atexit_sVatsAiming

// @f4 0x142bb59f0
namespace ns_atexit_sVatsBodyPart {
// src: PC_PDB_2019 0x142a50e50: sVatsBodyPart. One definition, two functions: its dynamic initializer 0x142a50e50 and its atexit
// destructor 0x142bb59f0.
SettingT<GameSettingCollection> sVatsBodyPart("sVatsBodyPart", "Body Part");
}   // namespace ns_atexit_sVatsBodyPart

// @f4 0x142bb5a30
namespace ns_atexit_sVatsSelect {
// src: PC_PDB_2019 0x142a50eb0: sVatsSelect. One definition, two functions: its dynamic initializer 0x142a50eb0 and its atexit
// destructor 0x142bb5a30.
SettingT<GameSettingCollection> sVatsSelect("sVatsSelect", "Select");
}   // namespace ns_atexit_sVatsSelect

// @f4 0x142bb5a70
namespace ns_atexit_sVatsTarget {
// src: PC_PDB_2019 0x142a50f10: sVatsTarget. One definition, two functions: its dynamic initializer 0x142a50f10 and its atexit
// destructor 0x142bb5a70.
SettingT<GameSettingCollection> sVatsTarget("sVatsTarget", "Target");
}   // namespace ns_atexit_sVatsTarget

// @f4 0x142bb5ab0
namespace ns_atexit_sWNPCConfirmCaravan {
// src: PC_PDB_2019 0x142a50f70: sWNPCConfirmCaravan. One definition, two functions: its dynamic initializer 0x142a50f70 and its atexit
// destructor 0x142bb5ab0.
SettingT<GameSettingCollection> sWNPCConfirmCaravan("sWorkshopNPCConfirmCaravan", "Assign caravan to %s?");
}   // namespace ns_atexit_sWNPCConfirmCaravan

// @f4 0x142bb5af0
namespace ns_atexit_sWNPCConfirmDefault {
// src: PC_PDB_2019 0x142a50fd0: sWNPCConfirmDefault. One definition, two functions: its dynamic initializer 0x142a50fd0 and its atexit
// destructor 0x142bb5af0.
SettingT<GameSettingCollection> sWNPCConfirmDefault("sWorkshopNPCConfirmDefault", "Confirm travel?");
}   // namespace ns_atexit_sWNPCConfirmDefault

// @f4 0x142bb5b30
namespace ns_atexit_sWNPCConfirmNewHome {
// src: PC_PDB_2019 0x142a51030: sWNPCConfirmNewHome. One definition, two functions: its dynamic initializer 0x142a51030 and its atexit
// destructor 0x142bb5b30.
SettingT<GameSettingCollection> sWNPCConfirmNewHome("sWorkshopNPCConfirmNewHome", "Set %s as new home?");
}   // namespace ns_atexit_sWNPCConfirmNewHome

// @f4 0x142bb5b70
namespace ns_atexit_sWNPCSendTo {
// src: PC_PDB_2019 0x142a51090: sWNPCSendTo. One definition, two functions: its dynamic initializer 0x142a51090 and its atexit
// destructor 0x142bb5b70.
SettingT<GameSettingCollection> sWNPCSendTo("sWNPCSendTo", "SEND %s TO");
}   // namespace ns_atexit_sWNPCSendTo

// @f4 0x142bb5bb0
namespace ns_atexit_sWaitHere {
// src: PC_PDB_2019 0x142a510f0: sWaitHere. One definition, two functions: its dynamic initializer 0x142a510f0 and its atexit
// destructor 0x142bb5bb0.
SettingT<GameSettingCollection> sWaitHere("sWaitHere", "Wait Here");
}   // namespace ns_atexit_sWaitHere

// @f4 0x142bb5bf0
namespace ns_atexit_sWeaponBreak {
// src: PC_PDB_2019 0x142a51150: sWeaponBreak. One definition, two functions: its dynamic initializer 0x142a51150 and its atexit
// destructor 0x142bb5bf0.
SettingT<GameSettingCollection> sWeaponBreak("sWeaponBreak", "Your weapon has broken.");
}   // namespace ns_atexit_sWeaponBreak

// @f4 0x142bb5c30
namespace ns_atexit_sWeaponEnchantments {
// src: PC_PDB_2019 0x142a511b0: sWeaponEnchantments. One definition, two functions: its dynamic initializer 0x142a511b0 and its atexit
// destructor 0x142bb5c30.
SettingT<GameSettingCollection> sWeaponEnchantments("sWeaponEnchantments", "WEAPON ENCHANTMENTS");
}   // namespace ns_atexit_sWeaponEnchantments

// @f4 0x142bb5c70
namespace ns_atexit_sWeaponSmithing {
// src: PC_PDB_2019 0x142a51210: sWeaponSmithing. One definition, two functions: its dynamic initializer 0x142a51210 and its atexit
// destructor 0x142bb5c70.
SettingT<GameSettingCollection> sWeaponSmithing("sWeaponSmithing", "Weapon Smithing");
}   // namespace ns_atexit_sWeaponSmithing

// @f4 0x142bb5cb0
namespace ns_atexit_sWeapons {
// src: PC_PDB_2019 0x142a51270: sWeapons. One definition, two functions: its dynamic initializer 0x142a51270 and its atexit
// destructor 0x142bb5cb0.
SettingT<GameSettingCollection> sWeapons("sWeapons", "WEAPONS");
}   // namespace ns_atexit_sWeapons

// @f4 0x142bb5cf0
namespace ns_atexit_sWeight {
// src: PC_PDB_2019 0x142a512d0: sWeight. One definition, two functions: its dynamic initializer 0x142a512d0 and its atexit
// destructor 0x142bb5cf0.
SettingT<GameSettingCollection> sWeight("sWeight", "Weight");
}   // namespace ns_atexit_sWeight

// @f4 0x142bb5d30
namespace ns_atexit_sWitnessKilled {
// src: PC_PDB_2019 0x142a51330: sWitnessKilled. One definition, two functions: its dynamic initializer 0x142a51330 and its atexit
// destructor 0x142bb5d30.
SettingT<GameSettingCollection> sWitnessKilled("sWitnessKilled", "Last witness killed.");
}   // namespace ns_atexit_sWitnessKilled

// @f4 0x142bb5d70
namespace ns_atexit_sWood {
// src: PC_PDB_2019 0x142a51390: sWood. One definition, two functions: its dynamic initializer 0x142a51390 and its atexit
// destructor 0x142bb5d70.
SettingT<GameSettingCollection> sWood("sWood", "WOOD");
}   // namespace ns_atexit_sWood

// @f4 0x142bb5db0
namespace ns_atexit_sWorkshopAutExitCanceledMessage {
// src: PC_PDB_2019 0x142a513f0: sWorkshopAutExitCanceledMessage. One definition, two functions: its dynamic initializer 0x142a513f0 and its atexit
// destructor 0x142bb5db0.
SettingT<GameSettingCollection> sWorkshopAutExitCanceledMessage("sWorkshopAutExitCanceledMessage", "Workshop auto exit canceled.");
}   // namespace ns_atexit_sWorkshopAutExitCanceledMessage

// @f4 0x142bb5df0
namespace ns_atexit_sWorkshopCanBuildNoMore {
// src: PC_PDB_2019 0x142a51450: sWorkshopCanBuildNoMore. One definition, two functions: its dynamic initializer 0x142a51450 and its atexit
// destructor 0x142bb5df0.
SettingT<GameSettingCollection> sWorkshopCanBuildNoMore("sWorkshopCanBuildNoMore", "Nothing more can be built.");
}   // namespace ns_atexit_sWorkshopCanBuildNoMore

// @f4 0x142bb5e30
namespace ns_atexit_sWorkshopLeaveWorkshopModeMessage {
// src: PC_PDB_2019 0x142a514b0: sWorkshopLeaveWorkshopModeMessage. One definition, two functions: its dynamic initializer 0x142a514b0 and its atexit
// destructor 0x142bb5e30.
SettingT<GameSettingCollection> sWorkshopLeaveWorkshopModeMessage("sWorkshopLeaveWorkshopModeMessage", "Leaving Workshop mode.");
}   // namespace ns_atexit_sWorkshopLeaveWorkshopModeMessage

// @f4 0x142bb5e70
namespace ns_atexit_sWorkshopMenuPromptText {
// src: PC_PDB_2019 0x142a51510: sWorkshopMenuPromptText. One definition, two functions: its dynamic initializer 0x142a51510 and its atexit
// destructor 0x142bb5e70.
SettingT<GameSettingCollection> sWorkshopMenuPromptText("sWorkshopMenuPromptText", "Hold [TogglePOV] to open Workshop menu.");
}   // namespace ns_atexit_sWorkshopMenuPromptText

// @f4 0x142bb5eb0
namespace ns_atexit_sWorkshopNPCCaravanFail {
// src: PC_PDB_2019 0x142a51570: sWorkshopNPCCaravanFail. One definition, two functions: its dynamic initializer 0x142a51570 and its atexit
// destructor 0x142bb5eb0.
SettingT<GameSettingCollection> sWorkshopNPCCaravanFail("sWorkshopNPCCaravanFail", "This person cannot be assigned to a caravan.");
}   // namespace ns_atexit_sWorkshopNPCCaravanFail

// @f4 0x142bb5ef0
namespace ns_atexit_sWorkshopNPCCommandFail {
// src: PC_PDB_2019 0x142a515d0: sWorkshopNPCCommandFail. One definition, two functions: its dynamic initializer 0x142a515d0 and its atexit
// destructor 0x142bb5ef0.
SettingT<GameSettingCollection> sWorkshopNPCCommandFail("sWorkshopNPCCommandFail", "This person cannot be commanded by you.");
}   // namespace ns_atexit_sWorkshopNPCCommandFail

// @f4 0x142bb5f30
namespace ns_atexit_sWorkshopNPCMoveFail {
// src: PC_PDB_2019 0x142a51630: sWorkshopNPCMoveFail. One definition, two functions: its dynamic initializer 0x142a51630 and its atexit
// destructor 0x142bb5f30.
SettingT<GameSettingCollection> sWorkshopNPCMoveFail("sWorkshopNPCMoveFail", "This person cannot be moved from this settlement.");
}   // namespace ns_atexit_sWorkshopNPCMoveFail

// @f4 0x142bb5f70
namespace ns_atexit_sWorkshopNotEnoughCopper {
// src: PC_PDB_2019 0x142a51690: sWorkshopNotEnoughCopper. One definition, two functions: its dynamic initializer 0x142a51690 and its atexit
// destructor 0x142bb5f70.
SettingT<GameSettingCollection> sWorkshopNotEnoughCopper("sWorkshopNotEnoughCopper", "You lack the required copper to string wire.");
}   // namespace ns_atexit_sWorkshopNotEnoughCopper

// @f4 0x142bb5fb0
namespace ns_atexit_sWorkshopOutsideBuildableAreaMessage {
// src: PC_PDB_2019 0x142a516f0: sWorkshopOutsideBuildableAreaMessage. One definition, two functions: its dynamic initializer 0x142a516f0 and its atexit
// destructor 0x142bb5fb0.
SettingT<GameSettingCollection> sWorkshopOutsideBuildableAreaMessage("sWorkshopOutsideBuildableAreaMessage", "Outside buildable area. Workshop Auto exit in %.0fs.");
}   // namespace ns_atexit_sWorkshopOutsideBuildableAreaMessage

// @f4 0x142bb5ff0
namespace ns_atexit_sWorkshopThousandsAbbreviation {
// src: PC_PDB_2019 0x142a51750: sWorkshopThousandsAbbreviation. One definition, two functions: its dynamic initializer 0x142a51750 and its atexit
// destructor 0x142bb5ff0.
SettingT<GameSettingCollection> sWorkshopThousandsAbbreviation("sWorkshopThousandsAbbreviation", "K");
}   // namespace ns_atexit_sWorkshopThousandsAbbreviation

// @f4 0x142bb6030
namespace ns_atexit_sYes {
// src: PC_PDB_2019 0x142a517b0: sYes. One definition, two functions: its dynamic initializer 0x142a517b0 and its atexit
// destructor 0x142bb6030.
SettingT<GameSettingCollection> sYes("sYes", "Yes");
}   // namespace ns_atexit_sYes

// @f4 0x142bb6070
namespace ns_atexit_sYesRestart {
// src: PC_PDB_2019 0x142a51810: sYesRestart. One definition, two functions: its dynamic initializer 0x142a51810 and its atexit
// destructor 0x142bb6070.
SettingT<GameSettingCollection> sYesRestart("sYesRestart", "Yes, restart the game.");
}   // namespace ns_atexit_sYesRestart

// @f4 0x142bb60b0
namespace ns_atexit_sYour {
// src: PC_PDB_2019 0x142a51870: sYour. One definition, two functions: its dynamic initializer 0x142a51870 and its atexit
// destructor 0x142bb60b0.
SettingT<GameSettingCollection> sYour("sYour", "Your");
}   // namespace ns_atexit_sYour

// @f4 0x142bb60f0
namespace ns_atexit_uPerkVaultBoyCooldownTimeMS {
// src: PC_PDB_2019 0x142a518d0: uPerkVaultBoyCooldownTimeMS. One definition, two functions: its dynamic initializer 0x142a518d0 and its atexit
// destructor 0x142bb60f0.
SettingT<GameSettingCollection> uPerkVaultBoyCooldownTimeMS("uPerkVaultBoyCooldownTimeMS:Interface", 1000u);
}   // namespace ns_atexit_uPerkVaultBoyCooldownTimeMS

// @f4 0x142bb6130
namespace ns_atexit_uSPECIALPoints {
// src: PC_PDB_2019 0x142a51930: uSPECIALPoints. One definition, two functions: its dynamic initializer 0x142a51930 and its atexit
// destructor 0x142bb6130.
SettingT<GameSettingCollection> uSPECIALPoints("uSPECIALPoints", 35u);
}   // namespace ns_atexit_uSPECIALPoints

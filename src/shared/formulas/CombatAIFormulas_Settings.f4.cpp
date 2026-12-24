// Functions of shared/formulas/CombatAIFormulas_Settings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a01150
namespace ns_init_fCombatFollowTargetStationaryDistanceOffset {
// src: PC_PDB_2019 0x142a01150: fCombatFollowTargetStationaryDistanceOffset. One definition, two functions: its dynamic initializer 0x142a01150 and its atexit
// destructor 0x142b86f90.
SettingT<GameSettingCollection> fCombatFollowTargetStationaryDistanceOffset("fCombatFollowTargetStationaryDistanceOffset", 192.0f);
}   // namespace ns_init_fCombatFollowTargetStationaryDistanceOffset

// @f4 0x142a011c0
namespace ns_init_fCombatFollowTargetStationarySpeedThreshold {
// src: PC_PDB_2019 0x142a011c0: fCombatFollowTargetStationarySpeedThreshold. One definition, two functions: its dynamic initializer 0x142a011c0 and its atexit
// destructor 0x142b86fd0.
SettingT<GameSettingCollection> fCombatFollowTargetStationarySpeedThreshold("fCombatFollowTargetStationarySpeedThreshold", 64.0f);
}   // namespace ns_init_fCombatFollowTargetStationarySpeedThreshold

// @f4 0x142a01230
namespace ns_init_fCombatFollowTargetUpdateTime {
// src: PC_PDB_2019 0x142a01230: fCombatFollowTargetUpdateTime. One definition, two functions: its dynamic initializer 0x142a01230 and its atexit
// destructor 0x142b87010.
SettingT<GameSettingCollection> fCombatFollowTargetUpdateTime("fCombatFollowTargetUpdateTime", 0.1f);
}   // namespace ns_init_fCombatFollowTargetUpdateTime

// @f4 0x142a012a0
namespace ns_init_fCombatGroundAttackChanceMax {
// src: PC_PDB_2019 0x142a012a0: fCombatGroundAttackChanceMax. One definition, two functions: its dynamic initializer 0x142a012a0 and its atexit
// destructor 0x142b87050.
SettingT<GameSettingCollection> fCombatGroundAttackChanceMax("fCombatGroundAttackChanceMax", 1.0f);
}   // namespace ns_init_fCombatGroundAttackChanceMax

// @f4 0x142a01310
namespace ns_init_fCombatGroundAttackChanceMin {
// src: PC_PDB_2019 0x142a01310: fCombatGroundAttackChanceMin. One definition, two functions: its dynamic initializer 0x142a01310 and its atexit
// destructor 0x142b87090.
SettingT<GameSettingCollection> fCombatGroundAttackChanceMin("fCombatGroundAttackChanceMin", 0.0f);
}   // namespace ns_init_fCombatGroundAttackChanceMin

// @f4 0x142a01380
namespace ns_init_fCombatGroundAttackTimeMax {
// src: PC_PDB_2019 0x142a01380: fCombatGroundAttackTimeMax. One definition, two functions: its dynamic initializer 0x142a01380 and its atexit
// destructor 0x142b870d0.
SettingT<GameSettingCollection> fCombatGroundAttackTimeMax("fCombatGroundAttackTimeMax", 15.0f);
}   // namespace ns_init_fCombatGroundAttackTimeMax

// @f4 0x142a013f0
namespace ns_init_fCombatGroundAttackTimeMin {
// src: PC_PDB_2019 0x142a013f0: fCombatGroundAttackTimeMin. One definition, two functions: its dynamic initializer 0x142a013f0 and its atexit
// destructor 0x142b87110.
SettingT<GameSettingCollection> fCombatGroundAttackTimeMin("fCombatGroundAttackTimeMin", 7.5f);
}   // namespace ns_init_fCombatGroundAttackTimeMin

// @f4 0x142a01460
namespace ns_init_fCombatGroupMemberKilledCommentDistance {
// src: PC_PDB_2019 0x142a01460: fCombatGroupMemberKilledCommentDistance. One definition, two functions: its dynamic initializer 0x142a01460 and its atexit
// destructor 0x142b87150.
SettingT<GameSettingCollection> fCombatGroupMemberKilledCommentDistance("fCombatGroupMemberKilledCommentDistance", 1024.0f);
}   // namespace ns_init_fCombatGroupMemberKilledCommentDistance

// @f4 0x142a014d0
namespace ns_init_fCombatGroupMemberKilledGlanceDistance {
// src: PC_PDB_2019 0x142a014d0: fCombatGroupMemberKilledGlanceDistance. One definition, two functions: its dynamic initializer 0x142a014d0 and its atexit
// destructor 0x142b87190.
SettingT<GameSettingCollection> fCombatGroupMemberKilledGlanceDistance("fCombatGroupMemberKilledGlanceDistance", 256.0f);
}   // namespace ns_init_fCombatGroupMemberKilledGlanceDistance

// @f4 0x142a01540
namespace ns_init_fCombatGroupMemberKilledGlanceStartTimeMax {
// src: PC_PDB_2019 0x142a01540: fCombatGroupMemberKilledGlanceStartTimeMax. One definition, two functions: its dynamic initializer 0x142a01540 and its atexit
// destructor 0x142b871d0.
SettingT<GameSettingCollection> fCombatGroupMemberKilledGlanceStartTimeMax("fCombatGroupMemberKilledGlanceStartTimeMax", 0.33f);
}   // namespace ns_init_fCombatGroupMemberKilledGlanceStartTimeMax

// @f4 0x142a015b0
namespace ns_init_fCombatGroupMemberKilledGlanceStartTimeMin {
// src: PC_PDB_2019 0x142a015b0: fCombatGroupMemberKilledGlanceStartTimeMin. One definition, two functions: its dynamic initializer 0x142a015b0 and its atexit
// destructor 0x142b87210.
SettingT<GameSettingCollection> fCombatGroupMemberKilledGlanceStartTimeMin("fCombatGroupMemberKilledGlanceStartTimeMin", 0.0f);
}   // namespace ns_init_fCombatGroupMemberKilledGlanceStartTimeMin

// @f4 0x142a01690
namespace ns_init_fCombatGroupMemberKilledGlanceTimeMin {
// src: PC_PDB_2019 0x142a01690: fCombatGroupMemberKilledGlanceTimeMin. One definition, two functions: its dynamic initializer 0x142a01690 and its atexit
// destructor 0x142b87290.
SettingT<GameSettingCollection> fCombatGroupMemberKilledGlanceTimeMin("fCombatGroupMemberKilledGlanceTimeMin", 0.33f);
}   // namespace ns_init_fCombatGroupMemberKilledGlanceTimeMin

// @f4 0x142a01700
namespace ns_init_fCombatGroupOffensiveMultMin {
// src: PC_PDB_2019 0x142a01700: fCombatGroupOffensiveMultMin. One definition, two functions: its dynamic initializer 0x142a01700 and its atexit
// destructor 0x142b872d0.
SettingT<GameSettingCollection> fCombatGroupOffensiveMultMin("fCombatGroupOffensiveMultMin", 0.0f);
}   // namespace ns_init_fCombatGroupOffensiveMultMin

// @f4 0x142a01770
namespace ns_init_fCombatGroupOffensiveMultMinimumAngle {
// src: PC_PDB_2019 0x142a01770: fCombatGroupOffensiveMultMinimumAngle. One definition, two functions: its dynamic initializer 0x142a01770 and its atexit
// destructor 0x142b87310.
SettingT<GameSettingCollection> fCombatGroupOffensiveMultMinimumAngle("fCombatGroupOffensiveMultMinimumAngle", 20.0f);
}   // namespace ns_init_fCombatGroupOffensiveMultMinimumAngle

// @f4 0x142a017e0
namespace ns_init_fCombatGroupUpdateInitialTime {
// src: PC_PDB_2019 0x142a017e0: fCombatGroupUpdateInitialTime. One definition, two functions: its dynamic initializer 0x142a017e0 and its atexit
// destructor 0x142b87350.
SettingT<GameSettingCollection> fCombatGroupUpdateInitialTime("fCombatGroupUpdateInitialTime", 0.5f);
}   // namespace ns_init_fCombatGroupUpdateInitialTime

// @f4 0x142a01850
namespace ns_init_fCombatGroupUpdateTime {
// src: PC_PDB_2019 0x142a01850: fCombatGroupUpdateTime. One definition, two functions: its dynamic initializer 0x142a01850 and its atexit
// destructor 0x142b87390.
SettingT<GameSettingCollection> fCombatGroupUpdateTime("fCombatGroupUpdateTime", 1.0f);
}   // namespace ns_init_fCombatGroupUpdateTime

// @f4 0x142a018c0
namespace ns_init_fCombatHideAttackedTimeThreshold {
// src: PC_PDB_2019 0x142a018c0: fCombatHideAttackedTimeThreshold. One definition, two functions: its dynamic initializer 0x142a018c0 and its atexit
// destructor 0x142b873d0.
SettingT<GameSettingCollection> fCombatHideAttackedTimeThreshold("fCombatHideAttackedTimeThreshold", 1.0f);
}   // namespace ns_init_fCombatHideAttackedTimeThreshold

// @f4 0x142a01930
namespace ns_init_fCombatHideCheckViewConeDistanceMax {
// src: PC_PDB_2019 0x142a01930: fCombatHideCheckViewConeDistanceMax. One definition, two functions: its dynamic initializer 0x142a01930 and its atexit
// destructor 0x142b87410.
SettingT<GameSettingCollection> fCombatHideCheckViewConeDistanceMax("fCombatHideCheckViewConeDistanceMax", 4096.0f);
}   // namespace ns_init_fCombatHideCheckViewConeDistanceMax

// @f4 0x142a019a0
namespace ns_init_fCombatHideCheckViewConeDistanceMin {
// src: PC_PDB_2019 0x142a019a0: fCombatHideCheckViewConeDistanceMin. One definition, two functions: its dynamic initializer 0x142a019a0 and its atexit
// destructor 0x142b87450.
SettingT<GameSettingCollection> fCombatHideCheckViewConeDistanceMin("fCombatHideCheckViewConeDistanceMin", 1024.0f);
}   // namespace ns_init_fCombatHideCheckViewConeDistanceMin

// @f4 0x142a01a10
namespace ns_init_fCombatHideFailedTargetDistance {
// src: PC_PDB_2019 0x142a01a10: fCombatHideFailedTargetDistance. One definition, two functions: its dynamic initializer 0x142a01a10 and its atexit
// destructor 0x142b87490.
SettingT<GameSettingCollection> fCombatHideFailedTargetDistance("fCombatHideFailedTargetDistance", 128.0f);
}   // namespace ns_init_fCombatHideFailedTargetDistance

// @f4 0x142a01a80
namespace ns_init_fCombatHideFailedTargetLOSDistance {
// src: PC_PDB_2019 0x142a01a80: fCombatHideFailedTargetLOSDistance. One definition, two functions: its dynamic initializer 0x142a01a80 and its atexit
// destructor 0x142b874d0.
SettingT<GameSettingCollection> fCombatHideFailedTargetLOSDistance("fCombatHideFailedTargetLOSDistance", 384.0f);
}   // namespace ns_init_fCombatHideFailedTargetLOSDistance

// @f4 0x142a01af0
namespace ns_init_fCombatHidePlayerTeammateDistanceMax {
// src: PC_PDB_2019 0x142a01af0: fCombatHidePlayerTeammateDistanceMax. One definition, two functions: its dynamic initializer 0x142a01af0 and its atexit
// destructor 0x142b87510.
SettingT<GameSettingCollection> fCombatHidePlayerTeammateDistanceMax("fCombatHidePlayerTeammateDistanceMax", 384.0f);
}   // namespace ns_init_fCombatHidePlayerTeammateDistanceMax

// @f4 0x142a01b60
namespace ns_init_fCombatHidePlayerTeammateDistanceMid {
// src: PC_PDB_2019 0x142a01b60: fCombatHidePlayerTeammateDistanceMid. One definition, two functions: its dynamic initializer 0x142a01b60 and its atexit
// destructor 0x142b87550.
SettingT<GameSettingCollection> fCombatHidePlayerTeammateDistanceMid("fCombatHidePlayerTeammateDistanceMid", 256.0f);
}   // namespace ns_init_fCombatHidePlayerTeammateDistanceMid

// @f4 0x142a01bd0
namespace ns_init_fCombatHidePlayerTeammateDistanceMin {
// src: PC_PDB_2019 0x142a01bd0: fCombatHidePlayerTeammateDistanceMin. One definition, two functions: its dynamic initializer 0x142a01bd0 and its atexit
// destructor 0x142b87590.
SettingT<GameSettingCollection> fCombatHidePlayerTeammateDistanceMin("fCombatHidePlayerTeammateDistanceMin", 192.0f);
}   // namespace ns_init_fCombatHidePlayerTeammateDistanceMin

// @f4 0x142a01c40
namespace ns_init_fCombatHideUnreachableLocationDistance {
// src: PC_PDB_2019 0x142a01c40: fCombatHideUnreachableLocationDistance. One definition, two functions: its dynamic initializer 0x142a01c40 and its atexit
// destructor 0x142b875d0.
SettingT<GameSettingCollection> fCombatHideUnreachableLocationDistance("fCombatHideUnreachableLocationDistance", 128.0f);
}   // namespace ns_init_fCombatHideUnreachableLocationDistance

// @f4 0x142a01cb0
namespace ns_init_fCombatHideUnreachableLocationDistancePlayer {
// src: PC_PDB_2019 0x142a01cb0: fCombatHideUnreachableLocationDistancePlayer. One definition, two functions: its dynamic initializer 0x142a01cb0 and its atexit
// destructor 0x142b87610.
SettingT<GameSettingCollection> fCombatHideUnreachableLocationDistancePlayer("fCombatHideUnreachableLocationDistancePlayer", 1536.0f);
}   // namespace ns_init_fCombatHideUnreachableLocationDistancePlayer

// @f4 0x142a01d20
namespace ns_init_fCombatHideUnreachableLocationTargetDistanceMult {
// src: PC_PDB_2019 0x142a01d20: fCombatHideUnreachableLocationTargetDistanceMult. One definition, two functions: its dynamic initializer 0x142a01d20 and its atexit
// destructor 0x142b87650.
SettingT<GameSettingCollection> fCombatHideUnreachableLocationTargetDistanceMult("fCombatHideUnreachableLocationTargetDistanceMult", 1.0f);
}   // namespace ns_init_fCombatHideUnreachableLocationTargetDistanceMult

// @f4 0x142a01d90
namespace ns_init_fCombatHoverChanceMax {
// src: PC_PDB_2019 0x142a01d90: fCombatHoverChanceMax. One definition, two functions: its dynamic initializer 0x142a01d90 and its atexit
// destructor 0x142b87690.
SettingT<GameSettingCollection> fCombatHoverChanceMax("fCombatHoverChanceMax", 1.0f);
}   // namespace ns_init_fCombatHoverChanceMax

// @f4 0x142a01e00
namespace ns_init_fCombatHoverChanceMin {
// src: PC_PDB_2019 0x142a01e00: fCombatHoverChanceMin. One definition, two functions: its dynamic initializer 0x142a01e00 and its atexit
// destructor 0x142b876d0.
SettingT<GameSettingCollection> fCombatHoverChanceMin("fCombatHoverChanceMin", 0.0f);
}   // namespace ns_init_fCombatHoverChanceMin

// @f4 0x142a01e70
namespace ns_init_fCombatHoverHeightMax {
// src: PC_PDB_2019 0x142a01e70: fCombatHoverHeightMax. One definition, two functions: its dynamic initializer 0x142a01e70 and its atexit
// destructor 0x142b87710.
SettingT<GameSettingCollection> fCombatHoverHeightMax("fCombatHoverHeightMax", 1536.0f);
}   // namespace ns_init_fCombatHoverHeightMax

// @f4 0x142a01ee0
namespace ns_init_fCombatHoverHeightMin {
// src: PC_PDB_2019 0x142a01ee0: fCombatHoverHeightMin. One definition, two functions: its dynamic initializer 0x142a01ee0 and its atexit
// destructor 0x142b87750.
SettingT<GameSettingCollection> fCombatHoverHeightMin("fCombatHoverHeightMin", 0.0f);
}   // namespace ns_init_fCombatHoverHeightMin

// @f4 0x142a01f50
namespace ns_init_fCombatHoverLOSLostTimeLimit {
// src: PC_PDB_2019 0x142a01f50: fCombatHoverLOSLostTimeLimit. One definition, two functions: its dynamic initializer 0x142a01f50 and its atexit
// destructor 0x142b87790.
SettingT<GameSettingCollection> fCombatHoverLOSLostTimeLimit("fCombatHoverLOSLostTimeLimit", 5.0f);
}   // namespace ns_init_fCombatHoverLOSLostTimeLimit

// @f4 0x142a01fc0
namespace ns_init_fCombatHoverOptimalRangeBufferDistance {
// src: PC_PDB_2019 0x142a01fc0: fCombatHoverOptimalRangeBufferDistance. One definition, two functions: its dynamic initializer 0x142a01fc0 and its atexit
// destructor 0x142b877d0.
SettingT<GameSettingCollection> fCombatHoverOptimalRangeBufferDistance("fCombatHoverOptimalRangeBufferDistance", 256.0f);
}   // namespace ns_init_fCombatHoverOptimalRangeBufferDistance

// @f4 0x142a02030
namespace ns_init_fCombatHoverStrafeDistanceMin {
// src: PC_PDB_2019 0x142a02030: fCombatHoverStrafeDistanceMin. One definition, two functions: its dynamic initializer 0x142a02030 and its atexit
// destructor 0x142b87810.
SettingT<GameSettingCollection> fCombatHoverStrafeDistanceMin("fCombatHoverStrafeDistanceMin", 768.0f);
}   // namespace ns_init_fCombatHoverStrafeDistanceMin

// @f4 0x142a02110
namespace ns_init_fCombatHoverStrafeTimeMax {
// src: PC_PDB_2019 0x142a02110: fCombatHoverStrafeTimeMax. One definition, two functions: its dynamic initializer 0x142a02110 and its atexit
// destructor 0x142b87890.
SettingT<GameSettingCollection> fCombatHoverStrafeTimeMax("fCombatHoverStrafeTimeMax", 0.0f);
}   // namespace ns_init_fCombatHoverStrafeTimeMax

// @f4 0x142a02180
namespace ns_init_fCombatHoverStrafeTimeMin {
// src: PC_PDB_2019 0x142a02180: fCombatHoverStrafeTimeMin. One definition, two functions: its dynamic initializer 0x142a02180 and its atexit
// destructor 0x142b878d0.
SettingT<GameSettingCollection> fCombatHoverStrafeTimeMin("fCombatHoverStrafeTimeMin", 0.0f);
}   // namespace ns_init_fCombatHoverStrafeTimeMin

// @f4 0x142a021f0
namespace ns_init_fCombatHoverTimeMax {
// src: PC_PDB_2019 0x142a021f0: fCombatHoverTimeMax. One definition, two functions: its dynamic initializer 0x142a021f0 and its atexit
// destructor 0x142b87910.
SettingT<GameSettingCollection> fCombatHoverTimeMax("fCombatHoverTimeMax", 120.0f);
}   // namespace ns_init_fCombatHoverTimeMax

// @f4 0x142a02260
namespace ns_init_fCombatHoverTimeMin {
// src: PC_PDB_2019 0x142a02260: fCombatHoverTimeMin. One definition, two functions: its dynamic initializer 0x142a02260 and its atexit
// destructor 0x142b87950.
SettingT<GameSettingCollection> fCombatHoverTimeMin("fCombatHoverTimeMin", 10.0f);
}   // namespace ns_init_fCombatHoverTimeMin

// @f4 0x142a022d0
namespace ns_init_fCombatInitialMovementDelayTime {
// src: PC_PDB_2019 0x142a022d0: fCombatInitialMovementDelayTime. One definition, two functions: its dynamic initializer 0x142a022d0 and its atexit
// destructor 0x142b87990.
SettingT<GameSettingCollection> fCombatInitialMovementDelayTime("fCombatInitialMovementDelayTime", 0.25f);
}   // namespace ns_init_fCombatInitialMovementDelayTime

// @f4 0x142a02340
namespace ns_init_fCombatInventoryAttackRangeModifier {
// src: PC_PDB_2019 0x142a02340: fCombatInventoryAttackRangeModifier. One definition, two functions: its dynamic initializer 0x142a02340 and its atexit
// destructor 0x142b879d0.
SettingT<GameSettingCollection> fCombatInventoryAttackRangeModifier("fmodifiedTargetAttackRange", 512.0f);
}   // namespace ns_init_fCombatInventoryAttackRangeModifier

// @f4 0x142a023b0
namespace ns_init_fCombatInventoryDesiredRangeScoreMultMax {
// src: PC_PDB_2019 0x142a023b0: fCombatInventoryDesiredRangeScoreMultMax. One definition, two functions: its dynamic initializer 0x142a023b0 and its atexit
// destructor 0x142b87a10.
SettingT<GameSettingCollection> fCombatInventoryDesiredRangeScoreMultMax("fCombatInventoryDesiredRangeScoreMultMax", 10.0f);
}   // namespace ns_init_fCombatInventoryDesiredRangeScoreMultMax

// @f4 0x142a02420
namespace ns_init_fCombatInventoryDesiredRangeScoreMultMid {
// src: PC_PDB_2019 0x142a02420: fCombatInventoryDesiredRangeScoreMultMid. One definition, two functions: its dynamic initializer 0x142a02420 and its atexit
// destructor 0x142b87a50.
SettingT<GameSettingCollection> fCombatInventoryDesiredRangeScoreMultMid("fCombatInventoryDesiredRangeScoreMultMid", 2.0f);
}   // namespace ns_init_fCombatInventoryDesiredRangeScoreMultMid

// @f4 0x142a02490
namespace ns_init_fCombatInventoryDesiredRangeScoreMultMin {
// src: PC_PDB_2019 0x142a02490: fCombatInventoryDesiredRangeScoreMultMin. One definition, two functions: its dynamic initializer 0x142a02490 and its atexit
// destructor 0x142b87a90.
SettingT<GameSettingCollection> fCombatInventoryDesiredRangeScoreMultMin("fCombatInventoryDesiredRangeScoreMultMin", 1.5f);
}   // namespace ns_init_fCombatInventoryDesiredRangeScoreMultMin

// @f4 0x142a02500
namespace ns_init_fCombatInventoryDualWieldScorePenalty {
// src: PC_PDB_2019 0x142a02500: fCombatInventoryDualWieldScorePenalty. One definition, two functions: its dynamic initializer 0x142a02500 and its atexit
// destructor 0x142b87ad0.
SettingT<GameSettingCollection> fCombatInventoryDualWieldScorePenalty("fCombatInventoryDualWieldScorePenalty", 0.01f);
}   // namespace ns_init_fCombatInventoryDualWieldScorePenalty

// @f4 0x142a02570
namespace ns_init_fCombatInventoryEquipmentMinScoreMult {
// src: PC_PDB_2019 0x142a02570: fCombatInventoryEquipmentMinScoreMult. One definition, two functions: its dynamic initializer 0x142a02570 and its atexit
// destructor 0x142b87b10.
SettingT<GameSettingCollection> fCombatInventoryEquipmentMinScoreMult("fCombatInventoryEquipmentMinScoreMult", 0.1f);
}   // namespace ns_init_fCombatInventoryEquipmentMinScoreMult

// @f4 0x142a025e0
namespace ns_init_fCombatInventoryEquippedScoreBonus {
// src: PC_PDB_2019 0x142a025e0: fCombatInventoryEquippedScoreBonus. One definition, two functions: its dynamic initializer 0x142a025e0 and its atexit
// destructor 0x142b87b50.
SettingT<GameSettingCollection> fCombatInventoryEquippedScoreBonus("fCombatInventoryEquippedScoreBonus", 0.1f);
}   // namespace ns_init_fCombatInventoryEquippedScoreBonus

// @f4 0x142a02650
namespace ns_init_fCombatInventoryGrenadeEquipRange {
// src: PC_PDB_2019 0x142a02650: fCombatInventoryGrenadeEquipRange. One definition, two functions: its dynamic initializer 0x142a02650 and its atexit
// destructor 0x142b87b90.
SettingT<GameSettingCollection> fCombatInventoryGrenadeEquipRange("fCombatInventoryGrenadeEquipRange", 512.0f);
}   // namespace ns_init_fCombatInventoryGrenadeEquipRange

// @f4 0x142a026c0
namespace ns_init_fCombatInventoryMaxRangeEquippedBonus {
// src: PC_PDB_2019 0x142a026c0: fCombatInventoryMaxRangeEquippedBonus. One definition, two functions: its dynamic initializer 0x142a026c0 and its atexit
// destructor 0x142b87bd0.
SettingT<GameSettingCollection> fCombatInventoryMaxRangeEquippedBonus("fCombatInventoryMaxRangeEquippedBonus", 384.0f);
}   // namespace ns_init_fCombatInventoryMaxRangeEquippedBonus

// @f4 0x142a02730
namespace ns_init_fCombatInventoryMaxRangeScoreMult {
// src: PC_PDB_2019 0x142a02730: fCombatInventoryMaxRangeScoreMult. One definition, two functions: its dynamic initializer 0x142a02730 and its atexit
// destructor 0x142b87c10.
SettingT<GameSettingCollection> fCombatInventoryMaxRangeScoreMult("fCombatInventoryMaxRangeScoreMult", 0.1f);
}   // namespace ns_init_fCombatInventoryMaxRangeScoreMult

// @f4 0x142a027a0
namespace ns_init_fCombatInventoryMeleeEquipRange {
// src: PC_PDB_2019 0x142a027a0: fCombatInventoryMeleeEquipRange. One definition, two functions: its dynamic initializer 0x142a027a0 and its atexit
// destructor 0x142b87c50.
SettingT<GameSettingCollection> fCombatInventoryMeleeEquipRange("fCombatInventoryMeleeEquipRange", 256.0f);
}   // namespace ns_init_fCombatInventoryMeleeEquipRange

// @f4 0x142a02810
namespace ns_init_fCombatInventoryMinEquipTimeBlock {
// src: PC_PDB_2019 0x142a02810: fCombatInventoryMinEquipTimeBlock. One definition, two functions: its dynamic initializer 0x142a02810 and its atexit
// destructor 0x142b87c90.
SettingT<GameSettingCollection> fCombatInventoryMinEquipTimeBlock("fCombatInventoryMinEquipTimeBlock", 5.0f);
}   // namespace ns_init_fCombatInventoryMinEquipTimeBlock

// @f4 0x142a02880
namespace ns_init_fCombatInventoryMinEquipTimeDefault {
// src: PC_PDB_2019 0x142a02880: fCombatInventoryMinEquipTimeDefault. One definition, two functions: its dynamic initializer 0x142a02880 and its atexit
// destructor 0x142b87cd0.
SettingT<GameSettingCollection> fCombatInventoryMinEquipTimeDefault("fCombatInventoryMinEquipTimeDefault", 0.0f);
}   // namespace ns_init_fCombatInventoryMinEquipTimeDefault

// @f4 0x142a028f0
namespace ns_init_fCombatInventoryMinEquipTimeMagic {
// src: PC_PDB_2019 0x142a028f0: fCombatInventoryMinEquipTimeMagic. One definition, two functions: its dynamic initializer 0x142a028f0 and its atexit
// destructor 0x142b87d10.
SettingT<GameSettingCollection> fCombatInventoryMinEquipTimeMagic("fCombatInventoryMinEquipTimeMagic", 3.0f);
}   // namespace ns_init_fCombatInventoryMinEquipTimeMagic

// @f4 0x142a029d0
namespace ns_init_fCombatInventoryMinEquipTimeTorch {
// src: PC_PDB_2019 0x142a029d0: fCombatInventoryMinEquipTimeTorch. One definition, two functions: its dynamic initializer 0x142a029d0 and its atexit
// destructor 0x142b87d90.
SettingT<GameSettingCollection> fCombatInventoryMinEquipTimeTorch("fCombatInventoryMinEquipTimeTorch", 5.0f);
}   // namespace ns_init_fCombatInventoryMinEquipTimeTorch

// @f4 0x142a02a40
namespace ns_init_fCombatInventoryMinEquipTimeWeapon {
// src: PC_PDB_2019 0x142a02a40: fCombatInventoryMinEquipTimeWeapon. One definition, two functions: its dynamic initializer 0x142a02a40 and its atexit
// destructor 0x142b87dd0.
SettingT<GameSettingCollection> fCombatInventoryMinEquipTimeWeapon("fCombatInventoryMinEquipTimeWeapon", 5.0f);
}   // namespace ns_init_fCombatInventoryMinEquipTimeWeapon

// @f4 0x142a02ab0
namespace ns_init_fCombatInventoryMinRangeScoreMult {
// src: PC_PDB_2019 0x142a02ab0: fCombatInventoryMinRangeScoreMult. One definition, two functions: its dynamic initializer 0x142a02ab0 and its atexit
// destructor 0x142b87e10.
SettingT<GameSettingCollection> fCombatInventoryMinRangeScoreMult("fCombatInventoryMinRangeScoreMult", 0.1f);
}   // namespace ns_init_fCombatInventoryMinRangeScoreMult

// @f4 0x142a02b20
namespace ns_init_fCombatInventoryMinRangeUnequippedBonus {
// src: PC_PDB_2019 0x142a02b20: fCombatInventoryMinRangeUnequippedBonus. One definition, two functions: its dynamic initializer 0x142a02b20 and its atexit
// destructor 0x142b87e50.
SettingT<GameSettingCollection> fCombatInventoryMinRangeUnequippedBonus("fCombatInventoryMinRangeUnequippedBonus", 256.0f);
}   // namespace ns_init_fCombatInventoryMinRangeUnequippedBonus

// @f4 0x142a02b90
namespace ns_init_fCombatInventoryOptimalRangeCollisionOffset {
// src: PC_PDB_2019 0x142a02b90: fCombatInventoryOptimalRangeCollisionOffset. One definition, two functions: its dynamic initializer 0x142a02b90 and its atexit
// destructor 0x142b87e90.
SettingT<GameSettingCollection> fCombatInventoryOptimalRangeCollisionOffset("fCombatInventoryOptimalRangeCollisionOffset", 1.0f);
}   // namespace ns_init_fCombatInventoryOptimalRangeCollisionOffset

// @f4 0x142a02c00
namespace ns_init_fCombatInventoryOptimalRangeMultMin {
// src: PC_PDB_2019 0x142a02c00: fCombatInventoryOptimalRangeMultMin. One definition, two functions: its dynamic initializer 0x142a02c00 and its atexit
// destructor 0x142b87ed0.
SettingT<GameSettingCollection> fCombatInventoryOptimalRangeMultMin("fCombatInventoryOptimalRangeMultMin", 128.0f);
}   // namespace ns_init_fCombatInventoryOptimalRangeMultMin

// @f4 0x142a02c70
namespace ns_init_fCombatInventoryOptimalRangePercent {
// src: PC_PDB_2019 0x142a02c70: fCombatInventoryOptimalRangePercent. One definition, two functions: its dynamic initializer 0x142a02c70 and its atexit
// destructor 0x142b87f10.
SettingT<GameSettingCollection> fCombatInventoryOptimalRangePercent("fCombatInventoryOptimalRangePercent", 0.5f);
}   // namespace ns_init_fCombatInventoryOptimalRangePercent

// @f4 0x142a02ce0
namespace ns_init_fCombatInventoryOptimalWeaponRangeDamagePercent {
// src: PC_PDB_2019 0x142a02ce0: fCombatInventoryOptimalWeaponRangeDamagePercent. One definition, two functions: its dynamic initializer 0x142a02ce0 and its atexit
// destructor 0x142b87f50.
SettingT<GameSettingCollection> fCombatInventoryOptimalWeaponRangeDamagePercent("fCombatInventoryOptimalWeaponRangeDamagePercent", 0.75f);
}   // namespace ns_init_fCombatInventoryOptimalWeaponRangeDamagePercent

// @f4 0x142a02d50
namespace ns_init_fCombatInventoryOptimalWeaponRangeMax {
// src: PC_PDB_2019 0x142a02d50: fCombatInventoryOptimalWeaponRangeMax. One definition, two functions: its dynamic initializer 0x142a02d50 and its atexit
// destructor 0x142b87f90.
SettingT<GameSettingCollection> fCombatInventoryOptimalWeaponRangeMax("fCombatInventoryOptimalWeaponRangeMax", 3072.0f);
}   // namespace ns_init_fCombatInventoryOptimalWeaponRangeMax

// @f4 0x142a02dc0
namespace ns_init_fCombatInventoryOptimalWeaponRangeScopeMax {
// src: PC_PDB_2019 0x142a02dc0: fCombatInventoryOptimalWeaponRangeScopeMax. One definition, two functions: its dynamic initializer 0x142a02dc0 and its atexit
// destructor 0x142b87fd0.
SettingT<GameSettingCollection> fCombatInventoryOptimalWeaponRangeScopeMax("fCombatInventoryOptimalWeaponRangeScopeMax", 4096.0f);
}   // namespace ns_init_fCombatInventoryOptimalWeaponRangeScopeMax

// @f4 0x142a02e30
namespace ns_init_fCombatInventoryRangedScoreMult {
// src: PC_PDB_2019 0x142a02e30: fCombatInventoryRangedScoreMult. One definition, two functions: its dynamic initializer 0x142a02e30 and its atexit
// destructor 0x142b88010.
SettingT<GameSettingCollection> fCombatInventoryRangedScoreMult("fCombatInventoryRangedScoreMult", 2.0f);
}   // namespace ns_init_fCombatInventoryRangedScoreMult

// @f4 0x142a02ea0
namespace ns_init_fCombatInventoryResourceCurrentRequiredMult {
// src: PC_PDB_2019 0x142a02ea0: fCombatInventoryResourceCurrentRequiredMult. One definition, two functions: its dynamic initializer 0x142a02ea0 and its atexit
// destructor 0x142b88050.
SettingT<GameSettingCollection> fCombatInventoryResourceCurrentRequiredMult("fCombatInventoryResourceCurrentRequiredMult", 1.0f);
}   // namespace ns_init_fCombatInventoryResourceCurrentRequiredMult

// @f4 0x142a02f10
namespace ns_init_fCombatInventoryResourceDesiredRequiredMult {
// src: PC_PDB_2019 0x142a02f10: fCombatInventoryResourceDesiredRequiredMult. One definition, two functions: its dynamic initializer 0x142a02f10 and its atexit
// destructor 0x142b88090.
SettingT<GameSettingCollection> fCombatInventoryResourceDesiredRequiredMult("fCombatInventoryResourceDesiredRequiredMult", 2.0f);
}   // namespace ns_init_fCombatInventoryResourceDesiredRequiredMult

// @f4 0x142a02f80
namespace ns_init_fCombatInventoryResourceRegenTime {
// src: PC_PDB_2019 0x142a02f80: fCombatInventoryResourceRegenTime. One definition, two functions: its dynamic initializer 0x142a02f80 and its atexit
// destructor 0x142b880d0.
SettingT<GameSettingCollection> fCombatInventoryResourceRegenTime("fCombatInventoryResourceRegenTime", 3.0f);
}   // namespace ns_init_fCombatInventoryResourceRegenTime

// @f4 0x142a03060
namespace ns_init_fCombatInventoryThrownEquipRange {
// src: PC_PDB_2019 0x142a03060: fCombatInventoryThrownEquipRange. One definition, two functions: its dynamic initializer 0x142a03060 and its atexit
// destructor 0x142b88150.
SettingT<GameSettingCollection> fCombatInventoryThrownEquipRange("fCombatInventoryThrownEquipRange", 512.0f);
}   // namespace ns_init_fCombatInventoryThrownEquipRange

// @f4 0x142a031b0
namespace ns_init_fCombatLandingSearchDistance {
// src: PC_PDB_2019 0x142a031b0: fCombatLandingSearchDistance. One definition, two functions: its dynamic initializer 0x142a031b0 and its atexit
// destructor 0x142b88210.
SettingT<GameSettingCollection> fCombatLandingSearchDistance("fCombatLandingSearchDistance", 6000.0f);
}   // namespace ns_init_fCombatLandingSearchDistance

// @f4 0x142a03220
namespace ns_init_fCombatLandingZoneDistance {
// src: PC_PDB_2019 0x142a03220: fCombatLandingZoneDistance. One definition, two functions: its dynamic initializer 0x142a03220 and its atexit
// destructor 0x142b88250.
SettingT<GameSettingCollection> fCombatLandingZoneDistance("fCombatLandingZoneDistance", 6000.0f);
}   // namespace ns_init_fCombatLandingZoneDistance

// @f4 0x142a03290
namespace ns_init_fCombatLowCombatUpdateTime {
// src: PC_PDB_2019 0x142a03290: fCombatLowCombatUpdateTime. One definition, two functions: its dynamic initializer 0x142a03290 and its atexit
// destructor 0x142b88290.
SettingT<GameSettingCollection> fCombatLowCombatUpdateTime("fCombatLowCombatUpdateTime", 1.0f);
}   // namespace ns_init_fCombatLowCombatUpdateTime

// @f4 0x142a03300
namespace ns_init_fCombatMagicArmorDistanceMax {
// src: PC_PDB_2019 0x142a03300: fCombatMagicArmorDistanceMax. One definition, two functions: its dynamic initializer 0x142a03300 and its atexit
// destructor 0x142b882d0.
SettingT<GameSettingCollection> fCombatMagicArmorDistanceMax("fCombatMagicArmorDistanceMax", 512.0f);
}   // namespace ns_init_fCombatMagicArmorDistanceMax

// @f4 0x142a03370
namespace ns_init_fCombatMagicArmorDistanceMin {
// src: PC_PDB_2019 0x142a03370: fCombatMagicArmorDistanceMin. One definition, two functions: its dynamic initializer 0x142a03370 and its atexit
// destructor 0x142b88310.
SettingT<GameSettingCollection> fCombatMagicArmorDistanceMin("fCombatMagicArmorDistanceMin", 256.0f);
}   // namespace ns_init_fCombatMagicArmorDistanceMin

// @f4 0x142a033e0
namespace ns_init_fCombatMagicArmorMinCastTime {
// src: PC_PDB_2019 0x142a033e0: fCombatMagicArmorMinCastTime. One definition, two functions: its dynamic initializer 0x142a033e0 and its atexit
// destructor 0x142b88350.
SettingT<GameSettingCollection> fCombatMagicArmorMinCastTime("fCombatMagicArmorMinCastTime", 15.0f);
}   // namespace ns_init_fCombatMagicArmorMinCastTime

// @f4 0x142a03450
namespace ns_init_fCombatMagicBoundItemDistance {
// src: PC_PDB_2019 0x142a03450: fCombatMagicBoundItemDistance. One definition, two functions: its dynamic initializer 0x142a03450 and its atexit
// destructor 0x142b88390.
SettingT<GameSettingCollection> fCombatMagicBoundItemDistance("fCombatMagicBoundItemDistance", 1024.0f);
}   // namespace ns_init_fCombatMagicBoundItemDistance

// @f4 0x142a034c0
namespace ns_init_fCombatMagicBuffDuration {
// src: PC_PDB_2019 0x142a034c0: fCombatMagicBuffDuration. One definition, two functions: its dynamic initializer 0x142a034c0 and its atexit
// destructor 0x142b883d0.
SettingT<GameSettingCollection> fCombatMagicBuffDuration("fCombatMagicBuffDuration", 30.0f);
}   // namespace ns_init_fCombatMagicBuffDuration

// @f4 0x142a03530
namespace ns_init_fCombatMagicChameleonMinCastTime {
// src: PC_PDB_2019 0x142a03530: fCombatMagicChameleonMinCastTime. One definition, two functions: its dynamic initializer 0x142a03530 and its atexit
// destructor 0x142b88410.
SettingT<GameSettingCollection> fCombatMagicChameleonMinCastTime("fCombatMagicChameleonMinCastTime", 10.0f);
}   // namespace ns_init_fCombatMagicChameleonMinCastTime

// @f4 0x142a035a0
namespace ns_init_fCombatMagicCloakDistanceMax {
// src: PC_PDB_2019 0x142a035a0: fCombatMagicCloakDistanceMax. One definition, two functions: its dynamic initializer 0x142a035a0 and its atexit
// destructor 0x142b88450.
SettingT<GameSettingCollection> fCombatMagicCloakDistanceMax("fCombatMagicCloakDistanceMax", 384.0f);
}   // namespace ns_init_fCombatMagicCloakDistanceMax

// @f4 0x142a03610
namespace ns_init_fCombatMagicCloakDistanceMin {
// src: PC_PDB_2019 0x142a03610: fCombatMagicCloakDistanceMin. One definition, two functions: its dynamic initializer 0x142a03610 and its atexit
// destructor 0x142b88490.
SettingT<GameSettingCollection> fCombatMagicCloakDistanceMin("fCombatMagicCloakDistanceMin", 128.0f);
}   // namespace ns_init_fCombatMagicCloakDistanceMin

// @f4 0x142a03680
namespace ns_init_fCombatMagicCloakMinCastTime {
// src: PC_PDB_2019 0x142a03680: fCombatMagicCloakMinCastTime. One definition, two functions: its dynamic initializer 0x142a03680 and its atexit
// destructor 0x142b884d0.
SettingT<GameSettingCollection> fCombatMagicCloakMinCastTime("fCombatMagicCloakMinCastTime", 5.0f);
}   // namespace ns_init_fCombatMagicCloakMinCastTime

// @f4 0x142a036f0
namespace ns_init_fCombatMagicConcentrationAimVariance {
// src: PC_PDB_2019 0x142a036f0: fCombatMagicConcentrationAimVariance. One definition, two functions: its dynamic initializer 0x142a036f0 and its atexit
// destructor 0x142b88510.
SettingT<GameSettingCollection> fCombatMagicConcentrationAimVariance("fCombatMagicConcentrationAimVariance", 0.0f);
}   // namespace ns_init_fCombatMagicConcentrationAimVariance

// @f4 0x142a03760
namespace ns_init_fCombatMagicConcentrationFiringArcMult {
// src: PC_PDB_2019 0x142a03760: fCombatMagicConcentrationFiringArcMult. One definition, two functions: its dynamic initializer 0x142a03760 and its atexit
// destructor 0x142b88550.
SettingT<GameSettingCollection> fCombatMagicConcentrationFiringArcMult("fCombatMagicConcentrationFiringArcMult", 1.5f);
}   // namespace ns_init_fCombatMagicConcentrationFiringArcMult

// @f4 0x142a037d0
namespace ns_init_fCombatMagicConcentrationMinCastTime {
// src: PC_PDB_2019 0x142a037d0: fCombatMagicConcentrationMinCastTime. One definition, two functions: its dynamic initializer 0x142a037d0 and its atexit
// destructor 0x142b88590.
SettingT<GameSettingCollection> fCombatMagicConcentrationMinCastTime("fCombatMagicConcentrationMinCastTime", 2.0f);
}   // namespace ns_init_fCombatMagicConcentrationMinCastTime

// @f4 0x142a03840
namespace ns_init_fCombatMagicConcentrationScoreDuration {
// src: PC_PDB_2019 0x142a03840: fCombatMagicConcentrationScoreDuration. One definition, two functions: its dynamic initializer 0x142a03840 and its atexit
// destructor 0x142b885d0.
SettingT<GameSettingCollection> fCombatMagicConcentrationScoreDuration("fCombatMagicConcentrationScoreDuration", 3.0f);
}   // namespace ns_init_fCombatMagicConcentrationScoreDuration

// @f4 0x142a038b0
namespace ns_init_fCombatMagicDefaultLongDuration {
// src: PC_PDB_2019 0x142a038b0: fCombatMagicDefaultLongDuration. One definition, two functions: its dynamic initializer 0x142a038b0 and its atexit
// destructor 0x142b88610.
SettingT<GameSettingCollection> fCombatMagicDefaultLongDuration("fCombatMagicDefaultLongDuration", 30.0f);
}   // namespace ns_init_fCombatMagicDefaultLongDuration

// @f4 0x142a03920
namespace ns_init_fCombatMagicDefaultMinCastTime {
// src: PC_PDB_2019 0x142a03920: fCombatMagicDefaultMinCastTime. One definition, two functions: its dynamic initializer 0x142a03920 and its atexit
// destructor 0x142b88650.
SettingT<GameSettingCollection> fCombatMagicDefaultMinCastTime("fCombatMagicDefaultMinCastTime", 1.0f);
}   // namespace ns_init_fCombatMagicDefaultMinCastTime

// @f4 0x142a03990
namespace ns_init_fCombatMagicDefaultShortDuration {
// src: PC_PDB_2019 0x142a03990: fCombatMagicDefaultShortDuration. One definition, two functions: its dynamic initializer 0x142a03990 and its atexit
// destructor 0x142b88690.
SettingT<GameSettingCollection> fCombatMagicDefaultShortDuration("fCombatMagicDefaultShortDuration", 15.0f);
}   // namespace ns_init_fCombatMagicDefaultShortDuration

// @f4 0x142a03a00
namespace ns_init_fCombatMagicDisarmDistance {
// src: PC_PDB_2019 0x142a03a00: fCombatMagicDisarmDistance. One definition, two functions: its dynamic initializer 0x142a03a00 and its atexit
// destructor 0x142b886d0.
SettingT<GameSettingCollection> fCombatMagicDisarmDistance("fCombatMagicDisarmDistance", 256.0f);
}   // namespace ns_init_fCombatMagicDisarmDistance

// @f4 0x142a03a70
namespace ns_init_fCombatMagicDisarmRestrictTime {
// src: PC_PDB_2019 0x142a03a70: fCombatMagicDisarmRestrictTime. One definition, two functions: its dynamic initializer 0x142a03a70 and its atexit
// destructor 0x142b88710.
SettingT<GameSettingCollection> fCombatMagicDisarmRestrictTime("fCombatMagicDisarmRestrictTime", 30.0f);
}   // namespace ns_init_fCombatMagicDisarmRestrictTime

// @f4 0x142a03ca0
namespace ns_init_fCombatMagicInvisibilityMinCastTime {
// src: PC_PDB_2019 0x142a03ca0: fCombatMagicInvisibilityMinCastTime. One definition, two functions: its dynamic initializer 0x142a03ca0 and its atexit
// destructor 0x142b88850.
SettingT<GameSettingCollection> fCombatMagicInvisibilityMinCastTime("fCombatMagicInvisibilityMinCastTime", 15.0f);
}   // namespace ns_init_fCombatMagicInvisibilityMinCastTime

// @f4 0x142a03d10
namespace ns_init_fCombatMagicLightMinCastTime {
// src: PC_PDB_2019 0x142a03d10: fCombatMagicLightMinCastTime. One definition, two functions: its dynamic initializer 0x142a03d10 and its atexit
// destructor 0x142b88890.
SettingT<GameSettingCollection> fCombatMagicLightMinCastTime("fCombatMagicLightMinCastTime", 10.0f);
}   // namespace ns_init_fCombatMagicLightMinCastTime

// @f4 0x142a03d80
namespace ns_init_fCombatMagicOffensiveMinCastTime {
// src: PC_PDB_2019 0x142a03d80: fCombatMagicOffensiveMinCastTime. One definition, two functions: its dynamic initializer 0x142a03d80 and its atexit
// destructor 0x142b888d0.
SettingT<GameSettingCollection> fCombatMagicOffensiveMinCastTime("fCombatMagicOffensiveMinCastTime", 3.0f);
}   // namespace ns_init_fCombatMagicOffensiveMinCastTime

// @f4 0x142a03df0
namespace ns_init_fCombatMagicParalyzeDistance {
// src: PC_PDB_2019 0x142a03df0: fCombatMagicParalyzeDistance. One definition, two functions: its dynamic initializer 0x142a03df0 and its atexit
// destructor 0x142b88910.
SettingT<GameSettingCollection> fCombatMagicParalyzeDistance("fCombatMagicParalyzeDistance", 384.0f);
}   // namespace ns_init_fCombatMagicParalyzeDistance

// @f4 0x142a03e60
namespace ns_init_fCombatMagicParalyzeMinCastTime {
// src: PC_PDB_2019 0x142a03e60: fCombatMagicParalyzeMinCastTime. One definition, two functions: its dynamic initializer 0x142a03e60 and its atexit
// destructor 0x142b88950.
SettingT<GameSettingCollection> fCombatMagicParalyzeMinCastTime("fCombatMagicParalyzeMinCastTime", 2.0f);
}   // namespace ns_init_fCombatMagicParalyzeMinCastTime

// @f4 0x142a03ed0
namespace ns_init_fCombatMagicParalyzeRestrictTime {
// src: PC_PDB_2019 0x142a03ed0: fCombatMagicParalyzeRestrictTime. One definition, two functions: its dynamic initializer 0x142a03ed0 and its atexit
// destructor 0x142b88990.
SettingT<GameSettingCollection> fCombatMagicParalyzeRestrictTime("fCombatMagicParalyzeRestrictTime", 30.0f);
}   // namespace ns_init_fCombatMagicParalyzeRestrictTime

// @f4 0x142a03f40
namespace ns_init_fCombatMagicProjectileFiringArc {
// src: PC_PDB_2019 0x142a03f40: fCombatMagicProjectileFiringArc. One definition, two functions: its dynamic initializer 0x142a03f40 and its atexit
// destructor 0x142b889d0.
SettingT<GameSettingCollection> fCombatMagicProjectileFiringArc("fCombatMagicProjectileFiringArc", 30.0f);
}   // namespace ns_init_fCombatMagicProjectileFiringArc

// @f4 0x142a03fb0
namespace ns_init_fCombatMagicReanimateDistance {
// src: PC_PDB_2019 0x142a03fb0: fCombatMagicReanimateDistance. One definition, two functions: its dynamic initializer 0x142a03fb0 and its atexit
// destructor 0x142b88a10.
SettingT<GameSettingCollection> fCombatMagicReanimateDistance("fCombatMagicReanimateDistance", 1024.0f);
}   // namespace ns_init_fCombatMagicReanimateDistance

// @f4 0x142a04020
namespace ns_init_fCombatMagicReanimateMinCastTime {
// src: PC_PDB_2019 0x142a04020: fCombatMagicReanimateMinCastTime. One definition, two functions: its dynamic initializer 0x142a04020 and its atexit
// destructor 0x142b88a50.
SettingT<GameSettingCollection> fCombatMagicReanimateMinCastTime("fCombatMagicReanimateMinCastTime", 15.0f);
}   // namespace ns_init_fCombatMagicReanimateMinCastTime

// @f4 0x142a04090
namespace ns_init_fCombatMagicReanimateRestrictTime {
// src: PC_PDB_2019 0x142a04090: fCombatMagicReanimateRestrictTime. One definition, two functions: its dynamic initializer 0x142a04090 and its atexit
// destructor 0x142b88a90.
SettingT<GameSettingCollection> fCombatMagicReanimateRestrictTime("fCombatMagicReanimateRestrictTime", 30.0f);
}   // namespace ns_init_fCombatMagicReanimateRestrictTime

// @f4 0x142a04100
namespace ns_init_fCombatMagicStaggerDistance {
// src: PC_PDB_2019 0x142a04100: fCombatMagicStaggerDistance. One definition, two functions: its dynamic initializer 0x142a04100 and its atexit
// destructor 0x142b88ad0.
SettingT<GameSettingCollection> fCombatMagicStaggerDistance("fCombatMagicStaggerDistance", 256.0f);
}   // namespace ns_init_fCombatMagicStaggerDistance

// @f4 0x142a04170
namespace ns_init_fCombatMagicStaggerRestrictTimeMax {
// src: PC_PDB_2019 0x142a04170: fCombatMagicStaggerRestrictTimeMax. One definition, two functions: its dynamic initializer 0x142a04170 and its atexit
// destructor 0x142b88b10.
SettingT<GameSettingCollection> fCombatMagicStaggerRestrictTimeMax("fCombatMagicStaggerRestrictTimeMax", 15.0f);
}   // namespace ns_init_fCombatMagicStaggerRestrictTimeMax

// @f4 0x142a041e0
namespace ns_init_fCombatMagicStaggerRestrictTimeMin {
// src: PC_PDB_2019 0x142a041e0: fCombatMagicStaggerRestrictTimeMin. One definition, two functions: its dynamic initializer 0x142a041e0 and its atexit
// destructor 0x142b88b50.
SettingT<GameSettingCollection> fCombatMagicStaggerRestrictTimeMin("fCombatMagicStaggerRestrictTimeMin", 7.5f);
}   // namespace ns_init_fCombatMagicStaggerRestrictTimeMin

// @f4 0x142a04250
namespace ns_init_fCombatMagicSummonMinCastTime {
// src: PC_PDB_2019 0x142a04250: fCombatMagicSummonMinCastTime. One definition, two functions: its dynamic initializer 0x142a04250 and its atexit
// destructor 0x142b88b90.
SettingT<GameSettingCollection> fCombatMagicSummonMinCastTime("fCombatMagicSummonMinCastTime", 15.0f);
}   // namespace ns_init_fCombatMagicSummonMinCastTime

// @f4 0x142a042c0
namespace ns_init_fCombatMagicSummonRestrictTime {
// src: PC_PDB_2019 0x142a042c0: fCombatMagicSummonRestrictTime. One definition, two functions: its dynamic initializer 0x142a042c0 and its atexit
// destructor 0x142b88bd0.
SettingT<GameSettingCollection> fCombatMagicSummonRestrictTime("fCombatMagicSummonRestrictTime", 30.0f);
}   // namespace ns_init_fCombatMagicSummonRestrictTime

// @f4 0x142a04330
namespace ns_init_fCombatMagicTacticalDuration {
// src: PC_PDB_2019 0x142a04330: fCombatMagicTacticalDuration. One definition, two functions: its dynamic initializer 0x142a04330 and its atexit
// destructor 0x142b88c10.
SettingT<GameSettingCollection> fCombatMagicTacticalDuration("fCombatMagicTacticalDuration", 30.0f);
}   // namespace ns_init_fCombatMagicTacticalDuration

// @f4 0x142a043a0
namespace ns_init_fCombatMagicTargetEffectMinCastTime {
// src: PC_PDB_2019 0x142a043a0: fCombatMagicTargetEffectMinCastTime. One definition, two functions: its dynamic initializer 0x142a043a0 and its atexit
// destructor 0x142b88c50.
SettingT<GameSettingCollection> fCombatMagicTargetEffectMinCastTime("fCombatMagicTargetEffectMinCastTime", 10.0f);
}   // namespace ns_init_fCombatMagicTargetEffectMinCastTime

// @f4 0x142a044f0
namespace ns_init_fCombatMagicWardAttackReachMult {
// src: PC_PDB_2019 0x142a044f0: fCombatMagicWardAttackReachMult. One definition, two functions: its dynamic initializer 0x142a044f0 and its atexit
// destructor 0x142b88d10.
SettingT<GameSettingCollection> fCombatMagicWardAttackReachMult("fCombatMagicWardAttackReachMult", 1.5f);
}   // namespace ns_init_fCombatMagicWardAttackReachMult

// @f4 0x142a04560
namespace ns_init_fCombatMagicWardCooldownTime {
// src: PC_PDB_2019 0x142a04560: fCombatMagicWardCooldownTime. One definition, two functions: its dynamic initializer 0x142a04560 and its atexit
// destructor 0x142b88d50.
SettingT<GameSettingCollection> fCombatMagicWardCooldownTime("fCombatMagicWardCooldownTime", 1.0f);
}   // namespace ns_init_fCombatMagicWardCooldownTime

// @f4 0x142a045d0
namespace ns_init_fCombatMagicWardMagickaCastLimit {
// src: PC_PDB_2019 0x142a045d0: fCombatMagicWardMagickaCastLimit. One definition, two functions: its dynamic initializer 0x142a045d0 and its atexit
// destructor 0x142b88d90.
SettingT<GameSettingCollection> fCombatMagicWardMagickaCastLimit("fCombatMagicWardMagickaCastLimit", 0.25f);
}   // namespace ns_init_fCombatMagicWardMagickaCastLimit

// @f4 0x142a04640
namespace ns_init_fCombatMagicWardMagickaEquipLimit {
// src: PC_PDB_2019 0x142a04640: fCombatMagicWardMagickaEquipLimit. One definition, two functions: its dynamic initializer 0x142a04640 and its atexit
// destructor 0x142b88dd0.
SettingT<GameSettingCollection> fCombatMagicWardMagickaEquipLimit("fCombatMagicWardMagickaEquipLimit", 0.5f);
}   // namespace ns_init_fCombatMagicWardMagickaEquipLimit

// @f4 0x142a046b0
namespace ns_init_fCombatMagicWardMinCastTime {
// src: PC_PDB_2019 0x142a046b0: fCombatMagicWardMinCastTime. One definition, two functions: its dynamic initializer 0x142a046b0 and its atexit
// destructor 0x142b88e10.
SettingT<GameSettingCollection> fCombatMagicWardMinCastTime("fCombatMagicWardMinCastTime", 1.5f);
}   // namespace ns_init_fCombatMagicWardMinCastTime

// @f4 0x142a04720
namespace ns_init_fCombatMaintainOptimalRangeCheckPathTime {
// src: PC_PDB_2019 0x142a04720: fCombatMaintainOptimalRangeCheckPathTime. One definition, two functions: its dynamic initializer 0x142a04720 and its atexit
// destructor 0x142b88e50.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeCheckPathTime("fCombatMaintainOptimalRangeCheckPathTime", 0.5f);
}   // namespace ns_init_fCombatMaintainOptimalRangeCheckPathTime

// @f4 0x142a04790
namespace ns_init_fCombatMaintainOptimalRangeDelayTime {
// src: PC_PDB_2019 0x142a04790: fCombatMaintainOptimalRangeDelayTime. One definition, two functions: its dynamic initializer 0x142a04790 and its atexit
// destructor 0x142b88e90.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeDelayTime("fCombatMaintainOptimalRangeDelayTime", 3.0f);
}   // namespace ns_init_fCombatMaintainOptimalRangeDelayTime

// @f4 0x142a04800
namespace ns_init_fCombatMaintainOptimalRangeDistanceMin {
// src: PC_PDB_2019 0x142a04800: fCombatMaintainOptimalRangeDistanceMin. One definition, two functions: its dynamic initializer 0x142a04800 and its atexit
// destructor 0x142b88ed0.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeDistanceMin("fCombatMaintainOptimalRangeDistanceMin", 64.0f);
}   // namespace ns_init_fCombatMaintainOptimalRangeDistanceMin

// @f4 0x142a04870
namespace ns_init_fCombatMaintainOptimalRangeFullSpeedRadius {
// src: PC_PDB_2019 0x142a04870: fCombatMaintainOptimalRangeFullSpeedRadius. One definition, two functions: its dynamic initializer 0x142a04870 and its atexit
// destructor 0x142b88f10.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeFullSpeedRadius("fCombatMaintainOptimalRangeFullSpeedRadius", 1536.0f);
}   // namespace ns_init_fCombatMaintainOptimalRangeFullSpeedRadius

// @f4 0x142a048e0
namespace ns_init_fCombatMaintainOptimalRangeLateralAimAngleMax {
// src: PC_PDB_2019 0x142a048e0: fCombatMaintainOptimalRangeLateralAimAngleMax. One definition, two functions: its dynamic initializer 0x142a048e0 and its atexit
// destructor 0x142b88f50.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeLateralAimAngleMax("fCombatMaintainOptimalRangeLateralAimAngleMax", 12.0f);
}   // namespace ns_init_fCombatMaintainOptimalRangeLateralAimAngleMax

// @f4 0x142a04950
namespace ns_init_fCombatMaintainOptimalRangeLateralAimAngleMin {
// src: PC_PDB_2019 0x142a04950: fCombatMaintainOptimalRangeLateralAimAngleMin. One definition, two functions: its dynamic initializer 0x142a04950 and its atexit
// destructor 0x142b88f90.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeLateralAimAngleMin("fCombatMaintainOptimalRangeLateralAimAngleMin", 4.0f);
}   // namespace ns_init_fCombatMaintainOptimalRangeLateralAimAngleMin

// @f4 0x142a049c0
namespace ns_init_fCombatMaintainOptimalRangeLateralHeadingAngle {
// src: PC_PDB_2019 0x142a049c0: fCombatMaintainOptimalRangeLateralHeadingAngle. One definition, two functions: its dynamic initializer 0x142a049c0 and its atexit
// destructor 0x142b88fd0.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeLateralHeadingAngle("fCombatMaintainOptimalRangeLateralHeadingAngle", 1.0f);
}   // namespace ns_init_fCombatMaintainOptimalRangeLateralHeadingAngle

// @f4 0x142a04a30
namespace ns_init_fCombatMaintainOptimalRangeLateralRotateMult {
// src: PC_PDB_2019 0x142a04a30: fCombatMaintainOptimalRangeLateralRotateMult. One definition, two functions: its dynamic initializer 0x142a04a30 and its atexit
// destructor 0x142b89010.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeLateralRotateMult("fCombatMaintainOptimalRangeLateralRotateMult", 2.0f);
}   // namespace ns_init_fCombatMaintainOptimalRangeLateralRotateMult

// @f4 0x142a04aa0
namespace ns_init_fCombatMaintainOptimalRangeLocationWidthMult {
// src: PC_PDB_2019 0x142a04aa0: fCombatMaintainOptimalRangeLocationWidthMult. One definition, two functions: its dynamic initializer 0x142a04aa0 and its atexit
// destructor 0x142b89050.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeLocationWidthMult("fCombatMaintainOptimalRangeLocationWidthMult", 2.0f);
}   // namespace ns_init_fCombatMaintainOptimalRangeLocationWidthMult

// @f4 0x142a04b10
namespace ns_init_fCombatMaintainOptimalRangeMaxBackwardAngle {
// src: PC_PDB_2019 0x142a04b10: fCombatMaintainOptimalRangeMaxBackwardAngle. One definition, two functions: its dynamic initializer 0x142a04b10 and its atexit
// destructor 0x142b89090.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeMaxBackwardAngle("fCombatMaintainOptimalRangeMaxBackwardAngle", 60.0f);
}   // namespace ns_init_fCombatMaintainOptimalRangeMaxBackwardAngle

// @f4 0x142a04b80
namespace ns_init_fCombatMaintainOptimalRangeMaxForwardAngle {
// src: PC_PDB_2019 0x142a04b80: fCombatMaintainOptimalRangeMaxForwardAngle. One definition, two functions: its dynamic initializer 0x142a04b80 and its atexit
// destructor 0x142b890d0.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeMaxForwardAngle("fCombatMaintainOptimalRangeMaxForwardAngle", 30.0f);
}   // namespace ns_init_fCombatMaintainOptimalRangeMaxForwardAngle

// @f4 0x142a04bf0
namespace ns_init_fCombatMaintainOptimalRangeMinBackwardDistance {
// src: PC_PDB_2019 0x142a04bf0: fCombatMaintainOptimalRangeMinBackwardDistance. One definition, two functions: its dynamic initializer 0x142a04bf0 and its atexit
// destructor 0x142b89110.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeMinBackwardDistance("fCombatMaintainOptimalRangeMinBackwardDistance", 64.0f);
}   // namespace ns_init_fCombatMaintainOptimalRangeMinBackwardDistance

// @f4 0x142a04c60
namespace ns_init_fCombatMaintainOptimalRangeMinForwardDistance {
// src: PC_PDB_2019 0x142a04c60: fCombatMaintainOptimalRangeMinForwardDistance. One definition, two functions: its dynamic initializer 0x142a04c60 and its atexit
// destructor 0x142b89150.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeMinForwardDistance("fCombatMaintainOptimalRangeMinForwardDistance", 512.0f);
}   // namespace ns_init_fCombatMaintainOptimalRangeMinForwardDistance

// @f4 0x142a04cd0
namespace ns_init_fCombatMaintainOptimalRangeOffsetAngle {
// src: PC_PDB_2019 0x142a04cd0: fCombatMaintainOptimalRangeOffsetAngle. One definition, two functions: its dynamic initializer 0x142a04cd0 and its atexit
// destructor 0x142b89190.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeOffsetAngle("fCombatMaintainOptimalRangeOffsetAngle", 8.0f);
}   // namespace ns_init_fCombatMaintainOptimalRangeOffsetAngle

// @f4 0x142a04d40
namespace ns_init_fCombatMaintainOptimalRangeOffsetMaxRotateMult {
// src: PC_PDB_2019 0x142a04d40: fCombatMaintainOptimalRangeOffsetMaxRotateMult. One definition, two functions: its dynamic initializer 0x142a04d40 and its atexit
// destructor 0x142b891d0.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeOffsetMaxRotateMult("fCombatMaintainOptimalRangeOffsetMaxRotateMult", 0.5f);
}   // namespace ns_init_fCombatMaintainOptimalRangeOffsetMaxRotateMult

// @f4 0x142a04db0
namespace ns_init_fCombatMaintainOptimalRangeRepathBackwardDistance {
// src: PC_PDB_2019 0x142a04db0: fCombatMaintainOptimalRangeRepathBackwardDistance. One definition, two functions: its dynamic initializer 0x142a04db0 and its atexit
// destructor 0x142b89210.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeRepathBackwardDistance("fCombatMaintainOptimalRangeRepathBackwardDistance", 256.0f);
}   // namespace ns_init_fCombatMaintainOptimalRangeRepathBackwardDistance

// @f4 0x142a04e20
namespace ns_init_fCombatMaintainOptimalRangeRepathForwardDistance {
// src: PC_PDB_2019 0x142a04e20: fCombatMaintainOptimalRangeRepathForwardDistance. One definition, two functions: its dynamic initializer 0x142a04e20 and its atexit
// destructor 0x142b89250.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeRepathForwardDistance("fCombatMaintainOptimalRangeRepathForwardDistance", 128.0f);
}   // namespace ns_init_fCombatMaintainOptimalRangeRepathForwardDistance

// @f4 0x142a04e90
namespace ns_init_fCombatMaintainOptimalRangeRepathMinDistance {
// src: PC_PDB_2019 0x142a04e90: fCombatMaintainOptimalRangeRepathMinDistance. One definition, two functions: its dynamic initializer 0x142a04e90 and its atexit
// destructor 0x142b89290.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeRepathMinDistance("fCombatMaintainOptimalRangeRepathMinDistance", 192.0f);
}   // namespace ns_init_fCombatMaintainOptimalRangeRepathMinDistance

// @f4 0x142a04f00
namespace ns_init_fCombatMaintainOptimalRangeRepathTime {
// src: PC_PDB_2019 0x142a04f00: fCombatMaintainOptimalRangeRepathTime. One definition, two functions: its dynamic initializer 0x142a04f00 and its atexit
// destructor 0x142b892d0.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeRepathTime("fCombatMaintainOptimalRangeRepathTime", 2.5f);
}   // namespace ns_init_fCombatMaintainOptimalRangeRepathTime

// @f4 0x142a04f70
namespace ns_init_fCombatMaintainOptimalRangeStopMultBackward {
// src: PC_PDB_2019 0x142a04f70: fCombatMaintainOptimalRangeStopMultBackward. One definition, two functions: its dynamic initializer 0x142a04f70 and its atexit
// destructor 0x142b89310.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeStopMultBackward("fCombatMaintainOptimalRangeStopMultBackward", 0.25f);
}   // namespace ns_init_fCombatMaintainOptimalRangeStopMultBackward

// @f4 0x142a04fe0
namespace ns_init_fCombatMaintainOptimalRangeStopMultForward {
// src: PC_PDB_2019 0x142a04fe0: fCombatMaintainOptimalRangeStopMultForward. One definition, two functions: its dynamic initializer 0x142a04fe0 and its atexit
// destructor 0x142b89350.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeStopMultForward("fCombatMaintainOptimalRangeStopMultForward", 0.75f);
}   // namespace ns_init_fCombatMaintainOptimalRangeStopMultForward

// @f4 0x142a05050
namespace ns_init_fCombatMaintainOptimalRangeSwitchDirectionAimAngle {
// src: PC_PDB_2019 0x142a05050: fCombatMaintainOptimalRangeSwitchDirectionAimAngle. One definition, two functions: its dynamic initializer 0x142a05050 and its atexit
// destructor 0x142b89390.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeSwitchDirectionAimAngle("fCombatMaintainOptimalRangeSwitchDirectionAimAngle", 1.0f);
}   // namespace ns_init_fCombatMaintainOptimalRangeSwitchDirectionAimAngle

// @f4 0x142a050c0
namespace ns_init_fCombatMaintainOptimalRangeSwitchDirectionAngle {
// src: PC_PDB_2019 0x142a050c0: fCombatMaintainOptimalRangeSwitchDirectionAngle. One definition, two functions: its dynamic initializer 0x142a050c0 and its atexit
// destructor 0x142b893d0.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeSwitchDirectionAngle("fCombatMaintainOptimalRangeSwitchDirectionAngle", 2.0f);
}   // namespace ns_init_fCombatMaintainOptimalRangeSwitchDirectionAngle

// @f4 0x142a051a0
namespace ns_init_fCombatMaximumOptimalRange {
// src: PC_PDB_2019 0x142a051a0: fCombatMaximumOptimalRange. One definition, two functions: its dynamic initializer 0x142a051a0 and its atexit
// destructor 0x142b89450.
SettingT<GameSettingCollection> fCombatMaximumOptimalRange("fCombatMaximumOptimalRange", 4096.0f);
}   // namespace ns_init_fCombatMaximumOptimalRange

// @f4 0x142a05210
namespace ns_init_fCombatMaximumOptimalRangeMultMax {
// src: PC_PDB_2019 0x142a05210: fCombatMaximumOptimalRangeMultMax. One definition, two functions: its dynamic initializer 0x142a05210 and its atexit
// destructor 0x142b89490.
SettingT<GameSettingCollection> fCombatMaximumOptimalRangeMultMax("fCombatMaximumOptimalRangeMultMax", 1.33f);
}   // namespace ns_init_fCombatMaximumOptimalRangeMultMax

// @f4 0x142a05360
namespace ns_init_fCombatMaximumProjectileRange {
// src: PC_PDB_2019 0x142a05360: fCombatMaximumProjectileRange. One definition, two functions: its dynamic initializer 0x142a05360 and its atexit
// destructor 0x142b89550.
SettingT<GameSettingCollection> fCombatMaximumProjectileRange("fCombatMaximumProjectileRange", 6400.0f);
}   // namespace ns_init_fCombatMaximumProjectileRange

// @f4 0x142a053d0
namespace ns_init_fCombatMaximumRange {
// src: PC_PDB_2019 0x142a053d0: fCombatMaximumRange. One definition, two functions: its dynamic initializer 0x142a053d0 and its atexit
// destructor 0x142b89590.
SettingT<GameSettingCollection> fCombatMaximumRange("fCombatMaximumRange", 6400.0f);
}   // namespace ns_init_fCombatMaximumRange

// @f4 0x142a05440
namespace ns_init_fCombatMeleeIdleQuickTime {
// src: PC_PDB_2019 0x142a05440: fCombatMeleeIdleQuickTime. One definition, two functions: its dynamic initializer 0x142a05440 and its atexit
// destructor 0x142b895d0.
SettingT<GameSettingCollection> fCombatMeleeIdleQuickTime("fCombatMeleeIdleQuickTime", 0.05f);
}   // namespace ns_init_fCombatMeleeIdleQuickTime

// @f4 0x142a05520
namespace ns_init_fCombatMeleeTrackTargetDistanceMax {
// src: PC_PDB_2019 0x142a05520: fCombatMeleeTrackTargetDistanceMax. One definition, two functions: its dynamic initializer 0x142a05520 and its atexit
// destructor 0x142b89650.
SettingT<GameSettingCollection> fCombatMeleeTrackTargetDistanceMax("fCombatMeleeTrackTargetDistanceMax", 512.0f);
}   // namespace ns_init_fCombatMeleeTrackTargetDistanceMax

// @f4 0x142a05590
namespace ns_init_fCombatMeleeTrackTargetDistanceMin {
// src: PC_PDB_2019 0x142a05590: fCombatMeleeTrackTargetDistanceMin. One definition, two functions: its dynamic initializer 0x142a05590 and its atexit
// destructor 0x142b89690.
SettingT<GameSettingCollection> fCombatMeleeTrackTargetDistanceMin("fCombatMeleeTrackTargetDistanceMin", 128.0f);
}   // namespace ns_init_fCombatMeleeTrackTargetDistanceMin

// @f4 0x142a056e0
namespace ns_init_fCombatOptimalActiveMaxRangeMax {
// src: PC_PDB_2019 0x142a056e0: fCombatOptimalActiveMaxRangeMax. One definition, two functions: its dynamic initializer 0x142a056e0 and its atexit
// destructor 0x142b89750.
SettingT<GameSettingCollection> fCombatOptimalActiveMaxRangeMax("fCombatOptimalActiveMaxRangeMax", 3072.0f);
}   // namespace ns_init_fCombatOptimalActiveMaxRangeMax

// @f4 0x142a05750
namespace ns_init_fCombatOptimalActiveMaxRangeOffset {
// src: PC_PDB_2019 0x142a05750: fCombatOptimalActiveMaxRangeOffset. One definition, two functions: its dynamic initializer 0x142a05750 and its atexit
// destructor 0x142b89790.
SettingT<GameSettingCollection> fCombatOptimalActiveMaxRangeOffset("fCombatOptimalActiveMaxRangeOffset", 0.0f);
}   // namespace ns_init_fCombatOptimalActiveMaxRangeOffset

// @f4 0x142a05830
namespace ns_init_fCombatOptimalActiveMinRangeOffset {
// src: PC_PDB_2019 0x142a05830: fCombatOptimalActiveMinRangeOffset. One definition, two functions: its dynamic initializer 0x142a05830 and its atexit
// destructor 0x142b89810.
SettingT<GameSettingCollection> fCombatOptimalActiveMinRangeOffset("fCombatOptimalActiveMinRangeOffset", 1024.0f);
}   // namespace ns_init_fCombatOptimalActiveMinRangeOffset

// @f4 0x142a058a0
namespace ns_init_fCombatOptimalActiveMinimumRangeMax {
// src: PC_PDB_2019 0x142a058a0: fCombatOptimalActiveMinimumRangeMax. One definition, two functions: its dynamic initializer 0x142a058a0 and its atexit
// destructor 0x142b89850.
SettingT<GameSettingCollection> fCombatOptimalActiveMinimumRangeMax("fCombatOptimalActiveMinimumRangeMax", 64.0f);
}   // namespace ns_init_fCombatOptimalActiveMinimumRangeMax

// @f4 0x142a05910
namespace ns_init_fCombatOptimalActiveMinimumRangeMid {
// src: PC_PDB_2019 0x142a05910: fCombatOptimalActiveMinimumRangeMid. One definition, two functions: its dynamic initializer 0x142a05910 and its atexit
// destructor 0x142b89890.
SettingT<GameSettingCollection> fCombatOptimalActiveMinimumRangeMid("fCombatOptimalActiveMinimumRangeMid", 128.0f);
}   // namespace ns_init_fCombatOptimalActiveMinimumRangeMid

// @f4 0x142a059f0
namespace ns_init_fCombatOptimalActiveRangeActorOffset {
// src: PC_PDB_2019 0x142a059f0: fCombatOptimalActiveRangeActorOffset. One definition, two functions: its dynamic initializer 0x142a059f0 and its atexit
// destructor 0x142b89910.
SettingT<GameSettingCollection> fCombatOptimalActiveRangeActorOffset("fCombatOptimalActiveRangeActorOffset", 128.0f);
}   // namespace ns_init_fCombatOptimalActiveRangeActorOffset

// @f4 0x142a05a60
namespace ns_init_fCombatOptimalMaxRangeOffsetMin {
// src: PC_PDB_2019 0x142a05a60: fCombatOptimalMaxRangeOffsetMin. One definition, two functions: its dynamic initializer 0x142a05a60 and its atexit
// destructor 0x142b89950.
SettingT<GameSettingCollection> fCombatOptimalMaxRangeOffsetMin("fCombatOptimalMaxRangeOffsetMin", 128.0f);
}   // namespace ns_init_fCombatOptimalMaxRangeOffsetMin

// @f4 0x142a05ad0
namespace ns_init_fCombatOptimalMaxRangeOffsetMultMax {
// src: PC_PDB_2019 0x142a05ad0: fCombatOptimalMaxRangeOffsetMultMax. One definition, two functions: its dynamic initializer 0x142a05ad0 and its atexit
// destructor 0x142b89990.
SettingT<GameSettingCollection> fCombatOptimalMaxRangeOffsetMultMax("fCombatOptimalMaxRangeOffsetMultMax", 0.25f);
}   // namespace ns_init_fCombatOptimalMaxRangeOffsetMultMax

// @f4 0x142a05b40
namespace ns_init_fCombatOptimalMaxRangeOffsetMultMid {
// src: PC_PDB_2019 0x142a05b40: fCombatOptimalMaxRangeOffsetMultMid. One definition, two functions: its dynamic initializer 0x142a05b40 and its atexit
// destructor 0x142b899d0.
SettingT<GameSettingCollection> fCombatOptimalMaxRangeOffsetMultMid("fCombatOptimalMaxRangeOffsetMultMid", 0.1f);
}   // namespace ns_init_fCombatOptimalMaxRangeOffsetMultMid

// @f4 0x142a05bb0
namespace ns_init_fCombatOptimalMaxRangeOffsetMultMin {
// src: PC_PDB_2019 0x142a05bb0: fCombatOptimalMaxRangeOffsetMultMin. One definition, two functions: its dynamic initializer 0x142a05bb0 and its atexit
// destructor 0x142b89a10.
SettingT<GameSettingCollection> fCombatOptimalMaxRangeOffsetMultMin("fCombatOptimalMaxRangeOffsetMultMin", 0.1f);
}   // namespace ns_init_fCombatOptimalMaxRangeOffsetMultMin

// @f4 0x142a05c20
namespace ns_init_fCombatOptimalMinRangeOffsetMin {
// src: PC_PDB_2019 0x142a05c20: fCombatOptimalMinRangeOffsetMin. One definition, two functions: its dynamic initializer 0x142a05c20 and its atexit
// destructor 0x142b89a50.
SettingT<GameSettingCollection> fCombatOptimalMinRangeOffsetMin("fCombatOptimalMinRangeOffsetMin", 128.0f);
}   // namespace ns_init_fCombatOptimalMinRangeOffsetMin

// @f4 0x142a05c90
namespace ns_init_fCombatOptimalMinRangeOffsetMultMax {
// src: PC_PDB_2019 0x142a05c90: fCombatOptimalMinRangeOffsetMultMax. One definition, two functions: its dynamic initializer 0x142a05c90 and its atexit
// destructor 0x142b89a90.
SettingT<GameSettingCollection> fCombatOptimalMinRangeOffsetMultMax("fCombatOptimalMinRangeOffsetMultMax", 0.1f);
}   // namespace ns_init_fCombatOptimalMinRangeOffsetMultMax

// @f4 0x142a05d00
namespace ns_init_fCombatOptimalMinRangeOffsetMultMid {
// src: PC_PDB_2019 0x142a05d00: fCombatOptimalMinRangeOffsetMultMid. One definition, two functions: its dynamic initializer 0x142a05d00 and its atexit
// destructor 0x142b89ad0.
SettingT<GameSettingCollection> fCombatOptimalMinRangeOffsetMultMid("fCombatOptimalMinRangeOffsetMultMid", 0.1f);
}   // namespace ns_init_fCombatOptimalMinRangeOffsetMultMid

// @f4 0x142a05d70
namespace ns_init_fCombatOptimalMinRangeOffsetMultMin {
// src: PC_PDB_2019 0x142a05d70: fCombatOptimalMinRangeOffsetMultMin. One definition, two functions: its dynamic initializer 0x142a05d70 and its atexit
// destructor 0x142b89b10.
SettingT<GameSettingCollection> fCombatOptimalMinRangeOffsetMultMin("fCombatOptimalMinRangeOffsetMultMin", 0.33f);
}   // namespace ns_init_fCombatOptimalMinRangeOffsetMultMin

// @f4 0x142a05de0
namespace ns_init_fCombatOptimalRangeMultMax {
// src: PC_PDB_2019 0x142a05de0: fCombatOptimalRangeMultMax. One definition, two functions: its dynamic initializer 0x142a05de0 and its atexit
// destructor 0x142b89b50.
SettingT<GameSettingCollection> fCombatOptimalRangeMultMax("fCombatOptimalRangeMultMax", 1.5f);
}   // namespace ns_init_fCombatOptimalRangeMultMax

// @f4 0x142a05e50
namespace ns_init_fCombatOptimalRangeMultMid {
// src: PC_PDB_2019 0x142a05e50: fCombatOptimalRangeMultMid. One definition, two functions: its dynamic initializer 0x142a05e50 and its atexit
// destructor 0x142b89b90.
SettingT<GameSettingCollection> fCombatOptimalRangeMultMid("fCombatOptimalRangeMultMid", 1.0f);
}   // namespace ns_init_fCombatOptimalRangeMultMid

// @f4 0x142a05ec0
namespace ns_init_fCombatOptimalRangeMultMin {
// src: PC_PDB_2019 0x142a05ec0: fCombatOptimalRangeMultMin. One definition, two functions: its dynamic initializer 0x142a05ec0 and its atexit
// destructor 0x142b89bd0.
SettingT<GameSettingCollection> fCombatOptimalRangeMultMin("fCombatOptimalRangeMultMin", 0.1f);
}   // namespace ns_init_fCombatOptimalRangeMultMin

// @f4 0x142a05f30
namespace ns_init_fCombatOptimalRangeTargetVisibilityMultMax {
// src: PC_PDB_2019 0x142a05f30: fCombatOptimalRangeTargetVisibilityMultMax. One definition, two functions: its dynamic initializer 0x142a05f30 and its atexit
// destructor 0x142b89c10.
SettingT<GameSettingCollection> fCombatOptimalRangeTargetVisibilityMultMax("fCombatOptimalRangeTargetVisibilityMultMax", 1.0f);
}   // namespace ns_init_fCombatOptimalRangeTargetVisibilityMultMax

// @f4 0x142a05fa0
namespace ns_init_fCombatOptimalRangeTargetVisibilityMultMin {
// src: PC_PDB_2019 0x142a05fa0: fCombatOptimalRangeTargetVisibilityMultMin. One definition, two functions: its dynamic initializer 0x142a05fa0 and its atexit
// destructor 0x142b89c50.
SettingT<GameSettingCollection> fCombatOptimalRangeTargetVisibilityMultMin("fCombatOptimalRangeTargetVisibilityMultMin", 0.33f);
}   // namespace ns_init_fCombatOptimalRangeTargetVisibilityMultMin

// @f4 0x142a06010
namespace ns_init_fCombatOptimalRangeTargetVisibilityThresholdMax {
// src: PC_PDB_2019 0x142a06010: fCombatOptimalRangeTargetVisibilityThresholdMax. One definition, two functions: its dynamic initializer 0x142a06010 and its atexit
// destructor 0x142b89c90.
SettingT<GameSettingCollection> fCombatOptimalRangeTargetVisibilityThresholdMax("fCombatOptimalRangeTargetVisibilityThresholdMax", 0.5f);
}   // namespace ns_init_fCombatOptimalRangeTargetVisibilityThresholdMax

// @f4 0x142a06080
namespace ns_init_fCombatOptimalRangeTargetVisibilityThresholdMin {
// src: PC_PDB_2019 0x142a06080: fCombatOptimalRangeTargetVisibilityThresholdMin. One definition, two functions: its dynamic initializer 0x142a06080 and its atexit
// destructor 0x142b89cd0.
SettingT<GameSettingCollection> fCombatOptimalRangeTargetVisibilityThresholdMin("fCombatOptimalRangeTargetVisibilityThresholdMin", 0.0f);
}   // namespace ns_init_fCombatOptimalRangeTargetVisibilityThresholdMin

// @f4 0x142a060f0
namespace ns_init_fCombatOrbitDistance {
// src: PC_PDB_2019 0x142a060f0: fCombatOrbitDistance. One definition, two functions: its dynamic initializer 0x142a060f0 and its atexit
// destructor 0x142b89d10.
SettingT<GameSettingCollection> fCombatOrbitDistance("fCombatOrbitDistance", 6000.0f);
}   // namespace ns_init_fCombatOrbitDistance

// @f4 0x142a06160
namespace ns_init_fCombatOrbitTimeMax {
// src: PC_PDB_2019 0x142a06160: fCombatOrbitTimeMax. One definition, two functions: its dynamic initializer 0x142a06160 and its atexit
// destructor 0x142b89d50.
SettingT<GameSettingCollection> fCombatOrbitTimeMax("fCombatOrbitTimeMax", 12.0f);
}   // namespace ns_init_fCombatOrbitTimeMax

// @f4 0x142a061d0
namespace ns_init_fCombatOrbitTimeMin {
// src: PC_PDB_2019 0x142a061d0: fCombatOrbitTimeMin. One definition, two functions: its dynamic initializer 0x142a061d0 and its atexit
// destructor 0x142b89d90.
SettingT<GameSettingCollection> fCombatOrbitTimeMin("fCombatOrbitTimeMin", 3.0f);
}   // namespace ns_init_fCombatOrbitTimeMin

// @f4 0x142a06240
namespace ns_init_fCombatParalyzeTacticalDuration {
// src: PC_PDB_2019 0x142a06240: fCombatParalyzeTacticalDuration. One definition, two functions: its dynamic initializer 0x142a06240 and its atexit
// destructor 0x142b89dd0.
SettingT<GameSettingCollection> fCombatParalyzeTacticalDuration("fCombatParalyzeTacticalDuration", 10.0f);
}   // namespace ns_init_fCombatParalyzeTacticalDuration

// @f4 0x142a062b0
namespace ns_init_fCombatParryChanceMax {
// src: PC_PDB_2019 0x142a062b0: fCombatParryChanceMax. One definition, two functions: its dynamic initializer 0x142a062b0 and its atexit
// destructor 0x142b89e10.
SettingT<GameSettingCollection> fCombatParryChanceMax("fCombatParryChanceMax", 1.0f);
}   // namespace ns_init_fCombatParryChanceMax

// @f4 0x142a06320
namespace ns_init_fCombatParryChanceMin {
// src: PC_PDB_2019 0x142a06320: fCombatParryChanceMin. One definition, two functions: its dynamic initializer 0x142a06320 and its atexit
// destructor 0x142b89e50.
SettingT<GameSettingCollection> fCombatParryChanceMin("fCombatParryChanceMin", 0.0f);
}   // namespace ns_init_fCombatParryChanceMin

// @f4 0x142a06390
namespace ns_init_fCombatPathingAccelerationMult {
// src: PC_PDB_2019 0x142a06390: fCombatPathingAccelerationMult. One definition, two functions: its dynamic initializer 0x142a06390 and its atexit
// destructor 0x142b89e90.
SettingT<GameSettingCollection> fCombatPathingAccelerationMult("fCombatPathingAccelerationMult", 2.0f);
}   // namespace ns_init_fCombatPathingAccelerationMult

// @f4 0x142a06400
namespace ns_init_fCombatPathingAddNodeMaxCost {
// src: PC_PDB_2019 0x142a06400: fCombatPathingAddNodeMaxCost. One definition, two functions: its dynamic initializer 0x142a06400 and its atexit
// destructor 0x142b89ed0.
SettingT<GameSettingCollection> fCombatPathingAddNodeMaxCost("fCombatPathingAddNodeMaxCost", 1073741800.0f);
}   // namespace ns_init_fCombatPathingAddNodeMaxCost

// @f4 0x142a06470
namespace ns_init_fCombatPathingCurvedPathSmoothingMult {
// src: PC_PDB_2019 0x142a06470: fCombatPathingCurvedPathSmoothingMult. One definition, two functions: its dynamic initializer 0x142a06470 and its atexit
// destructor 0x142b89f10.
SettingT<GameSettingCollection> fCombatPathingCurvedPathSmoothingMult("fCombatPathingCurvedPathSmoothingMult", 0.1f);
}   // namespace ns_init_fCombatPathingCurvedPathSmoothingMult

// @f4 0x142a064e0
namespace ns_init_fCombatPathingDecelerationMult {
// src: PC_PDB_2019 0x142a064e0: fCombatPathingDecelerationMult. One definition, two functions: its dynamic initializer 0x142a064e0 and its atexit
// destructor 0x142b89f50.
SettingT<GameSettingCollection> fCombatPathingDecelerationMult("fCombatPathingDecelerationMult", 2.0f);
}   // namespace ns_init_fCombatPathingDecelerationMult

// @f4 0x142a06550
namespace ns_init_fCombatPathingDefaultTargetHeight {
// src: PC_PDB_2019 0x142a06550: fCombatPathingDefaultTargetHeight. One definition, two functions: its dynamic initializer 0x142a06550 and its atexit
// destructor 0x142b89f90.
SettingT<GameSettingCollection> fCombatPathingDefaultTargetHeight("fCombatPathingDefaultTargetHeight", 32.0f);
}   // namespace ns_init_fCombatPathingDefaultTargetHeight

// @f4 0x142a065c0
namespace ns_init_fCombatPathingFindValidNavmeshLocationBuffer {
// src: PC_PDB_2019 0x142a065c0: fCombatPathingFindValidNavmeshLocationBuffer. One definition, two functions: its dynamic initializer 0x142a065c0 and its atexit
// destructor 0x142b89fd0.
SettingT<GameSettingCollection> fCombatPathingFindValidNavmeshLocationBuffer("fCombatPathingFindValidNavmeshLocationBuffer", 16.0f);
}   // namespace ns_init_fCombatPathingFindValidNavmeshLocationBuffer

// @f4 0x142a06630
namespace ns_init_fCombatPathingFindValidNavmeshLocationOffset {
// src: PC_PDB_2019 0x142a06630: fCombatPathingFindValidNavmeshLocationOffset. One definition, two functions: its dynamic initializer 0x142a06630 and its atexit
// destructor 0x142b8a010.
SettingT<GameSettingCollection> fCombatPathingFindValidNavmeshLocationOffset("fCombatPathingFindValidNavmeshLocationOffset", 0.01f);
}   // namespace ns_init_fCombatPathingFindValidNavmeshLocationOffset

// @f4 0x142a066a0
namespace ns_init_fCombatPathingFloatHeightOffset {
// src: PC_PDB_2019 0x142a066a0: fCombatPathingFloatHeightOffset. One definition, two functions: its dynamic initializer 0x142a066a0 and its atexit
// destructor 0x142b8a050.
SettingT<GameSettingCollection> fCombatPathingFloatHeightOffset("fCombatPathingFloatHeightOffset", 64.0f);
}   // namespace ns_init_fCombatPathingFloatHeightOffset

// @f4 0x142a06710
namespace ns_init_fCombatPathingGetPathDistanceThreshold {
// src: PC_PDB_2019 0x142a06710: fCombatPathingGetPathDistanceThreshold. One definition, two functions: its dynamic initializer 0x142a06710 and its atexit
// destructor 0x142b8a090.
SettingT<GameSettingCollection> fCombatPathingGetPathDistanceThreshold("fCombatPathingGetPathDistanceThreshold", 128.0f);
}   // namespace ns_init_fCombatPathingGetPathDistanceThreshold

// @f4 0x142a06780
namespace ns_init_fCombatPathingGoalRayCastPathDistance {
// src: PC_PDB_2019 0x142a06780: fCombatPathingGoalRayCastPathDistance. One definition, two functions: its dynamic initializer 0x142a06780 and its atexit
// destructor 0x142b8a0d0.
SettingT<GameSettingCollection> fCombatPathingGoalRayCastPathDistance("fCombatPathingGoalRayCastPathDistance", 512.0f);
}   // namespace ns_init_fCombatPathingGoalRayCastPathDistance

// @f4 0x142a067f0
namespace ns_init_fCombatPathingHeightOffsetMult {
// src: PC_PDB_2019 0x142a067f0: fCombatPathingHeightOffsetMult. One definition, two functions: its dynamic initializer 0x142a067f0 and its atexit
// destructor 0x142b8a110.
SettingT<GameSettingCollection> fCombatPathingHeightOffsetMult("fCombatPathingHeightOffsetMult", 3.0f);
}   // namespace ns_init_fCombatPathingHeightOffsetMult

// @f4 0x142a06860
namespace ns_init_fCombatPathingIncompletePathMinDistance {
// src: PC_PDB_2019 0x142a06860: fCombatPathingIncompletePathMinDistance. One definition, two functions: its dynamic initializer 0x142a06860 and its atexit
// destructor 0x142b8a150.
SettingT<GameSettingCollection> fCombatPathingIncompletePathMinDistance("fCombatPathingIncompletePathMinDistance", 64.0f);
}   // namespace ns_init_fCombatPathingIncompletePathMinDistance

// @f4 0x142a068d0
namespace ns_init_fCombatPathingInitialHeadingSpeedThreshold {
// src: PC_PDB_2019 0x142a068d0: fCombatPathingInitialHeadingSpeedThreshold. One definition, two functions: its dynamic initializer 0x142a068d0 and its atexit
// destructor 0x142b8a190.
SettingT<GameSettingCollection> fCombatPathingInitialHeadingSpeedThreshold("fCombatPathingInitialHeadingSpeedThreshold", 96.0f);
}   // namespace ns_init_fCombatPathingInitialHeadingSpeedThreshold

// @f4 0x142a06940
namespace ns_init_fCombatPathingLocationCenterOffsetMult {
// src: PC_PDB_2019 0x142a06940: fCombatPathingLocationCenterOffsetMult. One definition, two functions: its dynamic initializer 0x142a06940 and its atexit
// destructor 0x142b8a1d0.
SettingT<GameSettingCollection> fCombatPathingLocationCenterOffsetMult("fCombatPathingLocationCenterOffsetMult", 0.02f);
}   // namespace ns_init_fCombatPathingLocationCenterOffsetMult

// @f4 0x142a069b0
namespace ns_init_fCombatPathingNormalizedRotationSpeed {
// src: PC_PDB_2019 0x142a069b0: fCombatPathingNormalizedRotationSpeed. One definition, two functions: its dynamic initializer 0x142a069b0 and its atexit
// destructor 0x142b8a210.
SettingT<GameSettingCollection> fCombatPathingNormalizedRotationSpeed("fCombatPathingNormalizedRotationSpeed", 2.25f);
}   // namespace ns_init_fCombatPathingNormalizedRotationSpeed

// @f4 0x142a06a20
namespace ns_init_fCombatPathingObstacleAvoidNodeCost {
// src: PC_PDB_2019 0x142a06a20: fCombatPathingObstacleAvoidNodeCost. One definition, two functions: its dynamic initializer 0x142a06a20 and its atexit
// destructor 0x142b8a250.
SettingT<GameSettingCollection> fCombatPathingObstacleAvoidNodeCost("fCombatPathingObstacleAvoidNodeCost", 1.0f);
}   // namespace ns_init_fCombatPathingObstacleAvoidNodeCost

// @f4 0x142a06a90
namespace ns_init_fCombatPathingPreferredAreaCostMult {
// src: PC_PDB_2019 0x142a06a90: fCombatPathingPreferredAreaCostMult. One definition, two functions: its dynamic initializer 0x142a06a90 and its atexit
// destructor 0x142b8a290.
SettingT<GameSettingCollection> fCombatPathingPreferredAreaCostMult("fCombatPathingPreferredAreaCostMult", 0.5f);
}   // namespace ns_init_fCombatPathingPreferredAreaCostMult

// @f4 0x142a06b00
namespace ns_init_fCombatPathingPreferredAreaExitCost {
// src: PC_PDB_2019 0x142a06b00: fCombatPathingPreferredAreaExitCost. One definition, two functions: its dynamic initializer 0x142a06b00 and its atexit
// destructor 0x142b8a2d0.
SettingT<GameSettingCollection> fCombatPathingPreferredAreaExitCost("fCombatPathingPreferredAreaExitCost", 256.0f);
}   // namespace ns_init_fCombatPathingPreferredAreaExitCost

// @f4 0x142a06b70
namespace ns_init_fCombatPathingRefLocationUpdateDistance {
// src: PC_PDB_2019 0x142a06b70: fCombatPathingRefLocationUpdateDistance. One definition, two functions: its dynamic initializer 0x142a06b70 and its atexit
// destructor 0x142b8a310.
SettingT<GameSettingCollection> fCombatPathingRefLocationUpdateDistance("fCombatPathingRefLocationUpdateDistance", 32.0f);
}   // namespace ns_init_fCombatPathingRefLocationUpdateDistance

// @f4 0x142a06cc0
namespace ns_init_fCombatPathingRefLocationUpdateTimeMax {
// src: PC_PDB_2019 0x142a06cc0: fCombatPathingRefLocationUpdateTimeMax. One definition, two functions: its dynamic initializer 0x142a06cc0 and its atexit
// destructor 0x142b8a3d0.
SettingT<GameSettingCollection> fCombatPathingRefLocationUpdateTimeMax("fCombatPathingRefLocationUpdateTimeMax", 2.5f);
}   // namespace ns_init_fCombatPathingRefLocationUpdateTimeMax

// @f4 0x142a06da0
namespace ns_init_fCombatPathingRetryWaitTime {
// src: PC_PDB_2019 0x142a06da0: fCombatPathingRetryWaitTime. One definition, two functions: its dynamic initializer 0x142a06da0 and its atexit
// destructor 0x142b8a450.
SettingT<GameSettingCollection> fCombatPathingRetryWaitTime("fCombatPathingRetryWaitTime", 0.25f);
}   // namespace ns_init_fCombatPathingRetryWaitTime

// @f4 0x142a06e10
namespace ns_init_fCombatPathingRotationAccelerationMult {
// src: PC_PDB_2019 0x142a06e10: fCombatPathingRotationAccelerationMult. One definition, two functions: its dynamic initializer 0x142a06e10 and its atexit
// destructor 0x142b8a490.
SettingT<GameSettingCollection> fCombatPathingRotationAccelerationMult("fCombatPathingRotationAccelerationMult", 2.0f);
}   // namespace ns_init_fCombatPathingRotationAccelerationMult

// @f4 0x142a06ef0
namespace ns_init_fCombatPathingSpeedValueFastWalk {
// src: PC_PDB_2019 0x142a06ef0: fCombatPathingSpeedValueFastWalk. One definition, two functions: its dynamic initializer 0x142a06ef0 and its atexit
// destructor 0x142b8a510.
SettingT<GameSettingCollection> fCombatPathingSpeedValueFastWalk("fCombatPathingSpeedValueFastWalk", 1.167f);
}   // namespace ns_init_fCombatPathingSpeedValueFastWalk

// @f4 0x142a06f60
namespace ns_init_fCombatPathingSpeedValueJog {
// src: PC_PDB_2019 0x142a06f60: fCombatPathingSpeedValueJog. One definition, two functions: its dynamic initializer 0x142a06f60 and its atexit
// destructor 0x142b8a550.
SettingT<GameSettingCollection> fCombatPathingSpeedValueJog("fCombatPathingSpeedValueJog", 1.33f);
}   // namespace ns_init_fCombatPathingSpeedValueJog

// @f4 0x142a06fd0
namespace ns_init_fCombatPathingSpeedValueNone {
// src: PC_PDB_2019 0x142a06fd0: fCombatPathingSpeedValueNone. One definition, two functions: its dynamic initializer 0x142a06fd0 and its atexit
// destructor 0x142b8a590.
SettingT<GameSettingCollection> fCombatPathingSpeedValueNone("fCombatPathingSpeedValueNone", 0.0f);
}   // namespace ns_init_fCombatPathingSpeedValueNone

// @f4 0x142a07040
namespace ns_init_fCombatPathingSpeedValueRun {
// src: PC_PDB_2019 0x142a07040: fCombatPathingSpeedValueRun. One definition, two functions: its dynamic initializer 0x142a07040 and its atexit
// destructor 0x142b8a5d0.
SettingT<GameSettingCollection> fCombatPathingSpeedValueRun("fCombatPathingSpeedValueRun", 2.0f);
}   // namespace ns_init_fCombatPathingSpeedValueRun

// @f4 0x142a07200
namespace ns_init_fCombatPathingStopDecelerationMult {
// src: PC_PDB_2019 0x142a07200: fCombatPathingStopDecelerationMult. One definition, two functions: its dynamic initializer 0x142a07200 and its atexit
// destructor 0x142b8a6d0.
SettingT<GameSettingCollection> fCombatPathingStopDecelerationMult("fCombatPathingStopDecelerationMult", 4.0f);
}   // namespace ns_init_fCombatPathingStopDecelerationMult

// @f4 0x142a07270
namespace ns_init_fCombatPathingStopImmediateDecelerationMult {
// src: PC_PDB_2019 0x142a07270: fCombatPathingStopImmediateDecelerationMult. One definition, two functions: its dynamic initializer 0x142a07270 and its atexit
// destructor 0x142b8a710.
SettingT<GameSettingCollection> fCombatPathingStopImmediateDecelerationMult("fCombatPathingStopImmediateDecelerationMult", 100000.0f);
}   // namespace ns_init_fCombatPathingStopImmediateDecelerationMult

// @f4 0x142a072e0
namespace ns_init_fCombatPathingStraightPathCheckDistance {
// src: PC_PDB_2019 0x142a072e0: fCombatPathingStraightPathCheckDistance. One definition, two functions: its dynamic initializer 0x142a072e0 and its atexit
// destructor 0x142b8a750.
SettingT<GameSettingCollection> fCombatPathingStraightPathCheckDistance("fCombatPathingStraightPathCheckDistance", 384.0f);
}   // namespace ns_init_fCombatPathingStraightPathCheckDistance

// @f4 0x142a073c0
namespace ns_init_fCombatPathingStraightPathRadiusMin {
// src: PC_PDB_2019 0x142a073c0: fCombatPathingStraightPathRadiusMin. One definition, two functions: its dynamic initializer 0x142a073c0 and its atexit
// destructor 0x142b8a7d0.
SettingT<GameSettingCollection> fCombatPathingStraightPathRadiusMin("fCombatPathingStraightPathRadiusMin", 8.0f);
}   // namespace ns_init_fCombatPathingStraightPathRadiusMin

// @f4 0x142a07430
namespace ns_init_fCombatPathingStraightPathSideEndOffsetMult {
// src: PC_PDB_2019 0x142a07430: fCombatPathingStraightPathSideEndOffsetMult. One definition, two functions: its dynamic initializer 0x142a07430 and its atexit
// destructor 0x142b8a810.
SettingT<GameSettingCollection> fCombatPathingStraightPathSideEndOffsetMult("fCombatPathingStraightPathSideEndOffsetMult", 1.0f);
}   // namespace ns_init_fCombatPathingStraightPathSideEndOffsetMult

// @f4 0x142a074a0
namespace ns_init_fCombatPathingStraightPathSideStartOffsetMult {
// src: PC_PDB_2019 0x142a074a0: fCombatPathingStraightPathSideStartOffsetMult. One definition, two functions: its dynamic initializer 0x142a074a0 and its atexit
// destructor 0x142b8a850.
SettingT<GameSettingCollection> fCombatPathingStraightPathSideStartOffsetMult("fCombatPathingStraightPathSideStartOffsetMult", 1.0f);
}   // namespace ns_init_fCombatPathingStraightPathSideStartOffsetMult

// @f4 0x142a07510
namespace ns_init_fCombatPathingStraightRayCastPathDistance {
// src: PC_PDB_2019 0x142a07510: fCombatPathingStraightRayCastPathDistance. One definition, two functions: its dynamic initializer 0x142a07510 and its atexit
// destructor 0x142b8a890.
SettingT<GameSettingCollection> fCombatPathingStraightRayCastPathDistance("fCombatPathingStraightRayCastPathDistance", 1024.0f);
}   // namespace ns_init_fCombatPathingStraightRayCastPathDistance

// @f4 0x142a07580
namespace ns_init_fCombatPathingTeleportNodeHeightOffset {
// src: PC_PDB_2019 0x142a07580: fCombatPathingTeleportNodeHeightOffset. One definition, two functions: its dynamic initializer 0x142a07580 and its atexit
// destructor 0x142b8a8d0.
SettingT<GameSettingCollection> fCombatPathingTeleportNodeHeightOffset("fCombatPathingTeleportNodeHeightOffset", -1024.0f);
}   // namespace ns_init_fCombatPathingTeleportNodeHeightOffset

// @f4 0x142a075f0
namespace ns_init_fCombatPathingTunnelControllerUpdateTime {
// src: PC_PDB_2019 0x142a075f0: fCombatPathingTunnelControllerUpdateTime. One definition, two functions: its dynamic initializer 0x142a075f0 and its atexit
// destructor 0x142b8a910.
SettingT<GameSettingCollection> fCombatPathingTunnelControllerUpdateTime("fCombatPathingTunnelControllerUpdateTime", 0.1f);
}   // namespace ns_init_fCombatPathingTunnelControllerUpdateTime

// @f4 0x142a07660
namespace ns_init_fCombatPathingTunnelExitSearchCost {
// src: PC_PDB_2019 0x142a07660: fCombatPathingTunnelExitSearchCost. One definition, two functions: its dynamic initializer 0x142a07660 and its atexit
// destructor 0x142b8a950.
SettingT<GameSettingCollection> fCombatPathingTunnelExitSearchCost("fCombatPathingTunnelExitSearchCost", 0.0f);
}   // namespace ns_init_fCombatPathingTunnelExitSearchCost

// @f4 0x142a076d0
namespace ns_init_fCombatPathingTunnelHavokSearchDistance {
// src: PC_PDB_2019 0x142a076d0: fCombatPathingTunnelHavokSearchDistance. One definition, two functions: its dynamic initializer 0x142a076d0 and its atexit
// destructor 0x142b8a990.
SettingT<GameSettingCollection> fCombatPathingTunnelHavokSearchDistance("fCombatPathingTunnelHavokSearchDistance", 2048.0f);
}   // namespace ns_init_fCombatPathingTunnelHavokSearchDistance

// @f4 0x142a07740
namespace ns_init_fCombatPathingTunnelMaximumTime {
// src: PC_PDB_2019 0x142a07740: fCombatPathingTunnelMaximumTime. One definition, two functions: its dynamic initializer 0x142a07740 and its atexit
// destructor 0x142b8a9d0.
SettingT<GameSettingCollection> fCombatPathingTunnelMaximumTime("fCombatPathingTunnelMaximumTime", 7.5f);
}   // namespace ns_init_fCombatPathingTunnelMaximumTime

// @f4 0x142a077b0
namespace ns_init_fCombatPathingTunnelRestrictTime {
// src: PC_PDB_2019 0x142a077b0: fCombatPathingTunnelRestrictTime. One definition, two functions: its dynamic initializer 0x142a077b0 and its atexit
// destructor 0x142b8aa10.
SettingT<GameSettingCollection> fCombatPathingTunnelRestrictTime("fCombatPathingTunnelRestrictTime", 5.0f);
}   // namespace ns_init_fCombatPathingTunnelRestrictTime

// @f4 0x142a07820
namespace ns_init_fCombatPathingTunnelRestrictedSearchCost {
// src: PC_PDB_2019 0x142a07820: fCombatPathingTunnelRestrictedSearchCost. One definition, two functions: its dynamic initializer 0x142a07820 and its atexit
// destructor 0x142b8aa50.
SettingT<GameSettingCollection> fCombatPathingTunnelRestrictedSearchCost("fCombatPathingTunnelRestrictedSearchCost", 1536.0f);
}   // namespace ns_init_fCombatPathingTunnelRestrictedSearchCost

// @f4 0x142a07890
namespace ns_init_fCombatPathingTunnelSearchCostDistanceMax {
// src: PC_PDB_2019 0x142a07890: fCombatPathingTunnelSearchCostDistanceMax. One definition, two functions: its dynamic initializer 0x142a07890 and its atexit
// destructor 0x142b8aa90.
SettingT<GameSettingCollection> fCombatPathingTunnelSearchCostDistanceMax("fCombatPathingTunnelSearchCostDistanceMax", 768.0f);
}   // namespace ns_init_fCombatPathingTunnelSearchCostDistanceMax

// @f4 0x142a07900
namespace ns_init_fCombatPathingTunnelSearchCostDistanceMin {
// src: PC_PDB_2019 0x142a07900: fCombatPathingTunnelSearchCostDistanceMin. One definition, two functions: its dynamic initializer 0x142a07900 and its atexit
// destructor 0x142b8aad0.
SettingT<GameSettingCollection> fCombatPathingTunnelSearchCostDistanceMin("fCombatPathingTunnelSearchCostDistanceMin", 256.0f);
}   // namespace ns_init_fCombatPathingTunnelSearchCostDistanceMin

// @f4 0x142a07970
namespace ns_init_fCombatPathingTunnelSearchCostMax {
// src: PC_PDB_2019 0x142a07970: fCombatPathingTunnelSearchCostMax. One definition, two functions: its dynamic initializer 0x142a07970 and its atexit
// destructor 0x142b8ab10.
SettingT<GameSettingCollection> fCombatPathingTunnelSearchCostMax("fCombatPathingTunnelSearchCostMax", 1024.0f);
}   // namespace ns_init_fCombatPathingTunnelSearchCostMax

// @f4 0x142a079e0
namespace ns_init_fCombatPathingTunnelSearchCostMin {
// src: PC_PDB_2019 0x142a079e0: fCombatPathingTunnelSearchCostMin. One definition, two functions: its dynamic initializer 0x142a079e0 and its atexit
// destructor 0x142b8ab50.
SettingT<GameSettingCollection> fCombatPathingTunnelSearchCostMin("fCombatPathingTunnelSearchCostMin", 384.0f);
}   // namespace ns_init_fCombatPathingTunnelSearchCostMin

// @f4 0x142a07a50
namespace ns_init_fCombatPathingTunnelSearchCurvedPathDistanceMin {
// src: PC_PDB_2019 0x142a07a50: fCombatPathingTunnelSearchCurvedPathDistanceMin. One definition, two functions: its dynamic initializer 0x142a07a50 and its atexit
// destructor 0x142b8ab90.
SettingT<GameSettingCollection> fCombatPathingTunnelSearchCurvedPathDistanceMin("fCombatPathingTunnelSearchCurvedPathDistanceMin", 512.0f);
}   // namespace ns_init_fCombatPathingTunnelSearchCurvedPathDistanceMin

// @f4 0x142a07ac0
namespace ns_init_fCombatPathingTunnelSpeed {
// src: PC_PDB_2019 0x142a07ac0: fCombatPathingTunnelSpeed. One definition, two functions: its dynamic initializer 0x142a07ac0 and its atexit
// destructor 0x142b8abd0.
SettingT<GameSettingCollection> fCombatPathingTunnelSpeed("fCombatPathingTunnelSpeed", 768.0f);
}   // namespace ns_init_fCombatPathingTunnelSpeed

// @f4 0x142a07b30
namespace ns_init_fCombatPathingTunnelTimeMax {
// src: PC_PDB_2019 0x142a07b30: fCombatPathingTunnelTimeMax. One definition, two functions: its dynamic initializer 0x142a07b30 and its atexit
// destructor 0x142b8ac10.
SettingT<GameSettingCollection> fCombatPathingTunnelTimeMax("fCombatPathingTunnelTimeMax", 2.0f);
}   // namespace ns_init_fCombatPathingTunnelTimeMax

// @f4 0x142a07ba0
namespace ns_init_fCombatPathingTunnelTimeMin {
// src: PC_PDB_2019 0x142a07ba0: fCombatPathingTunnelTimeMin. One definition, two functions: its dynamic initializer 0x142a07ba0 and its atexit
// destructor 0x142b8ac50.
SettingT<GameSettingCollection> fCombatPathingTunnelTimeMin("fCombatPathingTunnelTimeMin", 0.5f);
}   // namespace ns_init_fCombatPathingTunnelTimeMin

// @f4 0x142a07c10
namespace ns_init_fCombatPathingUpdatePathCostMult {
// src: PC_PDB_2019 0x142a07c10: fCombatPathingUpdatePathCostMult. One definition, two functions: its dynamic initializer 0x142a07c10 and its atexit
// destructor 0x142b8ac90.
SettingT<GameSettingCollection> fCombatPathingUpdatePathCostMult("fCombatPathingUpdatePathCostMult", 0.67f);
}   // namespace ns_init_fCombatPathingUpdatePathCostMult

// @f4 0x142a07c80
namespace ns_init_fCombatPerchAttackChanceMax {
// src: PC_PDB_2019 0x142a07c80: fCombatPerchAttackChanceMax. One definition, two functions: its dynamic initializer 0x142a07c80 and its atexit
// destructor 0x142b8acd0.
SettingT<GameSettingCollection> fCombatPerchAttackChanceMax("fCombatPerchAttackChanceMax", 1.0f);
}   // namespace ns_init_fCombatPerchAttackChanceMax

// @f4 0x142a07cf0
namespace ns_init_fCombatPerchAttackChanceMin {
// src: PC_PDB_2019 0x142a07cf0: fCombatPerchAttackChanceMin. One definition, two functions: its dynamic initializer 0x142a07cf0 and its atexit
// destructor 0x142b8ad10.
SettingT<GameSettingCollection> fCombatPerchAttackChanceMin("fCombatPerchAttackChanceMin", 0.0f);
}   // namespace ns_init_fCombatPerchAttackChanceMin

// @f4 0x142a07d60
namespace ns_init_fCombatPerchAttackTimeMax {
// src: PC_PDB_2019 0x142a07d60: fCombatPerchAttackTimeMax. One definition, two functions: its dynamic initializer 0x142a07d60 and its atexit
// destructor 0x142b8ad50.
SettingT<GameSettingCollection> fCombatPerchAttackTimeMax("fCombatPerchAttackTimeMax", 15.0f);
}   // namespace ns_init_fCombatPerchAttackTimeMax

// @f4 0x142a07dd0
namespace ns_init_fCombatPerchAttackTimeMin {
// src: PC_PDB_2019 0x142a07dd0: fCombatPerchAttackTimeMin. One definition, two functions: its dynamic initializer 0x142a07dd0 and its atexit
// destructor 0x142b8ad90.
SettingT<GameSettingCollection> fCombatPerchAttackTimeMin("fCombatPerchAttackTimeMin", 7.5f);
}   // namespace ns_init_fCombatPerchAttackTimeMin

// @f4 0x142a07e40
namespace ns_init_fCombatPerchMaxTargetAngle {
// src: PC_PDB_2019 0x142a07e40: fCombatPerchMaxTargetAngle. One definition, two functions: its dynamic initializer 0x142a07e40 and its atexit
// destructor 0x142b8add0.
SettingT<GameSettingCollection> fCombatPerchMaxTargetAngle("fCombatPerchMaxTargetAngle", 75.0f);
}   // namespace ns_init_fCombatPerchMaxTargetAngle

// @f4 0x142a07f20
namespace ns_init_fCombatPositionLOFMinimumRange {
// src: PC_PDB_2019 0x142a07f20: fCombatPositionLOFMinimumRange. One definition, two functions: its dynamic initializer 0x142a07f20 and its atexit
// destructor 0x142b8ae50.
SettingT<GameSettingCollection> fCombatPositionLOFMinimumRange("fCombatPositionLOFMinimumRange", 384.0f);
}   // namespace ns_init_fCombatPositionLOFMinimumRange

// @f4 0x142a07f90
namespace ns_init_fCombatPositionRadiusBuffer {
// src: PC_PDB_2019 0x142a07f90: fCombatPositionRadiusBuffer. One definition, two functions: its dynamic initializer 0x142a07f90 and its atexit
// destructor 0x142b8ae90.
SettingT<GameSettingCollection> fCombatPositionRadiusBuffer("fCombatPositionRadiusBuffer", 8.0f);
}   // namespace ns_init_fCombatPositionRadiusBuffer

// @f4 0x142a08000
namespace ns_init_fCombatProjectileGrenadeMaxRangeMult {
// src: PC_PDB_2019 0x142a08000: fCombatProjectileGrenadeMaxRangeMult. One definition, two functions: its dynamic initializer 0x142a08000 and its atexit
// destructor 0x142b8aed0.
SettingT<GameSettingCollection> fCombatProjectileGrenadeMaxRangeMult("fCombatProjectileGrenadeMaxRangeMult", 1.0f);
}   // namespace ns_init_fCombatProjectileGrenadeMaxRangeMult

// @f4 0x142a08070
namespace ns_init_fCombatProjectileMaxRangeMult {
// src: PC_PDB_2019 0x142a08070: fCombatProjectileMaxRangeMult. One definition, two functions: its dynamic initializer 0x142a08070 and its atexit
// destructor 0x142b8af10.
SettingT<GameSettingCollection> fCombatProjectileMaxRangeMult("fCombatProjectileMaxRangeMult", 0.9f);
}   // namespace ns_init_fCombatProjectileMaxRangeMult

// @f4 0x142a080e0
namespace ns_init_fCombatQuestActorOffNavmeshTimeThreshold {
// src: PC_PDB_2019 0x142a080e0: fCombatQuestActorOffNavmeshTimeThreshold. One definition, two functions: its dynamic initializer 0x142a080e0 and its atexit
// destructor 0x142b8af50.
SettingT<GameSettingCollection> fCombatQuestActorOffNavmeshTimeThreshold("fCombatQuestActorOffNavmeshTimeThreshold", 10.0f);
}   // namespace ns_init_fCombatQuestActorOffNavmeshTimeThreshold

// @f4 0x142a08150
namespace ns_init_fCombatRangeSize {
// src: PC_PDB_2019 0x142a08150: fCombatRangeSize. One definition, two functions: its dynamic initializer 0x142a08150 and its atexit
// destructor 0x142b8af90.
SettingT<GameSettingCollection> fCombatRangeSize("fCombatRangeSize", 256.0f);
}   // namespace ns_init_fCombatRangeSize

// @f4 0x142a081c0
namespace ns_init_fCombatRangedBowAimVariance {
// src: PC_PDB_2019 0x142a081c0: fCombatRangedBowAimVariance. One definition, two functions: its dynamic initializer 0x142a081c0 and its atexit
// destructor 0x142b8afd0.
SettingT<GameSettingCollection> fCombatRangedBowAimVariance("fCombatRangedBowAimVariance", 0.9f);
}   // namespace ns_init_fCombatRangedBowAimVariance

// @f4 0x142a082a0
namespace ns_init_fCombatRangedBowAttackChanceLastAttackBonusTime {
// src: PC_PDB_2019 0x142a082a0: fCombatRangedBowAttackChanceLastAttackBonusTime. One definition, two functions: its dynamic initializer 0x142a082a0 and its atexit
// destructor 0x142b8b050.
SettingT<GameSettingCollection> fCombatRangedBowAttackChanceLastAttackBonusTime("fCombatRangedBowAttackChanceLastAttackBonusTime", 10.0f);
}   // namespace ns_init_fCombatRangedBowAttackChanceLastAttackBonusTime

// @f4 0x142a08310
namespace ns_init_fCombatRangedBowAttackChanceMax {
// src: PC_PDB_2019 0x142a08310: fCombatRangedBowAttackChanceMax. One definition, two functions: its dynamic initializer 0x142a08310 and its atexit
// destructor 0x142b8b090.
SettingT<GameSettingCollection> fCombatRangedBowAttackChanceMax("fCombatRangedBowAttackChanceMax", 1.0f);
}   // namespace ns_init_fCombatRangedBowAttackChanceMax

// @f4 0x142a08380
namespace ns_init_fCombatRangedBowAttackChanceMin {
// src: PC_PDB_2019 0x142a08380: fCombatRangedBowAttackChanceMin. One definition, two functions: its dynamic initializer 0x142a08380 and its atexit
// destructor 0x142b8b0d0.
SettingT<GameSettingCollection> fCombatRangedBowAttackChanceMin("fCombatRangedBowAttackChanceMin", 0.05f);
}   // namespace ns_init_fCombatRangedBowAttackChanceMin

// @f4 0x142a083f0
namespace ns_init_fCombatRangedBowAttackHoldTimeAbsoluteMin {
// src: PC_PDB_2019 0x142a083f0: fCombatRangedBowAttackHoldTimeAbsoluteMin. One definition, two functions: its dynamic initializer 0x142a083f0 and its atexit
// destructor 0x142b8b110.
SettingT<GameSettingCollection> fCombatRangedBowAttackHoldTimeAbsoluteMin("fCombatRangedBowAttackHoldTimeAbsoluteMin", 0.1f);
}   // namespace ns_init_fCombatRangedBowAttackHoldTimeAbsoluteMin

// @f4 0x142a08460
namespace ns_init_fCombatRangedBowAttackHoldTimeMax {
// src: PC_PDB_2019 0x142a08460: fCombatRangedBowAttackHoldTimeMax. One definition, two functions: its dynamic initializer 0x142a08460 and its atexit
// destructor 0x142b8b150.
SettingT<GameSettingCollection> fCombatRangedBowAttackHoldTimeMax("fCombatRangedBowAttackHoldTimeMax", 1.5f);
}   // namespace ns_init_fCombatRangedBowAttackHoldTimeMax

// @f4 0x142a084d0
namespace ns_init_fCombatRangedBowAttackHoldTimeMin {
// src: PC_PDB_2019 0x142a084d0: fCombatRangedBowAttackHoldTimeMin. One definition, two functions: its dynamic initializer 0x142a084d0 and its atexit
// destructor 0x142b8b190.
SettingT<GameSettingCollection> fCombatRangedBowAttackHoldTimeMin("fCombatRangedBowAttackHoldTimeMin", 0.25f);
}   // namespace ns_init_fCombatRangedBowAttackHoldTimeMin

// @f4 0x142a085b0
namespace ns_init_fCombatRangedBowAttackMaximumHoldTime {
// src: PC_PDB_2019 0x142a085b0: fCombatRangedBowAttackMaximumHoldTime. One definition, two functions: its dynamic initializer 0x142a085b0 and its atexit
// destructor 0x142b8b210.
SettingT<GameSettingCollection> fCombatRangedBowAttackMaximumHoldTime("fCombatRangedBowAttackMaximumHoldTime", 10.0f);
}   // namespace ns_init_fCombatRangedBowAttackMaximumHoldTime

// @f4 0x142a08620
namespace ns_init_fCombatRangedBowProjectileFiringArc {
// src: PC_PDB_2019 0x142a08620: fCombatRangedBowProjectileFiringArc. One definition, two functions: its dynamic initializer 0x142a08620 and its atexit
// destructor 0x142b8b250.
SettingT<GameSettingCollection> fCombatRangedBowProjectileFiringArc("fCombatRangedBowProjectileFiringArc", 30.0f);
}   // namespace ns_init_fCombatRangedBowProjectileFiringArc

// @f4 0x142a08690
namespace ns_init_fCombatRangedDistance {
// src: PC_PDB_2019 0x142a08690: fCombatRangedDistance. One definition, two functions: its dynamic initializer 0x142a08690 and its atexit
// destructor 0x142b8b290.
SettingT<GameSettingCollection> fCombatRangedDistance("fCombatRangedDistance", 1024.0f);
}   // namespace ns_init_fCombatRangedDistance

// @f4 0x142a08770
namespace ns_init_fCombatRangedGrenadeFlushTargetDelay {
// src: PC_PDB_2019 0x142a08770: fCombatRangedGrenadeFlushTargetDelay. One definition, two functions: its dynamic initializer 0x142a08770 and its atexit
// destructor 0x142b8b310.
SettingT<GameSettingCollection> fCombatRangedGrenadeFlushTargetDelay("fCombatRangedGrenadeFlushTargetDelay", 15.0f);
}   // namespace ns_init_fCombatRangedGrenadeFlushTargetDelay

// @f4 0x142a087e0
namespace ns_init_fCombatRangedGrenadeFlushTargetGroupDelay {
// src: PC_PDB_2019 0x142a087e0: fCombatRangedGrenadeFlushTargetGroupDelay. One definition, two functions: its dynamic initializer 0x142a087e0 and its atexit
// destructor 0x142b8b350.
SettingT<GameSettingCollection> fCombatRangedGrenadeFlushTargetGroupDelay("fCombatRangedGrenadeFlushTargetGroupDelay", 5.0f);
}   // namespace ns_init_fCombatRangedGrenadeFlushTargetGroupDelay

// @f4 0x142a08850
namespace ns_init_fCombatRangedGrenadeFlushTargetLastSeenTime {
// src: PC_PDB_2019 0x142a08850: fCombatRangedGrenadeFlushTargetLastSeenTime. One definition, two functions: its dynamic initializer 0x142a08850 and its atexit
// destructor 0x142b8b390.
SettingT<GameSettingCollection> fCombatRangedGrenadeFlushTargetLastSeenTime("fCombatRangedGrenadeFlushTargetLastSeenTime", 5.0f);
}   // namespace ns_init_fCombatRangedGrenadeFlushTargetLastSeenTime

// @f4 0x142a088c0
namespace ns_init_fCombatRangedGrenadeProjectileDelay {
// src: PC_PDB_2019 0x142a088c0: fCombatRangedGrenadeProjectileDelay. One definition, two functions: its dynamic initializer 0x142a088c0 and its atexit
// destructor 0x142b8b3d0.
SettingT<GameSettingCollection> fCombatRangedGrenadeProjectileDelay("fCombatRangedGrenadeProjectileDelay", 0.5f);
}   // namespace ns_init_fCombatRangedGrenadeProjectileDelay

// @f4 0x142a08930
namespace ns_init_fCombatRangedGrenadeProjectileFiringArc {
// src: PC_PDB_2019 0x142a08930: fCombatRangedGrenadeProjectileFiringArc. One definition, two functions: its dynamic initializer 0x142a08930 and its atexit
// destructor 0x142b8b410.
SettingT<GameSettingCollection> fCombatRangedGrenadeProjectileFiringArc("fCombatRangedGrenadeProjectileFiringArc", 30.0f);
}   // namespace ns_init_fCombatRangedGrenadeProjectileFiringArc

// @f4 0x142a089a0
namespace ns_init_fCombatRangedGrenadeSuppressChance {
// src: PC_PDB_2019 0x142a089a0: fCombatRangedGrenadeSuppressChance. One definition, two functions: its dynamic initializer 0x142a089a0 and its atexit
// destructor 0x142b8b450.
SettingT<GameSettingCollection> fCombatRangedGrenadeSuppressChance("fCombatRangedGrenadeSuppressChance", 0.75f);
}   // namespace ns_init_fCombatRangedGrenadeSuppressChance

// @f4 0x142a08a10
namespace ns_init_fCombatRangedGrenadeSuppressChanceSelf {
// src: PC_PDB_2019 0x142a08a10: fCombatRangedGrenadeSuppressChanceSelf. One definition, two functions: its dynamic initializer 0x142a08a10 and its atexit
// destructor 0x142b8b490.
SettingT<GameSettingCollection> fCombatRangedGrenadeSuppressChanceSelf("fCombatRangedGrenadeSuppressChanceSelf", 0.5f);
}   // namespace ns_init_fCombatRangedGrenadeSuppressChanceSelf

// @f4 0x142a08a80
namespace ns_init_fCombatRangedGrenadeSuppressScoreMult {
// src: PC_PDB_2019 0x142a08a80: fCombatRangedGrenadeSuppressScoreMult. One definition, two functions: its dynamic initializer 0x142a08a80 and its atexit
// destructor 0x142b8b4d0.
SettingT<GameSettingCollection> fCombatRangedGrenadeSuppressScoreMult("fCombatRangedGrenadeSuppressScoreMult", 0.25f);
}   // namespace ns_init_fCombatRangedGrenadeSuppressScoreMult

// @f4 0x142a08af0
namespace ns_init_fCombatRangedGrenadeThrowAtGroupMinExplosionRadius {
// src: PC_PDB_2019 0x142a08af0: fCombatRangedGrenadeThrowAtGroupMinExplosionRadius. One definition, two functions: its dynamic initializer 0x142a08af0 and its atexit
// destructor 0x142b8b510.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowAtGroupMinExplosionRadius("fCombatRangedGrenadeThrowAtGroupMinExplosionRadius", 192.0f);
}   // namespace ns_init_fCombatRangedGrenadeThrowAtGroupMinExplosionRadius

// @f4 0x142a08b60
namespace ns_init_fCombatRangedGrenadeThrowChanceMax {
// src: PC_PDB_2019 0x142a08b60: fCombatRangedGrenadeThrowChanceMax. One definition, two functions: its dynamic initializer 0x142a08b60 and its atexit
// destructor 0x142b8b550.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMax("fCombatRangedGrenadeThrowChanceMax", 0.05f);
}   // namespace ns_init_fCombatRangedGrenadeThrowChanceMax

// @f4 0x142a08bd0
namespace ns_init_fCombatRangedGrenadeThrowChanceMin {
// src: PC_PDB_2019 0x142a08bd0: fCombatRangedGrenadeThrowChanceMin. One definition, two functions: its dynamic initializer 0x142a08bd0 and its atexit
// destructor 0x142b8b590.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMin("fCombatRangedGrenadeThrowChanceMin", 0.0f);
}   // namespace ns_init_fCombatRangedGrenadeThrowChanceMin

// @f4 0x142a08c40
namespace ns_init_fCombatRangedGrenadeThrowChanceMultCover {
// src: PC_PDB_2019 0x142a08c40: fCombatRangedGrenadeThrowChanceMultCover. One definition, two functions: its dynamic initializer 0x142a08c40 and its atexit
// destructor 0x142b8b5d0.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultCover("fCombatRangedGrenadeThrowChanceMultCover", 0.5f);
}   // namespace ns_init_fCombatRangedGrenadeThrowChanceMultCover

// @f4 0x142a08cb0
namespace ns_init_fCombatRangedGrenadeThrowChanceMultInitial {
// src: PC_PDB_2019 0x142a08cb0: fCombatRangedGrenadeThrowChanceMultInitial. One definition, two functions: its dynamic initializer 0x142a08cb0 and its atexit
// destructor 0x142b8b610.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultInitial("fCombatRangedGrenadeThrowChanceMultInitial", 2.0f);
}   // namespace ns_init_fCombatRangedGrenadeThrowChanceMultInitial

// @f4 0x142a08d20
namespace ns_init_fCombatRangedGrenadeThrowChanceMultLimited {
// src: PC_PDB_2019 0x142a08d20: fCombatRangedGrenadeThrowChanceMultLimited. One definition, two functions: its dynamic initializer 0x142a08d20 and its atexit
// destructor 0x142b8b650.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultLimited("fCombatRangedGrenadeThrowChanceMultLimited", 0.25f);
}   // namespace ns_init_fCombatRangedGrenadeThrowChanceMultLimited

// @f4 0x142a08d90
namespace ns_init_fCombatRangedGrenadeThrowChanceMultMax {
// src: PC_PDB_2019 0x142a08d90: fCombatRangedGrenadeThrowChanceMultMax. One definition, two functions: its dynamic initializer 0x142a08d90 and its atexit
// destructor 0x142b8b690.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultMax("fCombatRangedGrenadeThrowChanceMultMax", 10.0f);
}   // namespace ns_init_fCombatRangedGrenadeThrowChanceMultMax

// @f4 0x142a08e00
namespace ns_init_fCombatRangedGrenadeThrowChanceMultMin {
// src: PC_PDB_2019 0x142a08e00: fCombatRangedGrenadeThrowChanceMultMin. One definition, two functions: its dynamic initializer 0x142a08e00 and its atexit
// destructor 0x142b8b6d0.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultMin("fCombatRangedGrenadeThrowChanceMultMin", 1.0f);
}   // namespace ns_init_fCombatRangedGrenadeThrowChanceMultMin

// @f4 0x142a08e70
namespace ns_init_fCombatRangedGrenadeThrowChanceMultSuppressing {
// src: PC_PDB_2019 0x142a08e70: fCombatRangedGrenadeThrowChanceMultSuppressing. One definition, two functions: its dynamic initializer 0x142a08e70 and its atexit
// destructor 0x142b8b710.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultSuppressing("fCombatRangedGrenadeThrowChanceMultSuppressing", 10.0f);
}   // namespace ns_init_fCombatRangedGrenadeThrowChanceMultSuppressing

// @f4 0x142a08ee0
namespace ns_init_fCombatRangedGrenadeThrowChanceMultTimeMax {
// src: PC_PDB_2019 0x142a08ee0: fCombatRangedGrenadeThrowChanceMultTimeMax. One definition, two functions: its dynamic initializer 0x142a08ee0 and its atexit
// destructor 0x142b8b750.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultTimeMax("fCombatRangedGrenadeThrowChanceMultTimeMax", 30.0f);
}   // namespace ns_init_fCombatRangedGrenadeThrowChanceMultTimeMax

// @f4 0x142a08fc0
namespace ns_init_fCombatRangedGrenadeThrowDelay {
// src: PC_PDB_2019 0x142a08fc0: fCombatRangedGrenadeThrowDelay. One definition, two functions: its dynamic initializer 0x142a08fc0 and its atexit
// destructor 0x142b8b7d0.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowDelay("fCombatRangedGrenadeThrowDelay", 7.5f);
}   // namespace ns_init_fCombatRangedGrenadeThrowDelay

// @f4 0x142a090a0
namespace ns_init_fCombatRangedGrenadeThrowMinimumRange {
// src: PC_PDB_2019 0x142a090a0: fCombatRangedGrenadeThrowMinimumRange. One definition, two functions: its dynamic initializer 0x142a090a0 and its atexit
// destructor 0x142b8b850.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowMinimumRange("fCombatRangedGrenadeThrowMinimumRange", 512.0f);
}   // namespace ns_init_fCombatRangedGrenadeThrowMinimumRange

// @f4 0x142a09180
namespace ns_init_fCombatRangedGunAccuracyExplosionRadiusMult {
// src: PC_PDB_2019 0x142a09180: fCombatRangedGunAccuracyExplosionRadiusMult. One definition, two functions: its dynamic initializer 0x142a09180 and its atexit
// destructor 0x142b8b8d0.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyExplosionRadiusMult("fCombatRangedGunAccuracyExplosionRadiusMult", 0.5f);
}   // namespace ns_init_fCombatRangedGunAccuracyExplosionRadiusMult

// @f4 0x142a091f0
namespace ns_init_fCombatRangedGunAccuracyMinAccuracy {
// src: PC_PDB_2019 0x142a091f0: fCombatRangedGunAccuracyMinAccuracy. One definition, two functions: its dynamic initializer 0x142a091f0 and its atexit
// destructor 0x142b8b910.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyMinAccuracy("fCombatRangedGunAccuracyMinAccuracy", 0.4f);
}   // namespace ns_init_fCombatRangedGunAccuracyMinAccuracy

// @f4 0x142a09260
namespace ns_init_fCombatRangedGunAccuracyMinFireConeSize {
// src: PC_PDB_2019 0x142a09260: fCombatRangedGunAccuracyMinFireConeSize. One definition, two functions: its dynamic initializer 0x142a09260 and its atexit
// destructor 0x142b8b950.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyMinFireConeSize("fCombatRangedGunAccuracyMinFireConeSize", 0.1f);
}   // namespace ns_init_fCombatRangedGunAccuracyMinFireConeSize

// @f4 0x142a092d0
namespace ns_init_fCombatRangedGunAccuracyMinRange {
// src: PC_PDB_2019 0x142a092d0: fCombatRangedGunAccuracyMinRange. One definition, two functions: its dynamic initializer 0x142a092d0 and its atexit
// destructor 0x142b8b990.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyMinRange("fCombatRangedGunAccuracyMinRange", 512.0f);
}   // namespace ns_init_fCombatRangedGunAccuracyMinRange

// @f4 0x142a09340
namespace ns_init_fCombatRangedGunAccuracyMultipleProjectileMult {
// src: PC_PDB_2019 0x142a09340: fCombatRangedGunAccuracyMultipleProjectileMult. One definition, two functions: its dynamic initializer 0x142a09340 and its atexit
// destructor 0x142b8b9d0.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyMultipleProjectileMult("fCombatRangedGunAccuracyMultipleProjectileMult", 1.33f);
}   // namespace ns_init_fCombatRangedGunAccuracyMultipleProjectileMult

// @f4 0x142a093b0
namespace ns_init_fCombatRangedGunAccuracyRoFCapacityThreshold {
// src: PC_PDB_2019 0x142a093b0: fCombatRangedGunAccuracyRoFCapacityThreshold. One definition, two functions: its dynamic initializer 0x142a093b0 and its atexit
// destructor 0x142b8ba10.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyRoFCapacityThreshold("fCombatRangedGunAccuracyRoFCapacityThreshold", 100.0f);
}   // namespace ns_init_fCombatRangedGunAccuracyRoFCapacityThreshold

// @f4 0x142a09420
namespace ns_init_fCombatRangedGunAccuracyRoFMult {
// src: PC_PDB_2019 0x142a09420: fCombatRangedGunAccuracyRoFMult. One definition, two functions: its dynamic initializer 0x142a09420 and its atexit
// destructor 0x142b8ba50.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyRoFMult("fCombatRangedGunAccuracyRoFMult", 3.0f);
}   // namespace ns_init_fCombatRangedGunAccuracyRoFMult

// @f4 0x142a09490
namespace ns_init_fCombatRangedGunAccuracyRoFThreshold {
// src: PC_PDB_2019 0x142a09490: fCombatRangedGunAccuracyRoFThreshold. One definition, two functions: its dynamic initializer 0x142a09490 and its atexit
// destructor 0x142b8ba90.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyRoFThreshold("fCombatRangedGunAccuracyRoFThreshold", 20.0f);
}   // namespace ns_init_fCombatRangedGunAccuracyRoFThreshold

// @f4 0x142a09500
namespace ns_init_fCombatRangedGunAccuracyTargetDefaultSize {
// src: PC_PDB_2019 0x142a09500: fCombatRangedGunAccuracyTargetDefaultSize. One definition, two functions: its dynamic initializer 0x142a09500 and its atexit
// destructor 0x142b8bad0.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyTargetDefaultSize("fCombatRangedGunAccuracyTargetDefaultSize", 32.0f);
}   // namespace ns_init_fCombatRangedGunAccuracyTargetDefaultSize

// @f4 0x142a09570
namespace ns_init_fCombatRangedGunAimVariance {
// src: PC_PDB_2019 0x142a09570: fCombatRangedGunAimVariance. One definition, two functions: its dynamic initializer 0x142a09570 and its atexit
// destructor 0x142b8bb10.
SettingT<GameSettingCollection> fCombatRangedGunAimVariance("fCombatRangedGunAimVariance", 0.9f);
}   // namespace ns_init_fCombatRangedGunAimVariance

// @f4 0x142a095e0
namespace ns_init_fCombatRangedGunAttackChanceMax {
// src: PC_PDB_2019 0x142a095e0: fCombatRangedGunAttackChanceMax. One definition, two functions: its dynamic initializer 0x142a095e0 and its atexit
// destructor 0x142b8bb50.
SettingT<GameSettingCollection> fCombatRangedGunAttackChanceMax("fCombatRangedGunAttackChanceMax", 1.0f);
}   // namespace ns_init_fCombatRangedGunAttackChanceMax

// @f4 0x142a09650
namespace ns_init_fCombatRangedGunAttackChanceMin {
// src: PC_PDB_2019 0x142a09650: fCombatRangedGunAttackChanceMin. One definition, two functions: its dynamic initializer 0x142a09650 and its atexit
// destructor 0x142b8bb90.
SettingT<GameSettingCollection> fCombatRangedGunAttackChanceMin("fCombatRangedGunAttackChanceMin", 0.1f);
}   // namespace ns_init_fCombatRangedGunAttackChanceMin

// @f4 0x142a096c0
namespace ns_init_fCombatRangedGunAutomaticRecoilMax {
// src: PC_PDB_2019 0x142a096c0: fCombatRangedGunAutomaticRecoilMax. One definition, two functions: its dynamic initializer 0x142a096c0 and its atexit
// destructor 0x142b8bbd0.
SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMax("fCombatRangedGunAutomaticRecoilMax", 6.0f);
}   // namespace ns_init_fCombatRangedGunAutomaticRecoilMax

// @f4 0x142a09730
namespace ns_init_fCombatRangedGunAutomaticRecoilMid {
// src: PC_PDB_2019 0x142a09730: fCombatRangedGunAutomaticRecoilMid. One definition, two functions: its dynamic initializer 0x142a09730 and its atexit
// destructor 0x142b8bc10.
SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMid("fCombatRangedGunAutomaticRecoilMid", 3.0f);
}   // namespace ns_init_fCombatRangedGunAutomaticRecoilMid

// @f4 0x142a097a0
namespace ns_init_fCombatRangedGunAutomaticRecoilMin {
// src: PC_PDB_2019 0x142a097a0: fCombatRangedGunAutomaticRecoilMin. One definition, two functions: its dynamic initializer 0x142a097a0 and its atexit
// destructor 0x142b8bc50.
SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMin("fCombatRangedGunAutomaticRecoilMin", 0.0f);
}   // namespace ns_init_fCombatRangedGunAutomaticRecoilMin

// @f4 0x142a09810
namespace ns_init_fCombatRangedGunBlindFireFiringArc {
// src: PC_PDB_2019 0x142a09810: fCombatRangedGunBlindFireFiringArc. One definition, two functions: its dynamic initializer 0x142a09810 and its atexit
// destructor 0x142b8bc90.
SettingT<GameSettingCollection> fCombatRangedGunBlindFireFiringArc("fCombatRangedGunBlindFireFiringArc", 150.0f);
}   // namespace ns_init_fCombatRangedGunBlindFireFiringArc

// @f4 0x142a09880
namespace ns_init_fCombatRangedGunBurstFireCrippledMultipleMultMax {
// src: PC_PDB_2019 0x142a09880: fCombatRangedGunBurstFireCrippledMultipleMultMax. One definition, two functions: its dynamic initializer 0x142a09880 and its atexit
// destructor 0x142b8bcd0.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireCrippledMultipleMultMax("fCombatRangedGunBurstFireCrippledMultipleMultMax", -0.67f);
}   // namespace ns_init_fCombatRangedGunBurstFireCrippledMultipleMultMax

// @f4 0x142a098f0
namespace ns_init_fCombatRangedGunBurstFireCrippledMultipleMultMin {
// src: PC_PDB_2019 0x142a098f0: fCombatRangedGunBurstFireCrippledMultipleMultMin. One definition, two functions: its dynamic initializer 0x142a098f0 and its atexit
// destructor 0x142b8bd10.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireCrippledMultipleMultMin("fCombatRangedGunBurstFireCrippledMultipleMultMin", -0.25f);
}   // namespace ns_init_fCombatRangedGunBurstFireCrippledMultipleMultMin

// @f4 0x142a09960
namespace ns_init_fCombatRangedGunBurstFireCrippledSingleMultMax {
// src: PC_PDB_2019 0x142a09960: fCombatRangedGunBurstFireCrippledSingleMultMax. One definition, two functions: its dynamic initializer 0x142a09960 and its atexit
// destructor 0x142b8bd50.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireCrippledSingleMultMax("fCombatRangedGunBurstFireCrippledSingleMultMax", -0.33f);
}   // namespace ns_init_fCombatRangedGunBurstFireCrippledSingleMultMax

// @f4 0x142a099d0
namespace ns_init_fCombatRangedGunBurstFireCrippledSingleMultMin {
// src: PC_PDB_2019 0x142a099d0: fCombatRangedGunBurstFireCrippledSingleMultMin. One definition, two functions: its dynamic initializer 0x142a099d0 and its atexit
// destructor 0x142b8bd90.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireCrippledSingleMultMin("fCombatRangedGunBurstFireCrippledSingleMultMin", -0.16f);
}   // namespace ns_init_fCombatRangedGunBurstFireCrippledSingleMultMin

// @f4 0x142a09a40
namespace ns_init_fCombatRangedGunBurstFireTimeContinuous {
// src: PC_PDB_2019 0x142a09a40: fCombatRangedGunBurstFireTimeContinuous. One definition, two functions: its dynamic initializer 0x142a09a40 and its atexit
// destructor 0x142b8bdd0.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeContinuous("fCombatRangedGunBurstFireTimeContinuous", 1000.0f);
}   // namespace ns_init_fCombatRangedGunBurstFireTimeContinuous

// @f4 0x142a09ab0
namespace ns_init_fCombatRangedGunBurstFireTimeDistanceMult {
// src: PC_PDB_2019 0x142a09ab0: fCombatRangedGunBurstFireTimeDistanceMult. One definition, two functions: its dynamic initializer 0x142a09ab0 and its atexit
// destructor 0x142b8be10.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeDistanceMult("fCombatRangedGunBurstFireTimeDistanceMult", 0.2f);
}   // namespace ns_init_fCombatRangedGunBurstFireTimeDistanceMult

// @f4 0x142a09b20
namespace ns_init_fCombatRangedGunBurstFireTimeMax {
// src: PC_PDB_2019 0x142a09b20: fCombatRangedGunBurstFireTimeMax. One definition, two functions: its dynamic initializer 0x142a09b20 and its atexit
// destructor 0x142b8be50.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMax("fCombatRangedGunBurstFireTimeMax", 10.0f);
}   // namespace ns_init_fCombatRangedGunBurstFireTimeMax

// @f4 0x142a09b90
namespace ns_init_fCombatRangedGunBurstFireTimeMaxDistance {
// src: PC_PDB_2019 0x142a09b90: fCombatRangedGunBurstFireTimeMaxDistance. One definition, two functions: its dynamic initializer 0x142a09b90 and its atexit
// destructor 0x142b8be90.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMaxDistance("fCombatRangedGunBurstFireTimeMaxDistance", 1536.0f);
}   // namespace ns_init_fCombatRangedGunBurstFireTimeMaxDistance

// @f4 0x142a09c00
namespace ns_init_fCombatRangedGunBurstFireTimeMaxDistanceMult {
// src: PC_PDB_2019 0x142a09c00: fCombatRangedGunBurstFireTimeMaxDistanceMult. One definition, two functions: its dynamic initializer 0x142a09c00 and its atexit
// destructor 0x142b8bed0.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMaxDistanceMult("fCombatRangedGunBurstFireTimeMaxDistanceMult", 1.5f);
}   // namespace ns_init_fCombatRangedGunBurstFireTimeMaxDistanceMult

// @f4 0x142a09c70
namespace ns_init_fCombatRangedGunBurstFireTimeMid {
// src: PC_PDB_2019 0x142a09c70: fCombatRangedGunBurstFireTimeMid. One definition, two functions: its dynamic initializer 0x142a09c70 and its atexit
// destructor 0x142b8bf10.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMid("fCombatRangedGunBurstFireTimeMid", 1.0f);
}   // namespace ns_init_fCombatRangedGunBurstFireTimeMid

// @f4 0x142a09d50
namespace ns_init_fCombatRangedGunBurstFireTimeMinDistance {
// src: PC_PDB_2019 0x142a09d50: fCombatRangedGunBurstFireTimeMinDistance. One definition, two functions: its dynamic initializer 0x142a09d50 and its atexit
// destructor 0x142b8bf90.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMinDistance("fCombatRangedGunBurstFireTimeMinDistance", 384.0f);
}   // namespace ns_init_fCombatRangedGunBurstFireTimeMinDistance

// @f4 0x142a09dc0
namespace ns_init_fCombatRangedGunBurstFireTimeMinDistanceMult {
// src: PC_PDB_2019 0x142a09dc0: fCombatRangedGunBurstFireTimeMinDistanceMult. One definition, two functions: its dynamic initializer 0x142a09dc0 and its atexit
// destructor 0x142b8bfd0.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMinDistanceMult("fCombatRangedGunBurstFireTimeMinDistanceMult", 0.5f);
}   // namespace ns_init_fCombatRangedGunBurstFireTimeMinDistanceMult

// @f4 0x142a09e30
namespace ns_init_fCombatRangedGunBurstFireTimeVarianceMult {
// src: PC_PDB_2019 0x142a09e30: fCombatRangedGunBurstFireTimeVarianceMult. One definition, two functions: its dynamic initializer 0x142a09e30 and its atexit
// destructor 0x142b8c010.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeVarianceMult("fCombatRangedGunBurstFireTimeVarianceMult", 0.15f);
}   // namespace ns_init_fCombatRangedGunBurstFireTimeVarianceMult

// @f4 0x142a09ea0
namespace ns_init_fCombatRangedGunChargeCooldownTimeMult {
// src: PC_PDB_2019 0x142a09ea0: fCombatRangedGunChargeCooldownTimeMult. One definition, two functions: its dynamic initializer 0x142a09ea0 and its atexit
// destructor 0x142b8c050.
SettingT<GameSettingCollection> fCombatRangedGunChargeCooldownTimeMult("fCombatRangedGunChargeCooldownTimeMult", 1.0f);
}   // namespace ns_init_fCombatRangedGunChargeCooldownTimeMult

// @f4 0x142a09f10
namespace ns_init_fCombatRangedGunChargeFireTimeMult {
// src: PC_PDB_2019 0x142a09f10: fCombatRangedGunChargeFireTimeMult. One definition, two functions: its dynamic initializer 0x142a09f10 and its atexit
// destructor 0x142b8c090.
SettingT<GameSettingCollection> fCombatRangedGunChargeFireTimeMult("fCombatRangedGunChargeFireTimeMult", 8.0f);
}   // namespace ns_init_fCombatRangedGunChargeFireTimeMult

// @f4 0x142a09f80
namespace ns_init_fCombatRangedGunCooldownCrippledMultipleTimeMax {
// src: PC_PDB_2019 0x142a09f80: fCombatRangedGunCooldownCrippledMultipleTimeMax. One definition, two functions: its dynamic initializer 0x142a09f80 and its atexit
// destructor 0x142b8c0d0.
SettingT<GameSettingCollection> fCombatRangedGunCooldownCrippledMultipleTimeMax("fCombatRangedGunCooldownCrippledMultipleTimeMax", 2.0f);
}   // namespace ns_init_fCombatRangedGunCooldownCrippledMultipleTimeMax

// @f4 0x142a09ff0
namespace ns_init_fCombatRangedGunCooldownCrippledMultipleTimeMin {
// src: PC_PDB_2019 0x142a09ff0: fCombatRangedGunCooldownCrippledMultipleTimeMin. One definition, two functions: its dynamic initializer 0x142a09ff0 and its atexit
// destructor 0x142b8c110.
SettingT<GameSettingCollection> fCombatRangedGunCooldownCrippledMultipleTimeMin("fCombatRangedGunCooldownCrippledMultipleTimeMin", 1.0f);
}   // namespace ns_init_fCombatRangedGunCooldownCrippledMultipleTimeMin

// @f4 0x142a0a060
namespace ns_init_fCombatRangedGunCooldownCrippledSingleTimeMax {
// src: PC_PDB_2019 0x142a0a060: fCombatRangedGunCooldownCrippledSingleTimeMax. One definition, two functions: its dynamic initializer 0x142a0a060 and its atexit
// destructor 0x142b8c150.
SettingT<GameSettingCollection> fCombatRangedGunCooldownCrippledSingleTimeMax("fCombatRangedGunCooldownCrippledSingleTimeMax", 1.0f);
}   // namespace ns_init_fCombatRangedGunCooldownCrippledSingleTimeMax

// @f4 0x142a0a0d0
namespace ns_init_fCombatRangedGunCooldownCrippledSingleTimeMin {
// src: PC_PDB_2019 0x142a0a0d0: fCombatRangedGunCooldownCrippledSingleTimeMin. One definition, two functions: its dynamic initializer 0x142a0a0d0 and its atexit
// destructor 0x142b8c190.
SettingT<GameSettingCollection> fCombatRangedGunCooldownCrippledSingleTimeMin("fCombatRangedGunCooldownCrippledSingleTimeMin", 0.5f);
}   // namespace ns_init_fCombatRangedGunCooldownCrippledSingleTimeMin

// @f4 0x142a0a140
namespace ns_init_fCombatRangedGunCooldownMovementSpeedMultMax {
// src: PC_PDB_2019 0x142a0a140: fCombatRangedGunCooldownMovementSpeedMultMax. One definition, two functions: its dynamic initializer 0x142a0a140 and its atexit
// destructor 0x142b8c1d0.
SettingT<GameSettingCollection> fCombatRangedGunCooldownMovementSpeedMultMax("fCombatRangedGunCooldownMovementSpeedMultMax", 1.5f);
}   // namespace ns_init_fCombatRangedGunCooldownMovementSpeedMultMax

// @f4 0x142a0a1b0
namespace ns_init_fCombatRangedGunCooldownMovementSpeedMultMin {
// src: PC_PDB_2019 0x142a0a1b0: fCombatRangedGunCooldownMovementSpeedMultMin. One definition, two functions: its dynamic initializer 0x142a0a1b0 and its atexit
// destructor 0x142b8c210.
SettingT<GameSettingCollection> fCombatRangedGunCooldownMovementSpeedMultMin("fCombatRangedGunCooldownMovementSpeedMultMin", 0.5f);
}   // namespace ns_init_fCombatRangedGunCooldownMovementSpeedMultMin

// @f4 0x142a0a220
namespace ns_init_fCombatRangedGunCooldownRecoilTimeMax {
// src: PC_PDB_2019 0x142a0a220: fCombatRangedGunCooldownRecoilTimeMax. One definition, two functions: its dynamic initializer 0x142a0a220 and its atexit
// destructor 0x142b8c250.
SettingT<GameSettingCollection> fCombatRangedGunCooldownRecoilTimeMax("fCombatRangedGunCooldownRecoilTimeMax", 1.5f);
}   // namespace ns_init_fCombatRangedGunCooldownRecoilTimeMax

// @f4 0x142a0a290
namespace ns_init_fCombatRangedGunCooldownRecoilTimeMid {
// src: PC_PDB_2019 0x142a0a290: fCombatRangedGunCooldownRecoilTimeMid. One definition, two functions: its dynamic initializer 0x142a0a290 and its atexit
// destructor 0x142b8c290.
SettingT<GameSettingCollection> fCombatRangedGunCooldownRecoilTimeMid("fCombatRangedGunCooldownRecoilTimeMid", 0.75f);
}   // namespace ns_init_fCombatRangedGunCooldownRecoilTimeMid

// @f4 0x142a0a300
namespace ns_init_fCombatRangedGunCooldownRecoilTimeMin {
// src: PC_PDB_2019 0x142a0a300: fCombatRangedGunCooldownRecoilTimeMin. One definition, two functions: its dynamic initializer 0x142a0a300 and its atexit
// destructor 0x142b8c2d0.
SettingT<GameSettingCollection> fCombatRangedGunCooldownRecoilTimeMin("fCombatRangedGunCooldownRecoilTimeMin", 0.4f);
}   // namespace ns_init_fCombatRangedGunCooldownRecoilTimeMin

// @f4 0x142a0a370
namespace ns_init_fCombatRangedGunCooldownTimeMax {
// src: PC_PDB_2019 0x142a0a370: fCombatRangedGunCooldownTimeMax. One definition, two functions: its dynamic initializer 0x142a0a370 and its atexit
// destructor 0x142b8c310.
SettingT<GameSettingCollection> fCombatRangedGunCooldownTimeMax("fCombatRangedGunCooldownTimeMax", 0.5f);
}   // namespace ns_init_fCombatRangedGunCooldownTimeMax

// @f4 0x142a0a3e0
namespace ns_init_fCombatRangedGunCooldownTimeMin {
// src: PC_PDB_2019 0x142a0a3e0: fCombatRangedGunCooldownTimeMin. One definition, two functions: its dynamic initializer 0x142a0a3e0 and its atexit
// destructor 0x142b8c350.
SettingT<GameSettingCollection> fCombatRangedGunCooldownTimeMin("fCombatRangedGunCooldownTimeMin", 0.0f);
}   // namespace ns_init_fCombatRangedGunCooldownTimeMin

// @f4 0x142a0a450
namespace ns_init_fCombatRangedGunCooldownTimeVarianceMult {
// src: PC_PDB_2019 0x142a0a450: fCombatRangedGunCooldownTimeVarianceMult. One definition, two functions: its dynamic initializer 0x142a0a450 and its atexit
// destructor 0x142b8c390.
SettingT<GameSettingCollection> fCombatRangedGunCooldownTimeVarianceMult("fCombatRangedGunCooldownTimeVarianceMult", 0.33f);
}   // namespace ns_init_fCombatRangedGunCooldownTimeVarianceMult

// @f4 0x142a0a4c0
namespace ns_init_fCombatRangedGunFireChargeMultMax {
// src: PC_PDB_2019 0x142a0a4c0: fCombatRangedGunFireChargeMultMax. One definition, two functions: its dynamic initializer 0x142a0a4c0 and its atexit
// destructor 0x142b8c3d0.
SettingT<GameSettingCollection> fCombatRangedGunFireChargeMultMax("fCombatRangedGunFireChargeMultMax", 1.0f);
}   // namespace ns_init_fCombatRangedGunFireChargeMultMax

// @f4 0x142a0a530
namespace ns_init_fCombatRangedGunFireChargeMultMin {
// src: PC_PDB_2019 0x142a0a530: fCombatRangedGunFireChargeMultMin. One definition, two functions: its dynamic initializer 0x142a0a530 and its atexit
// destructor 0x142b8c410.
SettingT<GameSettingCollection> fCombatRangedGunFireChargeMultMin("fCombatRangedGunFireChargeMultMin", 0.5f);
}   // namespace ns_init_fCombatRangedGunFireChargeMultMin

// @f4 0x142a0a5a0
namespace ns_init_fCombatRangedGunFireChargeSuppressionMultMax {
// src: PC_PDB_2019 0x142a0a5a0: fCombatRangedGunFireChargeSuppressionMultMax. One definition, two functions: its dynamic initializer 0x142a0a5a0 and its atexit
// destructor 0x142b8c450.
SettingT<GameSettingCollection> fCombatRangedGunFireChargeSuppressionMultMax("fCombatRangedGunFireChargeSuppressionMultMax", 0.25f);
}   // namespace ns_init_fCombatRangedGunFireChargeSuppressionMultMax

// @f4 0x142a0a610
namespace ns_init_fCombatRangedGunFireChargeSuppressionMultMin {
// src: PC_PDB_2019 0x142a0a610: fCombatRangedGunFireChargeSuppressionMultMin. One definition, two functions: its dynamic initializer 0x142a0a610 and its atexit
// destructor 0x142b8c490.
SettingT<GameSettingCollection> fCombatRangedGunFireChargeSuppressionMultMin("fCombatRangedGunFireChargeSuppressionMultMin", 0.1f);
}   // namespace ns_init_fCombatRangedGunFireChargeSuppressionMultMin

// @f4 0x142a0a6f0
namespace ns_init_fCombatRangedGunFireWaitCrippledMultipleTimeMin {
// src: PC_PDB_2019 0x142a0a6f0: fCombatRangedGunFireWaitCrippledMultipleTimeMin. One definition, two functions: its dynamic initializer 0x142a0a6f0 and its atexit
// destructor 0x142b8c510.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitCrippledMultipleTimeMin("fCombatRangedGunFireWaitCrippledMultipleTimeMin", 1.0f);
}   // namespace ns_init_fCombatRangedGunFireWaitCrippledMultipleTimeMin

// @f4 0x142a0a760
namespace ns_init_fCombatRangedGunFireWaitCrippledSingleTimeMax {
// src: PC_PDB_2019 0x142a0a760: fCombatRangedGunFireWaitCrippledSingleTimeMax. One definition, two functions: its dynamic initializer 0x142a0a760 and its atexit
// destructor 0x142b8c550.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitCrippledSingleTimeMax("fCombatRangedGunFireWaitCrippledSingleTimeMax", 1.0f);
}   // namespace ns_init_fCombatRangedGunFireWaitCrippledSingleTimeMax

// @f4 0x142a0a7d0
namespace ns_init_fCombatRangedGunFireWaitCrippledSingleTimeMin {
// src: PC_PDB_2019 0x142a0a7d0: fCombatRangedGunFireWaitCrippledSingleTimeMin. One definition, two functions: its dynamic initializer 0x142a0a7d0 and its atexit
// destructor 0x142b8c590.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitCrippledSingleTimeMin("fCombatRangedGunFireWaitCrippledSingleTimeMin", 0.5f);
}   // namespace ns_init_fCombatRangedGunFireWaitCrippledSingleTimeMin

// @f4 0x142a0a840
namespace ns_init_fCombatRangedGunFireWaitMovementSpeedMultMax {
// src: PC_PDB_2019 0x142a0a840: fCombatRangedGunFireWaitMovementSpeedMultMax. One definition, two functions: its dynamic initializer 0x142a0a840 and its atexit
// destructor 0x142b8c5d0.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitMovementSpeedMultMax("fCombatRangedGunFireWaitMovementSpeedMultMax", 1.5f);
}   // namespace ns_init_fCombatRangedGunFireWaitMovementSpeedMultMax

// @f4 0x142a0a8b0
namespace ns_init_fCombatRangedGunFireWaitMovementSpeedMultMin {
// src: PC_PDB_2019 0x142a0a8b0: fCombatRangedGunFireWaitMovementSpeedMultMin. One definition, two functions: its dynamic initializer 0x142a0a8b0 and its atexit
// destructor 0x142b8c610.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitMovementSpeedMultMin("fCombatRangedGunFireWaitMovementSpeedMultMin", 0.5f);
}   // namespace ns_init_fCombatRangedGunFireWaitMovementSpeedMultMin

// @f4 0x142a0aa00
namespace ns_init_fCombatRangedGunFireWaitTimeMax {
// src: PC_PDB_2019 0x142a0aa00: fCombatRangedGunFireWaitTimeMax. One definition, two functions: its dynamic initializer 0x142a0aa00 and its atexit
// destructor 0x142b8c6d0.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitTimeMax("fCombatRangedGunFireWaitTimeMax", 2.0f);
}   // namespace ns_init_fCombatRangedGunFireWaitTimeMax

// @f4 0x142a0aa70
namespace ns_init_fCombatRangedGunFireWaitTimeMin {
// src: PC_PDB_2019 0x142a0aa70: fCombatRangedGunFireWaitTimeMin. One definition, two functions: its dynamic initializer 0x142a0aa70 and its atexit
// destructor 0x142b8c710.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitTimeMin("fCombatRangedGunFireWaitTimeMin", 0.0f);
}   // namespace ns_init_fCombatRangedGunFireWaitTimeMin

// @f4 0x142a0aae0
namespace ns_init_fCombatRangedGunMovementSpeedMax {
// src: PC_PDB_2019 0x142a0aae0: fCombatRangedGunMovementSpeedMax. One definition, two functions: its dynamic initializer 0x142a0aae0 and its atexit
// destructor 0x142b8c750.
SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedMax("fCombatRangedGunMovementSpeedMax", 250.0f);
}   // namespace ns_init_fCombatRangedGunMovementSpeedMax

// @f4 0x142a0ab50
namespace ns_init_fCombatRangedGunMovementSpeedMin {
// src: PC_PDB_2019 0x142a0ab50: fCombatRangedGunMovementSpeedMin. One definition, two functions: its dynamic initializer 0x142a0ab50 and its atexit
// destructor 0x142b8c790.
SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedMin("fCombatRangedGunMovementSpeedMin", 100.0f);
}   // namespace ns_init_fCombatRangedGunMovementSpeedMin

// @f4 0x142a0abc0
namespace ns_init_fCombatRangedGunMovementSpeedThreshold {
// src: PC_PDB_2019 0x142a0abc0: fCombatRangedGunMovementSpeedThreshold. One definition, two functions: its dynamic initializer 0x142a0abc0 and its atexit
// destructor 0x142b8c7d0.
SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedThreshold("fCombatRangedGunMovementSpeedThreshold", 32.0f);
}   // namespace ns_init_fCombatRangedGunMovementSpeedThreshold

// @f4 0x142a0ac30
namespace ns_init_fCombatRangedGunProjectileFiringArc {
// src: PC_PDB_2019 0x142a0ac30: fCombatRangedGunProjectileFiringArc. One definition, two functions: its dynamic initializer 0x142a0ac30 and its atexit
// destructor 0x142b8c810.
SettingT<GameSettingCollection> fCombatRangedGunProjectileFiringArc("fCombatRangedGunProjectileFiringArc", 30.0f);
}   // namespace ns_init_fCombatRangedGunProjectileFiringArc

// @f4 0x142a0ad10
namespace ns_init_fCombatRangedGunReadyHeadingAngleMin {
// src: PC_PDB_2019 0x142a0ad10: fCombatRangedGunReadyHeadingAngleMin. One definition, two functions: its dynamic initializer 0x142a0ad10 and its atexit
// destructor 0x142b8c890.
SettingT<GameSettingCollection> fCombatRangedGunReadyHeadingAngleMin("fCombatRangedGunReadyHeadingAngleMin", 30.0f);
}   // namespace ns_init_fCombatRangedGunReadyHeadingAngleMin

// @f4 0x142a0ad80
namespace ns_init_fCombatRangedGunReloadBehindCoverChanceMax {
// src: PC_PDB_2019 0x142a0ad80: fCombatRangedGunReloadBehindCoverChanceMax. One definition, two functions: its dynamic initializer 0x142a0ad80 and its atexit
// destructor 0x142b8c8d0.
SettingT<GameSettingCollection> fCombatRangedGunReloadBehindCoverChanceMax("fCombatRangedGunReloadBehindCoverChanceMax", 1.0f);
}   // namespace ns_init_fCombatRangedGunReloadBehindCoverChanceMax

// @f4 0x142a0adf0
namespace ns_init_fCombatRangedGunReloadBehindCoverChanceMid {
// src: PC_PDB_2019 0x142a0adf0: fCombatRangedGunReloadBehindCoverChanceMid. One definition, two functions: its dynamic initializer 0x142a0adf0 and its atexit
// destructor 0x142b8c910.
SettingT<GameSettingCollection> fCombatRangedGunReloadBehindCoverChanceMid("fCombatRangedGunReloadBehindCoverChanceMid", 0.75f);
}   // namespace ns_init_fCombatRangedGunReloadBehindCoverChanceMid

// @f4 0x142a0ae60
namespace ns_init_fCombatRangedGunReloadBehindCoverChanceMin {
// src: PC_PDB_2019 0x142a0ae60: fCombatRangedGunReloadBehindCoverChanceMin. One definition, two functions: its dynamic initializer 0x142a0ae60 and its atexit
// destructor 0x142b8c950.
SettingT<GameSettingCollection> fCombatRangedGunReloadBehindCoverChanceMin("fCombatRangedGunReloadBehindCoverChanceMin", 0.0f);
}   // namespace ns_init_fCombatRangedGunReloadBehindCoverChanceMin

// @f4 0x142a0aed0
namespace ns_init_fCombatRangedGunReloadBehindCoverShuffleChance {
// src: PC_PDB_2019 0x142a0aed0: fCombatRangedGunReloadBehindCoverShuffleChance. One definition, two functions: its dynamic initializer 0x142a0aed0 and its atexit
// destructor 0x142b8c990.
SettingT<GameSettingCollection> fCombatRangedGunReloadBehindCoverShuffleChance("fCombatRangedGunReloadBehindCoverShuffleChance", 1.0f);
}   // namespace ns_init_fCombatRangedGunReloadBehindCoverShuffleChance

// @f4 0x142a0af40
namespace ns_init_fCombatRangedGunReloadBehindCoverWidthMultMax {
// src: PC_PDB_2019 0x142a0af40: fCombatRangedGunReloadBehindCoverWidthMultMax. One definition, two functions: its dynamic initializer 0x142a0af40 and its atexit
// destructor 0x142b8c9d0.
SettingT<GameSettingCollection> fCombatRangedGunReloadBehindCoverWidthMultMax("fCombatRangedGunReloadBehindCoverWidthMultMax", 3.0f);
}   // namespace ns_init_fCombatRangedGunReloadBehindCoverWidthMultMax

// @f4 0x142a0afb0
namespace ns_init_fCombatRangedGunReloadBehindCoverWidthMultMin {
// src: PC_PDB_2019 0x142a0afb0: fCombatRangedGunReloadBehindCoverWidthMultMin. One definition, two functions: its dynamic initializer 0x142a0afb0 and its atexit
// destructor 0x142b8ca10.
SettingT<GameSettingCollection> fCombatRangedGunReloadBehindCoverWidthMultMin("fCombatRangedGunReloadBehindCoverWidthMultMin", 1.0f);
}   // namespace ns_init_fCombatRangedGunReloadBehindCoverWidthMultMin

// @f4 0x142a0b020
namespace ns_init_fCombatRangedGunReloadChargingChance {
// src: PC_PDB_2019 0x142a0b020: fCombatRangedGunReloadChargingChance. One definition, two functions: its dynamic initializer 0x142a0b020 and its atexit
// destructor 0x142b8ca50.
SettingT<GameSettingCollection> fCombatRangedGunReloadChargingChance("fCombatRangedGunReloadChargingChance", 0.75f);
}   // namespace ns_init_fCombatRangedGunReloadChargingChance

// @f4 0x142a0b090
namespace ns_init_fCombatRangedGunReloadChargingClipPercent {
// src: PC_PDB_2019 0x142a0b090: fCombatRangedGunReloadChargingClipPercent. One definition, two functions: its dynamic initializer 0x142a0b090 and its atexit
// destructor 0x142b8ca90.
SettingT<GameSettingCollection> fCombatRangedGunReloadChargingClipPercent("fCombatRangedGunReloadChargingClipPercent", 1.0f);
}   // namespace ns_init_fCombatRangedGunReloadChargingClipPercent

// @f4 0x142a0b170
namespace ns_init_fCombatRangedGunReloadTargetLastSeenTime {
// src: PC_PDB_2019 0x142a0b170: fCombatRangedGunReloadTargetLastSeenTime. One definition, two functions: its dynamic initializer 0x142a0b170 and its atexit
// destructor 0x142b8cb10.
SettingT<GameSettingCollection> fCombatRangedGunReloadTargetLastSeenTime("fCombatRangedGunReloadTargetLastSeenTime", 1.0f);
}   // namespace ns_init_fCombatRangedGunReloadTargetLastSeenTime

// @f4 0x142a0b1e0
namespace ns_init_fCombatRangedGunSemiAutoRecoilMax {
// src: PC_PDB_2019 0x142a0b1e0: fCombatRangedGunSemiAutoRecoilMax. One definition, two functions: its dynamic initializer 0x142a0b1e0 and its atexit
// destructor 0x142b8cb50.
SettingT<GameSettingCollection> fCombatRangedGunSemiAutoRecoilMax("fCombatRangedGunSemiAutoRecoilMax", 10.0f);
}   // namespace ns_init_fCombatRangedGunSemiAutoRecoilMax

// @f4 0x142a0b250
namespace ns_init_fCombatRangedGunSemiAutoRecoilMin {
// src: PC_PDB_2019 0x142a0b250: fCombatRangedGunSemiAutoRecoilMin. One definition, two functions: its dynamic initializer 0x142a0b250 and its atexit
// destructor 0x142b8cb90.
SettingT<GameSettingCollection> fCombatRangedGunSemiAutoRecoilMin("fCombatRangedGunSemiAutoRecoilMin", 1.0f);
}   // namespace ns_init_fCombatRangedGunSemiAutoRecoilMin

// @f4 0x142a0b2c0
namespace ns_init_fCombatRangedGunShotTime {
// src: PC_PDB_2019 0x142a0b2c0: fCombatRangedGunShotTime. One definition, two functions: its dynamic initializer 0x142a0b2c0 and its atexit
// destructor 0x142b8cbd0.
SettingT<GameSettingCollection> fCombatRangedGunShotTime("fCombatRangedGunShotTime", 0.1f);
}   // namespace ns_init_fCombatRangedGunShotTime

// @f4 0x142a0b330
namespace ns_init_fCombatRangedGunSightedDistanceMax {
// src: PC_PDB_2019 0x142a0b330: fCombatRangedGunSightedDistanceMax. One definition, two functions: its dynamic initializer 0x142a0b330 and its atexit
// destructor 0x142b8cc10.
SettingT<GameSettingCollection> fCombatRangedGunSightedDistanceMax("fCombatRangedGunSightedDistanceMax", 768.0f);
}   // namespace ns_init_fCombatRangedGunSightedDistanceMax

// @f4 0x142a0b3a0
namespace ns_init_fCombatRangedGunSightedDistanceMin {
// src: PC_PDB_2019 0x142a0b3a0: fCombatRangedGunSightedDistanceMin. One definition, two functions: its dynamic initializer 0x142a0b3a0 and its atexit
// destructor 0x142b8cc50.
SettingT<GameSettingCollection> fCombatRangedGunSightedDistanceMin("fCombatRangedGunSightedDistanceMin", 512.0f);
}   // namespace ns_init_fCombatRangedGunSightedDistanceMin

// @f4 0x142a0b410
namespace ns_init_fCombatRangedGunSightedLastSeenTime {
// src: PC_PDB_2019 0x142a0b410: fCombatRangedGunSightedLastSeenTime. One definition, two functions: its dynamic initializer 0x142a0b410 and its atexit
// destructor 0x142b8cc90.
SettingT<GameSettingCollection> fCombatRangedGunSightedLastSeenTime("fCombatRangedGunSightedLastSeenTime", 5.0f);
}   // namespace ns_init_fCombatRangedGunSightedLastSeenTime

// @f4 0x142a0b480
namespace ns_init_fCombatRangedGunSuppressionBurstFireTimeContinuousMax {
// src: PC_PDB_2019 0x142a0b480: fCombatRangedGunSuppressionBurstFireTimeContinuousMax. One definition, two functions: its dynamic initializer 0x142a0b480 and its atexit
// destructor 0x142b8ccd0.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionBurstFireTimeContinuousMax("fCombatRangedGunSuppressionBurstFireTimeContinuousMax", 6.0f);
}   // namespace ns_init_fCombatRangedGunSuppressionBurstFireTimeContinuousMax

// @f4 0x142a0b4f0
namespace ns_init_fCombatRangedGunSuppressionBurstFireTimeContinuousMin {
// src: PC_PDB_2019 0x142a0b4f0: fCombatRangedGunSuppressionBurstFireTimeContinuousMin. One definition, two functions: its dynamic initializer 0x142a0b4f0 and its atexit
// destructor 0x142b8cd10.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionBurstFireTimeContinuousMin("fCombatRangedGunSuppressionBurstFireTimeContinuousMin", 3.0f);
}   // namespace ns_init_fCombatRangedGunSuppressionBurstFireTimeContinuousMin

// @f4 0x142a0b560
namespace ns_init_fCombatRangedGunSuppressionBurstFireTimeDistanceMult {
// src: PC_PDB_2019 0x142a0b560: fCombatRangedGunSuppressionBurstFireTimeDistanceMult. One definition, two functions: its dynamic initializer 0x142a0b560 and its atexit
// destructor 0x142b8cd50.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionBurstFireTimeDistanceMult("fCombatRangedGunSuppressionBurstFireTimeDistanceMult", 0.25f);
}   // namespace ns_init_fCombatRangedGunSuppressionBurstFireTimeDistanceMult

// @f4 0x142a0b5d0
namespace ns_init_fCombatRangedGunSuppressionBurstFireTimeMax {
// src: PC_PDB_2019 0x142a0b5d0: fCombatRangedGunSuppressionBurstFireTimeMax. One definition, two functions: its dynamic initializer 0x142a0b5d0 and its atexit
// destructor 0x142b8cd90.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionBurstFireTimeMax("fCombatRangedGunSuppressionBurstFireTimeMax", 3.0f);
}   // namespace ns_init_fCombatRangedGunSuppressionBurstFireTimeMax

// @f4 0x142a0b6b0
namespace ns_init_fCombatRangedGunSuppressionBurstFireTimeMin {
// src: PC_PDB_2019 0x142a0b6b0: fCombatRangedGunSuppressionBurstFireTimeMin. One definition, two functions: its dynamic initializer 0x142a0b6b0 and its atexit
// destructor 0x142b8ce10.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionBurstFireTimeMin("fCombatRangedGunSuppressionBurstFireTimeMin", 1.5f);
}   // namespace ns_init_fCombatRangedGunSuppressionBurstFireTimeMin

// @f4 0x142a0b720
namespace ns_init_fCombatRangedGunSuppressionBurstFireTimeVarianceMult {
// src: PC_PDB_2019 0x142a0b720: fCombatRangedGunSuppressionBurstFireTimeVarianceMult. One definition, two functions: its dynamic initializer 0x142a0b720 and its atexit
// destructor 0x142b8ce50.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionBurstFireTimeVarianceMult("fCombatRangedGunSuppressionBurstFireTimeVarianceMult", 0.25f);
}   // namespace ns_init_fCombatRangedGunSuppressionBurstFireTimeVarianceMult

// @f4 0x142a0b790
namespace ns_init_fCombatRangedGunSuppressionFireWaitRecoilTimeMax {
// src: PC_PDB_2019 0x142a0b790: fCombatRangedGunSuppressionFireWaitRecoilTimeMax. One definition, two functions: its dynamic initializer 0x142a0b790 and its atexit
// destructor 0x142b8ce90.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionFireWaitRecoilTimeMax("fCombatRangedGunSuppressionFireWaitRecoilTimeMax", 0.75f);
}   // namespace ns_init_fCombatRangedGunSuppressionFireWaitRecoilTimeMax

// @f4 0x142a0b870
namespace ns_init_fCombatRangedGunSuppressionFireWaitTimeMax {
// src: PC_PDB_2019 0x142a0b870: fCombatRangedGunSuppressionFireWaitTimeMax. One definition, two functions: its dynamic initializer 0x142a0b870 and its atexit
// destructor 0x142b8cf10.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionFireWaitTimeMax("fCombatRangedGunSuppressionFireWaitTimeMax", 0.5f);
}   // namespace ns_init_fCombatRangedGunSuppressionFireWaitTimeMax

// @f4 0x142a0b8e0
namespace ns_init_fCombatRangedGunSuppressionFireWaitTimeMin {
// src: PC_PDB_2019 0x142a0b8e0: fCombatRangedGunSuppressionFireWaitTimeMin. One definition, two functions: its dynamic initializer 0x142a0b8e0 and its atexit
// destructor 0x142b8cf50.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionFireWaitTimeMin("fCombatRangedGunSuppressionFireWaitTimeMin", 0.0f);
}   // namespace ns_init_fCombatRangedGunSuppressionFireWaitTimeMin

// @f4 0x142a0b950
namespace ns_init_fCombatRangedGunSuppressionFiringArc {
// src: PC_PDB_2019 0x142a0b950: fCombatRangedGunSuppressionFiringArc. One definition, two functions: its dynamic initializer 0x142a0b950 and its atexit
// destructor 0x142b8cf90.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionFiringArc("fCombatRangedGunSuppressionFiringArc", 45.0f);
}   // namespace ns_init_fCombatRangedGunSuppressionFiringArc

// @f4 0x142a0b9c0
namespace ns_init_fCombatRangedGunSuppressiveFireBurstTimeMin {
// src: PC_PDB_2019 0x142a0b9c0: fCombatRangedGunSuppressiveFireBurstTimeMin. One definition, two functions: its dynamic initializer 0x142a0b9c0 and its atexit
// destructor 0x142b8cfd0.
SettingT<GameSettingCollection> fCombatRangedGunSuppressiveFireBurstTimeMin("fCombatRangedGunSuppressiveFireBurstTimeMin", 1.0f);
}   // namespace ns_init_fCombatRangedGunSuppressiveFireBurstTimeMin

// @f4 0x142a0ba30
namespace ns_init_fCombatRangedGunSuppressiveFireBurstTimeVariance {
// src: PC_PDB_2019 0x142a0ba30: fCombatRangedGunSuppressiveFireBurstTimeVariance. One definition, two functions: its dynamic initializer 0x142a0ba30 and its atexit
// destructor 0x142b8d010.
SettingT<GameSettingCollection> fCombatRangedGunSuppressiveFireBurstTimeVariance("fCombatRangedGunSuppressiveFireBurstTimeVariance", 0.5f);
}   // namespace ns_init_fCombatRangedGunSuppressiveFireBurstTimeVariance

// @f4 0x142a0baa0
namespace ns_init_fCombatRangedGunSuppressiveFireLastAttackedTime {
// src: PC_PDB_2019 0x142a0baa0: fCombatRangedGunSuppressiveFireLastAttackedTime. One definition, two functions: its dynamic initializer 0x142a0baa0 and its atexit
// destructor 0x142b8d050.
SettingT<GameSettingCollection> fCombatRangedGunSuppressiveFireLastAttackedTime("fCombatRangedGunSuppressiveFireLastAttackedTime", 5.0f);
}   // namespace ns_init_fCombatRangedGunSuppressiveFireLastAttackedTime

// @f4 0x142a0bb10
namespace ns_init_fCombatRangedGunSuppressiveFireLastSeenTime {
// src: PC_PDB_2019 0x142a0bb10: fCombatRangedGunSuppressiveFireLastSeenTime. One definition, two functions: its dynamic initializer 0x142a0bb10 and its atexit
// destructor 0x142b8d090.
SettingT<GameSettingCollection> fCombatRangedGunSuppressiveFireLastSeenTime("fCombatRangedGunSuppressiveFireLastSeenTime", 4.0f);
}   // namespace ns_init_fCombatRangedGunSuppressiveFireLastSeenTime

// @f4 0x142a0bb80
namespace ns_init_fCombatRangedGunTargetVisibleAttackThreshold {
// src: PC_PDB_2019 0x142a0bb80: fCombatRangedGunTargetVisibleAttackThreshold. One definition, two functions: its dynamic initializer 0x142a0bb80 and its atexit
// destructor 0x142b8d0d0.
SettingT<GameSettingCollection> fCombatRangedGunTargetVisibleAttackThreshold("fCombatRangedGunTargetVisibleAttackThreshold", 0.5f);
}   // namespace ns_init_fCombatRangedGunTargetVisibleAttackThreshold

// @f4 0x142a0bbf0
namespace ns_init_fCombatRangedGunTargetVisibleReactionTimeMax {
// src: PC_PDB_2019 0x142a0bbf0: fCombatRangedGunTargetVisibleReactionTimeMax. One definition, two functions: its dynamic initializer 0x142a0bbf0 and its atexit
// destructor 0x142b8d110.
SettingT<GameSettingCollection> fCombatRangedGunTargetVisibleReactionTimeMax("fCombatRangedGunTargetVisibleReactionTimeMax", 0.67f);
}   // namespace ns_init_fCombatRangedGunTargetVisibleReactionTimeMax

// @f4 0x142a0bc60
namespace ns_init_fCombatRangedGunTargetVisibleReactionTimeMin {
// src: PC_PDB_2019 0x142a0bc60: fCombatRangedGunTargetVisibleReactionTimeMin. One definition, two functions: its dynamic initializer 0x142a0bc60 and its atexit
// destructor 0x142b8d150.
SettingT<GameSettingCollection> fCombatRangedGunTargetVisibleReactionTimeMin("fCombatRangedGunTargetVisibleReactionTimeMin", 0.33f);
}   // namespace ns_init_fCombatRangedGunTargetVisibleReactionTimeMin

// @f4 0x142a0bcd0
namespace ns_init_fCombatRangedGunUpdateGunStateTime {
// src: PC_PDB_2019 0x142a0bcd0: fCombatRangedGunUpdateGunStateTime. One definition, two functions: its dynamic initializer 0x142a0bcd0 and its atexit
// destructor 0x142b8d190.
SettingT<GameSettingCollection> fCombatRangedGunUpdateGunStateTime("fCombatRangedGunUpdateGunStateTime", 0.1f);
}   // namespace ns_init_fCombatRangedGunUpdateGunStateTime

// @f4 0x142a0bd40
namespace ns_init_fCombatRangedGunUpdateTime {
// src: PC_PDB_2019 0x142a0bd40: fCombatRangedGunUpdateTime. One definition, two functions: its dynamic initializer 0x142a0bd40 and its atexit
// destructor 0x142b8d1d0.
SettingT<GameSettingCollection> fCombatRangedGunUpdateTime("fCombatRangedGunUpdateTime", 0.1f);
}   // namespace ns_init_fCombatRangedGunUpdateTime

// @f4 0x142a0bdb0
namespace ns_init_fCombatRangedMinimumRange {
// src: PC_PDB_2019 0x142a0bdb0: fCombatRangedMinimumRange. One definition, two functions: its dynamic initializer 0x142a0bdb0 and its atexit
// destructor 0x142b8d210.
SettingT<GameSettingCollection> fCombatRangedMinimumRange("fCombatRangedMinimumRange", 256.0f);
}   // namespace ns_init_fCombatRangedMinimumRange

// @f4 0x142a0be90
namespace ns_init_fCombatRangedMovementMaxWaitTimeMax {
// src: PC_PDB_2019 0x142a0be90: fCombatRangedMovementMaxWaitTimeMax. One definition, two functions: its dynamic initializer 0x142a0be90 and its atexit
// destructor 0x142b8d290.
SettingT<GameSettingCollection> fCombatRangedMovementMaxWaitTimeMax("fCombatRangedMovementMaxWaitTimeMax", 5.0f);
}   // namespace ns_init_fCombatRangedMovementMaxWaitTimeMax

// @f4 0x142a0bf00
namespace ns_init_fCombatRangedMovementMaxWaitTimeMin {
// src: PC_PDB_2019 0x142a0bf00: fCombatRangedMovementMaxWaitTimeMin. One definition, two functions: its dynamic initializer 0x142a0bf00 and its atexit
// destructor 0x142b8d2d0.
SettingT<GameSettingCollection> fCombatRangedMovementMaxWaitTimeMin("fCombatRangedMovementMaxWaitTimeMin", 0.75f);
}   // namespace ns_init_fCombatRangedMovementMaxWaitTimeMin

// @f4 0x142a0bf70
namespace ns_init_fCombatRangedMovementMinWaitTimeMax {
// src: PC_PDB_2019 0x142a0bf70: fCombatRangedMovementMinWaitTimeMax. One definition, two functions: its dynamic initializer 0x142a0bf70 and its atexit
// destructor 0x142b8d310.
SettingT<GameSettingCollection> fCombatRangedMovementMinWaitTimeMax("fCombatRangedMovementMinWaitTimeMax", 2.5f);
}   // namespace ns_init_fCombatRangedMovementMinWaitTimeMax

// @f4 0x142a0bfe0
namespace ns_init_fCombatRangedMovementMinWaitTimeMin {
// src: PC_PDB_2019 0x142a0bfe0: fCombatRangedMovementMinWaitTimeMin. One definition, two functions: its dynamic initializer 0x142a0bfe0 and its atexit
// destructor 0x142b8d350.
SettingT<GameSettingCollection> fCombatRangedMovementMinWaitTimeMin("fCombatRangedMovementMinWaitTimeMin", 0.25f);
}   // namespace ns_init_fCombatRangedMovementMinWaitTimeMin

// @f4 0x142a0c050
namespace ns_init_fCombatRangedTargetCloseDistanceMax {
// src: PC_PDB_2019 0x142a0c050: fCombatRangedTargetCloseDistanceMax. One definition, two functions: its dynamic initializer 0x142a0c050 and its atexit
// destructor 0x142b8d390.
SettingT<GameSettingCollection> fCombatRangedTargetCloseDistanceMax("fCombatRangedTargetCloseDistanceMax", 512.0f);
}   // namespace ns_init_fCombatRangedTargetCloseDistanceMax

// @f4 0x142a0c0c0
namespace ns_init_fCombatRangedTargetCloseDistanceMin {
// src: PC_PDB_2019 0x142a0c0c0: fCombatRangedTargetCloseDistanceMin. One definition, two functions: its dynamic initializer 0x142a0c0c0 and its atexit
// destructor 0x142b8d3d0.
SettingT<GameSettingCollection> fCombatRangedTargetCloseDistanceMin("fCombatRangedTargetCloseDistanceMin", 256.0f);
}   // namespace ns_init_fCombatRangedTargetCloseDistanceMin

// @f4 0x142a0c130
namespace ns_init_fCombatRangedTargetCloseOffsensiveMult {
// src: PC_PDB_2019 0x142a0c130: fCombatRangedTargetCloseOffsensiveMult. One definition, two functions: its dynamic initializer 0x142a0c130 and its atexit
// destructor 0x142b8d410.
SettingT<GameSettingCollection> fCombatRangedTargetCloseOffsensiveMult("fCombatRangedTargetCloseOffsensiveMult", 1.0f);
}   // namespace ns_init_fCombatRangedTargetCloseOffsensiveMult

// @f4 0x142a0c210
namespace ns_init_fCombatRangedThrowChanceMin {
// src: PC_PDB_2019 0x142a0c210: fCombatRangedThrowChanceMin. One definition, two functions: its dynamic initializer 0x142a0c210 and its atexit
// destructor 0x142b8d490.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMin("fCombatRangedThrowChanceMin", 0.0f);
}   // namespace ns_init_fCombatRangedThrowChanceMin

// @f4 0x142a0c280
namespace ns_init_fCombatRangedThrowChanceMultInitial {
// src: PC_PDB_2019 0x142a0c280: fCombatRangedThrowChanceMultInitial. One definition, two functions: its dynamic initializer 0x142a0c280 and its atexit
// destructor 0x142b8d4d0.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMultInitial("fCombatRangedThrowChanceMultInitial", 8.0f);
}   // namespace ns_init_fCombatRangedThrowChanceMultInitial

// @f4 0x142a0c2f0
namespace ns_init_fCombatRangedThrowChanceMultLimited {
// src: PC_PDB_2019 0x142a0c2f0: fCombatRangedThrowChanceMultLimited. One definition, two functions: its dynamic initializer 0x142a0c2f0 and its atexit
// destructor 0x142b8d510.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMultLimited("fCombatRangedThrowChanceMultLimited", 0.5f);
}   // namespace ns_init_fCombatRangedThrowChanceMultLimited

// @f4 0x142a0c360
namespace ns_init_fCombatRangedThrowChanceMultMax {
// src: PC_PDB_2019 0x142a0c360: fCombatRangedThrowChanceMultMax. One definition, two functions: its dynamic initializer 0x142a0c360 and its atexit
// destructor 0x142b8d550.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMultMax("fCombatRangedThrowChanceMultMax", 10.0f);
}   // namespace ns_init_fCombatRangedThrowChanceMultMax

// @f4 0x142a0c3d0
namespace ns_init_fCombatRangedThrowChanceMultMin {
// src: PC_PDB_2019 0x142a0c3d0: fCombatRangedThrowChanceMultMin. One definition, two functions: its dynamic initializer 0x142a0c3d0 and its atexit
// destructor 0x142b8d590.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMultMin("fCombatRangedThrowChanceMultMin", 1.0f);
}   // namespace ns_init_fCombatRangedThrowChanceMultMin

// @f4 0x142a0c440
namespace ns_init_fCombatRangedThrowChanceMultTimeMax {
// src: PC_PDB_2019 0x142a0c440: fCombatRangedThrowChanceMultTimeMax. One definition, two functions: its dynamic initializer 0x142a0c440 and its atexit
// destructor 0x142b8d5d0.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMultTimeMax("fCombatRangedThrowChanceMultTimeMax", 15.0f);
}   // namespace ns_init_fCombatRangedThrowChanceMultTimeMax

// @f4 0x142a0c4b0
namespace ns_init_fCombatRangedThrowChanceMultTimeMin {
// src: PC_PDB_2019 0x142a0c4b0: fCombatRangedThrowChanceMultTimeMin. One definition, two functions: its dynamic initializer 0x142a0c4b0 and its atexit
// destructor 0x142b8d610.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMultTimeMin("fCombatRangedThrowChanceMultTimeMin", 2.5f);
}   // namespace ns_init_fCombatRangedThrowChanceMultTimeMin

// @f4 0x142a0c520
namespace ns_init_fCombatRangedThrowDelay {
// src: PC_PDB_2019 0x142a0c520: fCombatRangedThrowDelay. One definition, two functions: its dynamic initializer 0x142a0c520 and its atexit
// destructor 0x142b8d650.
SettingT<GameSettingCollection> fCombatRangedThrowDelay("fCombatRangedThrowDelay", 5.0f);
}   // namespace ns_init_fCombatRangedThrowDelay

// @f4 0x142a0c590
namespace ns_init_fCombatRangedThrowMinimumRange {
// src: PC_PDB_2019 0x142a0c590: fCombatRangedThrowMinimumRange. One definition, two functions: its dynamic initializer 0x142a0c590 and its atexit
// destructor 0x142b8d690.
SettingT<GameSettingCollection> fCombatRangedThrowMinimumRange("fCombatRangedThrowMinimumRange", 384.0f);
}   // namespace ns_init_fCombatRangedThrowMinimumRange

// @f4 0x142a0c600
namespace ns_init_fCombatRangedThrowProjectileFiringArc {
// src: PC_PDB_2019 0x142a0c600: fCombatRangedThrowProjectileFiringArc. One definition, two functions: its dynamic initializer 0x142a0c600 and its atexit
// destructor 0x142b8d6d0.
SettingT<GameSettingCollection> fCombatRangedThrowProjectileFiringArc("fCombatRangedThrowProjectileFiringArc", 90.0f);
}   // namespace ns_init_fCombatRangedThrowProjectileFiringArc

// @f4 0x142a0c670
namespace ns_init_fCombatRangedThrowUnreachableDelay {
// src: PC_PDB_2019 0x142a0c670: fCombatRangedThrowUnreachableDelay. One definition, two functions: its dynamic initializer 0x142a0c670 and its atexit
// destructor 0x142b8d710.
SettingT<GameSettingCollection> fCombatRangedThrowUnreachableDelay("fCombatRangedThrowUnreachableDelay", 2.5f);
}   // namespace ns_init_fCombatRangedThrowUnreachableDelay

// @f4 0x142a0c6e0
namespace ns_init_fCombatRestoreHealthPercentMax {
// src: PC_PDB_2019 0x142a0c6e0: fCombatRestoreHealthPercentMax. One definition, two functions: its dynamic initializer 0x142a0c6e0 and its atexit
// destructor 0x142b8d750.
SettingT<GameSettingCollection> fCombatRestoreHealthPercentMax("fCombatRestoreHealthPercentMax", 0.5f);
}   // namespace ns_init_fCombatRestoreHealthPercentMax

// @f4 0x142a0c750
namespace ns_init_fCombatRestoreHealthPercentMin {
// src: PC_PDB_2019 0x142a0c750: fCombatRestoreHealthPercentMin. One definition, two functions: its dynamic initializer 0x142a0c750 and its atexit
// destructor 0x142b8d790.
SettingT<GameSettingCollection> fCombatRestoreHealthPercentMin("fCombatRestoreHealthPercentMin", 0.0f);
}   // namespace ns_init_fCombatRestoreHealthPercentMin

// @f4 0x142a0c7c0
namespace ns_init_fCombatRestoreHealthRestrictTime {
// src: PC_PDB_2019 0x142a0c7c0: fCombatRestoreHealthRestrictTime. One definition, two functions: its dynamic initializer 0x142a0c7c0 and its atexit
// destructor 0x142b8d7d0.
SettingT<GameSettingCollection> fCombatRestoreHealthRestrictTime("fCombatRestoreHealthRestrictTime", 15.0f);
}   // namespace ns_init_fCombatRestoreHealthRestrictTime

// @f4 0x142a0c830
namespace ns_init_fCombatRestoreStopCastThreshold {
// src: PC_PDB_2019 0x142a0c830: fCombatRestoreStopCastThreshold. One definition, two functions: its dynamic initializer 0x142a0c830 and its atexit
// destructor 0x142b8d810.
SettingT<GameSettingCollection> fCombatRestoreStopCastThreshold("fCombatRestoreStopCastThreshold", 0.25f);
}   // namespace ns_init_fCombatRestoreStopCastThreshold

// @f4 0x142a0c8a0
namespace ns_init_fCombatRetargetAttackChanceMax {
// src: PC_PDB_2019 0x142a0c8a0: fCombatRetargetAttackChanceMax. One definition, two functions: its dynamic initializer 0x142a0c8a0 and its atexit
// destructor 0x142b8d850.
SettingT<GameSettingCollection> fCombatRetargetAttackChanceMax("fCombatRetargetAttackChanceMax", 1.0f);
}   // namespace ns_init_fCombatRetargetAttackChanceMax

// @f4 0x142a0c910
namespace ns_init_fCombatRetargetAttackChanceMin {
// src: PC_PDB_2019 0x142a0c910: fCombatRetargetAttackChanceMin. One definition, two functions: its dynamic initializer 0x142a0c910 and its atexit
// destructor 0x142b8d890.
SettingT<GameSettingCollection> fCombatRetargetAttackChanceMin("fCombatRetargetAttackChanceMin", 0.025f);
}   // namespace ns_init_fCombatRetargetAttackChanceMin

// @f4 0x142a0c980
namespace ns_init_fCombatReturnToCombatAreaRetryTime {
// src: PC_PDB_2019 0x142a0c980: fCombatReturnToCombatAreaRetryTime. One definition, two functions: its dynamic initializer 0x142a0c980 and its atexit
// destructor 0x142b8d8d0.
SettingT<GameSettingCollection> fCombatReturnToCombatAreaRetryTime("fCombatReturnToCombatAreaRetryTime", 1.0f);
}   // namespace ns_init_fCombatReturnToCombatAreaRetryTime

// @f4 0x142a0c9f0
namespace ns_init_fCombatSearchAreaUpdateTime {
// src: PC_PDB_2019 0x142a0c9f0: fCombatSearchAreaUpdateTime. One definition, two functions: its dynamic initializer 0x142a0c9f0 and its atexit
// destructor 0x142b8d910.
SettingT<GameSettingCollection> fCombatSearchAreaUpdateTime("fCombatSearchAreaUpdateTime", 5.0f);
}   // namespace ns_init_fCombatSearchAreaUpdateTime

// @f4 0x142a0ca60
namespace ns_init_fCombatSearchCenterRadius {
// src: PC_PDB_2019 0x142a0ca60: fCombatSearchCenterRadius. One definition, two functions: its dynamic initializer 0x142a0ca60 and its atexit
// destructor 0x142b8d950.
SettingT<GameSettingCollection> fCombatSearchCenterRadius("fCombatSearchCenterRadius", 128.0f);
}   // namespace ns_init_fCombatSearchCenterRadius

// @f4 0x142a0cad0
namespace ns_init_fCombatSearchCheckDestinationCoverDistance {
// src: PC_PDB_2019 0x142a0cad0: fCombatSearchCheckDestinationCoverDistance. One definition, two functions: its dynamic initializer 0x142a0cad0 and its atexit
// destructor 0x142b8d990.
SettingT<GameSettingCollection> fCombatSearchCheckDestinationCoverDistance("fCombatSearchCheckDestinationCoverDistance", 512.0f);
}   // namespace ns_init_fCombatSearchCheckDestinationCoverDistance

// @f4 0x142a0cd00
namespace ns_init_fCombatSearchCheckInterruptDelayTime {
// src: PC_PDB_2019 0x142a0cd00: fCombatSearchCheckInterruptDelayTime. One definition, two functions: its dynamic initializer 0x142a0cd00 and its atexit
// destructor 0x142b8dad0.
SettingT<GameSettingCollection> fCombatSearchCheckInterruptDelayTime("fCombatSearchCheckInterruptDelayTime", 0.5f);
}   // namespace ns_init_fCombatSearchCheckInterruptDelayTime

// @f4 0x142a0cd70
namespace ns_init_fCombatSearchCheckInterruptInitialTime {
// src: PC_PDB_2019 0x142a0cd70: fCombatSearchCheckInterruptInitialTime. One definition, two functions: its dynamic initializer 0x142a0cd70 and its atexit
// destructor 0x142b8db10.
SettingT<GameSettingCollection> fCombatSearchCheckInterruptInitialTime("fCombatSearchCheckInterruptInitialTime", 1.5f);
}   // namespace ns_init_fCombatSearchCheckInterruptInitialTime

// @f4 0x142a0ce50
namespace ns_init_fCombatSearchDoorDistance {
// src: PC_PDB_2019 0x142a0ce50: fCombatSearchDoorDistance. One definition, two functions: its dynamic initializer 0x142a0ce50 and its atexit
// destructor 0x142b8db90.
SettingT<GameSettingCollection> fCombatSearchDoorDistance("fCombatSearchDoorDistance", 384.0f);
}   // namespace ns_init_fCombatSearchDoorDistance

// @f4 0x142a0cec0
namespace ns_init_fCombatSearchDoorDistanceLow {
// src: PC_PDB_2019 0x142a0cec0: fCombatSearchDoorDistanceLow. One definition, two functions: its dynamic initializer 0x142a0cec0 and its atexit
// destructor 0x142b8dbd0.
SettingT<GameSettingCollection> fCombatSearchDoorDistanceLow("fCombatSearchDoorDistanceLow", 4096.0f);
}   // namespace ns_init_fCombatSearchDoorDistanceLow

// @f4 0x142a0cf30
namespace ns_init_fCombatSearchDoorSearchDistance {
// src: PC_PDB_2019 0x142a0cf30: fCombatSearchDoorSearchDistance. One definition, two functions: its dynamic initializer 0x142a0cf30 and its atexit
// destructor 0x142b8dc10.
SettingT<GameSettingCollection> fCombatSearchDoorSearchDistance("fCombatSearchDoorSearchDistance", 1024.0f);
}   // namespace ns_init_fCombatSearchDoorSearchDistance

// @f4 0x142a0cfa0
namespace ns_init_fCombatSearchDoorSearchRadius {
// src: PC_PDB_2019 0x142a0cfa0: fCombatSearchDoorSearchRadius. One definition, two functions: its dynamic initializer 0x142a0cfa0 and its atexit
// destructor 0x142b8dc50.
SettingT<GameSettingCollection> fCombatSearchDoorSearchRadius("fCombatSearchDoorSearchRadius", 512.0f);
}   // namespace ns_init_fCombatSearchDoorSearchRadius

// @f4 0x142a0d010
namespace ns_init_fCombatSearchExteriorRadiusMax {
// src: PC_PDB_2019 0x142a0d010: fCombatSearchExteriorRadiusMax. One definition, two functions: its dynamic initializer 0x142a0d010 and its atexit
// destructor 0x142b8dc90.
SettingT<GameSettingCollection> fCombatSearchExteriorRadiusMax("fCombatSearchExteriorRadiusMax", 3072.0f);
}   // namespace ns_init_fCombatSearchExteriorRadiusMax

// @f4 0x142a0d080
namespace ns_init_fCombatSearchExteriorRadiusMin {
// src: PC_PDB_2019 0x142a0d080: fCombatSearchExteriorRadiusMin. One definition, two functions: its dynamic initializer 0x142a0d080 and its atexit
// destructor 0x142b8dcd0.
SettingT<GameSettingCollection> fCombatSearchExteriorRadiusMin("fCombatSearchExteriorRadiusMin", 1536.0f);
}   // namespace ns_init_fCombatSearchExteriorRadiusMin

// @f4 0x142a0d160
namespace ns_init_fCombatSearchIgnoreLocationRadius {
// src: PC_PDB_2019 0x142a0d160: fCombatSearchIgnoreLocationRadius. One definition, two functions: its dynamic initializer 0x142a0d160 and its atexit
// destructor 0x142b8dd50.
SettingT<GameSettingCollection> fCombatSearchIgnoreLocationRadius("fCombatSearchIgnoreLocationRadius", 384.0f);
}   // namespace ns_init_fCombatSearchIgnoreLocationRadius

// @f4 0x142a0d1d0
namespace ns_init_fCombatSearchInteriorRadiusMax {
// src: PC_PDB_2019 0x142a0d1d0: fCombatSearchInteriorRadiusMax. One definition, two functions: its dynamic initializer 0x142a0d1d0 and its atexit
// destructor 0x142b8dd90.
SettingT<GameSettingCollection> fCombatSearchInteriorRadiusMax("fCombatSearchInteriorRadiusMax", 1536.0f);
}   // namespace ns_init_fCombatSearchInteriorRadiusMax

// @f4 0x142a0d240
namespace ns_init_fCombatSearchInteriorRadiusMin {
// src: PC_PDB_2019 0x142a0d240: fCombatSearchInteriorRadiusMin. One definition, two functions: its dynamic initializer 0x142a0d240 and its atexit
// destructor 0x142b8ddd0.
SettingT<GameSettingCollection> fCombatSearchInteriorRadiusMin("fCombatSearchInteriorRadiusMin", 768.0f);
}   // namespace ns_init_fCombatSearchInteriorRadiusMin

// @f4 0x142a0d2b0
namespace ns_init_fCombatSearchInvestigateTime {
// src: PC_PDB_2019 0x142a0d2b0: fCombatSearchInvestigateTime. One definition, two functions: its dynamic initializer 0x142a0d2b0 and its atexit
// destructor 0x142b8de10.
SettingT<GameSettingCollection> fCombatSearchInvestigateTime("fCombatSearchInvestigateTime", 2.5f);
}   // namespace ns_init_fCombatSearchInvestigateTime

// @f4 0x142a0d320
namespace ns_init_fCombatSearchLocationAlertTargetScore {
// src: PC_PDB_2019 0x142a0d320: fCombatSearchLocationAlertTargetScore. One definition, two functions: its dynamic initializer 0x142a0d320 and its atexit
// destructor 0x142b8de50.
SettingT<GameSettingCollection> fCombatSearchLocationAlertTargetScore("fCombatSearchLocationAlertTargetScore", 15.0f);
}   // namespace ns_init_fCombatSearchLocationAlertTargetScore

// @f4 0x142a0d390
namespace ns_init_fCombatSearchLocationAttackHeardRadius {
// src: PC_PDB_2019 0x142a0d390: fCombatSearchLocationAttackHeardRadius. One definition, two functions: its dynamic initializer 0x142a0d390 and its atexit
// destructor 0x142b8de90.
SettingT<GameSettingCollection> fCombatSearchLocationAttackHeardRadius("fCombatSearchLocationAttackHeardRadius", 512.0f);
}   // namespace ns_init_fCombatSearchLocationAttackHeardRadius

// @f4 0x142a0d470
namespace ns_init_fCombatSearchLocationAttackInitialRadius {
// src: PC_PDB_2019 0x142a0d470: fCombatSearchLocationAttackInitialRadius. One definition, two functions: its dynamic initializer 0x142a0d470 and its atexit
// destructor 0x142b8df10.
SettingT<GameSettingCollection> fCombatSearchLocationAttackInitialRadius("fCombatSearchLocationAttackInitialRadius", 1536.0f);
}   // namespace ns_init_fCombatSearchLocationAttackInitialRadius

// @f4 0x142a0d4e0
namespace ns_init_fCombatSearchLocationAttackKilledRadius {
// src: PC_PDB_2019 0x142a0d4e0: fCombatSearchLocationAttackKilledRadius. One definition, two functions: its dynamic initializer 0x142a0d4e0 and its atexit
// destructor 0x142b8df50.
SettingT<GameSettingCollection> fCombatSearchLocationAttackKilledRadius("fCombatSearchLocationAttackKilledRadius", 256.0f);
}   // namespace ns_init_fCombatSearchLocationAttackKilledRadius

// @f4 0x142a0d5c0
namespace ns_init_fCombatSearchLocationAttackSeenRadius {
// src: PC_PDB_2019 0x142a0d5c0: fCombatSearchLocationAttackSeenRadius. One definition, two functions: its dynamic initializer 0x142a0d5c0 and its atexit
// destructor 0x142b8dfd0.
SettingT<GameSettingCollection> fCombatSearchLocationAttackSeenRadius("fCombatSearchLocationAttackSeenRadius", 256.0f);
}   // namespace ns_init_fCombatSearchLocationAttackSeenRadius

// @f4 0x142a0d630
namespace ns_init_fCombatSearchLocationCheckDistance {
// src: PC_PDB_2019 0x142a0d630: fCombatSearchLocationCheckDistance. One definition, two functions: its dynamic initializer 0x142a0d630 and its atexit
// destructor 0x142b8e010.
SettingT<GameSettingCollection> fCombatSearchLocationCheckDistance("fCombatSearchLocationCheckDistance", 512.0f);
}   // namespace ns_init_fCombatSearchLocationCheckDistance

// @f4 0x142a0d6a0
namespace ns_init_fCombatSearchLocationCheckTime {
// src: PC_PDB_2019 0x142a0d6a0: fCombatSearchLocationCheckTime. One definition, two functions: its dynamic initializer 0x142a0d6a0 and its atexit
// destructor 0x142b8e050.
SettingT<GameSettingCollection> fCombatSearchLocationCheckTime("fCombatSearchLocationCheckTime", 1.0f);
}   // namespace ns_init_fCombatSearchLocationCheckTime

// @f4 0x142a0d710
namespace ns_init_fCombatSearchLocationCoverActiveDistance {
// src: PC_PDB_2019 0x142a0d710: fCombatSearchLocationCoverActiveDistance. One definition, two functions: its dynamic initializer 0x142a0d710 and its atexit
// destructor 0x142b8e090.
SettingT<GameSettingCollection> fCombatSearchLocationCoverActiveDistance("fCombatSearchLocationCoverActiveDistance", 1280.0f);
}   // namespace ns_init_fCombatSearchLocationCoverActiveDistance

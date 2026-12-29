// Functions of shared/formulas/CombatAIFormulas_Settings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429ec2c0
// src: PC_PDB_2019 0x1429ec2c0: bCombatChargingAimPowerAttacks. One definition, two functions: its dynamic initializer 0x1429ec2c0 and its atexit
// destructor 0x142b7b050.
SettingT<GameSettingCollection> bCombatChargingAimPowerAttacks("bCombatChargingAimPowerAttacks", true);

// @f4 0x1429ec320
// src: PC_PDB_2019 0x1429ec320: bCombatFurnitureShouldReload. One definition, two functions: its dynamic initializer 0x1429ec320 and its atexit
// destructor 0x142b7b090.
SettingT<GameSettingCollection> bCombatFurnitureShouldReload("bCombatFurnitureShouldReload", false);

// @f4 0x1429ec380
// src: PC_PDB_2019 0x1429ec380: fCombatAcquireArmorFindBatteryDistance. One definition, two functions: its dynamic initializer 0x1429ec380 and its atexit
// destructor 0x142b7b0d0.
SettingT<GameSettingCollection> fCombatAcquireArmorFindBatteryDistance("fCombatAcquireArmorFindBatteryDistance", 384.0f);

// @f4 0x1429ec3f0
// src: PC_PDB_2019 0x1429ec3f0: fCombatAcquireItemPickupAnimationDelay. One definition, two functions: its dynamic initializer 0x1429ec3f0 and its atexit
// destructor 0x142b7b110.
SettingT<GameSettingCollection> fCombatAcquireItemPickupAnimationDelay("fCombatAcquireItemPickupAnimationDelay", 0.0f);

// @f4 0x1429eca10
// src: PC_PDB_2019 0x1429eca10: fCombatAcquireObjectOptimalRangeOffset. One definition, two functions: its dynamic initializer 0x1429eca10 and its atexit
// destructor 0x142b7b490.
SettingT<GameSettingCollection> fCombatAcquireObjectOptimalRangeOffset("fCombatAcquireObjectOptimalRangeOffset", 384.0f);

// @f4 0x1429f3380
// src: PC_PDB_2019 0x1429f3380: fCombatChargingFlipThrowPopUpSpeed. One definition, two functions: its dynamic initializer 0x1429f3380 and its atexit
// destructor 0x142b7f0d0.
SettingT<GameSettingCollection> fCombatChargingFlipThrowPopUpSpeed("fCombatChargingfFlipThrowPopUpSpeed", 400.0f);

// @f4 0x1429f33f0
// src: PC_PDB_2019 0x1429f33f0: fCombatChargingFlipThrowPopUpTime. One definition, two functions: its dynamic initializer 0x1429f33f0 and its atexit
// destructor 0x142b7f110.
SettingT<GameSettingCollection> fCombatChargingFlipThrowPopUpTime("fCombatChargingfFlipThrowPopUpTime", 0.1f);

// @f4 0x1429f3620
// src: PC_PDB_2019 0x1429f3620: fCombatChargingFlipThrowRecheckPathTime. One definition, two functions: its dynamic initializer 0x1429f3620 and its atexit
// destructor 0x142b7f250.
SettingT<GameSettingCollection> fCombatChargingFlipThrowRecheckPathTime("fCombatChargingFlipThrowRecheckPathTime", 1.0f);

// @f4 0x1429f3770
// src: PC_PDB_2019 0x1429f3770: fCombatChargingGoCloseIfNotHittingTime. One definition, two functions: its dynamic initializer 0x1429f3770 and its atexit
// destructor 0x142b7f310.
SettingT<GameSettingCollection> fCombatChargingGoCloseIfNotHittingTime("fCombatChargingGoCloseIfNotHittingTime", 6.0f);

// @f4 0x1429f37e0
// src: PC_PDB_2019 0x1429f37e0: fCombatChargingGoalAngleFarMax. One definition, two functions: its dynamic initializer 0x1429f37e0 and its atexit
// destructor 0x142b7f350.
SettingT<GameSettingCollection> fCombatChargingGoalAngleFarMax("fCombatChargingGoalAngleFarMax", 30.0f);

// @f4 0x1429f3850
// src: PC_PDB_2019 0x1429f3850: fCombatChargingGoalAngleFarMaxDistance. One definition, two functions: its dynamic initializer 0x1429f3850 and its atexit
// destructor 0x142b7f390.
SettingT<GameSettingCollection> fCombatChargingGoalAngleFarMaxDistance("fCombatChargingGoalAngleFarMaxDistance", 1024.0f);

// @f4 0x1429f38c0
// src: PC_PDB_2019 0x1429f38c0: fCombatChargingGoalAngleFarMin. One definition, two functions: its dynamic initializer 0x1429f38c0 and its atexit
// destructor 0x142b7f3d0.
SettingT<GameSettingCollection> fCombatChargingGoalAngleFarMin("fCombatChargingGoalAngleFarMin", 10.0f);

// @f4 0x1429f3af0
// src: PC_PDB_2019 0x1429f3af0: fCombatChargingGoalCheckDistanceMult. One definition, two functions: its dynamic initializer 0x1429f3af0 and its atexit
// destructor 0x142b7f510.
SettingT<GameSettingCollection> fCombatChargingGoalCheckDistanceMult("fCombatChargingGoalCheckDistanceMult", 0.75f);

// @f4 0x1429f3bd0
// src: PC_PDB_2019 0x1429f3bd0: fCombatChargingLocationGridSize. One definition, two functions: its dynamic initializer 0x1429f3bd0 and its atexit
// destructor 0x142b7f590.
SettingT<GameSettingCollection> fCombatChargingLocationGridSize("fCombatChargingLocationGridSize", 32.0f);

// @f4 0x1429f3d90
// src: PC_PDB_2019 0x1429f3d90: fCombatChargingProblematicTargetIgnoreSeconds. One definition, two functions: its dynamic initializer 0x1429f3d90 and its atexit
// destructor 0x142b7f690.
SettingT<GameSettingCollection> fCombatChargingProblematicTargetIgnoreSeconds("fCombatChargingProblematicTargetIgnoreSeconds", 5.0f);

// @f4 0x1429f4030
// src: PC_PDB_2019 0x1429f4030: fCombatChargingSideswipePosAngleSpread. One definition, two functions: its dynamic initializer 0x1429f4030 and its atexit
// destructor 0x142b7f810.
SettingT<GameSettingCollection> fCombatChargingSideswipePosAngleSpread("fCombatChargingSideswipePosAngleSpread", 15.0f);

// @f4 0x1429f40a0
// src: PC_PDB_2019 0x1429f40a0: fCombatChargingSideswipeRechargeRadius. One definition, two functions: its dynamic initializer 0x1429f40a0 and its atexit
// destructor 0x142b7f850.
SettingT<GameSettingCollection> fCombatChargingSideswipeRechargeRadius("fCombatChargingSideswipeRechargeRadius", 280.0f);

// @f4 0x1429f4110
// src: PC_PDB_2019 0x1429f4110: fCombatChargingSideswipeRechargeTime. One definition, two functions: its dynamic initializer 0x1429f4110 and its atexit
// destructor 0x142b7f890.
SettingT<GameSettingCollection> fCombatChargingSideswipeRechargeTime("fCombatChargingSideswipeRechargeTime", 1.5f);

// @f4 0x1429f4180
// src: PC_PDB_2019 0x1429f4180: fCombatChargingSideswipeRelentTime. One definition, two functions: its dynamic initializer 0x1429f4180 and its atexit
// destructor 0x142b7f8d0.
SettingT<GameSettingCollection> fCombatChargingSideswipeRelentTime("fCombatChargingSideswipeRelentTime", 2.0f);

// @f4 0x1429f41f0
// src: PC_PDB_2019 0x1429f41f0: fCombatChargingSprintAlwaysRange. One definition, two functions: its dynamic initializer 0x1429f41f0 and its atexit
// destructor 0x142b7f910.
SettingT<GameSettingCollection> fCombatChargingSprintAlwaysRange("fCombatChargingSprintAlwaysRange", 1200.0f);

// @f4 0x1429f42d0
// src: PC_PDB_2019 0x1429f42d0: fCombatChargingSprintGoalRadiusMult. One definition, two functions: its dynamic initializer 0x1429f42d0 and its atexit
// destructor 0x142b7f990.
SettingT<GameSettingCollection> fCombatChargingSprintGoalRadiusMult("fCombatChargingSprintGoalRadiusMult", 2.0f);

// @f4 0x1429f43b0
// src: PC_PDB_2019 0x1429f43b0: fCombatChargingStepDistanceMax. One definition, two functions: its dynamic initializer 0x1429f43b0 and its atexit
// destructor 0x142b7fa10.
SettingT<GameSettingCollection> fCombatChargingStepDistanceMax("fCombatChargingStepDistanceMax", 384.0f);

// @f4 0x1429f4420
// src: PC_PDB_2019 0x1429f4420: fCombatChargingStepDistanceMin. One definition, two functions: its dynamic initializer 0x1429f4420 and its atexit
// destructor 0x142b7fa50.
SettingT<GameSettingCollection> fCombatChargingStepDistanceMin("fCombatChargingStepDistanceMin", 96.0f);

// @f4 0x1429f4500
// src: PC_PDB_2019 0x1429f4500: fCombatChargingTargetMovedRepathScale. One definition, two functions: its dynamic initializer 0x1429f4500 and its atexit
// destructor 0x142b7fad0.
SettingT<GameSettingCollection> fCombatChargingTargetMovedRepathScale("fCombatChargingTargetMovedRepathScale", 1.0f);

// @f4 0x1429f46c0
// src: PC_PDB_2019 0x1429f46c0: fCombatCheckRangedTargetInitialUpdateTime. One definition, two functions: its dynamic initializer 0x1429f46c0 and its atexit
// destructor 0x142b7fbd0.
SettingT<GameSettingCollection> fCombatCheckRangedTargetInitialUpdateTime("fCombatCheckRangedTargetInitialUpdateTime", 0.25f);

// @f4 0x1429f4810
// src: PC_PDB_2019 0x1429f4810: fCombatCheckRangedTargetUpdateTime. One definition, two functions: its dynamic initializer 0x1429f4810 and its atexit
// destructor 0x142b7fc90.
SettingT<GameSettingCollection> fCombatCheckRangedTargetUpdateTime("fCombatCheckRangedTargetUpdateTime", 0.25f);

// @f4 0x1429f48f0
// src: PC_PDB_2019 0x1429f48f0: fCombatCircleAngleMin. One definition, two functions: its dynamic initializer 0x1429f48f0 and its atexit
// destructor 0x142b7fd10.
SettingT<GameSettingCollection> fCombatCircleAngleMin("fCombatCircleAngleMin", 30.0f);

// @f4 0x1429f4960
// src: PC_PDB_2019 0x1429f4960: fCombatCircleAnglePlayerMult. One definition, two functions: its dynamic initializer 0x1429f4960 and its atexit
// destructor 0x142b7fd50.
SettingT<GameSettingCollection> fCombatCircleAnglePlayerMult("fCombatCircleAnglePlayerMult", 0.75f);

// @f4 0x1429f4f10
// src: PC_PDB_2019 0x1429f4f10: fCombatClusterChooseDirectionThreshold. One definition, two functions: its dynamic initializer 0x1429f4f10 and its atexit
// destructor 0x142b80090.
SettingT<GameSettingCollection> fCombatClusterChooseDirectionThreshold("fCombatClusterChooseDirectionThreshold", 0.5f);

// @f4 0x1429f51b0
// src: PC_PDB_2019 0x1429f51b0: fCombatClusterDistanceMultSingleCluster. One definition, two functions: its dynamic initializer 0x1429f51b0 and its atexit
// destructor 0x142b80210.
SettingT<GameSettingCollection> fCombatClusterDistanceMultSingleCluster("fCombatClusterDistanceMultSingleCluster", 0.75f);

// @f4 0x1429f5370
// src: PC_PDB_2019 0x1429f5370: fCombatContinuousAttackInitialUpdateTime. One definition, two functions: its dynamic initializer 0x1429f5370 and its atexit
// destructor 0x142b80310.
SettingT<GameSettingCollection> fCombatContinuousAttackInitialUpdateTime("fCombatContinuousAttackInitialUpdateTime", 2.0f);

// @f4 0x1429f53e0
// src: PC_PDB_2019 0x1429f53e0: fCombatContinuousAttackTime. One definition, two functions: its dynamic initializer 0x1429f53e0 and its atexit
// destructor 0x142b80350.
SettingT<GameSettingCollection> fCombatContinuousAttackTime("fCombatContinuousAttackTime", 1.5f);

// @f4 0x1429f5680
// src: PC_PDB_2019 0x1429f5680: fCombatCoverAdvanceChanceMax. One definition, two functions: its dynamic initializer 0x1429f5680 and its atexit
// destructor 0x142b804d0.
SettingT<GameSettingCollection> fCombatCoverAdvanceChanceMax("fCombatCoverAdvanceChanceMax", 0.75f);

// @f4 0x1429f5990
// src: PC_PDB_2019 0x1429f5990: fCombatCoverAdvanceOptimalRangeChanceMin. One definition, two functions: its dynamic initializer 0x1429f5990 and its atexit
// destructor 0x142b80690.
SettingT<GameSettingCollection> fCombatCoverAdvanceOptimalRangeChanceMin("fCombatCoverAdvanceOptimalRangeChanceMin", 1.0f);

// @f4 0x1429f5a00
// src: PC_PDB_2019 0x1429f5a00: fCombatCoverAdvanceOptimalRangeMult. One definition, two functions: its dynamic initializer 0x1429f5a00 and its atexit
// destructor 0x142b806d0.
SettingT<GameSettingCollection> fCombatCoverAdvanceOptimalRangeMult("fCombatCoverAdvanceOptimalRangeMult", 0.75f);

// @f4 0x1429f5c30
// src: PC_PDB_2019 0x1429f5c30: fCombatCoverAdvanceSearchRadiusOffset. One definition, two functions: its dynamic initializer 0x1429f5c30 and its atexit
// destructor 0x142b80810.
SettingT<GameSettingCollection> fCombatCoverAdvanceSearchRadiusOffset("fCombatCoverAdvanceSearchRadiusOffset", 256.0f);

// @f4 0x1429f5ca0
// src: PC_PDB_2019 0x1429f5ca0: fCombatCoverAdvanceTargetAimAngle. One definition, two functions: its dynamic initializer 0x1429f5ca0 and its atexit
// destructor 0x142b80850.
SettingT<GameSettingCollection> fCombatCoverAdvanceTargetAimAngle("fCombatCoverAdvanceTargetAimAngle", 30.0f);

// @f4 0x1429f5d10
// src: PC_PDB_2019 0x1429f5d10: fCombatCoverAdvanceThreatenedBonus. One definition, two functions: its dynamic initializer 0x1429f5d10 and its atexit
// destructor 0x142b80890.
SettingT<GameSettingCollection> fCombatCoverAdvanceThreatenedBonus("fCombatCoverAdvanceThreatenedBonus", 0.33f);

// @f4 0x1429f5d80
// src: PC_PDB_2019 0x1429f5d80: fCombatCoverAimHeadingAngle. One definition, two functions: its dynamic initializer 0x1429f5d80 and its atexit
// destructor 0x142b808d0.
SettingT<GameSettingCollection> fCombatCoverAimHeadingAngle("fCombatCoverAimHeadingAngle", 65.0f);

// @f4 0x1429f5df0
// src: PC_PDB_2019 0x1429f5df0: fCombatCoverAttackCheckAttackTime. One definition, two functions: its dynamic initializer 0x1429f5df0 and its atexit
// destructor 0x142b80910.
SettingT<GameSettingCollection> fCombatCoverAttackCheckAttackTime("fCombatCoverAttackCheckAttackTime", 0.25f);

// @f4 0x1429f5e60
// src: PC_PDB_2019 0x1429f5e60: fCombatCoverAttackFailedMaxWaitTime. One definition, two functions: its dynamic initializer 0x1429f5e60 and its atexit
// destructor 0x142b80950.
SettingT<GameSettingCollection> fCombatCoverAttackFailedMaxWaitTime("fCombatCoverAttackFailedMaxWaitTime", 2.5f);

// @f4 0x1429f5ed0
// src: PC_PDB_2019 0x1429f5ed0: fCombatCoverAttackLocationInvalidAngleOffset. One definition, two functions: its dynamic initializer 0x1429f5ed0 and its atexit
// destructor 0x142b80990.
SettingT<GameSettingCollection> fCombatCoverAttackLocationInvalidAngleOffset("fCombatCoverAttackLocationInvalidAngleOffset", 10.0f);

// @f4 0x1429f5f40
// src: PC_PDB_2019 0x1429f5f40: fCombatCoverAttackLocationThreatenedAimAngle. One definition, two functions: its dynamic initializer 0x1429f5f40 and its atexit
// destructor 0x142b809d0.
SettingT<GameSettingCollection> fCombatCoverAttackLocationThreatenedAimAngle("fCombatCoverAttackLocationThreatenedAimAngle", 2.0f);

// @f4 0x1429f5fb0
// src: PC_PDB_2019 0x1429f5fb0: fCombatCoverAttackLocationThreatenedLastAttackTime. One definition, two functions: its dynamic initializer 0x1429f5fb0 and its atexit
// destructor 0x142b80a10.
SettingT<GameSettingCollection> fCombatCoverAttackLocationThreatenedLastAttackTime("fCombatCoverAttackLocationThreatenedLastAttackTime", 5.0f);

// @f4 0x1429f6020
// src: PC_PDB_2019 0x1429f6020: fCombatCoverAttackMaxWaitTime. One definition, two functions: its dynamic initializer 0x1429f6020 and its atexit
// destructor 0x142b80a50.
SettingT<GameSettingCollection> fCombatCoverAttackMaxWaitTime("fCombatCoverAttackMaxWaitTime", 4.0f);

// @f4 0x1429f6090
// src: PC_PDB_2019 0x1429f6090: fCombatCoverAttackOffsetDistance. One definition, two functions: its dynamic initializer 0x1429f6090 and its atexit
// destructor 0x142b80a90.
SettingT<GameSettingCollection> fCombatCoverAttackOffsetDistance("fCombatCoverAttackOffsetDistance", 16.0f);

// @f4 0x1429f6100
// src: PC_PDB_2019 0x1429f6100: fCombatCoverAttackOffsetInnerAngle. One definition, two functions: its dynamic initializer 0x1429f6100 and its atexit
// destructor 0x142b80ad0.
SettingT<GameSettingCollection> fCombatCoverAttackOffsetInnerAngle("fCombatCoverAttackOffsetInnerAngle", 30.0f);

// @f4 0x1429f6170
// src: PC_PDB_2019 0x1429f6170: fCombatCoverAttackOffsetOuterAngle. One definition, two functions: its dynamic initializer 0x1429f6170 and its atexit
// destructor 0x142b80b10.
SettingT<GameSettingCollection> fCombatCoverAttackOffsetOuterAngle("fCombatCoverAttackOffsetOuterAngle", 45.0f);

// @f4 0x1429f6250
// src: PC_PDB_2019 0x1429f6250: fCombatCoverAttackStopBlindFireChanceMax. One definition, two functions: its dynamic initializer 0x1429f6250 and its atexit
// destructor 0x142b80b90.
SettingT<GameSettingCollection> fCombatCoverAttackStopBlindFireChanceMax("fCombatCoverAttackStopBlindFireChanceMax", 0.75f);

// @f4 0x1429f62c0
// src: PC_PDB_2019 0x1429f62c0: fCombatCoverAttackStopBlindFireChanceMin. One definition, two functions: its dynamic initializer 0x1429f62c0 and its atexit
// destructor 0x142b80bd0.
SettingT<GameSettingCollection> fCombatCoverAttackStopBlindFireChanceMin("fCombatCoverAttackStopBlindFireChanceMin", 0.25f);

// @f4 0x1429f6330
// src: PC_PDB_2019 0x1429f6330: fCombatCoverAttackStopBlindFireTimeMax. One definition, two functions: its dynamic initializer 0x1429f6330 and its atexit
// destructor 0x142b80c10.
SettingT<GameSettingCollection> fCombatCoverAttackStopBlindFireTimeMax("fCombatCoverAttackStopBlindFireTimeMax", 5.0f);

// @f4 0x1429f63a0
// src: PC_PDB_2019 0x1429f63a0: fCombatCoverAttackStopBlindFireTimeMin. One definition, two functions: its dynamic initializer 0x1429f63a0 and its atexit
// destructor 0x142b80c50.
SettingT<GameSettingCollection> fCombatCoverAttackStopBlindFireTimeMin("fCombatCoverAttackStopBlindFireTimeMin", 2.5f);

// @f4 0x1429f6410
// src: PC_PDB_2019 0x1429f6410: fCombatCoverAttackStopChanceMax. One definition, two functions: its dynamic initializer 0x1429f6410 and its atexit
// destructor 0x142b80c90.
SettingT<GameSettingCollection> fCombatCoverAttackStopChanceMax("fCombatCoverAttackStopChanceMax", 0.75f);

// @f4 0x1429f6480
// src: PC_PDB_2019 0x1429f6480: fCombatCoverAttackStopChanceMin. One definition, two functions: its dynamic initializer 0x1429f6480 and its atexit
// destructor 0x142b80cd0.
SettingT<GameSettingCollection> fCombatCoverAttackStopChanceMin("fCombatCoverAttackStopChanceMin", 0.25f);

// @f4 0x1429f64f0
// src: PC_PDB_2019 0x1429f64f0: fCombatCoverAttackStopHealthPercentageMax. One definition, two functions: its dynamic initializer 0x1429f64f0 and its atexit
// destructor 0x142b80d10.
SettingT<GameSettingCollection> fCombatCoverAttackStopHealthPercentageMax("fCombatCoverAttackStopHealthPercentageMax", 0.25f);

// @f4 0x1429f6560
// src: PC_PDB_2019 0x1429f6560: fCombatCoverAttackStopHealthPercentageMin. One definition, two functions: its dynamic initializer 0x1429f6560 and its atexit
// destructor 0x142b80d50.
SettingT<GameSettingCollection> fCombatCoverAttackStopHealthPercentageMin("fCombatCoverAttackStopHealthPercentageMin", 0.05f);

// @f4 0x1429f65d0
// src: PC_PDB_2019 0x1429f65d0: fCombatCoverAttackStopTargetMinDistance. One definition, two functions: its dynamic initializer 0x1429f65d0 and its atexit
// destructor 0x142b80d90.
SettingT<GameSettingCollection> fCombatCoverAttackStopTargetMinDistance("fCombatCoverAttackStopTargetMinDistance", 384.0f);

// @f4 0x1429f6640
// src: PC_PDB_2019 0x1429f6640: fCombatCoverAttackStopWaitTimePercent. One definition, two functions: its dynamic initializer 0x1429f6640 and its atexit
// destructor 0x142b80dd0.
SettingT<GameSettingCollection> fCombatCoverAttackStopWaitTimePercent("fCombatCoverAttackStopWaitTimePercent", 0.5f);

// @f4 0x1429f66b0
// src: PC_PDB_2019 0x1429f66b0: fCombatCoverAttackTimeMax. One definition, two functions: its dynamic initializer 0x1429f66b0 and its atexit
// destructor 0x142b80e10.
SettingT<GameSettingCollection> fCombatCoverAttackTimeMax("fCombatCoverAttackTimeMax", 8.0f);

// @f4 0x1429f6720
// src: PC_PDB_2019 0x1429f6720: fCombatCoverAttackTimeMid. One definition, two functions: its dynamic initializer 0x1429f6720 and its atexit
// destructor 0x142b80e50.
SettingT<GameSettingCollection> fCombatCoverAttackTimeMid("fCombatCoverAttackTimeMid", 4.0f);

// @f4 0x1429f6790
// src: PC_PDB_2019 0x1429f6790: fCombatCoverAttackTimeMin. One definition, two functions: its dynamic initializer 0x1429f6790 and its atexit
// destructor 0x142b80e90.
SettingT<GameSettingCollection> fCombatCoverAttackTimeMin("fCombatCoverAttackTimeMin", 2.0f);

// @f4 0x1429f6800
// src: PC_PDB_2019 0x1429f6800: fCombatCoverAttackTimeVariance. One definition, two functions: its dynamic initializer 0x1429f6800 and its atexit
// destructor 0x142b80ed0.
SettingT<GameSettingCollection> fCombatCoverAttackTimeVariance("fCombatCoverAttackTimeVariance", 0.33f);

// @f4 0x1429f6870
// src: PC_PDB_2019 0x1429f6870: fCombatCoverAttackUpdateTime. One definition, two functions: its dynamic initializer 0x1429f6870 and its atexit
// destructor 0x142b80f10.
SettingT<GameSettingCollection> fCombatCoverAttackUpdateTime("fCombatCoverAttackUpdateTime", 0.25f);

// @f4 0x1429f68e0
// src: PC_PDB_2019 0x1429f68e0: fCombatCoverAttackedFromCoverRecently. One definition, two functions: its dynamic initializer 0x1429f68e0 and its atexit
// destructor 0x142b80f50.
SettingT<GameSettingCollection> fCombatCoverAttackedFromCoverRecently("fCombatCoverAttackedFromCoverRecently", 0.5f);

// @f4 0x1429f6950
// src: PC_PDB_2019 0x1429f6950: fCombatCoverAvoidTargetRadius. One definition, two functions: its dynamic initializer 0x1429f6950 and its atexit
// destructor 0x142b80f90.
SettingT<GameSettingCollection> fCombatCoverAvoidTargetRadius("fCombatCoverAvoidTargetRadius", 512.0f);

// @f4 0x1429f69c0
// src: PC_PDB_2019 0x1429f69c0: fCombatCoverAvoidTargetUnknownRadius. One definition, two functions: its dynamic initializer 0x1429f69c0 and its atexit
// destructor 0x142b80fd0.
SettingT<GameSettingCollection> fCombatCoverAvoidTargetUnknownRadius("fCombatCoverAvoidTargetUnknownRadius", 128.0f);

// @f4 0x1429f6a30
// src: PC_PDB_2019 0x1429f6a30: fCombatCoverBlindFireChanceBonusLastAttackedTime. One definition, two functions: its dynamic initializer 0x1429f6a30 and its atexit
// destructor 0x142b81010.
SettingT<GameSettingCollection> fCombatCoverBlindFireChanceBonusLastAttackedTime("fCombatCoverBlindFireChanceBonusLastAttackedTime", 5.0f);

// @f4 0x1429f6aa0
// src: PC_PDB_2019 0x1429f6aa0: fCombatCoverBlindFireChanceBonusMult. One definition, two functions: its dynamic initializer 0x1429f6aa0 and its atexit
// destructor 0x142b81050.
SettingT<GameSettingCollection> fCombatCoverBlindFireChanceBonusMult("fCombatCoverBlindFireChanceBonus", 3.0f);

// @f4 0x1429f6b10
// src: PC_PDB_2019 0x1429f6b10: fCombatCoverBlindFireChanceMax. One definition, two functions: its dynamic initializer 0x1429f6b10 and its atexit
// destructor 0x142b81090.
SettingT<GameSettingCollection> fCombatCoverBlindFireChanceMax("fCombatCoverBlindFireChanceMax", 0.33f);

// @f4 0x1429f6b80
// src: PC_PDB_2019 0x1429f6b80: fCombatCoverBlindFireChanceMid. One definition, two functions: its dynamic initializer 0x1429f6b80 and its atexit
// destructor 0x142b810d0.
SettingT<GameSettingCollection> fCombatCoverBlindFireChanceMid("fCombatCoverBlindFireChanceMid", 0.2f);

// @f4 0x1429f6c60
// src: PC_PDB_2019 0x1429f6c60: fCombatCoverBlindFireMaxWaitTime. One definition, two functions: its dynamic initializer 0x1429f6c60 and its atexit
// destructor 0x142b81150.
SettingT<GameSettingCollection> fCombatCoverBlindFireMaxWaitTime("fCombatCoverBlindFireMaxWaitTime", 2.0f);

// @f4 0x1429f6d40
// src: PC_PDB_2019 0x1429f6d40: fCombatCoverBlindFireSuppressUpdateTime. One definition, two functions: its dynamic initializer 0x1429f6d40 and its atexit
// destructor 0x142b811d0.
SettingT<GameSettingCollection> fCombatCoverBlindFireSuppressUpdateTime("fCombatCoverBlindFireSuppressUpdateTime", 0.25f);

// @f4 0x1429f6e20
// src: PC_PDB_2019 0x1429f6e20: fCombatCoverBlindFireTimeMax. One definition, two functions: its dynamic initializer 0x1429f6e20 and its atexit
// destructor 0x142b81250.
SettingT<GameSettingCollection> fCombatCoverBlindFireTimeMax("fCombatCoverBlindFireTimeMax", 4.0f);

// @f4 0x1429f6f00
// src: PC_PDB_2019 0x1429f6f00: fCombatCoverChangeCoverChance. One definition, two functions: its dynamic initializer 0x1429f6f00 and its atexit
// destructor 0x142b812d0.
SettingT<GameSettingCollection> fCombatCoverChangeCoverChance("fCombatCoverChangeCoverChance", 0.01f);

// @f4 0x1429f6f70
// src: PC_PDB_2019 0x1429f6f70: fCombatCoverChangeCoverDistance. One definition, two functions: its dynamic initializer 0x1429f6f70 and its atexit
// destructor 0x142b81310.
SettingT<GameSettingCollection> fCombatCoverChangeCoverDistance("fCombatCoverChangeCoverDistance", 1024.0f);

// @f4 0x1429f6fe0
// src: PC_PDB_2019 0x1429f6fe0: fCombatCoverChangeCoverInvalidAttackFailedBonus. One definition, two functions: its dynamic initializer 0x1429f6fe0 and its atexit
// destructor 0x142b81350.
SettingT<GameSettingCollection> fCombatCoverChangeCoverInvalidAttackFailedBonus("fCombatCoverChangeCoverInvalidAttackFailedBonus", 1.0f);

// @f4 0x1429f7050
// src: PC_PDB_2019 0x1429f7050: fCombatCoverChangeDirectionAngle. One definition, two functions: its dynamic initializer 0x1429f7050 and its atexit
// destructor 0x142b81390.
SettingT<GameSettingCollection> fCombatCoverChangeDirectionAngle("fCombatCoverChangeDirectionAngle", 10.0f);

// @f4 0x1429f70c0
// src: PC_PDB_2019 0x1429f70c0: fCombatCoverChangeDirectionWaitTime. One definition, two functions: its dynamic initializer 0x1429f70c0 and its atexit
// destructor 0x142b813d0.
SettingT<GameSettingCollection> fCombatCoverChangeDirectionWaitTime("fCombatCoverChangeDirectionWaitTime", 1.0f);

// @f4 0x1429f7130
// src: PC_PDB_2019 0x1429f7130: fCombatCoverChangePositionChance. One definition, two functions: its dynamic initializer 0x1429f7130 and its atexit
// destructor 0x142b81410.
SettingT<GameSettingCollection> fCombatCoverChangePositionChance("fCombatCoverChangePositionChance", 0.25f);

// @f4 0x1429f71a0
// src: PC_PDB_2019 0x1429f71a0: fCombatCoverChangePositionEnterDistance. One definition, two functions: its dynamic initializer 0x1429f71a0 and its atexit
// destructor 0x142b81450.
SettingT<GameSettingCollection> fCombatCoverChangePositionEnterDistance("fCombatCoverChangePositionEnterDistance", 16.0f);

// @f4 0x1429f7210
// src: PC_PDB_2019 0x1429f7210: fCombatCoverChangePositionEnterTime. One definition, two functions: its dynamic initializer 0x1429f7210 and its atexit
// destructor 0x142b81490.
SettingT<GameSettingCollection> fCombatCoverChangePositionEnterTime("fCombatCoverChangePositionEnterTime", 0.33f);

// @f4 0x1429f7280
// src: PC_PDB_2019 0x1429f7280: fCombatCoverChangePositionInvalidAttackFailedBonus. One definition, two functions: its dynamic initializer 0x1429f7280 and its atexit
// destructor 0x142b814d0.
SettingT<GameSettingCollection> fCombatCoverChangePositionInvalidAttackFailedBonus("fCombatCoverChangePositionInvalidAttackFailedBonus", 1.0f);

// @f4 0x1429f72f0
// src: PC_PDB_2019 0x1429f72f0: fCombatCoverChangePositionNarrowEnterDistance. One definition, two functions: its dynamic initializer 0x1429f72f0 and its atexit
// destructor 0x142b81510.
SettingT<GameSettingCollection> fCombatCoverChangePositionNarrowEnterDistance("fCombatCoverChangePositionNarrowEnterDistance", 64.0f);

// @f4 0x1429f7360
// src: PC_PDB_2019 0x1429f7360: fCombatCoverChangePositionRadius. One definition, two functions: its dynamic initializer 0x1429f7360 and its atexit
// destructor 0x142b81550.
SettingT<GameSettingCollection> fCombatCoverChangePositionRadius("fCombatCoverChangePositionRadius", 512.0f);

// @f4 0x1429f73d0
// src: PC_PDB_2019 0x1429f73d0: fCombatCoverChangePositionSearchDistanceMin. One definition, two functions: its dynamic initializer 0x1429f73d0 and its atexit
// destructor 0x142b81590.
SettingT<GameSettingCollection> fCombatCoverChangePositionSearchDistanceMin("fCombatCoverChangePositionSearchDistanceMin", 128.0f);

// @f4 0x1429f7440
// src: PC_PDB_2019 0x1429f7440: fCombatCoverChangePositionSearchDistanceMult. One definition, two functions: its dynamic initializer 0x1429f7440 and its atexit
// destructor 0x142b815d0.
SettingT<GameSettingCollection> fCombatCoverChangePositionSearchDistanceMult("fCombatCoverChangePositionSearchDistanceMult", 1.5f);

// @f4 0x1429f74b0
// src: PC_PDB_2019 0x1429f74b0: fCombatCoverChangePositionThreatDirectionBonus. One definition, two functions: its dynamic initializer 0x1429f74b0 and its atexit
// destructor 0x142b81610.
SettingT<GameSettingCollection> fCombatCoverChangePositionThreatDirectionBonus("fCombatCoverChangePositionThreatDirectionBonus", 1.0f);

// @f4 0x1429f7520
// src: PC_PDB_2019 0x1429f7520: fCombatCoverChangePositionThreatenedBonus. One definition, two functions: its dynamic initializer 0x1429f7520 and its atexit
// destructor 0x142b81650.
SettingT<GameSettingCollection> fCombatCoverChangePositionThreatenedBonus("fCombatCoverChangePositionThreatenedBonus", 0.5f);

// @f4 0x1429f7590
// src: PC_PDB_2019 0x1429f7590: fCombatCoverChangePositionTurnSpeed. One definition, two functions: its dynamic initializer 0x1429f7590 and its atexit
// destructor 0x142b81690.
SettingT<GameSettingCollection> fCombatCoverChangePositionTurnSpeed("fCombatCoverChangePositionTurnSpeed", 180.0f);

// @f4 0x1429f7600
// src: PC_PDB_2019 0x1429f7600: fCombatCoverChangePositionWaitTime. One definition, two functions: its dynamic initializer 0x1429f7600 and its atexit
// destructor 0x142b816d0.
SettingT<GameSettingCollection> fCombatCoverChangePositionWaitTime("fCombatCoverChangePositionWaitTime", 0.25f);

// @f4 0x1429f7670
// src: PC_PDB_2019 0x1429f7670: fCombatCoverChangeStanceChance. One definition, two functions: its dynamic initializer 0x1429f7670 and its atexit
// destructor 0x142b81710.
SettingT<GameSettingCollection> fCombatCoverChangeStanceChance("fCombatCoverChangeStanceChance", 0.33f);

// @f4 0x1429f76e0
// src: PC_PDB_2019 0x1429f76e0: fCombatCoverChangeStanceThreatenedInvalidBonus. One definition, two functions: its dynamic initializer 0x1429f76e0 and its atexit
// destructor 0x142b81750.
SettingT<GameSettingCollection> fCombatCoverChangeStanceThreatenedInvalidBonus("fCombatCoverChangeStanceThreatenedInvalidBonus", 0.5f);

// @f4 0x1429f7750
// src: PC_PDB_2019 0x1429f7750: fCombatCoverCheckCoverAngleOffset. One definition, two functions: its dynamic initializer 0x1429f7750 and its atexit
// destructor 0x142b81790.
SettingT<GameSettingCollection> fCombatCoverCheckCoverAngleOffset("fCombatCoverCheckCoverAngleOffset", -10.0f);

// @f4 0x1429f77c0
// src: PC_PDB_2019 0x1429f77c0: fCombatCoverCheckCoverEdgeVertexThreshold. One definition, two functions: its dynamic initializer 0x1429f77c0 and its atexit
// destructor 0x142b817d0.
SettingT<GameSettingCollection> fCombatCoverCheckCoverEdgeVertexThreshold("fCombatCoverCheckCoverEdgeVertexThreshold", 4.0f);

// @f4 0x1429f7830
// src: PC_PDB_2019 0x1429f7830: fCombatCoverCheckCoverHeightMin. One definition, two functions: its dynamic initializer 0x1429f7830 and its atexit
// destructor 0x142b81810.
SettingT<GameSettingCollection> fCombatCoverCheckCoverHeightMin("fCombatCoverCheckCoverHeightMin", 64.0f);

// @f4 0x1429f78a0
// src: PC_PDB_2019 0x1429f78a0: fCombatCoverCheckCoverHeightOffset. One definition, two functions: its dynamic initializer 0x1429f78a0 and its atexit
// destructor 0x142b81850.
SettingT<GameSettingCollection> fCombatCoverCheckCoverHeightOffset("fCombatCoverCheckCoverHeightOffset", 32.0f);

// @f4 0x1429f7910
// src: PC_PDB_2019 0x1429f7910: fCombatCoverCheckCoverLocationInitialTime. One definition, two functions: its dynamic initializer 0x1429f7910 and its atexit
// destructor 0x142b81890.
SettingT<GameSettingCollection> fCombatCoverCheckCoverLocationInitialTime("fCombatCoverCheckCoverLocationInitialTime", 0.5f);

// @f4 0x1429f7980
// src: PC_PDB_2019 0x1429f7980: fCombatCoverCheckCoverLocationUpdateTime. One definition, two functions: its dynamic initializer 0x1429f7980 and its atexit
// destructor 0x142b818d0.
SettingT<GameSettingCollection> fCombatCoverCheckCoverLocationUpdateTime("fCombatCoverCheckCoverLocationUpdateTime", 0.25f);

// @f4 0x1429f79f0
// src: PC_PDB_2019 0x1429f79f0: fCombatCoverCheckCoverMaxRangeBuffer. One definition, two functions: its dynamic initializer 0x1429f79f0 and its atexit
// destructor 0x142b81910.
SettingT<GameSettingCollection> fCombatCoverCheckCoverMaxRangeBuffer("fCombatCoverCheckCoverMaxRangeBuffer", 384.0f);

// @f4 0x1429f7a60
// src: PC_PDB_2019 0x1429f7a60: fCombatCoverCheckCoverPartialNarrowCoverAngleOffset. One definition, two functions: its dynamic initializer 0x1429f7a60 and its atexit
// destructor 0x142b81950.
SettingT<GameSettingCollection> fCombatCoverCheckCoverPartialNarrowCoverAngleOffset("fCombatCoverCheckCoverPartialNarrowCoverAngleOffset", -5.0f);

// @f4 0x1429f7ad0
// src: PC_PDB_2019 0x1429f7ad0: fCombatCoverCheckExtendEdgeDistance. One definition, two functions: its dynamic initializer 0x1429f7ad0 and its atexit
// destructor 0x142b81990.
SettingT<GameSettingCollection> fCombatCoverCheckExtendEdgeDistance("fCombatCoverCheckExtendEdgeDistance", 64.0f);

// @f4 0x1429f7b40
// src: PC_PDB_2019 0x1429f7b40: fCombatCoverCheckGroundHeightOffset. One definition, two functions: its dynamic initializer 0x1429f7b40 and its atexit
// destructor 0x142b819d0.
SettingT<GameSettingCollection> fCombatCoverCheckGroundHeightOffset("fCombatCoverCheckGroundHeightOffset", 32.0f);

// @f4 0x1429f7bb0
// src: PC_PDB_2019 0x1429f7bb0: fCombatCoverCheckTargetAngle. One definition, two functions: its dynamic initializer 0x1429f7bb0 and its atexit
// destructor 0x142b81a10.
SettingT<GameSettingCollection> fCombatCoverCheckTargetAngle("fCombatCoverCheckTargetAngle", 60.0f);

// @f4 0x1429f7c20
// src: PC_PDB_2019 0x1429f7c20: fCombatCoverCheckTargetDistance. One definition, two functions: its dynamic initializer 0x1429f7c20 and its atexit
// destructor 0x142b81a50.
SettingT<GameSettingCollection> fCombatCoverCheckTargetDistance("fCombatCoverCheckTargetDistance", 384.0f);

// @f4 0x1429f7c90
// src: PC_PDB_2019 0x1429f7c90: fCombatCoverCrouchEdgeOffsetDistance. One definition, two functions: its dynamic initializer 0x1429f7c90 and its atexit
// destructor 0x142b81a90.
SettingT<GameSettingCollection> fCombatCoverCrouchEdgeOffsetDistance("fCombatCoverCrouchEdgeOffsetDistance", 24.0f);

// @f4 0x1429f7d00
// src: PC_PDB_2019 0x1429f7d00: fCombatCoverEdgeAimHeadingInnerAngleMax. One definition, two functions: its dynamic initializer 0x1429f7d00 and its atexit
// destructor 0x142b81ad0.
SettingT<GameSettingCollection> fCombatCoverEdgeAimHeadingInnerAngleMax("fCombatCoverEdgeAimHeadingInnerAngleMax", 30.0f);

// @f4 0x1429f7de0
// src: PC_PDB_2019 0x1429f7de0: fCombatCoverEdgeAimHeadingInnerAngleMin. One definition, two functions: its dynamic initializer 0x1429f7de0 and its atexit
// destructor 0x142b81b50.
SettingT<GameSettingCollection> fCombatCoverEdgeAimHeadingInnerAngleMin("fCombatCoverEdgeAimHeadingInnerAngleMin", -30.0f);

// @f4 0x1429f7e50
// src: PC_PDB_2019 0x1429f7e50: fCombatCoverEdgeAimHeadingOuterAngle. One definition, two functions: its dynamic initializer 0x1429f7e50 and its atexit
// destructor 0x142b81b90.
SettingT<GameSettingCollection> fCombatCoverEdgeAimHeadingOuterAngle("fCombatCoverEdgeAimHeadingOuterAngle", 60.0f);

// @f4 0x1429f7ec0
// src: PC_PDB_2019 0x1429f7ec0: fCombatCoverEdgeOffsetDistance. One definition, two functions: its dynamic initializer 0x1429f7ec0 and its atexit
// destructor 0x142b81bd0.
SettingT<GameSettingCollection> fCombatCoverEdgeOffsetDistance("fCombatCoverEdgeOffsetDistance", 12.0f);

// @f4 0x1429f7f30
// src: PC_PDB_2019 0x1429f7f30: fCombatCoverEnterDistance. One definition, two functions: its dynamic initializer 0x1429f7f30 and its atexit
// destructor 0x142b81c10.
SettingT<GameSettingCollection> fCombatCoverEnterDistance("fCombatCoverEnterDistance", 96.0f);

// @f4 0x1429f7fa0
// src: PC_PDB_2019 0x1429f7fa0: fCombatCoverEnterDistanceMin. One definition, two functions: its dynamic initializer 0x1429f7fa0 and its atexit
// destructor 0x142b81c50.
SettingT<GameSettingCollection> fCombatCoverEnterDistanceMin("fCombatCoverEnterDistanceMin", 32.0f);

// @f4 0x1429f8010
// src: PC_PDB_2019 0x1429f8010: fCombatCoverEnterDistanceSpeedMultMax. One definition, two functions: its dynamic initializer 0x1429f8010 and its atexit
// destructor 0x142b81c90.
SettingT<GameSettingCollection> fCombatCoverEnterDistanceSpeedMultMax("fCombatCoverEnterDistanceSpeedMultMax", 1.0f);

// @f4 0x1429f8080
// src: PC_PDB_2019 0x1429f8080: fCombatCoverEnterDistanceSpeedMultMin. One definition, two functions: its dynamic initializer 0x1429f8080 and its atexit
// destructor 0x142b81cd0.
SettingT<GameSettingCollection> fCombatCoverEnterDistanceSpeedMultMin("fCombatCoverEnterDistanceSpeedMultMin", 0.33f);

// @f4 0x1429f80f0
// src: PC_PDB_2019 0x1429f80f0: fCombatCoverEnterSprintDistanceMax. One definition, two functions: its dynamic initializer 0x1429f80f0 and its atexit
// destructor 0x142b81d10.
SettingT<GameSettingCollection> fCombatCoverEnterSprintDistanceMax("fCombatCoverEnterSprintDistanceMax", 768.0f);

// @f4 0x1429f8160
// src: PC_PDB_2019 0x1429f8160: fCombatCoverEnterSprintDistanceMin. One definition, two functions: its dynamic initializer 0x1429f8160 and its atexit
// destructor 0x142b81d50.
SettingT<GameSettingCollection> fCombatCoverEnterSprintDistanceMin("fCombatCoverEnterSprintDistanceMin", 384.0f);

// @f4 0x1429f81d0
// src: PC_PDB_2019 0x1429f81d0: fCombatCoverEnterTweenTime. One definition, two functions: its dynamic initializer 0x1429f81d0 and its atexit
// destructor 0x142b81d90.
SettingT<GameSettingCollection> fCombatCoverEnterTweenTime("fCombatCoverEnterTweenTime", 0.1f);

// @f4 0x1429f8240
// src: PC_PDB_2019 0x1429f8240: fCombatCoverEnteredCoverRecentlyTime. One definition, two functions: its dynamic initializer 0x1429f8240 and its atexit
// destructor 0x142b81dd0.
SettingT<GameSettingCollection> fCombatCoverEnteredCoverRecentlyTime("fCombatCoverEnteredCoverRecentlyTime", 1.0f);

// @f4 0x1429f82b0
// src: PC_PDB_2019 0x1429f82b0: fCombatCoverFindCoverWalkAngle. One definition, two functions: its dynamic initializer 0x1429f82b0 and its atexit
// destructor 0x142b81e10.
SettingT<GameSettingCollection> fCombatCoverFindCoverWalkAngle("fCombatCoverFindCoverWalkAngle", 135.0f);

// @f4 0x1429f8320
// src: PC_PDB_2019 0x1429f8320: fCombatCoverFlankChanceMax. One definition, two functions: its dynamic initializer 0x1429f8320 and its atexit
// destructor 0x142b81e50.
SettingT<GameSettingCollection> fCombatCoverFlankChanceMax("fCombatCoverFlankChanceMax", 0.33f);

// @f4 0x1429f8390
// src: PC_PDB_2019 0x1429f8390: fCombatCoverFlankChanceMid. One definition, two functions: its dynamic initializer 0x1429f8390 and its atexit
// destructor 0x142b81e90.
SettingT<GameSettingCollection> fCombatCoverFlankChanceMid("fCombatCoverFlankChanceMid", 0.2f);

// @f4 0x1429f8400
// src: PC_PDB_2019 0x1429f8400: fCombatCoverFlankChanceMin. One definition, two functions: its dynamic initializer 0x1429f8400 and its atexit
// destructor 0x142b81ed0.
SettingT<GameSettingCollection> fCombatCoverFlankChanceMin("fCombatCoverFlankChanceMin", 0.05f);

// @f4 0x1429f8470
// src: PC_PDB_2019 0x1429f8470: fCombatCoverFlankInvalidAttackFailedBonus. One definition, two functions: its dynamic initializer 0x1429f8470 and its atexit
// destructor 0x142b81f10.
SettingT<GameSettingCollection> fCombatCoverFlankInvalidAttackFailedBonus("fCombatCoverFlankInvalidAttackFailedBonus", 1.0f);

// @f4 0x1429f8550
// src: PC_PDB_2019 0x1429f8550: fCombatCoverFlankSearchDistance. One definition, two functions: its dynamic initializer 0x1429f8550 and its atexit
// destructor 0x142b81f90.
SettingT<GameSettingCollection> fCombatCoverFlankSearchDistance("fCombatCoverFlankSearchDistance", 8192.0f);

// @f4 0x1429f85c0
// src: PC_PDB_2019 0x1429f85c0: fCombatCoverFlankSearchRadius. One definition, two functions: its dynamic initializer 0x1429f85c0 and its atexit
// destructor 0x142b81fd0.
SettingT<GameSettingCollection> fCombatCoverFlankSearchRadius("fCombatCoverFlankSearchRadius", 6144.0f);

// @f4 0x1429f8630
// src: PC_PDB_2019 0x1429f8630: fCombatCoverFlankTargetAimAngle. One definition, two functions: its dynamic initializer 0x1429f8630 and its atexit
// destructor 0x142b82010.
SettingT<GameSettingCollection> fCombatCoverFlankTargetAimAngle("fCombatCoverFlankTargetAimAngle", 30.0f);

// @f4 0x1429f86a0
// src: PC_PDB_2019 0x1429f86a0: fCombatCoverFlankTargetAimCone. One definition, two functions: its dynamic initializer 0x1429f86a0 and its atexit
// destructor 0x142b82050.
SettingT<GameSettingCollection> fCombatCoverFlankTargetAimCone("fCombatCoverFlankTargetAimCone", 30.0f);

// @f4 0x1429f8710
// src: PC_PDB_2019 0x1429f8710: fCombatCoverFlankTargetAimConeOffset. One definition, two functions: its dynamic initializer 0x1429f8710 and its atexit
// destructor 0x142b82090.
SettingT<GameSettingCollection> fCombatCoverFlankTargetAimConeOffset("fCombatCoverFlankTargetAimConeOffset", 10.0f);

// @f4 0x1429f8780
// src: PC_PDB_2019 0x1429f8780: fCombatCoverFlankTargetAimDelta. One definition, two functions: its dynamic initializer 0x1429f8780 and its atexit
// destructor 0x142b820d0.
SettingT<GameSettingCollection> fCombatCoverFlankTargetAimDelta("fCombatCoverFlankTargetAimDelta", 3.0f);

// @f4 0x1429f88d0
// src: PC_PDB_2019 0x1429f88d0: fCombatCoverGoalHeuristicOutsideRangeMult. One definition, two functions: its dynamic initializer 0x1429f88d0 and its atexit
// destructor 0x142b82190.
SettingT<GameSettingCollection> fCombatCoverGoalHeuristicOutsideRangeMult("fCombatCoverGoalHeuristicOutsideRangeMult", 2.0f);

// @f4 0x1429f8940
// src: PC_PDB_2019 0x1429f8940: fCombatCoverGoalHeuristicOutsideRangePenalty. One definition, two functions: its dynamic initializer 0x1429f8940 and its atexit
// destructor 0x142b821d0.
SettingT<GameSettingCollection> fCombatCoverGoalHeuristicOutsideRangePenalty("fCombatCoverGoalHeuristicOutsideRangePenalty", 1024.0f);

// @f4 0x1429f89b0
// src: PC_PDB_2019 0x1429f89b0: fCombatCoverLastVisibleLocationDistance. One definition, two functions: its dynamic initializer 0x1429f89b0 and its atexit
// destructor 0x142b82210.
SettingT<GameSettingCollection> fCombatCoverLastVisibleLocationDistance("fCombatCoverLastVisibleLocationDistance", 128.0f);

// @f4 0x1429f8a20
// src: PC_PDB_2019 0x1429f8a20: fCombatCoverLastVisibleLocationTime. One definition, two functions: its dynamic initializer 0x1429f8a20 and its atexit
// destructor 0x142b82250.
SettingT<GameSettingCollection> fCombatCoverLastVisibleLocationTime("fCombatCoverLastVisibleLocationTime", 7.5f);

// @f4 0x1429f8a90
// src: PC_PDB_2019 0x1429f8a90: fCombatCoverLedgeOffsetDistance. One definition, two functions: its dynamic initializer 0x1429f8a90 and its atexit
// destructor 0x142b82290.
SettingT<GameSettingCollection> fCombatCoverLedgeOffsetDistance("fCombatCoverLedgeOffsetDistance", 128.0f);

// @f4 0x1429f8b00
// src: PC_PDB_2019 0x1429f8b00: fCombatCoverLedgePartialCheckHeightMult. One definition, two functions: its dynamic initializer 0x1429f8b00 and its atexit
// destructor 0x142b822d0.
SettingT<GameSettingCollection> fCombatCoverLedgePartialCheckHeightMult("fCombatCoverLedgePartialCheckHeightMult", 0.8f);

// @f4 0x1429f8b70
// src: PC_PDB_2019 0x1429f8b70: fCombatCoverLedgePartialHeightMult. One definition, two functions: its dynamic initializer 0x1429f8b70 and its atexit
// destructor 0x142b82310.
SettingT<GameSettingCollection> fCombatCoverLedgePartialHeightMult("fCombatCoverLedgePartialHeightMult", 0.5f);

// @f4 0x1429f8be0
// src: PC_PDB_2019 0x1429f8be0: fCombatCoverLocationUpdateActorRadiusMult. One definition, two functions: its dynamic initializer 0x1429f8be0 and its atexit
// destructor 0x142b82350.
SettingT<GameSettingCollection> fCombatCoverLocationUpdateActorRadiusMult("fCombatCoverLocationUpdateActorRadiusMult", 4.0f);

// @f4 0x1429f8c50
// src: PC_PDB_2019 0x1429f8c50: fCombatCoverLowNarrowCoverHeightMult. One definition, two functions: its dynamic initializer 0x1429f8c50 and its atexit
// destructor 0x142b82390.
SettingT<GameSettingCollection> fCombatCoverLowNarrowCoverHeightMult("fCombatCoverLowNarrowCoverHeightMult", 0.875f);

// @f4 0x1429f8cc0
// src: PC_PDB_2019 0x1429f8cc0: fCombatCoverMantleCollisionQueryDistance. One definition, two functions: its dynamic initializer 0x1429f8cc0 and its atexit
// destructor 0x142b823d0.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryDistance("fCombatMantleCollisionQueryDistance", 64.0f);

// @f4 0x1429f8d30
// src: PC_PDB_2019 0x1429f8d30: fCombatCoverMantleCollisionQueryForwardOffsetCover. One definition, two functions: its dynamic initializer 0x1429f8d30 and its atexit
// destructor 0x142b82410.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryForwardOffsetCover("fCombatMantleCollisionQueryForwardOffsetCover", 36.0f);

// @f4 0x1429f8da0
// src: PC_PDB_2019 0x1429f8da0: fCombatCoverMantleCollisionQueryForwardOffsetCrouch. One definition, two functions: its dynamic initializer 0x1429f8da0 and its atexit
// destructor 0x142b82450.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryForwardOffsetCrouch("fCombatMantleCollisionQueryForwardOffsetCrouch", 53.0f);

// @f4 0x1429f8e10
// src: PC_PDB_2019 0x1429f8e10: fCombatCoverMantleCollisionQueryHeight. One definition, two functions: its dynamic initializer 0x1429f8e10 and its atexit
// destructor 0x142b82490.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryHeight("fCombatMantleCollisionQueryHeight", 96.0f);

// @f4 0x1429f8e80
// src: PC_PDB_2019 0x1429f8e80: fCombatCoverMantleCollisionQueryHeightThreshold. One definition, two functions: its dynamic initializer 0x1429f8e80 and its atexit
// destructor 0x142b824d0.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryHeightThreshold("fCombatMantleCollisionQueryHeightThreshold", 2.0f);

// @f4 0x1429f8ef0
// src: PC_PDB_2019 0x1429f8ef0: fCombatCoverMantleCollisionQueryHorizontalOffsetCover. One definition, two functions: its dynamic initializer 0x1429f8ef0 and its atexit
// destructor 0x142b82510.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryHorizontalOffsetCover("fCombatMantleCollisionQueryHorizontalOffsetCover", 15.0f);

// @f4 0x1429f8f60
// src: PC_PDB_2019 0x1429f8f60: fCombatCoverMantleCollisionQueryHorizontalOffsetCrouch. One definition, two functions: its dynamic initializer 0x1429f8f60 and its atexit
// destructor 0x142b82550.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryHorizontalOffsetCrouch("fCombatMantleCollisionQueryHorizontalOffsetCrouch", -6.0f);

// @f4 0x1429f8fd0
// src: PC_PDB_2019 0x1429f8fd0: fCombatCoverMantleCollisionQueryResultOffset. One definition, two functions: its dynamic initializer 0x1429f8fd0 and its atexit
// destructor 0x142b82590.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryResultOffset("fCombatMantleCollisionQueryResultOffset", 5.0f);

// @f4 0x1429f9040
// src: PC_PDB_2019 0x1429f9040: fCombatCoverMantleCollisionQueryTestOffset. One definition, two functions: its dynamic initializer 0x1429f9040 and its atexit
// destructor 0x142b825d0.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryTestOffset("fCombatMantleCollisionQueryTestOffset", 4.0f);

// @f4 0x1429f9120
// src: PC_PDB_2019 0x1429f9120: fCombatCoverMantleHeightDeltaBelow. One definition, two functions: its dynamic initializer 0x1429f9120 and its atexit
// destructor 0x142b82650.
SettingT<GameSettingCollection> fCombatCoverMantleHeightDeltaBelow("fCombatCoverMantleHeightDeltaBelow", 32.0f);

// @f4 0x1429f9190
// src: PC_PDB_2019 0x1429f9190: fCombatCoverMidPointMaxRangeBuffer. One definition, two functions: its dynamic initializer 0x1429f9190 and its atexit
// destructor 0x142b82690.
SettingT<GameSettingCollection> fCombatCoverMidPointMaxRangeBuffer("fCombatCoverMidPointMaxRangeBuffer", 256.0f);

// @f4 0x1429f9200
// src: PC_PDB_2019 0x1429f9200: fCombatCoverMidPointMaxThreatAngle. One definition, two functions: its dynamic initializer 0x1429f9200 and its atexit
// destructor 0x142b826d0.
SettingT<GameSettingCollection> fCombatCoverMidPointMaxThreatAngle("fCombatCoverMidPointMaxThreatAngle", 75.0f);

// @f4 0x1429f9270
// src: PC_PDB_2019 0x1429f9270: fCombatCoverMinHeightMult. One definition, two functions: its dynamic initializer 0x1429f9270 and its atexit
// destructor 0x142b82710.
SettingT<GameSettingCollection> fCombatCoverMinHeightMult("fCombatCoverMinHeightMult", 0.5f);

// @f4 0x1429f92e0
// src: PC_PDB_2019 0x1429f92e0: fCombatCoverMinimumActiveRange. One definition, two functions: its dynamic initializer 0x1429f92e0 and its atexit
// destructor 0x142b82750.
SettingT<GameSettingCollection> fCombatCoverMinimumActiveRange("fCombatCoverMinimumActiveRange", 192.0f);

// @f4 0x1429f9350
// src: PC_PDB_2019 0x1429f9350: fCombatCoverMinimumRange. One definition, two functions: its dynamic initializer 0x1429f9350 and its atexit
// destructor 0x142b82790.
SettingT<GameSettingCollection> fCombatCoverMinimumRange("fCombatCoverMinimumRange", 512.0f);

// @f4 0x1429f9430
// src: PC_PDB_2019 0x1429f9430: fCombatCoverObstacleMovedTime. One definition, two functions: its dynamic initializer 0x1429f9430 and its atexit
// destructor 0x142b82810.
SettingT<GameSettingCollection> fCombatCoverObstacleMovedTime("fCombatCoverObstacleMovedTime", 1.0f);

// @f4 0x1429f94a0
// src: PC_PDB_2019 0x1429f94a0: fCombatCoverPairedRushChanceMax. One definition, two functions: its dynamic initializer 0x1429f94a0 and its atexit
// destructor 0x142b82850.
SettingT<GameSettingCollection> fCombatCoverPairedRushChanceMax("fCombatCoverPairedRushChanceMax", 1.0f);

// @f4 0x1429f9510
// src: PC_PDB_2019 0x1429f9510: fCombatCoverPairedRushChanceMid. One definition, two functions: its dynamic initializer 0x1429f9510 and its atexit
// destructor 0x142b82890.
SettingT<GameSettingCollection> fCombatCoverPairedRushChanceMid("fCombatCoverPairedRushChanceMid", 0.75f);

// @f4 0x1429f9580
// src: PC_PDB_2019 0x1429f9580: fCombatCoverPairedRushChanceMin. One definition, two functions: its dynamic initializer 0x1429f9580 and its atexit
// destructor 0x142b828d0.
SettingT<GameSettingCollection> fCombatCoverPairedRushChanceMin("fCombatCoverPairedRushChanceMin", 0.25f);

// @f4 0x1429f95f0
// src: PC_PDB_2019 0x1429f95f0: fCombatCoverPairedRushCoverSearchDelayTime. One definition, two functions: its dynamic initializer 0x1429f95f0 and its atexit
// destructor 0x142b82910.
SettingT<GameSettingCollection> fCombatCoverPairedRushCoverSearchDelayTime("fCombatCoverPairedRushCoverSearchDelayTime", 10.0f);

// @f4 0x1429f96d0
// src: PC_PDB_2019 0x1429f96d0: fCombatCoverPairedRushFindPartnerDistance. One definition, two functions: its dynamic initializer 0x1429f96d0 and its atexit
// destructor 0x142b82990.
SettingT<GameSettingCollection> fCombatCoverPairedRushFindPartnerDistance("fCombatCoverPairedRushFindPartnerDistance", 768.0f);

// @f4 0x1429f9740
// src: PC_PDB_2019 0x1429f9740: fCombatCoverPairedRushInitialUpdateTime. One definition, two functions: its dynamic initializer 0x1429f9740 and its atexit
// destructor 0x142b829d0.
SettingT<GameSettingCollection> fCombatCoverPairedRushInitialUpdateTime("fCombatCoverPairedRushInitialUpdateTime", 2.0f);

// @f4 0x1429f97b0
// src: PC_PDB_2019 0x1429f97b0: fCombatCoverPairedRushUpdateTime. One definition, two functions: its dynamic initializer 0x1429f97b0 and its atexit
// destructor 0x142b82a10.
SettingT<GameSettingCollection> fCombatCoverPairedRushUpdateTime("fCombatCoverPairedRushUpdateTime", 1.0f);

// @f4 0x1429f9820
// src: PC_PDB_2019 0x1429f9820: fCombatCoverPairedRushVisibilityMax. One definition, two functions: its dynamic initializer 0x1429f9820 and its atexit
// destructor 0x142b82a50.
SettingT<GameSettingCollection> fCombatCoverPairedRushVisibilityMax("fCombatCoverPairedRushVisibilityMax", 0.5f);

// @f4 0x1429f9890
// src: PC_PDB_2019 0x1429f9890: fCombatCoverPairedRushVisibilityMin. One definition, two functions: its dynamic initializer 0x1429f9890 and its atexit
// destructor 0x142b82a90.
SettingT<GameSettingCollection> fCombatCoverPairedRushVisibilityMin("fCombatCoverPairedRushVisibilityMin", 0.1f);

// @f4 0x1429f9900
// src: PC_PDB_2019 0x1429f9900: fCombatCoverPairedRushVisibilityMultMax. One definition, two functions: its dynamic initializer 0x1429f9900 and its atexit
// destructor 0x142b82ad0.
SettingT<GameSettingCollection> fCombatCoverPairedRushVisibilityMultMax("fCombatCoverPairedRushVisibilityMultMax", 1.0f);

// @f4 0x1429f9970
// src: PC_PDB_2019 0x1429f9970: fCombatCoverPairedRushVisibilityMultMin. One definition, two functions: its dynamic initializer 0x1429f9970 and its atexit
// destructor 0x142b82b10.
SettingT<GameSettingCollection> fCombatCoverPairedRushVisibilityMultMin("fCombatCoverPairedRushVisibilityMultMin", 0.0f);

// @f4 0x1429f99e0
// src: PC_PDB_2019 0x1429f99e0: fCombatCoverRangeMultMax. One definition, two functions: its dynamic initializer 0x1429f99e0 and its atexit
// destructor 0x142b82b50.
SettingT<GameSettingCollection> fCombatCoverRangeMultMax("fCombatCoverRangeMultMax", 1.25f);

// @f4 0x1429f9a50
// src: PC_PDB_2019 0x1429f9a50: fCombatCoverRangeMultMin. One definition, two functions: its dynamic initializer 0x1429f9a50 and its atexit
// destructor 0x142b82b90.
SettingT<GameSettingCollection> fCombatCoverRangeMultMin("fCombatCoverRangeMultMin", 1.0f);

// @f4 0x1429f9ac0
// src: PC_PDB_2019 0x1429f9ac0: fCombatCoverRangeOffsetMax. One definition, two functions: its dynamic initializer 0x1429f9ac0 and its atexit
// destructor 0x142b82bd0.
SettingT<GameSettingCollection> fCombatCoverRangeOffsetMax("fCombatCoverRangeOffsetMax", 512.0f);

// @f4 0x1429f9b30
// src: PC_PDB_2019 0x1429f9b30: fCombatCoverRangeOffsetMin. One definition, two functions: its dynamic initializer 0x1429f9b30 and its atexit
// destructor 0x142b82c10.
SettingT<GameSettingCollection> fCombatCoverRangeOffsetMin("fCombatCoverRangeOffsetMin", 0.0f);

// @f4 0x1429f9ba0
// src: PC_PDB_2019 0x1429f9ba0: fCombatCoverRangeOptimalRangeOffset. One definition, two functions: its dynamic initializer 0x1429f9ba0 and its atexit
// destructor 0x142b82c50.
SettingT<GameSettingCollection> fCombatCoverRangeOptimalRangeOffset("fCombatCoverRangeOptimalRangeOffset", 256.0f);

// @f4 0x1429f9c10
// src: PC_PDB_2019 0x1429f9c10: fCombatCoverRangeTargetDistanceMax. One definition, two functions: its dynamic initializer 0x1429f9c10 and its atexit
// destructor 0x142b82c90.
SettingT<GameSettingCollection> fCombatCoverRangeTargetDistanceMax("fCombatCoverRangeTargetDistanceMax", 2048.0f);

// @f4 0x1429f9c80
// src: PC_PDB_2019 0x1429f9c80: fCombatCoverRangeTargetDistanceMin. One definition, two functions: its dynamic initializer 0x1429f9c80 and its atexit
// destructor 0x142b82cd0.
SettingT<GameSettingCollection> fCombatCoverRangeTargetDistanceMin("fCombatCoverRangeTargetDistanceMin", 1024.0f);

// @f4 0x1429f9cf0
// src: PC_PDB_2019 0x1429f9cf0: fCombatCoverReservationRadius. One definition, two functions: its dynamic initializer 0x1429f9cf0 and its atexit
// destructor 0x142b82d10.
SettingT<GameSettingCollection> fCombatCoverReservationRadius("fCombatCoverReservationRadius", 24.0f);

// @f4 0x1429f9d60
// src: PC_PDB_2019 0x1429f9d60: fCombatCoverRushCoverSearchDelayTime. One definition, two functions: its dynamic initializer 0x1429f9d60 and its atexit
// destructor 0x142b82d50.
SettingT<GameSettingCollection> fCombatCoverRushCoverSearchDelayTime("fCombatCoverRushCoverSearchDelayTime", 10.0f);

// @f4 0x1429f9dd0
// src: PC_PDB_2019 0x1429f9dd0: fCombatCoverRushInitialUpdateTime. One definition, two functions: its dynamic initializer 0x1429f9dd0 and its atexit
// destructor 0x142b82d90.
SettingT<GameSettingCollection> fCombatCoverRushInitialUpdateTime("fCombatCoverRushInitialUpdateTime", 1.0f);

// @f4 0x1429f9e40
// src: PC_PDB_2019 0x1429f9e40: fCombatCoverRushMinAdvanceDistance. One definition, two functions: its dynamic initializer 0x1429f9e40 and its atexit
// destructor 0x142b82dd0.
SettingT<GameSettingCollection> fCombatCoverRushMinAdvanceDistance("fCombatCoverRushMinAdvanceDistance", 256.0f);

// @f4 0x1429f9eb0
// src: PC_PDB_2019 0x1429f9eb0: fCombatCoverRushOptimalRangeMult. One definition, two functions: its dynamic initializer 0x1429f9eb0 and its atexit
// destructor 0x142b82e10.
SettingT<GameSettingCollection> fCombatCoverRushOptimalRangeMult("fCombatCoverRushOptimalRangeMult", 1.25f);

// @f4 0x1429f9f20
// src: PC_PDB_2019 0x1429f9f20: fCombatCoverRushSearchDistance. One definition, two functions: its dynamic initializer 0x1429f9f20 and its atexit
// destructor 0x142b82e50.
SettingT<GameSettingCollection> fCombatCoverRushSearchDistance("fCombatCoverRushSearchDistance", 1024.0f);

// @f4 0x1429f9f90
// src: PC_PDB_2019 0x1429f9f90: fCombatCoverRushUpdateTime. One definition, two functions: its dynamic initializer 0x1429f9f90 and its atexit
// destructor 0x142b82e90.
SettingT<GameSettingCollection> fCombatCoverRushUpdateTime("fCombatCoverRushUpdateTime", 0.25f);

// @f4 0x1429fa000
// src: PC_PDB_2019 0x1429fa000: fCombatCoverSearchCheckAngleOffset. One definition, two functions: its dynamic initializer 0x1429fa000 and its atexit
// destructor 0x142b82ed0.
SettingT<GameSettingCollection> fCombatCoverSearchCheckAngleOffset("fCombatCoverSearchCheckAngleOffset", 5.0f);

// @f4 0x1429fa070
// src: PC_PDB_2019 0x1429fa070: fCombatCoverSearchDistanceMax. One definition, two functions: its dynamic initializer 0x1429fa070 and its atexit
// destructor 0x142b82f10.
SettingT<GameSettingCollection> fCombatCoverSearchDistanceMax("fCombatCoverSearchDistanceMax", 4096.0f);

// @f4 0x1429fa0e0
// src: PC_PDB_2019 0x1429fa0e0: fCombatCoverSearchDistanceMin. One definition, two functions: its dynamic initializer 0x1429fa0e0 and its atexit
// destructor 0x142b82f50.
SettingT<GameSettingCollection> fCombatCoverSearchDistanceMin("fCombatCoverSearchDistanceMin", 128.0f);

// @f4 0x1429fa150
// src: PC_PDB_2019 0x1429fa150: fCombatCoverSearchDistanceMult. One definition, two functions: its dynamic initializer 0x1429fa150 and its atexit
// destructor 0x142b82f90.
SettingT<GameSettingCollection> fCombatCoverSearchDistanceMult("fCombatCoverSearchDistanceMult", 1.5f);

// @f4 0x1429fa1c0
// src: PC_PDB_2019 0x1429fa1c0: fCombatCoverSearchFailedDelayMax. One definition, two functions: its dynamic initializer 0x1429fa1c0 and its atexit
// destructor 0x142b82fd0.
SettingT<GameSettingCollection> fCombatCoverSearchFailedDelayMax("fCombatCoverSearchFailedDelayMax", 2.5f);

// @f4 0x1429fa230
// src: PC_PDB_2019 0x1429fa230: fCombatCoverSearchFailedDelayMin. One definition, two functions: its dynamic initializer 0x1429fa230 and its atexit
// destructor 0x142b83010.
SettingT<GameSettingCollection> fCombatCoverSearchFailedDelayMin("fCombatCoverSearchFailedDelayMin", 1.0f);

// @f4 0x1429fa2a0
// src: PC_PDB_2019 0x1429fa2a0: fCombatCoverSearchTargetNearDelay. One definition, two functions: its dynamic initializer 0x1429fa2a0 and its atexit
// destructor 0x142b83050.
SettingT<GameSettingCollection> fCombatCoverSearchTargetNearDelay("fCombatCoverSearchTargetNearDelay", 10.0f);

// @f4 0x1429fa3f0
// src: PC_PDB_2019 0x1429fa3f0: fCombatCoverSecondaryThreatLastSeenTime. One definition, two functions: its dynamic initializer 0x1429fa3f0 and its atexit
// destructor 0x142b83110.
SettingT<GameSettingCollection> fCombatCoverSecondaryThreatLastSeenTime("fCombatCoverSecondaryThreatLastSeenTime", 5.0f);

// @f4 0x1429fa460
// src: PC_PDB_2019 0x1429fa460: fCombatCoverSecondaryThreatMinDistance. One definition, two functions: its dynamic initializer 0x1429fa460 and its atexit
// destructor 0x142b83150.
SettingT<GameSettingCollection> fCombatCoverSecondaryThreatMinDistance("fCombatCoverSecondaryThreatMinDistance", 512.0f);

// @f4 0x1429fa540
// src: PC_PDB_2019 0x1429fa540: fCombatCoverShuffleDistanceMin. One definition, two functions: its dynamic initializer 0x1429fa540 and its atexit
// destructor 0x142b831d0.
SettingT<GameSettingCollection> fCombatCoverShuffleDistanceMin("fCombatCoverShuffleDistanceMin", 2.0f);

// @f4 0x1429fa7e0
// src: PC_PDB_2019 0x1429fa7e0: fCombatCoverSuppressiveFireSuppressorWaitTimeMax. One definition, two functions: its dynamic initializer 0x1429fa7e0 and its atexit
// destructor 0x142b83350.
SettingT<GameSettingCollection> fCombatCoverSuppressiveFireSuppressorWaitTimeMax("fCombatCoverSuppressiveFireSuppressorWaitTimeMax", 1.0f);

// @f4 0x1429fabd0
// src: PC_PDB_2019 0x1429fabd0: fCombatCoverWaitTimeAttackFailed. One definition, two functions: its dynamic initializer 0x1429fabd0 and its atexit
// destructor 0x142b83590.
SettingT<GameSettingCollection> fCombatCoverWaitTimeAttackFailed("fCombatCoverWaitTimeAttackFailed", 2.0f);

// @f4 0x1429facb0
// src: PC_PDB_2019 0x1429facb0: fCombatCoverWaitTimeMid. One definition, two functions: its dynamic initializer 0x1429facb0 and its atexit
// destructor 0x142b83610.
SettingT<GameSettingCollection> fCombatCoverWaitTimeMid("fCombatCoverWaitTimeMid", 3.5f);

// @f4 0x1429fad90
// src: PC_PDB_2019 0x1429fad90: fCombatCoverWaitTimeShort. One definition, two functions: its dynamic initializer 0x1429fad90 and its atexit
// destructor 0x142b83690.
SettingT<GameSettingCollection> fCombatCoverWaitTimeShort("fCombatCoverWaitTimeShort", 0.5f);

// @f4 0x1429fb110
// src: PC_PDB_2019 0x1429fb110: fCombatCoveredPathCheckCoverLocationMinRange. One definition, two functions: its dynamic initializer 0x1429fb110 and its atexit
// destructor 0x142b83890.
SettingT<GameSettingCollection> fCombatCoveredPathCheckCoverLocationMinRange("fCombatCoveredPathCheckCoverLocationMinRange", 384.0f);

// @f4 0x1429fb180
// src: PC_PDB_2019 0x1429fb180: fCombatCoveredPathCheckCoverLocationTime. One definition, two functions: its dynamic initializer 0x1429fb180 and its atexit
// destructor 0x142b838d0.
SettingT<GameSettingCollection> fCombatCoveredPathCheckCoverLocationTime("fCombatCoveredPathCheckCoverLocationTime", 0.25f);

// @f4 0x1429fb1f0
// src: PC_PDB_2019 0x1429fb1f0: fCombatCoveredPathCoverSearchRadius. One definition, two functions: its dynamic initializer 0x1429fb1f0 and its atexit
// destructor 0x142b83910.
SettingT<GameSettingCollection> fCombatCoveredPathCoverSearchRadius("fCombatCoveredPathCoverSearchRadius", 512.0f);

// @f4 0x1429fb260
// src: PC_PDB_2019 0x1429fb260: fCombatCoveredPathCoverSearchRadiusEnd. One definition, two functions: its dynamic initializer 0x1429fb260 and its atexit
// destructor 0x142b83950.
SettingT<GameSettingCollection> fCombatCoveredPathCoverSearchRadiusEnd("fCombatCoveredPathCoverSearchRadiusEnd", 128.0f);

// @f4 0x1429fb2d0
// src: PC_PDB_2019 0x1429fb2d0: fCombatCoveredPathCoverSearchRadiusStartMax. One definition, two functions: its dynamic initializer 0x1429fb2d0 and its atexit
// destructor 0x142b83990.
SettingT<GameSettingCollection> fCombatCoveredPathCoverSearchRadiusStartMax("fCombatCoveredPathCoverSearchRadiusStartMax", 128.0f);

// @f4 0x1429fb340
// src: PC_PDB_2019 0x1429fb340: fCombatCoveredPathCoverSearchRadiusStartMin. One definition, two functions: its dynamic initializer 0x1429fb340 and its atexit
// destructor 0x142b839d0.
SettingT<GameSettingCollection> fCombatCoveredPathCoverSearchRadiusStartMin("fCombatCoveredPathCoverSearchRadiusStartMin", 32.0f);

// @f4 0x1429fb3b0
// src: PC_PDB_2019 0x1429fb3b0: fCombatCoveredPathCoverSearchRadiusTaperDistance. One definition, two functions: its dynamic initializer 0x1429fb3b0 and its atexit
// destructor 0x142b83a10.
SettingT<GameSettingCollection> fCombatCoveredPathCoverSearchRadiusTaperDistance("fCombatCoveredPathCoverSearchRadiusTaperDistance", 768.0f);

// @f4 0x1429fb420
// src: PC_PDB_2019 0x1429fb420: fCombatCoveredPathInitialAdvanceDistance. One definition, two functions: its dynamic initializer 0x1429fb420 and its atexit
// destructor 0x142b83a50.
SettingT<GameSettingCollection> fCombatCoveredPathInitialAdvanceDistance("fCombatCoveredPathInitialAdvanceDistance", 192.0f);

// @f4 0x1429fb490
// src: PC_PDB_2019 0x1429fb490: fCombatCoveredPathInvestigateAdvanceDistance. One definition, two functions: its dynamic initializer 0x1429fb490 and its atexit
// destructor 0x142b83a90.
SettingT<GameSettingCollection> fCombatCoveredPathInvestigateAdvanceDistance("fCombatCoveredPathInvestigateAdvanceDistance", 512.0f);

// @f4 0x1429fb500
// src: PC_PDB_2019 0x1429fb500: fCombatCoveredPathInvestigateInitialAdvanceDistance. One definition, two functions: its dynamic initializer 0x1429fb500 and its atexit
// destructor 0x142b83ad0.
SettingT<GameSettingCollection> fCombatCoveredPathInvestigateInitialAdvanceDistance("fCombatCoveredPathInvestigateInitialAdvanceDistance", 384.0f);

// @f4 0x1429fb570
// src: PC_PDB_2019 0x1429fb570: fCombatCoveredPathInvestigateStopDistance. One definition, two functions: its dynamic initializer 0x1429fb570 and its atexit
// destructor 0x142b83b10.
SettingT<GameSettingCollection> fCombatCoveredPathInvestigateStopDistance("fCombatCoveredPathInvestigateStopDistance", 64.0f);

// @f4 0x1429fb5e0
// src: PC_PDB_2019 0x1429fb5e0: fCombatCoveredPathMinRange. One definition, two functions: its dynamic initializer 0x1429fb5e0 and its atexit
// destructor 0x142b83b50.
SettingT<GameSettingCollection> fCombatCoveredPathMinRange("fCombatCoveredPathMinRange", 1024.0f);

// @f4 0x1429fb650
// src: PC_PDB_2019 0x1429fb650: fCombatCoveredPathPathSearchRadiusOffset. One definition, two functions: its dynamic initializer 0x1429fb650 and its atexit
// destructor 0x142b83b90.
SettingT<GameSettingCollection> fCombatCoveredPathPathSearchRadiusOffset("fCombatCoveredPathPathSearchRadiusOffset", 128.0f);

// @f4 0x1429fb6c0
// src: PC_PDB_2019 0x1429fb6c0: fCombatCoveredPathPeekTime. One definition, two functions: its dynamic initializer 0x1429fb6c0 and its atexit
// destructor 0x142b83bd0.
SettingT<GameSettingCollection> fCombatCoveredPathPeekTime("fCombatCoveredPathPeekTime", 2.0f);

// @f4 0x1429fb730
// src: PC_PDB_2019 0x1429fb730: fCombatCoveredPathPeekWaitTime. One definition, two functions: its dynamic initializer 0x1429fb730 and its atexit
// destructor 0x142b83c10.
SettingT<GameSettingCollection> fCombatCoveredPathPeekWaitTime("fCombatCoveredPathPeekWaitTime", 0.0f);

// @f4 0x1429fb7a0
// src: PC_PDB_2019 0x1429fb7a0: fCombatCoveredPathSearchEndDistance. One definition, two functions: its dynamic initializer 0x1429fb7a0 and its atexit
// destructor 0x142b83c50.
SettingT<GameSettingCollection> fCombatCoveredPathSearchEndDistance("fCombatCoveredPathSearchEndDistance", 64.0f);

// @f4 0x1429fb810
// src: PC_PDB_2019 0x1429fb810: fCombatCoveredPathSearchMinDistance. One definition, two functions: its dynamic initializer 0x1429fb810 and its atexit
// destructor 0x142b83c90.
SettingT<GameSettingCollection> fCombatCoveredPathSearchMinDistance("fCombatCoveredPathSearchMinDistance", 32.0f);

// @f4 0x1429fb880
// src: PC_PDB_2019 0x1429fb880: fCombatCoveredPathSearchStartDistance. One definition, two functions: its dynamic initializer 0x1429fb880 and its atexit
// destructor 0x142b83cd0.
SettingT<GameSettingCollection> fCombatCoveredPathSearchStartDistance("fCombatCoveredPathSearchStartDistance", 128.0f);

// @f4 0x1429fb8f0
// src: PC_PDB_2019 0x1429fb8f0: fCombatCoveredPathStopDistance. One definition, two functions: its dynamic initializer 0x1429fb8f0 and its atexit
// destructor 0x142b83d10.
SettingT<GameSettingCollection> fCombatCoveredPathStopDistance("fCombatCoveredPathStopDistance", 256.0f);

// @f4 0x1429fb960
// src: PC_PDB_2019 0x1429fb960: fCombatCoveredPathStopUnknownDistance. One definition, two functions: its dynamic initializer 0x1429fb960 and its atexit
// destructor 0x142b83d50.
SettingT<GameSettingCollection> fCombatCoveredPathStopUnknownDistance("fCombatCoveredPathStopUnknownDistance", 128.0f);

// @f4 0x1429fb9d0
// src: PC_PDB_2019 0x1429fb9d0: fCombatCoveredPathSuppressiveFireScoreThreatDistance. One definition, two functions: its dynamic initializer 0x1429fb9d0 and its atexit
// destructor 0x142b83d90.
SettingT<GameSettingCollection> fCombatCoveredPathSuppressiveFireScoreThreatDistance("fCombatCoveredPathSuppressiveFireScoreThreatDistance", 8192.0f);

// @f4 0x1429fba40
// src: PC_PDB_2019 0x1429fba40: fCombatCoveredPathSuppressiveFireSuppressorAimAngle. One definition, two functions: its dynamic initializer 0x1429fba40 and its atexit
// destructor 0x142b83dd0.
SettingT<GameSettingCollection> fCombatCoveredPathSuppressiveFireSuppressorAimAngle("fCombatCoveredPathSuppressiveFireSuppressorAimAngle", 30.0f);

// @f4 0x1429fbab0
// src: PC_PDB_2019 0x1429fbab0: fCombatCoveredPathSuppressiveFireSuppressorDistance. One definition, two functions: its dynamic initializer 0x1429fbab0 and its atexit
// destructor 0x142b83e10.
SettingT<GameSettingCollection> fCombatCoveredPathSuppressiveFireSuppressorDistance("fCombatCoveredPathSuppressiveFireSuppressorDistance", 1024.0f);

// @f4 0x1429fbb20
// src: PC_PDB_2019 0x1429fbb20: fCombatCoveredPathSuppressiveFireSuppressorHeadingAngle. One definition, two functions: its dynamic initializer 0x1429fbb20 and its atexit
// destructor 0x142b83e50.
SettingT<GameSettingCollection> fCombatCoveredPathSuppressiveFireSuppressorHeadingAngle("fCombatCoveredPathSuppressiveFireSuppressorHeadingAngle", 45.0f);

// @f4 0x1429fbb90
// src: PC_PDB_2019 0x1429fbb90: fCombatCoveredPathSuppressiveFireSuppressorTimeLimit. One definition, two functions: its dynamic initializer 0x1429fbb90 and its atexit
// destructor 0x142b83e90.
SettingT<GameSettingCollection> fCombatCoveredPathSuppressiveFireSuppressorTimeLimit("fCombatCoveredPathSuppressiveFireSuppressorTimeLimit", 5.0f);

// @f4 0x1429fbc00
// src: PC_PDB_2019 0x1429fbc00: fCombatCoveredPathSuppressiveFireThreatDistance. One definition, two functions: its dynamic initializer 0x1429fbc00 and its atexit
// destructor 0x142b83ed0.
SettingT<GameSettingCollection> fCombatCoveredPathSuppressiveFireThreatDistance("fCombatCoveredPathSuppressiveFireThreatDistance", 1024.0f);

// @f4 0x1429fbc70
// src: PC_PDB_2019 0x1429fbc70: fCombatCoveredPathThreatLocationAngleThreshold. One definition, two functions: its dynamic initializer 0x1429fbc70 and its atexit
// destructor 0x142b83f10.
SettingT<GameSettingCollection> fCombatCoveredPathThreatLocationAngleThreshold("fCombatCoveredPathThreatLocationAngleThreshold", 30.0f);

// @f4 0x1429fbce0
// src: PC_PDB_2019 0x1429fbce0: fCombatCoveredPathThreatLocationOffsetMax. One definition, two functions: its dynamic initializer 0x1429fbce0 and its atexit
// destructor 0x142b83f50.
SettingT<GameSettingCollection> fCombatCoveredPathThreatLocationOffsetMax("fCombatCoveredPathThreatLocationOffsetMax", 1024.0f);

// @f4 0x1429fbd50
// src: PC_PDB_2019 0x1429fbd50: fCombatCoveredPathThreatLocationOffsetMin. One definition, two functions: its dynamic initializer 0x1429fbd50 and its atexit
// destructor 0x142b83f90.
SettingT<GameSettingCollection> fCombatCoveredPathThreatLocationOffsetMin("fCombatCoveredPathThreatLocationOffsetMin", 64.0f);

// @f4 0x1429fbdc0
// src: PC_PDB_2019 0x1429fbdc0: fCombatCoveredPathUpdatePathDistanceThreshold. One definition, two functions: its dynamic initializer 0x1429fbdc0 and its atexit
// destructor 0x142b83fd0.
SettingT<GameSettingCollection> fCombatCoveredPathUpdatePathDistanceThreshold("fCombatCoveredPathUpdatePathDistanceThreshold", 1536.0f);

// @f4 0x1429fbe30
// src: PC_PDB_2019 0x1429fbe30: fCombatCoveredPathUpdateStartDistanceThreshold. One definition, two functions: its dynamic initializer 0x1429fbe30 and its atexit
// destructor 0x142b84010.
SettingT<GameSettingCollection> fCombatCoveredPathUpdateStartDistanceThreshold("fCombatCoveredPathUpdateStartDistanceThreshold", 32.0f);

// @f4 0x1429fbea0
// src: PC_PDB_2019 0x1429fbea0: fCombatCoveredPathUpdateTime. One definition, two functions: its dynamic initializer 0x1429fbea0 and its atexit
// destructor 0x142b84050.
SettingT<GameSettingCollection> fCombatCoveredPathUpdateTime("fCombatCoveredPathUpdateTime", 0.25f);

// @f4 0x1429fbf10
// src: PC_PDB_2019 0x1429fbf10: fCombatCoveredPathWaitTime. One definition, two functions: its dynamic initializer 0x1429fbf10 and its atexit
// destructor 0x142b84090.
SettingT<GameSettingCollection> fCombatCoveredPathWaitTime("fCombatCoveredPathWaitTime", 1.0f);

// @f4 0x1429fbf80
// src: PC_PDB_2019 0x1429fbf80: fCombatCrouchChanceMax. One definition, two functions: its dynamic initializer 0x1429fbf80 and its atexit
// destructor 0x142b840d0.
SettingT<GameSettingCollection> fCombatCrouchChanceMax("fCombatCrouchChanceMax", 1.0f);

// @f4 0x1429fbff0
// src: PC_PDB_2019 0x1429fbff0: fCombatCrouchChanceMin. One definition, two functions: its dynamic initializer 0x1429fbff0 and its atexit
// destructor 0x142b84110.
SettingT<GameSettingCollection> fCombatCrouchChanceMin("fCombatCrouchChanceMin", 0.0f);

// @f4 0x1429fc060
// src: PC_PDB_2019 0x1429fc060: fCombatCrouchDelayTime. One definition, two functions: its dynamic initializer 0x1429fc060 and its atexit
// destructor 0x142b84150.
SettingT<GameSettingCollection> fCombatCrouchDelayTime("fCombatCrouchDelayTime", 5.0f);

// @f4 0x1429fc0d0
// src: PC_PDB_2019 0x1429fc0d0: fCombatCrouchMinTargetDistance. One definition, two functions: its dynamic initializer 0x1429fc0d0 and its atexit
// destructor 0x142b84190.
SettingT<GameSettingCollection> fCombatCrouchMinTargetDistance("fCombatCrouchMinTargetDistance", 256.0f);

// @f4 0x1429fc140
// src: PC_PDB_2019 0x1429fc140: fCombatCrouchSneakBonus. One definition, two functions: its dynamic initializer 0x1429fc140 and its atexit
// destructor 0x142b841d0.
SettingT<GameSettingCollection> fCombatCrouchSneakBonus("fCombatCrouchSneakBonus", 2.0f);

// @f4 0x1429fc1b0
// src: PC_PDB_2019 0x1429fc1b0: fCombatCrouchTimeMax. One definition, two functions: its dynamic initializer 0x1429fc1b0 and its atexit
// destructor 0x142b84210.
SettingT<GameSettingCollection> fCombatCrouchTimeMax("fCombatCrouchTimeMax", 6.0f);

// @f4 0x1429fc290
// src: PC_PDB_2019 0x1429fc290: fCombatDetectionAttackDuplicateDistanceThreshold. One definition, two functions: its dynamic initializer 0x1429fc290 and its atexit
// destructor 0x142b84290.
SettingT<GameSettingCollection> fCombatDetectionAttackDuplicateDistanceThreshold("fCombatDetectionAttackDuplicateDistanceThreshold", 192.0f);

// @f4 0x1429fc370
// src: PC_PDB_2019 0x1429fc370: fCombatDetectionAttackLocationConfirmedOffsetMax. One definition, two functions: its dynamic initializer 0x1429fc370 and its atexit
// destructor 0x142b84310.
SettingT<GameSettingCollection> fCombatDetectionAttackLocationConfirmedOffsetMax("fCombatDetectionAttackLocationConfirmedOffsetMax", 64.0f);

// @f4 0x1429fc3e0
// src: PC_PDB_2019 0x1429fc3e0: fCombatDetectionAttackLocationConfirmedOffsetMin. One definition, two functions: its dynamic initializer 0x1429fc3e0 and its atexit
// destructor 0x142b84350.
SettingT<GameSettingCollection> fCombatDetectionAttackLocationConfirmedOffsetMin("fCombatDetectionAttackLocationConfirmedOffsetMin", 16.0f);

// @f4 0x1429fc450
// src: PC_PDB_2019 0x1429fc450: fCombatDetectionAttackLocationSoundOffsetMax. One definition, two functions: its dynamic initializer 0x1429fc450 and its atexit
// destructor 0x142b84390.
SettingT<GameSettingCollection> fCombatDetectionAttackLocationSoundOffsetMax("fCombatDetectionAttackLocationSoundOffsetMax", 192.0f);

// @f4 0x1429fc4c0
// src: PC_PDB_2019 0x1429fc4c0: fCombatDetectionAttackLocationSoundOffsetMin. One definition, two functions: its dynamic initializer 0x1429fc4c0 and its atexit
// destructor 0x142b843d0.
SettingT<GameSettingCollection> fCombatDetectionAttackLocationSoundOffsetMin("fCombatDetectionAttackLocationSoundOffsetMin", 96.0f);

// @f4 0x1429fc530
// src: PC_PDB_2019 0x1429fc530: fCombatDetectionAttackLocationVisualOffsetMax. One definition, two functions: its dynamic initializer 0x1429fc530 and its atexit
// destructor 0x142b84410.
SettingT<GameSettingCollection> fCombatDetectionAttackLocationVisualOffsetMax("fCombatDetectionAttackLocationVisualOffsetMax", 128.0f);

// @f4 0x1429fc5a0
// src: PC_PDB_2019 0x1429fc5a0: fCombatDetectionAttackLocationVisualOffsetMin. One definition, two functions: its dynamic initializer 0x1429fc5a0 and its atexit
// destructor 0x142b84450.
SettingT<GameSettingCollection> fCombatDetectionAttackLocationVisualOffsetMin("fCombatDetectionAttackLocationVisualOffsetMin", 64.0f);

// @f4 0x1429fc610
// src: PC_PDB_2019 0x1429fc610: fCombatDetectionConfirmedAttackTime. One definition, two functions: its dynamic initializer 0x1429fc610 and its atexit
// destructor 0x142b84490.
SettingT<GameSettingCollection> fCombatDetectionConfirmedAttackTime("fCombatDetectionConfirmedAttackTime", 3.0f);

// @f4 0x1429fc680
// src: PC_PDB_2019 0x1429fc680: fCombatDetectionEventDuplicateDistanceThreshold. One definition, two functions: its dynamic initializer 0x1429fc680 and its atexit
// destructor 0x142b844d0.
SettingT<GameSettingCollection> fCombatDetectionEventDuplicateDistanceThreshold("fCombatDetectionEventDuplicateDistanceThreshold", 64.0f);

// @f4 0x1429fc6f0
// src: PC_PDB_2019 0x1429fc6f0: fCombatDetectionEventDuplicateTimeThreshold. One definition, two functions: its dynamic initializer 0x1429fc6f0 and its atexit
// destructor 0x142b84510.
SettingT<GameSettingCollection> fCombatDetectionEventDuplicateTimeThreshold("fCombatDetectionEventDuplicateTimeThreshold", 3.0f);

// @f4 0x1429fc760
// src: PC_PDB_2019 0x1429fc760: fCombatDetectionFleeingLostRemoveTime. One definition, two functions: its dynamic initializer 0x1429fc760 and its atexit
// destructor 0x142b84550.
SettingT<GameSettingCollection> fCombatDetectionFleeingLostRemoveTime("fCombatDetectionFleeingLostRemoveTime", 30.0f);

// @f4 0x1429fc7d0
// src: PC_PDB_2019 0x1429fc7d0: fCombatDetectionKnownDistanceLimit. One definition, two functions: its dynamic initializer 0x1429fc7d0 and its atexit
// destructor 0x142b84590.
SettingT<GameSettingCollection> fCombatDetectionKnownDistanceLimit("fCombatDetectionKnownDistanceLimit", 768.0f);

// @f4 0x1429fc840
// src: PC_PDB_2019 0x1429fc840: fCombatDetectionKnownTimeLimit. One definition, two functions: its dynamic initializer 0x1429fc840 and its atexit
// destructor 0x142b845d0.
SettingT<GameSettingCollection> fCombatDetectionKnownTimeLimit("fCombatDetectionKnownTimeLimit", 10.0f);

// @f4 0x1429fc8b0
// src: PC_PDB_2019 0x1429fc8b0: fCombatDetectionLostCheckKnownDistance. One definition, two functions: its dynamic initializer 0x1429fc8b0 and its atexit
// destructor 0x142b84610.
SettingT<GameSettingCollection> fCombatDetectionLostCheckKnownDistance("fCombatDetectionLostCheckKnownDistance", 256.0f);

// @f4 0x1429fc920
// src: PC_PDB_2019 0x1429fc920: fCombatDetectionLostRemoveDistance. One definition, two functions: its dynamic initializer 0x1429fc920 and its atexit
// destructor 0x142b84650.
SettingT<GameSettingCollection> fCombatDetectionLostRemoveDistance("fCombatDetectionLostRemoveDistance", 4096.0f);

// @f4 0x1429fc990
// src: PC_PDB_2019 0x1429fc990: fCombatDetectionLostRemoveDistanceTime. One definition, two functions: its dynamic initializer 0x1429fc990 and its atexit
// destructor 0x142b84690.
SettingT<GameSettingCollection> fCombatDetectionLostRemoveDistanceTime("fCombatDetectionLostRemoveDistanceTime", 60.0f);

// @f4 0x1429fca00
// src: PC_PDB_2019 0x1429fca00: fCombatDetectionLostRemoveTime. One definition, two functions: its dynamic initializer 0x1429fca00 and its atexit
// destructor 0x142b846d0.
SettingT<GameSettingCollection> fCombatDetectionLostRemoveTime("fCombatDetectionLostRemoveTime", 30.0f);

// @f4 0x1429fca70
// src: PC_PDB_2019 0x1429fca70: fCombatDetectionLostTimeLimit. One definition, two functions: its dynamic initializer 0x1429fca70 and its atexit
// destructor 0x142b84710.
SettingT<GameSettingCollection> fCombatDetectionLostTimeLimit("fCombatDetectionLostTimeLimit", 10.0f);

// @f4 0x1429fcae0
// src: PC_PDB_2019 0x1429fcae0: fCombatDetectionLowDetectionDistance. One definition, two functions: its dynamic initializer 0x1429fcae0 and its atexit
// destructor 0x142b84750.
SettingT<GameSettingCollection> fCombatDetectionLowDetectionDistance("fCombatDetectionLowDetectionDistance", 4096.0f);

// @f4 0x1429fcb50
// src: PC_PDB_2019 0x1429fcb50: fCombatDetectionLowPriorityDistance. One definition, two functions: its dynamic initializer 0x1429fcb50 and its atexit
// destructor 0x142b84790.
SettingT<GameSettingCollection> fCombatDetectionLowPriorityDistance("fCombatDetectionLowPriorityDistance", 2048.0f);

// @f4 0x1429fcbc0
// src: PC_PDB_2019 0x1429fcbc0: fCombatDetectionRangeMax. One definition, two functions: its dynamic initializer 0x1429fcbc0 and its atexit
// destructor 0x142b847d0.
SettingT<GameSettingCollection> fCombatDetectionRangeMax("fCombatDetectionRangeMax", 8192.0f);

// @f4 0x1429fcc30
// src: PC_PDB_2019 0x1429fcc30: fCombatDetectionRangeOffset. One definition, two functions: its dynamic initializer 0x1429fcc30 and its atexit
// destructor 0x142b84810.
SettingT<GameSettingCollection> fCombatDetectionRangeOffset("fCombatDetectionRangeOffset", 96.0f);

// @f4 0x1429fcca0
// src: PC_PDB_2019 0x1429fcca0: fCombatDetectionSuspectedAttackTimeLimit. One definition, two functions: its dynamic initializer 0x1429fcca0 and its atexit
// destructor 0x142b84850.
SettingT<GameSettingCollection> fCombatDetectionSuspectedAttackTimeLimit("fCombatDetectionSuspectedAttackTimeLimit", 15.0f);

// @f4 0x1429fcd10
// src: PC_PDB_2019 0x1429fcd10: fCombatDetectionSuspectedDistanceLimit. One definition, two functions: its dynamic initializer 0x1429fcd10 and its atexit
// destructor 0x142b84890.
SettingT<GameSettingCollection> fCombatDetectionSuspectedDistanceLimit("fCombatDetectionSuspectedDistanceLimit", 192.0f);

// @f4 0x1429fcd80
// src: PC_PDB_2019 0x1429fcd80: fCombatDetectionSuspectedKnownTimeLimit. One definition, two functions: its dynamic initializer 0x1429fcd80 and its atexit
// destructor 0x142b848d0.
SettingT<GameSettingCollection> fCombatDetectionSuspectedKnownTimeLimit("fCombatDetectionSuspectedKnownTimeLimit", 5.0f);

// @f4 0x1429fcdf0
// src: PC_PDB_2019 0x1429fcdf0: fCombatDetectionVeryLowPriorityDistance. One definition, two functions: its dynamic initializer 0x1429fcdf0 and its atexit
// destructor 0x142b84910.
SettingT<GameSettingCollection> fCombatDetectionVeryLowPriorityDistance("fCombatDetectionVeryLowPriorityDistance", 4096.0f);

// @f4 0x1429fce60
// src: PC_PDB_2019 0x1429fce60: fCombatDiveBombChanceMax. One definition, two functions: its dynamic initializer 0x1429fce60 and its atexit
// destructor 0x142b84950.
SettingT<GameSettingCollection> fCombatDiveBombChanceMax("fCombatDiveBombChanceMax", 1.0f);

// @f4 0x1429fced0
// src: PC_PDB_2019 0x1429fced0: fCombatDiveBombChanceMin. One definition, two functions: its dynamic initializer 0x1429fced0 and its atexit
// destructor 0x142b84990.
SettingT<GameSettingCollection> fCombatDiveBombChanceMin("fCombatDiveBombChanceMin", 0.0f);

// @f4 0x1429fcf40
// src: PC_PDB_2019 0x1429fcf40: fCombatDiveBombOffsetPercent. One definition, two functions: its dynamic initializer 0x1429fcf40 and its atexit
// destructor 0x142b849d0.
SettingT<GameSettingCollection> fCombatDiveBombOffsetPercent("fCombatDiveBombOffsetPercent", 0.1f);

// @f4 0x1429fcfb0
// src: PC_PDB_2019 0x1429fcfb0: fCombatDiveBombSlowDownDistance. One definition, two functions: its dynamic initializer 0x1429fcfb0 and its atexit
// destructor 0x142b84a10.
SettingT<GameSettingCollection> fCombatDiveBombSlowDownDistance("fCombatDiveBombSlowDownDistance", 4096.0f);

// @f4 0x1429fd020
// src: PC_PDB_2019 0x1429fd020: fCombatDodgeAccelerationMult. One definition, two functions: its dynamic initializer 0x1429fd020 and its atexit
// destructor 0x142b84a50.
SettingT<GameSettingCollection> fCombatDodgeAccelerationMult("fCombatDodgeAccelerationMult", 10.0f);

// @f4 0x1429fd090
// src: PC_PDB_2019 0x1429fd090: fCombatDodgeAcceptableThreatScoreMult. One definition, two functions: its dynamic initializer 0x1429fd090 and its atexit
// destructor 0x142b84a90.
SettingT<GameSettingCollection> fCombatDodgeAcceptableThreatScoreMult("fCombatDodgeAcceptableThreatScoreMult", 0.5f);

// @f4 0x1429fd100
// src: PC_PDB_2019 0x1429fd100: fCombatDodgeAnimationDistanceOffset. One definition, two functions: its dynamic initializer 0x1429fd100 and its atexit
// destructor 0x142b84ad0.
SettingT<GameSettingCollection> fCombatDodgeAnimationDistanceOffset("fCombatDodgeAnimationDistanceOffset", -16.0f);

// @f4 0x1429fd170
// src: PC_PDB_2019 0x1429fd170: fCombatDodgeAnticipateThreatTime. One definition, two functions: its dynamic initializer 0x1429fd170 and its atexit
// destructor 0x142b84b10.
SettingT<GameSettingCollection> fCombatDodgeAnticipateThreatTime("fCombatDodgeAnticipateThreatTime", 2.0f);

// @f4 0x1429fd1e0
// src: PC_PDB_2019 0x1429fd1e0: fCombatDodgeBufferDistance. One definition, two functions: its dynamic initializer 0x1429fd1e0 and its atexit
// destructor 0x142b84b50.
SettingT<GameSettingCollection> fCombatDodgeBufferDistance("fCombatDodgeBufferDistance", 64.0f);

// @f4 0x1429fd250
// src: PC_PDB_2019 0x1429fd250: fCombatDodgeChanceMax. One definition, two functions: its dynamic initializer 0x1429fd250 and its atexit
// destructor 0x142b84b90.
SettingT<GameSettingCollection> fCombatDodgeChanceMax("fCombatDodgeChanceMax", 1.0f);

// @f4 0x1429fd2c0
// src: PC_PDB_2019 0x1429fd2c0: fCombatDodgeChanceMin. One definition, two functions: its dynamic initializer 0x1429fd2c0 and its atexit
// destructor 0x142b84bd0.
SettingT<GameSettingCollection> fCombatDodgeChanceMin("fCombatDodgeChanceMin", 0.0f);

// @f4 0x1429fd330
// src: PC_PDB_2019 0x1429fd330: fCombatDodgeCheckThreatTime. One definition, two functions: its dynamic initializer 0x1429fd330 and its atexit
// destructor 0x142b84c10.
SettingT<GameSettingCollection> fCombatDodgeCheckThreatTime("fCombatDodgeCheckThreatTime", 0.1f);

// @f4 0x1429fd3a0
// src: PC_PDB_2019 0x1429fd3a0: fCombatDodgeDecelerationMult. One definition, two functions: its dynamic initializer 0x1429fd3a0 and its atexit
// destructor 0x142b84c50.
SettingT<GameSettingCollection> fCombatDodgeDecelerationMult("fCombatDodgeDecelerationMult", 10.0f);

// @f4 0x1429fd410
// src: PC_PDB_2019 0x1429fd410: fCombatDodgeGlanceTime. One definition, two functions: its dynamic initializer 0x1429fd410 and its atexit
// destructor 0x142b84c90.
SettingT<GameSettingCollection> fCombatDodgeGlanceTime("fCombatDodgeGlanceTime", 0.5f);

// @f4 0x1429fd480
// src: PC_PDB_2019 0x1429fd480: fCombatDodgeMovingReactionTime. One definition, two functions: its dynamic initializer 0x1429fd480 and its atexit
// destructor 0x142b84cd0.
SettingT<GameSettingCollection> fCombatDodgeMovingReactionTime("fCombatDodgeMovingReactionTime", 0.25f);

// @f4 0x1429fd4f0
// src: PC_PDB_2019 0x1429fd4f0: fCombatDodgeReactionTime. One definition, two functions: its dynamic initializer 0x1429fd4f0 and its atexit
// destructor 0x142b84d10.
SettingT<GameSettingCollection> fCombatDodgeReactionTime("fCombatDodgeReactionTime", 0.15f);

// @f4 0x1429fd560
// src: PC_PDB_2019 0x1429fd560: fCombatDodgeWaitTime. One definition, two functions: its dynamic initializer 0x1429fd560 and its atexit
// destructor 0x142b84d50.
SettingT<GameSettingCollection> fCombatDodgeWaitTime("fCombatDodgeWaitTime", 1.0f);

// @f4 0x1429fd5d0
// src: PC_PDB_2019 0x1429fd5d0: fCombatEffectiveDistanceAnticipateTime. One definition, two functions: its dynamic initializer 0x1429fd5d0 and its atexit
// destructor 0x142b84d90.
SettingT<GameSettingCollection> fCombatEffectiveDistanceAnticipateTime("fCombatEffectiveDistanceAnticipateTime", 1.0f);

// @f4 0x1429fd640
// src: PC_PDB_2019 0x1429fd640: fCombatEvadeAccelerationMult. One definition, two functions: its dynamic initializer 0x1429fd640 and its atexit
// destructor 0x142b84dd0.
SettingT<GameSettingCollection> fCombatEvadeAccelerationMult("fCombatEvadeAccelerationMult", 10.0f);

// @f4 0x1429fd6b0
// src: PC_PDB_2019 0x1429fd6b0: fCombatEvadeAcceptableThreatScoreMult. One definition, two functions: its dynamic initializer 0x1429fd6b0 and its atexit
// destructor 0x142b84e10.
SettingT<GameSettingCollection> fCombatEvadeAcceptableThreatScoreMult("fCombatEvadeAcceptableThreatScoreMult", 0.75f);

// @f4 0x1429fd720
// src: PC_PDB_2019 0x1429fd720: fCombatEvadeAnimationDistanceOffset. One definition, two functions: its dynamic initializer 0x1429fd720 and its atexit
// destructor 0x142b84e50.
SettingT<GameSettingCollection> fCombatEvadeAnimationDistanceOffset("fCombatEvadeAnimationDistanceOffset", -16.0f);

// @f4 0x1429fd790
// src: PC_PDB_2019 0x1429fd790: fCombatEvadeAnticipateThreatTime. One definition, two functions: its dynamic initializer 0x1429fd790 and its atexit
// destructor 0x142b84e90.
SettingT<GameSettingCollection> fCombatEvadeAnticipateThreatTime("fCombatEvadeAnticipateThreatTime", 1.0f);

// @f4 0x1429fd800
// src: PC_PDB_2019 0x1429fd800: fCombatEvadeChanceMax. One definition, two functions: its dynamic initializer 0x1429fd800 and its atexit
// destructor 0x142b84ed0.
SettingT<GameSettingCollection> fCombatEvadeChanceMax("fCombatEvadeChanceMax", 1.0f);

// @f4 0x1429fd870
// src: PC_PDB_2019 0x1429fd870: fCombatEvadeChanceMin. One definition, two functions: its dynamic initializer 0x1429fd870 and its atexit
// destructor 0x142b84f10.
SettingT<GameSettingCollection> fCombatEvadeChanceMin("fCombatEvadeChanceMin", 0.0f);

// @f4 0x1429fd8e0
// src: PC_PDB_2019 0x1429fd8e0: fCombatEvadeDecelerationMult. One definition, two functions: its dynamic initializer 0x1429fd8e0 and its atexit
// destructor 0x142b84f50.
SettingT<GameSettingCollection> fCombatEvadeDecelerationMult("fCombatEvadeDecelerationMult", 10.0f);

// @f4 0x1429fd950
// src: PC_PDB_2019 0x1429fd950: fCombatEvadeDistance. One definition, two functions: its dynamic initializer 0x1429fd950 and its atexit
// destructor 0x142b84f90.
SettingT<GameSettingCollection> fCombatEvadeDistance("fCombatEvadeDistance", 256.0f);

// @f4 0x1429fda30
// src: PC_PDB_2019 0x1429fda30: fCombatEvadeMinPathDistance. One definition, two functions: its dynamic initializer 0x1429fda30 and its atexit
// destructor 0x142b85010.
SettingT<GameSettingCollection> fCombatEvadeMinPathDistance("fCombatEvadeMinPathDistance", 256.0f);

// @f4 0x1429fdaa0
// src: PC_PDB_2019 0x1429fdaa0: fCombatEvadeReactionTime. One definition, two functions: its dynamic initializer 0x1429fdaa0 and its atexit
// destructor 0x142b85050.
SettingT<GameSettingCollection> fCombatEvadeReactionTime("fCombatEvadeReactionTime", 0.25f);

// @f4 0x1429fdb10
// src: PC_PDB_2019 0x1429fdb10: fCombatEvadeRestartPathDistance. One definition, two functions: its dynamic initializer 0x1429fdb10 and its atexit
// destructor 0x142b85090.
SettingT<GameSettingCollection> fCombatEvadeRestartPathDistance("fCombatEvadeRestartPathDistance", 64.0f);

// @f4 0x1429fdb80
// src: PC_PDB_2019 0x1429fdb80: fCombatEvadeThreatAngle. One definition, two functions: its dynamic initializer 0x1429fdb80 and its atexit
// destructor 0x142b850d0.
SettingT<GameSettingCollection> fCombatEvadeThreatAngle("fCombatEvadeThreatAngle", 20.0f);

// @f4 0x1429fdbf0
// src: PC_PDB_2019 0x1429fdbf0: fCombatFallbackChanceMax. One definition, two functions: its dynamic initializer 0x1429fdbf0 and its atexit
// destructor 0x142b85110.
SettingT<GameSettingCollection> fCombatFallbackChanceMax("fCombatFallbackChanceMax", 0.5f);

// @f4 0x1429fdcd0
// src: PC_PDB_2019 0x1429fdcd0: fCombatFallbackDistanceMax. One definition, two functions: its dynamic initializer 0x1429fdcd0 and its atexit
// destructor 0x142b85190.
SettingT<GameSettingCollection> fCombatFallbackDistanceMax("fCombatFallbackDistanceMax", 256.0f);

// @f4 0x1429fdd40
// src: PC_PDB_2019 0x1429fdd40: fCombatFallbackDistanceMin. One definition, two functions: its dynamic initializer 0x1429fdd40 and its atexit
// destructor 0x142b851d0.
SettingT<GameSettingCollection> fCombatFallbackDistanceMin("fCombatFallbackDistanceMin", 96.0f);

// @f4 0x1429fddb0
// src: PC_PDB_2019 0x1429fddb0: fCombatFallbackMaxAngle. One definition, two functions: its dynamic initializer 0x1429fddb0 and its atexit
// destructor 0x142b85210.
SettingT<GameSettingCollection> fCombatFallbackMaxAngle("fCombatFallbackMaxAngle", 20.0f);

// @f4 0x1429fde20
// src: PC_PDB_2019 0x1429fde20: fCombatFallbackMinMovementDistance. One definition, two functions: its dynamic initializer 0x1429fde20 and its atexit
// destructor 0x142b85250.
SettingT<GameSettingCollection> fCombatFallbackMinMovementDistance("fCombatFallbackMinMovementDistance", 64.0f);

// @f4 0x1429fde90
// src: PC_PDB_2019 0x1429fde90: fCombatFallbackWaitTimeMax. One definition, two functions: its dynamic initializer 0x1429fde90 and its atexit
// destructor 0x142b85290.
SettingT<GameSettingCollection> fCombatFallbackWaitTimeMax("fCombatFallbackWaitTimeMax", 1.5f);

// @f4 0x1429fdf70
// src: PC_PDB_2019 0x1429fdf70: fCombatFindAllyAttackLocationAllyRadius. One definition, two functions: its dynamic initializer 0x1429fdf70 and its atexit
// destructor 0x142b85310.
SettingT<GameSettingCollection> fCombatFindAllyAttackLocationAllyRadius("fCombatFindAllyAttackLocationAllyRadius", 64.0f);

// @f4 0x1429fdfe0
// src: PC_PDB_2019 0x1429fdfe0: fCombatFindAllyAttackLocationDistanceMax. One definition, two functions: its dynamic initializer 0x1429fdfe0 and its atexit
// destructor 0x142b85350.
SettingT<GameSettingCollection> fCombatFindAllyAttackLocationDistanceMax("fCombatFindAllyAttackLocationDistanceMax", 4096.0f);

// @f4 0x1429fe050
// src: PC_PDB_2019 0x1429fe050: fCombatFindAllyAttackLocationDistanceMin. One definition, two functions: its dynamic initializer 0x1429fe050 and its atexit
// destructor 0x142b85390.
SettingT<GameSettingCollection> fCombatFindAllyAttackLocationDistanceMin("fCombatFindAllyAttackLocationDistanceMin", 256.0f);

// @f4 0x1429fe0c0
// src: PC_PDB_2019 0x1429fe0c0: fCombatFindAttackLocationAvoidTargetCost. One definition, two functions: its dynamic initializer 0x1429fe0c0 and its atexit
// destructor 0x142b853d0.
SettingT<GameSettingCollection> fCombatFindAttackLocationAvoidTargetCost("fCombatFindAttackLocationAvoidTargetCost", 2.0f);

// @f4 0x1429fe130
// src: PC_PDB_2019 0x1429fe130: fCombatFindAttackLocationAvoidTargetRadius. One definition, two functions: its dynamic initializer 0x1429fe130 and its atexit
// destructor 0x142b85410.
SettingT<GameSettingCollection> fCombatFindAttackLocationAvoidTargetRadius("fCombatFindAttackLocationAvoidTargetRadius", 256.0f);

// @f4 0x1429fe1a0
// src: PC_PDB_2019 0x1429fe1a0: fCombatFindAttackLocationCheckLOSInitialTime. One definition, two functions: its dynamic initializer 0x1429fe1a0 and its atexit
// destructor 0x142b85450.
SettingT<GameSettingCollection> fCombatFindAttackLocationCheckLOSInitialTime("fCombatFindAttackLocationCheckLOSInitialTime", 1.0f);

// @f4 0x1429fe210
// src: PC_PDB_2019 0x1429fe210: fCombatFindAttackLocationCheckLOSUpdateTime. One definition, two functions: its dynamic initializer 0x1429fe210 and its atexit
// destructor 0x142b85490.
SettingT<GameSettingCollection> fCombatFindAttackLocationCheckLOSUpdateTime("fCombatFindAttackLocationCheckLOSUpdateTime", 0.25f);

// @f4 0x1429fe280
// src: PC_PDB_2019 0x1429fe280: fCombatFindAttackLocationFailedDelayTime. One definition, two functions: its dynamic initializer 0x1429fe280 and its atexit
// destructor 0x142b854d0.
SettingT<GameSettingCollection> fCombatFindAttackLocationFailedDelayTime("fCombatFindAttackLocationFailedDelayTime", 5.0f);

// @f4 0x1429fe2f0
// src: PC_PDB_2019 0x1429fe2f0: fCombatFindAttackLocationFindPartnerDistance. One definition, two functions: its dynamic initializer 0x1429fe2f0 and its atexit
// destructor 0x142b85510.
SettingT<GameSettingCollection> fCombatFindAttackLocationFindPartnerDistance("fCombatFindAttackLocationFindPartnerDistance", 768.0f);

// @f4 0x1429fe360
// src: PC_PDB_2019 0x1429fe360: fCombatFindAttackLocationGoalHeuristicOutsideRangeMult. One definition, two functions: its dynamic initializer 0x1429fe360 and its atexit
// destructor 0x142b85550.
SettingT<GameSettingCollection> fCombatFindAttackLocationGoalHeuristicOutsideRangeMult("fCombatFindAttackLocationGoalHeuristicOutsideRangeMult", 2.0f);

// @f4 0x1429fe3d0
// src: PC_PDB_2019 0x1429fe3d0: fCombatFindAttackLocationGoalHeuristicOutsideRangePenalty. One definition, two functions: its dynamic initializer 0x1429fe3d0 and its atexit
// destructor 0x142b85590.
SettingT<GameSettingCollection> fCombatFindAttackLocationGoalHeuristicOutsideRangePenalty("fCombatFindAttackLocationGoalHeuristicOutsideRangePenalty", 1024.0f);

// @f4 0x1429fe440
// src: PC_PDB_2019 0x1429fe440: fCombatFindAttackLocationKeyAngle. One definition, two functions: its dynamic initializer 0x1429fe440 and its atexit
// destructor 0x142b855d0.
SettingT<GameSettingCollection> fCombatFindAttackLocationKeyAngle("fCombatFindAttackLocationKeyAngle", 5.0f);

// @f4 0x1429fe4b0
// src: PC_PDB_2019 0x1429fe4b0: fCombatFindAttackLocationLedgeHeight. One definition, two functions: its dynamic initializer 0x1429fe4b0 and its atexit
// destructor 0x142b85610.
SettingT<GameSettingCollection> fCombatFindAttackLocationLedgeHeight("fCombatFindAttackLocationLedgeHeight", 128.0f);

// @f4 0x1429fe520
// src: PC_PDB_2019 0x1429fe520: fCombatFindAttackLocationMinimumDistance. One definition, two functions: its dynamic initializer 0x1429fe520 and its atexit
// destructor 0x142b85650.
SettingT<GameSettingCollection> fCombatFindAttackLocationMinimumDistance("fCombatFindAttackLocationMinimumDistance", 16.0f);

// @f4 0x1429fe590
// src: PC_PDB_2019 0x1429fe590: fCombatFindAttackLocationNearTargetDistance. One definition, two functions: its dynamic initializer 0x1429fe590 and its atexit
// destructor 0x142b85690.
SettingT<GameSettingCollection> fCombatFindAttackLocationNearTargetDistance("fCombatFindAttackLocationNearTargetDistance", 512.0f);

// @f4 0x1429fe600
// src: PC_PDB_2019 0x1429fe600: fCombatFindAttackLocationSearchDistanceMax. One definition, two functions: its dynamic initializer 0x1429fe600 and its atexit
// destructor 0x142b856d0.
SettingT<GameSettingCollection> fCombatFindAttackLocationSearchDistanceMax("fCombatFindAttackLocationSearchDistanceMax", 4096.0f);

// @f4 0x1429fe670
// src: PC_PDB_2019 0x1429fe670: fCombatFindAttackLocationSearchDistanceMid. One definition, two functions: its dynamic initializer 0x1429fe670 and its atexit
// destructor 0x142b85710.
SettingT<GameSettingCollection> fCombatFindAttackLocationSearchDistanceMid("fCombatFindAttackLocationSearchDistanceMid", 2048.0f);

// @f4 0x1429fe6e0
// src: PC_PDB_2019 0x1429fe6e0: fCombatFindAttackLocationSearchDistanceMin. One definition, two functions: its dynamic initializer 0x1429fe6e0 and its atexit
// destructor 0x142b85750.
SettingT<GameSettingCollection> fCombatFindAttackLocationSearchDistanceMin("fCombatFindAttackLocationSearchDistanceMin", 1024.0f);

// @f4 0x1429fe750
// src: PC_PDB_2019 0x1429fe750: fCombatFindLateralAttackLocationDistanceMax. One definition, two functions: its dynamic initializer 0x1429fe750 and its atexit
// destructor 0x142b85790.
SettingT<GameSettingCollection> fCombatFindLateralAttackLocationDistanceMax("fCombatFindLateralAttackLocationDistanceMax", 512.0f);

// @f4 0x1429fe7c0
// src: PC_PDB_2019 0x1429fe7c0: fCombatFindLateralAttackLocationDistanceMin. One definition, two functions: its dynamic initializer 0x1429fe7c0 and its atexit
// destructor 0x142b857d0.
SettingT<GameSettingCollection> fCombatFindLateralAttackLocationDistanceMin("fCombatFindLateralAttackLocationDistanceMin", 64.0f);

// @f4 0x1429fe8a0
// src: PC_PDB_2019 0x1429fe8a0: fCombatFindPartnerUsingCoverScoreMult. One definition, two functions: its dynamic initializer 0x1429fe8a0 and its atexit
// destructor 0x142b85850.
SettingT<GameSettingCollection> fCombatFindPartnerUsingCoverScoreMult("fCombatFindPartnerUsingCoverScoreMult", 0.1f);

// @f4 0x1429fe910
// src: PC_PDB_2019 0x1429fe910: fCombatFindValidLocationMinDistance. One definition, two functions: its dynamic initializer 0x1429fe910 and its atexit
// destructor 0x142b85890.
SettingT<GameSettingCollection> fCombatFindValidLocationMinDistance("fCombatFindValidLocationMinDistance", 128.0f);

// @f4 0x1429fe980
// src: PC_PDB_2019 0x1429fe980: fCombatFlankingAngleOffset. One definition, two functions: its dynamic initializer 0x1429fe980 and its atexit
// destructor 0x142b858d0.
SettingT<GameSettingCollection> fCombatFlankingAngleOffset("fCombatFlankingAngleOffset", 22.5f);

// @f4 0x1429fe9f0
// src: PC_PDB_2019 0x1429fe9f0: fCombatFlankingAngleOffsetCostMult. One definition, two functions: its dynamic initializer 0x1429fe9f0 and its atexit
// destructor 0x142b85910.
SettingT<GameSettingCollection> fCombatFlankingAngleOffsetCostMult("fCombatFlankingAngleOffsetCostMult", 10.0f);

// @f4 0x1429fea60
// src: PC_PDB_2019 0x1429fea60: fCombatFlankingAngleOffsetMax. One definition, two functions: its dynamic initializer 0x1429fea60 and its atexit
// destructor 0x142b85950.
SettingT<GameSettingCollection> fCombatFlankingAngleOffsetMax("fCombatFlankingAngleOffsetMax", 30.0f);

// @f4 0x1429fead0
// src: PC_PDB_2019 0x1429fead0: fCombatFlankingDirectionDistanceMult. One definition, two functions: its dynamic initializer 0x1429fead0 and its atexit
// destructor 0x142b85990.
SettingT<GameSettingCollection> fCombatFlankingDirectionDistanceMult("fCombatFlankingDirectionDistanceMult", 0.2f);

// @f4 0x1429feb40
// src: PC_PDB_2019 0x1429feb40: fCombatFlankingDirectionDistancePercentMult. One definition, two functions: its dynamic initializer 0x1429feb40 and its atexit
// destructor 0x142b859d0.
SettingT<GameSettingCollection> fCombatFlankingDirectionDistancePercentMult("fCombatFlankingDirectionDistancePercentMult", 1.0f);

// @f4 0x1429febb0
// src: PC_PDB_2019 0x1429febb0: fCombatFlankingDirectionDistancePercentRange. One definition, two functions: its dynamic initializer 0x1429febb0 and its atexit
// destructor 0x142b85a10.
SettingT<GameSettingCollection> fCombatFlankingDirectionDistancePercentRange("fCombatFlankingDirectionDistancePercentRange", 0.5f);

// @f4 0x1429fec20
// src: PC_PDB_2019 0x1429fec20: fCombatFlankingDirectionGoalAngleOffset. One definition, two functions: its dynamic initializer 0x1429fec20 and its atexit
// destructor 0x142b85a50.
SettingT<GameSettingCollection> fCombatFlankingDirectionGoalAngleOffset("fCombatFlankingDirectionGoalAngleOffset", 15.0f);

// @f4 0x1429fec90
// src: PC_PDB_2019 0x1429fec90: fCombatFlankingDirectionMult. One definition, two functions: its dynamic initializer 0x1429fec90 and its atexit
// destructor 0x142b85a90.
SettingT<GameSettingCollection> fCombatFlankingDirectionMult("fCombatFlankingDirectionMult", 10.0f);

// @f4 0x1429fed00
// src: PC_PDB_2019 0x1429fed00: fCombatFlankingDirectionOffsetCostMult. One definition, two functions: its dynamic initializer 0x1429fed00 and its atexit
// destructor 0x142b85ad0.
SettingT<GameSettingCollection> fCombatFlankingDirectionOffsetCostMult("fCombatFlankingDirectionOffsetCostMult", 5.0f);

// @f4 0x1429fed70
// src: PC_PDB_2019 0x1429fed70: fCombatFlankingDirectionRotateAngleOffset. One definition, two functions: its dynamic initializer 0x1429fed70 and its atexit
// destructor 0x142b85b10.
SettingT<GameSettingCollection> fCombatFlankingDirectionRotateAngleOffset("fCombatFlankingDirectionRotateAngleOffset", 15.0f);

// @f4 0x1429fede0
// src: PC_PDB_2019 0x1429fede0: fCombatFlankingDirectionStartAngleCost. One definition, two functions: its dynamic initializer 0x1429fede0 and its atexit
// destructor 0x142b85b50.
SettingT<GameSettingCollection> fCombatFlankingDirectionStartAngleCost("fCombatFlankingDirectionStartAngleCost", 256.0f);

// @f4 0x1429fee50
// src: PC_PDB_2019 0x1429fee50: fCombatFlankingDirectionStartAngleMax. One definition, two functions: its dynamic initializer 0x1429fee50 and its atexit
// destructor 0x142b85b90.
SettingT<GameSettingCollection> fCombatFlankingDirectionStartAngleMax("fCombatFlankingDirectionStartAngleMax", 30.0f);

// @f4 0x1429feec0
// src: PC_PDB_2019 0x1429feec0: fCombatFlankingDirectionStartAngleMin. One definition, two functions: its dynamic initializer 0x1429feec0 and its atexit
// destructor 0x142b85bd0.
SettingT<GameSettingCollection> fCombatFlankingDirectionStartAngleMin("fCombatFlankingDirectionStartAngleMin", 15.0f);

// @f4 0x1429fef30
// src: PC_PDB_2019 0x1429fef30: fCombatFlankingDisableAttackTime. One definition, two functions: its dynamic initializer 0x1429fef30 and its atexit
// destructor 0x142b85c10.
SettingT<GameSettingCollection> fCombatFlankingDisableAttackTime("fCombatFlankingDisableAttackTime", 1.0f);

// @f4 0x1429fefa0
// src: PC_PDB_2019 0x1429fefa0: fCombatFlankingDistanceMax. One definition, two functions: its dynamic initializer 0x1429fefa0 and its atexit
// destructor 0x142b85c50.
SettingT<GameSettingCollection> fCombatFlankingDistanceMax("fCombatFlankingDistanceMax", 1024.0f);

// @f4 0x1429ff010
// src: PC_PDB_2019 0x1429ff010: fCombatFlankingDistanceMin. One definition, two functions: its dynamic initializer 0x1429ff010 and its atexit
// destructor 0x142b85c90.
SettingT<GameSettingCollection> fCombatFlankingDistanceMin("fCombatFlankingDistanceMin", 64.0f);

// @f4 0x1429ff080
// src: PC_PDB_2019 0x1429ff080: fCombatFlankingDistractChanceMax. One definition, two functions: its dynamic initializer 0x1429ff080 and its atexit
// destructor 0x142b85cd0.
SettingT<GameSettingCollection> fCombatFlankingDistractChanceMax("fCombatFlankingDistractChanceMax", 1.0f);

// @f4 0x1429ff1d0
// src: PC_PDB_2019 0x1429ff1d0: fCombatFlankingDistractDistanceMin. One definition, two functions: its dynamic initializer 0x1429ff1d0 and its atexit
// destructor 0x142b85d90.
SettingT<GameSettingCollection> fCombatFlankingDistractDistanceMin("fCombatFlankingDistractDistanceMin", 64.0f);

// @f4 0x1429ff240
// src: PC_PDB_2019 0x1429ff240: fCombatFlankingDistractSwitchDirectionChance. One definition, two functions: its dynamic initializer 0x1429ff240 and its atexit
// destructor 0x142b85dd0.
SettingT<GameSettingCollection> fCombatFlankingDistractSwitchDirectionChance("fCombatFlankingDistractSwitchDirectionChance", 0.5f);

// @f4 0x1429ff2b0
// src: PC_PDB_2019 0x1429ff2b0: fCombatFlankingDistractTargetLifeTimeMax. One definition, two functions: its dynamic initializer 0x1429ff2b0 and its atexit
// destructor 0x142b85e10.
SettingT<GameSettingCollection> fCombatFlankingDistractTargetLifeTimeMax("fCombatFlankingDistractTargetLifeTimeMax", 20.0f);

// @f4 0x1429ff320
// src: PC_PDB_2019 0x1429ff320: fCombatFlankingDistractTargetLifeTimeMin. One definition, two functions: its dynamic initializer 0x1429ff320 and its atexit
// destructor 0x142b85e50.
SettingT<GameSettingCollection> fCombatFlankingDistractTargetLifeTimeMin("fCombatFlankingDistractTargetLifeTimeMin", 4.0f);

// @f4 0x1429ff390
// src: PC_PDB_2019 0x1429ff390: fCombatFlankingDistractUpdateDistance. One definition, two functions: its dynamic initializer 0x1429ff390 and its atexit
// destructor 0x142b85e90.
SettingT<GameSettingCollection> fCombatFlankingDistractUpdateDistance("fCombatFlankingDistractUpdateDistance", 256.0f);

// @f4 0x1429ff400
// src: PC_PDB_2019 0x1429ff400: fCombatFlankingDistractUpdateTime. One definition, two functions: its dynamic initializer 0x1429ff400 and its atexit
// destructor 0x142b85ed0.
SettingT<GameSettingCollection> fCombatFlankingDistractUpdateTime("fCombatFlankingDistractUpdateTime", 0.5f);

// @f4 0x1429ff470
// src: PC_PDB_2019 0x1429ff470: fCombatFlankingDistractUpdateTimeMax. One definition, two functions: its dynamic initializer 0x1429ff470 and its atexit
// destructor 0x142b85f10.
SettingT<GameSettingCollection> fCombatFlankingDistractUpdateTimeMax("fCombatFlankingDistractUpdateTimeMax", 5.0f);

// @f4 0x1429ff4e0
// src: PC_PDB_2019 0x1429ff4e0: fCombatFlankingGoalAngleFarMax. One definition, two functions: its dynamic initializer 0x1429ff4e0 and its atexit
// destructor 0x142b85f50.
SettingT<GameSettingCollection> fCombatFlankingGoalAngleFarMax("fCombatFlankingGoalAngleFarMax", 30.0f);

// @f4 0x1429ff550
// src: PC_PDB_2019 0x1429ff550: fCombatFlankingGoalAngleFarMaxDistance. One definition, two functions: its dynamic initializer 0x1429ff550 and its atexit
// destructor 0x142b85f90.
SettingT<GameSettingCollection> fCombatFlankingGoalAngleFarMaxDistance("fCombatFlankingGoalAngleFarMaxDistance", 1024.0f);

// @f4 0x1429ff5c0
// src: PC_PDB_2019 0x1429ff5c0: fCombatFlankingGoalAngleFarMin. One definition, two functions: its dynamic initializer 0x1429ff5c0 and its atexit
// destructor 0x142b85fd0.
SettingT<GameSettingCollection> fCombatFlankingGoalAngleFarMin("fCombatFlankingGoalAngleFarMin", 10.0f);

// @f4 0x1429ff630
// src: PC_PDB_2019 0x1429ff630: fCombatFlankingGoalAngleFarMinDistance. One definition, two functions: its dynamic initializer 0x1429ff630 and its atexit
// destructor 0x142b86010.
SettingT<GameSettingCollection> fCombatFlankingGoalAngleFarMinDistance("fCombatFlankingGoalAngleFarMinDistance", 384.0f);

// @f4 0x1429ff6a0
// src: PC_PDB_2019 0x1429ff6a0: fCombatFlankingGoalAngleNear. One definition, two functions: its dynamic initializer 0x1429ff6a0 and its atexit
// destructor 0x142b86050.
SettingT<GameSettingCollection> fCombatFlankingGoalAngleNear("fCombatFlankingGoalAngleNear", 180.0f);

// @f4 0x1429ff710
// src: PC_PDB_2019 0x1429ff710: fCombatFlankingGoalCheckDistanceMax. One definition, two functions: its dynamic initializer 0x1429ff710 and its atexit
// destructor 0x142b86090.
SettingT<GameSettingCollection> fCombatFlankingGoalCheckDistanceMax("fCombatFlankingGoalCheckDistanceMax", 512.0f);

// @f4 0x1429ff780
// src: PC_PDB_2019 0x1429ff780: fCombatFlankingGoalCheckDistanceMin. One definition, two functions: its dynamic initializer 0x1429ff780 and its atexit
// destructor 0x142b860d0.
SettingT<GameSettingCollection> fCombatFlankingGoalCheckDistanceMin("fCombatFlankingGoalCheckDistanceMin", 256.0f);

// @f4 0x1429ff7f0
// src: PC_PDB_2019 0x1429ff7f0: fCombatFlankingGoalCheckDistanceMult. One definition, two functions: its dynamic initializer 0x1429ff7f0 and its atexit
// destructor 0x142b86110.
SettingT<GameSettingCollection> fCombatFlankingGoalCheckDistanceMult("fCombatFlankingGoalCheckDistanceMult", 0.75f);

// @f4 0x1429ff860
// src: PC_PDB_2019 0x1429ff860: fCombatFlankingLocationGridSize. One definition, two functions: its dynamic initializer 0x1429ff860 and its atexit
// destructor 0x142b86150.
SettingT<GameSettingCollection> fCombatFlankingLocationGridSize("fCombatFlankingLocationGridSize", 32.0f);

// @f4 0x1429ff8d0
// src: PC_PDB_2019 0x1429ff8d0: fCombatFlankingMaxTurnAngleGoal. One definition, two functions: its dynamic initializer 0x1429ff8d0 and its atexit
// destructor 0x142b86190.
SettingT<GameSettingCollection> fCombatFlankingMaxTurnAngleGoal("fCombatFlankingMaxTurnAngleGoal", 75.0f);

// @f4 0x1429ff940
// src: PC_PDB_2019 0x1429ff940: fCombatFlankingMaxTurnAngleMax. One definition, two functions: its dynamic initializer 0x1429ff940 and its atexit
// destructor 0x142b861d0.
SettingT<GameSettingCollection> fCombatFlankingMaxTurnAngleMax("fCombatFlankingMaxTurnAngleMax", 60.0f);

// @f4 0x1429ff9b0
// src: PC_PDB_2019 0x1429ff9b0: fCombatFlankingMaxTurnAngleMin. One definition, two functions: its dynamic initializer 0x1429ff9b0 and its atexit
// destructor 0x142b86210.
SettingT<GameSettingCollection> fCombatFlankingMaxTurnAngleMin("fCombatFlankingMaxTurnAngleMin", 45.0f);

// @f4 0x1429ffa20
// src: PC_PDB_2019 0x1429ffa20: fCombatFlankingMaxTurnAngleRange. One definition, two functions: its dynamic initializer 0x1429ffa20 and its atexit
// destructor 0x142b86250.
SettingT<GameSettingCollection> fCombatFlankingMaxTurnAngleRange("fCombatFlankingMaxTurnAngleRange", 180.0f);

// @f4 0x1429ffa90
// src: PC_PDB_2019 0x1429ffa90: fCombatFlankingMaxTurnAngleStart. One definition, two functions: its dynamic initializer 0x1429ffa90 and its atexit
// destructor 0x142b86290.
SettingT<GameSettingCollection> fCombatFlankingMaxTurnAngleStart("fCombatFlankingMaxTurnAngleStart", 15.0f);

// @f4 0x1429ffb00
// src: PC_PDB_2019 0x1429ffb00: fCombatFlankingNearDistance. One definition, two functions: its dynamic initializer 0x1429ffb00 and its atexit
// destructor 0x142b862d0.
SettingT<GameSettingCollection> fCombatFlankingNearDistance("fCombatFlankingNearDistance", 384.0f);

// @f4 0x1429ffb70
// src: PC_PDB_2019 0x1429ffb70: fCombatFlankingRotateAngle. One definition, two functions: its dynamic initializer 0x1429ffb70 and its atexit
// destructor 0x142b86310.
SettingT<GameSettingCollection> fCombatFlankingRotateAngle("fCombatFlankingRotateAngle", 135.0f);

// @f4 0x1429ffbe0
// src: PC_PDB_2019 0x1429ffbe0: fCombatFlankingStalkRange. One definition, two functions: its dynamic initializer 0x1429ffbe0 and its atexit
// destructor 0x142b86350.
SettingT<GameSettingCollection> fCombatFlankingStalkRange("fCombatFlankingStalkRange", 256.0f);

// @f4 0x1429ffc50
// src: PC_PDB_2019 0x1429ffc50: fCombatFlankingStalkTimeMax. One definition, two functions: its dynamic initializer 0x1429ffc50 and its atexit
// destructor 0x142b86390.
SettingT<GameSettingCollection> fCombatFlankingStalkTimeMax("fCombatFlankingStalkTimeMax", 10.0f);

// @f4 0x1429ffcc0
// src: PC_PDB_2019 0x1429ffcc0: fCombatFlankingStalkTimeMin. One definition, two functions: its dynamic initializer 0x1429ffcc0 and its atexit
// destructor 0x142b863d0.
SettingT<GameSettingCollection> fCombatFlankingStalkTimeMin("fCombatFlankingStalkTimeMin", 0.01f);

// @f4 0x1429ffd30
// src: PC_PDB_2019 0x1429ffd30: fCombatFlankingStepDistanceGoalMultMax. One definition, two functions: its dynamic initializer 0x1429ffd30 and its atexit
// destructor 0x142b86410.
SettingT<GameSettingCollection> fCombatFlankingStepDistanceGoalMultMax("fCombatFlankingStepDistanceGoalMultMax", 0.25f);

// @f4 0x1429ffe10
// src: PC_PDB_2019 0x1429ffe10: fCombatFlankingStepDistanceMax. One definition, two functions: its dynamic initializer 0x1429ffe10 and its atexit
// destructor 0x142b86490.
SettingT<GameSettingCollection> fCombatFlankingStepDistanceMax("fCombatFlankingStepDistanceMax", 384.0f);

// @f4 0x1429ffe80
// src: PC_PDB_2019 0x1429ffe80: fCombatFlankingStepDistanceMin. One definition, two functions: its dynamic initializer 0x1429ffe80 and its atexit
// destructor 0x142b864d0.
SettingT<GameSettingCollection> fCombatFlankingStepDistanceMin("fCombatFlankingStepDistanceMin", 96.0f);

// @f4 0x1429ffef0
// src: PC_PDB_2019 0x1429ffef0: fCombatFlankingStepDistanceMult. One definition, two functions: its dynamic initializer 0x1429ffef0 and its atexit
// destructor 0x142b86510.
SettingT<GameSettingCollection> fCombatFlankingStepDistanceMult("fCombatFlankingStepDistanceMult", 0.33f);

// @f4 0x1429fff60
// src: PC_PDB_2019 0x1429fff60: fCombatFlankingVarianceMax. One definition, two functions: its dynamic initializer 0x1429fff60 and its atexit
// destructor 0x142b86550.
SettingT<GameSettingCollection> fCombatFlankingVarianceMax("fCombatFlankingVarianceMax", 0.5f);

// @f4 0x1429fffd0
// src: PC_PDB_2019 0x1429fffd0: fCombatFlankingVarianceMin. One definition, two functions: its dynamic initializer 0x1429fffd0 and its atexit
// destructor 0x142b86590.
SettingT<GameSettingCollection> fCombatFlankingVarianceMin("fCombatFlankingVarianceMin", 0.0f);

// @f4 0x142a00040
// src: PC_PDB_2019 0x142a00040: fCombatFleeAllyDistanceMax. One definition, two functions: its dynamic initializer 0x142a00040 and its atexit
// destructor 0x142b865d0.
SettingT<GameSettingCollection> fCombatFleeAllyDistanceMax("fCombatFleeAllyDistanceMax", 4096.0f);

// @f4 0x142a000b0
// src: PC_PDB_2019 0x142a000b0: fCombatFleeAllyDistanceMin. One definition, two functions: its dynamic initializer 0x142a000b0 and its atexit
// destructor 0x142b86610.
SettingT<GameSettingCollection> fCombatFleeAllyDistanceMin("fCombatFleeAllyDistanceMin", 1536.0f);

// @f4 0x142a00120
// src: PC_PDB_2019 0x142a00120: fCombatFleeAllyRadius. One definition, two functions: its dynamic initializer 0x142a00120 and its atexit
// destructor 0x142b86650.
SettingT<GameSettingCollection> fCombatFleeAllyRadius("fCombatFleeAllyRadius", 64.0f);

// @f4 0x142a00200
// src: PC_PDB_2019 0x142a00200: fCombatFleeCoverDistanceMin. One definition, two functions: its dynamic initializer 0x142a00200 and its atexit
// destructor 0x142b866d0.
SettingT<GameSettingCollection> fCombatFleeCoverDistanceMin("fCombatFleeCoverDistanceMin", 1024.0f);

// @f4 0x142a00270
// src: PC_PDB_2019 0x142a00270: fCombatFleeCoverSearchDistance. One definition, two functions: its dynamic initializer 0x142a00270 and its atexit
// destructor 0x142b86710.
SettingT<GameSettingCollection> fCombatFleeCoverSearchDistance("fCombatFleeCoverSearchDistance", 4096.0f);

// @f4 0x142a002e0
// src: PC_PDB_2019 0x142a002e0: fCombatFleeCoverSearchRadius. One definition, two functions: its dynamic initializer 0x142a002e0 and its atexit
// destructor 0x142b86750.
SettingT<GameSettingCollection> fCombatFleeCoverSearchRadius("fCombatFleeCoverSearchRadius", 3072.0f);

// @f4 0x142a00350
// src: PC_PDB_2019 0x142a00350: fCombatFleeDistanceExterior. One definition, two functions: its dynamic initializer 0x142a00350 and its atexit
// destructor 0x142b86790.
SettingT<GameSettingCollection> fCombatFleeDistanceExterior("fCombatFleeDistanceExterior", 4096.0f);

// @f4 0x142a003c0
// src: PC_PDB_2019 0x142a003c0: fCombatFleeDistanceInterior. One definition, two functions: its dynamic initializer 0x142a003c0 and its atexit
// destructor 0x142b867d0.
SettingT<GameSettingCollection> fCombatFleeDistanceInterior("fCombatFleeDistanceInterior", 2048.0f);

// @f4 0x142a00430
// src: PC_PDB_2019 0x142a00430: fCombatFleeDoorDistanceMax. One definition, two functions: its dynamic initializer 0x142a00430 and its atexit
// destructor 0x142b86810.
SettingT<GameSettingCollection> fCombatFleeDoorDistanceMax("fCombatFleeDoorDistanceMax", 1024.0f);

// @f4 0x142a004a0
// src: PC_PDB_2019 0x142a004a0: fCombatFleeDoorTargetCheckDistance. One definition, two functions: its dynamic initializer 0x142a004a0 and its atexit
// destructor 0x142b86850.
SettingT<GameSettingCollection> fCombatFleeDoorTargetCheckDistance("fCombatFleeDoorTargetCheckDistance", 128.0f);

// @f4 0x142a00510
// src: PC_PDB_2019 0x142a00510: fCombatFleeInitialDoorRestrictChance. One definition, two functions: its dynamic initializer 0x142a00510 and its atexit
// destructor 0x142b86890.
SettingT<GameSettingCollection> fCombatFleeInitialDoorRestrictChance("fCombatFleeInitialDoorRestrictChance", 0.75f);

// @f4 0x142a00580
// src: PC_PDB_2019 0x142a00580: fCombatFleeLastDoorRestrictTime. One definition, two functions: its dynamic initializer 0x142a00580 and its atexit
// destructor 0x142b868d0.
SettingT<GameSettingCollection> fCombatFleeLastDoorRestrictTime("fCombatFleeLastDoorRestrictTime", 30.0f);

// @f4 0x142a005f0
// src: PC_PDB_2019 0x142a005f0: fCombatFleePanicChance. One definition, two functions: its dynamic initializer 0x142a005f0 and its atexit
// destructor 0x142b86910.
SettingT<GameSettingCollection> fCombatFleePanicChance("fCombatFleePanicChance", 0.5f);

// @f4 0x142a00660
// src: PC_PDB_2019 0x142a00660: fCombatFleeTargetAvoidRadius. One definition, two functions: its dynamic initializer 0x142a00660 and its atexit
// destructor 0x142b86950.
SettingT<GameSettingCollection> fCombatFleeTargetAvoidRadius("fCombatFleeTargetAvoidRadius", 256.0f);

// @f4 0x142a006d0
// src: PC_PDB_2019 0x142a006d0: fCombatFleeTargetGatherRadius. One definition, two functions: its dynamic initializer 0x142a006d0 and its atexit
// destructor 0x142b86990.
SettingT<GameSettingCollection> fCombatFleeTargetGatherRadius("fCombatFleeTargetGatherRadius", 3072.0f);

// @f4 0x142a00740
// src: PC_PDB_2019 0x142a00740: fCombatFleeUseDoorChance. One definition, two functions: its dynamic initializer 0x142a00740 and its atexit
// destructor 0x142b869d0.
SettingT<GameSettingCollection> fCombatFleeUseDoorChance("fCombatFleeUseDoorChance", 0.33f);

// @f4 0x142a007b0
// src: PC_PDB_2019 0x142a007b0: fCombatFleeUseDoorRestrictTime. One definition, two functions: its dynamic initializer 0x142a007b0 and its atexit
// destructor 0x142b86a10.
SettingT<GameSettingCollection> fCombatFleeUseDoorRestrictTime("fCombatFleeUseDoorRestrictTime", 15.0f);

// @f4 0x142a00820
// src: PC_PDB_2019 0x142a00820: fCombatFlightEffectiveDistance. One definition, two functions: its dynamic initializer 0x142a00820 and its atexit
// destructor 0x142b86a50.
SettingT<GameSettingCollection> fCombatFlightEffectiveDistance("fCombatFlightEffectiveDistance", 512.0f);

// @f4 0x142a00890
// src: PC_PDB_2019 0x142a00890: fCombatFlightMinimumRange. One definition, two functions: its dynamic initializer 0x142a00890 and its atexit
// destructor 0x142b86a90.
SettingT<GameSettingCollection> fCombatFlightMinimumRange("fCombatFlightMinimumRange", 1536.0f);

// @f4 0x142a00900
// src: PC_PDB_2019 0x142a00900: fCombatFlyingAttackChanceMax. One definition, two functions: its dynamic initializer 0x142a00900 and its atexit
// destructor 0x142b86ad0.
SettingT<GameSettingCollection> fCombatFlyingAttackChanceMax("fCombatFlyingAttackChanceMax", 1.0f);

// @f4 0x142a00970
// src: PC_PDB_2019 0x142a00970: fCombatFlyingAttackChanceMin. One definition, two functions: its dynamic initializer 0x142a00970 and its atexit
// destructor 0x142b86b10.
SettingT<GameSettingCollection> fCombatFlyingAttackChanceMin("fCombatFlyingAttackChanceMin", 0.0f);

// @f4 0x142a00a50
// src: PC_PDB_2019 0x142a00a50: fCombatFollowTargetAccelerationMult. One definition, two functions: its dynamic initializer 0x142a00a50 and its atexit
// destructor 0x142b86b90.
SettingT<GameSettingCollection> fCombatFollowTargetAccelerationMult("fCombatFollowTargetAccelerationMult", 5.0f);

// @f4 0x142a00ac0
// src: PC_PDB_2019 0x142a00ac0: fCombatFollowTargetAimConeAngle. One definition, two functions: its dynamic initializer 0x142a00ac0 and its atexit
// destructor 0x142b86bd0.
SettingT<GameSettingCollection> fCombatFollowTargetAimConeAngle("fCombatFollowTargetAimConeAngle", 120.0f);

// @f4 0x142a00b30
// src: PC_PDB_2019 0x142a00b30: fCombatFollowTargetAvoidAimConeAngle. One definition, two functions: its dynamic initializer 0x142a00b30 and its atexit
// destructor 0x142b86c10.
SettingT<GameSettingCollection> fCombatFollowTargetAvoidAimConeAngle("fCombatFollowTargetAvoidAimConeAngle", 90.0f);

// @f4 0x142a00ba0
// src: PC_PDB_2019 0x142a00ba0: fCombatFollowTargetAvoidDistanceMult. One definition, two functions: its dynamic initializer 0x142a00ba0 and its atexit
// destructor 0x142b86c50.
SettingT<GameSettingCollection> fCombatFollowTargetAvoidDistanceMult("fCombatFollowTargetAvoidDistanceMult", 1.0f);

// @f4 0x142a00c10
// src: PC_PDB_2019 0x142a00c10: fCombatFollowTargetCheckNearPathDistance. One definition, two functions: its dynamic initializer 0x142a00c10 and its atexit
// destructor 0x142b86c90.
SettingT<GameSettingCollection> fCombatFollowTargetCheckNearPathDistance("fCombatFollowTargetCheckNearPathDistance", 96.0f);

// @f4 0x142a00c80
// src: PC_PDB_2019 0x142a00c80: fCombatFollowTargetCheckNearPathDistanceThreshold. One definition, two functions: its dynamic initializer 0x142a00c80 and its atexit
// destructor 0x142b86cd0.
SettingT<GameSettingCollection> fCombatFollowTargetCheckNearPathDistanceThreshold("fCombatFollowTargetCheckNearPathDistanceThreshold", 64.0f);

// @f4 0x142a00cf0
// src: PC_PDB_2019 0x142a00cf0: fCombatFollowTargetDecelerationMult. One definition, two functions: its dynamic initializer 0x142a00cf0 and its atexit
// destructor 0x142b86d10.
SettingT<GameSettingCollection> fCombatFollowTargetDecelerationMult("fCombatFollowTargetDecelerationMult", 5.0f);

// @f4 0x142a00d60
// src: PC_PDB_2019 0x142a00d60: fCombatFollowTargetDesiredGoalAngle. One definition, two functions: its dynamic initializer 0x142a00d60 and its atexit
// destructor 0x142b86d50.
SettingT<GameSettingCollection> fCombatFollowTargetDesiredGoalAngle("fCombatFollowTargetDesiredGoalAngle", 135.0f);

// @f4 0x142a00e40
// src: PC_PDB_2019 0x142a00e40: fCombatFollowTargetMatchAimDistanceMax. One definition, two functions: its dynamic initializer 0x142a00e40 and its atexit
// destructor 0x142b86dd0.
SettingT<GameSettingCollection> fCombatFollowTargetMatchAimDistanceMax("fCombatFollowTargetMatchAimDistanceMax", 1024.0f);

// @f4 0x142a00eb0
// src: PC_PDB_2019 0x142a00eb0: fCombatFollowTargetMatchAimDistanceMin. One definition, two functions: its dynamic initializer 0x142a00eb0 and its atexit
// destructor 0x142b86e10.
SettingT<GameSettingCollection> fCombatFollowTargetMatchAimDistanceMin("fCombatFollowTargetMatchAimDistanceMin", 768.0f);

// @f4 0x142a00f20
// src: PC_PDB_2019 0x142a00f20: fCombatFollowTargetMatchSpeedTime. One definition, two functions: its dynamic initializer 0x142a00f20 and its atexit
// destructor 0x142b86e50.
SettingT<GameSettingCollection> fCombatFollowTargetMatchSpeedTime("fCombatFollowTargetMatchSpeedTime", 0.5f);

// @f4 0x142a00f90
// src: PC_PDB_2019 0x142a00f90: fCombatFollowTargetMatchStanceDistanceMax. One definition, two functions: its dynamic initializer 0x142a00f90 and its atexit
// destructor 0x142b86e90.
SettingT<GameSettingCollection> fCombatFollowTargetMatchStanceDistanceMax("fCombatFollowTargetMatchStanceDistanceMax", 256.0f);

// @f4 0x142a01000
// src: PC_PDB_2019 0x142a01000: fCombatFollowTargetMatchStanceDistanceMin. One definition, two functions: its dynamic initializer 0x142a01000 and its atexit
// destructor 0x142b86ed0.
SettingT<GameSettingCollection> fCombatFollowTargetMatchStanceDistanceMin("fCombatFollowTargetMatchStanceDistanceMin", 128.0f);

// @f4 0x142a01070
// src: PC_PDB_2019 0x142a01070: fCombatFollowTargetMinDistanceMult. One definition, two functions: its dynamic initializer 0x142a01070 and its atexit
// destructor 0x142b86f10.
SettingT<GameSettingCollection> fCombatFollowTargetMinDistanceMult("fCombatFollowTargetMinDistanceMult", 0.5f);

// @f4 0x142a010e0
// src: PC_PDB_2019 0x142a010e0: fCombatFollowTargetRetryTime. One definition, two functions: its dynamic initializer 0x142a010e0 and its atexit
// destructor 0x142b86f50.
SettingT<GameSettingCollection> fCombatFollowTargetRetryTime("fCombatFollowTargetRetryTime", 3.0f);

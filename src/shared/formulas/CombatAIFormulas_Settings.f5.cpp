// Functions of shared/formulas/CombatAIFormulas_Settings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429ec460
namespace ns_init_fCombatAcquireItemReachMult {
// src: PC_PDB_2019 0x1429ec460: fCombatAcquireItemReachMult. One definition, two functions: its dynamic initializer 0x1429ec460 and its atexit
// destructor 0x142b7b150.
SettingT<GameSettingCollection> fCombatAcquireItemReachMult("fCombatAcquireItemReachMult", 2.0f);
}   // namespace ns_init_fCombatAcquireItemReachMult

// @f4 0x1429ec4d0
namespace ns_init_fCombatAcquireItemSecondaryReachMult {
// src: PC_PDB_2019 0x1429ec4d0: fCombatAcquireItemSecondaryReachMult. One definition, two functions: its dynamic initializer 0x1429ec4d0 and its atexit
// destructor 0x142b7b190.
SettingT<GameSettingCollection> fCombatAcquireItemSecondaryReachMult("fCombatAcquireItemSecondaryReachMult", 3.0f);
}   // namespace ns_init_fCombatAcquireItemSecondaryReachMult

// @f4 0x1429ec540
namespace ns_init_fCombatAcquireObjectAvoidTargetRadius {
// src: PC_PDB_2019 0x1429ec540: fCombatAcquireObjectAvoidTargetRadius. One definition, two functions: its dynamic initializer 0x1429ec540 and its atexit
// destructor 0x142b7b1d0.
SettingT<GameSettingCollection> fCombatAcquireObjectAvoidTargetRadius("fCombatAcquireObjectAvoidTargetRadius", 256.0f);
}   // namespace ns_init_fCombatAcquireObjectAvoidTargetRadius

// @f4 0x1429ec5b0
namespace ns_init_fCombatAcquireObjectCloseDistanceMax {
// src: PC_PDB_2019 0x1429ec5b0: fCombatAcquireObjectCloseDistanceMax. One definition, two functions: its dynamic initializer 0x1429ec5b0 and its atexit
// destructor 0x142b7b210.
SettingT<GameSettingCollection> fCombatAcquireObjectCloseDistanceMax("fCombatAcquireObjectCloseDistanceMax", 768.0f);
}   // namespace ns_init_fCombatAcquireObjectCloseDistanceMax

// @f4 0x1429ec620
namespace ns_init_fCombatAcquireObjectCloseDistanceMin {
// src: PC_PDB_2019 0x1429ec620: fCombatAcquireObjectCloseDistanceMin. One definition, two functions: its dynamic initializer 0x1429ec620 and its atexit
// destructor 0x142b7b250.
SettingT<GameSettingCollection> fCombatAcquireObjectCloseDistanceMin("fCombatAcquireObjectCloseDistanceMin", 256.0f);
}   // namespace ns_init_fCombatAcquireObjectCloseDistanceMin

// @f4 0x1429ec690
namespace ns_init_fCombatAcquireObjectDisarmedAcquireTime {
// src: PC_PDB_2019 0x1429ec690: fCombatAcquireObjectDisarmedAcquireTime. One definition, two functions: its dynamic initializer 0x1429ec690 and its atexit
// destructor 0x142b7b290.
SettingT<GameSettingCollection> fCombatAcquireObjectDisarmedAcquireTime("fCombatAcquireObjectDisarmedAcquireTime", 0.5f);
}   // namespace ns_init_fCombatAcquireObjectDisarmedAcquireTime

// @f4 0x1429ec700
namespace ns_init_fCombatAcquireObjectDisarmedDistanceMax {
// src: PC_PDB_2019 0x1429ec700: fCombatAcquireObjectDisarmedDistanceMax. One definition, two functions: its dynamic initializer 0x1429ec700 and its atexit
// destructor 0x142b7b2d0.
SettingT<GameSettingCollection> fCombatAcquireObjectDisarmedDistanceMax("fCombatAcquireObjectDisarmedDistanceMax", 2048.0f);
}   // namespace ns_init_fCombatAcquireObjectDisarmedDistanceMax

// @f4 0x1429ec770
namespace ns_init_fCombatAcquireObjectDisarmedDistanceMin {
// src: PC_PDB_2019 0x1429ec770: fCombatAcquireObjectDisarmedDistanceMin. One definition, two functions: its dynamic initializer 0x1429ec770 and its atexit
// destructor 0x142b7b310.
SettingT<GameSettingCollection> fCombatAcquireObjectDisarmedDistanceMin("fCombatAcquireObjectDisarmedDistanceMin", 512.0f);
}   // namespace ns_init_fCombatAcquireObjectDisarmedDistanceMin

// @f4 0x1429ec7e0
namespace ns_init_fCombatAcquireObjectDisarmedTime {
// src: PC_PDB_2019 0x1429ec7e0: fCombatAcquireObjectDisarmedTime. One definition, two functions: its dynamic initializer 0x1429ec7e0 and its atexit
// destructor 0x142b7b350.
SettingT<GameSettingCollection> fCombatAcquireObjectDisarmedTime("fCombatAcquireObjectDisarmedTime", 30.0f);
}   // namespace ns_init_fCombatAcquireObjectDisarmedTime

// @f4 0x1429ec850
namespace ns_init_fCombatAcquireObjectMaximumDistance {
// src: PC_PDB_2019 0x1429ec850: fCombatAcquireObjectMaximumDistance. One definition, two functions: its dynamic initializer 0x1429ec850 and its atexit
// destructor 0x142b7b390.
SettingT<GameSettingCollection> fCombatAcquireObjectMaximumDistance("fCombatAcquireObjectMaximumDistance", 6144.0f);
}   // namespace ns_init_fCombatAcquireObjectMaximumDistance

// @f4 0x1429ec8c0
namespace ns_init_fCombatAcquireObjectMinimumDefensiveScoreMult {
// src: PC_PDB_2019 0x1429ec8c0: fCombatAcquireObjectMinimumDefensiveScoreMult. One definition, two functions: its dynamic initializer 0x1429ec8c0 and its atexit
// destructor 0x142b7b3d0.
SettingT<GameSettingCollection> fCombatAcquireObjectMinimumDefensiveScoreMult("fCombatAcquireObjectMinimumDefensiveScoreMult", 3.0f);
}   // namespace ns_init_fCombatAcquireObjectMinimumDefensiveScoreMult

// @f4 0x1429ec930
namespace ns_init_fCombatAcquireObjectMinimumOffensiveScoreMult {
// src: PC_PDB_2019 0x1429ec930: fCombatAcquireObjectMinimumOffensiveScoreMult. One definition, two functions: its dynamic initializer 0x1429ec930 and its atexit
// destructor 0x142b7b410.
SettingT<GameSettingCollection> fCombatAcquireObjectMinimumOffensiveScoreMult("fCombatAcquireObjectMinimumOffensiveScoreMult", 3.0f);
}   // namespace ns_init_fCombatAcquireObjectMinimumOffensiveScoreMult

// @f4 0x1429ec9a0
namespace ns_init_fCombatAcquireObjectMinimumTargetDistance {
// src: PC_PDB_2019 0x1429ec9a0: fCombatAcquireObjectMinimumTargetDistance. One definition, two functions: its dynamic initializer 0x1429ec9a0 and its atexit
// destructor 0x142b7b450.
SettingT<GameSettingCollection> fCombatAcquireObjectMinimumTargetDistance("fCombatAcquireObjectMinimumTargetDistance", 384.0f);
}   // namespace ns_init_fCombatAcquireObjectMinimumTargetDistance

// @f4 0x1429eca80
namespace ns_init_fCombatAcquireObjectPickupSecondaryItemScoreMult {
// src: PC_PDB_2019 0x1429eca80: fCombatAcquireObjectPickupSecondaryItemScoreMult. One definition, two functions: its dynamic initializer 0x1429eca80 and its atexit
// destructor 0x142b7b4d0.
SettingT<GameSettingCollection> fCombatAcquireObjectPickupSecondaryItemScoreMult("fCombatAcquireObjectPickupSecondaryItemScoreMult", 0.75f);
}   // namespace ns_init_fCombatAcquireObjectPickupSecondaryItemScoreMult

// @f4 0x1429ecaf0
namespace ns_init_fCombatAcquireObjectRangedDistanceMax {
// src: PC_PDB_2019 0x1429ecaf0: fCombatAcquireObjectRangedDistanceMax. One definition, two functions: its dynamic initializer 0x1429ecaf0 and its atexit
// destructor 0x142b7b510.
SettingT<GameSettingCollection> fCombatAcquireObjectRangedDistanceMax("fCombatAcquireObjectRangedDistanceMax", 2048.0f);
}   // namespace ns_init_fCombatAcquireObjectRangedDistanceMax

// @f4 0x1429ecb60
namespace ns_init_fCombatAcquireObjectRangedDistanceMin {
// src: PC_PDB_2019 0x1429ecb60: fCombatAcquireObjectRangedDistanceMin. One definition, two functions: its dynamic initializer 0x1429ecb60 and its atexit
// destructor 0x142b7b550.
SettingT<GameSettingCollection> fCombatAcquireObjectRangedDistanceMin("fCombatAcquireObjectRangedDistanceMin", 512.0f);
}   // namespace ns_init_fCombatAcquireObjectRangedDistanceMin

// @f4 0x1429ecbd0
namespace ns_init_fCombatAcquireObjectRetryDelay {
// src: PC_PDB_2019 0x1429ecbd0: fCombatAcquireObjectRetryDelay. One definition, two functions: its dynamic initializer 0x1429ecbd0 and its atexit
// destructor 0x142b7b590.
SettingT<GameSettingCollection> fCombatAcquireObjectRetryDelay("fCombatAcquireObjectRetryDelay", 0.25f);
}   // namespace ns_init_fCombatAcquireObjectRetryDelay

// @f4 0x1429ecc40
namespace ns_init_fCombatAcquireObjectScoreCostMult {
// src: PC_PDB_2019 0x1429ecc40: fCombatAcquireObjectScoreCostMult. One definition, two functions: its dynamic initializer 0x1429ecc40 and its atexit
// destructor 0x142b7b5d0.
SettingT<GameSettingCollection> fCombatAcquireObjectScoreCostMult("fCombatAcquireObjectScoreCostMult", 4096.0f);
}   // namespace ns_init_fCombatAcquireObjectScoreCostMult

// @f4 0x1429eccb0
namespace ns_init_fCombatAcquireObjectScoreRatioMax {
// src: PC_PDB_2019 0x1429eccb0: fCombatAcquireObjectScoreRatioMax. One definition, two functions: its dynamic initializer 0x1429eccb0 and its atexit
// destructor 0x142b7b610.
SettingT<GameSettingCollection> fCombatAcquireObjectScoreRatioMax("fCombatAcquireObjectScoreRatioMax", 5.0f);
}   // namespace ns_init_fCombatAcquireObjectScoreRatioMax

// @f4 0x1429ecd20
namespace ns_init_fCombatAcquireObjectSearchDisarmedFailedDelay {
// src: PC_PDB_2019 0x1429ecd20: fCombatAcquireObjectSearchDisarmedFailedDelay. One definition, two functions: its dynamic initializer 0x1429ecd20 and its atexit
// destructor 0x142b7b650.
SettingT<GameSettingCollection> fCombatAcquireObjectSearchDisarmedFailedDelay("fCombatAcquireObjectSearchDisarmedFailedDelay", 2.0f);
}   // namespace ns_init_fCombatAcquireObjectSearchDisarmedFailedDelay

// @f4 0x1429ecd90
namespace ns_init_fCombatAcquireObjectSearchDistanceBuffer {
// src: PC_PDB_2019 0x1429ecd90: fCombatAcquireObjectSearchDistanceBuffer. One definition, two functions: its dynamic initializer 0x1429ecd90 and its atexit
// destructor 0x142b7b690.
SettingT<GameSettingCollection> fCombatAcquireObjectSearchDistanceBuffer("fCombatAcquireObjectSearchDistanceBuffer", 1024.0f);
}   // namespace ns_init_fCombatAcquireObjectSearchDistanceBuffer

// @f4 0x1429ece00
namespace ns_init_fCombatAcquireObjectSearchFailedDelay {
// src: PC_PDB_2019 0x1429ece00: fCombatAcquireObjectSearchFailedDelay. One definition, two functions: its dynamic initializer 0x1429ece00 and its atexit
// destructor 0x142b7b6d0.
SettingT<GameSettingCollection> fCombatAcquireObjectSearchFailedDelay("fCombatAcquireObjectSearchFailedDelay", 5.0f);
}   // namespace ns_init_fCombatAcquireObjectSearchFailedDelay

// @f4 0x1429ece70
namespace ns_init_fCombatAcquireObjectSearchRadiusBuffer {
// src: PC_PDB_2019 0x1429ece70: fCombatAcquireObjectSearchRadiusBuffer. One definition, two functions: its dynamic initializer 0x1429ece70 and its atexit
// destructor 0x142b7b710.
SettingT<GameSettingCollection> fCombatAcquireObjectSearchRadiusBuffer("fCombatAcquireObjectSearchRadiusBuffer", 384.0f);
}   // namespace ns_init_fCombatAcquireObjectSearchRadiusBuffer

// @f4 0x1429ecee0
namespace ns_init_fCombatAcquireObjectSearchSuccessDelay {
// src: PC_PDB_2019 0x1429ecee0: fCombatAcquireObjectSearchSuccessDelay. One definition, two functions: its dynamic initializer 0x1429ecee0 and its atexit
// destructor 0x142b7b750.
SettingT<GameSettingCollection> fCombatAcquireObjectSearchSuccessDelay("fCombatAcquireObjectSearchSuccessDelay", 15.0f);
}   // namespace ns_init_fCombatAcquireObjectSearchSuccessDelay

// @f4 0x1429ecf50
namespace ns_init_fCombatAcquireObjectTargetDistanceCheck {
// src: PC_PDB_2019 0x1429ecf50: fCombatAcquireObjectTargetDistanceCheck. One definition, two functions: its dynamic initializer 0x1429ecf50 and its atexit
// destructor 0x142b7b790.
SettingT<GameSettingCollection> fCombatAcquireObjectTargetDistanceCheck("fCombatAcquireObjectTargetDistanceCheck", 256.0f);
}   // namespace ns_init_fCombatAcquireObjectTargetDistanceCheck

// @f4 0x1429ecfc0
namespace ns_init_fCombatAcquireObjectTargetSeenRecentlyTime {
// src: PC_PDB_2019 0x1429ecfc0: fCombatAcquireObjectTargetSeenRecentlyTime. One definition, two functions: its dynamic initializer 0x1429ecfc0 and its atexit
// destructor 0x142b7b7d0.
SettingT<GameSettingCollection> fCombatAcquireObjectTargetSeenRecentlyTime("fCombatAcquireObjectTargetSeenRecentlyTime", 5.0f);
}   // namespace ns_init_fCombatAcquireObjectTargetSeenRecentlyTime

// @f4 0x1429ed030
namespace ns_init_fCombatAcquireObjectUnarmedDistanceMax {
// src: PC_PDB_2019 0x1429ed030: fCombatAcquireObjectUnarmedDistanceMax. One definition, two functions: its dynamic initializer 0x1429ed030 and its atexit
// destructor 0x142b7b810.
SettingT<GameSettingCollection> fCombatAcquireObjectUnarmedDistanceMax("fCombatAcquireObjectUnarmedDistanceMax", 2048.0f);
}   // namespace ns_init_fCombatAcquireObjectUnarmedDistanceMax

// @f4 0x1429ed0a0
namespace ns_init_fCombatAcquireObjectUnarmedDistanceMin {
// src: PC_PDB_2019 0x1429ed0a0: fCombatAcquireObjectUnarmedDistanceMin. One definition, two functions: its dynamic initializer 0x1429ed0a0 and its atexit
// destructor 0x142b7b850.
SettingT<GameSettingCollection> fCombatAcquireObjectUnarmedDistanceMin("fCombatAcquireObjectUnarmedDistanceMin", 256.0f);
}   // namespace ns_init_fCombatAcquireObjectUnarmedDistanceMin

// @f4 0x1429ed110
namespace ns_init_fCombatAcquireOptimalRangeAvoidTargetDistance {
// src: PC_PDB_2019 0x1429ed110: fCombatAcquireOptimalRangeAvoidTargetDistance. One definition, two functions: its dynamic initializer 0x1429ed110 and its atexit
// destructor 0x142b7b890.
SettingT<GameSettingCollection> fCombatAcquireOptimalRangeAvoidTargetDistance("fCombatAcquireOptimalRangeAvoidTargetDistance", 192.0f);
}   // namespace ns_init_fCombatAcquireOptimalRangeAvoidTargetDistance

// @f4 0x1429ed180
namespace ns_init_fCombatAcquireOptimalRangeAvoidTargetOffset {
// src: PC_PDB_2019 0x1429ed180: fCombatAcquireOptimalRangeAvoidTargetOffset. One definition, two functions: its dynamic initializer 0x1429ed180 and its atexit
// destructor 0x142b7b8d0.
SettingT<GameSettingCollection> fCombatAcquireOptimalRangeAvoidTargetOffset("fCombatAcquireOptimalRangeAvoidTargetOffset", 32.0f);
}   // namespace ns_init_fCombatAcquireOptimalRangeAvoidTargetOffset

// @f4 0x1429ed1f0
namespace ns_init_fCombatAcquireOptimalRangeFindPartnerDistance {
// src: PC_PDB_2019 0x1429ed1f0: fCombatAcquireOptimalRangeFindPartnerDistance. One definition, two functions: its dynamic initializer 0x1429ed1f0 and its atexit
// destructor 0x142b7b910.
SettingT<GameSettingCollection> fCombatAcquireOptimalRangeFindPartnerDistance("fCombatAcquireOptimalRangeFindPartnerDistance", 768.0f);
}   // namespace ns_init_fCombatAcquireOptimalRangeFindPartnerDistance

// @f4 0x1429ed260
namespace ns_init_fCombatAcquireOptimalRangeInitialUpdateTime {
// src: PC_PDB_2019 0x1429ed260: fCombatAcquireOptimalRangeInitialUpdateTime. One definition, two functions: its dynamic initializer 0x1429ed260 and its atexit
// destructor 0x142b7b950.
SettingT<GameSettingCollection> fCombatAcquireOptimalRangeInitialUpdateTime("fCombatAcquireOptimalRangeInitialUpdateTime", 1.0f);
}   // namespace ns_init_fCombatAcquireOptimalRangeInitialUpdateTime

// @f4 0x1429ed2d0
namespace ns_init_fCombatAcquireOptimalRangeMinMovementDistance {
// src: PC_PDB_2019 0x1429ed2d0: fCombatAcquireOptimalRangeMinMovementDistance. One definition, two functions: its dynamic initializer 0x1429ed2d0 and its atexit
// destructor 0x142b7b990.
SettingT<GameSettingCollection> fCombatAcquireOptimalRangeMinMovementDistance("fCombatAcquireOptimalRangeMinMovementDistance", 256.0f);
}   // namespace ns_init_fCombatAcquireOptimalRangeMinMovementDistance

// @f4 0x1429ed340
namespace ns_init_fCombatAcquireOptimalRangeUpdateTime {
// src: PC_PDB_2019 0x1429ed340: fCombatAcquireOptimalRangeUpdateTime. One definition, two functions: its dynamic initializer 0x1429ed340 and its atexit
// destructor 0x142b7b9d0.
SettingT<GameSettingCollection> fCombatAcquireOptimalRangeUpdateTime("fCombatAcquireOptimalRangeUpdateTime", 0.5f);
}   // namespace ns_init_fCombatAcquireOptimalRangeUpdateTime

// @f4 0x1429ed3b0
namespace ns_init_fCombatAcquireTargetRange {
// src: PC_PDB_2019 0x1429ed3b0: fCombatAcquireTargetRange. One definition, two functions: its dynamic initializer 0x1429ed3b0 and its atexit
// destructor 0x142b7ba10.
SettingT<GameSettingCollection> fCombatAcquireTargetRange("fCombatAcquireTargetRange", 128.0f);
}   // namespace ns_init_fCombatAcquireTargetRange

// @f4 0x1429ed420
namespace ns_init_fCombatAcquireTurretFindAmmoDistance {
// src: PC_PDB_2019 0x1429ed420: fCombatAcquireTurretFindAmmoDistance. One definition, two functions: its dynamic initializer 0x1429ed420 and its atexit
// destructor 0x142b7ba50.
SettingT<GameSettingCollection> fCombatAcquireTurretFindAmmoDistance("fCombatAcquireTurretFindAmmoDistance", 384.0f);
}   // namespace ns_init_fCombatAcquireTurretFindAmmoDistance

// @f4 0x1429ed490
namespace ns_init_fCombatAcquireTurretTargetAngleThreshold {
// src: PC_PDB_2019 0x1429ed490: fCombatAcquireTurretTargetAngleThreshold. One definition, two functions: its dynamic initializer 0x1429ed490 and its atexit
// destructor 0x142b7ba90.
SettingT<GameSettingCollection> fCombatAcquireTurretTargetAngleThreshold("fCombatAcquireTurretTargetAngleThreshold", 40.0f);
}   // namespace ns_init_fCombatAcquireTurretTargetAngleThreshold

// @f4 0x1429ed500
namespace ns_init_fCombatAcquireWeaponFindAmmoDistance {
// src: PC_PDB_2019 0x1429ed500: fCombatAcquireWeaponFindAmmoDistance. One definition, two functions: its dynamic initializer 0x1429ed500 and its atexit
// destructor 0x142b7bad0.
SettingT<GameSettingCollection> fCombatAcquireWeaponFindAmmoDistance("fCombatAcquireWeaponFindAmmoDistance", 384.0f);
}   // namespace ns_init_fCombatAcquireWeaponFindAmmoDistance

// @f4 0x1429ed570
namespace ns_init_fCombatAcquireWeaponMeleeScoreMult {
// src: PC_PDB_2019 0x1429ed570: fCombatAcquireWeaponMeleeScoreMult. One definition, two functions: its dynamic initializer 0x1429ed570 and its atexit
// destructor 0x142b7bb10.
SettingT<GameSettingCollection> fCombatAcquireWeaponMeleeScoreMult("fCombatAcquireWeaponMeleeScoreMult", 0.5f);
}   // namespace ns_init_fCombatAcquireWeaponMeleeScoreMult

// @f4 0x1429ed5e0
namespace ns_init_fCombatActiveOptimalRangeMaxRangeOffset {
// src: PC_PDB_2019 0x1429ed5e0: fCombatActiveOptimalRangeMaxRangeOffset. One definition, two functions: its dynamic initializer 0x1429ed5e0 and its atexit
// destructor 0x142b7bb50.
SettingT<GameSettingCollection> fCombatActiveOptimalRangeMaxRangeOffset("fCombatActiveOptimalRangeMaxRangeOffset", 128.0f);
}   // namespace ns_init_fCombatActiveOptimalRangeMaxRangeOffset

// @f4 0x1429ed650
namespace ns_init_fCombatActiveOptimalRangeTargetHeightMult {
// src: PC_PDB_2019 0x1429ed650: fCombatActiveOptimalRangeTargetHeightMult. One definition, two functions: its dynamic initializer 0x1429ed650 and its atexit
// destructor 0x142b7bb90.
SettingT<GameSettingCollection> fCombatActiveOptimalRangeTargetHeightMult("fCombatActiveOptimalRangeTargetHeightMult", 2.0f);
}   // namespace ns_init_fCombatActiveOptimalRangeTargetHeightMult

// @f4 0x1429ed6c0
namespace ns_init_fCombatAdjustRangeAngleChanceMax {
// src: PC_PDB_2019 0x1429ed6c0: fCombatAdjustRangeAngleChanceMax. One definition, two functions: its dynamic initializer 0x1429ed6c0 and its atexit
// destructor 0x142b7bbd0.
SettingT<GameSettingCollection> fCombatAdjustRangeAngleChanceMax("fCombatAdjustRangeAngleChanceMax", 0.75f);
}   // namespace ns_init_fCombatAdjustRangeAngleChanceMax

// @f4 0x1429ed730
namespace ns_init_fCombatAdjustRangeAngleChanceMin {
// src: PC_PDB_2019 0x1429ed730: fCombatAdjustRangeAngleChanceMin. One definition, two functions: its dynamic initializer 0x1429ed730 and its atexit
// destructor 0x142b7bc10.
SettingT<GameSettingCollection> fCombatAdjustRangeAngleChanceMin("fCombatAdjustRangeAngleChanceMin", 0.5f);
}   // namespace ns_init_fCombatAdjustRangeAngleChanceMin

// @f4 0x1429ed7a0
namespace ns_init_fCombatAdjustRangeAngleMax {
// src: PC_PDB_2019 0x1429ed7a0: fCombatAdjustRangeAngleMax. One definition, two functions: its dynamic initializer 0x1429ed7a0 and its atexit
// destructor 0x142b7bc50.
SettingT<GameSettingCollection> fCombatAdjustRangeAngleMax("fCombatAdjustRangeAngleMax", 45.0f);
}   // namespace ns_init_fCombatAdjustRangeAngleMax

// @f4 0x1429ed810
namespace ns_init_fCombatAdjustRangeAngleMin {
// src: PC_PDB_2019 0x1429ed810: fCombatAdjustRangeAngleMin. One definition, two functions: its dynamic initializer 0x1429ed810 and its atexit
// destructor 0x142b7bc90.
SettingT<GameSettingCollection> fCombatAdjustRangeAngleMin("fCombatAdjustRangeAngleMin", 30.0f);
}   // namespace ns_init_fCombatAdjustRangeAngleMin

// @f4 0x1429ed880
namespace ns_init_fCombatAdjustRangeAngleTargetAimCone {
// src: PC_PDB_2019 0x1429ed880: fCombatAdjustRangeAngleTargetAimCone. One definition, two functions: its dynamic initializer 0x1429ed880 and its atexit
// destructor 0x142b7bcd0.
SettingT<GameSettingCollection> fCombatAdjustRangeAngleTargetAimCone("fCombatAdjustRangeAngleTargetAimCone", 2.5f);
}   // namespace ns_init_fCombatAdjustRangeAngleTargetAimCone

// @f4 0x1429ed8f0
namespace ns_init_fCombatAdjustRangeBufferDistance {
// src: PC_PDB_2019 0x1429ed8f0: fCombatAdjustRangeBufferDistance. One definition, two functions: its dynamic initializer 0x1429ed8f0 and its atexit
// destructor 0x142b7bd10.
SettingT<GameSettingCollection> fCombatAdjustRangeBufferDistance("fCombatAdjustRangeBufferDistance", 64.0f);
}   // namespace ns_init_fCombatAdjustRangeBufferDistance

// @f4 0x1429ed960
namespace ns_init_fCombatAdjustRangeChanceMax {
// src: PC_PDB_2019 0x1429ed960: fCombatAdjustRangeChanceMax. One definition, two functions: its dynamic initializer 0x1429ed960 and its atexit
// destructor 0x142b7bd50.
SettingT<GameSettingCollection> fCombatAdjustRangeChanceMax("fCombatAdjustRangeChanceMax", 1.0f);
}   // namespace ns_init_fCombatAdjustRangeChanceMax

// @f4 0x1429ed9d0
namespace ns_init_fCombatAdjustRangeChanceMin {
// src: PC_PDB_2019 0x1429ed9d0: fCombatAdjustRangeChanceMin. One definition, two functions: its dynamic initializer 0x1429ed9d0 and its atexit
// destructor 0x142b7bd90.
SettingT<GameSettingCollection> fCombatAdjustRangeChanceMin("fCombatAdjustRangeChanceMin", 0.0f);
}   // namespace ns_init_fCombatAdjustRangeChanceMin

// @f4 0x1429eda40
namespace ns_init_fCombatAdjustRangeCrouchChance {
// src: PC_PDB_2019 0x1429eda40: fCombatAdjustRangeCrouchChance. One definition, two functions: its dynamic initializer 0x1429eda40 and its atexit
// destructor 0x142b7bdd0.
SettingT<GameSettingCollection> fCombatAdjustRangeCrouchChance("fCombatAdjustRangeCrouchChance", 0.75f);
}   // namespace ns_init_fCombatAdjustRangeCrouchChance

// @f4 0x1429edab0
namespace ns_init_fCombatAdjustRangeCrouchDistanceMax {
// src: PC_PDB_2019 0x1429edab0: fCombatAdjustRangeCrouchDistanceMax. One definition, two functions: its dynamic initializer 0x1429edab0 and its atexit
// destructor 0x142b7be10.
SettingT<GameSettingCollection> fCombatAdjustRangeCrouchDistanceMax("fCombatAdjustRangeCrouchDistanceMax", 192.0f);
}   // namespace ns_init_fCombatAdjustRangeCrouchDistanceMax

// @f4 0x1429edb20
namespace ns_init_fCombatAdjustRangeDelayTimeMax {
// src: PC_PDB_2019 0x1429edb20: fCombatAdjustRangeDelayTimeMax. One definition, two functions: its dynamic initializer 0x1429edb20 and its atexit
// destructor 0x142b7be50.
SettingT<GameSettingCollection> fCombatAdjustRangeDelayTimeMax("fCombatAdjustRangeDelayTimeMax", 5.0f);
}   // namespace ns_init_fCombatAdjustRangeDelayTimeMax

// @f4 0x1429edb90
namespace ns_init_fCombatAdjustRangeDelayTimeMin {
// src: PC_PDB_2019 0x1429edb90: fCombatAdjustRangeDelayTimeMin. One definition, two functions: its dynamic initializer 0x1429edb90 and its atexit
// destructor 0x142b7be90.
SettingT<GameSettingCollection> fCombatAdjustRangeDelayTimeMin("fCombatAdjustRangeDelayTimeMin", 0.5f);
}   // namespace ns_init_fCombatAdjustRangeDelayTimeMin

// @f4 0x1429edc00
namespace ns_init_fCombatAdjustRangeDirectionChanceMax {
// src: PC_PDB_2019 0x1429edc00: fCombatAdjustRangeDirectionChanceMax. One definition, two functions: its dynamic initializer 0x1429edc00 and its atexit
// destructor 0x142b7bed0.
SettingT<GameSettingCollection> fCombatAdjustRangeDirectionChanceMax("fCombatAdjustRangeDirectionChanceMax", 0.9f);
}   // namespace ns_init_fCombatAdjustRangeDirectionChanceMax

// @f4 0x1429edc70
namespace ns_init_fCombatAdjustRangeDirectionChanceMid {
// src: PC_PDB_2019 0x1429edc70: fCombatAdjustRangeDirectionChanceMid. One definition, two functions: its dynamic initializer 0x1429edc70 and its atexit
// destructor 0x142b7bf10.
SettingT<GameSettingCollection> fCombatAdjustRangeDirectionChanceMid("fCombatAdjustRangeDirectionChanceMid", 0.5f);
}   // namespace ns_init_fCombatAdjustRangeDirectionChanceMid

// @f4 0x1429edce0
namespace ns_init_fCombatAdjustRangeDirectionChanceMin {
// src: PC_PDB_2019 0x1429edce0: fCombatAdjustRangeDirectionChanceMin. One definition, two functions: its dynamic initializer 0x1429edce0 and its atexit
// destructor 0x142b7bf50.
SettingT<GameSettingCollection> fCombatAdjustRangeDirectionChanceMin("fCombatAdjustRangeDirectionChanceMin", 0.1f);
}   // namespace ns_init_fCombatAdjustRangeDirectionChanceMin

// @f4 0x1429edd50
namespace ns_init_fCombatAdjustRangeDirectionDistanceMultMax {
// src: PC_PDB_2019 0x1429edd50: fCombatAdjustRangeDirectionDistanceMultMax. One definition, two functions: its dynamic initializer 0x1429edd50 and its atexit
// destructor 0x142b7bf90.
SettingT<GameSettingCollection> fCombatAdjustRangeDirectionDistanceMultMax("fCombatAdjustRangeDirectionDistanceMultMax", 0.75f);
}   // namespace ns_init_fCombatAdjustRangeDirectionDistanceMultMax

// @f4 0x1429eddc0
namespace ns_init_fCombatAdjustRangeDirectionDistanceMultMin {
// src: PC_PDB_2019 0x1429eddc0: fCombatAdjustRangeDirectionDistanceMultMin. One definition, two functions: its dynamic initializer 0x1429eddc0 and its atexit
// destructor 0x142b7bfd0.
SettingT<GameSettingCollection> fCombatAdjustRangeDirectionDistanceMultMin("fCombatAdjustRangeDirectionDistanceMultMin", 0.25f);
}   // namespace ns_init_fCombatAdjustRangeDirectionDistanceMultMin

// @f4 0x1429ede30
namespace ns_init_fCombatAdjustRangeDistanceMultMax {
// src: PC_PDB_2019 0x1429ede30: fCombatAdjustRangeDistanceMultMax. One definition, two functions: its dynamic initializer 0x1429ede30 and its atexit
// destructor 0x142b7c010.
SettingT<GameSettingCollection> fCombatAdjustRangeDistanceMultMax("fCombatAdjustRangeDistanceMultMax", 8.0f);
}   // namespace ns_init_fCombatAdjustRangeDistanceMultMax

// @f4 0x1429edea0
namespace ns_init_fCombatAdjustRangeDistanceMultMin {
// src: PC_PDB_2019 0x1429edea0: fCombatAdjustRangeDistanceMultMin. One definition, two functions: its dynamic initializer 0x1429edea0 and its atexit
// destructor 0x142b7c050.
SettingT<GameSettingCollection> fCombatAdjustRangeDistanceMultMin("fCombatAdjustRangeDistanceMultMin", 4.0f);
}   // namespace ns_init_fCombatAdjustRangeDistanceMultMin

// @f4 0x1429edf10
namespace ns_init_fCombatAdjustRangeShuffleChance {
// src: PC_PDB_2019 0x1429edf10: fCombatAdjustRangeShuffleChance. One definition, two functions: its dynamic initializer 0x1429edf10 and its atexit
// destructor 0x142b7c090.
SettingT<GameSettingCollection> fCombatAdjustRangeShuffleChance("fCombatAdjustRangeShuffleChance", 1.0f);
}   // namespace ns_init_fCombatAdjustRangeShuffleChance

// @f4 0x1429edf80
namespace ns_init_fCombatAdjustRangeShuffleDistanceMult {
// src: PC_PDB_2019 0x1429edf80: fCombatAdjustRangeShuffleDistanceMult. One definition, two functions: its dynamic initializer 0x1429edf80 and its atexit
// destructor 0x142b7c0d0.
SettingT<GameSettingCollection> fCombatAdjustRangeShuffleDistanceMult("fCombatAdjustRangeShuffleDistanceMult", 0.67f);
}   // namespace ns_init_fCombatAdjustRangeShuffleDistanceMult

// @f4 0x1429edff0
namespace ns_init_fCombatAdjustRangeShuffleDistanceOffset {
// src: PC_PDB_2019 0x1429edff0: fCombatAdjustRangeShuffleDistanceOffset. One definition, two functions: its dynamic initializer 0x1429edff0 and its atexit
// destructor 0x142b7c110.
SettingT<GameSettingCollection> fCombatAdjustRangeShuffleDistanceOffset("fCombatAdjustRangeShuffleDistanceOffset", 192.0f);
}   // namespace ns_init_fCombatAdjustRangeShuffleDistanceOffset

// @f4 0x1429ee060
namespace ns_init_fCombatAdvanceInnerRadiusMax {
// src: PC_PDB_2019 0x1429ee060: fCombatAdvanceInnerRadiusMax. One definition, two functions: its dynamic initializer 0x1429ee060 and its atexit
// destructor 0x142b7c150.
SettingT<GameSettingCollection> fCombatAdvanceInnerRadiusMax("fCombatAdvanceInnerRadiusMax", 512.0f);
}   // namespace ns_init_fCombatAdvanceInnerRadiusMax

// @f4 0x1429ee0d0
namespace ns_init_fCombatAdvanceInnerRadiusMid {
// src: PC_PDB_2019 0x1429ee0d0: fCombatAdvanceInnerRadiusMid. One definition, two functions: its dynamic initializer 0x1429ee0d0 and its atexit
// destructor 0x142b7c190.
SettingT<GameSettingCollection> fCombatAdvanceInnerRadiusMid("fCombatAdvanceInnerRadiusMid", 0.0f);
}   // namespace ns_init_fCombatAdvanceInnerRadiusMid

// @f4 0x1429ee140
namespace ns_init_fCombatAdvanceInnerRadiusMin {
// src: PC_PDB_2019 0x1429ee140: fCombatAdvanceInnerRadiusMin. One definition, two functions: its dynamic initializer 0x1429ee140 and its atexit
// destructor 0x142b7c1d0.
SettingT<GameSettingCollection> fCombatAdvanceInnerRadiusMin("fCombatAdvanceInnerRadiusMin", 0.0f);
}   // namespace ns_init_fCombatAdvanceInnerRadiusMin

// @f4 0x1429ee1b0
namespace ns_init_fCombatAdvanceLastAttackedThreshold {
// src: PC_PDB_2019 0x1429ee1b0: fCombatAdvanceLastAttackedThreshold. One definition, two functions: its dynamic initializer 0x1429ee1b0 and its atexit
// destructor 0x142b7c210.
SettingT<GameSettingCollection> fCombatAdvanceLastAttackedThreshold("fCombatAdvanceLastAttackedThreshold", 10.0f);
}   // namespace ns_init_fCombatAdvanceLastAttackedThreshold

// @f4 0x1429ee220
namespace ns_init_fCombatAdvanceOuterRadiusMax {
// src: PC_PDB_2019 0x1429ee220: fCombatAdvanceOuterRadiusMax. One definition, two functions: its dynamic initializer 0x1429ee220 and its atexit
// destructor 0x142b7c250.
SettingT<GameSettingCollection> fCombatAdvanceOuterRadiusMax("fCombatAdvanceOuterRadiusMax", 1024.0f);
}   // namespace ns_init_fCombatAdvanceOuterRadiusMax

// @f4 0x1429ee290
namespace ns_init_fCombatAdvanceOuterRadiusMid {
// src: PC_PDB_2019 0x1429ee290: fCombatAdvanceOuterRadiusMid. One definition, two functions: its dynamic initializer 0x1429ee290 and its atexit
// destructor 0x142b7c290.
SettingT<GameSettingCollection> fCombatAdvanceOuterRadiusMid("fCombatAdvanceOuterRadiusMid", 512.0f);
}   // namespace ns_init_fCombatAdvanceOuterRadiusMid

// @f4 0x1429ee300
namespace ns_init_fCombatAdvanceOuterRadiusMin {
// src: PC_PDB_2019 0x1429ee300: fCombatAdvanceOuterRadiusMin. One definition, two functions: its dynamic initializer 0x1429ee300 and its atexit
// destructor 0x142b7c2d0.
SettingT<GameSettingCollection> fCombatAdvanceOuterRadiusMin("fCombatAdvanceOuterRadiusMin", 256.0f);
}   // namespace ns_init_fCombatAdvanceOuterRadiusMin

// @f4 0x1429ee370
namespace ns_init_fCombatAdvancePathRetryTime {
// src: PC_PDB_2019 0x1429ee370: fCombatAdvancePathRetryTime. One definition, two functions: its dynamic initializer 0x1429ee370 and its atexit
// destructor 0x142b7c310.
SettingT<GameSettingCollection> fCombatAdvancePathRetryTime("fCombatAdvancePathRetryTime", 1.0f);
}   // namespace ns_init_fCombatAdvancePathRetryTime

// @f4 0x1429ee3e0
namespace ns_init_fCombatAdvanceRadiusStaggerMult {
// src: PC_PDB_2019 0x1429ee3e0: fCombatAdvanceRadiusStaggerMult. One definition, two functions: its dynamic initializer 0x1429ee3e0 and its atexit
// destructor 0x142b7c350.
SettingT<GameSettingCollection> fCombatAdvanceRadiusStaggerMult("fCombatAdvanceRadiusStaggerMult", 0.0f);
}   // namespace ns_init_fCombatAdvanceRadiusStaggerMult

// @f4 0x1429ee450
namespace ns_init_fCombatAimDeltaThreshold {
// src: PC_PDB_2019 0x1429ee450: fCombatAimDeltaThreshold. One definition, two functions: its dynamic initializer 0x1429ee450 and its atexit
// destructor 0x142b7c390.
SettingT<GameSettingCollection> fCombatAimDeltaThreshold("fCombatAimDeltaThreshold", 0.033f);
}   // namespace ns_init_fCombatAimDeltaThreshold

// @f4 0x1429ee4c0
namespace ns_init_fCombatAimLastAttackLocationTimeLimit {
// src: PC_PDB_2019 0x1429ee4c0: fCombatAimLastAttackLocationTimeLimit. One definition, two functions: its dynamic initializer 0x1429ee4c0 and its atexit
// destructor 0x142b7c3d0.
SettingT<GameSettingCollection> fCombatAimLastAttackLocationTimeLimit("fCombatAimLastAttackLocationTimeLimit", 10.0f);
}   // namespace ns_init_fCombatAimLastAttackLocationTimeLimit

// @f4 0x1429ee530
namespace ns_init_fCombatAimLastKnownLocationTimeLimit {
// src: PC_PDB_2019 0x1429ee530: fCombatAimLastKnownLocationTimeLimit. One definition, two functions: its dynamic initializer 0x1429ee530 and its atexit
// destructor 0x142b7c410.
SettingT<GameSettingCollection> fCombatAimLastKnownLocationTimeLimit("fCombatAimLastKnownLocationTimeLimit", 10.0f);
}   // namespace ns_init_fCombatAimLastKnownLocationTimeLimit

// @f4 0x1429ee5a0
namespace ns_init_fCombatAimLastSeenLocationTimeLimit {
// src: PC_PDB_2019 0x1429ee5a0: fCombatAimLastSeenLocationTimeLimit. One definition, two functions: its dynamic initializer 0x1429ee5a0 and its atexit
// destructor 0x142b7c450.
SettingT<GameSettingCollection> fCombatAimLastSeenLocationTimeLimit("fCombatAimLastSeenLocationTimeLimit", 10.0f);
}   // namespace ns_init_fCombatAimLastSeenLocationTimeLimit

// @f4 0x1429ee610
namespace ns_init_fCombatAimMatchTargetAimDistance {
// src: PC_PDB_2019 0x1429ee610: fCombatAimMatchTargetAimDistance. One definition, two functions: its dynamic initializer 0x1429ee610 and its atexit
// destructor 0x142b7c490.
SettingT<GameSettingCollection> fCombatAimMatchTargetAimDistance("fCombatAimMatchTargetAimDistance", 2048.0f);
}   // namespace ns_init_fCombatAimMatchTargetAimDistance

// @f4 0x1429ee680
namespace ns_init_fCombatAimMatchTargetUpdateTime {
// src: PC_PDB_2019 0x1429ee680: fCombatAimMatchTargetUpdateTime. One definition, two functions: its dynamic initializer 0x1429ee680 and its atexit
// destructor 0x142b7c4d0.
SettingT<GameSettingCollection> fCombatAimMatchTargetUpdateTime("fCombatAimMatchTargetUpdateTime", 0.25f);
}   // namespace ns_init_fCombatAimMatchTargetUpdateTime

// @f4 0x1429ee6f0
namespace ns_init_fCombatAimMeleeHighPriorityPlayerUpdateTime {
// src: PC_PDB_2019 0x1429ee6f0: fCombatAimMeleeHighPriorityPlayerUpdateTime. One definition, two functions: its dynamic initializer 0x1429ee6f0 and its atexit
// destructor 0x142b7c510.
SettingT<GameSettingCollection> fCombatAimMeleeHighPriorityPlayerUpdateTime("fCombatAimMeleeHighPriorityPlayerUpdateTime", 0.0f);
}   // namespace ns_init_fCombatAimMeleeHighPriorityPlayerUpdateTime

// @f4 0x1429ee760
namespace ns_init_fCombatAimMeleeHighPriorityUpdateTime {
// src: PC_PDB_2019 0x1429ee760: fCombatAimMeleeHighPriorityUpdateTime. One definition, two functions: its dynamic initializer 0x1429ee760 and its atexit
// destructor 0x142b7c550.
SettingT<GameSettingCollection> fCombatAimMeleeHighPriorityUpdateTime("fCombatAimMeleeHighPriorityUpdateTime", 0.1f);
}   // namespace ns_init_fCombatAimMeleeHighPriorityUpdateTime

// @f4 0x1429ee7d0
namespace ns_init_fCombatAimMeleeUpdateTime {
// src: PC_PDB_2019 0x1429ee7d0: fCombatAimMeleeUpdateTime. One definition, two functions: its dynamic initializer 0x1429ee7d0 and its atexit
// destructor 0x142b7c590.
SettingT<GameSettingCollection> fCombatAimMeleeUpdateTime("fCombatAimMeleeUpdateTime", 0.25f);
}   // namespace ns_init_fCombatAimMeleeUpdateTime

// @f4 0x1429ee840
namespace ns_init_fCombatAimProjectileAdjacentLocationDistance {
// src: PC_PDB_2019 0x1429ee840: fCombatAimProjectileAdjacentLocationDistance. One definition, two functions: its dynamic initializer 0x1429ee840 and its atexit
// destructor 0x142b7c5d0.
SettingT<GameSettingCollection> fCombatAimProjectileAdjacentLocationDistance("fCombatAimProjectileAdjacentLocationDistance", 384.0f);
}   // namespace ns_init_fCombatAimProjectileAdjacentLocationDistance

// @f4 0x1429ee8b0
namespace ns_init_fCombatAimProjectileBlockedPartialTime {
// src: PC_PDB_2019 0x1429ee8b0: fCombatAimProjectileBlockedPartialTime. One definition, two functions: its dynamic initializer 0x1429ee8b0 and its atexit
// destructor 0x142b7c610.
SettingT<GameSettingCollection> fCombatAimProjectileBlockedPartialTime("fCombatAimProjectileBlockedPartialTime", 0.75f);
}   // namespace ns_init_fCombatAimProjectileBlockedPartialTime

// @f4 0x1429ee920
namespace ns_init_fCombatAimProjectileBlockedTime {
// src: PC_PDB_2019 0x1429ee920: fCombatAimProjectileBlockedTime. One definition, two functions: its dynamic initializer 0x1429ee920 and its atexit
// destructor 0x142b7c650.
SettingT<GameSettingCollection> fCombatAimProjectileBlockedTime("fCombatAimProjectileBlockedTime", 1.5f);
}   // namespace ns_init_fCombatAimProjectileBlockedTime

// @f4 0x1429ee990
namespace ns_init_fCombatAimProjectileDestructibleExplosionMinDamage {
// src: PC_PDB_2019 0x1429ee990: fCombatAimProjectileDestructibleExplosionMinDamage. One definition, two functions: its dynamic initializer 0x1429ee990 and its atexit
// destructor 0x142b7c690.
SettingT<GameSettingCollection> fCombatAimProjectileDestructibleExplosionMinDamage("fCombatAimProjectileDestructibleExplosionMinDamage", 30.0f);
}   // namespace ns_init_fCombatAimProjectileDestructibleExplosionMinDamage

// @f4 0x1429eea00
namespace ns_init_fCombatAimProjectileDestructibleMaxDamage {
// src: PC_PDB_2019 0x1429eea00: fCombatAimProjectileDestructibleMaxDamage. One definition, two functions: its dynamic initializer 0x1429eea00 and its atexit
// destructor 0x142b7c6d0.
SettingT<GameSettingCollection> fCombatAimProjectileDestructibleMaxDamage("fCombatAimProjectileDestructibleMaxDamage", 500.0f);
}   // namespace ns_init_fCombatAimProjectileDestructibleMaxDamage

// @f4 0x1429eea70
namespace ns_init_fCombatAimProjectileDestructibleMinDistance {
// src: PC_PDB_2019 0x1429eea70: fCombatAimProjectileDestructibleMinDistance. One definition, two functions: its dynamic initializer 0x1429eea70 and its atexit
// destructor 0x142b7c710.
SettingT<GameSettingCollection> fCombatAimProjectileDestructibleMinDistance("fCombatAimProjectileDestructibleMinDistance", 512.0f);
}   // namespace ns_init_fCombatAimProjectileDestructibleMinDistance

// @f4 0x1429eeae0
namespace ns_init_fCombatAimProjectileGroundMinRadius {
// src: PC_PDB_2019 0x1429eeae0: fCombatAimProjectileGroundMinRadius. One definition, two functions: its dynamic initializer 0x1429eeae0 and its atexit
// destructor 0x142b7c750.
SettingT<GameSettingCollection> fCombatAimProjectileGroundMinRadius("fCombatAimProjectileGroundMinRadius", 128.0f);
}   // namespace ns_init_fCombatAimProjectileGroundMinRadius

// @f4 0x1429eeb50
namespace ns_init_fCombatAimProjectileLOSCheckTime {
// src: PC_PDB_2019 0x1429eeb50: fCombatAimProjectileLOSCheckTime. One definition, two functions: its dynamic initializer 0x1429eeb50 and its atexit
// destructor 0x142b7c790.
SettingT<GameSettingCollection> fCombatAimProjectileLOSCheckTime("fCombatAimProjectileLOSCheckTime", 0.5f);
}   // namespace ns_init_fCombatAimProjectileLOSCheckTime

// @f4 0x1429eebc0
namespace ns_init_fCombatAimProjectileSuppressiveFireHitFraction {
// src: PC_PDB_2019 0x1429eebc0: fCombatAimProjectileSuppressiveFireHitFraction. One definition, two functions: its dynamic initializer 0x1429eebc0 and its atexit
// destructor 0x142b7c7d0.
SettingT<GameSettingCollection> fCombatAimProjectileSuppressiveFireHitFraction("fCombatAimProjectileSuppressiveFireHitFraction", 0.5f);
}   // namespace ns_init_fCombatAimProjectileSuppressiveFireHitFraction

// @f4 0x1429eec30
namespace ns_init_fCombatAimProjectileSuppressiveFireLastVisibleHeightMult {
// src: PC_PDB_2019 0x1429eec30: fCombatAimProjectileSuppressiveFireLastVisibleHeightMult. One definition, two functions: its dynamic initializer 0x1429eec30 and its atexit
// destructor 0x142b7c810.
SettingT<GameSettingCollection> fCombatAimProjectileSuppressiveFireLastVisibleHeightMult("fCombatAimProjectileSuppressiveFireLastVisibleHeightMult", 0.5f);
}   // namespace ns_init_fCombatAimProjectileSuppressiveFireLastVisibleHeightMult

// @f4 0x1429eeca0
namespace ns_init_fCombatAimProjectileSuppressiveFirePullbackDistance {
// src: PC_PDB_2019 0x1429eeca0: fCombatAimProjectileSuppressiveFirePullbackDistance. One definition, two functions: its dynamic initializer 0x1429eeca0 and its atexit
// destructor 0x142b7c850.
SettingT<GameSettingCollection> fCombatAimProjectileSuppressiveFirePullbackDistance("fCombatAimProjectileSuppressiveFirePullbackDistance", 16.0f);
}   // namespace ns_init_fCombatAimProjectileSuppressiveFirePullbackDistance

// @f4 0x1429eed10
namespace ns_init_fCombatAimProjectileUpdateDistanceMax {
// src: PC_PDB_2019 0x1429eed10: fCombatAimProjectileUpdateDistanceMax. One definition, two functions: its dynamic initializer 0x1429eed10 and its atexit
// destructor 0x142b7c890.
SettingT<GameSettingCollection> fCombatAimProjectileUpdateDistanceMax("fCombatAimProjectileUpdateDistanceMax", 512.0f);
}   // namespace ns_init_fCombatAimProjectileUpdateDistanceMax

// @f4 0x1429eed80
namespace ns_init_fCombatAimProjectileUpdateDistanceMin {
// src: PC_PDB_2019 0x1429eed80: fCombatAimProjectileUpdateDistanceMin. One definition, two functions: its dynamic initializer 0x1429eed80 and its atexit
// destructor 0x142b7c8d0.
SettingT<GameSettingCollection> fCombatAimProjectileUpdateDistanceMin("fCombatAimProjectileUpdateDistanceMin", 256.0f);
}   // namespace ns_init_fCombatAimProjectileUpdateDistanceMin

// @f4 0x1429eedf0
namespace ns_init_fCombatAimProjectileUpdateTimeMax {
// src: PC_PDB_2019 0x1429eedf0: fCombatAimProjectileUpdateTimeMax. One definition, two functions: its dynamic initializer 0x1429eedf0 and its atexit
// destructor 0x142b7c910.
SettingT<GameSettingCollection> fCombatAimProjectileUpdateTimeMax("fCombatAimProjectileUpdateTimeMax", 0.25f);
}   // namespace ns_init_fCombatAimProjectileUpdateTimeMax

// @f4 0x1429eee60
namespace ns_init_fCombatAimProjectileUpdateTimeMin {
// src: PC_PDB_2019 0x1429eee60: fCombatAimProjectileUpdateTimeMin. One definition, two functions: its dynamic initializer 0x1429eee60 and its atexit
// destructor 0x142b7c950.
SettingT<GameSettingCollection> fCombatAimProjectileUpdateTimeMin("fCombatAimProjectileUpdateTimeMin", 0.0f);
}   // namespace ns_init_fCombatAimProjectileUpdateTimeMin

// @f4 0x1429eeed0
namespace ns_init_fCombatAimProjectileVarianceFeetMult {
// src: PC_PDB_2019 0x1429eeed0: fCombatAimProjectileVarianceFeetMult. One definition, two functions: its dynamic initializer 0x1429eeed0 and its atexit
// destructor 0x142b7c990.
SettingT<GameSettingCollection> fCombatAimProjectileVarianceFeetMult("fCombatAimProjectileVarianceFeetMult", 0.5f);
}   // namespace ns_init_fCombatAimProjectileVarianceFeetMult

// @f4 0x1429eef40
namespace ns_init_fCombatAimProjectileVarianceHeadMult {
// src: PC_PDB_2019 0x1429eef40: fCombatAimProjectileVarianceHeadMult. One definition, two functions: its dynamic initializer 0x1429eef40 and its atexit
// destructor 0x142b7c9d0.
SettingT<GameSettingCollection> fCombatAimProjectileVarianceHeadMult("fCombatAimProjectileVarianceHeadMult", 0.33f);
}   // namespace ns_init_fCombatAimProjectileVarianceHeadMult

// @f4 0x1429eefb0
namespace ns_init_fCombatAimProjectileVarianceLocationMult {
// src: PC_PDB_2019 0x1429eefb0: fCombatAimProjectileVarianceLocationMult. One definition, two functions: its dynamic initializer 0x1429eefb0 and its atexit
// destructor 0x142b7ca10.
SettingT<GameSettingCollection> fCombatAimProjectileVarianceLocationMult("fCombatAimProjectileVarianceLocationMult", 1.0f);
}   // namespace ns_init_fCombatAimProjectileVarianceLocationMult

// @f4 0x1429ef020
namespace ns_init_fCombatAimProjectileVarianceTorsoMult {
// src: PC_PDB_2019 0x1429ef020: fCombatAimProjectileVarianceTorsoMult. One definition, two functions: its dynamic initializer 0x1429ef020 and its atexit
// destructor 0x142b7ca50.
SettingT<GameSettingCollection> fCombatAimProjectileVarianceTorsoMult("fCombatAimProjectileVarianceTorsoMult", 0.75f);
}   // namespace ns_init_fCombatAimProjectileVarianceTorsoMult

// @f4 0x1429ef090
namespace ns_init_fCombatAimTrackTargetLastKnownThreshold {
// src: PC_PDB_2019 0x1429ef090: fCombatAimTrackTargetLastKnownThreshold. One definition, two functions: its dynamic initializer 0x1429ef090 and its atexit
// destructor 0x142b7ca90.
SettingT<GameSettingCollection> fCombatAimTrackTargetLastKnownThreshold("fCombatAimTrackTargetLastKnownThreshold", 1.0f);
}   // namespace ns_init_fCombatAimTrackTargetLastKnownThreshold

// @f4 0x1429ef100
namespace ns_init_fCombatAimTrackTargetUpdateTime {
// src: PC_PDB_2019 0x1429ef100: fCombatAimTrackTargetUpdateTime. One definition, two functions: its dynamic initializer 0x1429ef100 and its atexit
// destructor 0x142b7cad0.
SettingT<GameSettingCollection> fCombatAimTrackTargetUpdateTime("fCombatAimTrackTargetUpdateTime", 0.33f);
}   // namespace ns_init_fCombatAimTrackTargetUpdateTime

// @f4 0x1429ef170
namespace ns_init_fCombatAlternateTargetAttackTime {
// src: PC_PDB_2019 0x1429ef170: fCombatAlternateTargetAttackTime. One definition, two functions: its dynamic initializer 0x1429ef170 and its atexit
// destructor 0x142b7cb10.
SettingT<GameSettingCollection> fCombatAlternateTargetAttackTime("fCombatAlternateTargetAttackTime", 3.0f);
}   // namespace ns_init_fCombatAlternateTargetAttackTime

// @f4 0x1429ef1e0
namespace ns_init_fCombatAlternateTargetAttractionMaximumRange {
// src: PC_PDB_2019 0x1429ef1e0: fCombatAlternateTargetAttractionMaximumRange. One definition, two functions: its dynamic initializer 0x1429ef1e0 and its atexit
// destructor 0x142b7cb50.
SettingT<GameSettingCollection> fCombatAlternateTargetAttractionMaximumRange("fCombatAlternateTargetAttractionMaximumRange", 2048.0f);
}   // namespace ns_init_fCombatAlternateTargetAttractionMaximumRange

// @f4 0x1429ef250
namespace ns_init_fCombatAlternateTargetCheckBlockedTime {
// src: PC_PDB_2019 0x1429ef250: fCombatAlternateTargetCheckBlockedTime. One definition, two functions: its dynamic initializer 0x1429ef250 and its atexit
// destructor 0x142b7cb90.
SettingT<GameSettingCollection> fCombatAlternateTargetCheckBlockedTime("fCombatAlternateTargetCheckBlockedTime", 0.5f);
}   // namespace ns_init_fCombatAlternateTargetCheckBlockedTime

// @f4 0x1429ef2c0
namespace ns_init_fCombatAlternateTargetDPSMult {
// src: PC_PDB_2019 0x1429ef2c0: fCombatAlternateTargetDPSMult. One definition, two functions: its dynamic initializer 0x1429ef2c0 and its atexit
// destructor 0x142b7cbd0.
SettingT<GameSettingCollection> fCombatAlternateTargetDPSMult("fCombatAlternateTargetDPSMult", 1.0f);
}   // namespace ns_init_fCombatAlternateTargetDPSMult

// @f4 0x1429ef330
namespace ns_init_fCombatAlternateTargetMinimumRange {
// src: PC_PDB_2019 0x1429ef330: fCombatAlternateTargetMinimumRange. One definition, two functions: its dynamic initializer 0x1429ef330 and its atexit
// destructor 0x142b7cc10.
SettingT<GameSettingCollection> fCombatAlternateTargetMinimumRange("fCombatAlternateTargetMinimumRange", 512.0f);
}   // namespace ns_init_fCombatAlternateTargetMinimumRange

// @f4 0x1429ef3a0
namespace ns_init_fCombatAlternateTargetSearchBoundDistance {
// src: PC_PDB_2019 0x1429ef3a0: fCombatAlternateTargetSearchBoundDistance. One definition, two functions: its dynamic initializer 0x1429ef3a0 and its atexit
// destructor 0x142b7cc50.
SettingT<GameSettingCollection> fCombatAlternateTargetSearchBoundDistance("fCombatAlternateTargetSearchBoundDistance", 256.0f);
}   // namespace ns_init_fCombatAlternateTargetSearchBoundDistance

// @f4 0x1429ef410
namespace ns_init_fCombatAlternateTargetSearchDistance {
// src: PC_PDB_2019 0x1429ef410: fCombatAlternateTargetSearchDistance. One definition, two functions: its dynamic initializer 0x1429ef410 and its atexit
// destructor 0x142b7cc90.
SettingT<GameSettingCollection> fCombatAlternateTargetSearchDistance("fCombatAlternateTargetSearchDistance", 512.0f);
}   // namespace ns_init_fCombatAlternateTargetSearchDistance

// @f4 0x1429ef480
namespace ns_init_fCombatAlternateTargetUpdateTime {
// src: PC_PDB_2019 0x1429ef480: fCombatAlternateTargetUpdateTime. One definition, two functions: its dynamic initializer 0x1429ef480 and its atexit
// destructor 0x142b7ccd0.
SettingT<GameSettingCollection> fCombatAlternateTargetUpdateTime("fCombatAlternateTargetUpdateTime", 1.0f);
}   // namespace ns_init_fCombatAlternateTargetUpdateTime

// @f4 0x1429ef4f0
namespace ns_init_fCombatAnimationDirectionTweenSpeed {
// src: PC_PDB_2019 0x1429ef4f0: fCombatAnimationDirectionTweenSpeed. One definition, two functions: its dynamic initializer 0x1429ef4f0 and its atexit
// destructor 0x142b7cd10.
SettingT<GameSettingCollection> fCombatAnimationDirectionTweenSpeed("fCombatAnimationDirectionTweenSpeed", 180.0f);
}   // namespace ns_init_fCombatAnimationDirectionTweenSpeed

// @f4 0x1429ef560
namespace ns_init_fCombatAnticipateAttackReachMult {
// src: PC_PDB_2019 0x1429ef560: fCombatAnticipateAttackReachMult. One definition, two functions: its dynamic initializer 0x1429ef560 and its atexit
// destructor 0x142b7cd50.
SettingT<GameSettingCollection> fCombatAnticipateAttackReachMult("fCombatAnticipateAttackReachMult", 1.5f);
}   // namespace ns_init_fCombatAnticipateAttackReachMult

// @f4 0x1429ef5d0
namespace ns_init_fCombatAnticipateAttackStrikeAngleMult {
// src: PC_PDB_2019 0x1429ef5d0: fCombatAnticipateAttackStrikeAngleMult. One definition, two functions: its dynamic initializer 0x1429ef5d0 and its atexit
// destructor 0x142b7cd90.
SettingT<GameSettingCollection> fCombatAnticipateAttackStrikeAngleMult("fCombatAnticipateAttackStrikeAngleMult", 1.25f);
}   // namespace ns_init_fCombatAnticipateAttackStrikeAngleMult

// @f4 0x1429ef640
namespace ns_init_fCombatAnticipateTime {
// src: PC_PDB_2019 0x1429ef640: fCombatAnticipateTime. One definition, two functions: its dynamic initializer 0x1429ef640 and its atexit
// destructor 0x142b7cdd0.
SettingT<GameSettingCollection> fCombatAnticipateTime("fCombatAnticipateTime", 0.5f);
}   // namespace ns_init_fCombatAnticipateTime

// @f4 0x1429ef6b0
namespace ns_init_fCombatAnticipatedLocationCheckDistance {
// src: PC_PDB_2019 0x1429ef6b0: fCombatAnticipatedLocationCheckDistance. One definition, two functions: its dynamic initializer 0x1429ef6b0 and its atexit
// destructor 0x142b7ce10.
SettingT<GameSettingCollection> fCombatAnticipatedLocationCheckDistance("fCombatAnticipatedLocationCheckDistance", 32.0f);
}   // namespace ns_init_fCombatAnticipatedLocationCheckDistance

// @f4 0x1429ef720
namespace ns_init_fCombatAnticipatedLocationMinTime {
// src: PC_PDB_2019 0x1429ef720: fCombatAnticipatedLocationMinTime. One definition, two functions: its dynamic initializer 0x1429ef720 and its atexit
// destructor 0x142b7ce50.
SettingT<GameSettingCollection> fCombatAnticipatedLocationMinTime("fCombatAnticipatedLocationMinTime", 0.0167f);
}   // namespace ns_init_fCombatAnticipatedLocationMinTime

// @f4 0x1429ef790
namespace ns_init_fCombatApproachTargetSlowdownDecelerationMult {
// src: PC_PDB_2019 0x1429ef790: fCombatApproachTargetSlowdownDecelerationMult. One definition, two functions: its dynamic initializer 0x1429ef790 and its atexit
// destructor 0x142b7ce90.
SettingT<GameSettingCollection> fCombatApproachTargetSlowdownDecelerationMult("fCombatApproachTargetSlowdownDecelerationMult", 10.0f);
}   // namespace ns_init_fCombatApproachTargetSlowdownDecelerationMult

// @f4 0x1429ef800
namespace ns_init_fCombatApproachTargetSlowdownDistance {
// src: PC_PDB_2019 0x1429ef800: fCombatApproachTargetSlowdownDistance. One definition, two functions: its dynamic initializer 0x1429ef800 and its atexit
// destructor 0x142b7ced0.
SettingT<GameSettingCollection> fCombatApproachTargetSlowdownDistance("fCombatApproachTargetSlowdownDistance", 96.0f);
}   // namespace ns_init_fCombatApproachTargetSlowdownDistance

// @f4 0x1429ef870
namespace ns_init_fCombatApproachTargetSlowdownUpdateTime {
// src: PC_PDB_2019 0x1429ef870: fCombatApproachTargetSlowdownUpdateTime. One definition, two functions: its dynamic initializer 0x1429ef870 and its atexit
// destructor 0x142b7cf10.
SettingT<GameSettingCollection> fCombatApproachTargetSlowdownUpdateTime("fCombatApproachTargetSlowdownUpdateTime", 0.05f);
}   // namespace ns_init_fCombatApproachTargetSlowdownUpdateTime

// @f4 0x1429ef8e0
namespace ns_init_fCombatApproachTargetSlowdownVelocityAngle {
// src: PC_PDB_2019 0x1429ef8e0: fCombatApproachTargetSlowdownVelocityAngle. One definition, two functions: its dynamic initializer 0x1429ef8e0 and its atexit
// destructor 0x142b7cf50.
SettingT<GameSettingCollection> fCombatApproachTargetSlowdownVelocityAngle("fCombatApproachTargetSlowdownVelocityAngle", 45.0f);
}   // namespace ns_init_fCombatApproachTargetSlowdownVelocityAngle

// @f4 0x1429ef950
namespace ns_init_fCombatApproachTargetSprintBufferDistance {
// src: PC_PDB_2019 0x1429ef950: fCombatApproachTargetSprintBufferDistance. One definition, two functions: its dynamic initializer 0x1429ef950 and its atexit
// destructor 0x142b7cf90.
SettingT<GameSettingCollection> fCombatApproachTargetSprintBufferDistance("fCombatApproachTargetSprintBufferDistance", 128.0f);
}   // namespace ns_init_fCombatApproachTargetSprintBufferDistance

// @f4 0x1429ef9c0
namespace ns_init_fCombatApproachTargetSprintStopMovingRange {
// src: PC_PDB_2019 0x1429ef9c0: fCombatApproachTargetSprintStopMovingRange. One definition, two functions: its dynamic initializer 0x1429ef9c0 and its atexit
// destructor 0x142b7cfd0.
SettingT<GameSettingCollection> fCombatApproachTargetSprintStopMovingRange("fCombatApproachTargetSprintStopMovingRange", 0.0f);
}   // namespace ns_init_fCombatApproachTargetSprintStopMovingRange

// @f4 0x1429efa30
namespace ns_init_fCombatApproachTargetSprintStopRange {
// src: PC_PDB_2019 0x1429efa30: fCombatApproachTargetSprintStopRange. One definition, two functions: its dynamic initializer 0x1429efa30 and its atexit
// destructor 0x142b7d010.
SettingT<GameSettingCollection> fCombatApproachTargetSprintStopRange("fCombatApproachTargetSprintStopRange", 768.0f);
}   // namespace ns_init_fCombatApproachTargetSprintStopRange

// @f4 0x1429efaa0
namespace ns_init_fCombatApproachTargetUpdateTime {
// src: PC_PDB_2019 0x1429efaa0: fCombatApproachTargetUpdateTime. One definition, two functions: its dynamic initializer 0x1429efaa0 and its atexit
// destructor 0x142b7d050.
SettingT<GameSettingCollection> fCombatApproachTargetUpdateTime("fCombatApproachTargetUpdateTime", 0.25f);
}   // namespace ns_init_fCombatApproachTargetUpdateTime

// @f4 0x1429efb10
namespace ns_init_fCombatAreaHoldPositionAttackRangeBufferDistance {
// src: PC_PDB_2019 0x1429efb10: fCombatAreaHoldPositionAttackRangeBufferDistance. One definition, two functions: its dynamic initializer 0x1429efb10 and its atexit
// destructor 0x142b7d090.
SettingT<GameSettingCollection> fCombatAreaHoldPositionAttackRangeBufferDistance("fCombatAreaHoldPositionAttackRangeBufferDistance", 128.0f);
}   // namespace ns_init_fCombatAreaHoldPositionAttackRangeBufferDistance

// @f4 0x1429efb80
namespace ns_init_fCombatAreaHoldPositionMinimumHeight {
// src: PC_PDB_2019 0x1429efb80: fCombatAreaHoldPositionMinimumHeight. One definition, two functions: its dynamic initializer 0x1429efb80 and its atexit
// destructor 0x142b7d0d0.
SettingT<GameSettingCollection> fCombatAreaHoldPositionMinimumHeight("fCombatAreaHoldPositionMinimumHeight", 128.0f);
}   // namespace ns_init_fCombatAreaHoldPositionMinimumHeight

// @f4 0x1429efbf0
namespace ns_init_fCombatAreaHoldPositionMinimumRadius {
// src: PC_PDB_2019 0x1429efbf0: fCombatAreaHoldPositionMinimumRadius. One definition, two functions: its dynamic initializer 0x1429efbf0 and its atexit
// destructor 0x142b7d110.
SettingT<GameSettingCollection> fCombatAreaHoldPositionMinimumRadius("fCombatAreaHoldPositionMinimumRadius", 256.0f);
}   // namespace ns_init_fCombatAreaHoldPositionMinimumRadius

// @f4 0x1429efc60
namespace ns_init_fCombatAreaHoldPositionUpdateTime {
// src: PC_PDB_2019 0x1429efc60: fCombatAreaHoldPositionUpdateTime. One definition, two functions: its dynamic initializer 0x1429efc60 and its atexit
// destructor 0x142b7d150.
SettingT<GameSettingCollection> fCombatAreaHoldPositionUpdateTime("fCombatAreaHoldPositionUpdateTime", 0.5f);
}   // namespace ns_init_fCombatAreaHoldPositionUpdateTime

// @f4 0x1429efcd0
namespace ns_init_fCombatAreaHoldPreferredPositionInvalidateAttackRangeMax {
// src: PC_PDB_2019 0x1429efcd0: fCombatAreaHoldPreferredPositionInvalidateAttackRangeMax. One definition, two functions: its dynamic initializer 0x1429efcd0 and its atexit
// destructor 0x142b7d190.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateAttackRangeMax("fCombatAreaHoldPreferredPositionInvalidateAttackRangeMax", 30.0f);
}   // namespace ns_init_fCombatAreaHoldPreferredPositionInvalidateAttackRangeMax

// @f4 0x1429efd40
namespace ns_init_fCombatAreaHoldPreferredPositionInvalidateAttackRangeMin {
// src: PC_PDB_2019 0x1429efd40: fCombatAreaHoldPreferredPositionInvalidateAttackRangeMin. One definition, two functions: its dynamic initializer 0x1429efd40 and its atexit
// destructor 0x142b7d1d0.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateAttackRangeMin("fCombatAreaHoldPreferredPositionInvalidateAttackRangeMin", 5.0f);
}   // namespace ns_init_fCombatAreaHoldPreferredPositionInvalidateAttackRangeMin

// @f4 0x1429efdb0
namespace ns_init_fCombatAreaHoldPreferredPositionInvalidateBufferTime {
// src: PC_PDB_2019 0x1429efdb0: fCombatAreaHoldPreferredPositionInvalidateBufferTime. One definition, two functions: its dynamic initializer 0x1429efdb0 and its atexit
// destructor 0x142b7d210.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateBufferTime("fCombatAreaHoldPreferredPositionInvalidateBufferTime", 3.0f);
}   // namespace ns_init_fCombatAreaHoldPreferredPositionInvalidateBufferTime

// @f4 0x1429efe20
namespace ns_init_fCombatAreaHoldPreferredPositionInvalidateHealthPercent {
// src: PC_PDB_2019 0x1429efe20: fCombatAreaHoldPreferredPositionInvalidateHealthPercent. One definition, two functions: its dynamic initializer 0x1429efe20 and its atexit
// destructor 0x142b7d250.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateHealthPercent("fCombatAreaHoldPreferredPositionInvalidateHealthPercent", 0.75f);
}   // namespace ns_init_fCombatAreaHoldPreferredPositionInvalidateHealthPercent

// @f4 0x1429efe90
namespace ns_init_fCombatAreaHoldPreferredPositionInvalidateHealthPercentTime {
// src: PC_PDB_2019 0x1429efe90: fCombatAreaHoldPreferredPositionInvalidateHealthPercentTime. One definition, two functions: its dynamic initializer 0x1429efe90 and its atexit
// destructor 0x142b7d290.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateHealthPercentTime("fCombatAreaHoldPreferredPositionInvalidateHealthPercentTime", 5.0f);
}   // namespace ns_init_fCombatAreaHoldPreferredPositionInvalidateHealthPercentTime

// @f4 0x1429eff00
namespace ns_init_fCombatAreaHoldPreferredPositionInvalidateSuspectedThreshold {
// src: PC_PDB_2019 0x1429eff00: fCombatAreaHoldPreferredPositionInvalidateSuspectedThreshold. One definition, two functions: its dynamic initializer 0x1429eff00 and its atexit
// destructor 0x142b7d2d0.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateSuspectedThreshold("fCombatAreaHoldPreferredPositionInvalidateSuspectedThreshold", 15.0f);
}   // namespace ns_init_fCombatAreaHoldPreferredPositionInvalidateSuspectedThreshold

// @f4 0x1429eff70
namespace ns_init_fCombatAreaHoldPreferredPositionInvalidateSuspectedTime {
// src: PC_PDB_2019 0x1429eff70: fCombatAreaHoldPreferredPositionInvalidateSuspectedTime. One definition, two functions: its dynamic initializer 0x1429eff70 and its atexit
// destructor 0x142b7d310.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateSuspectedTime("fCombatAreaHoldPreferredPositionInvalidateSuspectedTime", 60.0f);
}   // namespace ns_init_fCombatAreaHoldPreferredPositionInvalidateSuspectedTime

// @f4 0x1429effe0
namespace ns_init_fCombatAreaHoldPreferredPositionInvalidateTime {
// src: PC_PDB_2019 0x1429effe0: fCombatAreaHoldPreferredPositionInvalidateTime. One definition, two functions: its dynamic initializer 0x1429effe0 and its atexit
// destructor 0x142b7d350.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateTime("fCombatAreaHoldPreferredPositionInvalidateTime", 120.0f);
}   // namespace ns_init_fCombatAreaHoldPreferredPositionInvalidateTime

// @f4 0x1429f0050
namespace ns_init_fCombatAreaHoldPreferredPositionInvalidateUnobstructedTime {
// src: PC_PDB_2019 0x1429f0050: fCombatAreaHoldPreferredPositionInvalidateUnobstructedTime. One definition, two functions: its dynamic initializer 0x1429f0050 and its atexit
// destructor 0x142b7d390.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateUnobstructedTime("fCombatAreaHoldPreferredPositionInvalidateUnobstructedTime", 15.0f);
}   // namespace ns_init_fCombatAreaHoldPreferredPositionInvalidateUnobstructedTime

// @f4 0x1429f00c0
namespace ns_init_fCombatAreaStandardAttackedBufferDistance {
// src: PC_PDB_2019 0x1429f00c0: fCombatAreaStandardAttackedBufferDistance. One definition, two functions: its dynamic initializer 0x1429f00c0 and its atexit
// destructor 0x142b7d3d0.
SettingT<GameSettingCollection> fCombatAreaStandardAttackedBufferDistance("fCombatAreaStandardAttackedBufferDistance", 2048.0f);
}   // namespace ns_init_fCombatAreaStandardAttackedBufferDistance

// @f4 0x1429f0130
namespace ns_init_fCombatAreaStandardAttackedTime {
// src: PC_PDB_2019 0x1429f0130: fCombatAreaStandardAttackedTime. One definition, two functions: its dynamic initializer 0x1429f0130 and its atexit
// destructor 0x142b7d410.
SettingT<GameSettingCollection> fCombatAreaStandardAttackedTime("fCombatAreaStandardAttackedTime", 30.0f);
}   // namespace ns_init_fCombatAreaStandardAttackedTime

// @f4 0x1429f01a0
namespace ns_init_fCombatAreaStandardAttackedUpdateTime {
// src: PC_PDB_2019 0x1429f01a0: fCombatAreaStandardAttackedUpdateTime. One definition, two functions: its dynamic initializer 0x1429f01a0 and its atexit
// destructor 0x142b7d450.
SettingT<GameSettingCollection> fCombatAreaStandardAttackedUpdateTime("fCombatAreaStandardAttackedUpdateTime", 1.0f);
}   // namespace ns_init_fCombatAreaStandardAttackedUpdateTime

// @f4 0x1429f0210
namespace ns_init_fCombatAreaStandardBufferDistance {
// src: PC_PDB_2019 0x1429f0210: fCombatAreaStandardBufferDistance. One definition, two functions: its dynamic initializer 0x1429f0210 and its atexit
// destructor 0x142b7d490.
SettingT<GameSettingCollection> fCombatAreaStandardBufferDistance("fCombatAreaStandardBufferDistance", 512.0f);
}   // namespace ns_init_fCombatAreaStandardBufferDistance

// @f4 0x1429f0280
namespace ns_init_fCombatAreaStandardCheckViewConeDistanceMax {
// src: PC_PDB_2019 0x1429f0280: fCombatAreaStandardCheckViewConeDistanceMax. One definition, two functions: its dynamic initializer 0x1429f0280 and its atexit
// destructor 0x142b7d4d0.
SettingT<GameSettingCollection> fCombatAreaStandardCheckViewConeDistanceMax("fCombatAreaStandardCheckViewConeDistanceMax", 4096.0f);
}   // namespace ns_init_fCombatAreaStandardCheckViewConeDistanceMax

// @f4 0x1429f02f0
namespace ns_init_fCombatAreaStandardCheckViewConeDistanceMin {
// src: PC_PDB_2019 0x1429f02f0: fCombatAreaStandardCheckViewConeDistanceMin. One definition, two functions: its dynamic initializer 0x1429f02f0 and its atexit
// destructor 0x142b7d510.
SettingT<GameSettingCollection> fCombatAreaStandardCheckViewConeDistanceMin("fCombatAreaStandardCheckViewConeDistanceMin", 1024.0f);
}   // namespace ns_init_fCombatAreaStandardCheckViewConeDistanceMin

// @f4 0x1429f0360
namespace ns_init_fCombatAreaStandardFlyingRadiusMult {
// src: PC_PDB_2019 0x1429f0360: fCombatAreaStandardFlyingRadiusMult. One definition, two functions: its dynamic initializer 0x1429f0360 and its atexit
// destructor 0x142b7d550.
SettingT<GameSettingCollection> fCombatAreaStandardFlyingRadiusMult("fCombatAreaStandardFlyingRadiusMult", 2.0f);
}   // namespace ns_init_fCombatAreaStandardFlyingRadiusMult

// @f4 0x1429f03d0
namespace ns_init_fCombatAreaStandardMinimumRadius {
// src: PC_PDB_2019 0x1429f03d0: fCombatAreaStandardMinimumRadius. One definition, two functions: its dynamic initializer 0x1429f03d0 and its atexit
// destructor 0x142b7d590.
SettingT<GameSettingCollection> fCombatAreaStandardMinimumRadius("fCombatAreaStandardMinimumRadius", 4096.0f);
}   // namespace ns_init_fCombatAreaStandardMinimumRadius

// @f4 0x1429f0440
namespace ns_init_fCombatAreaStandardUpdateTime {
// src: PC_PDB_2019 0x1429f0440: fCombatAreaStandardUpdateTime. One definition, two functions: its dynamic initializer 0x1429f0440 and its atexit
// destructor 0x142b7d5d0.
SettingT<GameSettingCollection> fCombatAreaStandardUpdateTime("fCombatAreaStandardUpdateTime", 0.5f);
}   // namespace ns_init_fCombatAreaStandardUpdateTime

// @f4 0x1429f04b0
namespace ns_init_fCombatAttackAllowedOverrunDistance {
// src: PC_PDB_2019 0x1429f04b0: fCombatAttackAllowedOverrunDistance. One definition, two functions: its dynamic initializer 0x1429f04b0 and its atexit
// destructor 0x142b7d610.
SettingT<GameSettingCollection> fCombatAttackAllowedOverrunDistance("fCombatAttackAllowedOverrunDistance", 128.0f);
}   // namespace ns_init_fCombatAttackAllowedOverrunDistance

// @f4 0x1429f0520
namespace ns_init_fCombatAttackAnimationDrivenDelayTime {
// src: PC_PDB_2019 0x1429f0520: fCombatAttackAnimationDrivenDelayTime. One definition, two functions: its dynamic initializer 0x1429f0520 and its atexit
// destructor 0x142b7d650.
SettingT<GameSettingCollection> fCombatAttackAnimationDrivenDelayTime("fCombatAttackAnimationDrivenDelayTime", 1.5f);
}   // namespace ns_init_fCombatAttackAnimationDrivenDelayTime

// @f4 0x1429f0590
namespace ns_init_fCombatAttackAnticipatedDistanceMin {
// src: PC_PDB_2019 0x1429f0590: fCombatAttackAnticipatedDistanceMin. One definition, two functions: its dynamic initializer 0x1429f0590 and its atexit
// destructor 0x142b7d690.
SettingT<GameSettingCollection> fCombatAttackAnticipatedDistanceMin("fCombatAttackAnticipatedDistanceMin", -64.0f);
}   // namespace ns_init_fCombatAttackAnticipatedDistanceMin

// @f4 0x1429f0600
namespace ns_init_fCombatAttackChanceBlockingMultMax {
// src: PC_PDB_2019 0x1429f0600: fCombatAttackChanceBlockingMultMax. One definition, two functions: its dynamic initializer 0x1429f0600 and its atexit
// destructor 0x142b7d6d0.
SettingT<GameSettingCollection> fCombatAttackChanceBlockingMultMax("fCombatAttackChanceBlockingMultMax", 0.67f);
}   // namespace ns_init_fCombatAttackChanceBlockingMultMax

// @f4 0x1429f0670
namespace ns_init_fCombatAttackChanceBlockingMultMin {
// src: PC_PDB_2019 0x1429f0670: fCombatAttackChanceBlockingMultMin. One definition, two functions: its dynamic initializer 0x1429f0670 and its atexit
// destructor 0x142b7d710.
SettingT<GameSettingCollection> fCombatAttackChanceBlockingMultMin("fCombatAttackChanceBlockingMultMin", 0.2f);
}   // namespace ns_init_fCombatAttackChanceBlockingMultMin

// @f4 0x1429f06e0
namespace ns_init_fCombatAttackChanceBlockingSwingMult {
// src: PC_PDB_2019 0x1429f06e0: fCombatAttackChanceBlockingSwingMult. One definition, two functions: its dynamic initializer 0x1429f06e0 and its atexit
// destructor 0x142b7d750.
SettingT<GameSettingCollection> fCombatAttackChanceBlockingSwingMult("fCombatAttackChanceBlockingSwingMult", 0.0f);
}   // namespace ns_init_fCombatAttackChanceBlockingSwingMult

// @f4 0x1429f0750
namespace ns_init_fCombatAttackChanceCrippledMultipleMult {
// src: PC_PDB_2019 0x1429f0750: fCombatAttackChanceCrippledMultipleMult. One definition, two functions: its dynamic initializer 0x1429f0750 and its atexit
// destructor 0x142b7d790.
SettingT<GameSettingCollection> fCombatAttackChanceCrippledMultipleMult("fCombatAttackChanceCrippledMultipleMult", 0.125f);
}   // namespace ns_init_fCombatAttackChanceCrippledMultipleMult

// @f4 0x1429f07c0
namespace ns_init_fCombatAttackChanceCrippledSingleMult {
// src: PC_PDB_2019 0x1429f07c0: fCombatAttackChanceCrippledSingleMult. One definition, two functions: its dynamic initializer 0x1429f07c0 and its atexit
// destructor 0x142b7d7d0.
SettingT<GameSettingCollection> fCombatAttackChanceCrippledSingleMult("fCombatAttackChanceCrippledSingleMult", 0.25f);
}   // namespace ns_init_fCombatAttackChanceCrippledSingleMult

// @f4 0x1429f0830
namespace ns_init_fCombatAttackChanceLastAttackBonus {
// src: PC_PDB_2019 0x1429f0830: fCombatAttackChanceLastAttackBonus. One definition, two functions: its dynamic initializer 0x1429f0830 and its atexit
// destructor 0x142b7d810.
SettingT<GameSettingCollection> fCombatAttackChanceLastAttackBonus("fCombatAttackChanceLastAttackBonus", 1.5f);
}   // namespace ns_init_fCombatAttackChanceLastAttackBonus

// @f4 0x1429f08a0
namespace ns_init_fCombatAttackChanceLastAttackBonusTime {
// src: PC_PDB_2019 0x1429f08a0: fCombatAttackChanceLastAttackBonusTime. One definition, two functions: its dynamic initializer 0x1429f08a0 and its atexit
// destructor 0x142b7d850.
SettingT<GameSettingCollection> fCombatAttackChanceLastAttackBonusTime("fCombatAttackChanceLastAttackBonusTime", 5.0f);
}   // namespace ns_init_fCombatAttackChanceLastAttackBonusTime

// @f4 0x1429f0910
namespace ns_init_fCombatAttackChanceMax {
// src: PC_PDB_2019 0x1429f0910: fCombatAttackChanceMax. One definition, two functions: its dynamic initializer 0x1429f0910 and its atexit
// destructor 0x142b7d890.
SettingT<GameSettingCollection> fCombatAttackChanceMax("fCombatAttackChanceMax", 1.0f);
}   // namespace ns_init_fCombatAttackChanceMax

// @f4 0x1429f0980
namespace ns_init_fCombatAttackChanceMin {
// src: PC_PDB_2019 0x1429f0980: fCombatAttackChanceMin. One definition, two functions: its dynamic initializer 0x1429f0980 and its atexit
// destructor 0x142b7d8d0.
SettingT<GameSettingCollection> fCombatAttackChanceMin("fCombatAttackChanceMin", 0.025f);
}   // namespace ns_init_fCombatAttackChanceMin

// @f4 0x1429f09f0
namespace ns_init_fCombatAttackCheckTargetRangeDistance {
// src: PC_PDB_2019 0x1429f09f0: fCombatAttackCheckTargetRangeDistance. One definition, two functions: its dynamic initializer 0x1429f09f0 and its atexit
// destructor 0x142b7d910.
SettingT<GameSettingCollection> fCombatAttackCheckTargetRangeDistance("fCombatAttackCheckTargetRangeDistance", 512.0f);
}   // namespace ns_init_fCombatAttackCheckTargetRangeDistance

// @f4 0x1429f0a60
namespace ns_init_fCombatAttackDirectionalStrikeAngleMult {
// src: PC_PDB_2019 0x1429f0a60: fCombatAttackDirectionalStrikeAngleMult. One definition, two functions: its dynamic initializer 0x1429f0a60 and its atexit
// destructor 0x142b7d950.
SettingT<GameSettingCollection> fCombatAttackDirectionalStrikeAngleMult("fCombatAttackDirectionalStrikeAngleMult", 0.75f);
}   // namespace ns_init_fCombatAttackDirectionalStrikeAngleMult

// @f4 0x1429f0ad0
namespace ns_init_fCombatAttackMovingAttackDistance {
// src: PC_PDB_2019 0x1429f0ad0: fCombatAttackMovingAttackDistance. One definition, two functions: its dynamic initializer 0x1429f0ad0 and its atexit
// destructor 0x142b7d990.
SettingT<GameSettingCollection> fCombatAttackMovingAttackDistance("fCombatAttackMovingAttackDistance", 32.0f);
}   // namespace ns_init_fCombatAttackMovingAttackDistance

// @f4 0x1429f0b40
namespace ns_init_fCombatAttackMovingAttackReachMult {
// src: PC_PDB_2019 0x1429f0b40: fCombatAttackMovingAttackReachMult. One definition, two functions: its dynamic initializer 0x1429f0b40 and its atexit
// destructor 0x142b7d9d0.
SettingT<GameSettingCollection> fCombatAttackMovingAttackReachMult("fCombatAttackMovingAttackReachMult", 0.9f);
}   // namespace ns_init_fCombatAttackMovingAttackReachMult

// @f4 0x1429f0bb0
namespace ns_init_fCombatAttackMovingStrikeAngleMult {
// src: PC_PDB_2019 0x1429f0bb0: fCombatAttackMovingStrikeAngleMult. One definition, two functions: its dynamic initializer 0x1429f0bb0 and its atexit
// destructor 0x142b7da10.
SettingT<GameSettingCollection> fCombatAttackMovingStrikeAngleMult("fCombatAttackMovingStrikeAngleMult", 1.5f);
}   // namespace ns_init_fCombatAttackMovingStrikeAngleMult

// @f4 0x1429f0c20
namespace ns_init_fCombatAttackPlayerAnticipateMult {
// src: PC_PDB_2019 0x1429f0c20: fCombatAttackPlayerAnticipateMult. One definition, two functions: its dynamic initializer 0x1429f0c20 and its atexit
// destructor 0x142b7da50.
SettingT<GameSettingCollection> fCombatAttackPlayerAnticipateMult("fCombatAttackPlayerAnticipateMult", 0.5f);
}   // namespace ns_init_fCombatAttackPlayerAnticipateMult

// @f4 0x1429f0c90
namespace ns_init_fCombatAttackStationaryAttackDistance {
// src: PC_PDB_2019 0x1429f0c90: fCombatAttackStationaryAttackDistance. One definition, two functions: its dynamic initializer 0x1429f0c90 and its atexit
// destructor 0x142b7da90.
SettingT<GameSettingCollection> fCombatAttackStationaryAttackDistance("fCombatAttackStationaryAttackDistance", 5.0f);
}   // namespace ns_init_fCombatAttackStationaryAttackDistance

// @f4 0x1429f0d00
namespace ns_init_fCombatAttackStrikeAngleMult {
// src: PC_PDB_2019 0x1429f0d00: fCombatAttackStrikeAngleMult. One definition, two functions: its dynamic initializer 0x1429f0d00 and its atexit
// destructor 0x142b7dad0.
SettingT<GameSettingCollection> fCombatAttackStrikeAngleMult("fCombatAttackStrikeAngleMult", 0.67f);
}   // namespace ns_init_fCombatAttackStrikeAngleMult

// @f4 0x1429f0d70
namespace ns_init_fCombatAttackWhenIncapacitatedTimeLimit {
// src: PC_PDB_2019 0x1429f0d70: fCombatAttackWhenIncapacitatedTimeLimit. One definition, two functions: its dynamic initializer 0x1429f0d70 and its atexit
// destructor 0x142b7db10.
SettingT<GameSettingCollection> fCombatAttackWhenIncapacitatedTimeLimit("fCombatAttackWhenIncapacitatedTimeLimit", 1.0f);
}   // namespace ns_init_fCombatAttackWhenIncapacitatedTimeLimit

// @f4 0x1429f0de0
namespace ns_init_fCombatAvoidThreatAccelerationMult {
// src: PC_PDB_2019 0x1429f0de0: fCombatAvoidThreatAccelerationMult. One definition, two functions: its dynamic initializer 0x1429f0de0 and its atexit
// destructor 0x142b7db50.
SettingT<GameSettingCollection> fCombatAvoidThreatAccelerationMult("fCombatAvoidThreatAccelerationMult", 5.0f);
}   // namespace ns_init_fCombatAvoidThreatAccelerationMult

// @f4 0x1429f0e50
namespace ns_init_fCombatAvoidThreatCalculateThreatScoreTime {
// src: PC_PDB_2019 0x1429f0e50: fCombatAvoidThreatCalculateThreatScoreTime. One definition, two functions: its dynamic initializer 0x1429f0e50 and its atexit
// destructor 0x142b7db90.
SettingT<GameSettingCollection> fCombatAvoidThreatCalculateThreatScoreTime("fCombatAvoidThreatCalculateThreatScoreTime", 2.0f);
}   // namespace ns_init_fCombatAvoidThreatCalculateThreatScoreTime

// @f4 0x1429f0ec0
namespace ns_init_fCombatAvoidThreatChanceMax {
// src: PC_PDB_2019 0x1429f0ec0: fCombatAvoidThreatChanceMax. One definition, two functions: its dynamic initializer 0x1429f0ec0 and its atexit
// destructor 0x142b7dbd0.
SettingT<GameSettingCollection> fCombatAvoidThreatChanceMax("fCombatAvoidThreatChanceMax", 1.0f);
}   // namespace ns_init_fCombatAvoidThreatChanceMax

// @f4 0x1429f0f30
namespace ns_init_fCombatAvoidThreatChanceMin {
// src: PC_PDB_2019 0x1429f0f30: fCombatAvoidThreatChanceMin. One definition, two functions: its dynamic initializer 0x1429f0f30 and its atexit
// destructor 0x142b7dc10.
SettingT<GameSettingCollection> fCombatAvoidThreatChanceMin("fCombatAvoidThreatChanceMin", 0.0f);
}   // namespace ns_init_fCombatAvoidThreatChanceMin

// @f4 0x1429f0fa0
namespace ns_init_fCombatAvoidThreatCheckThreatInitialTime {
// src: PC_PDB_2019 0x1429f0fa0: fCombatAvoidThreatCheckThreatInitialTime. One definition, two functions: its dynamic initializer 0x1429f0fa0 and its atexit
// destructor 0x142b7dc50.
SettingT<GameSettingCollection> fCombatAvoidThreatCheckThreatInitialTime("fCombatAvoidThreatCheckThreatInitialTime", 1.0f);
}   // namespace ns_init_fCombatAvoidThreatCheckThreatInitialTime

// @f4 0x1429f1010
namespace ns_init_fCombatAvoidThreatCheckThreatTime {
// src: PC_PDB_2019 0x1429f1010: fCombatAvoidThreatCheckThreatTime. One definition, two functions: its dynamic initializer 0x1429f1010 and its atexit
// destructor 0x142b7dc90.
SettingT<GameSettingCollection> fCombatAvoidThreatCheckThreatTime("fCombatAvoidThreatCheckThreatTime", 0.25f);
}   // namespace ns_init_fCombatAvoidThreatCheckThreatTime

// @f4 0x1429f1080
namespace ns_init_fCombatAvoidThreatCoverHideWaitTime {
// src: PC_PDB_2019 0x1429f1080: fCombatAvoidThreatCoverHideWaitTime. One definition, two functions: its dynamic initializer 0x1429f1080 and its atexit
// destructor 0x142b7dcd0.
SettingT<GameSettingCollection> fCombatAvoidThreatCoverHideWaitTime("fCombatAvoidThreatCoverHideWaitTime", 2.0f);
}   // namespace ns_init_fCombatAvoidThreatCoverHideWaitTime

// @f4 0x1429f10f0
namespace ns_init_fCombatAvoidThreatCoverWaitTime {
// src: PC_PDB_2019 0x1429f10f0: fCombatAvoidThreatCoverWaitTime. One definition, two functions: its dynamic initializer 0x1429f10f0 and its atexit
// destructor 0x142b7dd10.
SettingT<GameSettingCollection> fCombatAvoidThreatCoverWaitTime("fCombatAvoidThreatCoverWaitTime", 1.0f);
}   // namespace ns_init_fCombatAvoidThreatCoverWaitTime

// @f4 0x1429f1160
namespace ns_init_fCombatAvoidThreatDecelerationMult {
// src: PC_PDB_2019 0x1429f1160: fCombatAvoidThreatDecelerationMult. One definition, two functions: its dynamic initializer 0x1429f1160 and its atexit
// destructor 0x142b7dd50.
SettingT<GameSettingCollection> fCombatAvoidThreatDecelerationMult("fCombatAvoidThreatDecelerationMult", 5.0f);
}   // namespace ns_init_fCombatAvoidThreatDecelerationMult

// @f4 0x1429f11d0
namespace ns_init_fCombatAvoidThreatGlanceTime {
// src: PC_PDB_2019 0x1429f11d0: fCombatAvoidThreatGlanceTime. One definition, two functions: its dynamic initializer 0x1429f11d0 and its atexit
// destructor 0x142b7dd90.
SettingT<GameSettingCollection> fCombatAvoidThreatGlanceTime("fCombatAvoidThreatGlanceTime", 0.5f);
}   // namespace ns_init_fCombatAvoidThreatGlanceTime

// @f4 0x1429f1240
namespace ns_init_fCombatAvoidThreatPathingAnticipateTime {
// src: PC_PDB_2019 0x1429f1240: fCombatAvoidThreatPathingAnticipateTime. One definition, two functions: its dynamic initializer 0x1429f1240 and its atexit
// destructor 0x142b7ddd0.
SettingT<GameSettingCollection> fCombatAvoidThreatPathingAnticipateTime("fCombatAvoidThreatPathingAnticipateTime", 2.5f);
}   // namespace ns_init_fCombatAvoidThreatPathingAnticipateTime

// @f4 0x1429f12b0
namespace ns_init_fCombatAvoidThreatPathingTargetDistance {
// src: PC_PDB_2019 0x1429f12b0: fCombatAvoidThreatPathingTargetDistance. One definition, two functions: its dynamic initializer 0x1429f12b0 and its atexit
// destructor 0x142b7de10.
SettingT<GameSettingCollection> fCombatAvoidThreatPathingTargetDistance("fCombatAvoidThreatPathingTargetDistance", 256.0f);
}   // namespace ns_init_fCombatAvoidThreatPathingTargetDistance

// @f4 0x1429f1320
namespace ns_init_fCombatAvoidThreatSearchDistance {
// src: PC_PDB_2019 0x1429f1320: fCombatAvoidThreatSearchDistance. One definition, two functions: its dynamic initializer 0x1429f1320 and its atexit
// destructor 0x142b7de50.
SettingT<GameSettingCollection> fCombatAvoidThreatSearchDistance("fCombatAvoidThreatSearchDistance", 1536.0f);
}   // namespace ns_init_fCombatAvoidThreatSearchDistance

// @f4 0x1429f1390
namespace ns_init_fCombatAvoidThreatSprintChance {
// src: PC_PDB_2019 0x1429f1390: fCombatAvoidThreatSprintChance. One definition, two functions: its dynamic initializer 0x1429f1390 and its atexit
// destructor 0x142b7de90.
SettingT<GameSettingCollection> fCombatAvoidThreatSprintChance("fCombatAvoidThreatSprintChance", 0.75f);
}   // namespace ns_init_fCombatAvoidThreatSprintChance

// @f4 0x1429f1400
namespace ns_init_fCombatAvoidThreatSprintHealthPercentage {
// src: PC_PDB_2019 0x1429f1400: fCombatAvoidThreatSprintHealthPercentage. One definition, two functions: its dynamic initializer 0x1429f1400 and its atexit
// destructor 0x142b7ded0.
SettingT<GameSettingCollection> fCombatAvoidThreatSprintHealthPercentage("fCombatAvoidThreatSprintHealthPercentage", 1.0f);
}   // namespace ns_init_fCombatAvoidThreatSprintHealthPercentage

// @f4 0x1429f1470
namespace ns_init_fCombatAvoidThreatSprintMinDistance {
// src: PC_PDB_2019 0x1429f1470: fCombatAvoidThreatSprintMinDistance. One definition, two functions: its dynamic initializer 0x1429f1470 and its atexit
// destructor 0x142b7df10.
SettingT<GameSettingCollection> fCombatAvoidThreatSprintMinDistance("fCombatAvoidThreatSprintMinDistance", 384.0f);
}   // namespace ns_init_fCombatAvoidThreatSprintMinDistance

// @f4 0x1429f14e0
namespace ns_init_fCombatAvoidThreatSprintStopDistance {
// src: PC_PDB_2019 0x1429f14e0: fCombatAvoidThreatSprintStopDistance. One definition, two functions: its dynamic initializer 0x1429f14e0 and its atexit
// destructor 0x142b7df50.
SettingT<GameSettingCollection> fCombatAvoidThreatSprintStopDistance("fCombatAvoidThreatSprintStopDistance", 256.0f);
}   // namespace ns_init_fCombatAvoidThreatSprintStopDistance

// @f4 0x1429f1550
namespace ns_init_fCombatAvoidThreatStraightPathBufferDistance {
// src: PC_PDB_2019 0x1429f1550: fCombatAvoidThreatStraightPathBufferDistance. One definition, two functions: its dynamic initializer 0x1429f1550 and its atexit
// destructor 0x142b7df90.
SettingT<GameSettingCollection> fCombatAvoidThreatStraightPathBufferDistance("fCombatAvoidThreatStraightPathBufferDistance", 128.0f);
}   // namespace ns_init_fCombatAvoidThreatStraightPathBufferDistance

// @f4 0x1429f15c0
namespace ns_init_fCombatAvoidThreatStraightPathMinimumDistance {
// src: PC_PDB_2019 0x1429f15c0: fCombatAvoidThreatStraightPathMinimumDistance. One definition, two functions: its dynamic initializer 0x1429f15c0 and its atexit
// destructor 0x142b7dfd0.
SettingT<GameSettingCollection> fCombatAvoidThreatStraightPathMinimumDistance("fCombatAvoidThreatStraightPathMinimumDistance", 32.0f);
}   // namespace ns_init_fCombatAvoidThreatStraightPathMinimumDistance

// @f4 0x1429f1630
namespace ns_init_fCombatAvoidThreatThreatScorePercentage {
// src: PC_PDB_2019 0x1429f1630: fCombatAvoidThreatThreatScorePercentage. One definition, two functions: its dynamic initializer 0x1429f1630 and its atexit
// destructor 0x142b7e010.
SettingT<GameSettingCollection> fCombatAvoidThreatThreatScorePercentage("fCombatAvoidThreatThreatScorePercentage", 0.5f);
}   // namespace ns_init_fCombatAvoidThreatThreatScorePercentage

// @f4 0x1429f16a0
namespace ns_init_fCombatAvoidThreatWaitTime {
// src: PC_PDB_2019 0x1429f16a0: fCombatAvoidThreatWaitTime. One definition, two functions: its dynamic initializer 0x1429f16a0 and its atexit
// destructor 0x142b7e050.
SettingT<GameSettingCollection> fCombatAvoidThreatWaitTime("fCombatAvoidThreatWaitTime", 1.0f);
}   // namespace ns_init_fCombatAvoidThreatWaitTime

// @f4 0x1429f1710
namespace ns_init_fCombatBackoffChance {
// src: PC_PDB_2019 0x1429f1710: fCombatBackoffChance. One definition, two functions: its dynamic initializer 0x1429f1710 and its atexit
// destructor 0x142b7e090.
SettingT<GameSettingCollection> fCombatBackoffChance("fCombatBackoffChance", 0.25f);
}   // namespace ns_init_fCombatBackoffChance

// @f4 0x1429f1780
namespace ns_init_fCombatBackoffMinDistanceMult {
// src: PC_PDB_2019 0x1429f1780: fCombatBackoffMinDistanceMult. One definition, two functions: its dynamic initializer 0x1429f1780 and its atexit
// destructor 0x142b7e0d0.
SettingT<GameSettingCollection> fCombatBackoffMinDistanceMult("fCombatBackoffMinDistanceMult", 0.75f);
}   // namespace ns_init_fCombatBackoffMinDistanceMult

// @f4 0x1429f17f0
namespace ns_init_fCombatBashChanceMax {
// src: PC_PDB_2019 0x1429f17f0: fCombatBashChanceMax. One definition, two functions: its dynamic initializer 0x1429f17f0 and its atexit
// destructor 0x142b7e110.
SettingT<GameSettingCollection> fCombatBashChanceMax("fCombatBashChanceMax", 0.2f);
}   // namespace ns_init_fCombatBashChanceMax

// @f4 0x1429f1860
namespace ns_init_fCombatBashChanceMin {
// src: PC_PDB_2019 0x1429f1860: fCombatBashChanceMin. One definition, two functions: its dynamic initializer 0x1429f1860 and its atexit
// destructor 0x142b7e150.
SettingT<GameSettingCollection> fCombatBashChanceMin("fCombatBashChanceMin", 0.025f);
}   // namespace ns_init_fCombatBashChanceMin

// @f4 0x1429f18d0
namespace ns_init_fCombatBashTargetBlockingMult {
// src: PC_PDB_2019 0x1429f18d0: fCombatBashTargetBlockingMult. One definition, two functions: its dynamic initializer 0x1429f18d0 and its atexit
// destructor 0x142b7e190.
SettingT<GameSettingCollection> fCombatBashTargetBlockingMult("fCombatBashTargetBlockingMult", 0.0f);
}   // namespace ns_init_fCombatBashTargetBlockingMult

// @f4 0x1429f1940
namespace ns_init_fCombatBlockAttackChanceMax {
// src: PC_PDB_2019 0x1429f1940: fCombatBlockAttackChanceMax. One definition, two functions: its dynamic initializer 0x1429f1940 and its atexit
// destructor 0x142b7e1d0.
SettingT<GameSettingCollection> fCombatBlockAttackChanceMax("fCombatBlockAttackChanceMax", 1.0f);
}   // namespace ns_init_fCombatBlockAttackChanceMax

// @f4 0x1429f19b0
namespace ns_init_fCombatBlockAttackChanceMin {
// src: PC_PDB_2019 0x1429f19b0: fCombatBlockAttackChanceMin. One definition, two functions: its dynamic initializer 0x1429f19b0 and its atexit
// destructor 0x142b7e210.
SettingT<GameSettingCollection> fCombatBlockAttackChanceMin("fCombatBlockAttackChanceMin", 0.0f);
}   // namespace ns_init_fCombatBlockAttackChanceMin

// @f4 0x1429f1a20
namespace ns_init_fCombatBlockChanceMax {
// src: PC_PDB_2019 0x1429f1a20: fCombatBlockChanceMax. One definition, two functions: its dynamic initializer 0x1429f1a20 and its atexit
// destructor 0x142b7e250.
SettingT<GameSettingCollection> fCombatBlockChanceMax("fCombatBlockChanceMax", 0.0f);
}   // namespace ns_init_fCombatBlockChanceMax

// @f4 0x1429f1a90
namespace ns_init_fCombatBlockChanceMin {
// src: PC_PDB_2019 0x1429f1a90: fCombatBlockChanceMin. One definition, two functions: its dynamic initializer 0x1429f1a90 and its atexit
// destructor 0x142b7e290.
SettingT<GameSettingCollection> fCombatBlockChanceMin("fCombatBlockChanceMin", 0.0f);
}   // namespace ns_init_fCombatBlockChanceMin

// @f4 0x1429f1b00
namespace ns_init_fCombatBlockChanceWeaponMult {
// src: PC_PDB_2019 0x1429f1b00: fCombatBlockChanceWeaponMult. One definition, two functions: its dynamic initializer 0x1429f1b00 and its atexit
// destructor 0x142b7e2d0.
SettingT<GameSettingCollection> fCombatBlockChanceWeaponMult("fCombatBlockChanceWeaponMult", 0.25f);
}   // namespace ns_init_fCombatBlockChanceWeaponMult

// @f4 0x1429f1b70
namespace ns_init_fCombatBlockMaxTargetRetreatVelocity {
// src: PC_PDB_2019 0x1429f1b70: fCombatBlockMaxTargetRetreatVelocity. One definition, two functions: its dynamic initializer 0x1429f1b70 and its atexit
// destructor 0x142b7e310.
SettingT<GameSettingCollection> fCombatBlockMaxTargetRetreatVelocity("fCombatBlockMaxTargetRetreatVelocity", 128.0f);
}   // namespace ns_init_fCombatBlockMaxTargetRetreatVelocity

// @f4 0x1429f1be0
namespace ns_init_fCombatBlockStartDistanceMax {
// src: PC_PDB_2019 0x1429f1be0: fCombatBlockStartDistanceMax. One definition, two functions: its dynamic initializer 0x1429f1be0 and its atexit
// destructor 0x142b7e350.
SettingT<GameSettingCollection> fCombatBlockStartDistanceMax("fCombatBlockStartDistanceMax", 192.0f);
}   // namespace ns_init_fCombatBlockStartDistanceMax

// @f4 0x1429f1c50
namespace ns_init_fCombatBlockStartDistanceMin {
// src: PC_PDB_2019 0x1429f1c50: fCombatBlockStartDistanceMin. One definition, two functions: its dynamic initializer 0x1429f1c50 and its atexit
// destructor 0x142b7e390.
SettingT<GameSettingCollection> fCombatBlockStartDistanceMin("fCombatBlockStartDistanceMin", 32.0f);
}   // namespace ns_init_fCombatBlockStartDistanceMin

// @f4 0x1429f1cc0
namespace ns_init_fCombatBlockStopDistanceMax {
// src: PC_PDB_2019 0x1429f1cc0: fCombatBlockStopDistanceMax. One definition, two functions: its dynamic initializer 0x1429f1cc0 and its atexit
// destructor 0x142b7e3d0.
SettingT<GameSettingCollection> fCombatBlockStopDistanceMax("fCombatBlockStopDistanceMax", 384.0f);
}   // namespace ns_init_fCombatBlockStopDistanceMax

// @f4 0x1429f1d30
namespace ns_init_fCombatBlockStopDistanceMin {
// src: PC_PDB_2019 0x1429f1d30: fCombatBlockStopDistanceMin. One definition, two functions: its dynamic initializer 0x1429f1d30 and its atexit
// destructor 0x142b7e410.
SettingT<GameSettingCollection> fCombatBlockStopDistanceMin("fCombatBlockStopDistanceMin", 128.0f);
}   // namespace ns_init_fCombatBlockStopDistanceMin

// @f4 0x1429f1da0
namespace ns_init_fCombatBlockStrikeAngleMult {
// src: PC_PDB_2019 0x1429f1da0: fCombatBlockStrikeAngleMult. One definition, two functions: its dynamic initializer 0x1429f1da0 and its atexit
// destructor 0x142b7e450.
SettingT<GameSettingCollection> fCombatBlockStrikeAngleMult("fCombatBlockStrikeAngleMult", 0.9f);
}   // namespace ns_init_fCombatBlockStrikeAngleMult

// @f4 0x1429f1e10
namespace ns_init_fCombatBlockThreatChanceMax {
// src: PC_PDB_2019 0x1429f1e10: fCombatBlockThreatChanceMax. One definition, two functions: its dynamic initializer 0x1429f1e10 and its atexit
// destructor 0x142b7e490.
SettingT<GameSettingCollection> fCombatBlockThreatChanceMax("fCombatBlockThreatChanceMax", 1.0f);
}   // namespace ns_init_fCombatBlockThreatChanceMax

// @f4 0x1429f1e80
namespace ns_init_fCombatBlockThreatChanceMin {
// src: PC_PDB_2019 0x1429f1e80: fCombatBlockThreatChanceMin. One definition, two functions: its dynamic initializer 0x1429f1e80 and its atexit
// destructor 0x142b7e4d0.
SettingT<GameSettingCollection> fCombatBlockThreatChanceMin("fCombatBlockThreatChanceMin", 0.0f);
}   // namespace ns_init_fCombatBlockThreatChanceMin

// @f4 0x1429f1ef0
namespace ns_init_fCombatBlockThreatCooldownTimeMax {
// src: PC_PDB_2019 0x1429f1ef0: fCombatBlockThreatCooldownTimeMax. One definition, two functions: its dynamic initializer 0x1429f1ef0 and its atexit
// destructor 0x142b7e510.
SettingT<GameSettingCollection> fCombatBlockThreatCooldownTimeMax("fCombatBlockThreatCooldownTimeMax", 4.0f);
}   // namespace ns_init_fCombatBlockThreatCooldownTimeMax

// @f4 0x1429f1f60
namespace ns_init_fCombatBlockThreatCooldownTimeMin {
// src: PC_PDB_2019 0x1429f1f60: fCombatBlockThreatCooldownTimeMin. One definition, two functions: its dynamic initializer 0x1429f1f60 and its atexit
// destructor 0x142b7e550.
SettingT<GameSettingCollection> fCombatBlockThreatCooldownTimeMin("fCombatBlockThreatCooldownTimeMin", 2.0f);
}   // namespace ns_init_fCombatBlockThreatCooldownTimeMin

// @f4 0x1429f1fd0
namespace ns_init_fCombatBlockThreatUpdateTime {
// src: PC_PDB_2019 0x1429f1fd0: fCombatBlockThreatUpdateTime. One definition, two functions: its dynamic initializer 0x1429f1fd0 and its atexit
// destructor 0x142b7e590.
SettingT<GameSettingCollection> fCombatBlockThreatUpdateTime("fCombatBlockThreatUpdateTime", 0.5f);
}   // namespace ns_init_fCombatBlockThreatUpdateTime

// @f4 0x1429f2040
namespace ns_init_fCombatBlockTimeMax {
// src: PC_PDB_2019 0x1429f2040: fCombatBlockTimeMax. One definition, two functions: its dynamic initializer 0x1429f2040 and its atexit
// destructor 0x142b7e5d0.
SettingT<GameSettingCollection> fCombatBlockTimeMax("fCombatBlockTimeMax", 16.0f);
}   // namespace ns_init_fCombatBlockTimeMax

// @f4 0x1429f20b0
namespace ns_init_fCombatBlockTimeMid {
// src: PC_PDB_2019 0x1429f20b0: fCombatBlockTimeMid. One definition, two functions: its dynamic initializer 0x1429f20b0 and its atexit
// destructor 0x142b7e610.
SettingT<GameSettingCollection> fCombatBlockTimeMid("fCombatBlockTimeMid", 8.0f);
}   // namespace ns_init_fCombatBlockTimeMid

// @f4 0x1429f2120
namespace ns_init_fCombatBlockTimeMin {
// src: PC_PDB_2019 0x1429f2120: fCombatBlockTimeMin. One definition, two functions: its dynamic initializer 0x1429f2120 and its atexit
// destructor 0x142b7e650.
SettingT<GameSettingCollection> fCombatBlockTimeMin("fCombatBlockTimeMin", 4.0f);
}   // namespace ns_init_fCombatBlockTimeMin

// @f4 0x1429f2190
namespace ns_init_fCombatBlockWhenIncapacitatedTimeLimit {
// src: PC_PDB_2019 0x1429f2190: fCombatBlockWhenIncapacitatedTimeLimit. One definition, two functions: its dynamic initializer 0x1429f2190 and its atexit
// destructor 0x142b7e690.
SettingT<GameSettingCollection> fCombatBlockWhenIncapacitatedTimeLimit("fCombatBlockWhenIncapacitatedTimeLimit", 1.0f);
}   // namespace ns_init_fCombatBlockWhenIncapacitatedTimeLimit

// @f4 0x1429f2200
namespace ns_init_fCombatCastConcentrationOffensiveMagicCastTimeMax {
// src: PC_PDB_2019 0x1429f2200: fCombatCastConcentrationOffensiveMagicCastTimeMax. One definition, two functions: its dynamic initializer 0x1429f2200 and its atexit
// destructor 0x142b7e6d0.
SettingT<GameSettingCollection> fCombatCastConcentrationOffensiveMagicCastTimeMax("fCombatCastConcentrationOffensiveMagicCastTimeMax", 10.0f);
}   // namespace ns_init_fCombatCastConcentrationOffensiveMagicCastTimeMax

// @f4 0x1429f2270
namespace ns_init_fCombatCastConcentrationOffensiveMagicCastTimeMin {
// src: PC_PDB_2019 0x1429f2270: fCombatCastConcentrationOffensiveMagicCastTimeMin. One definition, two functions: its dynamic initializer 0x1429f2270 and its atexit
// destructor 0x142b7e710.
SettingT<GameSettingCollection> fCombatCastConcentrationOffensiveMagicCastTimeMin("fCombatCastConcentrationOffensiveMagicCastTimeMin", 4.0f);
}   // namespace ns_init_fCombatCastConcentrationOffensiveMagicCastTimeMin

// @f4 0x1429f22e0
namespace ns_init_fCombatCastConcentrationOffensiveMagicChanceMax {
// src: PC_PDB_2019 0x1429f22e0: fCombatCastConcentrationOffensiveMagicChanceMax. One definition, two functions: its dynamic initializer 0x1429f22e0 and its atexit
// destructor 0x142b7e750.
SettingT<GameSettingCollection> fCombatCastConcentrationOffensiveMagicChanceMax("fCombatCastConcentrationOffensiveMagicChanceMax", 1.0f);
}   // namespace ns_init_fCombatCastConcentrationOffensiveMagicChanceMax

// @f4 0x1429f2350
namespace ns_init_fCombatCastConcentrationOffensiveMagicChanceMin {
// src: PC_PDB_2019 0x1429f2350: fCombatCastConcentrationOffensiveMagicChanceMin. One definition, two functions: its dynamic initializer 0x1429f2350 and its atexit
// destructor 0x142b7e790.
SettingT<GameSettingCollection> fCombatCastConcentrationOffensiveMagicChanceMin("fCombatCastConcentrationOffensiveMagicChanceMin", 0.25f);
}   // namespace ns_init_fCombatCastConcentrationOffensiveMagicChanceMin

// @f4 0x1429f23c0
namespace ns_init_fCombatCastConcentrationOffensiveMagicWaitTimeMax {
// src: PC_PDB_2019 0x1429f23c0: fCombatCastConcentrationOffensiveMagicWaitTimeMax. One definition, two functions: its dynamic initializer 0x1429f23c0 and its atexit
// destructor 0x142b7e7d0.
SettingT<GameSettingCollection> fCombatCastConcentrationOffensiveMagicWaitTimeMax("fCombatCastConcentrationOffensiveMagicWaitTimeMax", 2.5f);
}   // namespace ns_init_fCombatCastConcentrationOffensiveMagicWaitTimeMax

// @f4 0x1429f2430
namespace ns_init_fCombatCastConcentrationOffensiveMagicWaitTimeMin {
// src: PC_PDB_2019 0x1429f2430: fCombatCastConcentrationOffensiveMagicWaitTimeMin. One definition, two functions: its dynamic initializer 0x1429f2430 and its atexit
// destructor 0x142b7e810.
SettingT<GameSettingCollection> fCombatCastConcentrationOffensiveMagicWaitTimeMin("fCombatCastConcentrationOffensiveMagicWaitTimeMin", 0.5f);
}   // namespace ns_init_fCombatCastConcentrationOffensiveMagicWaitTimeMin

// @f4 0x1429f24a0
namespace ns_init_fCombatCastImmediateOffensiveMagicChanceMax {
// src: PC_PDB_2019 0x1429f24a0: fCombatCastImmediateOffensiveMagicChanceMax. One definition, two functions: its dynamic initializer 0x1429f24a0 and its atexit
// destructor 0x142b7e850.
SettingT<GameSettingCollection> fCombatCastImmediateOffensiveMagicChanceMax("fCombatCastImmediateOffensiveMagicChanceMax", 0.75f);
}   // namespace ns_init_fCombatCastImmediateOffensiveMagicChanceMax

// @f4 0x1429f2510
namespace ns_init_fCombatCastImmediateOffensiveMagicChanceMin {
// src: PC_PDB_2019 0x1429f2510: fCombatCastImmediateOffensiveMagicChanceMin. One definition, two functions: its dynamic initializer 0x1429f2510 and its atexit
// destructor 0x142b7e890.
SettingT<GameSettingCollection> fCombatCastImmediateOffensiveMagicChanceMin("fCombatCastImmediateOffensiveMagicChanceMin", 0.05f);
}   // namespace ns_init_fCombatCastImmediateOffensiveMagicChanceMin

// @f4 0x1429f2580
namespace ns_init_fCombatCastImmediateOffensiveMagicHoldTimeAbsoluteMin {
// src: PC_PDB_2019 0x1429f2580: fCombatCastImmediateOffensiveMagicHoldTimeAbsoluteMin. One definition, two functions: its dynamic initializer 0x1429f2580 and its atexit
// destructor 0x142b7e8d0.
SettingT<GameSettingCollection> fCombatCastImmediateOffensiveMagicHoldTimeAbsoluteMin("fCombatCastImmediateOffensiveMagicHoldTimeAbsoluteMin", 0.1f);
}   // namespace ns_init_fCombatCastImmediateOffensiveMagicHoldTimeAbsoluteMin

// @f4 0x1429f25f0
namespace ns_init_fCombatCastImmediateOffensiveMagicHoldTimeMax {
// src: PC_PDB_2019 0x1429f25f0: fCombatCastImmediateOffensiveMagicHoldTimeMax. One definition, two functions: its dynamic initializer 0x1429f25f0 and its atexit
// destructor 0x142b7e910.
SettingT<GameSettingCollection> fCombatCastImmediateOffensiveMagicHoldTimeMax("fCombatCastImmediateOffensiveMagicHoldTimeMax", 1.5f);
}   // namespace ns_init_fCombatCastImmediateOffensiveMagicHoldTimeMax

// @f4 0x1429f2660
namespace ns_init_fCombatCastImmediateOffensiveMagicHoldTimeMin {
// src: PC_PDB_2019 0x1429f2660: fCombatCastImmediateOffensiveMagicHoldTimeMin. One definition, two functions: its dynamic initializer 0x1429f2660 and its atexit
// destructor 0x142b7e950.
SettingT<GameSettingCollection> fCombatCastImmediateOffensiveMagicHoldTimeMin("fCombatCastImmediateOffensiveMagicHoldTimeMin", 0.5f);
}   // namespace ns_init_fCombatCastImmediateOffensiveMagicHoldTimeMin

// @f4 0x1429f26d0
namespace ns_init_fCombatCastImmediateOffensiveMagicHoldTimeMinDistance {
// src: PC_PDB_2019 0x1429f26d0: fCombatCastImmediateOffensiveMagicHoldTimeMinDistance. One definition, two functions: its dynamic initializer 0x1429f26d0 and its atexit
// destructor 0x142b7e990.
SettingT<GameSettingCollection> fCombatCastImmediateOffensiveMagicHoldTimeMinDistance("fCombatCastImmediateOffensiveMagicHoldTimeMinDistance", 256.0f);
}   // namespace ns_init_fCombatCastImmediateOffensiveMagicHoldTimeMinDistance

// @f4 0x1429f2740
namespace ns_init_fCombatChangeProcessFaceTargetDistance {
// src: PC_PDB_2019 0x1429f2740: fCombatChangeProcessFaceTargetDistance. One definition, two functions: its dynamic initializer 0x1429f2740 and its atexit
// destructor 0x142b7e9d0.
SettingT<GameSettingCollection> fCombatChangeProcessFaceTargetDistance("fCombatChangeProcessFaceTargetDistance", 256.0f);
}   // namespace ns_init_fCombatChangeProcessFaceTargetDistance

// @f4 0x1429f27b0
namespace ns_init_fCombatChargeAttackInitialUpdateTime {
// src: PC_PDB_2019 0x1429f27b0: fCombatChargeAttackInitialUpdateTime. One definition, two functions: its dynamic initializer 0x1429f27b0 and its atexit
// destructor 0x142b7ea10.
SettingT<GameSettingCollection> fCombatChargeAttackInitialUpdateTime("fCombatChargeAttackInitialUpdateTime", 0.5f);
}   // namespace ns_init_fCombatChargeAttackInitialUpdateTime

// @f4 0x1429f2820
namespace ns_init_fCombatChargeAttackMinDistance {
// src: PC_PDB_2019 0x1429f2820: fCombatChargeAttackMinDistance. One definition, two functions: its dynamic initializer 0x1429f2820 and its atexit
// destructor 0x142b7ea50.
SettingT<GameSettingCollection> fCombatChargeAttackMinDistance("fCombatChargeAttackMinDistance", 192.0f);
}   // namespace ns_init_fCombatChargeAttackMinDistance

// @f4 0x1429f2890
namespace ns_init_fCombatChargeAttackUpdateTime {
// src: PC_PDB_2019 0x1429f2890: fCombatChargeAttackUpdateTime. One definition, two functions: its dynamic initializer 0x1429f2890 and its atexit
// destructor 0x142b7ea90.
SettingT<GameSettingCollection> fCombatChargeAttackUpdateTime("fCombatChargeAttackUpdateTime", 0.1f);
}   // namespace ns_init_fCombatChargeAttackUpdateTime

// @f4 0x1429f2900
namespace ns_init_fCombatChargingAOEAttackCloseEnoughRatio {
// src: PC_PDB_2019 0x1429f2900: fCombatChargingAOEAttackCloseEnoughRatio. One definition, two functions: its dynamic initializer 0x1429f2900 and its atexit
// destructor 0x142b7ead0.
SettingT<GameSettingCollection> fCombatChargingAOEAttackCloseEnoughRatio("fCombatChargingAOEAttackCloseEnoughRatio", 0.75f);
}   // namespace ns_init_fCombatChargingAOEAttackCloseEnoughRatio

// @f4 0x1429f2970
namespace ns_init_fCombatChargingAOEAttackRange {
// src: PC_PDB_2019 0x1429f2970: fCombatChargingAOEAttackRange. One definition, two functions: its dynamic initializer 0x1429f2970 and its atexit
// destructor 0x142b7eb10.
SettingT<GameSettingCollection> fCombatChargingAOEAttackRange("fCombatChargingAOEAttackRange", 300.0f);
}   // namespace ns_init_fCombatChargingAOEAttackRange

// @f4 0x1429f29e0
namespace ns_init_fCombatChargingAOEAttackRechargeTime {
// src: PC_PDB_2019 0x1429f29e0: fCombatChargingAOEAttackRechargeTime. One definition, two functions: its dynamic initializer 0x1429f29e0 and its atexit
// destructor 0x142b7eb50.
SettingT<GameSettingCollection> fCombatChargingAOEAttackRechargeTime("fCombatChargingAOEAttackRechargeTime", 20.0f);
}   // namespace ns_init_fCombatChargingAOEAttackRechargeTime

// @f4 0x1429f2a50
namespace ns_init_fCombatChargingAOEAttackZRange {
// src: PC_PDB_2019 0x1429f2a50: fCombatChargingAOEAttackZRange. One definition, two functions: its dynamic initializer 0x1429f2a50 and its atexit
// destructor 0x142b7eb90.
SettingT<GameSettingCollection> fCombatChargingAOEAttackZRange("fCombatChargingAOEAttackZRange", 100.0f);
}   // namespace ns_init_fCombatChargingAOEAttackZRange

// @f4 0x1429f2ac0
namespace ns_init_fCombatChargingAllowDisengageDelay {
// src: PC_PDB_2019 0x1429f2ac0: fCombatChargingAllowDisengageDelay. One definition, two functions: its dynamic initializer 0x1429f2ac0 and its atexit
// destructor 0x142b7ebd0.
SettingT<GameSettingCollection> fCombatChargingAllowDisengageDelay("fCombatChargingAllowDisengageDelay", 5.0f);
}   // namespace ns_init_fCombatChargingAllowDisengageDelay

// @f4 0x1429f2b30
namespace ns_init_fCombatChargingAngleOffset {
// src: PC_PDB_2019 0x1429f2b30: fCombatChargingAngleOffset. One definition, two functions: its dynamic initializer 0x1429f2b30 and its atexit
// destructor 0x142b7ec10.
SettingT<GameSettingCollection> fCombatChargingAngleOffset("fCombatChargingAngleOffset", 22.5f);
}   // namespace ns_init_fCombatChargingAngleOffset

// @f4 0x1429f2ba0
namespace ns_init_fCombatChargingAngleOffsetCostMult {
// src: PC_PDB_2019 0x1429f2ba0: fCombatChargingAngleOffsetCostMult. One definition, two functions: its dynamic initializer 0x1429f2ba0 and its atexit
// destructor 0x142b7ec50.
SettingT<GameSettingCollection> fCombatChargingAngleOffsetCostMult("fCombatChargingAngleOffsetCostMult", 10.0f);
}   // namespace ns_init_fCombatChargingAngleOffsetCostMult

// @f4 0x1429f2c10
namespace ns_init_fCombatChargingAngleOffsetMax {
// src: PC_PDB_2019 0x1429f2c10: fCombatChargingAngleOffsetMax. One definition, two functions: its dynamic initializer 0x1429f2c10 and its atexit
// destructor 0x142b7ec90.
SettingT<GameSettingCollection> fCombatChargingAngleOffsetMax("fCombatChargingAngleOffsetMax", 30.0f);
}   // namespace ns_init_fCombatChargingAngleOffsetMax

// @f4 0x1429f2c80
namespace ns_init_fCombatChargingChargePastRoarChance {
// src: PC_PDB_2019 0x1429f2c80: fCombatChargingChargePastRoarChance. One definition, two functions: its dynamic initializer 0x1429f2c80 and its atexit
// destructor 0x142b7ecd0.
SettingT<GameSettingCollection> fCombatChargingChargePastRoarChance("fCombatChargingChargePastRoarChance", 0.25f);
}   // namespace ns_init_fCombatChargingChargePastRoarChance

// @f4 0x1429f2cf0
namespace ns_init_fCombatChargingChargePastRoarDelay {
// src: PC_PDB_2019 0x1429f2cf0: fCombatChargingChargePastRoarDelay. One definition, two functions: its dynamic initializer 0x1429f2cf0 and its atexit
// destructor 0x142b7ed10.
SettingT<GameSettingCollection> fCombatChargingChargePastRoarDelay("fCombatChargingChargePastRoarDelay", 15.0f);
}   // namespace ns_init_fCombatChargingChargePastRoarDelay

// @f4 0x1429f2d60
namespace ns_init_fCombatChargingChargePastRunRangeMult {
// src: PC_PDB_2019 0x1429f2d60: fCombatChargingChargePastRunRangeMult. One definition, two functions: its dynamic initializer 0x1429f2d60 and its atexit
// destructor 0x142b7ed50.
SettingT<GameSettingCollection> fCombatChargingChargePastRunRangeMult("fCombatChargingChargePastRunRangeMult", 2.0f);
}   // namespace ns_init_fCombatChargingChargePastRunRangeMult

// @f4 0x1429f2dd0
namespace ns_init_fCombatChargingChargePastSprintRangeMult {
// src: PC_PDB_2019 0x1429f2dd0: fCombatChargingChargePastSprintRangeMult. One definition, two functions: its dynamic initializer 0x1429f2dd0 and its atexit
// destructor 0x142b7ed90.
SettingT<GameSettingCollection> fCombatChargingChargePastSprintRangeMult("fCombatChargingChargePastSprintRangeMult", 3.0f);
}   // namespace ns_init_fCombatChargingChargePastSprintRangeMult

// @f4 0x1429f2e40
namespace ns_init_fCombatChargingDirectionDistanceMult {
// src: PC_PDB_2019 0x1429f2e40: fCombatChargingDirectionDistanceMult. One definition, two functions: its dynamic initializer 0x1429f2e40 and its atexit
// destructor 0x142b7edd0.
SettingT<GameSettingCollection> fCombatChargingDirectionDistanceMult("fCombatChargingDirectionDistanceMult", 0.2f);
}   // namespace ns_init_fCombatChargingDirectionDistanceMult

// @f4 0x1429f2eb0
namespace ns_init_fCombatChargingDirectionGoalAngleOffset {
// src: PC_PDB_2019 0x1429f2eb0: fCombatChargingDirectionGoalAngleOffset. One definition, two functions: its dynamic initializer 0x1429f2eb0 and its atexit
// destructor 0x142b7ee10.
SettingT<GameSettingCollection> fCombatChargingDirectionGoalAngleOffset("fCombatChargingDirectionGoalAngleOffset", 15.0f);
}   // namespace ns_init_fCombatChargingDirectionGoalAngleOffset

// @f4 0x1429f2f20
namespace ns_init_fCombatChargingDirectionOffsetCostMult {
// src: PC_PDB_2019 0x1429f2f20: fCombatChargingDirectionOffsetCostMult. One definition, two functions: its dynamic initializer 0x1429f2f20 and its atexit
// destructor 0x142b7ee50.
SettingT<GameSettingCollection> fCombatChargingDirectionOffsetCostMult("fCombatChargingDirectionOffsetCostMult", 5.0f);
}   // namespace ns_init_fCombatChargingDirectionOffsetCostMult

// @f4 0x1429f2f90
namespace ns_init_fCombatChargingDirectionRotateAngleOffset {
// src: PC_PDB_2019 0x1429f2f90: fCombatChargingDirectionRotateAngleOffset. One definition, two functions: its dynamic initializer 0x1429f2f90 and its atexit
// destructor 0x142b7ee90.
SettingT<GameSettingCollection> fCombatChargingDirectionRotateAngleOffset("fCombatChargingDirectionRotateAngleOffset", 15.0f);
}   // namespace ns_init_fCombatChargingDirectionRotateAngleOffset

// @f4 0x1429f3000
namespace ns_init_fCombatChargingDistanceMax {
// src: PC_PDB_2019 0x1429f3000: fCombatChargingDistanceMax. One definition, two functions: its dynamic initializer 0x1429f3000 and its atexit
// destructor 0x142b7eed0.
SettingT<GameSettingCollection> fCombatChargingDistanceMax("fCombatChargingDistanceMax", 1024.0f);
}   // namespace ns_init_fCombatChargingDistanceMax

// @f4 0x1429f3070
namespace ns_init_fCombatChargingDistanceMin {
// src: PC_PDB_2019 0x1429f3070: fCombatChargingDistanceMin. One definition, two functions: its dynamic initializer 0x1429f3070 and its atexit
// destructor 0x142b7ef10.
SettingT<GameSettingCollection> fCombatChargingDistanceMin("fCombatChargingDistanceMin", 256.0f);
}   // namespace ns_init_fCombatChargingDistanceMin

// @f4 0x1429f30e0
namespace ns_init_fCombatChargingFlipThrowCheckRadius {
// src: PC_PDB_2019 0x1429f30e0: fCombatChargingFlipThrowCheckRadius. One definition, two functions: its dynamic initializer 0x1429f30e0 and its atexit
// destructor 0x142b7ef50.
SettingT<GameSettingCollection> fCombatChargingFlipThrowCheckRadius("fCombatChargingFlipThrowCheckRadius", 5000.0f);
}   // namespace ns_init_fCombatChargingFlipThrowCheckRadius

// @f4 0x1429f3150
namespace ns_init_fCombatChargingFlipThrowCheckTime {
// src: PC_PDB_2019 0x1429f3150: fCombatChargingFlipThrowCheckTime. One definition, two functions: its dynamic initializer 0x1429f3150 and its atexit
// destructor 0x142b7ef90.
SettingT<GameSettingCollection> fCombatChargingFlipThrowCheckTime("fCombatChargingFlipThrowCheckTime", 0.5f);
}   // namespace ns_init_fCombatChargingFlipThrowCheckTime

// @f4 0x1429f31c0
namespace ns_init_fCombatChargingFlipThrowCheckVeryNearRadius {
// src: PC_PDB_2019 0x1429f31c0: fCombatChargingFlipThrowCheckVeryNearRadius. One definition, two functions: its dynamic initializer 0x1429f31c0 and its atexit
// destructor 0x142b7efd0.
SettingT<GameSettingCollection> fCombatChargingFlipThrowCheckVeryNearRadius("fCombatChargingFlipThrowCheckVeryNearRadius", 700.0f);
}   // namespace ns_init_fCombatChargingFlipThrowCheckVeryNearRadius

// @f4 0x1429f3230
namespace ns_init_fCombatChargingFlipThrowDamageToThrownRef {
// src: PC_PDB_2019 0x1429f3230: fCombatChargingFlipThrowDamageToThrownRef. One definition, two functions: its dynamic initializer 0x1429f3230 and its atexit
// destructor 0x142b7f010.
SettingT<GameSettingCollection> fCombatChargingFlipThrowDamageToThrownRef("fCombatChargingFlipThrowDamageToThrownRef", 1.0f);
}   // namespace ns_init_fCombatChargingFlipThrowDamageToThrownRef

// @f4 0x1429f32a0
namespace ns_init_fCombatChargingFlipThrowMaxDegrees {
// src: PC_PDB_2019 0x1429f32a0: fCombatChargingFlipThrowMaxDegrees. One definition, two functions: its dynamic initializer 0x1429f32a0 and its atexit
// destructor 0x142b7f050.
SettingT<GameSettingCollection> fCombatChargingFlipThrowMaxDegrees("fCombatChargingFlipThrowMaxAngle", 90.0f);
}   // namespace ns_init_fCombatChargingFlipThrowMaxDegrees

// @f4 0x1429f3310
namespace ns_init_fCombatChargingFlipThrowMinUpSpeed {
// src: PC_PDB_2019 0x1429f3310: fCombatChargingFlipThrowMinUpSpeed. One definition, two functions: its dynamic initializer 0x1429f3310 and its atexit
// destructor 0x142b7f090.
SettingT<GameSettingCollection> fCombatChargingFlipThrowMinUpSpeed("fCombatChargingFlipThrowMinUpSpeed", 100.0f);
}   // namespace ns_init_fCombatChargingFlipThrowMinUpSpeed

// @f4 0x1429f3460
namespace ns_init_fCombatChargingFlipThrowQuickRechargeTime {
// src: PC_PDB_2019 0x1429f3460: fCombatChargingFlipThrowQuickRechargeTime. One definition, two functions: its dynamic initializer 0x1429f3460 and its atexit
// destructor 0x142b7f150.
SettingT<GameSettingCollection> fCombatChargingFlipThrowQuickRechargeTime("fCombatChargingFlipThrowQuickRechargeTime", 0.5f);
}   // namespace ns_init_fCombatChargingFlipThrowQuickRechargeTime

// @f4 0x1429f34d0
namespace ns_init_fCombatChargingFlipThrowRadiusPadding {
// src: PC_PDB_2019 0x1429f34d0: fCombatChargingFlipThrowRadiusPadding. One definition, two functions: its dynamic initializer 0x1429f34d0 and its atexit
// destructor 0x142b7f190.
SettingT<GameSettingCollection> fCombatChargingFlipThrowRadiusPadding("fCombatChargingFlipThrowRadiusPadding", 75.0f);
}   // namespace ns_init_fCombatChargingFlipThrowRadiusPadding

// @f4 0x1429f3540
namespace ns_init_fCombatChargingFlipThrowRechargeMaxTime {
// src: PC_PDB_2019 0x1429f3540: fCombatChargingFlipThrowRechargeMaxTime. One definition, two functions: its dynamic initializer 0x1429f3540 and its atexit
// destructor 0x142b7f1d0.
SettingT<GameSettingCollection> fCombatChargingFlipThrowRechargeMaxTime("fCombatChargingFlipThrowRechargeMaxTime", 60.0f);
}   // namespace ns_init_fCombatChargingFlipThrowRechargeMaxTime

// @f4 0x1429f35b0
namespace ns_init_fCombatChargingFlipThrowRechargeMinTime {
// src: PC_PDB_2019 0x1429f35b0: fCombatChargingFlipThrowRechargeMinTime. One definition, two functions: its dynamic initializer 0x1429f35b0 and its atexit
// destructor 0x142b7f210.
SettingT<GameSettingCollection> fCombatChargingFlipThrowRechargeMinTime("fCombatChargingFlipThrowRechargeMinTime", 30.0f);
}   // namespace ns_init_fCombatChargingFlipThrowRechargeMinTime

// @f4 0x1429f3690
namespace ns_init_fCombatChargingFlipThrowSpeed {
// src: PC_PDB_2019 0x1429f3690: fCombatChargingFlipThrowSpeed. One definition, two functions: its dynamic initializer 0x1429f3690 and its atexit
// destructor 0x142b7f290.
SettingT<GameSettingCollection> fCombatChargingFlipThrowSpeed("fCombatChargingFlipThrowSpeed", 750.0f);
}   // namespace ns_init_fCombatChargingFlipThrowSpeed

// @f4 0x1429f3700
namespace ns_init_fCombatChargingGoCloseIfNotHittingDistance {
// src: PC_PDB_2019 0x1429f3700: fCombatChargingGoCloseIfNotHittingDistance. One definition, two functions: its dynamic initializer 0x1429f3700 and its atexit
// destructor 0x142b7f2d0.
SettingT<GameSettingCollection> fCombatChargingGoCloseIfNotHittingDistance("fCombatChargingGoCloseIfNotHittingDistance", 400.0f);
}   // namespace ns_init_fCombatChargingGoCloseIfNotHittingDistance

// @f4 0x1429f3930
namespace ns_init_fCombatChargingGoalAngleFarMinDistance {
// src: PC_PDB_2019 0x1429f3930: fCombatChargingGoalAngleFarMinDistance. One definition, two functions: its dynamic initializer 0x1429f3930 and its atexit
// destructor 0x142b7f410.
SettingT<GameSettingCollection> fCombatChargingGoalAngleFarMinDistance("fCombatChargingGoalAngleFarMinDistance", 384.0f);
}   // namespace ns_init_fCombatChargingGoalAngleFarMinDistance

// @f4 0x1429f39a0
namespace ns_init_fCombatChargingGoalAngleNear {
// src: PC_PDB_2019 0x1429f39a0: fCombatChargingGoalAngleNear. One definition, two functions: its dynamic initializer 0x1429f39a0 and its atexit
// destructor 0x142b7f450.
SettingT<GameSettingCollection> fCombatChargingGoalAngleNear("fCombatChargingGoalAngleNear", 180.0f);
}   // namespace ns_init_fCombatChargingGoalAngleNear

// @f4 0x1429f3a10
namespace ns_init_fCombatChargingGoalCheckDistanceMax {
// src: PC_PDB_2019 0x1429f3a10: fCombatChargingGoalCheckDistanceMax. One definition, two functions: its dynamic initializer 0x1429f3a10 and its atexit
// destructor 0x142b7f490.
SettingT<GameSettingCollection> fCombatChargingGoalCheckDistanceMax("fCombatChargingGoalCheckDistanceMax", 512.0f);
}   // namespace ns_init_fCombatChargingGoalCheckDistanceMax

// @f4 0x1429f3a80
namespace ns_init_fCombatChargingGoalCheckDistanceMin {
// src: PC_PDB_2019 0x1429f3a80: fCombatChargingGoalCheckDistanceMin. One definition, two functions: its dynamic initializer 0x1429f3a80 and its atexit
// destructor 0x142b7f4d0.
SettingT<GameSettingCollection> fCombatChargingGoalCheckDistanceMin("fCombatChargingGoalCheckDistanceMin", 256.0f);
}   // namespace ns_init_fCombatChargingGoalCheckDistanceMin

// @f4 0x1429f3b60
namespace ns_init_fCombatChargingHealthLow {
// src: PC_PDB_2019 0x1429f3b60: fCombatChargingHealthLow. One definition, two functions: its dynamic initializer 0x1429f3b60 and its atexit
// destructor 0x142b7f550.
SettingT<GameSettingCollection> fCombatChargingHealthLow("fCombatChargingHealthLow", 0.5f);
}   // namespace ns_init_fCombatChargingHealthLow

// @f4 0x1429f3c40
namespace ns_init_fCombatChargingMaxTurnAngle {
// src: PC_PDB_2019 0x1429f3c40: fCombatChargingMaxTurnAngle. One definition, two functions: its dynamic initializer 0x1429f3c40 and its atexit
// destructor 0x142b7f5d0.
SettingT<GameSettingCollection> fCombatChargingMaxTurnAngle("fCombatChargingMaxTurnAngle", 45.0f);
}   // namespace ns_init_fCombatChargingMaxTurnAngle

// @f4 0x1429f3cb0
namespace ns_init_fCombatChargingMaxTurnAngleGoal {
// src: PC_PDB_2019 0x1429f3cb0: fCombatChargingMaxTurnAngleGoal. One definition, two functions: its dynamic initializer 0x1429f3cb0 and its atexit
// destructor 0x142b7f610.
SettingT<GameSettingCollection> fCombatChargingMaxTurnAngleGoal("fCombatChargingMaxTurnAngleGoal", 75.0f);
}   // namespace ns_init_fCombatChargingMaxTurnAngleGoal

// @f4 0x1429f3d20
namespace ns_init_fCombatChargingNearDistance {
// src: PC_PDB_2019 0x1429f3d20: fCombatChargingNearDistance. One definition, two functions: its dynamic initializer 0x1429f3d20 and its atexit
// destructor 0x142b7f650.
SettingT<GameSettingCollection> fCombatChargingNearDistance("fCombatChargingNearDistance", 384.0f);
}   // namespace ns_init_fCombatChargingNearDistance

// @f4 0x1429f3e00
namespace ns_init_fCombatChargingRelentDistancePadding {
// src: PC_PDB_2019 0x1429f3e00: fCombatChargingRelentDistancePadding. One definition, two functions: its dynamic initializer 0x1429f3e00 and its atexit
// destructor 0x142b7f6d0.
SettingT<GameSettingCollection> fCombatChargingRelentDistancePadding("fCombatChargingRelentDistancePadding", 50.0f);
}   // namespace ns_init_fCombatChargingRelentDistancePadding

// @f4 0x1429f3e70
namespace ns_init_fCombatChargingRelentTime {
// src: PC_PDB_2019 0x1429f3e70: fCombatChargingRelentTime. One definition, two functions: its dynamic initializer 0x1429f3e70 and its atexit
// destructor 0x142b7f710.
SettingT<GameSettingCollection> fCombatChargingRelentTime("fCombatChargingRelentTime", 5.0f);
}   // namespace ns_init_fCombatChargingRelentTime

// @f4 0x1429f3ee0
namespace ns_init_fCombatChargingResolveContactMaxXYErrorPerSecond {
// src: PC_PDB_2019 0x1429f3ee0: fCombatChargingResolveContactMaxXYErrorPerSecond. One definition, two functions: its dynamic initializer 0x1429f3ee0 and its atexit
// destructor 0x142b7f750.
SettingT<GameSettingCollection> fCombatChargingResolveContactMaxXYErrorPerSecond("fCombatChargingResolveContactMaxXYErrorPerSecond", 25.0f);
}   // namespace ns_init_fCombatChargingResolveContactMaxXYErrorPerSecond

// @f4 0x1429f3f50
namespace ns_init_fCombatChargingResolveContactMinSampleTime {
// src: PC_PDB_2019 0x1429f3f50: fCombatChargingResolveContactMinSampleTime. One definition, two functions: its dynamic initializer 0x1429f3f50 and its atexit
// destructor 0x142b7f790.
SettingT<GameSettingCollection> fCombatChargingResolveContactMinSampleTime("fCombatChargingResolveContactMinSampleTime", 0.25f);
}   // namespace ns_init_fCombatChargingResolveContactMinSampleTime

// @f4 0x1429f3fc0
namespace ns_init_fCombatChargingRotateAngle {
// src: PC_PDB_2019 0x1429f3fc0: fCombatChargingRotateAngle. One definition, two functions: its dynamic initializer 0x1429f3fc0 and its atexit
// destructor 0x142b7f7d0.
SettingT<GameSettingCollection> fCombatChargingRotateAngle("fCombatChargingRotateAngle", 135.0f);
}   // namespace ns_init_fCombatChargingRotateAngle

// @f4 0x1429f4260
namespace ns_init_fCombatChargingSprintAwayDistance {
// src: PC_PDB_2019 0x1429f4260: fCombatChargingSprintAwayDistance. One definition, two functions: its dynamic initializer 0x1429f4260 and its atexit
// destructor 0x142b7f950.
SettingT<GameSettingCollection> fCombatChargingSprintAwayDistance("fCombatChargingSprintAwayDistance", 300.0f);
}   // namespace ns_init_fCombatChargingSprintAwayDistance

// @f4 0x1429f4340
namespace ns_init_fCombatChargingSprintSometimesRange {
// src: PC_PDB_2019 0x1429f4340: fCombatChargingSprintSometimesRange. One definition, two functions: its dynamic initializer 0x1429f4340 and its atexit
// destructor 0x142b7f9d0.
SettingT<GameSettingCollection> fCombatChargingSprintSometimesRange("fCombatChargingSprintSometimesRange", 900.0f);
}   // namespace ns_init_fCombatChargingSprintSometimesRange

// @f4 0x1429f4490
namespace ns_init_fCombatChargingStepDistanceMult {
// src: PC_PDB_2019 0x1429f4490: fCombatChargingStepDistanceMult. One definition, two functions: its dynamic initializer 0x1429f4490 and its atexit
// destructor 0x142b7fa90.
SettingT<GameSettingCollection> fCombatChargingStepDistanceMult("fCombatChargingStepDistanceMult", 0.33f);
}   // namespace ns_init_fCombatChargingStepDistanceMult

// @f4 0x1429f4570
namespace ns_init_fCombatChargingWithdrawMinDistance {
// src: PC_PDB_2019 0x1429f4570: fCombatChargingWithdrawMinDistance. One definition, two functions: its dynamic initializer 0x1429f4570 and its atexit
// destructor 0x142b7fb10.
SettingT<GameSettingCollection> fCombatChargingWithdrawMinDistance("fCombatChargingWithdrawMinDistance", 128.0f);
}   // namespace ns_init_fCombatChargingWithdrawMinDistance

// @f4 0x1429f45e0
namespace ns_init_fCombatChargingWithdrawTurnCostMult {
// src: PC_PDB_2019 0x1429f45e0: fCombatChargingWithdrawTurnCostMult. One definition, two functions: its dynamic initializer 0x1429f45e0 and its atexit
// destructor 0x142b7fb50.
SettingT<GameSettingCollection> fCombatChargingWithdrawTurnCostMult("fCombatChargingWithdrawTurnCostMult", 4.0f);
}   // namespace ns_init_fCombatChargingWithdrawTurnCostMult

// @f4 0x1429f4650
namespace ns_init_fCombatChargingWithdrawTurnTolerance {
// src: PC_PDB_2019 0x1429f4650: fCombatChargingWithdrawTurnTolerance. One definition, two functions: its dynamic initializer 0x1429f4650 and its atexit
// destructor 0x142b7fb90.
SettingT<GameSettingCollection> fCombatChargingWithdrawTurnTolerance("fCombatChargingWithdrawTurnTolerance", 30.0f);
}   // namespace ns_init_fCombatChargingWithdrawTurnTolerance

// @f4 0x1429f4730
namespace ns_init_fCombatCheckRangedTargetLastSeenTime {
// src: PC_PDB_2019 0x1429f4730: fCombatCheckRangedTargetLastSeenTime. One definition, two functions: its dynamic initializer 0x1429f4730 and its atexit
// destructor 0x142b7fc10.
SettingT<GameSettingCollection> fCombatCheckRangedTargetLastSeenTime("fCombatCheckRangedTargetLastSeenTime", 3.0f);
}   // namespace ns_init_fCombatCheckRangedTargetLastSeenTime

// @f4 0x1429f47a0
namespace ns_init_fCombatCheckRangedTargetLostLOSDistance {
// src: PC_PDB_2019 0x1429f47a0: fCombatCheckRangedTargetLostLOSDistance. One definition, two functions: its dynamic initializer 0x1429f47a0 and its atexit
// destructor 0x142b7fc50.
SettingT<GameSettingCollection> fCombatCheckRangedTargetLostLOSDistance("fCombatCheckRangedTargetLostLOSDistance", 512.0f);
}   // namespace ns_init_fCombatCheckRangedTargetLostLOSDistance

// @f4 0x1429f4880
namespace ns_init_fCombatCircleAngleMax {
// src: PC_PDB_2019 0x1429f4880: fCombatCircleAngleMax. One definition, two functions: its dynamic initializer 0x1429f4880 and its atexit
// destructor 0x142b7fcd0.
SettingT<GameSettingCollection> fCombatCircleAngleMax("fCombatCircleAngleMax", 90.0f);
}   // namespace ns_init_fCombatCircleAngleMax

// @f4 0x1429f49d0
namespace ns_init_fCombatCircleChanceMax {
// src: PC_PDB_2019 0x1429f49d0: fCombatCircleChanceMax. One definition, two functions: its dynamic initializer 0x1429f49d0 and its atexit
// destructor 0x142b7fd90.
SettingT<GameSettingCollection> fCombatCircleChanceMax("fCombatCircleChanceMax", 0.75f);
}   // namespace ns_init_fCombatCircleChanceMax

// @f4 0x1429f4a40
namespace ns_init_fCombatCircleChanceMin {
// src: PC_PDB_2019 0x1429f4a40: fCombatCircleChanceMin. One definition, two functions: its dynamic initializer 0x1429f4a40 and its atexit
// destructor 0x142b7fdd0.
SettingT<GameSettingCollection> fCombatCircleChanceMin("fCombatCircleChanceMin", 0.0f);
}   // namespace ns_init_fCombatCircleChanceMin

// @f4 0x1429f4ab0
namespace ns_init_fCombatCircleDistanceMax {
// src: PC_PDB_2019 0x1429f4ab0: fCombatCircleDistanceMax. One definition, two functions: its dynamic initializer 0x1429f4ab0 and its atexit
// destructor 0x142b7fe10.
SettingT<GameSettingCollection> fCombatCircleDistanceMax("fCombatCircleDistanceMax", 1024.0f);
}   // namespace ns_init_fCombatCircleDistanceMax

// @f4 0x1429f4b20
namespace ns_init_fCombatCircleDistantChanceMax {
// src: PC_PDB_2019 0x1429f4b20: fCombatCircleDistantChanceMax. One definition, two functions: its dynamic initializer 0x1429f4b20 and its atexit
// destructor 0x142b7fe50.
SettingT<GameSettingCollection> fCombatCircleDistantChanceMax("fCombatCircleDistantChanceMax", 0.75f);
}   // namespace ns_init_fCombatCircleDistantChanceMax

// @f4 0x1429f4b90
namespace ns_init_fCombatCircleDistantChanceMin {
// src: PC_PDB_2019 0x1429f4b90: fCombatCircleDistantChanceMin. One definition, two functions: its dynamic initializer 0x1429f4b90 and its atexit
// destructor 0x142b7fe90.
SettingT<GameSettingCollection> fCombatCircleDistantChanceMin("fCombatCircleDistantChanceMin", 0.25f);
}   // namespace ns_init_fCombatCircleDistantChanceMin

// @f4 0x1429f4c00
namespace ns_init_fCombatCircleMinDistance {
// src: PC_PDB_2019 0x1429f4c00: fCombatCircleMinDistance. One definition, two functions: its dynamic initializer 0x1429f4c00 and its atexit
// destructor 0x142b7fed0.
SettingT<GameSettingCollection> fCombatCircleMinDistance("fCombatCircleMinDistance", 64.0f);
}   // namespace ns_init_fCombatCircleMinDistance

// @f4 0x1429f4c70
namespace ns_init_fCombatCircleMinDistanceMult {
// src: PC_PDB_2019 0x1429f4c70: fCombatCircleMinDistanceMult. One definition, two functions: its dynamic initializer 0x1429f4c70 and its atexit
// destructor 0x142b7ff10.
SettingT<GameSettingCollection> fCombatCircleMinDistanceMult("fCombatCircleMinDistanceMult", 0.5f);
}   // namespace ns_init_fCombatCircleMinDistanceMult

// @f4 0x1429f4ce0
namespace ns_init_fCombatCircleMinDistanceWidthMult {
// src: PC_PDB_2019 0x1429f4ce0: fCombatCircleMinDistanceWidthMult. One definition, two functions: its dynamic initializer 0x1429f4ce0 and its atexit
// destructor 0x142b7ff50.
SettingT<GameSettingCollection> fCombatCircleMinDistanceWidthMult("fCombatCircleMinDistanceWidthMult", 1.0f);
}   // namespace ns_init_fCombatCircleMinDistanceWidthMult

// @f4 0x1429f4d50
namespace ns_init_fCombatCircleMinMovementDistance {
// src: PC_PDB_2019 0x1429f4d50: fCombatCircleMinMovementDistance. One definition, two functions: its dynamic initializer 0x1429f4d50 and its atexit
// destructor 0x142b7ff90.
SettingT<GameSettingCollection> fCombatCircleMinMovementDistance("fCombatCircleMinMovementDistance", 64.0f);
}   // namespace ns_init_fCombatCircleMinMovementDistance

// @f4 0x1429f4dc0
namespace ns_init_fCombatCircleViewConeAngle {
// src: PC_PDB_2019 0x1429f4dc0: fCombatCircleViewConeAngle. One definition, two functions: its dynamic initializer 0x1429f4dc0 and its atexit
// destructor 0x142b7ffd0.
SettingT<GameSettingCollection> fCombatCircleViewConeAngle("fCombatCircleViewConeAngle", 150.0f);
}   // namespace ns_init_fCombatCircleViewConeAngle

// @f4 0x1429f4e30
namespace ns_init_fCombatCloseRangeTrackTargetDistance {
// src: PC_PDB_2019 0x1429f4e30: fCombatCloseRangeTrackTargetDistance. One definition, two functions: its dynamic initializer 0x1429f4e30 and its atexit
// destructor 0x142b80010.
SettingT<GameSettingCollection> fCombatCloseRangeTrackTargetDistance("fCombatCloseRangeTrackTargetDistance", 768.0f);
}   // namespace ns_init_fCombatCloseRangeTrackTargetDistance

// @f4 0x1429f4ea0
namespace ns_init_fCombatClusterBoundingBoxOffset {
// src: PC_PDB_2019 0x1429f4ea0: fCombatClusterBoundingBoxOffset. One definition, two functions: its dynamic initializer 0x1429f4ea0 and its atexit
// destructor 0x142b80050.
SettingT<GameSettingCollection> fCombatClusterBoundingBoxOffset("fCombatClusterBoundingBoxOffset", 96.0f);
}   // namespace ns_init_fCombatClusterBoundingBoxOffset

// @f4 0x1429f4f80
namespace ns_init_fCombatClusterDistanceMax {
// src: PC_PDB_2019 0x1429f4f80: fCombatClusterDistanceMax. One definition, two functions: its dynamic initializer 0x1429f4f80 and its atexit
// destructor 0x142b800d0.
SettingT<GameSettingCollection> fCombatClusterDistanceMax("fCombatClusterDistanceMax", 768.0f);
}   // namespace ns_init_fCombatClusterDistanceMax

// @f4 0x1429f4ff0
namespace ns_init_fCombatClusterDistanceMin {
// src: PC_PDB_2019 0x1429f4ff0: fCombatClusterDistanceMin. One definition, two functions: its dynamic initializer 0x1429f4ff0 and its atexit
// destructor 0x142b80110.
SettingT<GameSettingCollection> fCombatClusterDistanceMin("fCombatClusterDistanceMin", 384.0f);
}   // namespace ns_init_fCombatClusterDistanceMin

// @f4 0x1429f5060
namespace ns_init_fCombatClusterDistanceMultDefault {
// src: PC_PDB_2019 0x1429f5060: fCombatClusterDistanceMultDefault. One definition, two functions: its dynamic initializer 0x1429f5060 and its atexit
// destructor 0x142b80150.
SettingT<GameSettingCollection> fCombatClusterDistanceMultDefault("fCombatClusterDistanceMultDefault", 1.0f);
}   // namespace ns_init_fCombatClusterDistanceMultDefault

// @f4 0x1429f50d0
namespace ns_init_fCombatClusterDistanceMultDoubleCluster {
// src: PC_PDB_2019 0x1429f50d0: fCombatClusterDistanceMultDoubleCluster. One definition, two functions: its dynamic initializer 0x1429f50d0 and its atexit
// destructor 0x142b80190.
SettingT<GameSettingCollection> fCombatClusterDistanceMultDoubleCluster("fCombatClusterDistanceMultDoubleCluster", 1.33f);
}   // namespace ns_init_fCombatClusterDistanceMultDoubleCluster

// @f4 0x1429f5140
namespace ns_init_fCombatClusterDistanceMultSharedCluster {
// src: PC_PDB_2019 0x1429f5140: fCombatClusterDistanceMultSharedCluster. One definition, two functions: its dynamic initializer 0x1429f5140 and its atexit
// destructor 0x142b801d0.
SettingT<GameSettingCollection> fCombatClusterDistanceMultSharedCluster("fCombatClusterDistanceMultSharedCluster", 0.5f);
}   // namespace ns_init_fCombatClusterDistanceMultSharedCluster

// @f4 0x1429f5220
namespace ns_init_fCombatClusterHeadingLookAtTargetWeight {
// src: PC_PDB_2019 0x1429f5220: fCombatClusterHeadingLookAtTargetWeight. One definition, two functions: its dynamic initializer 0x1429f5220 and its atexit
// destructor 0x142b80250.
SettingT<GameSettingCollection> fCombatClusterHeadingLookAtTargetWeight("fCombatClusterHeadingLookAtTargetWeight", 4.0f);
}   // namespace ns_init_fCombatClusterHeadingLookAtTargetWeight

// @f4 0x1429f5290
namespace ns_init_fCombatClusterPreferredAreaOffset {
// src: PC_PDB_2019 0x1429f5290: fCombatClusterPreferredAreaOffset. One definition, two functions: its dynamic initializer 0x1429f5290 and its atexit
// destructor 0x142b80290.
SettingT<GameSettingCollection> fCombatClusterPreferredAreaOffset("fCombatClusterPreferredAreaOffset", 64.0f);
}   // namespace ns_init_fCombatClusterPreferredAreaOffset

// @f4 0x1429f5300
namespace ns_init_fCombatContinousDamageTime {
// src: PC_PDB_2019 0x1429f5300: fCombatContinousDamageTime. One definition, two functions: its dynamic initializer 0x1429f5300 and its atexit
// destructor 0x142b802d0.
SettingT<GameSettingCollection> fCombatContinousDamageTime("fCombatContinousDamageTime", 1.0f);
}   // namespace ns_init_fCombatContinousDamageTime

// @f4 0x1429f5450
namespace ns_init_fCombatContinuousAttackUpdateTime {
// src: PC_PDB_2019 0x1429f5450: fCombatContinuousAttackUpdateTime. One definition, two functions: its dynamic initializer 0x1429f5450 and its atexit
// destructor 0x142b80390.
SettingT<GameSettingCollection> fCombatContinuousAttackUpdateTime("fCombatContinuousAttackUpdateTime", 1.0f);
}   // namespace ns_init_fCombatContinuousAttackUpdateTime

// @f4 0x1429f54c0
namespace ns_init_fCombatCoverActiveRangeMultMax {
// src: PC_PDB_2019 0x1429f54c0: fCombatCoverActiveRangeMultMax. One definition, two functions: its dynamic initializer 0x1429f54c0 and its atexit
// destructor 0x142b803d0.
SettingT<GameSettingCollection> fCombatCoverActiveRangeMultMax("fCombatCoverActiveRangeMultMax", 1.0f);
}   // namespace ns_init_fCombatCoverActiveRangeMultMax

// @f4 0x1429f5530
namespace ns_init_fCombatCoverActiveRangeMultMin {
// src: PC_PDB_2019 0x1429f5530: fCombatCoverActiveRangeMultMin. One definition, two functions: its dynamic initializer 0x1429f5530 and its atexit
// destructor 0x142b80410.
SettingT<GameSettingCollection> fCombatCoverActiveRangeMultMin("fCombatCoverActiveRangeMultMin", 0.75f);
}   // namespace ns_init_fCombatCoverActiveRangeMultMin

// @f4 0x1429f55a0
namespace ns_init_fCombatCoverActiveRangeOffsetMax {
// src: PC_PDB_2019 0x1429f55a0: fCombatCoverActiveRangeOffsetMax. One definition, two functions: its dynamic initializer 0x1429f55a0 and its atexit
// destructor 0x142b80450.
SettingT<GameSettingCollection> fCombatCoverActiveRangeOffsetMax("fCombatCoverActiveRangeOffsetMax", 2048.0f);
}   // namespace ns_init_fCombatCoverActiveRangeOffsetMax

// @f4 0x1429f5610
namespace ns_init_fCombatCoverActiveRangeOffsetMin {
// src: PC_PDB_2019 0x1429f5610: fCombatCoverActiveRangeOffsetMin. One definition, two functions: its dynamic initializer 0x1429f5610 and its atexit
// destructor 0x142b80490.
SettingT<GameSettingCollection> fCombatCoverActiveRangeOffsetMin("fCombatCoverActiveRangeOffsetMin", 0.0f);
}   // namespace ns_init_fCombatCoverActiveRangeOffsetMin

// @f4 0x1429f56f0
namespace ns_init_fCombatCoverAdvanceChanceMid {
// src: PC_PDB_2019 0x1429f56f0: fCombatCoverAdvanceChanceMid. One definition, two functions: its dynamic initializer 0x1429f56f0 and its atexit
// destructor 0x142b80510.
SettingT<GameSettingCollection> fCombatCoverAdvanceChanceMid("fCombatCoverAdvanceChanceMid", 0.5f);
}   // namespace ns_init_fCombatCoverAdvanceChanceMid

// @f4 0x1429f5760
namespace ns_init_fCombatCoverAdvanceChanceMin {
// src: PC_PDB_2019 0x1429f5760: fCombatCoverAdvanceChanceMin. One definition, two functions: its dynamic initializer 0x1429f5760 and its atexit
// destructor 0x142b80550.
SettingT<GameSettingCollection> fCombatCoverAdvanceChanceMin("fCombatCoverAdvanceChanceMin", 0.1f);
}   // namespace ns_init_fCombatCoverAdvanceChanceMin

// @f4 0x1429f57d0
namespace ns_init_fCombatCoverAdvanceInvalidAttackFailedBonus {
// src: PC_PDB_2019 0x1429f57d0: fCombatCoverAdvanceInvalidAttackFailedBonus. One definition, two functions: its dynamic initializer 0x1429f57d0 and its atexit
// destructor 0x142b80590.
SettingT<GameSettingCollection> fCombatCoverAdvanceInvalidAttackFailedBonus("fCombatCoverAdvanceInvalidAttackFailedBonus", 1.0f);
}   // namespace ns_init_fCombatCoverAdvanceInvalidAttackFailedBonus

// @f4 0x1429f5840
namespace ns_init_fCombatCoverAdvanceMinAdvanceDistanceMax {
// src: PC_PDB_2019 0x1429f5840: fCombatCoverAdvanceMinAdvanceDistanceMax. One definition, two functions: its dynamic initializer 0x1429f5840 and its atexit
// destructor 0x142b805d0.
SettingT<GameSettingCollection> fCombatCoverAdvanceMinAdvanceDistanceMax("fCombatCoverAdvanceMinAdvanceDistanceMax", 256.0f);
}   // namespace ns_init_fCombatCoverAdvanceMinAdvanceDistanceMax

// @f4 0x1429f58b0
namespace ns_init_fCombatCoverAdvanceMinAdvanceDistanceMin {
// src: PC_PDB_2019 0x1429f58b0: fCombatCoverAdvanceMinAdvanceDistanceMin. One definition, two functions: its dynamic initializer 0x1429f58b0 and its atexit
// destructor 0x142b80610.
SettingT<GameSettingCollection> fCombatCoverAdvanceMinAdvanceDistanceMin("fCombatCoverAdvanceMinAdvanceDistanceMin", 128.0f);
}   // namespace ns_init_fCombatCoverAdvanceMinAdvanceDistanceMin

// @f4 0x1429f5920
namespace ns_init_fCombatCoverAdvanceOptimalRangeChanceMax {
// src: PC_PDB_2019 0x1429f5920: fCombatCoverAdvanceOptimalRangeChanceMax. One definition, two functions: its dynamic initializer 0x1429f5920 and its atexit
// destructor 0x142b80650.
SettingT<GameSettingCollection> fCombatCoverAdvanceOptimalRangeChanceMax("fCombatCoverAdvanceOptimalRangeChanceMax", 2.0f);
}   // namespace ns_init_fCombatCoverAdvanceOptimalRangeChanceMax

// @f4 0x1429f5a70
namespace ns_init_fCombatCoverAdvanceOptimalRangeMultMax {
// src: PC_PDB_2019 0x1429f5a70: fCombatCoverAdvanceOptimalRangeMultMax. One definition, two functions: its dynamic initializer 0x1429f5a70 and its atexit
// destructor 0x142b80710.
SettingT<GameSettingCollection> fCombatCoverAdvanceOptimalRangeMultMax("fCombatCoverAdvanceOptimalRangeMultMax", 2.0f);
}   // namespace ns_init_fCombatCoverAdvanceOptimalRangeMultMax

// @f4 0x1429f5ae0
namespace ns_init_fCombatCoverAdvanceOptimalRangeMultMin {
// src: PC_PDB_2019 0x1429f5ae0: fCombatCoverAdvanceOptimalRangeMultMin. One definition, two functions: its dynamic initializer 0x1429f5ae0 and its atexit
// destructor 0x142b80750.
SettingT<GameSettingCollection> fCombatCoverAdvanceOptimalRangeMultMin("fCombatCoverAdvanceOptimalRangeMultMin", 1.0f);
}   // namespace ns_init_fCombatCoverAdvanceOptimalRangeMultMin

// @f4 0x1429f5b50
namespace ns_init_fCombatCoverAdvanceSearchCenterOffset {
// src: PC_PDB_2019 0x1429f5b50: fCombatCoverAdvanceSearchCenterOffset. One definition, two functions: its dynamic initializer 0x1429f5b50 and its atexit
// destructor 0x142b80790.
SettingT<GameSettingCollection> fCombatCoverAdvanceSearchCenterOffset("fCombatCoverAdvanceSearchCenterOffset", 512.0f);
}   // namespace ns_init_fCombatCoverAdvanceSearchCenterOffset

// @f4 0x1429f5bc0
namespace ns_init_fCombatCoverAdvanceSearchDistanceOffset {
// src: PC_PDB_2019 0x1429f5bc0: fCombatCoverAdvanceSearchDistanceOffset. One definition, two functions: its dynamic initializer 0x1429f5bc0 and its atexit
// destructor 0x142b807d0.
SettingT<GameSettingCollection> fCombatCoverAdvanceSearchDistanceOffset("fCombatCoverAdvanceSearchDistanceOffset", 1024.0f);
}   // namespace ns_init_fCombatCoverAdvanceSearchDistanceOffset

// @f4 0x1429f61e0
namespace ns_init_fCombatCoverAttackStopAttackedTime {
// src: PC_PDB_2019 0x1429f61e0: fCombatCoverAttackStopAttackedTime. One definition, two functions: its dynamic initializer 0x1429f61e0 and its atexit
// destructor 0x142b80b50.
SettingT<GameSettingCollection> fCombatCoverAttackStopAttackedTime("fCombatCoverAttackStopAttackedTime", 0.5f);
}   // namespace ns_init_fCombatCoverAttackStopAttackedTime

// @f4 0x1429f6bf0
namespace ns_init_fCombatCoverBlindFireChanceMin {
// src: PC_PDB_2019 0x1429f6bf0: fCombatCoverBlindFireChanceMin. One definition, two functions: its dynamic initializer 0x1429f6bf0 and its atexit
// destructor 0x142b81110.
SettingT<GameSettingCollection> fCombatCoverBlindFireChanceMin("fCombatCoverBlindFireChanceMin", 0.05f);
}   // namespace ns_init_fCombatCoverBlindFireChanceMin

// @f4 0x1429f6cd0
namespace ns_init_fCombatCoverBlindFireMinRateOfFire {
// src: PC_PDB_2019 0x1429f6cd0: fCombatCoverBlindFireMinRateOfFire. One definition, two functions: its dynamic initializer 0x1429f6cd0 and its atexit
// destructor 0x142b81190.
SettingT<GameSettingCollection> fCombatCoverBlindFireMinRateOfFire("fCombatCoverBlindFireMinRateOfFire", 1.0f);
}   // namespace ns_init_fCombatCoverBlindFireMinRateOfFire

// @f4 0x1429f6db0
namespace ns_init_fCombatCoverBlindFireThreatenedBonus {
// src: PC_PDB_2019 0x1429f6db0: fCombatCoverBlindFireThreatenedBonus. One definition, two functions: its dynamic initializer 0x1429f6db0 and its atexit
// destructor 0x142b81210.
SettingT<GameSettingCollection> fCombatCoverBlindFireThreatenedBonus("fCombatCoverBlindFireThreatenedBonus", 0.5f);
}   // namespace ns_init_fCombatCoverBlindFireThreatenedBonus

// @f4 0x1429f6e90
namespace ns_init_fCombatCoverBlindFireTimeMin {
// src: PC_PDB_2019 0x1429f6e90: fCombatCoverBlindFireTimeMin. One definition, two functions: its dynamic initializer 0x1429f6e90 and its atexit
// destructor 0x142b81290.
SettingT<GameSettingCollection> fCombatCoverBlindFireTimeMin("fCombatCoverBlindFireTimeMin", 2.0f);
}   // namespace ns_init_fCombatCoverBlindFireTimeMin

// @f4 0x1429f7d70
namespace ns_init_fCombatCoverEdgeAimHeadingInnerAngleMid {
// src: PC_PDB_2019 0x1429f7d70: fCombatCoverEdgeAimHeadingInnerAngleMid. One definition, two functions: its dynamic initializer 0x1429f7d70 and its atexit
// destructor 0x142b81b10.
SettingT<GameSettingCollection> fCombatCoverEdgeAimHeadingInnerAngleMid("fCombatCoverEdgeAimHeadingInnerAngleMid", 10.0f);
}   // namespace ns_init_fCombatCoverEdgeAimHeadingInnerAngleMid

// @f4 0x1429f84e0
namespace ns_init_fCombatCoverFlankRestrictionTime {
// src: PC_PDB_2019 0x1429f84e0: fCombatCoverFlankRestrictionTime. One definition, two functions: its dynamic initializer 0x1429f84e0 and its atexit
// destructor 0x142b81f50.
SettingT<GameSettingCollection> fCombatCoverFlankRestrictionTime("fCombatCoverFlankRestrictionTime", 15.0f);
}   // namespace ns_init_fCombatCoverFlankRestrictionTime

// @f4 0x1429f87f0
namespace ns_init_fCombatCoverFlankThreatenedBonus {
// src: PC_PDB_2019 0x1429f87f0: fCombatCoverFlankThreatenedBonus. One definition, two functions: its dynamic initializer 0x1429f87f0 and its atexit
// destructor 0x142b82110.
SettingT<GameSettingCollection> fCombatCoverFlankThreatenedBonus("fCombatCoverFlankThreatenedBonus", 0.33f);
}   // namespace ns_init_fCombatCoverFlankThreatenedBonus

// @f4 0x1429f8860
namespace ns_init_fCombatCoverGoalHeuristicCoverRankMult {
// src: PC_PDB_2019 0x1429f8860: fCombatCoverGoalHeuristicCoverRankMult. One definition, two functions: its dynamic initializer 0x1429f8860 and its atexit
// destructor 0x142b82150.
SettingT<GameSettingCollection> fCombatCoverGoalHeuristicCoverRankMult("fCombatCoverGoalHeuristicCoverRankMult", 32.0f);
}   // namespace ns_init_fCombatCoverGoalHeuristicCoverRankMult

// @f4 0x1429f90b0
namespace ns_init_fCombatCoverMantleHeightDeltaAbove {
// src: PC_PDB_2019 0x1429f90b0: fCombatCoverMantleHeightDeltaAbove. One definition, two functions: its dynamic initializer 0x1429f90b0 and its atexit
// destructor 0x142b82610.
SettingT<GameSettingCollection> fCombatCoverMantleHeightDeltaAbove("fCombatCoverMantleHeightDeltaAbove", 64.0f);
}   // namespace ns_init_fCombatCoverMantleHeightDeltaAbove

// @f4 0x1429f93c0
namespace ns_init_fCombatCoverMinimumRangeSize {
// src: PC_PDB_2019 0x1429f93c0: fCombatCoverMinimumRangeSize. One definition, two functions: its dynamic initializer 0x1429f93c0 and its atexit
// destructor 0x142b827d0.
SettingT<GameSettingCollection> fCombatCoverMinimumRangeSize("fCombatCoverMinimumRangeSize", 128.0f);
}   // namespace ns_init_fCombatCoverMinimumRangeSize

// @f4 0x1429f9660
namespace ns_init_fCombatCoverPairedRushDestinationRadius {
// src: PC_PDB_2019 0x1429f9660: fCombatCoverPairedRushDestinationRadius. One definition, two functions: its dynamic initializer 0x1429f9660 and its atexit
// destructor 0x142b82950.
SettingT<GameSettingCollection> fCombatCoverPairedRushDestinationRadius("fCombatCoverPairedRushDestinationRadius", 128.0f);
}   // namespace ns_init_fCombatCoverPairedRushDestinationRadius

// @f4 0x1429fa310
namespace ns_init_fCombatCoverSearchTargetNearDelayChance {
// src: PC_PDB_2019 0x1429fa310: fCombatCoverSearchTargetNearDelayChance. One definition, two functions: its dynamic initializer 0x1429fa310 and its atexit
// destructor 0x142b83090.
SettingT<GameSettingCollection> fCombatCoverSearchTargetNearDelayChance("fCombatCoverSearchTargetNearDelayChance", 0.5f);
}   // namespace ns_init_fCombatCoverSearchTargetNearDelayChance

// @f4 0x1429fa380
namespace ns_init_fCombatCoverSearchTargetNearDelayDistance {
// src: PC_PDB_2019 0x1429fa380: fCombatCoverSearchTargetNearDelayDistance. One definition, two functions: its dynamic initializer 0x1429fa380 and its atexit
// destructor 0x142b830d0.
SettingT<GameSettingCollection> fCombatCoverSearchTargetNearDelayDistance("fCombatCoverSearchTargetNearDelayDistance", 384.0f);
}   // namespace ns_init_fCombatCoverSearchTargetNearDelayDistance

// @f4 0x1429fa4d0
namespace ns_init_fCombatCoverShuffleDistanceMax {
// src: PC_PDB_2019 0x1429fa4d0: fCombatCoverShuffleDistanceMax. One definition, two functions: its dynamic initializer 0x1429fa4d0 and its atexit
// destructor 0x142b83190.
SettingT<GameSettingCollection> fCombatCoverShuffleDistanceMax("fCombatCoverShuffleDistanceMax", 16.0f);
}   // namespace ns_init_fCombatCoverShuffleDistanceMax

// @f4 0x1429fa5b0
namespace ns_init_fCombatCoverSuppressiveFireAttackTime {
// src: PC_PDB_2019 0x1429fa5b0: fCombatCoverSuppressiveFireAttackTime. One definition, two functions: its dynamic initializer 0x1429fa5b0 and its atexit
// destructor 0x142b83210.
SettingT<GameSettingCollection> fCombatCoverSuppressiveFireAttackTime("fCombatCoverSuppressiveFireAttackTime", 1.0f);
}   // namespace ns_init_fCombatCoverSuppressiveFireAttackTime

// @f4 0x1429fa620
namespace ns_init_fCombatCoverSuppressiveFireMinTravelDistance {
// src: PC_PDB_2019 0x1429fa620: fCombatCoverSuppressiveFireMinTravelDistance. One definition, two functions: its dynamic initializer 0x1429fa620 and its atexit
// destructor 0x142b83250.
SettingT<GameSettingCollection> fCombatCoverSuppressiveFireMinTravelDistance("fCombatCoverSuppressiveFireMinTravelDistance", 192.0f);
}   // namespace ns_init_fCombatCoverSuppressiveFireMinTravelDistance

// @f4 0x1429fa690
namespace ns_init_fCombatCoverSuppressiveFireSuppressingScoreMult {
// src: PC_PDB_2019 0x1429fa690: fCombatCoverSuppressiveFireSuppressingScoreMult. One definition, two functions: its dynamic initializer 0x1429fa690 and its atexit
// destructor 0x142b83290.
SettingT<GameSettingCollection> fCombatCoverSuppressiveFireSuppressingScoreMult("fCombatCoverSuppressiveFireSuppressingScoreMult", 0.25f);
}   // namespace ns_init_fCombatCoverSuppressiveFireSuppressingScoreMult

// @f4 0x1429fa700
namespace ns_init_fCombatCoverSuppressiveFireSuppressorAngle {
// src: PC_PDB_2019 0x1429fa700: fCombatCoverSuppressiveFireSuppressorAngle. One definition, two functions: its dynamic initializer 0x1429fa700 and its atexit
// destructor 0x142b832d0.
SettingT<GameSettingCollection> fCombatCoverSuppressiveFireSuppressorAngle("fCombatCoverSuppressiveFireSuppressorAngle", 30.0f);
}   // namespace ns_init_fCombatCoverSuppressiveFireSuppressorAngle

// @f4 0x1429fa770
namespace ns_init_fCombatCoverSuppressiveFireSuppressorDistance {
// src: PC_PDB_2019 0x1429fa770: fCombatCoverSuppressiveFireSuppressorDistance. One definition, two functions: its dynamic initializer 0x1429fa770 and its atexit
// destructor 0x142b83310.
SettingT<GameSettingCollection> fCombatCoverSuppressiveFireSuppressorDistance("fCombatCoverSuppressiveFireSuppressorDistance", 2560.0f);
}   // namespace ns_init_fCombatCoverSuppressiveFireSuppressorDistance

// @f4 0x1429fa850
namespace ns_init_fCombatCoverSuppressiveFireSuppressorWaitTimeMin {
// src: PC_PDB_2019 0x1429fa850: fCombatCoverSuppressiveFireSuppressorWaitTimeMin. One definition, two functions: its dynamic initializer 0x1429fa850 and its atexit
// destructor 0x142b83390.
SettingT<GameSettingCollection> fCombatCoverSuppressiveFireSuppressorWaitTimeMin("fCombatCoverSuppressiveFireSuppressorWaitTimeMin", 0.5f);
}   // namespace ns_init_fCombatCoverSuppressiveFireSuppressorWaitTimeMin

// @f4 0x1429fa8c0
namespace ns_init_fCombatCoverTypeSortDistance {
// src: PC_PDB_2019 0x1429fa8c0: fCombatCoverTypeSortDistance. One definition, two functions: its dynamic initializer 0x1429fa8c0 and its atexit
// destructor 0x142b833d0.
SettingT<GameSettingCollection> fCombatCoverTypeSortDistance("fCombatCoverTypeSortDistance", 32.0f);
}   // namespace ns_init_fCombatCoverTypeSortDistance

// @f4 0x1429fa930
namespace ns_init_fCombatCoverUpdateTime {
// src: PC_PDB_2019 0x1429fa930: fCombatCoverUpdateTime. One definition, two functions: its dynamic initializer 0x1429fa930 and its atexit
// destructor 0x142b83410.
SettingT<GameSettingCollection> fCombatCoverUpdateTime("fCombatCoverUpdateTime", 0.5f);
}   // namespace ns_init_fCombatCoverUpdateTime

// @f4 0x1429fa9a0
namespace ns_init_fCombatCoverWaitCheckLOSTime {
// src: PC_PDB_2019 0x1429fa9a0: fCombatCoverWaitCheckLOSTime. One definition, two functions: its dynamic initializer 0x1429fa9a0 and its atexit
// destructor 0x142b83450.
SettingT<GameSettingCollection> fCombatCoverWaitCheckLOSTime("fCombatCoverWaitCheckLOSTime", 2.0f);
}   // namespace ns_init_fCombatCoverWaitCheckLOSTime

// @f4 0x1429faa10
namespace ns_init_fCombatCoverWaitLookOffsetDistance {
// src: PC_PDB_2019 0x1429faa10: fCombatCoverWaitLookOffsetDistance. One definition, two functions: its dynamic initializer 0x1429faa10 and its atexit
// destructor 0x142b83490.
SettingT<GameSettingCollection> fCombatCoverWaitLookOffsetDistance("fCombatCoverWaitLookOffsetDistance", 32.0f);
}   // namespace ns_init_fCombatCoverWaitLookOffsetDistance

// @f4 0x1429faa80
namespace ns_init_fCombatCoverWaitReloadClipPercentage {
// src: PC_PDB_2019 0x1429faa80: fCombatCoverWaitReloadClipPercentage. One definition, two functions: its dynamic initializer 0x1429faa80 and its atexit
// destructor 0x142b834d0.
SettingT<GameSettingCollection> fCombatCoverWaitReloadClipPercentage("fCombatCoverWaitReloadClipPercentage", 0.75f);
}   // namespace ns_init_fCombatCoverWaitReloadClipPercentage

// @f4 0x1429faaf0
namespace ns_init_fCombatCoverWaitReloadTimeThreshold {
// src: PC_PDB_2019 0x1429faaf0: fCombatCoverWaitReloadTimeThreshold. One definition, two functions: its dynamic initializer 0x1429faaf0 and its atexit
// destructor 0x142b83510.
SettingT<GameSettingCollection> fCombatCoverWaitReloadTimeThreshold("fCombatCoverWaitReloadTimeThreshold", 2.5f);
}   // namespace ns_init_fCombatCoverWaitReloadTimeThreshold

// @f4 0x1429fab60
namespace ns_init_fCombatCoverWaitRetryTime {
// src: PC_PDB_2019 0x1429fab60: fCombatCoverWaitRetryTime. One definition, two functions: its dynamic initializer 0x1429fab60 and its atexit
// destructor 0x142b83550.
SettingT<GameSettingCollection> fCombatCoverWaitRetryTime("fCombatCoverWaitRetryTime", 0.25f);
}   // namespace ns_init_fCombatCoverWaitRetryTime

// @f4 0x1429fac40
namespace ns_init_fCombatCoverWaitTimeMax {
// src: PC_PDB_2019 0x1429fac40: fCombatCoverWaitTimeMax. One definition, two functions: its dynamic initializer 0x1429fac40 and its atexit
// destructor 0x142b835d0.
SettingT<GameSettingCollection> fCombatCoverWaitTimeMax("fCombatCoverWaitTimeMax", 6.0f);
}   // namespace ns_init_fCombatCoverWaitTimeMax

// @f4 0x1429fad20
namespace ns_init_fCombatCoverWaitTimeMin {
// src: PC_PDB_2019 0x1429fad20: fCombatCoverWaitTimeMin. One definition, two functions: its dynamic initializer 0x1429fad20 and its atexit
// destructor 0x142b83650.
SettingT<GameSettingCollection> fCombatCoverWaitTimeMin("fCombatCoverWaitTimeMin", 2.5f);
}   // namespace ns_init_fCombatCoverWaitTimeMin

// @f4 0x1429fae00
namespace ns_init_fCombatCoverWaitTimeVariance {
// src: PC_PDB_2019 0x1429fae00: fCombatCoverWaitTimeVariance. One definition, two functions: its dynamic initializer 0x1429fae00 and its atexit
// destructor 0x142b836d0.
SettingT<GameSettingCollection> fCombatCoverWaitTimeVariance("fCombatCoverWaitTimeVariance", 0.5f);
}   // namespace ns_init_fCombatCoverWaitTimeVariance

// @f4 0x1429fae70
namespace ns_init_fCombatCoveredPathAdvanceCheckDistance {
// src: PC_PDB_2019 0x1429fae70: fCombatCoveredPathAdvanceCheckDistance. One definition, two functions: its dynamic initializer 0x1429fae70 and its atexit
// destructor 0x142b83710.
SettingT<GameSettingCollection> fCombatCoveredPathAdvanceCheckDistance("fCombatCoveredPathAdvanceCheckDistance", 128.0f);
}   // namespace ns_init_fCombatCoveredPathAdvanceCheckDistance

// @f4 0x1429faee0
namespace ns_init_fCombatCoveredPathAdvanceDistance {
// src: PC_PDB_2019 0x1429faee0: fCombatCoveredPathAdvanceDistance. One definition, two functions: its dynamic initializer 0x1429faee0 and its atexit
// destructor 0x142b83750.
SettingT<GameSettingCollection> fCombatCoveredPathAdvanceDistance("fCombatCoveredPathAdvanceDistance", 256.0f);
}   // namespace ns_init_fCombatCoveredPathAdvanceDistance

// @f4 0x1429faf50
namespace ns_init_fCombatCoveredPathAdvancePathCheckDistance {
// src: PC_PDB_2019 0x1429faf50: fCombatCoveredPathAdvancePathCheckDistance. One definition, two functions: its dynamic initializer 0x1429faf50 and its atexit
// destructor 0x142b83790.
SettingT<GameSettingCollection> fCombatCoveredPathAdvancePathCheckDistance("fCombatCoveredPathAdvancePathCheckDistance", 32.0f);
}   // namespace ns_init_fCombatCoveredPathAdvancePathCheckDistance

// @f4 0x1429fafc0
namespace ns_init_fCombatCoveredPathAimDistance {
// src: PC_PDB_2019 0x1429fafc0: fCombatCoveredPathAimDistance. One definition, two functions: its dynamic initializer 0x1429fafc0 and its atexit
// destructor 0x142b837d0.
SettingT<GameSettingCollection> fCombatCoveredPathAimDistance("fCombatCoveredPathAimDistance", 384.0f);
}   // namespace ns_init_fCombatCoveredPathAimDistance

// @f4 0x1429fb030
namespace ns_init_fCombatCoveredPathBacktrackAngle {
// src: PC_PDB_2019 0x1429fb030: fCombatCoveredPathBacktrackAngle. One definition, two functions: its dynamic initializer 0x1429fb030 and its atexit
// destructor 0x142b83810.
SettingT<GameSettingCollection> fCombatCoveredPathBacktrackAngle("fCombatCoveredPathBacktrackAngle", 120.0f);
}   // namespace ns_init_fCombatCoveredPathBacktrackAngle

// @f4 0x1429fb0a0
namespace ns_init_fCombatCoveredPathBacktrackDistance {
// src: PC_PDB_2019 0x1429fb0a0: fCombatCoveredPathBacktrackDistance. One definition, two functions: its dynamic initializer 0x1429fb0a0 and its atexit
// destructor 0x142b83850.
SettingT<GameSettingCollection> fCombatCoveredPathBacktrackDistance("fCombatCoveredPathBacktrackDistance", 64.0f);
}   // namespace ns_init_fCombatCoveredPathBacktrackDistance

// @f4 0x1429fc220
namespace ns_init_fCombatCrouchTimeMin {
// src: PC_PDB_2019 0x1429fc220: fCombatCrouchTimeMin. One definition, two functions: its dynamic initializer 0x1429fc220 and its atexit
// destructor 0x142b84250.
SettingT<GameSettingCollection> fCombatCrouchTimeMin("fCombatCrouchTimeMin", 3.0f);
}   // namespace ns_init_fCombatCrouchTimeMin

// @f4 0x1429fc300
namespace ns_init_fCombatDetectionAttackDuplicateTimeThreshold {
// src: PC_PDB_2019 0x1429fc300: fCombatDetectionAttackDuplicateTimeThreshold. One definition, two functions: its dynamic initializer 0x1429fc300 and its atexit
// destructor 0x142b842d0.
SettingT<GameSettingCollection> fCombatDetectionAttackDuplicateTimeThreshold("fCombatDetectionAttackDuplicateTimeThreshold", 1.0f);
}   // namespace ns_init_fCombatDetectionAttackDuplicateTimeThreshold

// @f4 0x1429fd9c0
namespace ns_init_fCombatEvadeMinDistanceMult {
// src: PC_PDB_2019 0x1429fd9c0: fCombatEvadeMinDistanceMult. One definition, two functions: its dynamic initializer 0x1429fd9c0 and its atexit
// destructor 0x142b84fd0.
SettingT<GameSettingCollection> fCombatEvadeMinDistanceMult("fCombatEvadeMinDistanceMult", 0.5f);
}   // namespace ns_init_fCombatEvadeMinDistanceMult

// @f4 0x1429fdc60
namespace ns_init_fCombatFallbackChanceMin {
// src: PC_PDB_2019 0x1429fdc60: fCombatFallbackChanceMin. One definition, two functions: its dynamic initializer 0x1429fdc60 and its atexit
// destructor 0x142b85150.
SettingT<GameSettingCollection> fCombatFallbackChanceMin("fCombatFallbackChanceMin", 0.0f);
}   // namespace ns_init_fCombatFallbackChanceMin

// @f4 0x1429fdf00
namespace ns_init_fCombatFallbackWaitTimeMin {
// src: PC_PDB_2019 0x1429fdf00: fCombatFallbackWaitTimeMin. One definition, two functions: its dynamic initializer 0x1429fdf00 and its atexit
// destructor 0x142b852d0.
SettingT<GameSettingCollection> fCombatFallbackWaitTimeMin("fCombatFallbackWaitTimeMin", 0.75f);
}   // namespace ns_init_fCombatFallbackWaitTimeMin

// @f4 0x1429fe830
namespace ns_init_fCombatFindPartnerPathingScoreMult {
// src: PC_PDB_2019 0x1429fe830: fCombatFindPartnerPathingScoreMult. One definition, two functions: its dynamic initializer 0x1429fe830 and its atexit
// destructor 0x142b85810.
SettingT<GameSettingCollection> fCombatFindPartnerPathingScoreMult("fCombatFindPartnerPathingScoreMult", 0.25f);
}   // namespace ns_init_fCombatFindPartnerPathingScoreMult

// @f4 0x1429ff0f0
namespace ns_init_fCombatFlankingDistractChanceMin {
// src: PC_PDB_2019 0x1429ff0f0: fCombatFlankingDistractChanceMin. One definition, two functions: its dynamic initializer 0x1429ff0f0 and its atexit
// destructor 0x142b85d10.
SettingT<GameSettingCollection> fCombatFlankingDistractChanceMin("fCombatFlankingDistractChanceMin", 0.33f);
}   // namespace ns_init_fCombatFlankingDistractChanceMin

// @f4 0x1429ff160
namespace ns_init_fCombatFlankingDistractDistanceMax {
// src: PC_PDB_2019 0x1429ff160: fCombatFlankingDistractDistanceMax. One definition, two functions: its dynamic initializer 0x1429ff160 and its atexit
// destructor 0x142b85d50.
SettingT<GameSettingCollection> fCombatFlankingDistractDistanceMax("fCombatFlankingDistractDistanceMax", 512.0f);
}   // namespace ns_init_fCombatFlankingDistractDistanceMax

// @f4 0x1429ffda0
namespace ns_init_fCombatFlankingStepDistanceGoalMultMin {
// src: PC_PDB_2019 0x1429ffda0: fCombatFlankingStepDistanceGoalMultMin. One definition, two functions: its dynamic initializer 0x1429ffda0 and its atexit
// destructor 0x142b86450.
SettingT<GameSettingCollection> fCombatFlankingStepDistanceGoalMultMin("fCombatFlankingStepDistanceGoalMultMin", 0.1f);
}   // namespace ns_init_fCombatFlankingStepDistanceGoalMultMin

// @f4 0x142a00190
namespace ns_init_fCombatFleeCoverDistanceMax {
// src: PC_PDB_2019 0x142a00190: fCombatFleeCoverDistanceMax. One definition, two functions: its dynamic initializer 0x142a00190 and its atexit
// destructor 0x142b86690.
SettingT<GameSettingCollection> fCombatFleeCoverDistanceMax("fCombatFleeCoverDistanceMax", 2048.0f);
}   // namespace ns_init_fCombatFleeCoverDistanceMax

// @f4 0x142a009e0
namespace ns_init_fCombatFlyingAttackTargetDistanceThreshold {
// src: PC_PDB_2019 0x142a009e0: fCombatFlyingAttackTargetDistanceThreshold. One definition, two functions: its dynamic initializer 0x142a009e0 and its atexit
// destructor 0x142b86b50.
SettingT<GameSettingCollection> fCombatFlyingAttackTargetDistanceThreshold("fCombatFlyingAttackTargetDistanceThreshold", 256.0f);
}   // namespace ns_init_fCombatFlyingAttackTargetDistanceThreshold

// @f4 0x142a00dd0
namespace ns_init_fCombatFollowTargetLeaderMatchSpeedTime {
// src: PC_PDB_2019 0x142a00dd0: fCombatFollowTargetLeaderMatchSpeedTime. One definition, two functions: its dynamic initializer 0x142a00dd0 and its atexit
// destructor 0x142b86d90.
SettingT<GameSettingCollection> fCombatFollowTargetLeaderMatchSpeedTime("fCombatFollowTargetLeaderMatchSpeedTime", 1.0f);
}   // namespace ns_init_fCombatFollowTargetLeaderMatchSpeedTime

// @f4 0x142a01620
namespace ns_init_fCombatGroupMemberKilledGlanceTimeMax {
// src: PC_PDB_2019 0x142a01620: fCombatGroupMemberKilledGlanceTimeMax. One definition, two functions: its dynamic initializer 0x142a01620 and its atexit
// destructor 0x142b87250.
SettingT<GameSettingCollection> fCombatGroupMemberKilledGlanceTimeMax("fCombatGroupMemberKilledGlanceTimeMax", 0.67f);
}   // namespace ns_init_fCombatGroupMemberKilledGlanceTimeMax

// @f4 0x142a020a0
namespace ns_init_fCombatHoverStrafeMinHoverTime {
// src: PC_PDB_2019 0x142a020a0: fCombatHoverStrafeMinHoverTime. One definition, two functions: its dynamic initializer 0x142a020a0 and its atexit
// destructor 0x142b87850.
SettingT<GameSettingCollection> fCombatHoverStrafeMinHoverTime("fCombatHoverStrafeMinHoverTime", 0.0f);
}   // namespace ns_init_fCombatHoverStrafeMinHoverTime

// @f4 0x142a02960
namespace ns_init_fCombatInventoryMinEquipTimeStaff {
// src: PC_PDB_2019 0x142a02960: fCombatInventoryMinEquipTimeStaff. One definition, two functions: its dynamic initializer 0x142a02960 and its atexit
// destructor 0x142b87d50.
SettingT<GameSettingCollection> fCombatInventoryMinEquipTimeStaff("fCombatInventoryMinEquipTimeStaff", 5.0f);
}   // namespace ns_init_fCombatInventoryMinEquipTimeStaff

// @f4 0x142a02ff0
namespace ns_init_fCombatInventoryShieldEquipRange {
// src: PC_PDB_2019 0x142a02ff0: fCombatInventoryShieldEquipRange. One definition, two functions: its dynamic initializer 0x142a02ff0 and its atexit
// destructor 0x142b88110.
SettingT<GameSettingCollection> fCombatInventoryShieldEquipRange("fCombatInventoryShieldEquipRange", 256.0f);
}   // namespace ns_init_fCombatInventoryShieldEquipRange

// @f4 0x142a030d0
namespace ns_init_fCombatInventoryTorchEquipRange {
// src: PC_PDB_2019 0x142a030d0: fCombatInventoryTorchEquipRange. One definition, two functions: its dynamic initializer 0x142a030d0 and its atexit
// destructor 0x142b88190.
SettingT<GameSettingCollection> fCombatInventoryTorchEquipRange("fCombatInventoryTorchEquipRange", 256.0f);
}   // namespace ns_init_fCombatInventoryTorchEquipRange

// @f4 0x142a03140
namespace ns_init_fCombatLandingAvoidActorRadius {
// src: PC_PDB_2019 0x142a03140: fCombatLandingAvoidActorRadius. One definition, two functions: its dynamic initializer 0x142a03140 and its atexit
// destructor 0x142b881d0.
SettingT<GameSettingCollection> fCombatLandingAvoidActorRadius("fCombatLandingAvoidActorRadius", 64.0f);
}   // namespace ns_init_fCombatLandingAvoidActorRadius

// @f4 0x142a03ae0
namespace ns_init_fCombatMagicDualCastChance {
// src: PC_PDB_2019 0x142a03ae0: fCombatMagicDualCastChance. One definition, two functions: its dynamic initializer 0x142a03ae0 and its atexit
// destructor 0x142b88750.
SettingT<GameSettingCollection> fCombatMagicDualCastChance("fCombatMagicDualCastChance", 0.33f);
}   // namespace ns_init_fCombatMagicDualCastChance

// @f4 0x142a03b50
namespace ns_init_fCombatMagicDualCastInterruptTime {
// src: PC_PDB_2019 0x142a03b50: fCombatMagicDualCastInterruptTime. One definition, two functions: its dynamic initializer 0x142a03b50 and its atexit
// destructor 0x142b88790.
SettingT<GameSettingCollection> fCombatMagicDualCastInterruptTime("fCombatMagicDualCastInterruptTime", 2.5f);
}   // namespace ns_init_fCombatMagicDualCastInterruptTime

// @f4 0x142a03bc0
namespace ns_init_fCombatMagicImmediateAimVariance {
// src: PC_PDB_2019 0x142a03bc0: fCombatMagicImmediateAimVariance. One definition, two functions: its dynamic initializer 0x142a03bc0 and its atexit
// destructor 0x142b887d0.
SettingT<GameSettingCollection> fCombatMagicImmediateAimVariance("fCombatMagicImmediateAimVariance", 0.5f);
}   // namespace ns_init_fCombatMagicImmediateAimVariance

// @f4 0x142a03c30
namespace ns_init_fCombatMagicInvisibilityDistance {
// src: PC_PDB_2019 0x142a03c30: fCombatMagicInvisibilityDistance. One definition, two functions: its dynamic initializer 0x142a03c30 and its atexit
// destructor 0x142b88810.
SettingT<GameSettingCollection> fCombatMagicInvisibilityDistance("fCombatMagicInvisibilityDistance", 1024.0f);
}   // namespace ns_init_fCombatMagicInvisibilityDistance

// @f4 0x142a04410
namespace ns_init_fCombatMagicUsePotionWaitTime {
// src: PC_PDB_2019 0x142a04410: fCombatMagicUsePotionWaitTime. One definition, two functions: its dynamic initializer 0x142a04410 and its atexit
// destructor 0x142b88c90.
SettingT<GameSettingCollection> fCombatMagicUsePotionWaitTime("fCombatMagicUsePotionWaitTime", 3.0f);
}   // namespace ns_init_fCombatMagicUsePotionWaitTime

// @f4 0x142a04480
namespace ns_init_fCombatMagicWardAttackRangeDistance {
// src: PC_PDB_2019 0x142a04480: fCombatMagicWardAttackRangeDistance. One definition, two functions: its dynamic initializer 0x142a04480 and its atexit
// destructor 0x142b88cd0.
SettingT<GameSettingCollection> fCombatMagicWardAttackRangeDistance("fCombatMagicWardAttackRangeDistance", 384.0f);
}   // namespace ns_init_fCombatMagicWardAttackRangeDistance

// @f4 0x142a05130
namespace ns_init_fCombatMaintainOptimalRangeSwitchDirectionThresholdAngle {
// src: PC_PDB_2019 0x142a05130: fCombatMaintainOptimalRangeSwitchDirectionThresholdAngle. One definition, two functions: its dynamic initializer 0x142a05130 and its atexit
// destructor 0x142b89410.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeSwitchDirectionThresholdAngle("fCombatMaintainOptimalRangeSwitchDirectionThresholdAngle", 1.0f);
}   // namespace ns_init_fCombatMaintainOptimalRangeSwitchDirectionThresholdAngle

// @f4 0x142a05280
namespace ns_init_fCombatMaximumOptimalRangeMultMid {
// src: PC_PDB_2019 0x142a05280: fCombatMaximumOptimalRangeMultMid. One definition, two functions: its dynamic initializer 0x142a05280 and its atexit
// destructor 0x142b894d0.
SettingT<GameSettingCollection> fCombatMaximumOptimalRangeMultMid("fCombatMaximumOptimalRangeMultMid", 1.0f);
}   // namespace ns_init_fCombatMaximumOptimalRangeMultMid

// @f4 0x142a052f0
namespace ns_init_fCombatMaximumOptimalRangeMultMin {
// src: PC_PDB_2019 0x142a052f0: fCombatMaximumOptimalRangeMultMin. One definition, two functions: its dynamic initializer 0x142a052f0 and its atexit
// destructor 0x142b89510.
SettingT<GameSettingCollection> fCombatMaximumOptimalRangeMultMin("fCombatMaximumOptimalRangeMultMin", 0.67f);
}   // namespace ns_init_fCombatMaximumOptimalRangeMultMin

// @f4 0x142a054b0
namespace ns_init_fCombatMeleeIdleTime {
// src: PC_PDB_2019 0x142a054b0: fCombatMeleeIdleTime. One definition, two functions: its dynamic initializer 0x142a054b0 and its atexit
// destructor 0x142b89610.
SettingT<GameSettingCollection> fCombatMeleeIdleTime("fCombatMeleeIdleTime", 0.25f);
}   // namespace ns_init_fCombatMeleeIdleTime

// @f4 0x142a05600
namespace ns_init_fCombatOffensiveBashChanceMax {
// src: PC_PDB_2019 0x142a05600: fCombatOffensiveBashChanceMax. One definition, two functions: its dynamic initializer 0x142a05600 and its atexit
// destructor 0x142b896d0.
SettingT<GameSettingCollection> fCombatOffensiveBashChanceMax("fCombatOffensiveBashChanceMax", 0.05f);
}   // namespace ns_init_fCombatOffensiveBashChanceMax

// @f4 0x142a05670
namespace ns_init_fCombatOffensiveBashChanceMin {
// src: PC_PDB_2019 0x142a05670: fCombatOffensiveBashChanceMin. One definition, two functions: its dynamic initializer 0x142a05670 and its atexit
// destructor 0x142b89710.
SettingT<GameSettingCollection> fCombatOffensiveBashChanceMin("fCombatOffensiveBashChanceMin", 0.0f);
}   // namespace ns_init_fCombatOffensiveBashChanceMin

// @f4 0x142a057c0
namespace ns_init_fCombatOptimalActiveMinRangeMult {
// src: PC_PDB_2019 0x142a057c0: fCombatOptimalActiveMinRangeMult. One definition, two functions: its dynamic initializer 0x142a057c0 and its atexit
// destructor 0x142b897d0.
SettingT<GameSettingCollection> fCombatOptimalActiveMinRangeMult("fCombatOptimalActiveMinRangeMult", 0.33f);
}   // namespace ns_init_fCombatOptimalActiveMinRangeMult

// @f4 0x142a05980
namespace ns_init_fCombatOptimalActiveMinimumRangeMin {
// src: PC_PDB_2019 0x142a05980: fCombatOptimalActiveMinimumRangeMin. One definition, two functions: its dynamic initializer 0x142a05980 and its atexit
// destructor 0x142b898d0.
SettingT<GameSettingCollection> fCombatOptimalActiveMinimumRangeMin("fCombatOptimalActiveMinimumRangeMin", 384.0f);
}   // namespace ns_init_fCombatOptimalActiveMinimumRangeMin

// @f4 0x142a06be0
namespace ns_init_fCombatPathingRefLocationUpdateTimeDistanceMax {
// src: PC_PDB_2019 0x142a06be0: fCombatPathingRefLocationUpdateTimeDistanceMax. One definition, two functions: its dynamic initializer 0x142a06be0 and its atexit
// destructor 0x142b8a350.
SettingT<GameSettingCollection> fCombatPathingRefLocationUpdateTimeDistanceMax("fCombatPathingRefLocationUpdateTimeDistanceMax", 4096.0f);
}   // namespace ns_init_fCombatPathingRefLocationUpdateTimeDistanceMax

// @f4 0x142a06c50
namespace ns_init_fCombatPathingRefLocationUpdateTimeDistanceMin {
// src: PC_PDB_2019 0x142a06c50: fCombatPathingRefLocationUpdateTimeDistanceMin. One definition, two functions: its dynamic initializer 0x142a06c50 and its atexit
// destructor 0x142b8a390.
SettingT<GameSettingCollection> fCombatPathingRefLocationUpdateTimeDistanceMin("fCombatPathingRefLocationUpdateTimeDistanceMin", 1024.0f);
}   // namespace ns_init_fCombatPathingRefLocationUpdateTimeDistanceMin

// @f4 0x142a06d30
namespace ns_init_fCombatPathingRefLocationUpdateTimeMin {
// src: PC_PDB_2019 0x142a06d30: fCombatPathingRefLocationUpdateTimeMin. One definition, two functions: its dynamic initializer 0x142a06d30 and its atexit
// destructor 0x142b8a410.
SettingT<GameSettingCollection> fCombatPathingRefLocationUpdateTimeMin("fCombatPathingRefLocationUpdateTimeMin", 0.25f);
}   // namespace ns_init_fCombatPathingRefLocationUpdateTimeMin

// @f4 0x142a06e80
namespace ns_init_fCombatPathingSpeedValueFastRun {
// src: PC_PDB_2019 0x142a06e80: fCombatPathingSpeedValueFastRun. One definition, two functions: its dynamic initializer 0x142a06e80 and its atexit
// destructor 0x142b8a4d0.
SettingT<GameSettingCollection> fCombatPathingSpeedValueFastRun("fCombatPathingSpeedValueFastRun", 2.25f);
}   // namespace ns_init_fCombatPathingSpeedValueFastRun

// @f4 0x142a070b0
namespace ns_init_fCombatPathingSpeedValueSlowRun {
// src: PC_PDB_2019 0x142a070b0: fCombatPathingSpeedValueSlowRun. One definition, two functions: its dynamic initializer 0x142a070b0 and its atexit
// destructor 0x142b8a610.
SettingT<GameSettingCollection> fCombatPathingSpeedValueSlowRun("fCombatPathingSpeedValueSlowRun", 1.66f);
}   // namespace ns_init_fCombatPathingSpeedValueSlowRun

// @f4 0x142a07120
namespace ns_init_fCombatPathingSpeedValueWalk {
// src: PC_PDB_2019 0x142a07120: fCombatPathingSpeedValueWalk. One definition, two functions: its dynamic initializer 0x142a07120 and its atexit
// destructor 0x142b8a650.
SettingT<GameSettingCollection> fCombatPathingSpeedValueWalk("fCombatPathingSpeedValueWalk", 1.0f);
}   // namespace ns_init_fCombatPathingSpeedValueWalk

// @f4 0x142a07190
namespace ns_init_fCombatPathingStartRayCastPathDistance {
// src: PC_PDB_2019 0x142a07190: fCombatPathingStartRayCastPathDistance. One definition, two functions: its dynamic initializer 0x142a07190 and its atexit
// destructor 0x142b8a690.
SettingT<GameSettingCollection> fCombatPathingStartRayCastPathDistance("fCombatPathingStartRayCastPathDistance", 512.0f);
}   // namespace ns_init_fCombatPathingStartRayCastPathDistance

// @f4 0x142a07350
namespace ns_init_fCombatPathingStraightPathIntervalDistance {
// src: PC_PDB_2019 0x142a07350: fCombatPathingStraightPathIntervalDistance. One definition, two functions: its dynamic initializer 0x142a07350 and its atexit
// destructor 0x142b8a790.
SettingT<GameSettingCollection> fCombatPathingStraightPathIntervalDistance("fCombatPathingStraightPathIntervalDistance", 32.0f);
}   // namespace ns_init_fCombatPathingStraightPathIntervalDistance

// @f4 0x142a07eb0
namespace ns_init_fCombatPositionAngleBuffer {
// src: PC_PDB_2019 0x142a07eb0: fCombatPositionAngleBuffer. One definition, two functions: its dynamic initializer 0x142a07eb0 and its atexit
// destructor 0x142b8ae10.
SettingT<GameSettingCollection> fCombatPositionAngleBuffer("fCombatPositionAngleBuffer", 0.25f);
}   // namespace ns_init_fCombatPositionAngleBuffer

// @f4 0x142a08230
namespace ns_init_fCombatRangedBowAttackChanceLastAttackBonus {
// src: PC_PDB_2019 0x142a08230: fCombatRangedBowAttackChanceLastAttackBonus. One definition, two functions: its dynamic initializer 0x142a08230 and its atexit
// destructor 0x142b8b010.
SettingT<GameSettingCollection> fCombatRangedBowAttackChanceLastAttackBonus("fCombatRangedBowAttackChanceLastAttackBonus", 0.5f);
}   // namespace ns_init_fCombatRangedBowAttackChanceLastAttackBonus

// @f4 0x142a08540
namespace ns_init_fCombatRangedBowAttackHoldTimeMinDistance {
// src: PC_PDB_2019 0x142a08540: fCombatRangedBowAttackHoldTimeMinDistance. One definition, two functions: its dynamic initializer 0x142a08540 and its atexit
// destructor 0x142b8b1d0.
SettingT<GameSettingCollection> fCombatRangedBowAttackHoldTimeMinDistance("fCombatRangedBowAttackHoldTimeMinDistance", 256.0f);
}   // namespace ns_init_fCombatRangedBowAttackHoldTimeMinDistance

// @f4 0x142a08700
namespace ns_init_fCombatRangedGrenadeExplosionRadiusPower {
// src: PC_PDB_2019 0x142a08700: fCombatRangedGrenadeExplosionRadiusPower. One definition, two functions: its dynamic initializer 0x142a08700 and its atexit
// destructor 0x142b8b2d0.
SettingT<GameSettingCollection> fCombatRangedGrenadeExplosionRadiusPower("fCombatRangedGrenadeExplosionRadiusPower", 0.25f);
}   // namespace ns_init_fCombatRangedGrenadeExplosionRadiusPower

// @f4 0x142a08f50
namespace ns_init_fCombatRangedGrenadeThrowChanceMultTimeMin {
// src: PC_PDB_2019 0x142a08f50: fCombatRangedGrenadeThrowChanceMultTimeMin. One definition, two functions: its dynamic initializer 0x142a08f50 and its atexit
// destructor 0x142b8b790.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultTimeMin("fCombatRangedGrenadeThrowChanceMultTimeMin", 7.5f);
}   // namespace ns_init_fCombatRangedGrenadeThrowChanceMultTimeMin

// @f4 0x142a09030
namespace ns_init_fCombatRangedGrenadeThrowGroupDelay {
// src: PC_PDB_2019 0x142a09030: fCombatRangedGrenadeThrowGroupDelay. One definition, two functions: its dynamic initializer 0x142a09030 and its atexit
// destructor 0x142b8b810.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowGroupDelay("fCombatRangedGrenadeThrowGroupDelay", 5.0f);
}   // namespace ns_init_fCombatRangedGrenadeThrowGroupDelay

// @f4 0x142a09110
namespace ns_init_fCombatRangedGrenadeThrowUnreachableDelay {
// src: PC_PDB_2019 0x142a09110: fCombatRangedGrenadeThrowUnreachableDelay. One definition, two functions: its dynamic initializer 0x142a09110 and its atexit
// destructor 0x142b8b890.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowUnreachableDelay("fCombatRangedGrenadeThrowUnreachableDelay", 2.5f);
}   // namespace ns_init_fCombatRangedGrenadeThrowUnreachableDelay

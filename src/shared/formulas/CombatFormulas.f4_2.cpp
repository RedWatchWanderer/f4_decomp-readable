// Functions of shared/formulas/CombatFormulas in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b99770
namespace ns_atexit_fPhysicalMinDamageReduction {
// src: PC_PDB_2019 0x142a219a0: fPhysicalMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a219a0 and its atexit
// destructor 0x142b99770.
SettingT<GameSettingCollection> fPhysicalMinDamageReduction("fPhysicalMinDamageReduction", 0.01f);
}   // namespace ns_atexit_fPhysicalMinDamageReduction

// @f4 0x142b997b0
namespace ns_atexit_fPhysicsDamage1Damage {
// src: PC_PDB_2019 0x142a21a10: fPhysicsDamage1Damage. One definition, two functions: its dynamic initializer 0x142a21a10 and its atexit
// destructor 0x142b997b0.
SettingT<GameSettingCollection> fPhysicsDamage1Damage("fPhysicsDamage1Damage", 1.0f);
}   // namespace ns_atexit_fPhysicsDamage1Damage

// @f4 0x142b997f0
namespace ns_atexit_fPhysicsDamage1Mass {
// src: PC_PDB_2019 0x142a21a80: fPhysicsDamage1Mass. One definition, two functions: its dynamic initializer 0x142a21a80 and its atexit
// destructor 0x142b997f0.
SettingT<GameSettingCollection> fPhysicsDamage1Mass("fPhysicsDamage1Mass", 10.0f);
}   // namespace ns_atexit_fPhysicsDamage1Mass

// @f4 0x142b99830
namespace ns_atexit_fPhysicsDamage2Damage {
// src: PC_PDB_2019 0x142a21af0: fPhysicsDamage2Damage. One definition, two functions: its dynamic initializer 0x142a21af0 and its atexit
// destructor 0x142b99830.
SettingT<GameSettingCollection> fPhysicsDamage2Damage("fPhysicsDamage2Damage", 5.0f);
}   // namespace ns_atexit_fPhysicsDamage2Damage

// @f4 0x142b99870
namespace ns_atexit_fPhysicsDamage2Mass {
// src: PC_PDB_2019 0x142a21b60: fPhysicsDamage2Mass. One definition, two functions: its dynamic initializer 0x142a21b60 and its atexit
// destructor 0x142b99870.
SettingT<GameSettingCollection> fPhysicsDamage2Mass("fPhysicsDamage2Mass", 50.0f);
}   // namespace ns_atexit_fPhysicsDamage2Mass

// @f4 0x142b998b0
namespace ns_atexit_fPhysicsDamage3Damage {
// src: PC_PDB_2019 0x142a21bd0: fPhysicsDamage3Damage. One definition, two functions: its dynamic initializer 0x142a21bd0 and its atexit
// destructor 0x142b998b0.
SettingT<GameSettingCollection> fPhysicsDamage3Damage("fPhysicsDamage3Damage", 10.0f);
}   // namespace ns_atexit_fPhysicsDamage3Damage

// @f4 0x142b998f0
namespace ns_atexit_fPhysicsDamage3Mass {
// src: PC_PDB_2019 0x142a21c40: fPhysicsDamage3Mass. One definition, two functions: its dynamic initializer 0x142a21c40 and its atexit
// destructor 0x142b998f0.
SettingT<GameSettingCollection> fPhysicsDamage3Mass("fPhysicsDamage3Mass", 100.0f);
}   // namespace ns_atexit_fPhysicsDamage3Mass

// @f4 0x142b99930
namespace ns_atexit_fPhysicsDamageSpeedBase {
// src: PC_PDB_2019 0x142a21cb0: fPhysicsDamageSpeedBase. One definition, two functions: its dynamic initializer 0x142a21cb0 and its atexit
// destructor 0x142b99930.
SettingT<GameSettingCollection> fPhysicsDamageSpeedBase("fPhysicsDamageSpeedBase", 1.0f);
}   // namespace ns_atexit_fPhysicsDamageSpeedBase

// @f4 0x142b99970
namespace ns_atexit_fPhysicsDamageSpeedMin {
// src: PC_PDB_2019 0x142a21d20: fPhysicsDamageSpeedMin. One definition, two functions: its dynamic initializer 0x142a21d20 and its atexit
// destructor 0x142b99970.
SettingT<GameSettingCollection> fPhysicsDamageSpeedMin("fPhysicsDamageSpeedMin", 500.0f);
}   // namespace ns_atexit_fPhysicsDamageSpeedMin

// @f4 0x142b999b0
namespace ns_atexit_fPhysicsDamageSpeedMult {
// src: PC_PDB_2019 0x142a21d90: fPhysicsDamageSpeedMult. One definition, two functions: its dynamic initializer 0x142a21d90 and its atexit
// destructor 0x142b999b0.
SettingT<GameSettingCollection> fPhysicsDamageSpeedMult("fPhysicsDamageSpeedMult", 0.0001f);
}   // namespace ns_atexit_fPhysicsDamageSpeedMult

// @f4 0x142b999f0
namespace ns_atexit_fPickupItemDistanceFudge {
// src: PC_PDB_2019 0x142a21e00: fPickupItemDistanceFudge. One definition, two functions: its dynamic initializer 0x142a21e00 and its atexit
// destructor 0x142b999f0.
SettingT<GameSettingCollection> fPickupItemDistanceFudge("fPickupItemDistanceFudge", 32.0f);
}   // namespace ns_atexit_fPickupItemDistanceFudge

// @f4 0x142b99a30
namespace ns_atexit_fPickupWeaponDisarmedDistanceMult {
// src: PC_PDB_2019 0x142a21e70: fPickupWeaponDisarmedDistanceMult. One definition, two functions: its dynamic initializer 0x142a21e70 and its atexit
// destructor 0x142b99a30.
SettingT<GameSettingCollection> fPickupWeaponDisarmedDistanceMult("fDisarmedPickupWeaponDistanceMult", 2.0f);
}   // namespace ns_atexit_fPickupWeaponDisarmedDistanceMult

// @f4 0x142b99a70
namespace ns_atexit_fPickupWeaponDistanceMinMaxDPSMult {
// src: PC_PDB_2019 0x142a21ee0: fPickupWeaponDistanceMinMaxDPSMult. One definition, two functions: its dynamic initializer 0x142a21ee0 and its atexit
// destructor 0x142b99a70.
SettingT<GameSettingCollection> fPickupWeaponDistanceMinMaxDPSMult("fPickupWeaponDistanceMinMaxDPSMult", 5.0f);
}   // namespace ns_atexit_fPickupWeaponDistanceMinMaxDPSMult

// @f4 0x142b99ab0
namespace ns_atexit_fPickupWeaponMeleeDistanceMax {
// src: PC_PDB_2019 0x142a21f50: fPickupWeaponMeleeDistanceMax. One definition, two functions: its dynamic initializer 0x142a21f50 and its atexit
// destructor 0x142b99ab0.
SettingT<GameSettingCollection> fPickupWeaponMeleeDistanceMax("fPickupWeaponMeleeDistanceMax", 1024.0f);
}   // namespace ns_atexit_fPickupWeaponMeleeDistanceMax

// @f4 0x142b99af0
namespace ns_atexit_fPickupWeaponMeleeDistanceMin {
// src: PC_PDB_2019 0x142a21fc0: fPickupWeaponMeleeDistanceMin. One definition, two functions: its dynamic initializer 0x142a21fc0 and its atexit
// destructor 0x142b99af0.
SettingT<GameSettingCollection> fPickupWeaponMeleeDistanceMin("fPickupWeaponMeleeDistanceMin", 256.0f);
}   // namespace ns_atexit_fPickupWeaponMeleeDistanceMin

// @f4 0x142b99b30
namespace ns_atexit_fPickupWeaponMeleeWeaponDPSMult {
// src: PC_PDB_2019 0x142a22030: fPickupWeaponMeleeWeaponDPSMult. One definition, two functions: its dynamic initializer 0x142a22030 and its atexit
// destructor 0x142b99b30.
SettingT<GameSettingCollection> fPickupWeaponMeleeWeaponDPSMult("fPickupWeaponMeleeWeaponDPSMult", 0.5f);
}   // namespace ns_atexit_fPickupWeaponMeleeWeaponDPSMult

// @f4 0x142b99b70
namespace ns_atexit_fPickupWeaponMinDPSImprovementPercent {
// src: PC_PDB_2019 0x142a220a0: fPickupWeaponMinDPSImprovementPercent. One definition, two functions: its dynamic initializer 0x142a220a0 and its atexit
// destructor 0x142b99b70.
SettingT<GameSettingCollection> fPickupWeaponMinDPSImprovementPercent("fPickupWeaponMinDPSImprovementPercent", 0.5f);
}   // namespace ns_atexit_fPickupWeaponMinDPSImprovementPercent

// @f4 0x142b99bb0
namespace ns_atexit_fPickupWeaponRangedDistanceMax {
// src: PC_PDB_2019 0x142a22110: fPickupWeaponRangedDistanceMax. One definition, two functions: its dynamic initializer 0x142a22110 and its atexit
// destructor 0x142b99bb0.
SettingT<GameSettingCollection> fPickupWeaponRangedDistanceMax("fPickupWeaponRangedDistanceMax", 2048.0f);
}   // namespace ns_atexit_fPickupWeaponRangedDistanceMax

// @f4 0x142b99bf0
namespace ns_atexit_fPickupWeaponRangedDistanceMin {
// src: PC_PDB_2019 0x142a22180: fPickupWeaponRangedDistanceMin. One definition, two functions: its dynamic initializer 0x142a22180 and its atexit
// destructor 0x142b99bf0.
SettingT<GameSettingCollection> fPickupWeaponRangedDistanceMin("fPickupWeaponRangedDistanceMin", 512.0f);
}   // namespace ns_atexit_fPickupWeaponRangedDistanceMin

// @f4 0x142b99c30
namespace ns_atexit_fPickupWeaponRangedMeleeDPSRatioThreshold {
// src: PC_PDB_2019 0x142a221f0: fPickupWeaponRangedMeleeDPSRatioThreshold. One definition, two functions: its dynamic initializer 0x142a221f0 and its atexit
// destructor 0x142b99c30.
SettingT<GameSettingCollection> fPickupWeaponRangedMeleeDPSRatioThreshold("fPickupWeaponRangedMeleeDPSRatioThreshold", 0.5f);
}   // namespace ns_atexit_fPickupWeaponRangedMeleeDPSRatioThreshold

// @f4 0x142b99c70
namespace ns_atexit_fPickupWeaponTargetUnreachableDistanceMult {
// src: PC_PDB_2019 0x142a22260: fPickupWeaponTargetUnreachableDistanceMult. One definition, two functions: its dynamic initializer 0x142a22260 and its atexit
// destructor 0x142b99c70.
SettingT<GameSettingCollection> fPickupWeaponTargetUnreachableDistanceMult("fPickupWeaponTargetUnreachableDistanceMult", 4.0f);
}   // namespace ns_atexit_fPickupWeaponTargetUnreachableDistanceMult

// @f4 0x142b99cb0
namespace ns_atexit_fPickupWeaponUnarmedDistanceMax {
// src: PC_PDB_2019 0x142a222d0: fPickupWeaponUnarmedDistanceMax. One definition, two functions: its dynamic initializer 0x142a222d0 and its atexit
// destructor 0x142b99cb0.
SettingT<GameSettingCollection> fPickupWeaponUnarmedDistanceMax("fPickupWeaponUnarmedDistanceMax", 2048.0f);
}   // namespace ns_atexit_fPickupWeaponUnarmedDistanceMax

// @f4 0x142b99cf0
namespace ns_atexit_fPickupWeaponUnarmedDistanceMin {
// src: PC_PDB_2019 0x142a22340: fPickupWeaponUnarmedDistanceMin. One definition, two functions: its dynamic initializer 0x142a22340 and its atexit
// destructor 0x142b99cf0.
SettingT<GameSettingCollection> fPickupWeaponUnarmedDistanceMin("fPickupWeaponUnarmedDistanceMin", 256.0f);
}   // namespace ns_atexit_fPickupWeaponUnarmedDistanceMin

// @f4 0x142b99d30
namespace ns_atexit_fPlayerCoverGunBlockedDistance {
// src: PC_PDB_2019 0x142a223b0: fPlayerCoverGunBlockedDistance. One definition, two functions: its dynamic initializer 0x142a223b0 and its atexit
// destructor 0x142b99d30.
SettingT<GameSettingCollection> fPlayerCoverGunBlockedDistance("fPlayerCoverGunBlockedDistance", 96.0f);
}   // namespace ns_atexit_fPlayerCoverGunBlockedDistance

// @f4 0x142b99d70
namespace ns_atexit_fPlayerCoverGunDownDelayTime {
// src: PC_PDB_2019 0x142a22420: fPlayerCoverGunDownDelayTime. One definition, two functions: its dynamic initializer 0x142a22420 and its atexit
// destructor 0x142b99d70.
SettingT<GameSettingCollection> fPlayerCoverGunDownDelayTime("fPlayerCoverGunDownDelayTime", 0.25f);
}   // namespace ns_atexit_fPlayerCoverGunDownDelayTime

// @f4 0x142b99db0
namespace ns_atexit_fPlayerCoverGunUpDelayTime {
// src: PC_PDB_2019 0x142a22490: fPlayerCoverGunUpDelayTime. One definition, two functions: its dynamic initializer 0x142a22490 and its atexit
// destructor 0x142b99db0.
SettingT<GameSettingCollection> fPlayerCoverGunUpDelayTime("fPlayerCoverGunUpDelayTime", 0.1f);
}   // namespace ns_atexit_fPlayerCoverGunUpDelayTime

// @f4 0x142b99df0
namespace ns_atexit_fPlayerCoverMoveHeightCheck {
// src: PC_PDB_2019 0x142a22500: fPlayerCoverMoveHeightCheck. One definition, two functions: its dynamic initializer 0x142a22500 and its atexit
// destructor 0x142b99df0.
SettingT<GameSettingCollection> fPlayerCoverMoveHeightCheck("fPlayerCoverMoveHeightCheck", 32.0f);
}   // namespace ns_atexit_fPlayerCoverMoveHeightCheck

// @f4 0x142b99e30
namespace ns_atexit_fPlayerCoverPeekBufferDistance {
// src: PC_PDB_2019 0x142a22570: fPlayerCoverPeekBufferDistance. One definition, two functions: its dynamic initializer 0x142a22570 and its atexit
// destructor 0x142b99e30.
SettingT<GameSettingCollection> fPlayerCoverPeekBufferDistance("fPlayerCoverPeekBufferDistance", 4.0f);
}   // namespace ns_atexit_fPlayerCoverPeekBufferDistance

// @f4 0x142b99e70
namespace ns_atexit_fPlayerCoverPeekIntervalDistance {
// src: PC_PDB_2019 0x142a225e0: fPlayerCoverPeekIntervalDistance. One definition, two functions: its dynamic initializer 0x142a225e0 and its atexit
// destructor 0x142b99e70.
SettingT<GameSettingCollection> fPlayerCoverPeekIntervalDistance("fPlayerCoverPeekIntervalDistance", 8.0f);
}   // namespace ns_atexit_fPlayerCoverPeekIntervalDistance

// @f4 0x142b99eb0
namespace ns_atexit_fPlayerCoverPeekLOFDistance {
// src: PC_PDB_2019 0x142a22650: fPlayerCoverPeekLOFDistance. One definition, two functions: its dynamic initializer 0x142a22650 and its atexit
// destructor 0x142b99eb0.
SettingT<GameSettingCollection> fPlayerCoverPeekLOFDistance("fPlayerCoverPeekLOFDistance", 256.0f);
}   // namespace ns_atexit_fPlayerCoverPeekLOFDistance

// @f4 0x142b99ef0
namespace ns_atexit_fPlayerCoverPeekMaxMovementDistance {
// src: PC_PDB_2019 0x142a226c0: fPlayerCoverPeekMaxMovementDistance. One definition, two functions: its dynamic initializer 0x142a226c0 and its atexit
// destructor 0x142b99ef0.
SettingT<GameSettingCollection> fPlayerCoverPeekMaxMovementDistance("fPlayerCoverPeekMaxMovementDistance", 16.0f);
}   // namespace ns_atexit_fPlayerCoverPeekMaxMovementDistance

// @f4 0x142b99f30
namespace ns_atexit_fPlayerCoverPeekTime {
// src: PC_PDB_2019 0x142a22730: fPlayerCoverPeekTime. One definition, two functions: its dynamic initializer 0x142a22730 and its atexit
// destructor 0x142b99f30.
SettingT<GameSettingCollection> fPlayerCoverPeekTime("fPlayerCoverPeekTime", 0.25f);
}   // namespace ns_atexit_fPlayerCoverPeekTime

// @f4 0x142b99f70
namespace ns_atexit_fPlayerCoverUpdateGunBlockedTime {
// src: PC_PDB_2019 0x142a227a0: fPlayerCoverUpdateGunBlockedTime. One definition, two functions: its dynamic initializer 0x142a227a0 and its atexit
// destructor 0x142b99f70.
SettingT<GameSettingCollection> fPlayerCoverUpdateGunBlockedTime("fPlayerCoverUpdateGunBlockedTime", 0.1f);
}   // namespace ns_atexit_fPlayerCoverUpdateGunBlockedTime

// @f4 0x142b99fb0
namespace ns_atexit_fPlayerDialogueGunDownAimConeAngle {
// src: PC_PDB_2019 0x142a22810: fPlayerDialogueGunDownAimConeAngle. One definition, two functions: its dynamic initializer 0x142a22810 and its atexit
// destructor 0x142b99fb0.
SettingT<GameSettingCollection> fPlayerDialogueGunDownAimConeAngle("fPlayerDialogueGunDownAimConeAngle", 90.0f);
}   // namespace ns_atexit_fPlayerDialogueGunDownAimConeAngle

// @f4 0x142b99ff0
namespace ns_atexit_fPlayerDialogueGunDownDistance {
// src: PC_PDB_2019 0x142a22880: fPlayerDialogueGunDownDistance. One definition, two functions: its dynamic initializer 0x142a22880 and its atexit
// destructor 0x142b99ff0.
SettingT<GameSettingCollection> fPlayerDialogueGunDownDistance("fPlayerDialogueGunDownDistance", 192.0f);
}   // namespace ns_atexit_fPlayerDialogueGunDownDistance

// @f4 0x142b9a030
namespace ns_atexit_fPlayerTargetCombatDistance {
// src: PC_PDB_2019 0x142a228f0: fPlayerTargetCombatDistance. One definition, two functions: its dynamic initializer 0x142a228f0 and its atexit
// destructor 0x142b9a030.
SettingT<GameSettingCollection> fPlayerTargetCombatDistance("fPlayerTargetCombatDistance", 3000.0f);
}   // namespace ns_atexit_fPlayerTargetCombatDistance

// @f4 0x142b9a070
namespace ns_atexit_fPoisonArmorBase {
// src: PC_PDB_2019 0x142a22960: fPoisonArmorBase. One definition, two functions: its dynamic initializer 0x142a22960 and its atexit
// destructor 0x142b9a070.
SettingT<GameSettingCollection> fPoisonArmorBase("fPoisonArmorBase", 0.0f);
}   // namespace ns_atexit_fPoisonArmorBase

// @f4 0x142b9a0b0
namespace ns_atexit_fPoisonArmorDmgReductionExp {
// src: PC_PDB_2019 0x142a229d0: fPoisonArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a229d0 and its atexit
// destructor 0x142b9a0b0.
SettingT<GameSettingCollection> fPoisonArmorDmgReductionExp("fPoisonArmorDmgReductionExp", 0.5f);
}   // namespace ns_atexit_fPoisonArmorDmgReductionExp

// @f4 0x142b9a0f0
namespace ns_atexit_fPoisonArmorFactor {
// src: PC_PDB_2019 0x142a22a40: fPoisonArmorFactor. One definition, two functions: its dynamic initializer 0x142a22a40 and its atexit
// destructor 0x142b9a0f0.
SettingT<GameSettingCollection> fPoisonArmorFactor("fPoisonArmorFactor", 1.0f);
}   // namespace ns_atexit_fPoisonArmorFactor

// @f4 0x142b9a130
namespace ns_atexit_fPoisonDamageBase {
// src: PC_PDB_2019 0x142a22ab0: fPoisonDamageBase. One definition, two functions: its dynamic initializer 0x142a22ab0 and its atexit
// destructor 0x142b9a130.
SettingT<GameSettingCollection> fPoisonDamageBase("fPoisonDamageBase", 0.0f);
}   // namespace ns_atexit_fPoisonDamageBase

// @f4 0x142b9a170
namespace ns_atexit_fPoisonDamageFactor {
// src: PC_PDB_2019 0x142a22b20: fPoisonDamageFactor. One definition, two functions: its dynamic initializer 0x142a22b20 and its atexit
// destructor 0x142b9a170.
SettingT<GameSettingCollection> fPoisonDamageFactor("fPoisonDamageFactor", 1.0f);
}   // namespace ns_atexit_fPoisonDamageFactor

// @f4 0x142b9a1b0
namespace ns_atexit_fPoisonMaxDamageReduction {
// src: PC_PDB_2019 0x142a22b90: fPoisonMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a22b90 and its atexit
// destructor 0x142b9a1b0.
SettingT<GameSettingCollection> fPoisonMaxDamageReduction("fPoisonMaxDamageReduction", 0.85f);
}   // namespace ns_atexit_fPoisonMaxDamageReduction

// @f4 0x142b9a1f0
namespace ns_atexit_fPoisonMinDamageReduction {
// src: PC_PDB_2019 0x142a22c00: fPoisonMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a22c00 and its atexit
// destructor 0x142b9a1f0.
SettingT<GameSettingCollection> fPoisonMinDamageReduction("fPoisonMinDamageReduction", 0.01f);
}   // namespace ns_atexit_fPoisonMinDamageReduction

// @f4 0x142b9a230
namespace ns_atexit_fPowerAttackActionPointsPenalty {
// src: PC_PDB_2019 0x142a22c70: fPowerAttackActionPointsPenalty. One definition, two functions: its dynamic initializer 0x142a22c70 and its atexit
// destructor 0x142b9a230.
SettingT<GameSettingCollection> fPowerAttackActionPointsPenalty("fPowerAttackActionPointsPenalty", 5.0f);
}   // namespace ns_atexit_fPowerAttackActionPointsPenalty

// @f4 0x142b9a270
namespace ns_atexit_fPowerAttackCoolDownTime {
// src: PC_PDB_2019 0x142a22ce0: fPowerAttackCoolDownTime. One definition, two functions: its dynamic initializer 0x142a22ce0 and its atexit
// destructor 0x142b9a270.
SettingT<GameSettingCollection> fPowerAttackCoolDownTime("fPowerAttackCoolDownTime", 2.0f);
}   // namespace ns_atexit_fPowerAttackCoolDownTime

// @f4 0x142b9a2b0
namespace ns_atexit_fPowerAttackDefaultBonus {
// src: PC_PDB_2019 0x142a22d50: fPowerAttackDefaultBonus. One definition, two functions: its dynamic initializer 0x142a22d50 and its atexit
// destructor 0x142b9a2b0.
SettingT<GameSettingCollection> fPowerAttackDefaultBonus("fPowerAttackDefaultBonus", 3.0f);
}   // namespace ns_atexit_fPowerAttackDefaultBonus

// @f4 0x142b9a2f0
namespace ns_atexit_fProjectileCollisionImpulseScale {
// src: PC_PDB_2019 0x142a22dc0: fProjectileCollisionImpulseScale. One definition, two functions: its dynamic initializer 0x142a22dc0 and its atexit
// destructor 0x142b9a2f0.
SettingT<GameSettingCollection> fProjectileCollisionImpulseScale("fProjectileCollisionImpulseScale", 1.0f);
}   // namespace ns_atexit_fProjectileCollisionImpulseScale

// @f4 0x142b9a330
namespace ns_atexit_fProjectileDeflectionTime {
// src: PC_PDB_2019 0x142a22e30: fProjectileDeflectionTime. One definition, two functions: its dynamic initializer 0x142a22e30 and its atexit
// destructor 0x142b9a330.
SettingT<GameSettingCollection> fProjectileDeflectionTime("fProjectileDeflectionTime", 1.0f);
}   // namespace ns_atexit_fProjectileDeflectionTime

// @f4 0x142b9a370
namespace ns_atexit_fProjectileInventoryGrenadeFreakoutTime {
// src: PC_PDB_2019 0x142a22ea0: fProjectileInventoryGrenadeFreakoutTime. One definition, two functions: its dynamic initializer 0x142a22ea0 and its atexit
// destructor 0x142b9a370.
SettingT<GameSettingCollection> fProjectileInventoryGrenadeFreakoutTime("fProjectileInventoryGrenadeFreakoutTime", 0.5f);
}   // namespace ns_atexit_fProjectileInventoryGrenadeFreakoutTime

// @f4 0x142b9a3b0
namespace ns_atexit_fProjectileInventoryGrenadeTimer {
// src: PC_PDB_2019 0x142a22f10: fProjectileInventoryGrenadeTimer. One definition, two functions: its dynamic initializer 0x142a22f10 and its atexit
// destructor 0x142b9a3b0.
SettingT<GameSettingCollection> fProjectileInventoryGrenadeTimer("fProjectileInventoryGrenadeTimer", 2.0f);
}   // namespace ns_atexit_fProjectileInventoryGrenadeTimer

// @f4 0x142b9a3f0
namespace ns_atexit_fProjectileKnockMinMass {
// src: PC_PDB_2019 0x142a22f80: fProjectileKnockMinMass. One definition, two functions: its dynamic initializer 0x142a22f80 and its atexit
// destructor 0x142b9a3f0.
SettingT<GameSettingCollection> fProjectileKnockMinMass("fProjectileKnockMinMass", 5.0f);
}   // namespace ns_atexit_fProjectileKnockMinMass

// @f4 0x142b9a430
namespace ns_atexit_fProjectileKnockMultBiped {
// src: PC_PDB_2019 0x142a22ff0: fProjectileKnockMultBiped. One definition, two functions: its dynamic initializer 0x142a22ff0 and its atexit
// destructor 0x142b9a430.
SettingT<GameSettingCollection> fProjectileKnockMultBiped("fProjectileKnockMultBiped", 1.75f);
}   // namespace ns_atexit_fProjectileKnockMultBiped

// @f4 0x142b9a470
namespace ns_atexit_fProjectileKnockMultClutter {
// src: PC_PDB_2019 0x142a23060: fProjectileKnockMultClutter. One definition, two functions: its dynamic initializer 0x142a23060 and its atexit
// destructor 0x142b9a470.
SettingT<GameSettingCollection> fProjectileKnockMultClutter("fProjectileKnockMultClutter", 0.15f);
}   // namespace ns_atexit_fProjectileKnockMultClutter

// @f4 0x142b9a4b0
namespace ns_atexit_fProjectileKnockMultProp {
// src: PC_PDB_2019 0x142a230d0: fProjectileKnockMultProp. One definition, two functions: its dynamic initializer 0x142a230d0 and its atexit
// destructor 0x142b9a4b0.
SettingT<GameSettingCollection> fProjectileKnockMultProp("fProjectileKnockMultProp", 1.0f);
}   // namespace ns_atexit_fProjectileKnockMultProp

// @f4 0x142b9a4f0
namespace ns_atexit_fProjectileKnockMultTrap {
// src: PC_PDB_2019 0x142a23140: fProjectileKnockMultTrap. One definition, two functions: its dynamic initializer 0x142a23140 and its atexit
// destructor 0x142b9a4f0.
SettingT<GameSettingCollection> fProjectileKnockMultTrap("fProjectileKnockMultTrap", 0.05f);
}   // namespace ns_atexit_fProjectileKnockMultTrap

// @f4 0x142b9a530
namespace ns_atexit_fProjectileLOSForceMult {
// src: PC_PDB_2019 0x142a231b0: fProjectileLOSForceMult. One definition, two functions: its dynamic initializer 0x142a231b0 and its atexit
// destructor 0x142b9a530.
SettingT<GameSettingCollection> fProjectileLOSForceMult("fProjectileLOSForceMult", 0.75f);
}   // namespace ns_atexit_fProjectileLOSForceMult

// @f4 0x142b9a570
namespace ns_atexit_fProjectileMaxDistance {
// src: PC_PDB_2019 0x142a23220: fProjectileMaxDistance. One definition, two functions: its dynamic initializer 0x142a23220 and its atexit
// destructor 0x142b9a570.
SettingT<GameSettingCollection> fProjectileMaxDistance("fProjectileMaxDistance", 32768.0f);
}   // namespace ns_atexit_fProjectileMaxDistance

// @f4 0x142b9a5b0
namespace ns_atexit_fRadsArmorBase {
// src: PC_PDB_2019 0x142a23290: fRadsArmorBase. One definition, two functions: its dynamic initializer 0x142a23290 and its atexit
// destructor 0x142b9a5b0.
SettingT<GameSettingCollection> fRadsArmorBase("fRadsArmorBase", 0.0f);
}   // namespace ns_atexit_fRadsArmorBase

// @f4 0x142b9a5f0
namespace ns_atexit_fRadsArmorDmgReductionExp {
// src: PC_PDB_2019 0x142a23300: fRadsArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a23300 and its atexit
// destructor 0x142b9a5f0.
SettingT<GameSettingCollection> fRadsArmorDmgReductionExp("fRadsArmorDmgReductionExp", 0.5f);
}   // namespace ns_atexit_fRadsArmorDmgReductionExp

// @f4 0x142b9a630
namespace ns_atexit_fRadsArmorFactor {
// src: PC_PDB_2019 0x142a23370: fRadsArmorFactor. One definition, two functions: its dynamic initializer 0x142a23370 and its atexit
// destructor 0x142b9a630.
SettingT<GameSettingCollection> fRadsArmorFactor("fRadsArmorFactor", 1.0f);
}   // namespace ns_atexit_fRadsArmorFactor

// @f4 0x142b9a670
namespace ns_atexit_fRadsDamageBase {
// src: PC_PDB_2019 0x142a233e0: fRadsDamageBase. One definition, two functions: its dynamic initializer 0x142a233e0 and its atexit
// destructor 0x142b9a670.
SettingT<GameSettingCollection> fRadsDamageBase("fRadsDamageBase", 0.0f);
}   // namespace ns_atexit_fRadsDamageBase

// @f4 0x142b9a6b0
namespace ns_atexit_fRadsDamageFactor {
// src: PC_PDB_2019 0x142a23450: fRadsDamageFactor. One definition, two functions: its dynamic initializer 0x142a23450 and its atexit
// destructor 0x142b9a6b0.
SettingT<GameSettingCollection> fRadsDamageFactor("fRadsDamageFactor", 1.0f);
}   // namespace ns_atexit_fRadsDamageFactor

// @f4 0x142b9a6f0
namespace ns_atexit_fRadsMaxDamageReduction {
// src: PC_PDB_2019 0x142a234c0: fRadsMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a234c0 and its atexit
// destructor 0x142b9a6f0.
SettingT<GameSettingCollection> fRadsMaxDamageReduction("fRadsMaxDamageReduction", 0.85f);
}   // namespace ns_atexit_fRadsMaxDamageReduction

// @f4 0x142b9a730
namespace ns_atexit_fRadsMinDamageReduction {
// src: PC_PDB_2019 0x142a23530: fRadsMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a23530 and its atexit
// destructor 0x142b9a730.
SettingT<GameSettingCollection> fRadsMinDamageReduction("fRadsMinDamageReduction", 0.01f);
}   // namespace ns_atexit_fRadsMinDamageReduction

// @f4 0x142b9a770
namespace ns_atexit_fRicochetMaxChanceMult {
// src: PC_PDB_2019 0x142a235a0: fRicochetMaxChanceMult. One definition, two functions: its dynamic initializer 0x142a235a0 and its atexit
// destructor 0x142b9a770.
SettingT<GameSettingCollection> fRicochetMaxChanceMult("fRicochetMaxChanceMult", 0.25f);
}   // namespace ns_atexit_fRicochetMaxChanceMult

// @f4 0x142b9a7b0
namespace ns_atexit_fRockitDamageBonusWeightMin {
// src: PC_PDB_2019 0x142a23610: fRockitDamageBonusWeightMin. One definition, two functions: its dynamic initializer 0x142a23610 and its atexit
// destructor 0x142b9a7b0.
SettingT<GameSettingCollection> fRockitDamageBonusWeightMin("fRockitDamageBonusWeightMin", 0.0f);
}   // namespace ns_atexit_fRockitDamageBonusWeightMin

// @f4 0x142b9a7f0
namespace ns_atexit_fRockitDamageBonusWeightMult {
// src: PC_PDB_2019 0x142a23680: fRockitDamageBonusWeightMult. One definition, two functions: its dynamic initializer 0x142a23680 and its atexit
// destructor 0x142b9a7f0.
SettingT<GameSettingCollection> fRockitDamageBonusWeightMult("fRockitDamageBonusWeightMult", 0.0f);
}   // namespace ns_atexit_fRockitDamageBonusWeightMult

// @f4 0x142b9a830
namespace ns_atexit_fScopeSteadyAPDrainPerSec {
// src: PC_PDB_2019 0x142a236f0: fScopeSteadyAPDrainPerSec. One definition, two functions: its dynamic initializer 0x142a236f0 and its atexit
// destructor 0x142b9a830.
SettingT<GameSettingCollection> fScopeSteadyAPDrainPerSec("fScopeSteadyAPDrainPerSec", 10.0f);
}   // namespace ns_atexit_fScopeSteadyAPDrainPerSec

// @f4 0x142b9a870
namespace ns_atexit_fShieldBaseFactor {
// src: PC_PDB_2019 0x142a23760: fShieldBaseFactor. One definition, two functions: its dynamic initializer 0x142a23760 and its atexit
// destructor 0x142b9a870.
SettingT<GameSettingCollection> fShieldBaseFactor("fShieldBaseFactor", 0.08f);
}   // namespace ns_atexit_fShieldBaseFactor

// @f4 0x142b9a8b0
namespace ns_atexit_fShieldBashMax {
// src: PC_PDB_2019 0x142a237d0: fShieldBashMax. One definition, two functions: its dynamic initializer 0x142a237d0 and its atexit
// destructor 0x142b9a8b0.
SettingT<GameSettingCollection> fShieldBashMax("fShieldBashMax", 0.5f);
}   // namespace ns_atexit_fShieldBashMax

// @f4 0x142b9a8f0
namespace ns_atexit_fShieldBashMin {
// src: PC_PDB_2019 0x142a23840: fShieldBashMin. One definition, two functions: its dynamic initializer 0x142a23840 and its atexit
// destructor 0x142b9a8f0.
SettingT<GameSettingCollection> fShieldBashMin("fShieldBashMin", 0.1f);
}   // namespace ns_atexit_fShieldBashMin

// @f4 0x142b9a930
namespace ns_atexit_fShieldBashPCMax {
// src: PC_PDB_2019 0x142a238b0: fShieldBashPCMax. One definition, two functions: its dynamic initializer 0x142a238b0 and its atexit
// destructor 0x142b9a930.
SettingT<GameSettingCollection> fShieldBashPCMax("fShieldBashPCMax", 0.5f);
}   // namespace ns_atexit_fShieldBashPCMax

// @f4 0x142b9a970
namespace ns_atexit_fShieldBashPCMin {
// src: PC_PDB_2019 0x142a23920: fShieldBashPCMin. One definition, two functions: its dynamic initializer 0x142a23920 and its atexit
// destructor 0x142b9a970.
SettingT<GameSettingCollection> fShieldBashPCMin("fShieldBashPCMin", 0.1f);
}   // namespace ns_atexit_fShieldBashPCMin

// @f4 0x142b9a9b0
namespace ns_atexit_fShieldBashSkillUseBase {
// src: PC_PDB_2019 0x142a23990: fShieldBashSkillUseBase. One definition, two functions: its dynamic initializer 0x142a23990 and its atexit
// destructor 0x142b9a9b0.
SettingT<GameSettingCollection> fShieldBashSkillUseBase("fShieldBashSkillUseBase", 5.0f);
}   // namespace ns_atexit_fShieldBashSkillUseBase

// @f4 0x142b9a9f0
namespace ns_atexit_fShieldBashSkillUseMult {
// src: PC_PDB_2019 0x142a23a00: fShieldBashSkillUseMult. One definition, two functions: its dynamic initializer 0x142a23a00 and its atexit
// destructor 0x142b9a9f0.
SettingT<GameSettingCollection> fShieldBashSkillUseMult("fShieldBashSkillUseMult", 0.0f);
}   // namespace ns_atexit_fShieldBashSkillUseMult

// @f4 0x142b9aa30
namespace ns_atexit_fShieldScalingFactor {
// src: PC_PDB_2019 0x142a23a70: fShieldScalingFactor. One definition, two functions: its dynamic initializer 0x142a23a70 and its atexit
// destructor 0x142b9aa30.
SettingT<GameSettingCollection> fShieldScalingFactor("fShieldScalingFactor", 0.25f);
}   // namespace ns_atexit_fShieldScalingFactor

// @f4 0x142b9aa70
namespace ns_atexit_fShockArmorBase {
// src: PC_PDB_2019 0x142a23ae0: fShockArmorBase. One definition, two functions: its dynamic initializer 0x142a23ae0 and its atexit
// destructor 0x142b9aa70.
SettingT<GameSettingCollection> fShockArmorBase("fShockArmorBase", 0.0f);
}   // namespace ns_atexit_fShockArmorBase

// @f4 0x142b9aab0
namespace ns_atexit_fShockArmorDmgReductionExp {
// src: PC_PDB_2019 0x142a23b50: fShockArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a23b50 and its atexit
// destructor 0x142b9aab0.
SettingT<GameSettingCollection> fShockArmorDmgReductionExp("fShockArmorDmgReductionExp", 0.5f);
}   // namespace ns_atexit_fShockArmorDmgReductionExp

// @f4 0x142b9aaf0
namespace ns_atexit_fShockArmorFactor {
// src: PC_PDB_2019 0x142a23bc0: fShockArmorFactor. One definition, two functions: its dynamic initializer 0x142a23bc0 and its atexit
// destructor 0x142b9aaf0.
SettingT<GameSettingCollection> fShockArmorFactor("fShockArmorFactor", 1.0f);
}   // namespace ns_atexit_fShockArmorFactor

// @f4 0x142b9ab30
namespace ns_atexit_fShockDamageBase {
// src: PC_PDB_2019 0x142a23c30: fShockDamageBase. One definition, two functions: its dynamic initializer 0x142a23c30 and its atexit
// destructor 0x142b9ab30.
SettingT<GameSettingCollection> fShockDamageBase("fShockDamageBase", 0.0f);
}   // namespace ns_atexit_fShockDamageBase

// @f4 0x142b9ab70
namespace ns_atexit_fShockDamageFactor {
// src: PC_PDB_2019 0x142a23ca0: fShockDamageFactor. One definition, two functions: its dynamic initializer 0x142a23ca0 and its atexit
// destructor 0x142b9ab70.
SettingT<GameSettingCollection> fShockDamageFactor("fShockDamageFactor", 1.0f);
}   // namespace ns_atexit_fShockDamageFactor

// @f4 0x142b9abb0
namespace ns_atexit_fShockMaxDamageReduction {
// src: PC_PDB_2019 0x142a23d10: fShockMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a23d10 and its atexit
// destructor 0x142b9abb0.
SettingT<GameSettingCollection> fShockMaxDamageReduction("fShockMaxDamageReduction", 0.85f);
}   // namespace ns_atexit_fShockMaxDamageReduction

// @f4 0x142b9abf0
namespace ns_atexit_fShockMinDamageReduction {
// src: PC_PDB_2019 0x142a23d80: fShockMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a23d80 and its atexit
// destructor 0x142b9abf0.
SettingT<GameSettingCollection> fShockMinDamageReduction("fShockMinDamageReduction", 0.01f);
}   // namespace ns_atexit_fShockMinDamageReduction

// @f4 0x142b9ac30
namespace ns_atexit_fSneakAttackSkillUsageMelee {
// src: PC_PDB_2019 0x142a23e30: fSneakAttackSkillUsageMelee. One definition, two functions: its dynamic initializer 0x142a23e30 and its atexit
// destructor 0x142b9ac30.
SettingT<GameSettingCollection> fSneakAttackSkillUsageMelee("fSneakAttackSkillUsageMelee", 20.0f);
}   // namespace ns_atexit_fSneakAttackSkillUsageMelee

// @f4 0x142b9ac70
namespace ns_atexit_fSneakAttackSkillUsageRanged {
// src: PC_PDB_2019 0x142a23ea0: fSneakAttackSkillUsageRanged. One definition, two functions: its dynamic initializer 0x142a23ea0 and its atexit
// destructor 0x142b9ac70.
SettingT<GameSettingCollection> fSneakAttackSkillUsageRanged("fSneakAttackSkillUsageRanged", 2.5f);
}   // namespace ns_atexit_fSneakAttackSkillUsageRanged

// @f4 0x142b9acb0
namespace ns_atexit_fStaggerMaxDuration {
// src: PC_PDB_2019 0x142a23f10: fStaggerMaxDuration. One definition, two functions: its dynamic initializer 0x142a23f10 and its atexit
// destructor 0x142b9acb0.
SettingT<GameSettingCollection> fStaggerMaxDuration("fStaggerMaxDuration", 3.0f);
}   // namespace ns_atexit_fStaggerMaxDuration

// @f4 0x142b9acf0
namespace ns_atexit_fTargetMovedCoveredMoveRepathLength {
// src: PC_PDB_2019 0x142a23f80: fTargetMovedCoveredMoveRepathLength. One definition, two functions: its dynamic initializer 0x142a23f80 and its atexit
// destructor 0x142b9acf0.
SettingT<GameSettingCollection> fTargetMovedCoveredMoveRepathLength("fTargetMovedCoveredMoveRepathLength", 256.0f);
}   // namespace ns_atexit_fTargetMovedCoveredMoveRepathLength

// @f4 0x142b9ad30
namespace ns_atexit_fTargetMovedRepathLength {
// src: PC_PDB_2019 0x142a23ff0: fTargetMovedRepathLength. One definition, two functions: its dynamic initializer 0x142a23ff0 and its atexit
// destructor 0x142b9ad30.
SettingT<GameSettingCollection> fTargetMovedRepathLength("fTargetMovedRepathLength", 64.0f);
}   // namespace ns_atexit_fTargetMovedRepathLength

// @f4 0x142b9ad70
namespace ns_atexit_fTargetMovedRepathLengthLow {
// src: PC_PDB_2019 0x142a24060: fTargetMovedRepathLengthLow. One definition, two functions: its dynamic initializer 0x142a24060 and its atexit
// destructor 0x142b9ad70.
SettingT<GameSettingCollection> fTargetMovedRepathLengthLow("fTargetMovedRepathLengthLow", 2048.0f);
}   // namespace ns_atexit_fTargetMovedRepathLengthLow

// @f4 0x142b9adb0
namespace ns_atexit_fVATSAutomaticMeleeDamageMult {
// src: PC_PDB_2019 0x142a240d0: fVATSAutomaticMeleeDamageMult. One definition, two functions: its dynamic initializer 0x142a240d0 and its atexit
// destructor 0x142b9adb0.
SettingT<GameSettingCollection> fVATSAutomaticMeleeDamageMult("fVATSAutomaticMeleeDamageMult", 2.0f);
}   // namespace ns_atexit_fVATSAutomaticMeleeDamageMult

// @f4 0x142b9adf0
namespace ns_atexit_fVATSBoltActionAnimSpeedMult {
// src: PC_PDB_2019 0x142a24140: fVATSBoltActionAnimSpeedMult. One definition, two functions: its dynamic initializer 0x142a24140 and its atexit
// destructor 0x142b9adf0.
SettingT<GameSettingCollection> fVATSBoltActionAnimSpeedMult("fVATSBoltActionAnimSpeedMult", 1.3f);
}   // namespace ns_atexit_fVATSBoltActionAnimSpeedMult

// @f4 0x142b9ae30
namespace ns_atexit_fVATSCamTransRBDownStart {
// src: PC_PDB_2019 0x142a241b0: fVATSCamTransRBDownStart. One definition, two functions: its dynamic initializer 0x142a241b0 and its atexit
// destructor 0x142b9ae30.
SettingT<GameSettingCollection> fVATSCamTransRBDownStart("fVATSCamTransRBDownStart", 0.0f);
}   // namespace ns_atexit_fVATSCamTransRBDownStart

// @f4 0x142b9ae70
namespace ns_atexit_fVATSCamTransRBRampDown {
// src: PC_PDB_2019 0x142a24220: fVATSCamTransRBRampDown. One definition, two functions: its dynamic initializer 0x142a24220 and its atexit
// destructor 0x142b9ae70.
SettingT<GameSettingCollection> fVATSCamTransRBRampDown("fVATSCamTransRBRampDown", 0.0f);
}   // namespace ns_atexit_fVATSCamTransRBRampDown

// @f4 0x142b9aeb0
namespace ns_atexit_fVATSCamTransRBRampup {
// src: PC_PDB_2019 0x142a24290: fVATSCamTransRBRampup. One definition, two functions: its dynamic initializer 0x142a24290 and its atexit
// destructor 0x142b9aeb0.
SettingT<GameSettingCollection> fVATSCamTransRBRampup("fVATSCamTransRBRampup", 2.0f);
}   // namespace ns_atexit_fVATSCamTransRBRampup

// @f4 0x142b9aef0
namespace ns_atexit_fVATSCamTransRBStart {
// src: PC_PDB_2019 0x142a24300: fVATSCamTransRBStart. One definition, two functions: its dynamic initializer 0x142a24300 and its atexit
// destructor 0x142b9aef0.
SettingT<GameSettingCollection> fVATSCamTransRBStart("fVATSCamTransRBStart", 0.0f);
}   // namespace ns_atexit_fVATSCamTransRBStart

// @f4 0x142b9af30
namespace ns_atexit_fVATSCamTransRBStrengthCap {
// src: PC_PDB_2019 0x142a24370: fVATSCamTransRBStrengthCap. One definition, two functions: its dynamic initializer 0x142a24370 and its atexit
// destructor 0x142b9af30.
SettingT<GameSettingCollection> fVATSCamTransRBStrengthCap("fVATSCamTransRBStrengthCap", 0.5f);
}   // namespace ns_atexit_fVATSCamTransRBStrengthCap

// @f4 0x142b9af70
namespace ns_atexit_fVATSCameraAutoMeleeHitTimeSec {
// src: PC_PDB_2019 0x142a243e0: fVATSCameraAutoMeleeHitTimeSec. One definition, two functions: its dynamic initializer 0x142a243e0 and its atexit
// destructor 0x142b9af70.
SettingT<GameSettingCollection> fVATSCameraAutoMeleeHitTimeSec("fVATSCameraAutoMeleeHitTimeSec", 1.0f);
}   // namespace ns_atexit_fVATSCameraAutoMeleeHitTimeSec

// @f4 0x142b9afb0
namespace ns_atexit_fVATSCameraCutAwayDistance {
// src: PC_PDB_2019 0x142a24450: fVATSCameraCutAwayDistance. One definition, two functions: its dynamic initializer 0x142a24450 and its atexit
// destructor 0x142b9afb0.
SettingT<GameSettingCollection> fVATSCameraCutAwayDistance("fVATSCameraCutAwayDistance", 30.0f);
}   // namespace ns_atexit_fVATSCameraCutAwayDistance

// @f4 0x142b9aff0
namespace ns_atexit_fVATSCameraDollyMin {
// src: PC_PDB_2019 0x142a244c0: fVATSCameraDollyMin. One definition, two functions: its dynamic initializer 0x142a244c0 and its atexit
// destructor 0x142b9aff0.
SettingT<GameSettingCollection> fVATSCameraDollyMin("fVATSCameraDollyMin", 256.0f);
}   // namespace ns_atexit_fVATSCameraDollyMin

// @f4 0x142b9b030
namespace ns_atexit_fVATSCameraDollyTime {
// src: PC_PDB_2019 0x142a24530: fVATSCameraDollyTime. One definition, two functions: its dynamic initializer 0x142a24530 and its atexit
// destructor 0x142b9b030.
SettingT<GameSettingCollection> fVATSCameraDollyTime("fVATSCameraDollyTime", 1.0f);
}   // namespace ns_atexit_fVATSCameraDollyTime

// @f4 0x142b9b070
namespace ns_atexit_fVATSCameraHitSec {
// src: PC_PDB_2019 0x142a245a0: fVATSCameraHitSec. One definition, two functions: its dynamic initializer 0x142a245a0 and its atexit
// destructor 0x142b9b070.
SettingT<GameSettingCollection> fVATSCameraHitSec("fVATSCameraHitSec", 2.0f);
}   // namespace ns_atexit_fVATSCameraHitSec

// @f4 0x142b9b0b0
namespace ns_atexit_fVATSCameraIntroBoltModMaxSec {
// src: PC_PDB_2019 0x142a24610: fVATSCameraIntroBoltModMaxSec. One definition, two functions: its dynamic initializer 0x142a24610 and its atexit
// destructor 0x142b9b0b0.
SettingT<GameSettingCollection> fVATSCameraIntroBoltModMaxSec("fVATSCameraIntroBoltModMaxSec", 3.0f);
}   // namespace ns_atexit_fVATSCameraIntroBoltModMaxSec

// @f4 0x142b9b0f0
namespace ns_atexit_fVATSCameraIntroMeleeSec {
// src: PC_PDB_2019 0x142a24680: fVATSCameraIntroMeleeSec. One definition, two functions: its dynamic initializer 0x142a24680 and its atexit
// destructor 0x142b9b0f0.
SettingT<GameSettingCollection> fVATSCameraIntroMeleeSec("fVATSCameraIntroMeleeSec", 0.0f);
}   // namespace ns_atexit_fVATSCameraIntroMeleeSec

// @f4 0x142b9b130
namespace ns_atexit_fVATSCameraIntroShootHitSec {
// src: PC_PDB_2019 0x142a246f0: fVATSCameraIntroShootHitSec. One definition, two functions: its dynamic initializer 0x142a246f0 and its atexit
// destructor 0x142b9b130.
SettingT<GameSettingCollection> fVATSCameraIntroShootHitSec("fVATSCameraIntroShootHitSec", 1.5f);
}   // namespace ns_atexit_fVATSCameraIntroShootHitSec

// @f4 0x142b9b170
namespace ns_atexit_fVATSCameraIntroShootMissSec {
// src: PC_PDB_2019 0x142a24760: fVATSCameraIntroShootMissSec. One definition, two functions: its dynamic initializer 0x142a24760 and its atexit
// destructor 0x142b9b170.
SettingT<GameSettingCollection> fVATSCameraIntroShootMissSec("fVATSCameraIntroShootMissSec", 1.0f);
}   // namespace ns_atexit_fVATSCameraIntroShootMissSec

// @f4 0x142b9b1b0
namespace ns_atexit_fVATSCameraMinTime {
// src: PC_PDB_2019 0x142a247d0: fVATSCameraMinTime. One definition, two functions: its dynamic initializer 0x142a247d0 and its atexit
// destructor 0x142b9b1b0.
SettingT<GameSettingCollection> fVATSCameraMinTime("fVATSCameraMinTime", 0.1f);
}   // namespace ns_atexit_fVATSCameraMinTime

// @f4 0x142b9b1f0
namespace ns_atexit_fVATSCameraMissDist {
// src: PC_PDB_2019 0x142a24840: fVATSCameraMissDist. One definition, two functions: its dynamic initializer 0x142a24840 and its atexit
// destructor 0x142b9b1f0.
SettingT<GameSettingCollection> fVATSCameraMissDist("fVATSCameraMissDist", 300.0f);
}   // namespace ns_atexit_fVATSCameraMissDist

// @f4 0x142b9b230
namespace ns_atexit_fVATSChanceArmConditionBase {
// src: PC_PDB_2019 0x142a248b0: fVATSChanceArmConditionBase. One definition, two functions: its dynamic initializer 0x142a248b0 and its atexit
// destructor 0x142b9b230.
SettingT<GameSettingCollection> fVATSChanceArmConditionBase("fVATSChanceArmConditionBase", 0.2f);
}   // namespace ns_atexit_fVATSChanceArmConditionBase

// @f4 0x142b9b270
namespace ns_atexit_fVATSChanceArmConditionMult {
// src: PC_PDB_2019 0x142a24920: fVATSChanceArmConditionMult. One definition, two functions: its dynamic initializer 0x142a24920 and its atexit
// destructor 0x142b9b270.
SettingT<GameSettingCollection> fVATSChanceArmConditionMult("fVATSChanceArmConditionMult", 0.8f);
}   // namespace ns_atexit_fVATSChanceArmConditionMult

// @f4 0x142b9b2b0
namespace ns_atexit_fVATSChanceBodyPartMultiplier {
// src: PC_PDB_2019 0x142a24990: fVATSChanceBodyPartMultiplier. One definition, two functions: its dynamic initializer 0x142a24990 and its atexit
// destructor 0x142b9b2b0.
SettingT<GameSettingCollection> fVATSChanceBodyPartMultiplier("fVATSChanceBodyPartMultiplier", 0.031f);
}   // namespace ns_atexit_fVATSChanceBodyPartMultiplier

// @f4 0x142b9b2f0
namespace ns_atexit_fVATSChanceBodyPartOffset {
// src: PC_PDB_2019 0x142a24a00: fVATSChanceBodyPartOffset. One definition, two functions: its dynamic initializer 0x142a24a00 and its atexit
// destructor 0x142b9b2f0.
SettingT<GameSettingCollection> fVATSChanceBodyPartOffset("fVATSChanceBodyPartOffset", 0.0f);
}   // namespace ns_atexit_fVATSChanceBodyPartOffset

// @f4 0x142b9b330
namespace ns_atexit_fVATSChanceConeDistanceBonus {
// src: PC_PDB_2019 0x142a24a70: fVATSChanceConeDistanceBonus. One definition, two functions: its dynamic initializer 0x142a24a70 and its atexit
// destructor 0x142b9b330.
SettingT<GameSettingCollection> fVATSChanceConeDistanceBonus("fVATSChanceConeDistanceBonus", 0.8f);
}   // namespace ns_atexit_fVATSChanceConeDistanceBonus

// @f4 0x142b9b370
namespace ns_atexit_fVATSChanceConeDistanceMaxDegrees {
// src: PC_PDB_2019 0x142a24ae0: fVATSChanceConeDistanceMaxDegrees. One definition, two functions: its dynamic initializer 0x142a24ae0 and its atexit
// destructor 0x142b9b370.
SettingT<GameSettingCollection> fVATSChanceConeDistanceMaxDegrees("fVATSChanceConeDistanceMaxDegrees", 20.0f);
}   // namespace ns_atexit_fVATSChanceConeDistanceMaxDegrees

// @f4 0x142b9b3b0
namespace ns_atexit_fVATSChanceConeDistanceMult {
// src: PC_PDB_2019 0x142a24b50: fVATSChanceConeDistanceMult. One definition, two functions: its dynamic initializer 0x142a24b50 and its atexit
// destructor 0x142b9b3b0.
SettingT<GameSettingCollection> fVATSChanceConeDistanceMult("fVATSChanceConeDistanceMult", 400.0f);
}   // namespace ns_atexit_fVATSChanceConeDistanceMult

// @f4 0x142b9b3f0
namespace ns_atexit_fVATSChanceConeDistanceOffset {
// src: PC_PDB_2019 0x142a24bc0: fVATSChanceConeDistanceOffset. One definition, two functions: its dynamic initializer 0x142a24bc0 and its atexit
// destructor 0x142b9b3f0.
SettingT<GameSettingCollection> fVATSChanceConeDistanceOffset("fVATSChanceConeDistanceOffset", 300.0f);
}   // namespace ns_atexit_fVATSChanceConeDistanceOffset

// @f4 0x142b9b430
namespace ns_atexit_fVATSChanceDistanceMultiplier {
// src: PC_PDB_2019 0x142a24c30: fVATSChanceDistanceMultiplier. One definition, two functions: its dynamic initializer 0x142a24c30 and its atexit
// destructor 0x142b9b430.
SettingT<GameSettingCollection> fVATSChanceDistanceMultiplier("fVATSChanceDistanceMultiplier", 1.0f);
}   // namespace ns_atexit_fVATSChanceDistanceMultiplier

// @f4 0x142b9b470
namespace ns_atexit_fVATSChanceDistanceOffset {
// src: PC_PDB_2019 0x142a24ca0: fVATSChanceDistanceOffset. One definition, two functions: its dynamic initializer 0x142a24ca0 and its atexit
// destructor 0x142b9b470.
SettingT<GameSettingCollection> fVATSChanceDistanceOffset("fVATSChanceDistanceOffset", 0.001f);
}   // namespace ns_atexit_fVATSChanceDistanceOffset

// @f4 0x142b9b4b0
namespace ns_atexit_fVATSChanceDistanceTermMin {
// src: PC_PDB_2019 0x142a24d10: fVATSChanceDistanceTermMin. One definition, two functions: its dynamic initializer 0x142a24d10 and its atexit
// destructor 0x142b9b4b0.
SettingT<GameSettingCollection> fVATSChanceDistanceTermMin("fVATSChanceDistanceTermMin", 0.01f);
}   // namespace ns_atexit_fVATSChanceDistanceTermMin

// @f4 0x142b9b4f0
namespace ns_atexit_fVATSChanceNonActorBodyTerm {
// src: PC_PDB_2019 0x142a24d80: fVATSChanceNonActorBodyTerm. One definition, two functions: its dynamic initializer 0x142a24d80 and its atexit
// destructor 0x142b9b4f0.
SettingT<GameSettingCollection> fVATSChanceNonActorBodyTerm("fVATSChanceNonActorBodyTerm", 100.0f);
}   // namespace ns_atexit_fVATSChanceNonActorBodyTerm

// @f4 0x142b9b530
namespace ns_atexit_fVATSChanceOffset {
// src: PC_PDB_2019 0x142a24df0: fVATSChanceOffset. One definition, two functions: its dynamic initializer 0x142a24df0 and its atexit
// destructor 0x142b9b530.
SettingT<GameSettingCollection> fVATSChanceOffset("fVATSChanceOffset", 0.0f);
}   // namespace ns_atexit_fVATSChanceOffset

// @f4 0x142b9b570
namespace ns_atexit_fVATSChancePartVisibilityMax {
// src: PC_PDB_2019 0x142a24e60: fVATSChancePartVisibilityMax. One definition, two functions: its dynamic initializer 0x142a24e60 and its atexit
// destructor 0x142b9b570.
SettingT<GameSettingCollection> fVATSChancePartVisibilityMax("fVATSChancePartVisibilityMax", 0.8f);
}   // namespace ns_atexit_fVATSChancePartVisibilityMax

// @f4 0x142b9b5b0
namespace ns_atexit_fVATSChancePerceptionMultiplier {
// src: PC_PDB_2019 0x142a24ed0: fVATSChancePerceptionMultiplier. One definition, two functions: its dynamic initializer 0x142a24ed0 and its atexit
// destructor 0x142b9b5b0.
SettingT<GameSettingCollection> fVATSChancePerceptionMultiplier("fVATSChancePerceptionMultiplier", 0.035f);
}   // namespace ns_atexit_fVATSChancePerceptionMultiplier

// @f4 0x142b9b5f0
namespace ns_atexit_fVATSChanceVisibilityMultiplier {
// src: PC_PDB_2019 0x142a24f40: fVATSChanceVisibilityMultiplier. One definition, two functions: its dynamic initializer 0x142a24f40 and its atexit
// destructor 0x142b9b5f0.
SettingT<GameSettingCollection> fVATSChanceVisibilityMultiplier("fVATSChanceVisibilityMultiplier", 1.0f);
}   // namespace ns_atexit_fVATSChanceVisibilityMultiplier

// @f4 0x142b9b630
namespace ns_atexit_fVATSChanceWeaponBaseMultiplier {
// src: PC_PDB_2019 0x142a24fb0: fVATSChanceWeaponBaseMultiplier. One definition, two functions: its dynamic initializer 0x142a24fb0 and its atexit
// destructor 0x142b9b630.
SettingT<GameSettingCollection> fVATSChanceWeaponBaseMultiplier("fVATSChanceWeaponBaseMultiplier", 0.007f);
}   // namespace ns_atexit_fVATSChanceWeaponBaseMultiplier

// @f4 0x142b9b670
namespace ns_atexit_fVATSChanceWeaponDistanceMultiplier {
// src: PC_PDB_2019 0x142a25020: fVATSChanceWeaponDistanceMultiplier. One definition, two functions: its dynamic initializer 0x142a25020 and its atexit
// destructor 0x142b9b670.
SettingT<GameSettingCollection> fVATSChanceWeaponDistanceMultiplier("fVATSChanceWeaponDistanceMultiplier", 1.0f);
}   // namespace ns_atexit_fVATSChanceWeaponDistanceMultiplier

// @f4 0x142b9b6b0
namespace ns_atexit_fVATSChanceWeaponPerceptionOffset {
// src: PC_PDB_2019 0x142a25090: fVATSChanceWeaponPerceptionOffset. One definition, two functions: its dynamic initializer 0x142a25090 and its atexit
// destructor 0x142b9b6b0.
SettingT<GameSettingCollection> fVATSChanceWeaponPerceptionOffset("fVATSChanceWeaponPerceptionOffset", 0.0f);
}   // namespace ns_atexit_fVATSChanceWeaponPerceptionOffset

// @f4 0x142b9b6f0
namespace ns_atexit_fVATSCommandIntroTime {
// src: PC_PDB_2019 0x142a25100: fVATSCommandIntroTime. One definition, two functions: its dynamic initializer 0x142a25100 and its atexit
// destructor 0x142b9b6f0.
SettingT<GameSettingCollection> fVATSCommandIntroTime("fVATSCommandIntroTime", 0.1f);
}   // namespace ns_atexit_fVATSCommandIntroTime

// @f4 0x142b9b730
namespace ns_atexit_fVATSConeOfFireMult {
// src: PC_PDB_2019 0x142a25170: fVATSConeOfFireMult. One definition, two functions: its dynamic initializer 0x142a25170 and its atexit
// destructor 0x142b9b730.
SettingT<GameSettingCollection> fVATSConeOfFireMult("fVATSConeOfFireMult", 0.2f);
}   // namespace ns_atexit_fVATSConeOfFireMult

// @f4 0x142b9b770
namespace ns_atexit_fVATSConeOfFireMultShotgun {
// src: PC_PDB_2019 0x142a251e0: fVATSConeOfFireMultShotgun. One definition, two functions: its dynamic initializer 0x142a251e0 and its atexit
// destructor 0x142b9b770.
SettingT<GameSettingCollection> fVATSConeOfFireMultShotgun("fVATSConeOfFireMultShotgun", 0.8f);
}   // namespace ns_atexit_fVATSConeOfFireMultShotgun

// @f4 0x142b9b7b0
namespace ns_atexit_fVATSDOFRange {
// src: PC_PDB_2019 0x142a25250: fVATSDOFRange. One definition, two functions: its dynamic initializer 0x142a25250 and its atexit
// destructor 0x142b9b7b0.
SettingT<GameSettingCollection> fVATSDOFRange("fVATSDOFRange", 300.0f);
}   // namespace ns_atexit_fVATSDOFRange

// @f4 0x142b9b7f0
namespace ns_atexit_fVATSDestructibleMult {
// src: PC_PDB_2019 0x142a252c0: fVATSDestructibleMult. One definition, two functions: its dynamic initializer 0x142a252c0 and its atexit
// destructor 0x142b9b7f0.
SettingT<GameSettingCollection> fVATSDestructibleMult("fVATSDestructibleMult", 1.25f);
}   // namespace ns_atexit_fVATSDestructibleMult

// @f4 0x142b9b830
namespace ns_atexit_fVATSDistanceFactor {
// src: PC_PDB_2019 0x142a25330: fVATSDistanceFactor. One definition, two functions: its dynamic initializer 0x142a25330 and its atexit
// destructor 0x142b9b830.
SettingT<GameSettingCollection> fVATSDistanceFactor("fVATSDistanceFactor", 2.0f);
}   // namespace ns_atexit_fVATSDistanceFactor

// @f4 0x142b9b870
namespace ns_atexit_fVATSH2HWarpDistanceMult {
// src: PC_PDB_2019 0x142a253a0: fVATSH2HWarpDistanceMult. One definition, two functions: its dynamic initializer 0x142a253a0 and its atexit
// destructor 0x142b9b870.
SettingT<GameSettingCollection> fVATSH2HWarpDistanceMult("fVATSH2HWarpDistanceMult", 0.5f);
}   // namespace ns_atexit_fVATSH2HWarpDistanceMult

// @f4 0x142b9b8b0
namespace ns_atexit_fVATSHitChanceMult {
// src: PC_PDB_2019 0x142a25410: fVATSHitChanceMult. One definition, two functions: its dynamic initializer 0x142a25410 and its atexit
// destructor 0x142b9b8b0.
SettingT<GameSettingCollection> fVATSHitChanceMult("fVATSHitChanceMult", 1.0f);
}   // namespace ns_atexit_fVATSHitChanceMult

// @f4 0x142b9b8f0
namespace ns_atexit_fVATSImageSpaceTransitionTime {
// src: PC_PDB_2019 0x142a25480: fVATSImageSpaceTransitionTime. One definition, two functions: its dynamic initializer 0x142a25480 and its atexit
// destructor 0x142b9b8f0.
SettingT<GameSettingCollection> fVATSImageSpaceTransitionTime("fVATSImageSpaceTransitionTime", 0.15f);
}   // namespace ns_atexit_fVATSImageSpaceTransitionTime

// @f4 0x142b9b930
namespace ns_atexit_fVATSMaxChance {
// src: PC_PDB_2019 0x142a254f0: fVATSMaxChance. One definition, two functions: its dynamic initializer 0x142a254f0 and its atexit
// destructor 0x142b9b930.
SettingT<GameSettingCollection> fVATSMaxChance("fVATSMaxChance", 95.0f);
}   // namespace ns_atexit_fVATSMaxChance

// @f4 0x142b9b970
namespace ns_atexit_fVATSMeleeArmConditionBase {
// src: PC_PDB_2019 0x142a25560: fVATSMeleeArmConditionBase. One definition, two functions: its dynamic initializer 0x142a25560 and its atexit
// destructor 0x142b9b970.
SettingT<GameSettingCollection> fVATSMeleeArmConditionBase("fVATSMeleeArmConditionBase", 0.2f);
}   // namespace ns_atexit_fVATSMeleeArmConditionBase

// @f4 0x142b9b9b0
namespace ns_atexit_fVATSMeleeArmConditionMult {
// src: PC_PDB_2019 0x142a255d0: fVATSMeleeArmConditionMult. One definition, two functions: its dynamic initializer 0x142a255d0 and its atexit
// destructor 0x142b9b9b0.
SettingT<GameSettingCollection> fVATSMeleeArmConditionMult("fVATSMeleeArmConditionMult", 0.8f);
}   // namespace ns_atexit_fVATSMeleeArmConditionMult

// @f4 0x142b9b9f0
namespace ns_atexit_fVATSMeleeChanceMult {
// src: PC_PDB_2019 0x142a25640: fVATSMeleeChanceMult. One definition, two functions: its dynamic initializer 0x142a25640 and its atexit
// destructor 0x142b9b9f0.
SettingT<GameSettingCollection> fVATSMeleeChanceMult("fVATSMeleeChanceMult", 1.0f);
}   // namespace ns_atexit_fVATSMeleeChanceMult

// @f4 0x142b9ba30
namespace ns_atexit_fVATSMeleeChanceToHit {
// src: PC_PDB_2019 0x142a256b0: fVATSMeleeChanceToHit. One definition, two functions: its dynamic initializer 0x142a256b0 and its atexit
// destructor 0x142b9ba30.
SettingT<GameSettingCollection> fVATSMeleeChanceToHit("fVATSMeleeChanceToHit", 1.0f);
}   // namespace ns_atexit_fVATSMeleeChanceToHit

// @f4 0x142b9ba70
namespace ns_atexit_fVATSMeleeChanceToSyncKill {
// src: PC_PDB_2019 0x142a25720: fVATSMeleeChanceToSyncKill. One definition, two functions: its dynamic initializer 0x142a25720 and its atexit
// destructor 0x142b9ba70.
SettingT<GameSettingCollection> fVATSMeleeChanceToSyncKill("fVATSMeleeChanceToSyncKill", 0.2f);
}   // namespace ns_atexit_fVATSMeleeChanceToSyncKill

// @f4 0x142b9bab0
namespace ns_atexit_fVATSMeleeMaxDistance {
// src: PC_PDB_2019 0x142a25790: fVATSMeleeMaxDistance. One definition, two functions: its dynamic initializer 0x142a25790 and its atexit
// destructor 0x142b9bab0.
SettingT<GameSettingCollection> fVATSMeleeMaxDistance("fVATSMeleeMaxDistance", 400.0f);
}   // namespace ns_atexit_fVATSMeleeMaxDistance

// @f4 0x142b9baf0
namespace ns_atexit_fVATSMeleeMaxDistancePathMult {
// src: PC_PDB_2019 0x142a25800: fVATSMeleeMaxDistancePathMult. One definition, two functions: its dynamic initializer 0x142a25800 and its atexit
// destructor 0x142b9baf0.
SettingT<GameSettingCollection> fVATSMeleeMaxDistancePathMult("fVATSMeleeMaxDistancePathMult", 1.5f);
}   // namespace ns_atexit_fVATSMeleeMaxDistancePathMult

// @f4 0x142b9bb30
namespace ns_atexit_fVATSMeleeReachMult {
// src: PC_PDB_2019 0x142a25870: fVATSMeleeReachMult. One definition, two functions: its dynamic initializer 0x142a25870 and its atexit
// destructor 0x142b9bb30.
SettingT<GameSettingCollection> fVATSMeleeReachMult("fVATSMeleeReachMult", 2.0f);
}   // namespace ns_atexit_fVATSMeleeReachMult

// @f4 0x142b9bb70
namespace ns_atexit_fVATSMeleeValidDistExtension {
// src: PC_PDB_2019 0x142a258e0: fVATSMeleeValidDistExtension. One definition, two functions: its dynamic initializer 0x142a258e0 and its atexit
// destructor 0x142b9bb70.
SettingT<GameSettingCollection> fVATSMeleeValidDistExtension("fVATSMeleeValidDistExtension", 200.0f);
}   // namespace ns_atexit_fVATSMeleeValidDistExtension

// @f4 0x142b9bbb0
namespace ns_atexit_fVATSMeleeWarpDistanceMult {
// src: PC_PDB_2019 0x142a25950: fVATSMeleeWarpDistanceMult. One definition, two functions: its dynamic initializer 0x142a25950 and its atexit
// destructor 0x142b9bbb0.
SettingT<GameSettingCollection> fVATSMeleeWarpDistanceMult("fVATSMeleeWarpDistanceMult", 0.5f);
}   // namespace ns_atexit_fVATSMeleeWarpDistanceMult

// @f4 0x142b9bbf0
namespace ns_atexit_fVATSPlayerDamageMult {
// src: PC_PDB_2019 0x142a259c0: fVATSPlayerDamageMult. One definition, two functions: its dynamic initializer 0x142a259c0 and its atexit
// destructor 0x142b9bbf0.
SettingT<GameSettingCollection> fVATSPlayerDamageMult("fVATSPlayerDamageMult", 0.1f);
}   // namespace ns_atexit_fVATSPlayerDamageMult

// @f4 0x142b9bc30
namespace ns_atexit_fVATSPlayerMagicTimeSlowdownMult {
// src: PC_PDB_2019 0x142a25a30: fVATSPlayerMagicTimeSlowdownMult. One definition, two functions: its dynamic initializer 0x142a25a30 and its atexit
// destructor 0x142b9bc30.
SettingT<GameSettingCollection> fVATSPlayerMagicTimeSlowdownMult("fVATSPlayerMagicTimeSlowdownMult", 0.8f);
}   // namespace ns_atexit_fVATSPlayerMagicTimeSlowdownMult

// @f4 0x142b9bc70
namespace ns_atexit_fVATSPlayerMenuDamageMult {
// src: PC_PDB_2019 0x142a25aa0: fVATSPlayerMenuDamageMult. One definition, two functions: its dynamic initializer 0x142a25aa0 and its atexit
// destructor 0x142b9bc70.
SettingT<GameSettingCollection> fVATSPlayerMenuDamageMult("fVATSPlayerMenuDamageMult", 1.0f);
}   // namespace ns_atexit_fVATSPlayerMenuDamageMult

// @f4 0x142b9bcb0
namespace ns_atexit_fVATSRangeSpreadMax {
// src: PC_PDB_2019 0x142a25b10: fVATSRangeSpreadMax. One definition, two functions: its dynamic initializer 0x142a25b10 and its atexit
// destructor 0x142b9bcb0.
SettingT<GameSettingCollection> fVATSRangeSpreadMax("fVATSRangeSpreadMax", 2.0f);
}   // namespace ns_atexit_fVATSRangeSpreadMax

// @f4 0x142b9bcf0
namespace ns_atexit_fVATSRangeSpreadUncertainty {
// src: PC_PDB_2019 0x142a25b80: fVATSRangeSpreadUncertainty. One definition, two functions: its dynamic initializer 0x142a25b80 and its atexit
// destructor 0x142b9bcf0.
SettingT<GameSettingCollection> fVATSRangeSpreadUncertainty("fVATSRangeSpreadUncertainty", 0.2f);
}   // namespace ns_atexit_fVATSRangeSpreadUncertainty

// @f4 0x142b9bd30
namespace ns_atexit_fVATSSafetyMaxAttackTime {
// src: PC_PDB_2019 0x142a25bf0: fVATSSafetyMaxAttackTime. One definition, two functions: its dynamic initializer 0x142a25bf0 and its atexit
// destructor 0x142b9bd30.
SettingT<GameSettingCollection> fVATSSafetyMaxAttackTime("fVATSSafetyMaxAttackTime", 8.0f);
}   // namespace ns_atexit_fVATSSafetyMaxAttackTime

// @f4 0x142b9bd70
namespace ns_atexit_fVATSSafetyMaxReloadTime {
// src: PC_PDB_2019 0x142a25c60: fVATSSafetyMaxReloadTime. One definition, two functions: its dynamic initializer 0x142a25c60 and its atexit
// destructor 0x142b9bd70.
SettingT<GameSettingCollection> fVATSSafetyMaxReloadTime("fVATSSafetyMaxReloadTime", 4.0f);
}   // namespace ns_atexit_fVATSSafetyMaxReloadTime

// @f4 0x142b9bdb0
namespace ns_atexit_fVATSSafetyMaxSyncAttackTime {
// src: PC_PDB_2019 0x142a25cd0: fVATSSafetyMaxSyncAttackTime. One definition, two functions: its dynamic initializer 0x142a25cd0 and its atexit
// destructor 0x142b9bdb0.
SettingT<GameSettingCollection> fVATSSafetyMaxSyncAttackTime("fVATSSafetyMaxSyncAttackTime", 20.0f);
}   // namespace ns_atexit_fVATSSafetyMaxSyncAttackTime

// @f4 0x142b9bdf0
namespace ns_atexit_fVATSSafetyMaxTime {
// src: PC_PDB_2019 0x142a25d40: fVATSSafetyMaxTime. One definition, two functions: its dynamic initializer 0x142a25d40 and its atexit
// destructor 0x142b9bdf0.
SettingT<GameSettingCollection> fVATSSafetyMaxTime("fVATSSafetyMaxTime", 20.0f);
}   // namespace ns_atexit_fVATSSafetyMaxTime

// @f4 0x142b9be30
namespace ns_atexit_fVATSSafetyMaxTimeRanged {
// src: PC_PDB_2019 0x142a25db0: fVATSSafetyMaxTimeRanged. One definition, two functions: its dynamic initializer 0x142a25db0 and its atexit
// destructor 0x142b9be30.
SettingT<GameSettingCollection> fVATSSafetyMaxTimeRanged("fVATSSafetyMaxTimeRanged", 6.0f);
}   // namespace ns_atexit_fVATSSafetyMaxTimeRanged

// @f4 0x142b9be70
namespace ns_atexit_fVATSScreenPercentFactor {
// src: PC_PDB_2019 0x142a25e20: fVATSScreenPercentFactor. One definition, two functions: its dynamic initializer 0x142a25e20 and its atexit
// destructor 0x142b9be70.
SettingT<GameSettingCollection> fVATSScreenPercentFactor("fVATSScreenPercentFactor", 1.0f);
}   // namespace ns_atexit_fVATSScreenPercentFactor

// @f4 0x142b9beb0
namespace ns_atexit_fVATSSkillFactor {
// src: PC_PDB_2019 0x142a25e90: fVATSSkillFactor. One definition, two functions: its dynamic initializer 0x142a25e90 and its atexit
// destructor 0x142b9beb0.
SettingT<GameSettingCollection> fVATSSkillFactor("fVATSSkillFactor", 1.0f);
}   // namespace ns_atexit_fVATSSkillFactor

// @f4 0x142b9bef0
namespace ns_atexit_fVATSSpreadMult {
// src: PC_PDB_2019 0x142a25f00: fVATSSpreadMult. One definition, two functions: its dynamic initializer 0x142a25f00 and its atexit
// destructor 0x142b9bef0.
SettingT<GameSettingCollection> fVATSSpreadMult("fVATSSpreadMult", 1.0f);
}   // namespace ns_atexit_fVATSSpreadMult

// @f4 0x142b9bf30
namespace ns_atexit_fVATSStealthMult {
// src: PC_PDB_2019 0x142a25f70: fVATSStealthMult. One definition, two functions: its dynamic initializer 0x142a25f70 and its atexit
// destructor 0x142b9bf30.
SettingT<GameSettingCollection> fVATSStealthMult("fVATSStealthMult", 0.5f);
}   // namespace ns_atexit_fVATSStealthMult

// @f4 0x142b9bf70
namespace ns_atexit_fVATSStrangerDistance {
// src: PC_PDB_2019 0x142a25fe0: fVATSStrangerDistance. One definition, two functions: its dynamic initializer 0x142a25fe0 and its atexit
// destructor 0x142b9bf70.
SettingT<GameSettingCollection> fVATSStrangerDistance("fVATSStrangerDistance", 256.0f);
}   // namespace ns_atexit_fVATSStrangerDistance

// @f4 0x142b9bfb0
namespace ns_atexit_fVATSStrangerMaxDistance {
// src: PC_PDB_2019 0x142a26050: fVATSStrangerMaxDistance. One definition, two functions: its dynamic initializer 0x142a26050 and its atexit
// destructor 0x142b9bfb0.
SettingT<GameSettingCollection> fVATSStrangerMaxDistance("fVATSStrangerMaxDistance", 1000.0f);
}   // namespace ns_atexit_fVATSStrangerMaxDistance

// @f4 0x142b9bff0
namespace ns_atexit_fVATSStrangerMaxHPPerc {
// src: PC_PDB_2019 0x142a260c0: fVATSStrangerMaxHPPerc. One definition, two functions: its dynamic initializer 0x142a260c0 and its atexit
// destructor 0x142b9bff0.
SettingT<GameSettingCollection> fVATSStrangerMaxHPPerc("fVATSStrangerMaxHPPerc", 0.0f);
}   // namespace ns_atexit_fVATSStrangerMaxHPPerc

// @f4 0x142b9c030
namespace ns_atexit_fVATSTargetMaxNavmeshZOffsetAbove {
// src: PC_PDB_2019 0x142a26130: fVATSTargetMaxNavmeshZOffsetAbove. One definition, two functions: its dynamic initializer 0x142a26130 and its atexit
// destructor 0x142b9c030.
SettingT<GameSettingCollection> fVATSTargetMaxNavmeshZOffsetAbove("fVATSTargetMaxNavmeshZOffsetAbove", 200.0f);
}   // namespace ns_atexit_fVATSTargetMaxNavmeshZOffsetAbove

// @f4 0x142b9c070
namespace ns_atexit_fVATSTargetMaxNavmeshZOffsetBelow {
// src: PC_PDB_2019 0x142a261a0: fVATSTargetMaxNavmeshZOffsetBelow. One definition, two functions: its dynamic initializer 0x142a261a0 and its atexit
// destructor 0x142b9c070.
SettingT<GameSettingCollection> fVATSTargetMaxNavmeshZOffsetBelow("fVATSTargetMaxNavmeshZOffsetBelow", 30.0f);
}   // namespace ns_atexit_fVATSTargetMaxNavmeshZOffsetBelow

// @f4 0x142b9c0b0
namespace ns_atexit_fVATSThrownWeaponRangeMult {
// src: PC_PDB_2019 0x142a26210: fVATSThrownWeaponRangeMult. One definition, two functions: its dynamic initializer 0x142a26210 and its atexit
// destructor 0x142b9c0b0.
SettingT<GameSettingCollection> fVATSThrownWeaponRangeMult("fVATSThrownWeaponRangeMult", 2.0f);
}   // namespace ns_atexit_fVATSThrownWeaponRangeMult

// @f4 0x142b9c0f0
namespace ns_atexit_fWeaponAccuracyConeOfFireNormalizationMax {
// src: PC_PDB_2019 0x142a26280: fWeaponAccuracyConeOfFireNormalizationMax. One definition, two functions: its dynamic initializer 0x142a26280 and its atexit
// destructor 0x142b9c0f0.
SettingT<GameSettingCollection> fWeaponAccuracyConeOfFireNormalizationMax("fWeaponAccuracyConeOfFireNormalizationMax", 20.0f);
}   // namespace ns_atexit_fWeaponAccuracyConeOfFireNormalizationMax

// @f4 0x142b9c130
namespace ns_atexit_fWeaponAccuracyConeOfFireNormalizationMin {
// src: PC_PDB_2019 0x142a262f0: fWeaponAccuracyConeOfFireNormalizationMin. One definition, two functions: its dynamic initializer 0x142a262f0 and its atexit
// destructor 0x142b9c130.
SettingT<GameSettingCollection> fWeaponAccuracyConeOfFireNormalizationMin("fWeaponAccuracyConeOfFireNormalizationMin", 0.0f);
}   // namespace ns_atexit_fWeaponAccuracyConeOfFireNormalizationMin

// @f4 0x142b9c170
namespace ns_atexit_fWeaponAccuracyConeOfFireWeight {
// src: PC_PDB_2019 0x142a26360: fWeaponAccuracyConeOfFireWeight. One definition, two functions: its dynamic initializer 0x142a26360 and its atexit
// destructor 0x142b9c170.
SettingT<GameSettingCollection> fWeaponAccuracyConeOfFireWeight("fWeaponAccuracyConeOfFireWeight", 0.6f);
}   // namespace ns_atexit_fWeaponAccuracyConeOfFireWeight

// @f4 0x142b9c1b0
namespace ns_atexit_fWeaponAccuracyFOVNormalizationMax {
// src: PC_PDB_2019 0x142a263d0: fWeaponAccuracyFOVNormalizationMax. One definition, two functions: its dynamic initializer 0x142a263d0 and its atexit
// destructor 0x142b9c1b0.
SettingT<GameSettingCollection> fWeaponAccuracyFOVNormalizationMax("fWeaponAccuracyFOVNormalizationMax", 12.0f);
}   // namespace ns_atexit_fWeaponAccuracyFOVNormalizationMax

// @f4 0x142b9c1f0
namespace ns_atexit_fWeaponAccuracyFOVNormalizationMin {
// src: PC_PDB_2019 0x142a26440: fWeaponAccuracyFOVNormalizationMin. One definition, two functions: its dynamic initializer 0x142a26440 and its atexit
// destructor 0x142b9c1f0.
SettingT<GameSettingCollection> fWeaponAccuracyFOVNormalizationMin("fWeaponAccuracyFOVNormalizationMin", 0.0f);
}   // namespace ns_atexit_fWeaponAccuracyFOVNormalizationMin

// @f4 0x142b9c230
namespace ns_atexit_fWeaponAccuracyFOVWeight {
// src: PC_PDB_2019 0x142a264b0: fWeaponAccuracyFOVWeight. One definition, two functions: its dynamic initializer 0x142a264b0 and its atexit
// destructor 0x142b9c230.
SettingT<GameSettingCollection> fWeaponAccuracyFOVWeight("fWeaponAccuracyFOVWeight", 0.4f);
}   // namespace ns_atexit_fWeaponAccuracyFOVWeight

// @f4 0x142b9c270
namespace ns_atexit_fWeaponAccuracyRecoilNormalizationMax {
// src: PC_PDB_2019 0x142a26520: fWeaponAccuracyRecoilNormalizationMax. One definition, two functions: its dynamic initializer 0x142a26520 and its atexit
// destructor 0x142b9c270.
SettingT<GameSettingCollection> fWeaponAccuracyRecoilNormalizationMax("fWeaponAccuracyRecoilNormalizationMax", 30.0f);
}   // namespace ns_atexit_fWeaponAccuracyRecoilNormalizationMax

// @f4 0x142b9c2b0
namespace ns_atexit_fWeaponAccuracyRecoilNormalizationMin {
// src: PC_PDB_2019 0x142a26590: fWeaponAccuracyRecoilNormalizationMin. One definition, two functions: its dynamic initializer 0x142a26590 and its atexit
// destructor 0x142b9c2b0.
SettingT<GameSettingCollection> fWeaponAccuracyRecoilNormalizationMin("fWeaponAccuracyRecoilNormalizationMin", 0.0f);
}   // namespace ns_atexit_fWeaponAccuracyRecoilNormalizationMin

// @f4 0x142b9c2f0
namespace ns_atexit_fWeaponAccuracyRecoilWeight {
// src: PC_PDB_2019 0x142a26600: fWeaponAccuracyRecoilWeight. One definition, two functions: its dynamic initializer 0x142a26600 and its atexit
// destructor 0x142b9c2f0.
SettingT<GameSettingCollection> fWeaponAccuracyRecoilWeight("fWeaponAccuracyRecoilWeight", 0.2f);
}   // namespace ns_atexit_fWeaponAccuracyRecoilWeight

// @f4 0x142b9c330
namespace ns_atexit_fWeaponBashMax {
// src: PC_PDB_2019 0x142a26670: fWeaponBashMax. One definition, two functions: its dynamic initializer 0x142a26670 and its atexit
// destructor 0x142b9c330.
SettingT<GameSettingCollection> fWeaponBashMax("fWeaponBashMax", 0.5f);
}   // namespace ns_atexit_fWeaponBashMax

// @f4 0x142b9c370
namespace ns_atexit_fWeaponBashMin {
// src: PC_PDB_2019 0x142a266e0: fWeaponBashMin. One definition, two functions: its dynamic initializer 0x142a266e0 and its atexit
// destructor 0x142b9c370.
SettingT<GameSettingCollection> fWeaponBashMin("fWeaponBashMin", 0.1f);
}   // namespace ns_atexit_fWeaponBashMin

// @f4 0x142b9c3b0
namespace ns_atexit_fWeaponBashPCMax {
// src: PC_PDB_2019 0x142a26750: fWeaponBashPCMax. One definition, two functions: its dynamic initializer 0x142a26750 and its atexit
// destructor 0x142b9c3b0.
SettingT<GameSettingCollection> fWeaponBashPCMax("fWeaponBashPCMax", 0.5f);
}   // namespace ns_atexit_fWeaponBashPCMax

// @f4 0x142b9c3f0
namespace ns_atexit_fWeaponBashPCMin {
// src: PC_PDB_2019 0x142a267c0: fWeaponBashPCMin. One definition, two functions: its dynamic initializer 0x142a267c0 and its atexit
// destructor 0x142b9c3f0.
SettingT<GameSettingCollection> fWeaponBashPCMin("fWeaponBashPCMin", 0.1f);
}   // namespace ns_atexit_fWeaponBashPCMin

// @f4 0x142b9c430
namespace ns_atexit_fWeaponBashSkillUseBase {
// src: PC_PDB_2019 0x142a26830: fWeaponBashSkillUseBase. One definition, two functions: its dynamic initializer 0x142a26830 and its atexit
// destructor 0x142b9c430.
SettingT<GameSettingCollection> fWeaponBashSkillUseBase("fWeaponBashSkillUseBase", 1.0f);
}   // namespace ns_atexit_fWeaponBashSkillUseBase

// @f4 0x142b9c470
namespace ns_atexit_fWeaponBashSkillUseMult {
// src: PC_PDB_2019 0x142a268a0: fWeaponBashSkillUseMult. One definition, two functions: its dynamic initializer 0x142a268a0 and its atexit
// destructor 0x142b9c470.
SettingT<GameSettingCollection> fWeaponBashSkillUseMult("fWeaponBashSkillUseMult", 0.0f);
}   // namespace ns_atexit_fWeaponBashSkillUseMult

// @f4 0x142b9c4b0
namespace ns_atexit_fWeaponBlockSkillUseBase {
// src: PC_PDB_2019 0x142a26910: fWeaponBlockSkillUseBase. One definition, two functions: its dynamic initializer 0x142a26910 and its atexit
// destructor 0x142b9c4b0.
SettingT<GameSettingCollection> fWeaponBlockSkillUseBase("fWeaponBlockSkillUseBase", 0.0f);
}   // namespace ns_atexit_fWeaponBlockSkillUseBase

// @f4 0x142b9c4f0
namespace ns_atexit_fWeaponBlockSkillUseMult {
// src: PC_PDB_2019 0x142a26980: fWeaponBlockSkillUseMult. One definition, two functions: its dynamic initializer 0x142a26980 and its atexit
// destructor 0x142b9c4f0.
SettingT<GameSettingCollection> fWeaponBlockSkillUseMult("fWeaponBlockSkillUseMult", 1.0f);
}   // namespace ns_atexit_fWeaponBlockSkillUseMult

// @f4 0x142b9c530
namespace ns_atexit_fWeaponClutterKnockBipedScale {
// src: PC_PDB_2019 0x142a269f0: fWeaponClutterKnockBipedScale. One definition, two functions: its dynamic initializer 0x142a269f0 and its atexit
// destructor 0x142b9c530.
SettingT<GameSettingCollection> fWeaponClutterKnockBipedScale("fWeaponClutterKnockBipedScale", 5.0f);
}   // namespace ns_atexit_fWeaponClutterKnockBipedScale

// @f4 0x142b9c570
namespace ns_atexit_fWeaponClutterKnockMaxWeaponMass {
// src: PC_PDB_2019 0x142a26a60: fWeaponClutterKnockMaxWeaponMass. One definition, two functions: its dynamic initializer 0x142a26a60 and its atexit
// destructor 0x142b9c570.
SettingT<GameSettingCollection> fWeaponClutterKnockMaxWeaponMass("fWeaponClutterKnockMaxWeaponMass", 5.0f);
}   // namespace ns_atexit_fWeaponClutterKnockMaxWeaponMass

// @f4 0x142b9c5b0
namespace ns_atexit_fWeaponClutterKnockMinClutterMass {
// src: PC_PDB_2019 0x142a26ad0: fWeaponClutterKnockMinClutterMass. One definition, two functions: its dynamic initializer 0x142a26ad0 and its atexit
// destructor 0x142b9c5b0.
SettingT<GameSettingCollection> fWeaponClutterKnockMinClutterMass("fWeaponClutterKnockMinClutterMass", 15.0f);
}   // namespace ns_atexit_fWeaponClutterKnockMinClutterMass

// @f4 0x142b9c5f0
namespace ns_atexit_fWeaponClutterKnockMult {
// src: PC_PDB_2019 0x142a26b40: fWeaponClutterKnockMult. One definition, two functions: its dynamic initializer 0x142a26b40 and its atexit
// destructor 0x142b9c5f0.
SettingT<GameSettingCollection> fWeaponClutterKnockMult("fWeaponClutterKnockMult", 750.0f);
}   // namespace ns_atexit_fWeaponClutterKnockMult

// @f4 0x142b9c630
namespace ns_atexit_fWeaponConditionJam10 {
// src: PC_PDB_2019 0x142a26bb0: fWeaponConditionJam10. One definition, two functions: its dynamic initializer 0x142a26bb0 and its atexit
// destructor 0x142b9c630.
SettingT<GameSettingCollection> fWeaponConditionJam10("fWeaponConditionJam10", 0.0f);
}   // namespace ns_atexit_fWeaponConditionJam10

// @f4 0x142b9c670
namespace ns_atexit_fWeaponConditionJam1 {
// src: PC_PDB_2019 0x142a26c20: fWeaponConditionJam1. One definition, two functions: its dynamic initializer 0x142a26c20 and its atexit
// destructor 0x142b9c670.
SettingT<GameSettingCollection> fWeaponConditionJam1("fWeaponConditionJam1", 0.4f);
}   // namespace ns_atexit_fWeaponConditionJam1

// @f4 0x142b9c6b0
namespace ns_atexit_fWeaponConditionJam2 {
// src: PC_PDB_2019 0x142a26c90: fWeaponConditionJam2. One definition, two functions: its dynamic initializer 0x142a26c90 and its atexit
// destructor 0x142b9c6b0.
SettingT<GameSettingCollection> fWeaponConditionJam2("fWeaponConditionJam2", 0.2f);
}   // namespace ns_atexit_fWeaponConditionJam2

// @f4 0x142b9c6f0
namespace ns_atexit_fWeaponConditionJam3 {
// src: PC_PDB_2019 0x142a26d00: fWeaponConditionJam3. One definition, two functions: its dynamic initializer 0x142a26d00 and its atexit
// destructor 0x142b9c6f0.
SettingT<GameSettingCollection> fWeaponConditionJam3("fWeaponConditionJam3", 0.1f);
}   // namespace ns_atexit_fWeaponConditionJam3

// @f4 0x142b9c730
namespace ns_atexit_fWeaponConditionJam4 {
// src: PC_PDB_2019 0x142a26d70: fWeaponConditionJam4. One definition, two functions: its dynamic initializer 0x142a26d70 and its atexit
// destructor 0x142b9c730.
SettingT<GameSettingCollection> fWeaponConditionJam4("fWeaponConditionJam4", 0.05f);
}   // namespace ns_atexit_fWeaponConditionJam4

// @f4 0x142b9c770
namespace ns_atexit_fWeaponConditionJam5 {
// src: PC_PDB_2019 0x142a26de0: fWeaponConditionJam5. One definition, two functions: its dynamic initializer 0x142a26de0 and its atexit
// destructor 0x142b9c770.
SettingT<GameSettingCollection> fWeaponConditionJam5("fWeaponConditionJam5", 0.0f);
}   // namespace ns_atexit_fWeaponConditionJam5

// @f4 0x142b9c7b0
namespace ns_atexit_fWeaponConditionJam6 {
// src: PC_PDB_2019 0x142a26e50: fWeaponConditionJam6. One definition, two functions: its dynamic initializer 0x142a26e50 and its atexit
// destructor 0x142b9c7b0.
SettingT<GameSettingCollection> fWeaponConditionJam6("fWeaponConditionJam6", 0.0f);
}   // namespace ns_atexit_fWeaponConditionJam6

// @f4 0x142b9c7f0
namespace ns_atexit_fWeaponConditionJam7 {
// src: PC_PDB_2019 0x142a26ec0: fWeaponConditionJam7. One definition, two functions: its dynamic initializer 0x142a26ec0 and its atexit
// destructor 0x142b9c7f0.
SettingT<GameSettingCollection> fWeaponConditionJam7("fWeaponConditionJam7", 0.0f);
}   // namespace ns_atexit_fWeaponConditionJam7

// @f4 0x142b9c830
namespace ns_atexit_fWeaponConditionJam8 {
// src: PC_PDB_2019 0x142a26f30: fWeaponConditionJam8. One definition, two functions: its dynamic initializer 0x142a26f30 and its atexit
// destructor 0x142b9c830.
SettingT<GameSettingCollection> fWeaponConditionJam8("fWeaponConditionJam8", 0.0f);
}   // namespace ns_atexit_fWeaponConditionJam8

// @f4 0x142b9c870
namespace ns_atexit_fWeaponConditionJam9 {
// src: PC_PDB_2019 0x142a26fa0: fWeaponConditionJam9. One definition, two functions: its dynamic initializer 0x142a26fa0 and its atexit
// destructor 0x142b9c870.
SettingT<GameSettingCollection> fWeaponConditionJam9("fWeaponConditionJam9", 0.0f);
}   // namespace ns_atexit_fWeaponConditionJam9

// @f4 0x142b9c8b0
namespace ns_atexit_fWeaponConditionRateOfFire10 {
// src: PC_PDB_2019 0x142a27010: fWeaponConditionRateOfFire10. One definition, two functions: its dynamic initializer 0x142a27010 and its atexit
// destructor 0x142b9c8b0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire10("fWeaponConditionRateOfFire10", 1.0f);
}   // namespace ns_atexit_fWeaponConditionRateOfFire10

// @f4 0x142b9c8f0
namespace ns_atexit_fWeaponConditionRateOfFire1 {
// src: PC_PDB_2019 0x142a27080: fWeaponConditionRateOfFire1. One definition, two functions: its dynamic initializer 0x142a27080 and its atexit
// destructor 0x142b9c8f0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire1("fWeaponConditionRateOfFire1", 0.5f);
}   // namespace ns_atexit_fWeaponConditionRateOfFire1

// @f4 0x142b9c930
namespace ns_atexit_fWeaponConditionRateOfFire2 {
// src: PC_PDB_2019 0x142a270f0: fWeaponConditionRateOfFire2. One definition, two functions: its dynamic initializer 0x142a270f0 and its atexit
// destructor 0x142b9c930.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire2("fWeaponConditionRateOfFire2", 0.55f);
}   // namespace ns_atexit_fWeaponConditionRateOfFire2

// @f4 0x142b9c970
namespace ns_atexit_fWeaponConditionRateOfFire3 {
// src: PC_PDB_2019 0x142a27160: fWeaponConditionRateOfFire3. One definition, two functions: its dynamic initializer 0x142a27160 and its atexit
// destructor 0x142b9c970.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire3("fWeaponConditionRateOfFire3", 0.6f);
}   // namespace ns_atexit_fWeaponConditionRateOfFire3

// @f4 0x142b9c9b0
namespace ns_atexit_fWeaponConditionRateOfFire4 {
// src: PC_PDB_2019 0x142a271d0: fWeaponConditionRateOfFire4. One definition, two functions: its dynamic initializer 0x142a271d0 and its atexit
// destructor 0x142b9c9b0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire4("fWeaponConditionRateOfFire4", 0.65f);
}   // namespace ns_atexit_fWeaponConditionRateOfFire4

// @f4 0x142b9c9f0
namespace ns_atexit_fWeaponConditionRateOfFire5 {
// src: PC_PDB_2019 0x142a27240: fWeaponConditionRateOfFire5. One definition, two functions: its dynamic initializer 0x142a27240 and its atexit
// destructor 0x142b9c9f0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire5("fWeaponConditionRateOfFire5", 0.7f);
}   // namespace ns_atexit_fWeaponConditionRateOfFire5

// @f4 0x142b9ca30
namespace ns_atexit_fWeaponConditionRateOfFire6 {
// src: PC_PDB_2019 0x142a272b0: fWeaponConditionRateOfFire6. One definition, two functions: its dynamic initializer 0x142a272b0 and its atexit
// destructor 0x142b9ca30.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire6("fWeaponConditionRateOfFire6", 0.75f);
}   // namespace ns_atexit_fWeaponConditionRateOfFire6

// @f4 0x142b9ca70
namespace ns_atexit_fWeaponConditionRateOfFire7 {
// src: PC_PDB_2019 0x142a27320: fWeaponConditionRateOfFire7. One definition, two functions: its dynamic initializer 0x142a27320 and its atexit
// destructor 0x142b9ca70.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire7("fWeaponConditionRateOfFire7", 0.8f);
}   // namespace ns_atexit_fWeaponConditionRateOfFire7

// @f4 0x142b9cab0
namespace ns_atexit_fWeaponConditionRateOfFire8 {
// src: PC_PDB_2019 0x142a27390: fWeaponConditionRateOfFire8. One definition, two functions: its dynamic initializer 0x142a27390 and its atexit
// destructor 0x142b9cab0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire8("fWeaponConditionRateOfFire8", 0.85f);
}   // namespace ns_atexit_fWeaponConditionRateOfFire8

// @f4 0x142b9caf0
namespace ns_atexit_fWeaponConditionRateOfFire9 {
// src: PC_PDB_2019 0x142a27400: fWeaponConditionRateOfFire9. One definition, two functions: its dynamic initializer 0x142a27400 and its atexit
// destructor 0x142b9caf0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire9("fWeaponConditionRateOfFire9", 0.9f);
}   // namespace ns_atexit_fWeaponConditionRateOfFire9

// @f4 0x142b9cb30
namespace ns_atexit_fWeaponConditionReloadJam10 {
// src: PC_PDB_2019 0x142a27470: fWeaponConditionReloadJam10. One definition, two functions: its dynamic initializer 0x142a27470 and its atexit
// destructor 0x142b9cb30.
SettingT<GameSettingCollection> fWeaponConditionReloadJam10("fWeaponConditionReloadJam10", 0.0f);
}   // namespace ns_atexit_fWeaponConditionReloadJam10

// @f4 0x142b9cb70
namespace ns_atexit_fWeaponConditionReloadJam1 {
// src: PC_PDB_2019 0x142a274e0: fWeaponConditionReloadJam1. One definition, two functions: its dynamic initializer 0x142a274e0 and its atexit
// destructor 0x142b9cb70.
SettingT<GameSettingCollection> fWeaponConditionReloadJam1("fWeaponConditionReloadJam1", 1.0f);
}   // namespace ns_atexit_fWeaponConditionReloadJam1

// @f4 0x142b9cbb0
namespace ns_atexit_fWeaponConditionReloadJam2 {
// src: PC_PDB_2019 0x142a27550: fWeaponConditionReloadJam2. One definition, two functions: its dynamic initializer 0x142a27550 and its atexit
// destructor 0x142b9cbb0.
SettingT<GameSettingCollection> fWeaponConditionReloadJam2("fWeaponConditionReloadJam2", 0.75f);
}   // namespace ns_atexit_fWeaponConditionReloadJam2

// @f4 0x142b9cbf0
namespace ns_atexit_fWeaponConditionReloadJam3 {
// src: PC_PDB_2019 0x142a275c0: fWeaponConditionReloadJam3. One definition, two functions: its dynamic initializer 0x142a275c0 and its atexit
// destructor 0x142b9cbf0.
SettingT<GameSettingCollection> fWeaponConditionReloadJam3("fWeaponConditionReloadJam3", 0.5f);
}   // namespace ns_atexit_fWeaponConditionReloadJam3

// @f4 0x142b9cc30
namespace ns_atexit_fWeaponConditionReloadJam4 {
// src: PC_PDB_2019 0x142a27630: fWeaponConditionReloadJam4. One definition, two functions: its dynamic initializer 0x142a27630 and its atexit
// destructor 0x142b9cc30.
SettingT<GameSettingCollection> fWeaponConditionReloadJam4("fWeaponConditionReloadJam4", 0.25f);
}   // namespace ns_atexit_fWeaponConditionReloadJam4

// @f4 0x142b9cc70
namespace ns_atexit_fWeaponConditionReloadJam5 {
// src: PC_PDB_2019 0x142a276a0: fWeaponConditionReloadJam5. One definition, two functions: its dynamic initializer 0x142a276a0 and its atexit
// destructor 0x142b9cc70.
SettingT<GameSettingCollection> fWeaponConditionReloadJam5("fWeaponConditionReloadJam5", 0.1f);
}   // namespace ns_atexit_fWeaponConditionReloadJam5

// @f4 0x142b9ccb0
namespace ns_atexit_fWeaponConditionReloadJam6 {
// src: PC_PDB_2019 0x142a27710: fWeaponConditionReloadJam6. One definition, two functions: its dynamic initializer 0x142a27710 and its atexit
// destructor 0x142b9ccb0.
SettingT<GameSettingCollection> fWeaponConditionReloadJam6("fWeaponConditionReloadJam6", 0.0f);
}   // namespace ns_atexit_fWeaponConditionReloadJam6

// @f4 0x142b9ccf0
namespace ns_atexit_fWeaponConditionReloadJam7 {
// src: PC_PDB_2019 0x142a27780: fWeaponConditionReloadJam7. One definition, two functions: its dynamic initializer 0x142a27780 and its atexit
// destructor 0x142b9ccf0.
SettingT<GameSettingCollection> fWeaponConditionReloadJam7("fWeaponConditionReloadJam7", 0.0f);
}   // namespace ns_atexit_fWeaponConditionReloadJam7

// @f4 0x142b9cd30
namespace ns_atexit_fWeaponConditionReloadJam8 {
// src: PC_PDB_2019 0x142a277f0: fWeaponConditionReloadJam8. One definition, two functions: its dynamic initializer 0x142a277f0 and its atexit
// destructor 0x142b9cd30.
SettingT<GameSettingCollection> fWeaponConditionReloadJam8("fWeaponConditionReloadJam8", 0.0f);
}   // namespace ns_atexit_fWeaponConditionReloadJam8

// @f4 0x142b9cd70
namespace ns_atexit_fWeaponConditionReloadJam9 {
// src: PC_PDB_2019 0x142a27860: fWeaponConditionReloadJam9. One definition, two functions: its dynamic initializer 0x142a27860 and its atexit
// destructor 0x142b9cd70.
SettingT<GameSettingCollection> fWeaponConditionReloadJam9("fWeaponConditionReloadJam9", 0.0f);
}   // namespace ns_atexit_fWeaponConditionReloadJam9

// @f4 0x142b9cdb0
namespace ns_atexit_fWeaponConditionSpread10 {
// src: PC_PDB_2019 0x142a278d0: fWeaponConditionSpread10. One definition, two functions: its dynamic initializer 0x142a278d0 and its atexit
// destructor 0x142b9cdb0.
SettingT<GameSettingCollection> fWeaponConditionSpread10("fWeaponConditionSpread10", 0.0f);
}   // namespace ns_atexit_fWeaponConditionSpread10

// @f4 0x142b9cdf0
namespace ns_atexit_fWeaponConditionSpread1 {
// src: PC_PDB_2019 0x142a27940: fWeaponConditionSpread1. One definition, two functions: its dynamic initializer 0x142a27940 and its atexit
// destructor 0x142b9cdf0.
SettingT<GameSettingCollection> fWeaponConditionSpread1("fWeaponConditionSpread1", 1.0f);
}   // namespace ns_atexit_fWeaponConditionSpread1

// @f4 0x142b9ce30
namespace ns_atexit_fWeaponConditionSpread2 {
// src: PC_PDB_2019 0x142a279b0: fWeaponConditionSpread2. One definition, two functions: its dynamic initializer 0x142a279b0 and its atexit
// destructor 0x142b9ce30.
SettingT<GameSettingCollection> fWeaponConditionSpread2("fWeaponConditionSpread2", 0.8f);
}   // namespace ns_atexit_fWeaponConditionSpread2

// @f4 0x142b9ce70
namespace ns_atexit_fWeaponConditionSpread3 {
// src: PC_PDB_2019 0x142a27a20: fWeaponConditionSpread3. One definition, two functions: its dynamic initializer 0x142a27a20 and its atexit
// destructor 0x142b9ce70.
SettingT<GameSettingCollection> fWeaponConditionSpread3("fWeaponConditionSpread3", 0.7f);
}   // namespace ns_atexit_fWeaponConditionSpread3

// @f4 0x142b9ceb0
namespace ns_atexit_fWeaponConditionSpread4 {
// src: PC_PDB_2019 0x142a27a90: fWeaponConditionSpread4. One definition, two functions: its dynamic initializer 0x142a27a90 and its atexit
// destructor 0x142b9ceb0.
SettingT<GameSettingCollection> fWeaponConditionSpread4("fWeaponConditionSpread4", 0.6f);
}   // namespace ns_atexit_fWeaponConditionSpread4

// @f4 0x142b9cef0
namespace ns_atexit_fWeaponConditionSpread5 {
// src: PC_PDB_2019 0x142a27b00: fWeaponConditionSpread5. One definition, two functions: its dynamic initializer 0x142a27b00 and its atexit
// destructor 0x142b9cef0.
SettingT<GameSettingCollection> fWeaponConditionSpread5("fWeaponConditionSpread5", 0.5f);
}   // namespace ns_atexit_fWeaponConditionSpread5

// @f4 0x142b9cf30
namespace ns_atexit_fWeaponConditionSpread6 {
// src: PC_PDB_2019 0x142a27b70: fWeaponConditionSpread6. One definition, two functions: its dynamic initializer 0x142a27b70 and its atexit
// destructor 0x142b9cf30.
SettingT<GameSettingCollection> fWeaponConditionSpread6("fWeaponConditionSpread6", 0.4f);
}   // namespace ns_atexit_fWeaponConditionSpread6

// @f4 0x142b9cf70
namespace ns_atexit_fWeaponConditionSpread7 {
// src: PC_PDB_2019 0x142a27be0: fWeaponConditionSpread7. One definition, two functions: its dynamic initializer 0x142a27be0 and its atexit
// destructor 0x142b9cf70.
SettingT<GameSettingCollection> fWeaponConditionSpread7("fWeaponConditionSpread7", 0.3f);
}   // namespace ns_atexit_fWeaponConditionSpread7

// @f4 0x142b9cfb0
namespace ns_atexit_fWeaponConditionSpread8 {
// src: PC_PDB_2019 0x142a27c50: fWeaponConditionSpread8. One definition, two functions: its dynamic initializer 0x142a27c50 and its atexit
// destructor 0x142b9cfb0.
SettingT<GameSettingCollection> fWeaponConditionSpread8("fWeaponConditionSpread8", 0.2f);
}   // namespace ns_atexit_fWeaponConditionSpread8

// @f4 0x142b9cff0
namespace ns_atexit_fWeaponConditionSpread9 {
// src: PC_PDB_2019 0x142a27cc0: fWeaponConditionSpread9. One definition, two functions: its dynamic initializer 0x142a27cc0 and its atexit
// destructor 0x142b9cff0.
SettingT<GameSettingCollection> fWeaponConditionSpread9("fWeaponConditionSpread9", 0.1f);
}   // namespace ns_atexit_fWeaponConditionSpread9

// @f4 0x142b9d030
namespace ns_atexit_fWeaponTwoHandedAnimationSpeedMult {
// src: PC_PDB_2019 0x142a27d30: fWeaponTwoHandedAnimationSpeedMult. One definition, two functions: its dynamic initializer 0x142a27d30 and its atexit
// destructor 0x142b9d030.
SettingT<GameSettingCollection> fWeaponTwoHandedAnimationSpeedMult("fWeaponTwoHandedAnimationSpeedMult", 1.5f);
}   // namespace ns_atexit_fWeaponTwoHandedAnimationSpeedMult

// @f4 0x142b9d070
namespace ns_atexit_iAICombatMaxAllySummonCount {
// src: PC_PDB_2019 0x142a27da0: iAICombatMaxAllySummonCount. One definition, two functions: its dynamic initializer 0x142a27da0 and its atexit
// destructor 0x142b9d070.
SettingT<GameSettingCollection> iAICombatMaxAllySummonCount("iAICombatMaxAllySummonCount", 3);
}   // namespace ns_atexit_iAICombatMaxAllySummonCount

// @f4 0x142b9d0b0
namespace ns_atexit_iAICombatMinDetection {
// src: PC_PDB_2019 0x142a27e00: iAICombatMinDetection. One definition, two functions: its dynamic initializer 0x142a27e00 and its atexit
// destructor 0x142b9d0b0.
SettingT<GameSettingCollection> iAICombatMinDetection("iAICombatMinDetection", -50);
}   // namespace ns_atexit_iAICombatMinDetection

// @f4 0x142b9d0f0
namespace ns_atexit_iAICombatRestoreHealthPercentage {
// src: PC_PDB_2019 0x142a27e60: iAICombatRestoreHealthPercentage. One definition, two functions: its dynamic initializer 0x142a27e60 and its atexit
// destructor 0x142b9d0f0.
SettingT<GameSettingCollection> iAICombatRestoreHealthPercentage("iAICombatRestoreHealthPercentage", 30);
}   // namespace ns_atexit_iAICombatRestoreHealthPercentage

// @f4 0x142b9d130
namespace ns_atexit_iAICombatRestoreMagickaPercentage {
// src: PC_PDB_2019 0x142a27ec0: iAICombatRestoreMagickaPercentage. One definition, two functions: its dynamic initializer 0x142a27ec0 and its atexit
// destructor 0x142b9d130.
SettingT<GameSettingCollection> iAICombatRestoreMagickaPercentage("iAICombatRestoreMagickaPercentage", 30);
}   // namespace ns_atexit_iAICombatRestoreMagickaPercentage

// @f4 0x142b9d170
namespace ns_atexit_iAIFleeMaxHitCount {
// src: PC_PDB_2019 0x142a27f20: iAIFleeMaxHitCount. One definition, two functions: its dynamic initializer 0x142a27f20 and its atexit
// destructor 0x142b9d170.
SettingT<GameSettingCollection> iAIFleeMaxHitCount("iAIFleeMaxHitCount", 3);
}   // namespace ns_atexit_iAIFleeMaxHitCount

// @f4 0x142b9d1b0
namespace ns_atexit_iAINPCRacePowerChance {
// src: PC_PDB_2019 0x142a27f80: iAINPCRacePowerChance. One definition, two functions: its dynamic initializer 0x142a27f80 and its atexit
// destructor 0x142b9d1b0.
SettingT<GameSettingCollection> iAINPCRacePowerChance("iAINPCRacePowerChance", 5);
}   // namespace ns_atexit_iAINPCRacePowerChance

// @f4 0x142b9d1f0
namespace ns_atexit_iAimingNumIterations {
// src: PC_PDB_2019 0x142a27fe0: iAimingNumIterations. One definition, two functions: its dynamic initializer 0x142a27fe0 and its atexit
// destructor 0x142b9d1f0.
SettingT<GameSettingCollection> iAimingNumIterations("iAimingNumIterations", 10);
}   // namespace ns_atexit_iAimingNumIterations

// @f4 0x142b9d230
namespace ns_atexit_iArmorDamageBootsChance {
// src: PC_PDB_2019 0x142a28040: iArmorDamageBootsChance. One definition, two functions: its dynamic initializer 0x142a28040 and its atexit
// destructor 0x142b9d230.
SettingT<GameSettingCollection> iArmorDamageBootsChance("iArmorDamageBootsChance", 10);
}   // namespace ns_atexit_iArmorDamageBootsChance

// @f4 0x142b9d270
namespace ns_atexit_iArmorDamageCuirassChance {
// src: PC_PDB_2019 0x142a280a0: iArmorDamageCuirassChance. One definition, two functions: its dynamic initializer 0x142a280a0 and its atexit
// destructor 0x142b9d270.
SettingT<GameSettingCollection> iArmorDamageCuirassChance("iArmorDamageCuirassChance", 25);
}   // namespace ns_atexit_iArmorDamageCuirassChance

// @f4 0x142b9d2b0
namespace ns_atexit_iArmorDamageGauntletsChance {
// src: PC_PDB_2019 0x142a28100: iArmorDamageGauntletsChance. One definition, two functions: its dynamic initializer 0x142a28100 and its atexit
// destructor 0x142b9d2b0.
SettingT<GameSettingCollection> iArmorDamageGauntletsChance("iArmorDamageGauntletsChance", 10);
}   // namespace ns_atexit_iArmorDamageGauntletsChance

// @f4 0x142b9d2f0
namespace ns_atexit_iArmorDamageGreavesChance {
// src: PC_PDB_2019 0x142a28160: iArmorDamageGreavesChance. One definition, two functions: its dynamic initializer 0x142a28160 and its atexit
// destructor 0x142b9d2f0.
SettingT<GameSettingCollection> iArmorDamageGreavesChance("iArmorDamageGreavesChance", 15);
}   // namespace ns_atexit_iArmorDamageGreavesChance

// @f4 0x142b9d330
namespace ns_atexit_iArmorDamageHelmChance {
// src: PC_PDB_2019 0x142a281c0: iArmorDamageHelmChance. One definition, two functions: its dynamic initializer 0x142a281c0 and its atexit
// destructor 0x142b9d330.
SettingT<GameSettingCollection> iArmorDamageHelmChance("iArmorDamageHelmChance", 10);
}   // namespace ns_atexit_iArmorDamageHelmChance

// @f4 0x142b9d370
namespace ns_atexit_iArmorDamageShieldChance {
// src: PC_PDB_2019 0x142a28220: iArmorDamageShieldChance. One definition, two functions: its dynamic initializer 0x142a28220 and its atexit
// destructor 0x142b9d370.
SettingT<GameSettingCollection> iArmorDamageShieldChance("iArmorDamageShieldChance", 30);
}   // namespace ns_atexit_iArmorDamageShieldChance

// @f4 0x142b9d3b0
namespace ns_atexit_iArrowInventoryChance {
// src: PC_PDB_2019 0x142a28280: iArrowInventoryChance. One definition, two functions: its dynamic initializer 0x142a28280 and its atexit
// destructor 0x142b9d3b0.
SettingT<GameSettingCollection> iArrowInventoryChance("iArrowInventoryChance", 50);
}   // namespace ns_atexit_iArrowInventoryChance

// @f4 0x142b9d3f0
namespace ns_atexit_iArrowMaxCount {
// src: PC_PDB_2019 0x142a282e0: iArrowMaxCount. One definition, two functions: its dynamic initializer 0x142a282e0 and its atexit
// destructor 0x142b9d3f0.
SettingT<GameSettingCollection> iArrowMaxCount("iArrowMaxCount", 32);
}   // namespace ns_atexit_iArrowMaxCount

// @f4 0x142b9d430
namespace ns_atexit_iAvoidHurtingNonTargetsResponsibility {
// src: PC_PDB_2019 0x142a28340: iAvoidHurtingNonTargetsResponsibility. One definition, two functions: its dynamic initializer 0x142a28340 and its atexit
// destructor 0x142b9d430.
SettingT<GameSettingCollection> iAvoidHurtingNonTargetsResponsibility("iAvoidHurtingNonTargetsResponsibility", 50);
}   // namespace ns_atexit_iAvoidHurtingNonTargetsResponsibility

// @f4 0x142b9d470
namespace ns_atexit_iBallisticProjectilePathPickSegments {
// src: PC_PDB_2019 0x142a283a0: iBallisticProjectilePathPickSegments. One definition, two functions: its dynamic initializer 0x142a283a0 and its atexit
// destructor 0x142b9d470.
SettingT<GameSettingCollection> iBallisticProjectilePathPickSegments("iBallisticProjectilePathPickSegments", 4);
}   // namespace ns_atexit_iBallisticProjectilePathPickSegments

// @f4 0x142b9d4b0
namespace ns_atexit_iBallisticProjectilePathPickSegmentsPlayer {
// src: PC_PDB_2019 0x142a28400: iBallisticProjectilePathPickSegmentsPlayer. One definition, two functions: its dynamic initializer 0x142a28400 and its atexit
// destructor 0x142b9d4b0.
SettingT<GameSettingCollection> iBallisticProjectilePathPickSegmentsPlayer("iBallisticProjectilePathPickSegmentsPlayer", 32);
}   // namespace ns_atexit_iBallisticProjectilePathPickSegmentsPlayer

// @f4 0x142b9d4f0
namespace ns_atexit_iBloodSplatterMaxCount {
// src: PC_PDB_2019 0x142a28460: iBloodSplatterMaxCount. One definition, two functions: its dynamic initializer 0x142a28460 and its atexit
// destructor 0x142b9d4f0.
SettingT<GameSettingCollection> iBloodSplatterMaxCount("iBloodSplatterMaxCount", 10);
}   // namespace ns_atexit_iBloodSplatterMaxCount

// @f4 0x142b9d530
namespace ns_atexit_iCombatCastDrainMinimumValue {
// src: PC_PDB_2019 0x142a284c0: iCombatCastDrainMinimumValue. One definition, two functions: its dynamic initializer 0x142a284c0 and its atexit
// destructor 0x142b9d530.
SettingT<GameSettingCollection> iCombatCastDrainMinimumValue("iCombatCastDrainMinimumValue", 1);
}   // namespace ns_atexit_iCombatCastDrainMinimumValue

// @f4 0x142b9d570
namespace ns_atexit_iCombatDismemberPartChance {
// src: PC_PDB_2019 0x142a28520: iCombatDismemberPartChance. One definition, two functions: its dynamic initializer 0x142a28520 and its atexit
// destructor 0x142b9d570.
SettingT<GameSettingCollection> iCombatDismemberPartChance("iCombatDismemberPartChance", 25);
}   // namespace ns_atexit_iCombatDismemberPartChance

// @f4 0x142b9d5b0
namespace ns_atexit_iCombatExplodePartChance {
// src: PC_PDB_2019 0x142a28580: iCombatExplodePartChance. One definition, two functions: its dynamic initializer 0x142a28580 and its atexit
// destructor 0x142b9d5b0.
SettingT<GameSettingCollection> iCombatExplodePartChance("iCombatExplodePartChance", 5);
}   // namespace ns_atexit_iCombatExplodePartChance

// @f4 0x142b9d5f0
namespace ns_atexit_iCombatHighPriorityModifier {
// src: PC_PDB_2019 0x142a285e0: iCombatHighPriorityModifier. One definition, two functions: its dynamic initializer 0x142a285e0 and its atexit
// destructor 0x142b9d5f0.
SettingT<GameSettingCollection> iCombatHighPriorityModifier("iCombatHighPriorityModifier", 100);
}   // namespace ns_atexit_iCombatHighPriorityModifier

// @f4 0x142b9d630
namespace ns_atexit_iCombatTargetPlayerSoftCap {
// src: PC_PDB_2019 0x142a28640: iCombatTargetPlayerSoftCap. One definition, two functions: its dynamic initializer 0x142a28640 and its atexit
// destructor 0x142b9d630.
SettingT<GameSettingCollection> iCombatTargetPlayerSoftCap("iCombatTargetPlayerSoftCap", 15);
}   // namespace ns_atexit_iCombatTargetPlayerSoftCap

// @f4 0x142b9d670
namespace ns_atexit_iDebrisMaxCount {
// src: PC_PDB_2019 0x142a286a0: iDebrisMaxCount. One definition, two functions: its dynamic initializer 0x142a286a0 and its atexit
// destructor 0x142b9d670.
SettingT<GameSettingCollection> iDebrisMaxCount("iDebrisMaxCount", 25);
}   // namespace ns_atexit_iDebrisMaxCount

// @f4 0x142b9d6b0
namespace ns_atexit_iDismemberBloodDecalCount {
// src: PC_PDB_2019 0x142a28700: iDismemberBloodDecalCount. One definition, two functions: its dynamic initializer 0x142a28700 and its atexit
// destructor 0x142b9d6b0.
SettingT<GameSettingCollection> iDismemberBloodDecalCount("iDismemberBloodDecalCount", 10);
}   // namespace ns_atexit_iDismemberBloodDecalCount

// @f4 0x142b9d6f0
namespace ns_atexit_iIronSightsDOFMode {
// src: PC_PDB_2019 0x142a28760: iIronSightsDOFMode. One definition, two functions: its dynamic initializer 0x142a28760 and its atexit
// destructor 0x142b9d6f0.
SettingT<GameSettingCollection> iIronSightsDOFMode("iIronSightsDOFMode", 1);
}   // namespace ns_atexit_iIronSightsDOFMode

// @f4 0x142b9d730
namespace ns_atexit_iKillCamLevelOffset {
// src: PC_PDB_2019 0x142a287c0: iKillCamLevelOffset. One definition, two functions: its dynamic initializer 0x142a287c0 and its atexit
// destructor 0x142b9d730.
SettingT<GameSettingCollection> iKillCamLevelOffset("iKillCamLevelOffset", 4);
}   // namespace ns_atexit_iKillCamLevelOffset

// @f4 0x142b9d770
namespace ns_atexit_iLargeProjectilePickCount {
// src: PC_PDB_2019 0x142a28820: iLargeProjectilePickCount. One definition, two functions: its dynamic initializer 0x142a28820 and its atexit
// destructor 0x142b9d770.
SettingT<GameSettingCollection> iLargeProjectilePickCount("iLargeProjectilePickCount", 4);
}   // namespace ns_atexit_iLargeProjectilePickCount

// @f4 0x142b9d7b0
namespace ns_atexit_iMessCrippledLimbExplodeBonus {
// src: PC_PDB_2019 0x142a28880: iMessCrippledLimbExplodeBonus. One definition, two functions: its dynamic initializer 0x142a28880 and its atexit
// destructor 0x142b9d7b0.
SettingT<GameSettingCollection> iMessCrippledLimbExplodeBonus("iMessCrippledLimbExplodeBonus", 50);
}   // namespace ns_atexit_iMessCrippledLimbExplodeBonus

// @f4 0x142b9d7f0
namespace ns_atexit_iMessIntactLimbDismemberChance {
// src: PC_PDB_2019 0x142a288e0: iMessIntactLimbDismemberChance. One definition, two functions: its dynamic initializer 0x142a288e0 and its atexit
// destructor 0x142b9d7f0.
SettingT<GameSettingCollection> iMessIntactLimbDismemberChance("iMessIntactLimbDismemberChance", 75);
}   // namespace ns_atexit_iMessIntactLimbDismemberChance

// @f4 0x142b9d830
namespace ns_atexit_iMessIntactLimbExplodeBonus {
// src: PC_PDB_2019 0x142a28940: iMessIntactLimbExplodeBonus. One definition, two functions: its dynamic initializer 0x142a28940 and its atexit
// destructor 0x142b9d830.
SettingT<GameSettingCollection> iMessIntactLimbExplodeBonus("iMessIntactLimbExplodeBonus", 50);
}   // namespace ns_atexit_iMessIntactLimbExplodeBonus

// @f4 0x142b9d870
namespace ns_atexit_iMessTargetedLimbExplodeBonus {
// src: PC_PDB_2019 0x142a289a0: iMessTargetedLimbExplodeBonus. One definition, two functions: its dynamic initializer 0x142a289a0 and its atexit
// destructor 0x142b9d870.
SettingT<GameSettingCollection> iMessTargetedLimbExplodeBonus("iMessTargetedLimbExplodeBonus", 50);
}   // namespace ns_atexit_iMessTargetedLimbExplodeBonus

// @f4 0x142b9d8b0
namespace ns_atexit_iMessTorsoExplodeChance {
// src: PC_PDB_2019 0x142a28a00: iMessTorsoExplodeChance. One definition, two functions: its dynamic initializer 0x142a28a00 and its atexit
// destructor 0x142b9d8b0.
SettingT<GameSettingCollection> iMessTorsoExplodeChance("iMessTorsoExplodeChance", 50);
}   // namespace ns_atexit_iMessTorsoExplodeChance

// @f4 0x142b9d8f0
namespace ns_atexit_iMineDisarmExperience {
// src: PC_PDB_2019 0x142a28a60: iMineDisarmExperience. One definition, two functions: its dynamic initializer 0x142a28a60 and its atexit
// destructor 0x142b9d8f0.
SettingT<GameSettingCollection> iMineDisarmExperience("iMineDisarmExperience", 0);
}   // namespace ns_atexit_iMineDisarmExperience

// @f4 0x142b9d930
namespace ns_atexit_iPartialCrippleAV {
// src: PC_PDB_2019 0x142a28ac0: iPartialCrippleAV. One definition, two functions: its dynamic initializer 0x142a28ac0 and its atexit
// destructor 0x142b9d930.
SettingT<GameSettingCollection> iPartialCrippleAV("iPartialCrippleAV", 30);
}   // namespace ns_atexit_iPartialCrippleAV

// @f4 0x142b9d970
namespace ns_atexit_iPerkAttackDisarmChance {
// src: PC_PDB_2019 0x142a28b20: iPerkAttackDisarmChance. One definition, two functions: its dynamic initializer 0x142a28b20 and its atexit
// destructor 0x142b9d970.
SettingT<GameSettingCollection> iPerkAttackDisarmChance("iPerkAttackDisarmChance", 5);
}   // namespace ns_atexit_iPerkAttackDisarmChance

// @f4 0x142b9d9b0
namespace ns_atexit_iPerkBlockDisarmChance {
// src: PC_PDB_2019 0x142a28b80: iPerkBlockDisarmChance. One definition, two functions: its dynamic initializer 0x142a28b80 and its atexit
// destructor 0x142b9d9b0.
SettingT<GameSettingCollection> iPerkBlockDisarmChance("iPerkBlockDisarmChance", 5);
}   // namespace ns_atexit_iPerkBlockDisarmChance

// @f4 0x142b9d9f0
namespace ns_atexit_iPerkBlockStaggerChance {
// src: PC_PDB_2019 0x142a28be0: iPerkBlockStaggerChance. One definition, two functions: its dynamic initializer 0x142a28be0 and its atexit
// destructor 0x142b9d9f0.
SettingT<GameSettingCollection> iPerkBlockStaggerChance("iPerkBlockStaggerChance", 5);
}   // namespace ns_atexit_iPerkBlockStaggerChance

// @f4 0x142b9da30
namespace ns_atexit_iPerkGrenadeTrajectorySplineColor {
// src: PC_PDB_2019 0x142a28c40: iPerkGrenadeTrajectorySplineColor. One definition, two functions: its dynamic initializer 0x142a28c40 and its atexit
// destructor 0x142b9da30.
SettingT<GameSettingCollection> iPerkGrenadeTrajectorySplineColor("iPerkGrenadeTrajectorySplineColor", 7076989);
}   // namespace ns_atexit_iPerkGrenadeTrajectorySplineColor

// @f4 0x142b9da70
namespace ns_atexit_iPerkGrenadeTrajectorySplineSliceCount {
// src: PC_PDB_2019 0x142a28ca0: iPerkGrenadeTrajectorySplineSliceCount. One definition, two functions: its dynamic initializer 0x142a28ca0 and its atexit
// destructor 0x142b9da70.
SettingT<GameSettingCollection> iPerkGrenadeTrajectorySplineSliceCount("iPerkGrenadeTrajectorySplineSliceCount", 12);
}   // namespace ns_atexit_iPerkGrenadeTrajectorySplineSliceCount

// @f4 0x142b9dab0
namespace ns_atexit_iPerkGrenadeTrajectoryStartSegmentCount {
// src: PC_PDB_2019 0x142a28d00: iPerkGrenadeTrajectoryStartSegmentCount. One definition, two functions: its dynamic initializer 0x142a28d00 and its atexit
// destructor 0x142b9dab0.
SettingT<GameSettingCollection> iPerkGrenadeTrajectoryStartSegmentCount("iPerkGrenadeTrajectoryStartSegmentCount", 10);
}   // namespace ns_atexit_iPerkGrenadeTrajectoryStartSegmentCount

// @f4 0x142b9daf0
namespace ns_atexit_iPerkHandToHandBlockRecoilChance {
// src: PC_PDB_2019 0x142a28d60: iPerkHandToHandBlockRecoilChance. One definition, two functions: its dynamic initializer 0x142a28d60 and its atexit
// destructor 0x142b9daf0.
SettingT<GameSettingCollection> iPerkHandToHandBlockRecoilChance("iPerkHandToHandBlockRecoilChance", 25);
}   // namespace ns_atexit_iPerkHandToHandBlockRecoilChance

// @f4 0x142b9db30
namespace ns_atexit_iPerkLightArmorMasterMinSum {
// src: PC_PDB_2019 0x142a28dc0: iPerkLightArmorMasterMinSum. One definition, two functions: its dynamic initializer 0x142a28dc0 and its atexit
// destructor 0x142b9db30.
SettingT<GameSettingCollection> iPerkLightArmorMasterMinSum("iPerkLightArmorMasterMinSum", 5);
}   // namespace ns_atexit_iPerkLightArmorMasterMinSum

// @f4 0x142b9db70
namespace ns_atexit_iPerkMarksmanKnockdownChance {
// src: PC_PDB_2019 0x142a28e20: iPerkMarksmanKnockdownChance. One definition, two functions: its dynamic initializer 0x142a28e20 and its atexit
// destructor 0x142b9db70.
SettingT<GameSettingCollection> iPerkMarksmanKnockdownChance("iPerkMarksmanKnockdownChance", 5);
}   // namespace ns_atexit_iPerkMarksmanKnockdownChance

// @f4 0x142b9dbb0
namespace ns_atexit_iPerkMarksmanParalyzeChance {
// src: PC_PDB_2019 0x142a28e80: iPerkMarksmanParalyzeChance. One definition, two functions: its dynamic initializer 0x142a28e80 and its atexit
// destructor 0x142b9dbb0.
SettingT<GameSettingCollection> iPerkMarksmanParalyzeChance("iPerkMarksmanParalyzeChance", 5);
}   // namespace ns_atexit_iPerkMarksmanParalyzeChance

// @f4 0x142b9dbf0
namespace ns_atexit_iPlayerCoverPeekIntervalCount {
// src: PC_PDB_2019 0x142a28ee0: iPlayerCoverPeekIntervalCount. One definition, two functions: its dynamic initializer 0x142a28ee0 and its atexit
// destructor 0x142b9dbf0.
SettingT<GameSettingCollection> iPlayerCoverPeekIntervalCount("iPlayerCoverPeekIntervalCount", 8);
}   // namespace ns_atexit_iPlayerCoverPeekIntervalCount

// @f4 0x142b9dc30
namespace ns_atexit_iPlayerCoverPeekOverIntervalCount {
// src: PC_PDB_2019 0x142a28f40: iPlayerCoverPeekOverIntervalCount. One definition, two functions: its dynamic initializer 0x142a28f40 and its atexit
// destructor 0x142b9dc30.
SettingT<GameSettingCollection> iPlayerCoverPeekOverIntervalCount("iPlayerCoverPeekOverIntervalCount", 2);
}   // namespace ns_atexit_iPlayerCoverPeekOverIntervalCount

// @f4 0x142b9dc70
namespace ns_atexit_iProjectileMaxRefCount {
// src: PC_PDB_2019 0x142a28fa0: iProjectileMaxRefCount. One definition, two functions: its dynamic initializer 0x142a28fa0 and its atexit
// destructor 0x142b9dc70.
SettingT<GameSettingCollection> iProjectileMaxRefCount("iProjectileMaxRefCount", 15);
}   // namespace ns_atexit_iProjectileMaxRefCount

// @f4 0x142b9dcb0
namespace ns_atexit_iProjectileMineShooterCanTrigger {
// src: PC_PDB_2019 0x142a29000: iProjectileMineShooterCanTrigger. One definition, two functions: its dynamic initializer 0x142a29000 and its atexit
// destructor 0x142b9dcb0.
SettingT<GameSettingCollection> iProjectileMineShooterCanTrigger("iProjectileMineShooterCanTrigger", 0);
}   // namespace ns_atexit_iProjectileMineShooterCanTrigger

// @f4 0x142b9dcf0
namespace ns_atexit_iStaggerAttackChance {
// src: PC_PDB_2019 0x142a29060: iStaggerAttackChance. One definition, two functions: its dynamic initializer 0x142a29060 and its atexit
// destructor 0x142b9dcf0.
SettingT<GameSettingCollection> iStaggerAttackChance("iStaggerAttackChance", 100);
}   // namespace ns_atexit_iStaggerAttackChance

// @f4 0x142b9dd30
namespace ns_atexit_iStaggerBlockOffset {
// src: PC_PDB_2019 0x142a290c0: iStaggerBlockOffset. One definition, two functions: its dynamic initializer 0x142a290c0 and its atexit
// destructor 0x142b9dd30.
SettingT<GameSettingCollection> iStaggerBlockOffset("iStaggerBlockOffset", 1);
}   // namespace ns_atexit_iStaggerBlockOffset

// @f4 0x142b9dd70
namespace ns_atexit_iVATSCameraHitDist {
// src: PC_PDB_2019 0x142a29120: iVATSCameraHitDist. One definition, two functions: its dynamic initializer 0x142a29120 and its atexit
// destructor 0x142b9dd70.
SettingT<GameSettingCollection> iVATSCameraHitDist("iVATSCameraHitDist", 100);
}   // namespace ns_atexit_iVATSCameraHitDist

// @f4 0x142b9ddb0
namespace ns_atexit_iVATSStrangerMaxHP {
// src: PC_PDB_2019 0x142a29180: iVATSStrangerMaxHP. One definition, two functions: its dynamic initializer 0x142a29180 and its atexit
// destructor 0x142b9ddb0.
SettingT<GameSettingCollection> iVATSStrangerMaxHP("iVATSStrangerMaxHP", 50);
}   // namespace ns_atexit_iVATSStrangerMaxHP

// @f4 0x142b9ddf0
namespace ns_atexit_iWeaponCriticalHitDropChance {
// src: PC_PDB_2019 0x142a291e0: iWeaponCriticalHitDropChance. One definition, two functions: its dynamic initializer 0x142a291e0 and its atexit
// destructor 0x142b9ddf0.
SettingT<GameSettingCollection> iWeaponCriticalHitDropChance("iWeaponCriticalHitDropChance", 100);
}   // namespace ns_atexit_iWeaponCriticalHitDropChance

// @f4 0x142b9de30
namespace ns_atexit_sActivateCreatureCalmed {
// src: PC_PDB_2019 0x142a29240: sActivateCreatureCalmed. One definition, two functions: its dynamic initializer 0x142a29240 and its atexit
// destructor 0x142b9de30.
SettingT<GameSettingCollection> sActivateCreatureCalmed("sActivateCreatureCalmed", "The creature is calmed and cannot respond.");
}   // namespace ns_atexit_sActivateCreatureCalmed

// @f4 0x142b9de70
namespace ns_atexit_sActivateNPCCalmed {
// src: PC_PDB_2019 0x142a292a0: sActivateNPCCalmed. One definition, two functions: its dynamic initializer 0x142a292a0 and its atexit
// destructor 0x142b9de70.
SettingT<GameSettingCollection> sActivateNPCCalmed("sActivateNPCCalmed", "is calmed and cannot respond.");
}   // namespace ns_atexit_sActivateNPCCalmed

// @f4 0x142b9deb0
namespace ns_atexit_sBloodParticleDefault {
// src: PC_PDB_2019 0x142a29300: sBloodParticleDefault. One definition, two functions: its dynamic initializer 0x142a29300 and its atexit
// destructor 0x142b9deb0.
SettingT<GameSettingCollection> sBloodParticleDefault("sBloodParticleDefault", "Effects\\BloodSpray.nif");
}   // namespace ns_atexit_sBloodParticleDefault

// @f4 0x142b9def0
namespace ns_atexit_sBloodParticleMeleeDefault {
// src: PC_PDB_2019 0x142a29360: sBloodParticleMeleeDefault. One definition, two functions: its dynamic initializer 0x142a29360 and its atexit
// destructor 0x142b9def0.
SettingT<GameSettingCollection> sBloodParticleMeleeDefault("sBloodParticleMeleeDefault", "Effects\\ImpactMeleeBloodSpray01.nif");
}   // namespace ns_atexit_sBloodParticleMeleeDefault

// @f4 0x142b9df30
namespace ns_atexit_sBloodSplatterAlpha01OPTFilename {
// src: PC_PDB_2019 0x142a293c0: sBloodSplatterAlpha01OPTFilename. One definition, two functions: its dynamic initializer 0x142a293c0 and its atexit
// destructor 0x142b9df30.
SettingT<GameSettingCollection> sBloodSplatterAlpha01OPTFilename("sBloodSplatterAlpha01OPTFilename", "Textures\\Gore\\ScreenBloodAlpha01OPT.dds");
}   // namespace ns_atexit_sBloodSplatterAlpha01OPTFilename

// @f4 0x142b9df70
namespace ns_atexit_sBloodSplatterColor01OPTFilename {
// src: PC_PDB_2019 0x142a29420: sBloodSplatterColor01OPTFilename. One definition, two functions: its dynamic initializer 0x142a29420 and its atexit
// destructor 0x142b9df70.
SettingT<GameSettingCollection> sBloodSplatterColor01OPTFilename("sBloodSplatterColor01OPTFilename", "Textures\\Gore\\ScreenBloodColor01OPT.dds");
}   // namespace ns_atexit_sBloodSplatterColor01OPTFilename

// @f4 0x142b9dfb0
namespace ns_atexit_sBloodSplatterFlare01Filename {
// src: PC_PDB_2019 0x142a29480: sBloodSplatterFlare01Filename. One definition, two functions: its dynamic initializer 0x142a29480 and its atexit
// destructor 0x142b9dfb0.
SettingT<GameSettingCollection> sBloodSplatterFlare01Filename("sBloodSplatterFlare01Filename", "Textures\\Effects\\FXBloodFlare.dds");
}   // namespace ns_atexit_sBloodSplatterFlare01Filename

// @f4 0x142b9dff0
namespace ns_atexit_sBloodTextureDefault {
// src: PC_PDB_2019 0x142a294e0: sBloodTextureDefault. One definition, two functions: its dynamic initializer 0x142a294e0 and its atexit
// destructor 0x142b9dff0.
SettingT<GameSettingCollection> sBloodTextureDefault("sBloodTextureDefault", "Effects\\blooddecal.dds");
}   // namespace ns_atexit_sBloodTextureDefault

// @f4 0x142b9e030
namespace ns_atexit_sDismemberParticleDefault {
// src: PC_PDB_2019 0x142a29540: sDismemberParticleDefault. One definition, two functions: its dynamic initializer 0x142a29540 and its atexit
// destructor 0x142b9e030.
SettingT<GameSettingCollection> sDismemberParticleDefault("sDismemberParticleDefault", "Gore\\BloodSprayLimb01.nif");
}   // namespace ns_atexit_sDismemberParticleDefault

// @f4 0x142b9e070
namespace ns_atexit_sDismemberRobotParticleDefault {
// src: PC_PDB_2019 0x142a295a0: sDismemberRobotParticleDefault. One definition, two functions: its dynamic initializer 0x142a295a0 and its atexit
// destructor 0x142b9e070.
SettingT<GameSettingCollection> sDismemberRobotParticleDefault("sDismemberRobotParticleDefault", "Gore\\RobotLimbSpray01.nif");
}   // namespace ns_atexit_sDismemberRobotParticleDefault

// @f4 0x142b9e0b0
namespace ns_atexit_sImpactParticleConcreteDefault {
// src: PC_PDB_2019 0x142a29600: sImpactParticleConcreteDefault. One definition, two functions: its dynamic initializer 0x142a29600 and its atexit
// destructor 0x142b9e0b0.
SettingT<GameSettingCollection> sImpactParticleConcreteDefault("sImpactParticleConcreteDefault", "Effects\\ImpactBallisticConcrete01.nif");
}   // namespace ns_atexit_sImpactParticleConcreteDefault

// @f4 0x142b9e0f0
namespace ns_atexit_sImpactParticleMetalDefault {
// src: PC_PDB_2019 0x142a29660: sImpactParticleMetalDefault. One definition, two functions: its dynamic initializer 0x142a29660 and its atexit
// destructor 0x142b9e0f0.
SettingT<GameSettingCollection> sImpactParticleMetalDefault("sImpactParticleMetalDefault", "Effects\\ImpactBallisticMetal01.nif");
}   // namespace ns_atexit_sImpactParticleMetalDefault

// @f4 0x142b9e130
namespace ns_atexit_sImpactParticleWoodDefault {
// src: PC_PDB_2019 0x142a296c0: sImpactParticleWoodDefault. One definition, two functions: its dynamic initializer 0x142a296c0 and its atexit
// destructor 0x142b9e130.
SettingT<GameSettingCollection> sImpactParticleWoodDefault("sImpactParticleWoodDefault", "Effects\\ImpactBallisticWood01.nif");
}   // namespace ns_atexit_sImpactParticleWoodDefault

// @f4 0x142b9e170
namespace ns_atexit_sNormalWeaponsResisted {
// src: PC_PDB_2019 0x142a29720: sNormalWeaponsResisted. One definition, two functions: its dynamic initializer 0x142a29720 and its atexit
// destructor 0x142b9e170.
SettingT<GameSettingCollection> sNormalWeaponsResisted("sNormalWeaponsResisted", "Your attack has no effect.");
}   // namespace ns_atexit_sNormalWeaponsResisted

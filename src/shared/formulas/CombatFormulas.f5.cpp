// Functions of shared/formulas/CombatFormulas in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a151c0
namespace ns_init_fAICombatFleeScoreThreshold {
// src: PC_PDB_2019 0x142a151c0: fAICombatFleeScoreThreshold. One definition, two functions: its dynamic initializer 0x142a151c0 and its atexit
// destructor 0x142b92570.
SettingT<GameSettingCollection> fAICombatFleeScoreThreshold("fAICombatFleeScoreThreshold", 10.0f);
}   // namespace ns_init_fAICombatFleeScoreThreshold

// @f4 0x142a152a0
namespace ns_init_fAICombatNoTargetLOSPriorityMult {
// src: PC_PDB_2019 0x142a152a0: fAICombatNoTargetLOSPriorityMult. One definition, two functions: its dynamic initializer 0x142a152a0 and its atexit
// destructor 0x142b925f0.
SettingT<GameSettingCollection> fAICombatNoTargetLOSPriorityMult("fAICombatNoTargetLOSPriorityMult", 1.0f);
}   // namespace ns_init_fAICombatNoTargetLOSPriorityMult

// @f4 0x142a15310
namespace ns_init_fAICombatSlopeDifference {
// src: PC_PDB_2019 0x142a15310: fAICombatSlopeDifference. One definition, two functions: its dynamic initializer 0x142a15310 and its atexit
// destructor 0x142b92630.
SettingT<GameSettingCollection> fAICombatSlopeDifference("fAICombatSlopeDifference", 48.0f);
}   // namespace ns_init_fAICombatSlopeDifference

// @f4 0x142a15540
namespace ns_init_fAIDodgeVerticalRangedAttackMult {
// src: PC_PDB_2019 0x142a15540: fAIDodgeVerticalRangedAttackMult. One definition, two functions: its dynamic initializer 0x142a15540 and its atexit
// destructor 0x142b92770.
SettingT<GameSettingCollection> fAIDodgeVerticalRangedAttackMult("fAIDodgeVerticalRangedAttackMult", 0.1f);
}   // namespace ns_init_fAIDodgeVerticalRangedAttackMult

// @f4 0x142a155b0
namespace ns_init_fAIDodgeWalkChance {
// src: PC_PDB_2019 0x142a155b0: fAIDodgeWalkChance. One definition, two functions: its dynamic initializer 0x142a155b0 and its atexit
// destructor 0x142b927b0.
SettingT<GameSettingCollection> fAIDodgeWalkChance("fAIDodgeWalkChance", 75.0f);
}   // namespace ns_init_fAIDodgeWalkChance

// @f4 0x142a15620
namespace ns_init_fAIExplosiveWeaponDamageMult {
// src: PC_PDB_2019 0x142a15620: fAIExplosiveWeaponDamageMult. One definition, two functions: its dynamic initializer 0x142a15620 and its atexit
// destructor 0x142b927f0.
SettingT<GameSettingCollection> fAIExplosiveWeaponDamageMult("fAIExplosiveWeaponDamageMult", 1.0f);
}   // namespace ns_init_fAIExplosiveWeaponDamageMult

// @f4 0x142a15690
namespace ns_init_fAIExplosiveWeaponRangeMult {
// src: PC_PDB_2019 0x142a15690: fAIExplosiveWeaponRangeMult. One definition, two functions: its dynamic initializer 0x142a15690 and its atexit
// destructor 0x142b92830.
SettingT<GameSettingCollection> fAIExplosiveWeaponRangeMult("fAIExplosiveWeaponRangeMult", 1.0f);
}   // namespace ns_init_fAIExplosiveWeaponRangeMult

// @f4 0x142a15a10
namespace ns_init_fAIMeleeArmorMult {
// src: PC_PDB_2019 0x142a15a10: fAIMeleeArmorMult. One definition, two functions: its dynamic initializer 0x142a15a10 and its atexit
// destructor 0x142b92a30.
SettingT<GameSettingCollection> fAIMeleeArmorMult("fAIMeleeArmorMult", 1.0f);
}   // namespace ns_init_fAIMeleeArmorMult

// @f4 0x142a15a80
namespace ns_init_fAIMeleeHandMult {
// src: PC_PDB_2019 0x142a15a80: fAIMeleeHandMult. One definition, two functions: its dynamic initializer 0x142a15a80 and its atexit
// destructor 0x142b92a70.
SettingT<GameSettingCollection> fAIMeleeHandMult("fAIMeleeHandMult", 1.3f);
}   // namespace ns_init_fAIMeleeHandMult

// @f4 0x142a15d20
namespace ns_init_fAIRangMagicSpellMult {
// src: PC_PDB_2019 0x142a15d20: fAIRangMagicSpellMult. One definition, two functions: its dynamic initializer 0x142a15d20 and its atexit
// destructor 0x142b92bf0.
SettingT<GameSettingCollection> fAIRangMagicSpellMult("fAIRangMagicSpellMult", 5.0f);
}   // namespace ns_init_fAIRangMagicSpellMult

// @f4 0x142a15e00
namespace ns_init_fAIUpdateMovementRestrictionsDistance {
// src: PC_PDB_2019 0x142a15e00: fAIUpdateMovementRestrictionsDistance. One definition, two functions: its dynamic initializer 0x142a15e00 and its atexit
// destructor 0x142b92c70.
SettingT<GameSettingCollection> fAIUpdateMovementRestrictionsDistance("fAIUpdateMovementRestrictionsDistance", 48.0f);
}   // namespace ns_init_fAIUpdateMovementRestrictionsDistance

// @f4 0x142a15f50
namespace ns_init_fActionPointsBashBase {
// src: PC_PDB_2019 0x142a15f50: fActionPointsBashBase. One definition, two functions: its dynamic initializer 0x142a15f50 and its atexit
// destructor 0x142b92d30.
SettingT<GameSettingCollection> fActionPointsBashBase("fActionPointsBashBase", 5.0f);
}   // namespace ns_init_fActionPointsBashBase

// @f4 0x142a15fc0
namespace ns_init_fActionPointsBlockBase {
// src: PC_PDB_2019 0x142a15fc0: fActionPointsBlockBase. One definition, two functions: its dynamic initializer 0x142a15fc0 and its atexit
// destructor 0x142b92d70.
SettingT<GameSettingCollection> fActionPointsBlockBase("fActionPointsBlockBase", 10.0f);
}   // namespace ns_init_fActionPointsBlockBase

// @f4 0x142a16030
namespace ns_init_fActionPointsBlockDmgMult {
// src: PC_PDB_2019 0x142a16030: fActionPointsBlockDmgMult. One definition, two functions: its dynamic initializer 0x142a16030 and its atexit
// destructor 0x142b92db0.
SettingT<GameSettingCollection> fActionPointsBlockDmgMult("fActionPointsBlockDmgMult", 0.25f);
}   // namespace ns_init_fActionPointsBlockDmgMult

// @f4 0x142a160a0
namespace ns_init_fActionPointsBlockStaggerMult {
// src: PC_PDB_2019 0x142a160a0: fActionPointsBlockStaggerMult. One definition, two functions: its dynamic initializer 0x142a160a0 and its atexit
// destructor 0x142b92df0.
SettingT<GameSettingCollection> fActionPointsBlockStaggerMult("fActionPointsBlockStaggerMult", 5.0f);
}   // namespace ns_init_fActionPointsBlockStaggerMult

// @f4 0x142a16110
namespace ns_init_fActionPointsPowerBashBase {
// src: PC_PDB_2019 0x142a16110: fActionPointsPowerBashBase. One definition, two functions: its dynamic initializer 0x142a16110 and its atexit
// destructor 0x142b92e30.
SettingT<GameSettingCollection> fActionPointsPowerBashBase("fActionPointsPowerBashBase", 10.0f);
}   // namespace ns_init_fActionPointsPowerBashBase

// @f4 0x142a16180
namespace ns_init_fAimCrippleWobbleHipMult {
// src: PC_PDB_2019 0x142a16180: fAimCrippleWobbleHipMult. One definition, two functions: its dynamic initializer 0x142a16180 and its atexit
// destructor 0x142b92e70.
SettingT<GameSettingCollection> fAimCrippleWobbleHipMult("fAimCrippleWobbleHipMult", 1.0f);
}   // namespace ns_init_fAimCrippleWobbleHipMult

// @f4 0x142a162d0
namespace ns_init_fAimCrippleWobbleScopeMult {
// src: PC_PDB_2019 0x142a162d0: fAimCrippleWobbleScopeMult. One definition, two functions: its dynamic initializer 0x142a162d0 and its atexit
// destructor 0x142b92f30.
SettingT<GameSettingCollection> fAimCrippleWobbleScopeMult("fAimCrippleWobbleScopeMult", 1.0f);
}   // namespace ns_init_fAimCrippleWobbleScopeMult

// @f4 0x142a163b0
namespace ns_init_fAimModelConeIronSightsSingleCrippledLimbMult {
// src: PC_PDB_2019 0x142a163b0: fAimModelConeIronSightsSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a163b0 and its atexit
// destructor 0x142b92fb0.
SettingT<GameSettingCollection> fAimModelConeIronSightsSingleCrippledLimbMult("fAimModelConeIronSightsSingleCrippledLimbMult", 2.0f);
}   // namespace ns_init_fAimModelConeIronSightsSingleCrippledLimbMult

// @f4 0x142a16420
namespace ns_init_fAimModelConeIronsightsMultipleCrippledLimbMult {
// src: PC_PDB_2019 0x142a16420: fAimModelConeIronsightsMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16420 and its atexit
// destructor 0x142b92ff0.
SettingT<GameSettingCollection> fAimModelConeIronsightsMultipleCrippledLimbMult("fAimModelConeIronsightsMultipleCrippledLimbMult", 3.0f);
}   // namespace ns_init_fAimModelConeIronsightsMultipleCrippledLimbMult

// @f4 0x142a16490
namespace ns_init_fAimModelConePerceptionCrippledLimbMult {
// src: PC_PDB_2019 0x142a16490: fAimModelConePerceptionCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16490 and its atexit
// destructor 0x142b93030.
SettingT<GameSettingCollection> fAimModelConePerceptionCrippledLimbMult("fAimModelConePerceptionCrippledLimbMult", 1.5f);
}   // namespace ns_init_fAimModelConePerceptionCrippledLimbMult

// @f4 0x142a16570
namespace ns_init_fAimModelMaxConeSingleCrippledLimbMult {
// src: PC_PDB_2019 0x142a16570: fAimModelMaxConeSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16570 and its atexit
// destructor 0x142b930b0.
SettingT<GameSettingCollection> fAimModelMaxConeSingleCrippledLimbMult("fAimModelMaxConeSingleCrippledLimbMult", 2.0f);
}   // namespace ns_init_fAimModelMaxConeSingleCrippledLimbMult

// @f4 0x142a16b20
namespace ns_init_fArmorBaseFactor {
// src: PC_PDB_2019 0x142a16b20: fArmorBaseFactor. One definition, two functions: its dynamic initializer 0x142a16b20 and its atexit
// destructor 0x142b933f0.
SettingT<GameSettingCollection> fArmorBaseFactor("fArmorBaseFactor", 0.02f);
}   // namespace ns_init_fArmorBaseFactor

// @f4 0x142a16b90
namespace ns_init_fArmorRatingBase {
// src: PC_PDB_2019 0x142a16b90: fArmorRatingBase. One definition, two functions: its dynamic initializer 0x142a16b90 and its atexit
// destructor 0x142b93430.
SettingT<GameSettingCollection> fArmorRatingBase("fArmorRatingBase", 1.0f);
}   // namespace ns_init_fArmorRatingBase

// @f4 0x142a16c00
namespace ns_init_fArmorRatingMax {
// src: PC_PDB_2019 0x142a16c00: fArmorRatingMax. One definition, two functions: its dynamic initializer 0x142a16c00 and its atexit
// destructor 0x142b93470.
SettingT<GameSettingCollection> fArmorRatingMax("fArmorRatingMax", 2.5f);
}   // namespace ns_init_fArmorRatingMax

// @f4 0x142a16c70
namespace ns_init_fArmorRatingPCBase {
// src: PC_PDB_2019 0x142a16c70: fArmorRatingPCBase. One definition, two functions: its dynamic initializer 0x142a16c70 and its atexit
// destructor 0x142b934b0.
SettingT<GameSettingCollection> fArmorRatingPCBase("fArmorRatingPCBase", 1.0f);
}   // namespace ns_init_fArmorRatingPCBase

// @f4 0x142a16ce0
namespace ns_init_fArmorRatingPCMax {
// src: PC_PDB_2019 0x142a16ce0: fArmorRatingPCMax. One definition, two functions: its dynamic initializer 0x142a16ce0 and its atexit
// destructor 0x142b934f0.
SettingT<GameSettingCollection> fArmorRatingPCMax("fArmorRatingPCMax", 2.5f);
}   // namespace ns_init_fArmorRatingPCMax

// @f4 0x142a16d50
namespace ns_init_fArrowBounceBlockPercentage {
// src: PC_PDB_2019 0x142a16d50: fArrowBounceBlockPercentage. One definition, two functions: its dynamic initializer 0x142a16d50 and its atexit
// destructor 0x142b93530.
SettingT<GameSettingCollection> fArrowBounceBlockPercentage("fArrowBounceBlockPercentage", 0.95f);
}   // namespace ns_init_fArrowBounceBlockPercentage

// @f4 0x142a16dc0
namespace ns_init_fArrowBounceLinearSpeed {
// src: PC_PDB_2019 0x142a16dc0: fArrowBounceLinearSpeed. One definition, two functions: its dynamic initializer 0x142a16dc0 and its atexit
// destructor 0x142b93570.
SettingT<GameSettingCollection> fArrowBounceLinearSpeed("fArrowBounceLinearSpeed", 0.1f);
}   // namespace ns_init_fArrowBounceLinearSpeed

// @f4 0x142a16e30
namespace ns_init_fArrowBounceRotateSpeed {
// src: PC_PDB_2019 0x142a16e30: fArrowBounceRotateSpeed. One definition, two functions: its dynamic initializer 0x142a16e30 and its atexit
// destructor 0x142b935b0.
SettingT<GameSettingCollection> fArrowBounceRotateSpeed("fArrowBounceRotateSpeed", 7.5f);
}   // namespace ns_init_fArrowBounceRotateSpeed

// @f4 0x142a16ea0
namespace ns_init_fArrowBowFastMult {
// src: PC_PDB_2019 0x142a16ea0: fArrowBowFastMult. One definition, two functions: its dynamic initializer 0x142a16ea0 and its atexit
// destructor 0x142b935f0.
SettingT<GameSettingCollection> fArrowBowFastMult("fArrowBowFastMult", 1.0f);
}   // namespace ns_init_fArrowBowFastMult

// @f4 0x142a16f10
namespace ns_init_fArrowBowMinTime {
// src: PC_PDB_2019 0x142a16f10: fArrowBowMinTime. One definition, two functions: its dynamic initializer 0x142a16f10 and its atexit
// destructor 0x142b93630.
SettingT<GameSettingCollection> fArrowBowMinTime("fArrowBowMinTime", 0.8f);
}   // namespace ns_init_fArrowBowMinTime

// @f4 0x142a16f80
namespace ns_init_fArrowBowSlowMult {
// src: PC_PDB_2019 0x142a16f80: fArrowBowSlowMult. One definition, two functions: its dynamic initializer 0x142a16f80 and its atexit
// destructor 0x142b93670.
SettingT<GameSettingCollection> fArrowBowSlowMult("fArrowBowSlowMult", 0.5f);
}   // namespace ns_init_fArrowBowSlowMult

// @f4 0x142a16ff0
namespace ns_init_fArrowFakeMass {
// src: PC_PDB_2019 0x142a16ff0: fArrowFakeMass. One definition, two functions: its dynamic initializer 0x142a16ff0 and its atexit
// destructor 0x142b936b0.
SettingT<GameSettingCollection> fArrowFakeMass("fArrowFakeMass", 0.25f);
}   // namespace ns_init_fArrowFakeMass

// @f4 0x142a17060
namespace ns_init_fArrowGravityBase {
// src: PC_PDB_2019 0x142a17060: fArrowGravityBase. One definition, two functions: its dynamic initializer 0x142a17060 and its atexit
// destructor 0x142b936f0.
SettingT<GameSettingCollection> fArrowGravityBase("fArrowGravityBase", 0.3f);
}   // namespace ns_init_fArrowGravityBase

// @f4 0x142a170d0
namespace ns_init_fArrowGravityMin {
// src: PC_PDB_2019 0x142a170d0: fArrowGravityMin. One definition, two functions: its dynamic initializer 0x142a170d0 and its atexit
// destructor 0x142b93730.
SettingT<GameSettingCollection> fArrowGravityMin("fArrowGravityMin", 0.05f);
}   // namespace ns_init_fArrowGravityMin

// @f4 0x142a17140
namespace ns_init_fArrowGravityMult {
// src: PC_PDB_2019 0x142a17140: fArrowGravityMult. One definition, two functions: its dynamic initializer 0x142a17140 and its atexit
// destructor 0x142b93770.
SettingT<GameSettingCollection> fArrowGravityMult("fArrowGravityMult", 0.002f);
}   // namespace ns_init_fArrowGravityMult

// @f4 0x142a171b0
namespace ns_init_fArrowMaxDistance {
// src: PC_PDB_2019 0x142a171b0: fArrowMaxDistance. One definition, two functions: its dynamic initializer 0x142a171b0 and its atexit
// destructor 0x142b937b0.
SettingT<GameSettingCollection> fArrowMaxDistance("fArrowMaxDistance", 2000.0f);
}   // namespace ns_init_fArrowMaxDistance

// @f4 0x142a17220
namespace ns_init_fArrowMinBowVelocity {
// src: PC_PDB_2019 0x142a17220: fArrowMinBowVelocity. One definition, two functions: its dynamic initializer 0x142a17220 and its atexit
// destructor 0x142b937f0.
SettingT<GameSettingCollection> fArrowMinBowVelocity("fArrowMinBowVelocity", 0.7f);
}   // namespace ns_init_fArrowMinBowVelocity

// @f4 0x142a17290
namespace ns_init_fArrowMinDistanceForTrails {
// src: PC_PDB_2019 0x142a17290: fArrowMinDistanceForTrails. One definition, two functions: its dynamic initializer 0x142a17290 and its atexit
// destructor 0x142b93830.
SettingT<GameSettingCollection> fArrowMinDistanceForTrails("fArrowMinDistanceForTrails", 300.0f);
}   // namespace ns_init_fArrowMinDistanceForTrails

// @f4 0x142a17300
namespace ns_init_fArrowMinPower {
// src: PC_PDB_2019 0x142a17300: fArrowMinPower. One definition, two functions: its dynamic initializer 0x142a17300 and its atexit
// destructor 0x142b93870.
SettingT<GameSettingCollection> fArrowMinPower("fArrowMinPower", 0.35f);
}   // namespace ns_init_fArrowMinPower

// @f4 0x142a17370
namespace ns_init_fArrowMinSpeedForTrails {
// src: PC_PDB_2019 0x142a17370: fArrowMinSpeedForTrails. One definition, two functions: its dynamic initializer 0x142a17370 and its atexit
// destructor 0x142b938b0.
SettingT<GameSettingCollection> fArrowMinSpeedForTrails("fArrowMinSpeedForTrails", 1500.0f);
}   // namespace ns_init_fArrowMinSpeedForTrails

// @f4 0x142a173e0
namespace ns_init_fArrowMinVelocity {
// src: PC_PDB_2019 0x142a173e0: fArrowMinVelocity. One definition, two functions: its dynamic initializer 0x142a173e0 and its atexit
// destructor 0x142b938f0.
SettingT<GameSettingCollection> fArrowMinVelocity("fArrowMinVelocity", 0.2f);
}   // namespace ns_init_fArrowMinVelocity

// @f4 0x142a17450
namespace ns_init_fArrowOptimalDistance {
// src: PC_PDB_2019 0x142a17450: fArrowOptimalDistance. One definition, two functions: its dynamic initializer 0x142a17450 and its atexit
// destructor 0x142b93930.
SettingT<GameSettingCollection> fArrowOptimalDistance("fArrowOptimalDistance", 1000.0f);
}   // namespace ns_init_fArrowOptimalDistance

// @f4 0x142a174c0
namespace ns_init_fArrowSpeedMult {
// src: PC_PDB_2019 0x142a174c0: fArrowSpeedMult. One definition, two functions: its dynamic initializer 0x142a174c0 and its atexit
// destructor 0x142b93970.
SettingT<GameSettingCollection> fArrowSpeedMult("fArrowSpeedMult", 1500.0f);
}   // namespace ns_init_fArrowSpeedMult

// @f4 0x142a17530
namespace ns_init_fArrowWeakGravity {
// src: PC_PDB_2019 0x142a17530: fArrowWeakGravity. One definition, two functions: its dynamic initializer 0x142a17530 and its atexit
// destructor 0x142b939b0.
SettingT<GameSettingCollection> fArrowWeakGravity("fArrowWeakGravity", 1.75f);
}   // namespace ns_init_fArrowWeakGravity

// @f4 0x142a175a0
namespace ns_init_fAutoAimMaxDegrees3rdPerson {
// src: PC_PDB_2019 0x142a175a0: fAutoAimMaxDegrees3rdPerson. One definition, two functions: its dynamic initializer 0x142a175a0 and its atexit
// destructor 0x142b939f0.
SettingT<GameSettingCollection> fAutoAimMaxDegrees3rdPerson("fAutoAimMaxDegrees3rdPerson", 1.5f);
}   // namespace ns_init_fAutoAimMaxDegrees3rdPerson

// @f4 0x142a17610
namespace ns_init_fAutoAimMaxDegrees {
// src: PC_PDB_2019 0x142a17610: fAutoAimMaxDegrees. One definition, two functions: its dynamic initializer 0x142a17610 and its atexit
// destructor 0x142b93a30.
SettingT<GameSettingCollection> fAutoAimMaxDegrees("fAutoAimMaxDegrees", 1.2f);
}   // namespace ns_init_fAutoAimMaxDegrees

// @f4 0x142a17680
namespace ns_init_fAutoAimMaxDegreesMelee {
// src: PC_PDB_2019 0x142a17680: fAutoAimMaxDegreesMelee. One definition, two functions: its dynamic initializer 0x142a17680 and its atexit
// destructor 0x142b93a70.
SettingT<GameSettingCollection> fAutoAimMaxDegreesMelee("fAutoAimMaxDegreesMelee", 90.0f);
}   // namespace ns_init_fAutoAimMaxDegreesMelee

// @f4 0x142a176f0
namespace ns_init_fAutoAimMaxDegreesVATS {
// src: PC_PDB_2019 0x142a176f0: fAutoAimMaxDegreesVATS. One definition, two functions: its dynamic initializer 0x142a176f0 and its atexit
// destructor 0x142b93ab0.
SettingT<GameSettingCollection> fAutoAimMaxDegreesVATS("fAutoAimMaxDegreesVATS", 15.0f);
}   // namespace ns_init_fAutoAimMaxDegreesVATS

// @f4 0x142a17760
namespace ns_init_fAutoAimMaxDistance {
// src: PC_PDB_2019 0x142a17760: fAutoAimMaxDistance. One definition, two functions: its dynamic initializer 0x142a17760 and its atexit
// destructor 0x142b93af0.
SettingT<GameSettingCollection> fAutoAimMaxDistance("fAutoAimMaxDistance", 2500.0f);
}   // namespace ns_init_fAutoAimMaxDistance

// @f4 0x142a177d0
namespace ns_init_fAutoAimScreenPercentage {
// src: PC_PDB_2019 0x142a177d0: fAutoAimScreenPercentage. One definition, two functions: its dynamic initializer 0x142a177d0 and its atexit
// destructor 0x142b93b30.
SettingT<GameSettingCollection> fAutoAimScreenPercentage("fAutoAimScreenPercentage", 7.0f);
}   // namespace ns_init_fAutoAimScreenPercentage

// @f4 0x142a17840
namespace ns_init_fAutoAimScreenPercentageOverride {
// src: PC_PDB_2019 0x142a17840: fAutoAimScreenPercentageOverride. One definition, two functions: its dynamic initializer 0x142a17840 and its atexit
// destructor 0x142b93b70.
SettingT<GameSettingCollection> fAutoAimScreenPercentageOverride("fAutoAimScreenPercentageOverride", 50.0f);
}   // namespace ns_init_fAutoAimScreenPercentageOverride

// @f4 0x142a178b0
namespace ns_init_fAutoAimSightedMaxDistance {
// src: PC_PDB_2019 0x142a178b0: fAutoAimSightedMaxDistance. One definition, two functions: its dynamic initializer 0x142a178b0 and its atexit
// destructor 0x142b93bb0.
SettingT<GameSettingCollection> fAutoAimSightedMaxDistance("fAutoAimSightedMaxDistance", 6000.0f);
}   // namespace ns_init_fAutoAimSightedMaxDistance

// @f4 0x142a17920
namespace ns_init_fAutomaticWeaponBurstCooldownTime {
// src: PC_PDB_2019 0x142a17920: fAutomaticWeaponBurstCooldownTime. One definition, two functions: its dynamic initializer 0x142a17920 and its atexit
// destructor 0x142b93bf0.
SettingT<GameSettingCollection> fAutomaticWeaponBurstCooldownTime("fAutomaticWeaponBurstCooldownTime", 1.0f);
}   // namespace ns_init_fAutomaticWeaponBurstCooldownTime

// @f4 0x142a17990
namespace ns_init_fAutomaticWeaponBurstFireTime {
// src: PC_PDB_2019 0x142a17990: fAutomaticWeaponBurstFireTime. One definition, two functions: its dynamic initializer 0x142a17990 and its atexit
// destructor 0x142b93c30.
SettingT<GameSettingCollection> fAutomaticWeaponBurstFireTime("fAutomaticWeaponBurstFireTime", 1.0f);
}   // namespace ns_init_fAutomaticWeaponBurstFireTime

// @f4 0x142a17a20
namespace ns_init_fBeamWidthDefault {
// src: PC_PDB_2019 0x142a17a20: fBeamWidthDefault. One definition, two functions: its dynamic initializer 0x142a17a20 and its atexit
// destructor 0x142b93c70.
SettingT<GameSettingCollection> fBeamWidthDefault("fBeamWidthDefault", 5.0f);
}   // namespace ns_init_fBeamWidthDefault

// @f4 0x142a17a90
namespace ns_init_fBlockAmountHandToHandMult {
// src: PC_PDB_2019 0x142a17a90: fBlockAmountHandToHandMult. One definition, two functions: its dynamic initializer 0x142a17a90 and its atexit
// destructor 0x142b93cb0.
SettingT<GameSettingCollection> fBlockAmountHandToHandMult("fBlockAmountHandToHandMult", 0.25f);
}   // namespace ns_init_fBlockAmountHandToHandMult

// @f4 0x142a17b00
namespace ns_init_fBlockAmountWeaponMult {
// src: PC_PDB_2019 0x142a17b00: fBlockAmountWeaponMult. One definition, two functions: its dynamic initializer 0x142a17b00 and its atexit
// destructor 0x142b93cf0.
SettingT<GameSettingCollection> fBlockAmountWeaponMult("fBlockAmountWeaponMult", 0.5f);
}   // namespace ns_init_fBlockAmountWeaponMult

// @f4 0x142a17b70
namespace ns_init_fBlockMax {
// src: PC_PDB_2019 0x142a17b70: fBlockMax. One definition, two functions: its dynamic initializer 0x142a17b70 and its atexit
// destructor 0x142b93d30.
SettingT<GameSettingCollection> fBlockMax("fBlockMax", 0.75f);
}   // namespace ns_init_fBlockMax

// @f4 0x142a17be0
namespace ns_init_fBlockPowerAttackMult {
// src: PC_PDB_2019 0x142a17be0: fBlockPowerAttackMult. One definition, two functions: its dynamic initializer 0x142a17be0 and its atexit
// destructor 0x142b93d70.
SettingT<GameSettingCollection> fBlockPowerAttackMult("fBlockPowerAttackMult", 0.75f);
}   // namespace ns_init_fBlockPowerAttackMult

// @f4 0x142a17c50
namespace ns_init_fBlockScoreNoShieldMult {
// src: PC_PDB_2019 0x142a17c50: fBlockScoreNoShieldMult. One definition, two functions: its dynamic initializer 0x142a17c50 and its atexit
// destructor 0x142b93db0.
SettingT<GameSettingCollection> fBlockScoreNoShieldMult("fBlockScoreNoShieldMult", 0.5f);
}   // namespace ns_init_fBlockScoreNoShieldMult

// @f4 0x142a17cc0
namespace ns_init_fBlockSkillBase {
// src: PC_PDB_2019 0x142a17cc0: fBlockSkillBase. One definition, two functions: its dynamic initializer 0x142a17cc0 and its atexit
// destructor 0x142b93df0.
SettingT<GameSettingCollection> fBlockSkillBase("fBlockSkillBase", 0.0f);
}   // namespace ns_init_fBlockSkillBase

// @f4 0x142a17d30
namespace ns_init_fBlockSkillMult {
// src: PC_PDB_2019 0x142a17d30: fBlockSkillMult. One definition, two functions: its dynamic initializer 0x142a17d30 and its atexit
// destructor 0x142b93e30.
SettingT<GameSettingCollection> fBlockSkillMult("fBlockSkillMult", 1.0f);
}   // namespace ns_init_fBlockSkillMult

// @f4 0x142a17e10
namespace ns_init_fBlockWeaponScaling {
// src: PC_PDB_2019 0x142a17e10: fBlockWeaponScaling. One definition, two functions: its dynamic initializer 0x142a17e10 and its atexit
// destructor 0x142b93eb0.
SettingT<GameSettingCollection> fBlockWeaponScaling("fBlockWeaponScaling", 0.05f);
}   // namespace ns_init_fBlockWeaponScaling

// @f4 0x142a17e80
namespace ns_init_fBloodSplatterCountBase {
// src: PC_PDB_2019 0x142a17e80: fBloodSplatterCountBase. One definition, two functions: its dynamic initializer 0x142a17e80 and its atexit
// destructor 0x142b93ef0.
SettingT<GameSettingCollection> fBloodSplatterCountBase("fBloodSplatterCountBase", 2.0f);
}   // namespace ns_init_fBloodSplatterCountBase

// @f4 0x142a17ef0
namespace ns_init_fBloodSplatterCountDamageBase {
// src: PC_PDB_2019 0x142a17ef0: fBloodSplatterCountDamageBase. One definition, two functions: its dynamic initializer 0x142a17ef0 and its atexit
// destructor 0x142b93f30.
SettingT<GameSettingCollection> fBloodSplatterCountDamageBase("fBloodSplatterCountDamageBase", 0.0f);
}   // namespace ns_init_fBloodSplatterCountDamageBase

// @f4 0x142a17f60
namespace ns_init_fBloodSplatterCountDamageMult {
// src: PC_PDB_2019 0x142a17f60: fBloodSplatterCountDamageMult. One definition, two functions: its dynamic initializer 0x142a17f60 and its atexit
// destructor 0x142b93f70.
SettingT<GameSettingCollection> fBloodSplatterCountDamageMult("fBloodSplatterCountDamageMult", 0.1f);
}   // namespace ns_init_fBloodSplatterCountDamageMult

// @f4 0x142a17fd0
namespace ns_init_fBloodSplatterCountRandomMargin {
// src: PC_PDB_2019 0x142a17fd0: fBloodSplatterCountRandomMargin. One definition, two functions: its dynamic initializer 0x142a17fd0 and its atexit
// destructor 0x142b93fb0.
SettingT<GameSettingCollection> fBloodSplatterCountRandomMargin("fBloodSplatterCountRandomMargin", 1.0f);
}   // namespace ns_init_fBloodSplatterCountRandomMargin

// @f4 0x142a18040
namespace ns_init_fBloodSplatterDuration {
// src: PC_PDB_2019 0x142a18040: fBloodSplatterDuration. One definition, two functions: its dynamic initializer 0x142a18040 and its atexit
// destructor 0x142b93ff0.
SettingT<GameSettingCollection> fBloodSplatterDuration("fBloodSplatterDuration", 5.0f);
}   // namespace ns_init_fBloodSplatterDuration

// @f4 0x142a185f0
namespace ns_init_fCheckPositionFallDistance {
// src: PC_PDB_2019 0x142a185f0: fCheckPositionFallDistance. One definition, two functions: its dynamic initializer 0x142a185f0 and its atexit
// destructor 0x142b94330.
SettingT<GameSettingCollection> fCheckPositionFallDistance("fCheckPositionFallDistance", 72.0f);
}   // namespace ns_init_fCheckPositionFallDistance

// @f4 0x142a18660
namespace ns_init_fCombatAbsoluteMaxRangeMult {
// src: PC_PDB_2019 0x142a18660: fCombatAbsoluteMaxRangeMult. One definition, two functions: its dynamic initializer 0x142a18660 and its atexit
// destructor 0x142b94370.
SettingT<GameSettingCollection> fCombatAbsoluteMaxRangeMult("fCombatAbsoluteMaxRangeMult", 1.5f);
}   // namespace ns_init_fCombatAbsoluteMaxRangeMult

// @f4 0x142a186d0
namespace ns_init_fCombatAccuracyBlindFireMult {
// src: PC_PDB_2019 0x142a186d0: fCombatAccuracyBlindFireMult. One definition, two functions: its dynamic initializer 0x142a186d0 and its atexit
// destructor 0x142b943b0.
SettingT<GameSettingCollection> fCombatAccuracyBlindFireMult("fCombatAccuracyBlindFireMult", 0.25f);
}   // namespace ns_init_fCombatAccuracyBlindFireMult

// @f4 0x142a187b0
namespace ns_init_fCombatAccuracyGroupMultMin {
// src: PC_PDB_2019 0x142a187b0: fCombatAccuracyGroupMultMin. One definition, two functions: its dynamic initializer 0x142a187b0 and its atexit
// destructor 0x142b94430.
SettingT<GameSettingCollection> fCombatAccuracyGroupMultMin("fCombatAccuracyGroupMultMin", 1.0f);
}   // namespace ns_init_fCombatAccuracyGroupMultMin

// @f4 0x142a18b30
namespace ns_init_fCombatBetweenAdvanceTimer {
// src: PC_PDB_2019 0x142a18b30: fCombatBetweenAdvanceTimer. One definition, two functions: its dynamic initializer 0x142a18b30 and its atexit
// destructor 0x142b94630.
SettingT<GameSettingCollection> fCombatBetweenAdvanceTimer("fCombatBetweenAdvanceTimer", 2.0f);
}   // namespace ns_init_fCombatBetweenAdvanceTimer

// @f4 0x142a18cf0
namespace ns_init_fCombatClusterUpdateTime {
// src: PC_PDB_2019 0x142a18cf0: fCombatClusterUpdateTime. One definition, two functions: its dynamic initializer 0x142a18cf0 and its atexit
// destructor 0x142b94730.
SettingT<GameSettingCollection> fCombatClusterUpdateTime("fCombatClusterUpdateTime", 1.0f);
}   // namespace ns_init_fCombatClusterUpdateTime

// @f4 0x142a18d60
namespace ns_init_fCombatCollectAlliesTimer {
// src: PC_PDB_2019 0x142a18d60: fCombatCollectAlliesTimer. One definition, two functions: its dynamic initializer 0x142a18d60 and its atexit
// destructor 0x142b94770.
SettingT<GameSettingCollection> fCombatCollectAlliesTimer("fCombatCollectAlliesTimer", 1.0f);
}   // namespace ns_init_fCombatCollectAlliesTimer

// @f4 0x142a18dd0
namespace ns_init_fCombatConfidenceModifierMax {
// src: PC_PDB_2019 0x142a18dd0: fCombatConfidenceModifierMax. One definition, two functions: its dynamic initializer 0x142a18dd0 and its atexit
// destructor 0x142b947b0.
SettingT<GameSettingCollection> fCombatConfidenceModifierMax("fCombatConfidenceModifierMax", 0.5f);
}   // namespace ns_init_fCombatConfidenceModifierMax

// @f4 0x142a18e40
namespace ns_init_fCombatConfidenceModifierMin {
// src: PC_PDB_2019 0x142a18e40: fCombatConfidenceModifierMin. One definition, two functions: its dynamic initializer 0x142a18e40 and its atexit
// destructor 0x142b947f0.
SettingT<GameSettingCollection> fCombatConfidenceModifierMin("fCombatConfidenceModifierMin", -0.5f);
}   // namespace ns_init_fCombatConfidenceModifierMin

// @f4 0x142a18eb0
namespace ns_init_fCombatCoverMaxRangeMult {
// src: PC_PDB_2019 0x142a18eb0: fCombatCoverMaxRangeMult. One definition, two functions: its dynamic initializer 0x142a18eb0 and its atexit
// destructor 0x142b94830.
SettingT<GameSettingCollection> fCombatCoverMaxRangeMult("fCombatCoverMaxRangeMult", 1.5f);
}   // namespace ns_init_fCombatCoverMaxRangeMult

// @f4 0x142a18f90
namespace ns_init_fCombatDamageBonusMeleeSneakingMult {
// src: PC_PDB_2019 0x142a18f90: fCombatDamageBonusMeleeSneakingMult. One definition, two functions: its dynamic initializer 0x142a18f90 and its atexit
// destructor 0x142b948b0.
SettingT<GameSettingCollection> fCombatDamageBonusMeleeSneakingMult("fCombatDamageBonusMeleeSneakingMult", 5.0f);
}   // namespace ns_init_fCombatDamageBonusMeleeSneakingMult

// @f4 0x142a19000
namespace ns_init_fCombatDamageBonusSneakingMult {
// src: PC_PDB_2019 0x142a19000: fCombatDamageBonusSneakingMult. One definition, two functions: its dynamic initializer 0x142a19000 and its atexit
// destructor 0x142b948f0.
SettingT<GameSettingCollection> fCombatDamageBonusSneakingMult("fCombatDamageBonusSneakingMult", 1.0f);
}   // namespace ns_init_fCombatDamageBonusSneakingMult

// @f4 0x142a19070
namespace ns_init_fCombatDamageMeleeCrippledMultipleMult {
// src: PC_PDB_2019 0x142a19070: fCombatDamageMeleeCrippledMultipleMult. One definition, two functions: its dynamic initializer 0x142a19070 and its atexit
// destructor 0x142b94930.
SettingT<GameSettingCollection> fCombatDamageMeleeCrippledMultipleMult("fCombatDamageMeleeCrippledMultipleMult", 0.33f);
}   // namespace ns_init_fCombatDamageMeleeCrippledMultipleMult

// @f4 0x142a19380
namespace ns_init_fCombatDetectionDialogueLostAttackMinElapsedTime {
// src: PC_PDB_2019 0x142a19380: fCombatDetectionDialogueLostAttackMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19380 and its atexit
// destructor 0x142b94af0.
SettingT<GameSettingCollection> fCombatDetectionDialogueLostAttackMinElapsedTime("fCombatDetectionDialogueLostAttackMinElapsedTime", 5.0f);
}   // namespace ns_init_fCombatDetectionDialogueLostAttackMinElapsedTime

// @f4 0x142a193f0
namespace ns_init_fCombatDetectionDialogueMaxElapsedTime {
// src: PC_PDB_2019 0x142a193f0: fCombatDetectionDialogueMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a193f0 and its atexit
// destructor 0x142b94b30.
SettingT<GameSettingCollection> fCombatDetectionDialogueMaxElapsedTime("fCombatDetectionDialogueMaxElapsedTime", 3.0f);
}   // namespace ns_init_fCombatDetectionDialogueMaxElapsedTime

// @f4 0x142a19460
namespace ns_init_fCombatDetectionDialogueMinElapsedTime {
// src: PC_PDB_2019 0x142a19460: fCombatDetectionDialogueMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19460 and its atexit
// destructor 0x142b94b70.
SettingT<GameSettingCollection> fCombatDetectionDialogueMinElapsedTime("fCombatDetectionDialogueMinElapsedTime", 1.0f);
}   // namespace ns_init_fCombatDetectionDialogueMinElapsedTime

// @f4 0x142a19540
namespace ns_init_fCombatDialogueAllyKilledMaxElapsedTime {
// src: PC_PDB_2019 0x142a19540: fCombatDialogueAllyKilledMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a19540 and its atexit
// destructor 0x142b94bf0.
SettingT<GameSettingCollection> fCombatDialogueAllyKilledMaxElapsedTime("fCombatDialogueAllyKilledMaxElapsedTime", 5.0f);
}   // namespace ns_init_fCombatDialogueAllyKilledMaxElapsedTime

// @f4 0x142a195b0
namespace ns_init_fCombatDialogueAllyKilledMinElapsedTime {
// src: PC_PDB_2019 0x142a195b0: fCombatDialogueAllyKilledMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a195b0 and its atexit
// destructor 0x142b94c30.
SettingT<GameSettingCollection> fCombatDialogueAllyKilledMinElapsedTime("fCombatDialogueAllyKilledMinElapsedTime", 3.0f);
}   // namespace ns_init_fCombatDialogueAllyKilledMinElapsedTime

// @f4 0x142a19690
namespace ns_init_fCombatDialogueAttackMaxElapsedTime {
// src: PC_PDB_2019 0x142a19690: fCombatDialogueAttackMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a19690 and its atexit
// destructor 0x142b94cb0.
SettingT<GameSettingCollection> fCombatDialogueAttackMaxElapsedTime("fCombatDialogueAttackMaxElapsedTime", 5.0f);
}   // namespace ns_init_fCombatDialogueAttackMaxElapsedTime

// @f4 0x142a19700
namespace ns_init_fCombatDialogueAttackMinElapsedTime {
// src: PC_PDB_2019 0x142a19700: fCombatDialogueAttackMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19700 and its atexit
// destructor 0x142b94cf0.
SettingT<GameSettingCollection> fCombatDialogueAttackMinElapsedTime("fCombatDialogueAttackMinElapsedTime", 1.0f);
}   // namespace ns_init_fCombatDialogueAttackMinElapsedTime

// @f4 0x142a19770
namespace ns_init_fCombatDialogueAvoidThreatDistanceMult {
// src: PC_PDB_2019 0x142a19770: fCombatDialogueAvoidThreatDistanceMult. One definition, two functions: its dynamic initializer 0x142a19770 and its atexit
// destructor 0x142b94d30.
SettingT<GameSettingCollection> fCombatDialogueAvoidThreatDistanceMult("fCombatDialogueAvoidThreatDistanceMult", 1.0f);
}   // namespace ns_init_fCombatDialogueAvoidThreatDistanceMult

// @f4 0x142a19930
namespace ns_init_fCombatDialogueBleedOutMaxElapsedTime {
// src: PC_PDB_2019 0x142a19930: fCombatDialogueBleedOutMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a19930 and its atexit
// destructor 0x142b94e30.
SettingT<GameSettingCollection> fCombatDialogueBleedOutMaxElapsedTime("fCombatDialogueBleedOutMaxElapsedTime", 5.0f);
}   // namespace ns_init_fCombatDialogueBleedOutMaxElapsedTime

// @f4 0x142a19a10
namespace ns_init_fCombatDialogueBleedoutDistanceMult {
// src: PC_PDB_2019 0x142a19a10: fCombatDialogueBleedoutDistanceMult. One definition, two functions: its dynamic initializer 0x142a19a10 and its atexit
// destructor 0x142b94eb0.
SettingT<GameSettingCollection> fCombatDialogueBleedoutDistanceMult("fCombatDialogueBleedoutDistanceMult", 0.75f);
}   // namespace ns_init_fCombatDialogueBleedoutDistanceMult

// @f4 0x142a19af0
namespace ns_init_fCombatDialogueDeathDistanceMult {
// src: PC_PDB_2019 0x142a19af0: fCombatDialogueDeathDistanceMult. One definition, two functions: its dynamic initializer 0x142a19af0 and its atexit
// destructor 0x142b94f30.
SettingT<GameSettingCollection> fCombatDialogueDeathDistanceMult("fCombatDialogueDeathDistanceMult", 1.0f);
}   // namespace ns_init_fCombatDialogueDeathDistanceMult

// @f4 0x142a19d90
namespace ns_init_fCombatDialogueStandardDistanceMult {
// src: PC_PDB_2019 0x142a19d90: fCombatDialogueStandardDistanceMult. One definition, two functions: its dynamic initializer 0x142a19d90 and its atexit
// destructor 0x142b950b0.
SettingT<GameSettingCollection> fCombatDialogueStandardDistanceMult("fCombatDialogueStandardDistanceMult", 1.0f);
}   // namespace ns_init_fCombatDialogueStandardDistanceMult

// @f4 0x142a1a110
namespace ns_init_fCombatDisarmedFindBetterWeaponInitialTime {
// src: PC_PDB_2019 0x142a1a110: fCombatDisarmedFindBetterWeaponInitialTime. One definition, two functions: its dynamic initializer 0x142a1a110 and its atexit
// destructor 0x142b952b0.
SettingT<GameSettingCollection> fCombatDisarmedFindBetterWeaponInitialTime("fCombatDisarmedFindBetterWeaponInitialTime", 1.0f);
}   // namespace ns_init_fCombatDisarmedFindBetterWeaponInitialTime

// @f4 0x142a1a180
namespace ns_init_fCombatDisarmedFindBetterWeaponTime {
// src: PC_PDB_2019 0x142a1a180: fCombatDisarmedFindBetterWeaponTime. One definition, two functions: its dynamic initializer 0x142a1a180 and its atexit
// destructor 0x142b952f0.
SettingT<GameSettingCollection> fCombatDisarmedFindBetterWeaponTime("fCombatDisarmedFindBetterWeaponTime", 2.5f);
}   // namespace ns_init_fCombatDisarmedFindBetterWeaponTime

// @f4 0x142a1a1f0
namespace ns_init_fCombatDismemberedHomeRunHeadLift {
// src: PC_PDB_2019 0x142a1a1f0: fCombatDismemberedHomeRunHeadLift. One definition, two functions: its dynamic initializer 0x142a1a1f0 and its atexit
// destructor 0x142b95330.
SettingT<GameSettingCollection> fCombatDismemberedHomeRunHeadLift("fCombatDismemberedHomeRunHeadLift", 0.4f);
}   // namespace ns_init_fCombatDismemberedHomeRunHeadLift

// @f4 0x142a1a260
namespace ns_init_fCombatDismemberedHomeRunHeadVelocity {
// src: PC_PDB_2019 0x142a1a260: fCombatDismemberedHomeRunHeadVelocity. One definition, two functions: its dynamic initializer 0x142a1a260 and its atexit
// destructor 0x142b95370.
SettingT<GameSettingCollection> fCombatDismemberedHomeRunHeadVelocity("fCombatDismemberedHomeRunHeadVelocity", 750.0f);
}   // namespace ns_init_fCombatDismemberedHomeRunHeadVelocity

// @f4 0x142a1a2d0
namespace ns_init_fCombatDismemberedLimbVelocity {
// src: PC_PDB_2019 0x142a1a2d0: fCombatDismemberedLimbVelocity. One definition, two functions: its dynamic initializer 0x142a1a2d0 and its atexit
// destructor 0x142b953b0.
SettingT<GameSettingCollection> fCombatDismemberedLimbVelocity("fCombatDismemberedLimbVelocity", 150.0f);
}   // namespace ns_init_fCombatDismemberedLimbVelocity

// @f4 0x142a1a340
namespace ns_init_fCombatDistance {
// src: PC_PDB_2019 0x142a1a340: fCombatDistance. One definition, two functions: its dynamic initializer 0x142a1a340 and its atexit
// destructor 0x142b953f0.
SettingT<GameSettingCollection> fCombatDistance("fCombatDistance", 128.0f);
}   // namespace ns_init_fCombatDistance

// @f4 0x142a1a3b0
namespace ns_init_fCombatDistanceMin {
// src: PC_PDB_2019 0x142a1a3b0: fCombatDistanceMin. One definition, two functions: its dynamic initializer 0x142a1a3b0 and its atexit
// destructor 0x142b95430.
SettingT<GameSettingCollection> fCombatDistanceMin("fCombatDistanceMin", 400.0f);
}   // namespace ns_init_fCombatDistanceMin

// @f4 0x142a1a420
namespace ns_init_fCombatEnvironmentBloodChance {
// src: PC_PDB_2019 0x142a1a420: fCombatEnvironmentBloodChance. One definition, two functions: its dynamic initializer 0x142a1a420 and its atexit
// destructor 0x142b95470.
SettingT<GameSettingCollection> fCombatEnvironmentBloodChance("fCombatEnvironmentBloodChance", 0.75f);
}   // namespace ns_init_fCombatEnvironmentBloodChance

// @f4 0x142a1a490
namespace ns_init_fCombatExplosionStaggerPowerThreshold {
// src: PC_PDB_2019 0x142a1a490: fCombatExplosionStaggerPowerThreshold. One definition, two functions: its dynamic initializer 0x142a1a490 and its atexit
// destructor 0x142b954b0.
SettingT<GameSettingCollection> fCombatExplosionStaggerPowerThreshold("fCombatExplosionStaggerPowerThreshold", 0.25f);
}   // namespace ns_init_fCombatExplosionStaggerPowerThreshold

// @f4 0x142a1a500
namespace ns_init_fCombatFindBetterWeaponTime {
// src: PC_PDB_2019 0x142a1a500: fCombatFindBetterWeaponTime. One definition, two functions: its dynamic initializer 0x142a1a500 and its atexit
// destructor 0x142b954f0.
SettingT<GameSettingCollection> fCombatFindBetterWeaponTime("fCombatFindBetterWeaponTime", 5.0f);
}   // namespace ns_init_fCombatFindBetterWeaponTime

// @f4 0x142a1a570
namespace ns_init_fCombatFiringArcStationaryTurnMult {
// src: PC_PDB_2019 0x142a1a570: fCombatFiringArcStationaryTurnMult. One definition, two functions: its dynamic initializer 0x142a1a570 and its atexit
// destructor 0x142b95530.
SettingT<GameSettingCollection> fCombatFiringArcStationaryTurnMult("fCombatFiringArcStationaryTurnMult", 0.75f);
}   // namespace ns_init_fCombatFiringArcStationaryTurnMult

// @f4 0x142a1a5e0
namespace ns_init_fCombatFollowRadiusBase {
// src: PC_PDB_2019 0x142a1a5e0: fCombatFollowRadiusBase. One definition, two functions: its dynamic initializer 0x142a1a5e0 and its atexit
// destructor 0x142b95570.
SettingT<GameSettingCollection> fCombatFollowRadiusBase("fCombatFollowRadiusBase", 512.0f);
}   // namespace ns_init_fCombatFollowRadiusBase

// @f4 0x142a1a650
namespace ns_init_fCombatFollowRadiusMin {
// src: PC_PDB_2019 0x142a1a650: fCombatFollowRadiusMin. One definition, two functions: its dynamic initializer 0x142a1a650 and its atexit
// destructor 0x142b955b0.
SettingT<GameSettingCollection> fCombatFollowRadiusMin("fCombatFollowRadiusMin", 512.0f);
}   // namespace ns_init_fCombatFollowRadiusMin

// @f4 0x142a1a6c0
namespace ns_init_fCombatFollowRadiusMult {
// src: PC_PDB_2019 0x142a1a6c0: fCombatFollowRadiusMult. One definition, two functions: its dynamic initializer 0x142a1a6c0 and its atexit
// destructor 0x142b955f0.
SettingT<GameSettingCollection> fCombatFollowRadiusMult("fCombatFollowRadiusMult", 3.0f);
}   // namespace ns_init_fCombatFollowRadiusMult

// @f4 0x142a1a730
namespace ns_init_fCombatFollowSneakFollowRadius {
// src: PC_PDB_2019 0x142a1a730: fCombatFollowSneakFollowRadius. One definition, two functions: its dynamic initializer 0x142a1a730 and its atexit
// destructor 0x142b95630.
SettingT<GameSettingCollection> fCombatFollowSneakFollowRadius("fCombatFollowSneakFollowRadius", 512.0f);
}   // namespace ns_init_fCombatFollowSneakFollowRadius

// @f4 0x142a1a7a0
namespace ns_init_fCombatForwardAttackChance {
// src: PC_PDB_2019 0x142a1a7a0: fCombatForwardAttackChance. One definition, two functions: its dynamic initializer 0x142a1a7a0 and its atexit
// destructor 0x142b95670.
SettingT<GameSettingCollection> fCombatForwardAttackChance("fCombatForwardAttackChance", 0.25f);
}   // namespace ns_init_fCombatForwardAttackChance

// @f4 0x142a1a810
namespace ns_init_fCombatGiantCreatureReachMult {
// src: PC_PDB_2019 0x142a1a810: fCombatGiantCreatureReachMult. One definition, two functions: its dynamic initializer 0x142a1a810 and its atexit
// destructor 0x142b956b0.
SettingT<GameSettingCollection> fCombatGiantCreatureReachMult("fCombatGiantCreatureReachMult", 2.0f);
}   // namespace ns_init_fCombatGiantCreatureReachMult

// @f4 0x142a1a880
namespace ns_init_fCombatGrenadeBounceTimeMax {
// src: PC_PDB_2019 0x142a1a880: fCombatGrenadeBounceTimeMax. One definition, two functions: its dynamic initializer 0x142a1a880 and its atexit
// destructor 0x142b956f0.
SettingT<GameSettingCollection> fCombatGrenadeBounceTimeMax("fCombatGrenadeBounceTimeMax", 5.0f);
}   // namespace ns_init_fCombatGrenadeBounceTimeMax

// @f4 0x142a1a8f0
namespace ns_init_fCombatGrenadeBounceTimeMin {
// src: PC_PDB_2019 0x142a1a8f0: fCombatGrenadeBounceTimeMin. One definition, two functions: its dynamic initializer 0x142a1a8f0 and its atexit
// destructor 0x142b95730.
SettingT<GameSettingCollection> fCombatGrenadeBounceTimeMin("fCombatGrenadeBounceTimeMin", 0.5f);
}   // namespace ns_init_fCombatGrenadeBounceTimeMin

// @f4 0x142a1a960
namespace ns_init_fCombatGroupCombatStrengthUpdateTime {
// src: PC_PDB_2019 0x142a1a960: fCombatGroupCombatStrengthUpdateTime. One definition, two functions: its dynamic initializer 0x142a1a960 and its atexit
// destructor 0x142b95770.
SettingT<GameSettingCollection> fCombatGroupCombatStrengthUpdateTime("fCombatGroupCombatStrengthUpdateTime", 2.0f);
}   // namespace ns_init_fCombatGroupCombatStrengthUpdateTime

// @f4 0x142a1a9d0
namespace ns_init_fCombatGroupCombatStrengthUpdateTimeLimit {
// src: PC_PDB_2019 0x142a1a9d0: fCombatGroupCombatStrengthUpdateTimeLimit. One definition, two functions: its dynamic initializer 0x142a1a9d0 and its atexit
// destructor 0x142b957b0.
SettingT<GameSettingCollection> fCombatGroupCombatStrengthUpdateTimeLimit("fCombatGroupCombatStrengthUpdateTimeLimit", 0.05f);
}   // namespace ns_init_fCombatGroupCombatStrengthUpdateTimeLimit

// @f4 0x142a1aa40
namespace ns_init_fCombatGuardFollowBufferDistance {
// src: PC_PDB_2019 0x142a1aa40: fCombatGuardFollowBufferDistance. One definition, two functions: its dynamic initializer 0x142a1aa40 and its atexit
// destructor 0x142b957f0.
SettingT<GameSettingCollection> fCombatGuardFollowBufferDistance("fCombatGuardFollowBufferDistance", 384.0f);
}   // namespace ns_init_fCombatGuardFollowBufferDistance

// @f4 0x142a1aab0
namespace ns_init_fCombatGuardRadiusMin {
// src: PC_PDB_2019 0x142a1aab0: fCombatGuardRadiusMin. One definition, two functions: its dynamic initializer 0x142a1aab0 and its atexit
// destructor 0x142b95830.
SettingT<GameSettingCollection> fCombatGuardRadiusMin("fCombatGuardRadiusMin", 384.0f);
}   // namespace ns_init_fCombatGuardRadiusMin

// @f4 0x142a1ab20
namespace ns_init_fCombatGuardRadiusMult {
// src: PC_PDB_2019 0x142a1ab20: fCombatGuardRadiusMult. One definition, two functions: its dynamic initializer 0x142a1ab20 and its atexit
// destructor 0x142b95870.
SettingT<GameSettingCollection> fCombatGuardRadiusMult("fCombatGuardRadiusMult", 1.5f);
}   // namespace ns_init_fCombatGuardRadiusMult

// @f4 0x142a1ab90
namespace ns_init_fCombatHitConeAngle {
// src: PC_PDB_2019 0x142a1ab90: fCombatHitConeAngle. One definition, two functions: its dynamic initializer 0x142a1ab90 and its atexit
// destructor 0x142b958b0.
SettingT<GameSettingCollection> fCombatHitConeAngle("fCombatHitConeAngle", 35.0f);
}   // namespace ns_init_fCombatHitConeAngle

// @f4 0x142a1ac00
namespace ns_init_fCombatInTheWayTimer {
// src: PC_PDB_2019 0x142a1ac00: fCombatInTheWayTimer. One definition, two functions: its dynamic initializer 0x142a1ac00 and its atexit
// destructor 0x142b958f0.
SettingT<GameSettingCollection> fCombatInTheWayTimer("fCombatInTheWayTimer", 1.0f);
}   // namespace ns_init_fCombatInTheWayTimer

// @f4 0x142a1ac70
namespace ns_init_fCombatInventoryUpdateTimer {
// src: PC_PDB_2019 0x142a1ac70: fCombatInventoryUpdateTimer. One definition, two functions: its dynamic initializer 0x142a1ac70 and its atexit
// destructor 0x142b95930.
SettingT<GameSettingCollection> fCombatInventoryUpdateTimer("fCombatInventoryUpdateTimer", 5.0f);
}   // namespace ns_init_fCombatInventoryUpdateTimer

// @f4 0x142a1ace0
namespace ns_init_fCombatIronSightsDistance {
// src: PC_PDB_2019 0x142a1ace0: fCombatIronSightsDistance. One definition, two functions: its dynamic initializer 0x142a1ace0 and its atexit
// destructor 0x142b95970.
SettingT<GameSettingCollection> fCombatIronSightsDistance("fCombatIronSightsDistance", 512.0f);
}   // namespace ns_init_fCombatIronSightsDistance

// @f4 0x142a1ad50
namespace ns_init_fCombatIronSightsRangeMult {
// src: PC_PDB_2019 0x142a1ad50: fCombatIronSightsRangeMult. One definition, two functions: its dynamic initializer 0x142a1ad50 and its atexit
// destructor 0x142b959b0.
SettingT<GameSettingCollection> fCombatIronSightsRangeMult("fCombatIronSightsRangeMult", 5.0f);
}   // namespace ns_init_fCombatIronSightsRangeMult

// @f4 0x142a1adc0
namespace ns_init_fCombatItemBuffTimer {
// src: PC_PDB_2019 0x142a1adc0: fCombatItemBuffTimer. One definition, two functions: its dynamic initializer 0x142a1adc0 and its atexit
// destructor 0x142b959f0.
SettingT<GameSettingCollection> fCombatItemBuffTimer("fCombatItemBuffTimer", 45.0f);
}   // namespace ns_init_fCombatItemBuffTimer

// @f4 0x142a1ae30
namespace ns_init_fCombatItemRestoreTimer {
// src: PC_PDB_2019 0x142a1ae30: fCombatItemRestoreTimer. One definition, two functions: its dynamic initializer 0x142a1ae30 and its atexit
// destructor 0x142b95a30.
SettingT<GameSettingCollection> fCombatItemRestoreTimer("fCombatItemRestoreTimer", 30.0f);
}   // namespace ns_init_fCombatItemRestoreTimer

// @f4 0x142a1aea0
namespace ns_init_fCombatKillMoveDamageMult {
// src: PC_PDB_2019 0x142a1aea0: fCombatKillMoveDamageMult. One definition, two functions: its dynamic initializer 0x142a1aea0 and its atexit
// destructor 0x142b95a70.
SettingT<GameSettingCollection> fCombatKillMoveDamageMult("fCombatKillMoveDamageMult", 10.0f);
}   // namespace ns_init_fCombatKillMoveDamageMult

// @f4 0x142a1af10
namespace ns_init_fCombatLineOfSightTimer {
// src: PC_PDB_2019 0x142a1af10: fCombatLineOfSightTimer. One definition, two functions: its dynamic initializer 0x142a1af10 and its atexit
// destructor 0x142b95ab0.
SettingT<GameSettingCollection> fCombatLineOfSightTimer("fCombatLineOfSightTimer", 0.25f);
}   // namespace ns_init_fCombatLineOfSightTimer

// @f4 0x142a1af80
namespace ns_init_fCombatLocationTargetRadiusMin {
// src: PC_PDB_2019 0x142a1af80: fCombatLocationTargetRadiusMin. One definition, two functions: its dynamic initializer 0x142a1af80 and its atexit
// destructor 0x142b95af0.
SettingT<GameSettingCollection> fCombatLocationTargetRadiusMin("fCombatLocationTargetRadiusMin", 10.0f);
}   // namespace ns_init_fCombatLocationTargetRadiusMin

// @f4 0x142a1aff0
namespace ns_init_fCombatLowFleeingTargetHitPercent {
// src: PC_PDB_2019 0x142a1aff0: fCombatLowFleeingTargetHitPercent. One definition, two functions: its dynamic initializer 0x142a1aff0 and its atexit
// destructor 0x142b95b30.
SettingT<GameSettingCollection> fCombatLowFleeingTargetHitPercent("fCombatLowFleeingTargetHitPercent", 0.25f);
}   // namespace ns_init_fCombatLowFleeingTargetHitPercent

// @f4 0x142a1b060
namespace ns_init_fCombatLowMaxAttackDistance {
// src: PC_PDB_2019 0x142a1b060: fCombatLowMaxAttackDistance. One definition, two functions: its dynamic initializer 0x142a1b060 and its atexit
// destructor 0x142b95b70.
SettingT<GameSettingCollection> fCombatLowMaxAttackDistance("fCombatLowMaxAttackDistance", 2048.0f);
}   // namespace ns_init_fCombatLowMaxAttackDistance

// @f4 0x142a1b0d0
namespace ns_init_fCombatLowTargetHitPercent {
// src: PC_PDB_2019 0x142a1b0d0: fCombatLowTargetHitPercent. One definition, two functions: its dynamic initializer 0x142a1b0d0 and its atexit
// destructor 0x142b95bb0.
SettingT<GameSettingCollection> fCombatLowTargetHitPercent("fCombatLowTargetHitPercent", 0.5f);
}   // namespace ns_init_fCombatLowTargetHitPercent

// @f4 0x142a1b140
namespace ns_init_fCombatMaxHoldScore {
// src: PC_PDB_2019 0x142a1b140: fCombatMaxHoldScore. One definition, two functions: its dynamic initializer 0x142a1b140 and its atexit
// destructor 0x142b95bf0.
SettingT<GameSettingCollection> fCombatMaxHoldScore("fCombatMaxHoldScore", 30.0f);
}   // namespace ns_init_fCombatMaxHoldScore

// @f4 0x142a1b1b0
namespace ns_init_fCombatMeleeStrikeAngleDeadPenalty {
// src: PC_PDB_2019 0x142a1b1b0: fCombatMeleeStrikeAngleDeadPenalty. One definition, two functions: its dynamic initializer 0x142a1b1b0 and its atexit
// destructor 0x142b95c30.
SettingT<GameSettingCollection> fCombatMeleeStrikeAngleDeadPenalty("fCombatMeleeStrikeAngleDeadPenalty", 30.0f);
}   // namespace ns_init_fCombatMeleeStrikeAngleDeadPenalty

// @f4 0x142a1b220
namespace ns_init_fCombatMeleeStrikeAngleNonHostilePenalty {
// src: PC_PDB_2019 0x142a1b220: fCombatMeleeStrikeAngleNonHostilePenalty. One definition, two functions: its dynamic initializer 0x142a1b220 and its atexit
// destructor 0x142b95c70.
SettingT<GameSettingCollection> fCombatMeleeStrikeAngleNonHostilePenalty("fCombatMeleeStrikeAngleNonHostilePenalty", 15.0f);
}   // namespace ns_init_fCombatMeleeStrikeAngleNonHostilePenalty

// @f4 0x142a1b290
namespace ns_init_fCombatMinEngageDistance {
// src: PC_PDB_2019 0x142a1b290: fCombatMinEngageDistance. One definition, two functions: its dynamic initializer 0x142a1b290 and its atexit
// destructor 0x142b95cb0.
SettingT<GameSettingCollection> fCombatMinEngageDistance("fCombatMinEngageDistance", 64.0f);
}   // namespace ns_init_fCombatMinEngageDistance

// @f4 0x142a1b300
namespace ns_init_fCombatMissileImpaleDepth {
// src: PC_PDB_2019 0x142a1b300: fCombatMissileImpaleDepth. One definition, two functions: its dynamic initializer 0x142a1b300 and its atexit
// destructor 0x142b95cf0.
SettingT<GameSettingCollection> fCombatMissileImpaleDepth("fCombatMissileImpaleDepth", -4.0f);
}   // namespace ns_init_fCombatMissileImpaleDepth

// @f4 0x142a1b370
namespace ns_init_fCombatMissileLimbOffset {
// src: PC_PDB_2019 0x142a1b370: fCombatMissileLimbOffset. One definition, two functions: its dynamic initializer 0x142a1b370 and its atexit
// destructor 0x142b95d30.
SettingT<GameSettingCollection> fCombatMissileLimbOffset("fCombatMissileLimbOffset", 4.0f);
}   // namespace ns_init_fCombatMissileLimbOffset

// @f4 0x142a1b3e0
namespace ns_init_fCombatMissileStickDepth {
// src: PC_PDB_2019 0x142a1b3e0: fCombatMissileStickDepth. One definition, two functions: its dynamic initializer 0x142a1b3e0 and its atexit
// destructor 0x142b95d70.
SettingT<GameSettingCollection> fCombatMissileStickDepth("fCombatMissileStickDepth", 2.0f);
}   // namespace ns_init_fCombatMissileStickDepth

// @f4 0x142a1b450
namespace ns_init_fCombatMonitorBuffsTimer {
// src: PC_PDB_2019 0x142a1b450: fCombatMonitorBuffsTimer. One definition, two functions: its dynamic initializer 0x142a1b450 and its atexit
// destructor 0x142b95db0.
SettingT<GameSettingCollection> fCombatMonitorBuffsTimer("fCombatMonitorBuffsTimer", 3.0f);
}   // namespace ns_init_fCombatMonitorBuffsTimer

// @f4 0x142a1b4c0
namespace ns_init_fCombatMoveToActorBufferDistance {
// src: PC_PDB_2019 0x142a1b4c0: fCombatMoveToActorBufferDistance. One definition, two functions: its dynamic initializer 0x142a1b4c0 and its atexit
// destructor 0x142b95df0.
SettingT<GameSettingCollection> fCombatMoveToActorBufferDistance("fCombatMoveToActorBufferDistance", 64.0f);
}   // namespace ns_init_fCombatMoveToActorBufferDistance

// @f4 0x142a1b530
namespace ns_init_fCombatMusicGroupThreatRatioMax {
// src: PC_PDB_2019 0x142a1b530: fCombatMusicGroupThreatRatioMax. One definition, two functions: its dynamic initializer 0x142a1b530 and its atexit
// destructor 0x142b95e30.
SettingT<GameSettingCollection> fCombatMusicGroupThreatRatioMax("fCombatMusicGroupThreatRatioMax", 2.0f);
}   // namespace ns_init_fCombatMusicGroupThreatRatioMax

// @f4 0x142a1b840
namespace ns_init_fCombatMusicPlayerTargetedThreatRatio {
// src: PC_PDB_2019 0x142a1b840: fCombatMusicPlayerTargetedThreatRatio. One definition, two functions: its dynamic initializer 0x142a1b840 and its atexit
// destructor 0x142b95ff0.
SettingT<GameSettingCollection> fCombatMusicPlayerTargetedThreatRatio("fCombatMusicPlayerTargetedThreatRatio", 2.0f);
}   // namespace ns_init_fCombatMusicPlayerTargetedThreatRatio

// @f4 0x142a1ba70
namespace ns_init_fCombatPlayerBodyPartDamageMult {
// src: PC_PDB_2019 0x142a1ba70: fCombatPlayerBodyPartDamageMult. One definition, two functions: its dynamic initializer 0x142a1ba70 and its atexit
// destructor 0x142b96130.
SettingT<GameSettingCollection> fCombatPlayerBodyPartDamageMult("fCombatPlayerBodyPartDamageMult", 1.0f);
}   // namespace ns_init_fCombatPlayerBodyPartDamageMult

// @f4 0x142a1bae0
namespace ns_init_fCombatPlayerLimbDamageMult {
// src: PC_PDB_2019 0x142a1bae0: fCombatPlayerLimbDamageMult. One definition, two functions: its dynamic initializer 0x142a1bae0 and its atexit
// destructor 0x142b96170.
SettingT<GameSettingCollection> fCombatPlayerLimbDamageMult("fCombatPlayerLimbDamageMult", 1.0f);
}   // namespace ns_init_fCombatPlayerLimbDamageMult

// @f4 0x142a1be60
namespace ns_init_fCombatSneakAttackCombatTimeThreshold {
// src: PC_PDB_2019 0x142a1be60: fCombatSneakAttackCombatTimeThreshold. One definition, two functions: its dynamic initializer 0x142a1be60 and its atexit
// destructor 0x142b96370.
SettingT<GameSettingCollection> fCombatSneakAttackCombatTimeThreshold("fCombatSneakAttackCombatTimeThreshold", 0.25f);
}   // namespace ns_init_fCombatSneakAttackCombatTimeThreshold

// @f4 0x142a1c020
namespace ns_init_fCombatSpeakPowerAttackChance {
// src: PC_PDB_2019 0x142a1c020: fCombatSpeakPowerAttackChance. One definition, two functions: its dynamic initializer 0x142a1c020 and its atexit
// destructor 0x142b96470.
SettingT<GameSettingCollection> fCombatSpeakPowerAttackChance("fCombatSpeakPowerAttackChance", 0.5f);
}   // namespace ns_init_fCombatSpeakPowerAttackChance

// @f4 0x142a1c090
namespace ns_init_fCombatSpeakTauntChance {
// src: PC_PDB_2019 0x142a1c090: fCombatSpeakTauntChance. One definition, two functions: its dynamic initializer 0x142a1c090 and its atexit
// destructor 0x142b964b0.
SettingT<GameSettingCollection> fCombatSpeakTauntChance("fCombatSpeakTauntChance", 0.01f);
}   // namespace ns_init_fCombatSpeakTauntChance

// @f4 0x142a1c170
namespace ns_init_fCombatSplashDamageMinDamage {
// src: PC_PDB_2019 0x142a1c170: fCombatSplashDamageMinDamage. One definition, two functions: its dynamic initializer 0x142a1c170 and its atexit
// destructor 0x142b96530.
SettingT<GameSettingCollection> fCombatSplashDamageMinDamage("fCombatSplashDamageMinDamage", 20.0f);
}   // namespace ns_init_fCombatSplashDamageMinDamage

// @f4 0x142a1c1e0
namespace ns_init_fCombatSplashDamageMinRadius {
// src: PC_PDB_2019 0x142a1c1e0: fCombatSplashDamageMinRadius. One definition, two functions: its dynamic initializer 0x142a1c1e0 and its atexit
// destructor 0x142b96570.
SettingT<GameSettingCollection> fCombatSplashDamageMinRadius("fCombatSplashDamageMinRadius", 128.0f);
}   // namespace ns_init_fCombatSplashDamageMinRadius

// @f4 0x142a1c250
namespace ns_init_fCombatStaffTimer {
// src: PC_PDB_2019 0x142a1c250: fCombatStaffTimer. One definition, two functions: its dynamic initializer 0x142a1c250 and its atexit
// destructor 0x142b965b0.
SettingT<GameSettingCollection> fCombatStaffTimer("fCombatStaffTimer", 2.0f);
}   // namespace ns_init_fCombatStaffTimer

// @f4 0x142a1c2c0
namespace ns_init_fCombatStepAdvanceDistance {
// src: PC_PDB_2019 0x142a1c2c0: fCombatStepAdvanceDistance. One definition, two functions: its dynamic initializer 0x142a1c2c0 and its atexit
// destructor 0x142b965f0.
SettingT<GameSettingCollection> fCombatStepAdvanceDistance("fCombatStepAdvanceDistance", 128.0f);
}   // namespace ns_init_fCombatStepAdvanceDistance

// @f4 0x142a1c3a0
namespace ns_init_fCombatTeammateFollowRadiusMin {
// src: PC_PDB_2019 0x142a1c3a0: fCombatTeammateFollowRadiusMin. One definition, two functions: its dynamic initializer 0x142a1c3a0 and its atexit
// destructor 0x142b96670.
SettingT<GameSettingCollection> fCombatTeammateFollowRadiusMin("fCombatTeammateFollowRadiusMin", 512.0f);
}   // namespace ns_init_fCombatTeammateFollowRadiusMin

// @f4 0x142a1c410
namespace ns_init_fCombatTeammateFollowRadiusMult {
// src: PC_PDB_2019 0x142a1c410: fCombatTeammateFollowRadiusMult. One definition, two functions: its dynamic initializer 0x142a1c410 and its atexit
// destructor 0x142b966b0.
SettingT<GameSettingCollection> fCombatTeammateFollowRadiusMult("fCombatTeammateFollowRadiusMult", 3.0f);
}   // namespace ns_init_fCombatTeammateFollowRadiusMult

// @f4 0x142a1c480
namespace ns_init_fCombatThreatRatioUpdateTime {
// src: PC_PDB_2019 0x142a1c480: fCombatThreatRatioUpdateTime. One definition, two functions: its dynamic initializer 0x142a1c480 and its atexit
// destructor 0x142b966f0.
SettingT<GameSettingCollection> fCombatThreatRatioUpdateTime("fCombatThreatRatioUpdateTime", 5.0f);
}   // namespace ns_init_fCombatThreatRatioUpdateTime

// @f4 0x142a1c4f0
namespace ns_init_fCombatVulnerabilityMod {
// src: PC_PDB_2019 0x142a1c4f0: fCombatVulnerabilityMod. One definition, two functions: its dynamic initializer 0x142a1c4f0 and its atexit
// destructor 0x142b96730.
SettingT<GameSettingCollection> fCombatVulnerabilityMod("fCombatVulnerabilityMod", 0.1f);
}   // namespace ns_init_fCombatVulnerabilityMod

// @f4 0x142a1c560
namespace ns_init_fCombatYieldRetryTime {
// src: PC_PDB_2019 0x142a1c560: fCombatYieldRetryTime. One definition, two functions: its dynamic initializer 0x142a1c560 and its atexit
// destructor 0x142b96770.
SettingT<GameSettingCollection> fCombatYieldRetryTime("fCombatYieldRetryTime", 600.0f);
}   // namespace ns_init_fCombatYieldRetryTime

// @f4 0x142a1c5d0
namespace ns_init_fCombatYieldTime {
// src: PC_PDB_2019 0x142a1c5d0: fCombatYieldTime. One definition, two functions: its dynamic initializer 0x142a1c5d0 and its atexit
// destructor 0x142b967b0.
SettingT<GameSettingCollection> fCombatYieldTime("fCombatYieldTime", 10.0f);
}   // namespace ns_init_fCombatYieldTime

// @f4 0x142a1c640
namespace ns_init_fCoverEvaluationLastSeenExpireTime {
// src: PC_PDB_2019 0x142a1c640: fCoverEvaluationLastSeenExpireTime. One definition, two functions: its dynamic initializer 0x142a1c640 and its atexit
// destructor 0x142b967f0.
SettingT<GameSettingCollection> fCoverEvaluationLastSeenExpireTime("fCoverEvaluationLastSeenExpireTime", 5.0f);
}   // namespace ns_init_fCoverEvaluationLastSeenExpireTime

// @f4 0x142a1c6b0
namespace ns_init_fCoverFiredProjectileExpireTime {
// src: PC_PDB_2019 0x142a1c6b0: fCoverFiredProjectileExpireTime. One definition, two functions: its dynamic initializer 0x142a1c6b0 and its atexit
// destructor 0x142b96830.
SettingT<GameSettingCollection> fCoverFiredProjectileExpireTime("fCoverFiredProjectileExpireTime", 5.0f);
}   // namespace ns_init_fCoverFiredProjectileExpireTime

// @f4 0x142a1c720
namespace ns_init_fCoverFiringReloadClipPercent {
// src: PC_PDB_2019 0x142a1c720: fCoverFiringReloadClipPercent. One definition, two functions: its dynamic initializer 0x142a1c720 and its atexit
// destructor 0x142b96870.
SettingT<GameSettingCollection> fCoverFiringReloadClipPercent("fCoverFiringReloadClipPercent", 0.25f);
}   // namespace ns_init_fCoverFiringReloadClipPercent

// @f4 0x142a1cc60
namespace ns_init_fDamagePCSkillMax {
// src: PC_PDB_2019 0x142a1cc60: fDamagePCSkillMax. One definition, two functions: its dynamic initializer 0x142a1cc60 and its atexit
// destructor 0x142b96b70.
SettingT<GameSettingCollection> fDamagePCSkillMax("fDamagePCSkillMax", 3.0f);
}   // namespace ns_init_fDamagePCSkillMax

// @f4 0x142a1ccd0
namespace ns_init_fDamagePCSkillMin {
// src: PC_PDB_2019 0x142a1ccd0: fDamagePCSkillMin. One definition, two functions: its dynamic initializer 0x142a1ccd0 and its atexit
// destructor 0x142b96bb0.
SettingT<GameSettingCollection> fDamagePCSkillMin("fDamagePCSkillMin", 1.0f);
}   // namespace ns_init_fDamagePCSkillMin

// @f4 0x142a1ce20
namespace ns_init_fDamageSneakAttackMult {
// src: PC_PDB_2019 0x142a1ce20: fDamageSneakAttackMult. One definition, two functions: its dynamic initializer 0x142a1ce20 and its atexit
// destructor 0x142b96c70.
SettingT<GameSettingCollection> fDamageSneakAttackMult("fDamageSneakAttackMult", 4.0f);
}   // namespace ns_init_fDamageSneakAttackMult

// @f4 0x142a1cfe0
namespace ns_init_fDamageUnarmedPenalty {
// src: PC_PDB_2019 0x142a1cfe0: fDamageUnarmedPenalty. One definition, two functions: its dynamic initializer 0x142a1cfe0 and its atexit
// destructor 0x142b96d70.
SettingT<GameSettingCollection> fDamageUnarmedPenalty("fDamageUnarmedPenalty", 0.2f);
}   // namespace ns_init_fDamageUnarmedPenalty

// @f4 0x142a1d0c0
namespace ns_init_fDangerousObjectExplosionDamage {
// src: PC_PDB_2019 0x142a1d0c0: fDangerousObjectExplosionDamage. One definition, two functions: its dynamic initializer 0x142a1d0c0 and its atexit
// destructor 0x142b96df0.
SettingT<GameSettingCollection> fDangerousObjectExplosionDamage("fDangerousObjectExplosionDamage", 25.0f);
}   // namespace ns_init_fDangerousObjectExplosionDamage

// @f4 0x142a1d280
namespace ns_init_fDeathForceDamageMax {
// src: PC_PDB_2019 0x142a1d280: fDeathForceDamageMax. One definition, two functions: its dynamic initializer 0x142a1d280 and its atexit
// destructor 0x142b96ef0.
SettingT<GameSettingCollection> fDeathForceDamageMax("fDeathForceDamageMax", 50.0f);
}   // namespace ns_init_fDeathForceDamageMax

// @f4 0x142a1d2f0
namespace ns_init_fDeathForceDamageMin {
// src: PC_PDB_2019 0x142a1d2f0: fDeathForceDamageMin. One definition, two functions: its dynamic initializer 0x142a1d2f0 and its atexit
// destructor 0x142b96f30.
SettingT<GameSettingCollection> fDeathForceDamageMin("fDeathForceDamageMin", 0.0f);
}   // namespace ns_init_fDeathForceDamageMin

// @f4 0x142a1d360
namespace ns_init_fDeathForceForceMax {
// src: PC_PDB_2019 0x142a1d360: fDeathForceForceMax. One definition, two functions: its dynamic initializer 0x142a1d360 and its atexit
// destructor 0x142b96f70.
SettingT<GameSettingCollection> fDeathForceForceMax("fDeathForceForceMax", 85.0f);
}   // namespace ns_init_fDeathForceForceMax

// @f4 0x142a1d3d0
namespace ns_init_fDeathForceForceMin {
// src: PC_PDB_2019 0x142a1d3d0: fDeathForceForceMin. One definition, two functions: its dynamic initializer 0x142a1d3d0 and its atexit
// destructor 0x142b96fb0.
SettingT<GameSettingCollection> fDeathForceForceMin("fDeathForceForceMin", 35.0f);
}   // namespace ns_init_fDeathForceForceMin

// @f4 0x142a1d440
namespace ns_init_fDeathForceMassBase {
// src: PC_PDB_2019 0x142a1d440: fDeathForceMassBase. One definition, two functions: its dynamic initializer 0x142a1d440 and its atexit
// destructor 0x142b96ff0.
SettingT<GameSettingCollection> fDeathForceMassBase("fDeathForceMassBase", 3.0f);
}   // namespace ns_init_fDeathForceMassBase

// @f4 0x142a1d4b0
namespace ns_init_fDeathForceMassMult {
// src: PC_PDB_2019 0x142a1d4b0: fDeathForceMassMult. One definition, two functions: its dynamic initializer 0x142a1d4b0 and its atexit
// destructor 0x142b97030.
SettingT<GameSettingCollection> fDeathForceMassMult("fDeathForceMassMult", 0.15f);
}   // namespace ns_init_fDeathForceMassMult

// @f4 0x142a1d520
namespace ns_init_fDeathForceRangedDamageMax {
// src: PC_PDB_2019 0x142a1d520: fDeathForceRangedDamageMax. One definition, two functions: its dynamic initializer 0x142a1d520 and its atexit
// destructor 0x142b97070.
SettingT<GameSettingCollection> fDeathForceRangedDamageMax("fDeathForceRangedDamageMax", 10.0f);
}   // namespace ns_init_fDeathForceRangedDamageMax

// @f4 0x142a1d600
namespace ns_init_fDeathForceRangedForceMax {
// src: PC_PDB_2019 0x142a1d600: fDeathForceRangedForceMax. One definition, two functions: its dynamic initializer 0x142a1d600 and its atexit
// destructor 0x142b970f0.
SettingT<GameSettingCollection> fDeathForceRangedForceMax("fDeathForceRangedForceMax", 40.0f);
}   // namespace ns_init_fDeathForceRangedForceMax

// @f4 0x142a1d670
namespace ns_init_fDeathForceRangedForceMin {
// src: PC_PDB_2019 0x142a1d670: fDeathForceRangedForceMin. One definition, two functions: its dynamic initializer 0x142a1d670 and its atexit
// destructor 0x142b97130.
SettingT<GameSettingCollection> fDeathForceRangedForceMin("fDeathForceRangedForceMin", 20.0f);
}   // namespace ns_init_fDeathForceRangedForceMin

// @f4 0x142a1d6e0
namespace ns_init_fDeathForceSpellImpactMult {
// src: PC_PDB_2019 0x142a1d6e0: fDeathForceSpellImpactMult. One definition, two functions: its dynamic initializer 0x142a1d6e0 and its atexit
// destructor 0x142b97170.
SettingT<GameSettingCollection> fDeathForceSpellImpactMult("fDeathForceSpellImpactMult", 2.0f);
}   // namespace ns_init_fDeathForceSpellImpactMult

// @f4 0x142a1d750
namespace ns_init_fDebrisFadeTime {
// src: PC_PDB_2019 0x142a1d750: fDebrisFadeTime. One definition, two functions: its dynamic initializer 0x142a1d750 and its atexit
// destructor 0x142b971b0.
SettingT<GameSettingCollection> fDebrisFadeTime("fDebrisFadeTime", 1.0f);
}   // namespace ns_init_fDebrisFadeTime

// @f4 0x142a1d7c0
namespace ns_init_fDecapitateBloodTime {
// src: PC_PDB_2019 0x142a1d7c0: fDecapitateBloodTime. One definition, two functions: its dynamic initializer 0x142a1d7c0 and its atexit
// destructor 0x142b971f0.
SettingT<GameSettingCollection> fDecapitateBloodTime("fDecapitateBloodTime", 5.0f);
}   // namespace ns_init_fDecapitateBloodTime

// @f4 0x142a1d830
namespace ns_init_fDetectionEventExpireTime {
// src: PC_PDB_2019 0x142a1d830: fDetectionEventExpireTime. One definition, two functions: its dynamic initializer 0x142a1d830 and its atexit
// destructor 0x142b97230.
SettingT<GameSettingCollection> fDetectionEventExpireTime("fDetectionEventExpireTime", 2.5f);
}   // namespace ns_init_fDetectionEventExpireTime

// @f4 0x142a1d910
namespace ns_init_fDispRangeMaxRangeMult {
// src: PC_PDB_2019 0x142a1d910: fDispRangeMaxRangeMult. One definition, two functions: its dynamic initializer 0x142a1d910 and its atexit
// destructor 0x142b972b0.
SettingT<GameSettingCollection> fDispRangeMaxRangeMult("fDispRangeMaxRangeMult", 0.0f);
}   // namespace ns_init_fDispRangeMaxRangeMult

// @f4 0x142a1dd00
namespace ns_init_fEnergyArmorDmgReductionExp {
// src: PC_PDB_2019 0x142a1dd00: fEnergyArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a1dd00 and its atexit
// destructor 0x142b974f0.
SettingT<GameSettingCollection> fEnergyArmorDmgReductionExp("fEnergyArmorDmgReductionExp", 0.5f);
}   // namespace ns_init_fEnergyArmorDmgReductionExp

// @f4 0x142a1dde0
namespace ns_init_fEnergyDamageBase {
// src: PC_PDB_2019 0x142a1dde0: fEnergyDamageBase. One definition, two functions: its dynamic initializer 0x142a1dde0 and its atexit
// destructor 0x142b97570.
SettingT<GameSettingCollection> fEnergyDamageBase("fEnergyDamageBase", 0.0f);
}   // namespace ns_init_fEnergyDamageBase

// @f4 0x142a1de50
namespace ns_init_fEnergyDamageFactor {
// src: PC_PDB_2019 0x142a1de50: fEnergyDamageFactor. One definition, two functions: its dynamic initializer 0x142a1de50 and its atexit
// destructor 0x142b975b0.
SettingT<GameSettingCollection> fEnergyDamageFactor("fEnergyDamageFactor", 1.0f);
}   // namespace ns_init_fEnergyDamageFactor

// @f4 0x142a1dec0
namespace ns_init_fEnergyMaxDamageReduction {
// src: PC_PDB_2019 0x142a1dec0: fEnergyMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a1dec0 and its atexit
// destructor 0x142b975f0.
SettingT<GameSettingCollection> fEnergyMaxDamageReduction("fEnergyMaxDamageReduction", 0.85f);
}   // namespace ns_init_fEnergyMaxDamageReduction

// @f4 0x142a1df30
namespace ns_init_fEnergyMinDamageReduction {
// src: PC_PDB_2019 0x142a1df30: fEnergyMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a1df30 and its atexit
// destructor 0x142b97630.
SettingT<GameSettingCollection> fEnergyMinDamageReduction("fEnergyMinDamageReduction", 0.01f);
}   // namespace ns_init_fEnergyMinDamageReduction

// @f4 0x142a1dfa0
namespace ns_init_fExplodeLimbRemovalDelay {
// src: PC_PDB_2019 0x142a1dfa0: fExplodeLimbRemovalDelay. One definition, two functions: its dynamic initializer 0x142a1dfa0 and its atexit
// destructor 0x142b97670.
SettingT<GameSettingCollection> fExplodeLimbRemovalDelay("fExplodeLimbRemovalDelay", 0.25f);
}   // namespace ns_init_fExplodeLimbRemovalDelay

// @f4 0x142a1e010
namespace ns_init_fExplodeLimbRemovalDelayVATS {
// src: PC_PDB_2019 0x142a1e010: fExplodeLimbRemovalDelayVATS. One definition, two functions: its dynamic initializer 0x142a1e010 and its atexit
// destructor 0x142b976b0.
SettingT<GameSettingCollection> fExplodeLimbRemovalDelayVATS("fExplodeLimbRemovalDelayVATS", 0.25f);
}   // namespace ns_init_fExplodeLimbRemovalDelayVATS

// @f4 0x142a1e080
namespace ns_init_fExplosiveProjectileBlockedResetTime {
// src: PC_PDB_2019 0x142a1e080: fExplosiveProjectileBlockedResetTime. One definition, two functions: its dynamic initializer 0x142a1e080 and its atexit
// destructor 0x142b976f0.
SettingT<GameSettingCollection> fExplosiveProjectileBlockedResetTime("fExplosiveProjectileBlockedResetTime", 5.0f);
}   // namespace ns_init_fExplosiveProjectileBlockedResetTime

// @f4 0x142a1e0f0
namespace ns_init_fExplosiveProjectileBlockedWaitTime {
// src: PC_PDB_2019 0x142a1e0f0: fExplosiveProjectileBlockedWaitTime. One definition, two functions: its dynamic initializer 0x142a1e0f0 and its atexit
// destructor 0x142b97730.
SettingT<GameSettingCollection> fExplosiveProjectileBlockedWaitTime("fExplosiveProjectileBlockedWaitTime", 2.5f);
}   // namespace ns_init_fExplosiveProjectileBlockedWaitTime

// @f4 0x142a1e160
namespace ns_init_fFireArmorBase {
// src: PC_PDB_2019 0x142a1e160: fFireArmorBase. One definition, two functions: its dynamic initializer 0x142a1e160 and its atexit
// destructor 0x142b97770.
SettingT<GameSettingCollection> fFireArmorBase("fFireArmorBase", 0.0f);
}   // namespace ns_init_fFireArmorBase

// @f4 0x142a1e1d0
namespace ns_init_fFireArmorDmgReductionExp {
// src: PC_PDB_2019 0x142a1e1d0: fFireArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a1e1d0 and its atexit
// destructor 0x142b977b0.
SettingT<GameSettingCollection> fFireArmorDmgReductionExp("fFireArmorDmgReductionExp", 0.5f);
}   // namespace ns_init_fFireArmorDmgReductionExp

// @f4 0x142a1e240
namespace ns_init_fFireArmorFactor {
// src: PC_PDB_2019 0x142a1e240: fFireArmorFactor. One definition, two functions: its dynamic initializer 0x142a1e240 and its atexit
// destructor 0x142b977f0.
SettingT<GameSettingCollection> fFireArmorFactor("fFireArmorFactor", 1.0f);
}   // namespace ns_init_fFireArmorFactor

// @f4 0x142a1e2b0
namespace ns_init_fFireDamageBase {
// src: PC_PDB_2019 0x142a1e2b0: fFireDamageBase. One definition, two functions: its dynamic initializer 0x142a1e2b0 and its atexit
// destructor 0x142b97830.
SettingT<GameSettingCollection> fFireDamageBase("fFireDamageBase", 0.0f);
}   // namespace ns_init_fFireDamageBase

// @f4 0x142a1e320
namespace ns_init_fFireDamageFactor {
// src: PC_PDB_2019 0x142a1e320: fFireDamageFactor. One definition, two functions: its dynamic initializer 0x142a1e320 and its atexit
// destructor 0x142b97870.
SettingT<GameSettingCollection> fFireDamageFactor("fFireDamageFactor", 1.0f);
}   // namespace ns_init_fFireDamageFactor

// @f4 0x142a1e390
namespace ns_init_fFireMaxDamageReduction {
// src: PC_PDB_2019 0x142a1e390: fFireMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a1e390 and its atexit
// destructor 0x142b978b0.
SettingT<GameSettingCollection> fFireMaxDamageReduction("fFireMaxDamageReduction", 0.85f);
}   // namespace ns_init_fFireMaxDamageReduction

// @f4 0x142a1e400
namespace ns_init_fFireMinDamageReduction {
// src: PC_PDB_2019 0x142a1e400: fFireMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a1e400 and its atexit
// destructor 0x142b978f0.
SettingT<GameSettingCollection> fFireMinDamageReduction("fFireMinDamageReduction", 0.01f);
}   // namespace ns_init_fFireMinDamageReduction

// @f4 0x142a1e470
namespace ns_init_fFleeDistanceExterior {
// src: PC_PDB_2019 0x142a1e470: fFleeDistanceExterior. One definition, two functions: its dynamic initializer 0x142a1e470 and its atexit
// destructor 0x142b97930.
SettingT<GameSettingCollection> fFleeDistanceExterior("fFleeDistanceExterior", 2000.0f);
}   // namespace ns_init_fFleeDistanceExterior

// @f4 0x142a1e4e0
namespace ns_init_fFleeDistanceInterior {
// src: PC_PDB_2019 0x142a1e4e0: fFleeDistanceInterior. One definition, two functions: its dynamic initializer 0x142a1e4e0 and its atexit
// destructor 0x142b97970.
SettingT<GameSettingCollection> fFleeDistanceInterior("fFleeDistanceInterior", 300.0f);
}   // namespace ns_init_fFleeDistanceInterior

// @f4 0x142a1e550
namespace ns_init_fFleeDoneDistanceExterior {
// src: PC_PDB_2019 0x142a1e550: fFleeDoneDistanceExterior. One definition, two functions: its dynamic initializer 0x142a1e550 and its atexit
// destructor 0x142b979b0.
SettingT<GameSettingCollection> fFleeDoneDistanceExterior("fFleeDoneDistanceExterior", 2500.0f);
}   // namespace ns_init_fFleeDoneDistanceExterior

// @f4 0x142a1e5c0
namespace ns_init_fFleeDoneDistanceInterior {
// src: PC_PDB_2019 0x142a1e5c0: fFleeDoneDistanceInterior. One definition, two functions: its dynamic initializer 0x142a1e5c0 and its atexit
// destructor 0x142b979f0.
SettingT<GameSettingCollection> fFleeDoneDistanceInterior("fFleeDoneDistanceInterior", 600.0f);
}   // namespace ns_init_fFleeDoneDistanceInterior

// @f4 0x142a1e630
namespace ns_init_fFrostArmorBase {
// src: PC_PDB_2019 0x142a1e630: fFrostArmorBase. One definition, two functions: its dynamic initializer 0x142a1e630 and its atexit
// destructor 0x142b97a30.
SettingT<GameSettingCollection> fFrostArmorBase("fFrostArmorBase", 0.0f);
}   // namespace ns_init_fFrostArmorBase

// @f4 0x142a1e6a0
namespace ns_init_fFrostArmorDmgReductionExp {
// src: PC_PDB_2019 0x142a1e6a0: fFrostArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a1e6a0 and its atexit
// destructor 0x142b97a70.
SettingT<GameSettingCollection> fFrostArmorDmgReductionExp("fFrostArmorDmgReductionExp", 0.5f);
}   // namespace ns_init_fFrostArmorDmgReductionExp

// @f4 0x142a1e710
namespace ns_init_fFrostArmorFactor {
// src: PC_PDB_2019 0x142a1e710: fFrostArmorFactor. One definition, two functions: its dynamic initializer 0x142a1e710 and its atexit
// destructor 0x142b97ab0.
SettingT<GameSettingCollection> fFrostArmorFactor("fFrostArmorFactor", 1.0f);
}   // namespace ns_init_fFrostArmorFactor

// @f4 0x142a1e780
namespace ns_init_fFrostDamageBase {
// src: PC_PDB_2019 0x142a1e780: fFrostDamageBase. One definition, two functions: its dynamic initializer 0x142a1e780 and its atexit
// destructor 0x142b97af0.
SettingT<GameSettingCollection> fFrostDamageBase("fFrostDamageBase", 0.0f);
}   // namespace ns_init_fFrostDamageBase

// @f4 0x142a1e7f0
namespace ns_init_fFrostDamageFactor {
// src: PC_PDB_2019 0x142a1e7f0: fFrostDamageFactor. One definition, two functions: its dynamic initializer 0x142a1e7f0 and its atexit
// destructor 0x142b97b30.
SettingT<GameSettingCollection> fFrostDamageFactor("fFrostDamageFactor", 1.0f);
}   // namespace ns_init_fFrostDamageFactor

// @f4 0x142a1e860
namespace ns_init_fFrostMaxDamageReduction {
// src: PC_PDB_2019 0x142a1e860: fFrostMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a1e860 and its atexit
// destructor 0x142b97b70.
SettingT<GameSettingCollection> fFrostMaxDamageReduction("fFrostMaxDamageReduction", 0.85f);
}   // namespace ns_init_fFrostMaxDamageReduction

// @f4 0x142a1e8d0
namespace ns_init_fFrostMinDamageReduction {
// src: PC_PDB_2019 0x142a1e8d0: fFrostMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a1e8d0 and its atexit
// destructor 0x142b97bb0.
SettingT<GameSettingCollection> fFrostMinDamageReduction("fFrostMinDamageReduction", 0.01f);
}   // namespace ns_init_fFrostMinDamageReduction

// @f4 0x142a1e940
namespace ns_init_fGetHitPainMult {
// src: PC_PDB_2019 0x142a1e940: fGetHitPainMult. One definition, two functions: its dynamic initializer 0x142a1e940 and its atexit
// destructor 0x142b97bf0.
SettingT<GameSettingCollection> fGetHitPainMult("fGetHitPainMult", 1.5f);
}   // namespace ns_init_fGetHitPainMult

// @f4 0x142a1e9b0
namespace ns_init_fGrenadeAgeMax {
// src: PC_PDB_2019 0x142a1e9b0: fGrenadeAgeMax. One definition, two functions: its dynamic initializer 0x142a1e9b0 and its atexit
// destructor 0x142b97c30.
SettingT<GameSettingCollection> fGrenadeAgeMax("fGrenadeAgeMax", 90.0f);
}   // namespace ns_init_fGrenadeAgeMax

// @f4 0x142a1ea20
namespace ns_init_fGrenadeAngularDamping {
// src: PC_PDB_2019 0x142a1ea20: fGrenadeAngularDamping. One definition, two functions: its dynamic initializer 0x142a1ea20 and its atexit
// destructor 0x142b97c70.
SettingT<GameSettingCollection> fGrenadeAngularDamping("fGrenadeAngularDamping", 3.0f);
}   // namespace ns_init_fGrenadeAngularDamping

// @f4 0x142a1ea90
namespace ns_init_fGrenadeAngularVelocityMax {
// src: PC_PDB_2019 0x142a1ea90: fGrenadeAngularVelocityMax. One definition, two functions: its dynamic initializer 0x142a1ea90 and its atexit
// destructor 0x142b97cb0.
SettingT<GameSettingCollection> fGrenadeAngularVelocityMax("fGrenadeAngularVelocityMax", 1024.0f);
}   // namespace ns_init_fGrenadeAngularVelocityMax

// @f4 0x142a1eb00
namespace ns_init_fGrenadeAngularVelocityMin {
// src: PC_PDB_2019 0x142a1eb00: fGrenadeAngularVelocityMin. One definition, two functions: its dynamic initializer 0x142a1eb00 and its atexit
// destructor 0x142b97cf0.
SettingT<GameSettingCollection> fGrenadeAngularVelocityMin("fGrenadeAngularVelocityMin", 256.0f);
}   // namespace ns_init_fGrenadeAngularVelocityMin

// @f4 0x142a1eb70
namespace ns_init_fGrenadeFriction {
// src: PC_PDB_2019 0x142a1eb70: fGrenadeFriction. One definition, two functions: its dynamic initializer 0x142a1eb70 and its atexit
// destructor 0x142b97d30.
SettingT<GameSettingCollection> fGrenadeFriction("fGrenadeFriction", 0.0f);
}   // namespace ns_init_fGrenadeFriction

// @f4 0x142a1ec50
namespace ns_init_fGrenadeInitialAngularDamping {
// src: PC_PDB_2019 0x142a1ec50: fGrenadeInitialAngularDamping. One definition, two functions: its dynamic initializer 0x142a1ec50 and its atexit
// destructor 0x142b97db0.
SettingT<GameSettingCollection> fGrenadeInitialAngularDamping("fGrenadeInitialAngularDamping", -1.0f);
}   // namespace ns_init_fGrenadeInitialAngularDamping

// @f4 0x142a1eda0
namespace ns_init_fGrenadeRestitution {
// src: PC_PDB_2019 0x142a1eda0: fGrenadeRestitution. One definition, two functions: its dynamic initializer 0x142a1eda0 and its atexit
// destructor 0x142b97e70.
SettingT<GameSettingCollection> fGrenadeRestitution("fGrenadeRestitution", 0.0f);
}   // namespace ns_init_fGrenadeRestitution

// @f4 0x142a1ee10
namespace ns_init_fGrenadeThrowHitFractionThreshold {
// src: PC_PDB_2019 0x142a1ee10: fGrenadeThrowHitFractionThreshold. One definition, two functions: its dynamic initializer 0x142a1ee10 and its atexit
// destructor 0x142b97eb0.
SettingT<GameSettingCollection> fGrenadeThrowHitFractionThreshold("fGrenadeThrowHitFractionThreshold", 0.8f);
}   // namespace ns_init_fGrenadeThrowHitFractionThreshold

// @f4 0x142a1ef60
namespace ns_init_fGunDownCollisionRadiusUp {
// src: PC_PDB_2019 0x142a1ef60: fGunDownCollisionRadiusUp. One definition, two functions: its dynamic initializer 0x142a1ef60 and its atexit
// destructor 0x142b97f70.
SettingT<GameSettingCollection> fGunDownCollisionRadiusUp("fGunDownCollisionRadiusUp", 2.0f);
}   // namespace ns_init_fGunDownCollisionRadiusUp

// @f4 0x142a1f120
namespace ns_init_fGunDownRetryTime {
// src: PC_PDB_2019 0x142a1f120: fGunDownRetryTime. One definition, two functions: its dynamic initializer 0x142a1f120 and its atexit
// destructor 0x142b98070.
SettingT<GameSettingCollection> fGunDownRetryTime("fGunDownRetryTime", 1.0f);
}   // namespace ns_init_fGunDownRetryTime

// @f4 0x142a1f190
namespace ns_init_fGunDownUpdateTimeDown {
// src: PC_PDB_2019 0x142a1f190: fGunDownUpdateTimeDown. One definition, two functions: its dynamic initializer 0x142a1f190 and its atexit
// destructor 0x142b980b0.
SettingT<GameSettingCollection> fGunDownUpdateTimeDown("fGunDownUpdateTimeDown", 1.5f);
}   // namespace ns_init_fGunDownUpdateTimeDown

// @f4 0x142a1f200
namespace ns_init_fGunDownUpdateTimeUp {
// src: PC_PDB_2019 0x142a1f200: fGunDownUpdateTimeUp. One definition, two functions: its dynamic initializer 0x142a1f200 and its atexit
// destructor 0x142b980f0.
SettingT<GameSettingCollection> fGunDownUpdateTimeUp("fGunDownUpdateTimeUp", 0.1f);
}   // namespace ns_init_fGunDownUpdateTimeUp

// @f4 0x142a1f270
namespace ns_init_fGunParticleCameraDistance {
// src: PC_PDB_2019 0x142a1f270: fGunParticleCameraDistance. One definition, two functions: its dynamic initializer 0x142a1f270 and its atexit
// destructor 0x142b98130.
SettingT<GameSettingCollection> fGunParticleCameraDistance("fGunParticleCameraDistance", 1024.0f);
}   // namespace ns_init_fGunParticleCameraDistance

// @f4 0x142a1f2e0
namespace ns_init_fGunPlayerRelaxedWaitTime {
// src: PC_PDB_2019 0x142a1f2e0: fGunPlayerRelaxedWaitTime. One definition, two functions: its dynamic initializer 0x142a1f2e0 and its atexit
// destructor 0x142b98170.
SettingT<GameSettingCollection> fGunPlayerRelaxedWaitTime("fGunPlayerRelaxedWaitTime", 6.0f);
}   // namespace ns_init_fGunPlayerRelaxedWaitTime

// @f4 0x142a1f350
namespace ns_init_fGunReferenceSkill {
// src: PC_PDB_2019 0x142a1f350: fGunReferenceSkill. One definition, two functions: its dynamic initializer 0x142a1f350 and its atexit
// destructor 0x142b981b0.
SettingT<GameSettingCollection> fGunReferenceSkill("fGunReferenceSkill", 0.0f);
}   // namespace ns_init_fGunReferenceSkill

// @f4 0x142a1f3c0
namespace ns_init_fGunRelaxedWaitTime {
// src: PC_PDB_2019 0x142a1f3c0: fGunRelaxedWaitTime. One definition, two functions: its dynamic initializer 0x142a1f3c0 and its atexit
// destructor 0x142b981f0.
SettingT<GameSettingCollection> fGunRelaxedWaitTime("fGunRelaxedWaitTime", 2.5f);
}   // namespace ns_init_fGunRelaxedWaitTime

// @f4 0x142a1f430
namespace ns_init_fGunShellCameraDistance {
// src: PC_PDB_2019 0x142a1f430: fGunShellCameraDistance. One definition, two functions: its dynamic initializer 0x142a1f430 and its atexit
// destructor 0x142b98230.
SettingT<GameSettingCollection> fGunShellCameraDistance("fGunShellCameraDistance", 512.0f);
}   // namespace ns_init_fGunShellCameraDistance

// @f4 0x142a1f4a0
namespace ns_init_fGunShellDirectionRandomize {
// src: PC_PDB_2019 0x142a1f4a0: fGunShellDirectionRandomize. One definition, two functions: its dynamic initializer 0x142a1f4a0 and its atexit
// destructor 0x142b98270.
SettingT<GameSettingCollection> fGunShellDirectionRandomize("fGunShellDirectionRandomize", 0.1f);
}   // namespace ns_init_fGunShellDirectionRandomize

// @f4 0x142a1f510
namespace ns_init_fGunShellEjectSpeed {
// src: PC_PDB_2019 0x142a1f510: fGunShellEjectSpeed. One definition, two functions: its dynamic initializer 0x142a1f510 and its atexit
// destructor 0x142b982b0.
SettingT<GameSettingCollection> fGunShellEjectSpeed("fGunShellEjectSpeed", 100.0f);
}   // namespace ns_init_fGunShellEjectSpeed

// @f4 0x142a1f580
namespace ns_init_fGunShellLifetime {
// src: PC_PDB_2019 0x142a1f580: fGunShellLifetime. One definition, two functions: its dynamic initializer 0x142a1f580 and its atexit
// destructor 0x142b982f0.
SettingT<GameSettingCollection> fGunShellLifetime("fGunShellLifetime", 5.0f);
}   // namespace ns_init_fGunShellLifetime

// @f4 0x142a1f5f0
namespace ns_init_fGunShellRotateRandomize {
// src: PC_PDB_2019 0x142a1f5f0: fGunShellRotateRandomize. One definition, two functions: its dynamic initializer 0x142a1f5f0 and its atexit
// destructor 0x142b98330.
SettingT<GameSettingCollection> fGunShellRotateRandomize("fGunShellRotateRandomize", 0.1f);
}   // namespace ns_init_fGunShellRotateRandomize

// @f4 0x142a1f660
namespace ns_init_fGunShellRotateSpeed {
// src: PC_PDB_2019 0x142a1f660: fGunShellRotateSpeed. One definition, two functions: its dynamic initializer 0x142a1f660 and its atexit
// destructor 0x142b98370.
SettingT<GameSettingCollection> fGunShellRotateSpeed("fGunShellRotateSpeed", 300.0f);
}   // namespace ns_init_fGunShellRotateSpeed

// @f4 0x142a1f6d0
namespace ns_init_fHandDamageSkillBase {
// src: PC_PDB_2019 0x142a1f6d0: fHandDamageSkillBase. One definition, two functions: its dynamic initializer 0x142a1f6d0 and its atexit
// destructor 0x142b983b0.
SettingT<GameSettingCollection> fHandDamageSkillBase("fHandDamageSkillBase", 0.0f);
}   // namespace ns_init_fHandDamageSkillBase

// @f4 0x142a1f740
namespace ns_init_fHandDamageSkillMult {
// src: PC_PDB_2019 0x142a1f740: fHandDamageSkillMult. One definition, two functions: its dynamic initializer 0x142a1f740 and its atexit
// destructor 0x142b983f0.
SettingT<GameSettingCollection> fHandDamageSkillMult("fHandDamageSkillMult", 1.0f);
}   // namespace ns_init_fHandDamageSkillMult

// @f4 0x142a1f7b0
namespace ns_init_fHandDamageStrengthBase {
// src: PC_PDB_2019 0x142a1f7b0: fHandDamageStrengthBase. One definition, two functions: its dynamic initializer 0x142a1f7b0 and its atexit
// destructor 0x142b98430.
SettingT<GameSettingCollection> fHandDamageStrengthBase("fHandDamageStrengthBase", 0.0f);
}   // namespace ns_init_fHandDamageStrengthBase

// @f4 0x142a1f820
namespace ns_init_fHandDamageStrengthMult {
// src: PC_PDB_2019 0x142a1f820: fHandDamageStrengthMult. One definition, two functions: its dynamic initializer 0x142a1f820 and its atexit
// destructor 0x142b98470.
SettingT<GameSettingCollection> fHandDamageStrengthMult("fHandDamageStrengthMult", 0.75f);
}   // namespace ns_init_fHandDamageStrengthMult

// @f4 0x142a1f890
namespace ns_init_fHandHealthMax {
// src: PC_PDB_2019 0x142a1f890: fHandHealthMax. One definition, two functions: its dynamic initializer 0x142a1f890 and its atexit
// destructor 0x142b984b0.
SettingT<GameSettingCollection> fHandHealthMax("fHandHealthMax", 20.0f);
}   // namespace ns_init_fHandHealthMax

// @f4 0x142a1f900
namespace ns_init_fHandHealthMin {
// src: PC_PDB_2019 0x142a1f900: fHandHealthMin. One definition, two functions: its dynamic initializer 0x142a1f900 and its atexit
// destructor 0x142b984f0.
SettingT<GameSettingCollection> fHandHealthMin("fHandHealthMin", 1.0f);
}   // namespace ns_init_fHandHealthMin

// @f4 0x142a1f970
namespace ns_init_fHandReachDefault {
// src: PC_PDB_2019 0x142a1f970: fHandReachDefault. One definition, two functions: its dynamic initializer 0x142a1f970 and its atexit
// destructor 0x142b98530.
SettingT<GameSettingCollection> fHandReachDefault("fHandReachDefault", 64.0f);
}   // namespace ns_init_fHandReachDefault

// @f4 0x142a1f9e0
namespace ns_init_fHitReactionTimer {
// src: PC_PDB_2019 0x142a1f9e0: fHitReactionTimer. One definition, two functions: its dynamic initializer 0x142a1f9e0 and its atexit
// destructor 0x142b98570.
SettingT<GameSettingCollection> fHitReactionTimer("fHitReactionTimer", 0.2f);
}   // namespace ns_init_fHitReactionTimer

// @f4 0x142a1fa50
namespace ns_init_fHomingTargetExpireSec {
// src: PC_PDB_2019 0x142a1fa50: fHomingTargetExpireSec. One definition, two functions: its dynamic initializer 0x142a1fa50 and its atexit
// destructor 0x142b985b0.
SettingT<GameSettingCollection> fHomingTargetExpireSec("fHomingTargetExpireSec", 5.0f);
}   // namespace ns_init_fHomingTargetExpireSec

// @f4 0x142a1fac0
namespace ns_init_fIronSightsDOFMaxDist {
// src: PC_PDB_2019 0x142a1fac0: fIronSightsDOFMaxDist. One definition, two functions: its dynamic initializer 0x142a1fac0 and its atexit
// destructor 0x142b985f0.
SettingT<GameSettingCollection> fIronSightsDOFMaxDist("fIronSightsDOFMaxDist", 4000.0f);
}   // namespace ns_init_fIronSightsDOFMaxDist

// @f4 0x142a1fb30
namespace ns_init_fIronSightsDOFMinMult {
// src: PC_PDB_2019 0x142a1fb30: fIronSightsDOFMinMult. One definition, two functions: its dynamic initializer 0x142a1fb30 and its atexit
// destructor 0x142b98630.
SettingT<GameSettingCollection> fIronSightsDOFMinMult("fIronSightsDOFMinMult", 0.125f);
}   // namespace ns_init_fIronSightsDOFMinMult

// @f4 0x142a1fba0
namespace ns_init_fIronSightsDOFRange {
// src: PC_PDB_2019 0x142a1fba0: fIronSightsDOFRange. One definition, two functions: its dynamic initializer 0x142a1fba0 and its atexit
// destructor 0x142b98670.
SettingT<GameSettingCollection> fIronSightsDOFRange("fIronSightsDOFRange", 1200.0f);
}   // namespace ns_init_fIronSightsDOFRange

// @f4 0x142a1fc10
namespace ns_init_fIronSightsDOFRateOfChange {
// src: PC_PDB_2019 0x142a1fc10: fIronSightsDOFRateOfChange. One definition, two functions: its dynamic initializer 0x142a1fc10 and its atexit
// destructor 0x142b986b0.
SettingT<GameSettingCollection> fIronSightsDOFRateOfChange("fIronSightsDOFRateOfChange", 7000.0f);
}   // namespace ns_init_fIronSightsDOFRateOfChange

// @f4 0x142a1fc80
namespace ns_init_fIronSightsDOFStrength {
// src: PC_PDB_2019 0x142a1fc80: fIronSightsDOFStrength. One definition, two functions: its dynamic initializer 0x142a1fc80 and its atexit
// destructor 0x142b986f0.
SettingT<GameSettingCollection> fIronSightsDOFStrength("fIronSightsDOFStrength", 0.5f);
}   // namespace ns_init_fIronSightsDOFStrength

// @f4 0x142a1fcf0
namespace ns_init_fIronSightsGunMotionBlur {
// src: PC_PDB_2019 0x142a1fcf0: fIronSightsGunMotionBlur. One definition, two functions: its dynamic initializer 0x142a1fcf0 and its atexit
// destructor 0x142b98730.
SettingT<GameSettingCollection> fIronSightsGunMotionBlur("fIronSightsGunMotionBlur", 0.1f);
}   // namespace ns_init_fIronSightsGunMotionBlur

// @f4 0x142a1fd60
namespace ns_init_fIronSightsMotionBlur {
// src: PC_PDB_2019 0x142a1fd60: fIronSightsMotionBlur. One definition, two functions: its dynamic initializer 0x142a1fd60 and its atexit
// destructor 0x142b98770.
SettingT<GameSettingCollection> fIronSightsMotionBlur("fIronSightsMotionBlur", 0.15f);
}   // namespace ns_init_fIronSightsMotionBlur

// @f4 0x142a1fdd0
namespace ns_init_fKillCamBaseOdds {
// src: PC_PDB_2019 0x142a1fdd0: fKillCamBaseOdds. One definition, two functions: its dynamic initializer 0x142a1fdd0 and its atexit
// destructor 0x142b987b0.
SettingT<GameSettingCollection> fKillCamBaseOdds("fKillCamBaseOdds", 0.1f);
}   // namespace ns_init_fKillCamBaseOdds

// @f4 0x142a1fe40
namespace ns_init_fKillCamLevelBias {
// src: PC_PDB_2019 0x142a1fe40: fKillCamLevelBias. One definition, two functions: its dynamic initializer 0x142a1fe40 and its atexit
// destructor 0x142b987f0.
SettingT<GameSettingCollection> fKillCamLevelBias("fKillCamLevelBias", 0.01f);
}   // namespace ns_init_fKillCamLevelBias

// @f4 0x142a1feb0
namespace ns_init_fKillCamLevelFactor {
// src: PC_PDB_2019 0x142a1feb0: fKillCamLevelFactor. One definition, two functions: its dynamic initializer 0x142a1feb0 and its atexit
// destructor 0x142b98830.
SettingT<GameSettingCollection> fKillCamLevelFactor("fKillCamLevelFactor", 0.5f);
}   // namespace ns_init_fKillCamLevelFactor

// @f4 0x142a1ff20
namespace ns_init_fKillCamLevelMaxBias {
// src: PC_PDB_2019 0x142a1ff20: fKillCamLevelMaxBias. One definition, two functions: its dynamic initializer 0x142a1ff20 and its atexit
// destructor 0x142b98870.
SettingT<GameSettingCollection> fKillCamLevelMaxBias("fKillCamLevelMaxBias", 0.1f);
}   // namespace ns_init_fKillCamLevelMaxBias

// @f4 0x142a1ff90
namespace ns_init_fKillMoveMaxDuration {
// src: PC_PDB_2019 0x142a1ff90: fKillMoveMaxDuration. One definition, two functions: its dynamic initializer 0x142a1ff90 and its atexit
// destructor 0x142b988b0.
SettingT<GameSettingCollection> fKillMoveMaxDuration("fKillMoveMaxDuration", 10.0f);
}   // namespace ns_init_fKillMoveMaxDuration

// @f4 0x142a20000
namespace ns_init_fKnockbackAgilBase {
// src: PC_PDB_2019 0x142a20000: fKnockbackAgilBase. One definition, two functions: its dynamic initializer 0x142a20000 and its atexit
// destructor 0x142b988f0.
SettingT<GameSettingCollection> fKnockbackAgilBase("fKnockbackAgilBase", 1.0f);
}   // namespace ns_init_fKnockbackAgilBase

// @f4 0x142a20070
namespace ns_init_fKnockbackAgilMult {
// src: PC_PDB_2019 0x142a20070: fKnockbackAgilMult. One definition, two functions: its dynamic initializer 0x142a20070 and its atexit
// destructor 0x142b98930.
SettingT<GameSettingCollection> fKnockbackAgilMult("fKnockbackAgilMult", -0.008f);
}   // namespace ns_init_fKnockbackAgilMult

// @f4 0x142a200e0
namespace ns_init_fKnockbackDamageBase {
// src: PC_PDB_2019 0x142a200e0: fKnockbackDamageBase. One definition, two functions: its dynamic initializer 0x142a200e0 and its atexit
// destructor 0x142b98970.
SettingT<GameSettingCollection> fKnockbackDamageBase("fKnockbackDamageBase", 50.0f);
}   // namespace ns_init_fKnockbackDamageBase

// @f4 0x142a20150
namespace ns_init_fKnockbackDamageMult {
// src: PC_PDB_2019 0x142a20150: fKnockbackDamageMult. One definition, two functions: its dynamic initializer 0x142a20150 and its atexit
// destructor 0x142b989b0.
SettingT<GameSettingCollection> fKnockbackDamageMult("fKnockbackDamageMult", 10.0f);
}   // namespace ns_init_fKnockbackDamageMult

// @f4 0x142a201c0
namespace ns_init_fKnockbackForceMax {
// src: PC_PDB_2019 0x142a201c0: fKnockbackForceMax. One definition, two functions: its dynamic initializer 0x142a201c0 and its atexit
// destructor 0x142b989f0.
SettingT<GameSettingCollection> fKnockbackForceMax("fKnockbackForceMax", 512.0f);
}   // namespace ns_init_fKnockbackForceMax

// @f4 0x142a202a0
namespace ns_init_fKnockdownAgilBase {
// src: PC_PDB_2019 0x142a202a0: fKnockdownAgilBase. One definition, two functions: its dynamic initializer 0x142a202a0 and its atexit
// destructor 0x142b98a70.
SettingT<GameSettingCollection> fKnockdownAgilBase("fKnockdownAgilBase", 0.0f);
}   // namespace ns_init_fKnockdownAgilBase

// @f4 0x142a20310
namespace ns_init_fKnockdownAgilMult {
// src: PC_PDB_2019 0x142a20310: fKnockdownAgilMult. One definition, two functions: its dynamic initializer 0x142a20310 and its atexit
// destructor 0x142b98ab0.
SettingT<GameSettingCollection> fKnockdownAgilMult("fKnockdownAgilMult", 1.0f);
}   // namespace ns_init_fKnockdownAgilMult

// @f4 0x142a20380
namespace ns_init_fKnockdownBaseHealthThreshold {
// src: PC_PDB_2019 0x142a20380: fKnockdownBaseHealthThreshold. One definition, two functions: its dynamic initializer 0x142a20380 and its atexit
// destructor 0x142b98af0.
SettingT<GameSettingCollection> fKnockdownBaseHealthThreshold("fKnockdownBaseHealthThreshold", 75.0f);
}   // namespace ns_init_fKnockdownBaseHealthThreshold

// @f4 0x142a203f0
namespace ns_init_fKnockdownChance {
// src: PC_PDB_2019 0x142a203f0: fKnockdownChance. One definition, two functions: its dynamic initializer 0x142a203f0 and its atexit
// destructor 0x142b98b30.
SettingT<GameSettingCollection> fKnockdownChance("fKnockdownChance", 0.25f);
}   // namespace ns_init_fKnockdownChance

// @f4 0x142a20460
namespace ns_init_fKnockdownCurrentHealthThreshold {
// src: PC_PDB_2019 0x142a20460: fKnockdownCurrentHealthThreshold. One definition, two functions: its dynamic initializer 0x142a20460 and its atexit
// destructor 0x142b98b70.
SettingT<GameSettingCollection> fKnockdownCurrentHealthThreshold("fKnockdownCurrentHealthThreshold", 25.0f);
}   // namespace ns_init_fKnockdownCurrentHealthThreshold

// @f4 0x142a204d0
namespace ns_init_fKnockdownDamageBase {
// src: PC_PDB_2019 0x142a204d0: fKnockdownDamageBase. One definition, two functions: its dynamic initializer 0x142a204d0 and its atexit
// destructor 0x142b98bb0.
SettingT<GameSettingCollection> fKnockdownDamageBase("fKnockdownDamageBase", 0.0f);
}   // namespace ns_init_fKnockdownDamageBase

// @f4 0x142a20540
namespace ns_init_fKnockdownDamageMult {
// src: PC_PDB_2019 0x142a20540: fKnockdownDamageMult. One definition, two functions: its dynamic initializer 0x142a20540 and its atexit
// destructor 0x142b98bf0.
SettingT<GameSettingCollection> fKnockdownDamageMult("fKnockdownDamageMult", 0.3f);
}   // namespace ns_init_fKnockdownDamageMult

// @f4 0x142a205b0
namespace ns_init_fLargeProjectilePickBufferSize {
// src: PC_PDB_2019 0x142a205b0: fLargeProjectilePickBufferSize. One definition, two functions: its dynamic initializer 0x142a205b0 and its atexit
// destructor 0x142b98c30.
SettingT<GameSettingCollection> fLargeProjectilePickBufferSize("fLargeProjectilePickBufferSize", 4.0f);
}   // namespace ns_init_fLargeProjectilePickBufferSize

// @f4 0x142a20620
namespace ns_init_fLargeProjectileSize {
// src: PC_PDB_2019 0x142a20620: fLargeProjectileSize. One definition, two functions: its dynamic initializer 0x142a20620 and its atexit
// destructor 0x142b98c70.
SettingT<GameSettingCollection> fLargeProjectileSize("fLargeProjectileSize", 5.0f);
}   // namespace ns_init_fLargeProjectileSize

// @f4 0x142a20690
namespace ns_init_fLimbArmorBase {
// src: PC_PDB_2019 0x142a20690: fLimbArmorBase. One definition, two functions: its dynamic initializer 0x142a20690 and its atexit
// destructor 0x142b98cb0.
SettingT<GameSettingCollection> fLimbArmorBase("fLimbArmorBase", 0.0f);
}   // namespace ns_init_fLimbArmorBase

// @f4 0x142a20700
namespace ns_init_fLimbArmorDmgReductionExp {
// src: PC_PDB_2019 0x142a20700: fLimbArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a20700 and its atexit
// destructor 0x142b98cf0.
SettingT<GameSettingCollection> fLimbArmorDmgReductionExp("fLimbArmorDmgReductionExp", 0.5f);
}   // namespace ns_init_fLimbArmorDmgReductionExp

// @f4 0x142a20770
namespace ns_init_fLimbArmorFactor {
// src: PC_PDB_2019 0x142a20770: fLimbArmorFactor. One definition, two functions: its dynamic initializer 0x142a20770 and its atexit
// destructor 0x142b98d30.
SettingT<GameSettingCollection> fLimbArmorFactor("fLimbArmorFactor", 1.0f);
}   // namespace ns_init_fLimbArmorFactor

// @f4 0x142a207e0
namespace ns_init_fLimbDamageBase {
// src: PC_PDB_2019 0x142a207e0: fLimbDamageBase. One definition, two functions: its dynamic initializer 0x142a207e0 and its atexit
// destructor 0x142b98d70.
SettingT<GameSettingCollection> fLimbDamageBase("fLimbDamageBase", 0.0f);
}   // namespace ns_init_fLimbDamageBase

// @f4 0x142a20850
namespace ns_init_fLimbDamageFactor {
// src: PC_PDB_2019 0x142a20850: fLimbDamageFactor. One definition, two functions: its dynamic initializer 0x142a20850 and its atexit
// destructor 0x142b98db0.
SettingT<GameSettingCollection> fLimbDamageFactor("fLimbDamageFactor", 0.25f);
}   // namespace ns_init_fLimbDamageFactor

// @f4 0x142a208c0
namespace ns_init_fLimbMaxDamageReduction {
// src: PC_PDB_2019 0x142a208c0: fLimbMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a208c0 and its atexit
// destructor 0x142b98df0.
SettingT<GameSettingCollection> fLimbMaxDamageReduction("fLimbMaxDamageReduction", 0.85f);
}   // namespace ns_init_fLimbMaxDamageReduction

// @f4 0x142a20930
namespace ns_init_fLimbMinDamageReduction {
// src: PC_PDB_2019 0x142a20930: fLimbMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a20930 and its atexit
// destructor 0x142b98e30.
SettingT<GameSettingCollection> fLimbMinDamageReduction("fLimbMinDamageReduction", 0.01f);
}   // namespace ns_init_fLimbMinDamageReduction

// @f4 0x142a209e0
namespace ns_init_fMeleeMovementRestrictionsUpdateTime {
// src: PC_PDB_2019 0x142a209e0: fMeleeMovementRestrictionsUpdateTime. One definition, two functions: its dynamic initializer 0x142a209e0 and its atexit
// destructor 0x142b98e70.
SettingT<GameSettingCollection> fMeleeMovementRestrictionsUpdateTime("fMeleeMovementRestrictionsUpdateTime", 1.0f);
}   // namespace ns_init_fMeleeMovementRestrictionsUpdateTime

// @f4 0x142a20a50
namespace ns_init_fMeleeSweepViewAngleMult {
// src: PC_PDB_2019 0x142a20a50: fMeleeSweepViewAngleMult. One definition, two functions: its dynamic initializer 0x142a20a50 and its atexit
// destructor 0x142b98eb0.
SettingT<GameSettingCollection> fMeleeSweepViewAngleMult("fMeleeSweepViewAngleMult", 2.0f);
}   // namespace ns_init_fMeleeSweepViewAngleMult

// @f4 0x142a20ac0
namespace ns_init_fMineAgeMax {
// src: PC_PDB_2019 0x142a20ac0: fMineAgeMax. One definition, two functions: its dynamic initializer 0x142a20ac0 and its atexit
// destructor 0x142b98ef0.
SettingT<GameSettingCollection> fMineAgeMax("fMineAgeMax", 0.0f);
}   // namespace ns_init_fMineAgeMax

// @f4 0x142a20b30
namespace ns_init_fMineAngularDamping {
// src: PC_PDB_2019 0x142a20b30: fMineAngularDamping. One definition, two functions: its dynamic initializer 0x142a20b30 and its atexit
// destructor 0x142b98f30.
SettingT<GameSettingCollection> fMineAngularDamping("fMineAngularDamping", 10.0f);
}   // namespace ns_init_fMineAngularDamping

// @f4 0x142a20ba0
namespace ns_init_fMineExteriorRadiusMult {
// src: PC_PDB_2019 0x142a20ba0: fMineExteriorRadiusMult. One definition, two functions: its dynamic initializer 0x142a20ba0 and its atexit
// destructor 0x142b98f70.
SettingT<GameSettingCollection> fMineExteriorRadiusMult("fMineExteriorRadiusMult", 1.0f);
}   // namespace ns_init_fMineExteriorRadiusMult

// @f4 0x142a20c10
namespace ns_init_fMineLinearDamping {
// src: PC_PDB_2019 0x142a20c10: fMineLinearDamping. One definition, two functions: its dynamic initializer 0x142a20c10 and its atexit
// destructor 0x142b98fb0.
SettingT<GameSettingCollection> fMineLinearDamping("fMineLinearDamping", 0.75f);
}   // namespace ns_init_fMineLinearDamping

// @f4 0x142a20c80
namespace ns_init_fMinesBlinkFast {
// src: PC_PDB_2019 0x142a20c80: fMinesBlinkFast. One definition, two functions: its dynamic initializer 0x142a20c80 and its atexit
// destructor 0x142b98ff0.
SettingT<GameSettingCollection> fMinesBlinkFast("fMinesBlinkFast", 0.1f);
}   // namespace ns_init_fMinesBlinkFast

// @f4 0x142a20cf0
namespace ns_init_fMinesBlinkMax {
// src: PC_PDB_2019 0x142a20cf0: fMinesBlinkMax. One definition, two functions: its dynamic initializer 0x142a20cf0 and its atexit
// destructor 0x142b99030.
SettingT<GameSettingCollection> fMinesBlinkMax("fMinesBlinkMax", 2.0f);
}   // namespace ns_init_fMinesBlinkMax

// @f4 0x142a20d60
namespace ns_init_fMinesBlinkSlow {
// src: PC_PDB_2019 0x142a20d60: fMinesBlinkSlow. One definition, two functions: its dynamic initializer 0x142a20d60 and its atexit
// destructor 0x142b99070.
SettingT<GameSettingCollection> fMinesBlinkSlow("fMinesBlinkSlow", 0.25f);
}   // namespace ns_init_fMinesBlinkSlow

// @f4 0x142a20e40
namespace ns_init_fMissileIgnoreNearCollisionDist {
// src: PC_PDB_2019 0x142a20e40: fMissileIgnoreNearCollisionDist. One definition, two functions: its dynamic initializer 0x142a20e40 and its atexit
// destructor 0x142b990f0.
SettingT<GameSettingCollection> fMissileIgnoreNearCollisionDist("fMissileIgnoreNearCollisionDist", 300.0f);
}   // namespace ns_init_fMissileIgnoreNearCollisionDist

// @f4 0x142a20eb0
namespace ns_init_fMissileSeekStrength {
// src: PC_PDB_2019 0x142a20eb0: fMissileSeekStrength. One definition, two functions: its dynamic initializer 0x142a20eb0 and its atexit
// destructor 0x142b99130.
SettingT<GameSettingCollection> fMissileSeekStrength("fMissileSeekStrength", 0.00084f);
}   // namespace ns_init_fMissileSeekStrength

// @f4 0x142a20f20
namespace ns_init_fMotionBlur {
// src: PC_PDB_2019 0x142a20f20: fMotionBlur. One definition, two functions: its dynamic initializer 0x142a20f20 and its atexit
// destructor 0x142b99170.
SettingT<GameSettingCollection> fMotionBlur("fMotionBlur", 0.0f);
}   // namespace ns_init_fMotionBlur

// @f4 0x142a20f90
namespace ns_init_fMovementNearTargetAvoidCost {
// src: PC_PDB_2019 0x142a20f90: fMovementNearTargetAvoidCost. One definition, two functions: its dynamic initializer 0x142a20f90 and its atexit
// destructor 0x142b991b0.
SettingT<GameSettingCollection> fMovementNearTargetAvoidCost("fMovementNearTargetAvoidCost", 25.0f);
}   // namespace ns_init_fMovementNearTargetAvoidCost

// @f4 0x142a21000
namespace ns_init_fMovementNearTargetAvoidRadius {
// src: PC_PDB_2019 0x142a21000: fMovementNearTargetAvoidRadius. One definition, two functions: its dynamic initializer 0x142a21000 and its atexit
// destructor 0x142b991f0.
SettingT<GameSettingCollection> fMovementNearTargetAvoidRadius("fMovementNearTargetAvoidRadius", 64.0f);
}   // namespace ns_init_fMovementNearTargetAvoidRadius

// @f4 0x142a21070
namespace ns_init_fMovementTargetAvoidCost {
// src: PC_PDB_2019 0x142a21070: fMovementTargetAvoidCost. One definition, two functions: its dynamic initializer 0x142a21070 and its atexit
// destructor 0x142b99230.
SettingT<GameSettingCollection> fMovementTargetAvoidCost("fMovementTargetAvoidCost", 25.0f);
}   // namespace ns_init_fMovementTargetAvoidCost

// @f4 0x142a210e0
namespace ns_init_fMovementTargetAvoidRadius {
// src: PC_PDB_2019 0x142a210e0: fMovementTargetAvoidRadius. One definition, two functions: its dynamic initializer 0x142a210e0 and its atexit
// destructor 0x142b99270.
SettingT<GameSettingCollection> fMovementTargetAvoidRadius("fMovementTargetAvoidRadius", 512.0f);
}   // namespace ns_init_fMovementTargetAvoidRadius

// @f4 0x142a21150
namespace ns_init_fMovementTargetAvoidRadiusMult {
// src: PC_PDB_2019 0x142a21150: fMovementTargetAvoidRadiusMult. One definition, two functions: its dynamic initializer 0x142a21150 and its atexit
// destructor 0x142b992b0.
SettingT<GameSettingCollection> fMovementTargetAvoidRadiusMult("fMovementTargetAvoidRadiusMult", 1.25f);
}   // namespace ns_init_fMovementTargetAvoidRadiusMult

// @f4 0x142a211c0
namespace ns_init_fObjectMotionBlur {
// src: PC_PDB_2019 0x142a211c0: fObjectMotionBlur. One definition, two functions: its dynamic initializer 0x142a211c0 and its atexit
// destructor 0x142b992f0.
SettingT<GameSettingCollection> fObjectMotionBlur("fObjectMotionBlur", 100.0f);
}   // namespace ns_init_fObjectMotionBlur

// @f4 0x142a21230
namespace ns_init_fPerkGrenadeTrajectoryAimDistance {
// src: PC_PDB_2019 0x142a21230: fPerkGrenadeTrajectoryAimDistance. One definition, two functions: its dynamic initializer 0x142a21230 and its atexit
// destructor 0x142b99330.
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryAimDistance("fPerkGrenadeTrajectoryAimDistance", 8192.0f);
}   // namespace ns_init_fPerkGrenadeTrajectoryAimDistance

// @f4 0x142a21380
namespace ns_init_fPerkGrenadeTrajectorySplineThickness {
// src: PC_PDB_2019 0x142a21380: fPerkGrenadeTrajectorySplineThickness. One definition, two functions: its dynamic initializer 0x142a21380 and its atexit
// destructor 0x142b993f0.
SettingT<GameSettingCollection> fPerkGrenadeTrajectorySplineThickness("fPerkGrenadeTrajectorySplineThickness", 2.0f);
}   // namespace ns_init_fPerkGrenadeTrajectorySplineThickness

// @f4 0x142a213f0
namespace ns_init_fPerkGrenadeTrajectoryStartHeightOffset {
// src: PC_PDB_2019 0x142a213f0: fPerkGrenadeTrajectoryStartHeightOffset. One definition, two functions: its dynamic initializer 0x142a213f0 and its atexit
// destructor 0x142b99430.
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartHeightOffset("fPerkGrenadeTrajectoryStartHeightOffset", -65536.0f);
}   // namespace ns_init_fPerkGrenadeTrajectoryStartHeightOffset

// @f4 0x142a21460
namespace ns_init_fPerkGrenadeTrajectoryStartOffsetX {
// src: PC_PDB_2019 0x142a21460: fPerkGrenadeTrajectoryStartOffsetX. One definition, two functions: its dynamic initializer 0x142a21460 and its atexit
// destructor 0x142b99470.
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartOffsetX("fPerkGrenadeTrajectoryStartOffsetX", -44.0f);
}   // namespace ns_init_fPerkGrenadeTrajectoryStartOffsetX

// @f4 0x142a214d0
namespace ns_init_fPerkGrenadeTrajectoryStartOffsetY {
// src: PC_PDB_2019 0x142a214d0: fPerkGrenadeTrajectoryStartOffsetY. One definition, two functions: its dynamic initializer 0x142a214d0 and its atexit
// destructor 0x142b994b0.
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartOffsetY("fPerkGrenadeTrajectoryStartOffsetY", 12.0f);
}   // namespace ns_init_fPerkGrenadeTrajectoryStartOffsetY

// @f4 0x142a21540
namespace ns_init_fPerkGrenadeTrajectoryStartOffsetZ {
// src: PC_PDB_2019 0x142a21540: fPerkGrenadeTrajectoryStartOffsetZ. One definition, two functions: its dynamic initializer 0x142a21540 and its atexit
// destructor 0x142b994f0.
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartOffsetZ("fPerkGrenadeTrajectoryStartOffsetZ", -16.0f);
}   // namespace ns_init_fPerkGrenadeTrajectoryStartOffsetZ

// @f4 0x142a215b0
namespace ns_init_fPerkGrenadeTrajectoryStartTangentEndLength {
// src: PC_PDB_2019 0x142a215b0: fPerkGrenadeTrajectoryStartTangentEndLength. One definition, two functions: its dynamic initializer 0x142a215b0 and its atexit
// destructor 0x142b99530.
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartTangentEndLength("fPerkGrenadeTrajectoryStartTangentEndLength", 50.0f);
}   // namespace ns_init_fPerkGrenadeTrajectoryStartTangentEndLength

// @f4 0x142a21620
namespace ns_init_fPerkGrenadeTrajectoryStartTangentStartLength {
// src: PC_PDB_2019 0x142a21620: fPerkGrenadeTrajectoryStartTangentStartLength. One definition, two functions: its dynamic initializer 0x142a21620 and its atexit
// destructor 0x142b99570.
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartTangentStartLength("fPerkGrenadeTrajectoryStartTangentStartLength", 30.0f);
}   // namespace ns_init_fPerkGrenadeTrajectoryStartTangentStartLength

// @f4 0x142a21770
namespace ns_init_fPhysicalArmorDmgReductionExp {
// src: PC_PDB_2019 0x142a21770: fPhysicalArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a21770 and its atexit
// destructor 0x142b99630.
SettingT<GameSettingCollection> fPhysicalArmorDmgReductionExp("fPhysicalArmorDmgReductionExp", 0.5f);
}   // namespace ns_init_fPhysicalArmorDmgReductionExp

// @f4 0x142a217e0
namespace ns_init_fPhysicalArmorFactor {
// src: PC_PDB_2019 0x142a217e0: fPhysicalArmorFactor. One definition, two functions: its dynamic initializer 0x142a217e0 and its atexit
// destructor 0x142b99670.
SettingT<GameSettingCollection> fPhysicalArmorFactor("fPhysicalArmorFactor", 1.0f);
}   // namespace ns_init_fPhysicalArmorFactor

// @f4 0x142a21850
namespace ns_init_fPhysicalDamageBase {
// src: PC_PDB_2019 0x142a21850: fPhysicalDamageBase. One definition, two functions: its dynamic initializer 0x142a21850 and its atexit
// destructor 0x142b996b0.
SettingT<GameSettingCollection> fPhysicalDamageBase("fPhysicalDamageBase", 0.0f);
}   // namespace ns_init_fPhysicalDamageBase

// @f4 0x142a218c0
namespace ns_init_fPhysicalDamageFactor {
// src: PC_PDB_2019 0x142a218c0: fPhysicalDamageFactor. One definition, two functions: its dynamic initializer 0x142a218c0 and its atexit
// destructor 0x142b996f0.
SettingT<GameSettingCollection> fPhysicalDamageFactor("fPhysicalDamageFactor", 1.0f);
}   // namespace ns_init_fPhysicalDamageFactor

// @f4 0x142a21930
namespace ns_init_fPhysicalMaxDamageReduction {
// src: PC_PDB_2019 0x142a21930: fPhysicalMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a21930 and its atexit
// destructor 0x142b99730.
SettingT<GameSettingCollection> fPhysicalMaxDamageReduction("fPhysicalMaxDamageReduction", 0.85f);
}   // namespace ns_init_fPhysicalMaxDamageReduction

// @f4 0x142a219a0
namespace ns_init_fPhysicalMinDamageReduction {
// src: PC_PDB_2019 0x142a219a0: fPhysicalMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a219a0 and its atexit
// destructor 0x142b99770.
SettingT<GameSettingCollection> fPhysicalMinDamageReduction("fPhysicalMinDamageReduction", 0.01f);
}   // namespace ns_init_fPhysicalMinDamageReduction

// @f4 0x142a21a10
namespace ns_init_fPhysicsDamage1Damage {
// src: PC_PDB_2019 0x142a21a10: fPhysicsDamage1Damage. One definition, two functions: its dynamic initializer 0x142a21a10 and its atexit
// destructor 0x142b997b0.
SettingT<GameSettingCollection> fPhysicsDamage1Damage("fPhysicsDamage1Damage", 1.0f);
}   // namespace ns_init_fPhysicsDamage1Damage

// @f4 0x142a21a80
namespace ns_init_fPhysicsDamage1Mass {
// src: PC_PDB_2019 0x142a21a80: fPhysicsDamage1Mass. One definition, two functions: its dynamic initializer 0x142a21a80 and its atexit
// destructor 0x142b997f0.
SettingT<GameSettingCollection> fPhysicsDamage1Mass("fPhysicsDamage1Mass", 10.0f);
}   // namespace ns_init_fPhysicsDamage1Mass

// @f4 0x142a21af0
namespace ns_init_fPhysicsDamage2Damage {
// src: PC_PDB_2019 0x142a21af0: fPhysicsDamage2Damage. One definition, two functions: its dynamic initializer 0x142a21af0 and its atexit
// destructor 0x142b99830.
SettingT<GameSettingCollection> fPhysicsDamage2Damage("fPhysicsDamage2Damage", 5.0f);
}   // namespace ns_init_fPhysicsDamage2Damage

// @f4 0x142a21b60
namespace ns_init_fPhysicsDamage2Mass {
// src: PC_PDB_2019 0x142a21b60: fPhysicsDamage2Mass. One definition, two functions: its dynamic initializer 0x142a21b60 and its atexit
// destructor 0x142b99870.
SettingT<GameSettingCollection> fPhysicsDamage2Mass("fPhysicsDamage2Mass", 50.0f);
}   // namespace ns_init_fPhysicsDamage2Mass

// @f4 0x142a21bd0
namespace ns_init_fPhysicsDamage3Damage {
// src: PC_PDB_2019 0x142a21bd0: fPhysicsDamage3Damage. One definition, two functions: its dynamic initializer 0x142a21bd0 and its atexit
// destructor 0x142b998b0.
SettingT<GameSettingCollection> fPhysicsDamage3Damage("fPhysicsDamage3Damage", 10.0f);
}   // namespace ns_init_fPhysicsDamage3Damage

// @f4 0x142a21c40
namespace ns_init_fPhysicsDamage3Mass {
// src: PC_PDB_2019 0x142a21c40: fPhysicsDamage3Mass. One definition, two functions: its dynamic initializer 0x142a21c40 and its atexit
// destructor 0x142b998f0.
SettingT<GameSettingCollection> fPhysicsDamage3Mass("fPhysicsDamage3Mass", 100.0f);
}   // namespace ns_init_fPhysicsDamage3Mass

// @f4 0x142a21cb0
namespace ns_init_fPhysicsDamageSpeedBase {
// src: PC_PDB_2019 0x142a21cb0: fPhysicsDamageSpeedBase. One definition, two functions: its dynamic initializer 0x142a21cb0 and its atexit
// destructor 0x142b99930.
SettingT<GameSettingCollection> fPhysicsDamageSpeedBase("fPhysicsDamageSpeedBase", 1.0f);
}   // namespace ns_init_fPhysicsDamageSpeedBase

// @f4 0x142a21d20
namespace ns_init_fPhysicsDamageSpeedMin {
// src: PC_PDB_2019 0x142a21d20: fPhysicsDamageSpeedMin. One definition, two functions: its dynamic initializer 0x142a21d20 and its atexit
// destructor 0x142b99970.
SettingT<GameSettingCollection> fPhysicsDamageSpeedMin("fPhysicsDamageSpeedMin", 500.0f);
}   // namespace ns_init_fPhysicsDamageSpeedMin

// @f4 0x142a21d90
namespace ns_init_fPhysicsDamageSpeedMult {
// src: PC_PDB_2019 0x142a21d90: fPhysicsDamageSpeedMult. One definition, two functions: its dynamic initializer 0x142a21d90 and its atexit
// destructor 0x142b999b0.
SettingT<GameSettingCollection> fPhysicsDamageSpeedMult("fPhysicsDamageSpeedMult", 0.0001f);
}   // namespace ns_init_fPhysicsDamageSpeedMult

// @f4 0x142a21e00
namespace ns_init_fPickupItemDistanceFudge {
// src: PC_PDB_2019 0x142a21e00: fPickupItemDistanceFudge. One definition, two functions: its dynamic initializer 0x142a21e00 and its atexit
// destructor 0x142b999f0.
SettingT<GameSettingCollection> fPickupItemDistanceFudge("fPickupItemDistanceFudge", 32.0f);
}   // namespace ns_init_fPickupItemDistanceFudge

// @f4 0x142a21e70
namespace ns_init_fPickupWeaponDisarmedDistanceMult {
// src: PC_PDB_2019 0x142a21e70: fPickupWeaponDisarmedDistanceMult. One definition, two functions: its dynamic initializer 0x142a21e70 and its atexit
// destructor 0x142b99a30.
SettingT<GameSettingCollection> fPickupWeaponDisarmedDistanceMult("fDisarmedPickupWeaponDistanceMult", 2.0f);
}   // namespace ns_init_fPickupWeaponDisarmedDistanceMult

// @f4 0x142a21ee0
namespace ns_init_fPickupWeaponDistanceMinMaxDPSMult {
// src: PC_PDB_2019 0x142a21ee0: fPickupWeaponDistanceMinMaxDPSMult. One definition, two functions: its dynamic initializer 0x142a21ee0 and its atexit
// destructor 0x142b99a70.
SettingT<GameSettingCollection> fPickupWeaponDistanceMinMaxDPSMult("fPickupWeaponDistanceMinMaxDPSMult", 5.0f);
}   // namespace ns_init_fPickupWeaponDistanceMinMaxDPSMult

// @f4 0x142a21f50
namespace ns_init_fPickupWeaponMeleeDistanceMax {
// src: PC_PDB_2019 0x142a21f50: fPickupWeaponMeleeDistanceMax. One definition, two functions: its dynamic initializer 0x142a21f50 and its atexit
// destructor 0x142b99ab0.
SettingT<GameSettingCollection> fPickupWeaponMeleeDistanceMax("fPickupWeaponMeleeDistanceMax", 1024.0f);
}   // namespace ns_init_fPickupWeaponMeleeDistanceMax

// @f4 0x142a21fc0
namespace ns_init_fPickupWeaponMeleeDistanceMin {
// src: PC_PDB_2019 0x142a21fc0: fPickupWeaponMeleeDistanceMin. One definition, two functions: its dynamic initializer 0x142a21fc0 and its atexit
// destructor 0x142b99af0.
SettingT<GameSettingCollection> fPickupWeaponMeleeDistanceMin("fPickupWeaponMeleeDistanceMin", 256.0f);
}   // namespace ns_init_fPickupWeaponMeleeDistanceMin

// @f4 0x142a22030
namespace ns_init_fPickupWeaponMeleeWeaponDPSMult {
// src: PC_PDB_2019 0x142a22030: fPickupWeaponMeleeWeaponDPSMult. One definition, two functions: its dynamic initializer 0x142a22030 and its atexit
// destructor 0x142b99b30.
SettingT<GameSettingCollection> fPickupWeaponMeleeWeaponDPSMult("fPickupWeaponMeleeWeaponDPSMult", 0.5f);
}   // namespace ns_init_fPickupWeaponMeleeWeaponDPSMult

// @f4 0x142a220a0
namespace ns_init_fPickupWeaponMinDPSImprovementPercent {
// src: PC_PDB_2019 0x142a220a0: fPickupWeaponMinDPSImprovementPercent. One definition, two functions: its dynamic initializer 0x142a220a0 and its atexit
// destructor 0x142b99b70.
SettingT<GameSettingCollection> fPickupWeaponMinDPSImprovementPercent("fPickupWeaponMinDPSImprovementPercent", 0.5f);
}   // namespace ns_init_fPickupWeaponMinDPSImprovementPercent

// @f4 0x142a22110
namespace ns_init_fPickupWeaponRangedDistanceMax {
// src: PC_PDB_2019 0x142a22110: fPickupWeaponRangedDistanceMax. One definition, two functions: its dynamic initializer 0x142a22110 and its atexit
// destructor 0x142b99bb0.
SettingT<GameSettingCollection> fPickupWeaponRangedDistanceMax("fPickupWeaponRangedDistanceMax", 2048.0f);
}   // namespace ns_init_fPickupWeaponRangedDistanceMax

// @f4 0x142a22180
namespace ns_init_fPickupWeaponRangedDistanceMin {
// src: PC_PDB_2019 0x142a22180: fPickupWeaponRangedDistanceMin. One definition, two functions: its dynamic initializer 0x142a22180 and its atexit
// destructor 0x142b99bf0.
SettingT<GameSettingCollection> fPickupWeaponRangedDistanceMin("fPickupWeaponRangedDistanceMin", 512.0f);
}   // namespace ns_init_fPickupWeaponRangedDistanceMin

// @f4 0x142a222d0
namespace ns_init_fPickupWeaponUnarmedDistanceMax {
// src: PC_PDB_2019 0x142a222d0: fPickupWeaponUnarmedDistanceMax. One definition, two functions: its dynamic initializer 0x142a222d0 and its atexit
// destructor 0x142b99cb0.
SettingT<GameSettingCollection> fPickupWeaponUnarmedDistanceMax("fPickupWeaponUnarmedDistanceMax", 2048.0f);
}   // namespace ns_init_fPickupWeaponUnarmedDistanceMax

// @f4 0x142a22340
namespace ns_init_fPickupWeaponUnarmedDistanceMin {
// src: PC_PDB_2019 0x142a22340: fPickupWeaponUnarmedDistanceMin. One definition, two functions: its dynamic initializer 0x142a22340 and its atexit
// destructor 0x142b99cf0.
SettingT<GameSettingCollection> fPickupWeaponUnarmedDistanceMin("fPickupWeaponUnarmedDistanceMin", 256.0f);
}   // namespace ns_init_fPickupWeaponUnarmedDistanceMin

// @f4 0x142a225e0
namespace ns_init_fPlayerCoverPeekIntervalDistance {
// src: PC_PDB_2019 0x142a225e0: fPlayerCoverPeekIntervalDistance. One definition, two functions: its dynamic initializer 0x142a225e0 and its atexit
// destructor 0x142b99e70.
SettingT<GameSettingCollection> fPlayerCoverPeekIntervalDistance("fPlayerCoverPeekIntervalDistance", 8.0f);
}   // namespace ns_init_fPlayerCoverPeekIntervalDistance

// @f4 0x142a22650
namespace ns_init_fPlayerCoverPeekLOFDistance {
// src: PC_PDB_2019 0x142a22650: fPlayerCoverPeekLOFDistance. One definition, two functions: its dynamic initializer 0x142a22650 and its atexit
// destructor 0x142b99eb0.
SettingT<GameSettingCollection> fPlayerCoverPeekLOFDistance("fPlayerCoverPeekLOFDistance", 256.0f);
}   // namespace ns_init_fPlayerCoverPeekLOFDistance

// @f4 0x142a22730
namespace ns_init_fPlayerCoverPeekTime {
// src: PC_PDB_2019 0x142a22730: fPlayerCoverPeekTime. One definition, two functions: its dynamic initializer 0x142a22730 and its atexit
// destructor 0x142b99f30.
SettingT<GameSettingCollection> fPlayerCoverPeekTime("fPlayerCoverPeekTime", 0.25f);
}   // namespace ns_init_fPlayerCoverPeekTime

// @f4 0x142a227a0
namespace ns_init_fPlayerCoverUpdateGunBlockedTime {
// src: PC_PDB_2019 0x142a227a0: fPlayerCoverUpdateGunBlockedTime. One definition, two functions: its dynamic initializer 0x142a227a0 and its atexit
// destructor 0x142b99f70.
SettingT<GameSettingCollection> fPlayerCoverUpdateGunBlockedTime("fPlayerCoverUpdateGunBlockedTime", 0.1f);
}   // namespace ns_init_fPlayerCoverUpdateGunBlockedTime

// @f4 0x142a229d0
namespace ns_init_fPoisonArmorDmgReductionExp {
// src: PC_PDB_2019 0x142a229d0: fPoisonArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a229d0 and its atexit
// destructor 0x142b9a0b0.
SettingT<GameSettingCollection> fPoisonArmorDmgReductionExp("fPoisonArmorDmgReductionExp", 0.5f);
}   // namespace ns_init_fPoisonArmorDmgReductionExp

// @f4 0x142a22b90
namespace ns_init_fPoisonMaxDamageReduction {
// src: PC_PDB_2019 0x142a22b90: fPoisonMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a22b90 and its atexit
// destructor 0x142b9a1b0.
SettingT<GameSettingCollection> fPoisonMaxDamageReduction("fPoisonMaxDamageReduction", 0.85f);
}   // namespace ns_init_fPoisonMaxDamageReduction

// @f4 0x142a22c00
namespace ns_init_fPoisonMinDamageReduction {
// src: PC_PDB_2019 0x142a22c00: fPoisonMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a22c00 and its atexit
// destructor 0x142b9a1f0.
SettingT<GameSettingCollection> fPoisonMinDamageReduction("fPoisonMinDamageReduction", 0.01f);
}   // namespace ns_init_fPoisonMinDamageReduction

// @f4 0x142a22c70
namespace ns_init_fPowerAttackActionPointsPenalty {
// src: PC_PDB_2019 0x142a22c70: fPowerAttackActionPointsPenalty. One definition, two functions: its dynamic initializer 0x142a22c70 and its atexit
// destructor 0x142b9a230.
SettingT<GameSettingCollection> fPowerAttackActionPointsPenalty("fPowerAttackActionPointsPenalty", 5.0f);
}   // namespace ns_init_fPowerAttackActionPointsPenalty

// @f4 0x142a22ce0
namespace ns_init_fPowerAttackCoolDownTime {
// src: PC_PDB_2019 0x142a22ce0: fPowerAttackCoolDownTime. One definition, two functions: its dynamic initializer 0x142a22ce0 and its atexit
// destructor 0x142b9a270.
SettingT<GameSettingCollection> fPowerAttackCoolDownTime("fPowerAttackCoolDownTime", 2.0f);
}   // namespace ns_init_fPowerAttackCoolDownTime

// @f4 0x142a22f10
namespace ns_init_fProjectileInventoryGrenadeTimer {
// src: PC_PDB_2019 0x142a22f10: fProjectileInventoryGrenadeTimer. One definition, two functions: its dynamic initializer 0x142a22f10 and its atexit
// destructor 0x142b9a3b0.
SettingT<GameSettingCollection> fProjectileInventoryGrenadeTimer("fProjectileInventoryGrenadeTimer", 2.0f);
}   // namespace ns_init_fProjectileInventoryGrenadeTimer

// @f4 0x142a22f80
namespace ns_init_fProjectileKnockMinMass {
// src: PC_PDB_2019 0x142a22f80: fProjectileKnockMinMass. One definition, two functions: its dynamic initializer 0x142a22f80 and its atexit
// destructor 0x142b9a3f0.
SettingT<GameSettingCollection> fProjectileKnockMinMass("fProjectileKnockMinMass", 5.0f);
}   // namespace ns_init_fProjectileKnockMinMass

// @f4 0x142a22ff0
namespace ns_init_fProjectileKnockMultBiped {
// src: PC_PDB_2019 0x142a22ff0: fProjectileKnockMultBiped. One definition, two functions: its dynamic initializer 0x142a22ff0 and its atexit
// destructor 0x142b9a430.
SettingT<GameSettingCollection> fProjectileKnockMultBiped("fProjectileKnockMultBiped", 1.75f);
}   // namespace ns_init_fProjectileKnockMultBiped

// @f4 0x142a230d0
namespace ns_init_fProjectileKnockMultProp {
// src: PC_PDB_2019 0x142a230d0: fProjectileKnockMultProp. One definition, two functions: its dynamic initializer 0x142a230d0 and its atexit
// destructor 0x142b9a4b0.
SettingT<GameSettingCollection> fProjectileKnockMultProp("fProjectileKnockMultProp", 1.0f);
}   // namespace ns_init_fProjectileKnockMultProp

// @f4 0x142a23140
namespace ns_init_fProjectileKnockMultTrap {
// src: PC_PDB_2019 0x142a23140: fProjectileKnockMultTrap. One definition, two functions: its dynamic initializer 0x142a23140 and its atexit
// destructor 0x142b9a4f0.
SettingT<GameSettingCollection> fProjectileKnockMultTrap("fProjectileKnockMultTrap", 0.05f);
}   // namespace ns_init_fProjectileKnockMultTrap

// @f4 0x142a231b0
namespace ns_init_fProjectileLOSForceMult {
// src: PC_PDB_2019 0x142a231b0: fProjectileLOSForceMult. One definition, two functions: its dynamic initializer 0x142a231b0 and its atexit
// destructor 0x142b9a530.
SettingT<GameSettingCollection> fProjectileLOSForceMult("fProjectileLOSForceMult", 0.75f);
}   // namespace ns_init_fProjectileLOSForceMult

// @f4 0x142a23220
namespace ns_init_fProjectileMaxDistance {
// src: PC_PDB_2019 0x142a23220: fProjectileMaxDistance. One definition, two functions: its dynamic initializer 0x142a23220 and its atexit
// destructor 0x142b9a570.
SettingT<GameSettingCollection> fProjectileMaxDistance("fProjectileMaxDistance", 32768.0f);
}   // namespace ns_init_fProjectileMaxDistance

// @f4 0x142a23290
namespace ns_init_fRadsArmorBase {
// src: PC_PDB_2019 0x142a23290: fRadsArmorBase. One definition, two functions: its dynamic initializer 0x142a23290 and its atexit
// destructor 0x142b9a5b0.
SettingT<GameSettingCollection> fRadsArmorBase("fRadsArmorBase", 0.0f);
}   // namespace ns_init_fRadsArmorBase

// @f4 0x142a23c30
namespace ns_init_fShockDamageBase {
// src: PC_PDB_2019 0x142a23c30: fShockDamageBase. One definition, two functions: its dynamic initializer 0x142a23c30 and its atexit
// destructor 0x142b9ab30.
SettingT<GameSettingCollection> fShockDamageBase("fShockDamageBase", 0.0f);
}   // namespace ns_init_fShockDamageBase

// @f4 0x142a23ca0
namespace ns_init_fShockDamageFactor {
// src: PC_PDB_2019 0x142a23ca0: fShockDamageFactor. One definition, two functions: its dynamic initializer 0x142a23ca0 and its atexit
// destructor 0x142b9ab70.
SettingT<GameSettingCollection> fShockDamageFactor("fShockDamageFactor", 1.0f);
}   // namespace ns_init_fShockDamageFactor

// @f4 0x142a23d10
namespace ns_init_fShockMaxDamageReduction {
// src: PC_PDB_2019 0x142a23d10: fShockMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a23d10 and its atexit
// destructor 0x142b9abb0.
SettingT<GameSettingCollection> fShockMaxDamageReduction("fShockMaxDamageReduction", 0.85f);
}   // namespace ns_init_fShockMaxDamageReduction

// @f4 0x142a23d80
namespace ns_init_fShockMinDamageReduction {
// src: PC_PDB_2019 0x142a23d80: fShockMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a23d80 and its atexit
// destructor 0x142b9abf0.
SettingT<GameSettingCollection> fShockMinDamageReduction("fShockMinDamageReduction", 0.01f);
}   // namespace ns_init_fShockMinDamageReduction

// @f4 0x142a23e30
namespace ns_init_fSneakAttackSkillUsageMelee {
// src: PC_PDB_2019 0x142a23e30: fSneakAttackSkillUsageMelee. One definition, two functions: its dynamic initializer 0x142a23e30 and its atexit
// destructor 0x142b9ac30.
SettingT<GameSettingCollection> fSneakAttackSkillUsageMelee("fSneakAttackSkillUsageMelee", 20.0f);
}   // namespace ns_init_fSneakAttackSkillUsageMelee

// @f4 0x142a23ea0
namespace ns_init_fSneakAttackSkillUsageRanged {
// src: PC_PDB_2019 0x142a23ea0: fSneakAttackSkillUsageRanged. One definition, two functions: its dynamic initializer 0x142a23ea0 and its atexit
// destructor 0x142b9ac70.
SettingT<GameSettingCollection> fSneakAttackSkillUsageRanged("fSneakAttackSkillUsageRanged", 2.5f);
}   // namespace ns_init_fSneakAttackSkillUsageRanged

// @f4 0x142a23f10
namespace ns_init_fStaggerMaxDuration {
// src: PC_PDB_2019 0x142a23f10: fStaggerMaxDuration. One definition, two functions: its dynamic initializer 0x142a23f10 and its atexit
// destructor 0x142b9acb0.
SettingT<GameSettingCollection> fStaggerMaxDuration("fStaggerMaxDuration", 3.0f);
}   // namespace ns_init_fStaggerMaxDuration

// @f4 0x142a23f80
namespace ns_init_fTargetMovedCoveredMoveRepathLength {
// src: PC_PDB_2019 0x142a23f80: fTargetMovedCoveredMoveRepathLength. One definition, two functions: its dynamic initializer 0x142a23f80 and its atexit
// destructor 0x142b9acf0.
SettingT<GameSettingCollection> fTargetMovedCoveredMoveRepathLength("fTargetMovedCoveredMoveRepathLength", 256.0f);
}   // namespace ns_init_fTargetMovedCoveredMoveRepathLength

// @f4 0x142a23ff0
namespace ns_init_fTargetMovedRepathLength {
// src: PC_PDB_2019 0x142a23ff0: fTargetMovedRepathLength. One definition, two functions: its dynamic initializer 0x142a23ff0 and its atexit
// destructor 0x142b9ad30.
SettingT<GameSettingCollection> fTargetMovedRepathLength("fTargetMovedRepathLength", 64.0f);
}   // namespace ns_init_fTargetMovedRepathLength

// @f4 0x142a24060
namespace ns_init_fTargetMovedRepathLengthLow {
// src: PC_PDB_2019 0x142a24060: fTargetMovedRepathLengthLow. One definition, two functions: its dynamic initializer 0x142a24060 and its atexit
// destructor 0x142b9ad70.
SettingT<GameSettingCollection> fTargetMovedRepathLengthLow("fTargetMovedRepathLengthLow", 2048.0f);
}   // namespace ns_init_fTargetMovedRepathLengthLow

// @f4 0x142a24140
namespace ns_init_fVATSBoltActionAnimSpeedMult {
// src: PC_PDB_2019 0x142a24140: fVATSBoltActionAnimSpeedMult. One definition, two functions: its dynamic initializer 0x142a24140 and its atexit
// destructor 0x142b9adf0.
SettingT<GameSettingCollection> fVATSBoltActionAnimSpeedMult("fVATSBoltActionAnimSpeedMult", 1.3f);
}   // namespace ns_init_fVATSBoltActionAnimSpeedMult

// @f4 0x142a241b0
namespace ns_init_fVATSCamTransRBDownStart {
// src: PC_PDB_2019 0x142a241b0: fVATSCamTransRBDownStart. One definition, two functions: its dynamic initializer 0x142a241b0 and its atexit
// destructor 0x142b9ae30.
SettingT<GameSettingCollection> fVATSCamTransRBDownStart("fVATSCamTransRBDownStart", 0.0f);
}   // namespace ns_init_fVATSCamTransRBDownStart

// @f4 0x142a24370
namespace ns_init_fVATSCamTransRBStrengthCap {
// src: PC_PDB_2019 0x142a24370: fVATSCamTransRBStrengthCap. One definition, two functions: its dynamic initializer 0x142a24370 and its atexit
// destructor 0x142b9af30.
SettingT<GameSettingCollection> fVATSCamTransRBStrengthCap("fVATSCamTransRBStrengthCap", 0.5f);
}   // namespace ns_init_fVATSCamTransRBStrengthCap

// @f4 0x142a24450
namespace ns_init_fVATSCameraCutAwayDistance {
// src: PC_PDB_2019 0x142a24450: fVATSCameraCutAwayDistance. One definition, two functions: its dynamic initializer 0x142a24450 and its atexit
// destructor 0x142b9afb0.
SettingT<GameSettingCollection> fVATSCameraCutAwayDistance("fVATSCameraCutAwayDistance", 30.0f);
}   // namespace ns_init_fVATSCameraCutAwayDistance

// @f4 0x142a24610
namespace ns_init_fVATSCameraIntroBoltModMaxSec {
// src: PC_PDB_2019 0x142a24610: fVATSCameraIntroBoltModMaxSec. One definition, two functions: its dynamic initializer 0x142a24610 and its atexit
// destructor 0x142b9b0b0.
SettingT<GameSettingCollection> fVATSCameraIntroBoltModMaxSec("fVATSCameraIntroBoltModMaxSec", 3.0f);
}   // namespace ns_init_fVATSCameraIntroBoltModMaxSec

// @f4 0x142a24680
namespace ns_init_fVATSCameraIntroMeleeSec {
// src: PC_PDB_2019 0x142a24680: fVATSCameraIntroMeleeSec. One definition, two functions: its dynamic initializer 0x142a24680 and its atexit
// destructor 0x142b9b0f0.
SettingT<GameSettingCollection> fVATSCameraIntroMeleeSec("fVATSCameraIntroMeleeSec", 0.0f);
}   // namespace ns_init_fVATSCameraIntroMeleeSec

// @f4 0x142a24840
namespace ns_init_fVATSCameraMissDist {
// src: PC_PDB_2019 0x142a24840: fVATSCameraMissDist. One definition, two functions: its dynamic initializer 0x142a24840 and its atexit
// destructor 0x142b9b1f0.
SettingT<GameSettingCollection> fVATSCameraMissDist("fVATSCameraMissDist", 300.0f);
}   // namespace ns_init_fVATSCameraMissDist

// @f4 0x142a248b0
namespace ns_init_fVATSChanceArmConditionBase {
// src: PC_PDB_2019 0x142a248b0: fVATSChanceArmConditionBase. One definition, two functions: its dynamic initializer 0x142a248b0 and its atexit
// destructor 0x142b9b230.
SettingT<GameSettingCollection> fVATSChanceArmConditionBase("fVATSChanceArmConditionBase", 0.2f);
}   // namespace ns_init_fVATSChanceArmConditionBase

// @f4 0x142a24920
namespace ns_init_fVATSChanceArmConditionMult {
// src: PC_PDB_2019 0x142a24920: fVATSChanceArmConditionMult. One definition, two functions: its dynamic initializer 0x142a24920 and its atexit
// destructor 0x142b9b270.
SettingT<GameSettingCollection> fVATSChanceArmConditionMult("fVATSChanceArmConditionMult", 0.8f);
}   // namespace ns_init_fVATSChanceArmConditionMult

// @f4 0x142a24990
namespace ns_init_fVATSChanceBodyPartMultiplier {
// src: PC_PDB_2019 0x142a24990: fVATSChanceBodyPartMultiplier. One definition, two functions: its dynamic initializer 0x142a24990 and its atexit
// destructor 0x142b9b2b0.
SettingT<GameSettingCollection> fVATSChanceBodyPartMultiplier("fVATSChanceBodyPartMultiplier", 0.031f);
}   // namespace ns_init_fVATSChanceBodyPartMultiplier

// @f4 0x142a24a00
namespace ns_init_fVATSChanceBodyPartOffset {
// src: PC_PDB_2019 0x142a24a00: fVATSChanceBodyPartOffset. One definition, two functions: its dynamic initializer 0x142a24a00 and its atexit
// destructor 0x142b9b2f0.
SettingT<GameSettingCollection> fVATSChanceBodyPartOffset("fVATSChanceBodyPartOffset", 0.0f);
}   // namespace ns_init_fVATSChanceBodyPartOffset

// @f4 0x142a24a70
namespace ns_init_fVATSChanceConeDistanceBonus {
// src: PC_PDB_2019 0x142a24a70: fVATSChanceConeDistanceBonus. One definition, two functions: its dynamic initializer 0x142a24a70 and its atexit
// destructor 0x142b9b330.
SettingT<GameSettingCollection> fVATSChanceConeDistanceBonus("fVATSChanceConeDistanceBonus", 0.8f);
}   // namespace ns_init_fVATSChanceConeDistanceBonus

// @f4 0x142a24ae0
namespace ns_init_fVATSChanceConeDistanceMaxDegrees {
// src: PC_PDB_2019 0x142a24ae0: fVATSChanceConeDistanceMaxDegrees. One definition, two functions: its dynamic initializer 0x142a24ae0 and its atexit
// destructor 0x142b9b370.
SettingT<GameSettingCollection> fVATSChanceConeDistanceMaxDegrees("fVATSChanceConeDistanceMaxDegrees", 20.0f);
}   // namespace ns_init_fVATSChanceConeDistanceMaxDegrees

// @f4 0x142a24bc0
namespace ns_init_fVATSChanceConeDistanceOffset {
// src: PC_PDB_2019 0x142a24bc0: fVATSChanceConeDistanceOffset. One definition, two functions: its dynamic initializer 0x142a24bc0 and its atexit
// destructor 0x142b9b3f0.
SettingT<GameSettingCollection> fVATSChanceConeDistanceOffset("fVATSChanceConeDistanceOffset", 300.0f);
}   // namespace ns_init_fVATSChanceConeDistanceOffset

// @f4 0x142a24df0
namespace ns_init_fVATSChanceOffset {
// src: PC_PDB_2019 0x142a24df0: fVATSChanceOffset. One definition, two functions: its dynamic initializer 0x142a24df0 and its atexit
// destructor 0x142b9b530.
SettingT<GameSettingCollection> fVATSChanceOffset("fVATSChanceOffset", 0.0f);
}   // namespace ns_init_fVATSChanceOffset

// @f4 0x142a24ed0
namespace ns_init_fVATSChancePerceptionMultiplier {
// src: PC_PDB_2019 0x142a24ed0: fVATSChancePerceptionMultiplier. One definition, two functions: its dynamic initializer 0x142a24ed0 and its atexit
// destructor 0x142b9b5b0.
SettingT<GameSettingCollection> fVATSChancePerceptionMultiplier("fVATSChancePerceptionMultiplier", 0.035f);
}   // namespace ns_init_fVATSChancePerceptionMultiplier

// @f4 0x142a24f40
namespace ns_init_fVATSChanceVisibilityMultiplier {
// src: PC_PDB_2019 0x142a24f40: fVATSChanceVisibilityMultiplier. One definition, two functions: its dynamic initializer 0x142a24f40 and its atexit
// destructor 0x142b9b5f0.
SettingT<GameSettingCollection> fVATSChanceVisibilityMultiplier("fVATSChanceVisibilityMultiplier", 1.0f);
}   // namespace ns_init_fVATSChanceVisibilityMultiplier

// @f4 0x142a24fb0
namespace ns_init_fVATSChanceWeaponBaseMultiplier {
// src: PC_PDB_2019 0x142a24fb0: fVATSChanceWeaponBaseMultiplier. One definition, two functions: its dynamic initializer 0x142a24fb0 and its atexit
// destructor 0x142b9b630.
SettingT<GameSettingCollection> fVATSChanceWeaponBaseMultiplier("fVATSChanceWeaponBaseMultiplier", 0.007f);
}   // namespace ns_init_fVATSChanceWeaponBaseMultiplier

// @f4 0x142a25020
namespace ns_init_fVATSChanceWeaponDistanceMultiplier {
// src: PC_PDB_2019 0x142a25020: fVATSChanceWeaponDistanceMultiplier. One definition, two functions: its dynamic initializer 0x142a25020 and its atexit
// destructor 0x142b9b670.
SettingT<GameSettingCollection> fVATSChanceWeaponDistanceMultiplier("fVATSChanceWeaponDistanceMultiplier", 1.0f);
}   // namespace ns_init_fVATSChanceWeaponDistanceMultiplier

// @f4 0x142a25170
namespace ns_init_fVATSConeOfFireMult {
// src: PC_PDB_2019 0x142a25170: fVATSConeOfFireMult. One definition, two functions: its dynamic initializer 0x142a25170 and its atexit
// destructor 0x142b9b730.
SettingT<GameSettingCollection> fVATSConeOfFireMult("fVATSConeOfFireMult", 0.2f);
}   // namespace ns_init_fVATSConeOfFireMult

// @f4 0x142a251e0
namespace ns_init_fVATSConeOfFireMultShotgun {
// src: PC_PDB_2019 0x142a251e0: fVATSConeOfFireMultShotgun. One definition, two functions: its dynamic initializer 0x142a251e0 and its atexit
// destructor 0x142b9b770.
SettingT<GameSettingCollection> fVATSConeOfFireMultShotgun("fVATSConeOfFireMultShotgun", 0.8f);
}   // namespace ns_init_fVATSConeOfFireMultShotgun

// @f4 0x142a25250
namespace ns_init_fVATSDOFRange {
// src: PC_PDB_2019 0x142a25250: fVATSDOFRange. One definition, two functions: its dynamic initializer 0x142a25250 and its atexit
// destructor 0x142b9b7b0.
SettingT<GameSettingCollection> fVATSDOFRange("fVATSDOFRange", 300.0f);
}   // namespace ns_init_fVATSDOFRange

// @f4 0x142a252c0
namespace ns_init_fVATSDestructibleMult {
// src: PC_PDB_2019 0x142a252c0: fVATSDestructibleMult. One definition, two functions: its dynamic initializer 0x142a252c0 and its atexit
// destructor 0x142b9b7f0.
SettingT<GameSettingCollection> fVATSDestructibleMult("fVATSDestructibleMult", 1.25f);
}   // namespace ns_init_fVATSDestructibleMult

// @f4 0x142a25330
namespace ns_init_fVATSDistanceFactor {
// src: PC_PDB_2019 0x142a25330: fVATSDistanceFactor. One definition, two functions: its dynamic initializer 0x142a25330 and its atexit
// destructor 0x142b9b830.
SettingT<GameSettingCollection> fVATSDistanceFactor("fVATSDistanceFactor", 2.0f);
}   // namespace ns_init_fVATSDistanceFactor

// @f4 0x142a253a0
namespace ns_init_fVATSH2HWarpDistanceMult {
// src: PC_PDB_2019 0x142a253a0: fVATSH2HWarpDistanceMult. One definition, two functions: its dynamic initializer 0x142a253a0 and its atexit
// destructor 0x142b9b870.
SettingT<GameSettingCollection> fVATSH2HWarpDistanceMult("fVATSH2HWarpDistanceMult", 0.5f);
}   // namespace ns_init_fVATSH2HWarpDistanceMult

// @f4 0x142a25410
namespace ns_init_fVATSHitChanceMult {
// src: PC_PDB_2019 0x142a25410: fVATSHitChanceMult. One definition, two functions: its dynamic initializer 0x142a25410 and its atexit
// destructor 0x142b9b8b0.
SettingT<GameSettingCollection> fVATSHitChanceMult("fVATSHitChanceMult", 1.0f);
}   // namespace ns_init_fVATSHitChanceMult

// @f4 0x142a25480
namespace ns_init_fVATSImageSpaceTransitionTime {
// src: PC_PDB_2019 0x142a25480: fVATSImageSpaceTransitionTime. One definition, two functions: its dynamic initializer 0x142a25480 and its atexit
// destructor 0x142b9b8f0.
SettingT<GameSettingCollection> fVATSImageSpaceTransitionTime("fVATSImageSpaceTransitionTime", 0.15f);
}   // namespace ns_init_fVATSImageSpaceTransitionTime

// @f4 0x142a254f0
namespace ns_init_fVATSMaxChance {
// src: PC_PDB_2019 0x142a254f0: fVATSMaxChance. One definition, two functions: its dynamic initializer 0x142a254f0 and its atexit
// destructor 0x142b9b930.
SettingT<GameSettingCollection> fVATSMaxChance("fVATSMaxChance", 95.0f);
}   // namespace ns_init_fVATSMaxChance

// @f4 0x142a25560
namespace ns_init_fVATSMeleeArmConditionBase {
// src: PC_PDB_2019 0x142a25560: fVATSMeleeArmConditionBase. One definition, two functions: its dynamic initializer 0x142a25560 and its atexit
// destructor 0x142b9b970.
SettingT<GameSettingCollection> fVATSMeleeArmConditionBase("fVATSMeleeArmConditionBase", 0.2f);
}   // namespace ns_init_fVATSMeleeArmConditionBase

// @f4 0x142a255d0
namespace ns_init_fVATSMeleeArmConditionMult {
// src: PC_PDB_2019 0x142a255d0: fVATSMeleeArmConditionMult. One definition, two functions: its dynamic initializer 0x142a255d0 and its atexit
// destructor 0x142b9b9b0.
SettingT<GameSettingCollection> fVATSMeleeArmConditionMult("fVATSMeleeArmConditionMult", 0.8f);
}   // namespace ns_init_fVATSMeleeArmConditionMult

// @f4 0x142a25640
namespace ns_init_fVATSMeleeChanceMult {
// src: PC_PDB_2019 0x142a25640: fVATSMeleeChanceMult. One definition, two functions: its dynamic initializer 0x142a25640 and its atexit
// destructor 0x142b9b9f0.
SettingT<GameSettingCollection> fVATSMeleeChanceMult("fVATSMeleeChanceMult", 1.0f);
}   // namespace ns_init_fVATSMeleeChanceMult

// @f4 0x142a256b0
namespace ns_init_fVATSMeleeChanceToHit {
// src: PC_PDB_2019 0x142a256b0: fVATSMeleeChanceToHit. One definition, two functions: its dynamic initializer 0x142a256b0 and its atexit
// destructor 0x142b9ba30.
SettingT<GameSettingCollection> fVATSMeleeChanceToHit("fVATSMeleeChanceToHit", 1.0f);
}   // namespace ns_init_fVATSMeleeChanceToHit

// @f4 0x142a25720
namespace ns_init_fVATSMeleeChanceToSyncKill {
// src: PC_PDB_2019 0x142a25720: fVATSMeleeChanceToSyncKill. One definition, two functions: its dynamic initializer 0x142a25720 and its atexit
// destructor 0x142b9ba70.
SettingT<GameSettingCollection> fVATSMeleeChanceToSyncKill("fVATSMeleeChanceToSyncKill", 0.2f);
}   // namespace ns_init_fVATSMeleeChanceToSyncKill

// @f4 0x142a25790
namespace ns_init_fVATSMeleeMaxDistance {
// src: PC_PDB_2019 0x142a25790: fVATSMeleeMaxDistance. One definition, two functions: its dynamic initializer 0x142a25790 and its atexit
// destructor 0x142b9bab0.
SettingT<GameSettingCollection> fVATSMeleeMaxDistance("fVATSMeleeMaxDistance", 400.0f);
}   // namespace ns_init_fVATSMeleeMaxDistance

// @f4 0x142a25800
namespace ns_init_fVATSMeleeMaxDistancePathMult {
// src: PC_PDB_2019 0x142a25800: fVATSMeleeMaxDistancePathMult. One definition, two functions: its dynamic initializer 0x142a25800 and its atexit
// destructor 0x142b9baf0.
SettingT<GameSettingCollection> fVATSMeleeMaxDistancePathMult("fVATSMeleeMaxDistancePathMult", 1.5f);
}   // namespace ns_init_fVATSMeleeMaxDistancePathMult

// @f4 0x142a25870
namespace ns_init_fVATSMeleeReachMult {
// src: PC_PDB_2019 0x142a25870: fVATSMeleeReachMult. One definition, two functions: its dynamic initializer 0x142a25870 and its atexit
// destructor 0x142b9bb30.
SettingT<GameSettingCollection> fVATSMeleeReachMult("fVATSMeleeReachMult", 2.0f);
}   // namespace ns_init_fVATSMeleeReachMult

// @f4 0x142a258e0
namespace ns_init_fVATSMeleeValidDistExtension {
// src: PC_PDB_2019 0x142a258e0: fVATSMeleeValidDistExtension. One definition, two functions: its dynamic initializer 0x142a258e0 and its atexit
// destructor 0x142b9bb70.
SettingT<GameSettingCollection> fVATSMeleeValidDistExtension("fVATSMeleeValidDistExtension", 200.0f);
}   // namespace ns_init_fVATSMeleeValidDistExtension

// @f4 0x142a25950
namespace ns_init_fVATSMeleeWarpDistanceMult {
// src: PC_PDB_2019 0x142a25950: fVATSMeleeWarpDistanceMult. One definition, two functions: its dynamic initializer 0x142a25950 and its atexit
// destructor 0x142b9bbb0.
SettingT<GameSettingCollection> fVATSMeleeWarpDistanceMult("fVATSMeleeWarpDistanceMult", 0.5f);
}   // namespace ns_init_fVATSMeleeWarpDistanceMult

// @f4 0x142a259c0
namespace ns_init_fVATSPlayerDamageMult {
// src: PC_PDB_2019 0x142a259c0: fVATSPlayerDamageMult. One definition, two functions: its dynamic initializer 0x142a259c0 and its atexit
// destructor 0x142b9bbf0.
SettingT<GameSettingCollection> fVATSPlayerDamageMult("fVATSPlayerDamageMult", 0.1f);
}   // namespace ns_init_fVATSPlayerDamageMult

// @f4 0x142a25a30
namespace ns_init_fVATSPlayerMagicTimeSlowdownMult {
// src: PC_PDB_2019 0x142a25a30: fVATSPlayerMagicTimeSlowdownMult. One definition, two functions: its dynamic initializer 0x142a25a30 and its atexit
// destructor 0x142b9bc30.
SettingT<GameSettingCollection> fVATSPlayerMagicTimeSlowdownMult("fVATSPlayerMagicTimeSlowdownMult", 0.8f);
}   // namespace ns_init_fVATSPlayerMagicTimeSlowdownMult

// @f4 0x142a25c60
namespace ns_init_fVATSSafetyMaxReloadTime {
// src: PC_PDB_2019 0x142a25c60: fVATSSafetyMaxReloadTime. One definition, two functions: its dynamic initializer 0x142a25c60 and its atexit
// destructor 0x142b9bd70.
SettingT<GameSettingCollection> fVATSSafetyMaxReloadTime("fVATSSafetyMaxReloadTime", 4.0f);
}   // namespace ns_init_fVATSSafetyMaxReloadTime

// @f4 0x142a25cd0
namespace ns_init_fVATSSafetyMaxSyncAttackTime {
// src: PC_PDB_2019 0x142a25cd0: fVATSSafetyMaxSyncAttackTime. One definition, two functions: its dynamic initializer 0x142a25cd0 and its atexit
// destructor 0x142b9bdb0.
SettingT<GameSettingCollection> fVATSSafetyMaxSyncAttackTime("fVATSSafetyMaxSyncAttackTime", 20.0f);
}   // namespace ns_init_fVATSSafetyMaxSyncAttackTime

// @f4 0x142a25d40
namespace ns_init_fVATSSafetyMaxTime {
// src: PC_PDB_2019 0x142a25d40: fVATSSafetyMaxTime. One definition, two functions: its dynamic initializer 0x142a25d40 and its atexit
// destructor 0x142b9bdf0.
SettingT<GameSettingCollection> fVATSSafetyMaxTime("fVATSSafetyMaxTime", 20.0f);
}   // namespace ns_init_fVATSSafetyMaxTime

// @f4 0x142a25db0
namespace ns_init_fVATSSafetyMaxTimeRanged {
// src: PC_PDB_2019 0x142a25db0: fVATSSafetyMaxTimeRanged. One definition, two functions: its dynamic initializer 0x142a25db0 and its atexit
// destructor 0x142b9be30.
SettingT<GameSettingCollection> fVATSSafetyMaxTimeRanged("fVATSSafetyMaxTimeRanged", 6.0f);
}   // namespace ns_init_fVATSSafetyMaxTimeRanged

// @f4 0x142a25e20
namespace ns_init_fVATSScreenPercentFactor {
// src: PC_PDB_2019 0x142a25e20: fVATSScreenPercentFactor. One definition, two functions: its dynamic initializer 0x142a25e20 and its atexit
// destructor 0x142b9be70.
SettingT<GameSettingCollection> fVATSScreenPercentFactor("fVATSScreenPercentFactor", 1.0f);
}   // namespace ns_init_fVATSScreenPercentFactor

// @f4 0x142a25f00
namespace ns_init_fVATSSpreadMult {
// src: PC_PDB_2019 0x142a25f00: fVATSSpreadMult. One definition, two functions: its dynamic initializer 0x142a25f00 and its atexit
// destructor 0x142b9bef0.
SettingT<GameSettingCollection> fVATSSpreadMult("fVATSSpreadMult", 1.0f);
}   // namespace ns_init_fVATSSpreadMult

// @f4 0x142a263d0
namespace ns_init_fWeaponAccuracyFOVNormalizationMax {
// src: PC_PDB_2019 0x142a263d0: fWeaponAccuracyFOVNormalizationMax. One definition, two functions: its dynamic initializer 0x142a263d0 and its atexit
// destructor 0x142b9c1b0.
SettingT<GameSettingCollection> fWeaponAccuracyFOVNormalizationMax("fWeaponAccuracyFOVNormalizationMax", 12.0f);
}   // namespace ns_init_fWeaponAccuracyFOVNormalizationMax

// @f4 0x142a264b0
namespace ns_init_fWeaponAccuracyFOVWeight {
// src: PC_PDB_2019 0x142a264b0: fWeaponAccuracyFOVWeight. One definition, two functions: its dynamic initializer 0x142a264b0 and its atexit
// destructor 0x142b9c230.
SettingT<GameSettingCollection> fWeaponAccuracyFOVWeight("fWeaponAccuracyFOVWeight", 0.4f);
}   // namespace ns_init_fWeaponAccuracyFOVWeight

// @f4 0x142a26670
namespace ns_init_fWeaponBashMax {
// src: PC_PDB_2019 0x142a26670: fWeaponBashMax. One definition, two functions: its dynamic initializer 0x142a26670 and its atexit
// destructor 0x142b9c330.
SettingT<GameSettingCollection> fWeaponBashMax("fWeaponBashMax", 0.5f);
}   // namespace ns_init_fWeaponBashMax

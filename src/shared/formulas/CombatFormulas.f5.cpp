// Functions of shared/formulas/CombatFormulas in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a151c0
// src: PC_PDB_2019 0x142a151c0: fAICombatFleeScoreThreshold. One definition, two functions: its dynamic initializer 0x142a151c0 and its atexit
// destructor 0x142b92570.
SettingT<GameSettingCollection> fAICombatFleeScoreThreshold("fAICombatFleeScoreThreshold", 10.0f);

// @f4 0x142a152a0
// src: PC_PDB_2019 0x142a152a0: fAICombatNoTargetLOSPriorityMult. One definition, two functions: its dynamic initializer 0x142a152a0 and its atexit
// destructor 0x142b925f0.
SettingT<GameSettingCollection> fAICombatNoTargetLOSPriorityMult("fAICombatNoTargetLOSPriorityMult", 1.0f);

// @f4 0x142a15310
// src: PC_PDB_2019 0x142a15310: fAICombatSlopeDifference. One definition, two functions: its dynamic initializer 0x142a15310 and its atexit
// destructor 0x142b92630.
SettingT<GameSettingCollection> fAICombatSlopeDifference("fAICombatSlopeDifference", 48.0f);

// @f4 0x142a15540
// src: PC_PDB_2019 0x142a15540: fAIDodgeVerticalRangedAttackMult. One definition, two functions: its dynamic initializer 0x142a15540 and its atexit
// destructor 0x142b92770.
SettingT<GameSettingCollection> fAIDodgeVerticalRangedAttackMult("fAIDodgeVerticalRangedAttackMult", 0.1f);

// @f4 0x142a155b0
// src: PC_PDB_2019 0x142a155b0: fAIDodgeWalkChance. One definition, two functions: its dynamic initializer 0x142a155b0 and its atexit
// destructor 0x142b927b0.
SettingT<GameSettingCollection> fAIDodgeWalkChance("fAIDodgeWalkChance", 75.0f);

// @f4 0x142a15620
// src: PC_PDB_2019 0x142a15620: fAIExplosiveWeaponDamageMult. One definition, two functions: its dynamic initializer 0x142a15620 and its atexit
// destructor 0x142b927f0.
SettingT<GameSettingCollection> fAIExplosiveWeaponDamageMult("fAIExplosiveWeaponDamageMult", 1.0f);

// @f4 0x142a15690
// src: PC_PDB_2019 0x142a15690: fAIExplosiveWeaponRangeMult. One definition, two functions: its dynamic initializer 0x142a15690 and its atexit
// destructor 0x142b92830.
SettingT<GameSettingCollection> fAIExplosiveWeaponRangeMult("fAIExplosiveWeaponRangeMult", 1.0f);

// @f4 0x142a15a10
// src: PC_PDB_2019 0x142a15a10: fAIMeleeArmorMult. One definition, two functions: its dynamic initializer 0x142a15a10 and its atexit
// destructor 0x142b92a30.
SettingT<GameSettingCollection> fAIMeleeArmorMult("fAIMeleeArmorMult", 1.0f);

// @f4 0x142a15a80
// src: PC_PDB_2019 0x142a15a80: fAIMeleeHandMult. One definition, two functions: its dynamic initializer 0x142a15a80 and its atexit
// destructor 0x142b92a70.
SettingT<GameSettingCollection> fAIMeleeHandMult("fAIMeleeHandMult", 1.3f);

// @f4 0x142a15d20
// src: PC_PDB_2019 0x142a15d20: fAIRangMagicSpellMult. One definition, two functions: its dynamic initializer 0x142a15d20 and its atexit
// destructor 0x142b92bf0.
SettingT<GameSettingCollection> fAIRangMagicSpellMult("fAIRangMagicSpellMult", 5.0f);

// @f4 0x142a15e00
// src: PC_PDB_2019 0x142a15e00: fAIUpdateMovementRestrictionsDistance. One definition, two functions: its dynamic initializer 0x142a15e00 and its atexit
// destructor 0x142b92c70.
SettingT<GameSettingCollection> fAIUpdateMovementRestrictionsDistance("fAIUpdateMovementRestrictionsDistance", 48.0f);

// @f4 0x142a15f50
// src: PC_PDB_2019 0x142a15f50: fActionPointsBashBase. One definition, two functions: its dynamic initializer 0x142a15f50 and its atexit
// destructor 0x142b92d30.
SettingT<GameSettingCollection> fActionPointsBashBase("fActionPointsBashBase", 5.0f);

// @f4 0x142a15fc0
// src: PC_PDB_2019 0x142a15fc0: fActionPointsBlockBase. One definition, two functions: its dynamic initializer 0x142a15fc0 and its atexit
// destructor 0x142b92d70.
SettingT<GameSettingCollection> fActionPointsBlockBase("fActionPointsBlockBase", 10.0f);

// @f4 0x142a16030
// src: PC_PDB_2019 0x142a16030: fActionPointsBlockDmgMult. One definition, two functions: its dynamic initializer 0x142a16030 and its atexit
// destructor 0x142b92db0.
SettingT<GameSettingCollection> fActionPointsBlockDmgMult("fActionPointsBlockDmgMult", 0.25f);

// @f4 0x142a160a0
// src: PC_PDB_2019 0x142a160a0: fActionPointsBlockStaggerMult. One definition, two functions: its dynamic initializer 0x142a160a0 and its atexit
// destructor 0x142b92df0.
SettingT<GameSettingCollection> fActionPointsBlockStaggerMult("fActionPointsBlockStaggerMult", 5.0f);

// @f4 0x142a16110
// src: PC_PDB_2019 0x142a16110: fActionPointsPowerBashBase. One definition, two functions: its dynamic initializer 0x142a16110 and its atexit
// destructor 0x142b92e30.
SettingT<GameSettingCollection> fActionPointsPowerBashBase("fActionPointsPowerBashBase", 10.0f);

// @f4 0x142a16180
// src: PC_PDB_2019 0x142a16180: fAimCrippleWobbleHipMult. One definition, two functions: its dynamic initializer 0x142a16180 and its atexit
// destructor 0x142b92e70.
SettingT<GameSettingCollection> fAimCrippleWobbleHipMult("fAimCrippleWobbleHipMult", 1.0f);

// @f4 0x142a162d0
// src: PC_PDB_2019 0x142a162d0: fAimCrippleWobbleScopeMult. One definition, two functions: its dynamic initializer 0x142a162d0 and its atexit
// destructor 0x142b92f30.
SettingT<GameSettingCollection> fAimCrippleWobbleScopeMult("fAimCrippleWobbleScopeMult", 1.0f);

// @f4 0x142a163b0
// src: PC_PDB_2019 0x142a163b0: fAimModelConeIronSightsSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a163b0 and its atexit
// destructor 0x142b92fb0.
SettingT<GameSettingCollection> fAimModelConeIronSightsSingleCrippledLimbMult("fAimModelConeIronSightsSingleCrippledLimbMult", 2.0f);

// @f4 0x142a16420
// src: PC_PDB_2019 0x142a16420: fAimModelConeIronsightsMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16420 and its atexit
// destructor 0x142b92ff0.
SettingT<GameSettingCollection> fAimModelConeIronsightsMultipleCrippledLimbMult("fAimModelConeIronsightsMultipleCrippledLimbMult", 3.0f);

// @f4 0x142a16490
// src: PC_PDB_2019 0x142a16490: fAimModelConePerceptionCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16490 and its atexit
// destructor 0x142b93030.
SettingT<GameSettingCollection> fAimModelConePerceptionCrippledLimbMult("fAimModelConePerceptionCrippledLimbMult", 1.5f);

// @f4 0x142a16570
// src: PC_PDB_2019 0x142a16570: fAimModelMaxConeSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16570 and its atexit
// destructor 0x142b930b0.
SettingT<GameSettingCollection> fAimModelMaxConeSingleCrippledLimbMult("fAimModelMaxConeSingleCrippledLimbMult", 2.0f);

// @f4 0x142a16b20
// src: PC_PDB_2019 0x142a16b20: fArmorBaseFactor. One definition, two functions: its dynamic initializer 0x142a16b20 and its atexit
// destructor 0x142b933f0.
SettingT<GameSettingCollection> fArmorBaseFactor("fArmorBaseFactor", 0.02f);

// @f4 0x142a16b90
// src: PC_PDB_2019 0x142a16b90: fArmorRatingBase. One definition, two functions: its dynamic initializer 0x142a16b90 and its atexit
// destructor 0x142b93430.
SettingT<GameSettingCollection> fArmorRatingBase("fArmorRatingBase", 1.0f);

// @f4 0x142a16c00
// src: PC_PDB_2019 0x142a16c00: fArmorRatingMax. One definition, two functions: its dynamic initializer 0x142a16c00 and its atexit
// destructor 0x142b93470.
SettingT<GameSettingCollection> fArmorRatingMax("fArmorRatingMax", 2.5f);

// @f4 0x142a16c70
// src: PC_PDB_2019 0x142a16c70: fArmorRatingPCBase. One definition, two functions: its dynamic initializer 0x142a16c70 and its atexit
// destructor 0x142b934b0.
SettingT<GameSettingCollection> fArmorRatingPCBase("fArmorRatingPCBase", 1.0f);

// @f4 0x142a16ce0
// src: PC_PDB_2019 0x142a16ce0: fArmorRatingPCMax. One definition, two functions: its dynamic initializer 0x142a16ce0 and its atexit
// destructor 0x142b934f0.
SettingT<GameSettingCollection> fArmorRatingPCMax("fArmorRatingPCMax", 2.5f);

// @f4 0x142a16d50
// src: PC_PDB_2019 0x142a16d50: fArrowBounceBlockPercentage. One definition, two functions: its dynamic initializer 0x142a16d50 and its atexit
// destructor 0x142b93530.
SettingT<GameSettingCollection> fArrowBounceBlockPercentage("fArrowBounceBlockPercentage", 0.95f);

// @f4 0x142a16dc0
// src: PC_PDB_2019 0x142a16dc0: fArrowBounceLinearSpeed. One definition, two functions: its dynamic initializer 0x142a16dc0 and its atexit
// destructor 0x142b93570.
SettingT<GameSettingCollection> fArrowBounceLinearSpeed("fArrowBounceLinearSpeed", 0.1f);

// @f4 0x142a16e30
// src: PC_PDB_2019 0x142a16e30: fArrowBounceRotateSpeed. One definition, two functions: its dynamic initializer 0x142a16e30 and its atexit
// destructor 0x142b935b0.
SettingT<GameSettingCollection> fArrowBounceRotateSpeed("fArrowBounceRotateSpeed", 7.5f);

// @f4 0x142a16ea0
// src: PC_PDB_2019 0x142a16ea0: fArrowBowFastMult. One definition, two functions: its dynamic initializer 0x142a16ea0 and its atexit
// destructor 0x142b935f0.
SettingT<GameSettingCollection> fArrowBowFastMult("fArrowBowFastMult", 1.0f);

// @f4 0x142a16f10
// src: PC_PDB_2019 0x142a16f10: fArrowBowMinTime. One definition, two functions: its dynamic initializer 0x142a16f10 and its atexit
// destructor 0x142b93630.
SettingT<GameSettingCollection> fArrowBowMinTime("fArrowBowMinTime", 0.8f);

// @f4 0x142a16f80
// src: PC_PDB_2019 0x142a16f80: fArrowBowSlowMult. One definition, two functions: its dynamic initializer 0x142a16f80 and its atexit
// destructor 0x142b93670.
SettingT<GameSettingCollection> fArrowBowSlowMult("fArrowBowSlowMult", 0.5f);

// @f4 0x142a16ff0
// src: PC_PDB_2019 0x142a16ff0: fArrowFakeMass. One definition, two functions: its dynamic initializer 0x142a16ff0 and its atexit
// destructor 0x142b936b0.
SettingT<GameSettingCollection> fArrowFakeMass("fArrowFakeMass", 0.25f);

// @f4 0x142a17060
// src: PC_PDB_2019 0x142a17060: fArrowGravityBase. One definition, two functions: its dynamic initializer 0x142a17060 and its atexit
// destructor 0x142b936f0.
SettingT<GameSettingCollection> fArrowGravityBase("fArrowGravityBase", 0.3f);

// @f4 0x142a170d0
// src: PC_PDB_2019 0x142a170d0: fArrowGravityMin. One definition, two functions: its dynamic initializer 0x142a170d0 and its atexit
// destructor 0x142b93730.
SettingT<GameSettingCollection> fArrowGravityMin("fArrowGravityMin", 0.05f);

// @f4 0x142a17140
// src: PC_PDB_2019 0x142a17140: fArrowGravityMult. One definition, two functions: its dynamic initializer 0x142a17140 and its atexit
// destructor 0x142b93770.
SettingT<GameSettingCollection> fArrowGravityMult("fArrowGravityMult", 0.002f);

// @f4 0x142a171b0
// src: PC_PDB_2019 0x142a171b0: fArrowMaxDistance. One definition, two functions: its dynamic initializer 0x142a171b0 and its atexit
// destructor 0x142b937b0.
SettingT<GameSettingCollection> fArrowMaxDistance("fArrowMaxDistance", 2000.0f);

// @f4 0x142a17220
// src: PC_PDB_2019 0x142a17220: fArrowMinBowVelocity. One definition, two functions: its dynamic initializer 0x142a17220 and its atexit
// destructor 0x142b937f0.
SettingT<GameSettingCollection> fArrowMinBowVelocity("fArrowMinBowVelocity", 0.7f);

// @f4 0x142a17290
// src: PC_PDB_2019 0x142a17290: fArrowMinDistanceForTrails. One definition, two functions: its dynamic initializer 0x142a17290 and its atexit
// destructor 0x142b93830.
SettingT<GameSettingCollection> fArrowMinDistanceForTrails("fArrowMinDistanceForTrails", 300.0f);

// @f4 0x142a17300
// src: PC_PDB_2019 0x142a17300: fArrowMinPower. One definition, two functions: its dynamic initializer 0x142a17300 and its atexit
// destructor 0x142b93870.
SettingT<GameSettingCollection> fArrowMinPower("fArrowMinPower", 0.35f);

// @f4 0x142a17370
// src: PC_PDB_2019 0x142a17370: fArrowMinSpeedForTrails. One definition, two functions: its dynamic initializer 0x142a17370 and its atexit
// destructor 0x142b938b0.
SettingT<GameSettingCollection> fArrowMinSpeedForTrails("fArrowMinSpeedForTrails", 1500.0f);

// @f4 0x142a173e0
// src: PC_PDB_2019 0x142a173e0: fArrowMinVelocity. One definition, two functions: its dynamic initializer 0x142a173e0 and its atexit
// destructor 0x142b938f0.
SettingT<GameSettingCollection> fArrowMinVelocity("fArrowMinVelocity", 0.2f);

// @f4 0x142a17450
// src: PC_PDB_2019 0x142a17450: fArrowOptimalDistance. One definition, two functions: its dynamic initializer 0x142a17450 and its atexit
// destructor 0x142b93930.
SettingT<GameSettingCollection> fArrowOptimalDistance("fArrowOptimalDistance", 1000.0f);

// @f4 0x142a174c0
// src: PC_PDB_2019 0x142a174c0: fArrowSpeedMult. One definition, two functions: its dynamic initializer 0x142a174c0 and its atexit
// destructor 0x142b93970.
SettingT<GameSettingCollection> fArrowSpeedMult("fArrowSpeedMult", 1500.0f);

// @f4 0x142a17530
// src: PC_PDB_2019 0x142a17530: fArrowWeakGravity. One definition, two functions: its dynamic initializer 0x142a17530 and its atexit
// destructor 0x142b939b0.
SettingT<GameSettingCollection> fArrowWeakGravity("fArrowWeakGravity", 1.75f);

// @f4 0x142a175a0
// src: PC_PDB_2019 0x142a175a0: fAutoAimMaxDegrees3rdPerson. One definition, two functions: its dynamic initializer 0x142a175a0 and its atexit
// destructor 0x142b939f0.
SettingT<GameSettingCollection> fAutoAimMaxDegrees3rdPerson("fAutoAimMaxDegrees3rdPerson", 1.5f);

// @f4 0x142a17610
// src: PC_PDB_2019 0x142a17610: fAutoAimMaxDegrees. One definition, two functions: its dynamic initializer 0x142a17610 and its atexit
// destructor 0x142b93a30.
SettingT<GameSettingCollection> fAutoAimMaxDegrees("fAutoAimMaxDegrees", 1.2f);

// @f4 0x142a17680
// src: PC_PDB_2019 0x142a17680: fAutoAimMaxDegreesMelee. One definition, two functions: its dynamic initializer 0x142a17680 and its atexit
// destructor 0x142b93a70.
SettingT<GameSettingCollection> fAutoAimMaxDegreesMelee("fAutoAimMaxDegreesMelee", 90.0f);

// @f4 0x142a176f0
// src: PC_PDB_2019 0x142a176f0: fAutoAimMaxDegreesVATS. One definition, two functions: its dynamic initializer 0x142a176f0 and its atexit
// destructor 0x142b93ab0.
SettingT<GameSettingCollection> fAutoAimMaxDegreesVATS("fAutoAimMaxDegreesVATS", 15.0f);

// @f4 0x142a17760
// src: PC_PDB_2019 0x142a17760: fAutoAimMaxDistance. One definition, two functions: its dynamic initializer 0x142a17760 and its atexit
// destructor 0x142b93af0.
SettingT<GameSettingCollection> fAutoAimMaxDistance("fAutoAimMaxDistance", 2500.0f);

// @f4 0x142a177d0
// src: PC_PDB_2019 0x142a177d0: fAutoAimScreenPercentage. One definition, two functions: its dynamic initializer 0x142a177d0 and its atexit
// destructor 0x142b93b30.
SettingT<GameSettingCollection> fAutoAimScreenPercentage("fAutoAimScreenPercentage", 7.0f);

// @f4 0x142a17840
// src: PC_PDB_2019 0x142a17840: fAutoAimScreenPercentageOverride. One definition, two functions: its dynamic initializer 0x142a17840 and its atexit
// destructor 0x142b93b70.
SettingT<GameSettingCollection> fAutoAimScreenPercentageOverride("fAutoAimScreenPercentageOverride", 50.0f);

// @f4 0x142a178b0
// src: PC_PDB_2019 0x142a178b0: fAutoAimSightedMaxDistance. One definition, two functions: its dynamic initializer 0x142a178b0 and its atexit
// destructor 0x142b93bb0.
SettingT<GameSettingCollection> fAutoAimSightedMaxDistance("fAutoAimSightedMaxDistance", 6000.0f);

// @f4 0x142a17920
// src: PC_PDB_2019 0x142a17920: fAutomaticWeaponBurstCooldownTime. One definition, two functions: its dynamic initializer 0x142a17920 and its atexit
// destructor 0x142b93bf0.
SettingT<GameSettingCollection> fAutomaticWeaponBurstCooldownTime("fAutomaticWeaponBurstCooldownTime", 1.0f);

// @f4 0x142a17990
// src: PC_PDB_2019 0x142a17990: fAutomaticWeaponBurstFireTime. One definition, two functions: its dynamic initializer 0x142a17990 and its atexit
// destructor 0x142b93c30.
SettingT<GameSettingCollection> fAutomaticWeaponBurstFireTime("fAutomaticWeaponBurstFireTime", 1.0f);

// @f4 0x142a17a20
// src: PC_PDB_2019 0x142a17a20: fBeamWidthDefault. One definition, two functions: its dynamic initializer 0x142a17a20 and its atexit
// destructor 0x142b93c70.
SettingT<GameSettingCollection> fBeamWidthDefault("fBeamWidthDefault", 5.0f);

// @f4 0x142a17a90
// src: PC_PDB_2019 0x142a17a90: fBlockAmountHandToHandMult. One definition, two functions: its dynamic initializer 0x142a17a90 and its atexit
// destructor 0x142b93cb0.
SettingT<GameSettingCollection> fBlockAmountHandToHandMult("fBlockAmountHandToHandMult", 0.25f);

// @f4 0x142a17b00
// src: PC_PDB_2019 0x142a17b00: fBlockAmountWeaponMult. One definition, two functions: its dynamic initializer 0x142a17b00 and its atexit
// destructor 0x142b93cf0.
SettingT<GameSettingCollection> fBlockAmountWeaponMult("fBlockAmountWeaponMult", 0.5f);

// @f4 0x142a17b70
// src: PC_PDB_2019 0x142a17b70: fBlockMax. One definition, two functions: its dynamic initializer 0x142a17b70 and its atexit
// destructor 0x142b93d30.
SettingT<GameSettingCollection> fBlockMax("fBlockMax", 0.75f);

// @f4 0x142a17be0
// src: PC_PDB_2019 0x142a17be0: fBlockPowerAttackMult. One definition, two functions: its dynamic initializer 0x142a17be0 and its atexit
// destructor 0x142b93d70.
SettingT<GameSettingCollection> fBlockPowerAttackMult("fBlockPowerAttackMult", 0.75f);

// @f4 0x142a17c50
// src: PC_PDB_2019 0x142a17c50: fBlockScoreNoShieldMult. One definition, two functions: its dynamic initializer 0x142a17c50 and its atexit
// destructor 0x142b93db0.
SettingT<GameSettingCollection> fBlockScoreNoShieldMult("fBlockScoreNoShieldMult", 0.5f);

// @f4 0x142a17cc0
// src: PC_PDB_2019 0x142a17cc0: fBlockSkillBase. One definition, two functions: its dynamic initializer 0x142a17cc0 and its atexit
// destructor 0x142b93df0.
SettingT<GameSettingCollection> fBlockSkillBase("fBlockSkillBase", 0.0f);

// @f4 0x142a17d30
// src: PC_PDB_2019 0x142a17d30: fBlockSkillMult. One definition, two functions: its dynamic initializer 0x142a17d30 and its atexit
// destructor 0x142b93e30.
SettingT<GameSettingCollection> fBlockSkillMult("fBlockSkillMult", 1.0f);

// @f4 0x142a17e10
// src: PC_PDB_2019 0x142a17e10: fBlockWeaponScaling. One definition, two functions: its dynamic initializer 0x142a17e10 and its atexit
// destructor 0x142b93eb0.
SettingT<GameSettingCollection> fBlockWeaponScaling("fBlockWeaponScaling", 0.05f);

// @f4 0x142a17e80
// src: PC_PDB_2019 0x142a17e80: fBloodSplatterCountBase. One definition, two functions: its dynamic initializer 0x142a17e80 and its atexit
// destructor 0x142b93ef0.
SettingT<GameSettingCollection> fBloodSplatterCountBase("fBloodSplatterCountBase", 2.0f);

// @f4 0x142a17ef0
// src: PC_PDB_2019 0x142a17ef0: fBloodSplatterCountDamageBase. One definition, two functions: its dynamic initializer 0x142a17ef0 and its atexit
// destructor 0x142b93f30.
SettingT<GameSettingCollection> fBloodSplatterCountDamageBase("fBloodSplatterCountDamageBase", 0.0f);

// @f4 0x142a17f60
// src: PC_PDB_2019 0x142a17f60: fBloodSplatterCountDamageMult. One definition, two functions: its dynamic initializer 0x142a17f60 and its atexit
// destructor 0x142b93f70.
SettingT<GameSettingCollection> fBloodSplatterCountDamageMult("fBloodSplatterCountDamageMult", 0.1f);

// @f4 0x142a17fd0
// src: PC_PDB_2019 0x142a17fd0: fBloodSplatterCountRandomMargin. One definition, two functions: its dynamic initializer 0x142a17fd0 and its atexit
// destructor 0x142b93fb0.
SettingT<GameSettingCollection> fBloodSplatterCountRandomMargin("fBloodSplatterCountRandomMargin", 1.0f);

// @f4 0x142a18040
// src: PC_PDB_2019 0x142a18040: fBloodSplatterDuration. One definition, two functions: its dynamic initializer 0x142a18040 and its atexit
// destructor 0x142b93ff0.
SettingT<GameSettingCollection> fBloodSplatterDuration("fBloodSplatterDuration", 5.0f);

// @f4 0x142a185f0
// src: PC_PDB_2019 0x142a185f0: fCheckPositionFallDistance. One definition, two functions: its dynamic initializer 0x142a185f0 and its atexit
// destructor 0x142b94330.
SettingT<GameSettingCollection> fCheckPositionFallDistance("fCheckPositionFallDistance", 72.0f);

// @f4 0x142a18660
// src: PC_PDB_2019 0x142a18660: fCombatAbsoluteMaxRangeMult. One definition, two functions: its dynamic initializer 0x142a18660 and its atexit
// destructor 0x142b94370.
SettingT<GameSettingCollection> fCombatAbsoluteMaxRangeMult("fCombatAbsoluteMaxRangeMult", 1.5f);

// @f4 0x142a186d0
// src: PC_PDB_2019 0x142a186d0: fCombatAccuracyBlindFireMult. One definition, two functions: its dynamic initializer 0x142a186d0 and its atexit
// destructor 0x142b943b0.
SettingT<GameSettingCollection> fCombatAccuracyBlindFireMult("fCombatAccuracyBlindFireMult", 0.25f);

// @f4 0x142a187b0
// src: PC_PDB_2019 0x142a187b0: fCombatAccuracyGroupMultMin. One definition, two functions: its dynamic initializer 0x142a187b0 and its atexit
// destructor 0x142b94430.
SettingT<GameSettingCollection> fCombatAccuracyGroupMultMin("fCombatAccuracyGroupMultMin", 1.0f);

// @f4 0x142a18b30
// src: PC_PDB_2019 0x142a18b30: fCombatBetweenAdvanceTimer. One definition, two functions: its dynamic initializer 0x142a18b30 and its atexit
// destructor 0x142b94630.
SettingT<GameSettingCollection> fCombatBetweenAdvanceTimer("fCombatBetweenAdvanceTimer", 2.0f);

// @f4 0x142a18cf0
// src: PC_PDB_2019 0x142a18cf0: fCombatClusterUpdateTime. One definition, two functions: its dynamic initializer 0x142a18cf0 and its atexit
// destructor 0x142b94730.
SettingT<GameSettingCollection> fCombatClusterUpdateTime("fCombatClusterUpdateTime", 1.0f);

// @f4 0x142a18d60
// src: PC_PDB_2019 0x142a18d60: fCombatCollectAlliesTimer. One definition, two functions: its dynamic initializer 0x142a18d60 and its atexit
// destructor 0x142b94770.
SettingT<GameSettingCollection> fCombatCollectAlliesTimer("fCombatCollectAlliesTimer", 1.0f);

// @f4 0x142a18dd0
// src: PC_PDB_2019 0x142a18dd0: fCombatConfidenceModifierMax. One definition, two functions: its dynamic initializer 0x142a18dd0 and its atexit
// destructor 0x142b947b0.
SettingT<GameSettingCollection> fCombatConfidenceModifierMax("fCombatConfidenceModifierMax", 0.5f);

// @f4 0x142a18e40
// src: PC_PDB_2019 0x142a18e40: fCombatConfidenceModifierMin. One definition, two functions: its dynamic initializer 0x142a18e40 and its atexit
// destructor 0x142b947f0.
SettingT<GameSettingCollection> fCombatConfidenceModifierMin("fCombatConfidenceModifierMin", -0.5f);

// @f4 0x142a18eb0
// src: PC_PDB_2019 0x142a18eb0: fCombatCoverMaxRangeMult. One definition, two functions: its dynamic initializer 0x142a18eb0 and its atexit
// destructor 0x142b94830.
SettingT<GameSettingCollection> fCombatCoverMaxRangeMult("fCombatCoverMaxRangeMult", 1.5f);

// @f4 0x142a18f90
// src: PC_PDB_2019 0x142a18f90: fCombatDamageBonusMeleeSneakingMult. One definition, two functions: its dynamic initializer 0x142a18f90 and its atexit
// destructor 0x142b948b0.
SettingT<GameSettingCollection> fCombatDamageBonusMeleeSneakingMult("fCombatDamageBonusMeleeSneakingMult", 5.0f);

// @f4 0x142a19000
// src: PC_PDB_2019 0x142a19000: fCombatDamageBonusSneakingMult. One definition, two functions: its dynamic initializer 0x142a19000 and its atexit
// destructor 0x142b948f0.
SettingT<GameSettingCollection> fCombatDamageBonusSneakingMult("fCombatDamageBonusSneakingMult", 1.0f);

// @f4 0x142a19070
// src: PC_PDB_2019 0x142a19070: fCombatDamageMeleeCrippledMultipleMult. One definition, two functions: its dynamic initializer 0x142a19070 and its atexit
// destructor 0x142b94930.
SettingT<GameSettingCollection> fCombatDamageMeleeCrippledMultipleMult("fCombatDamageMeleeCrippledMultipleMult", 0.33f);

// @f4 0x142a19380
// src: PC_PDB_2019 0x142a19380: fCombatDetectionDialogueLostAttackMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19380 and its atexit
// destructor 0x142b94af0.
SettingT<GameSettingCollection> fCombatDetectionDialogueLostAttackMinElapsedTime("fCombatDetectionDialogueLostAttackMinElapsedTime", 5.0f);

// @f4 0x142a193f0
// src: PC_PDB_2019 0x142a193f0: fCombatDetectionDialogueMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a193f0 and its atexit
// destructor 0x142b94b30.
SettingT<GameSettingCollection> fCombatDetectionDialogueMaxElapsedTime("fCombatDetectionDialogueMaxElapsedTime", 3.0f);

// @f4 0x142a19460
// src: PC_PDB_2019 0x142a19460: fCombatDetectionDialogueMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19460 and its atexit
// destructor 0x142b94b70.
SettingT<GameSettingCollection> fCombatDetectionDialogueMinElapsedTime("fCombatDetectionDialogueMinElapsedTime", 1.0f);

// @f4 0x142a19540
// src: PC_PDB_2019 0x142a19540: fCombatDialogueAllyKilledMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a19540 and its atexit
// destructor 0x142b94bf0.
SettingT<GameSettingCollection> fCombatDialogueAllyKilledMaxElapsedTime("fCombatDialogueAllyKilledMaxElapsedTime", 5.0f);

// @f4 0x142a195b0
// src: PC_PDB_2019 0x142a195b0: fCombatDialogueAllyKilledMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a195b0 and its atexit
// destructor 0x142b94c30.
SettingT<GameSettingCollection> fCombatDialogueAllyKilledMinElapsedTime("fCombatDialogueAllyKilledMinElapsedTime", 3.0f);

// @f4 0x142a19690
// src: PC_PDB_2019 0x142a19690: fCombatDialogueAttackMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a19690 and its atexit
// destructor 0x142b94cb0.
SettingT<GameSettingCollection> fCombatDialogueAttackMaxElapsedTime("fCombatDialogueAttackMaxElapsedTime", 5.0f);

// @f4 0x142a19700
// src: PC_PDB_2019 0x142a19700: fCombatDialogueAttackMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19700 and its atexit
// destructor 0x142b94cf0.
SettingT<GameSettingCollection> fCombatDialogueAttackMinElapsedTime("fCombatDialogueAttackMinElapsedTime", 1.0f);

// @f4 0x142a19770
// src: PC_PDB_2019 0x142a19770: fCombatDialogueAvoidThreatDistanceMult. One definition, two functions: its dynamic initializer 0x142a19770 and its atexit
// destructor 0x142b94d30.
SettingT<GameSettingCollection> fCombatDialogueAvoidThreatDistanceMult("fCombatDialogueAvoidThreatDistanceMult", 1.0f);

// @f4 0x142a19930
// src: PC_PDB_2019 0x142a19930: fCombatDialogueBleedOutMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a19930 and its atexit
// destructor 0x142b94e30.
SettingT<GameSettingCollection> fCombatDialogueBleedOutMaxElapsedTime("fCombatDialogueBleedOutMaxElapsedTime", 5.0f);

// @f4 0x142a19a10
// src: PC_PDB_2019 0x142a19a10: fCombatDialogueBleedoutDistanceMult. One definition, two functions: its dynamic initializer 0x142a19a10 and its atexit
// destructor 0x142b94eb0.
SettingT<GameSettingCollection> fCombatDialogueBleedoutDistanceMult("fCombatDialogueBleedoutDistanceMult", 0.75f);

// @f4 0x142a19af0
// src: PC_PDB_2019 0x142a19af0: fCombatDialogueDeathDistanceMult. One definition, two functions: its dynamic initializer 0x142a19af0 and its atexit
// destructor 0x142b94f30.
SettingT<GameSettingCollection> fCombatDialogueDeathDistanceMult("fCombatDialogueDeathDistanceMult", 1.0f);

// @f4 0x142a19d90
// src: PC_PDB_2019 0x142a19d90: fCombatDialogueStandardDistanceMult. One definition, two functions: its dynamic initializer 0x142a19d90 and its atexit
// destructor 0x142b950b0.
SettingT<GameSettingCollection> fCombatDialogueStandardDistanceMult("fCombatDialogueStandardDistanceMult", 1.0f);

// @f4 0x142a1a110
// src: PC_PDB_2019 0x142a1a110: fCombatDisarmedFindBetterWeaponInitialTime. One definition, two functions: its dynamic initializer 0x142a1a110 and its atexit
// destructor 0x142b952b0.
SettingT<GameSettingCollection> fCombatDisarmedFindBetterWeaponInitialTime("fCombatDisarmedFindBetterWeaponInitialTime", 1.0f);

// @f4 0x142a1a180
// src: PC_PDB_2019 0x142a1a180: fCombatDisarmedFindBetterWeaponTime. One definition, two functions: its dynamic initializer 0x142a1a180 and its atexit
// destructor 0x142b952f0.
SettingT<GameSettingCollection> fCombatDisarmedFindBetterWeaponTime("fCombatDisarmedFindBetterWeaponTime", 2.5f);

// @f4 0x142a1a1f0
// src: PC_PDB_2019 0x142a1a1f0: fCombatDismemberedHomeRunHeadLift. One definition, two functions: its dynamic initializer 0x142a1a1f0 and its atexit
// destructor 0x142b95330.
SettingT<GameSettingCollection> fCombatDismemberedHomeRunHeadLift("fCombatDismemberedHomeRunHeadLift", 0.4f);

// @f4 0x142a1a260
// src: PC_PDB_2019 0x142a1a260: fCombatDismemberedHomeRunHeadVelocity. One definition, two functions: its dynamic initializer 0x142a1a260 and its atexit
// destructor 0x142b95370.
SettingT<GameSettingCollection> fCombatDismemberedHomeRunHeadVelocity("fCombatDismemberedHomeRunHeadVelocity", 750.0f);

// @f4 0x142a1a2d0
// src: PC_PDB_2019 0x142a1a2d0: fCombatDismemberedLimbVelocity. One definition, two functions: its dynamic initializer 0x142a1a2d0 and its atexit
// destructor 0x142b953b0.
SettingT<GameSettingCollection> fCombatDismemberedLimbVelocity("fCombatDismemberedLimbVelocity", 150.0f);

// @f4 0x142a1a340
// src: PC_PDB_2019 0x142a1a340: fCombatDistance. One definition, two functions: its dynamic initializer 0x142a1a340 and its atexit
// destructor 0x142b953f0.
SettingT<GameSettingCollection> fCombatDistance("fCombatDistance", 128.0f);

// @f4 0x142a1a3b0
// src: PC_PDB_2019 0x142a1a3b0: fCombatDistanceMin. One definition, two functions: its dynamic initializer 0x142a1a3b0 and its atexit
// destructor 0x142b95430.
SettingT<GameSettingCollection> fCombatDistanceMin("fCombatDistanceMin", 400.0f);

// @f4 0x142a1a420
// src: PC_PDB_2019 0x142a1a420: fCombatEnvironmentBloodChance. One definition, two functions: its dynamic initializer 0x142a1a420 and its atexit
// destructor 0x142b95470.
SettingT<GameSettingCollection> fCombatEnvironmentBloodChance("fCombatEnvironmentBloodChance", 0.75f);

// @f4 0x142a1a490
// src: PC_PDB_2019 0x142a1a490: fCombatExplosionStaggerPowerThreshold. One definition, two functions: its dynamic initializer 0x142a1a490 and its atexit
// destructor 0x142b954b0.
SettingT<GameSettingCollection> fCombatExplosionStaggerPowerThreshold("fCombatExplosionStaggerPowerThreshold", 0.25f);

// @f4 0x142a1a500
// src: PC_PDB_2019 0x142a1a500: fCombatFindBetterWeaponTime. One definition, two functions: its dynamic initializer 0x142a1a500 and its atexit
// destructor 0x142b954f0.
SettingT<GameSettingCollection> fCombatFindBetterWeaponTime("fCombatFindBetterWeaponTime", 5.0f);

// @f4 0x142a1a570
// src: PC_PDB_2019 0x142a1a570: fCombatFiringArcStationaryTurnMult. One definition, two functions: its dynamic initializer 0x142a1a570 and its atexit
// destructor 0x142b95530.
SettingT<GameSettingCollection> fCombatFiringArcStationaryTurnMult("fCombatFiringArcStationaryTurnMult", 0.75f);

// @f4 0x142a1a5e0
// src: PC_PDB_2019 0x142a1a5e0: fCombatFollowRadiusBase. One definition, two functions: its dynamic initializer 0x142a1a5e0 and its atexit
// destructor 0x142b95570.
SettingT<GameSettingCollection> fCombatFollowRadiusBase("fCombatFollowRadiusBase", 512.0f);

// @f4 0x142a1a650
// src: PC_PDB_2019 0x142a1a650: fCombatFollowRadiusMin. One definition, two functions: its dynamic initializer 0x142a1a650 and its atexit
// destructor 0x142b955b0.
SettingT<GameSettingCollection> fCombatFollowRadiusMin("fCombatFollowRadiusMin", 512.0f);

// @f4 0x142a1a6c0
// src: PC_PDB_2019 0x142a1a6c0: fCombatFollowRadiusMult. One definition, two functions: its dynamic initializer 0x142a1a6c0 and its atexit
// destructor 0x142b955f0.
SettingT<GameSettingCollection> fCombatFollowRadiusMult("fCombatFollowRadiusMult", 3.0f);

// @f4 0x142a1a730
// src: PC_PDB_2019 0x142a1a730: fCombatFollowSneakFollowRadius. One definition, two functions: its dynamic initializer 0x142a1a730 and its atexit
// destructor 0x142b95630.
SettingT<GameSettingCollection> fCombatFollowSneakFollowRadius("fCombatFollowSneakFollowRadius", 512.0f);

// @f4 0x142a1a7a0
// src: PC_PDB_2019 0x142a1a7a0: fCombatForwardAttackChance. One definition, two functions: its dynamic initializer 0x142a1a7a0 and its atexit
// destructor 0x142b95670.
SettingT<GameSettingCollection> fCombatForwardAttackChance("fCombatForwardAttackChance", 0.25f);

// @f4 0x142a1a810
// src: PC_PDB_2019 0x142a1a810: fCombatGiantCreatureReachMult. One definition, two functions: its dynamic initializer 0x142a1a810 and its atexit
// destructor 0x142b956b0.
SettingT<GameSettingCollection> fCombatGiantCreatureReachMult("fCombatGiantCreatureReachMult", 2.0f);

// @f4 0x142a1a880
// src: PC_PDB_2019 0x142a1a880: fCombatGrenadeBounceTimeMax. One definition, two functions: its dynamic initializer 0x142a1a880 and its atexit
// destructor 0x142b956f0.
SettingT<GameSettingCollection> fCombatGrenadeBounceTimeMax("fCombatGrenadeBounceTimeMax", 5.0f);

// @f4 0x142a1a8f0
// src: PC_PDB_2019 0x142a1a8f0: fCombatGrenadeBounceTimeMin. One definition, two functions: its dynamic initializer 0x142a1a8f0 and its atexit
// destructor 0x142b95730.
SettingT<GameSettingCollection> fCombatGrenadeBounceTimeMin("fCombatGrenadeBounceTimeMin", 0.5f);

// @f4 0x142a1a960
// src: PC_PDB_2019 0x142a1a960: fCombatGroupCombatStrengthUpdateTime. One definition, two functions: its dynamic initializer 0x142a1a960 and its atexit
// destructor 0x142b95770.
SettingT<GameSettingCollection> fCombatGroupCombatStrengthUpdateTime("fCombatGroupCombatStrengthUpdateTime", 2.0f);

// @f4 0x142a1a9d0
// src: PC_PDB_2019 0x142a1a9d0: fCombatGroupCombatStrengthUpdateTimeLimit. One definition, two functions: its dynamic initializer 0x142a1a9d0 and its atexit
// destructor 0x142b957b0.
SettingT<GameSettingCollection> fCombatGroupCombatStrengthUpdateTimeLimit("fCombatGroupCombatStrengthUpdateTimeLimit", 0.05f);

// @f4 0x142a1aa40
// src: PC_PDB_2019 0x142a1aa40: fCombatGuardFollowBufferDistance. One definition, two functions: its dynamic initializer 0x142a1aa40 and its atexit
// destructor 0x142b957f0.
SettingT<GameSettingCollection> fCombatGuardFollowBufferDistance("fCombatGuardFollowBufferDistance", 384.0f);

// @f4 0x142a1aab0
// src: PC_PDB_2019 0x142a1aab0: fCombatGuardRadiusMin. One definition, two functions: its dynamic initializer 0x142a1aab0 and its atexit
// destructor 0x142b95830.
SettingT<GameSettingCollection> fCombatGuardRadiusMin("fCombatGuardRadiusMin", 384.0f);

// @f4 0x142a1ab20
// src: PC_PDB_2019 0x142a1ab20: fCombatGuardRadiusMult. One definition, two functions: its dynamic initializer 0x142a1ab20 and its atexit
// destructor 0x142b95870.
SettingT<GameSettingCollection> fCombatGuardRadiusMult("fCombatGuardRadiusMult", 1.5f);

// @f4 0x142a1ab90
// src: PC_PDB_2019 0x142a1ab90: fCombatHitConeAngle. One definition, two functions: its dynamic initializer 0x142a1ab90 and its atexit
// destructor 0x142b958b0.
SettingT<GameSettingCollection> fCombatHitConeAngle("fCombatHitConeAngle", 35.0f);

// @f4 0x142a1ac00
// src: PC_PDB_2019 0x142a1ac00: fCombatInTheWayTimer. One definition, two functions: its dynamic initializer 0x142a1ac00 and its atexit
// destructor 0x142b958f0.
SettingT<GameSettingCollection> fCombatInTheWayTimer("fCombatInTheWayTimer", 1.0f);

// @f4 0x142a1ac70
// src: PC_PDB_2019 0x142a1ac70: fCombatInventoryUpdateTimer. One definition, two functions: its dynamic initializer 0x142a1ac70 and its atexit
// destructor 0x142b95930.
SettingT<GameSettingCollection> fCombatInventoryUpdateTimer("fCombatInventoryUpdateTimer", 5.0f);

// @f4 0x142a1ace0
// src: PC_PDB_2019 0x142a1ace0: fCombatIronSightsDistance. One definition, two functions: its dynamic initializer 0x142a1ace0 and its atexit
// destructor 0x142b95970.
SettingT<GameSettingCollection> fCombatIronSightsDistance("fCombatIronSightsDistance", 512.0f);

// @f4 0x142a1ad50
// src: PC_PDB_2019 0x142a1ad50: fCombatIronSightsRangeMult. One definition, two functions: its dynamic initializer 0x142a1ad50 and its atexit
// destructor 0x142b959b0.
SettingT<GameSettingCollection> fCombatIronSightsRangeMult("fCombatIronSightsRangeMult", 5.0f);

// @f4 0x142a1adc0
// src: PC_PDB_2019 0x142a1adc0: fCombatItemBuffTimer. One definition, two functions: its dynamic initializer 0x142a1adc0 and its atexit
// destructor 0x142b959f0.
SettingT<GameSettingCollection> fCombatItemBuffTimer("fCombatItemBuffTimer", 45.0f);

// @f4 0x142a1ae30
// src: PC_PDB_2019 0x142a1ae30: fCombatItemRestoreTimer. One definition, two functions: its dynamic initializer 0x142a1ae30 and its atexit
// destructor 0x142b95a30.
SettingT<GameSettingCollection> fCombatItemRestoreTimer("fCombatItemRestoreTimer", 30.0f);

// @f4 0x142a1aea0
// src: PC_PDB_2019 0x142a1aea0: fCombatKillMoveDamageMult. One definition, two functions: its dynamic initializer 0x142a1aea0 and its atexit
// destructor 0x142b95a70.
SettingT<GameSettingCollection> fCombatKillMoveDamageMult("fCombatKillMoveDamageMult", 10.0f);

// @f4 0x142a1af10
// src: PC_PDB_2019 0x142a1af10: fCombatLineOfSightTimer. One definition, two functions: its dynamic initializer 0x142a1af10 and its atexit
// destructor 0x142b95ab0.
SettingT<GameSettingCollection> fCombatLineOfSightTimer("fCombatLineOfSightTimer", 0.25f);

// @f4 0x142a1af80
// src: PC_PDB_2019 0x142a1af80: fCombatLocationTargetRadiusMin. One definition, two functions: its dynamic initializer 0x142a1af80 and its atexit
// destructor 0x142b95af0.
SettingT<GameSettingCollection> fCombatLocationTargetRadiusMin("fCombatLocationTargetRadiusMin", 10.0f);

// @f4 0x142a1aff0
// src: PC_PDB_2019 0x142a1aff0: fCombatLowFleeingTargetHitPercent. One definition, two functions: its dynamic initializer 0x142a1aff0 and its atexit
// destructor 0x142b95b30.
SettingT<GameSettingCollection> fCombatLowFleeingTargetHitPercent("fCombatLowFleeingTargetHitPercent", 0.25f);

// @f4 0x142a1b060
// src: PC_PDB_2019 0x142a1b060: fCombatLowMaxAttackDistance. One definition, two functions: its dynamic initializer 0x142a1b060 and its atexit
// destructor 0x142b95b70.
SettingT<GameSettingCollection> fCombatLowMaxAttackDistance("fCombatLowMaxAttackDistance", 2048.0f);

// @f4 0x142a1b0d0
// src: PC_PDB_2019 0x142a1b0d0: fCombatLowTargetHitPercent. One definition, two functions: its dynamic initializer 0x142a1b0d0 and its atexit
// destructor 0x142b95bb0.
SettingT<GameSettingCollection> fCombatLowTargetHitPercent("fCombatLowTargetHitPercent", 0.5f);

// @f4 0x142a1b140
// src: PC_PDB_2019 0x142a1b140: fCombatMaxHoldScore. One definition, two functions: its dynamic initializer 0x142a1b140 and its atexit
// destructor 0x142b95bf0.
SettingT<GameSettingCollection> fCombatMaxHoldScore("fCombatMaxHoldScore", 30.0f);

// @f4 0x142a1b1b0
// src: PC_PDB_2019 0x142a1b1b0: fCombatMeleeStrikeAngleDeadPenalty. One definition, two functions: its dynamic initializer 0x142a1b1b0 and its atexit
// destructor 0x142b95c30.
SettingT<GameSettingCollection> fCombatMeleeStrikeAngleDeadPenalty("fCombatMeleeStrikeAngleDeadPenalty", 30.0f);

// @f4 0x142a1b220
// src: PC_PDB_2019 0x142a1b220: fCombatMeleeStrikeAngleNonHostilePenalty. One definition, two functions: its dynamic initializer 0x142a1b220 and its atexit
// destructor 0x142b95c70.
SettingT<GameSettingCollection> fCombatMeleeStrikeAngleNonHostilePenalty("fCombatMeleeStrikeAngleNonHostilePenalty", 15.0f);

// @f4 0x142a1b290
// src: PC_PDB_2019 0x142a1b290: fCombatMinEngageDistance. One definition, two functions: its dynamic initializer 0x142a1b290 and its atexit
// destructor 0x142b95cb0.
SettingT<GameSettingCollection> fCombatMinEngageDistance("fCombatMinEngageDistance", 64.0f);

// @f4 0x142a1b300
// src: PC_PDB_2019 0x142a1b300: fCombatMissileImpaleDepth. One definition, two functions: its dynamic initializer 0x142a1b300 and its atexit
// destructor 0x142b95cf0.
SettingT<GameSettingCollection> fCombatMissileImpaleDepth("fCombatMissileImpaleDepth", -4.0f);

// @f4 0x142a1b370
// src: PC_PDB_2019 0x142a1b370: fCombatMissileLimbOffset. One definition, two functions: its dynamic initializer 0x142a1b370 and its atexit
// destructor 0x142b95d30.
SettingT<GameSettingCollection> fCombatMissileLimbOffset("fCombatMissileLimbOffset", 4.0f);

// @f4 0x142a1b3e0
// src: PC_PDB_2019 0x142a1b3e0: fCombatMissileStickDepth. One definition, two functions: its dynamic initializer 0x142a1b3e0 and its atexit
// destructor 0x142b95d70.
SettingT<GameSettingCollection> fCombatMissileStickDepth("fCombatMissileStickDepth", 2.0f);

// @f4 0x142a1b450
// src: PC_PDB_2019 0x142a1b450: fCombatMonitorBuffsTimer. One definition, two functions: its dynamic initializer 0x142a1b450 and its atexit
// destructor 0x142b95db0.
SettingT<GameSettingCollection> fCombatMonitorBuffsTimer("fCombatMonitorBuffsTimer", 3.0f);

// @f4 0x142a1b4c0
// src: PC_PDB_2019 0x142a1b4c0: fCombatMoveToActorBufferDistance. One definition, two functions: its dynamic initializer 0x142a1b4c0 and its atexit
// destructor 0x142b95df0.
SettingT<GameSettingCollection> fCombatMoveToActorBufferDistance("fCombatMoveToActorBufferDistance", 64.0f);

// @f4 0x142a1b530
// src: PC_PDB_2019 0x142a1b530: fCombatMusicGroupThreatRatioMax. One definition, two functions: its dynamic initializer 0x142a1b530 and its atexit
// destructor 0x142b95e30.
SettingT<GameSettingCollection> fCombatMusicGroupThreatRatioMax("fCombatMusicGroupThreatRatioMax", 2.0f);

// @f4 0x142a1b840
// src: PC_PDB_2019 0x142a1b840: fCombatMusicPlayerTargetedThreatRatio. One definition, two functions: its dynamic initializer 0x142a1b840 and its atexit
// destructor 0x142b95ff0.
SettingT<GameSettingCollection> fCombatMusicPlayerTargetedThreatRatio("fCombatMusicPlayerTargetedThreatRatio", 2.0f);

// @f4 0x142a1ba70
// src: PC_PDB_2019 0x142a1ba70: fCombatPlayerBodyPartDamageMult. One definition, two functions: its dynamic initializer 0x142a1ba70 and its atexit
// destructor 0x142b96130.
SettingT<GameSettingCollection> fCombatPlayerBodyPartDamageMult("fCombatPlayerBodyPartDamageMult", 1.0f);

// @f4 0x142a1bae0
// src: PC_PDB_2019 0x142a1bae0: fCombatPlayerLimbDamageMult. One definition, two functions: its dynamic initializer 0x142a1bae0 and its atexit
// destructor 0x142b96170.
SettingT<GameSettingCollection> fCombatPlayerLimbDamageMult("fCombatPlayerLimbDamageMult", 1.0f);

// @f4 0x142a1be60
// src: PC_PDB_2019 0x142a1be60: fCombatSneakAttackCombatTimeThreshold. One definition, two functions: its dynamic initializer 0x142a1be60 and its atexit
// destructor 0x142b96370.
SettingT<GameSettingCollection> fCombatSneakAttackCombatTimeThreshold("fCombatSneakAttackCombatTimeThreshold", 0.25f);

// @f4 0x142a1c020
// src: PC_PDB_2019 0x142a1c020: fCombatSpeakPowerAttackChance. One definition, two functions: its dynamic initializer 0x142a1c020 and its atexit
// destructor 0x142b96470.
SettingT<GameSettingCollection> fCombatSpeakPowerAttackChance("fCombatSpeakPowerAttackChance", 0.5f);

// @f4 0x142a1c090
// src: PC_PDB_2019 0x142a1c090: fCombatSpeakTauntChance. One definition, two functions: its dynamic initializer 0x142a1c090 and its atexit
// destructor 0x142b964b0.
SettingT<GameSettingCollection> fCombatSpeakTauntChance("fCombatSpeakTauntChance", 0.01f);

// @f4 0x142a1c170
// src: PC_PDB_2019 0x142a1c170: fCombatSplashDamageMinDamage. One definition, two functions: its dynamic initializer 0x142a1c170 and its atexit
// destructor 0x142b96530.
SettingT<GameSettingCollection> fCombatSplashDamageMinDamage("fCombatSplashDamageMinDamage", 20.0f);

// @f4 0x142a1c1e0
// src: PC_PDB_2019 0x142a1c1e0: fCombatSplashDamageMinRadius. One definition, two functions: its dynamic initializer 0x142a1c1e0 and its atexit
// destructor 0x142b96570.
SettingT<GameSettingCollection> fCombatSplashDamageMinRadius("fCombatSplashDamageMinRadius", 128.0f);

// @f4 0x142a1c250
// src: PC_PDB_2019 0x142a1c250: fCombatStaffTimer. One definition, two functions: its dynamic initializer 0x142a1c250 and its atexit
// destructor 0x142b965b0.
SettingT<GameSettingCollection> fCombatStaffTimer("fCombatStaffTimer", 2.0f);

// @f4 0x142a1c2c0
// src: PC_PDB_2019 0x142a1c2c0: fCombatStepAdvanceDistance. One definition, two functions: its dynamic initializer 0x142a1c2c0 and its atexit
// destructor 0x142b965f0.
SettingT<GameSettingCollection> fCombatStepAdvanceDistance("fCombatStepAdvanceDistance", 128.0f);

// @f4 0x142a1c3a0
// src: PC_PDB_2019 0x142a1c3a0: fCombatTeammateFollowRadiusMin. One definition, two functions: its dynamic initializer 0x142a1c3a0 and its atexit
// destructor 0x142b96670.
SettingT<GameSettingCollection> fCombatTeammateFollowRadiusMin("fCombatTeammateFollowRadiusMin", 512.0f);

// @f4 0x142a1c410
// src: PC_PDB_2019 0x142a1c410: fCombatTeammateFollowRadiusMult. One definition, two functions: its dynamic initializer 0x142a1c410 and its atexit
// destructor 0x142b966b0.
SettingT<GameSettingCollection> fCombatTeammateFollowRadiusMult("fCombatTeammateFollowRadiusMult", 3.0f);

// @f4 0x142a1c480
// src: PC_PDB_2019 0x142a1c480: fCombatThreatRatioUpdateTime. One definition, two functions: its dynamic initializer 0x142a1c480 and its atexit
// destructor 0x142b966f0.
SettingT<GameSettingCollection> fCombatThreatRatioUpdateTime("fCombatThreatRatioUpdateTime", 5.0f);

// @f4 0x142a1c4f0
// src: PC_PDB_2019 0x142a1c4f0: fCombatVulnerabilityMod. One definition, two functions: its dynamic initializer 0x142a1c4f0 and its atexit
// destructor 0x142b96730.
SettingT<GameSettingCollection> fCombatVulnerabilityMod("fCombatVulnerabilityMod", 0.1f);

// @f4 0x142a1c560
// src: PC_PDB_2019 0x142a1c560: fCombatYieldRetryTime. One definition, two functions: its dynamic initializer 0x142a1c560 and its atexit
// destructor 0x142b96770.
SettingT<GameSettingCollection> fCombatYieldRetryTime("fCombatYieldRetryTime", 600.0f);

// @f4 0x142a1c5d0
// src: PC_PDB_2019 0x142a1c5d0: fCombatYieldTime. One definition, two functions: its dynamic initializer 0x142a1c5d0 and its atexit
// destructor 0x142b967b0.
SettingT<GameSettingCollection> fCombatYieldTime("fCombatYieldTime", 10.0f);

// @f4 0x142a1c640
// src: PC_PDB_2019 0x142a1c640: fCoverEvaluationLastSeenExpireTime. One definition, two functions: its dynamic initializer 0x142a1c640 and its atexit
// destructor 0x142b967f0.
SettingT<GameSettingCollection> fCoverEvaluationLastSeenExpireTime("fCoverEvaluationLastSeenExpireTime", 5.0f);

// @f4 0x142a1c6b0
// src: PC_PDB_2019 0x142a1c6b0: fCoverFiredProjectileExpireTime. One definition, two functions: its dynamic initializer 0x142a1c6b0 and its atexit
// destructor 0x142b96830.
SettingT<GameSettingCollection> fCoverFiredProjectileExpireTime("fCoverFiredProjectileExpireTime", 5.0f);

// @f4 0x142a1c720
// src: PC_PDB_2019 0x142a1c720: fCoverFiringReloadClipPercent. One definition, two functions: its dynamic initializer 0x142a1c720 and its atexit
// destructor 0x142b96870.
SettingT<GameSettingCollection> fCoverFiringReloadClipPercent("fCoverFiringReloadClipPercent", 0.25f);

// @f4 0x142a1cc60
// src: PC_PDB_2019 0x142a1cc60: fDamagePCSkillMax. One definition, two functions: its dynamic initializer 0x142a1cc60 and its atexit
// destructor 0x142b96b70.
SettingT<GameSettingCollection> fDamagePCSkillMax("fDamagePCSkillMax", 3.0f);

// @f4 0x142a1ccd0
// src: PC_PDB_2019 0x142a1ccd0: fDamagePCSkillMin. One definition, two functions: its dynamic initializer 0x142a1ccd0 and its atexit
// destructor 0x142b96bb0.
SettingT<GameSettingCollection> fDamagePCSkillMin("fDamagePCSkillMin", 1.0f);

// @f4 0x142a1ce20
// src: PC_PDB_2019 0x142a1ce20: fDamageSneakAttackMult. One definition, two functions: its dynamic initializer 0x142a1ce20 and its atexit
// destructor 0x142b96c70.
SettingT<GameSettingCollection> fDamageSneakAttackMult("fDamageSneakAttackMult", 4.0f);

// @f4 0x142a1cfe0
// src: PC_PDB_2019 0x142a1cfe0: fDamageUnarmedPenalty. One definition, two functions: its dynamic initializer 0x142a1cfe0 and its atexit
// destructor 0x142b96d70.
SettingT<GameSettingCollection> fDamageUnarmedPenalty("fDamageUnarmedPenalty", 0.2f);

// @f4 0x142a1d0c0
// src: PC_PDB_2019 0x142a1d0c0: fDangerousObjectExplosionDamage. One definition, two functions: its dynamic initializer 0x142a1d0c0 and its atexit
// destructor 0x142b96df0.
SettingT<GameSettingCollection> fDangerousObjectExplosionDamage("fDangerousObjectExplosionDamage", 25.0f);

// @f4 0x142a1d280
// src: PC_PDB_2019 0x142a1d280: fDeathForceDamageMax. One definition, two functions: its dynamic initializer 0x142a1d280 and its atexit
// destructor 0x142b96ef0.
SettingT<GameSettingCollection> fDeathForceDamageMax("fDeathForceDamageMax", 50.0f);

// @f4 0x142a1d2f0
// src: PC_PDB_2019 0x142a1d2f0: fDeathForceDamageMin. One definition, two functions: its dynamic initializer 0x142a1d2f0 and its atexit
// destructor 0x142b96f30.
SettingT<GameSettingCollection> fDeathForceDamageMin("fDeathForceDamageMin", 0.0f);

// @f4 0x142a1d360
// src: PC_PDB_2019 0x142a1d360: fDeathForceForceMax. One definition, two functions: its dynamic initializer 0x142a1d360 and its atexit
// destructor 0x142b96f70.
SettingT<GameSettingCollection> fDeathForceForceMax("fDeathForceForceMax", 85.0f);

// @f4 0x142a1d3d0
// src: PC_PDB_2019 0x142a1d3d0: fDeathForceForceMin. One definition, two functions: its dynamic initializer 0x142a1d3d0 and its atexit
// destructor 0x142b96fb0.
SettingT<GameSettingCollection> fDeathForceForceMin("fDeathForceForceMin", 35.0f);

// @f4 0x142a1d440
// src: PC_PDB_2019 0x142a1d440: fDeathForceMassBase. One definition, two functions: its dynamic initializer 0x142a1d440 and its atexit
// destructor 0x142b96ff0.
SettingT<GameSettingCollection> fDeathForceMassBase("fDeathForceMassBase", 3.0f);

// @f4 0x142a1d4b0
// src: PC_PDB_2019 0x142a1d4b0: fDeathForceMassMult. One definition, two functions: its dynamic initializer 0x142a1d4b0 and its atexit
// destructor 0x142b97030.
SettingT<GameSettingCollection> fDeathForceMassMult("fDeathForceMassMult", 0.15f);

// @f4 0x142a1d520
// src: PC_PDB_2019 0x142a1d520: fDeathForceRangedDamageMax. One definition, two functions: its dynamic initializer 0x142a1d520 and its atexit
// destructor 0x142b97070.
SettingT<GameSettingCollection> fDeathForceRangedDamageMax("fDeathForceRangedDamageMax", 10.0f);

// @f4 0x142a1d600
// src: PC_PDB_2019 0x142a1d600: fDeathForceRangedForceMax. One definition, two functions: its dynamic initializer 0x142a1d600 and its atexit
// destructor 0x142b970f0.
SettingT<GameSettingCollection> fDeathForceRangedForceMax("fDeathForceRangedForceMax", 40.0f);

// @f4 0x142a1d670
// src: PC_PDB_2019 0x142a1d670: fDeathForceRangedForceMin. One definition, two functions: its dynamic initializer 0x142a1d670 and its atexit
// destructor 0x142b97130.
SettingT<GameSettingCollection> fDeathForceRangedForceMin("fDeathForceRangedForceMin", 20.0f);

// @f4 0x142a1d6e0
// src: PC_PDB_2019 0x142a1d6e0: fDeathForceSpellImpactMult. One definition, two functions: its dynamic initializer 0x142a1d6e0 and its atexit
// destructor 0x142b97170.
SettingT<GameSettingCollection> fDeathForceSpellImpactMult("fDeathForceSpellImpactMult", 2.0f);

// @f4 0x142a1d750
// src: PC_PDB_2019 0x142a1d750: fDebrisFadeTime. One definition, two functions: its dynamic initializer 0x142a1d750 and its atexit
// destructor 0x142b971b0.
SettingT<GameSettingCollection> fDebrisFadeTime("fDebrisFadeTime", 1.0f);

// @f4 0x142a1d7c0
// src: PC_PDB_2019 0x142a1d7c0: fDecapitateBloodTime. One definition, two functions: its dynamic initializer 0x142a1d7c0 and its atexit
// destructor 0x142b971f0.
SettingT<GameSettingCollection> fDecapitateBloodTime("fDecapitateBloodTime", 5.0f);

// @f4 0x142a1d830
// src: PC_PDB_2019 0x142a1d830: fDetectionEventExpireTime. One definition, two functions: its dynamic initializer 0x142a1d830 and its atexit
// destructor 0x142b97230.
SettingT<GameSettingCollection> fDetectionEventExpireTime("fDetectionEventExpireTime", 2.5f);

// @f4 0x142a1d910
// src: PC_PDB_2019 0x142a1d910: fDispRangeMaxRangeMult. One definition, two functions: its dynamic initializer 0x142a1d910 and its atexit
// destructor 0x142b972b0.
SettingT<GameSettingCollection> fDispRangeMaxRangeMult("fDispRangeMaxRangeMult", 0.0f);

// @f4 0x142a1dd00
// src: PC_PDB_2019 0x142a1dd00: fEnergyArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a1dd00 and its atexit
// destructor 0x142b974f0.
SettingT<GameSettingCollection> fEnergyArmorDmgReductionExp("fEnergyArmorDmgReductionExp", 0.5f);

// @f4 0x142a1dde0
// src: PC_PDB_2019 0x142a1dde0: fEnergyDamageBase. One definition, two functions: its dynamic initializer 0x142a1dde0 and its atexit
// destructor 0x142b97570.
SettingT<GameSettingCollection> fEnergyDamageBase("fEnergyDamageBase", 0.0f);

// @f4 0x142a1de50
// src: PC_PDB_2019 0x142a1de50: fEnergyDamageFactor. One definition, two functions: its dynamic initializer 0x142a1de50 and its atexit
// destructor 0x142b975b0.
SettingT<GameSettingCollection> fEnergyDamageFactor("fEnergyDamageFactor", 1.0f);

// @f4 0x142a1dec0
// src: PC_PDB_2019 0x142a1dec0: fEnergyMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a1dec0 and its atexit
// destructor 0x142b975f0.
SettingT<GameSettingCollection> fEnergyMaxDamageReduction("fEnergyMaxDamageReduction", 0.85f);

// @f4 0x142a1df30
// src: PC_PDB_2019 0x142a1df30: fEnergyMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a1df30 and its atexit
// destructor 0x142b97630.
SettingT<GameSettingCollection> fEnergyMinDamageReduction("fEnergyMinDamageReduction", 0.01f);

// @f4 0x142a1dfa0
// src: PC_PDB_2019 0x142a1dfa0: fExplodeLimbRemovalDelay. One definition, two functions: its dynamic initializer 0x142a1dfa0 and its atexit
// destructor 0x142b97670.
SettingT<GameSettingCollection> fExplodeLimbRemovalDelay("fExplodeLimbRemovalDelay", 0.25f);

// @f4 0x142a1e010
// src: PC_PDB_2019 0x142a1e010: fExplodeLimbRemovalDelayVATS. One definition, two functions: its dynamic initializer 0x142a1e010 and its atexit
// destructor 0x142b976b0.
SettingT<GameSettingCollection> fExplodeLimbRemovalDelayVATS("fExplodeLimbRemovalDelayVATS", 0.25f);

// @f4 0x142a1e080
// src: PC_PDB_2019 0x142a1e080: fExplosiveProjectileBlockedResetTime. One definition, two functions: its dynamic initializer 0x142a1e080 and its atexit
// destructor 0x142b976f0.
SettingT<GameSettingCollection> fExplosiveProjectileBlockedResetTime("fExplosiveProjectileBlockedResetTime", 5.0f);

// @f4 0x142a1e0f0
// src: PC_PDB_2019 0x142a1e0f0: fExplosiveProjectileBlockedWaitTime. One definition, two functions: its dynamic initializer 0x142a1e0f0 and its atexit
// destructor 0x142b97730.
SettingT<GameSettingCollection> fExplosiveProjectileBlockedWaitTime("fExplosiveProjectileBlockedWaitTime", 2.5f);

// @f4 0x142a1e160
// src: PC_PDB_2019 0x142a1e160: fFireArmorBase. One definition, two functions: its dynamic initializer 0x142a1e160 and its atexit
// destructor 0x142b97770.
SettingT<GameSettingCollection> fFireArmorBase("fFireArmorBase", 0.0f);

// @f4 0x142a1e1d0
// src: PC_PDB_2019 0x142a1e1d0: fFireArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a1e1d0 and its atexit
// destructor 0x142b977b0.
SettingT<GameSettingCollection> fFireArmorDmgReductionExp("fFireArmorDmgReductionExp", 0.5f);

// @f4 0x142a1e240
// src: PC_PDB_2019 0x142a1e240: fFireArmorFactor. One definition, two functions: its dynamic initializer 0x142a1e240 and its atexit
// destructor 0x142b977f0.
SettingT<GameSettingCollection> fFireArmorFactor("fFireArmorFactor", 1.0f);

// @f4 0x142a1e2b0
// src: PC_PDB_2019 0x142a1e2b0: fFireDamageBase. One definition, two functions: its dynamic initializer 0x142a1e2b0 and its atexit
// destructor 0x142b97830.
SettingT<GameSettingCollection> fFireDamageBase("fFireDamageBase", 0.0f);

// @f4 0x142a1e320
// src: PC_PDB_2019 0x142a1e320: fFireDamageFactor. One definition, two functions: its dynamic initializer 0x142a1e320 and its atexit
// destructor 0x142b97870.
SettingT<GameSettingCollection> fFireDamageFactor("fFireDamageFactor", 1.0f);

// @f4 0x142a1e390
// src: PC_PDB_2019 0x142a1e390: fFireMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a1e390 and its atexit
// destructor 0x142b978b0.
SettingT<GameSettingCollection> fFireMaxDamageReduction("fFireMaxDamageReduction", 0.85f);

// @f4 0x142a1e400
// src: PC_PDB_2019 0x142a1e400: fFireMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a1e400 and its atexit
// destructor 0x142b978f0.
SettingT<GameSettingCollection> fFireMinDamageReduction("fFireMinDamageReduction", 0.01f);

// @f4 0x142a1e470
// src: PC_PDB_2019 0x142a1e470: fFleeDistanceExterior. One definition, two functions: its dynamic initializer 0x142a1e470 and its atexit
// destructor 0x142b97930.
SettingT<GameSettingCollection> fFleeDistanceExterior("fFleeDistanceExterior", 2000.0f);

// @f4 0x142a1e4e0
// src: PC_PDB_2019 0x142a1e4e0: fFleeDistanceInterior. One definition, two functions: its dynamic initializer 0x142a1e4e0 and its atexit
// destructor 0x142b97970.
SettingT<GameSettingCollection> fFleeDistanceInterior("fFleeDistanceInterior", 300.0f);

// @f4 0x142a1e550
// src: PC_PDB_2019 0x142a1e550: fFleeDoneDistanceExterior. One definition, two functions: its dynamic initializer 0x142a1e550 and its atexit
// destructor 0x142b979b0.
SettingT<GameSettingCollection> fFleeDoneDistanceExterior("fFleeDoneDistanceExterior", 2500.0f);

// @f4 0x142a1e5c0
// src: PC_PDB_2019 0x142a1e5c0: fFleeDoneDistanceInterior. One definition, two functions: its dynamic initializer 0x142a1e5c0 and its atexit
// destructor 0x142b979f0.
SettingT<GameSettingCollection> fFleeDoneDistanceInterior("fFleeDoneDistanceInterior", 600.0f);

// @f4 0x142a1e630
// src: PC_PDB_2019 0x142a1e630: fFrostArmorBase. One definition, two functions: its dynamic initializer 0x142a1e630 and its atexit
// destructor 0x142b97a30.
SettingT<GameSettingCollection> fFrostArmorBase("fFrostArmorBase", 0.0f);

// @f4 0x142a1e6a0
// src: PC_PDB_2019 0x142a1e6a0: fFrostArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a1e6a0 and its atexit
// destructor 0x142b97a70.
SettingT<GameSettingCollection> fFrostArmorDmgReductionExp("fFrostArmorDmgReductionExp", 0.5f);

// @f4 0x142a1e710
// src: PC_PDB_2019 0x142a1e710: fFrostArmorFactor. One definition, two functions: its dynamic initializer 0x142a1e710 and its atexit
// destructor 0x142b97ab0.
SettingT<GameSettingCollection> fFrostArmorFactor("fFrostArmorFactor", 1.0f);

// @f4 0x142a1e780
// src: PC_PDB_2019 0x142a1e780: fFrostDamageBase. One definition, two functions: its dynamic initializer 0x142a1e780 and its atexit
// destructor 0x142b97af0.
SettingT<GameSettingCollection> fFrostDamageBase("fFrostDamageBase", 0.0f);

// @f4 0x142a1e7f0
// src: PC_PDB_2019 0x142a1e7f0: fFrostDamageFactor. One definition, two functions: its dynamic initializer 0x142a1e7f0 and its atexit
// destructor 0x142b97b30.
SettingT<GameSettingCollection> fFrostDamageFactor("fFrostDamageFactor", 1.0f);

// @f4 0x142a1e860
// src: PC_PDB_2019 0x142a1e860: fFrostMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a1e860 and its atexit
// destructor 0x142b97b70.
SettingT<GameSettingCollection> fFrostMaxDamageReduction("fFrostMaxDamageReduction", 0.85f);

// @f4 0x142a1e8d0
// src: PC_PDB_2019 0x142a1e8d0: fFrostMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a1e8d0 and its atexit
// destructor 0x142b97bb0.
SettingT<GameSettingCollection> fFrostMinDamageReduction("fFrostMinDamageReduction", 0.01f);

// @f4 0x142a1e940
// src: PC_PDB_2019 0x142a1e940: fGetHitPainMult. One definition, two functions: its dynamic initializer 0x142a1e940 and its atexit
// destructor 0x142b97bf0.
SettingT<GameSettingCollection> fGetHitPainMult("fGetHitPainMult", 1.5f);

// @f4 0x142a1e9b0
// src: PC_PDB_2019 0x142a1e9b0: fGrenadeAgeMax. One definition, two functions: its dynamic initializer 0x142a1e9b0 and its atexit
// destructor 0x142b97c30.
SettingT<GameSettingCollection> fGrenadeAgeMax("fGrenadeAgeMax", 90.0f);

// @f4 0x142a1ea20
// src: PC_PDB_2019 0x142a1ea20: fGrenadeAngularDamping. One definition, two functions: its dynamic initializer 0x142a1ea20 and its atexit
// destructor 0x142b97c70.
SettingT<GameSettingCollection> fGrenadeAngularDamping("fGrenadeAngularDamping", 3.0f);

// @f4 0x142a1ea90
// src: PC_PDB_2019 0x142a1ea90: fGrenadeAngularVelocityMax. One definition, two functions: its dynamic initializer 0x142a1ea90 and its atexit
// destructor 0x142b97cb0.
SettingT<GameSettingCollection> fGrenadeAngularVelocityMax("fGrenadeAngularVelocityMax", 1024.0f);

// @f4 0x142a1eb00
// src: PC_PDB_2019 0x142a1eb00: fGrenadeAngularVelocityMin. One definition, two functions: its dynamic initializer 0x142a1eb00 and its atexit
// destructor 0x142b97cf0.
SettingT<GameSettingCollection> fGrenadeAngularVelocityMin("fGrenadeAngularVelocityMin", 256.0f);

// @f4 0x142a1eb70
// src: PC_PDB_2019 0x142a1eb70: fGrenadeFriction. One definition, two functions: its dynamic initializer 0x142a1eb70 and its atexit
// destructor 0x142b97d30.
SettingT<GameSettingCollection> fGrenadeFriction("fGrenadeFriction", 0.0f);

// @f4 0x142a1ec50
// src: PC_PDB_2019 0x142a1ec50: fGrenadeInitialAngularDamping. One definition, two functions: its dynamic initializer 0x142a1ec50 and its atexit
// destructor 0x142b97db0.
SettingT<GameSettingCollection> fGrenadeInitialAngularDamping("fGrenadeInitialAngularDamping", -1.0f);

// @f4 0x142a1eda0
// src: PC_PDB_2019 0x142a1eda0: fGrenadeRestitution. One definition, two functions: its dynamic initializer 0x142a1eda0 and its atexit
// destructor 0x142b97e70.
SettingT<GameSettingCollection> fGrenadeRestitution("fGrenadeRestitution", 0.0f);

// @f4 0x142a1ee10
// src: PC_PDB_2019 0x142a1ee10: fGrenadeThrowHitFractionThreshold. One definition, two functions: its dynamic initializer 0x142a1ee10 and its atexit
// destructor 0x142b97eb0.
SettingT<GameSettingCollection> fGrenadeThrowHitFractionThreshold("fGrenadeThrowHitFractionThreshold", 0.8f);

// @f4 0x142a1ef60
// src: PC_PDB_2019 0x142a1ef60: fGunDownCollisionRadiusUp. One definition, two functions: its dynamic initializer 0x142a1ef60 and its atexit
// destructor 0x142b97f70.
SettingT<GameSettingCollection> fGunDownCollisionRadiusUp("fGunDownCollisionRadiusUp", 2.0f);

// @f4 0x142a1f120
// src: PC_PDB_2019 0x142a1f120: fGunDownRetryTime. One definition, two functions: its dynamic initializer 0x142a1f120 and its atexit
// destructor 0x142b98070.
SettingT<GameSettingCollection> fGunDownRetryTime("fGunDownRetryTime", 1.0f);

// @f4 0x142a1f190
// src: PC_PDB_2019 0x142a1f190: fGunDownUpdateTimeDown. One definition, two functions: its dynamic initializer 0x142a1f190 and its atexit
// destructor 0x142b980b0.
SettingT<GameSettingCollection> fGunDownUpdateTimeDown("fGunDownUpdateTimeDown", 1.5f);

// @f4 0x142a1f200
// src: PC_PDB_2019 0x142a1f200: fGunDownUpdateTimeUp. One definition, two functions: its dynamic initializer 0x142a1f200 and its atexit
// destructor 0x142b980f0.
SettingT<GameSettingCollection> fGunDownUpdateTimeUp("fGunDownUpdateTimeUp", 0.1f);

// @f4 0x142a1f270
// src: PC_PDB_2019 0x142a1f270: fGunParticleCameraDistance. One definition, two functions: its dynamic initializer 0x142a1f270 and its atexit
// destructor 0x142b98130.
SettingT<GameSettingCollection> fGunParticleCameraDistance("fGunParticleCameraDistance", 1024.0f);

// @f4 0x142a1f2e0
// src: PC_PDB_2019 0x142a1f2e0: fGunPlayerRelaxedWaitTime. One definition, two functions: its dynamic initializer 0x142a1f2e0 and its atexit
// destructor 0x142b98170.
SettingT<GameSettingCollection> fGunPlayerRelaxedWaitTime("fGunPlayerRelaxedWaitTime", 6.0f);

// @f4 0x142a1f350
// src: PC_PDB_2019 0x142a1f350: fGunReferenceSkill. One definition, two functions: its dynamic initializer 0x142a1f350 and its atexit
// destructor 0x142b981b0.
SettingT<GameSettingCollection> fGunReferenceSkill("fGunReferenceSkill", 0.0f);

// @f4 0x142a1f3c0
// src: PC_PDB_2019 0x142a1f3c0: fGunRelaxedWaitTime. One definition, two functions: its dynamic initializer 0x142a1f3c0 and its atexit
// destructor 0x142b981f0.
SettingT<GameSettingCollection> fGunRelaxedWaitTime("fGunRelaxedWaitTime", 2.5f);

// @f4 0x142a1f430
// src: PC_PDB_2019 0x142a1f430: fGunShellCameraDistance. One definition, two functions: its dynamic initializer 0x142a1f430 and its atexit
// destructor 0x142b98230.
SettingT<GameSettingCollection> fGunShellCameraDistance("fGunShellCameraDistance", 512.0f);

// @f4 0x142a1f4a0
// src: PC_PDB_2019 0x142a1f4a0: fGunShellDirectionRandomize. One definition, two functions: its dynamic initializer 0x142a1f4a0 and its atexit
// destructor 0x142b98270.
SettingT<GameSettingCollection> fGunShellDirectionRandomize("fGunShellDirectionRandomize", 0.1f);

// @f4 0x142a1f510
// src: PC_PDB_2019 0x142a1f510: fGunShellEjectSpeed. One definition, two functions: its dynamic initializer 0x142a1f510 and its atexit
// destructor 0x142b982b0.
SettingT<GameSettingCollection> fGunShellEjectSpeed("fGunShellEjectSpeed", 100.0f);

// @f4 0x142a1f580
// src: PC_PDB_2019 0x142a1f580: fGunShellLifetime. One definition, two functions: its dynamic initializer 0x142a1f580 and its atexit
// destructor 0x142b982f0.
SettingT<GameSettingCollection> fGunShellLifetime("fGunShellLifetime", 5.0f);

// @f4 0x142a1f5f0
// src: PC_PDB_2019 0x142a1f5f0: fGunShellRotateRandomize. One definition, two functions: its dynamic initializer 0x142a1f5f0 and its atexit
// destructor 0x142b98330.
SettingT<GameSettingCollection> fGunShellRotateRandomize("fGunShellRotateRandomize", 0.1f);

// @f4 0x142a1f660
// src: PC_PDB_2019 0x142a1f660: fGunShellRotateSpeed. One definition, two functions: its dynamic initializer 0x142a1f660 and its atexit
// destructor 0x142b98370.
SettingT<GameSettingCollection> fGunShellRotateSpeed("fGunShellRotateSpeed", 300.0f);

// @f4 0x142a1f6d0
// src: PC_PDB_2019 0x142a1f6d0: fHandDamageSkillBase. One definition, two functions: its dynamic initializer 0x142a1f6d0 and its atexit
// destructor 0x142b983b0.
SettingT<GameSettingCollection> fHandDamageSkillBase("fHandDamageSkillBase", 0.0f);

// @f4 0x142a1f740
// src: PC_PDB_2019 0x142a1f740: fHandDamageSkillMult. One definition, two functions: its dynamic initializer 0x142a1f740 and its atexit
// destructor 0x142b983f0.
SettingT<GameSettingCollection> fHandDamageSkillMult("fHandDamageSkillMult", 1.0f);

// @f4 0x142a1f7b0
// src: PC_PDB_2019 0x142a1f7b0: fHandDamageStrengthBase. One definition, two functions: its dynamic initializer 0x142a1f7b0 and its atexit
// destructor 0x142b98430.
SettingT<GameSettingCollection> fHandDamageStrengthBase("fHandDamageStrengthBase", 0.0f);

// @f4 0x142a1f820
// src: PC_PDB_2019 0x142a1f820: fHandDamageStrengthMult. One definition, two functions: its dynamic initializer 0x142a1f820 and its atexit
// destructor 0x142b98470.
SettingT<GameSettingCollection> fHandDamageStrengthMult("fHandDamageStrengthMult", 0.75f);

// @f4 0x142a1f890
// src: PC_PDB_2019 0x142a1f890: fHandHealthMax. One definition, two functions: its dynamic initializer 0x142a1f890 and its atexit
// destructor 0x142b984b0.
SettingT<GameSettingCollection> fHandHealthMax("fHandHealthMax", 20.0f);

// @f4 0x142a1f900
// src: PC_PDB_2019 0x142a1f900: fHandHealthMin. One definition, two functions: its dynamic initializer 0x142a1f900 and its atexit
// destructor 0x142b984f0.
SettingT<GameSettingCollection> fHandHealthMin("fHandHealthMin", 1.0f);

// @f4 0x142a1f970
// src: PC_PDB_2019 0x142a1f970: fHandReachDefault. One definition, two functions: its dynamic initializer 0x142a1f970 and its atexit
// destructor 0x142b98530.
SettingT<GameSettingCollection> fHandReachDefault("fHandReachDefault", 64.0f);

// @f4 0x142a1f9e0
// src: PC_PDB_2019 0x142a1f9e0: fHitReactionTimer. One definition, two functions: its dynamic initializer 0x142a1f9e0 and its atexit
// destructor 0x142b98570.
SettingT<GameSettingCollection> fHitReactionTimer("fHitReactionTimer", 0.2f);

// @f4 0x142a1fa50
// src: PC_PDB_2019 0x142a1fa50: fHomingTargetExpireSec. One definition, two functions: its dynamic initializer 0x142a1fa50 and its atexit
// destructor 0x142b985b0.
SettingT<GameSettingCollection> fHomingTargetExpireSec("fHomingTargetExpireSec", 5.0f);

// @f4 0x142a1fac0
// src: PC_PDB_2019 0x142a1fac0: fIronSightsDOFMaxDist. One definition, two functions: its dynamic initializer 0x142a1fac0 and its atexit
// destructor 0x142b985f0.
SettingT<GameSettingCollection> fIronSightsDOFMaxDist("fIronSightsDOFMaxDist", 4000.0f);

// @f4 0x142a1fb30
// src: PC_PDB_2019 0x142a1fb30: fIronSightsDOFMinMult. One definition, two functions: its dynamic initializer 0x142a1fb30 and its atexit
// destructor 0x142b98630.
SettingT<GameSettingCollection> fIronSightsDOFMinMult("fIronSightsDOFMinMult", 0.125f);

// @f4 0x142a1fba0
// src: PC_PDB_2019 0x142a1fba0: fIronSightsDOFRange. One definition, two functions: its dynamic initializer 0x142a1fba0 and its atexit
// destructor 0x142b98670.
SettingT<GameSettingCollection> fIronSightsDOFRange("fIronSightsDOFRange", 1200.0f);

// @f4 0x142a1fc10
// src: PC_PDB_2019 0x142a1fc10: fIronSightsDOFRateOfChange. One definition, two functions: its dynamic initializer 0x142a1fc10 and its atexit
// destructor 0x142b986b0.
SettingT<GameSettingCollection> fIronSightsDOFRateOfChange("fIronSightsDOFRateOfChange", 7000.0f);

// @f4 0x142a1fc80
// src: PC_PDB_2019 0x142a1fc80: fIronSightsDOFStrength. One definition, two functions: its dynamic initializer 0x142a1fc80 and its atexit
// destructor 0x142b986f0.
SettingT<GameSettingCollection> fIronSightsDOFStrength("fIronSightsDOFStrength", 0.5f);

// @f4 0x142a1fcf0
// src: PC_PDB_2019 0x142a1fcf0: fIronSightsGunMotionBlur. One definition, two functions: its dynamic initializer 0x142a1fcf0 and its atexit
// destructor 0x142b98730.
SettingT<GameSettingCollection> fIronSightsGunMotionBlur("fIronSightsGunMotionBlur", 0.1f);

// @f4 0x142a1fd60
// src: PC_PDB_2019 0x142a1fd60: fIronSightsMotionBlur. One definition, two functions: its dynamic initializer 0x142a1fd60 and its atexit
// destructor 0x142b98770.
SettingT<GameSettingCollection> fIronSightsMotionBlur("fIronSightsMotionBlur", 0.15f);

// @f4 0x142a1fdd0
// src: PC_PDB_2019 0x142a1fdd0: fKillCamBaseOdds. One definition, two functions: its dynamic initializer 0x142a1fdd0 and its atexit
// destructor 0x142b987b0.
SettingT<GameSettingCollection> fKillCamBaseOdds("fKillCamBaseOdds", 0.1f);

// @f4 0x142a1fe40
// src: PC_PDB_2019 0x142a1fe40: fKillCamLevelBias. One definition, two functions: its dynamic initializer 0x142a1fe40 and its atexit
// destructor 0x142b987f0.
SettingT<GameSettingCollection> fKillCamLevelBias("fKillCamLevelBias", 0.01f);

// @f4 0x142a1feb0
// src: PC_PDB_2019 0x142a1feb0: fKillCamLevelFactor. One definition, two functions: its dynamic initializer 0x142a1feb0 and its atexit
// destructor 0x142b98830.
SettingT<GameSettingCollection> fKillCamLevelFactor("fKillCamLevelFactor", 0.5f);

// @f4 0x142a1ff20
// src: PC_PDB_2019 0x142a1ff20: fKillCamLevelMaxBias. One definition, two functions: its dynamic initializer 0x142a1ff20 and its atexit
// destructor 0x142b98870.
SettingT<GameSettingCollection> fKillCamLevelMaxBias("fKillCamLevelMaxBias", 0.1f);

// @f4 0x142a1ff90
// src: PC_PDB_2019 0x142a1ff90: fKillMoveMaxDuration. One definition, two functions: its dynamic initializer 0x142a1ff90 and its atexit
// destructor 0x142b988b0.
SettingT<GameSettingCollection> fKillMoveMaxDuration("fKillMoveMaxDuration", 10.0f);

// @f4 0x142a20000
// src: PC_PDB_2019 0x142a20000: fKnockbackAgilBase. One definition, two functions: its dynamic initializer 0x142a20000 and its atexit
// destructor 0x142b988f0.
SettingT<GameSettingCollection> fKnockbackAgilBase("fKnockbackAgilBase", 1.0f);

// @f4 0x142a20070
// src: PC_PDB_2019 0x142a20070: fKnockbackAgilMult. One definition, two functions: its dynamic initializer 0x142a20070 and its atexit
// destructor 0x142b98930.
SettingT<GameSettingCollection> fKnockbackAgilMult("fKnockbackAgilMult", -0.008f);

// @f4 0x142a200e0
// src: PC_PDB_2019 0x142a200e0: fKnockbackDamageBase. One definition, two functions: its dynamic initializer 0x142a200e0 and its atexit
// destructor 0x142b98970.
SettingT<GameSettingCollection> fKnockbackDamageBase("fKnockbackDamageBase", 50.0f);

// @f4 0x142a20150
// src: PC_PDB_2019 0x142a20150: fKnockbackDamageMult. One definition, two functions: its dynamic initializer 0x142a20150 and its atexit
// destructor 0x142b989b0.
SettingT<GameSettingCollection> fKnockbackDamageMult("fKnockbackDamageMult", 10.0f);

// @f4 0x142a201c0
// src: PC_PDB_2019 0x142a201c0: fKnockbackForceMax. One definition, two functions: its dynamic initializer 0x142a201c0 and its atexit
// destructor 0x142b989f0.
SettingT<GameSettingCollection> fKnockbackForceMax("fKnockbackForceMax", 512.0f);

// @f4 0x142a202a0
// src: PC_PDB_2019 0x142a202a0: fKnockdownAgilBase. One definition, two functions: its dynamic initializer 0x142a202a0 and its atexit
// destructor 0x142b98a70.
SettingT<GameSettingCollection> fKnockdownAgilBase("fKnockdownAgilBase", 0.0f);

// @f4 0x142a20310
// src: PC_PDB_2019 0x142a20310: fKnockdownAgilMult. One definition, two functions: its dynamic initializer 0x142a20310 and its atexit
// destructor 0x142b98ab0.
SettingT<GameSettingCollection> fKnockdownAgilMult("fKnockdownAgilMult", 1.0f);

// @f4 0x142a20380
// src: PC_PDB_2019 0x142a20380: fKnockdownBaseHealthThreshold. One definition, two functions: its dynamic initializer 0x142a20380 and its atexit
// destructor 0x142b98af0.
SettingT<GameSettingCollection> fKnockdownBaseHealthThreshold("fKnockdownBaseHealthThreshold", 75.0f);

// @f4 0x142a203f0
// src: PC_PDB_2019 0x142a203f0: fKnockdownChance. One definition, two functions: its dynamic initializer 0x142a203f0 and its atexit
// destructor 0x142b98b30.
SettingT<GameSettingCollection> fKnockdownChance("fKnockdownChance", 0.25f);

// @f4 0x142a20460
// src: PC_PDB_2019 0x142a20460: fKnockdownCurrentHealthThreshold. One definition, two functions: its dynamic initializer 0x142a20460 and its atexit
// destructor 0x142b98b70.
SettingT<GameSettingCollection> fKnockdownCurrentHealthThreshold("fKnockdownCurrentHealthThreshold", 25.0f);

// @f4 0x142a204d0
// src: PC_PDB_2019 0x142a204d0: fKnockdownDamageBase. One definition, two functions: its dynamic initializer 0x142a204d0 and its atexit
// destructor 0x142b98bb0.
SettingT<GameSettingCollection> fKnockdownDamageBase("fKnockdownDamageBase", 0.0f);

// @f4 0x142a20540
// src: PC_PDB_2019 0x142a20540: fKnockdownDamageMult. One definition, two functions: its dynamic initializer 0x142a20540 and its atexit
// destructor 0x142b98bf0.
SettingT<GameSettingCollection> fKnockdownDamageMult("fKnockdownDamageMult", 0.3f);

// @f4 0x142a205b0
// src: PC_PDB_2019 0x142a205b0: fLargeProjectilePickBufferSize. One definition, two functions: its dynamic initializer 0x142a205b0 and its atexit
// destructor 0x142b98c30.
SettingT<GameSettingCollection> fLargeProjectilePickBufferSize("fLargeProjectilePickBufferSize", 4.0f);

// @f4 0x142a20620
// src: PC_PDB_2019 0x142a20620: fLargeProjectileSize. One definition, two functions: its dynamic initializer 0x142a20620 and its atexit
// destructor 0x142b98c70.
SettingT<GameSettingCollection> fLargeProjectileSize("fLargeProjectileSize", 5.0f);

// @f4 0x142a20690
// src: PC_PDB_2019 0x142a20690: fLimbArmorBase. One definition, two functions: its dynamic initializer 0x142a20690 and its atexit
// destructor 0x142b98cb0.
SettingT<GameSettingCollection> fLimbArmorBase("fLimbArmorBase", 0.0f);

// @f4 0x142a20700
// src: PC_PDB_2019 0x142a20700: fLimbArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a20700 and its atexit
// destructor 0x142b98cf0.
SettingT<GameSettingCollection> fLimbArmorDmgReductionExp("fLimbArmorDmgReductionExp", 0.5f);

// @f4 0x142a20770
// src: PC_PDB_2019 0x142a20770: fLimbArmorFactor. One definition, two functions: its dynamic initializer 0x142a20770 and its atexit
// destructor 0x142b98d30.
SettingT<GameSettingCollection> fLimbArmorFactor("fLimbArmorFactor", 1.0f);

// @f4 0x142a207e0
// src: PC_PDB_2019 0x142a207e0: fLimbDamageBase. One definition, two functions: its dynamic initializer 0x142a207e0 and its atexit
// destructor 0x142b98d70.
SettingT<GameSettingCollection> fLimbDamageBase("fLimbDamageBase", 0.0f);

// @f4 0x142a20850
// src: PC_PDB_2019 0x142a20850: fLimbDamageFactor. One definition, two functions: its dynamic initializer 0x142a20850 and its atexit
// destructor 0x142b98db0.
SettingT<GameSettingCollection> fLimbDamageFactor("fLimbDamageFactor", 0.25f);

// @f4 0x142a208c0
// src: PC_PDB_2019 0x142a208c0: fLimbMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a208c0 and its atexit
// destructor 0x142b98df0.
SettingT<GameSettingCollection> fLimbMaxDamageReduction("fLimbMaxDamageReduction", 0.85f);

// @f4 0x142a20930
// src: PC_PDB_2019 0x142a20930: fLimbMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a20930 and its atexit
// destructor 0x142b98e30.
SettingT<GameSettingCollection> fLimbMinDamageReduction("fLimbMinDamageReduction", 0.01f);

// @f4 0x142a209e0
// src: PC_PDB_2019 0x142a209e0: fMeleeMovementRestrictionsUpdateTime. One definition, two functions: its dynamic initializer 0x142a209e0 and its atexit
// destructor 0x142b98e70.
SettingT<GameSettingCollection> fMeleeMovementRestrictionsUpdateTime("fMeleeMovementRestrictionsUpdateTime", 1.0f);

// @f4 0x142a20a50
// src: PC_PDB_2019 0x142a20a50: fMeleeSweepViewAngleMult. One definition, two functions: its dynamic initializer 0x142a20a50 and its atexit
// destructor 0x142b98eb0.
SettingT<GameSettingCollection> fMeleeSweepViewAngleMult("fMeleeSweepViewAngleMult", 2.0f);

// @f4 0x142a20ac0
// src: PC_PDB_2019 0x142a20ac0: fMineAgeMax. One definition, two functions: its dynamic initializer 0x142a20ac0 and its atexit
// destructor 0x142b98ef0.
SettingT<GameSettingCollection> fMineAgeMax("fMineAgeMax", 0.0f);

// @f4 0x142a20b30
// src: PC_PDB_2019 0x142a20b30: fMineAngularDamping. One definition, two functions: its dynamic initializer 0x142a20b30 and its atexit
// destructor 0x142b98f30.
SettingT<GameSettingCollection> fMineAngularDamping("fMineAngularDamping", 10.0f);

// @f4 0x142a20ba0
// src: PC_PDB_2019 0x142a20ba0: fMineExteriorRadiusMult. One definition, two functions: its dynamic initializer 0x142a20ba0 and its atexit
// destructor 0x142b98f70.
SettingT<GameSettingCollection> fMineExteriorRadiusMult("fMineExteriorRadiusMult", 1.0f);

// @f4 0x142a20c10
// src: PC_PDB_2019 0x142a20c10: fMineLinearDamping. One definition, two functions: its dynamic initializer 0x142a20c10 and its atexit
// destructor 0x142b98fb0.
SettingT<GameSettingCollection> fMineLinearDamping("fMineLinearDamping", 0.75f);

// @f4 0x142a20c80
// src: PC_PDB_2019 0x142a20c80: fMinesBlinkFast. One definition, two functions: its dynamic initializer 0x142a20c80 and its atexit
// destructor 0x142b98ff0.
SettingT<GameSettingCollection> fMinesBlinkFast("fMinesBlinkFast", 0.1f);

// @f4 0x142a20cf0
// src: PC_PDB_2019 0x142a20cf0: fMinesBlinkMax. One definition, two functions: its dynamic initializer 0x142a20cf0 and its atexit
// destructor 0x142b99030.
SettingT<GameSettingCollection> fMinesBlinkMax("fMinesBlinkMax", 2.0f);

// @f4 0x142a20d60
// src: PC_PDB_2019 0x142a20d60: fMinesBlinkSlow. One definition, two functions: its dynamic initializer 0x142a20d60 and its atexit
// destructor 0x142b99070.
SettingT<GameSettingCollection> fMinesBlinkSlow("fMinesBlinkSlow", 0.25f);

// @f4 0x142a20e40
// src: PC_PDB_2019 0x142a20e40: fMissileIgnoreNearCollisionDist. One definition, two functions: its dynamic initializer 0x142a20e40 and its atexit
// destructor 0x142b990f0.
SettingT<GameSettingCollection> fMissileIgnoreNearCollisionDist("fMissileIgnoreNearCollisionDist", 300.0f);

// @f4 0x142a20eb0
// src: PC_PDB_2019 0x142a20eb0: fMissileSeekStrength. One definition, two functions: its dynamic initializer 0x142a20eb0 and its atexit
// destructor 0x142b99130.
SettingT<GameSettingCollection> fMissileSeekStrength("fMissileSeekStrength", 0.00084f);

// @f4 0x142a20f20
// src: PC_PDB_2019 0x142a20f20: fMotionBlur. One definition, two functions: its dynamic initializer 0x142a20f20 and its atexit
// destructor 0x142b99170.
SettingT<GameSettingCollection> fMotionBlur("fMotionBlur", 0.0f);

// @f4 0x142a20f90
// src: PC_PDB_2019 0x142a20f90: fMovementNearTargetAvoidCost. One definition, two functions: its dynamic initializer 0x142a20f90 and its atexit
// destructor 0x142b991b0.
SettingT<GameSettingCollection> fMovementNearTargetAvoidCost("fMovementNearTargetAvoidCost", 25.0f);

// @f4 0x142a21000
// src: PC_PDB_2019 0x142a21000: fMovementNearTargetAvoidRadius. One definition, two functions: its dynamic initializer 0x142a21000 and its atexit
// destructor 0x142b991f0.
SettingT<GameSettingCollection> fMovementNearTargetAvoidRadius("fMovementNearTargetAvoidRadius", 64.0f);

// @f4 0x142a21070
// src: PC_PDB_2019 0x142a21070: fMovementTargetAvoidCost. One definition, two functions: its dynamic initializer 0x142a21070 and its atexit
// destructor 0x142b99230.
SettingT<GameSettingCollection> fMovementTargetAvoidCost("fMovementTargetAvoidCost", 25.0f);

// @f4 0x142a210e0
// src: PC_PDB_2019 0x142a210e0: fMovementTargetAvoidRadius. One definition, two functions: its dynamic initializer 0x142a210e0 and its atexit
// destructor 0x142b99270.
SettingT<GameSettingCollection> fMovementTargetAvoidRadius("fMovementTargetAvoidRadius", 512.0f);

// @f4 0x142a21150
// src: PC_PDB_2019 0x142a21150: fMovementTargetAvoidRadiusMult. One definition, two functions: its dynamic initializer 0x142a21150 and its atexit
// destructor 0x142b992b0.
SettingT<GameSettingCollection> fMovementTargetAvoidRadiusMult("fMovementTargetAvoidRadiusMult", 1.25f);

// @f4 0x142a211c0
// src: PC_PDB_2019 0x142a211c0: fObjectMotionBlur. One definition, two functions: its dynamic initializer 0x142a211c0 and its atexit
// destructor 0x142b992f0.
SettingT<GameSettingCollection> fObjectMotionBlur("fObjectMotionBlur", 100.0f);

// @f4 0x142a21230
// src: PC_PDB_2019 0x142a21230: fPerkGrenadeTrajectoryAimDistance. One definition, two functions: its dynamic initializer 0x142a21230 and its atexit
// destructor 0x142b99330.
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryAimDistance("fPerkGrenadeTrajectoryAimDistance", 8192.0f);

// @f4 0x142a21380
// src: PC_PDB_2019 0x142a21380: fPerkGrenadeTrajectorySplineThickness. One definition, two functions: its dynamic initializer 0x142a21380 and its atexit
// destructor 0x142b993f0.
SettingT<GameSettingCollection> fPerkGrenadeTrajectorySplineThickness("fPerkGrenadeTrajectorySplineThickness", 2.0f);

// @f4 0x142a213f0
// src: PC_PDB_2019 0x142a213f0: fPerkGrenadeTrajectoryStartHeightOffset. One definition, two functions: its dynamic initializer 0x142a213f0 and its atexit
// destructor 0x142b99430.
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartHeightOffset("fPerkGrenadeTrajectoryStartHeightOffset", -65536.0f);

// @f4 0x142a21460
// src: PC_PDB_2019 0x142a21460: fPerkGrenadeTrajectoryStartOffsetX. One definition, two functions: its dynamic initializer 0x142a21460 and its atexit
// destructor 0x142b99470.
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartOffsetX("fPerkGrenadeTrajectoryStartOffsetX", -44.0f);

// @f4 0x142a214d0
// src: PC_PDB_2019 0x142a214d0: fPerkGrenadeTrajectoryStartOffsetY. One definition, two functions: its dynamic initializer 0x142a214d0 and its atexit
// destructor 0x142b994b0.
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartOffsetY("fPerkGrenadeTrajectoryStartOffsetY", 12.0f);

// @f4 0x142a21540
// src: PC_PDB_2019 0x142a21540: fPerkGrenadeTrajectoryStartOffsetZ. One definition, two functions: its dynamic initializer 0x142a21540 and its atexit
// destructor 0x142b994f0.
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartOffsetZ("fPerkGrenadeTrajectoryStartOffsetZ", -16.0f);

// @f4 0x142a215b0
// src: PC_PDB_2019 0x142a215b0: fPerkGrenadeTrajectoryStartTangentEndLength. One definition, two functions: its dynamic initializer 0x142a215b0 and its atexit
// destructor 0x142b99530.
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartTangentEndLength("fPerkGrenadeTrajectoryStartTangentEndLength", 50.0f);

// @f4 0x142a21620
// src: PC_PDB_2019 0x142a21620: fPerkGrenadeTrajectoryStartTangentStartLength. One definition, two functions: its dynamic initializer 0x142a21620 and its atexit
// destructor 0x142b99570.
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartTangentStartLength("fPerkGrenadeTrajectoryStartTangentStartLength", 30.0f);

// @f4 0x142a21770
// src: PC_PDB_2019 0x142a21770: fPhysicalArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a21770 and its atexit
// destructor 0x142b99630.
SettingT<GameSettingCollection> fPhysicalArmorDmgReductionExp("fPhysicalArmorDmgReductionExp", 0.5f);

// @f4 0x142a217e0
// src: PC_PDB_2019 0x142a217e0: fPhysicalArmorFactor. One definition, two functions: its dynamic initializer 0x142a217e0 and its atexit
// destructor 0x142b99670.
SettingT<GameSettingCollection> fPhysicalArmorFactor("fPhysicalArmorFactor", 1.0f);

// @f4 0x142a21850
// src: PC_PDB_2019 0x142a21850: fPhysicalDamageBase. One definition, two functions: its dynamic initializer 0x142a21850 and its atexit
// destructor 0x142b996b0.
SettingT<GameSettingCollection> fPhysicalDamageBase("fPhysicalDamageBase", 0.0f);

// @f4 0x142a218c0
// src: PC_PDB_2019 0x142a218c0: fPhysicalDamageFactor. One definition, two functions: its dynamic initializer 0x142a218c0 and its atexit
// destructor 0x142b996f0.
SettingT<GameSettingCollection> fPhysicalDamageFactor("fPhysicalDamageFactor", 1.0f);

// @f4 0x142a21930
// src: PC_PDB_2019 0x142a21930: fPhysicalMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a21930 and its atexit
// destructor 0x142b99730.
SettingT<GameSettingCollection> fPhysicalMaxDamageReduction("fPhysicalMaxDamageReduction", 0.85f);

// @f4 0x142a219a0
// src: PC_PDB_2019 0x142a219a0: fPhysicalMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a219a0 and its atexit
// destructor 0x142b99770.
SettingT<GameSettingCollection> fPhysicalMinDamageReduction("fPhysicalMinDamageReduction", 0.01f);

// @f4 0x142a21a10
// src: PC_PDB_2019 0x142a21a10: fPhysicsDamage1Damage. One definition, two functions: its dynamic initializer 0x142a21a10 and its atexit
// destructor 0x142b997b0.
SettingT<GameSettingCollection> fPhysicsDamage1Damage("fPhysicsDamage1Damage", 1.0f);

// @f4 0x142a21a80
// src: PC_PDB_2019 0x142a21a80: fPhysicsDamage1Mass. One definition, two functions: its dynamic initializer 0x142a21a80 and its atexit
// destructor 0x142b997f0.
SettingT<GameSettingCollection> fPhysicsDamage1Mass("fPhysicsDamage1Mass", 10.0f);

// @f4 0x142a21af0
// src: PC_PDB_2019 0x142a21af0: fPhysicsDamage2Damage. One definition, two functions: its dynamic initializer 0x142a21af0 and its atexit
// destructor 0x142b99830.
SettingT<GameSettingCollection> fPhysicsDamage2Damage("fPhysicsDamage2Damage", 5.0f);

// @f4 0x142a21b60
// src: PC_PDB_2019 0x142a21b60: fPhysicsDamage2Mass. One definition, two functions: its dynamic initializer 0x142a21b60 and its atexit
// destructor 0x142b99870.
SettingT<GameSettingCollection> fPhysicsDamage2Mass("fPhysicsDamage2Mass", 50.0f);

// @f4 0x142a21bd0
// src: PC_PDB_2019 0x142a21bd0: fPhysicsDamage3Damage. One definition, two functions: its dynamic initializer 0x142a21bd0 and its atexit
// destructor 0x142b998b0.
SettingT<GameSettingCollection> fPhysicsDamage3Damage("fPhysicsDamage3Damage", 10.0f);

// @f4 0x142a21c40
// src: PC_PDB_2019 0x142a21c40: fPhysicsDamage3Mass. One definition, two functions: its dynamic initializer 0x142a21c40 and its atexit
// destructor 0x142b998f0.
SettingT<GameSettingCollection> fPhysicsDamage3Mass("fPhysicsDamage3Mass", 100.0f);

// @f4 0x142a21cb0
// src: PC_PDB_2019 0x142a21cb0: fPhysicsDamageSpeedBase. One definition, two functions: its dynamic initializer 0x142a21cb0 and its atexit
// destructor 0x142b99930.
SettingT<GameSettingCollection> fPhysicsDamageSpeedBase("fPhysicsDamageSpeedBase", 1.0f);

// @f4 0x142a21d20
// src: PC_PDB_2019 0x142a21d20: fPhysicsDamageSpeedMin. One definition, two functions: its dynamic initializer 0x142a21d20 and its atexit
// destructor 0x142b99970.
SettingT<GameSettingCollection> fPhysicsDamageSpeedMin("fPhysicsDamageSpeedMin", 500.0f);

// @f4 0x142a21d90
// src: PC_PDB_2019 0x142a21d90: fPhysicsDamageSpeedMult. One definition, two functions: its dynamic initializer 0x142a21d90 and its atexit
// destructor 0x142b999b0.
SettingT<GameSettingCollection> fPhysicsDamageSpeedMult("fPhysicsDamageSpeedMult", 0.0001f);

// @f4 0x142a21e00
// src: PC_PDB_2019 0x142a21e00: fPickupItemDistanceFudge. One definition, two functions: its dynamic initializer 0x142a21e00 and its atexit
// destructor 0x142b999f0.
SettingT<GameSettingCollection> fPickupItemDistanceFudge("fPickupItemDistanceFudge", 32.0f);

// @f4 0x142a21e70
// src: PC_PDB_2019 0x142a21e70: fPickupWeaponDisarmedDistanceMult. One definition, two functions: its dynamic initializer 0x142a21e70 and its atexit
// destructor 0x142b99a30.
SettingT<GameSettingCollection> fPickupWeaponDisarmedDistanceMult("fDisarmedPickupWeaponDistanceMult", 2.0f);

// @f4 0x142a21ee0
// src: PC_PDB_2019 0x142a21ee0: fPickupWeaponDistanceMinMaxDPSMult. One definition, two functions: its dynamic initializer 0x142a21ee0 and its atexit
// destructor 0x142b99a70.
SettingT<GameSettingCollection> fPickupWeaponDistanceMinMaxDPSMult("fPickupWeaponDistanceMinMaxDPSMult", 5.0f);

// @f4 0x142a21f50
// src: PC_PDB_2019 0x142a21f50: fPickupWeaponMeleeDistanceMax. One definition, two functions: its dynamic initializer 0x142a21f50 and its atexit
// destructor 0x142b99ab0.
SettingT<GameSettingCollection> fPickupWeaponMeleeDistanceMax("fPickupWeaponMeleeDistanceMax", 1024.0f);

// @f4 0x142a21fc0
// src: PC_PDB_2019 0x142a21fc0: fPickupWeaponMeleeDistanceMin. One definition, two functions: its dynamic initializer 0x142a21fc0 and its atexit
// destructor 0x142b99af0.
SettingT<GameSettingCollection> fPickupWeaponMeleeDistanceMin("fPickupWeaponMeleeDistanceMin", 256.0f);

// @f4 0x142a22030
// src: PC_PDB_2019 0x142a22030: fPickupWeaponMeleeWeaponDPSMult. One definition, two functions: its dynamic initializer 0x142a22030 and its atexit
// destructor 0x142b99b30.
SettingT<GameSettingCollection> fPickupWeaponMeleeWeaponDPSMult("fPickupWeaponMeleeWeaponDPSMult", 0.5f);

// @f4 0x142a220a0
// src: PC_PDB_2019 0x142a220a0: fPickupWeaponMinDPSImprovementPercent. One definition, two functions: its dynamic initializer 0x142a220a0 and its atexit
// destructor 0x142b99b70.
SettingT<GameSettingCollection> fPickupWeaponMinDPSImprovementPercent("fPickupWeaponMinDPSImprovementPercent", 0.5f);

// @f4 0x142a22110
// src: PC_PDB_2019 0x142a22110: fPickupWeaponRangedDistanceMax. One definition, two functions: its dynamic initializer 0x142a22110 and its atexit
// destructor 0x142b99bb0.
SettingT<GameSettingCollection> fPickupWeaponRangedDistanceMax("fPickupWeaponRangedDistanceMax", 2048.0f);

// @f4 0x142a22180
// src: PC_PDB_2019 0x142a22180: fPickupWeaponRangedDistanceMin. One definition, two functions: its dynamic initializer 0x142a22180 and its atexit
// destructor 0x142b99bf0.
SettingT<GameSettingCollection> fPickupWeaponRangedDistanceMin("fPickupWeaponRangedDistanceMin", 512.0f);

// @f4 0x142a222d0
// src: PC_PDB_2019 0x142a222d0: fPickupWeaponUnarmedDistanceMax. One definition, two functions: its dynamic initializer 0x142a222d0 and its atexit
// destructor 0x142b99cb0.
SettingT<GameSettingCollection> fPickupWeaponUnarmedDistanceMax("fPickupWeaponUnarmedDistanceMax", 2048.0f);

// @f4 0x142a22340
// src: PC_PDB_2019 0x142a22340: fPickupWeaponUnarmedDistanceMin. One definition, two functions: its dynamic initializer 0x142a22340 and its atexit
// destructor 0x142b99cf0.
SettingT<GameSettingCollection> fPickupWeaponUnarmedDistanceMin("fPickupWeaponUnarmedDistanceMin", 256.0f);

// @f4 0x142a225e0
// src: PC_PDB_2019 0x142a225e0: fPlayerCoverPeekIntervalDistance. One definition, two functions: its dynamic initializer 0x142a225e0 and its atexit
// destructor 0x142b99e70.
SettingT<GameSettingCollection> fPlayerCoverPeekIntervalDistance("fPlayerCoverPeekIntervalDistance", 8.0f);

// @f4 0x142a22650
// src: PC_PDB_2019 0x142a22650: fPlayerCoverPeekLOFDistance. One definition, two functions: its dynamic initializer 0x142a22650 and its atexit
// destructor 0x142b99eb0.
SettingT<GameSettingCollection> fPlayerCoverPeekLOFDistance("fPlayerCoverPeekLOFDistance", 256.0f);

// @f4 0x142a22730
// src: PC_PDB_2019 0x142a22730: fPlayerCoverPeekTime. One definition, two functions: its dynamic initializer 0x142a22730 and its atexit
// destructor 0x142b99f30.
SettingT<GameSettingCollection> fPlayerCoverPeekTime("fPlayerCoverPeekTime", 0.25f);

// @f4 0x142a227a0
// src: PC_PDB_2019 0x142a227a0: fPlayerCoverUpdateGunBlockedTime. One definition, two functions: its dynamic initializer 0x142a227a0 and its atexit
// destructor 0x142b99f70.
SettingT<GameSettingCollection> fPlayerCoverUpdateGunBlockedTime("fPlayerCoverUpdateGunBlockedTime", 0.1f);

// @f4 0x142a229d0
// src: PC_PDB_2019 0x142a229d0: fPoisonArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a229d0 and its atexit
// destructor 0x142b9a0b0.
SettingT<GameSettingCollection> fPoisonArmorDmgReductionExp("fPoisonArmorDmgReductionExp", 0.5f);

// @f4 0x142a22b90
// src: PC_PDB_2019 0x142a22b90: fPoisonMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a22b90 and its atexit
// destructor 0x142b9a1b0.
SettingT<GameSettingCollection> fPoisonMaxDamageReduction("fPoisonMaxDamageReduction", 0.85f);

// @f4 0x142a22c00
// src: PC_PDB_2019 0x142a22c00: fPoisonMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a22c00 and its atexit
// destructor 0x142b9a1f0.
SettingT<GameSettingCollection> fPoisonMinDamageReduction("fPoisonMinDamageReduction", 0.01f);

// @f4 0x142a22c70
// src: PC_PDB_2019 0x142a22c70: fPowerAttackActionPointsPenalty. One definition, two functions: its dynamic initializer 0x142a22c70 and its atexit
// destructor 0x142b9a230.
SettingT<GameSettingCollection> fPowerAttackActionPointsPenalty("fPowerAttackActionPointsPenalty", 5.0f);

// @f4 0x142a22ce0
// src: PC_PDB_2019 0x142a22ce0: fPowerAttackCoolDownTime. One definition, two functions: its dynamic initializer 0x142a22ce0 and its atexit
// destructor 0x142b9a270.
SettingT<GameSettingCollection> fPowerAttackCoolDownTime("fPowerAttackCoolDownTime", 2.0f);

// @f4 0x142a22f10
// src: PC_PDB_2019 0x142a22f10: fProjectileInventoryGrenadeTimer. One definition, two functions: its dynamic initializer 0x142a22f10 and its atexit
// destructor 0x142b9a3b0.
SettingT<GameSettingCollection> fProjectileInventoryGrenadeTimer("fProjectileInventoryGrenadeTimer", 2.0f);

// @f4 0x142a22f80
// src: PC_PDB_2019 0x142a22f80: fProjectileKnockMinMass. One definition, two functions: its dynamic initializer 0x142a22f80 and its atexit
// destructor 0x142b9a3f0.
SettingT<GameSettingCollection> fProjectileKnockMinMass("fProjectileKnockMinMass", 5.0f);

// @f4 0x142a22ff0
// src: PC_PDB_2019 0x142a22ff0: fProjectileKnockMultBiped. One definition, two functions: its dynamic initializer 0x142a22ff0 and its atexit
// destructor 0x142b9a430.
SettingT<GameSettingCollection> fProjectileKnockMultBiped("fProjectileKnockMultBiped", 1.75f);

// @f4 0x142a230d0
// src: PC_PDB_2019 0x142a230d0: fProjectileKnockMultProp. One definition, two functions: its dynamic initializer 0x142a230d0 and its atexit
// destructor 0x142b9a4b0.
SettingT<GameSettingCollection> fProjectileKnockMultProp("fProjectileKnockMultProp", 1.0f);

// @f4 0x142a23140
// src: PC_PDB_2019 0x142a23140: fProjectileKnockMultTrap. One definition, two functions: its dynamic initializer 0x142a23140 and its atexit
// destructor 0x142b9a4f0.
SettingT<GameSettingCollection> fProjectileKnockMultTrap("fProjectileKnockMultTrap", 0.05f);

// @f4 0x142a231b0
// src: PC_PDB_2019 0x142a231b0: fProjectileLOSForceMult. One definition, two functions: its dynamic initializer 0x142a231b0 and its atexit
// destructor 0x142b9a530.
SettingT<GameSettingCollection> fProjectileLOSForceMult("fProjectileLOSForceMult", 0.75f);

// @f4 0x142a23220
// src: PC_PDB_2019 0x142a23220: fProjectileMaxDistance. One definition, two functions: its dynamic initializer 0x142a23220 and its atexit
// destructor 0x142b9a570.
SettingT<GameSettingCollection> fProjectileMaxDistance("fProjectileMaxDistance", 32768.0f);

// @f4 0x142a23290
// src: PC_PDB_2019 0x142a23290: fRadsArmorBase. One definition, two functions: its dynamic initializer 0x142a23290 and its atexit
// destructor 0x142b9a5b0.
SettingT<GameSettingCollection> fRadsArmorBase("fRadsArmorBase", 0.0f);

// @f4 0x142a23c30
// src: PC_PDB_2019 0x142a23c30: fShockDamageBase. One definition, two functions: its dynamic initializer 0x142a23c30 and its atexit
// destructor 0x142b9ab30.
SettingT<GameSettingCollection> fShockDamageBase("fShockDamageBase", 0.0f);

// @f4 0x142a23ca0
// src: PC_PDB_2019 0x142a23ca0: fShockDamageFactor. One definition, two functions: its dynamic initializer 0x142a23ca0 and its atexit
// destructor 0x142b9ab70.
SettingT<GameSettingCollection> fShockDamageFactor("fShockDamageFactor", 1.0f);

// @f4 0x142a23d10
// src: PC_PDB_2019 0x142a23d10: fShockMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a23d10 and its atexit
// destructor 0x142b9abb0.
SettingT<GameSettingCollection> fShockMaxDamageReduction("fShockMaxDamageReduction", 0.85f);

// @f4 0x142a23d80
// src: PC_PDB_2019 0x142a23d80: fShockMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a23d80 and its atexit
// destructor 0x142b9abf0.
SettingT<GameSettingCollection> fShockMinDamageReduction("fShockMinDamageReduction", 0.01f);

// @f4 0x142a23e30
// src: PC_PDB_2019 0x142a23e30: fSneakAttackSkillUsageMelee. One definition, two functions: its dynamic initializer 0x142a23e30 and its atexit
// destructor 0x142b9ac30.
SettingT<GameSettingCollection> fSneakAttackSkillUsageMelee("fSneakAttackSkillUsageMelee", 20.0f);

// @f4 0x142a23ea0
// src: PC_PDB_2019 0x142a23ea0: fSneakAttackSkillUsageRanged. One definition, two functions: its dynamic initializer 0x142a23ea0 and its atexit
// destructor 0x142b9ac70.
SettingT<GameSettingCollection> fSneakAttackSkillUsageRanged("fSneakAttackSkillUsageRanged", 2.5f);

// @f4 0x142a23f10
// src: PC_PDB_2019 0x142a23f10: fStaggerMaxDuration. One definition, two functions: its dynamic initializer 0x142a23f10 and its atexit
// destructor 0x142b9acb0.
SettingT<GameSettingCollection> fStaggerMaxDuration("fStaggerMaxDuration", 3.0f);

// @f4 0x142a23f80
// src: PC_PDB_2019 0x142a23f80: fTargetMovedCoveredMoveRepathLength. One definition, two functions: its dynamic initializer 0x142a23f80 and its atexit
// destructor 0x142b9acf0.
SettingT<GameSettingCollection> fTargetMovedCoveredMoveRepathLength("fTargetMovedCoveredMoveRepathLength", 256.0f);

// @f4 0x142a23ff0
// src: PC_PDB_2019 0x142a23ff0: fTargetMovedRepathLength. One definition, two functions: its dynamic initializer 0x142a23ff0 and its atexit
// destructor 0x142b9ad30.
SettingT<GameSettingCollection> fTargetMovedRepathLength("fTargetMovedRepathLength", 64.0f);

// @f4 0x142a24060
// src: PC_PDB_2019 0x142a24060: fTargetMovedRepathLengthLow. One definition, two functions: its dynamic initializer 0x142a24060 and its atexit
// destructor 0x142b9ad70.
SettingT<GameSettingCollection> fTargetMovedRepathLengthLow("fTargetMovedRepathLengthLow", 2048.0f);

// @f4 0x142a24140
// src: PC_PDB_2019 0x142a24140: fVATSBoltActionAnimSpeedMult. One definition, two functions: its dynamic initializer 0x142a24140 and its atexit
// destructor 0x142b9adf0.
SettingT<GameSettingCollection> fVATSBoltActionAnimSpeedMult("fVATSBoltActionAnimSpeedMult", 1.3f);

// @f4 0x142a241b0
// src: PC_PDB_2019 0x142a241b0: fVATSCamTransRBDownStart. One definition, two functions: its dynamic initializer 0x142a241b0 and its atexit
// destructor 0x142b9ae30.
SettingT<GameSettingCollection> fVATSCamTransRBDownStart("fVATSCamTransRBDownStart", 0.0f);

// @f4 0x142a24370
// src: PC_PDB_2019 0x142a24370: fVATSCamTransRBStrengthCap. One definition, two functions: its dynamic initializer 0x142a24370 and its atexit
// destructor 0x142b9af30.
SettingT<GameSettingCollection> fVATSCamTransRBStrengthCap("fVATSCamTransRBStrengthCap", 0.5f);

// @f4 0x142a24450
// src: PC_PDB_2019 0x142a24450: fVATSCameraCutAwayDistance. One definition, two functions: its dynamic initializer 0x142a24450 and its atexit
// destructor 0x142b9afb0.
SettingT<GameSettingCollection> fVATSCameraCutAwayDistance("fVATSCameraCutAwayDistance", 30.0f);

// @f4 0x142a24610
// src: PC_PDB_2019 0x142a24610: fVATSCameraIntroBoltModMaxSec. One definition, two functions: its dynamic initializer 0x142a24610 and its atexit
// destructor 0x142b9b0b0.
SettingT<GameSettingCollection> fVATSCameraIntroBoltModMaxSec("fVATSCameraIntroBoltModMaxSec", 3.0f);

// @f4 0x142a24680
// src: PC_PDB_2019 0x142a24680: fVATSCameraIntroMeleeSec. One definition, two functions: its dynamic initializer 0x142a24680 and its atexit
// destructor 0x142b9b0f0.
SettingT<GameSettingCollection> fVATSCameraIntroMeleeSec("fVATSCameraIntroMeleeSec", 0.0f);

// @f4 0x142a24840
// src: PC_PDB_2019 0x142a24840: fVATSCameraMissDist. One definition, two functions: its dynamic initializer 0x142a24840 and its atexit
// destructor 0x142b9b1f0.
SettingT<GameSettingCollection> fVATSCameraMissDist("fVATSCameraMissDist", 300.0f);

// @f4 0x142a248b0
// src: PC_PDB_2019 0x142a248b0: fVATSChanceArmConditionBase. One definition, two functions: its dynamic initializer 0x142a248b0 and its atexit
// destructor 0x142b9b230.
SettingT<GameSettingCollection> fVATSChanceArmConditionBase("fVATSChanceArmConditionBase", 0.2f);

// @f4 0x142a24920
// src: PC_PDB_2019 0x142a24920: fVATSChanceArmConditionMult. One definition, two functions: its dynamic initializer 0x142a24920 and its atexit
// destructor 0x142b9b270.
SettingT<GameSettingCollection> fVATSChanceArmConditionMult("fVATSChanceArmConditionMult", 0.8f);

// @f4 0x142a24990
// src: PC_PDB_2019 0x142a24990: fVATSChanceBodyPartMultiplier. One definition, two functions: its dynamic initializer 0x142a24990 and its atexit
// destructor 0x142b9b2b0.
SettingT<GameSettingCollection> fVATSChanceBodyPartMultiplier("fVATSChanceBodyPartMultiplier", 0.031f);

// @f4 0x142a24a00
// src: PC_PDB_2019 0x142a24a00: fVATSChanceBodyPartOffset. One definition, two functions: its dynamic initializer 0x142a24a00 and its atexit
// destructor 0x142b9b2f0.
SettingT<GameSettingCollection> fVATSChanceBodyPartOffset("fVATSChanceBodyPartOffset", 0.0f);

// @f4 0x142a24a70
// src: PC_PDB_2019 0x142a24a70: fVATSChanceConeDistanceBonus. One definition, two functions: its dynamic initializer 0x142a24a70 and its atexit
// destructor 0x142b9b330.
SettingT<GameSettingCollection> fVATSChanceConeDistanceBonus("fVATSChanceConeDistanceBonus", 0.8f);

// @f4 0x142a24ae0
// src: PC_PDB_2019 0x142a24ae0: fVATSChanceConeDistanceMaxDegrees. One definition, two functions: its dynamic initializer 0x142a24ae0 and its atexit
// destructor 0x142b9b370.
SettingT<GameSettingCollection> fVATSChanceConeDistanceMaxDegrees("fVATSChanceConeDistanceMaxDegrees", 20.0f);

// @f4 0x142a24bc0
// src: PC_PDB_2019 0x142a24bc0: fVATSChanceConeDistanceOffset. One definition, two functions: its dynamic initializer 0x142a24bc0 and its atexit
// destructor 0x142b9b3f0.
SettingT<GameSettingCollection> fVATSChanceConeDistanceOffset("fVATSChanceConeDistanceOffset", 300.0f);

// @f4 0x142a24df0
// src: PC_PDB_2019 0x142a24df0: fVATSChanceOffset. One definition, two functions: its dynamic initializer 0x142a24df0 and its atexit
// destructor 0x142b9b530.
SettingT<GameSettingCollection> fVATSChanceOffset("fVATSChanceOffset", 0.0f);

// @f4 0x142a24ed0
// src: PC_PDB_2019 0x142a24ed0: fVATSChancePerceptionMultiplier. One definition, two functions: its dynamic initializer 0x142a24ed0 and its atexit
// destructor 0x142b9b5b0.
SettingT<GameSettingCollection> fVATSChancePerceptionMultiplier("fVATSChancePerceptionMultiplier", 0.035f);

// @f4 0x142a24f40
// src: PC_PDB_2019 0x142a24f40: fVATSChanceVisibilityMultiplier. One definition, two functions: its dynamic initializer 0x142a24f40 and its atexit
// destructor 0x142b9b5f0.
SettingT<GameSettingCollection> fVATSChanceVisibilityMultiplier("fVATSChanceVisibilityMultiplier", 1.0f);

// @f4 0x142a24fb0
// src: PC_PDB_2019 0x142a24fb0: fVATSChanceWeaponBaseMultiplier. One definition, two functions: its dynamic initializer 0x142a24fb0 and its atexit
// destructor 0x142b9b630.
SettingT<GameSettingCollection> fVATSChanceWeaponBaseMultiplier("fVATSChanceWeaponBaseMultiplier", 0.007f);

// @f4 0x142a25020
// src: PC_PDB_2019 0x142a25020: fVATSChanceWeaponDistanceMultiplier. One definition, two functions: its dynamic initializer 0x142a25020 and its atexit
// destructor 0x142b9b670.
SettingT<GameSettingCollection> fVATSChanceWeaponDistanceMultiplier("fVATSChanceWeaponDistanceMultiplier", 1.0f);

// @f4 0x142a25170
// src: PC_PDB_2019 0x142a25170: fVATSConeOfFireMult. One definition, two functions: its dynamic initializer 0x142a25170 and its atexit
// destructor 0x142b9b730.
SettingT<GameSettingCollection> fVATSConeOfFireMult("fVATSConeOfFireMult", 0.2f);

// @f4 0x142a251e0
// src: PC_PDB_2019 0x142a251e0: fVATSConeOfFireMultShotgun. One definition, two functions: its dynamic initializer 0x142a251e0 and its atexit
// destructor 0x142b9b770.
SettingT<GameSettingCollection> fVATSConeOfFireMultShotgun("fVATSConeOfFireMultShotgun", 0.8f);

// @f4 0x142a25250
// src: PC_PDB_2019 0x142a25250: fVATSDOFRange. One definition, two functions: its dynamic initializer 0x142a25250 and its atexit
// destructor 0x142b9b7b0.
SettingT<GameSettingCollection> fVATSDOFRange("fVATSDOFRange", 300.0f);

// @f4 0x142a252c0
// src: PC_PDB_2019 0x142a252c0: fVATSDestructibleMult. One definition, two functions: its dynamic initializer 0x142a252c0 and its atexit
// destructor 0x142b9b7f0.
SettingT<GameSettingCollection> fVATSDestructibleMult("fVATSDestructibleMult", 1.25f);

// @f4 0x142a25330
// src: PC_PDB_2019 0x142a25330: fVATSDistanceFactor. One definition, two functions: its dynamic initializer 0x142a25330 and its atexit
// destructor 0x142b9b830.
SettingT<GameSettingCollection> fVATSDistanceFactor("fVATSDistanceFactor", 2.0f);

// @f4 0x142a253a0
// src: PC_PDB_2019 0x142a253a0: fVATSH2HWarpDistanceMult. One definition, two functions: its dynamic initializer 0x142a253a0 and its atexit
// destructor 0x142b9b870.
SettingT<GameSettingCollection> fVATSH2HWarpDistanceMult("fVATSH2HWarpDistanceMult", 0.5f);

// @f4 0x142a25410
// src: PC_PDB_2019 0x142a25410: fVATSHitChanceMult. One definition, two functions: its dynamic initializer 0x142a25410 and its atexit
// destructor 0x142b9b8b0.
SettingT<GameSettingCollection> fVATSHitChanceMult("fVATSHitChanceMult", 1.0f);

// @f4 0x142a25480
// src: PC_PDB_2019 0x142a25480: fVATSImageSpaceTransitionTime. One definition, two functions: its dynamic initializer 0x142a25480 and its atexit
// destructor 0x142b9b8f0.
SettingT<GameSettingCollection> fVATSImageSpaceTransitionTime("fVATSImageSpaceTransitionTime", 0.15f);

// @f4 0x142a254f0
// src: PC_PDB_2019 0x142a254f0: fVATSMaxChance. One definition, two functions: its dynamic initializer 0x142a254f0 and its atexit
// destructor 0x142b9b930.
SettingT<GameSettingCollection> fVATSMaxChance("fVATSMaxChance", 95.0f);

// @f4 0x142a25560
// src: PC_PDB_2019 0x142a25560: fVATSMeleeArmConditionBase. One definition, two functions: its dynamic initializer 0x142a25560 and its atexit
// destructor 0x142b9b970.
SettingT<GameSettingCollection> fVATSMeleeArmConditionBase("fVATSMeleeArmConditionBase", 0.2f);

// @f4 0x142a255d0
// src: PC_PDB_2019 0x142a255d0: fVATSMeleeArmConditionMult. One definition, two functions: its dynamic initializer 0x142a255d0 and its atexit
// destructor 0x142b9b9b0.
SettingT<GameSettingCollection> fVATSMeleeArmConditionMult("fVATSMeleeArmConditionMult", 0.8f);

// @f4 0x142a25640
// src: PC_PDB_2019 0x142a25640: fVATSMeleeChanceMult. One definition, two functions: its dynamic initializer 0x142a25640 and its atexit
// destructor 0x142b9b9f0.
SettingT<GameSettingCollection> fVATSMeleeChanceMult("fVATSMeleeChanceMult", 1.0f);

// @f4 0x142a256b0
// src: PC_PDB_2019 0x142a256b0: fVATSMeleeChanceToHit. One definition, two functions: its dynamic initializer 0x142a256b0 and its atexit
// destructor 0x142b9ba30.
SettingT<GameSettingCollection> fVATSMeleeChanceToHit("fVATSMeleeChanceToHit", 1.0f);

// @f4 0x142a25720
// src: PC_PDB_2019 0x142a25720: fVATSMeleeChanceToSyncKill. One definition, two functions: its dynamic initializer 0x142a25720 and its atexit
// destructor 0x142b9ba70.
SettingT<GameSettingCollection> fVATSMeleeChanceToSyncKill("fVATSMeleeChanceToSyncKill", 0.2f);

// @f4 0x142a25790
// src: PC_PDB_2019 0x142a25790: fVATSMeleeMaxDistance. One definition, two functions: its dynamic initializer 0x142a25790 and its atexit
// destructor 0x142b9bab0.
SettingT<GameSettingCollection> fVATSMeleeMaxDistance("fVATSMeleeMaxDistance", 400.0f);

// @f4 0x142a25800
// src: PC_PDB_2019 0x142a25800: fVATSMeleeMaxDistancePathMult. One definition, two functions: its dynamic initializer 0x142a25800 and its atexit
// destructor 0x142b9baf0.
SettingT<GameSettingCollection> fVATSMeleeMaxDistancePathMult("fVATSMeleeMaxDistancePathMult", 1.5f);

// @f4 0x142a25870
// src: PC_PDB_2019 0x142a25870: fVATSMeleeReachMult. One definition, two functions: its dynamic initializer 0x142a25870 and its atexit
// destructor 0x142b9bb30.
SettingT<GameSettingCollection> fVATSMeleeReachMult("fVATSMeleeReachMult", 2.0f);

// @f4 0x142a258e0
// src: PC_PDB_2019 0x142a258e0: fVATSMeleeValidDistExtension. One definition, two functions: its dynamic initializer 0x142a258e0 and its atexit
// destructor 0x142b9bb70.
SettingT<GameSettingCollection> fVATSMeleeValidDistExtension("fVATSMeleeValidDistExtension", 200.0f);

// @f4 0x142a25950
// src: PC_PDB_2019 0x142a25950: fVATSMeleeWarpDistanceMult. One definition, two functions: its dynamic initializer 0x142a25950 and its atexit
// destructor 0x142b9bbb0.
SettingT<GameSettingCollection> fVATSMeleeWarpDistanceMult("fVATSMeleeWarpDistanceMult", 0.5f);

// @f4 0x142a259c0
// src: PC_PDB_2019 0x142a259c0: fVATSPlayerDamageMult. One definition, two functions: its dynamic initializer 0x142a259c0 and its atexit
// destructor 0x142b9bbf0.
SettingT<GameSettingCollection> fVATSPlayerDamageMult("fVATSPlayerDamageMult", 0.1f);

// @f4 0x142a25a30
// src: PC_PDB_2019 0x142a25a30: fVATSPlayerMagicTimeSlowdownMult. One definition, two functions: its dynamic initializer 0x142a25a30 and its atexit
// destructor 0x142b9bc30.
SettingT<GameSettingCollection> fVATSPlayerMagicTimeSlowdownMult("fVATSPlayerMagicTimeSlowdownMult", 0.8f);

// @f4 0x142a25c60
// src: PC_PDB_2019 0x142a25c60: fVATSSafetyMaxReloadTime. One definition, two functions: its dynamic initializer 0x142a25c60 and its atexit
// destructor 0x142b9bd70.
SettingT<GameSettingCollection> fVATSSafetyMaxReloadTime("fVATSSafetyMaxReloadTime", 4.0f);

// @f4 0x142a25cd0
// src: PC_PDB_2019 0x142a25cd0: fVATSSafetyMaxSyncAttackTime. One definition, two functions: its dynamic initializer 0x142a25cd0 and its atexit
// destructor 0x142b9bdb0.
SettingT<GameSettingCollection> fVATSSafetyMaxSyncAttackTime("fVATSSafetyMaxSyncAttackTime", 20.0f);

// @f4 0x142a25d40
// src: PC_PDB_2019 0x142a25d40: fVATSSafetyMaxTime. One definition, two functions: its dynamic initializer 0x142a25d40 and its atexit
// destructor 0x142b9bdf0.
SettingT<GameSettingCollection> fVATSSafetyMaxTime("fVATSSafetyMaxTime", 20.0f);

// @f4 0x142a25db0
// src: PC_PDB_2019 0x142a25db0: fVATSSafetyMaxTimeRanged. One definition, two functions: its dynamic initializer 0x142a25db0 and its atexit
// destructor 0x142b9be30.
SettingT<GameSettingCollection> fVATSSafetyMaxTimeRanged("fVATSSafetyMaxTimeRanged", 6.0f);

// @f4 0x142a25e20
// src: PC_PDB_2019 0x142a25e20: fVATSScreenPercentFactor. One definition, two functions: its dynamic initializer 0x142a25e20 and its atexit
// destructor 0x142b9be70.
SettingT<GameSettingCollection> fVATSScreenPercentFactor("fVATSScreenPercentFactor", 1.0f);

// @f4 0x142a25f00
// src: PC_PDB_2019 0x142a25f00: fVATSSpreadMult. One definition, two functions: its dynamic initializer 0x142a25f00 and its atexit
// destructor 0x142b9bef0.
SettingT<GameSettingCollection> fVATSSpreadMult("fVATSSpreadMult", 1.0f);

// @f4 0x142a263d0
// src: PC_PDB_2019 0x142a263d0: fWeaponAccuracyFOVNormalizationMax. One definition, two functions: its dynamic initializer 0x142a263d0 and its atexit
// destructor 0x142b9c1b0.
SettingT<GameSettingCollection> fWeaponAccuracyFOVNormalizationMax("fWeaponAccuracyFOVNormalizationMax", 12.0f);

// @f4 0x142a264b0
// src: PC_PDB_2019 0x142a264b0: fWeaponAccuracyFOVWeight. One definition, two functions: its dynamic initializer 0x142a264b0 and its atexit
// destructor 0x142b9c230.
SettingT<GameSettingCollection> fWeaponAccuracyFOVWeight("fWeaponAccuracyFOVWeight", 0.4f);

// @f4 0x142a26670
// src: PC_PDB_2019 0x142a26670: fWeaponBashMax. One definition, two functions: its dynamic initializer 0x142a26670 and its atexit
// destructor 0x142b9c330.
SettingT<GameSettingCollection> fWeaponBashMax("fWeaponBashMax", 0.5f);

// @f4 0x142a26750
// src: PC_PDB_2019 0x142a26750: fWeaponBashPCMax. One definition, two functions: its dynamic initializer 0x142a26750 and its atexit
// destructor 0x142b9c3b0.
SettingT<GameSettingCollection> fWeaponBashPCMax("fWeaponBashPCMax", 0.5f);

// @f4 0x142a26b40
// src: PC_PDB_2019 0x142a26b40: fWeaponClutterKnockMult. One definition, two functions: its dynamic initializer 0x142a26b40 and its atexit
// destructor 0x142b9c5f0.
SettingT<GameSettingCollection> fWeaponClutterKnockMult("fWeaponClutterKnockMult", 750.0f);

// @f4 0x142a26bb0
// src: PC_PDB_2019 0x142a26bb0: fWeaponConditionJam10. One definition, two functions: its dynamic initializer 0x142a26bb0 and its atexit
// destructor 0x142b9c630.
SettingT<GameSettingCollection> fWeaponConditionJam10("fWeaponConditionJam10", 0.0f);

// @f4 0x142a26c20
// src: PC_PDB_2019 0x142a26c20: fWeaponConditionJam1. One definition, two functions: its dynamic initializer 0x142a26c20 and its atexit
// destructor 0x142b9c670.
SettingT<GameSettingCollection> fWeaponConditionJam1("fWeaponConditionJam1", 0.4f);

// @f4 0x142a26c90
// src: PC_PDB_2019 0x142a26c90: fWeaponConditionJam2. One definition, two functions: its dynamic initializer 0x142a26c90 and its atexit
// destructor 0x142b9c6b0.
SettingT<GameSettingCollection> fWeaponConditionJam2("fWeaponConditionJam2", 0.2f);

// @f4 0x142a26ec0
// src: PC_PDB_2019 0x142a26ec0: fWeaponConditionJam7. One definition, two functions: its dynamic initializer 0x142a26ec0 and its atexit
// destructor 0x142b9c7f0.
SettingT<GameSettingCollection> fWeaponConditionJam7("fWeaponConditionJam7", 0.0f);

// @f4 0x142a26fa0
// src: PC_PDB_2019 0x142a26fa0: fWeaponConditionJam9. One definition, two functions: its dynamic initializer 0x142a26fa0 and its atexit
// destructor 0x142b9c870.
SettingT<GameSettingCollection> fWeaponConditionJam9("fWeaponConditionJam9", 0.0f);

// @f4 0x142a27010
// src: PC_PDB_2019 0x142a27010: fWeaponConditionRateOfFire10. One definition, two functions: its dynamic initializer 0x142a27010 and its atexit
// destructor 0x142b9c8b0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire10("fWeaponConditionRateOfFire10", 1.0f);

// @f4 0x142a270f0
// src: PC_PDB_2019 0x142a270f0: fWeaponConditionRateOfFire2. One definition, two functions: its dynamic initializer 0x142a270f0 and its atexit
// destructor 0x142b9c930.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire2("fWeaponConditionRateOfFire2", 0.55f);

// @f4 0x142a27630
// src: PC_PDB_2019 0x142a27630: fWeaponConditionReloadJam4. One definition, two functions: its dynamic initializer 0x142a27630 and its atexit
// destructor 0x142b9cc30.
SettingT<GameSettingCollection> fWeaponConditionReloadJam4("fWeaponConditionReloadJam4", 0.25f);

// @f4 0x142a27940
// src: PC_PDB_2019 0x142a27940: fWeaponConditionSpread1. One definition, two functions: its dynamic initializer 0x142a27940 and its atexit
// destructor 0x142b9cdf0.
SettingT<GameSettingCollection> fWeaponConditionSpread1("fWeaponConditionSpread1", 1.0f);

// @f4 0x142a279b0
// src: PC_PDB_2019 0x142a279b0: fWeaponConditionSpread2. One definition, two functions: its dynamic initializer 0x142a279b0 and its atexit
// destructor 0x142b9ce30.
SettingT<GameSettingCollection> fWeaponConditionSpread2("fWeaponConditionSpread2", 0.8f);

// @f4 0x142a27a20
// src: PC_PDB_2019 0x142a27a20: fWeaponConditionSpread3. One definition, two functions: its dynamic initializer 0x142a27a20 and its atexit
// destructor 0x142b9ce70.
SettingT<GameSettingCollection> fWeaponConditionSpread3("fWeaponConditionSpread3", 0.7f);

// @f4 0x142a27a90
// src: PC_PDB_2019 0x142a27a90: fWeaponConditionSpread4. One definition, two functions: its dynamic initializer 0x142a27a90 and its atexit
// destructor 0x142b9ceb0.
SettingT<GameSettingCollection> fWeaponConditionSpread4("fWeaponConditionSpread4", 0.6f);

// @f4 0x142a27b70
// src: PC_PDB_2019 0x142a27b70: fWeaponConditionSpread6. One definition, two functions: its dynamic initializer 0x142a27b70 and its atexit
// destructor 0x142b9cf30.
SettingT<GameSettingCollection> fWeaponConditionSpread6("fWeaponConditionSpread6", 0.4f);

// @f4 0x142a27cc0
// src: PC_PDB_2019 0x142a27cc0: fWeaponConditionSpread9. One definition, two functions: its dynamic initializer 0x142a27cc0 and its atexit
// destructor 0x142b9cff0.
SettingT<GameSettingCollection> fWeaponConditionSpread9("fWeaponConditionSpread9", 0.1f);

// Functions of shared/formulas/GamePlayFormulas in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a29a70
// src: PC_PDB_2019 0x142a29a70: fActorArmorDesirabilitySkillMult. One definition, two functions: its dynamic initializer 0x142a29a70 and its atexit
// destructor 0x142b9e330.
SettingT<GameSettingCollection> fActorArmorDesirabilitySkillMult("fActorArmorDesirabilitySkillMult", 10.0f);

// @f4 0x142a29b50
// src: PC_PDB_2019 0x142a29b50: fActorLuckSkillMult. One definition, two functions: its dynamic initializer 0x142a29b50 and its atexit
// destructor 0x142b9e3b0.
SettingT<GameSettingCollection> fActorLuckSkillMult("fActorLuckSkillMult", 0.4f);

// @f4 0x142a29c30
// src: PC_PDB_2019 0x142a29c30: fActorSwimBreathDamage. One definition, two functions: its dynamic initializer 0x142a29c30 and its atexit
// destructor 0x142b9e430.
SettingT<GameSettingCollection> fActorSwimBreathDamage("fActorSwimBreathDamage", 0.2f);

// @f4 0x142a29d10
// src: PC_PDB_2019 0x142a29d10: fActorWeaponDesirabilityDamageMult. One definition, two functions: its dynamic initializer 0x142a29d10 and its atexit
// destructor 0x142b9e4b0.
SettingT<GameSettingCollection> fActorWeaponDesirabilityDamageMult("fActorWeaponDesirabilityDamageMult", 0.5f);

// @f4 0x142a29d80
// src: PC_PDB_2019 0x142a29d80: fActorWeaponDesirabilitySkillMult. One definition, two functions: its dynamic initializer 0x142a29d80 and its atexit
// destructor 0x142b9e4f0.
SettingT<GameSettingCollection> fActorWeaponDesirabilitySkillMult("fActorWeaponDesirabilitySkillMult", 10.0f);

// @f4 0x142a29e60
// src: PC_PDB_2019 0x142a29e60: fAlchemySkillFactor. One definition, two functions: its dynamic initializer 0x142a29e60 and its atexit
// destructor 0x142b9e570.
SettingT<GameSettingCollection> fAlchemySkillFactor("fAlchemySkillFactor", 2.0f);

// @f4 0x142a29fd0
// src: PC_PDB_2019 0x142a29fd0: fBowZoomActionPointsDrainMult. One definition, two functions: its dynamic initializer 0x142a29fd0 and its atexit
// destructor 0x142b9e630.
SettingT<GameSettingCollection> fBowZoomActionPointsDrainMult("fBowZoomActionPointsDrainMult", 15.0f);

// @f4 0x142a2a040
// src: PC_PDB_2019 0x142a2a040: fBowZoomActionPointsRegenDelay. One definition, two functions: its dynamic initializer 0x142a2a040 and its atexit
// destructor 0x142b9e670.
SettingT<GameSettingCollection> fBowZoomActionPointsRegenDelay("fBowZoomActionPointsRegenDelay", 0.0f);

// @f4 0x142a2a0b0
// src: PC_PDB_2019 0x142a2a0b0: fBribeBase. One definition, two functions: its dynamic initializer 0x142a2a0b0 and its atexit
// destructor 0x142b9e6b0.
SettingT<GameSettingCollection> fBribeBase("fBribeBase", 10.0f);

// @f4 0x142a2a120
// src: PC_PDB_2019 0x142a2a120: fBribeMult. One definition, two functions: its dynamic initializer 0x142a2a120 and its atexit
// destructor 0x142b9e6f0.
SettingT<GameSettingCollection> fBribeMult("fBribeMult", 0.3f);

// @f4 0x142a2a190
// src: PC_PDB_2019 0x142a2a190: fBuildableScrapCountMultBase. One definition, two functions: its dynamic initializer 0x142a2a190 and its atexit
// destructor 0x142b9e730.
SettingT<GameSettingCollection> fBuildableScrapCountMultBase("fBuildableScrapCountMultBase", 0.5f);

// @f4 0x142a2a200
// src: PC_PDB_2019 0x142a2a200: fBuoyancyMultBody. One definition, two functions: its dynamic initializer 0x142a2a200 and its atexit
// destructor 0x142b9e770.
SettingT<GameSettingCollection> fBuoyancyMultBody("fBuoyancyMultBody", 1.0f);

// @f4 0x142a2a270
// src: PC_PDB_2019 0x142a2a270: fBuoyancyMultExtremity. One definition, two functions: its dynamic initializer 0x142a2a270 and its atexit
// destructor 0x142b9e7b0.
SettingT<GameSettingCollection> fBuoyancyMultExtremity("fBuoyancyMultExtremity", -0.3f);

// @f4 0x142a2a2e0
// src: PC_PDB_2019 0x142a2a2e0: fCameraShakeDistFadeDelta. One definition, two functions: its dynamic initializer 0x142a2a2e0 and its atexit
// destructor 0x142b9e7f0.
SettingT<GameSettingCollection> fCameraShakeDistFadeDelta("fCameraShakeDistFadeDelta", 2500.0f);

// @f4 0x142a2a350
// src: PC_PDB_2019 0x142a2a350: fCameraShakeDistFadeStart. One definition, two functions: its dynamic initializer 0x142a2a350 and its atexit
// destructor 0x142b9e830.
SettingT<GameSettingCollection> fCameraShakeDistFadeStart("fCameraShakeDistFadeStart", 2000.0f);

// @f4 0x142a2a3c0
// src: PC_PDB_2019 0x142a2a3c0: fCameraShakeDistMin. One definition, two functions: its dynamic initializer 0x142a2a3c0 and its atexit
// destructor 0x142b9e870.
SettingT<GameSettingCollection> fCameraShakeDistMin("fCameraShakeDistMin", 300.0f);

// @f4 0x142a2a430
// src: PC_PDB_2019 0x142a2a430: fCameraShakeExplosionDistMult. One definition, two functions: its dynamic initializer 0x142a2a430 and its atexit
// destructor 0x142b9e8b0.
SettingT<GameSettingCollection> fCameraShakeExplosionDistMult("fCameraShakeExplosionDistMult", 0.001f);

// @f4 0x142a2a4a0
// src: PC_PDB_2019 0x142a2a4a0: fCameraShakeFadeTime. One definition, two functions: its dynamic initializer 0x142a2a4a0 and its atexit
// destructor 0x142b9e8f0.
SettingT<GameSettingCollection> fCameraShakeFadeTime("fCameraShakeFadeTime", 0.25f);

// @f4 0x142a2a510
// src: PC_PDB_2019 0x142a2a510: fCameraShakeMultMin. One definition, two functions: its dynamic initializer 0x142a2a510 and its atexit
// destructor 0x142b9e930.
SettingT<GameSettingCollection> fCameraShakeMultMin("fCameraShakeMultMin", 0.0f);

// @f4 0x142a2a580
// src: PC_PDB_2019 0x142a2a580: fCameraShakeTime. One definition, two functions: its dynamic initializer 0x142a2a580 and its atexit
// destructor 0x142b9e970.
SettingT<GameSettingCollection> fCameraShakeTime("fCameraShakeTime", 1.25f);

// @f4 0x142a2a6d0
// src: PC_PDB_2019 0x142a2a6d0: fClothingArmorScale. One definition, two functions: its dynamic initializer 0x142a2a6d0 and its atexit
// destructor 0x142b9ea30.
SettingT<GameSettingCollection> fClothingArmorScale("fClothingArmorScale", 0.25f);

// @f4 0x142a2a740
// src: PC_PDB_2019 0x142a2a740: fClothingBase. One definition, two functions: its dynamic initializer 0x142a2a740 and its atexit
// destructor 0x142b9ea70.
SettingT<GameSettingCollection> fClothingBase("fClothingBase", 0.0f);

// @f4 0x142a2a7b0
// src: PC_PDB_2019 0x142a2a7b0: fClothingClassScale. One definition, two functions: its dynamic initializer 0x142a2a7b0 and its atexit
// destructor 0x142b9eab0.
SettingT<GameSettingCollection> fClothingClassScale("fClothingClassScale", 2.0f);

// @f4 0x142a2a820
// src: PC_PDB_2019 0x142a2a820: fClothingJewelryBase. One definition, two functions: its dynamic initializer 0x142a2a820 and its atexit
// destructor 0x142b9eaf0.
SettingT<GameSettingCollection> fClothingJewelryBase("fClothingJewelryBase", 5.0f);

// @f4 0x142a2a890
// src: PC_PDB_2019 0x142a2a890: fClothingJewelryScale. One definition, two functions: its dynamic initializer 0x142a2a890 and its atexit
// destructor 0x142b9eb30.
SettingT<GameSettingCollection> fClothingJewelryScale("fClothingJewelryScale", 0.05f);

// @f4 0x142a2a900
// src: PC_PDB_2019 0x142a2a900: fCommentOnPlayerActionsTimer. One definition, two functions: its dynamic initializer 0x142a2a900 and its atexit
// destructor 0x142b9eb70.
SettingT<GameSettingCollection> fCommentOnPlayerActionsTimer("fCommentOnPlayerActionsTimer", 10.0f);

// @f4 0x142a2a970
// src: PC_PDB_2019 0x142a2a970: fCommentOnPlayerKnockingThings. One definition, two functions: its dynamic initializer 0x142a2a970 and its atexit
// destructor 0x142b9ebb0.
SettingT<GameSettingCollection> fCommentOnPlayerKnockingThings("fCommentOnPlayerKnockingThings", 20.0f);

// @f4 0x142a2a9e0
// src: PC_PDB_2019 0x142a2a9e0: fConcussionIModInterval. One definition, two functions: its dynamic initializer 0x142a2a9e0 and its atexit
// destructor 0x142b9ebf0.
SettingT<GameSettingCollection> fConcussionIModInterval("fConcussionIModInterval", 40.0f);

// @f4 0x142a2aa50
// src: PC_PDB_2019 0x142a2aa50: fConeProjectileEnvironmentDistance. One definition, two functions: its dynamic initializer 0x142a2aa50 and its atexit
// destructor 0x142b9ec30.
SettingT<GameSettingCollection> fConeProjectileEnvironmentDistance("fConeProjectileEnvironmentDistance", 500.0f);

// @f4 0x142a2aac0
// src: PC_PDB_2019 0x142a2aac0: fConeProjectileEnvironmentTimer. One definition, two functions: its dynamic initializer 0x142a2aac0 and its atexit
// destructor 0x142b9ec70.
SettingT<GameSettingCollection> fConeProjectileEnvironmentTimer("fConeProjectileEnvironmentTimer", 0.1f);

// @f4 0x142a2ab30
// src: PC_PDB_2019 0x142a2ab30: fConeProjectileForceBase. One definition, two functions: its dynamic initializer 0x142a2ab30 and its atexit
// destructor 0x142b9ecb0.
SettingT<GameSettingCollection> fConeProjectileForceBase("fConeProjectileForceBase", 0.5f);

// @f4 0x142a2aba0
// src: PC_PDB_2019 0x142a2aba0: fConeProjectileForceMult. One definition, two functions: its dynamic initializer 0x142a2aba0 and its atexit
// destructor 0x142b9ecf0.
SettingT<GameSettingCollection> fConeProjectileForceMult("fConeProjectileForceMult", 1.0f);

// @f4 0x142a2ac10
// src: PC_PDB_2019 0x142a2ac10: fConeProjectileForceMultAngular. One definition, two functions: its dynamic initializer 0x142a2ac10 and its atexit
// destructor 0x142b9ed30.
SettingT<GameSettingCollection> fConeProjectileForceMultAngular("fConeProjectileForceMultAngular", 0.5f);

// @f4 0x142a2ac80
// src: PC_PDB_2019 0x142a2ac80: fConeProjectileForceMultLinear. One definition, two functions: its dynamic initializer 0x142a2ac80 and its atexit
// destructor 0x142b9ed70.
SettingT<GameSettingCollection> fConeProjectileForceMultLinear("fConeProjectileForceMultLinear", 1.0f);

// @f4 0x142a2acf0
// src: PC_PDB_2019 0x142a2acf0: fConeProjectileWaterScaleMult. One definition, two functions: its dynamic initializer 0x142a2acf0 and its atexit
// destructor 0x142b9edb0.
SettingT<GameSettingCollection> fConeProjectileWaterScaleMult("fConeProjectileWaterScaleMult", 100.0f);

// @f4 0x142a2ad60
// src: PC_PDB_2019 0x142a2ad60: fCrimeDispAttack. One definition, two functions: its dynamic initializer 0x142a2ad60 and its atexit
// destructor 0x142b9edf0.
SettingT<GameSettingCollection> fCrimeDispAttack("fCrimeDispAttack", -10.0f);

// @f4 0x142a2add0
// src: PC_PDB_2019 0x142a2add0: fCrimeDispMurder. One definition, two functions: its dynamic initializer 0x142a2add0 and its atexit
// destructor 0x142b9ee30.
SettingT<GameSettingCollection> fCrimeDispMurder("fCrimeDispMurder", -50.0f);

// @f4 0x142a2ae40
// src: PC_PDB_2019 0x142a2ae40: fCrimeDispPersonal. One definition, two functions: its dynamic initializer 0x142a2ae40 and its atexit
// destructor 0x142b9ee70.
SettingT<GameSettingCollection> fCrimeDispPersonal("fCrimeDispPersonal", 2.0f);

// @f4 0x142a2aeb0
// src: PC_PDB_2019 0x142a2aeb0: fCrimeDispPickpocket. One definition, two functions: its dynamic initializer 0x142a2aeb0 and its atexit
// destructor 0x142b9eeb0.
SettingT<GameSettingCollection> fCrimeDispPickpocket("fCrimeDispPickpocket", -25.0f);

// @f4 0x142a2af20
// src: PC_PDB_2019 0x142a2af20: fCrimeDispSteal. One definition, two functions: its dynamic initializer 0x142a2af20 and its atexit
// destructor 0x142b9eef0.
SettingT<GameSettingCollection> fCrimeDispSteal("fCrimeDispSteal", -0.5f);

// @f4 0x142a2af90
// src: PC_PDB_2019 0x142a2af90: fCrimeDispTresspass. One definition, two functions: its dynamic initializer 0x142a2af90 and its atexit
// destructor 0x142b9ef30.
SettingT<GameSettingCollection> fCrimeDispTresspass("fCrimeDispTresspass", -20.0f);

// @f4 0x142a2b000
// src: PC_PDB_2019 0x142a2b000: fCrimeGoldSkillPenaltyMult. One definition, two functions: its dynamic initializer 0x142a2b000 and its atexit
// destructor 0x142b9ef70.
SettingT<GameSettingCollection> fCrimeGoldSkillPenaltyMult("fCrimeGoldSkillPenaltyMult", 0.1f);

// @f4 0x142a2b070
// src: PC_PDB_2019 0x142a2b070: fCrimeGoldSteal. One definition, two functions: its dynamic initializer 0x142a2b070 and its atexit
// destructor 0x142b9efb0.
SettingT<GameSettingCollection> fCrimeGoldSteal("fCrimeGoldSteal", 0.5f);

// @f4 0x142a2b0e0
// src: PC_PDB_2019 0x142a2b0e0: fDamagedAPRegenDelay. One definition, two functions: its dynamic initializer 0x142a2b0e0 and its atexit
// destructor 0x142b9eff0.
SettingT<GameSettingCollection> fDamagedAPRegenDelay("fDamagedAPRegenDelay", 1.0f);

// @f4 0x142a2b150
// src: PC_PDB_2019 0x142a2b150: fDamagedAVRegenDelay. One definition, two functions: its dynamic initializer 0x142a2b150 and its atexit
// destructor 0x142b9f030.
SettingT<GameSettingCollection> fDamagedAVRegenDelay("fDamagedAVRegenDelay", 1.0f);

// @f4 0x142a2b1c0
// src: PC_PDB_2019 0x142a2b1c0: fDamagedConditionRegenDelay. One definition, two functions: its dynamic initializer 0x142a2b1c0 and its atexit
// destructor 0x142b9f070.
SettingT<GameSettingCollection> fDamagedConditionRegenDelay("fDamagedConditionRegenDelay", 5.0f);

// @f4 0x142a2b230
// src: PC_PDB_2019 0x142a2b230: fDamagedHealthRegenDelay. One definition, two functions: its dynamic initializer 0x142a2b230 and its atexit
// destructor 0x142b9f0b0.
SettingT<GameSettingCollection> fDamagedHealthRegenDelay("fDamagedHealthRegenDelay", 1.0f);

// @f4 0x142a2b2a0
// src: PC_PDB_2019 0x142a2b2a0: fDamagedRadsRegenDelay. One definition, two functions: its dynamic initializer 0x142a2b2a0 and its atexit
// destructor 0x142b9f0f0.
SettingT<GameSettingCollection> fDamagedRadsRegenDelay("fDamagedRadsRegenDelay", 1.0f);

// @f4 0x142a2b310
// src: PC_PDB_2019 0x142a2b310: fDamagedStaminaRegenDelay. One definition, two functions: its dynamic initializer 0x142a2b310 and its atexit
// destructor 0x142b9f130.
SettingT<GameSettingCollection> fDamagedStaminaRegenDelay("fDamagedStaminaRegenDelay", 1.0f);

// @f4 0x142a2b380
// src: PC_PDB_2019 0x142a2b380: fDeathSoundMaxDistance. One definition, two functions: its dynamic initializer 0x142a2b380 and its atexit
// destructor 0x142b9f170.
SettingT<GameSettingCollection> fDeathSoundMaxDistance("fDeathSoundMaxDistance", 1000.0f);

// @f4 0x142a2b3f0
// src: PC_PDB_2019 0x142a2b3f0: fDemandBase. One definition, two functions: its dynamic initializer 0x142a2b3f0 and its atexit
// destructor 0x142b9f1b0.
SettingT<GameSettingCollection> fDemandBase("fDemandBase", 10.0f);

// @f4 0x142a2b460
// src: PC_PDB_2019 0x142a2b460: fDemandMult. One definition, two functions: its dynamic initializer 0x142a2b460 and its atexit
// destructor 0x142b9f1f0.
SettingT<GameSettingCollection> fDemandMult("fDemandMult", 0.3f);

// @f4 0x142a2b4d0
// src: PC_PDB_2019 0x142a2b4d0: fDetectionNightEyeBonus. One definition, two functions: its dynamic initializer 0x142a2b4d0 and its atexit
// destructor 0x142b9f230.
SettingT<GameSettingCollection> fDetectionNightEyeBonus("fDetectionNightEyeBonus", 3.0f);

// @f4 0x142a2b540
// src: PC_PDB_2019 0x142a2b540: fDialogueChangeRateFOV. One definition, two functions: its dynamic initializer 0x142a2b540 and its atexit
// destructor 0x142b9f270.
SettingT<GameSettingCollection> fDialogueChangeRateFOV("fDialogueChangeRateFOV", 1.0f);

// @f4 0x142a2b5b0
// src: PC_PDB_2019 0x142a2b5b0: fDialogueDefaultInterruptPercent. One definition, two functions: its dynamic initializer 0x142a2b5b0 and its atexit
// destructor 0x142b9f2b0.
SettingT<GameSettingCollection> fDialogueDefaultInterruptPercent("fDialogueDefaultInterruptPercent", 0.08f);

// @f4 0x142a2b620
// src: PC_PDB_2019 0x142a2b620: fDialogueFirstMenuFOV. One definition, two functions: its dynamic initializer 0x142a2b620 and its atexit
// destructor 0x142b9f2f0.
SettingT<GameSettingCollection> fDialogueFirstMenuFOV("fDialogueFirstMenuFOV", 50.0f);

// @f4 0x142a2b690
// src: PC_PDB_2019 0x142a2b690: fDialogueMenuFOV. One definition, two functions: its dynamic initializer 0x142a2b690 and its atexit
// destructor 0x142b9f330.
SettingT<GameSettingCollection> fDialogueMenuFOV("fDialogueMenuFOV", 50.0f);

// @f4 0x142a2b700
// src: PC_PDB_2019 0x142a2b700: fDialogueMenuPlayerSlowDownMult. One definition, two functions: its dynamic initializer 0x142a2b700 and its atexit
// destructor 0x142b9f370.
SettingT<GameSettingCollection> fDialogueMenuPlayerSlowDownMult("fDialogueMenuPlayerSlowDownMult", 0.4f);

// @f4 0x142a2b770
// src: PC_PDB_2019 0x142a2b770: fDialoguePaddedAudioLengthMin. One definition, two functions: its dynamic initializer 0x142a2b770 and its atexit
// destructor 0x142b9f3b0.
SettingT<GameSettingCollection> fDialoguePaddedAudioLengthMin("fDialoguePaddedAudioLengthMin", 2.5f);

// @f4 0x142a2b7e0
// src: PC_PDB_2019 0x142a2b7e0: fDialoguePaddedAudioSubtitlePercent. One definition, two functions: its dynamic initializer 0x142a2b7e0 and its atexit
// destructor 0x142b9f3f0.
SettingT<GameSettingCollection> fDialoguePaddedAudioSubtitlePercent("fDialoguePaddedAudioSubtitlePercent", 0.3f);

// @f4 0x142a2b850
// src: PC_PDB_2019 0x142a2b850: fDialogueSmartCameraCheckHeightOffset. One definition, two functions: its dynamic initializer 0x142a2b850 and its atexit
// destructor 0x142b9f430.
SettingT<GameSettingCollection> fDialogueSmartCameraCheckHeightOffset("fDialogueSmartCameraCheckHeightOffset", -10.0f);

// @f4 0x142a2b8c0
// src: PC_PDB_2019 0x142a2b8c0: fDiffMultEffectDuration_E. One definition, two functions: its dynamic initializer 0x142a2b8c0 and its atexit
// destructor 0x142b9f470.
SettingT<GameSettingCollection> fDiffMultEffectDuration_E("fDiffMultEffectDuration_E", 1.0f);

// @f4 0x142a2b930
// src: PC_PDB_2019 0x142a2b930: fDiffMultEffectDuration_H. One definition, two functions: its dynamic initializer 0x142a2b930 and its atexit
// destructor 0x142b9f4b0.
SettingT<GameSettingCollection> fDiffMultEffectDuration_H("fDiffMultEffectDuration_H", 1.0f);

// @f4 0x142a2b9a0
// src: PC_PDB_2019 0x142a2b9a0: fDiffMultEffectDuration_N. One definition, two functions: its dynamic initializer 0x142a2b9a0 and its atexit
// destructor 0x142b9f4f0.
SettingT<GameSettingCollection> fDiffMultEffectDuration_N("fDiffMultEffectDuration_N", 1.0f);

// @f4 0x142a2ba10
// src: PC_PDB_2019 0x142a2ba10: fDiffMultEffectDuration_SV. One definition, two functions: its dynamic initializer 0x142a2ba10 and its atexit
// destructor 0x142b9f530.
SettingT<GameSettingCollection> fDiffMultEffectDuration_SV("fDiffMultEffectDuration_SV", 0.1f);

// @f4 0x142a2ba80
// src: PC_PDB_2019 0x142a2ba80: fDiffMultEffectDuration_TSV. One definition, two functions: its dynamic initializer 0x142a2ba80 and its atexit
// destructor 0x142b9f570.
SettingT<GameSettingCollection> fDiffMultEffectDuration_TSV("fDiffMultEffectDuration_TSV", 0.1f);

// @f4 0x142a2baf0
// src: PC_PDB_2019 0x142a2baf0: fDiffMultEffectDuration_VE. One definition, two functions: its dynamic initializer 0x142a2baf0 and its atexit
// destructor 0x142b9f5b0.
SettingT<GameSettingCollection> fDiffMultEffectDuration_VE("fDiffMultEffectDuration_VE", 1.0f);

// @f4 0x142a2bb60
// src: PC_PDB_2019 0x142a2bb60: fDiffMultEffectDuration_VH. One definition, two functions: its dynamic initializer 0x142a2bb60 and its atexit
// destructor 0x142b9f5f0.
SettingT<GameSettingCollection> fDiffMultEffectDuration_VH("fDiffMultEffectDuration_VH", 1.0f);

// @f4 0x142a2bbd0
// src: PC_PDB_2019 0x142a2bbd0: fDiffMultEffectMagnitude_E. One definition, two functions: its dynamic initializer 0x142a2bbd0 and its atexit
// destructor 0x142b9f630.
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_E("fDiffMultEffectMagnitude_E", 1.0f);

// @f4 0x142a2bc40
// src: PC_PDB_2019 0x142a2bc40: fDiffMultEffectMagnitude_H. One definition, two functions: its dynamic initializer 0x142a2bc40 and its atexit
// destructor 0x142b9f670.
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_H("fDiffMultEffectMagnitude_H", 1.0f);

// @f4 0x142a2bcb0
// src: PC_PDB_2019 0x142a2bcb0: fDiffMultEffectMagnitude_N. One definition, two functions: its dynamic initializer 0x142a2bcb0 and its atexit
// destructor 0x142b9f6b0.
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_N("fDiffMultEffectMagnitude_N", 1.0f);

// @f4 0x142a2bd20
// src: PC_PDB_2019 0x142a2bd20: fDiffMultEffectMagnitude_SV. One definition, two functions: its dynamic initializer 0x142a2bd20 and its atexit
// destructor 0x142b9f6f0.
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_SV("fDiffMultEffectMagnitude_SV", 0.1f);

// @f4 0x142a2bd90
// src: PC_PDB_2019 0x142a2bd90: fDiffMultEffectMagnitude_TSV. One definition, two functions: its dynamic initializer 0x142a2bd90 and its atexit
// destructor 0x142b9f730.
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_TSV("fDiffMultEffectMagnitude_TSV", 0.1f);

// @f4 0x142a2be00
// src: PC_PDB_2019 0x142a2be00: fDiffMultEffectMagnitude_VE. One definition, two functions: its dynamic initializer 0x142a2be00 and its atexit
// destructor 0x142b9f770.
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_VE("fDiffMultEffectMagnitude_VE", 1.0f);

// @f4 0x142a2be70
// src: PC_PDB_2019 0x142a2be70: fDiffMultEffectMagnitude_VH. One definition, two functions: its dynamic initializer 0x142a2be70 and its atexit
// destructor 0x142b9f7b0.
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_VH("fDiffMultEffectMagnitude_VH", 1.0f);

// @f4 0x142a2bee0
// src: PC_PDB_2019 0x142a2bee0: fDiffMultHPByPC_E. One definition, two functions: its dynamic initializer 0x142a2bee0 and its atexit
// destructor 0x142b9f7f0.
SettingT<GameSettingCollection> fDiffMultHPByPC_E("fDiffMultHPByPCE", 1.5f);

// @f4 0x142a2bf50
// src: PC_PDB_2019 0x142a2bf50: fDiffMultHPByPC_H. One definition, two functions: its dynamic initializer 0x142a2bf50 and its atexit
// destructor 0x142b9f830.
SettingT<GameSettingCollection> fDiffMultHPByPC_H("fDiffMultHPByPCH", 0.75f);

// @f4 0x142a2bfc0
// src: PC_PDB_2019 0x142a2bfc0: fDiffMultHPByPC_N. One definition, two functions: its dynamic initializer 0x142a2bfc0 and its atexit
// destructor 0x142b9f870.
SettingT<GameSettingCollection> fDiffMultHPByPC_N("fDiffMultHPByPCN", 1.0f);

// @f4 0x142a2c030
// src: PC_PDB_2019 0x142a2c030: fDiffMultHPByPC_SV. One definition, two functions: its dynamic initializer 0x142a2c030 and its atexit
// destructor 0x142b9f8b0.
SettingT<GameSettingCollection> fDiffMultHPByPC_SV("fDiffMultHPByPCSV", 0.5f);

// @f4 0x142a2c0a0
// src: PC_PDB_2019 0x142a2c0a0: fDiffMultHPByPC_TSV. One definition, two functions: its dynamic initializer 0x142a2c0a0 and its atexit
// destructor 0x142b9f8f0.
SettingT<GameSettingCollection> fDiffMultHPByPC_TSV("fDiffMultHPByPCTSV", 0.5f);

// @f4 0x142a2c110
// src: PC_PDB_2019 0x142a2c110: fDiffMultHPByPC_VE. One definition, two functions: its dynamic initializer 0x142a2c110 and its atexit
// destructor 0x142b9f930.
SettingT<GameSettingCollection> fDiffMultHPByPC_VE("fDiffMultHPByPCVE", 2.0f);

// @f4 0x142a2c180
// src: PC_PDB_2019 0x142a2c180: fDiffMultHPByPC_VH. One definition, two functions: its dynamic initializer 0x142a2c180 and its atexit
// destructor 0x142b9f970.
SettingT<GameSettingCollection> fDiffMultHPByPC_VH("fDiffMultHPByPCVH", 0.5f);

// @f4 0x142a2c1f0
// src: PC_PDB_2019 0x142a2c1f0: fDiffMultHPToPC_E. One definition, two functions: its dynamic initializer 0x142a2c1f0 and its atexit
// destructor 0x142b9f9b0.
SettingT<GameSettingCollection> fDiffMultHPToPC_E("fDiffMultHPToPCE", 0.75f);

// @f4 0x142a2c260
// src: PC_PDB_2019 0x142a2c260: fDiffMultHPToPC_H. One definition, two functions: its dynamic initializer 0x142a2c260 and its atexit
// destructor 0x142b9f9f0.
SettingT<GameSettingCollection> fDiffMultHPToPC_H("fDiffMultHPToPCH", 1.5f);

// @f4 0x142a2c2d0
// src: PC_PDB_2019 0x142a2c2d0: fDiffMultHPToPC_N. One definition, two functions: its dynamic initializer 0x142a2c2d0 and its atexit
// destructor 0x142b9fa30.
SettingT<GameSettingCollection> fDiffMultHPToPC_N("fDiffMultHPToPCN", 1.0f);

// @f4 0x142a2c340
// src: PC_PDB_2019 0x142a2c340: fDiffMultHPToPC_SV. One definition, two functions: its dynamic initializer 0x142a2c340 and its atexit
// destructor 0x142b9fa70.
SettingT<GameSettingCollection> fDiffMultHPToPC_SV("fDiffMultHPToPCSV", 2.0f);

// @f4 0x142a2c3b0
// src: PC_PDB_2019 0x142a2c3b0: fDiffMultHPToPC_TSV. One definition, two functions: its dynamic initializer 0x142a2c3b0 and its atexit
// destructor 0x142b9fab0.
SettingT<GameSettingCollection> fDiffMultHPToPC_TSV("fDiffMultHPToPCTSV", 2.0f);

// @f4 0x142a2c420
// src: PC_PDB_2019 0x142a2c420: fDiffMultHPToPC_VE. One definition, two functions: its dynamic initializer 0x142a2c420 and its atexit
// destructor 0x142b9faf0.
SettingT<GameSettingCollection> fDiffMultHPToPC_VE("fDiffMultHPToPCVE", 0.5f);

// @f4 0x142a2c490
// src: PC_PDB_2019 0x142a2c490: fDiffMultHPToPC_VH. One definition, two functions: its dynamic initializer 0x142a2c490 and its atexit
// destructor 0x142b9fb30.
SettingT<GameSettingCollection> fDiffMultHPToPC_VH("fDiffMultHPToPCVH", 2.0f);

// @f4 0x142a2c500
// src: PC_PDB_2019 0x142a2c500: fDiffMultLegendaryChance_E. One definition, two functions: its dynamic initializer 0x142a2c500 and its atexit
// destructor 0x142b9fb70.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_E("fDiffMultLegendaryChance_E", 1.0f);

// @f4 0x142a2c570
// src: PC_PDB_2019 0x142a2c570: fDiffMultLegendaryChance_H. One definition, two functions: its dynamic initializer 0x142a2c570 and its atexit
// destructor 0x142b9fbb0.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_H("fDiffMultLegendaryChance_H", 5.0f);

// @f4 0x142a2c5e0
// src: PC_PDB_2019 0x142a2c5e0: fDiffMultLegendaryChance_N. One definition, two functions: its dynamic initializer 0x142a2c5e0 and its atexit
// destructor 0x142b9fbf0.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_N("fDiffMultLegendaryChance_N", 2.0f);

// @f4 0x142a2c650
// src: PC_PDB_2019 0x142a2c650: fDiffMultLegendaryChance_SV. One definition, two functions: its dynamic initializer 0x142a2c650 and its atexit
// destructor 0x142b9fc30.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_SV("fDiffMultLegendaryChance_SV", 20.0f);

// @f4 0x142a2c6c0
// src: PC_PDB_2019 0x142a2c6c0: fDiffMultLegendaryChance_TSV. One definition, two functions: its dynamic initializer 0x142a2c6c0 and its atexit
// destructor 0x142b9fc70.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_TSV("fDiffMultLegendaryChance_TSV", 20.0f);

// @f4 0x142a2c730
// src: PC_PDB_2019 0x142a2c730: fDiffMultLegendaryChance_VE. One definition, two functions: its dynamic initializer 0x142a2c730 and its atexit
// destructor 0x142b9fcb0.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_VE("fDiffMultLegendaryChance_VE", 0.5f);

// @f4 0x142a2c7a0
// src: PC_PDB_2019 0x142a2c7a0: fDiffMultLegendaryChance_VH. One definition, two functions: its dynamic initializer 0x142a2c7a0 and its atexit
// destructor 0x142b9fcf0.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_VH("fDiffMultLegendaryChance_VH", 10.0f);

// @f4 0x142a2c810
// src: PC_PDB_2019 0x142a2c810: fDiffMultLegendaryRarity_E. One definition, two functions: its dynamic initializer 0x142a2c810 and its atexit
// destructor 0x142b9fd30.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_E("fDiffMultLegendaryRarity_E", 5.0f);

// @f4 0x142a2c880
// src: PC_PDB_2019 0x142a2c880: fDiffMultLegendaryRarity_H. One definition, two functions: its dynamic initializer 0x142a2c880 and its atexit
// destructor 0x142b9fd70.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_H("fDiffMultLegendaryRarity_H", 1.0f);

// @f4 0x142a2c8f0
// src: PC_PDB_2019 0x142a2c8f0: fDiffMultLegendaryRarity_N. One definition, two functions: its dynamic initializer 0x142a2c8f0 and its atexit
// destructor 0x142b9fdb0.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_N("fDiffMultLegendaryRarity_N", 2.0f);

// @f4 0x142a2c960
// src: PC_PDB_2019 0x142a2c960: fDiffMultLegendaryRarity_SV. One definition, two functions: its dynamic initializer 0x142a2c960 and its atexit
// destructor 0x142b9fdf0.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_SV("fDiffMultLegendaryRarity_SV", 0.1f);

// @f4 0x142a2c9d0
// src: PC_PDB_2019 0x142a2c9d0: fDiffMultLegendaryRarity_TSV. One definition, two functions: its dynamic initializer 0x142a2c9d0 and its atexit
// destructor 0x142b9fe30.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_TSV("fDiffMultLegendaryRarity_TSV", 0.1f);

// @f4 0x142a2ca40
// src: PC_PDB_2019 0x142a2ca40: fDiffMultLegendaryRarity_VE. One definition, two functions: its dynamic initializer 0x142a2ca40 and its atexit
// destructor 0x142b9fe70.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_VE("fDiffMultLegendaryRarity_VE", 10.0f);

// @f4 0x142a2cab0
// src: PC_PDB_2019 0x142a2cab0: fDiffMultLegendaryRarity_VH. One definition, two functions: its dynamic initializer 0x142a2cab0 and its atexit
// destructor 0x142b9feb0.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_VH("fDiffMultLegendaryRarity_VH", 0.5f);

// @f4 0x142a2cb20
// src: PC_PDB_2019 0x142a2cb20: fDiffMultXP_E. One definition, two functions: its dynamic initializer 0x142a2cb20 and its atexit
// destructor 0x142b9fef0.
SettingT<GameSettingCollection> fDiffMultXP_E("fDiffMultXPE", 0.75f);

// @f4 0x142a2cb90
// src: PC_PDB_2019 0x142a2cb90: fDiffMultXP_H. One definition, two functions: its dynamic initializer 0x142a2cb90 and its atexit
// destructor 0x142b9ff30.
SettingT<GameSettingCollection> fDiffMultXP_H("fDiffMultXPH", 1.5f);

// @f4 0x142a2cc00
// src: PC_PDB_2019 0x142a2cc00: fDiffMultXP_N. One definition, two functions: its dynamic initializer 0x142a2cc00 and its atexit
// destructor 0x142b9ff70.
SettingT<GameSettingCollection> fDiffMultXP_N("fDiffMultXPN", 1.0f);

// @f4 0x142a2cc70
// src: PC_PDB_2019 0x142a2cc70: fDiffMultXP_SV. One definition, two functions: its dynamic initializer 0x142a2cc70 and its atexit
// destructor 0x142b9ffb0.
SettingT<GameSettingCollection> fDiffMultXP_SV("fDiffMultXPSV", 2.0f);

// @f4 0x142a2cd50
// src: PC_PDB_2019 0x142a2cd50: fDiffMultXP_VE. One definition, two functions: its dynamic initializer 0x142a2cd50 and its atexit
// destructor 0x142ba0030.
SettingT<GameSettingCollection> fDiffMultXP_VE("fDiffMultXPVE", 0.5f);

// @f4 0x142a2cdc0
// src: PC_PDB_2019 0x142a2cdc0: fDiffMultXP_VH. One definition, two functions: its dynamic initializer 0x142a2cdc0 and its atexit
// destructor 0x142ba0070.
SettingT<GameSettingCollection> fDiffMultXP_VH("fDiffMultXPVH", 2.0f);

// @f4 0x142a2ce30
// src: PC_PDB_2019 0x142a2ce30: fDifficultyDefaultValue. One definition, two functions: its dynamic initializer 0x142a2ce30 and its atexit
// destructor 0x142ba00b0.
SettingT<GameSettingCollection> fDifficultyDefaultValue("fDifficultyDefaultValue", 0.0f);

// @f4 0x142a2cea0
// src: PC_PDB_2019 0x142a2cea0: fDifficultyMaxValue. One definition, two functions: its dynamic initializer 0x142a2cea0 and its atexit
// destructor 0x142ba00f0.
SettingT<GameSettingCollection> fDifficultyMaxValue("fDifficultyMaxValue", 2.0f);

// @f4 0x142a2cf10
// src: PC_PDB_2019 0x142a2cf10: fDifficultyMinValue. One definition, two functions: its dynamic initializer 0x142a2cf10 and its atexit
// destructor 0x142ba0130.
SettingT<GameSettingCollection> fDifficultyMinValue("fDifficultyMinValue", -2.0f);

// @f4 0x142a2cf80
// src: PC_PDB_2019 0x142a2cf80: fDisenchantSkillUse. One definition, two functions: its dynamic initializer 0x142a2cf80 and its atexit
// destructor 0x142ba0170.
SettingT<GameSettingCollection> fDisenchantSkillUse("fDisenchantSkillUse", 6.0f);

// @f4 0x142a2cff0
// src: PC_PDB_2019 0x142a2cff0: fDistanceAutomaticallyActivateDoor. One definition, two functions: its dynamic initializer 0x142a2cff0 and its atexit
// destructor 0x142ba01b0.
SettingT<GameSettingCollection> fDistanceAutomaticallyActivateDoor("fDistanceAutomaticallyActivateDoor", 250.0f);

// @f4 0x142a2d060
// src: PC_PDB_2019 0x142a2d060: fDistanceFadeActorAutoLoadDoor. One definition, two functions: its dynamic initializer 0x142a2d060 and its atexit
// destructor 0x142ba01f0.
SettingT<GameSettingCollection> fDistanceFadeActorAutoLoadDoor("fDistanceFadeActorAutoLoadDoor", 150.0f);

// @f4 0x142a2d0d0
// src: PC_PDB_2019 0x142a2d0d0: fEnchantingCostExponent. One definition, two functions: its dynamic initializer 0x142a2d0d0 and its atexit
// destructor 0x142ba0230.
SettingT<GameSettingCollection> fEnchantingCostExponent("fEnchantingCostExponent", 1.1f);

// @f4 0x142a2d140
// src: PC_PDB_2019 0x142a2d140: fEnchantingSkillCostBase. One definition, two functions: its dynamic initializer 0x142a2d140 and its atexit
// destructor 0x142ba0270.
SettingT<GameSettingCollection> fEnchantingSkillCostBase("fEnchantingSkillCostBase", 0.005f);

// @f4 0x142a2d1b0
// src: PC_PDB_2019 0x142a2d1b0: fEnchantingSkillCostMult. One definition, two functions: its dynamic initializer 0x142a2d1b0 and its atexit
// destructor 0x142ba02b0.
SettingT<GameSettingCollection> fEnchantingSkillCostMult("fEnchantingSkillCostMult", 3.0f);

// @f4 0x142a2d220
// src: PC_PDB_2019 0x142a2d220: fEnchantingSkillCostScale. One definition, two functions: its dynamic initializer 0x142a2d220 and its atexit
// destructor 0x142ba02f0.
SettingT<GameSettingCollection> fEnchantingSkillCostScale("fEnchantingSkillCostScale", 0.5f);

// @f4 0x142a2d290
// src: PC_PDB_2019 0x142a2d290: fEnchantingSkillFactor. One definition, two functions: its dynamic initializer 0x142a2d290 and its atexit
// destructor 0x142ba0330.
SettingT<GameSettingCollection> fEnchantingSkillFactor("fEnchantingSkillFactor", 3.0f);

// @f4 0x142a2d300
// src: PC_PDB_2019 0x142a2d300: fEnchantmentEffectPointsMult. One definition, two functions: its dynamic initializer 0x142a2d300 and its atexit
// destructor 0x142ba0370.
SettingT<GameSettingCollection> fEnchantmentEffectPointsMult("fEnchantmentEffectPointsMult", 0.4f);

// @f4 0x142a2d370
// src: PC_PDB_2019 0x142a2d370: fEnchantmentPointsMult. One definition, two functions: its dynamic initializer 0x142a2d370 and its atexit
// destructor 0x142ba03b0.
SettingT<GameSettingCollection> fEnchantmentPointsMult("fEnchantmentPointsMult", 0.4f);

// @f4 0x142a2d3e0
// src: PC_PDB_2019 0x142a2d3e0: fEssentialCompanionDeathTime. One definition, two functions: its dynamic initializer 0x142a2d3e0 and its atexit
// destructor 0x142ba03f0.
SettingT<GameSettingCollection> fEssentialCompanionDeathTime("fEssentialCompanionDeathTime", 10.0f);

// @f4 0x142a2d450
// src: PC_PDB_2019 0x142a2d450: fEssentialDeathTime. One definition, two functions: its dynamic initializer 0x142a2d450 and its atexit
// destructor 0x142ba0430.
SettingT<GameSettingCollection> fEssentialDeathTime("fEssentialDeathTime", 30.0f);

// @f4 0x142a2d4c0
// src: PC_PDB_2019 0x142a2d4c0: fEssentialHealthPercentReGain. One definition, two functions: its dynamic initializer 0x142a2d4c0 and its atexit
// destructor 0x142ba0470.
SettingT<GameSettingCollection> fEssentialHealthPercentReGain("fEssentialHealthPercentReGain", 0.3f);

// @f4 0x142a2d530
// src: PC_PDB_2019 0x142a2d530: fEssentialStimpakTime. One definition, two functions: its dynamic initializer 0x142a2d530 and its atexit
// destructor 0x142ba04b0.
SettingT<GameSettingCollection> fEssentialStimpakTime("fEssentialStimpakTime", 2.0f);

// @f4 0x142a2d5a0
// src: PC_PDB_2019 0x142a2d5a0: fExplosionDecalMinObjectSize. One definition, two functions: its dynamic initializer 0x142a2d5a0 and its atexit
// destructor 0x142ba04f0.
SettingT<GameSettingCollection> fExplosionDecalMinObjectSize("fExplosionDecalMinObjectSize", 64.0f);

// @f4 0x142a2d610
// src: PC_PDB_2019 0x142a2d610: fExplosionForceClutterUpBias. One definition, two functions: its dynamic initializer 0x142a2d610 and its atexit
// destructor 0x142ba0530.
SettingT<GameSettingCollection> fExplosionForceClutterUpBias("fExplosionForceClutterUpBias", 0.5f);

// @f4 0x142a2d680
// src: PC_PDB_2019 0x142a2d680: fExplosionForceKnockdownMinimum. One definition, two functions: its dynamic initializer 0x142a2d680 and its atexit
// destructor 0x142ba0570.
SettingT<GameSettingCollection> fExplosionForceKnockdownMinimum("fExplosionForceKnockdownMinimum", 0.15f);

// @f4 0x142a2d6f0
// src: PC_PDB_2019 0x142a2d6f0: fExplosionForceMultAngular. One definition, two functions: its dynamic initializer 0x142a2d6f0 and its atexit
// destructor 0x142ba05b0.
SettingT<GameSettingCollection> fExplosionForceMultAngular("fExplosionForceMultAngular", 1.0f);

// @f4 0x142a2d760
// src: PC_PDB_2019 0x142a2d760: fExplosionForceMultLinear. One definition, two functions: its dynamic initializer 0x142a2d760 and its atexit
// destructor 0x142ba05f0.
SettingT<GameSettingCollection> fExplosionForceMultLinear("fExplosionForceMultLinear", 1.0f);

// @f4 0x142a2d7d0
// src: PC_PDB_2019 0x142a2d7d0: fExplosionImageSpaceSwapPower. One definition, two functions: its dynamic initializer 0x142a2d7d0 and its atexit
// destructor 0x142ba0630.
SettingT<GameSettingCollection> fExplosionImageSpaceSwapPower("fExplosionImageSpaceSwapPower", 0.6f);

// @f4 0x142a2d840
// src: PC_PDB_2019 0x142a2d840: fExplosionKnockStateExplodeDownTime. One definition, two functions: its dynamic initializer 0x142a2d840 and its atexit
// destructor 0x142ba0670.
SettingT<GameSettingCollection> fExplosionKnockStateExplodeDownTime("fExplosionKnockStateExplodeDownTime", 15.0f);

// @f4 0x142a2d8b0
// src: PC_PDB_2019 0x142a2d8b0: fExplosionLOSBuffer. One definition, two functions: its dynamic initializer 0x142a2d8b0 and its atexit
// destructor 0x142ba06b0.
SettingT<GameSettingCollection> fExplosionLOSBuffer("fExplosionLOSBuffer", 3.0f);

// @f4 0x142a2d920
// src: PC_PDB_2019 0x142a2d920: fExplosionLOSBufferDistance. One definition, two functions: its dynamic initializer 0x142a2d920 and its atexit
// destructor 0x142ba06f0.
SettingT<GameSettingCollection> fExplosionLOSBufferDistance("fExplosionLOSBufferDistance", 24.0f);

// @f4 0x142a2d990
// src: PC_PDB_2019 0x142a2d990: fExplosionMaxImpulse. One definition, two functions: its dynamic initializer 0x142a2d990 and its atexit
// destructor 0x142ba0730.
SettingT<GameSettingCollection> fExplosionMaxImpulse("fExplosionMaxImpulse", 8000.0f);

// @f4 0x142a2da00
// src: PC_PDB_2019 0x142a2da00: fExplosionSourceRefMult. One definition, two functions: its dynamic initializer 0x142a2da00 and its atexit
// destructor 0x142ba0770.
SettingT<GameSettingCollection> fExplosionSourceRefMult("fExplosionSourceRefMult", 1.0f);

// @f4 0x142a2da70
// src: PC_PDB_2019 0x142a2da70: fExplosionSplashRadius. One definition, two functions: its dynamic initializer 0x142a2da70 and its atexit
// destructor 0x142ba07b0.
SettingT<GameSettingCollection> fExplosionSplashRadius("fExplosionSplashRadius", 1.0f);

// @f4 0x142a2dae0
// src: PC_PDB_2019 0x142a2dae0: fExplosionWaterRadiusRatio. One definition, two functions: its dynamic initializer 0x142a2dae0 and its atexit
// destructor 0x142ba07f0.
SettingT<GameSettingCollection> fExplosionWaterRadiusRatio("fExplosionWaterRadiusRatio", 0.75f);

// @f4 0x142a2db50
// src: PC_PDB_2019 0x142a2db50: fFallLegDamageMult. One definition, two functions: its dynamic initializer 0x142a2db50 and its atexit
// destructor 0x142ba0830.
SettingT<GameSettingCollection> fFallLegDamageMult("fFallLegDamageMult", 0.5f);

// @f4 0x142a2dbc0
// src: PC_PDB_2019 0x142a2dbc0: fFastTravelSpeedMult. One definition, two functions: its dynamic initializer 0x142a2dbc0 and its atexit
// destructor 0x142ba0870.
SettingT<GameSettingCollection> fFastTravelSpeedMult("fFastTravelSpeedMult", 1.0f);

// @f4 0x142a2dc30
// src: PC_PDB_2019 0x142a2dc30: fFeetUnderwaterThreshold. One definition, two functions: its dynamic initializer 0x142a2dc30 and its atexit
// destructor 0x142ba08b0.
SettingT<GameSettingCollection> fFeetUnderwaterThreshold("fFeetUnderwaterThreshold", 0.3f);

// @f4 0x142a2dca0
// src: PC_PDB_2019 0x142a2dca0: fGameOutofDialogueCameraMenuTimer. One definition, two functions: its dynamic initializer 0x142a2dca0 and its atexit
// destructor 0x142ba08f0.
SettingT<GameSettingCollection> fGameOutofDialogueCameraMenuTimer("fGameOutofDialogueCameraMenuTimer", 0.1f);

// @f4 0x142a2dd10
// src: PC_PDB_2019 0x142a2dd10: fGameOutofDialogueMenuTimer. One definition, two functions: its dynamic initializer 0x142a2dd10 and its atexit
// destructor 0x142ba0930.
SettingT<GameSettingCollection> fGameOutofDialogueMenuTimer("fGameOutofDialogueMenuTimer", 25.0f);

// @f4 0x142a2dd80
// src: PC_PDB_2019 0x142a2dd80: fGameplayImpulseMinMass. One definition, two functions: its dynamic initializer 0x142a2dd80 and its atexit
// destructor 0x142ba0970.
SettingT<GameSettingCollection> fGameplayImpulseMinMass("fGameplayImpulseMinMass", 5.0f);

// @f4 0x142a2ddf0
// src: PC_PDB_2019 0x142a2ddf0: fGameplayImpulseMultBiped. One definition, two functions: its dynamic initializer 0x142a2ddf0 and its atexit
// destructor 0x142ba09b0.
SettingT<GameSettingCollection> fGameplayImpulseMultBiped("fGameplayImpulseMultBiped", 0.2f);

// @f4 0x142a2de60
// src: PC_PDB_2019 0x142a2de60: fGameplayImpulseMultClutter. One definition, two functions: its dynamic initializer 0x142a2de60 and its atexit
// destructor 0x142ba09f0.
SettingT<GameSettingCollection> fGameplayImpulseMultClutter("fGameplayImpulseMultClutter", 1.0f);

// @f4 0x142a2ded0
// src: PC_PDB_2019 0x142a2ded0: fGameplayImpulseMultDebrisLarge. One definition, two functions: its dynamic initializer 0x142a2ded0 and its atexit
// destructor 0x142ba0a30.
SettingT<GameSettingCollection> fGameplayImpulseMultDebrisLarge("fGameplayImpulseMultDebrisLarge", 1.0f);

// @f4 0x142a2df40
// src: PC_PDB_2019 0x142a2df40: fGameplayImpulseMultProp. One definition, two functions: its dynamic initializer 0x142a2df40 and its atexit
// destructor 0x142ba0a70.
SettingT<GameSettingCollection> fGameplayImpulseMultProp("fGameplayImpulseMultProp", 0.1f);

// @f4 0x142a2dfb0
// src: PC_PDB_2019 0x142a2dfb0: fGameplayImpulseMultTrap. One definition, two functions: its dynamic initializer 0x142a2dfb0 and its atexit
// destructor 0x142ba0ab0.
SettingT<GameSettingCollection> fGameplayImpulseMultTrap("fGameplayImpulseMultTrap", 0.15f);

// @f4 0x142a2e020
// src: PC_PDB_2019 0x142a2e020: fGameplayImpulseScale. One definition, two functions: its dynamic initializer 0x142a2e020 and its atexit
// destructor 0x142ba0af0.
SettingT<GameSettingCollection> fGameplayImpulseScale("fGameplayImpulseScale", 150.0f);

// @f4 0x142a2e090
// src: PC_PDB_2019 0x142a2e090: fGameplaySpeakingEmotionMaxChangeValue. One definition, two functions: its dynamic initializer 0x142a2e090 and its atexit
// destructor 0x142ba0b30.
SettingT<GameSettingCollection> fGameplaySpeakingEmotionMaxChangeValue("fGameplaySpeakingEmotionMaxChangeValue", 1.5f);

// @f4 0x142a2e100
// src: PC_PDB_2019 0x142a2e100: fGameplaySpeakingEmotionMinChangeValue. One definition, two functions: its dynamic initializer 0x142a2e100 and its atexit
// destructor 0x142ba0b70.
SettingT<GameSettingCollection> fGameplaySpeakingEmotionMinChangeValue("fGameplaySpeakingEmotionMinChangeValue", 0.0f);

// @f4 0x142a2e170
// src: PC_PDB_2019 0x142a2e170: fGameplayVoiceFilePadding. One definition, two functions: its dynamic initializer 0x142a2e170 and its atexit
// destructor 0x142ba0bb0.
SettingT<GameSettingCollection> fGameplayVoiceFilePadding("fGameplayVoiceFilePadding", 0.0f);

// @f4 0x142a2e1e0
// src: PC_PDB_2019 0x142a2e1e0: fGameplayiSpeakingEmotionMaxDeltaChange. One definition, two functions: its dynamic initializer 0x142a2e1e0 and its atexit
// destructor 0x142ba0bf0.
SettingT<GameSettingCollection> fGameplayiSpeakingEmotionMaxDeltaChange("fGameplayiSpeakingEmotionMaxDeltaChange", 30.0f);

// @f4 0x142a2e250
// src: PC_PDB_2019 0x142a2e250: fGameplayiSpeakingEmotionMinDeltaChange. One definition, two functions: its dynamic initializer 0x142a2e250 and its atexit
// destructor 0x142ba0c30.
SettingT<GameSettingCollection> fGameplayiSpeakingEmotionMinDeltaChange("fGameplayiSpeakingEmotionMinDeltaChange", 30.0f);

// @f4 0x142a2e2c0
// src: PC_PDB_2019 0x142a2e2c0: fGrabMaxWeightRunning. One definition, two functions: its dynamic initializer 0x142a2e2c0 and its atexit
// destructor 0x142ba0c70.
SettingT<GameSettingCollection> fGrabMaxWeightRunning("fGrabMaxWeightRunning", 50.0f);

// @f4 0x142a2e330
// src: PC_PDB_2019 0x142a2e330: fGrabMaxWeightWalking. One definition, two functions: its dynamic initializer 0x142a2e330 and its atexit
// destructor 0x142ba0cb0.
SettingT<GameSettingCollection> fGrabMaxWeightWalking("fGrabMaxWeightWalking", 100.0f);

// @f4 0x142a2e3a0
// src: PC_PDB_2019 0x142a2e3a0: fHackingExperienceBase. One definition, two functions: its dynamic initializer 0x142a2e3a0 and its atexit
// destructor 0x142ba0cf0.
SettingT<GameSettingCollection> fHackingExperienceBase("fHackingExperienceBase", 10.0f);

// @f4 0x142a2e410
// src: PC_PDB_2019 0x142a2e410: fHazardDropMaxDistance. One definition, two functions: its dynamic initializer 0x142a2e410 and its atexit
// destructor 0x142ba0d30.
SettingT<GameSettingCollection> fHazardDropMaxDistance("fHazardDropMaxDistance", 1024.0f);

// @f4 0x142a2e480
// src: PC_PDB_2019 0x142a2e480: fHorseMountOffsetX. One definition, two functions: its dynamic initializer 0x142a2e480 and its atexit
// destructor 0x142ba0d70.
SettingT<GameSettingCollection> fHorseMountOffsetX("fHorseMountOffsetX", -63.479f);

// @f4 0x142a2e4f0
// src: PC_PDB_2019 0x142a2e4f0: fHorseMountOffsetY. One definition, two functions: its dynamic initializer 0x142a2e4f0 and its atexit
// destructor 0x142ba0db0.
SettingT<GameSettingCollection> fHorseMountOffsetY("fHorseMountOffsetY", 0.0f);

// @f4 0x142a2e560
// src: PC_PDB_2019 0x142a2e560: fHostileActorExteriorDistance. One definition, two functions: its dynamic initializer 0x142a2e560 and its atexit
// destructor 0x142ba0df0.
SettingT<GameSettingCollection> fHostileActorExteriorDistance("fHostileActorExteriorDistance", 3000.0f);

// @f4 0x142a2e5d0
// src: PC_PDB_2019 0x142a2e5d0: fHostileActorInteriorDistance. One definition, two functions: its dynamic initializer 0x142a2e5d0 and its atexit
// destructor 0x142ba0e30.
SettingT<GameSettingCollection> fHostileActorInteriorDistance("fHostileActorInteriorDistance", 2000.0f);

// @f4 0x142a2e640
// src: PC_PDB_2019 0x142a2e640: fHostileFlyingActorExteriorDistance. One definition, two functions: its dynamic initializer 0x142a2e640 and its atexit
// destructor 0x142ba0e70.
SettingT<GameSettingCollection> fHostileFlyingActorExteriorDistance("fHostileFlyingActorExteriorDistance", 15000.0f);

// @f4 0x142a2e6b0
// src: PC_PDB_2019 0x142a2e6b0: fImpactShaderMaxDistance. One definition, two functions: its dynamic initializer 0x142a2e6b0 and its atexit
// destructor 0x142ba0eb0.
SettingT<GameSettingCollection> fImpactShaderMaxDistance("fImpactShaderMaxDistance", 5000.0f);

// @f4 0x142a2e720
// src: PC_PDB_2019 0x142a2e720: fImpactShaderMaxMagnitude. One definition, two functions: its dynamic initializer 0x142a2e720 and its atexit
// destructor 0x142ba0ef0.
SettingT<GameSettingCollection> fImpactShaderMaxMagnitude("fImpactShaderMaxMagnitude", 5.0f);

// @f4 0x142a2e790
// src: PC_PDB_2019 0x142a2e790: fImpactShaderMinMagnitude. One definition, two functions: its dynamic initializer 0x142a2e790 and its atexit
// destructor 0x142ba0f30.
SettingT<GameSettingCollection> fImpactShaderMinMagnitude("fImpactShaderMinMagnitude", 0.1f);

// @f4 0x142a2e800
// src: PC_PDB_2019 0x142a2e800: fItemRepairCostMult. One definition, two functions: its dynamic initializer 0x142a2e800 and its atexit
// destructor 0x142ba0f70.
SettingT<GameSettingCollection> fItemRepairCostMult("fItemRepairCostMult", 1.0f);

// @f4 0x142a2e870
// src: PC_PDB_2019 0x142a2e870: fJumpDoubleMult. One definition, two functions: its dynamic initializer 0x142a2e870 and its atexit
// destructor 0x142ba0fb0.
SettingT<GameSettingCollection> fJumpDoubleMult("fJumpDoubleMult", 0.5f);

// @f4 0x142a2e8e0
// src: PC_PDB_2019 0x142a2e8e0: fJumpFallHeightExponent. One definition, two functions: its dynamic initializer 0x142a2e8e0 and its atexit
// destructor 0x142ba0ff0.
SettingT<GameSettingCollection> fJumpFallHeightExponent("fJumpFallHeightExponent", 1.65f);

// @f4 0x142a2e950
// src: PC_PDB_2019 0x142a2e950: fJumpFallHeightExponentNPC. One definition, two functions: its dynamic initializer 0x142a2e950 and its atexit
// destructor 0x142ba1030.
SettingT<GameSettingCollection> fJumpFallHeightExponentNPC("fJumpFallHeightExponentNPC", 1.65f);

// @f4 0x142a2e9c0
// src: PC_PDB_2019 0x142a2e9c0: fJumpFallHeightMin. One definition, two functions: its dynamic initializer 0x142a2e9c0 and its atexit
// destructor 0x142ba1070.
SettingT<GameSettingCollection> fJumpFallHeightMin("fJumpFallHeightMin", 600.0f);

// @f4 0x142a2ea30
// src: PC_PDB_2019 0x142a2ea30: fJumpFallHeightMinNPC. One definition, two functions: its dynamic initializer 0x142a2ea30 and its atexit
// destructor 0x142ba10b0.
SettingT<GameSettingCollection> fJumpFallHeightMinNPC("fJumpFallHeightMinNPC", 300.0f);

// @f4 0x142a2eaa0
// src: PC_PDB_2019 0x142a2eaa0: fJumpFallHeightMult. One definition, two functions: its dynamic initializer 0x142a2eaa0 and its atexit
// destructor 0x142ba10f0.
SettingT<GameSettingCollection> fJumpFallHeightMult("fJumpFallHeightMult", 0.1f);

// @f4 0x142a2eb10
// src: PC_PDB_2019 0x142a2eb10: fJumpFallHeightMultNPC. One definition, two functions: its dynamic initializer 0x142a2eb10 and its atexit
// destructor 0x142ba1130.
SettingT<GameSettingCollection> fJumpFallHeightMultNPC("fJumpFallHeightMultNPC", 0.1f);

// @f4 0x142a2eb80
// src: PC_PDB_2019 0x142a2eb80: fJumpFallRiderMult. One definition, two functions: its dynamic initializer 0x142a2eb80 and its atexit
// destructor 0x142ba1170.
SettingT<GameSettingCollection> fJumpFallRiderMult("fJumpFallRiderMult", 0.0f);

// @f4 0x142a2ebf0
// src: PC_PDB_2019 0x142a2ebf0: fJumpFallSkillBase. One definition, two functions: its dynamic initializer 0x142a2ebf0 and its atexit
// destructor 0x142ba11b0.
SettingT<GameSettingCollection> fJumpFallSkillBase("fJumpFallSkillBase", 1.25f);

// @f4 0x142a2ec60
// src: PC_PDB_2019 0x142a2ec60: fJumpFallSkillMult. One definition, two functions: its dynamic initializer 0x142a2ec60 and its atexit
// destructor 0x142ba11f0.
SettingT<GameSettingCollection> fJumpFallSkillMult("fJumpFallSkillMult", -0.01f);

// @f4 0x142a2ecd0
// src: PC_PDB_2019 0x142a2ecd0: fJumpFallVelocityMin. One definition, two functions: its dynamic initializer 0x142a2ecd0 and its atexit
// destructor 0x142ba1230.
SettingT<GameSettingCollection> fJumpFallVelocityMin("fJumpFallVelocityMin", 600.0f);

// @f4 0x142a2ed40
// src: PC_PDB_2019 0x142a2ed40: fJumpHeightMin. One definition, two functions: its dynamic initializer 0x142a2ed40 and its atexit
// destructor 0x142ba1270.
SettingT<GameSettingCollection> fJumpHeightMin("fJumpHeightMin", 64.0f);

// @f4 0x142a2edb0
// src: PC_PDB_2019 0x142a2edb0: fJumpMoveBase. One definition, two functions: its dynamic initializer 0x142a2edb0 and its atexit
// destructor 0x142ba12b0.
SettingT<GameSettingCollection> fJumpMoveBase("fJumpMoveBase", 0.0f);

// @f4 0x142a2ee20
// src: PC_PDB_2019 0x142a2ee20: fJumpMoveMult. One definition, two functions: its dynamic initializer 0x142a2ee20 and its atexit
// destructor 0x142ba12f0.
SettingT<GameSettingCollection> fJumpMoveMult("fJumpMoveMult", 0.3f);

// @f4 0x142a2ee90
// src: PC_PDB_2019 0x142a2ee90: fJumpSwimmingMult. One definition, two functions: its dynamic initializer 0x142a2ee90 and its atexit
// destructor 0x142ba1330.
SettingT<GameSettingCollection> fJumpSwimmingMult("fJumpSwimmingMult", 2.0f);

// @f4 0x142a2ef00
// src: PC_PDB_2019 0x142a2ef00: fLethalFatigue. One definition, two functions: its dynamic initializer 0x142a2ef00 and its atexit
// destructor 0x142ba1370.
SettingT<GameSettingCollection> fLethalFatigue("fLethalFatigue", 1000.0f);

// @f4 0x142a2ef70
// src: PC_PDB_2019 0x142a2ef70: fLethalRads. One definition, two functions: its dynamic initializer 0x142a2ef70 and its atexit
// destructor 0x142ba13b0.
SettingT<GameSettingCollection> fLethalRads("fLethalRads", 1000.0f);

// @f4 0x142a2efe0
// src: PC_PDB_2019 0x142a2efe0: fLockMaxChance. One definition, two functions: its dynamic initializer 0x142a2efe0 and its atexit
// destructor 0x142ba13f0.
SettingT<GameSettingCollection> fLockMaxChance("fLockMaxChance", 1.0f);

// @f4 0x142a2f050
// src: PC_PDB_2019 0x142a2f050: fLockMinChance. One definition, two functions: its dynamic initializer 0x142a2f050 and its atexit
// destructor 0x142ba1430.
SettingT<GameSettingCollection> fLockMinChance("fLockMinChance", 0.0f);

// @f4 0x142a2f0c0
// src: PC_PDB_2019 0x142a2f0c0: fLockSkillBase. One definition, two functions: its dynamic initializer 0x142a2f0c0 and its atexit
// destructor 0x142ba1470.
SettingT<GameSettingCollection> fLockSkillBase("fLockSkillBase", 0.0f);

// @f4 0x142a2f130
// src: PC_PDB_2019 0x142a2f130: fLockSkillMult. One definition, two functions: its dynamic initializer 0x142a2f130 and its atexit
// destructor 0x142ba14b0.
SettingT<GameSettingCollection> fLockSkillMult("fLockSkillMult", 12.0f);

// @f4 0x142a2f1a0
// src: PC_PDB_2019 0x142a2f1a0: fLockpickBreakAdept. One definition, two functions: its dynamic initializer 0x142a2f1a0 and its atexit
// destructor 0x142ba14f0.
SettingT<GameSettingCollection> fLockpickBreakAdept("fLockpickBreakAdept", 0.75f);

// @f4 0x142a2f210
// src: PC_PDB_2019 0x142a2f210: fLockpickBreakApprentice. One definition, two functions: its dynamic initializer 0x142a2f210 and its atexit
// destructor 0x142ba1530.
SettingT<GameSettingCollection> fLockpickBreakApprentice("fLockpickBreakApprentice", 1.0f);

// @f4 0x142a2f280
// src: PC_PDB_2019 0x142a2f280: fLockpickBreakExpert. One definition, two functions: its dynamic initializer 0x142a2f280 and its atexit
// destructor 0x142ba1570.
SettingT<GameSettingCollection> fLockpickBreakExpert("fLockpickBreakExpert", 0.5f);

// @f4 0x142a2f2f0
// src: PC_PDB_2019 0x142a2f2f0: fLockpickBreakMaster. One definition, two functions: its dynamic initializer 0x142a2f2f0 and its atexit
// destructor 0x142ba15b0.
SettingT<GameSettingCollection> fLockpickBreakMaster("fLockpickBreakMaster", 0.25f);

// @f4 0x142a2f360
// src: PC_PDB_2019 0x142a2f360: fLockpickBreakSkillBase. One definition, two functions: its dynamic initializer 0x142a2f360 and its atexit
// destructor 0x142ba15f0.
SettingT<GameSettingCollection> fLockpickBreakSkillBase("fLockpickBreakSkillBase", 1.0f);

// @f4 0x142a2f3d0
// src: PC_PDB_2019 0x142a2f3d0: fLockpickBreakSkillMult. One definition, two functions: its dynamic initializer 0x142a2f3d0 and its atexit
// destructor 0x142ba1630.
SettingT<GameSettingCollection> fLockpickBreakSkillMult("fLockpickBreakSkillMult", 0.005f);

// @f4 0x142a2f440
// src: PC_PDB_2019 0x142a2f440: fLockpickBrokenPicksMult. One definition, two functions: its dynamic initializer 0x142a2f440 and its atexit
// destructor 0x142ba1670.
SettingT<GameSettingCollection> fLockpickBrokenPicksMult("fLockpickBrokenPicksMult", 5.0f);

// @f4 0x142a2f4b0
// src: PC_PDB_2019 0x142a2f4b0: fLockpickSkillPartialPickBase. One definition, two functions: its dynamic initializer 0x142a2f4b0 and its atexit
// destructor 0x142ba16b0.
SettingT<GameSettingCollection> fLockpickSkillPartialPickBase("fLockpickSkillPartialPickBase", 1.0f);

// @f4 0x142a2f520
// src: PC_PDB_2019 0x142a2f520: fLockpickSkillPartialPickMult. One definition, two functions: its dynamic initializer 0x142a2f520 and its atexit
// destructor 0x142ba16f0.
SettingT<GameSettingCollection> fLockpickSkillPartialPickMult("fLockpickSkillPartialPickMult", 0.0f);

// @f4 0x142a2f590
// src: PC_PDB_2019 0x142a2f590: fLockpickSkillSweetSpotBase. One definition, two functions: its dynamic initializer 0x142a2f590 and its atexit
// destructor 0x142ba1730.
SettingT<GameSettingCollection> fLockpickSkillSweetSpotBase("fLockpickSkillSweetSpotBase", 0.82f);

// @f4 0x142a2f600
// src: PC_PDB_2019 0x142a2f600: fLockpickSkillSweetSpotMult. One definition, two functions: its dynamic initializer 0x142a2f600 and its atexit
// destructor 0x142ba1770.
SettingT<GameSettingCollection> fLockpickSkillSweetSpotMult("fLockpickSkillSweetSpotMult", 0.012f);

// @f4 0x142a2f670
// src: PC_PDB_2019 0x142a2f670: fLockpickXPRewardAverage. One definition, two functions: its dynamic initializer 0x142a2f670 and its atexit
// destructor 0x142ba17b0.
SettingT<GameSettingCollection> fLockpickXPRewardAverage("fLockpickXPRewardAverage", 40.0f);

// @f4 0x142a2f6e0
// src: PC_PDB_2019 0x142a2f6e0: fLockpickXPRewardEasy. One definition, two functions: its dynamic initializer 0x142a2f6e0 and its atexit
// destructor 0x142ba17f0.
SettingT<GameSettingCollection> fLockpickXPRewardEasy("fLockpickXPRewardEasy", 30.0f);

// @f4 0x142a2f750
// src: PC_PDB_2019 0x142a2f750: fLockpickXPRewardHard. One definition, two functions: its dynamic initializer 0x142a2f750 and its atexit
// destructor 0x142ba1830.
SettingT<GameSettingCollection> fLockpickXPRewardHard("fLockpickXPRewardHard", 50.0f);

// @f4 0x142a2f7c0
// src: PC_PDB_2019 0x142a2f7c0: fLockpickXPRewardVeryHard. One definition, two functions: its dynamic initializer 0x142a2f7c0 and its atexit
// destructor 0x142ba1870.
SettingT<GameSettingCollection> fLockpickXPRewardVeryHard("fLockpickXPRewardVeryHard", 60.0f);

// @f4 0x142a2f830
// src: PC_PDB_2019 0x142a2f830: fLowHealthTutorialPercentage. One definition, two functions: its dynamic initializer 0x142a2f830 and its atexit
// destructor 0x142ba18b0.
SettingT<GameSettingCollection> fLowHealthTutorialPercentage("fLowHealthTutorialPercentage", 0.25f);

// @f4 0x142a2f8a0
// src: PC_PDB_2019 0x142a2f8a0: fLowLevelNPCBaseHealthMult. One definition, two functions: its dynamic initializer 0x142a2f8a0 and its atexit
// destructor 0x142ba18f0.
SettingT<GameSettingCollection> fLowLevelNPCBaseHealthMult("fLowLevelNPCBaseHealthMult", 0.25f);

// @f4 0x142a2f910
// src: PC_PDB_2019 0x142a2f910: fLowMagickaTutorialPercentage. One definition, two functions: its dynamic initializer 0x142a2f910 and its atexit
// destructor 0x142ba1930.
SettingT<GameSettingCollection> fLowMagickaTutorialPercentage("fLowMagickaTutorialPercentage", 0.25f);

// @f4 0x142a2f980
// src: PC_PDB_2019 0x142a2f980: fLowStaminaTutorialPercentage. One definition, two functions: its dynamic initializer 0x142a2f980 and its atexit
// destructor 0x142ba1970.
SettingT<GameSettingCollection> fLowStaminaTutorialPercentage("fLowStaminaTutorialPercentage", 0.25f);

// @f4 0x142a2fa10
// src: PC_PDB_2019 0x142a2fa10: fMinDistanceUseHorse. One definition, two functions: its dynamic initializer 0x142a2fa10 and its atexit
// destructor 0x142ba19b0.
SettingT<GameSettingCollection> fMinDistanceUseHorse("fMinDistanceUseHorse", 10000.0f);

// @f4 0x142a2fa80
// src: PC_PDB_2019 0x142a2fa80: fMoveCharRunBase. One definition, two functions: its dynamic initializer 0x142a2fa80 and its atexit
// destructor 0x142ba19f0.
SettingT<GameSettingCollection> fMoveCharRunBase("fMoveCharRunBase", 370.0f);

// @f4 0x142a2faf0
// src: PC_PDB_2019 0x142a2faf0: fMoveCharWalkBase. One definition, two functions: its dynamic initializer 0x142a2faf0 and its atexit
// destructor 0x142ba1a30.
SettingT<GameSettingCollection> fMoveCharWalkBase("fMoveCharWalkBase", 85.0f);

// @f4 0x142a2fb60
// src: PC_PDB_2019 0x142a2fb60: fMoveEncumEffect. One definition, two functions: its dynamic initializer 0x142a2fb60 and its atexit
// destructor 0x142ba1a70.
SettingT<GameSettingCollection> fMoveEncumEffect("fMoveEncumEffect", 0.4f);

// @f4 0x142a2fbd0
// src: PC_PDB_2019 0x142a2fbd0: fMoveEncumEffectNoWeapon. One definition, two functions: its dynamic initializer 0x142a2fbd0 and its atexit
// destructor 0x142ba1ab0.
SettingT<GameSettingCollection> fMoveEncumEffectNoWeapon("fMoveEncumEffectNoWeapon", 0.3f);

// @f4 0x142a2fc40
// src: PC_PDB_2019 0x142a2fc40: fMoveFlyRunMult. One definition, two functions: its dynamic initializer 0x142a2fc40 and its atexit
// destructor 0x142ba1af0.
SettingT<GameSettingCollection> fMoveFlyRunMult("fMoveFlyRunMult", 20.0f);

// @f4 0x142a2fcb0
// src: PC_PDB_2019 0x142a2fcb0: fMoveFlyWalkMult. One definition, two functions: its dynamic initializer 0x142a2fcb0 and its atexit
// destructor 0x142ba1b30.
SettingT<GameSettingCollection> fMoveFlyWalkMult("fMoveFlyWalkMult", 50.0f);

// @f4 0x142a2fd20
// src: PC_PDB_2019 0x142a2fd20: fMoveSprintMult. One definition, two functions: its dynamic initializer 0x142a2fd20 and its atexit
// destructor 0x142ba1b70.
SettingT<GameSettingCollection> fMoveSprintMult("fMoveSprintMult", 1.3f);

// @f4 0x142a2fd90
// src: PC_PDB_2019 0x142a2fd90: fMoveWeightFactorSpeedPercentageMin. One definition, two functions: its dynamic initializer 0x142a2fd90 and its atexit
// destructor 0x142ba1bb0.
SettingT<GameSettingCollection> fMoveWeightFactorSpeedPercentageMin("fMoveWeightFactorSpeedPercentageMin", 0.5f);

// @f4 0x142a2fe00
// src: PC_PDB_2019 0x142a2fe00: fMoveWeightMax. One definition, two functions: its dynamic initializer 0x142a2fe00 and its atexit
// destructor 0x142ba1bf0.
SettingT<GameSettingCollection> fMoveWeightMax("fMoveWeightMax", 150.0f);

// @f4 0x142a2fe70
// src: PC_PDB_2019 0x142a2fe70: fMoveWeightMin. One definition, two functions: its dynamic initializer 0x142a2fe70 and its atexit
// destructor 0x142ba1c30.
SettingT<GameSettingCollection> fMoveWeightMin("fMoveWeightMin", 0.0f);

// @f4 0x142a2ff50
// src: PC_PDB_2019 0x142a2ff50: fNPCBaseMagickaMult. One definition, two functions: its dynamic initializer 0x142a2ff50 and its atexit
// destructor 0x142ba1cb0.
SettingT<GameSettingCollection> fNPCBaseMagickaMult("fNPCBaseMagickaMult", 0.2f);

// @f4 0x142a2ffc0
// src: PC_PDB_2019 0x142a2ffc0: fNPCHealthLevelBonus. One definition, two functions: its dynamic initializer 0x142a2ffc0 and its atexit
// destructor 0x142ba1cf0.
SettingT<GameSettingCollection> fNPCHealthLevelBonus("fNPCHealthLevelBonus", 5.0f);

// @f4 0x142a30030
// src: PC_PDB_2019 0x142a30030: fNecksUnderwaterThreshold. One definition, two functions: its dynamic initializer 0x142a30030 and its atexit
// destructor 0x142ba1d30.
SettingT<GameSettingCollection> fNecksUnderwaterThreshold("fNeckUnderwaterThreshold", 0.875f);

// @f4 0x142a300a0
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_PowerArmor_fNewBatteryCapacity();
extern "C" uint8_t PowerArmor_fNewBatteryCapacity[];
extern "C" void** SettingT_GameSettingCollection_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_GameSettingCollection_pCollection[0])[1])(SettingT_GameSettingCollection_pCollection, &PowerArmor_fNewBatteryCapacity);
    etMemContextS = prev;
    atexit_atonexit(atexit_PowerArmor_fNewBatteryCapacity);
}

// @f4 0x142a30110
// src: PC_PDB_2019 0x142a30110: fObjectHitH2HReach. One definition, two functions: its dynamic initializer 0x142a30110 and its atexit
// destructor 0x142ba1db0.
SettingT<GameSettingCollection> fObjectHitH2HReach("fObjectHitH2HReach", 64.0f);

// @f4 0x142a30180
// src: PC_PDB_2019 0x142a30180: fObjectHitTwoHandReach. One definition, two functions: its dynamic initializer 0x142a30180 and its atexit
// destructor 0x142ba1df0.
SettingT<GameSettingCollection> fObjectHitTwoHandReach("fObjectHitTwoHandReach", 112.0f);

// @f4 0x142a30340
// src: PC_PDB_2019 0x142a30340: fPCBaseMagickaMult. One definition, two functions: its dynamic initializer 0x142a30340 and its atexit
// destructor 0x142ba1ef0.
SettingT<GameSettingCollection> fPCBaseMagickaMult("fPCBaseMagickaMult", 0.5f);

// @f4 0x142a30420
// src: PC_PDB_2019 0x142a30420: fPainDelay. One definition, two functions: its dynamic initializer 0x142a30420 and its atexit
// destructor 0x142ba1f70.
SettingT<GameSettingCollection> fPainDelay("fPainDelay", 1.5f);

// @f4 0x142a30570
// src: PC_PDB_2019 0x142a30570: fPartialPickHard. One definition, two functions: its dynamic initializer 0x142a30570 and its atexit
// destructor 0x142ba2030.
SettingT<GameSettingCollection> fPartialPickHard("fPartialPickHard", 26.0f);

// @f4 0x142a305e0
// src: PC_PDB_2019 0x142a305e0: fPartialPickVeryHard. One definition, two functions: its dynamic initializer 0x142a305e0 and its atexit
// destructor 0x142ba2070.
SettingT<GameSettingCollection> fPartialPickVeryHard("fPartialPickVeryHard", 26.0f);

// @f4 0x142a30650
// src: PC_PDB_2019 0x142a30650: fPerkComponentRadarCheckDistance. One definition, two functions: its dynamic initializer 0x142a30650 and its atexit
// destructor 0x142ba20b0.
SettingT<GameSettingCollection> fPerkComponentRadarCheckDistance("fPerkComponentRadarCheckDistance", 192.0f);

// @f4 0x142a306c0
// src: PC_PDB_2019 0x142a306c0: fPerkComponentRadarDeactivateDistance. One definition, two functions: its dynamic initializer 0x142a306c0 and its atexit
// destructor 0x142ba20f0.
SettingT<GameSettingCollection> fPerkComponentRadarDeactivateDistance("fPerkComponentRadarDeactivateDistance", 96.0f);

// @f4 0x142a30730
// src: PC_PDB_2019 0x142a30730: fPerkComponentRadarVATSBrightness. One definition, two functions: its dynamic initializer 0x142a30730 and its atexit
// destructor 0x142ba2130.
SettingT<GameSettingCollection> fPerkComponentRadarVATSBrightness("fPerkComponentRadarVATSBrightness", 0.33f);

// @f4 0x142a307a0
// src: PC_PDB_2019 0x142a307a0: fPerkComponentRadarVATSBurstAmount. One definition, two functions: its dynamic initializer 0x142a307a0 and its atexit
// destructor 0x142ba2170.
SettingT<GameSettingCollection> fPerkComponentRadarVATSBurstAmount("fPerkComponentRadarVATSBurstAmount", -1.5f);

// @f4 0x142a30810
// src: PC_PDB_2019 0x142a30810: fPerkHeavyArmorExpertSpeedMult. One definition, two functions: its dynamic initializer 0x142a30810 and its atexit
// destructor 0x142ba21b0.
SettingT<GameSettingCollection> fPerkHeavyArmorExpertSpeedMult("fPerkHeavyArmorExpertSpeedMult", 0.5f);

// @f4 0x142a30880
// src: PC_PDB_2019 0x142a30880: fPerkHeavyArmorJourneymanDamageMult. One definition, two functions: its dynamic initializer 0x142a30880 and its atexit
// destructor 0x142ba21f0.
SettingT<GameSettingCollection> fPerkHeavyArmorJourneymanDamageMult("fPerkHeavyArmorJourneymanDamageMult", 0.5f);

// @f4 0x142a30960
// src: PC_PDB_2019 0x142a30960: fPerkHeavyArmorNoviceDamageMult. One definition, two functions: its dynamic initializer 0x142a30960 and its atexit
// destructor 0x142ba2270.
SettingT<GameSettingCollection> fPerkHeavyArmorNoviceDamageMult("fPerkHeavyArmorNoviceDamageMult", 1.5f);

// @f4 0x142a309d0
// src: PC_PDB_2019 0x142a309d0: fPerkHeavyArmorSinkGravityMult. One definition, two functions: its dynamic initializer 0x142a309d0 and its atexit
// destructor 0x142ba22b0.
SettingT<GameSettingCollection> fPerkHeavyArmorSinkGravityMult("fPerkHeavyArmorSinkGravityMult", 15.0f);

// @f4 0x142a30a40
// src: PC_PDB_2019 0x142a30a40: fPerkLightArmorExpertSpeedMult. One definition, two functions: its dynamic initializer 0x142a30a40 and its atexit
// destructor 0x142ba22f0.
SettingT<GameSettingCollection> fPerkLightArmorExpertSpeedMult("fPerkLightArmorExpertSpeedMult", 0.0f);

// @f4 0x142a30ab0
// src: PC_PDB_2019 0x142a30ab0: fPerkLightArmorJourneymanDamageMult. One definition, two functions: its dynamic initializer 0x142a30ab0 and its atexit
// destructor 0x142ba2330.
SettingT<GameSettingCollection> fPerkLightArmorJourneymanDamageMult("fPerkLightArmorJourneymanDamageMult", 0.5f);

// @f4 0x142a30b20
// src: PC_PDB_2019 0x142a30b20: fPerkLightArmorNoviceDamageMult. One definition, two functions: its dynamic initializer 0x142a30b20 and its atexit
// destructor 0x142ba2370.
SettingT<GameSettingCollection> fPerkLightArmorNoviceDamageMult("fPerkLightArmorNoviceDamageMult", 1.5f);

// @f4 0x142a30b90
// src: PC_PDB_2019 0x142a30b90: fPersAdmireAggr. One definition, two functions: its dynamic initializer 0x142a30b90 and its atexit
// destructor 0x142ba23b0.
SettingT<GameSettingCollection> fPersAdmireAggr("fPersAdmireAggr", -5.0f);

// @f4 0x142a30c00
// src: PC_PDB_2019 0x142a30c00: fPersAdmireConf. One definition, two functions: its dynamic initializer 0x142a30c00 and its atexit
// destructor 0x142ba23f0.
SettingT<GameSettingCollection> fPersAdmireConf("fPersAdmireConf", 1.0f);

// @f4 0x142a30c70
// src: PC_PDB_2019 0x142a30c70: fPersAdmireEner. One definition, two functions: its dynamic initializer 0x142a30c70 and its atexit
// destructor 0x142ba2430.
SettingT<GameSettingCollection> fPersAdmireEner("fPersAdmireEner", -2.0f);

// @f4 0x142a30ce0
// src: PC_PDB_2019 0x142a30ce0: fPersAdmireIntel. One definition, two functions: its dynamic initializer 0x142a30ce0 and its atexit
// destructor 0x142ba2470.
SettingT<GameSettingCollection> fPersAdmireIntel("fPersAdmireIntel", -1.0f);

// @f4 0x142a30d50
// src: PC_PDB_2019 0x142a30d50: fPersAdmirePers. One definition, two functions: its dynamic initializer 0x142a30d50 and its atexit
// destructor 0x142ba24b0.
SettingT<GameSettingCollection> fPersAdmirePers("fPersAdmirePers", -1.0f);

// @f4 0x142a30f80
// src: PC_PDB_2019 0x142a30f80: fPersBoastConf. One definition, two functions: its dynamic initializer 0x142a30f80 and its atexit
// destructor 0x142ba25f0.
SettingT<GameSettingCollection> fPersBoastConf("fPersBoastConf", -2.0f);

// @f4 0x142a31060
// src: PC_PDB_2019 0x142a31060: fPersBoastIntel. One definition, two functions: its dynamic initializer 0x142a31060 and its atexit
// destructor 0x142ba2670.
SettingT<GameSettingCollection> fPersBoastIntel("fPersBoastIntel", 2.0f);

// @f4 0x142a310d0
// src: PC_PDB_2019 0x142a310d0: fPersBoastPers. One definition, two functions: its dynamic initializer 0x142a310d0 and its atexit
// destructor 0x142ba26b0.
SettingT<GameSettingCollection> fPersBoastPers("fPersBoastPers", -2.0f);

// @f4 0x142a31140
// src: PC_PDB_2019 0x142a31140: fPersBoastResp. One definition, two functions: its dynamic initializer 0x142a31140 and its atexit
// destructor 0x142ba26f0.
SettingT<GameSettingCollection> fPersBoastResp("fPersBoastResp", 1.0f);

// @f4 0x142a311b0
// src: PC_PDB_2019 0x142a311b0: fPersBoastStre. One definition, two functions: its dynamic initializer 0x142a311b0 and its atexit
// destructor 0x142ba2730.
SettingT<GameSettingCollection> fPersBoastStre("fPersBoastStre", 1.0f);

// @f4 0x142a31220
// src: PC_PDB_2019 0x142a31220: fPersBoastWillp. One definition, two functions: its dynamic initializer 0x142a31220 and its atexit
// destructor 0x142ba2770.
SettingT<GameSettingCollection> fPersBoastWillp("fPersBoastWillp", -1.0f);

// @f4 0x142a31290
// src: PC_PDB_2019 0x142a31290: fPersBullyAggr. One definition, two functions: its dynamic initializer 0x142a31290 and its atexit
// destructor 0x142ba27b0.
SettingT<GameSettingCollection> fPersBullyAggr("fPersBullyAggr", -10.0f);

// @f4 0x142a31300
// src: PC_PDB_2019 0x142a31300: fPersBullyConf. One definition, two functions: its dynamic initializer 0x142a31300 and its atexit
// destructor 0x142ba27f0.
SettingT<GameSettingCollection> fPersBullyConf("fPersBullyConf", 2.0f);

// @f4 0x142a31370
// src: PC_PDB_2019 0x142a31370: fPersBullyEner. One definition, two functions: its dynamic initializer 0x142a31370 and its atexit
// destructor 0x142ba2830.
SettingT<GameSettingCollection> fPersBullyEner("fPersBullyEner", 1.0f);

// @f4 0x142a313e0
// src: PC_PDB_2019 0x142a313e0: fPersBullyIntel. One definition, two functions: its dynamic initializer 0x142a313e0 and its atexit
// destructor 0x142ba2870.
SettingT<GameSettingCollection> fPersBullyIntel("fPersBullyIntel", -1.0f);

// @f4 0x142a316f0
// src: PC_PDB_2019 0x142a316f0: fPersJokeEner. One definition, two functions: its dynamic initializer 0x142a316f0 and its atexit
// destructor 0x142ba2a30.
SettingT<GameSettingCollection> fPersJokeEner("fPersJokeEner", 2.0f);

// @f4 0x142a31760
// src: PC_PDB_2019 0x142a31760: fPersJokeIntel. One definition, two functions: its dynamic initializer 0x142a31760 and its atexit
// destructor 0x142ba2a70.
SettingT<GameSettingCollection> fPersJokeIntel("fPersJokeIntel", -2.0f);

// @f4 0x142a317d0
// src: PC_PDB_2019 0x142a317d0: fPersJokePers. One definition, two functions: its dynamic initializer 0x142a317d0 and its atexit
// destructor 0x142ba2ab0.
SettingT<GameSettingCollection> fPersJokePers("fPersJokePers", 1.0f);

// @f4 0x142a31840
// src: PC_PDB_2019 0x142a31840: fPersJokeResp. One definition, two functions: its dynamic initializer 0x142a31840 and its atexit
// destructor 0x142ba2af0.
SettingT<GameSettingCollection> fPersJokeResp("fPersJokeResp", -2.0f);

// @f4 0x142a31920
// src: PC_PDB_2019 0x142a31920: fPersJokeWillp. One definition, two functions: its dynamic initializer 0x142a31920 and its atexit
// destructor 0x142ba2b70.
SettingT<GameSettingCollection> fPersJokeWillp("fPersJokeWillp", 2.0f);

// @f4 0x142a31990
// src: PC_PDB_2019 0x142a31990: fPersuasionAccuracyMaxDisposition. One definition, two functions: its dynamic initializer 0x142a31990 and its atexit
// destructor 0x142ba2bb0.
SettingT<GameSettingCollection> fPersuasionAccuracyMaxDisposition("fPersuasionAccuracyMaxDisposition", 1.0f);

// @f4 0x142a31a00
// src: PC_PDB_2019 0x142a31a00: fPersuasionAccuracyMaxSelect. One definition, two functions: its dynamic initializer 0x142a31a00 and its atexit
// destructor 0x142ba2bf0.
SettingT<GameSettingCollection> fPersuasionAccuracyMaxSelect("fPersuasionAccuracyMaxSelect", 100.0f);

// @f4 0x142a31a70
// src: PC_PDB_2019 0x142a31a70: fPersuasionAccuracyMinDisposition. One definition, two functions: its dynamic initializer 0x142a31a70 and its atexit
// destructor 0x142ba2c30.
SettingT<GameSettingCollection> fPersuasionAccuracyMinDisposition("fPersuasionAccuracyMinDispostion", 0.05f);

// @f4 0x142a31ae0
// src: PC_PDB_2019 0x142a31ae0: fPersuasionAccuracyMinSelect. One definition, two functions: its dynamic initializer 0x142a31ae0 and its atexit
// destructor 0x142ba2c70.
SettingT<GameSettingCollection> fPersuasionAccuracyMinSelect("fPersuasionAccuracyMinSelect", 0.0f);

// @f4 0x142a31b50
// src: PC_PDB_2019 0x142a31b50: fPersuasionBaseValueMaxDisposition. One definition, two functions: its dynamic initializer 0x142a31b50 and its atexit
// destructor 0x142ba2cb0.
SettingT<GameSettingCollection> fPersuasionBaseValueMaxDisposition("fPersuasionBaseValueMaxDisposition", 5.0f);

// @f4 0x142a31bc0
// src: PC_PDB_2019 0x142a31bc0: fPersuasionBaseValueMaxSelect. One definition, two functions: its dynamic initializer 0x142a31bc0 and its atexit
// destructor 0x142ba2cf0.
SettingT<GameSettingCollection> fPersuasionBaseValueMaxSelect("fPersuasionBaseValueMaxSelect", 100.0f);

// @f4 0x142a31c30
// src: PC_PDB_2019 0x142a31c30: fPersuasionBaseValueMinDisposition. One definition, two functions: its dynamic initializer 0x142a31c30 and its atexit
// destructor 0x142ba2d30.
SettingT<GameSettingCollection> fPersuasionBaseValueMinDisposition("fPersuasionBaseValueMinDispostion", 0.4f);

// @f4 0x142a31ca0
// src: PC_PDB_2019 0x142a31ca0: fPersuasionBaseValueMinSelect. One definition, two functions: its dynamic initializer 0x142a31ca0 and its atexit
// destructor 0x142ba2d70.
SettingT<GameSettingCollection> fPersuasionBaseValueMinSelect("fPersuasionBaseValueMinSelect", 0.0f);

// @f4 0x142a31d10
// src: PC_PDB_2019 0x142a31d10: fPersuasionBaseValueShape. One definition, two functions: its dynamic initializer 0x142a31d10 and its atexit
// destructor 0x142ba2db0.
SettingT<GameSettingCollection> fPersuasionBaseValueShape("fPersuasionBaseValueShape", 14.5f);

// @f4 0x142a31d80
// src: PC_PDB_2019 0x142a31d80: fPersuasionMaxDisposition. One definition, two functions: its dynamic initializer 0x142a31d80 and its atexit
// destructor 0x142ba2df0.
SettingT<GameSettingCollection> fPersuasionMaxDisposition("fPersuasionMaxDisposition", 50.0f);

// @f4 0x142a31df0
// src: PC_PDB_2019 0x142a31df0: fPersuasionMaxInput. One definition, two functions: its dynamic initializer 0x142a31df0 and its atexit
// destructor 0x142ba2e30.
SettingT<GameSettingCollection> fPersuasionMaxInput("fPersuasionMaxInput", 100.0f);

// @f4 0x142a31e60
// src: PC_PDB_2019 0x142a31e60: fPersuasionMaxSelect. One definition, two functions: its dynamic initializer 0x142a31e60 and its atexit
// destructor 0x142ba2e70.
SettingT<GameSettingCollection> fPersuasionMaxSelect("fPersuasionMaxSelect", 100.0f);

// @f4 0x142a31ed0
// src: PC_PDB_2019 0x142a31ed0: fPersuasionMinDisposition. One definition, two functions: its dynamic initializer 0x142a31ed0 and its atexit
// destructor 0x142ba2eb0.
SettingT<GameSettingCollection> fPersuasionMinDisposition("fPersuasionMinDispostion", 5.0f);

// @f4 0x142a31f40
// src: PC_PDB_2019 0x142a31f40: fPersuasionMinInput. One definition, two functions: its dynamic initializer 0x142a31f40 and its atexit
// destructor 0x142ba2ef0.
SettingT<GameSettingCollection> fPersuasionMinInput("fPersuasionMinInput", 0.0f);

// @f4 0x142a31fb0
// src: PC_PDB_2019 0x142a31fb0: fPersuasionMinPercentCircle. One definition, two functions: its dynamic initializer 0x142a31fb0 and its atexit
// destructor 0x142ba2f30.
SettingT<GameSettingCollection> fPersuasionMinPercentCircle("fPersuasionMinPercentCircle", 25.0f);

// @f4 0x142a32020
// src: PC_PDB_2019 0x142a32020: fPersuasionMinSelect. One definition, two functions: its dynamic initializer 0x142a32020 and its atexit
// destructor 0x142ba2f70.
SettingT<GameSettingCollection> fPersuasionMinSelect("fPersuasionMinSelect", 0.0f);

// @f4 0x142a32090
// src: PC_PDB_2019 0x142a32090: fPersuasionShape. One definition, two functions: its dynamic initializer 0x142a32090 and its atexit
// destructor 0x142ba2fb0.
SettingT<GameSettingCollection> fPersuasionShape("fPersuasionShape", 10.0f);

// @f4 0x142a32100
// src: PC_PDB_2019 0x142a32100: fPickpocketSkillUsesCurve. One definition, two functions: its dynamic initializer 0x142a32100 and its atexit
// destructor 0x142ba2ff0.
SettingT<GameSettingCollection> fPickpocketSkillUsesCurve("fPickpocketSkillUsesCurve", 1.0f);

// @f4 0x142a32170
// src: PC_PDB_2019 0x142a32170: fPlayerDetectActorValue. One definition, two functions: its dynamic initializer 0x142a32170 and its atexit
// destructor 0x142ba3030.
SettingT<GameSettingCollection> fPlayerDetectActorValue("fPlayerDetectActorValue", -35.0f);

// @f4 0x142a321e0
// src: PC_PDB_2019 0x142a321e0: fPlayerDropDistance. One definition, two functions: its dynamic initializer 0x142a321e0 and its atexit
// destructor 0x142ba3070.
SettingT<GameSettingCollection> fPlayerDropDistance("fPlayerDropDistance", 100.0f);

// @f4 0x142a32250
// src: PC_PDB_2019 0x142a32250: fPlayerFireWeaponEvent. One definition, two functions: its dynamic initializer 0x142a32250 and its atexit
// destructor 0x142ba30b0.
SettingT<GameSettingCollection> fPlayerFireWeaponEvent("fPlayerFireWeaponEvent", 10.0f);

// @f4 0x142a322c0
// src: PC_PDB_2019 0x142a322c0: fPlayerFlyingMountMaxPitch. One definition, two functions: its dynamic initializer 0x142a322c0 and its atexit
// destructor 0x142ba30f0.
SettingT<GameSettingCollection> fPlayerFlyingMountMaxPitch("fPlayerFlyingMountMaxPitch", 30.0f);

// @f4 0x142a32330
// src: PC_PDB_2019 0x142a32330: fPlayerFlyingMountMaxRoll. One definition, two functions: its dynamic initializer 0x142a32330 and its atexit
// destructor 0x142ba3130.
SettingT<GameSettingCollection> fPlayerFlyingMountMaxRoll("fPlayerFlyingMountMaxRoll", 45.0f);

// @f4 0x142a323a0
// src: PC_PDB_2019 0x142a323a0: fPlayerHealthHeartbeatFast. One definition, two functions: its dynamic initializer 0x142a323a0 and its atexit
// destructor 0x142ba3170.
SettingT<GameSettingCollection> fPlayerHealthHeartbeatFast("fPlayerHealthHeartbeatFast", 0.1f);

// @f4 0x142a32410
// src: PC_PDB_2019 0x142a32410: fPlayerHealthHeartbeatSlow. One definition, two functions: its dynamic initializer 0x142a32410 and its atexit
// destructor 0x142ba31b0.
SettingT<GameSettingCollection> fPlayerHealthHeartbeatSlow("fPlayerHealthHeartbeatSlow", 0.2f);

// @f4 0x142a32480
// src: PC_PDB_2019 0x142a32480: fPlayerMaxBlockResistance. One definition, two functions: its dynamic initializer 0x142a32480 and its atexit
// destructor 0x142ba31f0.
SettingT<GameSettingCollection> fPlayerMaxBlockResistance("fPlayerMaxBlockResistance", 100.0f);

// @f4 0x142a324f0
// src: PC_PDB_2019 0x142a324f0: fPotionGoldValueMult. One definition, two functions: its dynamic initializer 0x142a324f0 and its atexit
// destructor 0x142ba3230.
SettingT<GameSettingCollection> fPotionGoldValueMult("fPotionGoldValueMult", 1.0f);

// @f4 0x142a32560
// src: PC_PDB_2019 0x142a32560: fPotionMortPestleMult. One definition, two functions: its dynamic initializer 0x142a32560 and its atexit
// destructor 0x142ba3270.
SettingT<GameSettingCollection> fPotionMortPestleMult("fPotionMortPestleMult", 0.25f);

// @f4 0x142a325d0
// src: PC_PDB_2019 0x142a325d0: fPotionT1AleDurMult. One definition, two functions: its dynamic initializer 0x142a325d0 and its atexit
// destructor 0x142ba32b0.
SettingT<GameSettingCollection> fPotionT1AleDurMult("fPotionT1AleDurMult", -0.01f);

// @f4 0x142a32640
// src: PC_PDB_2019 0x142a32640: fPotionT1AleMagMult. One definition, two functions: its dynamic initializer 0x142a32640 and its atexit
// destructor 0x142ba32f0.
SettingT<GameSettingCollection> fPotionT1AleMagMult("fPotionT1AleMagMult", -0.01f);

// @f4 0x142a326b0
// src: PC_PDB_2019 0x142a326b0: fPotionT1CalDurMult. One definition, two functions: its dynamic initializer 0x142a326b0 and its atexit
// destructor 0x142ba3330.
SettingT<GameSettingCollection> fPotionT1CalDurMult("fPotionT1CalDurMult", 0.0025f);

// @f4 0x142a32720
// src: PC_PDB_2019 0x142a32720: fPotionT1CalMagMult. One definition, two functions: its dynamic initializer 0x142a32720 and its atexit
// destructor 0x142ba3370.
SettingT<GameSettingCollection> fPotionT1CalMagMult("fPotionT1CalMagMult", 0.0035f);

// @f4 0x142a32790
// src: PC_PDB_2019 0x142a32790: fPotionT1MagMult. One definition, two functions: its dynamic initializer 0x142a32790 and its atexit
// destructor 0x142ba33b0.
SettingT<GameSettingCollection> fPotionT1MagMult("fPotionT1MagMult", 2.5f);

// @f4 0x142a32800
// src: PC_PDB_2019 0x142a32800: fPotionT1RetDurMult. One definition, two functions: its dynamic initializer 0x142a32800 and its atexit
// destructor 0x142ba33f0.
SettingT<GameSettingCollection> fPotionT1RetDurMult("fPotionT1RetDurMult", 0.003f);

// @f4 0x142a32870
// src: PC_PDB_2019 0x142a32870: fPotionT1RetMagMult. One definition, two functions: its dynamic initializer 0x142a32870 and its atexit
// destructor 0x142ba3430.
SettingT<GameSettingCollection> fPotionT1RetMagMult("fPotionT1RetMagMult", 0.005f);

// @f4 0x142a328e0
// src: PC_PDB_2019 0x142a328e0: fPotionT2AleDurMult. One definition, two functions: its dynamic initializer 0x142a328e0 and its atexit
// destructor 0x142ba3470.
SettingT<GameSettingCollection> fPotionT2AleDurMult("fPotionT2AleDurMult", -0.02f);

// @f4 0x142a32950
// src: PC_PDB_2019 0x142a32950: fPotionT2CalDurMult. One definition, two functions: its dynamic initializer 0x142a32950 and its atexit
// destructor 0x142ba34b0.
SettingT<GameSettingCollection> fPotionT2CalDurMult("fPotionT2CalDurMult", 0.0025f);

// @f4 0x142a329c0
// src: PC_PDB_2019 0x142a329c0: fPotionT2RetDurMult. One definition, two functions: its dynamic initializer 0x142a329c0 and its atexit
// destructor 0x142ba34f0.
SettingT<GameSettingCollection> fPotionT2RetDurMult("fPotionT2RetDurMult", 0.0035f);

// @f4 0x142a32a30
// src: PC_PDB_2019 0x142a32a30: fPotionT3AleMagMult. One definition, two functions: its dynamic initializer 0x142a32a30 and its atexit
// destructor 0x142ba3530.
SettingT<GameSettingCollection> fPotionT3AleMagMult("fPotionT3AleMagMult", -0.01f);

// @f4 0x142a32aa0
// src: PC_PDB_2019 0x142a32aa0: fPotionT3CalMagMult. One definition, two functions: its dynamic initializer 0x142a32aa0 and its atexit
// destructor 0x142ba3570.
SettingT<GameSettingCollection> fPotionT3CalMagMult("fPotionT3CalMagMult", 0.003f);

// @f4 0x142a32b10
// src: PC_PDB_2019 0x142a32b10: fPotionT3RetMagMult. One definition, two functions: its dynamic initializer 0x142a32b10 and its atexit
// destructor 0x142ba35b0.
SettingT<GameSettingCollection> fPotionT3RetMagMult("fPotionT3RetMagMult", 0.005f);

// @f4 0x142a32b80
namespace ns_init_fPowerArmorLowBatterySoundThreshold {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fPowerArmorLowBatterySoundThreshold();
extern "C" uint8_t fPowerArmorLowBatterySoundThreshold[];
extern "C" void** SettingT_GameSettingCollection_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_GameSettingCollection_pCollection[0])[1])(SettingT_GameSettingCollection_pCollection, &fPowerArmorLowBatterySoundThreshold);
    etMemContextS = prev;
    atexit_atonexit(atexit_fPowerArmorLowBatterySoundThreshold);
}
}   // namespace ns_init_fPowerArmorLowBatterySoundThreshold

// @f4 0x142a32bf0
namespace ns_init_PowerArmor_fPowerArmorNPCArmorDamageMultiplier {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_PowerArmor_fPowerArmorNPCArmorDamageMultiplier();
extern "C" uint8_t PowerArmor_fPowerArmorNPCArmorDamageMultiplier[];
extern "C" void** SettingT_GameSettingCollection_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_GameSettingCollection_pCollection[0])[1])(SettingT_GameSettingCollection_pCollection, &PowerArmor_fPowerArmorNPCArmorDamageMultiplier);
    etMemContextS = prev;
    atexit_atonexit(atexit_PowerArmor_fPowerArmorNPCArmorDamageMultiplier);
}
}   // namespace ns_init_PowerArmor_fPowerArmorNPCArmorDamageMultiplier

// @f4 0x142a32c60
namespace ns_init_PowerArmor_fPowerArmorPCArmorDamageMultiplier {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_GameSettingCollection_pCollection;
extern uint8_t PowerArmor_fPowerArmorPCArmorDamageMultiplier;

void SettingT_GameSettingCollection_InitCollection();
void SettingDestructor_fPowerArmorPCArmorDamageMultiplier();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_PowerArmor_fPowerArmorPCArmorDamageMultiplier()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_GameSettingCollection_InitCollection();
	SettingT_GameSettingCollection_pCollection->Register(&PowerArmor_fPowerArmorPCArmorDamageMultiplier);
	etMemContextS = saved;
	return atexit_atonexit(SettingDestructor_fPowerArmorPCArmorDamageMultiplier);
}
}   // namespace ns_init_PowerArmor_fPowerArmorPCArmorDamageMultiplier

// @f4 0x142a32cd0
// src: PC_PDB_2019 0x142a32cd0: fPowerArmorPowerDrainPerActionPoint. One definition, two functions: its dynamic initializer 0x142a32cd0 and its atexit
// destructor 0x142ba36b0.
SettingT<GameSettingCollection> fPowerArmorPowerDrainPerActionPoint("fPowerArmorPowerDrainPerActionPoint", 0.5f);

// @f4 0x142a32d40
// src: PC_PDB_2019 0x142a32d40: fPowerArmorPowerDrainPerImpactLand. One definition, two functions: its dynamic initializer 0x142a32d40 and its atexit
// destructor 0x142ba36f0.
SettingT<GameSettingCollection> fPowerArmorPowerDrainPerImpactLand("fPowerArmorPowerDrainPerImpactLand", 10.0f);

// @f4 0x142a32db0
// src: PC_PDB_2019 0x142a32db0: fPowerArmorPowerDrainPerJump. One definition, two functions: its dynamic initializer 0x142a32db0 and its atexit
// destructor 0x142ba3730.
SettingT<GameSettingCollection> fPowerArmorPowerDrainPerJump("fPowerArmorPowerDrainPerJump", 5.0f);

// @f4 0x142a32e20
// src: PC_PDB_2019 0x142a32e20: fPowerArmorPowerDrainPerMeleeAttack. One definition, two functions: its dynamic initializer 0x142a32e20 and its atexit
// destructor 0x142ba3770.
SettingT<GameSettingCollection> fPowerArmorPowerDrainPerMeleeAttack("fPowerArmorPowerDrainPerMeleeAttack", 5.0f);

// @f4 0x142a32e90
// src: PC_PDB_2019 0x142a32e90: fPowerArmorPowerDrainPerSecondRunning. One definition, two functions: its dynamic initializer 0x142a32e90 and its atexit
// destructor 0x142ba37b0.
SettingT<GameSettingCollection> fPowerArmorPowerDrainPerSecondRunning("fPowerArmorPowerDrainPerSecondRunning", 0.5f);

// @f4 0x142a32f00
// src: PC_PDB_2019 0x142a32f00: fReFocusOnDialogueActor. One definition, two functions: its dynamic initializer 0x142a32f00 and its atexit
// destructor 0x142ba37f0.
SettingT<GameSettingCollection> fReFocusOnDialogueActor("fReFocusOnDialogueActor", 1.0f);

// @f4 0x142a32f70
// src: PC_PDB_2019 0x142a32f70: fRechargeGoldMult. One definition, two functions: its dynamic initializer 0x142a32f70 and its atexit
// destructor 0x142ba3830.
SettingT<GameSettingCollection> fRechargeGoldMult("fRechargeGoldMult", 2.0f);

// @f4 0x142a32fe0
// src: PC_PDB_2019 0x142a32fe0: fRemoveExcessDeadComplexTime. One definition, two functions: its dynamic initializer 0x142a32fe0 and its atexit
// destructor 0x142ba3870.
SettingT<GameSettingCollection> fRemoveExcessDeadComplexTime("fRemoveExcessComplexDeadTime", 2.5f);

// @f4 0x142a33050
// src: PC_PDB_2019 0x142a33050: fRemoveExcessDeadTime. One definition, two functions: its dynamic initializer 0x142a33050 and its atexit
// destructor 0x142ba38b0.
SettingT<GameSettingCollection> fRemoveExcessDeadTime("fRemoveExcessDeadTime", 10.0f);

// @f4 0x142a330c0
// src: PC_PDB_2019 0x142a330c0: fRepairMax. One definition, two functions: its dynamic initializer 0x142a330c0 and its atexit
// destructor 0x142ba38f0.
SettingT<GameSettingCollection> fRepairMax("fRepairMax", 2.0f);

// @f4 0x142a33130
// src: PC_PDB_2019 0x142a33130: fRepairMin. One definition, two functions: its dynamic initializer 0x142a33130 and its atexit
// destructor 0x142ba3930.
SettingT<GameSettingCollection> fRepairMin("fRepairMin", 0.5f);

// @f4 0x142a331a0
// src: PC_PDB_2019 0x142a331a0: fRepairScavengeMult. One definition, two functions: its dynamic initializer 0x142a331a0 and its atexit
// destructor 0x142ba3970.
SettingT<GameSettingCollection> fRepairScavengeMult("fRepairScavengeMult", 0.05f);

// @f4 0x142a33210
// src: PC_PDB_2019 0x142a33210: fRepairSkillBase. One definition, two functions: its dynamic initializer 0x142a33210 and its atexit
// destructor 0x142ba39b0.
SettingT<GameSettingCollection> fRepairSkillBase("fRepairSkillBase", 4.0f);

// @f4 0x142a33280
// src: PC_PDB_2019 0x142a33280: fRepairSkillMax. One definition, two functions: its dynamic initializer 0x142a33280 and its atexit
// destructor 0x142ba39f0.
SettingT<GameSettingCollection> fRepairSkillMax("fRepairSkillMax", 9.0f);

// @f4 0x142a332f0
// src: PC_PDB_2019 0x142a332f0: fRumbleBlockStrength. One definition, two functions: its dynamic initializer 0x142a332f0 and its atexit
// destructor 0x142ba3a30.
SettingT<GameSettingCollection> fRumbleBlockStrength("fRumbleBlockStrength", 0.5f);

// @f4 0x142a33360
// src: PC_PDB_2019 0x142a33360: fRumbleBlockTime. One definition, two functions: its dynamic initializer 0x142a33360 and its atexit
// destructor 0x142ba3a70.
SettingT<GameSettingCollection> fRumbleBlockTime("fRumbleBlockTime", 0.3f);

// @f4 0x142a333d0
// src: PC_PDB_2019 0x142a333d0: fRumbleHitBlockedStrength. One definition, two functions: its dynamic initializer 0x142a333d0 and its atexit
// destructor 0x142ba3ab0.
SettingT<GameSettingCollection> fRumbleHitBlockedStrength("fRumbleHitBlockedStrength", 1.0f);

// @f4 0x142a33440
// src: PC_PDB_2019 0x142a33440: fRumbleHitBlockedTime. One definition, two functions: its dynamic initializer 0x142a33440 and its atexit
// destructor 0x142ba3af0.
SettingT<GameSettingCollection> fRumbleHitBlockedTime("fRumbleHitBlockedTime", 0.3f);

// @f4 0x142a334b0
// src: PC_PDB_2019 0x142a334b0: fRumbleHitStrength. One definition, two functions: its dynamic initializer 0x142a334b0 and its atexit
// destructor 0x142ba3b30.
SettingT<GameSettingCollection> fRumbleHitStrength("fRumbleHitStrength", 0.5f);

// @f4 0x142a33520
// src: PC_PDB_2019 0x142a33520: fRumbleHitTime. One definition, two functions: its dynamic initializer 0x142a33520 and its atexit
// destructor 0x142ba3b70.
SettingT<GameSettingCollection> fRumbleHitTime("fRumbleHitTime", 0.3f);

// @f4 0x142a33590
// src: PC_PDB_2019 0x142a33590: fRumblePainStrength. One definition, two functions: its dynamic initializer 0x142a33590 and its atexit
// destructor 0x142ba3bb0.
SettingT<GameSettingCollection> fRumblePainStrength("fRumblePainStrength", 0.75f);

// @f4 0x142a33600
// src: PC_PDB_2019 0x142a33600: fRumblePainTime. One definition, two functions: its dynamic initializer 0x142a33600 and its atexit
// destructor 0x142ba3bf0.
SettingT<GameSettingCollection> fRumblePainTime("fRumblePainTime", 0.5f);

// @f4 0x142a33670
// src: PC_PDB_2019 0x142a33670: fRumbleShakeRadiusMult. One definition, two functions: its dynamic initializer 0x142a33670 and its atexit
// destructor 0x142ba3c30.
SettingT<GameSettingCollection> fRumbleShakeRadiusMult("fRumbleShakeRadiusMult", 1.0f);

// @f4 0x142a336e0
// src: PC_PDB_2019 0x142a336e0: fRumbleShakeTimeMult. One definition, two functions: its dynamic initializer 0x142a336e0 and its atexit
// destructor 0x142ba3c70.
SettingT<GameSettingCollection> fRumbleShakeTimeMult("fRumbleShakeTimeMult", 1.0f);

// @f4 0x142a33750
// src: PC_PDB_2019 0x142a33750: fRumbleStruckStrength. One definition, two functions: its dynamic initializer 0x142a33750 and its atexit
// destructor 0x142ba3cb0.
SettingT<GameSettingCollection> fRumbleStruckStrength("fRumbleStruckStrength", 0.75f);

// @f4 0x142a337c0
// src: PC_PDB_2019 0x142a337c0: fRumbleStruckTime. One definition, two functions: its dynamic initializer 0x142a337c0 and its atexit
// destructor 0x142ba3cf0.
SettingT<GameSettingCollection> fRumbleStruckTime("fRumbleStruckTime", 0.3f);

// @f4 0x142a33830
// src: PC_PDB_2019 0x142a33830: fSayOncePerDayInfoTimer. One definition, two functions: its dynamic initializer 0x142a33830 and its atexit
// destructor 0x142ba3d30.
SettingT<GameSettingCollection> fSayOncePerDayInfoTimer("fSayOncePerDayInfoTimer", 12.0f);

// @f4 0x142a338a0
// src: PC_PDB_2019 0x142a338a0: fShouldersUnderwaterThreshold. One definition, two functions: its dynamic initializer 0x142a338a0 and its atexit
// destructor 0x142ba3d70.
SettingT<GameSettingCollection> fShouldersUnderwaterThreshold("fShouldersUnderwaterThreshold", 0.7f);

// @f4 0x142a33910
// src: PC_PDB_2019 0x142a33910: fSkillUsageLockPickAverage. One definition, two functions: its dynamic initializer 0x142a33910 and its atexit
// destructor 0x142ba3db0.
SettingT<GameSettingCollection> fSkillUsageLockPickAverage("fSkillUsageLockPickAverage", 3.0f);

// @f4 0x142a33980
// src: PC_PDB_2019 0x142a33980: fSkillUsageLockPickBroken. One definition, two functions: its dynamic initializer 0x142a33980 and its atexit
// destructor 0x142ba3df0.
SettingT<GameSettingCollection> fSkillUsageLockPickBroken("fSkillUsageLockPickBroken", 1.0f);

// @f4 0x142a339f0
// src: PC_PDB_2019 0x142a339f0: fSkillUsageLockPickEasy. One definition, two functions: its dynamic initializer 0x142a339f0 and its atexit
// destructor 0x142ba3e30.
SettingT<GameSettingCollection> fSkillUsageLockPickEasy("fSkillUsageLockPickEasy", 2.0f);

// @f4 0x142a33a60
// src: PC_PDB_2019 0x142a33a60: fSkillUsageLockPickHard. One definition, two functions: its dynamic initializer 0x142a33a60 and its atexit
// destructor 0x142ba3e70.
SettingT<GameSettingCollection> fSkillUsageLockPickHard("fSkillUsageLockPickHard", 4.0f);

// @f4 0x142a33ad0
// src: PC_PDB_2019 0x142a33ad0: fSkillUsageLockPickVeryHard. One definition, two functions: its dynamic initializer 0x142a33ad0 and its atexit
// destructor 0x142ba3eb0.
SettingT<GameSettingCollection> fSkillUsageLockPickVeryHard("fSkillUsageLockPickVeryHard", 5.0f);

// @f4 0x142a33b40
// src: PC_PDB_2019 0x142a33b40: fSkillUsageRechargeMult. One definition, two functions: its dynamic initializer 0x142a33b40 and its atexit
// destructor 0x142ba3ef0.
SettingT<GameSettingCollection> fSkillUsageRechargeMult("fSkillUsageRechargeMult", 1.0f);

// @f4 0x142a33bb0
// src: PC_PDB_2019 0x142a33bb0: fSkillUsageSneakHidden. One definition, two functions: its dynamic initializer 0x142a33bb0 and its atexit
// destructor 0x142ba3f30.
SettingT<GameSettingCollection> fSkillUsageSneakHidden("fSkillUsageSneakHidden", 2.5f);

// @f4 0x142a33c20
// src: PC_PDB_2019 0x142a33c20: fSkillUsageSneakPerSecond. One definition, two functions: its dynamic initializer 0x142a33c20 and its atexit
// destructor 0x142ba3f70.
SettingT<GameSettingCollection> fSkillUsageSneakPerSecond("fSkillUsageSneakPerSecond", 0.5f);

// @f4 0x142a33cd0
// src: PC_PDB_2019 0x142a33cd0: fSmithingArmorMax. One definition, two functions: its dynamic initializer 0x142a33cd0 and its atexit
// destructor 0x142ba3fb0.
SettingT<GameSettingCollection> fSmithingArmorMax("fSmithingArmorMax", 10.0f);

// @f4 0x142a33d40
// src: PC_PDB_2019 0x142a33d40: fSmithingWeaponMax. One definition, two functions: its dynamic initializer 0x142a33d40 and its atexit
// destructor 0x142ba3ff0.
SettingT<GameSettingCollection> fSmithingWeaponMax("fSmithingWeaponMax", 10.0f);

// @f4 0x142a33db0
// src: PC_PDB_2019 0x142a33db0: fSpeechCraftBase. One definition, two functions: its dynamic initializer 0x142a33db0 and its atexit
// destructor 0x142ba4030.
SettingT<GameSettingCollection> fSpeechCraftBase("fSpeechCraftBase", 100.0f);

// @f4 0x142a33e20
// src: PC_PDB_2019 0x142a33e20: fSpeechCraftMult. One definition, two functions: its dynamic initializer 0x142a33e20 and its atexit
// destructor 0x142ba4070.
SettingT<GameSettingCollection> fSpeechCraftMult("fSpeechCraftMult", 1.0f);

// @f4 0x142a33e90
// src: PC_PDB_2019 0x142a33e90: fSplashScale1. One definition, two functions: its dynamic initializer 0x142a33e90 and its atexit
// destructor 0x142ba40b0.
SettingT<GameSettingCollection> fSplashScale1("fSplashScale1", 1.0f);

// @f4 0x142a33f00
// src: PC_PDB_2019 0x142a33f00: fSplashScale2. One definition, two functions: its dynamic initializer 0x142a33f00 and its atexit
// destructor 0x142ba40f0.
SettingT<GameSettingCollection> fSplashScale2("fSplashScale2", 0.75f);

// @f4 0x142a33f70
// src: PC_PDB_2019 0x142a33f70: fSplashScale3. One definition, two functions: its dynamic initializer 0x142a33f70 and its atexit
// destructor 0x142ba4130.
SettingT<GameSettingCollection> fSplashScale3("fSplashScale3", 0.4f);

// @f4 0x142a33fe0
// src: PC_PDB_2019 0x142a33fe0: fSplashSoundHeavy. One definition, two functions: its dynamic initializer 0x142a33fe0 and its atexit
// destructor 0x142ba4170.
SettingT<GameSettingCollection> fSplashSoundHeavy("fSplashSoundHeavy", 50.0f);

// @f4 0x142a34050
// src: PC_PDB_2019 0x142a34050: fSplashSoundLight. One definition, two functions: its dynamic initializer 0x142a34050 and its atexit
// destructor 0x142ba41b0.
SettingT<GameSettingCollection> fSplashSoundLight("fSplashSoundLight", 5.0f);

// @f4 0x142a34210
// src: PC_PDB_2019 0x142a34210: fSplashSoundVelocityMult. One definition, two functions: its dynamic initializer 0x142a34210 and its atexit
// destructor 0x142ba42b0.
SettingT<GameSettingCollection> fSplashSoundVelocityMult("fSplashSoundVelocityMult", 0.05f);

// @f4 0x142a34280
// src: PC_PDB_2019 0x142a34280: fSprintActionPointsDrainMult. One definition, two functions: its dynamic initializer 0x142a34280 and its atexit
// destructor 0x142ba42f0.
SettingT<GameSettingCollection> fSprintActionPointsDrainMult("fSprintActionPointsDrainMult", 15.0f);

// @f4 0x142a342f0
// src: PC_PDB_2019 0x142a342f0: fSprintActionPointsEndBase. One definition, two functions: its dynamic initializer 0x142a342f0 and its atexit
// destructor 0x142ba4330.
SettingT<GameSettingCollection> fSprintActionPointsEndBase("fSprintActionPointsEndBase", 1.0f);

// @f4 0x142a34360
// src: PC_PDB_2019 0x142a34360: fSprintActionPointsEndMult. One definition, two functions: its dynamic initializer 0x142a34360 and its atexit
// destructor 0x142ba4370.
SettingT<GameSettingCollection> fSprintActionPointsEndMult("fSprintActionPointsEndMult", 0.0f);

// @f4 0x142a343d0
// src: PC_PDB_2019 0x142a343d0: fSprintActionPointsWeightBase. One definition, two functions: its dynamic initializer 0x142a343d0 and its atexit
// destructor 0x142ba43b0.
SettingT<GameSettingCollection> fSprintActionPointsWeightBase("fSprintActionPointsWeightBase", 1.0f);

// @f4 0x142a34440
// src: PC_PDB_2019 0x142a34440: fSprintActionPointsWeightMult. One definition, two functions: its dynamic initializer 0x142a34440 and its atexit
// destructor 0x142ba43f0.
SettingT<GameSettingCollection> fSprintActionPointsWeightMult("fSprintActionPointsWeightMult", 0.0f);

// @f4 0x142a34590
// src: PC_PDB_2019 0x142a34590: fStatsHealthLevelMult. One definition, two functions: its dynamic initializer 0x142a34590 and its atexit
// destructor 0x142ba44b0.
SettingT<GameSettingCollection> fStatsHealthLevelMult("fStatsHealthLevelMult", 0.1f);

// @f4 0x142a34600
// src: PC_PDB_2019 0x142a34600: fStatsHealthStartMult. One definition, two functions: its dynamic initializer 0x142a34600 and its atexit
// destructor 0x142ba44f0.
SettingT<GameSettingCollection> fStatsHealthStartMult("fStatsHealthStartMult", 0.5f);

// @f4 0x142a34670
// src: PC_PDB_2019 0x142a34670: fSubmergedAngularDamping. One definition, two functions: its dynamic initializer 0x142a34670 and its atexit
// destructor 0x142ba4530.
SettingT<GameSettingCollection> fSubmergedAngularDamping("fSubmergedAngularDamping", 0.75f);

// @f4 0x142a346e0
// src: PC_PDB_2019 0x142a346e0: fSubmergedLODDistance. One definition, two functions: its dynamic initializer 0x142a346e0 and its atexit
// destructor 0x142ba4570.
SettingT<GameSettingCollection> fSubmergedLODDistance("fSubmergedLODDistance", 384.0f);

// @f4 0x142a34750
// src: PC_PDB_2019 0x142a34750: fSubmergedLinearDampingH. One definition, two functions: its dynamic initializer 0x142a34750 and its atexit
// destructor 0x142ba45b0.
SettingT<GameSettingCollection> fSubmergedLinearDampingH("fSubmergedLinearDampingH", 2.0f);

// @f4 0x142a347c0
// src: PC_PDB_2019 0x142a347c0: fSubmergedLinearDampingV. One definition, two functions: its dynamic initializer 0x142a347c0 and its atexit
// destructor 0x142ba45f0.
SettingT<GameSettingCollection> fSubmergedLinearDampingV("fSubmergedLinearDampingV", 4.0f);

// @f4 0x142a34830
// src: PC_PDB_2019 0x142a34830: fSubmergedMaxSpeed. One definition, two functions: its dynamic initializer 0x142a34830 and its atexit
// destructor 0x142ba4630.
SettingT<GameSettingCollection> fSubmergedMaxSpeed("fSubmergedMaxSpeed", 2.0f);

// @f4 0x142a348a0
// src: PC_PDB_2019 0x142a348a0: fSubmergedMaxWaterDistance. One definition, two functions: its dynamic initializer 0x142a348a0 and its atexit
// destructor 0x142ba4670.
SettingT<GameSettingCollection> fSubmergedMaxWaterDistance("fSubmergedMaxWaterDistance", 48.0f);

// @f4 0x142a34910
// src: PC_PDB_2019 0x142a34910: fSweetSpotAverage. One definition, two functions: its dynamic initializer 0x142a34910 and its atexit
// destructor 0x142ba46b0.
SettingT<GameSettingCollection> fSweetSpotAverage("fSweetSpotAverage", 8.0f);

// @f4 0x142a34980
// src: PC_PDB_2019 0x142a34980: fSweetSpotEasy. One definition, two functions: its dynamic initializer 0x142a34980 and its atexit
// destructor 0x142ba46f0.
SettingT<GameSettingCollection> fSweetSpotEasy("fSweetSpotEasy", 17.0f);

// @f4 0x142a349f0
// src: PC_PDB_2019 0x142a349f0: fSweetSpotHard. One definition, two functions: its dynamic initializer 0x142a349f0 and its atexit
// destructor 0x142ba4730.
SettingT<GameSettingCollection> fSweetSpotHard("fSweetSpotHard", 5.0f);

// @f4 0x142a34a60
// src: PC_PDB_2019 0x142a34a60: fSweetSpotVeryHard. One definition, two functions: its dynamic initializer 0x142a34a60 and its atexit
// destructor 0x142ba4770.
SettingT<GameSettingCollection> fSweetSpotVeryHard("fSweetSpotVeryHard", 3.0f);

// @f4 0x142a34ad0
// src: PC_PDB_2019 0x142a34ad0: fTimerForPlayerFurnitureEnter. One definition, two functions: its dynamic initializer 0x142a34ad0 and its atexit
// destructor 0x142ba47b0.
SettingT<GameSettingCollection> fTimerForPlayerFurnitureEnter("fTimerForPlayerFurnitureEnter", 3.0f);

// @f4 0x142a34b40
// src: PC_PDB_2019 0x142a34b40: fTorchEvaluationTimer. One definition, two functions: its dynamic initializer 0x142a34b40 and its atexit
// destructor 0x142ba47f0.
SettingT<GameSettingCollection> fTorchEvaluationTimer("fTorchEvaluationTimer", 5.0f);

// @f4 0x142a34bb0
// src: PC_PDB_2019 0x142a34bb0: fTorchLightLevelInterior. One definition, two functions: its dynamic initializer 0x142a34bb0 and its atexit
// destructor 0x142ba4830.
SettingT<GameSettingCollection> fTorchLightLevelInterior("fTorchLightLevelInterior", 40.0f);

// @f4 0x142a34c20
// src: PC_PDB_2019 0x142a34c20: fTorchLightLevelMorning. One definition, two functions: its dynamic initializer 0x142a34c20 and its atexit
// destructor 0x142ba4870.
SettingT<GameSettingCollection> fTorchLightLevelMorning("fTorchLightLevelMorning", 0.6f);

// @f4 0x142a34c90
// src: PC_PDB_2019 0x142a34c90: fTorchLightLevelNight. One definition, two functions: its dynamic initializer 0x142a34c90 and its atexit
// destructor 0x142ba48b0.
SettingT<GameSettingCollection> fTorchLightLevelNight("fTorchLightLevelNight", 1.2f);

// @f4 0x142a34d00
// src: PC_PDB_2019 0x142a34d00: fTrainingBaseCost. One definition, two functions: its dynamic initializer 0x142a34d00 and its atexit
// destructor 0x142ba48f0.
SettingT<GameSettingCollection> fTrainingBaseCost("fTrainingBaseCost", 50.0f);

// @f4 0x142a34f30
// src: PC_PDB_2019 0x142a34f30: fVATSCriticalChargeMult. One definition, two functions: its dynamic initializer 0x142a34f30 and its atexit
// destructor 0x142ba4a30.
SettingT<GameSettingCollection> fVATSCriticalChargeMult("fVATSCriticalChargeMult", 1.5f);

// @f4 0x142a35010
// src: PC_PDB_2019 0x142a35010: fVATSSmartCameraCheckHeightOffset. One definition, two functions: its dynamic initializer 0x142a35010 and its atexit
// destructor 0x142ba4ab0.
SettingT<GameSettingCollection> fVATSSmartCameraCheckHeightOffset("fVATSSmartCameraCheckHeightOffset", -30.0f);

// @f4 0x142a35080
// src: PC_PDB_2019 0x142a35080: fVATSSmartCameraCheckStepCount. One definition, two functions: its dynamic initializer 0x142a35080 and its atexit
// destructor 0x142ba4af0.
SettingT<GameSettingCollection> fVATSSmartCameraCheckStepCount("fVATSSmartCameraCheckStepCount", 5.0f);

// @f4 0x142a350f0
// src: PC_PDB_2019 0x142a350f0: fVATSSmartCameraCheckStepDistance. One definition, two functions: its dynamic initializer 0x142a350f0 and its atexit
// destructor 0x142ba4b30.
SettingT<GameSettingCollection> fVATSSmartCameraCheckStepDistance("fVATSSmartCameraCheckStepDistance", 128.0f);

// @f4 0x142a35160
// src: PC_PDB_2019 0x142a35160: fValueofItemForNoOwnership. One definition, two functions: its dynamic initializer 0x142a35160 and its atexit
// destructor 0x142ba4b70.
SettingT<GameSettingCollection> fValueofItemForNoOwnership("fValueofItemForNoOwnership", 45.0f);

// @f4 0x142a351d0
// src: PC_PDB_2019 0x142a351d0: fXPDeathRewardHealthThreshold. One definition, two functions: its dynamic initializer 0x142a351d0 and its atexit
// destructor 0x142ba4bb0.
SettingT<GameSettingCollection> fXPDeathRewardHealthThreshold("fXPDeathRewardHealthThreshold", 0.75f);

// @f4 0x142a35240
// src: PC_PDB_2019 0x142a35240: fZKeyComplexHelperMinDistance. One definition, two functions: its dynamic initializer 0x142a35240 and its atexit
// destructor 0x142ba4bf0.
SettingT<GameSettingCollection> fZKeyComplexHelperMinDistance("fZKeyComplexHelperMinDistance", 6.0f);

// @f4 0x142a352b0
// src: PC_PDB_2019 0x142a352b0: fZKeyComplexHelperScale. One definition, two functions: its dynamic initializer 0x142a352b0 and its atexit
// destructor 0x142ba4c30.
SettingT<GameSettingCollection> fZKeyComplexHelperScale("fZKeyComplexHelperScale", 2.0f);

// @f4 0x142a35320
// src: PC_PDB_2019 0x142a35320: fZKeyComplexHelperWeightMax. One definition, two functions: its dynamic initializer 0x142a35320 and its atexit
// destructor 0x142ba4c70.
SettingT<GameSettingCollection> fZKeyComplexHelperWeightMax("fZKeyComplexHelperWeightMax", 100.0f);

// @f4 0x142a35390
// src: PC_PDB_2019 0x142a35390: fZKeyComplexHelperWeightMin. One definition, two functions: its dynamic initializer 0x142a35390 and its atexit
// destructor 0x142ba4cb0.
SettingT<GameSettingCollection> fZKeyComplexHelperWeightMin("fZKeyComplexHelperWeightMin", 0.0f);

// @f4 0x142a35400
// src: PC_PDB_2019 0x142a35400: fZKeyHeavyWeight. One definition, two functions: its dynamic initializer 0x142a35400 and its atexit
// destructor 0x142ba4cf0.
SettingT<GameSettingCollection> fZKeyHeavyWeight("fZKeyHeavyWeight", 75.0f);

// @f4 0x142a35470
// src: PC_PDB_2019 0x142a35470: fZKeyMaxContactDistance. One definition, two functions: its dynamic initializer 0x142a35470 and its atexit
// destructor 0x142ba4d30.
SettingT<GameSettingCollection> fZKeyMaxContactDistance("fZKeyMaxContactDistance", 10.0f);

// @f4 0x142a354e0
// src: PC_PDB_2019 0x142a354e0: fZKeyMaxContactMassRatio. One definition, two functions: its dynamic initializer 0x142a354e0 and its atexit
// destructor 0x142ba4d70.
SettingT<GameSettingCollection> fZKeyMaxContactMassRatio("fZKeyMaxContactMassRatio", 4.0f);

// @f4 0x142a35550
// src: PC_PDB_2019 0x142a35550: fZKeyMaxForce. One definition, two functions: its dynamic initializer 0x142a35550 and its atexit
// destructor 0x142ba4db0.
SettingT<GameSettingCollection> fZKeyMaxForce("fZKeyMaxForce", 250.0f);

// @f4 0x142a355c0
// src: PC_PDB_2019 0x142a355c0: fZKeyMaxForceScaleHigh. One definition, two functions: its dynamic initializer 0x142a355c0 and its atexit
// destructor 0x142ba4df0.
SettingT<GameSettingCollection> fZKeyMaxForceScaleHigh("fZKeyMaxForceScaleHigh", 1.0f);

// @f4 0x142a35630
// src: PC_PDB_2019 0x142a35630: fZKeyMaxForceScaleLow. One definition, two functions: its dynamic initializer 0x142a35630 and its atexit
// destructor 0x142ba4e30.
SettingT<GameSettingCollection> fZKeyMaxForceScaleLow("fZKeyMaxForceScaleLow", 0.2f);

// @f4 0x142a356a0
// src: PC_PDB_2019 0x142a356a0: fZKeyMaxForceWeightHigh. One definition, two functions: its dynamic initializer 0x142a356a0 and its atexit
// destructor 0x142ba4e70.
SettingT<GameSettingCollection> fZKeyMaxForceWeightHigh("fZKeyMaxForceWeightHigh", 300.0f);

// @f4 0x142a35710
// src: PC_PDB_2019 0x142a35710: fZKeyMaxForceWeightLow. One definition, two functions: its dynamic initializer 0x142a35710 and its atexit
// destructor 0x142ba4eb0.
SettingT<GameSettingCollection> fZKeyMaxForceWeightLow("fZKeyMaxForceWeightLow", 0.0f);

// @f4 0x142a35780
// src: PC_PDB_2019 0x142a35780: fZKeyObjectDamping. One definition, two functions: its dynamic initializer 0x142a35780 and its atexit
// destructor 0x142ba4ef0.
SettingT<GameSettingCollection> fZKeyObjectDamping("fZKeyObjectDamping", 0.75f);

// @f4 0x142a357f0
// src: PC_PDB_2019 0x142a357f0: fZKeySpringDamping. One definition, two functions: its dynamic initializer 0x142a357f0 and its atexit
// destructor 0x142ba4f30.
SettingT<GameSettingCollection> fZKeySpringDamping("fZKeySpringDamping", 0.5f);

// @f4 0x142a35860
// src: PC_PDB_2019 0x142a35860: fZKeySpringElasticity. One definition, two functions: its dynamic initializer 0x142a35860 and its atexit
// destructor 0x142ba4f70.
SettingT<GameSettingCollection> fZKeySpringElasticity("fZKeySpringElasticity", 0.2f);

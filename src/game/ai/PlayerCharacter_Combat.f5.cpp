// Functions of game/ai/PlayerCharacter_Combat in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aabfa0
namespace ns_init_fDialogueMagnetismFalloffBorder {
// src: PC_PDB_2019 0x142aabfa0: fDialogueMagnetismFalloffBorder. One definition, two functions: its dynamic initializer 0x142aabfa0 and its atexit
// destructor 0x142be3b80.
SettingT<INISettingCollection> fDialogueMagnetismFalloffBorder("fDialogueMagnetismFalloffBorder:Dialogue", 135.0f);
}   // namespace ns_init_fDialogueMagnetismFalloffBorder

// @f4 0x142aac010
namespace ns_init_fDialogueMagnetismInputMovementLimit {
// src: PC_PDB_2019 0x142aac010: fDialogueMagnetismInputMovementLimit. One definition, two functions: its dynamic initializer 0x142aac010 and its atexit
// destructor 0x142be3bc0.
SettingT<INISettingCollection> fDialogueMagnetismInputMovementLimit("fDialogueMagnetismInputMovementLimit:Dialogue", 0.5f);
}   // namespace ns_init_fDialogueMagnetismInputMovementLimit

// @f4 0x142aac080
namespace ns_init_fDialogueMagnetismInputRotationLimit {
// src: PC_PDB_2019 0x142aac080: fDialogueMagnetismInputRotationLimit. One definition, two functions: its dynamic initializer 0x142aac080 and its atexit
// destructor 0x142be3c00.
SettingT<INISettingCollection> fDialogueMagnetismInputRotationLimit("fDialogueMagnetismInputRotationLimit:Dialogue", 0.5f);
}   // namespace ns_init_fDialogueMagnetismInputRotationLimit

// @f4 0x142aac0f0
namespace ns_init_fIronSightsZoomDefault {
// src: PC_PDB_2019 0x142aac0f0: fIronSightsZoomDefault. One definition, two functions: its dynamic initializer 0x142aac0f0 and its atexit
// destructor 0x142be3c40.
SettingT<INISettingCollection> fIronSightsZoomDefault("fIronSightsZoomDefault:Combat", 50.0f);
}   // namespace ns_init_fIronSightsZoomDefault

// @f4 0x142aac320
namespace ns_init_fMagnetismFalloffBorderMinRange {
// src: PC_PDB_2019 0x142aac320: fMagnetismFalloffBorderMinRange. One definition, two functions: its dynamic initializer 0x142aac320 and its atexit
// destructor 0x142be3d80.
SettingT<INISettingCollection> fMagnetismFalloffBorderMinRange("fMagnetismFalloffBorderMinRange:Combat", 0.01f);
}   // namespace ns_init_fMagnetismFalloffBorderMinRange

// @f4 0x142aac390
namespace ns_init_fMagnetismFalloffBorderWidth {
// src: PC_PDB_2019 0x142aac390: fMagnetismFalloffBorderWidth. One definition, two functions: its dynamic initializer 0x142aac390 and its atexit
// destructor 0x142be3dc0.
SettingT<INISettingCollection> fMagnetismFalloffBorderWidth("fMagnetismFalloffBorderWidth:Combat", 100.0f);
}   // namespace ns_init_fMagnetismFalloffBorderWidth

// @f4 0x142aac400
namespace ns_init_fMagnetismFalloffExponent {
// src: PC_PDB_2019 0x142aac400: fMagnetismFalloffExponent. One definition, two functions: its dynamic initializer 0x142aac400 and its atexit
// destructor 0x142be3e00.
SettingT<INISettingCollection> fMagnetismFalloffExponent("fMagnetismFalloffExponent:Combat", 0.7f);
}   // namespace ns_init_fMagnetismFalloffExponent

// @f4 0x142aac470
namespace ns_init_fMagnetismInputMovementLimit {
// src: PC_PDB_2019 0x142aac470: fMagnetismInputMovementLimit. One definition, two functions: its dynamic initializer 0x142aac470 and its atexit
// destructor 0x142be3e40.
SettingT<INISettingCollection> fMagnetismInputMovementLimit("fMagnetismInputMovementLimit:Combat", 0.45f);
}   // namespace ns_init_fMagnetismInputMovementLimit

// @f4 0x142aac4e0
namespace ns_init_fMagnetismInputRotationPitchLimit {
// src: PC_PDB_2019 0x142aac4e0: fMagnetismInputRotationPitchLimit. One definition, two functions: its dynamic initializer 0x142aac4e0 and its atexit
// destructor 0x142be3e80.
SettingT<INISettingCollection> fMagnetismInputRotationPitchLimit("fMagnetismInputRotationPitchLimit:Combat", 0.3f);
}   // namespace ns_init_fMagnetismInputRotationPitchLimit

// @f4 0x142aac5c0
namespace ns_init_fMagnetismInputRotationTargetMoveYawLimit {
// src: PC_PDB_2019 0x142aac5c0: fMagnetismInputRotationTargetMoveYawLimit. One definition, two functions: its dynamic initializer 0x142aac5c0 and its atexit
// destructor 0x142be3f00.
SettingT<INISettingCollection> fMagnetismInputRotationTargetMoveYawLimit("fMagnetismInputRotationTargetMoveYawLimit:Combat", 0.1f);
}   // namespace ns_init_fMagnetismInputRotationTargetMoveYawLimit

// @f4 0x142aac630
namespace ns_init_fMagnetismInputRotationYawLimit {
// src: PC_PDB_2019 0x142aac630: fMagnetismInputRotationYawLimit. One definition, two functions: its dynamic initializer 0x142aac630 and its atexit
// destructor 0x142be3f40.
SettingT<INISettingCollection> fMagnetismInputRotationYawLimit("fMagnetismInputRotationYawLimit:Combat", 0.6f);
}   // namespace ns_init_fMagnetismInputRotationYawLimit

// @f4 0x142aac6a0
namespace ns_init_fMagnetismMaxActorDistance {
// src: PC_PDB_2019 0x142aac6a0: fMagnetismMaxActorDistance. One definition, two functions: its dynamic initializer 0x142aac6a0 and its atexit
// destructor 0x142be3f80.
SettingT<INISettingCollection> fMagnetismMaxActorDistance("fMagnetismMaxActorDistance:Combat", 6000.0f);
}   // namespace ns_init_fMagnetismMaxActorDistance

// @f4 0x142aac710
namespace ns_init_fMagnetismMeleeMovementLimit {
// src: PC_PDB_2019 0x142aac710: fMagnetismMeleeMovementLimit. One definition, two functions: its dynamic initializer 0x142aac710 and its atexit
// destructor 0x142be3fc0.
SettingT<INISettingCollection> fMagnetismMeleeMovementLimit("fMagnetismMeleeMovementLimit:Combat", 0.45f);
}   // namespace ns_init_fMagnetismMeleeMovementLimit

// @f4 0x142aac780
namespace ns_init_fMagnetismMeleeRotationPitchLimit {
// src: PC_PDB_2019 0x142aac780: fMagnetismMeleeRotationPitchLimit. One definition, two functions: its dynamic initializer 0x142aac780 and its atexit
// destructor 0x142be4000.
SettingT<INISettingCollection> fMagnetismMeleeRotationPitchLimit("fMagnetismMeleeRotationPitchLimit:Combat", 0.3f);
}   // namespace ns_init_fMagnetismMeleeRotationPitchLimit

// @f4 0x142aac7f0
namespace ns_init_fMagnetismMeleeRotationYawLimit {
// src: PC_PDB_2019 0x142aac7f0: fMagnetismMeleeRotationYawLimit. One definition, two functions: its dynamic initializer 0x142aac7f0 and its atexit
// destructor 0x142be4040.
SettingT<INISettingCollection> fMagnetismMeleeRotationYawLimit("fMagnetismMeleeRotationYawLimit:Combat", 0.6f);
}   // namespace ns_init_fMagnetismMeleeRotationYawLimit

// @f4 0x142aac860
namespace ns_init_fMagnetismMinActorWidth {
// src: PC_PDB_2019 0x142aac860: fMagnetismMinActorWidth. One definition, two functions: its dynamic initializer 0x142aac860 and its atexit
// destructor 0x142be4080.
SettingT<INISettingCollection> fMagnetismMinActorWidth("fMagnetismMinActorWidth:Combat", 60.0f);
}   // namespace ns_init_fMagnetismMinActorWidth

// @f4 0x142aac8d0
namespace ns_init_fMagnetismObjHeadingMult {
// src: PC_PDB_2019 0x142aac8d0: fMagnetismObjHeadingMult. One definition, two functions: its dynamic initializer 0x142aac8d0 and its atexit
// destructor 0x142be40c0.
SettingT<INISettingCollection> fMagnetismObjHeadingMult("fMagnetismObjHeadingMult:Combat", 0.3f);
}   // namespace ns_init_fMagnetismObjHeadingMult

// @f4 0x142aac940
namespace ns_init_fMagnetismObjLookingMult {
// src: PC_PDB_2019 0x142aac940: fMagnetismObjLookingMult. One definition, two functions: its dynamic initializer 0x142aac940 and its atexit
// destructor 0x142be4100.
SettingT<INISettingCollection> fMagnetismObjLookingMult("fMagnetismObjLookingMult:Combat", 0.0f);
}   // namespace ns_init_fMagnetismObjLookingMult

// @f4 0x142aac9b0
namespace ns_init_fMagnetismSightsFalloffBorderWidth {
// src: PC_PDB_2019 0x142aac9b0: fMagnetismSightsFalloffBorderWidth. One definition, two functions: its dynamic initializer 0x142aac9b0 and its atexit
// destructor 0x142be4140.
SettingT<INISettingCollection> fMagnetismSightsFalloffBorderWidth("fMagnetismSightsFalloffBorderWidth:Combat", 100.0f);
}   // namespace ns_init_fMagnetismSightsFalloffBorderWidth

// @f4 0x142aaca20
namespace ns_init_fMagnetismSightsInputRotationTargetMoveYaw {
// src: PC_PDB_2019 0x142aaca20: fMagnetismSightsInputRotationTargetMoveYaw. One definition, two functions: its dynamic initializer 0x142aaca20 and its atexit
// destructor 0x142be4180.
SettingT<INISettingCollection> fMagnetismSightsInputRotationTargetMoveYaw("fMagnetismSightsInputRotationTargetMoveYaw:Combat", 0.4f);
}   // namespace ns_init_fMagnetismSightsInputRotationTargetMoveYaw

// @f4 0x142aaca90
namespace ns_init_fMagnetismSightsMovementLimit {
// src: PC_PDB_2019 0x142aaca90: fMagnetismSightsMovementLimit. One definition, two functions: its dynamic initializer 0x142aaca90 and its atexit
// destructor 0x142be41c0.
SettingT<INISettingCollection> fMagnetismSightsMovementLimit("fMagnetismSightsMovementLimit:Combat", 0.45f);
}   // namespace ns_init_fMagnetismSightsMovementLimit

// @f4 0x142aacb00
namespace ns_init_fMagnetismSightsRotationPitchLimit {
// src: PC_PDB_2019 0x142aacb00: fMagnetismSightsRotationPitchLimit. One definition, two functions: its dynamic initializer 0x142aacb00 and its atexit
// destructor 0x142be4200.
SettingT<INISettingCollection> fMagnetismSightsRotationPitchLimit("fMagnetismSightsRotationPitchLimit:Combat", 0.45f);
}   // namespace ns_init_fMagnetismSightsRotationPitchLimit

// @f4 0x142aacb70
namespace ns_init_fMagnetismSightsRotationYawLimit {
// src: PC_PDB_2019 0x142aacb70: fMagnetismSightsRotationYawLimit. One definition, two functions: its dynamic initializer 0x142aacb70 and its atexit
// destructor 0x142be4240.
SettingT<INISettingCollection> fMagnetismSightsRotationYawLimit("fMagnetismSightsRotationYawLimit:Combat", 0.6f);
}   // namespace ns_init_fMagnetismSightsRotationYawLimit

// @f4 0x142aacbe0
namespace ns_init_fMagnetismStrafeMinDistance {
// src: PC_PDB_2019 0x142aacbe0: fMagnetismStrafeMinDistance. One definition, two functions: its dynamic initializer 0x142aacbe0 and its atexit
// destructor 0x142be4280.
SettingT<INISettingCollection> fMagnetismStrafeMinDistance("fMagnetismStrafeMinDistance:Combat", 200.0f);
}   // namespace ns_init_fMagnetismStrafeMinDistance

// @f4 0x142aacc50
namespace ns_init_fMagnetismTargetScoreAngleWeight {
// src: PC_PDB_2019 0x142aacc50: fMagnetismTargetScoreAngleWeight. One definition, two functions: its dynamic initializer 0x142aacc50 and its atexit
// destructor 0x142be42c0.
SettingT<INISettingCollection> fMagnetismTargetScoreAngleWeight("fMagnetismTargetScoreAngleWeight:Combat", 6000.0f);
}   // namespace ns_init_fMagnetismTargetScoreAngleWeight

// @f4 0x142aaccc0
namespace ns_init_fMagnetismTargetSpeedMax {
// src: PC_PDB_2019 0x142aaccc0: fMagnetismTargetSpeedMax. One definition, two functions: its dynamic initializer 0x142aaccc0 and its atexit
// destructor 0x142be4300.
SettingT<INISettingCollection> fMagnetismTargetSpeedMax("fMagnetismTargetSpeedMax:Combat", 300.0f);
}   // namespace ns_init_fMagnetismTargetSpeedMax

// @f4 0x142aacd30
namespace ns_init_fMagnetismZeroInputFalloffSec {
// src: PC_PDB_2019 0x142aacd30: fMagnetismZeroInputFalloffSec. One definition, two functions: its dynamic initializer 0x142aacd30 and its atexit
// destructor 0x142be4340.
SettingT<INISettingCollection> fMagnetismZeroInputFalloffSec("fMagnetismZeroInputFalloffSec:Combat", 0.33f);
}   // namespace ns_init_fMagnetismZeroInputFalloffSec

// @f4 0x142aacde0
namespace ns_init_fPlayerBulletAutoAimControllerOffset {
// src: PC_PDB_2019 0x142aacde0: fPlayerBulletAutoAimControllerOffset. One definition, two functions: its dynamic initializer 0x142aacde0 and its atexit
// destructor 0x142be4380.
SettingT<INISettingCollection> fPlayerBulletAutoAimControllerOffset("fPlayerBulletAutoAimControllerOffset:General", 200.0f);
}   // namespace ns_init_fPlayerBulletAutoAimControllerOffset

// @f4 0x142aace90
namespace ns_init_fTeammateAutoAimScreenMult {
// src: PC_PDB_2019 0x142aace90: fTeammateAutoAimScreenMult. One definition, two functions: its dynamic initializer 0x142aace90 and its atexit
// destructor 0x142be43c0.
SettingT<INISettingCollection> fTeammateAutoAimScreenMult("fTeammateAutoAimScreenMult:Combat", 4.0f);
}   // namespace ns_init_fTeammateAutoAimScreenMult

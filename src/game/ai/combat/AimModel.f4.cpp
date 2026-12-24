// Functions of game/ai/combat/AimModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a703e0
namespace ns_init_bAimModelCrippledLimbsAffectPlayer {
// src: PC_PDB_2019 0x142a703e0: bAimModelCrippledLimbsAffectPlayer. One definition, two functions: its dynamic initializer 0x142a703e0 and its atexit
// destructor 0x142bc4790.
SettingT<GameSettingCollection> bAimModelCrippledLimbsAffectPlayer("bAimModelCrippledLimbsAffectPlayer", true);
}   // namespace ns_init_bAimModelCrippledLimbsAffectPlayer

// @f4 0x142a706e0
namespace ns_init_fAimModelFireConeAngleLimitMin {
// src: PC_PDB_2019 0x142a706e0: fAimModelFireConeAngleLimitMin. One definition, two functions: its dynamic initializer 0x142a706e0 and its atexit
// destructor 0x142bc4950.
SettingT<GameSettingCollection> fAimModelFireConeAngleLimitMin("fAimModelFireConeAngleLimitMin", 20.0f);
}   // namespace ns_init_fAimModelFireConeAngleLimitMin

// @f4 0x142a709b0
namespace ns_init_uAimModelContinuousShotBreakMs {
// src: PC_PDB_2019 0x142a709b0: uAimModelContinuousShotBreakMs. One definition, two functions: its dynamic initializer 0x142a709b0 and its atexit
// destructor 0x142bc4a90.
SettingT<GameSettingCollection> uAimModelContinuousShotBreakMs("uAimModelContinuousShotBreakMs", 200u);
}   // namespace ns_init_uAimModelContinuousShotBreakMs

// @f4 0x142a70a10
namespace ns_init_uAimModelRecoilDecreaseDelayMs {
// src: PC_PDB_2019 0x142a70a10: uAimModelRecoilDecreaseDelayMs. One definition, two functions: its dynamic initializer 0x142a70a10 and its atexit
// destructor 0x142bc4ad0.
SettingT<GameSettingCollection> uAimModelRecoilDecreaseDelayMs("uAimModelRecoilDecreaseDelayMs", 200u);
}   // namespace ns_init_uAimModelRecoilDecreaseDelayMs

// @f4 0x142bc4790
namespace ns_atexit_bAimModelCrippledLimbsAffectPlayer {
// src: PC_PDB_2019 0x142a703e0: bAimModelCrippledLimbsAffectPlayer. One definition, two functions: its dynamic initializer 0x142a703e0 and its atexit
// destructor 0x142bc4790.
SettingT<GameSettingCollection> bAimModelCrippledLimbsAffectPlayer("bAimModelCrippledLimbsAffectPlayer", true);
}   // namespace ns_atexit_bAimModelCrippledLimbsAffectPlayer

// @f4 0x142bc47d0
namespace ns_atexit_fAimModelAIAccuracyConeMaxExtentOffsetMax {
// src: PC_PDB_2019 0x142a70440: fAimModelAIAccuracyConeMaxExtentOffsetMax. One definition, two functions: its dynamic initializer 0x142a70440 and its atexit
// destructor 0x142bc47d0.
SettingT<GameSettingCollection> fAimModelAIAccuracyConeMaxExtentOffsetMax("fAimModelAIAccuracyConeMaxExtentOffsetMax", 0.0f);
}   // namespace ns_atexit_fAimModelAIAccuracyConeMaxExtentOffsetMax

// @f4 0x142bc4810
namespace ns_atexit_fAimModelAIAccuracyConeMaxExtentOffsetMin {
// src: PC_PDB_2019 0x142a704b0: fAimModelAIAccuracyConeMaxExtentOffsetMin. One definition, two functions: its dynamic initializer 0x142a704b0 and its atexit
// destructor 0x142bc4810.
SettingT<GameSettingCollection> fAimModelAIAccuracyConeMaxExtentOffsetMin("fAimModelAIAccuracyConeMaxExtentOffsetMin", 10.0f);
}   // namespace ns_atexit_fAimModelAIAccuracyConeMaxExtentOffsetMin

// @f4 0x142bc4850
namespace ns_atexit_fAimModelAIAccuracyConeMinExtentOffsetMax {
// src: PC_PDB_2019 0x142a70520: fAimModelAIAccuracyConeMinExtentOffsetMax. One definition, two functions: its dynamic initializer 0x142a70520 and its atexit
// destructor 0x142bc4850.
SettingT<GameSettingCollection> fAimModelAIAccuracyConeMinExtentOffsetMax("fAimModelAIAccuracyConeMinExtentOffsetMax", 0.0f);
}   // namespace ns_atexit_fAimModelAIAccuracyConeMinExtentOffsetMax

// @f4 0x142bc4890
namespace ns_atexit_fAimModelAIAccuracyConeMinExtentOffsetMin {
// src: PC_PDB_2019 0x142a70590: fAimModelAIAccuracyConeMinExtentOffsetMin. One definition, two functions: its dynamic initializer 0x142a70590 and its atexit
// destructor 0x142bc4890.
SettingT<GameSettingCollection> fAimModelAIAccuracyConeMinExtentOffsetMin("fAimModelAIAccuracyConeMinExtentOffsetMin", 5.0f);
}   // namespace ns_atexit_fAimModelAIAccuracyConeMinExtentOffsetMin

// @f4 0x142bc48d0
namespace ns_atexit_fAimModelAIIronSightsConeMult {
// src: PC_PDB_2019 0x142a70600: fAimModelAIIronSightsConeMult. One definition, two functions: its dynamic initializer 0x142a70600 and its atexit
// destructor 0x142bc48d0.
SettingT<GameSettingCollection> fAimModelAIIronSightsConeMult("fAimModelAIIronSightsConeMult", 0.3f);
}   // namespace ns_atexit_fAimModelAIIronSightsConeMult

// @f4 0x142bc4910
namespace ns_atexit_fAimModelFireConeAngleLimitMax {
// src: PC_PDB_2019 0x142a70670: fAimModelFireConeAngleLimitMax. One definition, two functions: its dynamic initializer 0x142a70670 and its atexit
// destructor 0x142bc4910.
SettingT<GameSettingCollection> fAimModelFireConeAngleLimitMax("fAimModelFireConeAngleLimitMax", 30.0f);
}   // namespace ns_atexit_fAimModelFireConeAngleLimitMax

// @f4 0x142bc4950
namespace ns_atexit_fAimModelFireConeAngleLimitMin {
// src: PC_PDB_2019 0x142a706e0: fAimModelFireConeAngleLimitMin. One definition, two functions: its dynamic initializer 0x142a706e0 and its atexit
// destructor 0x142bc4950.
SettingT<GameSettingCollection> fAimModelFireConeAngleLimitMin("fAimModelFireConeAngleLimitMin", 20.0f);
}   // namespace ns_atexit_fAimModelFireConeAngleLimitMin

// @f4 0x142bc4990
namespace ns_atexit_fAimModelPlayer3rdSightsConeMultMin {
// src: PC_PDB_2019 0x142a70750: fAimModelPlayer3rdSightsConeMultMin. One definition, two functions: its dynamic initializer 0x142a70750 and its atexit
// destructor 0x142bc4990.
SettingT<GameSettingCollection> fAimModelPlayer3rdSightsConeMultMin("fAimModelPlayer3rdSightsConeMultMin", 0.2f);
}   // namespace ns_atexit_fAimModelPlayer3rdSightsConeMultMin

// @f4 0x142bc49d0
namespace ns_atexit_fAimModelRecoilMaxYawDeg {
// src: PC_PDB_2019 0x142a707c0: fAimModelRecoilMaxYawDeg. One definition, two functions: its dynamic initializer 0x142a707c0 and its atexit
// destructor 0x142bc49d0.
SettingT<GameSettingCollection> fAimModelRecoilMaxYawDeg("fAimModelRecoilMaxYawDeg", 5.0f);
}   // namespace ns_atexit_fAimModelRecoilMaxYawDeg

// @f4 0x142bc4a10
namespace ns_atexit_fAimModelRecoilRunawayExp {
// src: PC_PDB_2019 0x142a70830: fAimModelRecoilRunawayExp. One definition, two functions: its dynamic initializer 0x142a70830 and its atexit
// destructor 0x142bc4a10.
SettingT<GameSettingCollection> fAimModelRecoilRunawayExp("fAimModelRecoilRunawayExp", 3.0f);
}   // namespace ns_atexit_fAimModelRecoilRunawayExp

// @f4 0x142bc4a50
namespace ns_atexit_fAimModelRecoilSpringForce {
// src: PC_PDB_2019 0x142a708a0: fAimModelRecoilSpringForce. One definition, two functions: its dynamic initializer 0x142a708a0 and its atexit
// destructor 0x142bc4a50.
SettingT<GameSettingCollection> fAimModelRecoilSpringForce("fAimModelRecoilSpringForce", 3000.0f);
}   // namespace ns_atexit_fAimModelRecoilSpringForce

// @f4 0x142bc4a90
namespace ns_atexit_uAimModelContinuousShotBreakMs {
// src: PC_PDB_2019 0x142a709b0: uAimModelContinuousShotBreakMs. One definition, two functions: its dynamic initializer 0x142a709b0 and its atexit
// destructor 0x142bc4a90.
SettingT<GameSettingCollection> uAimModelContinuousShotBreakMs("uAimModelContinuousShotBreakMs", 200u);
}   // namespace ns_atexit_uAimModelContinuousShotBreakMs

// @f4 0x142bc4ad0
namespace ns_atexit_uAimModelRecoilDecreaseDelayMs {
// src: PC_PDB_2019 0x142a70a10: uAimModelRecoilDecreaseDelayMs. One definition, two functions: its dynamic initializer 0x142a70a10 and its atexit
// destructor 0x142bc4ad0.
SettingT<GameSettingCollection> uAimModelRecoilDecreaseDelayMs("uAimModelRecoilDecreaseDelayMs", 200u);
}   // namespace ns_atexit_uAimModelRecoilDecreaseDelayMs

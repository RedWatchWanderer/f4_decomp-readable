// Functions of bsshader/ImageSpaceEffectAmbientOcclusion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142c0a320
namespace ns_atexit_fAOBlurSigma {
// src: PC_PDB_2019 0x142b4d040: fAOBlurSigma. One definition, two functions: its dynamic initializer 0x142b4d040 and its atexit
// destructor 0x142c0a320.
SettingT<INISettingCollection> fAOBlurSigma("fAOBlurSigma:Display", 1.5f);
}   // namespace ns_atexit_fAOBlurSigma

// @f4 0x142c0a360
namespace ns_atexit_fAOLightingStrength {
// src: PC_PDB_2019 0x142b4d0b0: fAOLightingStrength. One definition, two functions: its dynamic initializer 0x142b4d0b0 and its atexit
// destructor 0x142c0a360.
SettingT<INISettingCollection> fAOLightingStrength("fAOLightingStrength:Display", 1.0f);
}   // namespace ns_atexit_fAOLightingStrength

// @f4 0x142c0a3a0
namespace ns_atexit_fAORadius {
// src: PC_PDB_2019 0x142b4d120: fAORadius. One definition, two functions: its dynamic initializer 0x142b4d120 and its atexit
// destructor 0x142c0a3a0.
SettingT<INISettingCollection> fAORadius("fAORadius:Display", 20.0f);
}   // namespace ns_atexit_fAORadius

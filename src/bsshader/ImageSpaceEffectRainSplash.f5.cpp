// Functions of bsshader/ImageSpaceEffectRainSplash in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4df90
namespace ns_init_fDensityDistModifier {
// src: PC_PDB_2019 0x142b4df90: fDensityDistModifier. One definition, two functions: its dynamic initializer 0x142b4df90 and its atexit
// destructor 0x142c0ac70.
SettingT<INISettingCollection> fDensityDistModifier("fDensityDistModifier", 0.089f);
}   // namespace ns_init_fDensityDistModifier

// @f4 0x142b4e000
namespace ns_init_fMaxSplashSize {
// src: PC_PDB_2019 0x142b4e000: fMaxSplashSize. One definition, two functions: its dynamic initializer 0x142b4e000 and its atexit
// destructor 0x142c0acb0.
SettingT<INISettingCollection> fMaxSplashSize("fMaxSplashSize", 8.0f);
}   // namespace ns_init_fMaxSplashSize

// @f4 0x142b4e070
namespace ns_init_fMinSplashSize {
// src: PC_PDB_2019 0x142b4e070: fMinSplashSize. One definition, two functions: its dynamic initializer 0x142b4e070 and its atexit
// destructor 0x142c0acf0.
SettingT<INISettingCollection> fMinSplashSize("fMinSplashSize", 3.0f);
}   // namespace ns_init_fMinSplashSize

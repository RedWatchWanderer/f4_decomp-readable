// Functions of bsshader/ImageSpaceEffectRainSplash in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4df30
namespace ns_init_bRainSplash {
// src: PC_PDB_2019 0x142b4df30: bRainSplash. One definition, two functions: its dynamic initializer 0x142b4df30 and its atexit
// destructor 0x142c0ac30.
SettingT<INISettingCollection> bRainSplash("bRainSplash", false);
}   // namespace ns_init_bRainSplash

// @f4 0x142b4e0e0
namespace ns_init_uMaxRainSplashPerFrame {
// src: PC_PDB_2019 0x142b4e0e0: uMaxRainSplashPerFrame. One definition, two functions: its dynamic initializer 0x142b4e0e0 and its atexit
// destructor 0x142c0ad30.
SettingT<INISettingCollection> uMaxRainSplashPerFrame("uMaxRainSplashPerFrame", 32u);
}   // namespace ns_init_uMaxRainSplashPerFrame

// @f4 0x142b4e140
namespace ns_init_uRainSplashBufferSize {
// src: PC_PDB_2019 0x142b4e140: uRainSplashBufferSize. One definition, two functions: its dynamic initializer 0x142b4e140 and its atexit
// destructor 0x142c0ad70.
SettingT<INISettingCollection> uRainSplashBufferSize("uRainSplashBufferSize", 16u);
}   // namespace ns_init_uRainSplashBufferSize

// @f4 0x142c0ac30
namespace ns_atexit_bRainSplash {
// src: PC_PDB_2019 0x142b4df30: bRainSplash. One definition, two functions: its dynamic initializer 0x142b4df30 and its atexit
// destructor 0x142c0ac30.
SettingT<INISettingCollection> bRainSplash("bRainSplash", false);
}   // namespace ns_atexit_bRainSplash

// @f4 0x142c0ac70
namespace ns_atexit_fDensityDistModifier {
// src: PC_PDB_2019 0x142b4df90: fDensityDistModifier. One definition, two functions: its dynamic initializer 0x142b4df90 and its atexit
// destructor 0x142c0ac70.
SettingT<INISettingCollection> fDensityDistModifier("fDensityDistModifier", 0.089f);
}   // namespace ns_atexit_fDensityDistModifier

// @f4 0x142c0acb0
namespace ns_atexit_fMaxSplashSize {
// src: PC_PDB_2019 0x142b4e000: fMaxSplashSize. One definition, two functions: its dynamic initializer 0x142b4e000 and its atexit
// destructor 0x142c0acb0.
SettingT<INISettingCollection> fMaxSplashSize("fMaxSplashSize", 8.0f);
}   // namespace ns_atexit_fMaxSplashSize

// @f4 0x142c0acf0
namespace ns_atexit_fMinSplashSize {
// src: PC_PDB_2019 0x142b4e070: fMinSplashSize. One definition, two functions: its dynamic initializer 0x142b4e070 and its atexit
// destructor 0x142c0acf0.
SettingT<INISettingCollection> fMinSplashSize("fMinSplashSize", 3.0f);
}   // namespace ns_atexit_fMinSplashSize

// @f4 0x142c0ad30
namespace ns_atexit_uMaxRainSplashPerFrame {
// src: PC_PDB_2019 0x142b4e0e0: uMaxRainSplashPerFrame. One definition, two functions: its dynamic initializer 0x142b4e0e0 and its atexit
// destructor 0x142c0ad30.
SettingT<INISettingCollection> uMaxRainSplashPerFrame("uMaxRainSplashPerFrame", 32u);
}   // namespace ns_atexit_uMaxRainSplashPerFrame

// @f4 0x142c0ad70
namespace ns_atexit_uRainSplashBufferSize {
// src: PC_PDB_2019 0x142b4e140: uRainSplashBufferSize. One definition, two functions: its dynamic initializer 0x142b4e140 and its atexit
// destructor 0x142c0ad70.
SettingT<INISettingCollection> uRainSplashBufferSize("uRainSplashBufferSize", 16u);
}   // namespace ns_atexit_uRainSplashBufferSize

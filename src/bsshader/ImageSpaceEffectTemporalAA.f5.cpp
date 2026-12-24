// Functions of bsshader/ImageSpaceEffectTemporalAA in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4d5f0
namespace ns_init_fTAAHighFreq {
// src: PC_PDB_2019 0x142b4d5f0: fTAAHighFreq. One definition, two functions: its dynamic initializer 0x142b4d5f0 and its atexit
// destructor 0x142c0a6f0.
SettingT<INISettingCollection> fTAAHighFreq("fTAAHighFreq:Display", 0.8f);
}   // namespace ns_init_fTAAHighFreq

// @f4 0x142b4d660
namespace ns_init_fTAALowFreq {
// src: PC_PDB_2019 0x142b4d660: fTAALowFreq. One definition, two functions: its dynamic initializer 0x142b4d660 and its atexit
// destructor 0x142c0a730.
SettingT<INISettingCollection> fTAALowFreq("fTAALowFreq:Display", 0.5f);
}   // namespace ns_init_fTAALowFreq

// @f4 0x142b4d6d0
namespace ns_init_fTAAPostOverlay {
// src: PC_PDB_2019 0x142b4d6d0: fTAAPostOverlay. One definition, two functions: its dynamic initializer 0x142b4d6d0 and its atexit
// destructor 0x142c0a770.
SettingT<INISettingCollection> fTAAPostOverlay("fTAAPostOverlay:Display", 0.21f);
}   // namespace ns_init_fTAAPostOverlay

// @f4 0x142b4d740
namespace ns_init_fTAAPostSharpen {
// src: PC_PDB_2019 0x142b4d740: fTAAPostSharpen. One definition, two functions: its dynamic initializer 0x142b4d740 and its atexit
// destructor 0x142c0a7b0.
SettingT<INISettingCollection> fTAAPostSharpen("fTAAPostSharpen:Display", 0.21f);
}   // namespace ns_init_fTAAPostSharpen

// @f4 0x142b4d7b0
namespace ns_init_fTAASharpness {
// src: PC_PDB_2019 0x142b4d7b0: fTAASharpness. One definition, two functions: its dynamic initializer 0x142b4d7b0 and its atexit
// destructor 0x142c0a7f0.
SettingT<INISettingCollection> fTAASharpness("fTAASharpen:Display", 1.0f);
}   // namespace ns_init_fTAASharpness

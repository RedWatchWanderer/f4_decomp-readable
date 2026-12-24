// Functions of bsshader/shaders/BSDFPrePassShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4cc80
namespace ns_init_fCharGenBoneTintScanTime {
// src: PC_PDB_2019 0x142b4cc80: fCharGenBoneTintScanTime. One definition, two functions: its dynamic initializer 0x142b4cc80 and its atexit
// destructor 0x142c0a050.
SettingT<INISettingCollection> fCharGenBoneTintScanTime("fCharGenBoneTintScanTime:Interface", 1.0f);
}   // namespace ns_init_fCharGenBoneTintScanTime

// @f4 0x142b4ccf0
namespace ns_init_fLODLandSpecPower {
// src: PC_PDB_2019 0x142b4ccf0: fLODLandSpecPower. One definition, two functions: its dynamic initializer 0x142b4ccf0 and its atexit
// destructor 0x142c0a090.
SettingT<INISettingCollection> fLODLandSpecPower("fLODLandSpecPower:TerrainManager", 0.22f);
}   // namespace ns_init_fLODLandSpecPower

// @f4 0x142b4cd60
namespace ns_init_fLODLandSpecScale {
// src: PC_PDB_2019 0x142b4cd60: fLODLandSpecScale. One definition, two functions: its dynamic initializer 0x142b4cd60 and its atexit
// destructor 0x142c0a0d0.
SettingT<INISettingCollection> fLODLandSpecScale("fLODLandSpecScale:TerrainManager", 0.06f);
}   // namespace ns_init_fLODLandSpecScale

// @f4 0x142b4cdd0
namespace ns_init_fPipboyScreenGlassDepth {
// src: PC_PDB_2019 0x142b4cdd0: fPipboyScreenGlassDepth. One definition, two functions: its dynamic initializer 0x142b4cdd0 and its atexit
// destructor 0x142c0a110.
SettingT<INISettingCollection> fPipboyScreenGlassDepth("fPipboyScreenGlassDepth:Display", 0.4f);
}   // namespace ns_init_fPipboyScreenGlassDepth

// @f4 0x142b4ce40
namespace ns_init_fPipboyScreenGlassRefractStrength {
// src: PC_PDB_2019 0x142b4ce40: fPipboyScreenGlassRefractStrength. One definition, two functions: its dynamic initializer 0x142b4ce40 and its atexit
// destructor 0x142c0a150.
SettingT<INISettingCollection> fPipboyScreenGlassRefractStrength("fPipboyScreenRefractionStrength:Display", 0.07f);
}   // namespace ns_init_fPipboyScreenGlassRefractStrength

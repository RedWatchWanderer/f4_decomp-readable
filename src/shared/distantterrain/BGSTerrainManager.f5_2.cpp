// Functions of shared/distantterrain/BGSTerrainManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a676b0
namespace ns_init_fCameraAboveMaxHeightThreshold {
// src: PC_PDB_2019 0x142a676b0: fCameraAboveMaxHeightThreshold. One definition, two functions: its dynamic initializer 0x142a676b0 and its atexit
// destructor 0x142bbee50.
SettingT<INISettingCollection> fCameraAboveMaxHeightThreshold("fCameraAboveMaxHeightThreshold:TerrainManager", 2048.0f);
}   // namespace ns_init_fCameraAboveMaxHeightThreshold

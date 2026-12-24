// Functions of game/interface/hud/HUDExplosivesDataModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a7a110
namespace ns_init_fExplosiveIndicatorMinDamage {
// src: PC_PDB_2019 0x142a7a110: fExplosiveIndicatorMinDamage. One definition, two functions: its dynamic initializer 0x142a7a110 and its atexit
// destructor 0x142bc8b90.
SettingT<GameSettingCollection> fExplosiveIndicatorMinDamage("fExplosiveIndicatorMinDamage", 0.0001f);
}   // namespace ns_init_fExplosiveIndicatorMinDamage

// @f4 0x142a7a180
namespace ns_init_fExplosiveIndicatorMinTime {
// src: PC_PDB_2019 0x142a7a180: fExplosiveIndicatorMinTime. One definition, two functions: its dynamic initializer 0x142a7a180 and its atexit
// destructor 0x142bc8bd0.
SettingT<GameSettingCollection> fExplosiveIndicatorMinTime("fExplosiveIndicatorMinTime", 3.0f);
}   // namespace ns_init_fExplosiveIndicatorMinTime

// @f4 0x142a7a1f0
namespace ns_init_fExplosiveIndicatorRadiusBuffer {
// src: PC_PDB_2019 0x142a7a1f0: fExplosiveIndicatorRadiusBuffer. One definition, two functions: its dynamic initializer 0x142a7a1f0 and its atexit
// destructor 0x142bc8c10.
SettingT<GameSettingCollection> fExplosiveIndicatorRadiusBuffer("fExplosiveIndicatorRadiusBuffer", 512.0f);
}   // namespace ns_init_fExplosiveIndicatorRadiusBuffer

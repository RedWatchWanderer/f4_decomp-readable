// Functions of bspathfinding/MovementHandlerAgentAngleGain in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142c03950
namespace ns_atexit_fAngleGainRotationSpeedScaleC {
// src: PC_PDB_2019 0x142b3e080: fAngleGainRotationSpeedScaleC. One definition, two functions: its dynamic initializer 0x142b3e080 and its atexit
// destructor 0x142c03950.
SettingT<INISettingCollection> fAngleGainRotationSpeedScaleC("fAngleGainRotationSpeedMinScale:Pathfinding", 0.5f);
}   // namespace ns_atexit_fAngleGainRotationSpeedScaleC

// @f4 0x142c03990
namespace ns_atexit_fAngleGainSpeedMinScaleC {
// src: PC_PDB_2019 0x142b3e0f0: fAngleGainSpeedMinScaleC. One definition, two functions: its dynamic initializer 0x142b3e0f0 and its atexit
// destructor 0x142c03990.
SettingT<INISettingCollection> fAngleGainSpeedMinScaleC("fAngleGainSpeedMinScale:Pathfinding", 0.75f);
}   // namespace ns_atexit_fAngleGainSpeedMinScaleC

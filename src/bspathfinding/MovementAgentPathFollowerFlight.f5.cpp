// Functions of bspathfinding/MovementAgentPathFollowerFlight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b3d2d0
namespace ns_init_fFlightBankScaleC {
// src: PC_PDB_2019 0x142b3d2d0: fFlightBankScaleC. One definition, two functions: its dynamic initializer 0x142b3d2d0 and its atexit
// destructor 0x142c03460.
SettingT<INISettingCollection> fFlightBankScaleC("fFlightBankScale:Pathfinding", 1.0f);
}   // namespace ns_init_fFlightBankScaleC

// @f4 0x142b3d340
namespace ns_init_fFlightDistToStopGoalForEaseInC {
// src: PC_PDB_2019 0x142b3d340: fFlightDistToStopGoalForEaseInC. One definition, two functions: its dynamic initializer 0x142b3d340 and its atexit
// destructor 0x142c034a0.
SettingT<INISettingCollection> fFlightDistToStopGoalForEaseInC("fFlightDistToStopGoalForEaseIn:Pathfinding", 400.0f);
}   // namespace ns_init_fFlightDistToStopGoalForEaseInC

// @f4 0x142b3d3b0
namespace ns_init_fFlightPathFaceTargetDistScaleC {
// src: PC_PDB_2019 0x142b3d3b0: fFlightPathFaceTargetDistScaleC. One definition, two functions: its dynamic initializer 0x142b3d3b0 and its atexit
// destructor 0x142c034e0.
SettingT<INISettingCollection> fFlightPathFaceTargetDistScaleC("fFlightPathFaceTargetDistScale:Pathfinding", 1.5f);
}   // namespace ns_init_fFlightPathFaceTargetDistScaleC

// @f4 0x142b3d420
namespace ns_init_fFlightSpeedGainC {
// src: PC_PDB_2019 0x142b3d420: fFlightSpeedGainC. One definition, two functions: its dynamic initializer 0x142b3d420 and its atexit
// destructor 0x142c03520.
SettingT<INISettingCollection> fFlightSpeedGainC("fFlightSpeedGain:Pathfinding", 0.03f);
}   // namespace ns_init_fFlightSpeedGainC

// @f4 0x142b3d490
namespace ns_init_fFlightStopGoalEaseInGainC {
// src: PC_PDB_2019 0x142b3d490: fFlightStopGoalEaseInGainC. One definition, two functions: its dynamic initializer 0x142b3d490 and its atexit
// destructor 0x142c03560.
SettingT<INISettingCollection> fFlightStopGoalEaseInGainC("fFlightStopGoalEaseInGain:Pathfinding", 0.1f);
}   // namespace ns_init_fFlightStopGoalEaseInGainC

// @f4 0x142b3d500
namespace ns_init_fFlightStopGoalEaseInScaleC {
// src: PC_PDB_2019 0x142b3d500: fFlightStopGoalEaseInScaleC. One definition, two functions: its dynamic initializer 0x142b3d500 and its atexit
// destructor 0x142c035a0.
SettingT<INISettingCollection> fFlightStopGoalEaseInScaleC("fFlightStopGoalEaseInScale:Pathfinding", 0.1f);
}   // namespace ns_init_fFlightStopGoalEaseInScaleC

// @f4 0x142b3d570
namespace ns_init_fFlightTweenGainC {
// src: PC_PDB_2019 0x142b3d570: fFlightTweenGainC. One definition, two functions: its dynamic initializer 0x142b3d570 and its atexit
// destructor 0x142c035e0.
SettingT<INISettingCollection> fFlightTweenGainC("fFlightTweenGain:Pathfinding", 0.1f);
}   // namespace ns_init_fFlightTweenGainC

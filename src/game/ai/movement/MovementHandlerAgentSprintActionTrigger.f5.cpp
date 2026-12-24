// Functions of game/ai/movement/MovementHandlerAgentSprintActionTrigger in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aaf180
namespace ns_init_fSprintAccelerationMultSC {
// src: PC_PDB_2019 0x142aaf180: fSprintAccelerationMultSC. One definition, two functions: its dynamic initializer 0x142aaf180 and its atexit
// destructor 0x142be52f0.
SettingT<INISettingCollection> fSprintAccelerationMultSC("fSprintAccelerationMult:Pathfinding", 10.0f);
}   // namespace ns_init_fSprintAccelerationMultSC

// @f4 0x142aaf1f0
namespace ns_init_fSprintAngleToPathThresholdSC {
// src: PC_PDB_2019 0x142aaf1f0: fSprintAngleToPathThresholdSC. One definition, two functions: its dynamic initializer 0x142aaf1f0 and its atexit
// destructor 0x142be5330.
SettingT<INISettingCollection> fSprintAngleToPathThresholdSC("fSprintAngleToPathThreshold:Pathfinding", 5.0f);
}   // namespace ns_init_fSprintAngleToPathThresholdSC

// @f4 0x142aaf260
namespace ns_init_fSprintDistToPathThresholdRadiusMultSC {
// src: PC_PDB_2019 0x142aaf260: fSprintDistToPathThresholdRadiusMultSC. One definition, two functions: its dynamic initializer 0x142aaf260 and its atexit
// destructor 0x142be5370.
SettingT<INISettingCollection> fSprintDistToPathThresholdRadiusMultSC("fSprintDistToPathThresholdRadiusMult:Pathfinding", 0.5f);
}   // namespace ns_init_fSprintDistToPathThresholdRadiusMultSC

// Functions of game/ai/movement/ActorMover in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aae180
namespace ns_init_fINICombatTurnSpeedScale {
// src: PC_PDB_2019 0x142aae180: fINICombatTurnSpeedScale. One definition, two functions: its dynamic initializer 0x142aae180 and its atexit
// destructor 0x142be4e20.
SettingT<INISettingCollection> fINICombatTurnSpeedScale("fAICombatTurnSpeedScale:Pathfinding", 2.5f);
}   // namespace ns_init_fINICombatTurnSpeedScale

// @f4 0x142aae1f0
namespace ns_init_fINITurnSpeedScale {
// src: PC_PDB_2019 0x142aae1f0: fINITurnSpeedScale. One definition, two functions: its dynamic initializer 0x142aae1f0 and its atexit
// destructor 0x142be4e60.
SettingT<INISettingCollection> fINITurnSpeedScale("fAITurnSpeedScale:Pathfinding", 1.5f);
}   // namespace ns_init_fINITurnSpeedScale

// @f4 0x142aae2a0
namespace ns_init_fPathPointTurningSpeed {
// src: PC_PDB_2019 0x142aae2a0: fPathPointTurningSpeed. One definition, two functions: its dynamic initializer 0x142aae2a0 and its atexit
// destructor 0x142be4ea0.
SettingT<GameSettingCollection> fPathPointTurningSpeed("fPathPointTurningSpeed", 10.0f);
}   // namespace ns_init_fPathPointTurningSpeed

// @f4 0x142aae310
namespace ns_init_fPathPointZDistanceAllowance {
// src: PC_PDB_2019 0x142aae310: fPathPointZDistanceAllowance. One definition, two functions: its dynamic initializer 0x142aae310 and its atexit
// destructor 0x142be4ee0.
SettingT<GameSettingCollection> fPathPointZDistanceAllowance("fPathPointZDistanceAllowance", 10.0f);
}   // namespace ns_init_fPathPointZDistanceAllowance

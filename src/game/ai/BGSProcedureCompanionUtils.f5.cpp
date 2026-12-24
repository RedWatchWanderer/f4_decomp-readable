// Functions of game/ai/BGSProcedureCompanionUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a6e8c0
namespace ns_init_fDistanceModForInteriorCompanionWarping {
// src: PC_PDB_2019 0x142a6e8c0: fDistanceModForInteriorCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6e8c0 and its atexit
// destructor 0x142bc38c0.
SettingT<INISettingCollection> fDistanceModForInteriorCompanionWarping("fDistanceModForInteriorCompanionWarping:Pathfinding", 0.7f);
}   // namespace ns_init_fDistanceModForInteriorCompanionWarping

// @f4 0x142a6e950
namespace ns_init_fMaxPathDistanceForCompanionWarping {
// src: PC_PDB_2019 0x142a6e950: fMaxPathDistanceForCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6e950 and its atexit
// destructor 0x142bc3900.
SettingT<INISettingCollection> fMaxPathDistanceForCompanionWarping("fMaxPathDistanceForCompanionWarping:Pathfinding", 4000.0f);
}   // namespace ns_init_fMaxPathDistanceForCompanionWarping

// @f4 0x142a6e9c0
namespace ns_init_fMinPathDistanceForCompanionWarping {
// src: PC_PDB_2019 0x142a6e9c0: fMinPathDistanceForCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6e9c0 and its atexit
// destructor 0x142bc3940.
SettingT<INISettingCollection> fMinPathDistanceForCompanionWarping("fMinPathDistanceForCompanionWarping:Pathfinding", 2000.0f);
}   // namespace ns_init_fMinPathDistanceForCompanionWarping

// @f4 0x142a6ea30
namespace ns_init_fPercentOfPathToJumpForCompanionWarping {
// src: PC_PDB_2019 0x142a6ea30: fPercentOfPathToJumpForCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6ea30 and its atexit
// destructor 0x142bc3980.
SettingT<INISettingCollection> fPercentOfPathToJumpForCompanionWarping("fPercentOfPathToJumpForCompanionWarping:Pathfinding", 0.7f);
}   // namespace ns_init_fPercentOfPathToJumpForCompanionWarping

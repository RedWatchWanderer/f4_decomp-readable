// Functions of game/ai/BGSProcedureCompanionUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a6e770
namespace ns_init_bUseCompanionWarping {
// src: PC_PDB_2019 0x142a6e770: bUseCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6e770 and its atexit
// destructor 0x142bc3800.
SettingT<INISettingCollection> bUseCompanionWarping("bUseCompanionWarping:Pathfinding", true);
}   // namespace ns_init_bUseCompanionWarping

// @f4 0x142a6e7d0
namespace ns_init_bUsePathDerivedCompanionWarping {
// src: PC_PDB_2019 0x142a6e7d0: bUsePathDerivedCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6e7d0 and its atexit
// destructor 0x142bc3840.
SettingT<INISettingCollection> bUsePathDerivedCompanionWarping("bUsePathDerivedCompanionWarping:Pathfinding", true);
}   // namespace ns_init_bUsePathDerivedCompanionWarping

// @f4 0x142a6e850
namespace ns_init_fCriticalPathDistanceForCompanionWarping {
// src: PC_PDB_2019 0x142a6e850: fCriticalPathDistanceForCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6e850 and its atexit
// destructor 0x142bc3880.
SettingT<INISettingCollection> fCriticalPathDistanceForCompanionWarping("fCriticalPathDistanceForCompanionWarping:Pathfinding", 6000.0f);
}   // namespace ns_init_fCriticalPathDistanceForCompanionWarping

// @f4 0x142bc3800
namespace ns_atexit_bUseCompanionWarping {
// src: PC_PDB_2019 0x142a6e770: bUseCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6e770 and its atexit
// destructor 0x142bc3800.
SettingT<INISettingCollection> bUseCompanionWarping("bUseCompanionWarping:Pathfinding", true);
}   // namespace ns_atexit_bUseCompanionWarping

// @f4 0x142bc3840
namespace ns_atexit_bUsePathDerivedCompanionWarping {
// src: PC_PDB_2019 0x142a6e7d0: bUsePathDerivedCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6e7d0 and its atexit
// destructor 0x142bc3840.
SettingT<INISettingCollection> bUsePathDerivedCompanionWarping("bUsePathDerivedCompanionWarping:Pathfinding", true);
}   // namespace ns_atexit_bUsePathDerivedCompanionWarping

// @f4 0x142bc3880
namespace ns_atexit_fCriticalPathDistanceForCompanionWarping {
// src: PC_PDB_2019 0x142a6e850: fCriticalPathDistanceForCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6e850 and its atexit
// destructor 0x142bc3880.
SettingT<INISettingCollection> fCriticalPathDistanceForCompanionWarping("fCriticalPathDistanceForCompanionWarping:Pathfinding", 6000.0f);
}   // namespace ns_atexit_fCriticalPathDistanceForCompanionWarping

// @f4 0x142bc38c0
namespace ns_atexit_fDistanceModForInteriorCompanionWarping {
// src: PC_PDB_2019 0x142a6e8c0: fDistanceModForInteriorCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6e8c0 and its atexit
// destructor 0x142bc38c0.
SettingT<INISettingCollection> fDistanceModForInteriorCompanionWarping("fDistanceModForInteriorCompanionWarping:Pathfinding", 0.7f);
}   // namespace ns_atexit_fDistanceModForInteriorCompanionWarping

// @f4 0x142bc3900
namespace ns_atexit_fMaxPathDistanceForCompanionWarping {
// src: PC_PDB_2019 0x142a6e950: fMaxPathDistanceForCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6e950 and its atexit
// destructor 0x142bc3900.
SettingT<INISettingCollection> fMaxPathDistanceForCompanionWarping("fMaxPathDistanceForCompanionWarping:Pathfinding", 4000.0f);
}   // namespace ns_atexit_fMaxPathDistanceForCompanionWarping

// @f4 0x142bc3940
namespace ns_atexit_fMinPathDistanceForCompanionWarping {
// src: PC_PDB_2019 0x142a6e9c0: fMinPathDistanceForCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6e9c0 and its atexit
// destructor 0x142bc3940.
SettingT<INISettingCollection> fMinPathDistanceForCompanionWarping("fMinPathDistanceForCompanionWarping:Pathfinding", 2000.0f);
}   // namespace ns_atexit_fMinPathDistanceForCompanionWarping

// @f4 0x142bc3980
namespace ns_atexit_fPercentOfPathToJumpForCompanionWarping {
// src: PC_PDB_2019 0x142a6ea30: fPercentOfPathToJumpForCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6ea30 and its atexit
// destructor 0x142bc3980.
SettingT<INISettingCollection> fPercentOfPathToJumpForCompanionWarping("fPercentOfPathToJumpForCompanionWarping:Pathfinding", 0.7f);
}   // namespace ns_atexit_fPercentOfPathToJumpForCompanionWarping

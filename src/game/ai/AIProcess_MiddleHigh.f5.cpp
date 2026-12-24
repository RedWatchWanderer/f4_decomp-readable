// Functions of game/ai/AIProcess_MiddleHigh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aa8d00
namespace ns_init_fAimDownDegrees {
// src: PC_PDB_2019 0x142aa8d00: fAimDownDegrees. One definition, two functions: its dynamic initializer 0x142aa8d00 and its atexit
// destructor 0x142bdfc10.
SettingT<INISettingCollection> fAimDownDegrees("fAimDownDegrees:Combat", 90.0f);
}   // namespace ns_init_fAimDownDegrees

// @f4 0x142aa8f50
namespace ns_init_fFurnitureAnimationTimeout {
// src: PC_PDB_2019 0x142aa8f50: fFurnitureAnimationTimeout. One definition, two functions: its dynamic initializer 0x142aa8f50 and its atexit
// destructor 0x142bdfd50.
SettingT<INISettingCollection> fFurnitureAnimationTimeout("fFurnitureAnimationTimeout:Animation", 24.0f);
}   // namespace ns_init_fFurnitureAnimationTimeout

// @f4 0x142aa8fc0
namespace ns_init_fFurnitureWalkingEntryMinAcceptableDistance {
// src: PC_PDB_2019 0x142aa8fc0: fFurnitureWalkingEntryMinAcceptableDistance. One definition, two functions: its dynamic initializer 0x142aa8fc0 and its atexit
// destructor 0x142bdfd90.
SettingT<INISettingCollection> fFurnitureWalkingEntryMinAcceptableDistance("fFurnitureWalkingEntryMinAcceptableDistanceSq:Animation", 60.0f);
}   // namespace ns_init_fFurnitureWalkingEntryMinAcceptableDistance

// @f4 0x142aa9070
namespace ns_init_fMountDismountTimeoutG {
// src: PC_PDB_2019 0x142aa9070: fMountDismountTimeoutG. One definition, two functions: its dynamic initializer 0x142aa9070 and its atexit
// destructor 0x142bdfdd0.
SettingT<INISettingCollection> fMountDismountTimeoutG("fMountDismountTimeout:Animation", 8.0f);
}   // namespace ns_init_fMountDismountTimeoutG

// @f4 0x142aa90e0
namespace ns_init_fMovementBlockedTimer {
// src: PC_PDB_2019 0x142aa90e0: fMovementBlockedTimer. One definition, two functions: its dynamic initializer 0x142aa90e0 and its atexit
// destructor 0x142bdfe10.
SettingT<INISettingCollection> fMovementBlockedTimer("fMovementBlockedTimer:Pathfinding", 0.02f);
}   // namespace ns_init_fMovementBlockedTimer

// Functions of game/misc/BGSImpactManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a9e670
namespace ns_init_fCollisionSoundHeavyThreshold {
// src: PC_PDB_2019 0x142a9e670: fCollisionSoundHeavyThreshold. One definition, two functions: its dynamic initializer 0x142a9e670 and its atexit
// destructor 0x142bd9000.
SettingT<INISettingCollection> fCollisionSoundHeavyThreshold("fCollisionSoundHeavyThreshold:Audio", 200.0f);
}   // namespace ns_init_fCollisionSoundHeavyThreshold

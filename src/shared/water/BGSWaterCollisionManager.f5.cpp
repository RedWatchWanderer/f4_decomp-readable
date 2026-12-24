// Functions of shared/water/BGSWaterCollisionManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a682f0
namespace ns_init_fFloatingObjectBobbingForceMultiplier {
// src: PC_PDB_2019 0x142a682f0: fFloatingObjectBobbingForceMultiplier. One definition, two functions: its dynamic initializer 0x142a682f0 and its atexit
// destructor 0x142bbf5b0.
SettingT<INISettingCollection> fFloatingObjectBobbingForceMultiplier("fFloatingObjectBobbingForceMultiplier:Havok", 0.1f);
}   // namespace ns_init_fFloatingObjectBobbingForceMultiplier

// @f4 0x142a68360
namespace ns_init_fFloatingObjectClampOffsetForceDistanceFromCenter {
// src: PC_PDB_2019 0x142a68360: fFloatingObjectClampOffsetForceDistanceFromCenter. One definition, two functions: its dynamic initializer 0x142a68360 and its atexit
// destructor 0x142bbf5f0.
SettingT<INISettingCollection> fFloatingObjectClampOffsetForceDistanceFromCenter("fFloatingObjectClampOffsetForceDistanceFromCenter:Havok", 0.1f);
}   // namespace ns_init_fFloatingObjectClampOffsetForceDistanceFromCenter

// @f4 0x142a683d0
namespace ns_init_fFloatingObjectFlattenedPrecisionMod {
// src: PC_PDB_2019 0x142a683d0: fFloatingObjectFlattenedPrecisionMod. One definition, two functions: its dynamic initializer 0x142a683d0 and its atexit
// destructor 0x142bbf630.
SettingT<INISettingCollection> fFloatingObjectFlattenedPrecisionMod("fFloatingObjectFlattenedPrecisionMod:Havok", 0.01f);
}   // namespace ns_init_fFloatingObjectFlattenedPrecisionMod

// @f4 0x142a68440
namespace ns_init_fFloatingObjectStartBobAtSubmergedPercent {
// src: PC_PDB_2019 0x142a68440: fFloatingObjectStartBobAtSubmergedPercent. One definition, two functions: its dynamic initializer 0x142a68440 and its atexit
// destructor 0x142bbf670.
SettingT<INISettingCollection> fFloatingObjectStartBobAtSubmergedPercent("fFloatingObjectStartBobAtSubmergedPercent:Havok", 0.25f);
}   // namespace ns_init_fFloatingObjectStartBobAtSubmergedPercent

// @f4 0x142a68510
namespace ns_init_fWaterGravityFactor {
// src: PC_PDB_2019 0x142a68510: fWaterGravityFactor. One definition, two functions: its dynamic initializer 0x142a68510 and its atexit
// destructor 0x142bbf6b0.
SettingT<INISettingCollection> fWaterGravityFactor("fWaterGravityFactor:Havok", 0.1f);
}   // namespace ns_init_fWaterGravityFactor

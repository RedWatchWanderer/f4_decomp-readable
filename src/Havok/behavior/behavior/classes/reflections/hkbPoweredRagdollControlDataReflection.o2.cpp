// Functions of Havok/behavior/behavior/classes/reflections/hkbPoweredRagdollControlDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b01a20
namespace ns_init_hkbPoweredRagdollControlDataClass {
extern unsigned char hkbPoweredRagdollControlData_Default[];
extern unsigned char hkbPoweredRagdollControlDataClass_Members[];
extern unsigned char hkbPoweredRagdollControlDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbPoweredRagdollControlDataClass()
{
    hkClass_ctor(hkbPoweredRagdollControlDataClass, "hkbPoweredRagdollControlData", 0, 32, 0, 0, 0, 0, hkbPoweredRagdollControlDataClass_Members, 5, hkbPoweredRagdollControlData_Default, 0, 0, 3);
}
}   // namespace ns_init_hkbPoweredRagdollControlDataClass

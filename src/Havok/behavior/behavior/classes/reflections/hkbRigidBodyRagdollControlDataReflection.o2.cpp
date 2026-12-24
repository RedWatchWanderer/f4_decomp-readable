// Functions of Havok/behavior/behavior/classes/reflections/hkbRigidBodyRagdollControlDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b015b0
namespace ns_init_hkbKeyFrameControlDataClass {
extern unsigned char hkbKeyFrameControlDataClass_Members[];
extern const char hkbKeyFrameControlData_Default[];
extern unsigned char hkbKeyFrameControlDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, int);

void init_hkbKeyFrameControlDataClass()
{
    hkClass_ctor(hkbKeyFrameControlDataClass, "hkbKeyFrameControlData", 0, 48, 0, 0, 0, 0, hkbKeyFrameControlDataClass_Members, 12, hkbKeyFrameControlData_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbKeyFrameControlDataClass

// @f4 0x142b01620
namespace ns_init_hkbRigidBodyRagdollControlDataClass {
extern unsigned char hkbRigidBodyRagdollControlData_Default[];
extern unsigned char hkbRigidBodyRagdollControlDataClass_Members[];
extern unsigned char hkbRigidBodyRagdollControlDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbRigidBodyRagdollControlDataClass()
{
    hkClass_ctor(hkbRigidBodyRagdollControlDataClass, "hkbRigidBodyRagdollControlData", 0, 64, 0, 0, 0, 0, hkbRigidBodyRagdollControlDataClass_Members, 2, hkbRigidBodyRagdollControlData_Default, 0, 0, 2);
}
}   // namespace ns_init_hkbRigidBodyRagdollControlDataClass

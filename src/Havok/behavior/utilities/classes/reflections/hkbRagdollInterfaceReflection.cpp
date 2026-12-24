// Functions of Havok/behavior/utilities/classes/reflections/hkbRagdollInterfaceReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x141dea460
namespace ns_hkbRagdollInterface_staticClass {
extern unsigned char hkbRagdollInterfaceClass[];

void* hkbRagdollInterface_staticClass()
{
    return hkbRagdollInterfaceClass;
}
}   // namespace ns_hkbRagdollInterface_staticClass

// @f4 0x142b02450
namespace ns_init_hkbRagdollInterfaceClass {
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbRagdollInterfaceClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkbRagdollInterfaceClass()
{
    hkClass_ctor(hkbRagdollInterfaceClass, "hkbRagdollInterface", hkReferencedObjectClass_2, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbRagdollInterfaceClass

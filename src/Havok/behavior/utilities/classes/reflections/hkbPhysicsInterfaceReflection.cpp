// Functions of Havok/behavior/utilities/classes/reflections/hkbPhysicsInterfaceReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x141dea450
namespace ns_hkbPhysicsInterface_staticClass {
extern unsigned char hkbPhysicsInterfaceClass[];

void* hkbPhysicsInterface_staticClass()
{
    return hkbPhysicsInterfaceClass;
}
}   // namespace ns_hkbPhysicsInterface_staticClass

// @f4 0x142b023f0
namespace ns_init_hkbPhysicsInterfaceClass {
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbPhysicsInterfaceClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, uint32_t, int64_t, int, int64_t, int, int64_t, int64_t, uint32_t, int);

void init_hkbPhysicsInterfaceClass()
{
    hkClass_ctor(hkbPhysicsInterfaceClass, "hkbPhysicsInterface", hkReferencedObjectClass_2, 24, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0);
}
}   // namespace ns_init_hkbPhysicsInterfaceClass

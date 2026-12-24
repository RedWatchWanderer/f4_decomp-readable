// Functions of Havok/common/base/classes/reflections/hkSphereReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8d20
namespace ns_hkSphere_staticClass {
extern unsigned char hkSphereClass[];

void* hkSphere_staticClass()
{
    return hkSphereClass;
}
}   // namespace ns_hkSphere_staticClass

// @f4 0x141de8d30
namespace ns_cleanupLoadedObjecthkSphere {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkSphere() {
}
}   // namespace ns_cleanupLoadedObjecthkSphere

// @f4 0x142b00be0
namespace ns_init_hkSphereClass {
extern unsigned char hkSphere_Members[];
extern unsigned char hkSphereClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkSphereClass()
{
    hkClass_ctor(hkSphereClass, "hkSphere", 0, 16, 0, 0, 0, 0, hkSphere_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkSphereClass

// Functions of Havok/common/base/classes/reflections/hkContactPointMaterialReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141de7180
namespace ns_hkContactPointMaterial_staticClass {
extern unsigned char hkContactPointMaterialClass[];

void* hkContactPointMaterial_staticClass()
{
    return hkContactPointMaterialClass;
}
}   // namespace ns_hkContactPointMaterial_staticClass

// @f4 0x141de7190
namespace ns_cleanupLoadedObjecthkContactPointMaterial {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkContactPointMaterial() {
}
}   // namespace ns_cleanupLoadedObjecthkContactPointMaterial

// @f4 0x142aff460
namespace ns_init_hkContactPointMaterialClass {
extern unsigned char hkContactPointMaterial_Members[];
extern unsigned char hkContactPointMaterialEnums[];
extern unsigned char hkContactPointMaterial_Default[];
extern unsigned char hkContactPointMaterialClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkContactPointMaterialClass()
{
    hkClass_ctor(hkContactPointMaterialClass, "hkContactPointMaterial", 0, 16, 0, 0, hkContactPointMaterialEnums, 1, hkContactPointMaterial_Members, 5, hkContactPointMaterial_Default, 0, 0, 1);
}
}   // namespace ns_init_hkContactPointMaterialClass

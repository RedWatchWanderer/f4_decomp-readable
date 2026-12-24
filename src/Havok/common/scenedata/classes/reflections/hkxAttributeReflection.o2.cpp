// Functions of Havok/common/scenedata/classes/reflections/hkxAttributeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142aeae60
namespace ns_init_hkxAttributeClass {
extern unsigned char hkxAttributeEnums[];
extern unsigned char hkxAttributeClass_Members[];
extern unsigned char hkxAttributeClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxAttributeClass()
{
    hkClass_ctor(hkxAttributeClass, "hkxAttribute", 0, 16, 0, 0, hkxAttributeEnums, 1, hkxAttributeClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace ns_init_hkxAttributeClass

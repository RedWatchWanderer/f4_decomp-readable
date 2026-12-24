// Functions of Havok/behavior/behavior/classes/reflections/hkbVariableValueSetReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae51c0
namespace ns_init_hkbVariableValueSetClass {
extern unsigned char hkbVariableValueSet_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbVariableValueSetClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbVariableValueSetClass()
{
    hkClass_ctor(hkbVariableValueSetClass, "hkbVariableValueSet", hkReferencedObjectClass_2, 64, 0, 0, 0, 0, hkbVariableValueSet_Members, 3, 0, 0, 0, 1);
}
}   // namespace ns_init_hkbVariableValueSetClass

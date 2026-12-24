// Functions of Havok/common/geometryutilities/classes/reflections/hkCompressedInertiaTensorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae1a80
namespace ns_init_hkCompressedMassPropertiesClass {
extern unsigned char hkCompressedMassPropertiesClass_Members[];
extern unsigned char hkCompressedMassPropertiesClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkCompressedMassPropertiesClass()
{
    hkClass_ctor(hkCompressedMassPropertiesClass, "hkCompressedMassProperties", 0, 32, 0, 0, 0, 0, hkCompressedMassPropertiesClass_Members, 5, 0, 0, 0, 0);
}
}   // namespace ns_init_hkCompressedMassPropertiesClass

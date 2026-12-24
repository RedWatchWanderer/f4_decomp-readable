// Functions of Havok/physics/physics/classes/reflections/hknpCompoundShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae2060
namespace ns_init_hknpCompoundShapeKeyMaskClass {
extern unsigned char hknpCompoundShapeKeyMaskClass[];
extern unsigned char hknpShapeKeyMaskClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpCompoundShapeKeyMaskClass()
{
    hkClass_ctor(hknpCompoundShapeKeyMaskClass, "hknpCompoundShapeKeyMask", hknpShapeKeyMaskClass, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpCompoundShapeKeyMaskClass

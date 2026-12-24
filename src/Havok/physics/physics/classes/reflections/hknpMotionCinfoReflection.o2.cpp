// Functions of Havok/physics/physics/classes/reflections/hknpMotionCinfoReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae8500
namespace ns_init_hknpMotionCinfoClass {
extern unsigned char hknpMotionCinfoClass_Members[];
extern unsigned char hknpMotionCinfo_Default[];
extern unsigned char hknpMotionCinfoClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hknpMotionCinfoClass()
{
    hkClass_ctor(hknpMotionCinfoClass, "hknpMotionCinfo", 0, 112, 0, 0, 0, 0, hknpMotionCinfoClass_Members, 11, hknpMotionCinfo_Default, 0, 0, 1);
}
}   // namespace ns_init_hknpMotionCinfoClass

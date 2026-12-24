// Functions of Havok/geometry/internal/classes/reflections/InternalhkcdFourAabbReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b046e0
namespace ns_init_hkcdFourAabbClass {
extern unsigned char hkcdFourAabbEnums[];
extern unsigned char hkcdFourAabbClass_Members[];
extern unsigned char hkcdFourAabbClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdFourAabbClass()
{
    hkClass_ctor(hkcdFourAabbClass, "hkcdFourAabb", 0, 96, 0, 0, hkcdFourAabbEnums, 1, hkcdFourAabbClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdFourAabbClass

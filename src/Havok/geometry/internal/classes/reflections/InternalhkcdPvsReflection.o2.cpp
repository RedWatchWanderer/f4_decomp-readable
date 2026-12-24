// Functions of Havok/geometry/internal/classes/reflections/InternalhkcdPvsReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b05040
namespace ns_init_hkcdStaticPvsBlockHeaderClass {
extern const char hkcdStaticPvs_BlockHeaderClass_Members[];
extern unsigned char hkcdStaticPvsBlockHeaderClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticPvsBlockHeaderClass()
{
    hkClass_ctor(hkcdStaticPvsBlockHeaderClass, "hkcdStaticPvsBlockHeader", 0, 8, 0, 0, 0, 0, hkcdStaticPvs_BlockHeaderClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticPvsBlockHeaderClass

// @f4 0x142b050a0
namespace ns_init_hkcdStaticPvsClass {
extern unsigned char hkcdStaticPvsClass_Members[];
extern unsigned char hkcdStaticPvsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticPvsClass()
{
    hkClass_ctor(hkcdStaticPvsClass, "hkcdStaticPvs", 0, 112, 0, 0, 0, 0, hkcdStaticPvsClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticPvsClass

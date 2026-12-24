// Functions of Havok/behavior/behavior/classes/reflections/hkbMessageLogReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b018f0
namespace ns_init_hkbMessageLogClass {
extern unsigned char hkbMessageLog_Members[];
extern unsigned char hkbMessageLogClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbMessageLogClass()
{
    hkClass_ctor(hkbMessageLogClass, "hkbMessageLog", 0, 16, 0, 0, 0, 0, hkbMessageLog_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbMessageLogClass

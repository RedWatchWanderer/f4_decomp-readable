// Functions of Havok/behavior/behavior/classes/reflections/hkbGeneratorPartitionInfoReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae5f40
namespace ns_init_hkbGeneratorPartitionInfoClass {
extern unsigned char hkbGeneratorPartitionInfo_Members[];
extern unsigned char hkbGeneratorPartitionInfoClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbGeneratorPartitionInfoClass()
{
    hkClass_ctor(hkbGeneratorPartitionInfoClass, "hkbGeneratorPartitionInfo", 0, 40, 0, 0, 0, 0, hkbGeneratorPartitionInfo_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbGeneratorPartitionInfoClass

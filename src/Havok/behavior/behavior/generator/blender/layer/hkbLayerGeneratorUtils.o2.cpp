// Functions of Havok/behavior/behavior/generator/blender/layer/hkbLayerGeneratorUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x141fd19c0
namespace ns_hkaSkeleton_Partition_ctor_short_short {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned short m8; // +0x8
    unsigned short ma; // +0xa
};

void hkStringPtr_ctor_char(void*, int, unsigned short);

void* hkaSkeleton_Partition_ctor_short_short(Object* apArg1, unsigned short apArg2, unsigned short apArg3)
{
    hkStringPtr_ctor_char(apArg1, 0, apArg3);
    apArg1->m8 = apArg2;
    apArg1->ma = apArg3;
    return apArg1;
}
}   // namespace ns_hkaSkeleton_Partition_ctor_short_short

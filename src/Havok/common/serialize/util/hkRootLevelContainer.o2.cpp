// Functions of Havok/common/serialize/util/hkRootLevelContainer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae17f0
namespace ns_init_register_hasRootLevelContainer {
extern unsigned char register_hasRootLevelContainer[];
void hasRootLevelContainer_hkVariant();
void hkContentPredicate_ctor(void*, int, const char*, void (*)());

void init_register_hasRootLevelContainer()
{
    hkContentPredicate_ctor(register_hasRootLevelContainer, 0x14, "hasRootLevelContainer", hasRootLevelContainer_hkVariant);
}
}   // namespace ns_init_register_hasRootLevelContainer

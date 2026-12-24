// Functions of Havok/common/serialize/classes/reflections/hkRootLevelContainerReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae18f0
namespace ns_init_hkRootLevelContainerClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkRootLevelContainerClass_Members[];
extern unsigned char hkRootLevelContainerClass_2[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkRootLevelContainerClass()
{
    hkClass_ctor(hkRootLevelContainerClass_2, "hkRootLevelContainer", 0, 16,
                  0, 0, 0, 0, hkRootLevelContainerClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkRootLevelContainerClass

// @f4 0x142ae1950
namespace ns_init_hkRootLevelContainerNamedVariantClass {
extern unsigned char hkRootLevelContainer_NamedVariant_Members[];
extern unsigned char hkRootLevelContainerNamedVariantClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkRootLevelContainerNamedVariantClass()
{
    hkClass_ctor(hkRootLevelContainerNamedVariantClass, "hkRootLevelContainerNamedVariant", 0, 24, 0, 0, 0, 0, hkRootLevelContainer_NamedVariant_Members, 3, 0, 0, 0, 1);
}
}   // namespace ns_init_hkRootLevelContainerNamedVariantClass

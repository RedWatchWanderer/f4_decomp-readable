// Functions of Havok/common/base/classes/reflections/hkAabbReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141994760
namespace ns_cleanupLoadedObjecthkAabb {
void cleanupLoadedObjecthkAabb()
{
}
}   // namespace ns_cleanupLoadedObjecthkAabb

// @f4 0x141994770
namespace ns_cleanupLoadedObjecthkAabbUint32 {
void cleanupLoadedObjecthkAabbUint32()
{
}
}   // namespace ns_cleanupLoadedObjecthkAabbUint32

// @f4 0x142ae3bd0
namespace ns_init_hkAabbClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkAabbClass_Members[];
extern unsigned char hkAabbClass_2[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkAabbClass()
{
    hkClass_ctor(hkAabbClass_2, "hkAabb", 0, 32,
                  0, 0, 0, 0, hkAabbClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkAabbClass

// @f4 0x142ae3c30
namespace ns_init_hkAabbUint32Class {
extern unsigned char hkAabbUint32Class_Members[];
extern unsigned char hkAabbUint32Class_2[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkAabbUint32Class()
{
    hkClass_ctor(hkAabbUint32Class_2, "hkAabbUint32", 0, 32, 0, 0, 0, 0, hkAabbUint32Class_Members, 6, 0, 0, 0, 0);
}
}   // namespace ns_init_hkAabbUint32Class

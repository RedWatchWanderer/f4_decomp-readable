// Functions of Havok/common/serialize/classes/reflections/hkPackfileSectionHeaderReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142ae3410
namespace ns_init_hkPackfileSectionHeaderClass {
extern unsigned char hkPackfileSectionHeaderClass_Members[];
extern unsigned char hkPackfileSectionHeaderClass_2[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkPackfileSectionHeaderClass()
{
    hkClass_ctor(hkPackfileSectionHeaderClass_2, "hkPackfileSectionHeader", 0, 64, 0, 0, 0, 0, hkPackfileSectionHeaderClass_Members, 10, 0, 0, 0, 1);
}
}   // namespace ns_init_hkPackfileSectionHeaderClass

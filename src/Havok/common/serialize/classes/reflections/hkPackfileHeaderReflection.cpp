// Functions of Havok/common/serialize/classes/reflections/hkPackfileHeaderReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1419410d0
namespace ns_cleanupLoadedObjecthkPackfileHeader {
void cleanupLoadedObjecthkPackfileHeader()
{
}
}   // namespace ns_cleanupLoadedObjecthkPackfileHeader

// @f4 0x142ae33a0
namespace ns_init_hkPackfileHeaderClass {
extern unsigned char hkPackfileHeaderClass_Members[];
extern unsigned char hkPackfileHeaderClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkPackfileHeaderClass()
{
    hkClass_ctor(hkPackfileHeaderClass, "hkPackfileHeader", 0, 64, 0, 0, 0, 0, hkPackfileHeaderClass_Members, 13, 0, 0, 0, 2);
}
}   // namespace ns_init_hkPackfileHeaderClass

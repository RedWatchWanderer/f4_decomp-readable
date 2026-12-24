// Functions of Havok/common/base/classes/reflections/hkClassReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142ae3320
namespace ns_init_hkClass_Members {
extern uint64_t hkClassFlagValuesEnum;
extern uint64_t hkClass_Members_8_m_enum;

void init_hkClass_Members()
{
    hkClass_Members_8_m_enum = hkClassFlagValuesEnum;
}
}   // namespace ns_init_hkClass_Members

// @f4 0x142ae3330
namespace ns_init_hkClassClass {
extern unsigned char hkClassEnums[];
extern unsigned char hkClass_Members[];
extern unsigned char hkClassClass_2[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkClassClass()
{
    hkClass_ctor(hkClassClass_2, "hkClass", 0, 80, 0, 0, hkClassEnums, 2, hkClass_Members, 10, 0, 0, 0, 1);
}
}   // namespace ns_init_hkClassClass

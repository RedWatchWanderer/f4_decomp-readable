// Functions of Havok/behavior/behavior/classes/reflections/hkbEventInfoReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141a6a4e0
namespace ns_hkbEventInfo_staticClass {
extern unsigned char hkbEventInfoClass[];

void* hkbEventInfo_staticClass()
{
    return hkbEventInfoClass;
}
}   // namespace ns_hkbEventInfo_staticClass

// @f4 0x141a6a4f0
namespace ns_cleanupLoadedObjecthkbEventInfo {
void cleanupLoadedObjecthkbEventInfo()
{
}
}   // namespace ns_cleanupLoadedObjecthkbEventInfo

// @f4 0x142ae81c0
namespace ns_init_hkbEventInfoClass {
extern unsigned char hkbEventInfoEnums[];
extern unsigned char hkbEventInfoClass_Members[];
extern unsigned char hkbEventInfoClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbEventInfoClass()
{
    hkClass_ctor(hkbEventInfoClass, "hkbEventInfo", 0, 4, 0, 0, hkbEventInfoEnums, 1, hkbEventInfoClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbEventInfoClass

// @f4 0x142ae8230
namespace ns_init_hkbEventInfoClass_Members {
extern uint64_t hkbEventInfoFlagsEnum;
extern uint64_t hkbEventInfoClass_Members_0_m_enum;

void init_hkbEventInfoClass_Members()
{
    hkbEventInfoClass_Members_0_m_enum = hkbEventInfoFlagsEnum;
}
}   // namespace ns_init_hkbEventInfoClass_Members

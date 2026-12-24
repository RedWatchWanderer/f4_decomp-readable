// Functions of Havok/behavior/behavior/classes/reflections/hkbWorldFromModelModeDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x141dea430
namespace ns_hkbWorldFromModelModeData_staticClass {
extern unsigned char hkbWorldFromModelModeDataClass[];

void* hkbWorldFromModelModeData_staticClass()
{
    return hkbWorldFromModelModeDataClass;
}
}   // namespace ns_hkbWorldFromModelModeData_staticClass

// @f4 0x141dea440
namespace ns_cleanupLoadedObjecthkbWorldFromModelModeData {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbWorldFromModelModeData() {
}
}   // namespace ns_cleanupLoadedObjecthkbWorldFromModelModeData

// @f4 0x142b02370
namespace ns_init_hkbWorldFromModelModeDataClass {
extern unsigned char hkbWorldFromModelModeData_Default[];
extern unsigned char hkbWorldFromModelModeDataEnums[];
extern unsigned char hkbWorldFromModelModeDataClass_Members[];
extern unsigned char hkbWorldFromModelModeDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hkbWorldFromModelModeDataClass()
{
    hkClass_ctor(hkbWorldFromModelModeDataClass, "hkbWorldFromModelModeData", 0, 8, 0, 0, hkbWorldFromModelModeDataEnums, 1, hkbWorldFromModelModeDataClass_Members, 4, hkbWorldFromModelModeData_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbWorldFromModelModeDataClass

// @f4 0x142b023e0
namespace ns_init_hkbWorldFromModelModeDataClass_Members {
extern void* hkbWorldFromModelModeDataWorldFromModelModeEnum;
extern void* hkbWorldFromModelModeDataClass_Members_3_m_enum;

void* init_hkbWorldFromModelModeDataClass_Members()
{
    hkbWorldFromModelModeDataClass_Members_3_m_enum = hkbWorldFromModelModeDataWorldFromModelModeEnum;
    return hkbWorldFromModelModeDataWorldFromModelModeEnum;
}
}   // namespace ns_init_hkbWorldFromModelModeDataClass_Members

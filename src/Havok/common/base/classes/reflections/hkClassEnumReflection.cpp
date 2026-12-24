// Functions of Havok/common/base/classes/reflections/hkClassEnumReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141935780
namespace ns_hkClassEnum_staticClass {
extern unsigned char hkClassEnumClass[];

void* hkClassEnum_staticClass()
{
    return hkClassEnumClass;
}
}   // namespace ns_hkClassEnum_staticClass

// @f4 0x141935790
namespace ns_hkClassEnum_Item_staticClass {
extern unsigned char hkClassEnumItemClass[];

void* hkClassEnum_Item_staticClass()
{
    return hkClassEnumItemClass;
}
}   // namespace ns_hkClassEnum_Item_staticClass

// @f4 0x1419357a0
namespace ns_cleanupLoadedObjecthkClassEnumItem {
// src: PC_PDB_2019 0x1419357a0
void cleanupLoadedObjecthkClassEnumItem(void* p) {}
}   // namespace ns_cleanupLoadedObjecthkClassEnumItem

// @f4 0x1419357b0
namespace ns_cleanupLoadedObjecthkClassEnum {
void cleanupLoadedObjecthkClassEnum()
{
}
}   // namespace ns_cleanupLoadedObjecthkClassEnum

// @f4 0x142ae3240
namespace ns_init_hkClassEnum_Members {
extern uint64_t hkClassEnumFlagValuesEnum;
extern uint64_t hkClassEnum_Members_3_m_enum;

void init_hkClassEnum_Members()
{
    hkClassEnum_Members_3_m_enum = hkClassEnumFlagValuesEnum;
}
}   // namespace ns_init_hkClassEnum_Members

// @f4 0x142ae3250
namespace ns_init_hkClassEnumClass {
extern unsigned char hkClassEnumEnums[];
extern unsigned char hkClassEnum_Members[];
extern unsigned char hkClassEnumClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkClassEnumClass()
{
    hkClass_ctor(hkClassEnumClass, "hkClassEnum", 0, 40, 0, 0, hkClassEnumEnums, 1, hkClassEnum_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hkClassEnumClass

// @f4 0x142ae32c0
namespace ns_init_hkClassEnumItemClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkClassEnum_Item_Members[];
extern unsigned char hkClassEnumItemClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkClassEnumItemClass()
{
    hkClass_ctor(hkClassEnumItemClass, "hkClassEnumItem", 0, 16,
                  0, 0, 0, 0, hkClassEnum_Item_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkClassEnumItemClass

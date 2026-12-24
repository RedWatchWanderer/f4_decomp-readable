// Functions of Havok/behavior/behavior/classes/reflections/hkbFootIkModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142afc650
namespace ns_init_hkbFootIkModifier_Members {
extern uint64_t hkbFootIkModifierAlignModeEnum;
extern uint64_t hkbFootIkModifier_Members_15_m_enum;

void init_hkbFootIkModifier_Members()
{
    hkbFootIkModifier_Members_15_m_enum = hkbFootIkModifierAlignModeEnum;
}
}   // namespace ns_init_hkbFootIkModifier_Members

// @f4 0x142afc660
namespace ns_init_hkbFootIkModifierClass {
extern unsigned char hkbFootIkModifierEnums[];
extern unsigned char hkbFootIkModifier_Default[];
extern unsigned char hkbFootIkModifier_Members[];
extern unsigned char hkbModifierClass_2[];
extern unsigned char hkbFootIkModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbFootIkModifierClass()
{
    hkClass_ctor(hkbFootIkModifierClass, "hkbFootIkModifier", hkbModifierClass_2, 224, 0, 0, hkbFootIkModifierEnums, 1, hkbFootIkModifier_Members, 20, hkbFootIkModifier_Default, 0, 0, 4);
}
}   // namespace ns_init_hkbFootIkModifierClass

// @f4 0x142afc6e0
namespace ns_init_hkbFootIkModifierInternalLegDataClass {
extern unsigned char hkbFootIkModifier_InternalLegDataClass_Members[];
extern unsigned char hkbFootIkModifierInternalLegDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbFootIkModifierInternalLegDataClass()
{
    hkClass_ctor(hkbFootIkModifierInternalLegDataClass, "hkbFootIkModifierInternalLegData", 0, 32, 0, 0, 0, 0, hkbFootIkModifier_InternalLegDataClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace ns_init_hkbFootIkModifierInternalLegDataClass

// @f4 0x142afc750
namespace ns_init_hkbFootIkModifierLegClass {
extern unsigned char hkbFootIkModifier_LegClass_Members[];
extern const char hkbFootIkModifierLeg_Default[];
extern unsigned char hkbFootIkModifierLegClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_hkbFootIkModifierLegClass()
{
    hkClass_ctor(hkbFootIkModifierLegClass, "hkbFootIkModifierLeg", 0, 144, 0, 0, 0, 0, hkbFootIkModifier_LegClass_Members, 17, hkbFootIkModifierLeg_Default, 0, 0, 2);
}
}   // namespace ns_init_hkbFootIkModifierLegClass

// @f4 0x142afc7c0
namespace ns_init_hkbFootIkModifierTypeInfo {
extern const void* hkbFootIkModifierTypeInfo;
extern const void* hkbFootIkModifierTypeInfo_m_scopedName;
extern void (*hkbFootIkModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbFootIkModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbFootIkModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbFootIkModifierTypeInfo_m_size;
extern char string_1588[];
extern char string_2030[];
void* getVtablehkbFootIkModifier_hkbFootIkModifierReflection();
void finishLoadedObjecthkbFootIkModifier();
void cleanupLoadedObjecthkbFootIkModifier();

void init_hkbFootIkModifierTypeInfo()
{
	void* pResult = getVtablehkbFootIkModifier_hkbFootIkModifierReflection();
	hkbFootIkModifierTypeInfo = string_1588;
	hkbFootIkModifierTypeInfo_m_scopedName = string_2030;
	hkbFootIkModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbFootIkModifier;
	hkbFootIkModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbFootIkModifier;
	hkbFootIkModifierTypeInfo_m_vtable = pResult;
	hkbFootIkModifierTypeInfo_m_size = 0xe0;
}
}   // namespace ns_init_hkbFootIkModifierTypeInfo

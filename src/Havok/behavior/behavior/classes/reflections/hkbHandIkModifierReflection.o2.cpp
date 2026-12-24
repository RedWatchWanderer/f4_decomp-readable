// Functions of Havok/behavior/behavior/classes/reflections/hkbHandIkModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142afcf50
namespace ns_init_hkbHandIkModifier_Members {
extern uint64_t hkbBlendCurveUtilsBlendCurveEnum;
extern uint64_t hkbHandIkModifier_Members_1_m_enum;

void init_hkbHandIkModifier_Members()
{
    hkbHandIkModifier_Members_1_m_enum = hkbBlendCurveUtilsBlendCurveEnum;
}
}   // namespace ns_init_hkbHandIkModifier_Members

// @f4 0x142afcf60
namespace ns_init_hkbHandIkModifierClass {
extern unsigned char hkbHandIkModifier_Default[];
extern unsigned char hkbHandIkModifier_Members[];
extern unsigned char hkbModifierClass_2[];
extern unsigned char hkbHandIkModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbHandIkModifierClass()
{
    hkClass_ctor(hkbHandIkModifierClass, "hkbHandIkModifier", hkbModifierClass_2, 128, 0, 0, 0, 0, hkbHandIkModifier_Members, 3, hkbHandIkModifier_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbHandIkModifierClass

// @f4 0x142afcfd0
namespace ns_init_hkbHandIkModifierHandClass {
extern unsigned char hkbHandIkModifier_HandClass_Members[];
extern const char hkbHandIkModifierHand_Default[];
extern unsigned char hkbHandIkModifierHandClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_hkbHandIkModifierHandClass()
{
    hkClass_ctor(hkbHandIkModifierHandClass, "hkbHandIkModifierHand", 0, 96, 0, 0, 0, 0, hkbHandIkModifier_HandClass_Members, 14, hkbHandIkModifierHand_Default, 0, 0, 4);
}
}   // namespace ns_init_hkbHandIkModifierHandClass

// @f4 0x142afd040
namespace ns_init_hkbHandIkModifierTypeInfo {
extern const void* hkbHandIkModifierTypeInfo;
extern const void* hkbHandIkModifierTypeInfo_m_scopedName;
extern void (*hkbHandIkModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbHandIkModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbHandIkModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbHandIkModifierTypeInfo_m_size;
extern char string_1576[];
extern char string_2036[];
void* getVtablehkbHandIkModifier_hkbHandIkModifierReflection();
void finishLoadedObjecthkbHandIkModifier();
void cleanupLoadedObjecthkbHandIkModifier();

void init_hkbHandIkModifierTypeInfo()
{
	void* pResult = getVtablehkbHandIkModifier_hkbHandIkModifierReflection();
	hkbHandIkModifierTypeInfo = string_1576;
	hkbHandIkModifierTypeInfo_m_scopedName = string_2036;
	hkbHandIkModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbHandIkModifier;
	hkbHandIkModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbHandIkModifier;
	hkbHandIkModifierTypeInfo_m_vtable = pResult;
	hkbHandIkModifierTypeInfo_m_size = 0x80;
}
}   // namespace ns_init_hkbHandIkModifierTypeInfo

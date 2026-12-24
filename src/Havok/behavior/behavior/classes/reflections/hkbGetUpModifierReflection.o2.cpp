// Functions of Havok/behavior/behavior/classes/reflections/hkbGetUpModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142afcad0
namespace ns_init_hkbGetUpModifierClass {
extern unsigned char hkbGetUpModifier_Members[];
extern const char hkbGetUpModifier_Default[];
extern unsigned char hkbModifierClass_2[];
extern unsigned char hkbGetUpModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_hkbGetUpModifierClass()
{
    hkClass_ctor(hkbGetUpModifierClass, "hkbGetUpModifier", hkbModifierClass_2, 144, 0, 0, 0, 0, hkbGetUpModifier_Members, 9, hkbGetUpModifier_Default, 0, 0, 2);
}
}   // namespace ns_init_hkbGetUpModifierClass

// @f4 0x142afcb40
namespace ns_init_hkbGetUpModifierTypeInfo {
extern const void* hkbGetUpModifierTypeInfo;
extern const void* hkbGetUpModifierTypeInfo_m_scopedName;
extern void (*hkbGetUpModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbGetUpModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbGetUpModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbGetUpModifierTypeInfo_m_size;
extern char string_1597[];
extern char string_2031[];
void* getVtablehkbGetUpModifier_hkbGetUpModifierReflection();
void finishLoadedObjecthkbGetUpModifier();
void cleanupLoadedObjecthkbGetUpModifier();

void init_hkbGetUpModifierTypeInfo()
{
	void* pResult = getVtablehkbGetUpModifier_hkbGetUpModifierReflection();
	hkbGetUpModifierTypeInfo = string_1597;
	hkbGetUpModifierTypeInfo_m_scopedName = string_2031;
	hkbGetUpModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbGetUpModifier;
	hkbGetUpModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbGetUpModifier;
	hkbGetUpModifierTypeInfo_m_vtable = pResult;
	hkbGetUpModifierTypeInfo_m_size = 0x90;
}
}   // namespace ns_init_hkbGetUpModifierTypeInfo

// Functions of Havok/behavior/behavior/classes/reflections/hkbGetWorldFromModelModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142afcc70
namespace ns_init_hkbGetWorldFromModelModifierClass {
extern unsigned char hkbGetWorldFromModelModifierClass_Members[];
extern unsigned char hkbGetWorldFromModelModifier_Default[];
extern unsigned char hkbModifierClass_2[];
extern unsigned char hkbGetWorldFromModelModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbGetWorldFromModelModifierClass()
{
    hkClass_ctor(hkbGetWorldFromModelModifierClass, "hkbGetWorldFromModelModifier", hkbModifierClass_2, 128, 0, 0, 0, 0, hkbGetWorldFromModelModifierClass_Members, 2, hkbGetWorldFromModelModifier_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbGetWorldFromModelModifierClass

// @f4 0x142afcce0
namespace ns_init_hkbGetWorldFromModelModifierTypeInfo {
extern const void* hkbGetWorldFromModelModifierTypeInfo;
extern const void* hkbGetWorldFromModelModifierTypeInfo_m_scopedName;
extern void (*hkbGetWorldFromModelModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbGetWorldFromModelModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbGetWorldFromModelModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbGetWorldFromModelModifierTypeInfo_m_size;
extern char string_2032[];
extern char string_2033[];
void* getVtablehkbGetWorldFromModelModifier_hkbGetWorldFromModelModifierReflection();
void finishLoadedObjecthkbGetWorldFromModelModifier();
void cleanupLoadedObjecthkbGetWorldFromModelModifier();

void init_hkbGetWorldFromModelModifierTypeInfo()
{
	void* pResult = getVtablehkbGetWorldFromModelModifier_hkbGetWorldFromModelModifierReflection();
	hkbGetWorldFromModelModifierTypeInfo = string_2032;
	hkbGetWorldFromModelModifierTypeInfo_m_scopedName = string_2033;
	hkbGetWorldFromModelModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbGetWorldFromModelModifier;
	hkbGetWorldFromModelModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbGetWorldFromModelModifier;
	hkbGetWorldFromModelModifierTypeInfo_m_vtable = pResult;
	hkbGetWorldFromModelModifierTypeInfo_m_size = 0x80;
}
}   // namespace ns_init_hkbGetWorldFromModelModifierTypeInfo

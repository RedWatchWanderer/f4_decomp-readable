// Functions of Havok/behavior/behavior/classes/reflections/hkbFootIkControlsModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142afc3e0
namespace ns_init_hkbFootIkControlsModifierClass {
extern unsigned char hkbFootIkControlsModifierClass_Members[];
extern unsigned char hkbFootIkControlsModifier_Default[];
extern unsigned char hkbModifierClass_2[];
extern unsigned char hkbFootIkControlsModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbFootIkControlsModifierClass()
{
    hkClass_ctor(hkbFootIkControlsModifierClass, "hkbFootIkControlsModifier", hkbModifierClass_2, 224, 0, 0, 0, 0, hkbFootIkControlsModifierClass_Members, 4, hkbFootIkControlsModifier_Default, 0, 0, 1);
}
}   // namespace ns_init_hkbFootIkControlsModifierClass

// @f4 0x142afc450
namespace ns_init_hkbFootIkControlsModifierLegClass {
extern unsigned char hkbFootIkControlsModifier_LegClass_Members[];
extern unsigned char hkbFootIkControlsModifierLeg_Default[];
extern unsigned char hkbFootIkControlsModifierLegClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbFootIkControlsModifierLegClass()
{
    hkClass_ctor(hkbFootIkControlsModifierLegClass, "hkbFootIkControlsModifierLeg", 0, 48, 0, 0, 0, 0, hkbFootIkControlsModifier_LegClass_Members, 6, hkbFootIkControlsModifierLeg_Default, 0, 0, 1);
}
}   // namespace ns_init_hkbFootIkControlsModifierLegClass

// @f4 0x142afc4c0
namespace ns_init_hkbFootIkControlsModifierTypeInfo {
extern const void* hkbFootIkControlsModifierTypeInfo;
extern const void* hkbFootIkControlsModifierTypeInfo_m_scopedName;
extern void (*hkbFootIkControlsModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbFootIkControlsModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbFootIkControlsModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbFootIkControlsModifierTypeInfo_m_size;
extern char string_1581[];
extern char string_2027[];
void* getVtablehkbFootIkControlsModifier();
void finishLoadedObjecthkbFootIkControlsModifier();
void cleanupLoadedObjecthkbFootIkControlsModifier();

void init_hkbFootIkControlsModifierTypeInfo()
{
	void* pResult = getVtablehkbFootIkControlsModifier();
	hkbFootIkControlsModifierTypeInfo = string_1581;
	hkbFootIkControlsModifierTypeInfo_m_scopedName = string_2027;
	hkbFootIkControlsModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbFootIkControlsModifier;
	hkbFootIkControlsModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbFootIkControlsModifier;
	hkbFootIkControlsModifierTypeInfo_m_vtable = pResult;
	hkbFootIkControlsModifierTypeInfo_m_size = 0xe0;
}
}   // namespace ns_init_hkbFootIkControlsModifierTypeInfo

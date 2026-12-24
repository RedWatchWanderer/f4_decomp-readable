// Functions of Havok/behavior/behavior/classes/reflections/hkbHandIkControlsModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142afce10
namespace ns_init_hkbHandIkControlsModifierClass {
extern unsigned char hkbHandIkControlsModifierClass_Members[];
extern unsigned char hkbModifierClass_2[];
extern unsigned char hkbHandIkControlsModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbHandIkControlsModifierClass()
{
    hkClass_ctor(hkbHandIkControlsModifierClass, "hkbHandIkControlsModifier", hkbModifierClass_2, 104, 0, 0, 0, 0, hkbHandIkControlsModifierClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbHandIkControlsModifierClass

// @f4 0x142afce80
namespace ns_init_hkbHandIkControlsModifierHandClass {
extern unsigned char hkbHandIkControlsModifier_HandClass_Members[];
extern unsigned char hkbHandIkControlsModifierHand_Default[];
extern unsigned char hkbHandIkControlsModifierHandClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbHandIkControlsModifierHandClass()
{
    hkClass_ctor(hkbHandIkControlsModifierHandClass, "hkbHandIkControlsModifierHand", 0, 112, 0, 0, 0, 0, hkbHandIkControlsModifier_HandClass_Members, 3, hkbHandIkControlsModifierHand_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbHandIkControlsModifierHandClass

// @f4 0x142afcef0
namespace ns_init_hkbHandIkControlsModifierTypeInfo {
extern const void* hkbHandIkControlsModifierTypeInfo;
extern const void* hkbHandIkControlsModifierTypeInfo_m_scopedName;
extern void (*hkbHandIkControlsModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbHandIkControlsModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbHandIkControlsModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbHandIkControlsModifierTypeInfo_m_size;
extern char string_2034[];
extern char string_2035[];
void* getVtablehkbHandIkControlsModifier();
void finishLoadedObjecthkbHandIkControlsModifier();
void cleanupLoadedObjecthkbHandIkControlsModifier();

void init_hkbHandIkControlsModifierTypeInfo()
{
	void* pResult = getVtablehkbHandIkControlsModifier();
	hkbHandIkControlsModifierTypeInfo = string_2034;
	hkbHandIkControlsModifierTypeInfo_m_scopedName = string_2035;
	hkbHandIkControlsModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbHandIkControlsModifier;
	hkbHandIkControlsModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbHandIkControlsModifier;
	hkbHandIkControlsModifierTypeInfo_m_vtable = pResult;
	hkbHandIkControlsModifierTypeInfo_m_size = 0x68;
}
}   // namespace ns_init_hkbHandIkControlsModifierTypeInfo

// Functions of Havok/behavior/behavior/classes/reflections/hkbJigglerModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142afd240
namespace ns_init_hkbJigglerModifier_Members {
extern uint64_t hkbJigglerModifierJiggleCoordinatesEnum;
extern uint64_t hkbJigglerModifier_Members_1_m_enum;

void init_hkbJigglerModifier_Members()
{
    hkbJigglerModifier_Members_1_m_enum = hkbJigglerModifierJiggleCoordinatesEnum;
}
}   // namespace ns_init_hkbJigglerModifier_Members

// @f4 0x142afd250
namespace ns_init_hkbJigglerModifierClass {
extern unsigned char hkbJigglerModifier_Default[];
extern unsigned char hkbJigglerModifierEnums[];
extern unsigned char hkbJigglerModifier_Members[];
extern unsigned char hkbModifierClass_2[];
extern unsigned char hkbJigglerModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbJigglerModifierClass()
{
    hkClass_ctor(hkbJigglerModifierClass, "hkbJigglerModifier", hkbModifierClass_2, 152, 0, 0, hkbJigglerModifierEnums, 1, hkbJigglerModifier_Members, 6, hkbJigglerModifier_Default, 0, 0, 1);
}
}   // namespace ns_init_hkbJigglerModifierClass

// @f4 0x142afd2d0
namespace ns_init_hkbJigglerModifierTypeInfo {
extern const char* hkbJigglerModifierTypeInfo;
extern const char* hkbJigglerModifierTypeInfo_m_scopedName;
extern void* hkbJigglerModifierTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbJigglerModifierTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbJigglerModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbJigglerModifierTypeInfo_m_size;
void* getVtablehkbJigglerModifier();
void finishLoadedObjecthkbJigglerModifier(void* apObject);
void cleanupLoadedObjecthkbJigglerModifier(void* apObject);

void init_hkbJigglerModifierTypeInfo()
{
	void* pType = getVtablehkbJigglerModifier();
	hkbJigglerModifierTypeInfo = "hkbJigglerModifier";
	hkbJigglerModifierTypeInfo_m_scopedName = "!hkbJigglerModifier";
	hkbJigglerModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbJigglerModifier;
	hkbJigglerModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbJigglerModifier;
	hkbJigglerModifierTypeInfo_m_vtable = pType;
	hkbJigglerModifierTypeInfo_m_size = 0x98;
}
}   // namespace ns_init_hkbJigglerModifierTypeInfo

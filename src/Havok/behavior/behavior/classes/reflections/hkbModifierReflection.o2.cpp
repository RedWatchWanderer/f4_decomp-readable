// Functions of Havok/behavior/behavior/classes/reflections/hkbModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae67e0
namespace ns_init_hkbModifierClass {
extern unsigned char hkbModifier_Members[];
extern unsigned char hkbModifier_Default[];
extern unsigned char hkbNodeClass[];
extern unsigned char hkbModifierClass_2[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbModifierClass()
{
    hkClass_ctor(hkbModifierClass_2, "hkbModifier", hkbNodeClass, 88, 0, 0, 0, 0, hkbModifier_Members, 2, hkbModifier_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbModifierClass

// @f4 0x142ae6850
namespace ns_init_hkbModifierTypeInfo {
extern const char* hkbModifierTypeInfo;
extern const char* hkbModifierTypeInfo_m_scopedName;
extern void* hkbModifierTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbModifierTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbModifierTypeInfo_m_size;
void* getVtablehkbModifier();
void finishLoadedObjecthkbModifier(void* apObject);
void cleanupLoadedObjecthkbModifier(void* apObject);

void init_hkbModifierTypeInfo()
{
	void* pType = getVtablehkbModifier();
	hkbModifierTypeInfo = "hkbModifier";
	hkbModifierTypeInfo_m_scopedName = "!hkbModifier";
	hkbModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbModifier;
	hkbModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbModifier;
	hkbModifierTypeInfo_m_vtable = pType;
	hkbModifierTypeInfo_m_size = 0x58;
}
}   // namespace ns_init_hkbModifierTypeInfo

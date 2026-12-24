// Functions of Havok/behavior/utilities/classes/reflections/hkbComputeWorldFromModelModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142b03e10
namespace ns_init_hkbComputeWorldFromModelModifierClass {
extern unsigned char hkbComputeWorldFromModelModifierClass_Members[];
extern unsigned char hkbComputeWorldFromModelModifier_Default[];
extern unsigned char hkbModifierClass_2[];
extern unsigned char hkbComputeWorldFromModelModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbComputeWorldFromModelModifierClass()
{
    hkClass_ctor(hkbComputeWorldFromModelModifierClass, "hkbComputeWorldFromModelModifier", hkbModifierClass_2, 96, 0, 0, 0, 0, hkbComputeWorldFromModelModifierClass_Members, 3, hkbComputeWorldFromModelModifier_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbComputeWorldFromModelModifierClass

// @f4 0x142b03e80
namespace ns_init_hkbComputeWorldFromModelModifierTypeInfo {
extern const char* hkbComputeWorldFromModelModifierTypeInfo;
extern const char* hkbComputeWorldFromModelModifierTypeInfo_m_scopedName;
extern void* hkbComputeWorldFromModelModifierTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbComputeWorldFromModelModifierTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbComputeWorldFromModelModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbComputeWorldFromModelModifierTypeInfo_m_size;
void* getVtablehkbComputeWorldFromModelModifier_hkbComputeWorldFromModelModifierReflecti();
void finishLoadedObjecthkbComputeWorldFromModelModifier(void* apObject);
void cleanupLoadedObjecthkbComputeWorldFromModelModifier(void* apObject);

void init_hkbComputeWorldFromModelModifierTypeInfo()
{
	void* pType = getVtablehkbComputeWorldFromModelModifier_hkbComputeWorldFromModelModifierReflecti();
	hkbComputeWorldFromModelModifierTypeInfo = "hkbComputeWorldFromModelModifier";
	hkbComputeWorldFromModelModifierTypeInfo_m_scopedName = "!hkbComputeWorldFromModelModifier";
	hkbComputeWorldFromModelModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbComputeWorldFromModelModifier;
	hkbComputeWorldFromModelModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbComputeWorldFromModelModifier;
	hkbComputeWorldFromModelModifierTypeInfo_m_vtable = pType;
	hkbComputeWorldFromModelModifierTypeInfo_m_size = 0x60;
}
}   // namespace ns_init_hkbComputeWorldFromModelModifierTypeInfo

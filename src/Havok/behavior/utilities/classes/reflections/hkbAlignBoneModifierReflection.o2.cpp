// Functions of Havok/behavior/utilities/classes/reflections/hkbAlignBoneModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142b03ab0
namespace ns_init_hkbAlignBoneModifier_Members {
extern uint64_t hkbAlignBoneModifierAlignModeABAMEnum;
extern uint64_t hkbAlignBoneModifier_Members_0_m_enum;
extern uint64_t hkbAlignBoneModifierAlignTargetModeEnum;
extern uint64_t hkbAlignBoneModifier_Members_1_m_enum;

// src: REASONED; Copies two static values in order.
void init_hkbAlignBoneModifier_Members() {
    hkbAlignBoneModifier_Members_0_m_enum = hkbAlignBoneModifierAlignModeABAMEnum;
    hkbAlignBoneModifier_Members_1_m_enum = hkbAlignBoneModifierAlignTargetModeEnum;
}
}   // namespace ns_init_hkbAlignBoneModifier_Members

// @f4 0x142b03ad0
namespace ns_init_hkbAlignBoneModifierClass {
extern unsigned char hkbAlignBoneModifierEnums[];
extern unsigned char hkbAlignBoneModifier_Members[];
extern unsigned char hkbModifierClass_2[];
extern unsigned char hkbAlignBoneModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbAlignBoneModifierClass()
{
    hkClass_ctor(hkbAlignBoneModifierClass, "hkbAlignBoneModifier", hkbModifierClass_2, 176, 0, 0, hkbAlignBoneModifierEnums, 2, hkbAlignBoneModifier_Members, 11, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbAlignBoneModifierClass

// @f4 0x142b03b40
namespace ns_init_hkbAlignBoneModifierTypeInfo {
extern const void* hkbAlignBoneModifierTypeInfo;
extern const void* hkbAlignBoneModifierTypeInfo_m_scopedName;
extern void (*hkbAlignBoneModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbAlignBoneModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbAlignBoneModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbAlignBoneModifierTypeInfo_m_size;
extern char string_2077[];
extern char string_2078[];
void* getVtablehkbAlignBoneModifier_hkbAlignBoneModifierReflection();
void finishLoadedObjecthkbAlignBoneModifier();
void cleanupLoadedObjecthkbAlignBoneModifier();

void init_hkbAlignBoneModifierTypeInfo()
{
	void* pResult = getVtablehkbAlignBoneModifier_hkbAlignBoneModifierReflection();
	hkbAlignBoneModifierTypeInfo = string_2077;
	hkbAlignBoneModifierTypeInfo_m_scopedName = string_2078;
	hkbAlignBoneModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbAlignBoneModifier;
	hkbAlignBoneModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbAlignBoneModifier;
	hkbAlignBoneModifierTypeInfo_m_vtable = pResult;
	hkbAlignBoneModifierTypeInfo_m_size = 0xb0;
}
}   // namespace ns_init_hkbAlignBoneModifierTypeInfo

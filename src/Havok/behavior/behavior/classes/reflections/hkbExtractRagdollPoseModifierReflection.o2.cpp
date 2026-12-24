// Functions of Havok/behavior/behavior/classes/reflections/hkbExtractRagdollPoseModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142afc170
namespace ns_init_hkbExtractRagdollPoseModifierClass {
extern unsigned char hkbExtractRagdollPoseModifierClass_Members[];
extern unsigned char hkbExtractRagdollPoseModifier_Default[];
extern unsigned char hkbModifierClass_2[];
extern unsigned char hkbExtractRagdollPoseModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbExtractRagdollPoseModifierClass()
{
    hkClass_ctor(hkbExtractRagdollPoseModifierClass, "hkbExtractRagdollPoseModifier", hkbModifierClass_2, 96, 0, 0, 0, 0, hkbExtractRagdollPoseModifierClass_Members, 4, hkbExtractRagdollPoseModifier_Default, 0, 0, 1);
}
}   // namespace ns_init_hkbExtractRagdollPoseModifierClass

// @f4 0x142afc1e0
namespace ns_init_hkbExtractRagdollPoseModifierTypeInfo {
extern const char* hkbExtractRagdollPoseModifierTypeInfo;
extern const char* hkbExtractRagdollPoseModifierTypeInfo_m_scopedName;
extern void* hkbExtractRagdollPoseModifierTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbExtractRagdollPoseModifierTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbExtractRagdollPoseModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbExtractRagdollPoseModifierTypeInfo_m_size;
void* getVtablehkbExtractRagdollPoseModifier();
void finishLoadedObjecthkbExtractRagdollPoseModifier(void* apObject);
void cleanupLoadedObjecthkbExtractRagdollPoseModifier(void* apObject);

void init_hkbExtractRagdollPoseModifierTypeInfo()
{
	void* pType = getVtablehkbExtractRagdollPoseModifier();
	hkbExtractRagdollPoseModifierTypeInfo = "hkbExtractRagdollPoseModifier";
	hkbExtractRagdollPoseModifierTypeInfo_m_scopedName = "!hkbExtractRagdollPoseModifier";
	hkbExtractRagdollPoseModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbExtractRagdollPoseModifier;
	hkbExtractRagdollPoseModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbExtractRagdollPoseModifier;
	hkbExtractRagdollPoseModifierTypeInfo_m_vtable = pType;
	hkbExtractRagdollPoseModifierTypeInfo_m_size = 0x60;
}
}   // namespace ns_init_hkbExtractRagdollPoseModifierTypeInfo

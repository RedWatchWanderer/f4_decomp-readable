// Functions of Havok/behavior/behavior/classes/reflections/hkbComputeRotationToTargetModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de1510
namespace ns_finishLoadedObjecthkbComputeRotationToTargetModifier {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbComputeRotationToTargetModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbComputeRotationToTargetModifier(void* apThis)
{
	if (apThis)
		hkbComputeRotationToTargetModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbComputeRotationToTargetModifier

// @f4 0x141de1530
namespace ns_cleanupLoadedObjecthkbComputeRotationToTargetModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbComputeRotationToTargetModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbComputeRotationToTargetModifier

// @f4 0x142afae40
namespace ns_init_hkbComputeRotationToTargetModifierClass {
extern unsigned char hkbComputeRotationToTargetModifierClass_Members[];
extern unsigned char hkbComputeRotationToTargetModifier_Default[];
extern unsigned char hkbModifierClass_2[];
extern unsigned char hkbComputeRotationToTargetModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbComputeRotationToTargetModifierClass()
{
    hkClass_ctor(hkbComputeRotationToTargetModifierClass, "hkbComputeRotationToTargetModifier", hkbModifierClass_2, 208, 0, 0, 0, 0, hkbComputeRotationToTargetModifierClass_Members, 7, hkbComputeRotationToTargetModifier_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbComputeRotationToTargetModifierClass

// @f4 0x142afaeb0
namespace ns_init_hkbComputeRotationToTargetModifierTypeInfo {
extern const void* hkbComputeRotationToTargetModifierTypeInfo;
extern const void* hkbComputeRotationToTargetModifierTypeInfo_m_scopedName;
extern void (*hkbComputeRotationToTargetModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbComputeRotationToTargetModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbComputeRotationToTargetModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbComputeRotationToTargetModifierTypeInfo_m_size;
extern char string_2018[];
extern char string_2019[];
void* getVtablehkbComputeRotationToTargetModifier_hkbComputeRotationToTargetModifierReflec();
void finishLoadedObjecthkbComputeRotationToTargetModifier();
void cleanupLoadedObjecthkbComputeRotationToTargetModifier();

void init_hkbComputeRotationToTargetModifierTypeInfo()
{
	void* pResult = getVtablehkbComputeRotationToTargetModifier_hkbComputeRotationToTargetModifierReflec();
	hkbComputeRotationToTargetModifierTypeInfo = string_2018;
	hkbComputeRotationToTargetModifierTypeInfo_m_scopedName = string_2019;
	hkbComputeRotationToTargetModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbComputeRotationToTargetModifier;
	hkbComputeRotationToTargetModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbComputeRotationToTargetModifier;
	hkbComputeRotationToTargetModifierTypeInfo_m_vtable = pResult;
	hkbComputeRotationToTargetModifierTypeInfo_m_size = 0xd0;
}
}   // namespace ns_init_hkbComputeRotationToTargetModifierTypeInfo

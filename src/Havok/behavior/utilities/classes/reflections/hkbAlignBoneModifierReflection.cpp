// Functions of Havok/behavior/utilities/classes/reflections/hkbAlignBoneModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141dedbd0
namespace ns_finishLoadedObjecthkbAlignBoneModifier {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbAlignBoneModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbAlignBoneModifier(void* apThis)
{
	if (apThis)
		hkbAlignBoneModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbAlignBoneModifier

// @f4 0x141dedbf0
namespace ns_cleanupLoadedObjecthkbAlignBoneModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbAlignBoneModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbAlignBoneModifier

// @f4 0x141dedc00
namespace ns_getVtablehkbAlignBoneModifier {
// src: PC_PDB_2019 0x141dedc00

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkbAlignBoneModifier
{
public:
    hkbAlignBoneModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xb0];
};

void* getVtablehkbAlignBoneModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbAlignBoneModifier shape(flag);
    return *(void**)&shape;
}
}   // namespace ns_getVtablehkbAlignBoneModifier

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
extern unsigned char hkbModifierClass[];
extern unsigned char hkbAlignBoneModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbAlignBoneModifierClass()
{
    hkClass_ctor(hkbAlignBoneModifierClass, "hkbAlignBoneModifier", hkbModifierClass, 176, 0, 0, hkbAlignBoneModifierEnums, 2, hkbAlignBoneModifier_Members, 11, 0, 0, 0, 0);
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
extern char str_hkbAlignBoneModifier[];
extern char str_hkbAlignBoneModifier_2[];
void* getVtablehkbAlignBoneModifier();
void finishLoadedObjecthkbAlignBoneModifier();
void cleanupLoadedObjecthkbAlignBoneModifier();

void init_hkbAlignBoneModifierTypeInfo()
{
	void* pResult = getVtablehkbAlignBoneModifier();
	hkbAlignBoneModifierTypeInfo = str_hkbAlignBoneModifier;
	hkbAlignBoneModifierTypeInfo_m_scopedName = str_hkbAlignBoneModifier_2;
	hkbAlignBoneModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbAlignBoneModifier;
	hkbAlignBoneModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbAlignBoneModifier;
	hkbAlignBoneModifierTypeInfo_m_vtable = pResult;
	hkbAlignBoneModifierTypeInfo_m_size = 0xb0;
}
}   // namespace ns_init_hkbAlignBoneModifierTypeInfo

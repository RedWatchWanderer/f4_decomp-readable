// Functions of Havok/behavior/custom/classes/reflections/BSRootTwistModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141df29b0
namespace ns_finishLoadedObjectBSRootTwistModifier {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSRootTwistModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSRootTwistModifier(void* apThis)
{
	if (apThis)
		BSRootTwistModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjectBSRootTwistModifier

// @f4 0x141df29d0
namespace ns_cleanupLoadedObjectBSRootTwistModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSRootTwistModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSRootTwistModifier

// @f4 0x141df29e0
namespace ns_getVtableBSRootTwistModifier {
// src: PC_PDB_2019 0x141df29e0

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class BSRootTwistModifier
{
public:
    BSRootTwistModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x90];
};

void* getVtableBSRootTwistModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    BSRootTwistModifier shape(flag);
    return *(void**)&shape;
}
}   // namespace ns_getVtableBSRootTwistModifier

// @f4 0x142b08b70
namespace ns_init_BSRootTwistModifier_Members {
extern uint64_t BSRootTwistModifierSetTwistMethodEnum;
extern uint64_t BSRootTwistModifier_Members_1_m_enum;

// src: REASONED; Copies the static scalar value.
void init_BSRootTwistModifier_Members() {
    BSRootTwistModifier_Members_1_m_enum = BSRootTwistModifierSetTwistMethodEnum;
}
}   // namespace ns_init_BSRootTwistModifier_Members

// @f4 0x142b08b80
namespace ns_init_BSRootTwistModifierClass {
extern const char BSRootTwistModifierEnums[];
extern unsigned char BSRootTwistModifier_Default[];
extern unsigned char BSRootTwistModifier_Members[];
extern unsigned char hkbModifierClass_2[];
extern unsigned char BSRootTwistModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, const char*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSRootTwistModifierClass()
{
    hkClass_ctor(BSRootTwistModifierClass, "BSRootTwistModifier", hkbModifierClass_2, 144, 0, 0, BSRootTwistModifierEnums, 1, BSRootTwistModifier_Members, 3, BSRootTwistModifier_Default, 0, 0, 1);
}
}   // namespace ns_init_BSRootTwistModifierClass

// @f4 0x142b08c00
namespace ns_init_BSRootTwistModifierTypeInfo {
extern const void* BSRootTwistModifierTypeInfo;
extern const void* BSRootTwistModifierTypeInfo_m_scopedName;
extern void (*BSRootTwistModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*BSRootTwistModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* BSRootTwistModifierTypeInfo_m_vtable;
extern unsigned __int64 BSRootTwistModifierTypeInfo_m_size;
extern char string_2166[];
extern char string_2167[];
void* getVtableBSRootTwistModifier_BSRootTwistModifierReflection();
void finishLoadedObjectBSRootTwistModifier();
void cleanupLoadedObjectBSRootTwistModifier();

void init_BSRootTwistModifierTypeInfo()
{
	void* pResult = getVtableBSRootTwistModifier_BSRootTwistModifierReflection();
	BSRootTwistModifierTypeInfo = string_2166;
	BSRootTwistModifierTypeInfo_m_scopedName = string_2167;
	BSRootTwistModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSRootTwistModifier;
	BSRootTwistModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSRootTwistModifier;
	BSRootTwistModifierTypeInfo_m_vtable = pResult;
	BSRootTwistModifierTypeInfo_m_size = 0x90;
}
}   // namespace ns_init_BSRootTwistModifierTypeInfo

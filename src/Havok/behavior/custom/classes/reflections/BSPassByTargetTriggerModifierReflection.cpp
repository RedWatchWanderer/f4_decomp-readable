// Functions of Havok/behavior/custom/classes/reflections/BSPassByTargetTriggerModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1e00
namespace ns_finishLoadedObjectBSPassByTargetTriggerModifier {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSPassByTargetTriggerModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSPassByTargetTriggerModifier(void* apThis)
{
	if (apThis)
		BSPassByTargetTriggerModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjectBSPassByTargetTriggerModifier

// @f4 0x141df1e20
namespace ns_cleanupLoadedObjectBSPassByTargetTriggerModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSPassByTargetTriggerModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSPassByTargetTriggerModifier

// @f4 0x141df1e30
namespace ns_getVtableBSPassByTargetTriggerModifier {
// src: PC_PDB_2019 0x141df1e30

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class BSPassByTargetTriggerModifier
{
public:
    BSPassByTargetTriggerModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xb0];
};

void* getVtableBSPassByTargetTriggerModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    BSPassByTargetTriggerModifier shape(flag);
    return *(void**)&shape;
}
}   // namespace ns_getVtableBSPassByTargetTriggerModifier

// @f4 0x142b08000
namespace ns_init_BSPassByTargetTriggerModifierClass {
extern unsigned char BSPassByTargetTriggerModifier_Default[];
extern unsigned char BSPassByTargetTriggerModifierClass_Members[];
extern unsigned char hkbModifierClass_2[];
extern unsigned char BSPassByTargetTriggerModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSPassByTargetTriggerModifierClass()
{
    hkClass_ctor(BSPassByTargetTriggerModifierClass, "BSPassByTargetTriggerModifier", hkbModifierClass_2, 176, 0, 0, 0, 0, BSPassByTargetTriggerModifierClass_Members, 5, BSPassByTargetTriggerModifier_Default, 0, 0, 1);
}
}   // namespace ns_init_BSPassByTargetTriggerModifierClass

// @f4 0x142b08070
namespace ns_init_BSPassByTargetTriggerModifierTypeInfo {
extern const void* BSPassByTargetTriggerModifierTypeInfo;
extern const void* BSPassByTargetTriggerModifierTypeInfo_m_scopedName;
extern void (*BSPassByTargetTriggerModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*BSPassByTargetTriggerModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* BSPassByTargetTriggerModifierTypeInfo_m_vtable;
extern unsigned __int64 BSPassByTargetTriggerModifierTypeInfo_m_size;
extern char string_2151[];
extern char string_2152[];
void* getVtableBSPassByTargetTriggerModifier_BSPassByTargetTriggerModifierReflection();
void finishLoadedObjectBSPassByTargetTriggerModifier();
void cleanupLoadedObjectBSPassByTargetTriggerModifier();

void init_BSPassByTargetTriggerModifierTypeInfo()
{
	void* pResult = getVtableBSPassByTargetTriggerModifier_BSPassByTargetTriggerModifierReflection();
	BSPassByTargetTriggerModifierTypeInfo = string_2151;
	BSPassByTargetTriggerModifierTypeInfo_m_scopedName = string_2152;
	BSPassByTargetTriggerModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSPassByTargetTriggerModifier;
	BSPassByTargetTriggerModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSPassByTargetTriggerModifier;
	BSPassByTargetTriggerModifierTypeInfo_m_vtable = pResult;
	BSPassByTargetTriggerModifierTypeInfo_m_size = 0xb0;
}
}   // namespace ns_init_BSPassByTargetTriggerModifierTypeInfo

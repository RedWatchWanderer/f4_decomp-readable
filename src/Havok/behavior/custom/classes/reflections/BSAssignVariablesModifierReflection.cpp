// Functions of Havok/behavior/custom/classes/reflections/BSAssignVariablesModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df0620
namespace ns_finishLoadedObjectBSAssignVariablesModifier {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSAssignVariablesModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSAssignVariablesModifier(void* apThis)
{
	if (apThis)
		BSAssignVariablesModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjectBSAssignVariablesModifier

// @f4 0x141df0640
namespace ns_cleanupLoadedObjectBSAssignVariablesModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSAssignVariablesModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSAssignVariablesModifier

// @f4 0x141df0650
namespace ns_getVtableBSAssignVariablesModifier {
// src: PC_PDB_2019 0x141df0650

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

class BSAssignVariablesModifier
{
public:
    BSAssignVariablesModifier(hkFinishLoadedObjectFlag flag);

private:
    uint8_t m_body[0x118];
};

const void* getVtableBSAssignVariablesModifier()
{
    BSAssignVariablesModifier u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace ns_getVtableBSAssignVariablesModifier

// @f4 0x142b06050
namespace ns_init_BSAssignVariablesModifierClass {
extern unsigned char BSAssignVariablesModifierClass_Members[];
extern unsigned char BSAssignVariablesModifier_Default[];
extern unsigned char hkbModifierClass_2[];
extern unsigned char BSAssignVariablesModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSAssignVariablesModifierClass()
{
    hkClass_ctor(BSAssignVariablesModifierClass, "BSAssignVariablesModifier", hkbModifierClass_2, 280, 0, 0, 0, 0, BSAssignVariablesModifierClass_Members, 48, BSAssignVariablesModifier_Default, 0, 0, 1);
}
}   // namespace ns_init_BSAssignVariablesModifierClass

// @f4 0x142b060c0
namespace ns_init_BSAssignVariablesModifierTypeInfo {
extern const char* BSAssignVariablesModifierTypeInfo;
extern const char* BSAssignVariablesModifierTypeInfo_m_scopedName;
extern void* BSAssignVariablesModifierTypeInfo_m_finishLoadedObjectFunction;
extern void* BSAssignVariablesModifierTypeInfo_m_cleanupLoadedObjectFunction;
extern void* BSAssignVariablesModifierTypeInfo_m_vtable;
extern unsigned __int64 BSAssignVariablesModifierTypeInfo_m_size;
void* getVtableBSAssignVariablesModifier_BSAssignVariablesModifierReflection();
void finishLoadedObjectBSAssignVariablesModifier(void* apObject);
void cleanupLoadedObjectBSAssignVariablesModifier(void* apObject);

void init_BSAssignVariablesModifierTypeInfo()
{
	void* pType = getVtableBSAssignVariablesModifier_BSAssignVariablesModifierReflection();
	BSAssignVariablesModifierTypeInfo = "BSAssignVariablesModifier";
	BSAssignVariablesModifierTypeInfo_m_scopedName = "!BSAssignVariablesModifier";
	BSAssignVariablesModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSAssignVariablesModifier;
	BSAssignVariablesModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSAssignVariablesModifier;
	BSAssignVariablesModifierTypeInfo_m_vtable = pType;
	BSAssignVariablesModifierTypeInfo_m_size = 0x118;
}
}   // namespace ns_init_BSAssignVariablesModifierTypeInfo

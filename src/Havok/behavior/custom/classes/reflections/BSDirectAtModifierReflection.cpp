// Functions of Havok/behavior/custom/classes/reflections/BSDirectAtModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1100
namespace ns_finishLoadedObjectBSDirectAtModifier {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSDirectAtModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSDirectAtModifier(void* apThis)
{
	if (apThis)
		BSDirectAtModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjectBSDirectAtModifier

// @f4 0x141df1120
namespace ns_cleanupLoadedObjectBSDirectAtModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSDirectAtModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSDirectAtModifier

// @f4 0x141df1130
namespace ns_getVtableBSDirectAtModifier {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x1a8];
};

void BSDirectAtModifier_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSDirectAtModifier()
{
    Result result;
    BSDirectAtModifier_ctor_hkFinishLoadedObjectFlag(&result, 0);
    return result.value;
}
}   // namespace ns_getVtableBSDirectAtModifier

// @f4 0x142b06cc0
namespace ns_init_BSDirectAtModifier_Members {
extern uint64_t BSDirectAtModifierTARGETEnum;
extern uint64_t BSDirectAtModifier_Members_1_m_enum;
extern uint64_t BSDirectAtModifierCONTEXTEnum;
extern uint64_t BSDirectAtModifier_Members_2_m_enum;

// src: REASONED; Copies two static values in order.
void init_BSDirectAtModifier_Members() {
    BSDirectAtModifier_Members_1_m_enum = BSDirectAtModifierTARGETEnum;
    BSDirectAtModifier_Members_2_m_enum = BSDirectAtModifierCONTEXTEnum;
}
}   // namespace ns_init_BSDirectAtModifier_Members

// @f4 0x142b06ce0
namespace ns_init_BSDirectAtModifierClass {
extern unsigned char BSDirectAtModifierEnums[];
extern unsigned char BSDirectAtModifier_Default[];
extern unsigned char BSDirectAtModifier_Members[];
extern unsigned char hkbModifierClass_2[];
extern unsigned char BSDirectAtModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSDirectAtModifierClass()
{
    hkClass_ctor(BSDirectAtModifierClass, "BSDirectAtModifier", hkbModifierClass_2, 432, 0, 0, BSDirectAtModifierEnums, 2, BSDirectAtModifier_Members, 45, BSDirectAtModifier_Default, 0, 0, 3);
}
}   // namespace ns_init_BSDirectAtModifierClass

// @f4 0x142b06d60
namespace ns_init_BSDirectAtModifierTypeInfo {
extern const char* BSDirectAtModifierTypeInfo;
extern const char* BSDirectAtModifierTypeInfo_m_scopedName;
extern void* BSDirectAtModifierTypeInfo_m_finishLoadedObjectFunction;
extern void* BSDirectAtModifierTypeInfo_m_cleanupLoadedObjectFunction;
extern void* BSDirectAtModifierTypeInfo_m_vtable;
extern unsigned __int64 BSDirectAtModifierTypeInfo_m_size;
void* getVtableBSDirectAtModifier();
void finishLoadedObjectBSDirectAtModifier(void* apObject);
void cleanupLoadedObjectBSDirectAtModifier(void* apObject);

void init_BSDirectAtModifierTypeInfo()
{
	void* pType = getVtableBSDirectAtModifier();
	BSDirectAtModifierTypeInfo = "BSDirectAtModifier";
	BSDirectAtModifierTypeInfo_m_scopedName = "!BSDirectAtModifier";
	BSDirectAtModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSDirectAtModifier;
	BSDirectAtModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSDirectAtModifier;
	BSDirectAtModifierTypeInfo_m_vtable = pType;
	BSDirectAtModifierTypeInfo_m_size = 0x1b0;
}
}   // namespace ns_init_BSDirectAtModifierTypeInfo

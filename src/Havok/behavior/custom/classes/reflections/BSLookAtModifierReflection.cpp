// Functions of Havok/behavior/custom/classes/reflections/BSLookAtModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1870
namespace ns_finishLoadedObjectBSLookAtModifier {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSLookAtModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSLookAtModifier(void* apThis)
{
	if (apThis)
		BSLookAtModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjectBSLookAtModifier

// @f4 0x141df1890
namespace ns_cleanupLoadedObjectBSLookAtModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSLookAtModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSLookAtModifier

// @f4 0x141df18a0
namespace ns_getVtableBSLookAtModifier {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x328];
};

void BSLookAtModifier_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSLookAtModifier()
{
    Result result;
    BSLookAtModifier_ctor_hkFinishLoadedObjectFlag(&result, 0);
    return result.value;
}
}   // namespace ns_getVtableBSLookAtModifier

// @f4 0x142b07990
namespace ns_init_BSLookAtModifierClass {
extern unsigned char BSLookAtModifierEnums[];
extern unsigned char BSLookAtModifier_Default[];
extern unsigned char BSLookAtModifierClass_Members[];
extern unsigned char hkbModifierClass_2[];
extern unsigned char BSLookAtModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSLookAtModifierClass()
{
    hkClass_ctor(BSLookAtModifierClass, "BSLookAtModifier", hkbModifierClass_2, 816, 0, 0, BSLookAtModifierEnums, 2, BSLookAtModifierClass_Members, 38, BSLookAtModifier_Default, 0, 0, 5);
}
}   // namespace ns_init_BSLookAtModifierClass

// @f4 0x142b07a10
namespace ns_init_BSLookAtModifierClass_Members {
extern uint64_t BSLookAtModifierTARGETEnum;
extern uint64_t BSLookAtModifierClass_Members_2_m_enum;
extern uint64_t BSLookAtModifierCHARACTER_TYPEEnum;
extern uint64_t BSLookAtModifierClass_Members_5_m_enum;

// src: REASONED; Copies two static values in order.
void init_BSLookAtModifierClass_Members() {
    BSLookAtModifierClass_Members_2_m_enum = BSLookAtModifierTARGETEnum;
    BSLookAtModifierClass_Members_5_m_enum = BSLookAtModifierCHARACTER_TYPEEnum;
}
}   // namespace ns_init_BSLookAtModifierClass_Members

// @f4 0x142b07a30
namespace ns_init_BSLookAtModifierTypeInfo {
extern const char* BSLookAtModifierTypeInfo;
extern const char* BSLookAtModifierTypeInfo_m_scopedName;
extern void* BSLookAtModifierTypeInfo_m_finishLoadedObjectFunction;
extern void* BSLookAtModifierTypeInfo_m_cleanupLoadedObjectFunction;
extern void* BSLookAtModifierTypeInfo_m_vtable;
extern unsigned __int64 BSLookAtModifierTypeInfo_m_size;
void* getVtableBSLookAtModifier();
void finishLoadedObjectBSLookAtModifier(void* apObject);
void cleanupLoadedObjectBSLookAtModifier(void* apObject);

void init_BSLookAtModifierTypeInfo()
{
	void* pType = getVtableBSLookAtModifier();
	BSLookAtModifierTypeInfo = "BSLookAtModifier";
	BSLookAtModifierTypeInfo_m_scopedName = "!BSLookAtModifier";
	BSLookAtModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSLookAtModifier;
	BSLookAtModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSLookAtModifier;
	BSLookAtModifierTypeInfo_m_vtable = pType;
	BSLookAtModifierTypeInfo_m_size = 0x330;
}
}   // namespace ns_init_BSLookAtModifierTypeInfo

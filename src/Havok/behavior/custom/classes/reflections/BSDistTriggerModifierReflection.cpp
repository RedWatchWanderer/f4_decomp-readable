// Functions of Havok/behavior/custom/classes/reflections/BSDistTriggerModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1170
namespace ns_finishLoadedObjectBSDistTriggerModifier {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSDistTriggerModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSDistTriggerModifier(void* apThis)
{
	if (apThis)
		BSDistTriggerModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjectBSDistTriggerModifier

// @f4 0x141df1190
namespace ns_cleanupLoadedObjectBSDistTriggerModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSDistTriggerModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSDistTriggerModifier

// @f4 0x141df11a0
namespace ns_getVtableBSDistTriggerModifier {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x88];
};

void BSDistTriggerModifier_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSDistTriggerModifier()
{
    Result result;
    BSDistTriggerModifier_ctor_hkFinishLoadedObjectFlag(&result, 0);
    return result.value;
}
}   // namespace ns_getVtableBSDistTriggerModifier

// @f4 0x142b06dc0
namespace ns_init_BSDistTriggerModifierClass {
extern unsigned char BSDistTriggerModifierClass_Members[];
extern unsigned char BSDistTriggerModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSDistTriggerModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSDistTriggerModifierClass()
{
    hkClass_ctor(BSDistTriggerModifierClass, "BSDistTriggerModifier", hkbModifierClass, 144, 0, 0, 0, 0, BSDistTriggerModifierClass_Members, 4, BSDistTriggerModifier_Default, 0, 0, 1);
}
}   // namespace ns_init_BSDistTriggerModifierClass

// @f4 0x142b06e30
namespace ns_init_BSDistTriggerModifierTypeInfo {
extern const void* BSDistTriggerModifierTypeInfo;
extern const void* BSDistTriggerModifierTypeInfo_m_scopedName;
extern void (*BSDistTriggerModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*BSDistTriggerModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* BSDistTriggerModifierTypeInfo_m_vtable;
extern unsigned __int64 BSDistTriggerModifierTypeInfo_m_size;
extern char str_BSDistTriggerModifier[];
extern char str_BSDistTriggerModifier_2[];
void* getVtableBSDistTriggerModifier();
void finishLoadedObjectBSDistTriggerModifier();
void cleanupLoadedObjectBSDistTriggerModifier();

void init_BSDistTriggerModifierTypeInfo()
{
	void* pResult = getVtableBSDistTriggerModifier();
	BSDistTriggerModifierTypeInfo = str_BSDistTriggerModifier;
	BSDistTriggerModifierTypeInfo_m_scopedName = str_BSDistTriggerModifier_2;
	BSDistTriggerModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSDistTriggerModifier;
	BSDistTriggerModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSDistTriggerModifier;
	BSDistTriggerModifierTypeInfo_m_vtable = pResult;
	BSDistTriggerModifierTypeInfo_m_size = 0x90;
}
}   // namespace ns_init_BSDistTriggerModifierTypeInfo

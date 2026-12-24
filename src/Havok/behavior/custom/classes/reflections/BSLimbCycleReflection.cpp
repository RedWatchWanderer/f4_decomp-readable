// Functions of Havok/behavior/custom/classes/reflections/BSLimbCycleReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1720
namespace ns_finishLoadedObjectBSLimbCycleModifier {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSLimbCycleModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSLimbCycleModifier(void* apThis)
{
	if (apThis)
		BSLimbCycleModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjectBSLimbCycleModifier

// @f4 0x141df1740
namespace ns_cleanupLoadedObjectBSLimbCycleModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSLimbCycleModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSLimbCycleModifier

// @f4 0x141df1750
namespace ns_getVtableBSLimbCycleModifier {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0xa8];
};

void BSLimbCycleModifier_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSLimbCycleModifier()
{
    Result result;
    BSLimbCycleModifier_ctor_hkFinishLoadedObjectFlag(&result, 0);
    return result.value;
}
}   // namespace ns_getVtableBSLimbCycleModifier

// @f4 0x142b07720
namespace ns_init_BSLimbCycleModifierClass {
extern uint8_t BSLimbCycleModifierClass[];   // descriptor of the registered type
extern uint8_t hkbModifierClass[];   // the type it derives from
extern uint8_t BSLimbCycleModifierClass_Members[];   // its member layout table

// Fills a type descriptor from the parts of its definition.  src: reasoned name
void hkClass_ctor(void* descriptor, const char* name, void* base, uint32_t typeSize, void* reserved, uint32_t field14,
                   void* field18, uint32_t field20, void* layout, uint32_t field30, void* field38, void* field40,
                   uint32_t field48, uint32_t field4C);

// Registers the BSLimbCycleModifier type with the descriptor table.  src: STRING "BSLimbCycleModifier"
void initLimbCycleModifier()
{
    hkClass_ctor(BSLimbCycleModifierClass, "BSLimbCycleModifier", hkbModifierClass, 0xa8, 0, 0, 0, 0, BSLimbCycleModifierClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace ns_init_BSLimbCycleModifierClass

// @f4 0x142b07790
namespace ns_init_BSLimbCycleModifierTypeInfo {
extern const void* BSLimbCycleModifierTypeInfo;
extern const void* BSLimbCycleModifierTypeInfo_m_scopedName;
extern void (*BSLimbCycleModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*BSLimbCycleModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* BSLimbCycleModifierTypeInfo_m_vtable;
extern unsigned __int64 BSLimbCycleModifierTypeInfo_m_size;
extern char str_BSLimbCycleModifier[];
extern char str_BSLimbCycleModifier_2[];
void* getVtableBSLimbCycleModifier();
void finishLoadedObjectBSLimbCycleModifier();
void cleanupLoadedObjectBSLimbCycleModifier();

void init_BSLimbCycleModifierTypeInfo()
{
	void* pResult = getVtableBSLimbCycleModifier();
	BSLimbCycleModifierTypeInfo = str_BSLimbCycleModifier;
	BSLimbCycleModifierTypeInfo_m_scopedName = str_BSLimbCycleModifier_2;
	BSLimbCycleModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSLimbCycleModifier;
	BSLimbCycleModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSLimbCycleModifier;
	BSLimbCycleModifierTypeInfo_m_vtable = pResult;
	BSLimbCycleModifierTypeInfo_m_size = 0xa8;
}
}   // namespace ns_init_BSLimbCycleModifierTypeInfo

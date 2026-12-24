// Functions of Havok/behavior/custom/classes/reflections/BSDecomposeVectorModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df0fd0
namespace ns_finishLoadedObjectBSDecomposeVectorModifier {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSDecomposeVectorModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSDecomposeVectorModifier(void* apThis)
{
	if (apThis)
		BSDecomposeVectorModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjectBSDecomposeVectorModifier

// @f4 0x141df0ff0
namespace ns_cleanupLoadedObjectBSDecomposeVectorModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSDecomposeVectorModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSDecomposeVectorModifier

// @f4 0x141df1000
namespace ns_getVtableBSDecomposeVectorModifier {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x78];
};

void BSDecomposeVectorModifier_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSDecomposeVectorModifier()
{
    Result result;
    BSDecomposeVectorModifier_ctor_hkFinishLoadedObjectFlag(&result, 0);
    return result.value;
}
}   // namespace ns_getVtableBSDecomposeVectorModifier

// @f4 0x142b06ab0
namespace ns_init_BSDecomposeVectorModifierClass {
extern unsigned char BSDecomposeVectorModifierClass_Members[];
extern unsigned char BSDecomposeVectorModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSDecomposeVectorModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_BSDecomposeVectorModifierClass()
{
    hkClass_ctor(BSDecomposeVectorModifierClass, "BSDecomposeVectorModifier", hkbModifierClass, 128, 0, 0, 0, 0, BSDecomposeVectorModifierClass_Members, 5, BSDecomposeVectorModifier_Default, 0, 0, 0);
}
}   // namespace ns_init_BSDecomposeVectorModifierClass

// @f4 0x142b06b20
namespace ns_init_BSDecomposeVectorModifierTypeInfo {
extern const void* BSDecomposeVectorModifierTypeInfo;
extern const void* BSDecomposeVectorModifierTypeInfo_m_scopedName;
extern void (*BSDecomposeVectorModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*BSDecomposeVectorModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* BSDecomposeVectorModifierTypeInfo_m_vtable;
extern unsigned __int64 BSDecomposeVectorModifierTypeInfo_m_size;
extern char str_BSDecomposeVectorModifier[];
extern char str_BSDecomposeVectorModifier_2[];
void* getVtableBSDecomposeVectorModifier();
void finishLoadedObjectBSDecomposeVectorModifier();
void cleanupLoadedObjectBSDecomposeVectorModifier();

void init_BSDecomposeVectorModifierTypeInfo()
{
	void* pResult = getVtableBSDecomposeVectorModifier();
	BSDecomposeVectorModifierTypeInfo = str_BSDecomposeVectorModifier;
	BSDecomposeVectorModifierTypeInfo_m_scopedName = str_BSDecomposeVectorModifier_2;
	BSDecomposeVectorModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSDecomposeVectorModifier;
	BSDecomposeVectorModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSDecomposeVectorModifier;
	BSDecomposeVectorModifierTypeInfo_m_vtable = pResult;
	BSDecomposeVectorModifierTypeInfo_m_size = 0x80;
}
}   // namespace ns_init_BSDecomposeVectorModifierTypeInfo

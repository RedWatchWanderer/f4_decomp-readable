// Functions of Havok/behavior/custom/classes/reflections/BSInterpValueModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "shared/hkTypeInfo.h"

// @f4 0x141df1640
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSInterpValueModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSInterpValueModifier(void* apThis)
{
	if (apThis)
		BSInterpValueModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141df1660
namespace ns_cleanupLoadedObjectBSInterpValueModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct BSInterpValueModifier;

struct BSInterpValueModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSInterpValueModifier(BSInterpValueModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSInterpValueModifier

// @f4 0x141df1670
namespace ns_getVtableBSInterpValueModifier {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x68];
};

void BSInterpValueModifier_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSInterpValueModifier()
{
    Result u;
    BSInterpValueModifier_ctor_hkFinishLoadedObjectFlag(&u, 0);
    return u.value;
}
}   // namespace ns_getVtableBSInterpValueModifier

// @f4 0x142b07580
extern unsigned char BSInterpValueModifierClass_Members[];
extern unsigned char BSInterpValueModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSInterpValueModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_BSInterpValueModifierClass()
{
    hkClass_ctor(BSInterpValueModifierClass, "BSInterpValueModifier", hkbModifierClass, 112, 0, 0, 0, 0, BSInterpValueModifierClass_Members, 5, BSInterpValueModifier_Default, 0, 0, 0);
}

// @f4 0x142b075f0
extern hkTypeInfo BSInterpValueModifierTypeInfo;
const void* getVtableBSInterpValueModifier();
void finishLoadedObjectBSInterpValueModifier(void* object, int finishing);
void cleanupLoadedObjectBSInterpValueModifier(void* object);

// src: string ("BSInterpValueModifier" type info registration)
void InitTypeInfo_BSInterpValueModifier()
{
    const void* vtable = getVtableBSInterpValueModifier();
    BSInterpValueModifierTypeInfo.typeName = "BSInterpValueModifier";
    BSInterpValueModifierTypeInfo.scopedName = "!BSInterpValueModifier";
    BSInterpValueModifierTypeInfo.finishLoadedObject = finishLoadedObjectBSInterpValueModifier;
    BSInterpValueModifierTypeInfo.cleanupLoadedObject = cleanupLoadedObjectBSInterpValueModifier;
    BSInterpValueModifierTypeInfo.vtable = vtable;
    BSInterpValueModifierTypeInfo.size = 0x70;
}

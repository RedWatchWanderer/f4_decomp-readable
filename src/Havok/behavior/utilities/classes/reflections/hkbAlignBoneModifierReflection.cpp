// Functions of Havok/behavior/utilities/classes/reflections/hkbAlignBoneModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>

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

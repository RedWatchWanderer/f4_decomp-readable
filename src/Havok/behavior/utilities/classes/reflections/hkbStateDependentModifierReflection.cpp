// Functions of Havok/behavior/utilities/classes/reflections/hkbStateDependentModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>

// @f4 0x141def4a0
namespace ns_finishLoadedObjecthkbStateDependentModifier {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbStateDependentModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbStateDependentModifier(void* apThis)
{
	if (apThis)
		hkbStateDependentModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbStateDependentModifier

// @f4 0x141def4c0
namespace ns_cleanupLoadedObjecthkbStateDependentModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbStateDependentModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbStateDependentModifier

// @f4 0x141def4d0
namespace ns_getVtablehkbStateDependentModifier {
// src: PC_PDB_2019 0x141def4d0

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkbStateDependentModifier
{
public:
    hkbStateDependentModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x90];
};

void* getVtablehkbStateDependentModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbStateDependentModifier shape(flag);
    return *(void**)&shape;
}
}   // namespace ns_getVtablehkbStateDependentModifier

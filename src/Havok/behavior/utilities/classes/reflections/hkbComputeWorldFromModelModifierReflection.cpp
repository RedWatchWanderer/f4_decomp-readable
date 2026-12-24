// Functions of Havok/behavior/utilities/classes/reflections/hkbComputeWorldFromModelModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>

// @f4 0x141dede50
namespace ns_finishLoadedObjecthkbComputeWorldFromModelModifier {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbComputeWorldFromModelModifier_ctor(void* apThis);

void finishLoadedObjecthkbComputeWorldFromModelModifier(void* apThis)
{
	if (apThis)
		hkbComputeWorldFromModelModifier_ctor(apThis);
}
}   // namespace ns_finishLoadedObjecthkbComputeWorldFromModelModifier

// @f4 0x141dede70
namespace ns_cleanupLoadedObjecthkbComputeWorldFromModelModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbComputeWorldFromModelModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbComputeWorldFromModelModifier

// @f4 0x141dede80
namespace ns_getVtablehkbComputeWorldFromModelModifier {
// src: PC_PDB_2019 0x141dede80

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkbComputeWorldFromModelModifier
{
public:
    hkbComputeWorldFromModelModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x60];
};

void* getVtablehkbComputeWorldFromModelModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbComputeWorldFromModelModifier shape(flag);
    return *(void**)&shape;
}
}   // namespace ns_getVtablehkbComputeWorldFromModelModifier

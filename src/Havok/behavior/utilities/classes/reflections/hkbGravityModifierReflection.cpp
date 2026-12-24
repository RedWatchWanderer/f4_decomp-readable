// Functions of Havok/behavior/utilities/classes/reflections/hkbGravityModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>
#include <new>

// @f4 0x141dee590
namespace ns_finishLoadedObjecthkbGravityModifier {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbGravityModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbGravityModifier(void* apThis)
{
	if (apThis)
		hkbGravityModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbGravityModifier

// @f4 0x141dee5b0
namespace ns_cleanupLoadedObjecthkbGravityModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbGravityModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbGravityModifier

// @f4 0x141dee5c0
namespace ns_getVtablehkbGravityModifier {
// src: PC_PDB_2019 0x141dee5c0

class hkFinishLoadedObjectFlag
{
public:
	int m_i;
};

class hkbGravityModifier
{
public:
	hkbGravityModifier(hkFinishLoadedObjectFlag flag);

private:
	unsigned char m_state[0xA0];
};

void* getVtablehkbGravityModifier()
{
	hkFinishLoadedObjectFlag flag = { 0 };
	hkbGravityModifier shape(flag);
	return *(void**)&shape;
}
}   // namespace ns_getVtablehkbGravityModifier

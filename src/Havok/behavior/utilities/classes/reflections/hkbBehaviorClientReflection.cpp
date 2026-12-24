// Functions of Havok/behavior/utilities/classes/reflections/hkbBehaviorClientReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>

// @f4 0x141dedde0
namespace ns_finishLoadedObjecthkbClientCharacterState {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbClientCharacterState_ctor(void* apThis);

void finishLoadedObjecthkbClientCharacterState(void* apThis)
{
	if (apThis)
		hkbClientCharacterState_ctor(apThis);
}
}   // namespace ns_finishLoadedObjecthkbClientCharacterState

// @f4 0x141dede00
namespace ns_cleanupLoadedObjecthkbClientCharacterState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbClientCharacterState(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbClientCharacterState

// @f4 0x141dede10
namespace ns_getVtablehkbClientCharacterState {
// src: REASONED 0x141dede10
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbClientCharacterState
{
public:
	hkbClientCharacterState(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x118];
};

void* getVtablehkbClientCharacterState()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbClientCharacterState obj(flag);
	return *(void**)(&obj);
}
}   // namespace ns_getVtablehkbClientCharacterState

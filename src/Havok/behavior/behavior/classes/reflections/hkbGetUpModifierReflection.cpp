// Functions of Havok/behavior/behavior/classes/reflections/hkbGetUpModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141de4220
namespace ns_finishLoadedObjecthkbGetUpModifier {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbGetUpModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbGetUpModifier(void* apThis)
{
	if (apThis)
		hkbGetUpModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbGetUpModifier

// @f4 0x141de4240
namespace ns_cleanupLoadedObjecthkbGetUpModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbGetUpModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbGetUpModifier

// @f4 0x141de4250
namespace ns_getVtablehkbGetUpModifier {
// src: PC_PDB_2019 0x141de4250
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbGetUpModifier
{
public:
	hkbGetUpModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x88];
};

void* getVtablehkbGetUpModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbGetUpModifier obj(flag);
	return *(void**)(&obj);
}
}   // namespace ns_getVtablehkbGetUpModifier

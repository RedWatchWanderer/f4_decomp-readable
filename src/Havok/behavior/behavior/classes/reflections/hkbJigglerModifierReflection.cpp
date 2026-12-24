// Functions of Havok/behavior/behavior/classes/reflections/hkbJigglerModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141de49e0
namespace ns_finishLoadedObjecthkbJigglerModifier {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbJigglerModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbJigglerModifier(void* apThis)
{
	if (apThis)
		hkbJigglerModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbJigglerModifier

// @f4 0x141de4a00
namespace ns_cleanupLoadedObjecthkbJigglerModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbJigglerModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbJigglerModifier

// @f4 0x141de4a10
namespace ns_getVtablehkbJigglerModifier {
// src: REASONED - constructs an hkbJigglerModifier on the stack (zeroed finish flag) and returns the
// pointer-sized field at its start.

class hkFinishLoadedObjectFlag
{
public:
    unsigned char m_flag;   // 0x00
};

class hkbJigglerModifier
{
public:
    hkbJigglerModifier(hkFinishLoadedObjectFlag flag);

    void *m_first;          // 0x00
    __int64 m_rest[0x12];   // 0x08
};

void *getVtablehkbJigglerModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbJigglerModifier tmp(flag);
    return tmp.m_first;
}
}   // namespace ns_getVtablehkbJigglerModifier

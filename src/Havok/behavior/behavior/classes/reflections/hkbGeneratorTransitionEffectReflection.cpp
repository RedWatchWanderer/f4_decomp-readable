// Functions of Havok/behavior/behavior/classes/reflections/hkbGeneratorTransitionEffectReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141de40d0
namespace ns_finishLoadedObjecthkbGeneratorTransitionEffect {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbGeneratorTransitionEffect_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbGeneratorTransitionEffect(void* apThis)
{
	if (apThis)
		hkbGeneratorTransitionEffect_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbGeneratorTransitionEffect

// @f4 0x141de40f0
namespace ns_cleanupLoadedObjecthkbGeneratorTransitionEffect {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbGeneratorTransitionEffect(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbGeneratorTransitionEffect

// @f4 0x141de4100
namespace ns_getVtablehkbGeneratorTransitionEffect {
// src: REASONED - constructs an hkbGeneratorTransitionEffect on the stack (zeroed finish flag) and
// returns the pointer-sized field at its start.

class hkFinishLoadedObjectFlag
{
public:
    unsigned char m_flag;   // 0x00
};

class hkbGeneratorTransitionEffect
{
public:
    hkbGeneratorTransitionEffect(hkFinishLoadedObjectFlag flag);

    void *m_first;          // 0x00
    __int64 m_rest[0x1a];   // 0x08
};

void *getVtablehkbGeneratorTransitionEffect()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbGeneratorTransitionEffect tmp(flag);
    return tmp.m_first;
}
}   // namespace ns_getVtablehkbGeneratorTransitionEffect

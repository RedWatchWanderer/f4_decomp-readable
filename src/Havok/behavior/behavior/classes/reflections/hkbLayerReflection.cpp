// Functions of Havok/behavior/behavior/classes/reflections/hkbLayerReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141de4cd0
namespace ns_finishLoadedObjecthkbLayer {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbLayer_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbLayer(void* apThis)
{
	if (apThis)
		hkbLayer_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbLayer

// @f4 0x141de4cf0
namespace ns_cleanupLoadedObjecthkbLayer {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbLayer(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbLayer

// @f4 0x141de4d00
namespace ns_getVtablehkbLayer {
// src: REASONED - constructs an hkbLayer on the stack (zeroed finish flag) and returns the
// pointer-sized field at its start.

class hkFinishLoadedObjectFlag
{
public:
    unsigned char m_flag;   // 0x00
};

class hkbLayer
{
public:
    hkbLayer(hkFinishLoadedObjectFlag flag);

    void *m_first;          // 0x00
    __int64 m_rest[0xa];    // 0x08
};

void *getVtablehkbLayer()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbLayer tmp(flag);
    return tmp.m_first;
}
}   // namespace ns_getVtablehkbLayer

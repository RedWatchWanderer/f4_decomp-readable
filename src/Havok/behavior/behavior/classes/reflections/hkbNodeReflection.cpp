// Functions of Havok/behavior/behavior/classes/reflections/hkbNodeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <string.h>
#include <new>
#include <windows.h>
#include <cstdint>
#include <intrin.h>

// @f4 0x1419cbe60
namespace ns_finishLoadedObjecthkbNode {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbNode_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbNode(void* apThis)
{
	if (apThis)
		hkbNode_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbNode

// @f4 0x1419cbe80
namespace ns_cleanupLoadedObjecthkbNode {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbNode(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbNode

// @f4 0x1419cbe90
namespace ns_getVtablehkbNode {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct hkbNode
{
    void* m_vtable;
    __int64 m_field1;
    __int64 m_field2;
    __int64 m_field3;
    __int64 m_field4;
    __int64 m_field5;
    __int64 m_field6;
    __int64 m_field7;
    __int64 m_field8;

    hkbNode(hkFinishLoadedObjectFlag f);
};

// src: PC_PDB_2019 0x1419cbe90
void* getVtablehkbNode()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbNode u(flag);
    return u.m_vtable;
}
}   // namespace ns_getVtablehkbNode

// Functions of Havok/behavior/behavior/classes/reflections/hkbStateListenerReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <windows.h>
#include "havok_base.h"

// @f4 0x1419b6f70
namespace ns_finishLoadedObjecthkbStateListener {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbStateListener_vftable;

void finishLoadedObjecthkbStateListener(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbStateListener_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbStateListener

// @f4 0x1419b6f90
namespace ns_cleanupLoadedObjecthkbStateListener {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbStateListener(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbStateListener

// @f4 0x1419b6fa0
namespace ns_getVtablehkbStateListener {
extern unsigned char hkbStateListener_vftable[];

void* getVtablehkbStateListener()
{
    return hkbStateListener_vftable;
}
}   // namespace ns_getVtablehkbStateListener

// @f4 0x1419b6fb0
namespace ns_hkbStateListener_operator_new {
// src: PC_PDB_2019 0x1419b6fb0  static void* hkbStateListener::operator new(unsigned __int64, void* p)
void* hkbStateListener_operator_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace ns_hkbStateListener_operator_new

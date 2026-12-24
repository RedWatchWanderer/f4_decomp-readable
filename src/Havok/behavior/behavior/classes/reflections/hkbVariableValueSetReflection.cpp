// Functions of Havok/behavior/behavior/classes/reflections/hkbVariableValueSetReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include <stdint.h>

// @f4 0x1419b4400
namespace ns_finishLoadedObjecthkbVariableValueSet {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbVariableValueSet_vftable;

void finishLoadedObjecthkbVariableValueSet(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbVariableValueSet_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbVariableValueSet

// @f4 0x1419b4420
namespace ns_cleanupLoadedObjecthkbVariableValueSet {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbVariableValueSet(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbVariableValueSet

// @f4 0x1419b4430
namespace ns_getVtablehkbVariableValueSet {
extern unsigned char hkbVariableValueSet_vftable[];

void* getVtablehkbVariableValueSet()
{
    return hkbVariableValueSet_vftable;
}
}   // namespace ns_getVtablehkbVariableValueSet

// @f4 0x1419b4440
namespace ns_hkArray_hkbVariableValue_hkContainerHeapAllocator_ctor {
// src: PC_PDB_2019 0x1419b4440
struct hkArray_hkbVariableValue_hkContainerHeapAllocator_ctor
{
    hkArray_hkbVariableValue_hkContainerHeapAllocator_ctor();
};

hkArray_hkbVariableValue_hkContainerHeapAllocator_ctor::hkArray_hkbVariableValue_hkContainerHeapAllocator_ctor()
{
}
}   // namespace ns_hkArray_hkbVariableValue_hkContainerHeapAllocator_ctor

// @f4 0x1419b4450
namespace ns_hkArrayBase_hkbVariableValue_ctor {
// src: PC_PDB_2019 0x1419b4450  hkArray<hkbVariableValue,hkContainerHeapAllocator>::hkArray<hkbVariableValue,hkContainerHeapAllocator>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_hkbVariableValue_ctor
{
    hkArrayBase_hkbVariableValue_ctor();
};

hkArrayBase_hkbVariableValue_ctor::hkArrayBase_hkbVariableValue_ctor()
{
}
}   // namespace ns_hkArrayBase_hkbVariableValue_ctor

// @f4 0x1419b4460
namespace ns_hkbVariableValueSet_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbVariableValueSet_vftable[];

Object* hkbVariableValueSet_ctor(Object* apArg1)
{
    apArg1->m0 = hkbVariableValueSet_vftable;
    return apArg1;
}
}   // namespace ns_hkbVariableValueSet_ctor

// @f4 0x1419b4470
namespace ns_hkbVariableValueSet_operator_new_hkbVariableValueSetReflection {
// src: PC_PDB_2019 0x1419b4470  static void* hkbVariableValueSet::operator new(unsigned __int64, void* p)
void* hkbVariableValueSet_operator_new_hkbVariableValueSetReflection(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace ns_hkbVariableValueSet_operator_new_hkbVariableValueSetReflection

// @f4 0x142ae51c0
namespace ns_init_hkbVariableValueSetClass {
extern unsigned char hkbVariableValueSet_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbVariableValueSetClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbVariableValueSetClass()
{
    hkClass_ctor(hkbVariableValueSetClass, "hkbVariableValueSet", hkReferencedObjectClass_2, 64, 0, 0, 0, 0, hkbVariableValueSet_Members, 3, 0, 0, 0, 1);
}
}   // namespace ns_init_hkbVariableValueSetClass

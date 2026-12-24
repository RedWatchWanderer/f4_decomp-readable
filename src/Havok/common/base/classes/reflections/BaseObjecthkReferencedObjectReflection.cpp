// Functions of Havok/common/base/classes/reflections/BaseObjecthkReferencedObjectReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1417b9d30
namespace ns_hkReferencedObject_staticClass {
extern unsigned char hkReferencedObjectClass_2[];

void* hkReferencedObject_staticClass()
{
    return hkReferencedObjectClass_2;
}
}   // namespace ns_hkReferencedObject_staticClass

// @f4 0x1417b9d40
namespace ns_finishLoadedObjecthkReferencedObject {
extern uint8_t hkReferencedObject_vftable;

void finishLoadedObjecthkReferencedObject(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkReferencedObject_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkReferencedObject

// @f4 0x1417b9d60
namespace ns_cleanupLoadedObjecthkReferencedObject {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkReferencedObject(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkReferencedObject

// @f4 0x1417b9d70
namespace ns_getVtablehkReferencedObject {
extern unsigned char hkReferencedObject_vftable[];

void* getVtablehkReferencedObject()
{
    return hkReferencedObject_vftable;
}
}   // namespace ns_getVtablehkReferencedObject

// @f4 0x1417b9d80
namespace ns_hkReferencedObject_operator_new_u_int64_void {
// src: PC_PDB_2019 0x1417b9d80  static void* hkReferencedObject::operator new(unsigned __int64, void* p)
void* hkReferencedObject_operator_new_u_int64_void(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace ns_hkReferencedObject_operator_new_u_int64_void

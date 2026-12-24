// Functions of Havok/behavior/behavior/classes/reflections/hkbBehaviorGraphStringDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x141a6a500
namespace ns_hkbBehaviorGraphStringData_staticClass {
extern unsigned char hkbBehaviorGraphStringDataClass[];

void* hkbBehaviorGraphStringData_staticClass()
{
    return hkbBehaviorGraphStringDataClass;
}
}   // namespace ns_hkbBehaviorGraphStringData_staticClass

// @f4 0x141a6a510
namespace ns_finishLoadedObjecthkbBehaviorGraphStringData {
extern uint8_t hkbBehaviorGraphStringData_vftable;

void finishLoadedObjecthkbBehaviorGraphStringData(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbBehaviorGraphStringData_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbBehaviorGraphStringData

// @f4 0x141a6a530
namespace ns_cleanupLoadedObjecthkbBehaviorGraphStringData {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbBehaviorGraphStringData(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbBehaviorGraphStringData

// @f4 0x141a6a540
namespace ns_getVtablehkbBehaviorGraphStringData {
extern unsigned char hkbBehaviorGraphStringData_vftable[];

void* getVtablehkbBehaviorGraphStringData()
{
    return hkbBehaviorGraphStringData_vftable;
}
}   // namespace ns_getVtablehkbBehaviorGraphStringData

// @f4 0x141a6a550
namespace ns_hkbBehaviorGraphStringData_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbBehaviorGraphStringData_vftable[];

Object* hkbBehaviorGraphStringData_ctor(Object* apArg1)
{
    apArg1->m0 = hkbBehaviorGraphStringData_vftable;
    return apArg1;
}
}   // namespace ns_hkbBehaviorGraphStringData_ctor

// @f4 0x141a6a560
namespace ns_hkbBehaviorGraphStringData_operator_new_u_int64_void {
// src: PC_PDB_2019 0x141a6a560  static void* hkbBehaviorGraphStringData::operator new(unsigned __int64, void* p)
void* hkbBehaviorGraphStringData_operator_new_u_int64_void(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace ns_hkbBehaviorGraphStringData_operator_new_u_int64_void

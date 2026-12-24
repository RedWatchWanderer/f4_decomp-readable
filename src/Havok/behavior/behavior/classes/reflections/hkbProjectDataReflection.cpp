// Functions of Havok/behavior/behavior/classes/reflections/hkbProjectDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14174c5d0
namespace ns_hkbProjectData_staticClass {
extern unsigned char hkbProjectDataClass_2[];

void* hkbProjectData_staticClass()
{
    return hkbProjectDataClass_2;
}
}   // namespace ns_hkbProjectData_staticClass

// @f4 0x14174c5e0
namespace ns_finishLoadedObjecthkbProjectData {
void hkbProjectData_ctor(void* flag);

void finishLoadedObjecthkbProjectData(void* thisPtr)
{
    if (thisPtr != nullptr)
    {
        hkbProjectData_ctor(thisPtr);
    }
}
}   // namespace ns_finishLoadedObjecthkbProjectData

// @f4 0x14174c600
namespace ns_cleanupLoadedObjecthkbProjectData {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbProjectData(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbProjectData

// @f4 0x14174c610
namespace ns_getVtablehkbProjectData {
// addr: 0x141de5db0
// src: reasoned from disassembly of hkGeometry construction

struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

struct Geometry
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
};

extern "C" {
void hkbProjectData_ctor(Geometry* self, hkFinishLoadedObjectFlag flag);
}

void* getVtablehkbProjectData()
{
    hkFinishLoadedObjectFlag flag = {0};
    Geometry obj;
    hkbProjectData_ctor(&obj, flag);
    return obj.vtable;
}
}   // namespace ns_getVtablehkbProjectData

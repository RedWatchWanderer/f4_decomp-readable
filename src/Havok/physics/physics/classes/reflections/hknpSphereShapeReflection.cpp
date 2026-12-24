// Functions of Havok/physics/physics/classes/reflections/hknpSphereShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141de9270
namespace ns_hknpSphereShape_staticClass {
extern unsigned char hknpSphereShapeClass[];

void* hknpSphereShape_staticClass()
{
    return hknpSphereShapeClass;
}
}   // namespace ns_hknpSphereShape_staticClass

// @f4 0x141de9280
namespace ns_finishLoadedObjecthknpSphereShape {
void hknpSphereShape_ctor(void* object);

void finishLoadedObjecthknpSphereShape(void* object)
{
    if (object != 0)
        hknpSphereShape_ctor(object);
}
}   // namespace ns_finishLoadedObjecthknpSphereShape

// @f4 0x141de92a0
namespace ns_cleanupLoadedObjecthknpSphereShape {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpSphereShape(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpSphereShape

// @f4 0x141de92b0
namespace ns_getVtablehknpSphereShape {
// addr: 0x141de9030
// src: reasoned from disassembly of hkMemoryResourceContainer construction

struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

struct hkMemoryResourceContainer_141de9030
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
    long long m_field4;
    long long m_field5;
};

extern "C" {
void hknpSphereShape_ctor(hkMemoryResourceContainer_141de9030* self, hkFinishLoadedObjectFlag flag);
}

void* getVtablehknpSphereShape()
{
    hkFinishLoadedObjectFlag flag = {0};
    hkMemoryResourceContainer_141de9030 obj;
    hknpSphereShape_ctor(&obj, flag);
    return obj.vtable;
}
}   // namespace ns_getVtablehknpSphereShape

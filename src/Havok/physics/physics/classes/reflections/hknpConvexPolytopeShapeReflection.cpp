// Functions of Havok/physics/physics/classes/reflections/hknpConvexPolytopeShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141de3dd0
namespace ns_cleanupLoadedObjecthknpConvexPolytopeShapeFace {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpConvexPolytopeShapeFace() {
}
}   // namespace ns_cleanupLoadedObjecthknpConvexPolytopeShapeFace

// @f4 0x141de3de0
namespace ns_finishLoadedObjecthknpConvexPolytopeShape {
void hknpConvexPolytopeShape_ctor(void* object);

void finishLoadedObjecthknpConvexPolytopeShape(void* object)
{
    if (object != 0)
        hknpConvexPolytopeShape_ctor(object);
}
}   // namespace ns_finishLoadedObjecthknpConvexPolytopeShape

// @f4 0x141de3e00
namespace ns_cleanupLoadedObjecthknpConvexPolytopeShape {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpConvexPolytopeShape(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpConvexPolytopeShape

// @f4 0x141de3e10
namespace ns_getVtablehknpConvexPolytopeShape {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct hknpConvexPolytopeShape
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

    hknpConvexPolytopeShape(hkFinishLoadedObjectFlag f);
};

// src: PC_PDB_2019 0x141de3e10
void* getVtablehknpConvexPolytopeShape()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hknpConvexPolytopeShape u(flag);
    return u.m_vtable;
}
}   // namespace ns_getVtablehknpConvexPolytopeShape

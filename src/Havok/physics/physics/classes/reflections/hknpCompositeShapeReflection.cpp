// Functions of Havok/physics/physics/classes/reflections/hknpCompositeShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1417c2630
namespace ns_finishLoadedObjecthknpCompositeShape {
extern void* hknpCompositeShape_vftable;

struct CompositeShape
{
    void* vtable;
    uint64_t unk08;
    uint16_t flags;
};

void hknpShape_ctor(CompositeShape* shape);

void finishLoadedObjecthknpCompositeShape(CompositeShape* shape, int mode)
{
    if (shape == 0)
        return;
    hknpShape_ctor(shape);
    shape->vtable = &hknpCompositeShape_vftable;
    if (mode != 0)
        shape->flags |= 4;
}
}   // namespace ns_finishLoadedObjecthknpCompositeShape

// @f4 0x1417c2670
namespace ns_cleanupLoadedObjecthknpCompositeShape {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpCompositeShape(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpCompositeShape

// @f4 0x1417c2680
namespace ns_getVtablehknpCompositeShape {
// The finish-loaded flag is passed by value in the constructor call.
class hkFinishLoadedObjectFlag {
public:
    hkFinishLoadedObjectFlag() : m_finished(false) {}
    bool m_finished;
};

struct hknpShape {
    virtual void getType();
    hknpShape(hkFinishLoadedObjectFlag);

    uint64_t shapeInfo;
    uint64_t boundsInfo;
    uint64_t massInfo;
    uint64_t materialInfo;
    uint64_t collisionInfo;
    uint64_t surfaceInfo;
    uint64_t transformInfo;
    uint64_t indexInfo;
    uint64_t buildInfo;
    uint64_t debugInfo;
};

struct hknpCompositeShape : hknpShape {
    hknpCompositeShape(hkFinishLoadedObjectFlag flag) : hknpShape(flag) {}
    void getType() override;
};

const void* getVtablehknpCompositeShape()  // src: PC_PDB_2019 0x1417c2680
{
    hknpCompositeShape u((hkFinishLoadedObjectFlag()));
    return *(const void* const*)&u;
}
}   // namespace ns_getVtablehknpCompositeShape

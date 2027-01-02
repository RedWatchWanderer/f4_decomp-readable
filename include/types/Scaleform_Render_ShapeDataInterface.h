// Scaleform::Render::ShapeDataInterface: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "types/Scaleform_RefCountBase_Scaleform_Render_ShapeDataInterface_71.h"
#include "enums/Scaleform_Render_ShapePathType.h"
#include "enums/Scaleform_Render.h"

namespace Scaleform { namespace Render { struct FillStyleType; struct ShapePosInfo; struct StrokeStyleType; }}

namespace Scaleform {
namespace Render {
class ShapeDataInterface : public Scaleform::RefCountBase<Scaleform::Render::ShapeDataInterface,71>
{
public:
    // virtual functions of this class in vftable order
    virtual ~ShapeDataInterface();
    virtual bool IsEmpty() const;
    virtual unsigned int GetFillStyleCount() const = 0;
    virtual unsigned int GetStrokeStyleCount() const = 0;
    virtual void GetFillStyle(unsigned int, Scaleform::Render::FillStyleType *) const = 0;
    virtual void GetStrokeStyle(unsigned int, Scaleform::Render::StrokeStyleType *) const = 0;
    virtual unsigned int GetStartingPos() const = 0;
    virtual void Rewind() const;
    virtual Scaleform::Render::ShapePathType ReadPathInfo(Scaleform::Render::ShapePosInfo *, float *, unsigned int *) const = 0;
    virtual Scaleform::Render::PathEdgeType ReadEdge(Scaleform::Render::ShapePosInfo *, float *) const = 0;
    virtual void SkipPathData(Scaleform::Render::ShapePosInfo *) const;
    unsigned int CountPathEdges(Scaleform::Render::ShapePosInfo *) const;
};   // size 0x10
}
}

static_assert(sizeof(Scaleform::Render::ShapeDataInterface) == 0x10, "sizeof(Scaleform::Render::ShapeDataInterface)");

// Scaleform::Render::ShapeDataInterface: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace Scaleform { namespace Render { struct FillStyleType; struct ShapePosInfo; struct StrokeStyleType; }}

namespace Scaleform { namespace Render {
class ShapeDataInterface
{
public:
    virtual ~ShapeDataInterface();
    virtual bool IsEmpty() const;
    virtual unsigned int GetFillStyleCount() const;
    virtual unsigned int GetStrokeStyleCount() const;
    virtual void GetFillStyle(unsigned int, Scaleform::Render::FillStyleType *) const;
    virtual void GetStrokeStyle(unsigned int, Scaleform::Render::StrokeStyleType *) const;
    virtual unsigned int GetStartingPos() const;
    virtual void Rewind() const;
    virtual int ReadPathInfo(Scaleform::Render::ShapePosInfo *, float *, unsigned int *) const;
    virtual int ReadEdge(Scaleform::Render::ShapePosInfo *, float *) const;
    virtual void SkipPathData(Scaleform::Render::ShapePosInfo *) const;
};
}}   // namespace Scaleform::Render

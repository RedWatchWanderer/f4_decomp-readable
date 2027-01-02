// Scaleform::GFx::ConstShapeWithStyles: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "types/Scaleform_GFx_ShapeDataBase.h"
#include "enums/Scaleform_GFx.h"
#include "types/Scaleform_Render_Rect_float.h"

namespace Scaleform { namespace Render { template<class T0> class Rect; } }
namespace Scaleform { namespace GFx { class LoadProcess; class ResourceBinding; class ShapeDataBase; }}
namespace Scaleform { namespace Render { struct FillStyleType; struct StrokeStyleType; }}

namespace Scaleform {
namespace GFx {
class ConstShapeWithStyles : public Scaleform::GFx::ShapeDataBase
{
public:
    // virtual functions of this class in vftable order
    virtual ~ConstShapeWithStyles();
    virtual unsigned int GetFillStyleCount() const;
    virtual unsigned int GetStrokeStyleCount() const;
    virtual void GetFillStyle(unsigned int, Scaleform::Render::FillStyleType *) const;
    virtual void GetStrokeStyle(unsigned int, Scaleform::Render::StrokeStyleType *) const;
    virtual Scaleform::Render::Rect<float> GetBoundsLocal() const;
    virtual void SetBoundsLocal(const Scaleform::Render::Rect<float> &);
    virtual Scaleform::Render::Rect<float> GetRectBoundsLocal() const;
    virtual void SetRectBoundsLocal(const Scaleform::Render::Rect<float> &);
    virtual bool Read(Scaleform::GFx::LoadProcess *, Scaleform::GFx::TagType, unsigned int, bool);
    virtual Scaleform::GFx::ShapeDataBase * Clone() const;
    virtual void BindResourcesInStyles(const Scaleform::GFx::ResourceBinding &);
    ConstShapeWithStyles(const Scaleform::GFx::ConstShapeWithStyles &);
    ConstShapeWithStyles(Scaleform::GFx::ShapeDataBase::EmptyShape);
    ConstShapeWithStyles();
    void SetStyles(unsigned int, const Scaleform::Render::FillStyleType *, unsigned int, const Scaleform::Render::StrokeStyleType *);
    unsigned char * Styles;   // 0x20
    unsigned int FillStylesNum;   // 0x28
    unsigned int StrokeStylesNum;   // 0x2c
    Scaleform::Render::Rect<float> Bound;   // 0x30
    Scaleform::Render::Rect<float> RectBound;   // 0x40
};   // size 0x50
}
}

static_assert(sizeof(Scaleform::GFx::ConstShapeWithStyles) == 0x50, "sizeof(Scaleform::GFx::ConstShapeWithStyles)");
static_assert(offsetof(Scaleform::GFx::ConstShapeWithStyles, Styles) == 0x20, "offsetof(Scaleform::GFx::ConstShapeWithStyles, Styles)");
static_assert(offsetof(Scaleform::GFx::ConstShapeWithStyles, FillStylesNum) == 0x28, "offsetof(Scaleform::GFx::ConstShapeWithStyles, FillStylesNum)");
static_assert(offsetof(Scaleform::GFx::ConstShapeWithStyles, StrokeStylesNum) == 0x2c, "offsetof(Scaleform::GFx::ConstShapeWithStyles, StrokeStylesNum)");
static_assert(offsetof(Scaleform::GFx::ConstShapeWithStyles, Bound) == 0x30, "offsetof(Scaleform::GFx::ConstShapeWithStyles, Bound)");
static_assert(offsetof(Scaleform::GFx::ConstShapeWithStyles, RectBound) == 0x40, "offsetof(Scaleform::GFx::ConstShapeWithStyles, RectBound)");

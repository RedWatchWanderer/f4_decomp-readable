// Scaleform::GFx::ShapeDataBase: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "types/Scaleform_Render_ShapeDataInterface.h"
#include "enums/Scaleform_Render_ShapePathType.h"
#include "enums/Scaleform_Render.h"
#include "enums/Scaleform_GFx.h"

namespace Scaleform { namespace Render { template<class T0> class Point; } }
namespace Scaleform { namespace Render { template<class T0> class Rect; } }
namespace Scaleform { template<class T0, int V1, class T2> class Array; }
namespace Scaleform { struct ArrayDefaultPolicy; }
namespace Scaleform { namespace GFx { class DisplayObjectBase; class LoadProcess; class PathAllocator; class ResourceBinding; class ShapeBaseCharacterDef; }}
namespace Scaleform { namespace Render { struct FillStyleType; class ShapeMeshProvider; struct ShapePosInfo; struct StrokeStyleType; }}

namespace Scaleform {
namespace GFx {
class ShapeDataBase : public Scaleform::Render::ShapeDataInterface
{
public:
    enum EmptyShape
    {
        Empty_Shape = 0,
    };
    // virtual functions of this class in vftable order
    virtual ~ShapeDataBase();
    virtual unsigned int GetStartingPos() const;
    virtual Scaleform::Render::ShapePathType ReadPathInfo(Scaleform::Render::ShapePosInfo *, float *, unsigned int *) const;
    virtual Scaleform::Render::PathEdgeType ReadEdge(Scaleform::Render::ShapePosInfo *, float *) const;
    virtual Scaleform::Render::Rect<float> GetBoundsLocal() const;
    virtual void SetBoundsLocal(const Scaleform::Render::Rect<float> &);
    virtual Scaleform::Render::Rect<float> GetRectBoundsLocal() const;
    virtual void SetRectBoundsLocal(const Scaleform::Render::Rect<float> &);
    virtual bool Read(Scaleform::GFx::LoadProcess *, Scaleform::GFx::TagType, unsigned int, bool) = 0;
    virtual Scaleform::GFx::ShapeDataBase * Clone() const = 0;
    virtual void BindResourcesInStyles(const Scaleform::GFx::ResourceBinding &);
    ShapeDataBase(Scaleform::GFx::ShapeDataBase::EmptyShape);
    ShapeDataBase(const Scaleform::GFx::ShapeDataBase &);
    ShapeDataBase();
    void ComputeBound(Scaleform::Render::Rect<float> *) const;
    bool DefPointTestLocal(Scaleform::Render::ShapeMeshProvider *, const Scaleform::Render::Point<float> &, bool, const Scaleform::GFx::DisplayObjectBase *) const;
    unsigned long ComputeGeometryHash() const;
    bool IsEqualGeometry(const Scaleform::GFx::ShapeBaseCharacterDef &) const;
    const unsigned char * GetNativePathData() const;
    void Read(Scaleform::GFx::LoadProcess *, Scaleform::GFx::TagType, unsigned int, bool, Scaleform::Array<Scaleform::Render::FillStyleType,259,Scaleform::ArrayDefaultPolicy> *, Scaleform::Array<Scaleform::Render::StrokeStyleType,259,Scaleform::ArrayDefaultPolicy> *, Scaleform::GFx::PathAllocator *);
    void SetValidBoundsFlag(bool);
    bool HasValidBounds() const;
    unsigned char GetFlags() const;
    void SetNeedsResolving();
    const unsigned char * Paths;   // 0x10
    unsigned char Flags;   // 0x18
};   // size 0x20
}
}

static_assert(sizeof(Scaleform::GFx::ShapeDataBase) == 0x20, "sizeof(Scaleform::GFx::ShapeDataBase)");
static_assert(offsetof(Scaleform::GFx::ShapeDataBase, Paths) == 0x10, "offsetof(Scaleform::GFx::ShapeDataBase, Paths)");
static_assert(offsetof(Scaleform::GFx::ShapeDataBase, Flags) == 0x18, "offsetof(Scaleform::GFx::ShapeDataBase, Flags)");

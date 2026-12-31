// Scaleform::GFx::ShapeDataBase: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/Scaleform_Render_ShapeDataInterface.h"

namespace Scaleform { namespace GFx { class LoadProcess; class ResourceBinding; }}

namespace Scaleform { namespace GFx {
class ShapeDataBase : public Scaleform::Render::ShapeDataInterface
{
public:
    virtual ~ShapeDataBase();
    virtual void *GetBoundsLocal(void *) const;   // returns Scaleform::Render::Rect<float>
    virtual void SetBoundsLocal(void *);   // const Scaleform::Render::Rect<float> &
    virtual void *GetRectBoundsLocal(void *) const;   // returns Scaleform::Render::Rect<float>
    virtual void SetRectBoundsLocal(void *);   // const Scaleform::Render::Rect<float> &
    virtual bool Read(Scaleform::GFx::LoadProcess *, int, unsigned int, bool);
    virtual Scaleform::GFx::ShapeDataBase *Clone() const;
    virtual void BindResourcesInStyles(const Scaleform::GFx::ResourceBinding &);
};
}}   // namespace Scaleform::GFx

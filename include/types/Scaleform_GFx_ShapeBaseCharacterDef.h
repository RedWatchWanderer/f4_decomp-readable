// Scaleform::GFx::ShapeBaseCharacterDef: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/Scaleform_GFx_CharacterDef.h"

namespace Scaleform { namespace GFx { class ResourceBinding; }}
namespace Scaleform { namespace Render { class ShapeDataInterface; }}

namespace Scaleform { namespace GFx {
class ShapeBaseCharacterDef : public Scaleform::GFx::CharacterDef
{
public:
    virtual ~ShapeBaseCharacterDef();
    virtual unsigned long ComputeGeometryHash() const;
    virtual bool IsEqualGeometry(const Scaleform::GFx::ShapeBaseCharacterDef &) const;
    virtual Scaleform::Render::ShapeDataInterface *GetShape();
    virtual void *BindResourcesInStyles(void *, const Scaleform::GFx::ResourceBinding &) const;   // returns Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>
    virtual bool NeedsResolving() const;
};
}}   // namespace Scaleform::GFx

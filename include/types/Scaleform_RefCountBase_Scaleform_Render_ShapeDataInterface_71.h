// Scaleform::RefCountBase<Scaleform::Render::ShapeDataInterface,71>: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "types/Scaleform_RefCountBaseStatImpl_Scaleform_RefCountImpl_71.h"
#include "types/Scaleform_RefCountImpl.h"

namespace Scaleform { namespace Render { class ShapeDataInterface; }}

namespace Scaleform {
// An instance as the record shows it; the template itself has no header yet.
template<class T0, int V1> class RefCountBase;
template<>
class RefCountBase<Scaleform::Render::ShapeDataInterface,71> : public Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl,71>
{
public:
    // virtual functions of this class in vftable order
    virtual ~RefCountBase();
    RefCountBase();
};   // size 0x10
}

typedef Scaleform::RefCountBase<Scaleform::Render::ShapeDataInterface,71> inst_Scaleform_RefCountBase_Scaleform_Render_ShapeDataInterface_71;
static_assert(sizeof(inst_Scaleform_RefCountBase_Scaleform_Render_ShapeDataInterface_71) == 0x10, "sizeof(inst_Scaleform_RefCountBase_Scaleform_Render_ShapeDataInterface_71)");

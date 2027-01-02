// Scaleform::Render::FillStyleType: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "types/Scaleform_Ptr_Scaleform_Render_ComplexFill.h"

namespace Scaleform { namespace Render { struct ComplexFill; }}

namespace Scaleform {
namespace Render {
struct FillStyleType
{
public:
    unsigned long Color;   // 0x0
    Scaleform::Ptr<Scaleform::Render::ComplexFill> pFill;   // 0x8
};   // size 0x10
}
}

static_assert(sizeof(Scaleform::Render::FillStyleType) == 0x10, "sizeof(Scaleform::Render::FillStyleType)");
static_assert(offsetof(Scaleform::Render::FillStyleType, Color) == 0x0, "offsetof(Scaleform::Render::FillStyleType, Color)");
static_assert(offsetof(Scaleform::Render::FillStyleType, pFill) == 0x8, "offsetof(Scaleform::Render::FillStyleType, pFill)");

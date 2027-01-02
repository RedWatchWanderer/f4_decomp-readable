// Scaleform::Render::StrokeStyleType: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "types/Scaleform_Ptr_Scaleform_Render_ComplexFill.h"
#include "types/Scaleform_Ptr_Scaleform_Render_DashArray.h"

namespace Scaleform { namespace Render { struct ComplexFill; struct DashArray; }}

namespace Scaleform {
namespace Render {
struct StrokeStyleType
{
public:
    float Width;   // 0x0
    float Units;   // 0x4
    unsigned int Flags;   // 0x8
    float Miter;   // 0xc
    unsigned long Color;   // 0x10
    Scaleform::Ptr<Scaleform::Render::ComplexFill> pFill;   // 0x18
    Scaleform::Ptr<Scaleform::Render::DashArray> pDashes;   // 0x20
};   // size 0x28
}
}

static_assert(sizeof(Scaleform::Render::StrokeStyleType) == 0x28, "sizeof(Scaleform::Render::StrokeStyleType)");
static_assert(offsetof(Scaleform::Render::StrokeStyleType, Width) == 0x0, "offsetof(Scaleform::Render::StrokeStyleType, Width)");
static_assert(offsetof(Scaleform::Render::StrokeStyleType, Units) == 0x4, "offsetof(Scaleform::Render::StrokeStyleType, Units)");
static_assert(offsetof(Scaleform::Render::StrokeStyleType, Flags) == 0x8, "offsetof(Scaleform::Render::StrokeStyleType, Flags)");
static_assert(offsetof(Scaleform::Render::StrokeStyleType, Miter) == 0xc, "offsetof(Scaleform::Render::StrokeStyleType, Miter)");
static_assert(offsetof(Scaleform::Render::StrokeStyleType, Color) == 0x10, "offsetof(Scaleform::Render::StrokeStyleType, Color)");
static_assert(offsetof(Scaleform::Render::StrokeStyleType, pFill) == 0x18, "offsetof(Scaleform::Render::StrokeStyleType, pFill)");
static_assert(offsetof(Scaleform::Render::StrokeStyleType, pDashes) == 0x20, "offsetof(Scaleform::Render::StrokeStyleType, pDashes)");

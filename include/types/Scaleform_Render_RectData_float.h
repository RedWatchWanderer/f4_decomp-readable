// Scaleform::Render::RectData<float>: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"



namespace Scaleform {
namespace Render {
// An instance as the record shows it; the template itself has no header yet.
template<class T0> class RectData;
template<>
class RectData<float>
{
public:
    float x1;   // 0x0
    float y1;   // 0x4
    float x2;   // 0x8
    float y2;   // 0xc
};   // size 0x10
}
}

typedef Scaleform::Render::RectData<float> inst_Scaleform_Render_RectData_float;
static_assert(sizeof(inst_Scaleform_Render_RectData_float) == 0x10, "sizeof(inst_Scaleform_Render_RectData_float)");
static_assert(offsetof(inst_Scaleform_Render_RectData_float, x1) == 0x0, "offsetof(inst_Scaleform_Render_RectData_float, x1)");
static_assert(offsetof(inst_Scaleform_Render_RectData_float, y1) == 0x4, "offsetof(inst_Scaleform_Render_RectData_float, y1)");
static_assert(offsetof(inst_Scaleform_Render_RectData_float, x2) == 0x8, "offsetof(inst_Scaleform_Render_RectData_float, x2)");
static_assert(offsetof(inst_Scaleform_Render_RectData_float, y2) == 0xc, "offsetof(inst_Scaleform_Render_RectData_float, y2)");

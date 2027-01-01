// Scaleform::ArrayDataDH<Scaleform::Render::TextMeshLayer,Scaleform::AllocatorDH<Scaleform::Render::TextMeshLayer,2>,Scaleform::ArrayDefaultPolicy>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct Render_TextMeshLayer;

struct ArrayDataDH_TextMeshLayer
{
    Render_TextMeshLayer* Data;   // 0x00
    unsigned __int64 Size;   // 0x08
    char pad10[0x10];
};   // 0x20
}

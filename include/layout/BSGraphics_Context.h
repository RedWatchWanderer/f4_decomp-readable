// BSGraphics::Context: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSGraphics_RendererShadowState.h"

namespace layout {
struct BSGraphics_Context
{
    char pad00[0x1b70];
    BSGraphics_RendererShadowState ShadowState;   // 0x1b70
    char pad2480[0xb70];
};   // 0x2ff0
}

// Scaleform::GFx::MovieImpl::FontDesc: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/Ptr_FontResource.h"
#include "layout/Ptr_MovieDef.h"

namespace layout {
struct MovieImpl_FontDesc
{
    Ptr_MovieDef pMovieDef;   // 0x00
    Ptr_FontResource pFont;   // 0x08
};   // 0x10
}

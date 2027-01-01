// Scaleform::GFx::ASMovieRootBase: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct MovieImpl;

struct ASMovieRootBase
{
    char pad00[0x10];
    MovieImpl* pMovieImpl;   // 0x10
    char pad18[0x10];
};   // 0x28
}

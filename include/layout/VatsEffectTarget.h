// VatsEffectTarget: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSGraphics_OcclusionQuery;

struct VatsEffectTarget
{
    char pad00[0x88];
    BSGraphics_OcclusionQuery* OcclusionQueries[2];   // 0x88
    char pad98[0x8];
    bool bPartiallyLit;   // 0xa0
    char pada1[0x7];
};   // 0xa8
}

// BSPathSmootherPOVNode: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

struct BSPathSmootherPOV;

namespace layout {
struct BSPathSmootherPOVNode
{
    const ::BSPathSmootherPOV* rPOV;   // 0x00
    char pad08[0x8];
};   // 0x10
}

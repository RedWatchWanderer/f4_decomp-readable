// NiTPrimitiveArray<ImageSpaceEffect *>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

class ImageSpaceEffect;

namespace layout {
struct NiTPrimitiveArray_ImageSpaceEffect
{
    char pad00[0x8];
    ::ImageSpaceEffect** m_pBase;   // 0x08
    char pad10[0x8];
};   // 0x18
}

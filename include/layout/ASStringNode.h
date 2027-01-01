// Scaleform::GFx::ASStringNode: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct ASStringNode
{
    const char* pData;   // 0x00
    char pad08[0x10];
    unsigned long RefCount;   // 0x18
    unsigned long HashFlags;   // 0x1c
    unsigned int Size;   // 0x20
    char pad24[0x4];
};   // 0x28
}

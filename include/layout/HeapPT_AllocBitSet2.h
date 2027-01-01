// Scaleform::HeapPT::AllocBitSet2: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/HeapPT_FreeBin.h"

namespace layout {
struct HeapPT_AllocBitSet2
{
    unsigned __int64 MinAlignShift;   // 0x00
    char pad08[0x8];
    HeapPT_FreeBin Bin;   // 0x10
};   // 0x630
}

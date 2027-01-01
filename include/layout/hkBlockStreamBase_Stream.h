// hkBlockStreamBase::Stream: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/hkBool.h"
#include "layout/hkInplaceArrayAligned16_Block.h"

namespace layout {
struct hkBlockStreamBase_Stream
{
    char pad00[0x8];
    int m_numTotalElements;   // 0x08
    char pad0c[0xc];
    hkBool m_partiallyFreed;   // 0x18
    char pad19[0x7];
    hkInplaceArrayAligned16_Block m_blocks;   // 0x20
};   // 0x100
}

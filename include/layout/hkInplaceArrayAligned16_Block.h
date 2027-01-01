// hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct hkBlockStreamBase_Block;

struct hkInplaceArrayAligned16_Block
{
    hkBlockStreamBase_Block** m_data;   // 0x00
    int m_size;   // 0x08
    char pad0c[0xd4];
};   // 0xe0
}

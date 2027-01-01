// hkFreeList::Block: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct hkFreeList_Block
{
    hkFreeList_Block* m_next;   // 0x00
    char pad08[0x10];
    unsigned __int64 m_numElements;   // 0x18
};   // 0x20
}

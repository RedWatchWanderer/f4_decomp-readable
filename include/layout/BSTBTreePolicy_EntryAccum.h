// BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BSTObjectArenaScrapAlloc,128,0>::EntryAccum: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSTBTreePolicy_EntryAccum
{
    char pad00[0x8];
    void* pNode;   // 0x08
};   // 0x10
}

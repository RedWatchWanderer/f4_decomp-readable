// BSTBTreePolicy<BGSCharacterMorph::Group const *,BGSCharacterMorph::Group const *,BSTScrapSet<BGSCharacterMorph::Group const *>::Entry,BSTObjectArenaScrapAlloc,128,0>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSTBTreePolicy_Group
{
    char pad00[0x8];
    unsigned int uiActiveEntry;   // 0x08
    unsigned int uiAllocatedSize;   // 0x0c
    void* pRoot;   // 0x10
    void* pAvailNodes;   // 0x18
};   // 0x20
}

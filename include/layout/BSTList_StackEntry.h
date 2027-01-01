// BSTList<PipboyInventoryData::StackEntry *,BSTListHeapAllocator>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSTListNode_StackEntry;

struct BSTList_StackEntry
{
    BSTListNode_StackEntry* pList;   // 0x00
};   // 0x8
}

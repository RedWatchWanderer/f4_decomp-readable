// BSTArray<BSPathingNode,BSScrapArrayAllocator>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

class ScrapHeap;

namespace layout {
struct BSTArray_BSPathingNode_BSScrapArrayAllocator
{
    ::ScrapHeap* pScrapHeap;   // 0x00
    void* pBuffer;   // 0x08
    unsigned int uiAllocSize;   // 0x10
    char pad14[0x4];
    unsigned int iSize;   // 0x18
    char pad1c[0x4];
};   // 0x20
}

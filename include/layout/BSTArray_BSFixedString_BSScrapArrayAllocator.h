// BSTArray<BSFixedString,BSScrapArrayAllocator>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSTArray_BSFixedString_BSScrapArrayAllocator
{
    char pad00[0x8];
    void* pBuffer;   // 0x08
    unsigned int uiAllocSize;   // 0x10
    char pad14[0x4];
    unsigned int iSize;   // 0x18
    char pad1c[0x4];
};   // 0x20
}

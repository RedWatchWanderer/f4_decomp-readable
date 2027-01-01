// BSTArray<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> *,BSTArrayHeapAllocator>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSTArray_BSTArray_Entry
{
    void* pBuffer;   // 0x00
    char pad08[0x8];
    unsigned int iSize;   // 0x10
    char pad14[0x4];
};   // 0x18
}

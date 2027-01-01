// BSTBTreePolicy<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTScrapSet<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> >::Entry,BSTObjectArenaScrapAlloc,128,0>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSTBTreePolicy_Object
{
    char pad00[0x8];
    unsigned int uiActiveEntry;   // 0x08
    unsigned int uiAllocatedSize;   // 0x0c
    void* pRoot;   // 0x10
    void* pAvailNodes;   // 0x18
};   // 0x20
}

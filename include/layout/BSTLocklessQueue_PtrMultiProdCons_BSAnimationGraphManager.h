// BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,128,0>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSTLocklessQueue_PtrMultiProdCons_BSAnimationGraphManager
{
    char pad00[0x400];
    unsigned int uiQueueStart;   // 0x400
    char pad404[0x7c];
    unsigned int uiQueueFetched;   // 0x480
    char pad484[0x7c];
    unsigned int uiQueueEnd;   // 0x500
    char pad504[0x7c];
    unsigned int uiQueueAlloced;   // 0x580
    char pad584[0x7c];
};   // 0x600
}

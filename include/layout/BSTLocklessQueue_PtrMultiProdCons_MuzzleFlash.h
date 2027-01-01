// BSTLocklessQueue::PtrMultiProdCons<MuzzleFlash const *,64,0>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash
{
    char pad00[0x200];
    unsigned int uiQueueStart;   // 0x200
    char pad204[0xfc];
    unsigned int uiQueueEnd;   // 0x300
    char pad304[0xfc];
};   // 0x400
}

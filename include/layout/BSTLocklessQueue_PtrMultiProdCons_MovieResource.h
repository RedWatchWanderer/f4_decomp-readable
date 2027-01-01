// BSTLocklessQueue::PtrMultiProdCons<MovieResource,8,0>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSTLocklessQueue_PtrMultiProdCons_MovieResource
{
    char pad00[0x80];
    unsigned int uiQueueStart;   // 0x80
    char pad84[0xfc];
    unsigned int uiQueueEnd;   // 0x180
    char pad184[0xfc];
};   // 0x280
}

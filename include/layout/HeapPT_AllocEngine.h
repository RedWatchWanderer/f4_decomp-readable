// Scaleform::HeapPT::AllocEngine: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/HeapPT_AllocBitSet2.h"
#include "layout/List_HeapSegment.h"

namespace layout {
struct HeapPT_AllocEngine
{
    char pad00[0x20];
    unsigned __int64 MinAlignMask;   // 0x20
    HeapPT_AllocBitSet2 Allocator;   // 0x28
    List_HeapSegment SegmentList;   // 0x658
    char pad668[0x90];
    unsigned __int64 Granularity;   // 0x6f8
    char pad700[0x28];
    unsigned __int64 SysDirectSpace;   // 0x728
    char pad730[0x10];
    unsigned __int64 Limit;   // 0x740
    void* pLimHandler;   // 0x748
};   // 0x750
}

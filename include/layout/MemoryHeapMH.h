// Scaleform::MemoryHeapMH: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/Lock.h"

namespace layout {
struct HeapMH_AllocEngineMH;

struct MemoryHeapMH
{
    char pad00[0x98];
    Lock HeapLock;   // 0x98
    char padc0[0x8];
    HeapMH_AllocEngineMH* pEngine;   // 0xc8
    char padd0[0x8];
};   // 0xd8
}

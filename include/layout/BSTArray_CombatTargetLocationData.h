// BSTArray<CombatTargetLocationData,BSTArrayHeapAllocator>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSTArray_CombatTargetLocationData
{
    void* pBuffer;   // 0x00
    char pad08[0x10];
};   // 0x18
}

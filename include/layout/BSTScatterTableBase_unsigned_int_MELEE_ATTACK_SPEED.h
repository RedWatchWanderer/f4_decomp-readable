// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,enum MELEE_ATTACK_SPEED,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,enum MELEE_ATTACK_SPEED,BSTScatterTableDefaultKVStorage> >,8> >: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSTScatterTableEntry_unsigned_int_MELEE_ATTACK_SPEED;

struct BSTScatterTableBase_unsigned_int_MELEE_ATTACK_SPEED
{
    char pad00[0x4];
    unsigned int uiSize;   // 0x04
    unsigned int uiFree;   // 0x08
    unsigned int uiLastFree;   // 0x0c
    BSTScatterTableEntry_unsigned_int_MELEE_ATTACK_SPEED* pTerminator;   // 0x10
    char pad18[0x8];
    BSTScatterTableEntry_unsigned_int_MELEE_ATTACK_SPEED* pTable;   // 0x20
};   // 0x28
}

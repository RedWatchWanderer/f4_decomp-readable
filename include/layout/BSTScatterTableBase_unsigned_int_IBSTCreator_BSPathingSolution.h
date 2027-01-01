// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingSolution> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned int,IBSTCreator<BSPathingSolution> const *,64,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int,IBSTCreator<BSPathingSolution> const *,BSTScatterTableDefaultKVStorage> >,64> >: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingSolution;

struct BSTScatterTableBase_unsigned_int_IBSTCreator_BSPathingSolution
{
    char pad00[0x4];
    unsigned int uiSize;   // 0x04
    unsigned int uiFree;   // 0x08
    unsigned int uiLastFree;   // 0x0c
    BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingSolution* pTerminator;   // 0x10
    char pad18[0x600];
    BSTScatterTableEntry_unsigned_int_IBSTCreator_BSPathingSolution* pTable;   // 0x618
};   // 0x620
}

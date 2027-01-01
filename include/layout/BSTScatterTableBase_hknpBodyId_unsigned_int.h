// BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,unsigned int,BSTScatterTableDefaultKVStorage> >,8> >: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSTScatterTableEntry_hknpBodyId;

struct BSTScatterTableBase_hknpBodyId_unsigned_int
{
    char pad00[0x4];
    unsigned int uiSize;   // 0x04
    unsigned int uiFree;   // 0x08
    unsigned int uiLastFree;   // 0x0c
    BSTScatterTableEntry_hknpBodyId* pTerminator;   // 0x10
    char pad18[0x8];
    BSTScatterTableEntry_hknpBodyId* pTable;   // 0x20
};   // 0x28
}

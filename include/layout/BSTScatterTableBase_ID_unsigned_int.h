// BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID,unsigned int,BSTScatterTableDefaultKVStorage,AppResourceCaching::Internal::HPol<BSResource::ID>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID,unsigned int,BSTScatterTableDefaultKVStorage> >,8> >: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSTScatterTableEntry_ID;

struct BSTScatterTableBase_ID_unsigned_int
{
    char pad00[0x4];
    unsigned int uiSize;   // 0x04
    unsigned int uiFree;   // 0x08
    unsigned int uiLastFree;   // 0x0c
    char pad10[0x10];
    BSTScatterTableEntry_ID* pTable;   // 0x20
};   // 0x28
}

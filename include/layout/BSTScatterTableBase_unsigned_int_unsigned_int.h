// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage> >,8> >: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSTScatterTableEntry_unsigned_int_unsigned_int;

struct BSTScatterTableBase_unsigned_int_unsigned_int
{
    char pad00[0x4];
    unsigned int uiSize;   // 0x04
    char pad08[0x8];
    BSTScatterTableEntry_unsigned_int_unsigned_int* pTerminator;   // 0x10
    char pad18[0x8];
    BSTScatterTableEntry_unsigned_int_unsigned_int* pTable;   // 0x20
};   // 0x28
}

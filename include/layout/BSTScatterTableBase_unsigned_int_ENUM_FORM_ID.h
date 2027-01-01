// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,enum ENUM_FORM_ID,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,enum ENUM_FORM_ID,BSTScatterTableDefaultKVStorage> >,8> >: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSTScatterTableEntry_unsigned_int_ENUM_FORM_ID;

struct BSTScatterTableBase_unsigned_int_ENUM_FORM_ID
{
    char pad00[0x4];
    unsigned int uiSize;   // 0x04
    unsigned int uiFree;   // 0x08
    unsigned int uiLastFree;   // 0x0c
    BSTScatterTableEntry_unsigned_int_ENUM_FORM_ID* pTerminator;   // 0x10
    char pad18[0x8];
    BSTScatterTableEntry_unsigned_int_ENUM_FORM_ID* pTable;   // 0x20
};   // 0x28
}

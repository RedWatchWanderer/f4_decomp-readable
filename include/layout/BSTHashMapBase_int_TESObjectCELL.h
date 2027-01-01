// BSTHashMapBase<BSTHashMapTraits<int,TESObjectCELL *,BSTDefaultScatterTable<int,TESObjectCELL *> > >: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSTScatterTableEntry_int;

struct BSTHashMapBase_int_TESObjectCELL
{
    char pad00[0xc];
    unsigned int uiSize;   // 0x0c
    unsigned int uiFree;   // 0x10
    char pad14[0x14];
    BSTScatterTableEntry_int* pTable;   // 0x28
};   // 0x30
}

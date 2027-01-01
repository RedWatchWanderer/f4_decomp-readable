// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage> >,8> >: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSTScatterTableEntry_unsigned_int_BSPointerHandle_TESObjectREFR;

struct BSTScatterTableBase_unsigned_int_BSPointerHandle_TESObjectREFR
{
    char pad00[0x4];
    unsigned int uiSize;   // 0x04
    unsigned int uiFree;   // 0x08
    unsigned int uiLastFree;   // 0x0c
    BSTScatterTableEntry_unsigned_int_BSPointerHandle_TESObjectREFR* pTerminator;   // 0x10
    char pad18[0x8];
    BSTScatterTableEntry_unsigned_int_BSPointerHandle_TESObjectREFR* pTable;   // 0x20
};   // 0x28
}

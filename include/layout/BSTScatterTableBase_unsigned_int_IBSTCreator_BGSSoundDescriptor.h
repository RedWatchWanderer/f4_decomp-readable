// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BGSSoundDescriptor> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned int,IBSTCreator<BGSSoundDescriptor> const *,8,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int,IBSTCreator<BGSSoundDescriptor> const *,BSTScatterTableDefaultKVStorage> >,8> >: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSTScatterTableEntry_unsigned_int_IBSTCreator_BGSSoundDescriptor;

struct BSTScatterTableBase_unsigned_int_IBSTCreator_BGSSoundDescriptor
{
    char pad00[0x4];
    unsigned int uiSize;   // 0x04
    unsigned int uiFree;   // 0x08
    unsigned int uiLastFree;   // 0x0c
    BSTScatterTableEntry_unsigned_int_IBSTCreator_BGSSoundDescriptor* pTerminator;   // 0x10
    char pad18[0xc0];
    BSTScatterTableEntry_unsigned_int_IBSTCreator_BGSSoundDescriptor* pTable;   // 0xd8
};   // 0xe0
}

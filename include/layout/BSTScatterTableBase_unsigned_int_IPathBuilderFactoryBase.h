// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IPathBuilderFactoryBase const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned int,IPathBuilderFactoryBase const *,48,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int,IPathBuilderFactoryBase const *,BSTScatterTableDefaultKVStorage> >,64> >: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSTScatterTableEntry_unsigned_int_IPathBuilderFactoryBase;

struct BSTScatterTableBase_unsigned_int_IPathBuilderFactoryBase
{
    char pad00[0x4];
    unsigned int uiSize;   // 0x04
    unsigned int uiFree;   // 0x08
    unsigned int uiLastFree;   // 0x0c
    BSTScatterTableEntry_unsigned_int_IPathBuilderFactoryBase* pTerminator;   // 0x10
    char pad18[0x600];
    BSTScatterTableEntry_unsigned_int_IPathBuilderFactoryBase* pTable;   // 0x618
};   // 0x620
}

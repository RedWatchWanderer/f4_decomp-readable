// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned int,BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType> *,16,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int,BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType> *,BSTScatterTableDefaultKVStorage> >,16> >: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSTScatterTableEntry_unsigned_int_BSTFreeListElem_RawMessageHandlerWrapperType;

struct BSTScatterTableBase_unsigned_int_BSTFreeListElem_RawMessageHandlerWrapperType
{
    char pad00[0x4];
    unsigned int uiSize;   // 0x04
    unsigned int uiFree;   // 0x08
    unsigned int uiLastFree;   // 0x0c
    BSTScatterTableEntry_unsigned_int_BSTFreeListElem_RawMessageHandlerWrapperType* pTerminator;   // 0x10
    char pad18[0x180];
    BSTScatterTableEntry_unsigned_int_BSTFreeListElem_RawMessageHandlerWrapperType* pTable;   // 0x198
};   // 0x1a0
}

// BSTScatterTableBase<BSTScatterTableTraits<enum RefrInteraction::INTERACT_METHOD,IBSTCreator<RefrInteraction> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<enum RefrInteraction::INTERACT_METHOD>,BSTStaticHashMapBase<enum RefrInteraction::INTERACT_METHOD,IBSTCreator<RefrInteraction> const *,2,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<enum RefrInteraction::INTERACT_METHOD,IBSTCreator<RefrInteraction> const *,BSTScatterTableDefaultKVStorage> >,8> >: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSTScatterTableEntry_INTERACT_METHOD;

struct BSTScatterTableBase_INTERACT_METHOD_IBSTCreator_RefrInteraction
{
    char pad00[0x4];
    unsigned int uiSize;   // 0x04
    unsigned int uiFree;   // 0x08
    unsigned int uiLastFree;   // 0x0c
    BSTScatterTableEntry_INTERACT_METHOD* pTerminator;   // 0x10
    char pad18[0xc0];
    BSTScatterTableEntry_INTERACT_METHOD* pTable;   // 0xd8
};   // 0xe0
}

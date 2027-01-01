// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BSIAudioEffectParameters> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned int,IBSTCreator<BSIAudioEffectParameters> const *,3,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int,IBSTCreator<BSIAudioEffectParameters> const *,BSTScatterTableDefaultKVStorage> >,8> >: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSTScatterTableEntry_unsigned_int_IBSTCreator_BSIAudioEffectParameters;

struct BSTScatterTableBase_unsigned_int_IBSTCreator_BSIAudioEffectParameters
{
    char pad00[0x4];
    unsigned int uiSize;   // 0x04
    unsigned int uiFree;   // 0x08
    unsigned int uiLastFree;   // 0x0c
    char pad10[0xc8];
    BSTScatterTableEntry_unsigned_int_IBSTCreator_BSIAudioEffectParameters* pTable;   // 0xd8
};   // 0xe0
}

// BSTScatterTableBase<BSTScatterTableTraits<BSTTuple<TESQuest *,unsigned __int64>,BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSTTuple<TESQuest *,unsigned __int64> >,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTTuple<TESQuest *,unsigned __int64>,BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >,8> >: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSTScatterTableEntry_BSTTuple_TESQuest;

struct BSTScatterTableBase_BSTTuple_TESQuest_BSTArray_BGSInstancedQuestObjective
{
    char pad00[0x4];
    unsigned int uiSize;   // 0x04
    unsigned int uiFree;   // 0x08
    unsigned int uiLastFree;   // 0x0c
    char pad10[0x10];
    BSTScatterTableEntry_BSTTuple_TESQuest* pTable;   // 0x20
};   // 0x28
}

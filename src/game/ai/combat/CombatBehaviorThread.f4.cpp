// Functions of game/ai/combat/CombatBehaviorThread in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAYCTORS_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAYITERATORS_SPECIAL_MEMBERS
#define BSTARRAYTEMPLATES_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTSMALLARRAY_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "shared/BSTTuple.h"
#include "BSTSmallArrayHeapAllocator.h"
#include "BSTArrayFind.h"
#include "BSTArray.inl"

// @f4 0x1410c8970  bscore/BSTArray.inl:641
class CombatBehaviorTreeNode;
template unsigned int BSTArray<BSTTuple<CombatBehaviorTreeNode const*, unsigned int>, BSTSmallArrayHeapAllocator<256>>::Add<CombatBehaviorTreeNode const*, unsigned int>(const CombatBehaviorTreeNode*, unsigned int);

// @f4 0x1410c8a80  bscore/bstarrayalg.h:197
class CombatBehaviorThread;
template unsigned int Find<CombatBehaviorThread*, ArrayEqualFunctor<CombatBehaviorThread*, CombatBehaviorThread const*>, BSTSmallArrayHeapAllocator<32>, CombatBehaviorThread const*>(const BSTArray<CombatBehaviorThread*, BSTSmallArrayHeapAllocator<32>>&, const CombatBehaviorThread* const&, unsigned int, const ArrayEqualFunctor<CombatBehaviorThread*, CombatBehaviorThread const*>&);

// @f4 0x1410c8ae0  bscore/bstarrayalg.h:220
template unsigned int Find<CombatBehaviorThread*, BSTSmallArrayHeapAllocator<32>, CombatBehaviorThread const*>(const BSTArray<CombatBehaviorThread*, BSTSmallArrayHeapAllocator<32>>&, const CombatBehaviorThread* const&);

// @f4 0x1410c8c30  bscore/BSTArray.inl:43
template BSTArray<CombatBehaviorThread*, BSTSmallArrayHeapAllocator<32>>::BSTArray();

// @f4 0x1410c8c60  bscore/BSTArray.inl:43
template BSTArray<BSTTuple<CombatBehaviorTreeNode const*, unsigned int>, BSTSmallArrayHeapAllocator<256>>::BSTArray();

// @f4 0x1410c8ea0  bscore/BSTArray.inl:584
template unsigned int BSTArray<CombatBehaviorThread*, BSTSmallArrayHeapAllocator<32>>::Add(CombatBehaviorThread* const&);

// @f4 0x1410c8fa0  bscore/BSTArray.inl:731
template unsigned int BSTArray<CombatBehaviorThread*, BSTSmallArrayHeapAllocator<32>>::AddUninitialized();

// @f4 0x1410c8fe0  bscore/BSTArray.inl:731
template unsigned int BSTArray<BSTTuple<CombatBehaviorTreeNode const*, unsigned int>, BSTSmallArrayHeapAllocator<256>>::AddUninitialized();

// @f4 0x1410c9020  bscore/BSTArray.inl:1188
template void BSTArray<CombatBehaviorThread*, BSTSmallArrayHeapAllocator<32>>::Clear(bool);

// @f4 0x1410c9060  bscore/BSTArray.inl:1188
template void BSTArray<BSTTuple<CombatBehaviorTreeNode const*, unsigned int>, BSTSmallArrayHeapAllocator<256>>::Clear(bool);

// @f4 0x1410c9160  bscore/BSTArray.inl:1478
template void BSTArray<CombatBehaviorThread*, BSTSmallArrayHeapAllocator<32>>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x1410c9230  bscore/BSTArray.inl:1040
template void BSTArray<CombatBehaviorThread*, BSTSmallArrayHeapAllocator<32>>::Remove(unsigned int, unsigned int);

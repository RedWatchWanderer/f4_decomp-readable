// Functions of shared/animation/AnimationSystemUtils in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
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
#include "BSFixedString.h"
#include "BSTSmallArrayHeapAllocator.h"
#include "shared/SubgraphHandle.h"
#include "BSTArray.inl"

// @f4 0x1408051c0  bscore/BSTArray.inl:43
template BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<32>>::BSTArray();

// @f4 0x140806240  bscore/BSTArray.inl:731
template unsigned int BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<32>>::AddUninitialized();

// @f4 0x140806360  bscore/BSTArray.inl:1188
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<32>>::Clear(bool);

// @f4 0x140806710  bscore/BSTArray.inl:1452
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<32>>::DestructItems(unsigned int, unsigned int);

// @f4 0x140806d20  bscore/BSTArray.inl:1486
template bool BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16>>::InitialReserve(unsigned int);

// @f4 0x140807080  bscore/BSTArray.inl:1478
template void BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16>>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140807330  bscore/BSTArray.inl:1146
template void BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16>>::RemoveFast(unsigned int, unsigned int);

// Functions of game/ai/combat/CombatCoverMap in the original source (src: PDB 1.10.155).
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
#include "BSTSmallArrayHeapAllocator.h"
#include "BSTArray.inl"

// @f4 0x141006e80  bscore/BSTArray.inl:584
template unsigned int BSTArray<float, BSTSmallArrayHeapAllocator<128>>::Add(const float&);

// @f4 0x141006fc0  bscore/BSTArray.inl:731
template unsigned int BSTArray<float, BSTSmallArrayHeapAllocator<128>>::AddUninitialized();

// @f4 0x141007150  bscore/BSTArray.inl:1188
template void BSTArray<float, BSTSmallArrayHeapAllocator<128>>::Clear(bool);

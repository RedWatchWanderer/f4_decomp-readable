// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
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
#include "types/IDLE_REPLAY_DELAY.h"
#include "BSTArray.inl"

// @f4 0x140de0850  bscore/BSTArray.inl:43
class SpellItem;
template BSTArray<SpellItem*, BSTSmallArrayHeapAllocator<8>>::BSTArray();

// @f4 0x140de84b0  bscore/BSTArray.inl:602
template unsigned int BSTArray<float, BSTSmallArrayHeapAllocator<24>>::Add(float&&);

// @f4 0x140de89a0  bscore/BSTArray.inl:584
template unsigned int BSTArray<SpellItem*, BSTSmallArrayHeapAllocator<8>>::Add(SpellItem* const&);

// @f4 0x140de8b90  bscore/BSTArray.inl:731
template unsigned int BSTArray<float, BSTSmallArrayHeapAllocator<24>>::AddUninitialized();

// @f4 0x140de8ed0  bscore/BSTArray.inl:731
template unsigned int BSTArray<SpellItem*, BSTSmallArrayHeapAllocator<8>>::AddUninitialized();

// @f4 0x140de9230  bscore/BSTArray.inl:1188
template void BSTArray<float, BSTSmallArrayHeapAllocator<24>>::Clear(bool);

// @f4 0x140de94e0  bscore/BSTArray.inl:1188
template void BSTArray<SpellItem*, BSTSmallArrayHeapAllocator<8>>::Clear(bool);

// @f4 0x140de9730  bscore/BSTArray.inl:1188
template void BSTArray<IDLE_REPLAY_DELAY, BSTSmallArrayHeapAllocator<16>>::Clear(bool);

// @f4 0x140dea480  bscore/BSTArray.inl:1452
template void BSTArray<SpellItem*, BSTSmallArrayHeapAllocator<8>>::DestructItems(unsigned int, unsigned int);

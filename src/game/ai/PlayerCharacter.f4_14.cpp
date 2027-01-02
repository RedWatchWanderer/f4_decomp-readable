// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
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

// @f4 0x140ef27e0  bscore/BSTArray.inl:1040
class MagicItem;
template void BSTArray<MagicItem*, BSTSmallArrayHeapAllocator<32>>::Remove(unsigned int, unsigned int);

// @f4 0x140ef3eb0  bscore/BSTArray.inl:1146
template void BSTArray<MagicItem*, BSTSmallArrayHeapAllocator<32>>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140ef9f40  bscore/BSTArray.inl:276
template BSTArrayConstIterator<unsigned int> BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::begin() const;

// @f4 0x140efa550  bscore/BSTArray.inl:286
template BSTArrayIterator<MagicItem*> BSTArray<MagicItem*, BSTSmallArrayHeapAllocator<32>>::begin();

// @f4 0x140efa5e0  bscore/BSTArray.inl:297
template BSTArrayConstIterator<unsigned int> BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::end() const;

// @f4 0x140efaef0  bscore/BSTArray.inl:308
template BSTArrayIterator<MagicItem*> BSTArray<MagicItem*, BSTSmallArrayHeapAllocator<32>>::end();

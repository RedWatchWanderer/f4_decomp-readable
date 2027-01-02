// Functions of game/misc/Main in the original source (src: PDB 1.10.155).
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
#include "BSTArray.inl"

// @f4 0x140d4b6b0  bscore/BSTArray.inl:1188
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<256>>::Clear(bool);

// @f4 0x140d4b740  bscore/BSTArray.inl:1188
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<64>>::Clear(bool);

// @f4 0x140d4cd60  bscore/BSTArray.inl:1452
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<256>>::DestructItems(unsigned int, unsigned int);

// @f4 0x140d4cdb0  bscore/BSTArray.inl:1452
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<64>>::DestructItems(unsigned int, unsigned int);

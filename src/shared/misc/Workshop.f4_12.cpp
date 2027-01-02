// Functions of shared/misc/Workshop in the original source (src: PDB 1.10.155).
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

// @f4 0x14023e610  bscore/BSTArray.inl:584
template unsigned int BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::Add(const unsigned int&);

// @f4 0x14023f450  bscore/BSTArray.inl:731
template unsigned int BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::AddUninitialized();

// @f4 0x1402404b0  bscore/BSTArray.inl:1188
template void BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::Clear(bool);

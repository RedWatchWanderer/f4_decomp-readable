// Functions of bscore/BSTSmallArray in the original source (src: PDB 1.10.155).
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
#include "BSTArray_inst.h"
#include "BSTArray.inl"
#include "BSTArrayAllocatorFunctor.inl"

// @f4 0x141b12450  bscore/BSTArray.inl:43
template BSTArray<float, BSTSmallArrayHeapAllocator<12>>::BSTArray();

// @f4 0x141b125e0  bscore/BSTArray.inl:602
template unsigned int BSTArray<float, BSTSmallArrayHeapAllocator<12>>::Add(float&&);

// @f4 0x141b126f0  bscore/BSTArray.inl:731
template unsigned int BSTArray<float, BSTSmallArrayHeapAllocator<12>>::AddUninitialized();

// @f4 0x141b12730  bscore/BSTArray.h:838
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<12>>::Allocate(unsigned int, unsigned int) const;

// @f4 0x141b12740  bscore/BSTSmallArray.inl:36
template bool BSTSmallArrayHeapAllocator<12>::Allocate(unsigned int, unsigned int);

// @f4 0x141b12750  bscore/BSTArray.inl:1188
template void BSTArray<float, BSTSmallArrayHeapAllocator<12>>::Clear(bool);

// @f4 0x141b12790  bscore/BSTArray.h:847
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<12>>::Deallocate() const;

// @f4 0x141b127a0  bscore/BSTSmallArray.inl:59
template void BSTSmallArrayHeapAllocator<12>::Deallocate();

// @f4 0x141b127b0  bscore/BSTArray.inl:1452
template void BSTArray<float, BSTSmallArrayHeapAllocator<12>>::DestructItems(unsigned int, unsigned int);

// @f4 0x141b12860  bscore/BSTArray.inl:1024
template bool BSTArray<float, BSTSmallArrayHeapAllocator<12>>::InsertUninitialized(unsigned int);

// @f4 0x141b128b0  bscore/BSTArray.inl:1478
template void BSTArray<float, BSTSmallArrayHeapAllocator<12>>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x141b12980  bscore/BSTArray.inl:1040
template void BSTArray<float, BSTSmallArrayHeapAllocator<12>>::Remove(unsigned int, unsigned int);

// @f4 0x141b12a00  bscore/BSTArray.inl:1146
template void BSTArray<float, BSTSmallArrayHeapAllocator<12>>::RemoveFast(unsigned int, unsigned int);

// @f4 0x141b12a70  bscore/BSTArray.inl:451
template bool BSTArray<float, BSTSmallArrayHeapAllocator<12>>::SetAllocSize(unsigned int);

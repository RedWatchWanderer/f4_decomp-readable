// Functions of bspathfinding/BSPathingSearchRayCast in the original source (src: PDB 1.10.155).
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
#include "types/BSPathingNode.h"
#include "BSTSmallArrayHeapAllocator.h"
#include "BSTArray_inst.h"
#include "BSTArray.inl"
#include "BSTArrayAllocatorFunctor.inl"

// @f4 0x142557480  bscore/BSTArray.inl:43
template BSTArray<BSPathingNode, BSTSmallArrayHeapAllocator<576>>::BSTArray();

// @f4 0x142557750  bscore/BSTArray.inl:731
template unsigned int BSTArray<BSPathingNode, BSTSmallArrayHeapAllocator<576>>::AddUninitialized();

// @f4 0x142557790  bscore/BSTArray.h:838
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<576>>::Allocate(unsigned int, unsigned int) const;

// @f4 0x1425577a0  bscore/BSTSmallArray.inl:36
template bool BSTSmallArrayHeapAllocator<576>::Allocate(unsigned int, unsigned int);

// @f4 0x142557880  bscore/BSTArray.h:847
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<576>>::Deallocate() const;

// @f4 0x142557890  bscore/BSTSmallArray.inl:59
template void BSTSmallArrayHeapAllocator<576>::Deallocate();

// @f4 0x142557990  bscore/BSTArray.h:844
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<576>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;

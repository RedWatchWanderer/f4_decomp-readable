// Functions of game/ai/combat/CombatCoveredPath in the original source (src: PDB 1.10.155).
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
#include "BSTArrayAllocatorFunctor.inl"
#include "BSTArray.inl"

// @f4 0x1408b6ad0  bscore/BSTArray.h:838
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320>>::Allocate(unsigned int, unsigned int) const;

// @f4 0x1408b6ae0  bscore/BSTSmallArray.inl:36
template bool BSTSmallArrayHeapAllocator<320>::Allocate(unsigned int, unsigned int);

// @f4 0x1408b8b50  bscore/BSTArray.h:847
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320>>::Deallocate() const;

// @f4 0x1408b8b60  bscore/BSTSmallArray.inl:59
template void BSTSmallArrayHeapAllocator<320>::Deallocate();

// @f4 0x1408bd080  bscore/BSTArray.h:844
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;

// @f4 0x1408bd0b0  bscore/BSTSmallArray.inl:50
template bool BSTSmallArrayHeapAllocator<320>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);

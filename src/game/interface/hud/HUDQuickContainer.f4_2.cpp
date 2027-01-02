// Functions of game/interface/hud/HUDQuickContainer in the original source (src: PDB 1.10.155).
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

// @f4 0x140a8d950  bscore/BSTArray.h:838
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<280>>::Allocate(unsigned int, unsigned int) const;

// @f4 0x140a8d960  bscore/BSTSmallArray.inl:36
template bool BSTSmallArrayHeapAllocator<280>::Allocate(unsigned int, unsigned int);

// @f4 0x140a8dde0  bscore/BSTArray.h:847
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<280>>::Deallocate() const;

// @f4 0x140a8ddf0  bscore/BSTSmallArray.inl:59
template void BSTSmallArrayHeapAllocator<280>::Deallocate();

// @f4 0x140a8de00  bscore/BSTSmallArray.inl:59
template void BSTSmallArrayHeapAllocator<120>::Deallocate();

// @f4 0x140a8ee50  bscore/BSTArray.h:844
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<280>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;

// @f4 0x140a8ee80  bscore/BSTSmallArray.inl:50
template bool BSTSmallArrayHeapAllocator<280>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);

// Functions of game/ai/animation/BSRagdollContactListenerModifierInterface in the original source (src: PDB 1.10.155).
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

// @f4 0x140f9f740  bscore/BSTArray.h:838
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1760>>::Allocate(unsigned int, unsigned int) const;

// @f4 0x140f9f970  bscore/BSTArray.h:847
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1760>>::Deallocate() const;

// @f4 0x140f9fed0  bscore/BSTSmallArray.inl:28
template unsigned int BSTSmallArrayHeapAllocator<1760>::QAllocSize() const;

// @f4 0x140f9fee0  bscore/BSTSmallArray.inl:68
template void* BSTSmallArrayHeapAllocator<1760>::QBuffer();

// @f4 0x140f9ff90  bscore/BSTArray.h:844
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1760>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;

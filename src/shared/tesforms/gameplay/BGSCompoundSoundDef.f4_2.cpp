// Functions of shared/tesforms/gameplay/BGSCompoundSoundDef in the original source (src: PDB 1.10.155).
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

// @f4 0x1402d03a0  bscore/BSTArray.h:838
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24>>::Allocate(unsigned int, unsigned int) const;

// @f4 0x1402d0590  bscore/BSTArray.h:847
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24>>::Deallocate() const;

// @f4 0x1402d0750  bscore/BSTSmallArray.inl:28
template unsigned int BSTSmallArrayHeapAllocator<24>::QAllocSize() const;

// @f4 0x1402d0770  bscore/BSTSmallArray.inl:77
template const void* BSTSmallArrayHeapAllocator<24>::QBuffer() const;

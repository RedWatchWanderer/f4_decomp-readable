// Functions of shared/water/BGSWaterAudio in the original source (src: PDB 1.10.155).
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
#include "NiPoint3.h"
#include "BSTSmallArrayHeapAllocator.h"
#include "BSTArray_inst.h"
#include "BSTArray.inl"
#include "BSTArrayAllocatorFunctor.inl"

// @f4 0x1407d4f90  bscore/BSTArray.inl:43
template BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108>>::BSTArray();

// @f4 0x1407d5790  bscore/BSTArray.inl:584
template unsigned int BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108>>::Add(const NiPoint3&);

// @f4 0x1407d5860  bscore/BSTArray.inl:731
template unsigned int BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108>>::AddUninitialized();

// @f4 0x1407d58a0  bscore/BSTArray.h:838
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<108>>::Allocate(unsigned int, unsigned int) const;

// @f4 0x1407d5940  bscore/BSTArray.inl:1188
template void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108>>::Clear(bool);

// @f4 0x1407d59d0  bscore/BSTArray.h:847
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<108>>::Deallocate() const;

// @f4 0x1407d5a50  bscore/BSTArray.inl:1452
template void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108>>::DestructItems(unsigned int, unsigned int);

// @f4 0x1407d5d50  bscore/BSTArray.inl:1478
template void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108>>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x1407d5da0  bscore/BSTSmallArray.inl:28
template unsigned int BSTSmallArrayHeapAllocator<108>::QAllocSize() const;

// @f4 0x1407d5db0  bscore/BSTSmallArray.inl:68
template void* BSTSmallArrayHeapAllocator<108>::QBuffer();

// @f4 0x1407d5fc0  bscore/BSTArray.inl:1040
template void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108>>::Remove(unsigned int, unsigned int);

// @f4 0x1407d6230  bscore/BSTArray.inl:1146
template void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108>>::RemoveFast(unsigned int, unsigned int);

// @f4 0x1407d62e0  bscore/BSTArray.inl:451
template bool BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108>>::SetAllocSize(unsigned int);

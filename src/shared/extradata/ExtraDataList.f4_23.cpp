// Functions of shared/extradata/ExtraDataList in the original source (src: PDB 1.10.155).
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
#include "shared/SubgraphHandle.h"
#include "BSTSmallArrayHeapAllocator.h"
#include "BSTArray_inst.h"
#include "BSTArray.inl"
#include "BSTArrayAllocatorFunctor.inl"

// @f4 0x1400b0b70  bscore/BSTArray.inl:584
template unsigned int BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16>>::Add(const SubgraphHandle&);

// @f4 0x1400b15f0  bscore/BSTArray.inl:731
template unsigned int BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16>>::AddUninitialized();

// @f4 0x1400b16c0  bscore/BSTArray.h:838
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16>>::Allocate(unsigned int, unsigned int) const;

// @f4 0x1400b1bd0  bscore/BSTArray.inl:1188
template void BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<8>>::Clear(bool);

// @f4 0x1400b1c10  bscore/BSTArray.inl:1188
template void BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16>>::Clear(bool);

// @f4 0x1400b26c0  bscore/BSTArray.h:847
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16>>::Deallocate() const;

// @f4 0x1400b3860  bscore/BSTSmallArray.inl:28
template unsigned int BSTSmallArrayHeapAllocator<16>::QAllocSize() const;

// @f4 0x1400b38b0  bscore/BSTSmallArray.inl:68
template void* BSTSmallArrayHeapAllocator<16>::QBuffer();

// @f4 0x1400b38d0  bscore/BSTSmallArray.inl:77
template const void* BSTSmallArrayHeapAllocator<16>::QBuffer() const;

// @f4 0x1400b38f0  bscore/BSTSmallArray.inl:68
template void* BSTSmallArrayHeapAllocator<112>::QBuffer();

// @f4 0x1400b3910  bscore/BSTSmallArray.inl:77
template const void* BSTSmallArrayHeapAllocator<112>::QBuffer() const;

// @f4 0x1400b59a0  bscore/BSTArray.inl:451
template bool BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16>>::SetAllocSize(unsigned int);

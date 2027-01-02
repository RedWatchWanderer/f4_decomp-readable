// Functions of shared/misc/VatsEffectControl in the original source (src: PDB 1.10.155).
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
#include "NiPointer.h"
#include "NiAVObject.h"
#include "BSTSmallArrayHeapAllocator.h"
#include "BSTArray_inst.h"
#include "BSTArray.inl"
#include "BSTArrayAllocatorFunctor.inl"

// @f4 0x1401ebdc0  bscore/BSTArray.inl:43
template BSTArray<NiPointer<NiAVObject>, BSTSmallArrayHeapAllocator<32>>::BSTArray();

// @f4 0x1401ecb60  bscore/BSTArray.inl:584
template unsigned int BSTArray<NiPointer<NiAVObject>, BSTSmallArrayHeapAllocator<32>>::Add(const NiPointer<NiAVObject>&);

// @f4 0x1401eccb0  bscore/BSTArray.inl:731
template unsigned int BSTArray<NiPointer<NiAVObject>, BSTSmallArrayHeapAllocator<32>>::AddUninitialized();

// @f4 0x1401eccf0  bscore/BSTArray.h:838
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32>>::Allocate(unsigned int, unsigned int) const;

// @f4 0x1401ecd00  bscore/BSTSmallArray.inl:36
template bool BSTSmallArrayHeapAllocator<32>::Allocate(unsigned int, unsigned int);

// @f4 0x1401eced0  bscore/BSTArray.inl:1188
template void BSTArray<NiPointer<NiAVObject>, BSTSmallArrayHeapAllocator<32>>::Clear(bool);

// @f4 0x1401ed020  bscore/BSTArray.h:847
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32>>::Deallocate() const;

// @f4 0x1401ed240  bscore/BSTArray.inl:1452
template void BSTArray<NiPointer<NiAVObject>, BSTSmallArrayHeapAllocator<32>>::DestructItems(unsigned int, unsigned int);

// @f4 0x1401ed400  bscore/BSTSmallArray.inl:28
template unsigned int BSTSmallArrayHeapAllocator<32>::QAllocSize() const;

// @f4 0x1401ed430  bscore/BSTSmallArray.inl:68
template void* BSTSmallArrayHeapAllocator<32>::QBuffer();

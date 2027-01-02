// Functions of shared/tesforms/world/TESObjectREFR in the original source (src: PDB 1.10.155).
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

// @f4 0x140429530  bscore/BSTArray.inl:584
class TBO_InstanceData;
template unsigned int BSTArray<TBO_InstanceData*, BSTSmallArrayHeapAllocator<512>>::Add(TBO_InstanceData* const&);

// @f4 0x140429d30  bscore/BSTArray.inl:731
template unsigned int BSTArray<TBO_InstanceData*, BSTSmallArrayHeapAllocator<512>>::AddUninitialized();

// @f4 0x140429ef0  bscore/BSTArray.h:838
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512>>::Allocate(unsigned int, unsigned int) const;

// @f4 0x14042a1e0  bscore/BSTArray.inl:1188
template void BSTArray<TBO_InstanceData*, BSTSmallArrayHeapAllocator<512>>::Clear(bool);

// @f4 0x14042a610  bscore/BSTArray.inl:1313
template void BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::ConstructDefaultItems(unsigned int, unsigned int);

// @f4 0x14042a7b0  bscore/BSTArray.h:847
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512>>::Deallocate() const;

// @f4 0x14042a9e0  bscore/BSTArray.inl:1452
template void BSTArray<TBO_InstanceData*, BSTSmallArrayHeapAllocator<512>>::DestructItems(unsigned int, unsigned int);

// @f4 0x14042e850  bscore/BSTArray.inl:451
template bool BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::SetAllocSize(unsigned int);

// @f4 0x14042f040  bscore/BSTArray.inl:380
template bool BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::SetSize(unsigned int);

// @f4 0x14042fab0  bscore/BSTArray.inl:308
template BSTArrayIterator<TBO_InstanceData*> BSTArray<TBO_InstanceData*, BSTSmallArrayHeapAllocator<512>>::end();

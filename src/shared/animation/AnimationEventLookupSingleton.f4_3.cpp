// Functions of shared/animation/AnimationEventLookupSingleton in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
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
#include "BSFixedString.h"
#include "BSTSmallArrayHeapAllocator.h"
#include "BSTArrayFind.h"
#include "BSTArray_inst.h"
#include "BSTArray.inl"
#include "BSTArrayAllocatorFunctor.inl"

// @f4 0x14002c460  bscore/bstarrayalg.h:197
template unsigned int Find<BSFixedString, ArrayEqualFunctor<BSFixedString, BSFixedString>, BSTSmallArrayHeapAllocator<8>, BSFixedString>(const BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>&, const BSFixedString&, unsigned int, const ArrayEqualFunctor<BSFixedString, BSFixedString>&);

// @f4 0x14002c8c0  bscore/bstarrayalg.h:305
template bool IsInArray<BSFixedString, ArrayEqualFunctor<BSFixedString, BSFixedString>, BSTSmallArrayHeapAllocator<8>, BSFixedString>(const BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>&, const BSFixedString&, const ArrayEqualFunctor<BSFixedString, BSFixedString>&);

// @f4 0x14002c930  bscore/bstarrayalg.h:310
template bool IsInArray<BSFixedString, BSTSmallArrayHeapAllocator<8>, BSFixedString>(const BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>&, const BSFixedString&);

// @f4 0x14002cfe0  bscore/BSTArray.inl:43
template BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::BSTArray();

// @f4 0x14002e580  bscore/BSTArray.inl:731
template unsigned int BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::AddUninitialized();

// @f4 0x14002e5c0  bscore/BSTArray.h:838
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>>::Allocate(unsigned int, unsigned int) const;

// @f4 0x14002e700  bscore/BSTArray.inl:1188
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::Clear(bool);

// @f4 0x14002e810  bscore/BSTArray.h:847
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>>::Deallocate() const;

// @f4 0x14002e9c0  bscore/BSTArray.inl:1452
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::DestructItems(unsigned int, unsigned int);

// @f4 0x14002ec60  bscore/BSTArray.inl:1486
template bool BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::InitialReserve(unsigned int);

// @f4 0x14002f100  bscore/BSTArray.h:844
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;

// @f4 0x14002f130  bscore/BSTSmallArray.inl:50
template bool BSTSmallArrayHeapAllocator<8>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);

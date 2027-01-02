// Functions of bshavok/bhkCharProxyController in the original source (src: PDB 1.10.155).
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
#include "BSTArrayFind.h"
#include "BSTArray_inst.h"
#include "BSTArray.inl"
#include "BSTArrayAllocatorFunctor.inl"

// @f4 0x141dc67c0  bscore/bstarrayalg.h:197
class bhkCharProxyController;
template unsigned int Find<bhkCharProxyController*, ArrayEqualFunctor<bhkCharProxyController*, bhkCharProxyController*>, BSTSmallArrayHeapAllocator<160>, bhkCharProxyController*>(const BSTArray<bhkCharProxyController*, BSTSmallArrayHeapAllocator<160>>&, bhkCharProxyController* const&, unsigned int, const ArrayEqualFunctor<bhkCharProxyController*, bhkCharProxyController*>&);

// @f4 0x141dc69c0  bscore/BSTArray.inl:43
template BSTArray<bhkCharProxyController*, BSTSmallArrayHeapAllocator<160>>::BSTArray();

// @f4 0x141dc7440  bscore/BSTArray.inl:584
template unsigned int BSTArray<bhkCharProxyController*, BSTSmallArrayHeapAllocator<160>>::Add(bhkCharProxyController* const&);

// @f4 0x141dc7770  bscore/BSTArray.inl:731
template unsigned int BSTArray<bhkCharProxyController*, BSTSmallArrayHeapAllocator<160>>::AddUninitialized();

// @f4 0x141dc78f0  bscore/BSTArray.h:838
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<160>>::Allocate(unsigned int, unsigned int) const;

// @f4 0x141dc7900  bscore/BSTSmallArray.inl:36
template bool BSTSmallArrayHeapAllocator<160>::Allocate(unsigned int, unsigned int);

// @f4 0x141dc7a30  bscore/BSTArray.inl:1188
template void BSTArray<bhkCharProxyController*, BSTSmallArrayHeapAllocator<160>>::Clear(bool);

// @f4 0x141dc7ab0  bscore/BSTArray.h:847
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<160>>::Deallocate() const;

// @f4 0x141dc7ac0  bscore/BSTSmallArray.inl:59
template void BSTSmallArrayHeapAllocator<160>::Deallocate();

// @f4 0x141dc7ad0  bscore/BSTArray.inl:1452
template void BSTArray<bhkCharProxyController*, BSTSmallArrayHeapAllocator<160>>::DestructItems(unsigned int, unsigned int);

// @f4 0x141dc7d30  bscore/BSTArray.inl:1478
template void BSTArray<bhkCharProxyController*, BSTSmallArrayHeapAllocator<160>>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x141dc86a0  bscore/BSTArray.inl:1146
template void BSTArray<bhkCharProxyController*, BSTSmallArrayHeapAllocator<160>>::RemoveFast(unsigned int, unsigned int);

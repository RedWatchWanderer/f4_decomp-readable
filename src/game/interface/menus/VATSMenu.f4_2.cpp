// Functions of game/interface/menus/VATSMenu in the original source (src: PDB 1.10.155).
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

// @f4 0x140be2b20  bscore/BSTArray.inl:43
template BSTArray<float, BSTSmallArrayHeapAllocator<64>>::BSTArray();

// @f4 0x140be2fc0  bscore/BSTArray.inl:56
template BSTArray<bool, BSTSmallArrayHeapAllocator<26>>::BSTArray(unsigned int);

// @f4 0x140be57c0  bscore/BSTArray.inl:584
template unsigned int BSTArray<float, BSTSmallArrayHeapAllocator<64>>::Add(const float&);

// @f4 0x140be5ae0  bscore/BSTArray.inl:731
template unsigned int BSTArray<float, BSTSmallArrayHeapAllocator<64>>::AddUninitialized();

// @f4 0x140be5cd0  bscore/BSTArray.h:838
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<26>>::Allocate(unsigned int, unsigned int) const;

// @f4 0x140be5ce0  bscore/BSTArray.h:838
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<896>>::Allocate(unsigned int, unsigned int) const;

// @f4 0x140be5cf0  bscore/BSTArray.h:838
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<168>>::Allocate(unsigned int, unsigned int) const;

// @f4 0x140be5d00  bscore/BSTArray.h:838
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2944>>::Allocate(unsigned int, unsigned int) const;

// @f4 0x140be5d10  bscore/BSTSmallArray.inl:36
template bool BSTSmallArrayHeapAllocator<26>::Allocate(unsigned int, unsigned int);

// @f4 0x140be5d20  bscore/BSTSmallArray.inl:36
template bool BSTSmallArrayHeapAllocator<896>::Allocate(unsigned int, unsigned int);

// @f4 0x140be5d30  bscore/BSTSmallArray.inl:36
template bool BSTSmallArrayHeapAllocator<168>::Allocate(unsigned int, unsigned int);

// @f4 0x140be5d40  bscore/BSTSmallArray.inl:36
template bool BSTSmallArrayHeapAllocator<2944>::Allocate(unsigned int, unsigned int);

// @f4 0x140be5e80  bscore/BSTArray.inl:1188
template void BSTArray<float, BSTSmallArrayHeapAllocator<64>>::Clear(bool);

// @f4 0x140be6220  bscore/BSTArray.inl:1188
template void BSTArray<bool, BSTSmallArrayHeapAllocator<26>>::Clear(bool);

// @f4 0x140be63b0  bscore/BSTArray.h:847
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<26>>::Deallocate() const;

// @f4 0x140be63c0  bscore/BSTArray.h:847
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<896>>::Deallocate() const;

// @f4 0x140be63d0  bscore/BSTArray.h:847
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<168>>::Deallocate() const;

// @f4 0x140be63e0  bscore/BSTArray.h:847
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2944>>::Deallocate() const;

// @f4 0x140be63f0  bscore/BSTSmallArray.inl:59
template void BSTSmallArrayHeapAllocator<26>::Deallocate();

// @f4 0x140be6400  bscore/BSTSmallArray.inl:59
template void BSTSmallArrayHeapAllocator<896>::Deallocate();

// @f4 0x140be6410  bscore/BSTSmallArray.inl:59
template void BSTSmallArrayHeapAllocator<168>::Deallocate();

// @f4 0x140be6420  bscore/BSTSmallArray.inl:59
template void BSTSmallArrayHeapAllocator<2944>::Deallocate();

// @f4 0x140be6430  bscore/BSTArray.inl:1452
template void BSTArray<float, BSTSmallArrayHeapAllocator<64>>::DestructItems(unsigned int, unsigned int);

// @f4 0x140be6a10  bscore/BSTArray.inl:1486
template bool BSTArray<bool, BSTSmallArrayHeapAllocator<26>>::InitialReserve(unsigned int);

// @f4 0x140be81c0  bscore/BSTSmallArray.inl:50
template bool BSTSmallArrayHeapAllocator<168>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);

// @f4 0x140be8810  bscore/BSTArray.inl:380
template bool BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>::SetSize(unsigned int);

// @f4 0x140be89e0  bscore/BSTArray.inl:380
template bool BSTArray<bool, BSTSmallArrayHeapAllocator<26>>::SetSize(unsigned int);

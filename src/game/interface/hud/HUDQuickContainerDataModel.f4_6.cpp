// Functions of game/interface/hud/HUDQuickContainerDataModel in the original source (src: PDB 1.10.155).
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
#include "types/InventoryItemDisplayData.h"
#include "BSTArray_inst.h"
#include "BSTArray.inl"
#include "BSTArrayAllocatorFunctor.inl"

// @f4 0x140aa0a60  bscore/BSTArray.inl:731
template unsigned int BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8>>::AddUninitialized();

// @f4 0x140aa0da0  bscore/BSTArray.inl:731
template unsigned int BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120>>::AddUninitialized();

// @f4 0x140aa0de0  bscore/BSTArray.h:838
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<120>>::Allocate(unsigned int, unsigned int) const;

// @f4 0x140aa0df0  bscore/BSTSmallArray.inl:36
template bool BSTSmallArrayHeapAllocator<120>::Allocate(unsigned int, unsigned int);

// @f4 0x140aa1120  bscore/BSTArray.inl:1188
template void BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8>>::Clear(bool);

// @f4 0x140aa19f0  bscore/BSTArray.h:847
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<120>>::Deallocate() const;

// @f4 0x140aa1a00  bscore/BSTSmallArray.inl:59
template void BSTSmallArrayHeapAllocator<128>::Deallocate();

// @f4 0x140aa1a90  bscore/BSTArray.inl:1452
template void BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8>>::DestructItems(unsigned int, unsigned int);

// @f4 0x140aa1e80  bscore/BSTArray.inl:1486
template bool BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8>>::InitialReserve(unsigned int);

// @f4 0x140aa1ec0  bscore/BSTArray.inl:1486
template bool BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120>>::InitialReserve(unsigned int);

// @f4 0x140aa1f00  bscore/BSTArray.inl:745
template bool BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8>>::Insert(unsigned int, const unsigned short&);

// @f4 0x140aa2040  bscore/BSTArray.inl:1024
template bool BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8>>::InsertUninitialized(unsigned int);

// @f4 0x140aa4980  bscore/BSTArray.h:844
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<120>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;

// @f4 0x140aa49b0  bscore/BSTSmallArray.inl:50
template bool BSTSmallArrayHeapAllocator<120>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);

// @f4 0x140aa5b20  bscore/BSTArray.inl:451
template bool BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8>>::SetAllocSize(unsigned int);

// @f4 0x140aa5b60  bscore/BSTArray.inl:451
template bool BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120>>::SetAllocSize(unsigned int);

// @f4 0x140aa5bb0  bscore/BSTArray.inl:380
template bool BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8>>::SetSize(unsigned int);

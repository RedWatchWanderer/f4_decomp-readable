// Functions of game/ai/combat/CombatInventory in the original source (src: PDB 1.10.155).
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

// @f4 0x14104af20  bscore/BSTArray.h:838
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2048>>::Allocate(unsigned int, unsigned int) const;

// @f4 0x14104b450  bscore/BSTArray.h:847
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2048>>::Deallocate() const;

// @f4 0x14104c340  bscore/BSTSmallArray.inl:28
template unsigned int BSTSmallArrayHeapAllocator<2048>::QAllocSize() const;

// @f4 0x14104c350  bscore/BSTSmallArray.inl:68
template void* BSTSmallArrayHeapAllocator<2048>::QBuffer();

// @f4 0x14104c370  bscore/BSTSmallArray.inl:77
template const void* BSTSmallArrayHeapAllocator<2048>::QBuffer() const;

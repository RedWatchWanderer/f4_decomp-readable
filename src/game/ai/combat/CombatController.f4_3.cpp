// Functions of game/ai/combat/CombatController in the original source (src: PDB 1.10.155).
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
#include "types/CombatDelegateBase.h"
#include "BSTSmallArrayHeapAllocator.h"
#include "BSTArray_inst.h"
#include "BSTArray.inl"
#include "BSTArrayAllocatorFunctor.inl"

// @f4 0x1408a6b70  bscore/BSTArray.inl:43
template BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>>::BSTArray();

// @f4 0x1408a8620  bscore/BSTArray.inl:584
template unsigned int BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>>::Add(const CombatDelegateBase&);

// @f4 0x1408a87f0  bscore/BSTArray.inl:731
template unsigned int BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>>::AddUninitialized();

// @f4 0x1408a8830  bscore/BSTArray.h:838
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<384>>::Allocate(unsigned int, unsigned int) const;

// @f4 0x1408a8b50  bscore/BSTArray.inl:1188
template void BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>>::Clear(bool);

// @f4 0x1408a8cd0  bscore/BSTArray.h:847
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<384>>::Deallocate() const;

// @f4 0x1408a9480  bscore/BSTSmallArray.inl:28
template unsigned int BSTSmallArrayHeapAllocator<384>::QAllocSize() const;

// @f4 0x1408a94c0  bscore/BSTSmallArray.inl:68
template void* BSTSmallArrayHeapAllocator<384>::QBuffer();

// @f4 0x1408a9920  bscore/BSTArray.h:844
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<384>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;

// @f4 0x1408a9950  bscore/BSTSmallArray.inl:50
template bool BSTSmallArrayHeapAllocator<384>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);

// @f4 0x1408a9ed0  bscore/BSTArray.inl:451
template bool BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384>>::SetAllocSize(unsigned int);

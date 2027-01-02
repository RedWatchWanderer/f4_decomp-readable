// Functions of game/ai/combat/CombatBehaviorRangedMovement in the original source (src: PDB 1.10.155).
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
#include "shared/BSTTuple.h"
#include "NiPoint3.h"
#include "BSTSmallArrayHeapAllocator.h"
#include "BSTArray_inst.h"
#include "BSTArray.inl"
#include "BSTArrayAllocatorFunctor.inl"

// @f4 0x141192480  bscore/BSTArray.inl:43
template BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>::BSTArray();

// @f4 0x1411924b0  bscore/BSTArray.inl:43
template BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96>>::BSTArray();

// @f4 0x141193df0  bscore/BSTArray.inl:584
template unsigned int BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96>>::Add(const NiPoint3&);

// @f4 0x141193e80  bscore/BSTArray.inl:731
template unsigned int BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>::AddUninitialized();

// @f4 0x141193ec0  bscore/BSTArray.inl:731
template unsigned int BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96>>::AddUninitialized();

// @f4 0x141193f00  bscore/BSTArray.h:838
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<80>>::Allocate(unsigned int, unsigned int) const;

// @f4 0x141193f10  bscore/BSTSmallArray.inl:36
template bool BSTSmallArrayHeapAllocator<80>::Allocate(unsigned int, unsigned int);

// @f4 0x141193f50  bscore/BSTArray.inl:1188
template void BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>::Clear(bool);

// @f4 0x141193f90  bscore/BSTArray.inl:1188
template void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96>>::Clear(bool);

// @f4 0x141193fd0  bscore/BSTArray.h:847
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<80>>::Deallocate() const;

// @f4 0x141193fe0  bscore/BSTSmallArray.inl:59
template void BSTSmallArrayHeapAllocator<80>::Deallocate();

// @f4 0x141194000  bscore/BSTArray.inl:1452
template void BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>::DestructItems(unsigned int, unsigned int);

// @f4 0x141194010  bscore/BSTArray.inl:1452
template void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96>>::DestructItems(unsigned int, unsigned int);

// @f4 0x1411958c0  bscore/BSTSmallArray.inl:50
template bool BSTSmallArrayHeapAllocator<80>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);

// Functions of game/ai/combat/CombatManager in the original source (src: PDB 1.10.155).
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
#include "Actor.h"
#include "BSTSmallArrayHeapAllocator.h"
#include "BSTArray.inl"

// @f4 0x141088420  bscore/BSTArray.inl:43
template BSTArray<NiPointer<Actor>, BSTSmallArrayHeapAllocator<1024>>::BSTArray();

// @f4 0x141089050  bscore/BSTArray.inl:731
template unsigned int BSTArray<NiPointer<Actor>, BSTSmallArrayHeapAllocator<1024>>::AddUninitialized();

// @f4 0x1410891b0  bscore/BSTArray.inl:1188
template void BSTArray<NiPointer<Actor>, BSTSmallArrayHeapAllocator<1024>>::Clear(bool);

// @f4 0x141089500  bscore/BSTArray.inl:1452
template void BSTArray<NiPointer<Actor>, BSTSmallArrayHeapAllocator<1024>>::DestructItems(unsigned int, unsigned int);

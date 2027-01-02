// Functions of game/ai/combat/CombatCoveredPath in the original source (src: PDB 1.10.155).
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
#include "combat/CombatMathUtilities.h"
#include "BSTSmallArrayHeapAllocator.h"
#include "BSTArray.inl"

// @f4 0x1408b2590  bscore/BSTArray.inl:43
template BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::BSTArray();

// @f4 0x1408b6a90  bscore/BSTArray.inl:731
template unsigned int BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::AddUninitialized();

// @f4 0x1408b6fa0  bscore/BSTArray.inl:1188
template void BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::Clear(bool);

// @f4 0x1408be830  bscore/BSTArray.inl:451
template bool BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::SetAllocSize(unsigned int);

// @f4 0x1408bec60  bscore/BSTArray.inl:380
template bool BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::SetSize(unsigned int);

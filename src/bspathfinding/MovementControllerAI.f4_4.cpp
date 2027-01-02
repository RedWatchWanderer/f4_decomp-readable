// Functions of bspathfinding/MovementControllerAI in the original source (src: PDB 1.10.155).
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
#include "shared/BSTTuple.h"
#include "BSFixedString.h"
#include "BSTSmallArrayHeapAllocator.h"
#include "BSTArray_inst.h"
#include "BSTArray.inl"
#include "BSTArrayAllocatorFunctor.inl"

// @f4 0x1424ef2d0  bscore/BSTArray.inl:641
struct IMovementInterface;
template unsigned int BSTArray<BSTTuple<BSFixedString, IMovementInterface*>, BSTSmallArrayHeapAllocator<176>>::Add<BSFixedString const&, IMovementInterface*>(const BSFixedString&, IMovementInterface*);

// @f4 0x1424f0400  bscore/BSTArray.inl:43
template BSTArray<BSTTuple<BSFixedString, IMovementInterface*>, BSTSmallArrayHeapAllocator<176>>::BSTArray();

// @f4 0x1424f2070  bscore/BSTArray.inl:731
template unsigned int BSTArray<BSTTuple<BSFixedString, IMovementInterface*>, BSTSmallArrayHeapAllocator<176>>::AddUninitialized();

// @f4 0x1424f2170  bscore/BSTArray.h:838
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<176>>::Allocate(unsigned int, unsigned int) const;

// @f4 0x1424f2180  bscore/BSTSmallArray.inl:36
template bool BSTSmallArrayHeapAllocator<176>::Allocate(unsigned int, unsigned int);

// @f4 0x1424f21d0  bscore/BSTArray.inl:1188
template void BSTArray<BSTTuple<BSFixedString, IMovementInterface*>, BSTSmallArrayHeapAllocator<176>>::Clear(bool);

// @f4 0x1424f2740  bscore/BSTArray.h:847
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<176>>::Deallocate() const;

// @f4 0x1424f2750  bscore/BSTSmallArray.inl:59
template void BSTSmallArrayHeapAllocator<176>::Deallocate();

// @f4 0x1424f2770  bscore/BSTArray.inl:1452
template void BSTArray<BSTTuple<BSFixedString, IMovementInterface*>, BSTSmallArrayHeapAllocator<176>>::DestructItems(unsigned int, unsigned int);

// @f4 0x1424f2a50  bscore/BSTArray.inl:1478
template void BSTArray<BSTTuple<BSFixedString, IMovementInterface*>, BSTSmallArrayHeapAllocator<176>>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x1424f2d10  bscore/BSTArray.inl:1040
template void BSTArray<BSTTuple<BSFixedString, IMovementInterface*>, BSTSmallArrayHeapAllocator<176>>::Remove(unsigned int, unsigned int);

// Functions of game/ai/combat/CombatCoverUtilities in the original source (src: PDB 1.10.155).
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
#include "BSTSmallArrayHeapAllocator.h"
#include "types/CombatCoverEdgeSegment.h"
#include "types/CombatConnectedCoverLocation.h"
#include "BSTArray.inl"

// @f4 0x141014410  bscore/BSTArray.inl:641
template unsigned int BSTArray<BSTTuple<unsigned char, float>, BSTSmallArrayHeapAllocator<512>>::Add<unsigned char, float>(unsigned char, float);

// @f4 0x141017d60  bscore/BSTArray.inl:43
template BSTArray<float, BSTSmallArrayHeapAllocator<24>>::BSTArray();

// @f4 0x141017d90  bscore/BSTArray.inl:43
template BSTArray<float, BSTSmallArrayHeapAllocator<128>>::BSTArray();

// @f4 0x141017dc0  bscore/BSTArray.inl:43
template BSTArray<BSTTuple<unsigned char, float>, BSTSmallArrayHeapAllocator<512>>::BSTArray();

// @f4 0x141017f30  bscore/BSTArray.inl:43
template BSTArray<CombatCoverEdgeSegment, BSTSmallArrayHeapAllocator<384>>::BSTArray();

// @f4 0x14101b340  bscore/BSTArray.inl:584
template unsigned int BSTArray<CombatCoverEdgeSegment, BSTSmallArrayHeapAllocator<384>>::Add(const CombatCoverEdgeSegment&);

// @f4 0x14101c330  bscore/BSTArray.inl:731
template unsigned int BSTArray<BSTTuple<unsigned char, float>, BSTSmallArrayHeapAllocator<512>>::AddUninitialized();

// @f4 0x14101c3b0  bscore/BSTArray.inl:731
template unsigned int BSTArray<CombatConnectedCoverLocation, BSTSmallArrayHeapAllocator<256>>::AddUninitialized();

// @f4 0x14101c470  bscore/BSTArray.inl:731
template unsigned int BSTArray<CombatCoverEdgeSegment, BSTSmallArrayHeapAllocator<384>>::AddUninitialized();

// @f4 0x14101c9b0  bscore/BSTArray.inl:1188
template void BSTArray<BSTTuple<unsigned char, float>, BSTSmallArrayHeapAllocator<512>>::Clear(bool);

// @f4 0x14101ca50  bscore/BSTArray.inl:1188
template void BSTArray<CombatCoverEdgeSegment, BSTSmallArrayHeapAllocator<384>>::Clear(bool);

// @f4 0x14101ddd0  bscore/BSTArray.inl:1452
template void BSTArray<BSTTuple<unsigned char, float>, BSTSmallArrayHeapAllocator<512>>::DestructItems(unsigned int, unsigned int);

// @f4 0x14101de00  bscore/BSTArray.inl:1452
template void BSTArray<CombatCoverEdgeSegment, BSTSmallArrayHeapAllocator<384>>::DestructItems(unsigned int, unsigned int);

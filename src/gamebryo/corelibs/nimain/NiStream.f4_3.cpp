// Functions of gamebryo/corelibs/nimain/NiStream in the original source (src: PDB 1.10.155).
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
#include "BSTArray.inl"

// @f4 0x141bbcae0  bscore/BSTArray.inl:56
class NiObjectGroup;
template BSTArray<NiObjectGroup*, BSTSmallArrayHeapAllocator<32>>::BSTArray(unsigned int);

// @f4 0x141bbdf50  bscore/BSTArray.inl:602
template unsigned int BSTArray<NiObjectGroup*, BSTSmallArrayHeapAllocator<32>>::Add(NiObjectGroup*&&);

// @f4 0x141bbdfc0  bscore/BSTArray.inl:584
template unsigned int BSTArray<NiObjectGroup*, BSTSmallArrayHeapAllocator<32>>::Add(NiObjectGroup* const&);

// @f4 0x141bbe260  bscore/BSTArray.inl:731
template unsigned int BSTArray<NiObjectGroup*, BSTSmallArrayHeapAllocator<32>>::AddUninitialized();

// @f4 0x141bbe350  bscore/BSTArray.inl:1188
template void BSTArray<NiObjectGroup*, BSTSmallArrayHeapAllocator<32>>::Clear(bool);

// @f4 0x141bbe4e0  bscore/BSTArray.inl:1452
template void BSTArray<NiObjectGroup*, BSTSmallArrayHeapAllocator<32>>::DestructItems(unsigned int, unsigned int);

// @f4 0x141bbe850  bscore/BSTArray.inl:1486
template bool BSTArray<NiObjectGroup*, BSTSmallArrayHeapAllocator<32>>::InitialReserve(unsigned int);

// @f4 0x141bbef40  bscore/BSTArray.inl:451
template bool BSTArray<NiObjectGroup*, BSTSmallArrayHeapAllocator<32>>::SetAllocSize(unsigned int);

// Functions of game/interface/menus/FavoritesMenu in the original source (src: PDB 1.10.155).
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

// @f4 0x141273fb0  bscore/BSTArray.inl:72
template BSTArray<int, BSTSmallArrayHeapAllocator<48>>::BSTArray(unsigned int, unsigned int);

// @f4 0x141274c70  bscore/BSTArray.inl:1188
template void BSTArray<int, BSTSmallArrayHeapAllocator<48>>::Clear(bool);

// @f4 0x141275350  bscore/BSTArray.inl:1486
template bool BSTArray<int, BSTSmallArrayHeapAllocator<48>>::InitialReserve(unsigned int);

// @f4 0x141275390  bscore/BSTArray.inl:1495
template bool BSTArray<int, BSTSmallArrayHeapAllocator<48>>::InitialSetup(unsigned int, unsigned int);

// @f4 0x141276630  bscore/BSTArray.inl:380
template bool BSTArray<int, BSTSmallArrayHeapAllocator<48>>::SetSize(unsigned int);

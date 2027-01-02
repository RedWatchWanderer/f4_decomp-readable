// Functions of shared/animation/BGSAnimationSubGraphDataSingleton in the original source (src: PDB 1.10.155).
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
#include "BSTSmallArrayHeapAllocator.h"
#include "BSTArrayFind.h"
#include "BSFixedString.h"
#include "BSTArray.inl"

// @f4 0x140034060  bscore/bstarrayalg.h:197
template unsigned int Find<unsigned int, ArrayEqualFunctor<unsigned int, unsigned int>, BSTSmallArrayHeapAllocator<8>, unsigned int>(const BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>&, const unsigned int&, unsigned int, const ArrayEqualFunctor<unsigned int, unsigned int>&);

// @f4 0x1400340c0  bscore/bstarrayalg.h:220
template unsigned int Find<unsigned int, BSTSmallArrayHeapAllocator<8>, unsigned int>(const BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>&, const unsigned int&);

// @f4 0x140034810  bscore/BSTArray.inl:43
template BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>::BSTArray();

// @f4 0x140034980  bscore/BSTArray.inl:43
class BGSKeyword;
template BSTArray<BGSKeyword const*, BSTSmallArrayHeapAllocator<8>>::BSTArray();

// @f4 0x140035370  bscore/BSTArray.inl:471
template const BGSKeyword* const& BSTArray<BGSKeyword const*, BSTSmallArrayHeapAllocator<8>>::operator[](unsigned int) const;

// @f4 0x140035620  bscore/BSTArray.inl:584
template unsigned int BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>::Add(const unsigned int&);

// @f4 0x1400356a0  bscore/BSTArray.inl:584
template unsigned int BSTArray<BGSKeyword const*, BSTSmallArrayHeapAllocator<8>>::Add(const BGSKeyword* const&);

// @f4 0x140035890  bscore/BSTArray.inl:731
template unsigned int BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>::AddUninitialized();

// @f4 0x1400358d0  bscore/BSTArray.inl:731
template unsigned int BSTArray<BGSKeyword const*, BSTSmallArrayHeapAllocator<8>>::AddUninitialized();

// @f4 0x140035aa0  bscore/BSTArray.inl:1188
template void BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>::Clear(bool);

// @f4 0x140035b10  bscore/BSTArray.inl:1188
template void BSTArray<BGSKeyword const*, BSTSmallArrayHeapAllocator<8>>::Clear(bool);

// @f4 0x140035cc0  bscore/BSTArray.inl:1452
template void BSTArray<BGSKeyword const*, BSTSmallArrayHeapAllocator<8>>::DestructItems(unsigned int, unsigned int);

// @f4 0x1400361b0  bscore/BSTArray.inl:1486
template bool BSTArray<BGSKeyword const*, BSTSmallArrayHeapAllocator<8>>::InitialReserve(unsigned int);

// @f4 0x140036ad0  bscore/BSTArray.inl:451
template bool BSTArray<BGSKeyword const*, BSTSmallArrayHeapAllocator<8>>::SetAllocSize(unsigned int);

// @f4 0x140036b10  bscore/BSTArray.inl:451
template bool BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::SetAllocSize(unsigned int);

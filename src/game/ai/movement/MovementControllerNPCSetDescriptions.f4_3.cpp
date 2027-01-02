// Functions of game/ai/movement/MovementControllerNPCSetDescriptions in the original source (src: PDB 1.10.155).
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
#include "BSFixedString.h"
#include "BSTSmallArrayHeapAllocator.h"
#include "BSTArray_inst.h"
#include "BSTArray.inl"
#include "BSTArrayAllocatorFunctor.inl"

// @f4 0x140f36470  bscore/BSTArray.inl:43
template BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<16>>::BSTArray();

// @f4 0x140f364a0  bscore/BSTArray.inl:43
template BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<256>>::BSTArray();

// @f4 0x140f364d0  bscore/BSTArray.inl:43
template BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<24>>::BSTArray();

// @f4 0x140f36500  bscore/BSTArray.inl:43
template BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<40>>::BSTArray();

// @f4 0x140f36530  bscore/BSTArray.inl:43
template BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<64>>::BSTArray();

// @f4 0x140f37170  bscore/BSTArray.inl:584
template unsigned int BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<256>>::Add(const BSFixedString&);

// @f4 0x140f37200  bscore/BSTArray.inl:584
template unsigned int BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<24>>::Add(const BSFixedString&);

// @f4 0x140f37290  bscore/BSTArray.inl:584
template unsigned int BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<40>>::Add(const BSFixedString&);

// @f4 0x140f37430  bscore/BSTArray.inl:731
template unsigned int BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<16>>::AddUninitialized();

// @f4 0x140f37470  bscore/BSTArray.inl:731
template unsigned int BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<256>>::AddUninitialized();

// @f4 0x140f374b0  bscore/BSTArray.inl:731
template unsigned int BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<24>>::AddUninitialized();

// @f4 0x140f374f0  bscore/BSTArray.inl:731
template unsigned int BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<40>>::AddUninitialized();

// @f4 0x140f37530  bscore/BSTArray.inl:731
template unsigned int BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<64>>::AddUninitialized();

// @f4 0x140f37570  bscore/BSTArray.h:838
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>>::Allocate(unsigned int, unsigned int) const;

// @f4 0x140f37580  bscore/BSTSmallArray.inl:36
template bool BSTSmallArrayHeapAllocator<256>::Allocate(unsigned int, unsigned int);

// @f4 0x140f37590  bscore/BSTArray.inl:1188
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<16>>::Clear(bool);

// @f4 0x140f37610  bscore/BSTArray.inl:1188
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<24>>::Clear(bool);

// @f4 0x140f37690  bscore/BSTArray.inl:1188
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<40>>::Clear(bool);

// @f4 0x140f37710  bscore/BSTArray.h:847
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>>::Deallocate() const;

// @f4 0x140f37720  bscore/BSTArray.inl:1452
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<16>>::DestructItems(unsigned int, unsigned int);

// @f4 0x140f37770  bscore/BSTArray.inl:1452
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<24>>::DestructItems(unsigned int, unsigned int);

// @f4 0x140f377c0  bscore/BSTArray.inl:1452
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<40>>::DestructItems(unsigned int, unsigned int);

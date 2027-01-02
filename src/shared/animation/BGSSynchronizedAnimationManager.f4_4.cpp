// Functions of shared/animation/BGSSynchronizedAnimationManager in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSPOINTERHANDLE_SPECIAL_MEMBERS
#define BSTARRAYCTORS_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAYITERATORS_SPECIAL_MEMBERS
#define BSTARRAYTEMPLATES_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTSMALLARRAY_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "BSTSmallArrayHeapAllocator.h"
#include "BSTArrayFind.h"
#include "BSTArray.inl"

// @f4 0x1408150e0  bscore/bstarrayalg.h:197
class TESObjectREFR;
template unsigned int Find<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ArrayEqualFunctor<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTSmallArrayHeapAllocator<8>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>(const BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<8>>&, const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>&, unsigned int, const ArrayEqualFunctor<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>&);

// @f4 0x140815140  bscore/bstarrayalg.h:220
template unsigned int Find<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<8>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>(const BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<8>>&, const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>&);

// @f4 0x1408164e0  bscore/BSTArray.inl:43
template BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<8>>::BSTArray();

// @f4 0x140818870  bscore/BSTArray.inl:584
template unsigned int BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<8>>::Add(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>&);

// @f4 0x140818cc0  bscore/BSTArray.inl:731
template unsigned int BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<8>>::AddUninitialized();

// @f4 0x1408190f0  bscore/BSTArray.inl:1188
template void BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<8>>::Clear(bool);

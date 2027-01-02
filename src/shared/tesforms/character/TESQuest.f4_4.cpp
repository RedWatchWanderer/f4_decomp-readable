// Functions of shared/tesforms/character/TESQuest in the original source (src: PDB 1.10.155).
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
#include "BSTArray_inst.h"
#include "BSTArray.inl"
#include "BSTArrayAllocatorFunctor.inl"

// @f4 0x1405f1940  bscore/BSTArray.inl:584
class TESObjectREFR;
template unsigned int BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<4>>::Add(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>&);

// @f4 0x1405f20f0  bscore/BSTArray.inl:731
template unsigned int BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<4>>::AddUninitialized();

// @f4 0x1405f2210  bscore/BSTArray.h:838
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4>>::Allocate(unsigned int, unsigned int) const;

// @f4 0x1405f2c10  bscore/BSTArray.inl:1188
template void BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<4>>::Clear(bool);

// @f4 0x1405f3470  bscore/BSTArray.h:847
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4>>::Deallocate() const;

// @f4 0x1405f4ce0  bscore/BSTArray.inl:1478
template void BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<4>>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x1405f56a0  bscore/BSTSmallArray.inl:28
template unsigned int BSTSmallArrayHeapAllocator<4>::QAllocSize() const;

// @f4 0x1405f5710  bscore/BSTSmallArray.inl:68
template void* BSTSmallArrayHeapAllocator<4>::QBuffer();

// @f4 0x1405f5e50  bscore/BSTSmallArray.inl:50
template bool BSTSmallArrayHeapAllocator<4>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);

// @f4 0x1405f66b0  bscore/BSTArray.inl:1040
template void BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<4>>::Remove(unsigned int, unsigned int);

// @f4 0x1405f6e40  bscore/BSTArray.inl:1146
template void BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<4>>::RemoveFast(unsigned int, unsigned int);

// @f4 0x1405f7490  bscore/BSTArray.inl:451
template bool BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<4>>::SetAllocSize(unsigned int);

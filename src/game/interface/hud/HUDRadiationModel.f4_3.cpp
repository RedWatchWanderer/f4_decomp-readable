// Functions of game/interface/hud/HUDRadiationModel in the original source (src: PDB 1.10.155).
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
#include "types/PlayerRadiationDamageData.h"
#include "BSTArray_inst.h"
#include "BSTArray.inl"
#include "BSTArrayAllocatorFunctor.inl"

// @f4 0x140aacd90  bscore/BSTArray.inl:43
template BSTArray<float, BSTSmallArrayHeapAllocator<104>>::BSTArray();

// @f4 0x140aace00  bscore/BSTArray.inl:43
template BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128>>::BSTArray();

// @f4 0x140aae5f0  bscore/BSTArray.inl:584
template unsigned int BSTArray<float, BSTSmallArrayHeapAllocator<104>>::Add(const float&);

// @f4 0x140aae7c0  bscore/BSTArray.inl:731
template unsigned int BSTArray<float, BSTSmallArrayHeapAllocator<104>>::AddUninitialized();

// @f4 0x140aae880  bscore/BSTArray.inl:731
template unsigned int BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128>>::AddUninitialized();

// @f4 0x140aae8c0  bscore/BSTArray.h:838
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<104>>::Allocate(unsigned int, unsigned int) const;

// @f4 0x140aae8d0  bscore/BSTArray.h:838
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<128>>::Allocate(unsigned int, unsigned int) const;

// @f4 0x140aae8e0  bscore/BSTSmallArray.inl:36
template bool BSTSmallArrayHeapAllocator<104>::Allocate(unsigned int, unsigned int);

// @f4 0x140aae8f0  bscore/BSTSmallArray.inl:36
template bool BSTSmallArrayHeapAllocator<128>::Allocate(unsigned int, unsigned int);

// @f4 0x140aaeb90  bscore/BSTArray.inl:1188
template void BSTArray<float, BSTSmallArrayHeapAllocator<104>>::Clear(bool);

// @f4 0x140aaee30  bscore/BSTArray.h:847
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<104>>::Deallocate() const;

// @f4 0x140aaee40  bscore/BSTArray.h:847
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<128>>::Deallocate() const;

// @f4 0x140aaee50  bscore/BSTSmallArray.inl:59
template void BSTSmallArrayHeapAllocator<104>::Deallocate();

// @f4 0x140aaee90  bscore/BSTArray.inl:1452
template void BSTArray<float, BSTSmallArrayHeapAllocator<104>>::DestructItems(unsigned int, unsigned int);

// @f4 0x140aaf0d0  bscore/BSTArray.inl:1478
template void BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128>>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140aafe10  bscore/BSTArray.h:844
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<104>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;

// @f4 0x140aafe40  bscore/BSTArray.h:844
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<128>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;

// @f4 0x140aafe70  bscore/BSTSmallArray.inl:50
template bool BSTSmallArrayHeapAllocator<104>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);

// @f4 0x140aafea0  bscore/BSTSmallArray.inl:50
template bool BSTSmallArrayHeapAllocator<128>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);

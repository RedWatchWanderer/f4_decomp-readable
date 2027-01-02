// Functions of shared/formcomponents/TESActorBaseData in the original source (src: PDB 1.10.155).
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
#include "BSTArray_inst.h"
#include "BSTArray.inl"
#include "BSTArrayAllocatorFunctor.inl"

// @f4 0x14014ab00  bscore/bstarrayalg.h:197
class TESFaction;
template unsigned int Find<TESFaction*, ArrayEqualFunctor<TESFaction*, TESFaction*>, BSTSmallArrayHeapAllocator<1024>, TESFaction*>(const BSTArray<TESFaction*, BSTSmallArrayHeapAllocator<1024>>&, TESFaction* const&, unsigned int, const ArrayEqualFunctor<TESFaction*, TESFaction*>&);

// @f4 0x14014ab60  bscore/bstarrayalg.h:220
template unsigned int Find<TESFaction*, BSTSmallArrayHeapAllocator<1024>, TESFaction*>(const BSTArray<TESFaction*, BSTSmallArrayHeapAllocator<1024>>&, TESFaction* const&);

// @f4 0x14014acc0  bscore/bstarrayalg.h:305
template bool IsInArray<TESFaction*, ArrayEqualFunctor<TESFaction*, TESFaction*>, BSTSmallArrayHeapAllocator<1024>, TESFaction*>(const BSTArray<TESFaction*, BSTSmallArrayHeapAllocator<1024>>&, TESFaction* const&, const ArrayEqualFunctor<TESFaction*, TESFaction*>&);

// @f4 0x14014ad30  bscore/bstarrayalg.h:310
template bool IsInArray<TESFaction*, BSTSmallArrayHeapAllocator<1024>, TESFaction*>(const BSTArray<TESFaction*, BSTSmallArrayHeapAllocator<1024>>&, TESFaction* const&);

// @f4 0x14014b9d0  bscore/BSTArray.inl:584
template unsigned int BSTArray<TESFaction*, BSTSmallArrayHeapAllocator<1024>>::Add(TESFaction* const&);

// @f4 0x14014ba50  bscore/BSTArray.inl:731
template unsigned int BSTArray<TESFaction*, BSTSmallArrayHeapAllocator<1024>>::AddUninitialized();

// @f4 0x14014ba90  bscore/BSTArray.h:838
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024>>::Allocate(unsigned int, unsigned int) const;

// @f4 0x14014bac0  bscore/BSTSmallArray.inl:36
template bool BSTSmallArrayHeapAllocator<1024>::Allocate(unsigned int, unsigned int);

// @f4 0x14014bbe0  bscore/BSTArray.h:847
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024>>::Deallocate() const;

// @f4 0x14014c0c0  bscore/BSTArray.inl:1478
template void BSTArray<TESFaction*, BSTSmallArrayHeapAllocator<1024>>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x14014c160  bscore/BSTSmallArray.inl:28
template unsigned int BSTSmallArrayHeapAllocator<1024>::QAllocSize() const;

// @f4 0x14014c170  bscore/BSTSmallArray.inl:68
template void* BSTSmallArrayHeapAllocator<1024>::QBuffer();

// @f4 0x14014c190  bscore/BSTSmallArray.inl:77
template const void* BSTSmallArrayHeapAllocator<1024>::QBuffer() const;

// @f4 0x14014c400  bscore/BSTArray.inl:1146
template void BSTArray<TESFaction*, BSTSmallArrayHeapAllocator<1024>>::RemoveFast(unsigned int, unsigned int);

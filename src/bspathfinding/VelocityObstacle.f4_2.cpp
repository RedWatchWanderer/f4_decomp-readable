// Functions of bspathfinding/VelocityObstacle in the original source (src: PDB 1.10.155).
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
#include "NiPoint3.h"
#include "BSTSmallArrayHeapAllocator.h"
#include "BSTArray_inst.h"
#include "BSTArray.inl"
#include "BSTArrayAllocatorFunctor.inl"

// @f4 0x142566280  bscore/BSTArray.inl:43
template BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>>::BSTArray();

// @f4 0x142566ce0  bscore/BSTArray.inl:584
template unsigned int BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>>::Add(const NiPoint3&);

// @f4 0x142566f20  bscore/BSTArray.inl:731
template unsigned int BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>>::AddUninitialized();

// @f4 0x142567020  bscore/BSTArray.h:838
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<672>>::Allocate(unsigned int, unsigned int) const;

// @f4 0x142567090  bscore/BSTArray.inl:1188
template void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>>::Clear(bool);

// @f4 0x142567260  bscore/BSTArray.h:847
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<672>>::Deallocate() const;

// @f4 0x142567290  bscore/BSTArray.inl:1452
template void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>>::DestructItems(unsigned int, unsigned int);

// @f4 0x142567340  bscore/BSTArray.inl:1486
template bool BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>>::InitialReserve(unsigned int);

// @f4 0x142567580  bscore/BSTArray.inl:451
template bool BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>>::SetAllocSize(unsigned int);

// @f4 0x142567680  bscore/BSTArray.inl:380
template bool BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>>::SetSize(unsigned int);

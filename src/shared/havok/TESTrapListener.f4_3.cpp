// Functions of shared/havok/TESTrapListener in the original source (src: PDB 1.10.155).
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
#include "hknpCollisionTypes.h"
#include "BSTSmallArrayHeapAllocator.h"
#include "BSTArrayFind.h"
#include "BSTArray.inl"

// @f4 0x140642bb0  bscore/bstarrayalg.h:197
template unsigned int Find<hknpBodyId, ArrayEqualFunctor<hknpBodyId, hknpBodyId>, BSTSmallArrayHeapAllocator<4>, hknpBodyId>(const BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>&, const hknpBodyId&, unsigned int, const ArrayEqualFunctor<hknpBodyId, hknpBodyId>&);

// @f4 0x140642c10  bscore/bstarrayalg.h:220
template unsigned int Find<hknpBodyId, BSTSmallArrayHeapAllocator<4>, hknpBodyId>(const BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>&, const hknpBodyId&);

// @f4 0x140642fc0  bscore/BSTArray.inl:43
template BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::BSTArray();

// @f4 0x140643a80  bscore/BSTArray.inl:584
template unsigned int BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::Add(const hknpBodyId&);

// @f4 0x140643b40  bscore/BSTArray.inl:731
template unsigned int BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::AddUninitialized();

// @f4 0x140643c90  bscore/BSTArray.inl:1188
template void BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::Clear(bool);

// @f4 0x1406440d0  bscore/BSTArray.inl:1486
template bool BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::InitialReserve(unsigned int);

// @f4 0x140644140  bscore/BSTArray.inl:1478
template void BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140644480  bscore/BSTArray.inl:1146
template void BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::RemoveFast(unsigned int, unsigned int);

// @f4 0x1406446b0  bscore/BSTArray.inl:297
template BSTArrayConstIterator<hknpBodyId> BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::end() const;

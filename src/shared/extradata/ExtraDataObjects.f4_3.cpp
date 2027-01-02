// Functions of shared/extradata/ExtraDataObjects in the original source (src: PDB 1.10.155).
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
#include "shared/SubgraphIdentifier.h"
#include "BSTArray_inst.h"
#include "types/SubGraphData.h"
#include "shared/SubgraphHandle.h"
#include "BSTArray.inl"
#include "BSTArrayAllocatorFunctor.inl"

// @f4 0x1400d8b70  bscore/BSTArray.inl:1188
class BSMagicShaderParticles;
template void BSTArray<BSMagicShaderParticles*, BSTSmallArrayHeapAllocator<40>>::Clear(bool);

// @f4 0x1400d8d10  bscore/BSTArray.inl:1188
template void BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16>>::Clear(bool);

// @f4 0x1400d9400  bscore/BSTArray.h:847
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<40>>::Deallocate() const;

// @f4 0x1400d9410  bscore/BSTArray.h:847
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<112>>::Deallocate() const;

// @f4 0x1400d95f0  bscore/BSTArray.inl:1452
template void BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16>>::DestructItems(unsigned int, unsigned int);

// @f4 0x1400da360  bscore/BSTArray.inl:1486
template bool BSTArray<BSMagicShaderParticles*, BSTSmallArrayHeapAllocator<40>>::InitialReserve(unsigned int);

// @f4 0x1400da5a0  bscore/BSTArray.inl:1495
template bool BSTArray<BSMagicShaderParticles*, BSTSmallArrayHeapAllocator<40>>::InitialSetup(unsigned int, unsigned int);

// @f4 0x1400dad00  bscore/BSTSmallArray.inl:28
template unsigned int BSTSmallArrayHeapAllocator<40>::QAllocSize() const;

// @f4 0x1400dad10  bscore/BSTSmallArray.inl:28
template unsigned int BSTSmallArrayHeapAllocator<112>::QAllocSize() const;

// @f4 0x1400dad40  bscore/BSTSmallArray.inl:68
template void* BSTSmallArrayHeapAllocator<40>::QBuffer();

// @f4 0x1400dc820  bscore/BSTArray.inl:451
template bool BSTArray<SubGraphData, BSTSmallArrayHeapAllocator<112>>::SetAllocSize(unsigned int);

// @f4 0x1400dc860  bscore/BSTArray.inl:451
template bool BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<8>>::SetAllocSize(unsigned int);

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
#include "shared/SubgraphHandle.h"
#include "shared/SubgraphIdentifier.h"
#include "BSTArray.inl"

// @f4 0x1400d1200  bscore/BSTArray.inl:72
class BSMagicShaderParticles;
template BSTArray<BSMagicShaderParticles*, BSTSmallArrayHeapAllocator<40>>::BSTArray(unsigned int, unsigned int);

// @f4 0x1400d1620  bscore/BSTArray.inl:43
template BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16>>::BSTArray();

// @f4 0x1400d1650  bscore/BSTArray.inl:43
template BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16>>::BSTArray();

// @f4 0x1400d7d30  bscore/BSTArray.inl:584
template unsigned int BSTArray<BSMagicShaderParticles*, BSTSmallArrayHeapAllocator<40>>::Add(BSMagicShaderParticles* const&);

// @f4 0x1400d8210  bscore/BSTArray.inl:584
template unsigned int BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<8>>::Add(const SubgraphHandle&);

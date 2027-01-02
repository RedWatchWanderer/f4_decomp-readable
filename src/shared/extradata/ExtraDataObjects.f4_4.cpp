// Functions of shared/extradata/ExtraDataObjects in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAYCTORS_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAYITERATORS_SPECIAL_MEMBERS
#define BSTARRAYMEMBERS_SPECIAL_MEMBERS
#define BSTARRAYTEMPLATES_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTSMALLARRAY_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/SubGraphData.h"
#include "BSTSmallArrayHeapAllocator.h"
#include "shared/SubgraphHandle.h"
#include "BSTArray.inl"

// @f4 0x1400dacc0  bscore/BSTArray.inl:367
template unsigned int BSTArray<SubGraphData, BSTSmallArrayHeapAllocator<112>>::QAllocSize() const;

// @f4 0x1400dacd0  bscore/BSTArray.inl:367
template unsigned int BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<8>>::QAllocSize() const;

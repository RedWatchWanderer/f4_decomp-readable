// Functions of shared/extradata/ExtraDataList in the original source (src: PDB 1.10.155).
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
#include "types/SubGraphData.h"
#include "BSTSmallArrayHeapAllocator.h"
#include "shared/SubgraphHandle.h"
#include "BSTArray.inl"

// @f4 0x1400a7e90  bscore/BSTArray.inl:43
template BSTArray<SubGraphData, BSTSmallArrayHeapAllocator<112>>::BSTArray();

// @f4 0x1400a7ec0  bscore/BSTArray.inl:43
template BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<8>>::BSTArray();

// @f4 0x1400ad390  bscore/BSTArray.inl:462
template SubgraphHandle& BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16>>::operator[](unsigned int);

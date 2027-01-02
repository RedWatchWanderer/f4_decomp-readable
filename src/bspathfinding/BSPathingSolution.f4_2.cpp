// Functions of bspathfinding/BSPathingSolution in the original source (src: PDB 1.10.155).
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
#include "types/BSVirtualPathingNode.h"
#include "BSTSmallArrayHeapAllocator.h"
#include "BSTArray.inl"

// @f4 0x1424a2d70  bscore/BSTArray.inl:43
template BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>::BSTArray();

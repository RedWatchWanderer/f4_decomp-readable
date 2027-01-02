// Functions of bsanimation/BShkbAnimationGraph in the original source (src: PDB 1.10.155).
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
#include "types/LoadedBehavior.h"
#include "BSTSmallArrayHeapAllocator.h"
#include "BSTArray.inl"

// @f4 0x14163a2f0  bscore/BSTArray.inl:462
template LoadedBehavior& BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8>>::operator[](unsigned int);

// @f4 0x14163c790  bscore/BSTArray.inl:731
template unsigned int BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8>>::AddUninitialized();

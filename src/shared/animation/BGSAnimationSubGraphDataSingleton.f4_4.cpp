// Functions of shared/animation/BGSAnimationSubGraphDataSingleton in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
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
#include "BSTSmallArrayHeapAllocator.h"
#include "BSFixedString.h"
#include "BSTArray.inl"

// @f4 0x1400362e0  bscore/BSTArray.inl:367
class BGSKeyword;
template unsigned int BSTArray<BGSKeyword const*, BSTSmallArrayHeapAllocator<8>>::QAllocSize() const;

// @f4 0x1400362f0  bscore/BSTArray.inl:367
template unsigned int BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::QAllocSize() const;

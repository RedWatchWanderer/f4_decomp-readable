// Functions of shared/animation/AnimationEventLookupSingleton in the original source (src: PDB 1.10.155).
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
#include "BSFixedString.h"
#include "BSTSmallArrayHeapAllocator.h"
#include "BSTArray.inl"

// @f4 0x14002c030  bscore/BSTArray.inl:1352
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::ConstructItems<BSFixedString const&>(unsigned int, unsigned int, const BSFixedString&);

// @f4 0x14002c090  bscore/BSTArray.inl:1352
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::ConstructItems<char*>(unsigned int, unsigned int, char*);

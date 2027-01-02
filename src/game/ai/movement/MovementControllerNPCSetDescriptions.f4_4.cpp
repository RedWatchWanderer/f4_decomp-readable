// Functions of game/ai/movement/MovementControllerNPCSetDescriptions in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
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
#include "BSFixedString.h"
#include "BSTSmallArrayHeapAllocator.h"
#include "BSTArray.inl"

// @f4 0x140f370e0  bscore/BSTArray.inl:584
template unsigned int BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<16>>::Add(const BSFixedString&);

// @f4 0x140f37320  bscore/BSTArray.inl:584
template unsigned int BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<64>>::Add(const BSFixedString&);

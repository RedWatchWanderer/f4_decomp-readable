// Functions of game/misc/AppResourceCaching in the original source (src: PDB 1.10.155).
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
#include "shared/BSTTuple.h"
#include "BSFixedString.h"
#include "BSTSmallArrayHeapAllocator.h"
#include "BSTArray.inl"

// @f4 0x140d0da10  bscore/BSTArray.inl:43
namespace BSResource { class LooseFileLocation; }
template BSTArray<BSTTuple<BSFixedString, BSResource::LooseFileLocation*>, BSTSmallArrayHeapAllocator<64>>::BSTArray();

// @f4 0x140d0ef20  bscore/BSTArray.inl:1188
template void BSTArray<BSTTuple<BSFixedString, BSResource::LooseFileLocation*>, BSTSmallArrayHeapAllocator<64>>::Clear(bool);

// @f4 0x140d0f150  bscore/BSTArray.inl:1452
template void BSTArray<BSTTuple<BSFixedString, BSResource::LooseFileLocation*>, BSTSmallArrayHeapAllocator<64>>::DestructItems(unsigned int, unsigned int);

// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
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
#include "BSTArray.inl"

// @f4 0x140ef2d00  bscore/BSTArray.inl:1076
class MagicItem;
template BSTArrayIterator<MagicItem*> BSTArray<MagicItem*, BSTSmallArrayHeapAllocator<32>>::RemoveAt(BSTArrayIterator<MagicItem*>);

// @f4 0x140ef3df0  bscore/BSTArray.inl:1121
template BSTArrayIterator<MagicItem*> BSTArray<MagicItem*, BSTSmallArrayHeapAllocator<32>>::RemoveFast(BSTArrayIterator<MagicItem*>);

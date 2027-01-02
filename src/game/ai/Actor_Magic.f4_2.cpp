// Functions of game/ai/Actor_Magic in the original source (src: PDB 1.10.155).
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
#include "BSTArrayFind.h"
#include "BSTArray.inl"

// @f4 0x140e17420  bscore/bstarrayalg.h:197
class SpellItem;
template unsigned int Find<SpellItem*, ArrayEqualFunctor<SpellItem*, SpellItem*>, BSTSmallArrayHeapAllocator<8>, SpellItem*>(const BSTArray<SpellItem*, BSTSmallArrayHeapAllocator<8>>&, SpellItem* const&, unsigned int, const ArrayEqualFunctor<SpellItem*, SpellItem*>&);

// @f4 0x140e17480  bscore/bstarrayalg.h:220
template unsigned int Find<SpellItem*, BSTSmallArrayHeapAllocator<8>, SpellItem*>(const BSTArray<SpellItem*, BSTSmallArrayHeapAllocator<8>>&, SpellItem* const&);

// @f4 0x140e1a470  bscore/BSTArray.inl:1478
template void BSTArray<SpellItem*, BSTSmallArrayHeapAllocator<8>>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140e1b310  bscore/BSTArray.inl:1146
template void BSTArray<SpellItem*, BSTSmallArrayHeapAllocator<8>>::RemoveFast(unsigned int, unsigned int);

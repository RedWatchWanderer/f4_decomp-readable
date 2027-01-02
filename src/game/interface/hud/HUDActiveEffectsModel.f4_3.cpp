// Functions of game/interface/hud/HUDActiveEffectsModel in the original source (src: PDB 1.10.155).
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
#include "types/PlayerActiveEffectData.h"
#include "BSTSmallArrayHeapAllocator.h"
#include "BSTArray.inl"

// @f4 0x140a0b780  bscore/BSTArray.inl:43
template BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024>>::BSTArray();

// @f4 0x140a0c410  bscore/BSTArray.inl:731
template unsigned int BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024>>::AddUninitialized();

// @f4 0x140a0c820  bscore/BSTArray.inl:1478
template void BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024>>::MoveItems(unsigned int, unsigned int, unsigned int);

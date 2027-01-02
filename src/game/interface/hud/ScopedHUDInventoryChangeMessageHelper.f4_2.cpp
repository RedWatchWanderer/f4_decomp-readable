// Functions of game/interface/hud/ScopedHUDInventoryChangeMessageHelper in the original source (src: PDB 1.10.155).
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
#include "types/HUDInventoryChangeMessageEvent.h"
#include "BSTSmallArrayHeapAllocator.h"
#include "BSTArray.inl"

// @f4 0x140ae15d0  bscore/BSTArray.inl:43
template BSTArray<HUDInventoryChangeMessageEvent, BSTSmallArrayHeapAllocator<96>>::BSTArray();

// @f4 0x140ae1940  bscore/BSTArray.inl:731
template unsigned int BSTArray<HUDInventoryChangeMessageEvent, BSTSmallArrayHeapAllocator<96>>::AddUninitialized();

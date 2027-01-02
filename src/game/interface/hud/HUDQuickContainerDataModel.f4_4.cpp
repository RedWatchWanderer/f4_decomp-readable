// Functions of game/interface/hud/HUDQuickContainerDataModel in the original source (src: PDB 1.10.155).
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
#include "types/InventoryItemDisplayData.h"
#include "BSTArray.inl"

// @f4 0x140a9a120  bscore/BSTArray.inl:43
template BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8>>::BSTArray();

// @f4 0x140a9a430  bscore/BSTArray.inl:43
template BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120>>::BSTArray();

// @f4 0x140aa0280  bscore/BSTArray.inl:584
template unsigned int BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8>>::Add(const unsigned short&);

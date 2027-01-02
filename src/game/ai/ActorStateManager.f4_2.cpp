// Functions of game/ai/ActorStateManager in the original source (src: PDB 1.10.155).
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
#include "types/IDLE_REPLAY_DELAY.h"
#include "BSTSmallArrayHeapAllocator.h"
#include "BSTArray.inl"

// @f4 0x140e256f0  bscore/BSTArray.inl:584
template unsigned int BSTArray<IDLE_REPLAY_DELAY, BSTSmallArrayHeapAllocator<16>>::Add(const IDLE_REPLAY_DELAY&);

// @f4 0x140e25770  bscore/BSTArray.inl:731
template unsigned int BSTArray<IDLE_REPLAY_DELAY, BSTSmallArrayHeapAllocator<16>>::AddUninitialized();

// Functions of game/ai/AIProcess_High in the original source (src: PDB 1.10.155).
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
#include "enums/DEFAULT_OBJECT.h"
#include "shared/SubgraphIdentifier.h"
#include "BSTArray.inl"

// @f4 0x140e68b10  bscore/BSTArray.inl:43
template BSTArray<IDLE_REPLAY_DELAY, BSTSmallArrayHeapAllocator<16>>::BSTArray();

// @f4 0x140e68be0  bscore/BSTArray.inl:43
template BSTArray<DEFAULT_OBJECT, BSTSmallArrayHeapAllocator<8>>::BSTArray();

// @f4 0x140e6aaf0  bscore/BSTArray.inl:471
template const SubgraphIdentifier& BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16>>::operator[](unsigned int) const;

// @f4 0x140e6ab20  bscore/BSTArray.inl:462
template DEFAULT_OBJECT& BSTArray<DEFAULT_OBJECT, BSTSmallArrayHeapAllocator<8>>::operator[](unsigned int);

// @f4 0x140e6ba90  bscore/BSTArray.inl:584
template unsigned int BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16>>::Add(const SubgraphIdentifier&);

// @f4 0x140e6bb10  bscore/BSTArray.inl:584
template unsigned int BSTArray<DEFAULT_OBJECT, BSTSmallArrayHeapAllocator<8>>::Add(const DEFAULT_OBJECT&);

// @f4 0x140e6bd80  bscore/BSTArray.inl:731
template unsigned int BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16>>::AddUninitialized();

// @f4 0x140e6bdc0  bscore/BSTArray.inl:731
template unsigned int BSTArray<DEFAULT_OBJECT, BSTSmallArrayHeapAllocator<8>>::AddUninitialized();

// @f4 0x140e6c090  bscore/BSTArray.inl:1188
template void BSTArray<DEFAULT_OBJECT, BSTSmallArrayHeapAllocator<8>>::Clear(bool);

// @f4 0x140e6dcc0  bscore/BSTArray.inl:451
template bool BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16>>::SetAllocSize(unsigned int);

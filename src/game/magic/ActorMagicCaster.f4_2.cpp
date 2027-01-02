// Functions of game/magic/ActorMagicCaster in the original source (src: PDB 1.10.155).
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
#include "enums/MagicSystem.h"
#include "BSTSmallArrayHeapAllocator.h"
#include "BSTArrayFind.h"
#include "BSTArray.inl"

// @f4 0x140c55810  bscore/bstarrayalg.h:197
template unsigned int Find<MagicSystem::CastingSource, ArrayEqualFunctor<MagicSystem::CastingSource, MagicSystem::CastingSource>, BSTSmallArrayHeapAllocator<4>, MagicSystem::CastingSource>(const BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>&, const MagicSystem::CastingSource&, unsigned int, const ArrayEqualFunctor<MagicSystem::CastingSource, MagicSystem::CastingSource>&);

// @f4 0x140c55870  bscore/bstarrayalg.h:220
template unsigned int Find<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>, MagicSystem::CastingSource>(const BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>&, const MagicSystem::CastingSource&);

// @f4 0x140c55ad0  bscore/BSTArray.inl:43
template BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::BSTArray();

// @f4 0x140c561c0  bscore/BSTArray.inl:584
template unsigned int BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::Add(const MagicSystem::CastingSource&);

// @f4 0x140c56330  bscore/BSTArray.inl:731
template unsigned int BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::AddUninitialized();

// @f4 0x140c563c0  bscore/BSTArray.inl:1188
template void BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::Clear(bool);

// @f4 0x140c56410  bscore/BSTArray.inl:1452
template void BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::DestructItems(unsigned int, unsigned int);

// @f4 0x140c56550  bscore/BSTArray.inl:1478
template void BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140c56710  bscore/BSTArray.inl:1040
template void BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::Remove(unsigned int, unsigned int);

// @f4 0x140c56980  bscore/BSTArray.inl:380
template bool BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::SetSize(unsigned int);

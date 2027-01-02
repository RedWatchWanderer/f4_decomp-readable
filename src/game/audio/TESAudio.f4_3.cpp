// Functions of game/audio/TESAudio in the original source (src: PDB 1.10.155).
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

// @f4 0x140c93b00  bscore/bstarrayalg.h:197
class BGSMusicType;
template unsigned int Find<BGSMusicType*, ArrayEqualFunctor<BGSMusicType*, BGSMusicType*>, BSTSmallArrayHeapAllocator<16>, BGSMusicType*>(const BSTArray<BGSMusicType*, BSTSmallArrayHeapAllocator<16>>&, BGSMusicType* const&, unsigned int, const ArrayEqualFunctor<BGSMusicType*, BGSMusicType*>&);

// @f4 0x140c96720  bscore/BSTArray.inl:43
template BSTArray<BGSMusicType*, BSTSmallArrayHeapAllocator<16>>::BSTArray();

// @f4 0x140c9a0c0  bscore/BSTArray.inl:584
template unsigned int BSTArray<BGSMusicType*, BSTSmallArrayHeapAllocator<16>>::Add(BGSMusicType* const&);

// @f4 0x140c9a280  bscore/BSTArray.inl:731
template unsigned int BSTArray<BGSMusicType*, BSTSmallArrayHeapAllocator<16>>::AddUninitialized();

// @f4 0x140c9a8f0  bscore/BSTArray.inl:1188
template void BSTArray<BGSMusicType*, BSTSmallArrayHeapAllocator<16>>::Clear(bool);

// @f4 0x140c9c7c0  bscore/BSTArray.inl:1478
template void BSTArray<BGSMusicType*, BSTSmallArrayHeapAllocator<16>>::MoveItems(unsigned int, unsigned int, unsigned int);

// Functions of bsaudio/BSAudioManager in the original source (src: PDB 1.10.155).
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
#include "BSTArray.inl"

// @f4 0x141adb650  bscore/BSTArray.inl:56
template BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>::BSTArray(unsigned int);

// @f4 0x141adb810  bscore/BSTArray.inl:56
class BSGameSound;
template BSTArray<BSGameSound*, BSTSmallArrayHeapAllocator<32>>::BSTArray(unsigned int);

// @f4 0x141ae12f0  bscore/BSTArray.inl:584
template unsigned int BSTArray<BSGameSound*, BSTSmallArrayHeapAllocator<32>>::Add(BSGameSound* const&);

// @f4 0x141ae1640  bscore/BSTArray.inl:731
template unsigned int BSTArray<BSGameSound*, BSTSmallArrayHeapAllocator<32>>::AddUninitialized();

// @f4 0x141ae2010  bscore/BSTArray.inl:1188
template void BSTArray<BSGameSound*, BSTSmallArrayHeapAllocator<32>>::Clear(bool);

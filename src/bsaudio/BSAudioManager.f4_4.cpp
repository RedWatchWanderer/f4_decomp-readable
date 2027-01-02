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

// @f4 0x141ae3320  bscore/BSTArray.inl:481
template const unsigned int& BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>::GetAt(unsigned int) const;

// @f4 0x141ae5100  bscore/BSTArray.inl:1486
template bool BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>::InitialReserve(unsigned int);

// @f4 0x141ae5140  bscore/BSTArray.inl:1486
class BSGameSound;
template bool BSTArray<BSGameSound*, BSTSmallArrayHeapAllocator<32>>::InitialReserve(unsigned int);

// @f4 0x141ae55e0  bscore/BSTArray.inl:1478
template void BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x141ae83f0  bscore/BSTArray.inl:1146
template void BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>::RemoveFast(unsigned int, unsigned int);

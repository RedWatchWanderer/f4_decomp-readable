// Functions of shared/ai/BGSProcedureAcquire in the original source (src: PDB 1.10.155).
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

// @f4 0x1406c3270  bscore/BSTArray.inl:56
class TESFaction;
template BSTArray<TESFaction*, BSTSmallArrayHeapAllocator<1024>>::BSTArray(unsigned int);

// @f4 0x1406c37a0  bscore/BSTArray.inl:1486
template bool BSTArray<TESFaction*, BSTSmallArrayHeapAllocator<1024>>::InitialReserve(unsigned int);

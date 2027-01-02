// Functions of shared/tesforms/world/TESObjectREFR in the original source (src: PDB 1.10.155).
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

// @f4 0x14041af00  bscore/bstarrayalg.h:197
class TBO_InstanceData;
template unsigned int Find<TBO_InstanceData*, ArrayEqualFunctor<TBO_InstanceData*, TBO_InstanceData*>, BSTSmallArrayHeapAllocator<512>, TBO_InstanceData*>(const BSTArray<TBO_InstanceData*, BSTSmallArrayHeapAllocator<512>>&, TBO_InstanceData* const&, unsigned int, const ArrayEqualFunctor<TBO_InstanceData*, TBO_InstanceData*>&);

// @f4 0x14041af60  bscore/bstarrayalg.h:220
template unsigned int Find<TBO_InstanceData*, BSTSmallArrayHeapAllocator<512>, TBO_InstanceData*>(const BSTArray<TBO_InstanceData*, BSTSmallArrayHeapAllocator<512>>&, TBO_InstanceData* const&);

// @f4 0x140424bc0  bscore/BSTArray.inl:43
template BSTArray<TBO_InstanceData*, BSTSmallArrayHeapAllocator<512>>::BSTArray();

// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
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
#include "BSTSmartPointer.h"
#include "BSTArray.inl"

// @f4 0x140ecd650  bscore/bstarrayalg.h:197
class MagicItem;
template unsigned int Find<MagicItem*, ArrayEqualFunctor<MagicItem*, MagicItem*>, BSTSmallArrayHeapAllocator<32>, MagicItem*>(const BSTArray<MagicItem*, BSTSmallArrayHeapAllocator<32>>&, MagicItem* const&, unsigned int, const ArrayEqualFunctor<MagicItem*, MagicItem*>&);

// @f4 0x140ecd6b0  bscore/bstarrayalg.h:220
template unsigned int Find<MagicItem*, BSTSmallArrayHeapAllocator<32>, MagicItem*>(const BSTArray<MagicItem*, BSTSmallArrayHeapAllocator<32>>&, MagicItem* const&);

// @f4 0x140ecd910  bscore/bstarrayalg.h:197
class TESCameraState;
template unsigned int Find<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, TESCameraState const*>, BSTSmallArrayHeapAllocator<104>, TESCameraState const*>(const BSTArray<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>>&, const TESCameraState* const&, unsigned int, const ArrayEqualFunctor<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, TESCameraState const*>&);

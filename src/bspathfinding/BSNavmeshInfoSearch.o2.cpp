// Functions of bspathfinding/BSNavmeshInfoSearch in the original source (src: PDB 1.10.155).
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
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include <atomic>
#include "shared/AStarNode.h"
#include "BSTSmartPointer.h"
#include "BSTSmallArrayHeapAllocator.h"
#include "BSTArray.inl"

// @f4 0x1424fc720  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_BSNavmeshInfo_BSScrapArrayAllocator {
struct Array : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Makes room for `extra` more 8-byte items in a scrap-heap array (BSTArrayBase_SetAllocSize) when its capacity is too small.
void AllocateSufficient_BSNavmeshInfo_BSScrapArrayAllocator(Array* arArray, uint32_t auiNumToAdd)
{
    uint32_t needed = arArray->size + auiNumToAdd;
    uint32_t capacity = arArray->capacity;
    if (needed > capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(arArray);
        BSTArrayBase_SetAllocSize(arArray, functor, capacity, needed, 8);
    }
}
}   // namespace ns_AllocateSufficient_BSNavmeshInfo_BSScrapArrayAllocator

// @f4 0x1424fdce0  bscore/BSTArray.inl:584
class BSNavmeshInfo;
class BSPathingDoor;
template unsigned int BSTArray<AStarNode<BSNavmeshInfo const*, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>>*, BSTSmallArrayHeapAllocator<176>>::Add(AStarNode<BSNavmeshInfo const*, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>>* const&);

// @f4 0x1424fdf10  bscore/BSTArray.inl:731
class BSNavmeshInfo;
class BSPathingDoor;
template unsigned int BSTArray<AStarNode<BSNavmeshInfo const*, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>>*, BSTSmallArrayHeapAllocator<176>>::AddUninitialized();

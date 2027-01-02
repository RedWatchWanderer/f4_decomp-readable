// Functions of shared/tesforms/character/TESQuestTarget in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.inl"

// @f4 0x1405fcb90  bscore/BSTArray.inl:584
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_TESQuestTarget_REF_DATA_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[iindex];
        if (slot) {
            *slot = aValue;
        }
    }
    return iindex;
}

// @f4 0x1405fcbf0  bscore/BSTArray.inl:731
namespace ns_BSTArray_TESQuestTarget_REF_DATA_BSTArrayHeapAllocator_AddUninitialized { struct REF_DATA; }   // TESQuestTarget::REF_DATA
template unsigned int BSTArray<ns_BSTArray_TESQuestTarget_REF_DATA_BSTArrayHeapAllocator_AddUninitialized::REF_DATA*, BSTArrayHeapAllocator>::AddUninitialized();

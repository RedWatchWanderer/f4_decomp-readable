// Functions of bspathfinding/MovementPathManagerAgentStaticAvoider in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x14252f370
namespace ns_BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_Add {
template <unsigned int N> class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heap;
        char local[N];
    };
};

struct NineFloatEntry {
    float values[9];
};

struct NineFloatEntryArray : BSTSmallArrayHeapAllocator<0x24>, BSTArrayBase {
    NineFloatEntry* GetData() {
        return (capacity & 0x80000000) ? reinterpret_cast<NineFloatEntry*>(local) : static_cast<NineFloatEntry*>(heap);
    }

    uint32_t BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_Add(const NineFloatEntry& entry);
};

// Appends a copy of the entry and returns its index.
uint32_t NineFloatEntryArray::BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_Add(const NineFloatEntry& entry) {
    uint32_t currentCapacity = capacity & 0x7FFFFFFF;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x24> > functor(this);
    uint32_t index = AddUninitialized(functor, currentCapacity, sizeof(NineFloatEntry));
    new (GetData() + index) NineFloatEntry(entry);
    return index;
}
}   // namespace ns_BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_Add

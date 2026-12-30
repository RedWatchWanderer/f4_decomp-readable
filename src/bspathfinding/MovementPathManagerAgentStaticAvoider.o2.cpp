// Functions of bspathfinding/MovementPathManagerAgentStaticAvoider in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x14252f370
template <unsigned int N> class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heap;
        char local[N];
    };
};

struct BSPathingAvoidNode {
    float values[9];
};

struct NineFloatEntryArray : BSTSmallArrayHeapAllocator<0x24>, BSTArrayBase {
    BSPathingAvoidNode* GetData() {
        return (capacity & 0x80000000) ? reinterpret_cast<BSPathingAvoidNode*>(local) : static_cast<BSPathingAvoidNode*>(heap);
    }

    uint32_t BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_Add(const BSPathingAvoidNode& entry);
};

// Appends a copy of the entry and returns its index.
uint32_t NineFloatEntryArray::BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_Add(const BSPathingAvoidNode& entry) {
    uint32_t currentCapacity = capacity & 0x7FFFFFFF;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x24> > functor(this);
    uint32_t index = AddUninitialized(functor, currentCapacity, sizeof(BSPathingAvoidNode));
    new (GetData() + index) BSPathingAvoidNode(entry);
    return index;
}

#include "f4_common.h"
#include "BSTArray.h"
struct BSTArrayBase;

// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry_1406fc190
{
    void* value;
};

// BSTArray<PointerEntry_1406fc190, BSTArrayHeapAllocator>
struct PointerEntryArray_1406fc190 : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase*);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray_1406fc190* BSTDefaultBinaryHeap_ctor_BGSProcedureSandbox(PointerEntryArray_1406fc190* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry_1406fc190));
    return array;
}

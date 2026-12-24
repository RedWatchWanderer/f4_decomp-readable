#include "f4_common.h"
#include "BSTArray.h"
struct BSTArrayBase;
struct IAllocatorFunctor;

// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void* BSTArrayBase_ctor(uint32_t*);
bool BSTArrayBase_InitialReserve(uint32_t*,BSTArrayBase::IAllocatorFunctor*,uint32_t,uint32_t);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_NiPointer_BSInstanceTriShape_BSTArrayHeapAllocator_ctor(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((uint32_t*)&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve((uint32_t*)&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}

#include "f4_common.h"
#include "BSTArray.h"
// src: symbol map
struct BSTArrayBase;

struct ArrayPart_141add440
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

struct Array_141add440
{
    uint32_t unk00;
    ArrayPart_141add440 part;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void* BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t capacity, uint32_t elementSize);

Array_141add440* SyncedSeekInfo_ctor(Array_141add440* object, uint32_t capacity)
{
    object->unk00 = 0;
    ArrayPart_141add440* part = &object->part;
    BSTArrayHeapAllocator_ctor(&part->storage);
    BSTArrayBase_ctor(&part->base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(&part->storage);
    BSTArrayBase_InitialReserve(&part->base, &reserve, capacity, sizeof(uint32_t));
    return object;
}

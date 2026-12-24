#include "f4_common.h"
#include "BSTArray.h"
// src: symbol map
struct BSTArrayBase;

struct ArrayPart
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

struct LocalArray
{
    uint32_t unk00;
    ArrayPart part;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void* BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t capacity, uint32_t elementSize);

LocalArray* SyncedSeekInfo_ctor(LocalArray* object, uint32_t capacity)
{
    object->unk00 = 0;
    ArrayPart* part = &object->part;
    BSTArrayHeapAllocator_ctor(&part->storage);
    BSTArrayBase_ctor(&part->base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(&part->storage);
    BSTArrayBase_InitialReserve(&part->base, &reserve, capacity, sizeof(uint32_t));
    return object;
}

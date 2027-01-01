#include "f4_common.h"
#include "BSTArray.h"
// src: symbol map
struct BSTArrayBase;
struct IAllocatorFunctor;

struct ScrapAllocator {
    uint64_t pScrapHeap;
    uint64_t pBuffer;
    uint32_t uiAllocSize;
};

struct Functor {
    void* vtable;
    ScrapAllocator* allocator;
};

struct LocalState {
    Functor functor;
    ScrapAllocator allocator;
    BSTArrayBase array;
};

extern void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void* BSTArrayBase_ctor(BSTArrayBase*);
bool BSTArrayBase_InitialReserve(BSTArrayBase*,BSTArrayBase::IAllocatorFunctor*,uint32_t,uint32_t);
void BSTArrayBase_dtor(BSTArrayBase* array);
void BSScrapArrayAllocator_Deallocate(ScrapAllocator* allocator);
void* FindCollisionObjectBFSRec(void* self, ScrapAllocator* allocator, uint32_t count, uint32_t flags);

void* bhkUtilFunctions_FindCollisionObjectBFS(void* apObject, uint32_t auiMaxLevel)
{
    uint32_t zero = 0;
    LocalState state;

    state.allocator.pScrapHeap = zero;
    state.allocator.pBuffer = zero;
    state.allocator.uiAllocSize = zero;

    BSTArrayBase_ctor(&state.array);

    state.functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    state.functor.allocator = &state.allocator;

    state.array.size = zero;

    BSTArrayBase_InitialReserve(&state.array, (BSTArrayBase::IAllocatorFunctor*)&state.functor, zero + 0x20, zero + 0x10);

    void* result = FindCollisionObjectBFSRec(apObject, &state.allocator, auiMaxLevel, zero);

    if (state.allocator.pBuffer != zero) {
        BSScrapArrayAllocator_Deallocate(&state.allocator);
        state.array.size = zero;
    }

    BSTArrayBase_dtor(&state.array);

    return result;
}

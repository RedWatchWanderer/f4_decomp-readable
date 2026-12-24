#include "f4_common.h"
#include "BSTArray.h"
// src: symbol map
struct BSTArrayBase;
struct IAllocatorFunctor;

struct ScrapAllocator_141d8d980 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

struct Functor_141d8d980 {
    void* vtable;
    ScrapAllocator_141d8d980* allocator;
};

struct LocalState_141d8d980 {
    Functor_141d8d980 functor;
    ScrapAllocator_141d8d980 allocator;
    BSTArrayBase array;
};

extern void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void* BSTArrayBase_ctor(BSTArrayBase*);
bool BSTArrayBase_InitialReserve(BSTArrayBase*,BSTArrayBase::IAllocatorFunctor*,uint32_t,uint32_t);
void BSTArrayBase_dtor(BSTArrayBase* array);
void BSScrapArrayAllocator_Deallocate(ScrapAllocator_141d8d980* allocator);
void* FindCollisionObjectBFSRec(void* self, ScrapAllocator_141d8d980* allocator, uint32_t count, uint32_t flags);

void* bhkUtilFunctions_FindCollisionObjectBFS(void* self, uint32_t count)
{
    uint32_t zero = 0;
    LocalState_141d8d980 state;

    state.allocator.unk00 = zero;
    state.allocator.unk08 = zero;
    state.allocator.unk10 = zero;

    BSTArrayBase_ctor(&state.array);

    state.functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    state.functor.allocator = &state.allocator;

    state.array.size = zero;

    BSTArrayBase_InitialReserve(&state.array, (BSTArrayBase::IAllocatorFunctor*)&state.functor, zero + 0x20, zero + 0x10);

    void* result = FindCollisionObjectBFSRec(self, &state.allocator, count, zero);

    if (state.allocator.unk08 != zero) {
        BSScrapArrayAllocator_Deallocate(&state.allocator);
        state.array.size = zero;
    }

    BSTArrayBase_dtor(&state.array);

    return result;
}

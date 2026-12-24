// Functions of bspathfinding/BSPathingAvoidNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x142519a90
namespace ns_BSPathingAvoidNodeArray_Clone {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

struct ChildList;
void BSTArrayHeapAllocator_ctor(ChildList* list);
void BSTArrayBase_ctor(void* base);

// A heap-allocated BSTArray with a trailing counter.  src: modding community (BSTArray)
struct ChildList {
    ChildList() {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(&size);
        count = 0;
    }

    void* data;
    uint32_t capacity;
    uint32_t unk0c;
    uint32_t size;
    uint32_t unk14;
    uint32_t count;
    uint32_t unk1c;
};

struct ChildOwner;
void BSTArray_CopyTo_BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator(ChildOwner* owner, ChildList* list);

// Creates a child list and registers it with owner.
ChildList* BSPathingAvoidNodeArray_Clone(ChildOwner* owner) {
    void* memory = GetMemoryManager().Allocate(sizeof(ChildList), 0, false);
    ChildList* list = memory ? new (memory) ChildList() : 0;
    BSTArray_CopyTo_BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator(owner, list);
    return list;
}
}   // namespace ns_BSPathingAvoidNodeArray_Clone

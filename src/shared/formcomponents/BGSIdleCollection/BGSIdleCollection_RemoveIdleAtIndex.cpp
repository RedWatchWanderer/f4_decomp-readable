#include "f4_common.h"
#include <string.h>

extern __declspec(thread) uint32_t etMemContextS_2;

// The engine heap.  src: modding community (MemoryManager)
class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline void* operator new[](size_t size, MemoryManager& manager)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&manager, &MemoryManager_Instance_uiinitFence);
    }
    return manager.Allocate(size, 0, false);
}

inline void operator delete[](void* block, MemoryManager& manager)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&manager, &MemoryManager_Instance_uiinitFence);
    }
    manager.Deallocate(block, false);
}

struct Unknown1401406e0ContextScope {
    Unknown1401406e0ContextScope(uint32_t value) : saved(etMemContextS_2) { etMemContextS_2 = value; }
    ~Unknown1401406e0ContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

class Unknown1401406e0Item;

class Unknown1401406e0 {
public:
    void* unk00;
    uint8_t unk08;
    uint8_t unk09;
    Unknown1401406e0Item** unk10;

    void BGSIdleCollection_RemoveIdleAtIndex(uint32_t index);
};

// Removes the entry at index from the pointer array, reallocating the array one smaller.
void Unknown1401406e0::BGSIdleCollection_RemoveIdleAtIndex(uint32_t index)
{
    Unknown1401406e0ContextScope context(0x62);
    if (index < unk09) {
        if (unk09 == 1) {
            Unknown1401406e0Item** old = unk10;
            unk09 = 0;
            operator delete[](old, MemoryManager_Instance_cbuffer);
            unk10 = nullptr;
        } else {
            --unk09;
            Unknown1401406e0Item** items = new (MemoryManager_Instance_cbuffer) Unknown1401406e0Item*[unk09];
            int32_t before = index;
            if (before > 0) {
                memcpy(items, unk10, before * sizeof(Unknown1401406e0Item*));
            }
            int32_t after = unk09 - index;
            if (after > 0) {
                memcpy(&items[index], &unk10[index + 1], after * sizeof(Unknown1401406e0Item*));
            }
            operator delete[](unk10, MemoryManager_Instance_cbuffer);
            unk10 = items;
        }
    }
}


#include <stddef.h>
#include <string.h>

struct MemoryHeap;
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, unsigned*);
void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);
MemoryHeap* MemoryHeap_ctor_bool(void*, size_t, size_t, const char*, bool, bool);
MemoryHeap* ZeroOverheadHeap_ctor(void*, size_t, const char*, bool);

struct MemoryManager {
    unsigned short flags;
    unsigned short iNumHeaps;
    unsigned short iNumPhysicalHeaps;
    MemoryHeap** ppHeaps;
    MemoryHeap** pAllowOtherContextAllocs;
    MemoryHeap* contexts[127];
};

static inline void* allocateHeapMemory(MemoryManager& heap, size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&heap, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&heap, size, 0, false);
}

inline void* operator new[](size_t size, MemoryManager& heap)
{
    return allocateHeapMemory(heap, size);
}

void MemoryManager_SpecifyMemoryLayout(MemoryManager* manager)
{
    memset(manager->contexts, 0, sizeof(manager->contexts));
    manager->iNumHeaps = 3;
    manager->ppHeaps = new (MemoryManager_Instance_cbuffer) MemoryHeap*[manager->iNumHeaps];

    void* memory = allocateHeapMemory(MemoryManager_Instance_cbuffer, 0x2b0);
    manager->ppHeaps[0] = memory ? MemoryHeap_ctor_bool(memory, 0x80000000, 0x5500000, "Default Heap", false, true) : 0;
    manager->contexts[2] = manager->ppHeaps[0];

    memory = allocateHeapMemory(MemoryManager_Instance_cbuffer, 0x38);
    manager->ppHeaps[1] = memory ? ZeroOverheadHeap_ctor(memory, 0x200000, "Static Heap", false) : 0;
    manager->contexts[1] = manager->ppHeaps[1];
    manager->contexts[99] = manager->ppHeaps[1];
    manager->contexts[3] = manager->ppHeaps[1];

    memory = allocateHeapMemory(MemoryManager_Instance_cbuffer, 0x2b0);
    manager->ppHeaps[2] = memory ? MemoryHeap_ctor_bool(memory, 0x20000000, 0x200000, "File Heap", false, true) : 0;
    manager->contexts[9] = manager->ppHeaps[2];
    manager->contexts[79] = manager->ppHeaps[2];
    manager->contexts[80] = manager->ppHeaps[2];
    manager->contexts[78] = manager->ppHeaps[2];
    manager->contexts[77] = manager->ppHeaps[2];
    manager->contexts[9] = manager->ppHeaps[2];
    manager->contexts[14] = manager->ppHeaps[2];
    manager->contexts[10] = manager->ppHeaps[2];
    manager->contexts[16] = manager->ppHeaps[2];
    manager->contexts[103] = manager->ppHeaps[2];
    manager->contexts[98] = manager->ppHeaps[2];
    manager->contexts[95] = manager->ppHeaps[2];
    manager->contexts[97] = manager->ppHeaps[2];
    manager->contexts[108] = manager->ppHeaps[2];
    manager->contexts[100] = manager->ppHeaps[2];
    manager->contexts[88] = manager->ppHeaps[2];
    manager->contexts[105] = manager->ppHeaps[2];
    manager->contexts[104] = manager->ppHeaps[2];
    manager->contexts[115] = manager->ppHeaps[2];
    manager->contexts[82] = manager->ppHeaps[2];
    manager->contexts[81] = manager->ppHeaps[2];
    manager->contexts[67] = manager->ppHeaps[2];
    manager->contexts[70] = manager->ppHeaps[2];
    manager->contexts[68] = manager->ppHeaps[2];
    manager->contexts[71] = manager->ppHeaps[2];
    manager->contexts[72] = manager->ppHeaps[2];
    manager->contexts[73] = manager->ppHeaps[2];
    manager->contexts[75] = manager->ppHeaps[2];
    manager->iNumPhysicalHeaps = 0;
}

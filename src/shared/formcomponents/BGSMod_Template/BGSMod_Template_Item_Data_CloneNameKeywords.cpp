#include "f4_common.h"

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

inline void* Allocate_1400504d0(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

void* operator new[](size_t size)
{
    return Allocate_1400504d0(size);
}

struct PointerArray_1400504d0
{
    char pad00[0x18];
    void** data;        // 0x18
    char pad20[8];
    uint8_t count;      // 0x28

    void BGSMod_Template_Item_Data_CloneNameKeywords();
};

// Reallocates the pointer array and copies the old contents into it.
void PointerArray_1400504d0::BGSMod_Template_Item_Data_CloneNameKeywords()
{
    if (count)
    {
        void** old = data;
        data = new void*[count];
        for (uint32_t i = 0; i < count; ++i)
            data[i] = old[i];
    }
}

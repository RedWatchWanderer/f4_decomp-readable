#include "f4_common.h"
#include "MemoryManager.h"

inline void* LocalAllocate(size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

void* operator new[](size_t size)
{
    return LocalAllocate(size);
}

struct Data
{
    char pad00[0x18];
    void** pNameKeywordA;        // 0x18
    char pad20[8];
    uint8_t cKeywords;      // 0x28

    void BGSMod_Template_Item_Data_CloneNameKeywords();
};

// Reallocates the pointer array and copies the old contents into it.
void Data::BGSMod_Template_Item_Data_CloneNameKeywords()
{
    if (cKeywords)
    {
        void** pkws = pNameKeywordA;
        pNameKeywordA = new void*[cKeywords];
        for (uint32_t i = 0; i < cKeywords; ++i)
            pNameKeywordA[i] = pkws[i];
    }
}

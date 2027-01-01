#include "f4_common.h"
#include "MemoryManager.h"

inline void* operator new[](size_t n)
{
    return MemoryManager::Instance().Allocate(n, 0, false);
}

void BSBitFieldHeapAllocator_Allocate(void** self, unsigned int auiNewSize)
{
    void* old = *self;
    MemoryManager::Instance().Deallocate(old, false);
    *self = 0;
    *self = new int[auiNewSize];
}

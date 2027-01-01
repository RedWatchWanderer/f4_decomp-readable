#include "f4_common.h"
#include "MemoryManager.h"

inline void* operator new[](size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

inline void operator delete[](void*)
{
}

struct Slot
{
    uint64_t value;
    Slot() : value(0) {}
    ~Slot() {}
};

// Allocates and zero-initialises an array of slots.
Slot* NiTNewInterface_NiPointer_NiTransformController_Allocate(uint32_t uiNumElements)
{
    return new Slot[uiNumElements];
}

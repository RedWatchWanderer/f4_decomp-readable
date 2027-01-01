#include "f4_common.h"
#include <memory>
#include "MemoryManager.h"

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
};

inline void* operator new(size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

// Allocates raw storage for a number of elements.
Element* std_Allocate_lambda_a3113fde(size_t _Count)
{
    std::allocator<Element> allocator;
    return allocator.allocate(_Count);
}

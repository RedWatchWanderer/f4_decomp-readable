#include "f4_common.h"
#include <memory>
#include "NewOverloads.h"

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
};

// Allocates raw storage for a number of elements.
Element* std_Allocate_lambda_a3113fde(size_t _Count)
{
    std::allocator<Element> allocator;
    return allocator.allocate(_Count);
}

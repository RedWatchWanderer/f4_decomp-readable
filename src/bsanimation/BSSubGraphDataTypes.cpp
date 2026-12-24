// Functions of bsanimation/BSSubGraphDataTypes in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string>
#include <vector>
#include <ostream>

// @f4 0x1414a5ba0
namespace ns_SubgraphHandle_ctor_BSSubGraphDataTypes {
struct Pointer {
    void* ptr;
};

Pointer* SubgraphHandle_ctor_BSSubGraphDataTypes(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_SubgraphHandle_ctor_BSSubGraphDataTypes

// @f4 0x1414a5bc0
namespace ns_SubgraphHandle_ctor_uint64 {
void* SubgraphHandle_ctor_uint64(void** self, void* value) { *self = value; return self; }
}   // namespace ns_SubgraphHandle_ctor_uint64

// @f4 0x1414a5bd0
namespace ns_SubgraphIdentifier_ctor_BSSubGraphDataTypes {
struct Pointer {
    void* ptr;
};

Pointer* SubgraphIdentifier_ctor_BSSubGraphDataTypes(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_SubgraphIdentifier_ctor_BSSubGraphDataTypes

// @f4 0x1414a5bf0
namespace ns_SubgraphIdentifier_ctor_uint64 {
unsigned __int64* SubgraphIdentifier_ctor_uint64(unsigned __int64* destination, unsigned __int64 value)
{
    *destination = value;
    return destination;
}
}   // namespace ns_SubgraphIdentifier_ctor_uint64

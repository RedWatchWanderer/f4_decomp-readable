// Functions of bsanimation/BSSubGraphDataTypes in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string>
#include <vector>
#include <ostream>

// @f4 0x1414a5ba0
namespace ns_SubgraphHandle_ctor_void {
struct Pointer {
    void* ptr;
};

Pointer* SubgraphHandle_ctor_void(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_SubgraphHandle_ctor_void

// @f4 0x1414a5bc0
namespace ns_SubgraphHandle_ctor_u_int64 {
void* SubgraphHandle_ctor_u_int64(void** self, void* value) { *self = value; return self; }
}   // namespace ns_SubgraphHandle_ctor_u_int64

// @f4 0x1414a5bd0
namespace ns_SubgraphIdentifier_ctor_void {
struct Pointer {
    void* ptr;
};

Pointer* SubgraphIdentifier_ctor_void(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_SubgraphIdentifier_ctor_void

// @f4 0x1414a5bf0
namespace ns_SubgraphIdentifier_ctor_u_int64 {
unsigned __int64* SubgraphIdentifier_ctor_u_int64(unsigned __int64* destination, unsigned __int64 value)
{
    *destination = value;
    return destination;
}
}   // namespace ns_SubgraphIdentifier_ctor_u_int64

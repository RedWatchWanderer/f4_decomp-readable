// Functions of shared/ai/PackageDataPatrol in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140723b50
namespace ns_PatrolRefData_Compare {
extern "C" bool PackageEventAction_Compare(void* self, void* other);

extern "C" bool PatrolRefData_Compare(void* self, void* other)
{
    uint8_t* a = reinterpret_cast<uint8_t*>(self);
    uint8_t* b = reinterpret_cast<uint8_t*>(other);
    if (PackageEventAction_Compare(a + 8, b + 8)) {
        return true;
    }
    float lhs = *reinterpret_cast<float*>(a);
    float rhs = *reinterpret_cast<float*>(b);
    if (lhs != rhs) {
        return true;
    }
    return false;
}
}   // namespace ns_PatrolRefData_Compare

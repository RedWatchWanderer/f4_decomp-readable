// Functions of Umbra/KDTraversal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x142904a30
namespace ns_Umbra_KDTraversal_Umbra_TraverseFilter_Umbra_NoUserData_getTree {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* Umbra_KDTraversal_Umbra_TraverseFilter_Umbra_NoUserData_getTree(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_Umbra_KDTraversal_Umbra_TraverseFilter_Umbra_NoUserData_getTree

// @f4 0x142904b00
namespace ns_Umbra_KDTraversal_Umbra_TraverseFilter_Umbra_NoUserData_init {
struct Object {
    char pad00[8];
    char member[0x678];  // 008
    bool ready;          // 680
};
void Umbra_KDTraverseStack_Umbra_NoUserData_init(void* member);

// Runs Umbra_KDTraverseStack_Umbra_NoUserData_init on the member at +8 and marks the object ready.
void Umbra_KDTraversal_Umbra_TraverseFilter_Umbra_NoUserData_init(Object* object)
{
    Umbra_KDTraverseStack_Umbra_NoUserData_init(object->member);
    object->ready = true;
}
}   // namespace ns_Umbra_KDTraversal_Umbra_TraverseFilter_Umbra_NoUserData_init

// @f4 0x142904b20
namespace ns_Umbra_KDTraversal_MultiPointTraverse_init {
uint64_t Umbra_KDTraverseStack_unsigned_int_init(uint64_t);

uint64_t Umbra_KDTraversal_MultiPointTraverse_init(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg4);
    *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg4 + 0x8);
    *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x8) = value3;
    const uint64_t callResult1 = Umbra_KDTraverseStack_unsigned_int_init((arg1 + 16));
    *reinterpret_cast<uint8_t*>(arg1 + 0x688) = 1;
    return callResult1;
}
}   // namespace ns_Umbra_KDTraversal_MultiPointTraverse_init

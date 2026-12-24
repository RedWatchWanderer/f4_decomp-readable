// Functions of Umbra/ClusterNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include <stdint.h>

// @f4 0x1428a3cd0
namespace ns_Umbra_ClusterNode_getBounds {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* Umbra_ClusterNode_getBounds(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_Umbra_ClusterNode_getBounds

// @f4 0x1428a41c0
namespace ns_Umbra_ClusterNode_getLastPortal {
struct S1428a41c0 { int v00; int v04; };
int Umbra_ClusterNode_getLastPortal(S1428a41c0* self) { return self->v04 + self->v00; }
}   // namespace ns_Umbra_ClusterNode_getLastPortal

// Functions of Umbra/FloatList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <algorithm>

// @f4 0x1428aecc0
namespace ns_Umbra_FloatList_getSize {
struct Node {
    uint64_t unk00;
    int32_t value;
    uint32_t next;
};

uint64_t Umbra_FloatList_getSize(Node* __restrict node)
{
    int32_t* nextPtr;
    int32_t value;
    int32_t* valuePtr;
    Node* q = !node ? node : (Node*)(((uintptr_t)node + 7) & ~(uintptr_t)7);
    valuePtr = &q->value;
    value = *valuePtr;
    nextPtr = (int32_t*)(((uint8_t*)q) + 0xc);
    if (*nextPtr <= value) {
        valuePtr = nextPtr;
    }
    return (uint32_t)(*valuePtr);
}
}   // namespace ns_Umbra_FloatList_getSize

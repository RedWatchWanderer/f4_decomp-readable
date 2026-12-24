// Functions of Havok/physics/physics/dynamics/solver/mxjacobiansorter/hknpMxJacobianSorter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x1419d2820
namespace ns_hknpMxJacobianSorter_getJacobianLocation_hknpMxJacobianSorter {
struct ArenaBlock {
    uint64_t unk00;
    char* data;
    int32_t offset;
    int32_t count;
};

struct ArenaOwner {
    uint8_t unk000[0x810];
    ArenaBlock* block;
};

void* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(ArenaBlock* block);

int hknpMxJacobianSorter_getJacobianLocation_hknpMxJacobianSorter(ArenaOwner* owner, int unused, void** out1, void** out2)
{
    ArenaBlock* block = owner->block;
    int32_t offset = block->offset;
    void* result;
    if (offset + 0x150 <= 0xfe0)
        result = block->data + 0x20 + offset;
    else
        result = hkBlockStreamBase_Writer_allocateAndAccessNewBlock(block);

    *out1 = result;
    *out2 = result;

    ArenaBlock* block2 = owner->block;
    block2->offset += 0x150;
    ++block2->count;
    return 0;
}
}   // namespace ns_hknpMxJacobianSorter_getJacobianLocation_hknpMxJacobianSorter

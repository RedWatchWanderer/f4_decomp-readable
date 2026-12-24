// Functions of Umbra/ReceiverMask in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <algorithm>
#include <emmintrin.h>

// @f4 0x1428ada60
namespace ns_Umbra_ReceiverMask_getClampedRect {
// Projects a normalised-device-space box (min/max corners in [-1, 1]) onto a 128 x 128 raster: the covered
// pixel rectangle is clamped to the raster and the near depth is mapped to 16 bits. False when the rectangle
// is empty or the box lies behind the near plane. Real name unknown.
class Raster {
public:
    bool Umbra_ReceiverMask_getClampedRect(int& riLeft, int& riBottom, int& riRight, int& riTop, int& riDepth,
                       const float* apMin, const float* apMax);
};

bool Raster::Umbra_ReceiverMask_getClampedRect(int& riLeft, int& riBottom, int& riRight, int& riTop, int& riDepth,
                                    const float* apMin, const float* apMax)
{
    riLeft = (int)((apMin[0] + 1.0f) * 0.5f * 128.0f);
    riLeft = std::max(riLeft, 0);
    riTop = (int)((apMin[1] + 1.0f) * 0.5f * 128.0f);
    riTop = std::max(riTop, 0);
    riRight = 1 - (int)((apMax[0] + 1.0f) * -0.5f * 128.0f);
    riRight = std::min(riRight, 128);
    riBottom = 1 - (int)((apMax[1] + 1.0f) * -0.5f * 128.0f);
    riBottom = std::min(riBottom, 128);
    if (riLeft >= riRight || riTop >= riBottom || apMax[2] < 0.0f)
        return false;
    riDepth = 1 - (int)(apMax[2] * -65534.0f);
    riDepth = std::min(riDepth, 0xffff);
    return true;
}
}   // namespace ns_Umbra_ReceiverMask_getClampedRect

// @f4 0x1428aeb30
namespace ns_Umbra_ReceiverMask_getPtr {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* Umbra_ReceiverMask_getPtr(UnkObject* self) {
    return &self->unk30;
}
}   // namespace ns_Umbra_ReceiverMask_getPtr

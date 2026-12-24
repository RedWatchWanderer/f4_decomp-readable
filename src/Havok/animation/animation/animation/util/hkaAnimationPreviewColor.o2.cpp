// Functions of Havok/animation/animation/animation/util/hkaAnimationPreviewColor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f9e4d0
namespace ns_hkaAnimationPreviewColorContainer_newPreviewColor {
struct IntArray {
    int32_t* data;
    uint32_t unk08;
    uint32_t unk0c;
};

struct IntArrayOwner {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, IntArray* array, uint32_t allocatorTag);

void hkaAnimationPreviewColorContainer_newPreviewColor(IntArrayOwner* owner, int32_t value)
{
    IntArray* array = (IntArray*)&owner->unk10;

    if (array->unk08 == (array->unk0c & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 4);

    array->data[(int64_t)(int32_t)array->unk08] = value;
    array->unk08++;
}
}   // namespace ns_hkaAnimationPreviewColorContainer_newPreviewColor

// Functions of gamebryo/corelibs/nimain/NiColorExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141bd0f60
namespace ns_NiColorExtraData_IsEqual {
struct TargetStruct
{
    uint8_t unk00[0x18];
    float field_18;
    float field_1c;
    float field_20;
    float field_24;
};

extern "C" bool NiColorExtraData_IsEqual(const TargetStruct* self, const TargetStruct* other)
{
    if (other != nullptr &&
        self->field_18 == other->field_18 &&
        self->field_1c == other->field_1c &&
        self->field_20 == other->field_20 &&
        self->field_24 == other->field_24)
    {
        return true;
    }
    return false;
}
}   // namespace ns_NiColorExtraData_IsEqual

// Functions of game/interface/hud/HUDNotificationEvents in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140a64350
namespace ns_ExperienceMeterDisplayData_operator_eq {
struct TargetStruct
{
    uint32_t unk00;
    float unk04;
    uint8_t unk08;
    uint8_t unk09;
};

extern "C" bool ExperienceMeterDisplayData_operator_eq(TargetStruct* self, TargetStruct* val)
{
    if (self->unk00 == val->unk00)
    {
        if (self->unk04 == val->unk04)
        {
            if (self->unk08 == val->unk08)
            {
                if (self->unk09 != 0)
                {
                    return true;
                }
            }
        }
    }

    return false;
}
}   // namespace ns_ExperienceMeterDisplayData_operator_eq

// @f4 0x140a64420
namespace ns_ExperienceModelData_operator_eq {
extern "C" bool XPChangeData_operator_eq(void* self, void* other);

struct Cls {
    uint8_t unk00[0x10];
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
};

extern "C" bool ExperienceModelData_operator_eq(Cls* self, Cls* other)
{
    if (XPChangeData_operator_eq(self, other) &&
        self->f10 == other->f10 &&
        self->f14 == other->f14 &&
        self->f18 == other->f18 &&
        self->f1c == other->f1c &&
        self->f20 == other->f20 &&
        self->f24 == other->f24) {
        return true;
    }
    return false;
}
}   // namespace ns_ExperienceModelData_operator_eq

// Functions of game/interface/hud/XPChangeData in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140ae5790
namespace ns_XPChangeData_operator_eq {
struct TargetStruct
{
    uint32_t unk00;
    float unk04;
    float unk08;
    uint8_t unk0c;
};

extern "C" bool XPChangeData_operator_eq(TargetStruct* self, TargetStruct* val)
{
    if (self->unk00 == val->unk00)
    {
        if (self->unk04 == val->unk04)
        {
            if (self->unk08 == val->unk08)
            {
                if (self->unk0c == val->unk0c)
                {
                    return true;
                }
            }
        }
    }

    return false;
}
}   // namespace ns_XPChangeData_operator_eq

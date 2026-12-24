// Functions of Havok/physics/physics/extensions/vehicle/driverinput/default/hknpVehicleDefaultAnalogDriverInput in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141f95c90
namespace ns_hknpVehicleDefaultAnalogDriverInput_calcBrakeInput {
struct FlagHolder
{
    uint8_t unk00[0x118];
    uint8_t flag118;
};

struct FlagHolder2
{
    uint8_t unk00[0x1C];
    uint8_t flag1C;
};

struct ValueHolder
{
    uint8_t unk00[0x14];
    float value14;
};


float hknpVehicleDefaultAnalogDriverInput_calcBrakeInput(FlagHolder2* a, void* unused, FlagHolder* b, ValueHolder* c)
{
    float result;
    if (b->flag118 != 0 && a->flag1C != 0)
        result = -c->value14;
    else
        result = c->value14;

    if (result < 0.0f)
        result = 0.0f;

    return result;
}
}   // namespace ns_hknpVehicleDefaultAnalogDriverInput_calcBrakeInput

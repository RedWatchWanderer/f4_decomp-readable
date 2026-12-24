// Functions of shared/tesforms/gameplay/BGSSoundCategory in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1404bd8e0
namespace ns_BGSSoundCategory_SetMinFrequencyMult {
extern float real_3f800000;
extern float real_3dcccccd;

struct Object
{
    uint8_t unknown000[0x5c];
    float value;
};

void BGSSoundCategory_SetMinFrequencyMult(Object* object, float value)
{
    if (value > real_3f800000)
    {
        object->value = real_3f800000;
        return;
    }
    if (value < real_3dcccccd)
    {
        object->value = real_3dcccccd;
        return;
    }
    object->value = value;
}
}   // namespace ns_BGSSoundCategory_SetMinFrequencyMult

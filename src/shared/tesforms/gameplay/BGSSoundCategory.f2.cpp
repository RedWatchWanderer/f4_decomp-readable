// Functions of shared/tesforms/gameplay/BGSSoundCategory in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1404bd8e0
extern float real_3f800000;
extern float real_3dcccccd;

struct BGSSoundCategory
{
    uint8_t unknown000[0x5c];
    float fMinFrequencyMult;
};

void BGSSoundCategory_SetMinFrequencyMult(BGSSoundCategory* object, float value)
{
    if (value > real_3f800000)
    {
        object->fMinFrequencyMult = real_3f800000;
        return;
    }
    if (value < real_3dcccccd)
    {
        object->fMinFrequencyMult = real_3dcccccd;
        return;
    }
    object->fMinFrequencyMult = value;
}

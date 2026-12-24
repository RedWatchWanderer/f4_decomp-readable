// Functions of shared/tesforms/world/BGSShaderParticleGeometryData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x140390a60
namespace ns_BSParticleShaderCubeEmitter_SetDensity {
extern "C" {
    extern float real_42200000;
}

struct TargetStruct {
    uint8_t unk00[0xf60];
    float value;
};

extern "C" void BSParticleShaderCubeEmitter_SetDensity(TargetStruct* self, float val)
{
    float threshold = real_42200000;
    if (val < threshold)
    {
        self->value = val;
        return;
    }

    self->value = threshold;
}
}   // namespace ns_BSParticleShaderCubeEmitter_SetDensity

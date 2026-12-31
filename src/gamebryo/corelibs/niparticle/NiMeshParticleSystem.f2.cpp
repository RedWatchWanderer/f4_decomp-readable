// Functions of gamebryo/corelibs/niparticle/NiMeshParticleSystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x142af2680  gamebryo/corelibs/nimain/NiQuaternion.inl:220
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiMeshParticleSystem {
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiMeshParticleSystem;

void init_ISQRT_ADDITIVE_CONSTANT_NiMeshParticleSystem()
{
    float val1 = 0.959066f;
    float val2 = 1.000311f;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiMeshParticleSystem = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiMeshParticleSystem

// @f4 0x142af26a0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
// ISQRT_FACTOR for NiMeshParticleSystem // src: PDB 1.10.155
extern float ISQRT_FACTOR_NiMeshParticleSystem;

void init_ISQRT_FACTOR_NiMeshParticleSystem()
{
    ISQRT_FACTOR_NiMeshParticleSystem = -0.5f / (sqrtf(0.959066f) * 0.959066f) * 1.000311f;
}

// BSParticleShaderCubeEmitter: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSParticleShaderCubeEmitter
{
    char pad00[0xf58];
    float fRotation;   // 0xf58
    float fRotationVelocity;   // 0xf5c
    float fDensity;   // 0xf60
    float fEnvCubeSize;   // 0xf64
    char padf68[0x1e8];
};   // 0x1150
}

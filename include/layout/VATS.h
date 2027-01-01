// VATS: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/NiPointer_BSLight.h"
#include "layout/NiPointer_Projectile.h"

namespace layout {
struct VATS
{
    char pad00[0x40];
    int eMode;   // 0x40
    char pad44[0x24];
    float fFakeShotCounter;   // 0x68
    char pad6c[0xc];
    NiPointer_BSLight spVATSLight;   // 0x78
    char pad80[0x28];
    NiPointer_Projectile spPredictionProjectile;   // 0xa8
    char padb0[0x18];
    bool bProjectileNearTarget;   // 0xc8
    char padc9[0xf];
};   // 0xd8
}

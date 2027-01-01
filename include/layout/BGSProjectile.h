// BGSProjectile: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BGSProjectileData.h"

namespace layout {
struct BGSProjectile
{
    char pad00[0xc0];
    BGSProjectileData Data;   // 0xc0
    char pad150[0x38];
};   // 0x188
}

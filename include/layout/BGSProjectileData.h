// BGSProjectileData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

class BGSCollisionLayer;

namespace layout {
struct BGSProjectileData
{
    unsigned int iFlags;   // 0x00
    char pad04[0x20];
    float fExplosionTimer;   // 0x24
    char pad28[0x10];
    float fMuzzleFlashDuration;   // 0x38
    char pad3c[0x3c];
    ::BGSCollisionLayer* pCollisionLayer;   // 0x78
    char pad80[0x10];
};   // 0x90
}

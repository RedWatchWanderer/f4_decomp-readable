// ActorValueInfo: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct ActorValueInfo
{
    char pad00[0x16c];
    unsigned int uFlags;   // 0x16c
    int eAVType;   // 0x170
    char pad174[0x4];
    unsigned int uiEnumCount;   // 0x178
    char pad17c[0x14];
};   // 0x190
}

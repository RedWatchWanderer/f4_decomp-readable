// BSPathingActorAttributes: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSPathingActorAttributes
{
    float fRadius;   // 0x00
    char pad04[0x14];
    unsigned int uiData;   // 0x18
    unsigned char ucTraversalFlags;   // 0x1c
    char pad1d[0x3];
};   // 0x20
}

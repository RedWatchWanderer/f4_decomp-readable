// PART_DATA: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct PART_DATA
{
    char pad00[0x48];
    float fOnCrippleGenericDebrisScale;   // 0x48
    char pad4c[0x4f];
    unsigned char cOnCrippleGenericDebrisCount;   // 0x9b
    char pad9c[0xc];
};   // 0xa8
}

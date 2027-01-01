// RACE_DATA: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct RACE_DATA
{
    char pad00[0x20];
    int iFlags;   // 0x20
    char pad24[0x34];
    unsigned int uiFlags2;   // 0x58
    char pad5c[0xa4];
};   // 0x100
}

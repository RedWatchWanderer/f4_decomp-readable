// HackingGame::WordMapping: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct HackingGame_WordMapping
{
    char pad00[0x8];
    unsigned int uiPosition;   // 0x08
    bool bRemoved;   // 0x0c
    char pad0d[0x3];
};   // 0x10
}

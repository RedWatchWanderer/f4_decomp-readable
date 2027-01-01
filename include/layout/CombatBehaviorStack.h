// CombatBehaviorStack: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct CombatBehaviorStack
{
    unsigned char* pBuffer;   // 0x00
    char pad08[0x4];
    unsigned int uiSize;   // 0x0c
};   // 0x10
}

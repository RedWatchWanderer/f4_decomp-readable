// ACTOR_BASE_DATA: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct ACTOR_BASE_DATA
{
    int iActorBaseFlags;   // 0x00
    short sXPValueOffset;   // 0x04
    unsigned short sLevel;   // 0x06
    unsigned short usCalcLevelMin;   // 0x08
    unsigned short usCalcLevelMax;   // 0x0a
    unsigned short usBaseDisposition;   // 0x0c
    unsigned short sTemplateUseFlags;   // 0x0e
    char pad10[0x4];
};   // 0x14
}

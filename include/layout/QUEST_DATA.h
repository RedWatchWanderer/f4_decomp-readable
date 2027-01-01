// QUEST_DATA: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct QUEST_DATA
{
    char pad00[0x4];
    unsigned short usFlags;   // 0x04
    char pad06[0x1];
    unsigned char ucQuestType;   // 0x07
};   // 0x8
}

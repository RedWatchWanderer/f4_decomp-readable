// TESQuest: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSTArray_BGSBaseAlias.h"
#include "layout/QUEST_DATA.h"

namespace layout {
struct TESQuest
{
    char pad00[0x70];
    BSTArray_BGSBaseAlias pAliasesA;   // 0x70
    char pad88[0x68];
    QUEST_DATA data;   // 0xf0
    char padf8[0x1f8];
};   // 0x2f0
}

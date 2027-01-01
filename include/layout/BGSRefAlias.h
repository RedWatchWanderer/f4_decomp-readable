// BGSRefAlias: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BGSRefAlias_GenericFillData.h"

namespace layout {
struct BGSRefAlias
{
    char pad00[0x20];
    unsigned short eFillType;   // 0x20
    char pad22[0x6];
    BGSRefAlias_GenericFillData FillData;   // 0x28
    char pad40[0x8];
};   // 0x48
}

// BGSMod::Attachment::Mod: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct Attachment_Mod
{
    char pad00[0x10];
    unsigned int iFormFlags;   // 0x10
    char pad14[0xae];
    unsigned char cTargetFormType;   // 0xc2
    unsigned char cMaxRank;   // 0xc3
    unsigned char cLvlsPerTierScaledOffset;   // 0xc4
    char padc5[0x3];
};   // 0xc8
}

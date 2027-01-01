// BGSMod::ObjectIndexData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BGSMod_ObjectIndexData
{
    unsigned int uiObjectID;   // 0x00
    unsigned char ucIndex;   // 0x04
    unsigned char ucRank;   // 0x05
    unsigned char bDisabled;   // 0x06
    char pad07[0x1];
};   // 0x8
}

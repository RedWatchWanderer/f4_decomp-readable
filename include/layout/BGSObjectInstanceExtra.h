// BGSObjectInstanceExtra: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSTDataBuffer;

struct BGSObjectInstanceExtra
{
    char pad00[0x12];
    unsigned char cEtype;   // 0x12
    char pad13[0x5];
    const BSTDataBuffer* pValues;   // 0x18
    unsigned short usItemIndex;   // 0x20
    char pad22[0x6];
};   // 0x28
}

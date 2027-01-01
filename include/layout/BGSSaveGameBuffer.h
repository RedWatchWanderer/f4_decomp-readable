// BGSSaveGameBuffer: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BGSSaveLoadBuffer.h"

namespace layout {
struct BGSSaveGameBuffer
{
    char pad00[0x8];
    BGSSaveLoadBuffer Buffer;   // 0x08
    unsigned int iBufferSize;   // 0x10
    unsigned int iBufferPosition;   // 0x14
};   // 0x18
}

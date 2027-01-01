// BGSLoadGameBuffer: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BGSSaveLoadScrapBuffer.h"

namespace layout {
struct BGSLoadGameBuffer
{
    char pad00[0x8];
    BGSSaveLoadScrapBuffer Buffer;   // 0x08
    unsigned int iBufferSize;   // 0x20
    unsigned int iBufferPosition;   // 0x24
};   // 0x28
}

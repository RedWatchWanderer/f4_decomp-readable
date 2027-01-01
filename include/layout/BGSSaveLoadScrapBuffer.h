// BGSSaveLoadScrapBuffer: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

class ScrapHeap;

namespace layout {
struct BGSSaveLoadScrapBuffer
{
    char* pBuffer;   // 0x00
    ::ScrapHeap* pScrapHeap;   // 0x08
    unsigned int uiSize;   // 0x10
    char pad14[0x4];
};   // 0x18
}

// Scaleform::StringBuffer: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct MemoryHeap;

struct StringBuffer
{
    char* pData;   // 0x00
    unsigned __int64 Size;   // 0x08
    unsigned __int64 BufferSize;   // 0x10
    unsigned __int64 GrowSize;   // 0x18
    bool LengthIsSize;   // 0x20
    char pad21[0x7];
    MemoryHeap* pHeap;   // 0x28
};   // 0x30
}

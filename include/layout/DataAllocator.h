// Scaleform::GFx::DataAllocator: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct DataAllocator
{
    unsigned char* pCurrent;   // 0x00
    unsigned __int64 BytesLeft;   // 0x08
    char pad10[0x10];
};   // 0x20
}

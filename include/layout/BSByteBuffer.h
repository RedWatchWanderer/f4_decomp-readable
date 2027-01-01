// BSByteBuffer: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSByteBuffer
{
    char pad00[0x18];
    unsigned char* pData;   // 0x18
    unsigned __int64 Capacity;   // 0x20
    unsigned __int64 Offset;   // 0x28
};   // 0x30
}

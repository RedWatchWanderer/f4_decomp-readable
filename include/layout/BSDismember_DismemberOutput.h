// BSDismember::DismemberOutput: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSDismember_DismemberOutput
{
    char pad00[0x30];
    unsigned int IndexBufferSize2[4];   // 0x30
    char pad40[0x20];
    unsigned int VertexBufferSize;   // 0x60
    char pad64[0xc];
};   // 0x70
}

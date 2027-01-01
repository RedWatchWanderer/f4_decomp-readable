// NiBlendInterpolator: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/NiTFlags_unsigned_char.h"

namespace layout {
struct NiBlendInterpolator_InterpArrayItem;

struct NiBlendInterpolator
{
    char pad00[0x18];
    NiTFlags_unsigned_char m_uFlags;   // 0x18
    char pad19[0x1];
    unsigned char m_ucInterpCount;   // 0x1a
    unsigned char m_ucSingleIdx;   // 0x1b
    char pad1c[0x4];
    NiBlendInterpolator_InterpArrayItem* m_pkInterpArray;   // 0x20
    char pad28[0xc];
    float m_fSingleTime;   // 0x34
    char pad38[0x10];
};   // 0x48
}

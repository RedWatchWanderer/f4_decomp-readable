// NiBoolInterpolator: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/NiPointer_NiBoolData.h"

namespace layout {
struct NiBoolInterpolator
{
    char pad00[0x18];
    unsigned char m_bBoolValue;   // 0x18
    char pad19[0x7];
    NiPointer_NiBoolData m_spBoolData;   // 0x20
    unsigned int m_uiLastIdx;   // 0x28
    char pad2c[0x4];
};   // 0x30
}

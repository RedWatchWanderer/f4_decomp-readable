// NiAlphaProperty: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/NiTFlags_unsigned_short_NiProperty.h"

namespace layout {
struct NiAlphaProperty
{
    char pad00[0x28];
    NiTFlags_unsigned_short_NiProperty m_uFlags;   // 0x28
    char pad2a[0x6];
};   // 0x30
}

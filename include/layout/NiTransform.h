// NiTransform: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

namespace layout {
struct NiTransform
{
    char pad00[0x30];
    ::NiPoint3 m_Translate;   // 0x30
    char pad3c[0x4];
};   // 0x40
}

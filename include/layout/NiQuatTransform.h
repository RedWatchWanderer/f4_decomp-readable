// NiQuatTransform: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "layout/NiQuaternion.h"

namespace layout {
struct NiQuatTransform
{
    ::NiPoint3 m_kTranslate;   // 0x00
    NiQuaternion m_kRotate;   // 0x0c
    float m_fScale;   // 0x1c
};   // 0x20
}

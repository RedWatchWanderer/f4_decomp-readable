// NiQuaternion: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct NiQuaternion
{
    float m_fW;   // 0x00
    float m_fX;   // 0x04
    float m_fY;   // 0x08
    float m_fZ;   // 0x0c
};   // 0x10
}

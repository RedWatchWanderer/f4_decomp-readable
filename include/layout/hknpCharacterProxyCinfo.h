// hknpCharacterProxyCinfo: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct hknpCharacterProxyCinfo
{
    char pad00[0x7c];
    float m_keepDistance;   // 0x7c
    float m_contactAngleSensitivity;   // 0x80
    char pad84[0x2c];
};   // 0xb0
}

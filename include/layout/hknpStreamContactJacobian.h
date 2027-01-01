// hknpStreamContactJacobian: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/hknpBodyId.h"

namespace layout {
struct hknpStreamContactJacobian
{
    char pad00[0x2];
    unsigned char m_numPoints;   // 0x02
    unsigned char m_frictionType;   // 0x03
    char pad04[0x4];
    hknpBodyId m_bodyA;   // 0x08
    hknpBodyId m_bodyB;   // 0x0c
    char pad10[0x30];
};   // 0x40
}

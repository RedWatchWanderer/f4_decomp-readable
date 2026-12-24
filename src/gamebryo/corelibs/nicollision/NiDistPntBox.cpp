// Functions of gamebryo/corelibs/nicollision/NiDistPntBox in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x141bfc9c0
namespace ns_NiSqrDistance_Compute_NiPoint3_NiBox_float_float_float {
class NiBox {
public:
    NiPoint3 m_kCenter;
    NiPoint3 m_akAxis[3];
    float m_afExtent[3];
};

class NiSqrDistance {
public:
    static float Compute(const NiPoint3& kPoint, const NiBox& kBox, float& fBoxParam0, float& fBoxParam1, float& fBoxParam2);
};

// src: PC_PDB_2019 0x141bfc9c0
float NiSqrDistance::Compute(const NiPoint3& kPoint, const NiBox& kBox, float& fBoxParam0, float& fBoxParam1, float& fBoxParam2)
{
    float dx = kPoint.x - kBox.m_kCenter.x;
    float dy = kPoint.y - kBox.m_kCenter.y;
    float dz = kPoint.z - kBox.m_kCenter.z;

    float fSqrDistance = 0.0f;
    float fDelta;
    float p0, p1, p2;

    p0 = dx * kBox.m_akAxis[0].x + dy * kBox.m_akAxis[0].y + dz * kBox.m_akAxis[0].z;
    if (p0 < -kBox.m_afExtent[0]) {
        fDelta = p0 + kBox.m_afExtent[0];
        fSqrDistance += fDelta * fDelta;
        p0 = -kBox.m_afExtent[0];
    } else if (p0 > kBox.m_afExtent[0]) {
        fDelta = p0 - kBox.m_afExtent[0];
        fSqrDistance += fDelta * fDelta;
        p0 = kBox.m_afExtent[0];
    }

    p1 = dx * kBox.m_akAxis[1].x + dy * kBox.m_akAxis[1].y + dz * kBox.m_akAxis[1].z;
    if (p1 < -kBox.m_afExtent[1]) {
        fDelta = p1 + kBox.m_afExtent[1];
        fSqrDistance += fDelta * fDelta;
        p1 = -kBox.m_afExtent[1];
    } else if (p1 > kBox.m_afExtent[1]) {
        fDelta = p1 - kBox.m_afExtent[1];
        fSqrDistance += fDelta * fDelta;
        p1 = kBox.m_afExtent[1];
    }

    p2 = dx * kBox.m_akAxis[2].x + dy * kBox.m_akAxis[2].y + dz * kBox.m_akAxis[2].z;
    if (p2 < -kBox.m_afExtent[2]) {
        fDelta = p2 + kBox.m_afExtent[2];
        fSqrDistance += fDelta * fDelta;
        p2 = -kBox.m_afExtent[2];
    } else if (p2 > kBox.m_afExtent[2]) {
        fDelta = p2 - kBox.m_afExtent[2];
        fSqrDistance += fDelta * fDelta;
        p2 = kBox.m_afExtent[2];
    }

    fBoxParam0 = p0;
    fBoxParam1 = p1;
    fBoxParam2 = p2;
    return fSqrDistance;
}
}   // namespace ns_NiSqrDistance_Compute_NiPoint3_NiBox_float_float_float

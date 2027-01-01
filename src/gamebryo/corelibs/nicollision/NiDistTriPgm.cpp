// Functions of gamebryo/corelibs/nicollision/NiDistTriPgm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x141c02240  gamebryo/corelibs/nicollision/NiDistTriPgm.cpp:25
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
    NiPoint3 operator+(const NiPoint3& p) const {
        NiPoint3 result(*this);
        result += p;
        return result;
    }
    NiPoint3& operator+=(const NiPoint3& p) {
        x += p.x;
        y += p.y;
        z += p.z;
        return *this;
    }
    NiPoint3& operator-=(const NiPoint3& p) {
        x -= p.x;
        y -= p.y;
        z -= p.z;
        return *this;
    }
};
struct NiSegment { NiPoint3 m_kOrigin, m_kDirection; };
struct NiTrigon { NiPoint3 m_kOrigin, m_kEdge0, m_kEdge1; };
struct NiParallelogram { NiPoint3 m_kOrigin, m_kEdge0, m_kEdge1; };
float NiSqrDistance_Compute_NiParallelogram(const NiSegment&, const NiParallelogram&, float&, float&, float&);
float NiSqrDistance_Compute_NiSegment_NiTrigon(const NiSegment&, const NiTrigon&, float&, float&, float&);
namespace NiSqrDistance {
    float Compute(const NiTrigon&, const NiParallelogram&, float&, float&, float&, float&);
}

// src: NiSqrDistance geometry types and overload identified in the 1.10.155 PDB.
float NiSqrDistance::Compute(const NiTrigon& kTri, const NiParallelogram& kPgm,
                             float& fTriParam0, float& fTriParam1, float& fPgmParam0, float& fPgmParam1)
{
    float fTmpPgmParam0, fTmpTriParam1, fTmpTriParam0, fTmpPgmParam1;
    NiSegment kSeg;
    kSeg.m_kOrigin = kTri.m_kOrigin;
    kSeg.m_kDirection = kTri.m_kEdge0;
    float fMin = NiSqrDistance_Compute_NiParallelogram(kSeg, kPgm, fTriParam0, fPgmParam0, fPgmParam1);
    fTriParam1 = 0.0f;

    kSeg.m_kDirection = kTri.m_kEdge1;
    float fMin0 = NiSqrDistance_Compute_NiParallelogram(kSeg, kPgm, fTmpTriParam1, fTmpPgmParam0, fTmpPgmParam1);
    fTmpTriParam0 = 0.0f;
    if (fMin0 < fMin) {
        fMin = fMin0;
        fTriParam0 = fTmpTriParam0;
        fTriParam1 = fTmpTriParam1;
        fPgmParam0 = fTmpPgmParam0;
        fPgmParam1 = fTmpPgmParam1;
    }

    kSeg.m_kOrigin += kTri.m_kEdge0;
    kSeg.m_kDirection -= kTri.m_kEdge0;
    fMin0 = NiSqrDistance_Compute_NiParallelogram(kSeg, kPgm, fTmpTriParam1, fTmpPgmParam0, fTmpPgmParam1);
    fTmpTriParam0 = 1.0f - fTmpTriParam1;
    if (fMin0 < fMin) {
        fMin = fMin0;
        fTriParam0 = fTmpTriParam0;
        fTriParam1 = fTmpTriParam1;
        fPgmParam0 = fTmpPgmParam0;
        fPgmParam1 = fTmpPgmParam1;
    }

    kSeg.m_kOrigin = kPgm.m_kOrigin;
    kSeg.m_kDirection = kPgm.m_kEdge0;
    fMin0 = NiSqrDistance_Compute_NiSegment_NiTrigon(kSeg, kTri, fTmpPgmParam0, fTmpTriParam0, fTmpTriParam1);
    fTmpPgmParam1 = 0.0f;
    if (fMin0 < fMin) {
        fMin = fMin0;
        fTriParam0 = fTmpTriParam0;
        fTriParam1 = fTmpTriParam1;
        fPgmParam0 = fTmpPgmParam0;
        fPgmParam1 = fTmpPgmParam1;
    }

    kSeg.m_kDirection = kPgm.m_kEdge1;
    fMin0 = NiSqrDistance_Compute_NiSegment_NiTrigon(kSeg, kTri, fTmpPgmParam1, fTmpTriParam0, fTmpTriParam1);
    fTmpPgmParam0 = 0.0f;
    if (fMin0 < fMin) {
        fMin = fMin0;
        fTriParam0 = fTmpTriParam0;
        fTriParam1 = fTmpTriParam1;
        fPgmParam0 = fTmpPgmParam0;
        fPgmParam1 = fTmpPgmParam1;
    }

    kSeg.m_kOrigin = kPgm.m_kOrigin + kPgm.m_kEdge1;
    kSeg.m_kDirection = kPgm.m_kEdge0;
    fMin0 = NiSqrDistance_Compute_NiSegment_NiTrigon(kSeg, kTri, fTmpPgmParam0, fTmpTriParam0, fTmpTriParam1);
    fTmpPgmParam1 = 1.0f;
    if (fMin0 < fMin) {
        fMin = fMin0;
        fTriParam0 = fTmpTriParam0;
        fTriParam1 = fTmpTriParam1;
        fPgmParam0 = fTmpPgmParam0;
        fPgmParam1 = fTmpPgmParam1;
    }

    kSeg.m_kOrigin = kPgm.m_kOrigin + kPgm.m_kEdge0;
    kSeg.m_kDirection = kPgm.m_kEdge1;
    fMin0 = NiSqrDistance_Compute_NiSegment_NiTrigon(kSeg, kTri, fTmpPgmParam1, fTmpTriParam0, fTmpTriParam1);
    if (fMin0 < fMin) {
        fMin = fMin0;
        fTriParam0 = fTmpTriParam0;
        fTriParam1 = fTmpTriParam1;
        fPgmParam0 = 1.0f;
        fPgmParam1 = fTmpPgmParam1;
    }
    return fMin;
}

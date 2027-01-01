// Functions of gamebryo/corelibs/nicollision/NiTriIntersect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <new>
#include <algorithm>
#include <array>
#include <string.h>
#include <windows.h>
#include "shared/Vector3.h"
#include "types/NiTriIntersect.h"

// @f4 0x141bf3d70  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:29
namespace ns_NiTriIntersect_ctor {
struct NiPoint3 {
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& from) { x = from.x; y = from.y; z = from.z; return *this; }
    NiPoint3 Difference(const NiPoint3& origin) const {
        NiPoint3 result = { x - origin.x, y - origin.y, z - origin.z };
        return result;
    }
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
};

extern const NiPoint3 NiPoint3_ZERO;
struct TriangleMotion {
    const NiPoint3* vertices[3];
    const NiPoint3* velocity;
};
struct TriangleAxes {
    NiPoint3 directions[6];
    float projections[7][3];
};
struct NiTriIntersect {
    TriangleMotion first, second;
    NiPoint3 m_kD, m_kW, m_kNxM;
    float m_fNxMdNxM;
    NiPoint3 separatingAxes[4];
    float projections[6][3];
    TriangleAxes firstAxes, secondAxes;
    int m_uiAxis;
    float m_afPSort[3], m_afQSort[3];
    unsigned m_aiPIndex[3], m_aiQIndex[3];
    float m_fTime, m_fIntrTime;
    NiPoint3 m_kIntrPt;
};

template<class T, size_t N>
inline void ClearTriangle(T (&field)[N]) {
    std::fill_n(reinterpret_cast<unsigned char*>(field), sizeof(field), static_cast<unsigned char>(0));
}
NiTriIntersect* NiTriIntersect_ctor(NiTriIntersect* intersection, const NiPoint3* const* apkP,
    const NiPoint3& rkV0, const NiPoint3* const* apkQ, const NiPoint3& rkV1)
{
    intersection->first.velocity = &rkV0;
    intersection->second.velocity = &rkV1;
    memcpy_s(intersection->first.vertices, sizeof(intersection->first.vertices), apkP, sizeof(intersection->first.vertices));
    memcpy_s(intersection->second.vertices, sizeof(intersection->second.vertices), apkQ, sizeof(intersection->second.vertices));
    intersection->m_kW = rkV1.Difference(rkV0);
    intersection->firstAxes.directions[0] = intersection->first.vertices[1]->Difference(*intersection->first.vertices[0]);
    intersection->firstAxes.directions[1] = intersection->first.vertices[2]->Difference(*intersection->first.vertices[0]);
    intersection->secondAxes.directions[0] = intersection->second.vertices[1]->Difference(*intersection->second.vertices[0]);
    intersection->secondAxes.directions[1] = intersection->second.vertices[2]->Difference(*intersection->second.vertices[0]);
    intersection->m_kD = intersection->second.vertices[0]->Difference(*intersection->first.vertices[0]);
    intersection->m_uiAxis = 0;
    intersection->m_kNxM = NiPoint3_ZERO;
    intersection->m_fNxMdNxM = 0.0f;
    intersection->separatingAxes[3] = NiPoint3_ZERO;
    intersection->separatingAxes[0] = intersection->separatingAxes[1] = intersection->separatingAxes[2] = intersection->separatingAxes[3];
    intersection->projections[0][0] = intersection->projections[0][1] = intersection->projections[0][2] = 0.0f;
    intersection->projections[1][0] = intersection->projections[1][1] = intersection->projections[1][2] = 0.0f;
    intersection->projections[2][0] = intersection->projections[2][1] = intersection->projections[2][2] = 0.0f;
    intersection->projections[3][0] = intersection->projections[3][1] = intersection->projections[3][2] = 0.0f;
    intersection->projections[4][0] = intersection->projections[4][1] = intersection->projections[4][2] = 0.0f;
    intersection->projections[5][0] = intersection->projections[5][1] = intersection->projections[5][2] = 0.0f;
    intersection->firstAxes.directions[5] = NiPoint3_ZERO;
    intersection->firstAxes.directions[0] = intersection->firstAxes.directions[1] = intersection->firstAxes.directions[2] = intersection->firstAxes.directions[3] = intersection->firstAxes.directions[4] = intersection->firstAxes.directions[5];
    intersection->firstAxes.projections[0][0] = intersection->firstAxes.projections[0][1] = intersection->firstAxes.projections[0][2] =
        intersection->firstAxes.projections[1][0] = intersection->firstAxes.projections[1][1] = intersection->firstAxes.projections[1][2] = 0.0f;
    intersection->firstAxes.projections[2][0] = intersection->firstAxes.projections[2][1] = intersection->firstAxes.projections[2][2] = 0.0f;
    intersection->firstAxes.projections[3][0] = intersection->firstAxes.projections[3][1] = intersection->firstAxes.projections[3][2] = 0.0f;
    intersection->firstAxes.projections[4][0] = intersection->firstAxes.projections[4][1] = intersection->firstAxes.projections[4][2] = 0.0f;
    intersection->firstAxes.projections[5][0] = intersection->firstAxes.projections[5][1] = intersection->firstAxes.projections[5][2] = 0.0f;
    intersection->firstAxes.projections[6][0] = intersection->firstAxes.projections[6][1] = intersection->firstAxes.projections[6][2] = 0.0f;
    intersection->secondAxes.directions[5] = NiPoint3_ZERO;
    intersection->secondAxes.directions[0] = intersection->secondAxes.directions[1] = intersection->secondAxes.directions[2] = intersection->secondAxes.directions[3] = intersection->secondAxes.directions[4] = intersection->secondAxes.directions[5];
    intersection->secondAxes.projections[0][0] = intersection->secondAxes.projections[0][1] = intersection->secondAxes.projections[0][2] =
        intersection->secondAxes.projections[1][0] = intersection->secondAxes.projections[1][1] = intersection->secondAxes.projections[1][2] = 0.0f;
    intersection->secondAxes.projections[2][0] = intersection->secondAxes.projections[2][1] = intersection->secondAxes.projections[2][2] = 0.0f;
    intersection->secondAxes.projections[3][0] = intersection->secondAxes.projections[3][1] = intersection->secondAxes.projections[3][2] = 0.0f;
    intersection->secondAxes.projections[4][0] = intersection->secondAxes.projections[4][1] = intersection->secondAxes.projections[4][2] = 0.0f;
    intersection->secondAxes.projections[5][0] = intersection->secondAxes.projections[5][1] = intersection->secondAxes.projections[5][2] = 0.0f;
    intersection->secondAxes.projections[6][0] = intersection->secondAxes.projections[6][1] = intersection->secondAxes.projections[6][2] = 0.0f;

    ClearTriangle(intersection->m_afPSort);
    ClearTriangle(intersection->m_afQSort);
    ClearTriangle(intersection->m_aiPIndex);
    ClearTriangle(intersection->m_aiQIndex);
    intersection->m_fTime=0;
    intersection->m_fIntrTime=0;
    intersection->m_kIntrPt = NiPoint3_ZERO;
    return intersection;
}
}   // namespace ns_NiTriIntersect_ctor

// @f4 0x141bf4ac0  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:349
struct Vec3
{
    float x;
    float y;
    float z;
};

struct Tracker
{
    uint8_t  unk000[0x218];
    uint32_t m_uiAxis;
    uint8_t  unk21c[0xc];
    Vec3 m_afQSort;
    Vec3 m_aiPIndex;
    Vec3 m_aiQIndex;
    float    m_fTime;
    float    m_fIntrTime;
};

bool NiTriIntersect_FindIntervals(Tracker* tracker, uint32_t uiAxis, Vec3* afPSort, Vec3* aiPIndex,
                   Vec3* afQSort, Vec3* aiQIndex, float fW)
{
    float zA = afPSort->z;
    float zC = afQSort->x;

    if (zC > zA)
    {
        float reach = fW * tracker->m_fTime + zC;
        if (reach > zA)
            return false;

        float t = (zA - zC) / fW;
        if (t > tracker->m_fIntrTime)
        {
            tracker->m_uiAxis = uiAxis;
            tracker->m_fIntrTime = t;
            memcpy_s(&tracker->unk21c, 0xc, afPSort, 0xc);
            memcpy_s(&tracker->m_aiPIndex, 0xc, aiPIndex, 0xc);
            memcpy_s(&tracker->m_afQSort, 0xc, afQSort, 0xc);
            memcpy_s(&tracker->m_aiQIndex, 0xc, aiQIndex, 0xc);
        }
        return true;
    }

    float zC2 = afQSort->z;
    float zA2 = afPSort->x;
    if (zC2 >= zA2)
        return true;

    float reach = fW * tracker->m_fTime + zC2;
    if (reach >= zA2)
    {
        float t = (zA2 - zC2) / fW;
        if (t > tracker->m_fIntrTime)
        {
            tracker->m_uiAxis = uiAxis;
            tracker->m_fIntrTime = t;
            memcpy_s(&tracker->unk21c, 0xc, afPSort, 0xc);
            memcpy_s(&tracker->m_aiPIndex, 0xc, aiPIndex, 0xc);
            memcpy_s(&tracker->m_afQSort, 0xc, afQSort, 0xc);
            memcpy_s(&tracker->m_aiQIndex, 0xc, aiQIndex, 0xc);
        }
        return true;
    }

    return false;
}

// @f4 0x141bf4bf0  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:396
namespace ns_NiTriIntersect_TestN {

struct NiTriIntersect {
    unsigned char boxState[64];
    NiPoint3 m_kD;
    NiPoint3 m_kW;
    unsigned char triangleState[136];
    NiPoint3 edge0, edge1;
    NiPoint3 m_kN;
    unsigned char axisData[40];
    float m_fNdF0, m_fNdF1, m_fNdF2;
    float m_fNdD, m_fNdW;
    unsigned char intervalData[60];
    NiPoint3 otherEdge0, otherEdge1;
    unsigned char motionData[184];
    float m_fTime;
    bool TestN();
};

bool NiTriIntersect::TestN()
{
    NiPoint3 normal = edge0.Cross(edge1);
    m_kN = normal;
    m_fNdF0 = normal.Dot(otherEdge0);
    m_fNdF1 = m_kN.Dot(otherEdge1);
    m_fNdD = m_kN.Dot(m_kD);
    m_fNdW = m_kN.Dot(m_kW);

    float a = m_fNdD;
    float b = a + m_fNdF0;
    float c = a + m_fNdF1;
    float fQMin, high;
    if (b <= c) {
        if (a <= b) {
            fQMin = a;
            high = c;
        } else {
            fQMin = b;
            high = a <= c ? c : a;
        }
    } else {
        if (a <= c) {
            fQMin = a;
            high = b;
        } else {
            fQMin = c;
            high = a <= b ? b : a;
        }
    }
    if (fQMin > 0.0f) {
        if (fQMin + m_fTime * m_fNdW > 0.0f)
            return false;
    } else if (!(high >= 0.0f)) {
        if (!(high + m_fTime * m_fNdW >= 0.0f))
            return false;
    }
    return true;
}
}   // namespace ns_NiTriIntersect_TestN

// @f4 0x141bf4e00  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:418
namespace ns_NiTriIntersect_TestM {

// NiTriIntersect, as TestM reads it: the relative motion, the first triangle's edges, the pair of edges whose
// cross product is the test axis, that axis, and the projections onto it.
struct NiTriIntersect {
    unsigned char initialState[0x40];
    NiPoint3 m_kD, m_kW;              // 0x40, 0x4c
    unsigned char firstTriangleState[0x88];
    NiPoint3 edge0, edge1;                        // 0xe0, 0xec
    unsigned char secondTriangleState[0x84];
    NiPoint3 edgeA, edgeB;                        // 0x17c, 0x188
    NiPoint3 m_kM;                                // 0x194
    unsigned char axisState[0x28];
    float m_fMdE0, m_fMdE1;       // 0x1c8, 0x1cc
    float m_fMdE2;
    float m_fMdD;                        // 0x1d4
    float m_fMdW;                    // 0x1d8
    unsigned char intervalState[0x70];
    float m_fTime;                             // 0x24c
    bool TestM();
};

// src: PC_PDB_2019 0x141bf4e00 (NiTriIntersect::TestM; the TestMxF1 sibling 0x141bf5bc0 also subtracts an extent)
bool NiTriIntersect::TestM()
{
    NiPoint3 normal = edgeA.Cross(edgeB);
    m_kM = normal;
    m_fMdE0 = normal.Dot(edge0);
    m_fMdE1 = m_kM.Dot(edge1);
    m_fMdD = m_kM.Dot(m_kD);
    m_fMdW = m_kM.Dot(m_kW);

    float a = 0.0f;
    float b = m_fMdE0;
    float c = m_fMdE1;
    float fPMin, fPMax;
    if (b <= c) {
        if (a <= b) {
            fPMin = a;
            fPMax = c;
        } else {
            fPMin = b;
            fPMax = a <= c ? c : a;
        }
    } else {
        if (a <= c) {
            fPMin = a;
            fPMax = b;
        } else {
            fPMin = c;
            fPMax = a <= b ? b : a;
        }
    }
    float nearEnd = m_fMdD;
    if (nearEnd > fPMax) {
        if (nearEnd + m_fTime * m_fMdW > fPMax)
            return false;
    } else if (!(m_fMdD >= fPMin)) {
        if (!(m_fMdD + m_fTime * m_fMdW >= fPMin))
            return false;
    }
    return true;
}
}   // namespace ns_NiTriIntersect_TestM

// @f4 0x141bf5830  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:600
struct SweepTest
{
    uint8_t unk00[0x9c];
    float m_fE0xF1dD;
    uint8_t unkA0[0x8];
    float m_fE1xF1dD;
    uint8_t unkAC[0x8];
    float m_fE2xF1dD;
    uint8_t unkB8[0x8];
    float m_fE0xF1dW;
    uint8_t unkC4[0x8];
    float m_fE1xF1dW;
    uint8_t unkD0[0x8];
    float m_fE2xF1dW;
    uint8_t unkDC[0x54];
    float m_fNdF1;
    uint8_t unk134[0x9c];
    float m_fMdE2;
    uint8_t unk1D4[0x78];
    float time;

    bool NiTriIntersect_TestE2xF1();
};

bool SweepTest::NiTriIntersect_TestE2xF1()
{
    m_fE2xF1dD = m_fE1xF1dD - m_fE0xF1dD;
    m_fE2xF1dW = m_fE1xF1dW - m_fE0xF1dW;
    float fPMin;
    float high;
    if (m_fNdF1 >= 0.0f)
    {
        fPMin = 0.0f;
        high = m_fNdF1;
    }
    else
    {
        fPMin = m_fNdF1;
        high = 0.0f;
    }
    float first = m_fE2xF1dD;
    float second = m_fE2xF1dD - m_fMdE2;
    float fQMin;
    float farthest;
    if (second >= first)
    {
        fQMin = first;
        farthest = second;
    }
    else
    {
        fQMin = second;
        farthest = first;
    }
    if (fQMin > high)
    {
        if (m_fE2xF1dW * time + fQMin > high)
            return false;
    }
    else if (!(farthest >= fPMin))
    {
        if (!(m_fE2xF1dW * time + farthest >= fPMin))
            return false;
    }
    return true;
}

// @f4 0x141bf5970  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:644
namespace ns_NiTriIntersect_TestMxF0 {

struct NiTriIntersect {
    unsigned char initialState[0x40];
    NiPoint3 m_kD, m_kW;
    unsigned char firstTriangleState[0x88];
    NiPoint3 edge0, edge1;
    unsigned char secondTriangleState[0x84];
    NiPoint3 otherEdge0, otherEdge1;
    NiPoint3 m_kM;
    NiPoint3 sideAxes[3];
    float m_fMdM;
    float axisProducts[5];
    float m_fMxF0dD;
    float otherBaseProjections[2];
    float m_fMxF0dW;
    float otherVelocityProjections[2];
    float m_fMxF0dE0, m_fMxF0dE1;
    float otherProjections[2];
    unsigned char intervalState[0x48];
    float m_fTime;
    bool TestMxF0();
};

bool NiTriIntersect::TestMxF0()
{
    m_fMdM = m_kM.Dot(m_kM);
    NiPoint3 normal = m_kM.Cross(otherEdge0);
    sideAxes[0] = normal;
    m_fMxF0dE0 = normal.Dot(edge0);
    m_fMxF0dE1 = sideAxes[0].Dot(edge1);
    m_fMxF0dD = sideAxes[0].Dot(m_kD);
    m_fMxF0dW = sideAxes[0].Dot(m_kW);

    float a = 0.0f;
    float b = m_fMxF0dE0;
    float c = m_fMxF0dE1;
    float fPMin, fPMax;
    if (b <= c) {
        if (a <= b) {
            fPMin = a;
            fPMax = c;
        } else {
            fPMin = b;
            fPMax = a <= c ? c : a;
        }
    } else {
        if (a <= c) {
            fPMin = a;
            fPMax = b;
        } else {
            fPMin = c;
            fPMax = a <= b ? b : a;
        }
    }
    float nearEnd = m_fMxF0dD;
    float farEnd = nearEnd + m_fMdM;
    if (nearEnd > fPMax) {
        if (nearEnd + m_fTime * m_fMxF0dW > fPMax)
            return false;
    } else if (!(farEnd >= fPMin)) {
        if (!(farEnd + m_fTime * m_fMxF0dW >= fPMin))
            return false;
    }
    return true;
}
}   // namespace ns_NiTriIntersect_TestMxF0

// @f4 0x141bf5bc0  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:668
namespace ns_NiTriIntersect_TestMxF1 {

struct NiTriIntersect {
    unsigned char initialState[0x40];
    NiPoint3 m_kD, m_kW;
    unsigned char firstTriangleState[0x88];
    NiPoint3 edge0, edge1;
    unsigned char secondTriangleState[0x90];
    NiPoint3 otherEdge0, m_kM;
    unsigned char m_kMxF0[0x0c];
    NiPoint3 m_kMxF1;
    unsigned char m_kMxF2[0x0c];
    float m_fMdM;
    unsigned char projectionState[0x18];
    float m_fMxF1dD;
    float otherBaseProjections[2];
    float m_fMxF1dW;
    float otherVelocityProjections[2];
    float triangleState[2];
    float m_fMxF1dE0, m_fMxF1dE1;
    unsigned char intervalState[0x44];
    float m_fTime;
    bool TestMxF1();
};

bool NiTriIntersect::TestMxF1()
{
    NiPoint3 normal = m_kM.Cross(otherEdge0);
    m_kMxF1 = normal;
    m_fMxF1dE0 = normal.Dot(edge0);
    m_fMxF1dE1 = m_kMxF1.Dot(edge1);
    m_fMxF1dD = m_kMxF1.Dot(m_kD);
    m_fMxF1dW = m_kMxF1.Dot(m_kW);

    float a = 0.0f;
    float b = m_fMxF1dE0;
    float c = m_fMxF1dE1;
    float fPMin, fPMax;
    if (b <= c) {
        if (a <= b) {
            fPMin = a;
            fPMax = c;
        } else {
            fPMin = b;
            fPMax = a <= c ? c : a;
        }
    } else {
        if (a <= c) {
            fPMin = a;
            fPMax = b;
        } else {
            fPMin = c;
            fPMax = a <= b ? b : a;
        }
    }
    float nearEnd = m_fMxF1dD - m_fMdM;
    if (nearEnd > fPMax) {
        if (nearEnd + m_fTime * m_fMxF1dW > fPMax)
            return false;
    } else if (!(m_fMxF1dD >= fPMin)) {
        if (!(m_fMxF1dD + m_fTime * m_fMxF1dW >= fPMin))
            return false;
    }
    return true;
}
}   // namespace ns_NiTriIntersect_TestMxF1

// @f4 0x141bf5eb0  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:713
namespace ns_NiTriIntersect_TestNxE0 {

struct NiTriIntersect {
    unsigned char boxState[0x40];
    NiPoint3 m_kD, m_kW;
    unsigned char triangleState[0x88];
    NiPoint3 edge0, edge1, m_kN, sideAxes[3];
    float m_fNdN;
    unsigned char axisProjections[0x14];
    float m_fNxE0dD, otherBaseProjections[2];
    float m_fNxE0dW, otherVelocityProjections[2];
    float m_fNxE0dF0, m_fNxE0dF1;
    unsigned char otherSideProjections[0x1c];
    NiPoint3 otherEdge0, otherEdge1;
    unsigned char motionData[0xb8];
    float m_fTime;
    bool TestNxE0();
};

bool NiTriIntersect::TestNxE0()
{
    m_fNdN = this->m_kN.Dot(this->m_kN);
    NiPoint3 normal = this->m_kN.Cross(edge0);
    sideAxes[0] = normal;
    m_fNxE0dF0 = normal.Dot(otherEdge0);
    m_fNxE0dF1 = sideAxes[0].Dot(otherEdge1);
    m_fNxE0dD = sideAxes[0].Dot(m_kD);
    m_fNxE0dW = sideAxes[0].Dot(m_kW);

    float a = m_fNxE0dD;
    float b = a + m_fNxE0dF0;
    float c = a + m_fNxE0dF1;
    float fQMin, high;
    if (b <= c) {
        if (a <= b) {
            fQMin = a;
            high = c;
        } else {
            fQMin = b;
            high = a <= c ? c : a;
        }
    } else {
        if (a <= c) {
            fQMin = a;
            high = b;
        } else {
            fQMin = c;
            high = a <= b ? b : a;
        }
    }
    if (fQMin > m_fNdN) {
        if (fQMin + m_fTime * m_fNxE0dW > m_fNdN)
            return false;
    } else if (!(high >= 0.0f)) {
        if (!(high + m_fTime * m_fNxE0dW >= 0.0f))
            return false;
    }
    return true;
}
}   // namespace ns_NiTriIntersect_TestNxE0

// @f4 0x141bf6100  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:737
namespace ns_NiTriIntersect_TestNxE1 {

struct NiTriIntersect {
    unsigned char boxState[0x40];
    NiPoint3 m_kD, m_kW;
    unsigned char triangleState[0x88];
    NiPoint3 edge0, edge1, m_kN, sideAxes[3];
    float m_fNdN;
    unsigned char axisProjections[0x18];
    float m_fNxE1dD, otherBaseProjections[2];
    float m_fNxE1dW, otherVelocityProjections[2];
    float faceProjections[2];
    float m_fNxE1dF0, m_fNxE1dF1;
    unsigned char otherSideProjections[0x10];
    NiPoint3 otherEdge0, otherEdge1;
    unsigned char motionData[0xb8];
    float m_fTime;
    bool TestNxE1();
};

bool NiTriIntersect::TestNxE1()
{
    NiPoint3 normal = this->m_kN.Cross(edge1);
    sideAxes[1] = normal;
    m_fNxE1dF0 = normal.Dot(otherEdge0);
    m_fNxE1dF1 = sideAxes[1].Dot(otherEdge1);
    m_fNxE1dD = sideAxes[1].Dot(m_kD);
    m_fNxE1dW = sideAxes[1].Dot(m_kW);

    float a = m_fNxE1dD;
    float b = a + m_fNxE1dF0;
    float c = a + m_fNxE1dF1;
    float fQMin, high;
    if (b <= c) {
        if (a <= b) {
            fQMin = a;
            high = c;
        } else {
            fQMin = b;
            high = a <= c ? c : a;
        }
    } else {
        if (a <= c) {
            fQMin = a;
            high = b;
        } else {
            fQMin = c;
            high = a <= b ? b : a;
        }
    }
    float lowerLimit = -m_fNdN;
    if (fQMin > 0.0f) {
        if (fQMin + m_fTime * m_fNxE1dW > 0.0f)
            return false;
    } else if (!(high >= lowerLimit)) {
        if (!(high + m_fTime * m_fNxE1dW >= lowerLimit))
            return false;
    }
    return true;
}
}   // namespace ns_NiTriIntersect_TestNxE1

// @f4 0x141bf6320  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:760

// src: PC_PDB_2019 0x141bf6320
bool NiTriIntersect::TestNxE2()
{
    float fW = m_fNxE1dW - m_fNxE0dW;
    float fF0 = m_fNxE1dF0 - m_fNxE0dF0;
    float fF1 = m_fNxE1dF1 - m_fNxE0dF1;
    m_fNxE2dF0 = fF0;
    m_fNxE2dF1 = fF1;
    m_fNxE2dD = m_fNxE1dD - m_fNxE0dD;
    float fD = m_fNxE2dD;
    float fB = fD + fF1;
    float fA = fD + fF0;
    m_fNxE2dW = fW;

    float fMin, fQMax;
    if (fB >= fA) {
        if (fA >= fD) {
            fMin = fD;
            fQMax = fB;
        } else {
            fMin = fA;
            fQMax = (fB >= fD) ? fB : fD;
        }
    } else {
        if (fB >= fD) {
            fMin = fD;
            fQMax = fA;
        } else {
            fMin = fB;
            fQMax = (fA >= fD) ? fA : fD;
        }
    }

    float fNegNdN = -m_fNdN;
    if (fMin > 0.0f) {
        if (fMin + fW * m_fTime > 0.0f)
            return false;
    } else if (!(fQMax >= fNegNdN)) {
        if (!(fQMax + fW * m_fTime >= fNegNdN))
            return false;
    }
    return true;
}

// @f4 0x141bf6410  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:786
namespace ns_NiTriIntersect_FindN {
struct NiPoint3 {
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float dot(const NiPoint3& b) const {
        return x * b.x + y * b.y + z * b.z;
    }

    NiPoint3 cross(const NiPoint3& b) const {
        NiPoint3 result = {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
        return result;
    }
};

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct NiTriIntersect {
    const NiPoint3* m_apkP[3];
    const NiPoint3* m_rkV0;
    const NiPoint3* m_apkQ[3];
    const NiPoint3* m_rkV1;
    NiPoint3 m_kD, m_kW, m_kNxM;
    float m_fNxMdNxM;
    NiPoint3 edgeAxes[4];
    float axisProjections[6][3];
    NiPoint3 firstEdge, otherFirstEdge, m_kN, m_kNxE0, otherFirstSideAxes[2];
    float m_fNdN, m_fNdF0, m_fNdF1, m_fNdF2, m_fNdD, m_fNdW;
    float m_fNxE0dD, otherFirstOrigins[2], m_fNxE0dW, otherFirstSpeeds[2];
    float m_fNxE0dF0, m_fNxE0dF1, otherFirstEdgeDeltas[7];
    NiPoint3 secondEdge, otherSecondEdge, m_kM, m_kMxF0, otherSecondSideAxes[2];
    float m_fMdM, secondFaceProjections[5];
    float m_fMxF0dD, otherSecondOrigins[2], m_fMxF0dW, otherSecondSpeeds[2];
    float m_fMxF0dE0, m_fMxF0dE1, otherSecondEdgeDeltas[7];
    unsigned m_uiAxis;
    float m_afPSort[3], m_afQSort[3];
    int m_aiPIndex[3], m_aiQIndex[3];
    float m_fTime, m_fIntrTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        m_uiAxis = side;
        memcpy_s(m_afPSort, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(m_aiPIndex, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(m_afQSort, sizeof(moving), moving, sizeof(moving));
        memcpy_s(m_aiQIndex, sizeof(order), order, sizeof(order));
    }
    bool FindN();
};

bool NiTriIntersect::FindN() {
    float afPSort[3];
    int aiPIndex[3];
    float afQSort[3];
    int aiQIndex[3];
    m_kN = firstEdge.cross(otherFirstEdge);
    m_fNdF0 = m_kN.dot(secondEdge);
    m_fNdF1 = m_kN.dot(otherSecondEdge);
    afPSort[0] = 0;
    afPSort[1] = 0;
    afPSort[2] = 0;
    aiPIndex[0] = 0;
    aiPIndex[1] = 1;
    aiPIndex[2] = 2;
    m_fNdD = m_kN.dot(m_kD);
    m_fNdW = m_kN.dot(m_kW);
    const float a = m_fNdD;
    const float b = a + m_fNdF0;
    const float c = a + m_fNdF1;
    sortProjections(a, b, c, afQSort, aiQIndex);
    if (afQSort[0] > afPSort[2]) {
        if (afQSort[0] + m_fTime * m_fNdW > afPSort[2])
            return false;
        const float time = (-afQSort[0]) / m_fNdW;
        if (time > m_fIntrTime) {
            m_fIntrTime = time;
            recordContact(1, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    } else if (!(afQSort[2] >= afPSort[0])) {
        if (!(afQSort[2] + m_fTime * m_fNdW >= afPSort[0]))
            return false;
        const float distance = -afQSort[2];
        const float time = distance / m_fNdW;
        if (time > m_fIntrTime) {
            m_fIntrTime = time;
            recordContact(1, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindN

// @f4 0x141bf67a0  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:810
namespace ns_NiTriIntersect_FindM {
struct NiPoint3 {
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float dot(const NiPoint3& b) const {
        return x * b.x + y * b.y + z * b.z;
    }

    NiPoint3 cross(const NiPoint3& b) const {
        NiPoint3 result = {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
        return result;
    }
};

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct NiTriIntersect {
    const NiPoint3* m_apkP[3];
    const NiPoint3* m_rkV0;
    const NiPoint3* m_apkQ[3];
    const NiPoint3* m_rkV1;
    NiPoint3 m_kD, m_kW, m_kNxM;
    float m_fNxMdNxM;
    NiPoint3 edgeAxes[4];
    float axisProjections[6][3];
    NiPoint3 firstEdge, otherFirstEdge, m_kN, m_kNxE0, otherFirstSideAxes[2];
    float m_fNdN, firstFaceProjections[5];
    float m_fNxE0dD, otherFirstOrigins[2], m_fNxE0dW, otherFirstSpeeds[2];
    float m_fNxE0dF0, m_fNxE0dF1, otherFirstEdgeDeltas[7];
    NiPoint3 secondEdge, otherSecondEdge, m_kM, m_kMxF0, otherSecondSideAxes[2];
    float m_fMdM, m_fMdE0, m_fMdE1, m_fMdE2, m_fMdD, m_fMdW;
    float m_fMxF0dD, otherSecondOrigins[2], m_fMxF0dW, otherSecondSpeeds[2];
    float m_fMxF0dE0, m_fMxF0dE1, otherSecondEdgeDeltas[7];
    unsigned m_uiAxis;
    float m_afPSort[3], m_afQSort[3];
    int m_aiPIndex[3], m_aiQIndex[3];
    float m_fTime, m_fIntrTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        m_uiAxis = side;
        memcpy_s(m_afPSort, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(m_aiPIndex, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(m_afQSort, sizeof(moving), moving, sizeof(moving));
        memcpy_s(m_aiQIndex, sizeof(order), order, sizeof(order));
    }
};

// src: REASONED from the cross product and interval test for the swept triangles
bool TestSecondTriangleFaceContact(NiTriIntersect* sweep) {
    float afQSort[3];
    int aiQIndex[3];
    float afPSort[3];
    int aiPIndex[3];
    sweep->m_kM = sweep->secondEdge.cross(sweep->otherSecondEdge);
    sweep->m_fMdE0 = sweep->m_kM.dot(sweep->firstEdge);
    sweep->m_fMdE1 = sweep->m_kM.dot(sweep->otherFirstEdge);
    aiQIndex[0] = 0;
    aiQIndex[1] = 1;
    aiQIndex[2] = 2;
    sweep->m_fMdD = sweep->m_kM.dot(sweep->m_kD);
    sweep->m_fMdW = sweep->m_kM.dot(sweep->m_kW);
    afQSort[0] = sweep->m_fMdD;
    afQSort[1] = sweep->m_fMdD;
    afQSort[2] = sweep->m_fMdD;
    const float a = 0.0f;
    const float b = sweep->m_fMdE0;
    const float c = sweep->m_fMdE1;
    sortProjections(a, b, c, afPSort, aiPIndex);
    if (afQSort[0] > afPSort[2]) {
        if (afQSort[0] + sweep->m_fTime * sweep->m_fMdW > afPSort[2])
            return false;
        const float time = (afPSort[2] - afQSort[0]) / sweep->m_fMdW;
        if (time > sweep->m_fIntrTime) {
            sweep->m_fIntrTime = time;
            sweep->recordContact(2, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    } else if (!(afQSort[2] >= afPSort[0])) {
        if (!(afQSort[2] + sweep->m_fTime * sweep->m_fMdW >= afPSort[0]))
            return false;
        const float distance = afPSort[0] - afQSort[2];
        const float time = distance / sweep->m_fMdW;
        if (time > sweep->m_fIntrTime) {
            sweep->m_fIntrTime = time;
            sweep->recordContact(2, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindM

// @f4 0x141bf6b20  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:834
namespace ns_NiTriIntersect_FindE0xF0 {
struct NiPoint3 {
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float dot(const NiPoint3& b) const {
        return x * b.x + y * b.y + z * b.z;
    }

    NiPoint3 cross(const NiPoint3& b) const {
        NiPoint3 result = {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
        return result;
    }
};

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (c >= a) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct NiTriIntersect {
    const NiPoint3* m_apkP[3];
    const NiPoint3* m_rkV0;
    const NiPoint3* m_apkQ[3];
    const NiPoint3* m_rkV1;
    NiPoint3 m_kD, m_kW, m_kNxM;
    float m_fNxMdNxM;
    NiPoint3 edgeAxes[4];
    float axisOrigins[3][3], axisSpeeds[3][3];
    NiPoint3 firstEdge, otherFirstEdge, m_kN, m_kNxE0, otherFirstSideAxes[2];
    float m_fNdN, m_fNdF0, m_fNdF1, m_fNdF2, m_fNdD, m_fNdW;
    float m_fNxE0dD, otherFirstOrigins[2], m_fNxE0dW, otherFirstSpeeds[2];
    float m_fNxE0dF0, m_fNxE0dF1, otherFirstEdgeDeltas[7];
    NiPoint3 secondEdge, otherSecondEdge, m_kM, m_kMxF0, otherSecondSideAxes[2];
    float m_fMdM, secondFaceProjections[5];
    float m_fMxF0dD, otherSecondOrigins[2], m_fMxF0dW, otherSecondSpeeds[2];
    float m_fMxF0dE0, m_fMxF0dE1, otherSecondEdgeDeltas[7];
    unsigned m_uiAxis;
    float m_afPSort[3], m_afQSort[3];
    int m_aiPIndex[3], m_aiQIndex[3];
    float m_fTime, m_fIntrTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        m_uiAxis = side;
        memcpy_s(m_afPSort, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(m_aiPIndex, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(m_afQSort, sizeof(moving), moving, sizeof(moving));
        memcpy_s(m_aiQIndex, sizeof(order), order, sizeof(order));
    }
};

// src: REASONED from the separating axis of the first edges of both triangles
bool TestFirstEdgePairContact(NiTriIntersect* sweep) {
    float afPSort[3];
    int aiPIndex[3];
    float afQSort[3];
    int aiQIndex[3];
    sweep->edgeAxes[0] = sweep->firstEdge.cross(sweep->secondEdge);
    sweep->axisOrigins[0][0] = sweep->edgeAxes[0].dot(sweep->m_kD);
    sweep->axisSpeeds[0][0] = sweep->edgeAxes[0].dot(sweep->m_kW);
    sortProjections(0.0f, 0.0f, -sweep->m_fNdF0, afPSort, aiPIndex);
    const float& origin = sweep->axisOrigins[0][0];
    sortProjections(origin, origin, origin + sweep->secondFaceProjections[0], afQSort, aiQIndex);
    if (afQSort[0] > afPSort[2]) {
        if (afQSort[0] + sweep->m_fTime * sweep->axisSpeeds[0][0] > afPSort[2])
            return false;
        const float time = (afPSort[2] - afQSort[0]) / sweep->axisSpeeds[0][0];
        if (time > sweep->m_fIntrTime) {
            sweep->m_fIntrTime = time;
            sweep->recordContact(4, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    } else if (!(afQSort[2] >= afPSort[0])) {
        if (!(afQSort[2] + sweep->m_fTime * sweep->axisSpeeds[0][0] >= afPSort[0]))
            return false;
        const float distance = afPSort[0] - afQSort[2];
        const float time = distance / sweep->axisSpeeds[0][0];
        if (time > sweep->m_fIntrTime) {
            sweep->m_fIntrTime = time;
            sweep->recordContact(4, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindE0xF0

// @f4 0x141bf6e10  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:858
namespace ns_NiTriIntersect_FindE0xF1 {
struct NiPoint3 {
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float dot(const NiPoint3& b) const {
        return x * b.x + y * b.y + z * b.z;
    }

    NiPoint3 cross(const NiPoint3& b) const {
        NiPoint3 result = {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
        return result;
    }
};

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct NiTriIntersect {
    const NiPoint3* m_apkP[3];
    const NiPoint3* m_rkV0;
    const NiPoint3* m_apkQ[3];
    const NiPoint3* m_rkV1;
    NiPoint3 m_kD, m_kW, m_kNxM;
    float m_fNxMdNxM;
    NiPoint3 edgeAxes[4];
    float axisOrigins[3][3], axisSpeeds[3][3];
    NiPoint3 firstEdge, otherFirstEdge, m_kN, m_kNxE0, otherFirstSideAxes[2];
    float m_fNdN, m_fNdF0, m_fNdF1, m_fNdF2, m_fNdD, m_fNdW;
    float m_fNxE0dD, otherFirstOrigins[2], m_fNxE0dW, otherFirstSpeeds[2];
    float m_fNxE0dF0, m_fNxE0dF1, otherFirstEdgeDeltas[7];
    NiPoint3 secondEdge, otherSecondEdge, m_kM, m_kMxF0, otherSecondSideAxes[2];
    float m_fMdM, secondFaceProjections[5];
    float m_fMxF0dD, otherSecondOrigins[2], m_fMxF0dW, otherSecondSpeeds[2];
    float m_fMxF0dE0, m_fMxF0dE1, otherSecondEdgeDeltas[7];
    unsigned m_uiAxis;
    float m_afPSort[3], m_afQSort[3];
    int m_aiPIndex[3], m_aiQIndex[3];
    float m_fTime, m_fIntrTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        m_uiAxis = side;
        memcpy_s(m_afPSort, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(m_aiPIndex, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(m_afQSort, sizeof(moving), moving, sizeof(moving));
        memcpy_s(m_aiQIndex, sizeof(order), order, sizeof(order));
    }
};

// src: REASONED from the separating axis of the first edge of one triangle and second edge of the other
bool TestFirstEdgeAgainstSecondEdgeContact(NiTriIntersect* sweep) {
    float afPSort[3];
    int aiPIndex[3];
    float afQSort[3];
    int aiQIndex[3];
    sweep->edgeAxes[1] = sweep->firstEdge.cross(sweep->otherSecondEdge);
    sweep->axisOrigins[0][1] = sweep->edgeAxes[1].dot(sweep->m_kD);
    sweep->axisSpeeds[0][1] = sweep->edgeAxes[1].dot(sweep->m_kW);
    sortProjections(0.0f, 0.0f, -sweep->m_fNdF1, afPSort, aiPIndex);
    float origin = sweep->axisOrigins[0][1];
    sortProjections(origin, origin - sweep->secondFaceProjections[0], origin, afQSort, aiQIndex);
    if (afQSort[0] > afPSort[2]) {
        if (afQSort[0] + sweep->m_fTime * sweep->axisSpeeds[0][1] > afPSort[2])
            return false;
        const float time = (afPSort[2] - afQSort[0]) / sweep->axisSpeeds[0][1];
        if (time > sweep->m_fIntrTime) {
            sweep->m_fIntrTime = time;
            sweep->recordContact(8, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    } else if (!(afQSort[2] >= afPSort[0])) {
        if (!(afQSort[2] + sweep->m_fTime * sweep->axisSpeeds[0][1] >= afPSort[0]))
            return false;
        const float distance = afPSort[0] - afQSort[2];
        const float time = distance / sweep->axisSpeeds[0][1];
        if (time > sweep->m_fIntrTime) {
            sweep->m_fIntrTime = time;
            sweep->recordContact(8, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindE0xF1

// @f4 0x141bf7330  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:909
namespace ns_NiTriIntersect_FindE1xF0 {
struct NiPoint3 {
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float dot(const NiPoint3& b) const {
        return x * b.x + y * b.y + z * b.z;
    }

    NiPoint3 cross(const NiPoint3& b) const {
        NiPoint3 result = {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
        return result;
    }
};

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (c >= a) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct NiTriIntersect {
    const NiPoint3* m_apkP[3];
    const NiPoint3* m_rkV0;
    const NiPoint3* m_apkQ[3];
    const NiPoint3* m_rkV1;
    NiPoint3 m_kD, m_kW, m_kNxM;
    float m_fNxMdNxM;
    NiPoint3 edgeAxes[4];
    float axisOrigins[3][3], axisSpeeds[3][3];
    NiPoint3 firstEdge, otherFirstEdge, m_kN, m_kNxE0, otherFirstSideAxes[2];
    float m_fNdN, m_fNdF0, m_fNdF1, m_fNdF2, m_fNdD, m_fNdW;
    float m_fNxE0dD, otherFirstOrigins[2], m_fNxE0dW, otherFirstSpeeds[2];
    float m_fNxE0dF0, m_fNxE0dF1, otherFirstEdgeDeltas[7];
    NiPoint3 secondEdge, otherSecondEdge, m_kM, m_kMxF0, otherSecondSideAxes[2];
    float m_fMdM, secondFaceProjections[5];
    float m_fMxF0dD, otherSecondOrigins[2], m_fMxF0dW, otherSecondSpeeds[2];
    float m_fMxF0dE0, m_fMxF0dE1, otherSecondEdgeDeltas[7];
    unsigned m_uiAxis;
    float m_afPSort[3], m_afQSort[3];
    int m_aiPIndex[3], m_aiQIndex[3];
    float m_fTime, m_fIntrTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        m_uiAxis = side;
        memcpy_s(m_afPSort, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(m_aiPIndex, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(m_afQSort, sizeof(moving), moving, sizeof(moving));
        memcpy_s(m_aiQIndex, sizeof(order), order, sizeof(order));
    }
};

// src: REASONED from the separating axis of the second edge of one triangle and first edge of the other
bool TestSecondEdgeAgainstFirstEdgeContact(NiTriIntersect* sweep) {
    float afPSort[3];
    int aiPIndex[3];
    float afQSort[3];
    int aiQIndex[3];
    sweep->edgeAxes[2] = sweep->otherFirstEdge.cross(sweep->secondEdge);
    sweep->axisOrigins[1][0] = sweep->edgeAxes[2].dot(sweep->m_kD);
    sweep->axisSpeeds[1][0] = sweep->edgeAxes[2].dot(sweep->m_kW);
    const float delta = sweep->m_fNdF0;
    if (!(delta > 0.0f)) {
        if (0.0f <= delta) {
            afPSort[0] = 0.0f;
            afPSort[1] = delta;
            afPSort[2] = 0.0f;
            aiPIndex[0] = 0;
            aiPIndex[1] = 1;
            aiPIndex[2] = 2;
        } else {
            afPSort[0] = delta;
            afPSort[1] = 0.0f;
            afPSort[2] = 0.0f;
            aiPIndex[0] = 1;
            aiPIndex[1] = 0;
            aiPIndex[2] = 2;
        }
    } else {
        afPSort[0] = 0.0f;
        afPSort[1] = 0.0f;
        afPSort[2] = delta;
        aiPIndex[0] = 0;
        aiPIndex[1] = 2;
        aiPIndex[2] = 1;
    }
    const float& origin = sweep->axisOrigins[1][0];
    sortProjections(origin, origin, origin + sweep->secondFaceProjections[1], afQSort, aiQIndex);
    if (afQSort[0] > afPSort[2]) {
        if (afQSort[0] + sweep->m_fTime * sweep->axisSpeeds[1][0] > afPSort[2])
            return false;
        const float time = (afPSort[2] - afQSort[0]) / sweep->axisSpeeds[1][0];
        if (time > sweep->m_fIntrTime) {
            sweep->m_fIntrTime = time;
            sweep->recordContact(0x20, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    } else if (!(afQSort[2] >= afPSort[0])) {
        if (!(afQSort[2] + sweep->m_fTime * sweep->axisSpeeds[1][0] >= afPSort[0]))
            return false;
        const float distance = afPSort[0] - afQSort[2];
        const float time = distance / sweep->axisSpeeds[1][0];
        if (time > sweep->m_fIntrTime) {
            sweep->m_fIntrTime = time;
            sweep->recordContact(0x20, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindE1xF0

// @f4 0x141bf7650  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:934
namespace ns_NiTriIntersect_FindE1xF1 {
struct NiPoint3 {
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float dot(const NiPoint3& b) const {
        return x * b.x + y * b.y + z * b.z;
    }

    NiPoint3 cross(const NiPoint3& b) const {
        NiPoint3 result = {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
        return result;
    }
};

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct NiTriIntersect {
    const NiPoint3* m_apkP[3];
    const NiPoint3* m_rkV0;
    const NiPoint3* m_apkQ[3];
    const NiPoint3* m_rkV1;
    NiPoint3 m_kD, m_kW, m_kNxM;
    float m_fNxMdNxM;
    NiPoint3 edgeAxes[4];
    float axisOrigins[3][3], axisSpeeds[3][3];
    NiPoint3 firstEdge, otherFirstEdge, m_kN, m_kNxE0, otherFirstSideAxes[2];
    float m_fNdN, m_fNdF0, m_fNdF1, m_fNdF2, m_fNdD, m_fNdW;
    float m_fNxE0dD, otherFirstOrigins[2], m_fNxE0dW, otherFirstSpeeds[2];
    float m_fNxE0dF0, m_fNxE0dF1, otherFirstEdgeDeltas[7];
    NiPoint3 secondEdge, otherSecondEdge, m_kM, m_kMxF0, otherSecondSideAxes[2];
    float m_fMdM, secondFaceProjections[5];
    float m_fMxF0dD, otherSecondOrigins[2], m_fMxF0dW, otherSecondSpeeds[2];
    float m_fMxF0dE0, m_fMxF0dE1, otherSecondEdgeDeltas[7];
    unsigned m_uiAxis;
    float m_afPSort[3], m_afQSort[3];
    int m_aiPIndex[3], m_aiQIndex[3];
    float m_fTime, m_fIntrTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        m_uiAxis = side;
        memcpy_s(m_afPSort, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(m_aiPIndex, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(m_afQSort, sizeof(moving), moving, sizeof(moving));
        memcpy_s(m_aiQIndex, sizeof(order), order, sizeof(order));
    }
};

// src: REASONED from the separating axis of the two second edges
bool TestSecondEdgePairContact(NiTriIntersect* sweep) {
    float afPSort[3];
    int aiPIndex[3];
    float afQSort[3];
    int aiQIndex[3];
    sweep->edgeAxes[3] = sweep->otherFirstEdge.cross(sweep->otherSecondEdge);
    sweep->axisOrigins[1][1] = sweep->edgeAxes[3].dot(sweep->m_kD);
    sweep->axisSpeeds[1][1] = sweep->edgeAxes[3].dot(sweep->m_kW);
    const float delta = sweep->m_fNdF1;
    if (!(delta > 0.0f)) {
        if (0.0f <= delta) {
            afPSort[0] = 0.0f;
            afPSort[1] = delta;
            afPSort[2] = 0.0f;
            aiPIndex[0] = 0;
            aiPIndex[1] = 1;
            aiPIndex[2] = 2;
        } else {
            afPSort[0] = delta;
            afPSort[1] = 0.0f;
            afPSort[2] = 0.0f;
            aiPIndex[0] = 1;
            aiPIndex[1] = 0;
            aiPIndex[2] = 2;
        }
    } else {
        afPSort[0] = 0.0f;
        afPSort[1] = 0.0f;
        afPSort[2] = delta;
        aiPIndex[0] = 0;
        aiPIndex[1] = 2;
        aiPIndex[2] = 1;
    }
    float origin = sweep->axisOrigins[1][1];
    sortProjections(origin, origin - sweep->secondFaceProjections[1], origin, afQSort, aiQIndex);
    if (afQSort[0] > afPSort[2]) {
        if (afQSort[0] + sweep->m_fTime * sweep->axisSpeeds[1][1] > afPSort[2])
            return false;
        const float time = (afPSort[2] - afQSort[0]) / sweep->axisSpeeds[1][1];
        if (time > sweep->m_fIntrTime) {
            sweep->m_fIntrTime = time;
            sweep->recordContact(0x40, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    } else if (!(afQSort[2] >= afPSort[0])) {
        if (!(afQSort[2] + sweep->m_fTime * sweep->axisSpeeds[1][1] >= afPSort[0]))
            return false;
        const float distance = afPSort[0] - afQSort[2];
        const float time = distance / sweep->axisSpeeds[1][1];
        if (time > sweep->m_fIntrTime) {
            sweep->m_fIntrTime = time;
            sweep->recordContact(0x40, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindE1xF1

// @f4 0x141bf7ba0  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:984
namespace ns_NiTriIntersect_FindE2xF0 {

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (c >= a) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct NiTriIntersect {
    const Vector3* m_apkP[3];
    const Vector3* m_rkV0;
    const Vector3* m_apkQ[3];
    const Vector3* m_rkV1;
    Vector3 m_kD, m_kW, m_kNxM;
    float m_fNxMdNxM;
    Vector3 edgeAxes[4];
    float axisOrigins[3][3], axisSpeeds[3][3];
    Vector3 firstEdge, otherFirstEdge, m_kN, m_kNxE0, otherFirstSideAxes[2];
    float m_fNdN, m_fNdF0, m_fNdF1, m_fNdF2, m_fNdD, m_fNdW;
    float m_fNxE0dD, otherFirstOrigins[2], m_fNxE0dW, otherFirstSpeeds[2];
    float m_fNxE0dF0, m_fNxE0dF1, otherFirstEdgeDeltas[7];
    Vector3 secondEdge, otherSecondEdge, m_kM, m_kMxF0, otherSecondSideAxes[2];
    float m_fMdM, m_fMdE0, m_fMdE1, m_fMdE2, m_fMdD, m_fMdW;
    float m_fMxF0dD, otherSecondOrigins[2], m_fMxF0dW, otherSecondSpeeds[2];
    float m_fMxF0dE0, m_fMxF0dE1, otherSecondEdgeDeltas[7];
    unsigned m_uiAxis;
    float m_afPSort[3], m_afQSort[3];
    int m_aiPIndex[3], m_aiQIndex[3];
    float m_fTime, m_fIntrTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        m_uiAxis = side;
        memcpy_s(m_afPSort, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(m_aiPIndex, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(m_afQSort, sizeof(moving), moving, sizeof(moving));
        memcpy_s(m_aiQIndex, sizeof(order), order, sizeof(order));
    }
};

// src: REASONED from the projected third edge of the first triangle against the first edge of the second triangle
bool TestThirdEdgeAgainstFirstEdgeContact(NiTriIntersect* sweep) {
    float afPSort[3];
    int aiPIndex[3];
    float afQSort[3];
    int aiQIndex[3];
    sweep->axisOrigins[2][0] = sweep->axisOrigins[1][0] - sweep->axisOrigins[0][0];
    sweep->axisSpeeds[2][0] = sweep->axisSpeeds[1][0] - sweep->axisSpeeds[0][0];
    sweep->m_fMdE2 = sweep->m_fMdE1 - sweep->m_fMdE0;
    const float origin = sweep->axisOrigins[2][0];
    sortProjections(0.0f, sweep->m_fNdF0, sweep->m_fNdF0, afPSort, aiPIndex);
    sortProjections(origin, origin, sweep->m_fMdE2 + origin, afQSort, aiQIndex);
    if (afQSort[0] > afPSort[2]) {
        if (afQSort[0] + sweep->m_fTime * sweep->axisSpeeds[2][0] > afPSort[2])
            return false;
        const float time = (afPSort[2] - afQSort[0]) / sweep->axisSpeeds[2][0];
        if (time > sweep->m_fIntrTime) {
            sweep->m_fIntrTime = time;
            sweep->recordContact(0x100, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    } else if (!(afQSort[2] >= afPSort[0])) {
        if (!(afQSort[2] + sweep->m_fTime * sweep->axisSpeeds[2][0] >= afPSort[0]))
            return false;
        const float distance = afPSort[0] - afQSort[2];
        const float time = distance / sweep->axisSpeeds[2][0];
        if (time > sweep->m_fIntrTime) {
            sweep->m_fIntrTime = time;
            sweep->recordContact(0x100, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindE2xF0

// @f4 0x141bf7e20  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:1009
namespace ns_NiTriIntersect_FindE2xF1 {

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct NiTriIntersect {
    const Vector3* m_apkP[3];
    const Vector3* m_rkV0;
    const Vector3* m_apkQ[3];
    const Vector3* m_rkV1;
    Vector3 m_kD, m_kW, m_kNxM;
    float m_fNxMdNxM;
    Vector3 edgeAxes[4];
    float axisOrigins[3][3], axisSpeeds[3][3];
    Vector3 firstEdge, otherFirstEdge, m_kN, m_kNxE0, otherFirstSideAxes[2];
    float m_fNdN, m_fNdF0, m_fNdF1, m_fNdF2, m_fNdD, m_fNdW;
    float m_fNxE0dD, otherFirstOrigins[2], m_fNxE0dW, otherFirstSpeeds[2];
    float m_fNxE0dF0, m_fNxE0dF1, otherFirstEdgeDeltas[7];
    Vector3 secondEdge, otherSecondEdge, m_kM, m_kMxF0, otherSecondSideAxes[2];
    float m_fMdM, secondFaceProjections[5];
    float m_fMxF0dD, otherSecondOrigins[2], m_fMxF0dW, otherSecondSpeeds[2];
    float m_fMxF0dE0, m_fMxF0dE1, otherSecondEdgeDeltas[7];
    unsigned m_uiAxis;
    float m_afPSort[3], m_afQSort[3];
    int m_aiPIndex[3], m_aiQIndex[3];
    float m_fTime, m_fIntrTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        m_uiAxis = side;
        memcpy_s(m_afPSort, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(m_aiPIndex, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(m_afQSort, sizeof(moving), moving, sizeof(moving));
        memcpy_s(m_aiQIndex, sizeof(order), order, sizeof(order));
    }
};

// src: REASONED from the projected third edge of the first triangle against the second edge of the second triangle
bool TestThirdEdgeAgainstSecondEdgeContact(NiTriIntersect* sweep) {
    float afPSort[3];
    int aiPIndex[3];
    float afQSort[3];
    int aiQIndex[3];
    sweep->axisOrigins[2][1] = sweep->axisOrigins[1][1] - sweep->axisOrigins[0][1];
    sweep->axisSpeeds[2][1] = sweep->axisSpeeds[1][1] - sweep->axisSpeeds[0][1];
    sortProjections(0.0f, sweep->m_fNdF1, sweep->m_fNdF1, afPSort, aiPIndex);
    float origin = sweep->axisOrigins[2][1];
    sortProjections(origin, origin - sweep->secondFaceProjections[2], origin, afQSort, aiQIndex);
    if (afQSort[0] > afPSort[2]) {
        if (afQSort[0] + sweep->m_fTime * sweep->axisSpeeds[2][1] > afPSort[2])
            return false;
        const float time = (afPSort[2] - afQSort[0]) / sweep->axisSpeeds[2][1];
        if (time > sweep->m_fIntrTime) {
            sweep->m_fIntrTime = time;
            sweep->recordContact(0x200, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    } else if (!(afQSort[2] >= afPSort[0])) {
        if (!(afQSort[2] + sweep->m_fTime * sweep->axisSpeeds[2][1] >= afPSort[0]))
            return false;
        const float distance = afPSort[0] - afQSort[2];
        const float time = distance / sweep->axisSpeeds[2][1];
        if (time > sweep->m_fIntrTime) {
            sweep->m_fIntrTime = time;
            sweep->recordContact(0x200, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindE2xF1

// @f4 0x141bf80c0  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:1033
namespace ns_NiTriIntersect_FindE2xF2 {
struct NiTriIntersect {
    float geometry[44];
    float m_fE2xF0dD, m_fE2xF1dD, m_fE2xF2dD;
    float edgeProjections[6];
    float m_fE2xF0dW, m_fE2xF1dW, m_fE2xF2dW;
    float projectedAxes[21];
    float m_fNdF2;
    float edgeProducts[38];
    float m_fMdE2;
    float axisProducts[17];
    unsigned int m_uiAxis;
    float m_afPSort[3], m_afQSort[3];
    int m_aiPIndex[3], m_aiQIndex[3];
    float m_fTime, m_fIntrTime;
    bool FindE2xF2();
};

static inline void sortProjection(float a, float b, float c, float* projection, int* order)
{
    if (b <= c) {
        if (a <= b) {
            projection[0] = a;
            projection[1] = b;
            projection[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            projection[0] = b;
            projection[1] = a;
            projection[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            projection[0] = b;
            projection[1] = c;
            projection[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            projection[0] = a;
            projection[1] = c;
            projection[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            projection[0] = c;
            projection[1] = a;
            projection[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            projection[0] = c;
            projection[1] = b;
            projection[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

static inline void saveProjections(NiTriIntersect* sweep, const float (&first)[3],
                                   const int (&firstOrder)[3], const float (&second)[3],
                                   const int (&secondOrder)[3])
{
    sweep->m_uiAxis = 0x400;
    memcpy_s(sweep->m_afPSort, sizeof(first), first, sizeof(first));
    memcpy_s(sweep->m_aiPIndex, sizeof(firstOrder), firstOrder, sizeof(firstOrder));
    memcpy_s(sweep->m_afQSort, sizeof(second), second, sizeof(second));
    memcpy_s(sweep->m_aiQIndex, sizeof(secondOrder), secondOrder, sizeof(secondOrder));
}

bool NiTriIntersect::FindE2xF2()
{
    m_fE2xF2dD = m_fE2xF1dD - m_fE2xF0dD;
    m_fE2xF2dW = m_fE2xF1dW - m_fE2xF0dW;
    float afPSort[3], afQSort[3];
    int aiPIndex[3], aiQIndex[3];
    sortProjection(0.0f, m_fNdF2, m_fNdF2, afPSort, aiPIndex);
    const float base = m_fE2xF2dD;
    const float fQ1 = base - m_fMdE2;
    if (base <= fQ1) {
        afQSort[0] = base;
        afQSort[1] = fQ1;
        afQSort[2] = fQ1;
        aiQIndex[0] = 0;
        aiQIndex[1] = 1;
        aiQIndex[2] = 2;
    } else {
        afQSort[0] = fQ1;
        afQSort[1] = fQ1;
        afQSort[2] = base;
        aiQIndex[0] = 1;
        aiQIndex[1] = 2;
        aiQIndex[2] = 0;
    }
    if (afQSort[0] > afPSort[2]) {
        if (afQSort[0] + m_fTime * m_fE2xF2dW > afPSort[2])
            return false;
        const float time = (afPSort[2] - afQSort[0]) / m_fE2xF2dW;
        if (time > m_fIntrTime) {
            m_fIntrTime = time;
            saveProjections(this, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    } else if (!(afQSort[2] >= afPSort[0])) {
        if (!(afQSort[2] + m_fTime * m_fE2xF2dW >= afPSort[0]))
            return false;
        const float time = (afPSort[0] - afQSort[2]) / m_fE2xF2dW;
        if (time > m_fIntrTime) {
            m_fIntrTime = time;
            saveProjections(this, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindE2xF2

// @f4 0x141bf82e0  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:1058
namespace ns_NiTriIntersect_FindMxF0 {
struct NiPoint3 {
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float dot(const NiPoint3& b) const {
        return x * b.x + y * b.y + z * b.z;
    }

    NiPoint3 cross(const NiPoint3& b) const {
        NiPoint3 result = {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
        return result;
    }
};

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct NiTriIntersect {
    const NiPoint3* m_apkP[3];
    const NiPoint3* m_rkV0;
    const NiPoint3* m_apkQ[3];
    const NiPoint3* m_rkV1;
    NiPoint3 m_kD, m_kW, m_kNxM;
    float m_fNxMdNxM;
    NiPoint3 edgeAxes[4];
    float axisProjections[6][3];
    NiPoint3 firstEdge, otherFirstEdge, m_kN, m_kNxE0, otherFirstSideAxes[2];
    float m_fNdN, firstFaceProjections[5];
    float m_fNxE0dD, otherFirstOrigins[2], m_fNxE0dW, otherFirstSpeeds[2];
    float m_fNxE0dF0, m_fNxE0dF1, otherFirstEdgeDeltas[7];
    NiPoint3 secondEdge, otherSecondEdge, m_kM, m_kMxF0, otherSecondSideAxes[2];
    float m_fMdM, secondFaceProjections[5];
    float m_fMxF0dD, otherSecondOrigins[2], m_fMxF0dW, otherSecondSpeeds[2];
    float m_fMxF0dE0, m_fMxF0dE1, otherSecondEdgeDeltas[7];
    unsigned m_uiAxis;
    float m_afPSort[3], m_afQSort[3];
    int m_aiPIndex[3], m_aiQIndex[3];
    float m_fTime, m_fIntrTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        m_uiAxis = side;
        memcpy_s(m_afPSort, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(m_aiPIndex, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(m_afQSort, sizeof(moving), moving, sizeof(moving));
        memcpy_s(m_aiQIndex, sizeof(order), order, sizeof(order));
    }
};

// src: REASONED from the cross product and interval test for the swept triangles
bool TestSecondTriangleNormalCrossEdge0(NiTriIntersect* sweep) {
    float afQSort[3];
    int aiQIndex[3];
    float afPSort[3];
    int aiPIndex[3];
    sweep->m_fMdM = sweep->m_kM.dot(sweep->m_kM);
    sweep->m_kMxF0 = sweep->m_kM.cross(sweep->secondEdge);
    sweep->m_fMxF0dE0 = sweep->m_kMxF0.dot(sweep->firstEdge);
    sweep->m_fMxF0dE1 = sweep->m_kMxF0.dot(sweep->otherFirstEdge);
    aiQIndex[0] = 0;
    aiQIndex[1] = 1;
    aiQIndex[2] = 2;
    sweep->m_fMxF0dD = sweep->m_kMxF0.dot(sweep->m_kD);
    sweep->m_fMxF0dW = sweep->m_kMxF0.dot(sweep->m_kW);
    afQSort[0] = sweep->m_fMxF0dD;
    afQSort[1] = sweep->m_fMxF0dD;
    afQSort[2] = sweep->m_fMxF0dD + sweep->m_fMdM;
    const float a = 0.0f;
    const float b = sweep->m_fMxF0dE0;
    const float c = sweep->m_fMxF0dE1;
    sortProjections(a, b, c, afPSort, aiPIndex);
    if (afQSort[0] > afPSort[2]) {
        if (afQSort[0] + sweep->m_fTime * sweep->m_fMxF0dW > afPSort[2])
            return false;
        const float time = (afPSort[2] - afQSort[0]) / sweep->m_fMxF0dW;
        if (time > sweep->m_fIntrTime) {
            sweep->m_fIntrTime = time;
            sweep->recordContact(0x4000, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    } else if (!(afQSort[2] >= afPSort[0])) {
        if (!(afQSort[2] + sweep->m_fTime * sweep->m_fMxF0dW >= afPSort[0]))
            return false;
        const float distance = afPSort[0] - afQSort[2];
        const float time = distance / sweep->m_fMxF0dW;
        if (time > sweep->m_fIntrTime) {
            sweep->m_fIntrTime = time;
            sweep->recordContact(0x4000, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindMxF0

// @f4 0x141bf86a0  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:1086
namespace ns_NiTriIntersect_FindMxF1 {
struct NiPoint3 {
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float dot(const NiPoint3& b) const {
        return x * b.x + y * b.y + z * b.z;
    }

    NiPoint3 cross(const NiPoint3& b) const {
        NiPoint3 result = {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
        return result;
    }
};

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct NiTriIntersect {
    const NiPoint3* m_apkP[3];
    const NiPoint3* m_rkV0;
    const NiPoint3* m_apkQ[3];
    const NiPoint3* m_rkV1;
    NiPoint3 m_kD, m_kW, m_kNxM;
    float m_fNxMdNxM;
    NiPoint3 edgeAxes[4];
    float axisProjections[6][3];
    NiPoint3 firstEdge, otherFirstEdge, m_kN, m_kNxE0, otherFirstSideAxes[2];
    float m_fNdN, firstFaceProjections[5];
    float m_fNxE0dD, otherFirstOrigins[2], m_fNxE0dW, otherFirstSpeeds[2];
    float m_fNxE0dF0, m_fNxE0dF1, otherFirstEdgeDeltas[7];
    NiPoint3 secondEdge, otherSecondEdge, m_kM, m_kMxF0, otherSecondSideAxes[2];
    float m_fMdM, secondFaceProjections[5];
    float m_fMxF0dD, otherSecondOrigins[2], m_fMxF0dW, otherSecondSpeeds[2];
    float m_fMxF0dE0, m_fMxF0dE1, otherSecondEdgeDeltas[7];
    unsigned m_uiAxis;
    float m_afPSort[3], m_afQSort[3];
    int m_aiPIndex[3], m_aiQIndex[3];
    float m_fTime, m_fIntrTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        m_uiAxis = side;
        memcpy_s(m_afPSort, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(m_aiPIndex, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(m_afQSort, sizeof(moving), moving, sizeof(moving));
        memcpy_s(m_aiQIndex, sizeof(order), order, sizeof(order));
    }
    bool FindMxF1();
};

bool NiTriIntersect::FindMxF1() {
    float afQSort[3];
    int aiQIndex[3];
    float afPSort[3];
    int aiPIndex[3];
    otherSecondSideAxes[0] = m_kM.cross(otherSecondEdge);
    otherSecondEdgeDeltas[1] = otherSecondSideAxes[0].dot(firstEdge);
    otherSecondEdgeDeltas[2] = otherSecondSideAxes[0].dot(otherFirstEdge);
    aiQIndex[0] = 1;
    aiQIndex[1] = 0;
    aiQIndex[2] = 2;
    otherSecondOrigins[0] = otherSecondSideAxes[0].dot(m_kD);
    otherSecondSpeeds[0] = otherSecondSideAxes[0].dot(m_kW);
    afQSort[0] = otherSecondOrigins[0] - m_fMdM;
    afQSort[1] = otherSecondOrigins[0];
    afQSort[2] = otherSecondOrigins[0];
    const float a = 0.0f;
    const float b = otherSecondEdgeDeltas[1];
    const float c = otherSecondEdgeDeltas[2];
    sortProjections(a, b, c, afPSort, aiPIndex);
    if (afQSort[0] > afPSort[2]) {
        if (afQSort[0] + m_fTime * otherSecondSpeeds[0] > afPSort[2])
            return false;
        const float time = (afPSort[2] - afQSort[0]) / otherSecondSpeeds[0];
        if (time > m_fIntrTime) {
            m_fIntrTime = time;
            recordContact(0x8000, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    } else if (!(afQSort[2] >= afPSort[0])) {
        if (!(afQSort[2] + m_fTime * otherSecondSpeeds[0] >= afPSort[0]))
            return false;
        const float distance = afPSort[0] - afQSort[2];
        const float time = distance / otherSecondSpeeds[0];
        if (time > m_fIntrTime) {
            m_fIntrTime = time;
            recordContact(0x8000, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindMxF1

// @f4 0x141bf8a20  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:1113
namespace ns_NiTriIntersect_FindMxF2 {

static inline void sortProjections(float a, float b, float c,
                                   float (&moving)[3], int (&order)[3]) {
  if (b <= c) {
    if (a <= b) {
      moving[0] = a;
      moving[1] = b;
      moving[2] = c;
      order[0] = 0;
      order[1] = 1;
      order[2] = 2;
    } else if (a <= c) {
      moving[0] = b;
      moving[1] = a;
      moving[2] = c;
      order[0] = 1;
      order[1] = 0;
      order[2] = 2;
    } else {
      moving[0] = b;
      moving[1] = c;
      moving[2] = a;
      order[0] = 1;
      order[1] = 2;
      order[2] = 0;
    }
  } else {
    if (a <= c) {
      moving[0] = a;
      moving[1] = c;
      moving[2] = b;
      order[0] = 0;
      order[1] = 2;
      order[2] = 1;
    } else if (a <= b) {
      moving[0] = c;
      moving[1] = a;
      moving[2] = b;
      order[0] = 2;
      order[1] = 0;
      order[2] = 1;
    } else {
      moving[0] = c;
      moving[1] = b;
      moving[2] = a;
      order[0] = 2;
      order[1] = 1;
      order[2] = 0;
    }
  }
}

struct NiTriIntersect {
  const Vector3 *m_apkP[3];
  const Vector3 *m_rkV0;
  const Vector3 *m_apkQ[3];
  const Vector3 *m_rkV1;
  Vector3 m_kD, m_kW, m_kNxM;
  float m_fNxMdNxM;
  Vector3 edgeAxes[4];
  float axisProjections[6][3];
  Vector3 firstEdge, otherFirstEdge, m_kN, m_kNxE0,
      otherFirstSideAxes[2];
  float m_fNdN, firstFaceProjections[5];
  float m_fNxE0dD, otherFirstOrigins[2], m_fNxE0dW, otherFirstSpeeds[2];
  float m_fNxE0dF0, m_fNxE0dF1, otherFirstEdgeDeltas[7];
  Vector3 secondEdge, otherSecondEdge, m_kM, m_kMxF0,
      otherSecondSideAxes[2];
  float m_fMdM, secondFaceProjections[5];
  float m_fMxF0dD, otherSecondOrigins[2], m_fMxF0dW, otherSecondSpeeds[2];
  float m_fMxF0dE0, m_fMxF0dE1, otherSecondEdgeDeltas[7];
  unsigned m_uiAxis;
  float m_afPSort[3], m_afQSort[3];
  int m_aiPIndex[3], m_aiQIndex[3];
  float m_fTime, m_fIntrTime;

  void recordContact(unsigned side, const float (&stationary)[3],
                     const int (&fixedOrder)[3], const float (&moving)[3],
                     const int (&order)[3]) {
    m_uiAxis = side;
    memcpy_s(m_afPSort, sizeof(stationary), stationary,
             sizeof(stationary));
    memcpy_s(m_aiPIndex, sizeof(fixedOrder), fixedOrder,
             sizeof(fixedOrder));
    memcpy_s(m_afQSort, sizeof(moving), moving, sizeof(moving));
    memcpy_s(m_aiQIndex, sizeof(order), order, sizeof(order));
  }
};

// src: adjacent second-triangle tests and the third edge projection
bool TestSecondTriangleNormalCrossEdge2(NiTriIntersect *sweep) {
  float afQSort[3];
  int aiQIndex[3];
  float afPSort[3];
  int aiPIndex[3];
  sweep->otherSecondEdgeDeltas[4] =
      sweep->otherSecondEdgeDeltas[1] - sweep->m_fMxF0dE0;
  sweep->otherSecondEdgeDeltas[5] =
      sweep->otherSecondEdgeDeltas[2] - sweep->m_fMxF0dE1;
  sweep->otherSecondOrigins[1] =
      sweep->otherSecondOrigins[0] - sweep->m_fMxF0dD;
  sweep->otherSecondSpeeds[1] =
      sweep->otherSecondSpeeds[0] - sweep->m_fMxF0dW;
  afQSort[1] = afQSort[0] =
      sweep->otherSecondOrigins[1] - sweep->m_fMdM;
  afQSort[2] = sweep->otherSecondOrigins[1];
  aiQIndex[0] = 1;
  aiQIndex[1] = 2;
  aiQIndex[2] = 0;
  const float a = 0.0f;
  const float b = sweep->otherSecondEdgeDeltas[4];
  const float c = sweep->otherSecondEdgeDeltas[5];
  sortProjections(a, b, c, afPSort, aiPIndex);
  if (afQSort[0] > afPSort[2]) {
    if (afQSort[0] + sweep->m_fTime * sweep->otherSecondSpeeds[1] >
        afPSort[2])
      return false;
    const float time =
        (afPSort[2] - afQSort[0]) / sweep->otherSecondSpeeds[1];
    if (time > sweep->m_fIntrTime) {
      sweep->m_fIntrTime = time;
      sweep->recordContact(0x10000, afPSort, aiPIndex, afQSort,
                           aiQIndex);
    }
  } else if (!(afQSort[2] >= afPSort[0])) {
    if (!(afQSort[2] + sweep->m_fTime * sweep->otherSecondSpeeds[1] >=
          afPSort[0]))
      return false;
    const float distance = afPSort[0] - afQSort[2];
    const float time = distance / sweep->otherSecondSpeeds[1];
    if (time > sweep->m_fIntrTime) {
      sweep->m_fIntrTime = time;
      sweep->recordContact(0x10000, afPSort, aiPIndex, afQSort,
                           aiQIndex);
    }
  }
  return true;
}
}   // namespace ns_NiTriIntersect_FindMxF2

// @f4 0x141bf8c90  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:1140
namespace ns_NiTriIntersect_FindNxE0 {
struct NiPoint3 {
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float dot(const NiPoint3& b) const {
        return x * b.x + y * b.y + z * b.z;
    }

    NiPoint3 cross(const NiPoint3& b) const {
        NiPoint3 result = {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
        return result;
    }
};

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct NiTriIntersect {
    const NiPoint3* m_apkP[3];
    const NiPoint3* m_rkV0;
    const NiPoint3* m_apkQ[3];
    const NiPoint3* m_rkV1;
    NiPoint3 m_kD, m_kW, m_kNxM;
    float m_fNxMdNxM;
    NiPoint3 edgeAxes[4];
    float axisProjections[6][3];
    NiPoint3 firstEdge, otherFirstEdge, m_kN, m_kNxE0, otherFirstSideAxes[2];
    float m_fNdN, firstFaceProjections[5];
    float m_fNxE0dD, otherFirstOrigins[2], m_fNxE0dW, otherFirstSpeeds[2];
    float m_fNxE0dF0, m_fNxE0dF1, otherFirstEdgeDeltas[7];
    NiPoint3 secondEdge, otherSecondEdge, m_kM, m_kMxF0, otherSecondSideAxes[2];
    float m_fMdM, secondFaceProjections[5];
    float m_fMxF0dD, otherSecondOrigins[2], m_fMxF0dW, otherSecondSpeeds[2];
    float m_fMxF0dE0, m_fMxF0dE1, otherSecondEdgeDeltas[7];
    unsigned m_uiAxis;
    float m_afPSort[3], m_afQSort[3];
    int m_aiPIndex[3], m_aiQIndex[3];
    float m_fTime, m_fIntrTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        m_uiAxis = side;
        memcpy_s(m_afPSort, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(m_aiPIndex, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(m_afQSort, sizeof(moving), moving, sizeof(moving));
        memcpy_s(m_aiQIndex, sizeof(order), order, sizeof(order));
    }
};

// src: REASONED from the cross product and interval test for the swept triangles
bool TestFirstTriangleNormalCrossEdge0(NiTriIntersect* sweep) {
    float afPSort[3];
    int aiPIndex[3];
    float afQSort[3];
    int aiQIndex[3];
    sweep->m_fNdN = sweep->m_kN.dot(sweep->m_kN);
    sweep->m_kNxE0 = sweep->m_kN.cross(sweep->firstEdge);
    sweep->m_fNxE0dF0 = sweep->m_kNxE0.dot(sweep->secondEdge);
    sweep->m_fNxE0dF1 = sweep->m_kNxE0.dot(sweep->otherSecondEdge);
    afPSort[0] = afPSort[1] = 0;
    aiPIndex[0] = 0;
    aiPIndex[1] = 1;
    aiPIndex[2] = 2;
    afPSort[2] = sweep->m_fNdN;
    sweep->m_fNxE0dD = sweep->m_kNxE0.dot(sweep->m_kD);
    sweep->m_fNxE0dW = sweep->m_kNxE0.dot(sweep->m_kW);
    const float a = sweep->m_fNxE0dD;
    const float b = a + sweep->m_fNxE0dF0;
    const float c = a + sweep->m_fNxE0dF1;
    sortProjections(a, b, c, afQSort, aiQIndex);
    if (afQSort[0] > afPSort[2]) {
        if (afQSort[0] + sweep->m_fTime * sweep->m_fNxE0dW > afPSort[2])
            return false;
        const float time = (afPSort[2] - afQSort[0]) / sweep->m_fNxE0dW;
        if (time > sweep->m_fIntrTime) {
            sweep->m_fIntrTime = time;
            sweep->recordContact(0x800, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    } else if (!(afQSort[2] >= afPSort[0])) {
        if (!(afQSort[2] + sweep->m_fTime * sweep->m_fNxE0dW >= afPSort[0]))
            return false;
        const float distance = -afQSort[2];
        const float time = distance / sweep->m_fNxE0dW;
        if (time > sweep->m_fIntrTime) {
            sweep->m_fIntrTime = time;
            sweep->recordContact(0x800, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindNxE0

// @f4 0x141bf9050  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:1169
namespace ns_NiTriIntersect_FindNxE1 {
struct NiPoint3 {
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float dot(const NiPoint3& b) const {
        return x * b.x + y * b.y + z * b.z;
    }

    NiPoint3 cross(const NiPoint3& b) const {
        NiPoint3 result = {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
        return result;
    }
};

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct NiTriIntersect {
    const NiPoint3* m_apkP[3];
    const NiPoint3* m_rkV0;
    const NiPoint3* m_apkQ[3];
    const NiPoint3* m_rkV1;
    NiPoint3 m_kD, m_kW, m_kNxM;
    float m_fNxMdNxM;
    NiPoint3 edgeAxes[4];
    float axisProjections[6][3];
    NiPoint3 firstEdge, otherFirstEdge, m_kN, m_kNxE0, otherFirstSideAxes[2];
    float m_fNdN, firstFaceProjections[5];
    float m_fNxE0dD, otherFirstOrigins[2], m_fNxE0dW, otherFirstSpeeds[2];
    float m_fNxE0dF0, m_fNxE0dF1, otherFirstEdgeDeltas[7];
    NiPoint3 secondEdge, otherSecondEdge, m_kM, m_kMxF0, otherSecondSideAxes[2];
    float m_fMdM, secondFaceProjections[5];
    float m_fMxF0dD, otherSecondOrigins[2], m_fMxF0dW, otherSecondSpeeds[2];
    float m_fMxF0dE0, m_fMxF0dE1, otherSecondEdgeDeltas[7];
    unsigned m_uiAxis;
    float m_afPSort[3], m_afQSort[3];
    int m_aiPIndex[3], m_aiQIndex[3];
    float m_fTime, m_fIntrTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        m_uiAxis = side;
        memcpy_s(m_afPSort, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(m_aiPIndex, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(m_afQSort, sizeof(moving), moving, sizeof(moving));
        memcpy_s(m_aiQIndex, sizeof(order), order, sizeof(order));
    }
};

// src: REASONED from the cross product and interval test for the swept triangles
bool TestFirstTriangleNormalCrossEdge1(NiTriIntersect* sweep) {
    float afPSort[3];
    int aiPIndex[3];
    float afQSort[3];
    int aiQIndex[3];
    sweep->otherFirstSideAxes[0] = sweep->m_kN.cross(sweep->otherFirstEdge);
    sweep->otherFirstEdgeDeltas[1] = sweep->otherFirstSideAxes[0].dot(sweep->secondEdge);
    sweep->otherFirstEdgeDeltas[2] = sweep->otherFirstSideAxes[0].dot(sweep->otherSecondEdge);
    afPSort[1] = afPSort[2] = 0;
    aiPIndex[0] = 1;
    aiPIndex[1] = 0;
    aiPIndex[2] = 2;
    afPSort[0] = -sweep->m_fNdN;
    sweep->otherFirstOrigins[0] = sweep->otherFirstSideAxes[0].dot(sweep->m_kD);
    sweep->otherFirstSpeeds[0] = sweep->otherFirstSideAxes[0].dot(sweep->m_kW);
    const float a = sweep->otherFirstOrigins[0];
    const float b = a + sweep->otherFirstEdgeDeltas[1];
    const float c = a + sweep->otherFirstEdgeDeltas[2];
    sortProjections(a, b, c, afQSort, aiQIndex);
    if (afQSort[0] > afPSort[2]) {
        if (afQSort[0] + sweep->m_fTime * sweep->otherFirstSpeeds[0] > afPSort[2])
            return false;
        const float distance = -afQSort[0];
        const float time = distance / sweep->otherFirstSpeeds[0];
        if (time > sweep->m_fIntrTime) {
            sweep->m_fIntrTime = time;
            sweep->recordContact(0x1000, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    } else if (!(afQSort[2] >= afPSort[0])) {
        if (!(afQSort[2] + sweep->m_fTime * sweep->otherFirstSpeeds[0] >= afPSort[0]))
            return false;
        const float distance = afPSort[0] - afQSort[2];
        const float time = distance / sweep->otherFirstSpeeds[0];
        if (time > sweep->m_fIntrTime) {
            sweep->m_fIntrTime = time;
            sweep->recordContact(0x1000, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindNxE1

// @f4 0x141bf93e0  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:1197
namespace ns_NiTriIntersect_FindNxE2 {

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct NiTriIntersect {
    const Vector3* m_apkP[3];
    const Vector3* m_rkV0;
    const Vector3* m_apkQ[3];
    const Vector3* m_rkV1;
    Vector3 m_kD, m_kW, m_kNxM;
    float m_fNxMdNxM;
    Vector3 edgeAxes[4];
    float axisProjections[6][3];
    Vector3 firstEdge, otherFirstEdge, m_kN, m_kNxE0, otherFirstSideAxes[2];
    float m_fNdN, firstFaceProjections[5];
    float m_fNxE0dD, otherFirstOrigins[2], m_fNxE0dW, otherFirstSpeeds[2];
    float m_fNxE0dF0, m_fNxE0dF1, otherFirstEdgeDeltas[7];
    Vector3 secondEdge, otherSecondEdge, m_kM, m_kMxF0, otherSecondSideAxes[2];
    float m_fMdM, secondFaceProjections[5];
    float m_fMxF0dD, otherSecondOrigins[2], m_fMxF0dW, otherSecondSpeeds[2];
    float m_fMxF0dE0, m_fMxF0dE1, otherSecondEdgeDeltas[7];
    unsigned m_uiAxis;
    float m_afPSort[3], m_afQSort[3];
    int m_aiPIndex[3], m_aiQIndex[3];
    float m_fTime, m_fIntrTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        m_uiAxis = side;
        memcpy_s(m_afPSort, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(m_aiPIndex, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(m_afQSort, sizeof(moving), moving, sizeof(moving));
        memcpy_s(m_aiQIndex, sizeof(order), order, sizeof(order));
    }
};

// src: REASONED from the cross product and interval test for the swept triangles
bool TestFirstTriangleNormalCrossEdge2(NiTriIntersect* sweep) {
    float afPSort[3];
    int aiPIndex[3];
    float afQSort[3];
    int aiQIndex[3];
    sweep->otherFirstEdgeDeltas[4] = sweep->otherFirstEdgeDeltas[1] - sweep->m_fNxE0dF0;
    sweep->otherFirstEdgeDeltas[5] = sweep->otherFirstEdgeDeltas[2] - sweep->m_fNxE0dF1;
    sweep->otherFirstOrigins[1] = sweep->otherFirstOrigins[0] - sweep->m_fNxE0dD;
    sweep->otherFirstSpeeds[1] = sweep->otherFirstSpeeds[0] - sweep->m_fNxE0dW;
    afPSort[1] = afPSort[0] = -sweep->m_fNdN;
    afPSort[2] = 0.0f;
    aiPIndex[0] = 1;
    aiPIndex[1] = 2;
    aiPIndex[2] = 0;
    const float c = sweep->otherFirstOrigins[1] + sweep->otherFirstEdgeDeltas[5];
    const float b = sweep->otherFirstOrigins[1] + sweep->otherFirstEdgeDeltas[4];
    sortProjections(sweep->otherFirstOrigins[1], b, c, afQSort, aiQIndex);
    if (afQSort[0] > afPSort[2]) {
        if (afQSort[0] + sweep->m_fTime * sweep->otherFirstSpeeds[1] > afPSort[2])
            return false;
        const float distance = -afQSort[0];
        const float time = distance / sweep->otherFirstSpeeds[1];
        if (time > sweep->m_fIntrTime) {
            sweep->m_fIntrTime = time;
            sweep->recordContact(0x2000, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    } else if (!(afQSort[2] >= afPSort[0])) {
        if (!(afQSort[2] + sweep->m_fTime * sweep->otherFirstSpeeds[1] >= afPSort[0]))
            return false;
        const float distance = afPSort[0] - afQSort[2];
        const float time = distance / sweep->otherFirstSpeeds[1];
        if (time > sweep->m_fIntrTime) {
            sweep->m_fIntrTime = time;
            sweep->recordContact(0x2000, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindNxE2

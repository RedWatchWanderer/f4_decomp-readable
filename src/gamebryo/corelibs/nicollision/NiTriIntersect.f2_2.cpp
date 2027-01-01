// Functions of gamebryo/corelibs/nicollision/NiTriIntersect in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x141bf45c0  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:140
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

// The zero vector (NiPoint3::ZERO).
extern const NiPoint3 NiPoint3_ZERO;
// The smallest squared length (or plane-normal component) treated as non-zero.
extern const float NiTriIntersect_ms_fEpsilon;

// The same object as other matched units name it, where they treat the Find tests as free functions.
struct TriangleSweep;
bool TestSecondTriangleFaceContact(TriangleSweep* apSweep);
bool TestFirstEdgePairContact(TriangleSweep* apSweep);
bool TestFirstEdgeAgainstSecondEdgeContact(TriangleSweep* apSweep);
bool TestSecondEdgeAgainstFirstEdgeContact(TriangleSweep* apSweep);
bool TestSecondEdgePairContact(TriangleSweep* apSweep);
bool TestThirdEdgeAgainstFirstEdgeContact(TriangleSweep* apSweep);
bool TestThirdEdgeAgainstSecondEdgeContact(TriangleSweep* apSweep);
bool TestSecondTriangleNormalCrossEdge0(TriangleSweep* apSweep);
bool TestSecondTriangleNormalCrossEdge2(TriangleSweep* apSweep);
bool TestFirstTriangleNormalCrossEdge0(TriangleSweep* apSweep);
bool TestFirstTriangleNormalCrossEdge1(TriangleSweep* apSweep);
bool TestFirstTriangleNormalCrossEdge2(TriangleSweep* apSweep);

// Moving-triangle intersection: the separating-axis tests of two triangles, one moving with a constant velocity.
// src: PC_PDB_2019 (class and member function names); layout reasoned from the tests' reads
class NiTriIntersect {
public:
    bool Find(float fTime, float& rfTime, NiPoint3& kIntersect, bool bComputeNormals, NiPoint3* pkNormal0,
        NiPoint3* pkNormal1);

protected:
    bool FindN();
    bool FindE0xF2();
    bool FindE1xF2();
    bool FindE2xF2();
    bool FindMxF1();
    void LocateIntersection();
    TriangleSweep* Sweep() { return reinterpret_cast<TriangleSweep*>(this); }

    unsigned char m_initialState[0x40];
    NiPoint3 m_kD;           // 0x40
    NiPoint3 m_kW;           // 0x4c
    NiPoint3 m_kNxM;              // 0x58
    float m_fNxMdNxM;    // 0x64
    unsigned char m_firstState[0x90];
    NiPoint3 m_kN;             // 0xf8
    unsigned char m_secondState[0x34];
    float m_fNdD;         // 0x138
    float m_fNdW;            // 0x13c
    unsigned char m_thirdState[0x54];
    NiPoint3 m_kM;               // 0x194
    unsigned char m_axisState[0xac];
    float m_fTime;                  // 0x24c
    float m_fIntrTime;           // 0x250
    NiPoint3 m_kIntrPt;       // 0x254
};

// src: PC_PDB_2019 0x141bf45c0
bool NiTriIntersect::Find(float fTime, float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals,
    NiPoint3* pkNormal0, NiPoint3* pkNormal1)
{
    m_fTime = fTime;
    m_fIntrTime = 0.0f;
    if (!FindN())
        return false;
    if (!TestSecondTriangleFaceContact(Sweep()))
        return false;

    NiPoint3 kCross;
    kCross.x = m_kN.y * m_kM.z - m_kN.z * m_kM.y;
    kCross.y = m_kM.x * m_kN.z - m_kN.x * m_kM.z;
    kCross.z = m_kN.x * m_kM.y - m_kM.x * m_kN.y;
    m_kNxM = kCross;
    float fLengthSquared = kCross.x * kCross.x;
    fLengthSquared += kCross.y * kCross.y;
    fLengthSquared += kCross.z * kCross.z;
    m_fNxMdNxM = fLengthSquared;
    if (m_fNxMdNxM > NiTriIntersect_ms_fEpsilon) {
        if (!TestFirstEdgePairContact(Sweep()))
            return false;
        if (!TestFirstEdgeAgainstSecondEdgeContact(Sweep()))
            return false;
        if (!FindE0xF2())
            return false;
        if (!TestSecondEdgeAgainstFirstEdgeContact(Sweep()))
            return false;
        if (!TestSecondEdgePairContact(Sweep()))
            return false;
        if (!FindE1xF2())
            return false;
        if (!TestThirdEdgeAgainstFirstEdgeContact(Sweep()))
            return false;
        if (!TestThirdEdgeAgainstSecondEdgeContact(Sweep()))
            return false;
        if (!FindE2xF2())
            return false;
    } else {
        // The triangles' planes are parallel: move to the time the planes meet, if they do.
        if (fabsf(m_fNdW) > NiTriIntersect_ms_fEpsilon) {
            float t = -(m_fNdD / m_fNdW);
            m_kD += t * m_kW;
            m_kW.x = NiPoint3_ZERO.x;
            m_kW.y = NiPoint3_ZERO.y;
            m_kW.z = NiPoint3_ZERO.z;
        }
        if (!TestSecondTriangleNormalCrossEdge0(Sweep()))
            return false;
        if (!FindMxF1())
            return false;
        if (!TestSecondTriangleNormalCrossEdge2(Sweep()))
            return false;
        if (!TestFirstTriangleNormalCrossEdge0(Sweep()))
            return false;
        if (!TestFirstTriangleNormalCrossEdge1(Sweep()))
            return false;
        if (!TestFirstTriangleNormalCrossEdge2(Sweep()))
            return false;
    }

    LocateIntersection();
    fIntrTime = m_fIntrTime;
    kIntrPt = m_kIntrPt;
    if (bCalcNormals) {
        *pkNormal0 = m_kN;
        pkNormal0->Unitize();
        *pkNormal1 = m_kM;
        pkNormal1->Unitize();
    }
    return true;
}
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

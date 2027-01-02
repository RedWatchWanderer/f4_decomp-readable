// Functions of gamebryo/corelibs/nicollision/NiIntersector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <float.h>

// @f4 0x141bfbcc0  gamebryo/corelibs/nicollision/NiIntersector.cpp:48
struct Point3
{
    float x, y, z;
    bool operator==(const Point3& o) const { return o.x==x && o.y==y && o.z==z; }
};
static const float zero = 0.0f;
static const float noResult = FLT_MAX;
struct NiIntersector
{
    float m_fMaxTime;     // 04
    float m_fDerivativeTimeStep;     // 08
    float m_fInvDerivativeTimeStep;  // 0C
    float m_fPseudodistanceThreshold;     // 10
    int m_iMaxIterations;    // 14
    int m_eIntersectionType;     // 18
    float m_fContactTime;   // 1C
    virtual void vf0();
    virtual void Test();
    virtual void Find();
    virtual float Pseudodistance(const Point3& a, const Point3& b, float x);
    virtual void ComputeContactInformation(const Point3& a, const Point3& b);
    void NiIntersector_Find(const Point3& a, const Point3& b);
};
void NiIntersector::NiIntersector_Find(const Point3& kV0, const Point3& kV1)
{
    const float origin = 0.0f;
    float fT0 = origin;
    float fF0 = Pseudodistance(kV0, kV1, fT0);
    if (fF0 <= -m_fPseudodistanceThreshold)
    {
        m_fContactTime = fT0;
        m_eIntersectionType = 3;
        ComputeContactInformation(kV0, kV1);
        return;
    }
    if (fF0 <= FLT_EPSILON)
    {
        m_fContactTime = fT0;
        m_eIntersectionType = 2;
        ComputeContactInformation(kV0, kV1);
        return;
    }
    if (kV1 == kV0)
    {
        m_eIntersectionType = 1;
        m_fContactTime = noResult;
        return;
    }
    float fF1 = Pseudodistance(kV0, kV1, fT0 - m_fDerivativeTimeStep);
    float fFDer0 = (fF0 - fF1) * m_fInvDerivativeTimeStep;
    if (fFDer0 >= origin)
    {
        m_eIntersectionType = 1;
        m_fContactTime = noResult;
        return;
    }
    float fF2 = Pseudodistance(kV0, kV1, m_fMaxTime);
    if (fF2 > origin)
    {
        fF1 = Pseudodistance(kV0, kV1, m_fMaxTime - m_fDerivativeTimeStep);
        float fFDer1 = (fF2 - fF1) * m_fInvDerivativeTimeStep;
        if (fFDer1 < origin)
        {
            m_eIntersectionType = 1;
        m_fContactTime = noResult;
            return;
        }
    }
    for (int i = 1; i <= m_iMaxIterations; i++)
    {
        fT0 -= fF0 / fFDer0;
        if (fT0 > m_fMaxTime)
        {
            m_eIntersectionType = 1;
        m_fContactTime = noResult;
            return;
        }
        fF0 = Pseudodistance(kV0, kV1, fT0);
        if (fF0 <= m_fPseudodistanceThreshold)
        {
            m_fContactTime = fT0;
            m_eIntersectionType = 2;
            ComputeContactInformation(kV0, kV1);
            return;
        }
        fF1 = Pseudodistance(kV0, kV1, fT0 - m_fDerivativeTimeStep);
        fFDer0 = (fF0 - fF1) * m_fInvDerivativeTimeStep;
        if (fFDer0 >= origin)
        {
            m_eIntersectionType = 1;
        m_fContactTime = noResult;
            return;
        }
    }
    m_fContactTime = fT0;
    m_eIntersectionType = 2;
    ComputeContactInformation(kV0, kV1);
}

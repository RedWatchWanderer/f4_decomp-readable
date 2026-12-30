// Functions of gamebryo/corelibs/nicollision/NiIntersector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <float.h>

// @f4 0x141bfbcc0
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
    virtual float Evaluate(const Point3& a, const Point3& b, float x);
    virtual void Finish(const Point3& a, const Point3& b);
    void NiIntersector_Find(const Point3& a, const Point3& b);
};
void NiIntersector::NiIntersector_Find(const Point3& apPointA, const Point3& apPointB)
{
    const float origin = 0.0f;
    float x = origin;
    float fValue = Evaluate(apPointA, apPointB, x);
    if (fValue <= -m_fPseudodistanceThreshold)
    {
        m_fContactTime = x;
        m_eIntersectionType = 3;
        Finish(apPointA, apPointB);
        return;
    }
    if (fValue <= FLT_EPSILON)
    {
        m_fContactTime = x;
        m_eIntersectionType = 2;
        Finish(apPointA, apPointB);
        return;
    }
    if (apPointB == apPointA)
    {
        m_eIntersectionType = 1;
        m_fContactTime = noResult;
        return;
    }
    float fPrevValue = Evaluate(apPointA, apPointB, x - m_fDerivativeTimeStep);
    float slope = (fValue - fPrevValue) * m_fInvDerivativeTimeStep;
    if (slope >= origin)
    {
        m_eIntersectionType = 1;
        m_fContactTime = noResult;
        return;
    }
    float fMaxValue = Evaluate(apPointA, apPointB, m_fMaxTime);
    if (fMaxValue > origin)
    {
        fPrevValue = Evaluate(apPointA, apPointB, m_fMaxTime - m_fDerivativeTimeStep);
        float maxSlope = (fMaxValue - fPrevValue) * m_fInvDerivativeTimeStep;
        if (maxSlope < origin)
        {
            m_eIntersectionType = 1;
        m_fContactTime = noResult;
            return;
        }
    }
    for (int iIter = 1; iIter <= m_iMaxIterations; iIter++)
    {
        x = x - fValue / slope;
        if (x > m_fMaxTime)
        {
            m_eIntersectionType = 1;
        m_fContactTime = noResult;
            return;
        }
        fValue = Evaluate(apPointA, apPointB, x);
        if (fValue <= m_fPseudodistanceThreshold)
        {
            m_fContactTime = x;
            m_eIntersectionType = 2;
            Finish(apPointA, apPointB);
            return;
        }
        fPrevValue = Evaluate(apPointA, apPointB, x - m_fDerivativeTimeStep);
        slope = (fValue - fPrevValue) * m_fInvDerivativeTimeStep;
        if (slope >= origin)
        {
            m_eIntersectionType = 1;
        m_fContactTime = noResult;
            return;
        }
    }
    m_fContactTime = x;
    m_eIntersectionType = 2;
    Finish(apPointA, apPointB);
}

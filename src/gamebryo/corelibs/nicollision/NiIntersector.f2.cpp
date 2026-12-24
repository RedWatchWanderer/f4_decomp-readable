// Functions of gamebryo/corelibs/nicollision/NiIntersector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <float.h>

// @f4 0x141bfbcc0
namespace ns_NiIntersector_Find {
struct Point3
{
    float x, y, z;
    bool operator==(const Point3& o) const { return o.x==x && o.y==y && o.z==z; }
};
static const float zero = 0.0f;
static const float noResult = FLT_MAX;
struct CollisionSolver
{
    float m_fMaxX;     // 04
    float m_fStep;     // 08
    float m_fInvStep;  // 0C
    float m_fMinX;     // 10
    int m_iMaxIter;    // 14
    int m_iResult;     // 18
    float m_fResult;   // 1C
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual float Evaluate(const Point3& a, const Point3& b, float x);
    virtual void Finish(const Point3& a, const Point3& b);
    void NiIntersector_Find(const Point3& a, const Point3& b);
};
void CollisionSolver::NiIntersector_Find(const Point3& apPointA, const Point3& apPointB)
{
    const float origin = 0.0f;
    float x = origin;
    float fValue = Evaluate(apPointA, apPointB, x);
    if (fValue <= -m_fMinX)
    {
        m_fResult = x;
        m_iResult = 3;
        Finish(apPointA, apPointB);
        return;
    }
    if (fValue <= FLT_EPSILON)
    {
        m_fResult = x;
        m_iResult = 2;
        Finish(apPointA, apPointB);
        return;
    }
    if (apPointB == apPointA)
    {
        m_iResult = 1;
        m_fResult = noResult;
        return;
    }
    float fPrevValue = Evaluate(apPointA, apPointB, x - m_fStep);
    float slope = (fValue - fPrevValue) * m_fInvStep;
    if (slope >= origin)
    {
        m_iResult = 1;
        m_fResult = noResult;
        return;
    }
    float fMaxValue = Evaluate(apPointA, apPointB, m_fMaxX);
    if (fMaxValue > origin)
    {
        fPrevValue = Evaluate(apPointA, apPointB, m_fMaxX - m_fStep);
        float maxSlope = (fMaxValue - fPrevValue) * m_fInvStep;
        if (maxSlope < origin)
        {
            m_iResult = 1;
        m_fResult = noResult;
            return;
        }
    }
    for (int iIter = 1; iIter <= m_iMaxIter; iIter++)
    {
        x = x - fValue / slope;
        if (x > m_fMaxX)
        {
            m_iResult = 1;
        m_fResult = noResult;
            return;
        }
        fValue = Evaluate(apPointA, apPointB, x);
        if (fValue <= m_fMinX)
        {
            m_fResult = x;
            m_iResult = 2;
            Finish(apPointA, apPointB);
            return;
        }
        fPrevValue = Evaluate(apPointA, apPointB, x - m_fStep);
        slope = (fValue - fPrevValue) * m_fInvStep;
        if (slope >= origin)
        {
            m_iResult = 1;
        m_fResult = noResult;
            return;
        }
    }
    m_fResult = x;
    m_iResult = 2;
    Finish(apPointA, apPointB);
}
}   // namespace ns_NiIntersector_Find

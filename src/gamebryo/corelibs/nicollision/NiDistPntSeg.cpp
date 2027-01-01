// Functions of gamebryo/corelibs/nicollision/NiDistPntSeg in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x141bff460  gamebryo/corelibs/nicollision/NiDistPntSeg.cpp:24
struct NiPoint3
{
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3 operator-(const NiPoint3& o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
    float Dot(const NiPoint3& o) const { return x * o.x + y * o.y + z * o.z; }
};

struct Segment
{
    NiPoint3 m_kOrigin;      // 0x00
    NiPoint3 m_kDirection;        // 0x0c
};

float NiSqrDistance_Compute_NiPoint3_NiSegment(const NiPoint3& kPnt, const Segment* kSeg, float* fSegParam)
{
    NiPoint3 d = kPnt - kSeg->m_kOrigin;
    float dot = d.Dot(kSeg->m_kDirection);
    *fSegParam = dot;
    if (!(dot > 0.0f))
    {
        *fSegParam = 0.0f;
    }
    else
    {
        float yy = kSeg->m_kDirection.y * kSeg->m_kDirection.y;
        float zz = kSeg->m_kDirection.z * kSeg->m_kDirection.z;
        float xx = kSeg->m_kDirection.x * kSeg->m_kDirection.x;
        float fLenSqr = xx + yy + zz;
        if (dot >= fLenSqr)
        {
            *fSegParam = 1.0f;
            d = d - kSeg->m_kDirection;
        }
        else
        {
            float u = dot / fLenSqr;
            *fSegParam = u;
            d = d - kSeg->m_kDirection * u;
        }
    }
    return d.Dot(d);
}

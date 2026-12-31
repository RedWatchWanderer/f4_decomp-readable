// Functions of gamebryo/corelibs/nicollision/NiCollisionUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x141be2060  gamebryo/corelibs/nicollision/NiCollisionUtils.cpp:424
struct NiPoint3
{
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3& operator-=(const NiPoint3& other)
    {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }

    void SetCross(const NiPoint3& a, const NiPoint3& b)
    {
        x = a.y * b.z - a.z * b.y;
        y = a.z * b.x - a.x * b.z;
        z = a.x * b.y - a.y * b.x;
    }

    float Dot(const NiPoint3& other) const
    {
        return x * other.x + y * other.y + z * other.z;
    }
};

bool NiCollisionUtils_IntersectTriangle(const NiPoint3& kOrigin, const NiPoint3& kDir,
                   const NiPoint3& kV1, const NiPoint3& kV2, const NiPoint3& kV3,
                   bool bCull, NiPoint3& kIntersect, float& r, float& s, float& t)
{
    NiPoint3 kEdge1, kEdge2, kPt, offset, q;
    kEdge1 = kV2;
    kEdge1 -= kV1;
    kEdge2 = kV3;
    kEdge2 -= kV1;
    kPt.SetCross(kDir, kEdge2);
    const float fDet = kEdge1.Dot(kPt);

    if (fDet >= 1.0e-5f) {
        offset = kOrigin;
        offset -= kV1;
        s = offset.Dot(kPt);
        if (s < 0.0f || s > fDet)
            return false;
        q.SetCross(offset, kEdge1);
        t = kDir.Dot(q);
        if (t < 0.0f || s + t > fDet)
            return false;
        r = kEdge2.Dot(q);
        if (r < 0.0f)
            return false;
    } else if (fDet <= -1.0e-5f && !bCull) {
        offset = kOrigin;
        offset -= kV1;
        s = offset.Dot(kPt);
        if (s > 0.0f || s < fDet)
            return false;
        q.SetCross(offset, kEdge1);
        t = kDir.Dot(q);
        if (t > 0.0f || s + t < fDet)
            return false;
        r = kEdge2.Dot(q);
        if (r > 0.0f)
            return false;
    } else {
        return false;
    }

    const float inv_det = 1.0f / fDet;
    s *= inv_det;
    t *= inv_det;
    r *= inv_det;
    kIntersect = kDir;
    const float scale = r;
    kIntersect.x *= scale;
    kIntersect.y *= scale;
    kIntersect.z *= scale;
    kIntersect.x += kOrigin.x;
    kIntersect.y += kOrigin.y;
    kIntersect.z += kOrigin.z;
    return true;
}

// Functions of gamebryo/corelibs/nicollision/NiCollisionUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x141be2060
namespace ns_NiCollisionUtils_IntersectTriangle {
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

bool NiCollisionUtils_IntersectTriangle(const NiPoint3& origin, const NiPoint3& direction,
                   const NiPoint3& kV1, const NiPoint3& kV2, const NiPoint3& kV3,
                   bool frontOnly, NiPoint3& hit, float& distance, float& u, float& v)
{
    NiPoint3 edge1, edge2, p, offset, q;
    edge1 = kV2;
    edge1 -= kV1;
    edge2 = kV3;
    edge2 -= kV1;
    p.SetCross(direction, edge2);
    const float det = edge1.Dot(p);

    if (det >= 1.0e-5f) {
        offset = origin;
        offset -= kV1;
        u = offset.Dot(p);
        if (u < 0.0f || u > det)
            return false;
        q.SetCross(offset, edge1);
        v = direction.Dot(q);
        if (v < 0.0f || u + v > det)
            return false;
        distance = edge2.Dot(q);
        if (distance < 0.0f)
            return false;
    } else if (det <= -1.0e-5f && !frontOnly) {
        offset = origin;
        offset -= kV1;
        u = offset.Dot(p);
        if (u > 0.0f || u < det)
            return false;
        q.SetCross(offset, edge1);
        v = direction.Dot(q);
        if (v > 0.0f || u + v < det)
            return false;
        distance = edge2.Dot(q);
        if (distance > 0.0f)
            return false;
    } else {
        return false;
    }

    const float invDet = 1.0f / det;
    u *= invDet;
    v *= invDet;
    distance *= invDet;
    hit = direction;
    const float scale = distance;
    hit.x *= scale;
    hit.y *= scale;
    hit.z *= scale;
    hit.x += origin.x;
    hit.y += origin.y;
    hit.z += origin.z;
    return true;
}
}   // namespace ns_NiCollisionUtils_IntersectTriangle

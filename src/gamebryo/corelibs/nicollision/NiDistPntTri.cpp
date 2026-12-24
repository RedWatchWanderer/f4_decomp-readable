// Functions of gamebryo/corelibs/nicollision/NiDistPntTri in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x141c02b40
namespace ns_NiSqrDistance_Compute_NiPoint3_NiTrigon_float_float {
struct TriangleVector
{
    float x, y, z;
    float squaredLength() const { return x * x + y * y + z * z; }
    float dot(const TriangleVector& rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
};

struct EdgeTriangle
{
    TriangleVector origin, edge0, edge1;
};

float NiSqrDistance_Compute_NiPoint3_NiTrigon_float_float(const TriangleVector& point, const EdgeTriangle& tri, float& s, float& t)
{
    TriangleVector offset(tri.origin);
    offset.x -= point.x;
    offset.y -= point.y;
    offset.z -= point.z;
    const float edge0Sq = tri.edge0.squaredLength();
    const float edgeDot = tri.edge0.dot(tri.edge1);
    const float edge1Sq = tri.edge1.squaredLength();
    const float offset0 = tri.edge0.dot(offset);
    const float offset1 = tri.edge1.dot(offset);
    const float offsetSq = offset.squaredLength();
    const float det = fabsf(edge0Sq * edge1Sq - edgeDot * edgeDot);
    s = edgeDot * offset1 - edge1Sq * offset0;
    t = edgeDot * offset0 - edge0Sq * offset1;
    if (s + t <= det) {
        if (s < 0.0f) {
            if (t < 0.0f) {
                if (offset0 < 0.0f) {
                    t = 0.0f;
                    if (-offset0 >= edge0Sq) {
                        s = 1.0f;
                        return fabsf(edge0Sq + 2.0f * offset0 + offsetSq);
                    } else {
                        s = -offset0 / edge0Sq;
                        return fabsf(offset0 * s + offsetSq);
                    }
                } else {
                    s = 0.0f;
                    if (offset1 >= 0.0f) {
                        t = 0.0f;
                        return fabsf(offsetSq);
                    } else if (-offset1 >= edge1Sq) {
                        t = 1.0f;
                        return fabsf(edge1Sq + 2.0f * offset1 + offsetSq);
                    } else {
                        t = -offset1 / edge1Sq;
                        return fabsf(offset1 * t + offsetSq);
                    }
                }
            } else {
                s = 0.0f;
                if (offset1 >= 0.0f) {
                    t = 0.0f;
                    return fabsf(offsetSq);
                } else if (-offset1 >= edge1Sq) {
                    t = 1.0f;
                    return fabsf(edge1Sq + 2.0f * offset1 + offsetSq);
                } else {
                    t = -offset1 / edge1Sq;
                    return fabsf(offset1 * t + offsetSq);
                }
            }
        } else if (t < 0.0f) {
            t = 0.0f;
            if (offset0 >= 0.0f) {
                s = 0.0f;
                return fabsf(offsetSq);
            } else if (-offset0 >= edge0Sq) {
                s = 1.0f;
                return fabsf(edge0Sq + 2.0f * offset0 + offsetSq);
            } else {
                s = -offset0 / edge0Sq;
                return fabsf(offset0 * s + offsetSq);
            }
        } else {
            const float invDet = 1.0f / det;
            s *= invDet;
            t *= invDet;
            return fabsf(s * (edge0Sq * s + edgeDot * t + 2.0f * offset0) + t * (edgeDot * s + edge1Sq * t + 2.0f * offset1) + offsetSq);
        }
    } else if (s < 0.0f) {
        const float start = edgeDot + offset0;
        const float end = edge1Sq + offset1;
        if (end > start) {
            const float num = end - start;
            const float denom = edge0Sq - 2.0f * edgeDot + edge1Sq;
            if (num >= denom) {
                s = 1.0f;
                t = 0.0f;
                return fabsf(edge0Sq + 2.0f * offset0 + offsetSq);
            } else {
                s = num / denom;
                t = 1.0f - s;
                return fabsf(edge1Sq + 2.0f * offset1 + offsetSq - num * s);
            }
        } else {
            s = 0.0f;
            if (end <= 0.0f) {
                t = 1.0f;
                return fabsf(edge1Sq + 2.0f * offset1 + offsetSq);
            } else if (offset1 >= 0.0f) {
                t = 0.0f;
                return fabsf(offsetSq);
            } else {
                t = -offset1 / edge1Sq;
                return fabsf(t * offset1 + offsetSq);
            }
        }
    } else if (t < 0.0f) {
        const float start = edgeDot + offset1;
        const float end = edge0Sq + offset0;
        if (end > start) {
            const float num = end - start;
            const float denom = edge0Sq - 2.0f * edgeDot + edge1Sq;
            if (num >= denom) {
                t = 1.0f;
                s = 0.0f;
                return fabsf(edge1Sq + 2.0f * offset1 + offsetSq);
            } else {
                t = num / denom;
                s = 1.0f - t;
                return fabsf(edge0Sq + 2.0f * offset0 + offsetSq - num * t);
            }
        } else {
            t = 0.0f;
            if (end <= 0.0f) {
                s = 1.0f;
                return fabsf(edge0Sq + 2.0f * offset0 + offsetSq);
            } else if (offset0 >= 0.0f) {
                s = 0.0f;
                return fabsf(offsetSq);
            } else {
                s = -offset0 / edge0Sq;
                return fabsf(s * offset0 + offsetSq);
            }
        }
    } else {
        const float num = (edge1Sq + offset1) - (edgeDot + offset0);
        if (num <= 0.0f) {
            s = 0.0f;
            t = 1.0f;
            return fabsf(edge1Sq + 2.0f * offset1 + offsetSq);
        } else {
            const float denom = edge0Sq - 2.0f * edgeDot + edge1Sq;
            if (num >= denom) {
                s = 1.0f;
                t = 0.0f;
                return fabsf(edge0Sq + 2.0f * offset0 + offsetSq);
            } else {
                s = num / denom;
                t = 1.0f - s;
                return fabsf(edge1Sq + 2.0f * offset1 + offsetSq - num * s);
            }
        }
    }
}
}   // namespace ns_NiSqrDistance_Compute_NiPoint3_NiTrigon_float_float

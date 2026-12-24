// Functions of gamebryo/corelibs/nicollision/NiDistTriPgm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x141c02240
namespace ns_NiSqrDistance_Compute_NiTrigon_NiParallelogram_float_float_float_float {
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
struct NiSegment { NiPoint3 origin, direction; };
struct NiTrigon { NiPoint3 origin, edge0, edge1; };
struct NiParallelogram { NiPoint3 origin, edge0, edge1; };
float NiSqrDistance_Compute_NiSegment_NiParallelogram_float_float_float(const NiSegment&, const NiParallelogram&, float&, float&, float&);
float NiSqrDistance_Compute_NiSegment_NiTrigon_float_float_float(const NiSegment&, const NiTrigon&, float&, float&, float&);
namespace NiSqrDistance {
    float Compute(const NiTrigon&, const NiParallelogram&, float&, float&, float&, float&);
}

// src: NiSqrDistance geometry types and overload identified in the 1.10.155 PDB.
float NiSqrDistance::Compute(const NiTrigon& tri, const NiParallelogram& pgm,
                             float& tri0, float& tri1, float& pgm0, float& pgm1)
{
    float p0, t1, t0, p1;
    NiSegment edge;
    edge.origin = tri.origin;
    edge.direction = tri.edge0;
    float best = NiSqrDistance_Compute_NiSegment_NiParallelogram_float_float_float(edge, pgm, tri0, pgm0, pgm1);
    tri1 = 0.0f;

    edge.direction = tri.edge1;
    float distance = NiSqrDistance_Compute_NiSegment_NiParallelogram_float_float_float(edge, pgm, t1, p0, p1);
    t0 = 0.0f;
    if (distance < best) {
        best = distance;
        tri0 = t0;
        tri1 = t1;
        pgm0 = p0;
        pgm1 = p1;
    }

    edge.origin += tri.edge0;
    edge.direction -= tri.edge0;
    distance = NiSqrDistance_Compute_NiSegment_NiParallelogram_float_float_float(edge, pgm, t1, p0, p1);
    t0 = 1.0f - t1;
    if (distance < best) {
        best = distance;
        tri0 = t0;
        tri1 = t1;
        pgm0 = p0;
        pgm1 = p1;
    }

    edge.origin = pgm.origin;
    edge.direction = pgm.edge0;
    distance = NiSqrDistance_Compute_NiSegment_NiTrigon_float_float_float(edge, tri, p0, t0, t1);
    p1 = 0.0f;
    if (distance < best) {
        best = distance;
        tri0 = t0;
        tri1 = t1;
        pgm0 = p0;
        pgm1 = p1;
    }

    edge.direction = pgm.edge1;
    distance = NiSqrDistance_Compute_NiSegment_NiTrigon_float_float_float(edge, tri, p1, t0, t1);
    p0 = 0.0f;
    if (distance < best) {
        best = distance;
        tri0 = t0;
        tri1 = t1;
        pgm0 = p0;
        pgm1 = p1;
    }

    edge.origin = pgm.origin + pgm.edge1;
    edge.direction = pgm.edge0;
    distance = NiSqrDistance_Compute_NiSegment_NiTrigon_float_float_float(edge, tri, p0, t0, t1);
    p1 = 1.0f;
    if (distance < best) {
        best = distance;
        tri0 = t0;
        tri1 = t1;
        pgm0 = p0;
        pgm1 = p1;
    }

    edge.origin = pgm.origin + pgm.edge0;
    edge.direction = pgm.edge1;
    distance = NiSqrDistance_Compute_NiSegment_NiTrigon_float_float_float(edge, tri, p1, t0, t1);
    if (distance < best) {
        best = distance;
        tri0 = t0;
        tri1 = t1;
        pgm0 = 1.0f;
        pgm1 = p1;
    }
    return best;
}
}   // namespace ns_NiSqrDistance_Compute_NiTrigon_NiParallelogram_float_float_float_float

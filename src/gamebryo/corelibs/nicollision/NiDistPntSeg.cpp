// Functions of gamebryo/corelibs/nicollision/NiDistPntSeg in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x141bff460
namespace ns_NiSqrDistance_Compute_NiPoint3_NiSegment_float {
struct Point
{
    float x, y, z;

    Point() {}
    Point(float x, float y, float z) : x(x), y(y), z(z) {}
    Point operator-(const Point& o) const { return Point(x - o.x, y - o.y, z - o.z); }
    Point operator*(float s) const { return Point(x * s, y * s, z * s); }
    float Dot(const Point& o) const { return x * o.x + y * o.y + z * o.z; }
};

struct Segment
{
    Point start;      // 0x00
    Point dir;        // 0x0c
};

float NiSqrDistance_Compute_NiPoint3_NiSegment_float(const Point* p, const Segment* s, float* t)
{
    Point d = *p - s->start;
    float dot = d.Dot(s->dir);
    *t = dot;
    if (!(dot > 0.0f))
    {
        *t = 0.0f;
    }
    else
    {
        float yy = s->dir.y * s->dir.y;
        float zz = s->dir.z * s->dir.z;
        float xx = s->dir.x * s->dir.x;
        float len2 = xx + yy + zz;
        if (dot >= len2)
        {
            *t = 1.0f;
            d = d - s->dir;
        }
        else
        {
            float u = dot / len2;
            *t = u;
            d = d - s->dir * u;
        }
    }
    return d.Dot(d);
}
}   // namespace ns_NiSqrDistance_Compute_NiPoint3_NiSegment_float

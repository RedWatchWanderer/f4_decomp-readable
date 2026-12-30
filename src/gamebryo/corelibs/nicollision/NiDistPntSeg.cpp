// Functions of gamebryo/corelibs/nicollision/NiDistPntSeg in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x141bff460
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
    NiPoint3 start;      // 0x00
    NiPoint3 dir;        // 0x0c
};

float NiSqrDistance_Compute_NiPoint3_NiSegment(const NiPoint3* p, const Segment* s, float* t)
{
    NiPoint3 d = *p - s->start;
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

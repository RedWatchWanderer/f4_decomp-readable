// Functions of bspathfinding/BSNavmeshMath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x1424c5010
namespace ns_BSNavmeshMath_IsPointLeft_NiPoint3_NiPoint3_NiPoint3 {
struct Vec2
{
    float x;
    float y;

    Vec2() {}
    Vec2(float ax, float ay) : x(ax), y(ay) {}
};

inline Vec2 Sub(Vec2 a, const Vec2& b)
{
    Vec2 d;
    d.x = a.x - b.x;
    d.y = a.y - b.y;
    return d;
}

// Counter-clockwise perpendicular.
inline Vec2 Perp(const Vec2& a)
{
    return Vec2(-a.y, a.x);
}

inline float Dot(const Vec2& a, const Vec2& b)
{
    return a.x * b.x + a.y * b.y;
}

// True when r lies strictly to the left of the directed line p -> q.
inline bool IsLeft(const Vec2& p, const Vec2& q, const Vec2& r)
{
    Vec2 n = Perp(Sub(q, p));
    return Dot(n, Sub(r, p)) > 0.0f;
}

// Orientation test on copies of the three points.
bool BSNavmeshMath_IsPointLeft(const Vec2& p, const Vec2& q, const Vec2& r)
{
    return IsLeft(Vec2(p.x, p.y), Vec2(q.x, q.y), Vec2(r.x, r.y));
}
}   // namespace ns_BSNavmeshMath_IsPointLeft_NiPoint3_NiPoint3_NiPoint3

// @f4 0x1424c50a0
namespace ns_BSNavmeshMath_IsPointLeft_NiPoint2_NiPoint2_NiPoint2 {
class NiPoint2
{
public:
    float x;
    float y;

    NiPoint2 operator-(const NiPoint2& other) const
    {
        NiPoint2 difference = *this;
        difference.x -= other.x;
        difference.y -= other.y;
        return difference;
    }

    float Dot(const NiPoint2& other) const
    {
        return x * other.x + y * other.y;
    }
};

class BSNavmeshMath
{
public:
    static bool IsPointLeft(const NiPoint2& start, const NiPoint2& end, const NiPoint2& point);
};

// src: PC_PDB_2019 0x1424c50a0
bool BSNavmeshMath::IsPointLeft(const NiPoint2& start, const NiPoint2& end, const NiPoint2& point)
{
    const NiPoint2 edge = end - start;
    const NiPoint2 normal = {-edge.y, edge.x};
    const NiPoint2 offset = point - start;
    return offset.Dot(normal) > 0.0f;
}
}   // namespace ns_BSNavmeshMath_IsPointLeft_NiPoint2_NiPoint2_NiPoint2

// @f4 0x1424c5470
namespace ns_BSNavmeshMath_ProjectPointOntoSegment_NiPoint3_NiPoint3_NiPoint3_NiPoint3 {
class NiPoint3 {
public:
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3 operator-(const NiPoint3& other) const
    {
        return NiPoint3(x - other.x, y - other.y, z - other.z);
    }

    NiPoint3& operator-=(const NiPoint3& other)
    {
        x -= other.x;
        z -= other.z;
        y -= other.y;
        return *this;
    }

    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    float Dot(const NiPoint3& other) const
    {
        return x * other.x + y * other.y + z * other.z;
    }

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class BSNavmeshMath {
public:
    static void ProjectPointOntoSegment(const NiPoint3& point, const NiPoint3& start,
                                       const NiPoint3& end, NiPoint3& result);
};

// src: PC_PDB_2019 0x1424c5470
void BSNavmeshMath::ProjectPointOntoSegment(const NiPoint3& point, const NiPoint3& start,
                                          const NiPoint3& end, NiPoint3& result)
{
    NiPoint3 edge = end - start;
    NiPoint3 offset = point;
    offset -= start;
    const float projection = offset.Dot(edge);
    if (!(projection > 0.0f)) {
        result = start;
        return;
    }

    const float lengthSquared = edge.y * edge.y + edge.x * edge.x + edge.z * edge.z;
    if (projection >= lengthSquared) {
        result = end;
        return;
    }

    edge *= projection / lengthSquared;
    edge += start;
    result.x = edge.x;
    result.y = edge.y;
    result.z = edge.z;
}
}   // namespace ns_BSNavmeshMath_ProjectPointOntoSegment_NiPoint3_NiPoint3_NiPoint3_NiPoint3

// @f4 0x1424c7180
namespace ns_BSNavmeshMath_ClosestPointOnSegmentToLine_NiPoint2_NiPoint2_NiPoint2_NiPoint2_NiPoint2 {
struct NavPoint2 {
    float x, y;

    NavPoint2& operator-=(const NavPoint2& other) {
        x -= other.x;
        y -= other.y;
        return *this;
    }

    NavPoint2 operator-(const NavPoint2& other) const {
        NavPoint2 copy = *this;
        copy -= other;
        return copy;
    }

    NavPoint2& operator+=(const NavPoint2& other) {
        x += other.x;
        y += other.y;
        return *this;
    }

    NavPoint2 operator*(float factor) const {
        NavPoint2 scaled = *this;
        scaled.x *= factor;
        scaled.y *= factor;
        return scaled;
    }

    float lengthSquared() const {
        return x * x + y * y;
    }
};

static inline float twiceArea(const NavPoint2& a, const NavPoint2& b, const NavPoint2& c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

void BSNavmeshMath_ClosestPointOnSegmentToLine(const NavPoint2& a, const NavPoint2& b, const NavPoint2& c, const NavPoint2& d, NavPoint2& result)
{
    float sideB = twiceArea(b, c, d);
    float sideA = twiceArea(a, c, d);
    float sideC = twiceArea(c, a, b);
    float sideD = sideC + sideA - sideB;
    float fraction = sideC / (sideC - sideD);
    NavPoint2 intersection(c);
    NavPoint2 delta(d);
    delta -= c;
    intersection += delta * fraction;
    if (sideA * sideB > 0.0f) {
        if (!((intersection - a).lengthSquared() >= (intersection - b).lengthSquared()))
            result = a;
        else
            result = b;
    } else {
        result = intersection;
    }
}
}   // namespace ns_BSNavmeshMath_ClosestPointOnSegmentToLine_NiPoint2_NiPoint2_NiPoint2_NiPoint2_NiPoint2

// @f4 0x1424c7fb0
namespace ns_BSNavmeshMath_CheckSegmentsOverlap_NiPoint3_NiPoint3_NiPoint3_NiPoint3_float_float {

class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator-(const NiPoint3& rhs) const { return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
    float Dot(const NiPoint3& rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
};

class BSNavmeshMath
{
public:
    static bool CheckSegmentsOverlap(NiPoint3 const& arSegment1Start, NiPoint3 const& arSegment1End,
                                     NiPoint3 const& arSegment2Start, NiPoint3 const& arSegment2End,
                                     float& arfOverlapStart, float& arfOverlapEnd);
};

// src: PC_PDB_2019 0x1424c7fb0
bool BSNavmeshMath::CheckSegmentsOverlap(NiPoint3 const& arSegment1Start, NiPoint3 const& arSegment1End,
                                         NiPoint3 const& arSegment2Start, NiPoint3 const& arSegment2End,
                                         float& arfOverlapStart, float& arfOverlapEnd)
{
    const NiPoint3 kSegment1 = arSegment1End - arSegment1Start;
    const float fLengthSquared = kSegment1.SqrLength();
    const float fStart = (arSegment2Start - arSegment1Start).Dot(kSegment1);
    if (fStart >= fLengthSquared)
        return false;

    const float fEnd = (arSegment2End - arSegment1Start).Dot(kSegment1);
    if (fEnd > 0.0f)
    {
        const float fInvLengthSquared = 1.0f / fLengthSquared;
        const float fOverlapStart = fInvLengthSquared * fStart;
        arfOverlapStart = fOverlapStart > 0.0f ? fOverlapStart : 0.0f;
        float fOverlapEnd = fInvLengthSquared * fEnd;
        if (fOverlapEnd >= 1.0f)
            fOverlapEnd = 1.0f;
        arfOverlapEnd = fOverlapEnd;
        return true;
    }
    return false;
}
}   // namespace ns_BSNavmeshMath_CheckSegmentsOverlap_NiPoint3_NiPoint3_NiPoint3_NiPoint3_float_float

// @f4 0x1424c82c0
namespace ns_BSNavmeshMath_SegmentCircleIntersection {
// src: PC_PDB_2019 0x1424c82c0
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ix, float iy, float iz) : x(ix), y(iy), z(iz) {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
    NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }
    NiPoint3 operator-(const NiPoint3& o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    NiPoint3 operator+(const NiPoint3& o) const { return NiPoint3(x + o.x, y + o.y, z + o.z); }
    float Dot(const NiPoint3& o) const { return x * o.x + y * o.y + z * o.z; }
    NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
};

class BSNavmeshMath {
public:
    static bool SegmentCircleIntersection(const NiPoint3& aSegmentStart, const NiPoint3& aSegmentEnd,
                                          const NiPoint3& aCircleCenter, float afCircleRadius);
};

bool BSNavmeshMath::SegmentCircleIntersection(const NiPoint3& aSegmentStart, const NiPoint3& aSegmentEnd,
                                              const NiPoint3& aCircleCenter, float afCircleRadius)
{

    NiPoint3 closest = aSegmentStart;
    NiPoint3 d = aSegmentEnd - aSegmentStart;
    float t = (aCircleCenter - aSegmentStart).Dot(d);
    if (t > 0.0f) {
        float len2 = d.Dot(d);
        if (!(len2 > t)) {
            closest = aSegmentEnd;
        } else {
            closest = aSegmentStart + d * (t / len2);
        }
    }
    NiPoint3 diff = aCircleCenter - closest;
    return afCircleRadius * afCircleRadius > diff.Dot(diff);
}
}   // namespace ns_BSNavmeshMath_SegmentCircleIntersection

// @f4 0x1424c8a80
namespace ns_BSNavmeshMath_CircleSegmentIntersection {
struct CirclePoint {
  float x, y, z;
  CirclePoint(float a, float b, float c) : x(a), y(b), z(c) {}
  CirclePoint(const CirclePoint &p) : x(p.x), y(p.y), z(p.z) {}
  CirclePoint operator-() const { return CirclePoint(-x, -y, -z); }
  CirclePoint &operator+=(const CirclePoint &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
};
struct FlatCircle {
  CirclePoint center;
  float radius;
};
struct CircleSegment {
  CirclePoint start, end;
};

enum IntersectionKind {
  NoContact,
  SecondOnly,
  FirstOnly,
  Tangent,
  TwoCrossings,
  Enclosed
};
enum SegmentLocation { Unclassified, Interior, Endpoint };

struct CircleContact {
  SegmentLocation location;
  float xy[2];
  float fraction;
};

struct CircleIntersections {
  IntersectionKind kind;
  CircleContact contacts[2];
};

bool BSNavmeshMath_CircleLineIntersection(const FlatCircle &, const CircleSegment &,
                   CircleIntersections &);

bool BSNavmeshMath_CircleSegmentIntersection(const FlatCircle &circle, const CircleSegment &segment,
                   CircleIntersections &hits) {
  bool hit = BSNavmeshMath_CircleLineIntersection(circle, segment, hits);
  if (hit) {
    CirclePoint delta = segment.start;
    delta += -circle.center;
    if (hits.kind == Tangent) {
      hit = hits.contacts[0].fraction >= -0.001f &&
            !(hits.contacts[0].fraction > 1.001f);
      if (hit) {
        if (hits.contacts[0].fraction >= 0.001f &&
            !(hits.contacts[0].fraction > 0.999f))
          hits.contacts[0].location = Interior;
        else
          hits.contacts[0].location = Endpoint;
      } else
        hits.kind = NoContact;
    } else {
      bool first = hits.contacts[0].fraction >= -0.001f &&
                   !(hits.contacts[0].fraction > 1.001f);
      bool second = hits.contacts[1].fraction >= -0.001f &&
                    !(hits.contacts[1].fraction > 1.001f);
      hit = first || second;
      if (first && second) {
        hits.kind = TwoCrossings;
        if (hits.contacts[0].fraction >= 0.001f &&
            !(hits.contacts[0].fraction > 0.999f))
          hits.contacts[0].location = Interior;
        else
          hits.contacts[0].location = Endpoint;
        if (hits.contacts[1].fraction >= 0.001f &&
            !(hits.contacts[1].fraction > 0.999f))
          hits.contacts[1].location = Interior;
        else
          hits.contacts[1].location = Endpoint;
      } else if (first) {
        hits.kind = FirstOnly;
        if (hits.contacts[0].fraction >= 0.001f &&
            !(hits.contacts[0].fraction > 0.999f))
          hits.contacts[0].location = Interior;
        else
          hits.contacts[0].location = Endpoint;
      } else if (second) {
        hits.kind = SecondOnly;
        hits.contacts[0].xy[0] = hits.contacts[1].xy[0];
        hits.contacts[0].xy[1] = hits.contacts[1].xy[1];
        hits.contacts[0].fraction = hits.contacts[1].fraction;
        if (hits.contacts[0].fraction >= 0.001f &&
            !(hits.contacts[0].fraction > 0.999f))
          hits.contacts[0].location = Interior;
        else
          hits.contacts[0].location = Endpoint;
      } else {
        hits.kind = delta.y * delta.y + delta.x * delta.x <
                            circle.radius * circle.radius
                        ? Enclosed
                        : NoContact;
      }
    }
  }
  return hit;
}
}   // namespace ns_BSNavmeshMath_CircleSegmentIntersection

// @f4 0x1424c9220
namespace ns_BSNavmeshMath_RandomPointOnTriangle {
namespace BSRandom {
float Float0To1();
}

class NiPoint3 {
public:
    float x, y, z;

    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3& point) const { return NiPoint3(x - point.x, y - point.y, z - point.z); }
    NiPoint3 operator+(const NiPoint3& point) const { return NiPoint3(x + point.x, y + point.y, z + point.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }

    NiPoint3& operator+=(const NiPoint3& point)
    {
        x += point.x;
        y += point.y;
        z += point.z;
        return *this;
    }
};

class BSNavmeshMath {
public:
    static void RandomPointOnTriangle(const NiPoint3& first, const NiPoint3& second, const NiPoint3& third,
                                      NiPoint3& result);
};

// src: PC_PDB_2019 0x1424c9220
void BSNavmeshMath::RandomPointOnTriangle(const NiPoint3& first, const NiPoint3& second, const NiPoint3& third,
                                         NiPoint3& result)
{
    const NiPoint3 firstEdge = second - first;
    const NiPoint3 secondEdge = third - first;
    float firstWeight = BSRandom::Float0To1();
    float secondWeight = BSRandom::Float0To1();

    if (secondWeight + firstWeight >= 1.0f) {
        firstWeight = 1.0f - firstWeight;
        secondWeight = 1.0f - secondWeight;
    }

    result = first;
    result += firstEdge * firstWeight + secondEdge * secondWeight;
}
}   // namespace ns_BSNavmeshMath_RandomPointOnTriangle

// @f4 0x1424c9680
namespace ns_BSNavmeshMath_SqrLengthFromVerticalSegment {
float BSNavmeshMath_SqrLengthFromVerticalSegment(uint64_t arg1, uint64_t arg2, float arg3)
{
    const float value1 = *reinterpret_cast<const float*>(arg2 + 0x8);
    const float value2 = *reinterpret_cast<const float*>(arg1 + 0x8);
    if (!(value2 >= (value1 - arg3))) {
        const float value3 = *reinterpret_cast<const float*>(arg2);
        const float value4 = *reinterpret_cast<const float*>(arg2 + 0x4);
        const float value5 = *reinterpret_cast<const float*>(arg1 + 0x4);
        const float value6 = *reinterpret_cast<const float*>(arg1);
        return ((((value4 - value5) * (value4 - value5)) + ((value3 - value6) * (value3 - value6))) + (((value1 - arg3) - value2) * ((value1 - arg3) - value2)));
    }
    if (!(!(value2 > (value1 + arg3)))) {
        const float value3 = *reinterpret_cast<const float*>(arg2);
        const float value4 = *reinterpret_cast<const float*>(arg2 + 0x4);
        const float value5 = *reinterpret_cast<const float*>(arg1 + 0x4);
        const float value6 = *reinterpret_cast<const float*>(arg1);
        return ((((value4 - value5) * (value4 - value5)) + ((value3 - value6) * (value3 - value6))) + (((value1 + arg3) - value2) * ((value1 + arg3) - value2)));
    }
    const float value3 = *reinterpret_cast<const float*>(arg1);
    const float value4 = *reinterpret_cast<const float*>(arg1 + 0x4);
    const float value5 = *reinterpret_cast<const float*>(arg2 + 0x4);
    const float value6 = *reinterpret_cast<const float*>(arg2);
    return (((value4 - value5) * (value4 - value5)) + ((value3 - value6) * (value3 - value6)));
}
}   // namespace ns_BSNavmeshMath_SqrLengthFromVerticalSegment

// @f4 0x1424ca620
namespace ns_BSNavmeshMath_CalculateTriangleNormalAndArea {
class NiPoint3
{
public:
    float x, y, z;

    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3& operator=(const NiPoint3& q) { x=q.x; y=q.y; z=q.z; return *this; }
    NiPoint3 operator-(const NiPoint3& other) const
    {
        return NiPoint3(x - other.x, y - other.y, z - other.z);
    }
    NiPoint3 Cross(const NiPoint3& other) const
    {
        return NiPoint3(y * other.z - z * other.y,
                        z * other.x - x * other.z,
                        x * other.y - y * other.x);
    }
    float UnitizeGetLength();
};
class BSNavmeshMath
{
public:
    static float CalculateTriangleNormalAndArea(const NiPoint3&, const NiPoint3&, const NiPoint3&, NiPoint3&);
};

// src: PC_PDB_2019 0x1424ca620
float BSNavmeshMath::CalculateTriangleNormalAndArea(const NiPoint3& arP0, const NiPoint3& arP1,
                                                    const NiPoint3& arP2, NiPoint3& arOUTNormal)
{
    const NiPoint3 edge1 = arP1 - arP0;
    const NiPoint3 edge2 = arP2 - arP0;
    arOUTNormal = edge1.Cross(edge2);
    return arOUTNormal.UnitizeGetLength() * 0.5f;
}
}   // namespace ns_BSNavmeshMath_CalculateTriangleNormalAndArea

// @f4 0x1424caa90
namespace ns_BSNavmeshMath_Intersect2 {
class BSNavmeshMath {
public:
    static void Intersect2(float const* const aV0, float const* const aV1, float const* const aV2, float afVp0, float afVp1, float afVp2, float afD0, float afD1, float afD2, float* apIsect0, float* apIsect1, float* const aIntersection0, float* const aIntersection1);
};

void BSNavmeshMath::Intersect2(float const* const aV0, float const* const aV1, float const* const aV2, float afVp0, float afVp1, float afVp2, float afD0, float afD1, float afD2, float* apIsect0, float* apIsect1, float* const aIntersection0, float* const aIntersection1)
{
    // src: reasoned (Moller tri-tri isect macro)
    float diff[3];
    float tmp = afD0 / (afD0 - afD1);
    diff[0] = aV1[0] - aV0[0];
    diff[1] = aV1[1] - aV0[1];
    diff[2] = aV1[2] - aV0[2];
    *apIsect0 = afVp0 + (afVp1 - afVp0) * tmp;
    diff[0] *= tmp; diff[1] *= tmp; diff[2] *= tmp;
    aIntersection0[0] = diff[0] + aV0[0];
    aIntersection0[1] = diff[1] + aV0[1];
    aIntersection0[2] = diff[2] + aV0[2];
    tmp = afD0 / (afD0 - afD2);
    diff[0] = aV2[0] - aV0[0];
    diff[1] = aV2[1] - aV0[1];
    diff[2] = aV2[2] - aV0[2];
    *apIsect1 = afVp0 + (afVp2 - afVp0) * tmp;
    diff[0] *= tmp; diff[1] *= tmp; diff[2] *= tmp;
    aIntersection1[0] = diff[0] + aV0[0];
    aIntersection1[1] = diff[1] + aV0[1];
    aIntersection1[2] = diff[2] + aV0[2];
}
}   // namespace ns_BSNavmeshMath_Intersect2

// @f4 0x142b390e0
namespace ns_init_DEG_1_BSNavmeshMath {
extern float DEG_TO_RAD_BSNavmeshMath;
extern float DEG_1_BSNavmeshMath;

void init_DEG_1_BSNavmeshMath()
{
    DEG_1_BSNavmeshMath = DEG_TO_RAD_BSNavmeshMath;
}
}   // namespace ns_init_DEG_1_BSNavmeshMath

// @f4 0x142b39100
namespace ns_init_DEG_360_BSNavmeshMath {
extern float DEG_1_BSNavmeshMath;
extern float real_43b40000;
extern float DEG_360_BSNavmeshMath;

void init_DEG_360_BSNavmeshMath()
{
	DEG_360_BSNavmeshMath = real_43b40000 * DEG_1_BSNavmeshMath;
}
}   // namespace ns_init_DEG_360_BSNavmeshMath

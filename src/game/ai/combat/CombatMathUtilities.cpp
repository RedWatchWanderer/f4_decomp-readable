// Functions of game/ai/combat/CombatMathUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <cstdint>
#include "BSTArray.h"
#include <new>
#include <float.h>
#include <math.h>
#include <emmintrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiMatrix3.h"

// @f4 0x1408c51a0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_LineSegment_CombatMathUtilities_Box {
void CombatMathUtilities_CalculateIntersection_CombatMathUtilities_4(void* self, void* arg, float* a, float* b);
void QueryPair(void* self, void* arg) { float a = 0.0f; float b = 0.0f; CombatMathUtilities_CalculateIntersection_CombatMathUtilities_4(self, arg, &a, &b); }
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_LineSegment_CombatMathUtilities_Box

// @f4 0x1408c5320
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Point {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-overlap template). True when the point lies inside the capsule
// (squared distance to the segment at most the radius squared).
bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Point(CapsuleShape* capsule, PointShape* other)
{
    float radius = capsule->radius;
    return CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(capsule->segment, other->point) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Point

// @f4 0x1408c5360
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). True when the capsule and the sphere overlap.
bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Sphere(CapsuleShape* capsule, SphereShape* sphere)
{
    float radius = capsule->radius + sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(capsule->segment, sphere->center) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities

// @f4 0x1408c53a0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_2 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities(const float* first, const float* second);  // squared distance between the two segments

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Capsule(CapsuleShape* capsuleFirst, CapsuleShape* capsuleSecond)
{
    float radius = capsuleFirst->radius + capsuleSecond->radius;
    return CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities(capsuleFirst->segment, capsuleSecond->segment) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_2

// @f4 0x1408c53e0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_3 {
struct Object;
struct Arg1;
struct Localm38;

struct Object
{
	char pad00[0x8];
	float f8;
	float fc;
	float f10;
	float f14;
	float f18;
	float f1c;
	float f20;
	float f24;
	float f28;
	float f2c;
	float f30;
};

struct Member4_Arg1
{
	char data[0x1c];
};

struct Arg1
{
	char pad00[0x4];
	Member4_Arg1 k4;
	float f20;
};

struct Localm38
{
	float f0;
	float f4;
	float f8;
	float fc;
	float f10;
	float f14;
	float f18;
	float f1c;
	float f20;
	float f24;
	char pad28[0x8];
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_2(void*, void*);

unsigned char CombatMathUtilities_CheckIntersection_CombatMathUtilities(Object* apThis, Arg1* apArg1)
{
	Localm38 kLocalm38;
	float v0 = apThis->fc;
	kLocalm38.f0 = apThis->f8;
	float v1 = apThis->f10;
	kLocalm38.f4 = v0;
	float v2 = apThis->f14;
	kLocalm38.f8 = v1;
	float v3 = apThis->f18;
	kLocalm38.fc = v2;
	float v4 = apThis->f1c;
	kLocalm38.f10 = v3;
	float v5 = apThis->f20;
	kLocalm38.f14 = v4;
	float v6 = apThis->f28;
	kLocalm38.f18 = v5;
	float v7 = apThis->f2c;
	kLocalm38.f1c = v6;
	float v8 = apThis->f30;
	kLocalm38.f20 = v7;
	kLocalm38.f24 = v8;
	float r0 = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_2(&kLocalm38, &apArg1->k4);
	return ((apThis->f24 + apArg1->f20) * (apThis->f24 + apArg1->f20)) >= r0;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_3

// @f4 0x1408c5490
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Cone_CombatMathUtilities_Point {
// src: PC_PDB_2019 (NiPoint3, reduced)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    NiPoint3 operator-(const NiPoint3& arPt) const { return NiPoint3(x - arPt.x, y - arPt.y, z - arPt.z); }
    float Dot(const NiPoint3& arPt) const { return x * arPt.x + y * arPt.y + z * arPt.z; }
    float SqrLength() const { return x * x + y * y + z * z; }

    float x;
    float y;
    float z;
};

namespace CombatMathUtilities
{
    // src: PC_PDB_2019 (CombatMathUtilities::ShapeT<T>, reduced)
    template <class T>
    class ShapeT
    {
    public:
        int iType;   // 00
    };

    // src: PC_PDB_2019 (CombatMathUtilities::LineSegment, reduced)
    class LineSegment
    {
    public:
        NiPoint3 Start;       // 00
        NiPoint3 Direction;   // 0c
        float fLength;        // 18
    };

    // src: PC_PDB_2019 (CombatMathUtilities::Cone)
    class Cone : public ShapeT<Cone>
    {
    public:
        LineSegment Segment;   // 04
        float fRadius1;        // 20
        float fRadius2;        // 24
    };

    // src: PC_PDB_2019 (CombatMathUtilities::Point)
    class Point : public ShapeT<Point>
    {
    public:
        NiPoint3 m_Point;   // 04
    };

    bool CheckIntersection(const Cone& arCone, const Point& arPoint);
}

// src: PC_PDB_2019 0x1408c5490
bool CombatMathUtilities::CheckIntersection(const Cone& arCone, const Point& arPoint)
{
    bool bResult = false;
    NiPoint3 offset = arPoint.m_Point - arCone.Segment.Start;
    float fDist = offset.Dot(arCone.Segment.Direction);
    if (fDist >= 0.0f && !(fDist > arCone.Segment.fLength))
    {
        float fProj = fDist / arCone.Segment.fLength;
        float fRadius = (arCone.fRadius2 - arCone.fRadius1) * fProj + arCone.fRadius1;
        float fDistSq = offset.SqrLength() - fProj * fDist;
        if (fDistSq <= fRadius * fRadius)
            bResult = true;
    }
    return bResult;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Cone_CombatMathUtilities_Point

// @f4 0x1408c5550
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_4 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_Cone_CombatMathUtilities_Sphere(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(shape, sphere->center);
    return distanceSquared <= sphere->radius * sphere->radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_4

// @f4 0x1408c55c0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_AABB_CombatMathUtilities_Sphere {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_AABB_CombatMathUtilities_Sphere(const void* shape, SphereShape* sphere)
{
    float radius = sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(shape, sphere->center) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_AABB_CombatMathUtilities_Sphere

// @f4 0x1408c5650
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_Point {
class NiMatrix3 {
public:
    float entry[3][4];
    NiPoint3 operator*(const NiPoint3& pt) const {
        NiPoint3 kRes;
        kRes.x = entry[0][0] * pt.x + entry[0][1] * pt.y;
        kRes.x += entry[0][2] * pt.z;
        kRes.y = entry[1][0] * pt.x + entry[1][1] * pt.y;
        kRes.y += entry[1][2] * pt.z;
        kRes.z = entry[2][0] * pt.x + entry[2][1] * pt.y;
        kRes.z += entry[2][2] * pt.z;
        return kRes;
    }
};
inline NiPoint3 operator-(const NiPoint3& a, const NiPoint3& b) {
    NiPoint3 kRes;
    kRes.x = a.x - b.x;
    kRes.y = a.y - b.y;
    kRes.z = a.z - b.z;
    return kRes;
}

inline NiPoint3 operator+(const NiPoint3& a, const NiPoint3& b) {
    NiPoint3 kRes;
    kRes.x = a.x + b.x;
    kRes.y = a.y + b.y;
    kRes.z = a.z + b.z;
    return kRes;
}
inline NiPoint3 operator*(const NiPoint3& a, float f) {
    NiPoint3 kRes;
    kRes.x = a.x * f;
    kRes.y = a.y * f;
    kRes.z = a.z * f;
    return kRes;
}
inline NiPoint3& operator-=(NiPoint3& a, const NiPoint3& b) {
    a.x -= b.x;
    a.y -= b.y;
    a.z -= b.z;
    return a;
}

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
    char pad[4];
};

class Box : public ShapeT<Box> {
public:
    char pad2[12];
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 m_Point;
};

// src: PC_PDB_2019 0x1408c5650
bool CheckIntersection(const Box& arBox, const Point& arPoint) {
    float fX = arPoint.m_Point.x - arBox.Center.x;
    float fY = arPoint.m_Point.y - arBox.Center.y;
    float fZ = arPoint.m_Point.z - arBox.Center.z;
    float fLX = arBox.Orientation.entry[0][0] * fX + arBox.Orientation.entry[0][1] * fY;
    fLX += arBox.Orientation.entry[0][2] * fZ;
    float fLY = arBox.Orientation.entry[1][0] * fX;
    fLY += arBox.Orientation.entry[1][1] * fY;
    fLY += arBox.Orientation.entry[1][2] * fZ;
    float fLZ = arBox.Orientation.entry[2][0] * fX;
    fLZ += arBox.Orientation.entry[2][1] * fY;
    fLZ += arBox.Orientation.entry[2][2] * fZ;
    if (!(fLX >= -arBox.HalfExtents.x) || fLX > arBox.HalfExtents.x)
        return false;
    if (!(fLY >= -arBox.HalfExtents.y) || fLY > arBox.HalfExtents.y)
        return false;
    if (!(fLZ >= -arBox.HalfExtents.z) || fLZ > arBox.HalfExtents.z)
        return false;
    return true;
}
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_Point

// @f4 0x1408c5730
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_Sphere {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_Sphere(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(shape, sphere->center);
    return distanceSquared <= sphere->radius * sphere->radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_Sphere

// @f4 0x1408c5e00
namespace ns_CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3 {
// 0x1408c5e00

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    NiPoint3 operator-(const NiPoint3& rhs) const {
        NiPoint3 r; r.x = x - rhs.x; r.y = y - rhs.y; r.z = z - rhs.z; return r;
    }
    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
    float SqrLength() const {
        return x * x + y * y + z * z;
    }
};

struct LineSegment {
    NiPoint3 start;
    NiPoint3 delta;
    float lenSq;
};

extern "C" float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(const LineSegment& seg, const NiPoint3& pt) {
    NiPoint3 diff = pt - seg.start;
    float dot = seg.delta.Dot(diff);
    if (!(dot > 0.0f)) {
        return (seg.start - pt).SqrLength();
    }
    if (dot >= seg.lenSq) {
        return ((seg.start + seg.delta) - pt).SqrLength();
    }
    float distSq = diff.SqrLength() - (dot * dot) / seg.lenSq;
    if (!(distSq > 0.0f)) return 0.0f;
    return distSq;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3

// @f4 0x1408c6df0
namespace ns_CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3 {
struct BoundsAABB {
    int type;
    float min[3];
    float max[3];
};

inline float AxisSqrDistance(float value, const float& lo, const float& hi)
{
    if (!(value >= lo))
        return (lo - value) * (lo - value);
    if (value > hi)
        return (value - hi) * (value - hi);
    return 0.0f;
}

// src: reasoned name (squared distance from a point to an axis-aligned box)
float BoundsAABB_SqrDistanceToPoint(const BoundsAABB* box, const float* point)
{
    float sum = AxisSqrDistance(point[0], box->min[0], box->max[0]);
    sum += AxisSqrDistance(point[1], box->min[1], box->max[1]);
    sum += AxisSqrDistance(point[2], box->min[2], box->max[2]);
    return sum;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3

// @f4 0x1408c6ea0
namespace ns_CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_CombatMathUtilities_AABB {
struct Point
{
    float x, y, z;
};

// An axis-aligned box.
struct Box
{
    float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_CombatMathUtilities_AABB(const Box& other) const;

    uint32_t        unk00;
    Point min; // 0x04
    Point max; // 0x10
};

// The squared distance between this box and the other; zero when they touch or overlap.
float Box::CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_CombatMathUtilities_AABB(const Box& other) const
{
    float total;
    float gapSquared;
    if (!(max.x >= other.min.x))
    {
        float gap = other.min.x - max.x;
        total = gap * gap;
    }
    else if (min.x > other.max.x)
    {
        float gap = min.x - other.max.x;
        total = gap * gap;
    }
    else
    {
        total = 0.0f;
    }
    if (!(max.y >= other.min.y))
    {
        float gap = other.min.y - max.y;
        gapSquared = gap * gap;
    }
    else if (min.y > other.max.y)
    {
        float gap = min.y - other.max.y;
        gapSquared = gap * gap;
    }
    else
    {
        gapSquared = 0.0f;
    }
    total += gapSquared;
    if (!(max.z >= other.min.z))
    {
        float gap = other.min.z - max.z;
        gapSquared = gap * gap;
    }
    else if (min.z > other.max.z)
    {
        float gap = min.z - other.max.z;
        gapSquared = gap * gap;
    }
    else
    {
        gapSquared = 0.0f;
    }
    return gapSquared + total;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_CombatMathUtilities_AABB

// @f4 0x1408c70a0
namespace ns_CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Triangle_NiPoint3 {
struct NiPoint3
{
	float x;  // 00
	float y;  // 04
	float z;  // 08

	NiPoint3 operator-(const NiPoint3& a_rhs) const
	{
		NiPoint3 result;
		result.x = x - a_rhs.x;
		result.y = y - a_rhs.y;
		result.z = z - a_rhs.z;
		return result;
	}

	float SqrLength() const { return x * x + y * y + z * z; }
};

class PositionSource
{
public:
	void CombatMathUtilities_CalculateClosestPoint_CombatMathUtilities_Triangle_NiPoint3_NiPoint3(const NiPoint3& a_reference, NiPoint3& a_position);
	float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Triangle_NiPoint3(const NiPoint3& a_point);
};

float PositionSource::CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Triangle_NiPoint3(const NiPoint3& a_point)
{
	NiPoint3 position;
	CombatMathUtilities_CalculateClosestPoint_CombatMathUtilities_Triangle_NiPoint3_NiPoint3(a_point, position);
	return (position - a_point).SqrLength();
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Triangle_NiPoint3

// @f4 0x1408c71a0
namespace ns_CombatMathUtilities_CalculateXYDistanceSquared {
namespace CombatMathUtilities {
class LineSegment {
public:
    NiPoint3 Start;
    NiPoint3 Vector;
    float fSquaredLength;
};

static __forceinline float XYDistSq(const NiPoint3& a, const NiPoint3& b) {
    float fX = a.x - b.x;
    float fY = a.y - b.y;
    return fX * fX + fY * fY;
}

// src: PC_PDB_2019 0x1408c71a0
float CalculateXYDistanceSquared(const LineSegment& arSegment, const NiPoint3& arPoint) {
    float fDX = arPoint.x - arSegment.Start.x;
    float fDY = arPoint.y - arSegment.Start.y;
    float fDot = fDY * arSegment.Vector.y;
    fDot += fDX * arSegment.Vector.x;
    if (!(fDot > 0.0f))
        return XYDistSq(arSegment.Start, arPoint);
    float fLen = arSegment.Vector.x * arSegment.Vector.x + arSegment.Vector.y * arSegment.Vector.y;
    if (fDot >= fLen) {
        NiPoint3 kEnd;
        kEnd.x = arSegment.Start.x + arSegment.Vector.x;
        kEnd.y = arSegment.Start.y + arSegment.Vector.y;
        kEnd.z = arSegment.Start.z + arSegment.Vector.z;
        return XYDistSq(kEnd, arPoint);
    }
    float fResult = (fDX * fDX + fDY * fDY) - (fDot * fDot) / fLen;
    if (fResult > 0.0f)
        return fResult;
    return 0.0f;
}
}
}   // namespace ns_CombatMathUtilities_CalculateXYDistanceSquared

// @f4 0x1408c7580
namespace ns_CombatMathUtilities_CalculateIntersection_CombatMathUtilities_Line_CombatMathUtilities_Plane_float {
// CombatMathUtilities_CalculateIntersection_CombatMathUtilities_Line_CombatMathUtilities_Plane_float: ray / plane intersection, writes the ray parameter on a hit.

struct Point3
{
    float x;
    float y;
    float z;

    float Dot(const Point3& o) const { return x * o.x + y * o.y + z * o.z; }
};

struct Plane
{
    Point3 normal;
    float d;
};

struct Ray
{
    Point3 origin;
    Point3 dir;

    bool CombatMathUtilities_CalculateIntersection_CombatMathUtilities_Line_CombatMathUtilities_Plane_float(const Plane* plane, float* t) const;
};
bool Ray::CombatMathUtilities_CalculateIntersection_CombatMathUtilities_Line_CombatMathUtilities_Plane_float(const Plane* plane, float* t) const
{
    float denom = plane->normal.Dot(dir);
    if ((denom < 0.0f ? -denom : denom) > 0.0f) {
        *t = -((plane->normal.Dot(origin) - plane->d) / denom);
        return true;
    }
    return false;
}
}   // namespace ns_CombatMathUtilities_CalculateIntersection_CombatMathUtilities_Line_CombatMathUtilities_Plane_float

// @f4 0x1408c7610
namespace ns_CombatMathUtilities_CalculateIntersection_CombatMathUtilities {
// CombatMathUtilities_CalculateIntersection_CombatMathUtilities: ray / plane intersection, accepts hits before the ray end (t < 1).

struct Point3
{
    float x;
    float y;
    float z;

    float Dot(const Point3& o) const { return x * o.x + y * o.y + z * o.z; }
};

struct Plane
{
    Point3 normal;
    float d;
};

struct Ray
{
    Point3 origin;
    Point3 dir;

    bool CombatMathUtilities_CalculateIntersection_CombatMathUtilities(const Plane* plane, float* t) const;
};
bool Ray::CombatMathUtilities_CalculateIntersection_CombatMathUtilities(const Plane* plane, float* t) const
{
    float denom = plane->normal.Dot(dir);
    if ((denom < 0.0f ? -denom : denom) > 0.0f) {
        float hit = -((plane->normal.Dot(origin) - plane->d) / denom);
        if (!(hit >= 1.0f)) {
            *t = hit;
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatMathUtilities_CalculateIntersection_CombatMathUtilities

// @f4 0x1408c84e0
namespace ns_CombatMathUtilities_CalculateClosestPoint_CombatMathUtilities_LineSegment_NiPoint3_NiPoint3 {
// A point or direction in space.
struct Point {
    Point() {}
    Point(float x, float y, float z) : x(x), y(y), z(z) {}

    Point operator+(const Point& other) const { return Point(x + other.x, y + other.y, z + other.z); }
    Point operator-(const Point& other) const { return Point(x - other.x, y - other.y, z - other.z); }
    Point operator*(float scale) const { return Point(x * scale, y * scale, z * scale); }
    float Dot(const Point& other) const { return x * other.x + y * other.y + z * other.z; }

    float x;
    float y;
    float z;
};

// A line segment: its start, the vector to its end, and that vector's squared length.
struct Segment {
    Point start;
    Point direction;
    float lengthSquared;

    void CombatMathUtilities_CalculateClosestPoint_CombatMathUtilities_LineSegment_NiPoint3_NiPoint3(const Point& point, Point& closest) const;
};

// Finds the point of the segment closest to the given point.
void Segment::CombatMathUtilities_CalculateClosestPoint_CombatMathUtilities_LineSegment_NiPoint3_NiPoint3(const Point& point, Point& closest) const
{
    float t = direction.Dot(point - start);
    if (!(t > 0.0f)) {
        closest.x = start.x;
        closest.y = start.y;
        closest.z = start.z;
    }
    else if (t >= lengthSquared)
        closest = start + direction;
    else
        closest = start + direction * (t / lengthSquared);
}
}   // namespace ns_CombatMathUtilities_CalculateClosestPoint_CombatMathUtilities_LineSegment_NiPoint3_NiPoint3

// @f4 0x1408c8a00
namespace ns_CombatMathUtilities_CalculateClosestPosition2D {
struct Point2 {
    float x;
    float y;

    float Dot(const Point2& other) const { return x * other.x + y * other.y; }
    float SqrLength() const { return x * x + y * y; }
};

// A 2D segment: start point, then the direction to its end point.
struct Segment2 {
    Point2 start;
    float unk08;
    Point2 direction;
};

// Projects a point onto the segment and returns the clamped parameter in [0, 1].
float CombatMathUtilities_CalculateClosestPosition2D(const Segment2* segment, const Point2* point)
{
    Point2 offset;
    offset.x = point->x - segment->start.x;
    offset.y = point->y - segment->start.y;
    float dot = segment->direction.Dot(offset);
    float lengthSquared = segment->direction.SqrLength();
    if (dot > 0.0f) {
        if (dot >= lengthSquared)
            return 1.0f;
        return dot / lengthSquared;
    }
    return 0.0f;
}
}   // namespace ns_CombatMathUtilities_CalculateClosestPosition2D

// @f4 0x1408c8ed0
namespace ns_CombatMathUtilities_CreateMovingCapsule {
// src: PC_PDB_2019 0x1408c8ed0

extern "C" uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_5;

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3& operator=(const NiPoint3& rhs) { x = rhs.x; y = rhs.y; z = rhs.z; return *this; }
};
extern const NiPoint3 NiPoint3_ZERO_2;
class Actor;

namespace CombatMathUtilities {

class LineSegment {
public:
    NiPoint3 Point;
    NiPoint3 Direction;
    float fLengthSquared;
    LineSegment() : Point(NiPoint3_ZERO_2), Direction(NiPoint3_ZERO_2), fLengthSquared(0.0f) {}
};

class Shape {
public:
    enum { FLAG_MOVED = 2 };
    uint16_t usUnk00;
    uint8_t ucType;
    uint8_t ucFlags;
    Shape() {}
    explicit Shape(uint8_t aType) : usUnk00(0), ucType(aType), ucFlags(0) {}
};

template <class T> struct ShapeTypeID;

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() : Shape(ShapeTypeID<Derived>::Get()) {}
};

class Capsule : public ShapeT<Capsule> {
public:
    LineSegment Segment;
    float fRadius;
    Capsule() : fRadius(0.0f) {}
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
    SweptShape(const T& arShape, const NiPoint3& arTranslation) : mShape(arShape) {
        Translation = arTranslation;
        this->ucFlags |= Shape::FLAG_MOVED;
    }
};

template <> struct ShapeTypeID<Capsule> { static uint8_t Get() { return CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType; } };
template <> struct ShapeTypeID<SweptShape<Capsule> > { static uint8_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_5; } };

void CreateCapsule(Actor* apActor, Capsule& arCapsule, float afRadius);

void CreateMovingCapsule(Actor* apActor, const NiPoint3& arVector, SweptShape<Capsule>& arMovingCapsule)
{
    Capsule actorCapsule;
    CreateCapsule(apActor, actorCapsule, 0.0f);
    arMovingCapsule = SweptShape<Capsule>(actorCapsule, arVector);
}

}
}   // namespace ns_CombatMathUtilities_CreateMovingCapsule

// @f4 0x1408c9cb0
namespace ns_CombatMathUtilities_Save_BGSSaveGameBuffer_CombatMathUtilities_Shape {
// src: PC_PDB_2019 0x1408c9cb0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, the save helpers' layering)

class BGSLoadGameBuffer;

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overloads used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for unsigned int 0x140043fe0 and for unsigned short 0x140043f70, SaveSimpleData<unsigned int> 0x140041a70
// and <unsigned short> 0x140041a20)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }
    void SaveData(const unsigned short* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned short))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned short), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (member, SaveGame)
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    T Flags;
};

namespace CombatMathUtilities
{
    // src: PDB 1.10.155 (members, QValid, QType, QID, QFlags), as the game's own copies of the accessors read them
    // (0x1409b3290, 0x140879df0, 0x1401bb250)
    class Shape
    {
    public:
        bool QValid() const { return ucType < 0xFF; }
        unsigned char QType() const { return ucType; }
        unsigned short QID() const { return usID; }
        const CombatFlagsT<char>& QFlags() const { return Flags; }

    private:
        unsigned short usID;
        unsigned char ucType;
        CombatFlagsT<char> Flags;
    };

    // src: PDB 1.10.155 (members; the size, 0x40)
    struct ShapeData
    {
        unsigned int uiShapeTypeID;
        uint8_t unknown004[0x24];
        void (*pSaveFunction)(BGSSaveGameBuffer*, const Shape&);
        uint8_t unknown030[0x10];
    };

    void Save(BGSSaveGameBuffer* apSaveGameBuffer, const Shape& arShape);
}

// CombatMathUtilities::pShapeDataArray (src: PDB 1.10.155), the table of shape kinds by type, not named in the shared
// map
extern CombatMathUtilities::ShapeData* CombatMathUtilities_pShapeDataArray;

// Saves the shape's kind (an id that stays valid across versions, or all bits set for an invalid shape) and, for a
// valid shape, its id, its flags and then its own data through its kind's save function. The metadata argument is
// unused by these writes and the game's code shows no value for it: written 0.
void CombatMathUtilities::Save(BGSSaveGameBuffer* apSaveGameBuffer, const Shape& arShape)
{
    unsigned int uishapeTypeID = arShape.QValid() ? CombatMathUtilities_pShapeDataArray[arShape.QType()].uiShapeTypeID : 0xFFFFFFFF;
    apSaveGameBuffer->SaveData(&uishapeTypeID, sizeof(uishapeTypeID), 0);
    if (uishapeTypeID != 0xFFFFFFFF)
    {
        unsigned short usshapeID = arShape.QID();
        apSaveGameBuffer->SaveData(&usshapeID, sizeof(usshapeID), 0);
        arShape.QFlags().SaveGame(apSaveGameBuffer);
        CombatMathUtilities_pShapeDataArray[arShape.QType()].pSaveFunction(apSaveGameBuffer, arShape);
    }
}
}   // namespace ns_CombatMathUtilities_Save_BGSSaveGameBuffer_CombatMathUtilities_Shape

// @f4 0x1408c9d80
namespace ns_CombatMathUtilities_Load_BGSLoadGameBuffer_CombatMathUtilities_Shape {
extern "C"
{
    extern unsigned int uiShapeTypeCounter_CombatMathUtilities;      // uiShapeTypeCounter
    extern unsigned __int64 CombatMathUtilities_pShapeDataArray;  // pShapeDataArray
}

struct BGSLoadGameBuffer;

struct CombatFlagsT  // src: PDB 1.10.155
{
    unsigned char value;
};

struct Shape  // src: PDB 1.10.155
{
    unsigned short usID;
    unsigned char ucType;
    CombatFlagsT Flags;
};

typedef void(__fastcall* ShapeLoadFunction)(BGSLoadGameBuffer*, Shape&);

struct ShapeData  // src: PDB 1.10.155
{
    unsigned int uiShapeTypeID;
    unsigned char padding[0x2C];
    ShapeLoadFunction pLoadFunction;
    unsigned char padding2[8];
};

extern "C"
{
    void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer* apBuffer, void* apData, unsigned int auiSize, unsigned int auiElementSize);
    void CombatFlagsT_char_LoadGame(CombatFlagsT* apFlags, BGSLoadGameBuffer* apBuffer);
}

// CombatMathUtilities::Load  // src: PC_PDB_2019 0x1408c9d80
void CombatMathUtilities_Load_BGSLoadGameBuffer_CombatMathUtilities_Shape(BGSLoadGameBuffer* apLoadGameBuffer, Shape& arShape)
{
    unsigned int uishapeTypeID = 0;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &uishapeTypeID, sizeof(uishapeTypeID), sizeof(uishapeTypeID));

    if (uishapeTypeID != 0xFFFFFFFFu)
    {
        unsigned int typeIndex = 0;
        unsigned int i = 0;
        if (uiShapeTypeCounter_CombatMathUtilities != 0)
        {
            ShapeData* pShapeData = (ShapeData*)CombatMathUtilities_pShapeDataArray;
            for (; i < uiShapeTypeCounter_CombatMathUtilities; ++i)
            {
                if (pShapeData->uiShapeTypeID == uishapeTypeID)
                {
                    typeIndex = i;
                    break;
                }
                ++pShapeData;
            }
        }
        arShape.ucType = (unsigned char)typeIndex;

        unsigned short usshapeID = 0;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &usshapeID, sizeof(usshapeID), sizeof(usshapeID));
        arShape.usID = usshapeID;

        CombatFlagsT_char_LoadGame(&arShape.Flags, apLoadGameBuffer);

        ShapeData* pShapeData = (ShapeData*)CombatMathUtilities_pShapeDataArray;
        pShapeData[arShape.ucType].pLoadFunction(apLoadGameBuffer, arShape);
    }
    else
    {
        arShape.ucType = 0xFF;
        return;
    }
}
}   // namespace ns_CombatMathUtilities_Load_BGSLoadGameBuffer_CombatMathUtilities_Shape

// @f4 0x1408c9e60
namespace ns_CombatMathUtilities_Save_BGSSaveGameBuffer_CombatMathUtilities_ShapeCollection {
// A growable list of 160-byte entries. Two entries are stored inline at 0x08;
// the high bit of flags marks a heap block instead.  src: reasoned name
struct Entry {
    uint16_t formId;     // 0x00
    uint8_t  typeIndex;  // 0x02
    uint8_t  unk03;      // 0x03
    uint32_t unk04;      // 0x04
    uint32_t unk08;      // 0x08
    uint32_t unk0C;      // 0x0C
    uint32_t unk10;      // 0x10
    uint32_t unk14;      // 0x14
    uint32_t unk18;      // 0x18
    uint32_t unk1C;      // 0x1C
    uint32_t unk20;      // 0x20
    uint32_t unk24;      // 0x24
    uint32_t unk28;      // 0x28
    uint32_t unk2C;      // 0x2C
    uint32_t unk30;      // 0x30
    uint32_t unk34;      // 0x34
    uint32_t unk38;      // 0x38
    uint32_t unk3C;      // 0x3C
    uint32_t unk40;      // 0x40
    uint32_t unk44;      // 0x44
    uint32_t unk48;      // 0x48
    uint32_t unk4C;      // 0x4C
    uint32_t unk50;      // 0x50
    uint32_t unk54;      // 0x54
    uint32_t unk58;      // 0x58
    uint32_t unk5C;      // 0x5C
    uint32_t unk60;      // 0x60
    uint32_t unk64;      // 0x64
    uint32_t unk68;      // 0x68
    uint32_t unk6C;      // 0x6C
    uint32_t unk70;      // 0x70
    uint32_t unk74;      // 0x74
    uint32_t unk78;      // 0x78
    uint32_t unk7C;      // 0x7C
    uint32_t unk80;      // 0x80
    uint32_t unk84;      // 0x84
    uint32_t unk88;      // 0x88
    uint32_t unk8C;      // 0x8C
    uint32_t unk90;      // 0x90
    uint32_t unk94;      // 0x94
    uint32_t unk98;      // 0x98
    uint32_t unk9C;      // 0x9C
};

class EntryList {
public:
    Entry* Get(uint32_t index) {
        Entry* items = inlineItems;
        if (!(flags & 0x80000000u))
            items = heapItems;
        return &items[index];
    }

    uint32_t flags;                 // 0x00
    uint32_t unk04;                 // 0x04
    union {
        Entry* heapItems;           // 0x08
        Entry inlineItems[2];       // 0x08
    };
    uint32_t count;                 // 0x148
};

extern void BGSSaveGameBuffer_SaveVariableSizedValue_u_int(void* writer, uint32_t value);
extern void CombatMathUtilities_Save_BGSSaveGameBuffer_CombatMathUtilities_Shape(void* writer, Entry* entry);

void CombatMathUtilities_Save_BGSSaveGameBuffer_CombatMathUtilities_ShapeCollection(void* writer, EntryList* list) {
    BGSSaveGameBuffer_SaveVariableSizedValue_u_int(writer, list->count);
    for (uint32_t index = 0; index < list->count; index++) {
        Entry* entry = list->Get(index);
        CombatMathUtilities_Save_BGSSaveGameBuffer_CombatMathUtilities_Shape(writer, entry);
    }
}
}   // namespace ns_CombatMathUtilities_Save_BGSSaveGameBuffer_CombatMathUtilities_ShapeCollection

// @f4 0x1408c9ee0
namespace ns_CombatMathUtilities_Load_BGSLoadGameBuffer_CombatMathUtilities_ShapeCollection {
// A save game being read.  src: f4decomp_symbols.json (BGSLoadGameBuffer::LoadVariableSizedValue)
class BGSLoadGameBuffer {
public:
    uint32_t LoadVariableSizedValue();
};

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t capacityAndFlag;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_320_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

namespace CombatMathUtilities {

// The common head of every combat shape.  src: PC_PDB_2019 CombatMathUtilities::Shape
class Shape {
public:
    uint16_t usID;
    uint8_t ucType;
    int8_t Flags;
};

// Storage big enough for any shape.  src: PC_PDB_2019 CombatMathUtilities::GenericShape
class __declspec(align(16)) GenericShape {
public:
    GenericShape() { GetShape().ucType = 0xff; }

    Shape& GetShape() { return *reinterpret_cast<Shape*>(pBuffer); }

    uint8_t pBuffer[160];
};

// A BSTSmallArray<GenericShape, 2>.
class Unknown_Array {
public:
    GenericShape* Data()
    {
        if (allocator.capacityAndFlag & 0x80000000) {
            return reinterpret_cast<GenericShape*>(&local);
        }
        return static_cast<GenericShape*>(heap);
    }

    void Clear()
    {
        if (Data()) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        uint8_t local[320];
    };
    BSTArrayBase base;
};

// A set of combat shapes.  src: PC_PDB_2019 CombatMathUtilities::ShapeCollection
class ShapeCollection {
public:
    Unknown_Array ShapeArray;
};

void Load(BGSLoadGameBuffer* apLoadGameBuffer, Shape& arShape);
void Load(BGSLoadGameBuffer* apLoadGameBuffer, ShapeCollection& arShapeCollection);

// Reads the shapes of a collection from a save game.  src: PC_PDB_2019 0x1408c9ee0
void Load(BGSLoadGameBuffer* apLoadGameBuffer, ShapeCollection& arShapeCollection)
{
    arShapeCollection.ShapeArray.Clear();
    uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
    for (uint32_t i = 0; i < count; ++i) {
        GenericShape shape;
        Load(apLoadGameBuffer, shape.GetShape());
        Unknown_Array& shapes = arShapeCollection.ShapeArray;
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_320_vftable;
        functor.allocator = &shapes.allocator;
        uint32_t index = shapes.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), shapes.allocator.capacityAndFlag & 0x7fffffff, sizeof(GenericShape));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&shapes.Data()[index]) GenericShape(shape);
        }
    }
}

}
}   // namespace ns_CombatMathUtilities_Load_BGSLoadGameBuffer_CombatMathUtilities_ShapeCollection

// @f4 0x1408ca350
namespace ns_CombatMathUtilities_Shutdown {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t uiShapeTypeCounter_CombatMathUtilities;
extern void* CombatMathUtilities_pShapeDataArray;
extern void* CombatMathUtilities_pCheckIntersectionFunctionArray;
extern void* CombatMathUtilities_pCalculateDistanceFunctionArray;
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

void CombatMathUtilities_Shutdown()
{
    uint32_t i = 0;
    if (i < uiShapeTypeCounter_CombatMathUtilities)
    {
        do
        {
            void* value = ((void**)CombatMathUtilities_pCheckIntersectionFunctionArray)[i];
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
            void* value2 = ((void**)CombatMathUtilities_pCalculateDistanceFunctionArray)[i];
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value2, 0);
            ++i;
        } while (i < uiShapeTypeCounter_CombatMathUtilities);
    }
    void* value3 = CombatMathUtilities_pCheckIntersectionFunctionArray;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value3, 0);
    void* value4 = CombatMathUtilities_pCalculateDistanceFunctionArray;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value4, 0);
    void* value5 = CombatMathUtilities_pShapeDataArray;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value5, 0);
}
}   // namespace ns_CombatMathUtilities_Shutdown

// @f4 0x1408cb7a0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_Point_NiPoint3 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword4To0And8To4AndCTo8(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[1];
    dest[1] = src[2];
    dest[2] = src[3];
    return dest;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_Point_NiPoint3

// @f4 0x1408cc180
namespace ns_CombatMathUtilities_UpdateSimplex {
struct NiPoint3 {
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}

    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }

    NiPoint3 operator-(const NiPoint3& other) const {
        return NiPoint3(x - other.x, y - other.y, z - other.z);
    }

    NiPoint3 Cross(const NiPoint3& other) const {
        return NiPoint3(y * other.z - z * other.y,
                        z * other.x - x * other.z,
                        x * other.y - y * other.x);
    }

    float Dot(const NiPoint3& other) const {
        return x * other.x + y * other.y + z * other.z;
    }
};

struct SimplexStorage {
    unsigned capacityAndLocal;
    union {
        NiPoint3* heap;
        unsigned char localStorage[4 * sizeof(NiPoint3)];
    };
};

struct Simplex : SimplexStorage, BSTArrayBase {
    NiPoint3& operator[](unsigned i) {
        return (capacityAndLocal >> 31 ? reinterpret_cast<NiPoint3*>(localStorage) : heap)[i];
    }
};

extern void BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_Remove(Simplex* simplex, unsigned first, unsigned count);

bool CombatMathUtilities_UpdateSimplex(Simplex* simplex, NiPoint3& direction)
{
    bool containsOrigin = false;
    const NiPoint3 a = (*simplex)[simplex->size - 1];
    const NiPoint3 ao = -a;

    if (simplex->size == 4) {
        const NiPoint3& b = (*simplex)[2];
        const NiPoint3& c = (*simplex)[1];
        const NiPoint3& d = (*simplex)[0];
        const NiPoint3 ab = b - a;
        const NiPoint3 ac = c - a;
        const NiPoint3 ad = d - a;
        const NiPoint3 abc = ab.Cross(ac);
        const NiPoint3 acd = ac.Cross(ad);
        const NiPoint3 adb = ad.Cross(ab);

        bool outsideABC = abc.Dot(ao) > 0.0f;
        bool outsideACD = acd.Dot(ao) > 0.0f;
        bool outsideADB = adb.Dot(ao) > 0.0f;

        if (!outsideABC && !outsideACD && !outsideADB) {
            containsOrigin = true;
        } else if (outsideABC) {
            BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_Remove(simplex, 0, 1);
            direction = abc;
            containsOrigin = CombatMathUtilities_UpdateSimplex(simplex, direction);
        } else if (outsideACD) {
            BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_Remove(simplex, 2, 1);
            direction = acd;
            containsOrigin = CombatMathUtilities_UpdateSimplex(simplex, direction);
        } else if (outsideADB) {
            BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_Remove(simplex, 1, 1);
            direction = adb;
            containsOrigin = CombatMathUtilities_UpdateSimplex(simplex, direction);
        }
    } else if (simplex->size == 3) {
        const NiPoint3& b = (*simplex)[1];
        const NiPoint3& c = (*simplex)[0];
        const NiPoint3 ab = b - a;
        const NiPoint3 ac = c - a;
        const NiPoint3 abc = ab.Cross(ac);

        if (abc.Cross(ac).Dot(ao) > 0.0f) {
            if (ac.Dot(ao) > 0.0f) {
                BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_Remove(simplex, 1, 1);
                direction = ac.Cross(ao).Cross(ac);
            } else if (ab.Dot(ao) > 0.0f) {
                BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_Remove(simplex, 0, 1);
                direction = ab.Cross(ao).Cross(ab);
            } else {
                BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_Remove(simplex, 0, 2);
                direction = ao;
            }
        } else if (ab.Cross(abc).Dot(ao) > 0.0f) {
            if (ab.Dot(ao) > 0.0f) {
                BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_Remove(simplex, 0, 1);
                direction = ab.Cross(ao).Cross(ab);
            } else {
                BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_Remove(simplex, 0, 2);
                direction = ao;
            }
        } else if (abc.Dot(ao) > 0.0f) {
            direction = abc;
        } else {
            NiPoint3& first = (*simplex)[1];
            NiPoint3& second = (*simplex)[0];
            NiPoint3 temp;
            temp = first;
            first = second;
            second = temp;
            direction = -abc;
        }
    } else {
        const NiPoint3 ab = (*simplex)[0] - a;
        if (ab.Dot(ao) > 0.0f) {
            direction = ab.Cross(ao).Cross(ab);
        } else {
            BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_Remove(simplex, 0, 1);
            direction = ao;
        }
    }
    return containsOrigin;
}
}   // namespace ns_CombatMathUtilities_UpdateSimplex

// @f4 0x1408cd250
namespace ns_CombatMathUtilities_CheckShapeID {
// Same code as 0x14123bb80 (matched). Original name unknown.

struct UnkObject {
    uint16_t unk00;
};

bool CombatMathUtilities_CheckShapeID(UnkObject* obj, uint16_t candidate)
{
    return obj->unk00 == candidate;
}
}   // namespace ns_CombatMathUtilities_CheckShapeID

// @f4 0x14091ce80
namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities {
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Line;
class LineSegment;
class AABB;

template <class ShapeT>
class SweptShape;

// The functions of one shape type.
struct ShapeFunctions
{
    uint32_t nameHash;
    void (*getPosition)(const Shape& shape, NiPoint3& position);
    void (*setPosition)(Shape& shape, const NiPoint3& position);
    bool (*calculateLineIntersection)(const Line& line, const Shape& shape, float& entry, float& exit);
    bool (*calculateSegmentIntersection)(const LineSegment& segment, const Shape& shape, float& entry, float& exit);
    void (*save)(BGSSaveGameBuffer* buffer, const Shape& shape);
    void (*load)(BGSLoadGameBuffer* buffer, Shape& shape);
    uint64_t unk38;
};

}

extern CombatMathUtilities::ShapeFunctions* CombatMathUtilities_pShapeDataArray;    // the table, indexed by shape type

namespace CombatMathUtilities {

// src: reasoned name (the shape table's line entry; for HalfSpace the table holds CalculateIntersection)
// Without a version of its own a shape goes through the table again.
template <class ShapeT>
bool CalculateIntersection(const Line& line, const Shape& shape, float& entry, float& exit)
{
    return CombatMathUtilities_pShapeDataArray[shape.type].calculateLineIntersection(line, shape, entry, exit);
}

template bool CalculateIntersection<SweptShape<SweptShape<AABB> >>(const Line& line, const Shape& shape, float& entry, float& exit);

}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities

// @f4 0x14091cea0
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_2 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_2(void* context, const DispatchKey* key, void* input, void* output)
{
    CombatMathUtilities_pShapeDataArray[key->kind].handlers[3](context, key, input, output);
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_2
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091cec0
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_3 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_3(void* context, const DispatchKey* key, void* input, void* output)
{
    CombatMathUtilities_pShapeDataArray[key->kind].handlers[3](context, key, input, output);
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_3
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091cee0
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_4 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_4(void* context, const DispatchKey* key, void* input, void* output)
{
    CombatMathUtilities_pShapeDataArray[key->kind].handlers[3](context, key, input, output);
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_4
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091cf00
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_5 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_5(void* context, const DispatchKey* key, void* input, void* output)
{
    CombatMathUtilities_pShapeDataArray[key->kind].handlers[3](context, key, input, output);
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_5
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091cf20
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_6 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_6(void* context, const DispatchKey* key, void* input, void* output)
{
    CombatMathUtilities_pShapeDataArray[key->kind].handlers[3](context, key, input, output);
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_6
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091cf40
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_7 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_7(void* context, const DispatchKey* key, void* input, void* output)
{
    CombatMathUtilities_pShapeDataArray[key->kind].handlers[3](context, key, input, output);
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_7
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091cf60
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_8 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_8(void* context, const DispatchKey* key, void* input, void* output)
{
    CombatMathUtilities_pShapeDataArray[key->kind].handlers[3](context, key, input, output);
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_8
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091cf80
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_9 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_9(void* context, const DispatchKey* key, void* input, void* output)
{
    CombatMathUtilities_pShapeDataArray[key->kind].handlers[3](context, key, input, output);
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_9
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091cfa0
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_10 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_10(void* context, const DispatchKey* key, void* input, void* output)
{
    CombatMathUtilities_pShapeDataArray[key->kind].handlers[3](context, key, input, output);
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_10
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091cfc0
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_11 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_11(void* context, const DispatchKey* key, void* input, void* output)
{
    CombatMathUtilities_pShapeDataArray[key->kind].handlers[3](context, key, input, output);
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_11
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091cfe0
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_12 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_12(void* context, const DispatchKey* key, void* input, void* output)
{
    CombatMathUtilities_pShapeDataArray[key->kind].handlers[3](context, key, input, output);
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_12
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d000
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_13 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_13(void* context, const DispatchKey* key, void* input, void* output)
{
    CombatMathUtilities_pShapeDataArray[key->kind].handlers[3](context, key, input, output);
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_13
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d020
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_14 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_14(void* context, const DispatchKey* key, void* input, void* output)
{
    CombatMathUtilities_pShapeDataArray[key->kind].handlers[3](context, key, input, output);
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_14
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d040
namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_AABB {
namespace CombatMathUtilities {
class Shape;
class AABB;
class Line;
}

// Clips the range of a line, given as fractions of its direction, to a box; false when nothing is left.
bool CombatMathUtilities_CalculateIntersectionInternal(const CombatMathUtilities::Line& line, const CombatMathUtilities::AABB& box, float& entry, float& exit);

namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class AABB : public Shape
{
public:
    NiPoint3 minimum;
    NiPoint3 maximum;
};

template <class ShapeT>
bool CalculateIntersection(const Line& line, const Shape& shape, float& entry, float& exit);

// src: reasoned name (the shape table's line entry of AABB; for HalfSpace the table holds CalculateIntersection)
template <>
bool CalculateIntersection<AABB>(const Line& line, const Shape& shape, float& entry, float& exit)
{
    entry = -FLT_MAX;
    exit = FLT_MAX;
    return CombatMathUtilities_CalculateIntersectionInternal(line, static_cast<const AABB&>(shape), entry, exit);
}

}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_AABB

// @f4 0x14091d060
namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_Box {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateIntersection_CombatMathUtilities_Line_CombatMathUtilities_Box_float_float();

void CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_Box(void)
{
    CombatMathUtilities_CalculateIntersection_CombatMathUtilities_Line_CombatMathUtilities_Box_float_float();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_Box

// @f4 0x14091d070
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_15 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_15(void* context, const DispatchKey* key, void* input, void* output)
{
    CombatMathUtilities_pShapeDataArray[key->kind].handlers[3](context, key, input, output);
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_15
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d090
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_Cone {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_Cone(void* context, const DispatchKey* key, void* input, void* output)
{
    CombatMathUtilities_pShapeDataArray[key->kind].handlers[3](context, key, input, output);
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_Cone
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d0b0
namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_16 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateIntersection_CombatMathUtilities_5();

void CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_16(void)
{
    CombatMathUtilities_CalculateIntersection_CombatMathUtilities_5();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_16

// @f4 0x14091d0c0
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_Point {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_Point(void* context, const DispatchKey* key, void* input, void* output)
{
    CombatMathUtilities_pShapeDataArray[key->kind].handlers[3](context, key, input, output);
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_Point
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d0e0
namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_Sphere {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateIntersection_CombatMathUtilities_2();

void CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_Sphere(void)
{
    CombatMathUtilities_CalculateIntersection_CombatMathUtilities_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_Sphere

// @f4 0x14091d0f0
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities(void* context, const DispatchKey* key, void* input, void* output)
{
    CombatMathUtilities_pShapeDataArray[key->kind].handlers[4](context, key, input, output);
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d110
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_2 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_2(void* context, const DispatchKey* key, void* input, void* output)
{
    CombatMathUtilities_pShapeDataArray[key->kind].handlers[4](context, key, input, output);
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_2
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d130
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_3 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_3(void* context, const DispatchKey* key, void* input, void* output)
{
    CombatMathUtilities_pShapeDataArray[key->kind].handlers[4](context, key, input, output);
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_3
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d150
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_4 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_4(void* context, const DispatchKey* key, void* input, void* output)
{
    CombatMathUtilities_pShapeDataArray[key->kind].handlers[4](context, key, input, output);
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_4
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d170
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_5 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_5(void* context, const DispatchKey* key, void* input, void* output)
{
    CombatMathUtilities_pShapeDataArray[key->kind].handlers[4](context, key, input, output);
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_5
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d190
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_6 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_6(void* context, const DispatchKey* key, void* input, void* output)
{
    CombatMathUtilities_pShapeDataArray[key->kind].handlers[4](context, key, input, output);
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_6
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d1b0
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_7 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_7(void* context, const DispatchKey* key, void* input, void* output)
{
    CombatMathUtilities_pShapeDataArray[key->kind].handlers[4](context, key, input, output);
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_7
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d1d0
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_8 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_8(void* context, const DispatchKey* key, void* input, void* output)
{
    CombatMathUtilities_pShapeDataArray[key->kind].handlers[4](context, key, input, output);
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_8
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d1f0
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_9 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_9(void* context, const DispatchKey* key, void* input, void* output)
{
    CombatMathUtilities_pShapeDataArray[key->kind].handlers[4](context, key, input, output);
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_9
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d210
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_10 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_10(void* context, const DispatchKey* key, void* input, void* output)
{
    CombatMathUtilities_pShapeDataArray[key->kind].handlers[4](context, key, input, output);
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_10
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d230
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_11 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_11(void* context, const DispatchKey* key, void* input, void* output)
{
    CombatMathUtilities_pShapeDataArray[key->kind].handlers[4](context, key, input, output);
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_11
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d250
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_12 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_12(void* context, const DispatchKey* key, void* input, void* output)
{
    CombatMathUtilities_pShapeDataArray[key->kind].handlers[4](context, key, input, output);
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_12
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d270
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_13 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_13(void* context, const DispatchKey* key, void* input, void* output)
{
    CombatMathUtilities_pShapeDataArray[key->kind].handlers[4](context, key, input, output);
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_13
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d290
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_14 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_14(void* context, const DispatchKey* key, void* input, void* output)
{
    CombatMathUtilities_pShapeDataArray[key->kind].handlers[4](context, key, input, output);
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_14
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d2b0
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_15 {
namespace CombatMathUtilities {
class Shape;
class AABB;

class Line
{
public:
    NiPoint3 origin;
    NiPoint3 direction;
};

class LineSegment : public Line
{
public:
    float lengthSquared;
};
}

// Clips the range of a line, given as fractions of its direction, to a box; false when nothing is left.
bool CombatMathUtilities_CalculateIntersectionInternal(const CombatMathUtilities::Line& line, const CombatMathUtilities::AABB& box, float& entry, float& exit);

namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class AABB : public Shape
{
public:
    NiPoint3 minimum;
    NiPoint3 maximum;
};

template <class ShapeT>
bool CalculateIntersection(const LineSegment& segment, const Shape& shape, float& entry, float& exit);

// src: reasoned name (the shape table's line segment entry of AABB; for HalfSpace the table holds CalculateIntersection)
template <>
bool CalculateIntersection<AABB>(const LineSegment& segment, const Shape& shape, float& entry, float& exit)
{
    entry = 0.0f;
    exit = 1.0f;
    return CombatMathUtilities_CalculateIntersectionInternal(segment, static_cast<const AABB&>(shape), entry, exit);
}

}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_15

// @f4 0x14091d2d0
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_Box {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateIntersection_CombatMathUtilities_4();

void CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_Box(void)
{
    CombatMathUtilities_CalculateIntersection_CombatMathUtilities_4();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_Box

// @f4 0x14091d2e0
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_16 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_16(void* context, const DispatchKey* key, void* input, void* output)
{
    CombatMathUtilities_pShapeDataArray[key->kind].handlers[4](context, key, input, output);
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_16
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d300
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_17 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_17(void* context, const DispatchKey* key, void* input, void* output)
{
    CombatMathUtilities_pShapeDataArray[key->kind].handlers[4](context, key, input, output);
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_17
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d320
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_18 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateIntersection_CombatMathUtilities_6();

void CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_18(void)
{
    CombatMathUtilities_CalculateIntersection_CombatMathUtilities_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_18

// @f4 0x14091d330
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_19 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_19(void* context, const DispatchKey* key, void* input, void* output)
{
    CombatMathUtilities_pShapeDataArray[key->kind].handlers[4](context, key, input, output);
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_19
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d350
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_20 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateIntersection_CombatMathUtilities_3();

void CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_20(void)
{
    CombatMathUtilities_CalculateIntersection_CombatMathUtilities_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_20

// @f4 0x14091d360
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities {
struct SupportVector {
  float x, y, z;

  SupportVector(float x, float y, float z) : x(x), y(y), z(z) {}
  float dot(const SupportVector &v) const {
    const float projectedX = x * v.x;
    return projectedX + y * v.y + z * v.z;
  }
  SupportVector operator-() const { return SupportVector(-x, -y, -z); }
  SupportVector &operator+=(const SupportVector &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  SupportVector operator-(const SupportVector &v) const {
    return SupportVector(x - v.x, y - v.y, z - v.z);
  }
};

struct SweptBox {
  unsigned shapeData[2];
  SupportVector minimum, maximum, sweep;
};
struct SweptBoundsPair {
  unsigned shapeType;
  SweptBox box;
  SupportVector sweep;
};
extern SupportVector CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(const SweptBox &, const SupportVector &);

struct SweptBounds {
  SupportVector normal, minimum, maximum, edge[2];
};

SupportVector CombatMathUtilities_CalculateSupport_CombatMathUtilities(const SweptBoundsPair &swept,
                            const SweptBounds &bounds,
                            const SupportVector &direction) {
  SupportVector left = CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(swept.box, direction);
  if (swept.sweep.dot(direction) > 0.0f)
    left += swept.sweep;

  const SupportVector opposite = -direction;
  SupportVector right(opposite.x > 0.0f ? bounds.maximum.x : bounds.minimum.x,
                      opposite.y > 0.0f ? bounds.maximum.y : bounds.minimum.y,
                      opposite.z > 0.0f ? bounds.maximum.z : bounds.minimum.z);

  for (unsigned i = 0; i < 2; ++i) {
    const SupportVector &edge = bounds.edge[i];
    const float projectedY = opposite.y * edge.y;
    if (opposite.x * edge.x + projectedY + opposite.z * edge.z > 0.0f)
      right += edge;
  }

  return left - right;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities

// @f4 0x14091d5a0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_2 {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct SweptBox {
  unsigned shapeData[2];
  Point minimum, maximum, sweep;
};
struct SweptBoundsPair {
  unsigned shapeType;
  SweptBox box;
  Point sweep;
};
extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(const SweptBox &, const Point &);

struct BoxAxis {
  float x, y, z;
  float w;
  operator Point() const { return Point(x, y, z); }
};
struct __declspec(align(16)) OrientedBox {
  BoxAxis origin;
  BoxAxis axes[3];
  Point center;
  float extents[3];
};

struct SweptOrientedBox {
  BoxAxis bounds[2];
  OrientedBox box;
  struct __declspec(align(16)) Edge {
    Point value;
  };
  Edge edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const OrientedBox &box, const Point &direction);

// src: support routines for the two component shapes and their directed edges
Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_2(const SweptBoundsPair &swept,
                                       const SweptOrientedBox &other,
                                       const Point &direction) {
  Point first;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(swept.box, direction);
    if (swept.sweep.dot(direction) > 0.0f)
      supportPoint += swept.sweep;
    first = supportPoint;
  }
  Point opposite(-direction.x, -direction.y, -direction.z);
  Point second;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(other.box, Point(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const Point &edge = other.edges[i].value;
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_2

// @f4 0x14091d7b0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_3 {
struct _14091d7b0_Vec3 {
    float x, y, z;
};

struct _14091d7b0_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x2c];
    _14091d7b0_Vec3 v1;
};

struct _14091d7b0_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    _14091d7b0_Vec3 v1;
    _14091d7b0_Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(_14091d7b0_Vec3* out, void* obj, const _14091d7b0_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_14091d7b0_Vec3* out, void* obj, const _14091d7b0_Vec3* dir);
}

static inline _14091d7b0_Vec3 _14091d7b0_SupA(void* inner, const _14091d7b0_Vec3& v, const _14091d7b0_Vec3& dir) {
    _14091d7b0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _14091d7b0_Vec3 _14091d7b0_SupB(void* inner, const _14091d7b0_Vec3& v1, const _14091d7b0_Vec3& v2, float dx, float dy, float dz) {
    _14091d7b0_Vec3 d = { dx, dy, dz };
    _14091d7b0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_14091d7b0_Vec3* GetNestedSupportDiff(_14091d7b0_Vec3* out, _14091d7b0_A* a, _14091d7b0_B* b, const _14091d7b0_Vec3* dir) {
    _14091d7b0_Vec3 sA = _14091d7b0_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _14091d7b0_Vec3 sB = _14091d7b0_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_3

// @f4 0x14091d9a0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_4 {
struct _14091d9a0_Vec3 {
    float x, y, z;
};

struct _14091d9a0_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x2c];
    _14091d9a0_Vec3 v1;
};

struct _14091d9a0_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    _14091d9a0_Vec3 v1;
    _14091d9a0_Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(_14091d9a0_Vec3* out, void* obj, const _14091d9a0_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_14091d9a0_Vec3* out, void* obj, const _14091d9a0_Vec3* dir);
}

static inline _14091d9a0_Vec3 _14091d9a0_SupA(void* inner, const _14091d9a0_Vec3& v, const _14091d9a0_Vec3& dir) {
    _14091d9a0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _14091d9a0_Vec3 _14091d9a0_SupB(void* inner, const _14091d9a0_Vec3& v1, const _14091d9a0_Vec3& v2, float dx, float dy, float dz) {
    _14091d9a0_Vec3 d = { dx, dy, dz };
    _14091d9a0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_14091d9a0_Vec3* GetNestedSupportDiff(_14091d9a0_Vec3* out, _14091d9a0_A* a, _14091d9a0_B* b, const _14091d9a0_Vec3* dir) {
    _14091d9a0_Vec3 sA = _14091d9a0_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _14091d9a0_Vec3 sB = _14091d9a0_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_4

// @f4 0x14091db90
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_5 {
struct _14091db90_Vec3 {
    float x, y, z;
};

struct _14091db90_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x2c];
    _14091db90_Vec3 v1;
};

struct _14091db90_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    _14091db90_Vec3 v1;
    _14091db90_Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(_14091db90_Vec3* out, void* obj, const _14091db90_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_14091db90_Vec3* out, void* obj, const _14091db90_Vec3* dir);
}

static inline _14091db90_Vec3 _14091db90_SupA(void* inner, const _14091db90_Vec3& v, const _14091db90_Vec3& dir) {
    _14091db90_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _14091db90_Vec3 _14091db90_SupB(void* inner, const _14091db90_Vec3& v1, const _14091db90_Vec3& v2, float dx, float dy, float dz) {
    _14091db90_Vec3 d = { dx, dy, dz };
    _14091db90_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_14091db90_Vec3* GetNestedSupportDiff(_14091db90_Vec3* out, _14091db90_A* a, _14091db90_B* b, const _14091db90_Vec3* dir) {
    _14091db90_Vec3 sA = _14091db90_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _14091db90_Vec3 sB = _14091db90_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_5

// @f4 0x14091dd80
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_6 {
struct _14091dd80_Vec3 {
    float x, y, z;
};

struct _14091dd80_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x2c];
    _14091dd80_Vec3 v1;
};

struct _14091dd80_B {
    uint8_t pad00[0xc];
    _14091dd80_Vec3 c0c;
    _14091dd80_Vec3 v1;
    _14091dd80_Vec3 v2;
};

extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(_14091dd80_Vec3* out, void* obj, const _14091dd80_Vec3* dir);

static inline _14091dd80_Vec3 _14091dd80_SupA(void* inner, const _14091dd80_Vec3& v, const _14091dd80_Vec3& dir) {
    _14091dd80_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&s, inner, &dir);
    float d = v.x * dir.x;
    d += v.y * dir.y;
    d += v.z * dir.z;
    if (d > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _14091dd80_Vec3 _14091dd80_SupB(const _14091dd80_B* b, float dx, float dy, float dz) {
    _14091dd80_Vec3 s = b->c0c;
    float d1 = b->v1.y * dy;
    d1 += b->v1.x * dx;
    d1 += b->v1.z * dz;
    if (d1 > 0.0f) {
        s.x += b->v1.x;
        s.y += b->v1.y;
        s.z += b->v1.z;
    }
    float d2 = b->v2.y * dy;
    d2 += b->v2.x * dx;
    d2 += b->v2.z * dz;
    if (d2 > 0.0f) {
        s.x += b->v2.x;
        s.y += b->v2.y;
        s.z += b->v2.z;
    }
    return s;
}

// Returns support vertex difference between translated shape A and two-extent box B.
// src: reasoned name
_14091dd80_Vec3* SupportDiff(_14091dd80_Vec3* out, _14091dd80_A* a, const _14091dd80_B* b, const _14091dd80_Vec3* dir) {
    _14091dd80_Vec3 sA = _14091dd80_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _14091dd80_Vec3 sB = _14091dd80_SupB(b, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_6

// @f4 0x14091e180
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_8 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    uint32_t baseShape[11];
    Vec3 sweep1;
};
struct ShapeB {
    uint64_t headerData[1];
    AABB box;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs aabb(s1))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3 negDir = -dir;
    Vec3 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_8

// @f4 0x14091e370
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_9 {
struct _14091e370_Vec3 {
    float x, y, z;
};

struct _14091e370_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x2c];
    _14091e370_Vec3 ext;
};

struct _14091e370_B {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _14091e370_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(_14091e370_Vec3* out, void* obj, const _14091e370_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(_14091e370_Vec3* out, void* obj, const _14091e370_Vec3* dir);
}

static inline _14091e370_Vec3 _14091e370_SupA(void* inner, const _14091e370_Vec3& v, const _14091e370_Vec3& dir) {
    _14091e370_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _14091e370_Vec3 _14091e370_SupB(void* inner, const _14091e370_Vec3& v, float dx, float dy, float dz) {
    _14091e370_Vec3 d = { dx, dy, dz };
    _14091e370_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
_14091e370_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_9(_14091e370_Vec3* out, _14091e370_A* a, _14091e370_B* b, const _14091e370_Vec3* dir) {
    _14091e370_Vec3 sA = _14091e370_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _14091e370_Vec3 sB = _14091e370_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_9

// @f4 0x14091e520
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_10 {
struct _14091e520_Vec3 {
    float x, y, z;
};

struct _14091e520_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x2c];
    _14091e520_Vec3 ext;
};

struct _14091e520_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _14091e520_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(_14091e520_Vec3* out, void* obj, const _14091e520_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_14091e520_Vec3* out, void* obj, const _14091e520_Vec3* dir);
}

static inline _14091e520_Vec3 _14091e520_SupA(void* inner, const _14091e520_Vec3& v, const _14091e520_Vec3& dir) {
    _14091e520_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _14091e520_Vec3 _14091e520_SupB(void* inner, const _14091e520_Vec3& v, float dx, float dy, float dz) {
    _14091e520_Vec3 d = { dx, dy, dz };
    _14091e520_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
_14091e520_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_10(_14091e520_Vec3* out, _14091e520_A* a, _14091e520_B* b, const _14091e520_Vec3* dir) {
    _14091e520_Vec3 sA = _14091e520_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _14091e520_Vec3 sB = _14091e520_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_10

// @f4 0x14091e6d0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_11 {
struct _14091e6d0_Vec3 {
    float x, y, z;
};

struct _14091e6d0_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x2c];
    _14091e6d0_Vec3 ext;
};

struct _14091e6d0_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _14091e6d0_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(_14091e6d0_Vec3* out, void* obj, const _14091e6d0_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_14091e6d0_Vec3* out, void* obj, const _14091e6d0_Vec3* dir);
}

static inline _14091e6d0_Vec3 _14091e6d0_SupA(void* inner, const _14091e6d0_Vec3& v, const _14091e6d0_Vec3& dir) {
    _14091e6d0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _14091e6d0_Vec3 _14091e6d0_SupB(void* inner, const _14091e6d0_Vec3& v, float dx, float dy, float dz) {
    _14091e6d0_Vec3 d = { dx, dy, dz };
    _14091e6d0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
_14091e6d0_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_11(_14091e6d0_Vec3* out, _14091e6d0_A* a, _14091e6d0_B* b, const _14091e6d0_Vec3* dir) {
    _14091e6d0_Vec3 sA = _14091e6d0_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _14091e6d0_Vec3 sB = _14091e6d0_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_11

// @f4 0x14091e880
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_12 {
struct _14091e880_Vec3 {
    float x, y, z;
};

struct _14091e880_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x2c];
    _14091e880_Vec3 ext;
};

struct _14091e880_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _14091e880_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(_14091e880_Vec3* out, void* obj, const _14091e880_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_14091e880_Vec3* out, void* obj, const _14091e880_Vec3* dir);
}

static inline _14091e880_Vec3 _14091e880_SupA(void* inner, const _14091e880_Vec3& v, const _14091e880_Vec3& dir) {
    _14091e880_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _14091e880_Vec3 _14091e880_SupB(void* inner, const _14091e880_Vec3& v, float dx, float dy, float dz) {
    _14091e880_Vec3 d = { dx, dy, dz };
    _14091e880_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
_14091e880_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_12(_14091e880_Vec3* out, _14091e880_A* a, _14091e880_B* b, const _14091e880_Vec3* dir) {
    _14091e880_Vec3 sA = _14091e880_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _14091e880_Vec3 sB = _14091e880_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_12

// @f4 0x14091ea30
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_13 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    uint32_t baseShape[11];
    Vec3 sweep1;
};
struct ShapeB {
    uint64_t headerData[1];
    Point base;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = base.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs point(s1))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3 negDir = -dir;
    Vec3 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_13

// @f4 0x14091ebc0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_14 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    uint32_t baseShape[11];
    Vec3 sweep1;
};
struct ShapeB {
    uint32_t headerData[1];
    AABB box;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs aabb(s0))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3 negDir = -dir;
    Vec3 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_14

// @f4 0x14091ece0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_15 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 &operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

namespace CombatMathUtilities {
struct BoxAxis { float x, y, z, w; };
class __declspec(align(16)) Box {
public:
    BoxAxis origin, axes[3];
    NiPoint3 center;
    float extents[3];
};
template<class Shape> class SweptShape {
public:
    unsigned type;
    Shape shape;
    NiPoint3 sweep;
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const Box& arBox, const NiPoint3& arDirection);
template<class A, class B>
NiPoint3 CalculateSupport(const A&, const B&, const NiPoint3&);

class AABB {
public:
    unsigned type;
    NiPoint3 minimum, maximum;
};
extern NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(const SweptShape<AABB>& arSweptShape, const NiPoint3& arDirection);

template<>
// src: PC_PDB_2019 0x14091ece0
NiPoint3 CalculateSupport(const SweptShape<SweptShape<AABB> >& arShape1, const Box& arShape2,
                          const NiPoint3& arDirection) {
    NiPoint3 support1;
    {
        NiPoint3 point = CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(arShape1.shape, arDirection);
        if (arShape1.sweep.dot(arDirection) > 0.0f)
            point += arShape1.sweep;
        support1 = point;
    }
    NiPoint3 support2 = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(arShape2, NiPoint3(-arDirection.x, -arDirection.y, -arDirection.z));
    return support1 - support2;
}
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_15

// @f4 0x14091ee10
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_16 {
struct _14091ee10_Vec3 {
    float x, y, z;
};

struct _14091ee10_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x2c];
    _14091ee10_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(_14091ee10_Vec3* out, void* obj, const _14091ee10_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_14091ee10_Vec3* out, void* obj, const _14091ee10_Vec3* dir);
}

static inline _14091ee10_Vec3 _14091ee10_SupA(void* inner, const _14091ee10_Vec3& v, const _14091ee10_Vec3& dir) {
    _14091ee10_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_14091ee10_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_16(_14091ee10_Vec3* out, _14091ee10_A* a, void* b, const _14091ee10_Vec3* dir) {
    _14091ee10_Vec3 sA = _14091ee10_SupA(a->inner, a->ext, *dir);
    _14091ee10_Vec3 sB;
    {
        _14091ee10_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_16

// @f4 0x14091ef40
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_17 {
struct _14091ef40_Vec3 {
    float x, y, z;
};

struct _14091ef40_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x2c];
    _14091ef40_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(_14091ef40_Vec3* out, void* obj, const _14091ef40_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_14091ef40_Vec3* out, void* obj, const _14091ef40_Vec3* dir);
}

static inline _14091ef40_Vec3 _14091ef40_SupA(void* inner, const _14091ef40_Vec3& v, const _14091ef40_Vec3& dir) {
    _14091ef40_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_14091ef40_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_17(_14091ef40_Vec3* out, _14091ef40_A* a, void* b, const _14091ef40_Vec3* dir) {
    _14091ef40_Vec3 sA = _14091ef40_SupA(a->inner, a->ext, *dir);
    _14091ef40_Vec3 sB;
    {
        _14091ef40_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_17

// @f4 0x14091f070
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_18 {
struct _14091f070_Vec3 {
    float x, y, z;
};

struct _14091f070_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x2c];
    _14091f070_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(_14091f070_Vec3* out, void* obj, const _14091f070_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_14091f070_Vec3* out, void* obj, const _14091f070_Vec3* dir);
}

static inline _14091f070_Vec3 _14091f070_SupA(void* inner, const _14091f070_Vec3& v, const _14091f070_Vec3& dir) {
    _14091f070_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_14091f070_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_18(_14091f070_Vec3* out, _14091f070_A* a, void* b, const _14091f070_Vec3* dir) {
    _14091f070_Vec3 sA = _14091f070_SupA(a->inner, a->ext, *dir);
    _14091f070_Vec3 sB;
    {
        _14091f070_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_18

// @f4 0x14091f1a0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_19 {
struct Point3
{
    float x;
    float y;
    float z;
};

struct SupportBox
{
    float margin;
    float scale;
    Point3 minimum;
    Point3 maximum;
    Point3 offset;
};

struct SweptSupportShape
{
    uint32_t type;
    SupportBox box;
    Point3 sweep;
};

struct SupportOrigin
{
    uint32_t type;
    Point3 origin;
};

void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(Point3* support, const SupportBox& box, const Point3& direction);

Point3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_19(const SweptSupportShape& shape, const SupportOrigin& frame, const Point3& direction)
{
    Point3 support;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&support, shape.box, direction);
    const float sweepY = shape.sweep.y;
    const float sweepX = shape.sweep.x;
    const float sweepZ = shape.sweep.z;
    const float projection = sweepY * direction.y + sweepX * direction.x + sweepZ * direction.z;
    if (projection > 0.0f)
    {
        support.x += sweepX;
        support.y += sweepY;
        support.z += sweepZ;
    }

    Point3 relative = {
        support.x - frame.origin.x,
        support.y - frame.origin.y,
        support.z - frame.origin.z
    };
    return relative;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_19

// @f4 0x14091f260
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_20 {
struct _14091f260_Vec3 {
    float x, y, z;
};

struct _14091f260_A {
    uint8_t pad00[0x20];
    uint8_t inner[0x60];
    _14091f260_Vec3 v1;
    uint8_t pad_va[0x4];
    _14091f260_Vec3 v2;
};

struct _14091f260_B {
    uint8_t pad00[0x20];
    uint8_t inner[0x60];
    _14091f260_Vec3 v1;
    uint8_t pad_vb[0x4];
    _14091f260_Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(_14091f260_Vec3* out, void* obj, const _14091f260_Vec3* dir);
}

static __forceinline _14091f260_Vec3 _14091f260_SupA(void* inner, const _14091f260_Vec3& v1, const _14091f260_Vec3& v2, const _14091f260_Vec3& dir) {
    _14091f260_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

static __forceinline _14091f260_Vec3 _14091f260_SupB(void* inner, const _14091f260_Vec3& v1, const _14091f260_Vec3& v2, float dx, float dy, float dz) {
    _14091f260_Vec3 d = { dx, dy, dz };
    _14091f260_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_14091f260_Vec3* GetNestedSupportDiff(_14091f260_Vec3* out, _14091f260_A* a, _14091f260_B* b, const _14091f260_Vec3* dir) {
    _14091f260_Vec3 sA = _14091f260_SupA(a->inner, a->v1, a->v2, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _14091f260_Vec3 sB = _14091f260_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_20

// @f4 0x14091f4d0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_21 {
struct Point {
  float x, y, z;
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &rhs) {
    z = rhs.z;
    y = rhs.y;
    x = rhs.x;
  }
  float dot(Point rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point operator-() const {
    Point result(*this);
    result.x = -result.x;
    result.y = -result.y;
    result.z = -result.z;
    return result;
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct BoxAxis {
  float x, y, z, w;
};
struct __declspec(align(16)) OrientedBox {
  BoxAxis origin;
  BoxAxis axes[3];
  Point center;
  float extents[3];
};

struct SweptOrientedBox {
  BoxAxis bounds[2];
  OrientedBox box;
  struct __declspec(align(16)) Edge {
    Point value;
  };
  Edge edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const OrientedBox &box, const Point &direction);

struct SweptBox {
  Point center, minimum, maximum, edges[2];
};
Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_21(const SweptOrientedBox &oriented, const SweptBox &box,
                    const Point &direction) {
  Point first = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(oriented.box, direction);
  for (unsigned i = 0; i < 2; ++i) {
    const Point &edge = oriented.edges[i].value;
    if (edge.dot(direction) > 0.0f)
      first += edge;
  }
  Point opposite(direction);
  opposite = -opposite;
  Point second(opposite.x > 0.0f ? box.maximum.x : box.minimum.x,
               opposite.y > 0.0f ? box.maximum.y : box.minimum.y,
               opposite.z > 0.0f ? box.maximum.z : box.minimum.z);
  for (unsigned i = 0; i < 2; ++i) {
    const Point &edge = box.edges[i];
    if (edge.dot(opposite) > 0.0f)
      second += edge;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_21

// @f4 0x14091f760
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_22 {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Capsule {
  unsigned type;
  Point origin, axis;
  float axisLengthSquared, radius;
};
struct SweptCapsule {
  unsigned shapeData[2];
  Capsule capsule;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(const Capsule &capsule, const Point &direction);

struct BoxAxis {
  float x, y, z;
  float w;
};
struct __declspec(align(16)) OrientedBox {
  BoxAxis origin;
  BoxAxis axes[3];
  Point center;
  float extents[3];
};

struct SweptOrientedBox {
  BoxAxis bounds[2];
  OrientedBox box;
  struct __declspec(align(16)) Edge {
    Point value;
  };
  Edge edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const OrientedBox &box, const Point &direction);

Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_22(const SweptOrientedBox &swept, const SweptCapsule &other,
                    const Point &direction) {
  Point first;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(swept.box, direction);
    if (swept.edges[0].value.dot(direction) > 0.0f)
      supportPoint += swept.edges[0].value;
    if (swept.edges[1].value.dot(direction) > 0.0f)
      supportPoint += swept.edges[1].value;
    first = supportPoint;
  }
  Point opposite(-direction.x, -direction.y, -direction.z);
  Point second;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(other.capsule, Point(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const Point &edge = other.edges[i];
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_22

// @f4 0x14091f9b0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_23 {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct ConeAxisSegment {
  Point origin;
  Point axis;
};

struct TruncatedCone {
  unsigned shapeType;
  ConeAxisSegment segment;
  float axisLength;
  float baseRadius, topRadius;
};

struct SweptCone {
  unsigned shapeData[2];
  TruncatedCone cone;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(const TruncatedCone &cone, const Point &direction);

struct BoxAxis {
  float x, y, z;
  float w;
};
struct __declspec(align(16)) OrientedBox {
  BoxAxis origin;
  BoxAxis axes[3];
  Point center;
  float extents[3];
};

struct SweptOrientedBox {
  BoxAxis bounds[2];
  OrientedBox box;
  struct __declspec(align(16)) Edge {
    Point value;
  };
  Edge edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const OrientedBox &box, const Point &direction);

Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_23(const SweptOrientedBox &swept, const SweptCone &other,
                    const Point &direction) {
  Point first;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(swept.box, direction);
    if (swept.edges[0].value.dot(direction) > 0.0f)
      supportPoint += swept.edges[0].value;
    if (swept.edges[1].value.dot(direction) > 0.0f)
      supportPoint += swept.edges[1].value;
    first = supportPoint;
  }
  Point opposite(-direction.x, -direction.y, -direction.z);
  Point second;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(other.cone, Point(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const Point &edge = other.edges[i];
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_23

// @f4 0x14091fc00
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_24 {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Plane {
  unsigned shapeType;
  Point normal;
  float planeConstant;
  Point origin;
};

struct SweptPlane {
  unsigned shapeData[2];
  Plane plane;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(const Plane &plane, const Point &direction);

struct BoxAxis {
  float x, y, z;
  float w;
};
struct __declspec(align(16)) OrientedBox {
  BoxAxis origin;
  BoxAxis axes[3];
  Point center;
  float extents[3];
};

struct SweptOrientedBox {
  BoxAxis bounds[2];
  OrientedBox box;
  struct __declspec(align(16)) Edge {
    Point value;
  };
  Edge edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const OrientedBox &box, const Point &direction);

Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_24(const SweptOrientedBox &swept, const SweptPlane &other,
                    const Point &direction) {
  Point first;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(swept.box, direction);
    if (swept.edges[0].value.dot(direction) > 0.0f)
      supportPoint += swept.edges[0].value;
    if (swept.edges[1].value.dot(direction) > 0.0f)
      supportPoint += swept.edges[1].value;
    first = supportPoint;
  }
  Point opposite(-direction.x, -direction.y, -direction.z);
  Point second;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(other.plane, Point(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const Point &edge = other.edges[i];
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_24

// @f4 0x14091fe50
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_25 {
struct Point {
  float x, y, z;
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Patch {
  Point normal, origin;
  Point edges[2];
};

struct BoxAxis {
  float x, y, z;
  float w;
};
struct __declspec(align(16)) OrientedBox {
  BoxAxis origin;
  BoxAxis axes[3];
  Point center;
  float extents[3];
};

struct SweptOrientedBox {
  BoxAxis bounds[2];
  OrientedBox box;
  struct __declspec(align(16)) Edge {
    Point value;
  };
  Edge edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const OrientedBox &box, const Point &direction);

Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_25(const SweptOrientedBox &swept, const Patch &patch,
                    const Point &direction) {
  Point first = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(swept.box, direction);
  if (swept.edges[0].value.dot(direction) > 0.0f)
    first += swept.edges[0].value;
  if (swept.edges[1].value.dot(direction) > 0.0f)
    first += swept.edges[1].value;
  Point opposite(-direction.x, -direction.y, -direction.z);
  Point second = patch.origin;
  for (unsigned i = 0; i < 2; ++i) {
    const Point &edge = patch.edges[i];
    if (edge.dot(opposite) > 0.0f)
      second += edge;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_25

// @f4 0x1409202f0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_27 {
struct Point {
  float x, y, z;
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &rhs) {
    z = rhs.z;
    y = rhs.y;
    x = rhs.x;
  }
  float dot(Point rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point operator-() const {
    Point result(*this);
    result.x = -result.x;
    result.y = -result.y;
    result.z = -result.z;
    return result;
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct BoxAxis {
  float x, y, z, w;
};
struct __declspec(align(16)) OrientedBox {
  BoxAxis origin;
  BoxAxis axes[3];
  Point center;
  float extents[3];
};

struct SweptOrientedBox {
  BoxAxis bounds[2];
  OrientedBox box;
  struct __declspec(align(16)) Edge {
    Point value;
  };
  Edge edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const OrientedBox &box, const Point &direction);

struct SweptBox {
  unsigned shapeData[2];
  Point minimum, maximum, sweep;
};
Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_27(const SweptOrientedBox &oriented, const SweptBox &box,
                    const Point &direction) {
  Point first = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(oriented.box, direction);
  for (unsigned i = 0; i < 2; ++i) {
    const Point &edge = oriented.edges[i].value;
    if (edge.dot(direction) > 0.0f)
      first += edge;
  }
  Point opposite(direction);
  opposite = -opposite;
  Point second(opposite.x > 0.0f ? box.maximum.x : box.minimum.x,
               opposite.y > 0.0f ? box.maximum.y : box.minimum.y,
               opposite.z > 0.0f ? box.maximum.z : box.minimum.z);
  if (box.sweep.dot(opposite) > 0.0f)
    second += box.sweep;
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_27

// @f4 0x140920530
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_28 {
struct _140920530_Vec3 {
    float x, y, z;
};

struct _140920530_A {
    uint8_t pad00[0x20];
    uint8_t inner[0x60];
    _140920530_Vec3 v1;
    uint8_t pad_va[0x4];
    _140920530_Vec3 v2;
};

struct _140920530_B {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _140920530_Vec3 v1;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(_140920530_Vec3* out, void* obj, const _140920530_Vec3* dir);
}

static __forceinline _140920530_Vec3 _140920530_SupA(void* inner, const _140920530_Vec3& v1, const _140920530_Vec3& v2, const _140920530_Vec3& dir) {
    _140920530_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

static __forceinline _140920530_Vec3 _140920530_SupB(void* inner, const _140920530_Vec3& v, float dx, float dy, float dz) {
    _140920530_Vec3 d = { dx, dy, dz };
    _140920530_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_140920530_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_28(_140920530_Vec3* out, _140920530_A* a, _140920530_B* b, const _140920530_Vec3* dir) {
    _140920530_Vec3 sA = _140920530_SupA(a->inner, a->v1, a->v2, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140920530_Vec3 sB = _140920530_SupB(b->inner, b->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_28

// @f4 0x140920730
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_29 {
struct _140920730_Vec3 {
    float x, y, z;
};

struct _140920730_A {
    uint8_t pad00[0x20];
    uint8_t inner[0x60];
    _140920730_Vec3 v1;
    uint8_t pad_va[0x4];
    _140920730_Vec3 v2;
};

struct _140920730_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _140920730_Vec3 v1;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(_140920730_Vec3* out, void* obj, const _140920730_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_140920730_Vec3* out, void* obj, const _140920730_Vec3* dir);
}

static __forceinline _140920730_Vec3 _140920730_SupA(void* inner, const _140920730_Vec3& v1, const _140920730_Vec3& v2, const _140920730_Vec3& dir) {
    _140920730_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

static __forceinline _140920730_Vec3 _140920730_SupB(void* inner, const _140920730_Vec3& v, float dx, float dy, float dz) {
    _140920730_Vec3 d = { dx, dy, dz };
    _140920730_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_140920730_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_29(_140920730_Vec3* out, _140920730_A* a, _140920730_B* b, const _140920730_Vec3* dir) {
    _140920730_Vec3 sA = _140920730_SupA(a->inner, a->v1, a->v2, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140920730_Vec3 sB = _140920730_SupB(b->inner, b->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_29

// @f4 0x140920930
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_30 {
struct _140920930_Vec3 {
    float x, y, z;
};

struct _140920930_A {
    uint8_t pad00[0x20];
    uint8_t inner[0x60];
    _140920930_Vec3 v1;
    uint8_t pad_va[0x4];
    _140920930_Vec3 v2;
};

struct _140920930_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _140920930_Vec3 v1;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(_140920930_Vec3* out, void* obj, const _140920930_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_140920930_Vec3* out, void* obj, const _140920930_Vec3* dir);
}

static __forceinline _140920930_Vec3 _140920930_SupA(void* inner, const _140920930_Vec3& v1, const _140920930_Vec3& v2, const _140920930_Vec3& dir) {
    _140920930_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

static __forceinline _140920930_Vec3 _140920930_SupB(void* inner, const _140920930_Vec3& v, float dx, float dy, float dz) {
    _140920930_Vec3 d = { dx, dy, dz };
    _140920930_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_140920930_Vec3* GetNestedSupportDiff(_140920930_Vec3* out, _140920930_A* a, _140920930_B* b, const _140920930_Vec3* dir) {
    _140920930_Vec3 sA = _140920930_SupA(a->inner, a->v1, a->v2, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140920930_Vec3 sB = _140920930_SupB(b->inner, b->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_30

// @f4 0x140920b30
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_31 {
struct _140920b30_Vec3 {
    float x, y, z;
};

struct _140920b30_A {
    uint8_t pad00[0x20];
    uint8_t inner[0x60];
    _140920b30_Vec3 v1;
    uint8_t pad_va[0x4];
    _140920b30_Vec3 v2;
};

struct _140920b30_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _140920b30_Vec3 v1;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(_140920b30_Vec3* out, void* obj, const _140920b30_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_140920b30_Vec3* out, void* obj, const _140920b30_Vec3* dir);
}

static __forceinline _140920b30_Vec3 _140920b30_SupA(void* inner, const _140920b30_Vec3& v1, const _140920b30_Vec3& v2, const _140920b30_Vec3& dir) {
    _140920b30_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

static __forceinline _140920b30_Vec3 _140920b30_SupB(void* inner, const _140920b30_Vec3& v, float dx, float dy, float dz) {
    _140920b30_Vec3 d = { dx, dy, dz };
    _140920b30_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_140920b30_Vec3* GetNestedSupportDiff(_140920b30_Vec3* out, _140920b30_A* a, _140920b30_B* b, const _140920b30_Vec3* dir) {
    _140920b30_Vec3 sA = _140920b30_SupA(a->inner, a->v1, a->v2, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140920b30_Vec3 sB = _140920b30_SupB(b->inner, b->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_31

// @f4 0x140920d30
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_32 {
class __declspec(align(16)) NiMatrix3 {
public:
    float entry[3][4];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }
    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
    NiPoint3 operator*(float s) const {
        return NiPoint3(x * s, y * s, z * s);
    }
    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
    float Unitize() {
        float len = sqrtf(x * x + y * y + z * z);
        if (len > 1e-6f) {
            float inv = 1.0f / len;
            x *= inv;
            y *= inv;
            z *= inv;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
        return len;
    }
};

namespace CombatMathUtilities {

template <class Derived>
class ShapeT {
public:
    uint32_t typeTag;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    float fLength;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
};

NiPoint3 CalculateSupport(const Box& arBox, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Capsule& arCapsule, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Cone& arCone, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const HalfSpace& arHalfSpace, const NiPoint3& arDirection);

__forceinline NiPoint3 GetPointSupport(const Point& arPoint) {
    return arPoint.Position;
}

__forceinline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection) {
    NiPoint3 dir = arDirection;
    dir.Unitize();
    return arSphere.Center + dir * arSphere.fRadius;
}

__forceinline NiPoint3 CalculateSupport(const AABB& arAABB, const NiPoint3& arDirection) {
    return NiPoint3(
        (arDirection.x > 0.0f) ? arAABB.Max.x : arAABB.Min.x,
        (arDirection.y > 0.0f) ? arAABB.Max.y : arAABB.Min.y,
        (arDirection.z > 0.0f) ? arAABB.Max.z : arAABB.Min.z);
}

__forceinline NiPoint3 CalculateSupport(const SweptShape<Point>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = GetPointSupport(arSweptShape.mShape);
    if (arDirection.Dot(arSweptShape.Translation) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class T>
__forceinline NiPoint3 CalculateSupport(const SweptShape<T>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = CalculateSupport(arSweptShape.mShape, arDirection);
    if (arDirection.Dot(arSweptShape.Translation) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class S1, class S2>
NiPoint3 CalculateSupport(const S1& arShape1, const S2& arShape2, const NiPoint3& arDirection);

// src: PC_PDB_2019 0x140920d30
template <>
NiPoint3 CalculateSupport<
    SweptShape<SweptShape<Box> >,
    SweptShape<Point>>(
    const SweptShape<SweptShape<Box> >& arShape1,
    const SweptShape<Point>& arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
    NiPoint3 support2 = CalculateSupport(arShape2, -arDirection);
    return support1 - support2;
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_32

// @f4 0x140920f10
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_33 {
struct NiPoint3
{
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    float Dot(const NiPoint3& other) const { return x * other.x + y * other.y + z * other.z; }

    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }

    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }

    float x;
    float y;
    float z;
};

struct BoxExtents
{
    uint32_t unk00;
    NiPoint3 min;
    NiPoint3 max;
};

struct ShapeTransform
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

struct OrientedShape
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    ShapeTransform transform;
    NiPoint3 axisA;
    uint32_t unk8C;
    NiPoint3 axisB;
};

NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const void* transform, const NiPoint3& dir);

NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_33(const OrientedShape* shape, const BoxExtents* box, const NiPoint3& dir)
{
    NiPoint3 p = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&shape->transform, dir);
    if (shape->axisA.Dot(dir) > 0.0f) {
        p += shape->axisA;
    }
    if (shape->axisB.Dot(dir) > 0.0f) {
        p += shape->axisB;
    }
    NiPoint3 back = -dir;
    NiPoint3 corner;
    corner.z = back.z > 0.0f ? box->max.z : box->min.z;
    corner.y = back.y > 0.0f ? box->max.y : box->min.y;
    corner.x = back.x > 0.0f ? box->max.x : box->min.x;
    return p - corner;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_33

// @f4 0x1409210b0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_34 {
struct _1409210b0_Vec3 {
    float x, y, z;
};

struct _1409210b0_A {
    uint8_t pad00[0x20];
    uint8_t inner[0x60];
    _1409210b0_Vec3 v1;
    uint8_t pad_va[0x4];
    _1409210b0_Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(_1409210b0_Vec3* out, void* obj, const _1409210b0_Vec3* dir);
}

static __forceinline _1409210b0_Vec3 _1409210b0_SupA(void* inner, const _1409210b0_Vec3& v1, const _1409210b0_Vec3& v2, const _1409210b0_Vec3& dir) {
    _1409210b0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between two-extent translated shape A and shape B.
// src: reasoned name
_1409210b0_Vec3* SupportDiff(_1409210b0_Vec3* out, _1409210b0_A* a, void* b, const _1409210b0_Vec3* dir) {
    _1409210b0_Vec3 sA = _1409210b0_SupA(a->inner, a->v1, a->v2, *dir);
    _1409210b0_Vec3 sB;
    {
        _1409210b0_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_34

// @f4 0x140921250
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_35 {
struct _140921250_Vec3 {
    float x, y, z;
};

struct _140921250_A {
    uint8_t pad00[0x20];
    uint8_t inner[0x60];
    _140921250_Vec3 v1;
    uint8_t pad_va[0x4];
    _140921250_Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(_140921250_Vec3* out, void* obj, const _140921250_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_140921250_Vec3* out, void* obj, const _140921250_Vec3* dir);
}

static __forceinline _140921250_Vec3 _140921250_SupA(void* inner, const _140921250_Vec3& v1, const _140921250_Vec3& v2, const _140921250_Vec3& dir) {
    _140921250_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between two-extent translated shape A and shape B.
// src: reasoned name
_140921250_Vec3* SupportDiff(_140921250_Vec3* out, _140921250_A* a, void* b, const _140921250_Vec3* dir) {
    _140921250_Vec3 sA = _140921250_SupA(a->inner, a->v1, a->v2, *dir);
    _140921250_Vec3 sB;
    {
        _140921250_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_35

// @f4 0x1409213f0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_36 {
struct _1409213f0_Vec3 {
    float x, y, z;
};

struct _1409213f0_A {
    uint8_t pad00[0x20];
    uint8_t inner[0x60];
    _1409213f0_Vec3 v1;
    uint8_t pad_va[0x4];
    _1409213f0_Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(_1409213f0_Vec3* out, void* obj, const _1409213f0_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_1409213f0_Vec3* out, void* obj, const _1409213f0_Vec3* dir);
}

static __forceinline _1409213f0_Vec3 _1409213f0_SupA(void* inner, const _1409213f0_Vec3& v1, const _1409213f0_Vec3& v2, const _1409213f0_Vec3& dir) {
    _1409213f0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between two-extent translated shape A and shape B.
// src: reasoned name
_1409213f0_Vec3* SupportDiff(_1409213f0_Vec3* out, _1409213f0_A* a, void* b, const _1409213f0_Vec3* dir) {
    _1409213f0_Vec3 sA = _1409213f0_SupA(a->inner, a->v1, a->v2, *dir);
    _1409213f0_Vec3 sB;
    {
        _1409213f0_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_36

// @f4 0x140921590
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_37 {
struct _140921590_Vec3 {
    float x, y, z;
};

struct _140921590_A {
    uint8_t pad00[0x20];
    uint8_t inner[0x60];
    _140921590_Vec3 v1;
    uint8_t pad_va[0x4];
    _140921590_Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(_140921590_Vec3* out, void* obj, const _140921590_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_140921590_Vec3* out, void* obj, const _140921590_Vec3* dir);
}

static __forceinline _140921590_Vec3 _140921590_SupA(void* inner, const _140921590_Vec3& v1, const _140921590_Vec3& v2, const _140921590_Vec3& dir) {
    _140921590_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between two-extent translated shape A and shape B.
// src: reasoned name
_140921590_Vec3* SupportDiff(_140921590_Vec3* out, _140921590_A* a, void* b, const _140921590_Vec3* dir) {
    _140921590_Vec3 sA = _140921590_SupA(a->inner, a->v1, a->v2, *dir);
    _140921590_Vec3 sB;
    {
        _140921590_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_37

// @f4 0x140921730
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_38 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 &operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

namespace CombatMathUtilities {
class Point {
public:
    unsigned type;
    NiPoint3 position;
};
struct BoxAxis { float x, y, z, w; };
class __declspec(align(16)) Box {
public:
    BoxAxis origin, axes[3];
    NiPoint3 center;
    float extents[3];
};
template<class Shape> class SweptShape {
public:
    unsigned type;
    Shape shape;
    NiPoint3 sweep;
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const Box& arBox, const NiPoint3& arDirection);
template<class A, class B>
NiPoint3 CalculateSupport(const A&, const B&, const NiPoint3&);

template<>
// src: PC_PDB_2019 0x140921730
NiPoint3 CalculateSupport(const SweptShape<SweptShape<Box> >& arShape1,
                          const Point& arShape2, const NiPoint3& arDirection) {
    NiPoint3 support1 = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(arShape1.shape.shape, arDirection);
    if (arShape1.shape.sweep.dot(arDirection) > 0.0f)
        support1 += arShape1.shape.sweep;
    if (arShape1.sweep.dot(arDirection) > 0.0f)
        support1 += arShape1.sweep;
    return support1 - arShape2.position;
}
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_38

// @f4 0x140921860
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_39 {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Capsule {
  unsigned type;
  Point origin, axis;
  float axisLengthSquared, radius;
};
struct SweptCapsule {
  unsigned shapeData[2];
  Capsule capsule;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(const Capsule &capsule, const Point &direction);

Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_39(const SweptCapsule &swept, const SweptCapsule &other,
                    const Point &direction) {
  Point first;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(swept.capsule, direction);
    if (swept.edges[0].dot(direction) > 0.0f)
      supportPoint += swept.edges[0];
    if (swept.edges[1].dot(direction) > 0.0f)
      supportPoint += swept.edges[1];
    first = supportPoint;
  }
  Point opposite(-direction.x, -direction.y, -direction.z);
  Point second;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(other.capsule, Point(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const Point &edge = other.edges[i];
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_39

// @f4 0x140921aa0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_40 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint64_t headerData[1];
    uint32_t baseShape[9];
    Vec3 sweep1;
    Vec3 sweep2;
};
struct ShapeB {
    uint32_t headerData[3];
    AABB box;
    Vec3 sweep1;
    Vec3 sweep2;
};

// src: reasoned name (compute Minkowski support difference for ext(s2) vs aabb(s2))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    if (a.sweep2.Dot(dir) > 0.0f) supA += a.sweep2;
    Vec3 negDir = -dir;
    Vec3 supB = b.box.Support(negDir);
    if (b.sweep1.DotYXZ(negDir) > 0.0f) supB += b.sweep1;
    if (b.sweep2.DotYXZ(negDir) > 0.0f) supB += b.sweep2;
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_40

// @f4 0x140921d20
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_41 {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Capsule {
  unsigned type;
  Point origin, axis;
  float axisLengthSquared, radius;
};
struct SweptCapsule {
  unsigned shapeData[2];
  Capsule capsule;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(const Capsule &capsule, const Point &direction);

struct BoxAxis {
  float x, y, z;
  float w;
  operator Point() const { return Point(x, y, z); }
};
struct __declspec(align(16)) OrientedBox {
  BoxAxis origin;
  BoxAxis axes[3];
  Point center;
  float extents[3];
};

struct SweptOrientedBox {
  BoxAxis bounds[2];
  OrientedBox box;
  struct __declspec(align(16)) Edge {
    Point value;
  };
  Edge edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const OrientedBox &box, const Point &direction);

// src: support routines for the two component shapes and their directed edges
Point SweptCapsuleBoxSupportDifference(const SweptCapsule &swept,
                                       const SweptOrientedBox &other,
                                       const Point &direction) {
  Point first;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(swept.capsule, direction);
    if (swept.edges[0].dot(direction) > 0.0f)
      supportPoint += swept.edges[0];
    if (swept.edges[1].dot(direction) > 0.0f)
      supportPoint += swept.edges[1];
    first = supportPoint;
  }
  Point opposite(-direction.x, -direction.y, -direction.z);
  Point second;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(other.box, Point(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const Point &edge = other.edges[i].value;
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_41

// @f4 0x140921f70
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_42 {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Capsule {
  unsigned type;
  Point origin, axis;
  float axisLengthSquared, radius;
};
struct SweptCapsule {
  unsigned shapeData[2];
  Capsule capsule;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(const Capsule &capsule, const Point &direction);

struct ConeAxisSegment {
  Point origin;
  Point axis;
};

struct TruncatedCone {
  unsigned shapeType;
  ConeAxisSegment segment;
  float axisLength;
  float baseRadius, topRadius;
};

struct SweptCone {
  unsigned shapeData[2];
  TruncatedCone cone;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(const TruncatedCone &cone, const Point &direction);
// src: support calls for both shapes and projections onto the sweep edges
Point SweptCapsuleConeSupportDifference(const SweptCapsule &swept, const SweptCone &other,
         const Point &direction) {
  Point first;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(swept.capsule, direction);
    if (swept.edges[0].dot(direction) > 0.0f)
      supportPoint += swept.edges[0];
    if (swept.edges[1].dot(direction) > 0.0f)
      supportPoint += swept.edges[1];
    first = supportPoint;
  }
  Point opposite(-direction.x, -direction.y, -direction.z);
  Point second;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(other.cone, Point(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const Point &edge = other.edges[i];
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_42

// @f4 0x1409221b0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_43 {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Capsule {
  unsigned type;
  Point origin, axis;
  float axisLengthSquared, radius;
};
struct SweptCapsule {
  unsigned shapeData[2];
  Capsule capsule;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(const Capsule &capsule, const Point &direction);

struct Plane {
  unsigned shapeType;
  Point normal;
  float planeConstant;
  Point origin;
};

struct SweptPlane {
  unsigned shapeData[2];
  Plane plane;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(const Plane &plane, const Point &direction);
// src: support calls for both shapes and projections onto the sweep edges
Point SweptCapsulePlaneSupportDifference(const SweptCapsule &swept, const SweptPlane &other,
         const Point &direction) {
  Point first;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(swept.capsule, direction);
    if (swept.edges[0].dot(direction) > 0.0f)
      supportPoint += swept.edges[0];
    if (swept.edges[1].dot(direction) > 0.0f)
      supportPoint += swept.edges[1];
    first = supportPoint;
  }
  Point opposite(-direction.x, -direction.y, -direction.z);
  Point second;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(other.plane, Point(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const Point &edge = other.edges[i];
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_43

// @f4 0x1409223f0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_44 {
struct Point {
  float x, y, z;
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point operator-() const {
    Point result(*this);
    result.x = -result.x;
    result.y = -result.y;
    result.z = -result.z;
    return result;
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Patch {
  Point normal, origin;
  Point edges[2];
};

struct Capsule {
  unsigned type;
  Point origin, axis;
  float axisLengthSquared, radius;
};
struct SweptCapsule {
  unsigned shapeData[2];
  Capsule capsule;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(const Capsule &capsule, const Point &direction);

Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_44(const SweptCapsule &swept, const Patch &patch,
                    const Point &direction) {
  Point first = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(swept.capsule, direction);
  if (swept.edges[0].dot(direction) > 0.0f)
    first += swept.edges[0];
  if (swept.edges[1].dot(direction) > 0.0f)
    first += swept.edges[1];
  Point opposite(-direction.x, -direction.y, -direction.z);
  Point second = patch.origin;
  for (unsigned i = 0; i < 2; ++i) {
    const Point &edge = patch.edges[i];
    const float projectedY = opposite.y * edge.y;
    if (opposite.x * edge.x + projectedY + edge.z * opposite.z > 0.0f)
      second += edge;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_44

// @f4 0x140922870
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_46 {
struct Point {
  float x, y, z;
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &rhs) {
    z = rhs.z;
    y = rhs.y;
    x = rhs.x;
  }
  float dot(Point rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point operator-() const {
    Point result(*this);
    result.x = -result.x;
    result.y = -result.y;
    result.z = -result.z;
    return result;
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Capsule {
  unsigned type;
  Point origin, axis;
  float axisLengthSquared, radius;
};
struct SweptCapsule {
  unsigned shapeData[2];
  Capsule capsule;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(const Capsule &capsule, const Point &direction);

struct SweptBox {
  unsigned shapeData[2];
  Point minimum, maximum, sweep;
};
Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_46(const SweptCapsule &swept, const SweptBox &box,
                    const Point &direction) {
  Point first = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(swept.capsule, direction);
  for (unsigned i = 0; i < 2; ++i) {
    const Point &edge = swept.edges[i];
    if (edge.dot(direction) > 0.0f)
      first += edge;
  }
  Point opposite(direction);
  opposite = -opposite;
  Point second(opposite.x > 0.0f ? box.maximum.x : box.minimum.x,
               opposite.y > 0.0f ? box.maximum.y : box.minimum.y,
               opposite.z > 0.0f ? box.maximum.z : box.minimum.z);
  if (box.sweep.dot(opposite) > 0.0f)
    second += box.sweep;
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_46

// @f4 0x140922aa0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_47 {
struct _140922aa0_Vec3 {
    float x, y, z;
};

struct _140922aa0_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    _140922aa0_Vec3 v1;
    _140922aa0_Vec3 v2;
};

struct _140922aa0_B {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _140922aa0_Vec3 v1;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_140922aa0_Vec3* out, void* obj, const _140922aa0_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(_140922aa0_Vec3* out, void* obj, const _140922aa0_Vec3* dir);
}

static __forceinline _140922aa0_Vec3 _140922aa0_SupA(void* inner, const _140922aa0_Vec3& v1, const _140922aa0_Vec3& v2, const _140922aa0_Vec3& dir) {
    _140922aa0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

static __forceinline _140922aa0_Vec3 _140922aa0_SupB(void* inner, const _140922aa0_Vec3& v, float dx, float dy, float dz) {
    _140922aa0_Vec3 d = { dx, dy, dz };
    _140922aa0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_140922aa0_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_47(_140922aa0_Vec3* out, _140922aa0_A* a, _140922aa0_B* b, const _140922aa0_Vec3* dir) {
    _140922aa0_Vec3 sA = _140922aa0_SupA(a->inner, a->v1, a->v2, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140922aa0_Vec3 sB = _140922aa0_SupB(b->inner, b->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_47

// @f4 0x140922c90
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_48 {
struct _140922c90_Vec3 {
    float x, y, z;
};

struct _140922c90_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    _140922c90_Vec3 v1;
    _140922c90_Vec3 v2;
};

struct _140922c90_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _140922c90_Vec3 v1;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_140922c90_Vec3* out, void* obj, const _140922c90_Vec3* dir);
}

static __forceinline _140922c90_Vec3 _140922c90_SupA(void* inner, const _140922c90_Vec3& v1, const _140922c90_Vec3& v2, const _140922c90_Vec3& dir) {
    _140922c90_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

static __forceinline _140922c90_Vec3 _140922c90_SupB(void* inner, const _140922c90_Vec3& v, float dx, float dy, float dz) {
    _140922c90_Vec3 d = { dx, dy, dz };
    _140922c90_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_140922c90_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_48(_140922c90_Vec3* out, _140922c90_A* a, _140922c90_B* b, const _140922c90_Vec3* dir) {
    _140922c90_Vec3 sA = _140922c90_SupA(a->inner, a->v1, a->v2, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140922c90_Vec3 sB = _140922c90_SupB(b->inner, b->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_48

// @f4 0x140922e80
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_49 {
struct _140922e80_Vec3 {
    float x, y, z;
};

struct _140922e80_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    _140922e80_Vec3 v1;
    _140922e80_Vec3 v2;
};

struct _140922e80_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _140922e80_Vec3 v1;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_140922e80_Vec3* out, void* obj, const _140922e80_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_140922e80_Vec3* out, void* obj, const _140922e80_Vec3* dir);
}

static __forceinline _140922e80_Vec3 _140922e80_SupA(void* inner, const _140922e80_Vec3& v1, const _140922e80_Vec3& v2, const _140922e80_Vec3& dir) {
    _140922e80_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

static __forceinline _140922e80_Vec3 _140922e80_SupB(void* inner, const _140922e80_Vec3& v, float dx, float dy, float dz) {
    _140922e80_Vec3 d = { dx, dy, dz };
    _140922e80_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_140922e80_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_49(_140922e80_Vec3* out, _140922e80_A* a, _140922e80_B* b, const _140922e80_Vec3* dir) {
    _140922e80_Vec3 sA = _140922e80_SupA(a->inner, a->v1, a->v2, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140922e80_Vec3 sB = _140922e80_SupB(b->inner, b->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_49

// @f4 0x140923070
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_50 {
struct _140923070_Vec3 {
    float x, y, z;
};

struct _140923070_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    _140923070_Vec3 v1;
    _140923070_Vec3 v2;
};

struct _140923070_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _140923070_Vec3 v1;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_140923070_Vec3* out, void* obj, const _140923070_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_140923070_Vec3* out, void* obj, const _140923070_Vec3* dir);
}

static __forceinline _140923070_Vec3 _140923070_SupA(void* inner, const _140923070_Vec3& v1, const _140923070_Vec3& v2, const _140923070_Vec3& dir) {
    _140923070_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

static __forceinline _140923070_Vec3 _140923070_SupB(void* inner, const _140923070_Vec3& v, float dx, float dy, float dz) {
    _140923070_Vec3 d = { dx, dy, dz };
    _140923070_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_140923070_Vec3* GetNestedSupportDiff(_140923070_Vec3* out, _140923070_A* a, _140923070_B* b, const _140923070_Vec3* dir) {
    _140923070_Vec3 sA = _140923070_SupA(a->inner, a->v1, a->v2, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140923070_Vec3 sB = _140923070_SupB(b->inner, b->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_50

// @f4 0x140923260
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_51 {
class __declspec(align(16)) NiMatrix3 {
public:
    float entry[3][4];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }
    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
    NiPoint3 operator*(float s) const {
        return NiPoint3(x * s, y * s, z * s);
    }
    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
    float Unitize() {
        float len = sqrtf(x * x + y * y + z * z);
        if (len > 1e-6f) {
            float inv = 1.0f / len;
            x *= inv;
            y *= inv;
            z *= inv;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
        return len;
    }
};

namespace CombatMathUtilities {

template <class Derived>
class ShapeT {
public:
    uint32_t typeTag;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    float fLength;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
};

NiPoint3 CalculateSupport(const Box& arBox, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Capsule& arCapsule, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Cone& arCone, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const HalfSpace& arHalfSpace, const NiPoint3& arDirection);

__forceinline NiPoint3 GetPointSupport(const Point& arPoint) {
    return arPoint.Position;
}

__forceinline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection) {
    NiPoint3 dir = arDirection;
    dir.Unitize();
    return arSphere.Center + dir * arSphere.fRadius;
}

__forceinline NiPoint3 CalculateSupport(const AABB& arAABB, const NiPoint3& arDirection) {
    return NiPoint3(
        (arDirection.x > 0.0f) ? arAABB.Max.x : arAABB.Min.x,
        (arDirection.y > 0.0f) ? arAABB.Max.y : arAABB.Min.y,
        (arDirection.z > 0.0f) ? arAABB.Max.z : arAABB.Min.z);
}

__forceinline NiPoint3 CalculateSupport(const SweptShape<Point>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = GetPointSupport(arSweptShape.mShape);
    if (arDirection.Dot(arSweptShape.Translation) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class T>
__forceinline NiPoint3 CalculateSupport(const SweptShape<T>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = CalculateSupport(arSweptShape.mShape, arDirection);
    if (arDirection.Dot(arSweptShape.Translation) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class S1, class S2>
NiPoint3 CalculateSupport(const S1& arShape1, const S2& arShape2, const NiPoint3& arDirection);

// src: PC_PDB_2019 0x140923260
template <>
NiPoint3 CalculateSupport<
    SweptShape<SweptShape<Capsule> >,
    SweptShape<Point>>(
    const SweptShape<SweptShape<Capsule> >& arShape1,
    const SweptShape<Point>& arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
    NiPoint3 support2 = CalculateSupport(arShape2, -arDirection);
    return support1 - support2;
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_51

// @f4 0x140923430
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_52 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint64_t headerData[1];
    uint32_t baseShape[9];
    Vec3 sweep1;
    Vec3 sweep2;
};
struct ShapeB {
    uint32_t headerData[1];
    AABB box;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s2) vs aabb(s0))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    if (a.sweep2.Dot(dir) > 0.0f) supA += a.sweep2;
    Vec3 negDir = -dir;
    Vec3 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_52

// @f4 0x1409235b0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_53 {
class NiPoint3 {
public:
  float x, y, z;

  NiPoint3() {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const NiPoint3 &v) const {
    return x * v.x + y * v.y + z * v.z;
  }
  NiPoint3 &operator+=(const NiPoint3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
};


namespace CombatMathUtilities {
template<class Derived>
class ShapeT {
    unsigned shapeType;
};

class Capsule : public ShapeT<Capsule> {
    NiPoint3 origin, axis;
    float lengthSquared, radius;
};

template<class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T shape;
    NiPoint3 sweep;
};

class Box;

template<class A, class B>
NiPoint3 CalculateSupport(const A&, const B&, const NiPoint3&);
}

extern NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(const CombatMathUtilities::Capsule& arCapsule, const NiPoint3& arDirection);

extern NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const CombatMathUtilities::Box& arBox, const NiPoint3& arDirection);

namespace CombatMathUtilities {
template<>
// src: PC_PDB_2019 0x1409235b0
NiPoint3 CalculateSupport(const SweptShape<SweptShape<Capsule> >& arShape1, const Box& arShape2, const NiPoint3& arDirection)
{
    NiPoint3 support1;
    {
        NiPoint3 point = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(arShape1.shape.shape, arDirection);
        if (arShape1.shape.sweep.dot(arDirection) > 0.0f)
            point += arShape1.shape.sweep;
        if (arShape1.sweep.dot(arDirection) > 0.0f)
            point += arShape1.sweep;
        support1 = point;
    }
    NiPoint3 support2 = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(arShape2, NiPoint3(-arDirection.x, -arDirection.y, -arDirection.z));
    return support1 - support2;
}
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_53

// @f4 0x140923730
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_54 {
struct _140923730_Vec3 {
    float x, y, z;
};

struct _140923730_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    _140923730_Vec3 v1;
    _140923730_Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_140923730_Vec3* out, void* obj, const _140923730_Vec3* dir);
}

static __forceinline _140923730_Vec3 _140923730_SupA(void* inner, const _140923730_Vec3& v1, const _140923730_Vec3& v2, const _140923730_Vec3& dir) {
    _140923730_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between two-extent translated shape A and shape B.
// src: reasoned name
_140923730_Vec3* SupportDiff(_140923730_Vec3* out, _140923730_A* a, void* b, const _140923730_Vec3* dir) {
    _140923730_Vec3 sA = _140923730_SupA(a->inner, a->v1, a->v2, *dir);
    _140923730_Vec3 sB;
    {
        _140923730_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_54

// @f4 0x1409238b0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_55 {
struct _1409238b0_Vec3 {
    float x, y, z;
};

struct _1409238b0_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    _1409238b0_Vec3 v1;
    _1409238b0_Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_1409238b0_Vec3* out, void* obj, const _1409238b0_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_1409238b0_Vec3* out, void* obj, const _1409238b0_Vec3* dir);
}

static __forceinline _1409238b0_Vec3 _1409238b0_SupA(void* inner, const _1409238b0_Vec3& v1, const _1409238b0_Vec3& v2, const _1409238b0_Vec3& dir) {
    _1409238b0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between two-extent translated shape A and shape B.
// src: reasoned name
_1409238b0_Vec3* SupportDiff(_1409238b0_Vec3* out, _1409238b0_A* a, void* b, const _1409238b0_Vec3* dir) {
    _1409238b0_Vec3 sA = _1409238b0_SupA(a->inner, a->v1, a->v2, *dir);
    _1409238b0_Vec3 sB;
    {
        _1409238b0_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_55

// @f4 0x140923a30
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_56 {
struct _140923a30_Vec3 {
    float x, y, z;
};

struct _140923a30_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    _140923a30_Vec3 v1;
    _140923a30_Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_140923a30_Vec3* out, void* obj, const _140923a30_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_140923a30_Vec3* out, void* obj, const _140923a30_Vec3* dir);
}

static __forceinline _140923a30_Vec3 _140923a30_SupA(void* inner, const _140923a30_Vec3& v1, const _140923a30_Vec3& v2, const _140923a30_Vec3& dir) {
    _140923a30_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between two-extent translated shape A and shape B.
// src: reasoned name
_140923a30_Vec3* SupportDiff(_140923a30_Vec3* out, _140923a30_A* a, void* b, const _140923a30_Vec3* dir) {
    _140923a30_Vec3 sA = _140923a30_SupA(a->inner, a->v1, a->v2, *dir);
    _140923a30_Vec3 sB;
    {
        _140923a30_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_56

// @f4 0x140923bb0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_57 {
class NiPoint3 {
public:
  float x, y, z;

  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  float dot(const NiPoint3 &v) const {
    return y * v.y + x * v.x + z * v.z;
  }
  NiPoint3 &operator+=(const NiPoint3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
};


namespace CombatMathUtilities {
template<class Derived>
class ShapeT {
    unsigned shapeType;
};

class Capsule : public ShapeT<Capsule> {
    NiPoint3 origin, axis;
    float lengthSquared, radius;
};

template<class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T shape;
    NiPoint3 sweep;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 point;
};

template<class A, class B>
NiPoint3 CalculateSupport(const A&, const B&, const NiPoint3&);
}

extern NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(const CombatMathUtilities::Capsule& arCapsule, const NiPoint3& arDirection);

namespace CombatMathUtilities {
template<>
// src: PC_PDB_2019 0x140923bb0
NiPoint3 CalculateSupport(const SweptShape<SweptShape<Capsule> >& arShape1, const Point& arShape2, const NiPoint3& arDirection)
{
    NiPoint3 support1 = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(arShape1.shape.shape, arDirection);
    if (arShape1.shape.sweep.dot(arDirection) > 0.0f)
        support1 += arShape1.shape.sweep;
    if (arShape1.sweep.dot(arDirection) > 0.0f)
        support1 += arShape1.sweep;
    return support1 - arShape2.point;
}
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_57

// @f4 0x140923cc0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_58 {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct ConeAxisSegment {
  Point origin;
  Point axis;
};

struct TruncatedCone {
  unsigned shapeType;
  ConeAxisSegment segment;
  float axisLength;
  float baseRadius, topRadius;
};

struct SweptCone {
  unsigned shapeData[2];
  TruncatedCone cone;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(const TruncatedCone &cone, const Point &direction);

Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_58(const SweptCone &swept, const SweptCone &other,
                    const Point &direction) {
  Point first;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(swept.cone, direction);
    if (swept.edges[0].dot(direction) > 0.0f)
      supportPoint += swept.edges[0];
    if (swept.edges[1].dot(direction) > 0.0f)
      supportPoint += swept.edges[1];
    first = supportPoint;
  }
  Point opposite(-direction.x, -direction.y, -direction.z);
  Point second;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(other.cone, Point(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const Point &edge = other.edges[i];
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_58

// @f4 0x140923f00
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_59 {
struct SupportVector {
  float x, y, z;

  SupportVector(float x, float y, float z) : x(x), y(y), z(z) {}
  float dot(const SupportVector &v) const {
    return x * v.x + y * v.y + z * v.z;
  }
  SupportVector operator-() const { return SupportVector(-x, -y, -z); }
  SupportVector &operator+=(const SupportVector &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  SupportVector operator-(const SupportVector &v) const {
    return SupportVector(x - v.x, y - v.y, z - v.z);
  }
};

struct ConeAxisSegment {
  SupportVector origin;
  SupportVector axis;
};

struct TruncatedCone {
  unsigned shapeType;
  ConeAxisSegment segment;
  float axisLength;
  float baseRadius, topRadius;
};

struct SweptCone {
  unsigned shapeData[2];
  TruncatedCone cone;
  SupportVector edges[2];
};

extern SupportVector CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(const TruncatedCone &cone,
                                   const SupportVector &direction);

struct SweptBounds {
  SupportVector normal, minimum, maximum, edge[2];
};

SupportVector CombatMathUtilities_CalculateSupport_CombatMathUtilities_59(const SweptCone &swept, const SweptBounds &bounds,
                            const SupportVector &direction) {
  SupportVector left = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(swept.cone, direction);
  if (swept.edges[0].dot(direction) > 0.0f)
    left += swept.edges[0];
  if (swept.edges[1].dot(direction) > 0.0f)
    left += swept.edges[1];

  const SupportVector opposite = -direction;
  SupportVector right(opposite.x > 0.0f ? bounds.maximum.x : bounds.minimum.x,
                      opposite.y > 0.0f ? bounds.maximum.y : bounds.minimum.y,
                      opposite.z > 0.0f ? bounds.maximum.z : bounds.minimum.z);

  for (unsigned i = 0; i < 2; ++i) {
    const SupportVector &edge = bounds.edge[i];
    const float projectedY = opposite.y * edge.y;
    if (opposite.x * edge.x + projectedY + opposite.z * edge.z > 0.0f)
      right += edge;
  }

  return left - right;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_59

// @f4 0x140924180
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_60 {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct ConeAxisSegment {
  Point origin;
  Point axis;
};

struct TruncatedCone {
  unsigned shapeType;
  ConeAxisSegment segment;
  float axisLength;
  float baseRadius, topRadius;
};

struct SweptCone {
  unsigned shapeData[2];
  TruncatedCone cone;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(const TruncatedCone &cone, const Point &direction);

struct BoxAxis {
  float x, y, z;
  float w;
  operator Point() const { return Point(x, y, z); }
};
struct __declspec(align(16)) OrientedBox {
  BoxAxis origin;
  BoxAxis axes[3];
  Point center;
  float extents[3];
};

struct SweptOrientedBox {
  BoxAxis bounds[2];
  OrientedBox box;
  struct __declspec(align(16)) Edge {
    Point value;
  };
  Edge edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const OrientedBox &box, const Point &direction);

// src: support routines for the two component shapes and their directed edges
Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_60(const SweptCone &swept,
                                       const SweptOrientedBox &other,
                                       const Point &direction) {
  Point first;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(swept.cone, direction);
    if (swept.edges[0].dot(direction) > 0.0f)
      supportPoint += swept.edges[0];
    if (swept.edges[1].dot(direction) > 0.0f)
      supportPoint += swept.edges[1];
    first = supportPoint;
  }
  Point opposite(-direction.x, -direction.y, -direction.z);
  Point second;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(other.box, Point(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const Point &edge = other.edges[i].value;
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_60

// @f4 0x1409243d0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_61 {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct ConeAxisSegment {
  Point origin;
  Point axis;
};

struct TruncatedCone {
  unsigned shapeType;
  ConeAxisSegment segment;
  float axisLength;
  float baseRadius, topRadius;
};

struct SweptCone {
  unsigned shapeData[2];
  TruncatedCone cone;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(const TruncatedCone &cone, const Point &direction);

struct Capsule {
  unsigned type;
  Point origin, axis;
  float axisLengthSquared, radius;
};
struct SweptCapsule {
  unsigned shapeData[2];
  Capsule capsule;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(const Capsule &capsule, const Point &direction);
// src: support calls for both shapes and projections onto the sweep edges
Point SweptConeCapsuleSupportDifference(const SweptCone &swept, const SweptCapsule &other,
         const Point &direction) {
  Point first;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(swept.cone, direction);
    if (swept.edges[0].dot(direction) > 0.0f)
      supportPoint += swept.edges[0];
    if (swept.edges[1].dot(direction) > 0.0f)
      supportPoint += swept.edges[1];
    first = supportPoint;
  }
  Point opposite(-direction.x, -direction.y, -direction.z);
  Point second;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(other.capsule, Point(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const Point &edge = other.edges[i];
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_61

// @f4 0x140924610
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_62 {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct ConeAxisSegment {
  Point origin;
  Point axis;
};

struct TruncatedCone {
  unsigned shapeType;
  ConeAxisSegment segment;
  float axisLength;
  float baseRadius, topRadius;
};

struct SweptCone {
  unsigned shapeData[2];
  TruncatedCone cone;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(const TruncatedCone &cone, const Point &direction);

struct Plane {
  unsigned shapeType;
  Point normal;
  float planeConstant;
  Point origin;
};

struct SweptPlane {
  unsigned shapeData[2];
  Plane plane;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(const Plane &plane, const Point &direction);
// src: support calls for both shapes and projections onto the sweep edges
Point SweptConePlaneSupportDifference(const SweptCone &swept, const SweptPlane &other,
         const Point &direction) {
  Point first;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(swept.cone, direction);
    if (swept.edges[0].dot(direction) > 0.0f)
      supportPoint += swept.edges[0];
    if (swept.edges[1].dot(direction) > 0.0f)
      supportPoint += swept.edges[1];
    first = supportPoint;
  }
  Point opposite(-direction.x, -direction.y, -direction.z);
  Point second;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(other.plane, Point(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const Point &edge = other.edges[i];
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_62

// @f4 0x140924850
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_63 {
struct Point {
  float x, y, z;
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point operator-() const {
    Point result(*this);
    result.x = -result.x;
    result.y = -result.y;
    result.z = -result.z;
    return result;
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Patch {
  Point normal, origin;
  Point edges[2];
};

struct TruncatedCone {
  unsigned type;
  Point origin, axis;
  float axisLength, baseRadius, topRadius;
};
struct SweptCone {
  unsigned shapeData[2];
  TruncatedCone cone;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(const TruncatedCone &cone, const Point &direction);

Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_63(const SweptCone &swept, const Patch &patch,
                    const Point &direction) {
  Point first = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(swept.cone, direction);
  if (swept.edges[0].dot(direction) > 0.0f)
    first += swept.edges[0];
  if (swept.edges[1].dot(direction) > 0.0f)
    first += swept.edges[1];
  Point opposite(-direction.x, -direction.y, -direction.z);
  Point second = patch.origin;
  for (unsigned i = 0; i < 2; ++i) {
    const Point &edge = patch.edges[i];
    const float projectedY = opposite.y * edge.y;
    if (opposite.x * edge.x + projectedY + edge.z * opposite.z > 0.0f)
      second += edge;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_63

// @f4 0x140924cd0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_65 {
struct Point {
  float x, y, z;
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &rhs) {
    z = rhs.z;
    y = rhs.y;
    x = rhs.x;
  }
  float dot(Point rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point operator-() const {
    Point result(*this);
    result.x = -result.x;
    result.y = -result.y;
    result.z = -result.z;
    return result;
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct ConeAxisSegment {
  Point origin;
  Point axis;
};

struct TruncatedCone {
  unsigned shapeType;
  ConeAxisSegment segment;
  float axisLength;
  float baseRadius, topRadius;
};

struct SweptCone {
  unsigned shapeData[2];
  TruncatedCone cone;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(const TruncatedCone &cone, const Point &direction);

struct SweptBox {
  unsigned shapeData[2];
  Point minimum, maximum, sweep;
};
Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_65(const SweptCone &swept, const SweptBox &box,
                    const Point &direction) {
  Point first = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(swept.cone, direction);
  for (unsigned i = 0; i < 2; ++i) {
    const Point &edge = swept.edges[i];
    if (edge.dot(direction) > 0.0f)
      first += edge;
  }
  Point opposite(direction);
  opposite = -opposite;
  Point second(opposite.x > 0.0f ? box.maximum.x : box.minimum.x,
               opposite.y > 0.0f ? box.maximum.y : box.minimum.y,
               opposite.z > 0.0f ? box.maximum.z : box.minimum.z);
  if (box.sweep.dot(opposite) > 0.0f)
    second += box.sweep;
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_65

// @f4 0x140924f00
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_66 {
struct _140924f00_Vec3 {
    float x, y, z;
};

struct _140924f00_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    _140924f00_Vec3 v1;
    _140924f00_Vec3 v2;
};

struct _140924f00_B {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _140924f00_Vec3 v1;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_140924f00_Vec3* out, void* obj, const _140924f00_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(_140924f00_Vec3* out, void* obj, const _140924f00_Vec3* dir);
}

static __forceinline _140924f00_Vec3 _140924f00_SupA(void* inner, const _140924f00_Vec3& v1, const _140924f00_Vec3& v2, const _140924f00_Vec3& dir) {
    _140924f00_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

static __forceinline _140924f00_Vec3 _140924f00_SupB(void* inner, const _140924f00_Vec3& v, float dx, float dy, float dz) {
    _140924f00_Vec3 d = { dx, dy, dz };
    _140924f00_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_140924f00_Vec3* GetNestedSupportDiff(_140924f00_Vec3* out, _140924f00_A* a, _140924f00_B* b, const _140924f00_Vec3* dir) {
    _140924f00_Vec3 sA = _140924f00_SupA(a->inner, a->v1, a->v2, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140924f00_Vec3 sB = _140924f00_SupB(b->inner, b->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_66

// @f4 0x1409250f0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_67 {
struct _1409250f0_Vec3 {
    float x, y, z;
};

struct _1409250f0_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    _1409250f0_Vec3 v1;
    _1409250f0_Vec3 v2;
};

struct _1409250f0_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _1409250f0_Vec3 v1;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_1409250f0_Vec3* out, void* obj, const _1409250f0_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_1409250f0_Vec3* out, void* obj, const _1409250f0_Vec3* dir);
}

static __forceinline _1409250f0_Vec3 _1409250f0_SupA(void* inner, const _1409250f0_Vec3& v1, const _1409250f0_Vec3& v2, const _1409250f0_Vec3& dir) {
    _1409250f0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

static __forceinline _1409250f0_Vec3 _1409250f0_SupB(void* inner, const _1409250f0_Vec3& v, float dx, float dy, float dz) {
    _1409250f0_Vec3 d = { dx, dy, dz };
    _1409250f0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_1409250f0_Vec3* GetNestedSupportDiff(_1409250f0_Vec3* out, _1409250f0_A* a, _1409250f0_B* b, const _1409250f0_Vec3* dir) {
    _1409250f0_Vec3 sA = _1409250f0_SupA(a->inner, a->v1, a->v2, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _1409250f0_Vec3 sB = _1409250f0_SupB(b->inner, b->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_67

// @f4 0x1409252e0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_68 {
struct _1409252e0_Vec3 {
    float x, y, z;
};

struct _1409252e0_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    _1409252e0_Vec3 v1;
    _1409252e0_Vec3 v2;
};

struct _1409252e0_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _1409252e0_Vec3 v1;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_1409252e0_Vec3* out, void* obj, const _1409252e0_Vec3* dir);
}

static __forceinline _1409252e0_Vec3 _1409252e0_SupA(void* inner, const _1409252e0_Vec3& v1, const _1409252e0_Vec3& v2, const _1409252e0_Vec3& dir) {
    _1409252e0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

static __forceinline _1409252e0_Vec3 _1409252e0_SupB(void* inner, const _1409252e0_Vec3& v, float dx, float dy, float dz) {
    _1409252e0_Vec3 d = { dx, dy, dz };
    _1409252e0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_1409252e0_Vec3* GetNestedSupportDiff(_1409252e0_Vec3* out, _1409252e0_A* a, _1409252e0_B* b, const _1409252e0_Vec3* dir) {
    _1409252e0_Vec3 sA = _1409252e0_SupA(a->inner, a->v1, a->v2, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _1409252e0_Vec3 sB = _1409252e0_SupB(b->inner, b->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_68

// @f4 0x1409254d0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_69 {
struct _1409254d0_Vec3 {
    float x, y, z;
};

struct _1409254d0_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    _1409254d0_Vec3 v1;
    _1409254d0_Vec3 v2;
};

struct _1409254d0_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _1409254d0_Vec3 v1;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_1409254d0_Vec3* out, void* obj, const _1409254d0_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_1409254d0_Vec3* out, void* obj, const _1409254d0_Vec3* dir);
}

static __forceinline _1409254d0_Vec3 _1409254d0_SupA(void* inner, const _1409254d0_Vec3& v1, const _1409254d0_Vec3& v2, const _1409254d0_Vec3& dir) {
    _1409254d0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

static __forceinline _1409254d0_Vec3 _1409254d0_SupB(void* inner, const _1409254d0_Vec3& v, float dx, float dy, float dz) {
    _1409254d0_Vec3 d = { dx, dy, dz };
    _1409254d0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_1409254d0_Vec3* GetNestedSupportDiff(_1409254d0_Vec3* out, _1409254d0_A* a, _1409254d0_B* b, const _1409254d0_Vec3* dir) {
    _1409254d0_Vec3 sA = _1409254d0_SupA(a->inner, a->v1, a->v2, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _1409254d0_Vec3 sB = _1409254d0_SupB(b->inner, b->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_69

// @f4 0x1409256c0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_70 {
class __declspec(align(16)) NiMatrix3 {
public:
    float entry[3][4];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }
    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
    NiPoint3 operator*(float s) const {
        return NiPoint3(x * s, y * s, z * s);
    }
    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
    float Unitize() {
        float len = sqrtf(x * x + y * y + z * z);
        if (len > 1e-6f) {
            float inv = 1.0f / len;
            x *= inv;
            y *= inv;
            z *= inv;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
        return len;
    }
};

namespace CombatMathUtilities {

template <class Derived>
class ShapeT {
public:
    uint32_t typeTag;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    float fLength;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
};

NiPoint3 CalculateSupport(const Box& arBox, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Capsule& arCapsule, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Cone& arCone, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const HalfSpace& arHalfSpace, const NiPoint3& arDirection);

__forceinline NiPoint3 GetPointSupport(const Point& arPoint) {
    return arPoint.Position;
}

__forceinline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection) {
    NiPoint3 dir = arDirection;
    dir.Unitize();
    return arSphere.Center + dir * arSphere.fRadius;
}

__forceinline NiPoint3 CalculateSupport(const AABB& arAABB, const NiPoint3& arDirection) {
    return NiPoint3(
        (arDirection.x > 0.0f) ? arAABB.Max.x : arAABB.Min.x,
        (arDirection.y > 0.0f) ? arAABB.Max.y : arAABB.Min.y,
        (arDirection.z > 0.0f) ? arAABB.Max.z : arAABB.Min.z);
}

__forceinline NiPoint3 CalculateSupport(const SweptShape<Point>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = GetPointSupport(arSweptShape.mShape);
    if (arDirection.Dot(arSweptShape.Translation) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class T>
__forceinline NiPoint3 CalculateSupport(const SweptShape<T>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = CalculateSupport(arSweptShape.mShape, arDirection);
    if (arDirection.Dot(arSweptShape.Translation) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class S1, class S2>
NiPoint3 CalculateSupport(const S1& arShape1, const S2& arShape2, const NiPoint3& arDirection);

// src: PC_PDB_2019 0x1409256c0
template <>
NiPoint3 CalculateSupport<
    SweptShape<SweptShape<Cone> >,
    SweptShape<Point>>(
    const SweptShape<SweptShape<Cone> >& arShape1,
    const SweptShape<Point>& arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
    NiPoint3 support2 = CalculateSupport(arShape2, -arDirection);
    return support1 - support2;
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_70

// @f4 0x140925890
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_71 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint64_t headerData[1];
    uint64_t baseShape[5];
    Vec3 sweep1;
    Vec3 sweep2;
};
struct ShapeB {
    uint32_t headerData[1];
    AABB box;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s2) vs aabb(s0))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    if (a.sweep2.Dot(dir) > 0.0f) supA += a.sweep2;
    Vec3 negDir = -dir;
    Vec3 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_71

// @f4 0x140925a10
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_72 {
class NiPoint3 {
public:
  float x, y, z;

  NiPoint3() {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const NiPoint3 &v) const {
    return x * v.x + y * v.y + z * v.z;
  }
  NiPoint3 &operator+=(const NiPoint3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
};


namespace CombatMathUtilities {
template<class Derived>
class ShapeT {
    unsigned shapeType;
};

class Cone : public ShapeT<Cone> {
    NiPoint3 origin, axis;
    float axisLength, baseRadius, topRadius;
};

template<class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T shape;
    NiPoint3 sweep;
};

class Box;

template<class A, class B>
NiPoint3 CalculateSupport(const A&, const B&, const NiPoint3&);
}

extern NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(const CombatMathUtilities::Cone& arCone, const NiPoint3& arDirection);

extern NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const CombatMathUtilities::Box& arBox, const NiPoint3& arDirection);

namespace CombatMathUtilities {
template<>
// src: PC_PDB_2019 0x140925a10
NiPoint3 CalculateSupport(const SweptShape<SweptShape<Cone> >& arShape1, const Box& arShape2, const NiPoint3& arDirection)
{
    NiPoint3 support1;
    {
        NiPoint3 point = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(arShape1.shape.shape, arDirection);
        if (arShape1.shape.sweep.dot(arDirection) > 0.0f)
            point += arShape1.shape.sweep;
        if (arShape1.sweep.dot(arDirection) > 0.0f)
            point += arShape1.sweep;
        support1 = point;
    }
    NiPoint3 support2 = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(arShape2, NiPoint3(-arDirection.x, -arDirection.y, -arDirection.z));
    return support1 - support2;
}
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_72

// @f4 0x140925b90
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_73 {
struct _140925b90_Vec3 {
    float x, y, z;
};

struct _140925b90_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    _140925b90_Vec3 v1;
    _140925b90_Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_140925b90_Vec3* out, void* obj, const _140925b90_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_140925b90_Vec3* out, void* obj, const _140925b90_Vec3* dir);
}

static __forceinline _140925b90_Vec3 _140925b90_SupA(void* inner, const _140925b90_Vec3& v1, const _140925b90_Vec3& v2, const _140925b90_Vec3& dir) {
    _140925b90_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between two-extent translated shape A and shape B.
// src: reasoned name
_140925b90_Vec3* SupportDiff(_140925b90_Vec3* out, _140925b90_A* a, void* b, const _140925b90_Vec3* dir) {
    _140925b90_Vec3 sA = _140925b90_SupA(a->inner, a->v1, a->v2, *dir);
    _140925b90_Vec3 sB;
    {
        _140925b90_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_73

// @f4 0x140925d10
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_74 {
struct _140925d10_Vec3 {
    float x, y, z;
};

struct _140925d10_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    _140925d10_Vec3 v1;
    _140925d10_Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_140925d10_Vec3* out, void* obj, const _140925d10_Vec3* dir);
}

static __forceinline _140925d10_Vec3 _140925d10_SupA(void* inner, const _140925d10_Vec3& v1, const _140925d10_Vec3& v2, const _140925d10_Vec3& dir) {
    _140925d10_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between two-extent translated shape A and shape B.
// src: reasoned name
_140925d10_Vec3* SupportDiff(_140925d10_Vec3* out, _140925d10_A* a, void* b, const _140925d10_Vec3* dir) {
    _140925d10_Vec3 sA = _140925d10_SupA(a->inner, a->v1, a->v2, *dir);
    _140925d10_Vec3 sB;
    {
        _140925d10_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_74

// @f4 0x140925e90
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_75 {
struct _140925e90_Vec3 {
    float x, y, z;
};

struct _140925e90_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    _140925e90_Vec3 v1;
    _140925e90_Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_140925e90_Vec3* out, void* obj, const _140925e90_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_140925e90_Vec3* out, void* obj, const _140925e90_Vec3* dir);
}

static __forceinline _140925e90_Vec3 _140925e90_SupA(void* inner, const _140925e90_Vec3& v1, const _140925e90_Vec3& v2, const _140925e90_Vec3& dir) {
    _140925e90_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between two-extent translated shape A and shape B.
// src: reasoned name
_140925e90_Vec3* SupportDiff(_140925e90_Vec3* out, _140925e90_A* a, void* b, const _140925e90_Vec3* dir) {
    _140925e90_Vec3 sA = _140925e90_SupA(a->inner, a->v1, a->v2, *dir);
    _140925e90_Vec3 sB;
    {
        _140925e90_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_75

// @f4 0x140926010
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_76 {
class NiPoint3 {
public:
  float x, y, z;

  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  float dot(const NiPoint3 &v) const {
    return y * v.y + x * v.x + z * v.z;
  }
  NiPoint3 &operator+=(const NiPoint3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
};


namespace CombatMathUtilities {
template<class Derived>
class ShapeT {
    unsigned shapeType;
};

class Cone : public ShapeT<Cone> {
    NiPoint3 origin, axis;
    float axisLength, baseRadius, topRadius;
};

template<class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T shape;
    NiPoint3 sweep;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 point;
};

template<class A, class B>
NiPoint3 CalculateSupport(const A&, const B&, const NiPoint3&);
}

extern NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(const CombatMathUtilities::Cone& arCone, const NiPoint3& arDirection);

namespace CombatMathUtilities {
template<>
// src: PC_PDB_2019 0x140926010
NiPoint3 CalculateSupport(const SweptShape<SweptShape<Cone> >& arShape1, const Point& arShape2, const NiPoint3& arDirection)
{
    NiPoint3 support1 = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(arShape1.shape.shape, arDirection);
    if (arShape1.shape.sweep.dot(arDirection) > 0.0f)
        support1 += arShape1.shape.sweep;
    if (arShape1.sweep.dot(arDirection) > 0.0f)
        support1 += arShape1.sweep;
    return support1 - arShape2.point;
}
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_76

// @f4 0x140926120
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_77 {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Plane {
  unsigned shapeType;
  Point normal;
  float planeConstant;
  Point origin;
};

struct SweptPlane {
  unsigned shapeData[2];
  Plane plane;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(const Plane &plane, const Point &direction);

Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_77(const SweptPlane &swept, const SweptPlane &other,
                    const Point &direction) {
  Point first;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(swept.plane, direction);
    if (swept.edges[0].dot(direction) > 0.0f)
      supportPoint += swept.edges[0];
    if (swept.edges[1].dot(direction) > 0.0f)
      supportPoint += swept.edges[1];
    first = supportPoint;
  }
  Point opposite(-direction.x, -direction.y, -direction.z);
  Point second;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(other.plane, Point(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const Point &edge = other.edges[i];
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_77

// @f4 0x140926360
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_78 {
struct SupportVector {
  float x, y, z;

  SupportVector(float x, float y, float z) : x(x), y(y), z(z) {}
  float dot(const SupportVector &v) const {
    return x * v.x + y * v.y + z * v.z;
  }
  SupportVector operator-() const { return SupportVector(-x, -y, -z); }
  SupportVector &operator+=(const SupportVector &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  SupportVector operator-(const SupportVector &v) const {
    return SupportVector(x - v.x, y - v.y, z - v.z);
  }
};

struct Plane {
  unsigned type;
  SupportVector normal;
  float planeConstant;
  SupportVector origin;
};
struct SweptPlane {
  unsigned shapeData[2];
  Plane plane;
  SupportVector edges[2];
};

extern SupportVector CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(const Plane &plane,
                                   const SupportVector &direction);

struct SweptBounds {
  SupportVector normal, minimum, maximum, edge[2];
};

SupportVector CombatMathUtilities_CalculateSupport_CombatMathUtilities_78(const SweptPlane &swept, const SweptBounds &bounds,
                            const SupportVector &direction) {
  SupportVector left = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(swept.plane, direction);
  if (swept.edges[0].dot(direction) > 0.0f)
    left += swept.edges[0];
  if (swept.edges[1].dot(direction) > 0.0f)
    left += swept.edges[1];

  const SupportVector opposite = -direction;
  SupportVector right(opposite.x > 0.0f ? bounds.maximum.x : bounds.minimum.x,
                      opposite.y > 0.0f ? bounds.maximum.y : bounds.minimum.y,
                      opposite.z > 0.0f ? bounds.maximum.z : bounds.minimum.z);

  for (unsigned i = 0; i < 2; ++i) {
    const SupportVector &edge = bounds.edge[i];
    const float projectedY = opposite.y * edge.y;
    if (opposite.x * edge.x + projectedY + opposite.z * edge.z > 0.0f)
      right += edge;
  }

  return left - right;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_78

// @f4 0x1409265e0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_79 {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Plane {
  unsigned shapeType;
  Point normal;
  float planeConstant;
  Point origin;
};

struct SweptPlane {
  unsigned shapeData[2];
  Plane plane;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(const Plane &plane, const Point &direction);

struct BoxAxis {
  float x, y, z;
  float w;
  operator Point() const { return Point(x, y, z); }
};
struct __declspec(align(16)) OrientedBox {
  BoxAxis origin;
  BoxAxis axes[3];
  Point center;
  float extents[3];
};

struct SweptOrientedBox {
  BoxAxis bounds[2];
  OrientedBox box;
  struct __declspec(align(16)) Edge {
    Point value;
  };
  Edge edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const OrientedBox &box, const Point &direction);

// src: support routines for the two component shapes and their directed edges
Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_79(const SweptPlane &swept,
                                       const SweptOrientedBox &other,
                                       const Point &direction) {
  Point first;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(swept.plane, direction);
    if (swept.edges[0].dot(direction) > 0.0f)
      supportPoint += swept.edges[0];
    if (swept.edges[1].dot(direction) > 0.0f)
      supportPoint += swept.edges[1];
    first = supportPoint;
  }
  Point opposite(-direction.x, -direction.y, -direction.z);
  Point second;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(other.box, Point(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const Point &edge = other.edges[i].value;
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_79

// @f4 0x140926830
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_80 {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Plane {
  unsigned shapeType;
  Point normal;
  float planeConstant;
  Point origin;
};

struct SweptPlane {
  unsigned shapeData[2];
  Plane plane;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(const Plane &plane, const Point &direction);

struct Capsule {
  unsigned type;
  Point origin, axis;
  float axisLengthSquared, radius;
};
struct SweptCapsule {
  unsigned shapeData[2];
  Capsule capsule;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(const Capsule &capsule, const Point &direction);
// src: support calls for both shapes and projections onto the sweep edges
Point SweptPlaneCapsuleSupportDifference(const SweptPlane &swept, const SweptCapsule &other,
         const Point &direction) {
  Point first;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(swept.plane, direction);
    if (swept.edges[0].dot(direction) > 0.0f)
      supportPoint += swept.edges[0];
    if (swept.edges[1].dot(direction) > 0.0f)
      supportPoint += swept.edges[1];
    first = supportPoint;
  }
  Point opposite(-direction.x, -direction.y, -direction.z);
  Point second;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(other.capsule, Point(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const Point &edge = other.edges[i];
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_80

// @f4 0x140926a70
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_81 {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Plane {
  unsigned shapeType;
  Point normal;
  float planeConstant;
  Point origin;
};

struct SweptPlane {
  unsigned shapeData[2];
  Plane plane;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(const Plane &plane, const Point &direction);

struct ConeAxisSegment {
  Point origin;
  Point axis;
};

struct TruncatedCone {
  unsigned shapeType;
  ConeAxisSegment segment;
  float axisLength;
  float baseRadius, topRadius;
};

struct SweptCone {
  unsigned shapeData[2];
  TruncatedCone cone;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(const TruncatedCone &cone, const Point &direction);
// src: support calls for both shapes and projections onto the sweep edges
Point SweptPlaneConeSupportDifference(const SweptPlane &swept, const SweptCone &other,
         const Point &direction) {
  Point first;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(swept.plane, direction);
    if (swept.edges[0].dot(direction) > 0.0f)
      supportPoint += swept.edges[0];
    if (swept.edges[1].dot(direction) > 0.0f)
      supportPoint += swept.edges[1];
    first = supportPoint;
  }
  Point opposite(-direction.x, -direction.y, -direction.z);
  Point second;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(other.cone, Point(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const Point &edge = other.edges[i];
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_81

// @f4 0x140926cb0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_82 {
struct Point {
  float x, y, z;
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point operator-() const {
    Point result(*this);
    result.x = -result.x;
    result.y = -result.y;
    result.z = -result.z;
    return result;
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Patch {
  Point normal, origin;
  Point edges[2];
};

struct Plane {
  unsigned type;
  Point normal;
  float planeConstant;
  Point origin;
};
struct SweptPlane {
  unsigned shapeData[2];
  Plane plane;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(const Plane &plane, const Point &direction);

Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_82(const SweptPlane &swept, const Patch &patch,
                    const Point &direction) {
  Point first = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(swept.plane, direction);
  if (swept.edges[0].dot(direction) > 0.0f)
    first += swept.edges[0];
  if (swept.edges[1].dot(direction) > 0.0f)
    first += swept.edges[1];
  Point opposite(-direction.x, -direction.y, -direction.z);
  Point second = patch.origin;
  for (unsigned i = 0; i < 2; ++i) {
    const Point &edge = patch.edges[i];
    const float projectedY = opposite.y * edge.y;
    if (opposite.x * edge.x + projectedY + edge.z * opposite.z > 0.0f)
      second += edge;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_82

// @f4 0x140927130
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_84 {
struct Point {
  float x, y, z;
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &rhs) {
    z = rhs.z;
    y = rhs.y;
    x = rhs.x;
  }
  float dot(Point rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point operator-() const {
    Point result(*this);
    result.x = -result.x;
    result.y = -result.y;
    result.z = -result.z;
    return result;
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Plane {
  unsigned shapeType;
  Point normal;
  float planeConstant;
  Point origin;
};

struct SweptPlane {
  unsigned shapeData[2];
  Plane plane;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(const Plane &plane, const Point &direction);

struct SweptBox {
  unsigned shapeData[2];
  Point minimum, maximum, sweep;
};
Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_84(const SweptPlane &swept, const SweptBox &box,
                    const Point &direction) {
  Point first = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(swept.plane, direction);
  for (unsigned i = 0; i < 2; ++i) {
    const Point &edge = swept.edges[i];
    if (edge.dot(direction) > 0.0f)
      first += edge;
  }
  Point opposite(direction);
  opposite = -opposite;
  Point second(opposite.x > 0.0f ? box.maximum.x : box.minimum.x,
               opposite.y > 0.0f ? box.maximum.y : box.minimum.y,
               opposite.z > 0.0f ? box.maximum.z : box.minimum.z);
  if (box.sweep.dot(opposite) > 0.0f)
    second += box.sweep;
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_84

// @f4 0x140927360
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_85 {
struct _140927360_Vec3 {
    float x, y, z;
};

struct _140927360_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    _140927360_Vec3 v1;
    _140927360_Vec3 v2;
};

struct _140927360_B {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _140927360_Vec3 v1;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_140927360_Vec3* out, void* obj, const _140927360_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(_140927360_Vec3* out, void* obj, const _140927360_Vec3* dir);
}

static __forceinline _140927360_Vec3 _140927360_SupA(void* inner, const _140927360_Vec3& v1, const _140927360_Vec3& v2, const _140927360_Vec3& dir) {
    _140927360_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

static __forceinline _140927360_Vec3 _140927360_SupB(void* inner, const _140927360_Vec3& v, float dx, float dy, float dz) {
    _140927360_Vec3 d = { dx, dy, dz };
    _140927360_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_140927360_Vec3* GetNestedSupportDiff(_140927360_Vec3* out, _140927360_A* a, _140927360_B* b, const _140927360_Vec3* dir) {
    _140927360_Vec3 sA = _140927360_SupA(a->inner, a->v1, a->v2, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140927360_Vec3 sB = _140927360_SupB(b->inner, b->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_85

// @f4 0x140927550
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_86 {
struct _140927550_Vec3 {
    float x, y, z;
};

struct _140927550_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    _140927550_Vec3 v1;
    _140927550_Vec3 v2;
};

struct _140927550_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _140927550_Vec3 v1;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_140927550_Vec3* out, void* obj, const _140927550_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_140927550_Vec3* out, void* obj, const _140927550_Vec3* dir);
}

static __forceinline _140927550_Vec3 _140927550_SupA(void* inner, const _140927550_Vec3& v1, const _140927550_Vec3& v2, const _140927550_Vec3& dir) {
    _140927550_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

static __forceinline _140927550_Vec3 _140927550_SupB(void* inner, const _140927550_Vec3& v, float dx, float dy, float dz) {
    _140927550_Vec3 d = { dx, dy, dz };
    _140927550_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_140927550_Vec3* GetNestedSupportDiff(_140927550_Vec3* out, _140927550_A* a, _140927550_B* b, const _140927550_Vec3* dir) {
    _140927550_Vec3 sA = _140927550_SupA(a->inner, a->v1, a->v2, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140927550_Vec3 sB = _140927550_SupB(b->inner, b->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_86

// @f4 0x140927740
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_87 {
struct _140927740_Vec3 {
    float x, y, z;
};

struct _140927740_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    _140927740_Vec3 v1;
    _140927740_Vec3 v2;
};

struct _140927740_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _140927740_Vec3 v1;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_140927740_Vec3* out, void* obj, const _140927740_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_140927740_Vec3* out, void* obj, const _140927740_Vec3* dir);
}

static __forceinline _140927740_Vec3 _140927740_SupA(void* inner, const _140927740_Vec3& v1, const _140927740_Vec3& v2, const _140927740_Vec3& dir) {
    _140927740_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

static __forceinline _140927740_Vec3 _140927740_SupB(void* inner, const _140927740_Vec3& v, float dx, float dy, float dz) {
    _140927740_Vec3 d = { dx, dy, dz };
    _140927740_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_140927740_Vec3* GetNestedSupportDiff(_140927740_Vec3* out, _140927740_A* a, _140927740_B* b, const _140927740_Vec3* dir) {
    _140927740_Vec3 sA = _140927740_SupA(a->inner, a->v1, a->v2, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140927740_Vec3 sB = _140927740_SupB(b->inner, b->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_87

// @f4 0x140927930
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_88 {
struct _140927930_Vec3 {
    float x, y, z;
};

struct _140927930_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    _140927930_Vec3 v1;
    _140927930_Vec3 v2;
};

struct _140927930_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _140927930_Vec3 v1;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_140927930_Vec3* out, void* obj, const _140927930_Vec3* dir);
}

static __forceinline _140927930_Vec3 _140927930_SupA(void* inner, const _140927930_Vec3& v1, const _140927930_Vec3& v2, const _140927930_Vec3& dir) {
    _140927930_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

static __forceinline _140927930_Vec3 _140927930_SupB(void* inner, const _140927930_Vec3& v, float dx, float dy, float dz) {
    _140927930_Vec3 d = { dx, dy, dz };
    _140927930_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_140927930_Vec3* GetNestedSupportDiff(_140927930_Vec3* out, _140927930_A* a, _140927930_B* b, const _140927930_Vec3* dir) {
    _140927930_Vec3 sA = _140927930_SupA(a->inner, a->v1, a->v2, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140927930_Vec3 sB = _140927930_SupB(b->inner, b->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_88

// @f4 0x140927b20
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_89 {
class __declspec(align(16)) NiMatrix3 {
public:
    float entry[3][4];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }
    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
    NiPoint3 operator*(float s) const {
        return NiPoint3(x * s, y * s, z * s);
    }
    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
    float Unitize() {
        float len = sqrtf(x * x + y * y + z * z);
        if (len > 1e-6f) {
            float inv = 1.0f / len;
            x *= inv;
            y *= inv;
            z *= inv;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
        return len;
    }
};

namespace CombatMathUtilities {

template <class Derived>
class ShapeT {
public:
    uint32_t typeTag;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    float fLength;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
};

NiPoint3 CalculateSupport(const Box& arBox, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Capsule& arCapsule, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Cone& arCone, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const HalfSpace& arHalfSpace, const NiPoint3& arDirection);

__forceinline NiPoint3 GetPointSupport(const Point& arPoint) {
    return arPoint.Position;
}

__forceinline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection) {
    NiPoint3 dir = arDirection;
    dir.Unitize();
    return arSphere.Center + dir * arSphere.fRadius;
}

__forceinline NiPoint3 CalculateSupport(const AABB& arAABB, const NiPoint3& arDirection) {
    return NiPoint3(
        (arDirection.x > 0.0f) ? arAABB.Max.x : arAABB.Min.x,
        (arDirection.y > 0.0f) ? arAABB.Max.y : arAABB.Min.y,
        (arDirection.z > 0.0f) ? arAABB.Max.z : arAABB.Min.z);
}

__forceinline NiPoint3 CalculateSupport(const SweptShape<Point>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = GetPointSupport(arSweptShape.mShape);
    if (arDirection.Dot(arSweptShape.Translation) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class T>
__forceinline NiPoint3 CalculateSupport(const SweptShape<T>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = CalculateSupport(arSweptShape.mShape, arDirection);
    if (arDirection.Dot(arSweptShape.Translation) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class S1, class S2>
NiPoint3 CalculateSupport(const S1& arShape1, const S2& arShape2, const NiPoint3& arDirection);

// src: PC_PDB_2019 0x140927b20
template <>
NiPoint3 CalculateSupport<
    SweptShape<SweptShape<HalfSpace> >,
    SweptShape<Point>>(
    const SweptShape<SweptShape<HalfSpace> >& arShape1,
    const SweptShape<Point>& arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
    NiPoint3 support2 = CalculateSupport(arShape2, -arDirection);
    return support1 - support2;
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_89

// @f4 0x140927cf0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_90 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint64_t headerData[1];
    uint64_t baseShape[4];
    Vec3 sweep1;
    Vec3 sweep2;
};
struct ShapeB {
    uint32_t headerData[1];
    AABB box;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s2) vs aabb(s0))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    if (a.sweep2.Dot(dir) > 0.0f) supA += a.sweep2;
    Vec3 negDir = -dir;
    Vec3 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_90

// @f4 0x140927e70
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_91 {
class NiPoint3 {
public:
  float x, y, z;

  NiPoint3() {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const NiPoint3 &v) const {
    return x * v.x + y * v.y + z * v.z;
  }
  NiPoint3 &operator+=(const NiPoint3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
};


namespace CombatMathUtilities {
template<class Derived>
class ShapeT {
    unsigned shapeType;
};

class HalfSpace : public ShapeT<HalfSpace> {
    NiPoint3 normal;
    float planeConstant;
    NiPoint3 Point;
};

template<class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T shape;
    NiPoint3 sweep;
};

class Box;

template<class A, class B>
NiPoint3 CalculateSupport(const A&, const B&, const NiPoint3&);
}

extern NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(const CombatMathUtilities::HalfSpace& arHalfSpace, const NiPoint3& arDirection);

extern NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const CombatMathUtilities::Box& arBox, const NiPoint3& arDirection);

namespace CombatMathUtilities {
template<>
// src: PC_PDB_2019 0x140927e70
NiPoint3 CalculateSupport(const SweptShape<SweptShape<HalfSpace> >& arShape1, const Box& arShape2, const NiPoint3& arDirection)
{
    NiPoint3 support1;
    {
        NiPoint3 point = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(arShape1.shape.shape, arDirection);
        if (arShape1.shape.sweep.dot(arDirection) > 0.0f)
            point += arShape1.shape.sweep;
        if (arShape1.sweep.dot(arDirection) > 0.0f)
            point += arShape1.sweep;
        support1 = point;
    }
    NiPoint3 support2 = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(arShape2, NiPoint3(-arDirection.x, -arDirection.y, -arDirection.z));
    return support1 - support2;
}
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_91

// @f4 0x140927ff0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_92 {
struct _140927ff0_Vec3 {
    float x, y, z;
};

struct _140927ff0_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    _140927ff0_Vec3 v1;
    _140927ff0_Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_140927ff0_Vec3* out, void* obj, const _140927ff0_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_140927ff0_Vec3* out, void* obj, const _140927ff0_Vec3* dir);
}

static __forceinline _140927ff0_Vec3 _140927ff0_SupA(void* inner, const _140927ff0_Vec3& v1, const _140927ff0_Vec3& v2, const _140927ff0_Vec3& dir) {
    _140927ff0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between two-extent translated shape A and shape B.
// src: reasoned name
_140927ff0_Vec3* SupportDiff(_140927ff0_Vec3* out, _140927ff0_A* a, void* b, const _140927ff0_Vec3* dir) {
    _140927ff0_Vec3 sA = _140927ff0_SupA(a->inner, a->v1, a->v2, *dir);
    _140927ff0_Vec3 sB;
    {
        _140927ff0_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_92

// @f4 0x140928170
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_93 {
struct _140928170_Vec3 {
    float x, y, z;
};

struct _140928170_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    _140928170_Vec3 v1;
    _140928170_Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_140928170_Vec3* out, void* obj, const _140928170_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_140928170_Vec3* out, void* obj, const _140928170_Vec3* dir);
}

static __forceinline _140928170_Vec3 _140928170_SupA(void* inner, const _140928170_Vec3& v1, const _140928170_Vec3& v2, const _140928170_Vec3& dir) {
    _140928170_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between two-extent translated shape A and shape B.
// src: reasoned name
_140928170_Vec3* SupportDiff(_140928170_Vec3* out, _140928170_A* a, void* b, const _140928170_Vec3* dir) {
    _140928170_Vec3 sA = _140928170_SupA(a->inner, a->v1, a->v2, *dir);
    _140928170_Vec3 sB;
    {
        _140928170_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_93

// @f4 0x1409282f0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_94 {
struct _1409282f0_Vec3 {
    float x, y, z;
};

struct _1409282f0_A {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    _1409282f0_Vec3 v1;
    _1409282f0_Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_1409282f0_Vec3* out, void* obj, const _1409282f0_Vec3* dir);
}

static __forceinline _1409282f0_Vec3 _1409282f0_SupA(void* inner, const _1409282f0_Vec3& v1, const _1409282f0_Vec3& v2, const _1409282f0_Vec3& dir) {
    _1409282f0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between two-extent translated shape A and shape B.
// src: reasoned name
_1409282f0_Vec3* SupportDiff(_1409282f0_Vec3* out, _1409282f0_A* a, void* b, const _1409282f0_Vec3* dir) {
    _1409282f0_Vec3 sA = _1409282f0_SupA(a->inner, a->v1, a->v2, *dir);
    _1409282f0_Vec3 sB;
    {
        _1409282f0_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_94

// @f4 0x140928470
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_95 {
struct Vector3
{
    float x;
    float y;
    float z;

    float Dot(const Vector3& other) const
    {
        return x * other.x + y * other.y + z * other.z;
    }

    void Add(const Vector3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
    }
};

struct BaseShape
{
    float margin;
    Vector3 center;
    Vector3 axis;
    float extent;
};

struct OffsetShape
{
    void* dispatch;
    BaseShape base;
    Vector3 firstOffset;
    Vector3 secondOffset;
};

struct Sphere
{
    float radius;
    Vector3 center;
};

Vector3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(Vector3* result, const BaseShape* shape, const Vector3& direction);

Vector3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_95(Vector3* result, const OffsetShape* shape,
                       const Sphere* other, const Vector3& direction)
{
    Vector3 point;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&point, &shape->base, direction);
    if (shape->firstOffset.Dot(direction) > 0.0f)
        point.Add(shape->firstOffset);
    if (shape->secondOffset.Dot(direction) > 0.0f)
        point.Add(shape->secondOffset);

    point.x -= other->center.x;
    point.y -= other->center.y;
    point.z -= other->center.z;
    result->x = point.x;
    result->y = point.y;
    result->z = point.z;
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_95

// @f4 0x140928580
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_96 {
class NiMatrix3 {
public:
    float entry[3][4];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }
    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
    NiPoint3 operator*(float s) const {
        return NiPoint3(x * s, y * s, z * s);
    }
    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
    float Unitize() {
        float len = sqrtf(x * x + y * y + z * z);
        if (len > 1e-6f) {
            float inv = 1.0f / len;
            x *= inv;
            y *= inv;
            z *= inv;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
        return len;
    }
};

namespace CombatMathUtilities {

template <class Derived>
class ShapeT {
public:
    uint32_t typeTag;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    NiPoint3 Axis;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
    float fRadius;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
    float fRadius;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
};

NiPoint3 CalculateSupport(const Box& arBox, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Capsule& arCapsule, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Cone& arCone, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const HalfSpace& arHalfSpace, const NiPoint3& arDirection);

__forceinline NiPoint3 CalculateSupport(const SweptShape<Point>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = arSweptShape.mShape.Position;
    if (arSweptShape.Translation.Dot(arDirection) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

__forceinline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection) {
    NiPoint3 dir = arDirection;
    dir.Unitize();
    return arSphere.Center + dir * arSphere.fRadius;
}

__forceinline NiPoint3 CalculateSupport(const AABB& arAABB, const NiPoint3& arDirection) {
    return NiPoint3(
        (arDirection.x > 0.0f) ? arAABB.Max.x : arAABB.Min.x,
        (arDirection.y > 0.0f) ? arAABB.Max.y : arAABB.Min.y,
        (arDirection.z > 0.0f) ? arAABB.Max.z : arAABB.Min.z);
}

template <class T>
__forceinline NiPoint3 CalculateSupport(const SweptShape<T>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = CalculateSupport(arSweptShape.mShape, arDirection);
    if (arSweptShape.Translation.Dot(arDirection) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class S1, class S2>
NiPoint3 CalculateSupport(const S1& arShape1, const S2& arShape2, const NiPoint3& arDirection);

// src: PC_PDB_2019 0x140928580
template <>
NiPoint3 CalculateSupport<
    SweptShape<SweptShape<Point> >,
    SweptShape<SweptShape<Point> >>(
    const SweptShape<SweptShape<Point> >& arShape1,
    const SweptShape<SweptShape<Point> >& arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
    NiPoint3 support2 = CalculateSupport(arShape2, -arDirection);
    return support1 - support2;
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_96

// @f4 0x140928750
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_97 {
struct SupportVector {
    float x, y, z;

    SupportVector(float x, float y, float z) : x(x), y(y), z(z) {}
    float dot(const SupportVector& v) const { return x * v.x + y * v.y + z * v.z; }
    SupportVector operator-() const {
        return SupportVector(-x, -y, -z);
    }
    SupportVector& operator+=(const SupportVector& v) {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }
    SupportVector operator-(const SupportVector& v) const {
        return SupportVector(x - v.x, y - v.y, z - v.z);
    }
};

struct SupportFace {
    SupportVector normal, origin, edge[2];
};

struct SweptBounds {
    SupportVector normal, minimum, maximum, edge[2];
};

SupportVector CombatMathUtilities_CalculateSupport_CombatMathUtilities_97(const SupportFace& face, const SweptBounds& bounds, const SupportVector& direction)
{
    SupportVector left = face.origin;
    if (face.edge[0].dot(direction) > 0.0f)
        left += face.edge[0];
    if (face.edge[1].dot(direction) > 0.0f)
        left += face.edge[1];

    const SupportVector opposite = -direction;
    SupportVector right(opposite.x > 0.0f ? bounds.maximum.x : bounds.minimum.x,
                        opposite.y > 0.0f ? bounds.maximum.y : bounds.minimum.y,
                        opposite.z > 0.0f ? bounds.maximum.z : bounds.minimum.z);

    for (unsigned i = 0; i < 2; ++i) {
        const SupportVector& edge = bounds.edge[i];
        const float projectedY = opposite.y * edge.y;
        if (opposite.x * edge.x + projectedY + opposite.z * edge.z > 0.0f)
            right += edge;
    }

    return left - right;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_97

// @f4 0x140928990
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_98 {
struct Point {
  float x, y, z;
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point operator-() const {
    Point result(*this);
    result.x = -result.x;
    result.y = -result.y;
    result.z = -result.z;
    return result;
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }

};

struct Patch {
  Point normal, origin;
  Point edges[2];
};

struct BoxAxis {
  float x, y, z;
  float w;
  operator Point() const { return Point(x, y, z); }
};
struct __declspec(align(16)) OrientedBox {
  BoxAxis origin;
  BoxAxis axes[3];
  Point center;
  float extents[3];
};

struct SweptOrientedBox {
  BoxAxis bounds[2];
  OrientedBox box;
  struct __declspec(align(16)) Edge {
    Point value;
  };
  Edge edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const OrientedBox &box, const Point &direction);

Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_98(const Patch &patch, const SweptOrientedBox &swept,
                    const Point &direction) {
  Point first = patch.origin;
  if (patch.edges[0].dot(direction) > 0.0f)
    first += patch.edges[0];
  if (patch.edges[1].dot(direction) > 0.0f)
    first += patch.edges[1];
  const Point opposite = -direction;
  Point second = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(swept.box, Point(opposite));
  for (unsigned i = 0; i < 2; ++i) {
    const Point &edge = swept.edges[i].value;
    const float projectedY = opposite.y * edge.y;
    if (opposite.x * edge.x + projectedY + edge.z * opposite.z > 0.0f)
      second += edge;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_98

// @f4 0x140928bc0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_99 {
struct Point {
  float x, y, z;
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point operator-() const {
    Point result(*this);
    result.x = -result.x;
    result.y = -result.y;
    result.z = -result.z;
    return result;
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Patch {
  Point normal, origin;
  Point edges[2];
};

struct Capsule {
  unsigned type;
  Point origin, axis;
  float axisLengthSquared, radius;
};
struct SweptCapsule {
  unsigned shapeData[2];
  Capsule capsule;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(const Capsule &capsule, const Point &direction);

Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_99(const Patch &patch, const SweptCapsule &swept,
                    const Point &direction) {
  Point first = patch.origin;
  if (patch.edges[0].dot(direction) > 0.0f)
    first += patch.edges[0];
  if (patch.edges[1].dot(direction) > 0.0f)
    first += patch.edges[1];
  const Point opposite = -direction;
  Point second = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(swept.capsule, Point(opposite));
  for (unsigned i = 0; i < 2; ++i) {
    const Point &edge = swept.edges[i];
    const float projectedY = opposite.y * edge.y;
    if (opposite.x * edge.x + projectedY + edge.z * opposite.z > 0.0f)
      second += edge;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_99

// @f4 0x140928dd0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_100 {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xVal, float yVal, float zVal) : x(xVal), y(yVal), z(zVal) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }

    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    float Dot(const NiPoint3& rhs) const {
        float result = x * rhs.x + y * rhs.y + z * rhs.z;
        return result;
    }
};

struct ExtrudedPointShape {
    uint32_t headerWords[3];
    NiPoint3 origin;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

struct TaperedCylinderShape {
    uint32_t flags;
    NiPoint3 baseCenter;
    NiPoint3 axis;
    float height;
    float baseRadius;
    float topRadius;
};

struct ExtrudedCylinderShape {
    uint64_t headerWord00;
    TaperedCylinderShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(
    NiPoint3* outSupport,
    const TaperedCylinderShape* shape,
    NiPoint3 direction);

NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_100(
    const ExtrudedPointShape* shapeA,
    const ExtrudedCylinderShape* shapeB,
    const NiPoint3& direction) {
    NiPoint3 supportA = shapeA->origin;
    if (shapeA->sweepAxis1.Dot(direction) > 0.0f) {
        supportA += shapeA->sweepAxis1;
    }
    if (shapeA->sweepAxis2.Dot(direction) > 0.0f) {
        supportA += shapeA->sweepAxis2;
    }

    NiPoint3 negDir = -direction;
    NiPoint3 supportB;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&supportB, &shapeB->baseShape, negDir);
    if (shapeB->sweepAxis1.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis1;
    }
    if (shapeB->sweepAxis2.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis2;
    }

    return supportA - supportB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_100

// @f4 0x140928fe0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_101 {
class __declspec(align(16)) NiMatrix3 {
public:
    float entry[3][4];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }
    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
    NiPoint3 operator*(float s) const {
        return NiPoint3(x * s, y * s, z * s);
    }
    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
    float Unitize() {
        float len = sqrtf(x * x + y * y + z * z);
        if (len > 1e-6f) {
            float inv = 1.0f / len;
            x *= inv;
            y *= inv;
            z *= inv;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
        return len;
    }
};

namespace CombatMathUtilities {

template <class Derived>
class ShapeT {
public:
    uint32_t typeTag;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    float fLength;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
};

NiPoint3 CalculateSupport(const Box& arBox, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Capsule& arCapsule, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Cone& arCone, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const HalfSpace& arHalfSpace, const NiPoint3& arDirection);

__forceinline NiPoint3 GetPointSupport(const Point& arPoint) {
    return arPoint.Position;
}

__forceinline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection) {
    NiPoint3 dir = arDirection;
    dir.Unitize();
    return arSphere.Center + dir * arSphere.fRadius;
}

__forceinline NiPoint3 CalculateSupport(const AABB& arAABB, const NiPoint3& arDirection) {
    return NiPoint3(
        (arDirection.x > 0.0f) ? arAABB.Max.x : arAABB.Min.x,
        (arDirection.y > 0.0f) ? arAABB.Max.y : arAABB.Min.y,
        (arDirection.z > 0.0f) ? arAABB.Max.z : arAABB.Min.z);
}

__forceinline NiPoint3 CalculateSupport(const SweptShape<Point>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = GetPointSupport(arSweptShape.mShape);
    if (arDirection.Dot(arSweptShape.Translation) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

__forceinline NiPoint3 CalculateSupport(const SweptShape<HalfSpace>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = CalculateSupport(arSweptShape.mShape, NiPoint3(arDirection));
    if (arDirection.Dot(arSweptShape.Translation) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class T>
__forceinline NiPoint3 CalculateSupport(const SweptShape<T>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = CalculateSupport(arSweptShape.mShape, arDirection);
    if (arDirection.Dot(arSweptShape.Translation) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class S1, class S2>
NiPoint3 CalculateSupport(const S1& arShape1, const S2& arShape2, const NiPoint3& arDirection);

// src: PC_PDB_2019 0x140928fe0
template <>
NiPoint3 CalculateSupport<
    SweptShape<SweptShape<Point> >,
    SweptShape<SweptShape<HalfSpace> >>(
    const SweptShape<SweptShape<Point> >& arShape1,
    const SweptShape<SweptShape<HalfSpace> >& arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
    NiPoint3 support2 = CalculateSupport(arShape2, -arDirection);
    return support1 - support2;
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_101

// @f4 0x140929430
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_103 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

struct ShapeA {
    uint32_t headerData[3];
    Vec3 pt;
    Vec3 sweep1;
    Vec3 sweep2;
};
struct ShapeB {
    uint64_t headerData[1];
    AABB box;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for point(s2) vs aabb(s1))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = a.pt;
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    if (a.sweep2.Dot(dir) > 0.0f) supA += a.sweep2;
    Vec3 negDir = -dir;
    Vec3 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_103

// @f4 0x140929620
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_104 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[3];
    Vec3 pt;
    Vec3 sweep1;
    Vec3 sweep2;
};
struct ShapeB {
    uint64_t headerData[2];
    uint64_t baseShape[12];
    Vec3 sweep1;
};

// src: reasoned name (compute Minkowski support difference for point(s2) vs ext(s1))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = a.pt;
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    if (a.sweep2.Dot(dir) > 0.0f) supA += a.sweep2;
    Vec3 negDir = -dir;
    Vec3 supB = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(b.baseShape, Vec3(negDir));
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_104

// @f4 0x1409297f0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_105 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[3];
    Vec3 pt;
    Vec3 sweep1;
    Vec3 sweep2;
};
struct ShapeB {
    uint32_t headerData[1];
    uint32_t baseShape[9];
    Vec3 sweep1;
};

// src: reasoned name (compute Minkowski support difference for point(s2) vs ext(s1))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = a.pt;
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    if (a.sweep2.Dot(dir) > 0.0f) supA += a.sweep2;
    Vec3 negDir = -dir;
    Vec3 supB = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(b.baseShape, Vec3(negDir));
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_105

// @f4 0x1409299c0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_106 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[3];
    Vec3 pt;
    Vec3 sweep1;
    Vec3 sweep2;
};
struct ShapeB {
    uint32_t headerData[1];
    uint32_t baseShape[10];
    Vec3 sweep1;
};

// src: reasoned name (compute Minkowski support difference for point(s2) vs ext(s1))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = a.pt;
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    if (a.sweep2.Dot(dir) > 0.0f) supA += a.sweep2;
    Vec3 negDir = -dir;
    Vec3 supB = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(b.baseShape, Vec3(negDir));
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_106

// @f4 0x140929b90
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_107 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[3];
    Vec3 pt;
    Vec3 sweep1;
    Vec3 sweep2;
};
struct ShapeB {
    uint32_t headerData[1];
    uint32_t baseShape[8];
    Vec3 sweep1;
};

// src: reasoned name (compute Minkowski support difference for point(s2) vs ext(s1))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = a.pt;
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    if (a.sweep2.Dot(dir) > 0.0f) supA += a.sweep2;
    Vec3 negDir = -dir;
    Vec3 supB = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(b.baseShape, Vec3(negDir));
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_107

// @f4 0x140929d60
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_108 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

struct ShapeA {
    uint32_t headerData[3];
    Vec3 pt;
    Vec3 sweep1;
    Vec3 sweep2;
};
struct ShapeB {
    uint64_t headerData[1];
    Point base;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = base.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for point(s2) vs point(s1))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = a.pt;
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    if (a.sweep2.Dot(dir) > 0.0f) supA += a.sweep2;
    Vec3 negDir = -dir;
    Vec3 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_108

// @f4 0x140929ef0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_109 {
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float Dot(const NiPoint3& other) const { return x * other.x + y * other.y + z * other.z; }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator-(const NiPoint3& o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
};

// Point shape: support point is the point itself.
struct PointShape
{
    float radius;
    NiPoint3 point;

    NiPoint3 GetSupport(const NiPoint3&) const { return point; }
};

// Axis-aligned box: the support point picks the bound facing the direction on each axis.
struct BoxShape
{
    uint32_t type;
    NiPoint3 min;
    NiPoint3 max;

    NiPoint3 GetSupport(const NiPoint3& direction) const
    {
        return NiPoint3(direction.x > 0.0f ? max.x : min.x, direction.y > 0.0f ? max.y : min.y, direction.z > 0.0f ? max.z : min.z);
    }
};

// Shape swept along a translation: the support point moves by the sweep when it faces the direction.
template <class T>
struct SweptShape
{
    uint32_t type;
    T shape;
    NiPoint3 sweep;

    NiPoint3 GetSupport(const NiPoint3& direction) const
    {
        NiPoint3 support = shape.GetSupport(direction);
        if (sweep.Dot(direction) > 0.0f)
            support += sweep;
        return support;
    }
};

// Support point of the Minkowski difference of a twice-swept point and a box.
NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_109(const SweptShape<SweptShape<PointShape> >& first, const BoxShape& second, const NiPoint3& direction)
{
    NiPoint3 a = first.GetSupport(direction);
    NiPoint3 b = second.GetSupport(-direction);
    return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z);
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_109

// @f4 0x14092a030
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_110 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
};

struct Pair3Context {
    Vec3 field_00;
    Vec3 field_0c;
    Vec3 field_18;
    Vec3 field_24;
};

Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const void* context, const Vec3& direction);

// Start point from the context, nudged by the vectors that face the direction, minus a helper offset.
Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_110(const Pair3Context* ctx, const void* aux, const Vec3& direction)
{
    Vec3 point = ctx->field_0c;
    if (ctx->field_18.Dot(direction) > 0.0f) {
        point += ctx->field_18;
    }
    if (ctx->field_24.Dot(direction) > 0.0f) {
        point += ctx->field_24;
    }
    Vec3 reversed = -direction;
    Vec3 offset = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(aux, reversed);
    return point - offset;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_110

// @f4 0x14092a170
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_111 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[3];
    Vec3 pt;
    Vec3 sweep1;
    Vec3 sweep2;
};

// src: reasoned name (compute Minkowski support difference for point(s2) vs ext(s0))
Vec3 ComputeSupportDiff(const ShapeA& a, const void* b, const Vec3& dir) {
    Vec3 supA = a.pt;
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    if (a.sweep2.Dot(dir) > 0.0f) supA += a.sweep2;
    Vec3 negDir = -dir;
    Vec3 supB = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(b, negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_111

// @f4 0x14092a2b0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_112 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[3];
    Vec3 pt;
    Vec3 sweep1;
    Vec3 sweep2;
};

// src: reasoned name (compute Minkowski support difference for point(s2) vs ext(s0))
Vec3 ComputeSupportDiff(const ShapeA& a, const void* b, const Vec3& dir) {
    Vec3 supA = a.pt;
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    if (a.sweep2.Dot(dir) > 0.0f) supA += a.sweep2;
    Vec3 negDir = -dir;
    Vec3 supB = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(b, negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_112

// @f4 0x14092a3f0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_113 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[3];
    Vec3 pt;
    Vec3 sweep1;
    Vec3 sweep2;
};

// src: reasoned name (compute Minkowski support difference for point(s2) vs ext(s0))
Vec3 ComputeSupportDiff(const ShapeA& a, const void* b, const Vec3& dir) {
    Vec3 supA = a.pt;
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    if (a.sweep2.Dot(dir) > 0.0f) supA += a.sweep2;
    Vec3 negDir = -dir;
    Vec3 supB = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(b, negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_113

// @f4 0x14092a530
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_114 {
class NiPoint3 {
public:
  float x, y, z;

  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  float dot(const NiPoint3 &v) const {
    const float projectedX = x * v.x;
    return projectedX + y * v.y + z * v.z;
  }
  NiPoint3 &operator+=(const NiPoint3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
};


namespace CombatMathUtilities {
template<class Derived>
class ShapeT {
    unsigned shapeType;
};


template<class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T shape;
    NiPoint3 sweep;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 point;
};

template<class A, class B>
NiPoint3 CalculateSupport(const A&, const B&, const NiPoint3&);
}


namespace CombatMathUtilities {
template<>
// src: PC_PDB_2019 0x14092a530
NiPoint3 CalculateSupport(const SweptShape<SweptShape<Point> >& arShape1, const Point& arShape2, const NiPoint3& arDirection)
{
    NiPoint3 support1 = arShape1.shape.shape.point;
    if (arShape1.shape.sweep.dot(arDirection) > 0.0f)
        support1 += arShape1.shape.sweep;
    if (arShape1.sweep.dot(arDirection) > 0.0f)
        support1 += arShape1.sweep;
    return support1 - arShape2.point;
}
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_114

// @f4 0x14092d020
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_134 {
uint64_t CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(uint64_t, uint64_t);

uint64_t CombatMathUtilities_CalculateSupport_CombatMathUtilities_133(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(arg1, (arg2 + 4));
    const float value2 = *reinterpret_cast<const float*>(arg2 + 0x30);
    const float value3 = *reinterpret_cast<const float*>(arg3 + 0x4);
    const float value4 = *reinterpret_cast<const float*>(arg3 + 0x8);
    const float value5 = *reinterpret_cast<const float*>(arg2 + 0x34);
    const float value6 = *reinterpret_cast<const float*>(arg2 + 0x38);
    const float value7 = *reinterpret_cast<const float*>(arg3);
    if (!((((value3 * value5) + (value2 * value7)) + (value4 * value6)) > _mm_cvtss_f32(_mm_setzero_ps()))) {
        return arg1;
    }
    const float value8 = *reinterpret_cast<const float*>(arg1 + 0x4);
    const float value9 = *reinterpret_cast<const float*>(arg1);
    *reinterpret_cast<float*>(arg1) = (value2 + value9);
    const float value11 = *reinterpret_cast<const float*>(arg2 + 0x34);
    *reinterpret_cast<float*>(arg1 + 0x4) = (value8 + value11);
    const float value13 = *reinterpret_cast<const float*>(arg2 + 0x38);
    const float value14 = *reinterpret_cast<const float*>(arg1 + 0x8);
    *reinterpret_cast<float*>(arg1 + 0x8) = (value13 + value14);
    return arg1;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_134

// @f4 0x14092d0b0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_135 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(const void* shape, const Vec3& dir);
struct ShapeB {
    uint64_t headerData[1];
    AABB box;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        if (sweep1.Dot(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs aabb(s1))
Vec3 ComputeSupportDiff(const void* a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(a, dir);
    Vec3 negDir = -dir;
    Vec3 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_135

// @f4 0x14092d200
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_136 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(const void* shape, const Vec3& dir);
struct ShapeB {
    uint32_t headerData[3];
    AABB box;
    Vec3 sweep1;
    Vec3 sweep2;
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs aabb(s2))
Vec3 ComputeSupportDiff(const void* a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(a, dir);
    Vec3 negDir = -dir;
    Vec3 supB = b.box.Support(negDir);
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    if (b.sweep2.Dot(negDir) > 0.0f) supB += b.sweep2;
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_136

// @f4 0x14092d3b0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_137 {
struct Vec3 {
    Vec3() {}
    float x;
    float y;
    float z;
};

struct Placement {
    uint32_t field_00[8];
    Vec3 anchor;
    uint32_t field_2c[21];
    Vec3 axisA;
    uint32_t field_8c;
    Vec3 axisB;
};

Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(void* owner, const Vec3* direction);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(Vec3* result, const Vec3* first, const Vec3* second);

// Offsets a point against a direction relative to a placement.
Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_136(void* owner, const Placement* placement, const Vec3* direction)
{
    Vec3 base = CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(owner, direction);
    float reversedX = -direction->x;
    float reversedY = -direction->y;
    float reversedZ = -direction->z;
    Vec3 reversed;
    reversed.x = reversedX;
    reversed.y = reversedY;
    reversed.z = reversedZ;
    Vec3 offset;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&offset, &placement->anchor, &reversed);
    if (placement->axisA.x * reversedX + placement->axisA.y * reversedY + placement->axisA.z * reversedZ > 0) {
        offset.x += placement->axisA.x;
        offset.y += placement->axisA.y;
        offset.z += placement->axisA.z;
    }
    if (placement->axisB.x * reversedX + placement->axisB.y * reversedY + placement->axisB.z * reversedZ > 0) {
        offset.x += placement->axisB.x;
        offset.y += placement->axisB.y;
        offset.z += placement->axisB.z;
    }
    Vec3 result;
    result.x = base.x - offset.x;
    result.y = base.y - offset.y;
    result.z = base.z - offset.z;
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_137

// @f4 0x14092d550
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_138 {
// Minkowski difference support mapping for swept AABB vs normalized-base dual-swept shape  // src: reasoned
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xVal, float yVal, float zVal) : x(xVal), y(yVal), z(zVal) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }

    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
};

// src: reasoned
struct SweptAabbShape;
// src: reasoned
struct NormalizedBaseShape {
    uint32_t shapeWords[9];
};

// src: reasoned
struct DualSweptNormalizedShape {
    uint64_t headerWord00;
    NormalizedBaseShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(NiPoint3* outSupport, const SweptAabbShape* shapeA, const NiPoint3& direction);
// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(NiPoint3* outSupport, const NormalizedBaseShape* shapeB, NiPoint3 direction);

// ComputeSweptAabbNormalizedDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeSweptAabbNormalizedDualSweptMinkowskiSupport(
    const SweptAabbShape* shapeA,
    const DualSweptNormalizedShape* shapeB,
    const NiPoint3& direction) {
    NiPoint3 supportA;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&supportA, shapeA, direction);

    NiPoint3 negDir = -direction;
    NiPoint3 supportB;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&supportB, &shapeB->baseShape, negDir);

    if (shapeB->sweepAxis1.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis1;
    }
    if (shapeB->sweepAxis2.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis2;
    }

    return supportA - supportB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_138

// @f4 0x14092d6d0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_139 {
// Minkowski difference support mapping for swept AABB vs convex dual-swept shape  // src: reasoned
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xVal, float yVal, float zVal) : x(xVal), y(yVal), z(zVal) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }

    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
};

// src: reasoned
struct SweptAabbShape;
// src: reasoned
struct ConvexBaseShape {
    uint64_t shapeWords[5];
};

// src: reasoned
struct DualSweptConvexShape {
    uint64_t headerWord00;
    ConvexBaseShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(NiPoint3* outSupport, const SweptAabbShape* shapeA, const NiPoint3& direction);
// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(NiPoint3* outSupport, const ConvexBaseShape* shapeB, NiPoint3 direction);

// ComputeSweptAabbConvexDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeSweptAabbConvexDualSweptMinkowskiSupport(
    const SweptAabbShape* shapeA,
    const DualSweptConvexShape* shapeB,
    const NiPoint3& direction) {
    NiPoint3 supportA;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&supportA, shapeA, direction);

    NiPoint3 negDir = -direction;
    NiPoint3 supportB;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&supportB, &shapeB->baseShape, negDir);

    if (shapeB->sweepAxis1.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis1;
    }
    if (shapeB->sweepAxis2.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis2;
    }

    return supportA - supportB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_139

// @f4 0x14092d850
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_140 {
// Minkowski difference support mapping for swept AABB vs dual-swept shape  // src: reasoned
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xVal, float yVal, float zVal) : x(xVal), y(yVal), z(zVal) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }

    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
};

// src: reasoned
struct SweptAabbShape;
// src: reasoned
struct SweptBaseShape {
    uint64_t shapeWords[4];
};

// src: reasoned
struct DualSweptShape {
    uint64_t headerWord00;
    SweptBaseShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(NiPoint3* outSupport, const SweptAabbShape* shapeA, const NiPoint3& direction);
// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(NiPoint3* outSupport, const SweptBaseShape* shapeB, NiPoint3 direction);

// ComputeSweptAabbMinkowskiSupport  // src: reasoned
NiPoint3 ComputeSweptAabbMinkowskiSupport(
    const SweptAabbShape* shapeA,
    const DualSweptShape* shapeB,
    const NiPoint3& direction) {
    NiPoint3 supportA;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&supportA, shapeA, direction);

    NiPoint3 negDir = -direction;
    NiPoint3 supportB;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&supportB, &shapeB->baseShape, negDir);

    if (shapeB->sweepAxis1.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis1;
    }
    if (shapeB->sweepAxis2.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis2;
    }

    return supportA - supportB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_140

// @f4 0x14092d9d0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_141 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
};

struct Frame {
    float field_00;
    float field_04;
    float field_08;
    Vec3 origin;
    Vec3 axis0;
    Vec3 axis1;
};

Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(const void* source, const Vec3* direction);

// Offsets a point by each frame axis that faces against the direction, and subtracts it from a derived point.
Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_140(const void* source, const Frame* frame, const Vec3* direction)
{
    Vec3 base = CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(source, direction);
    float dx = -direction->x;
    float dy = -direction->y;
    float dz = -direction->z;
    float px = frame->origin.x;
    float py = frame->origin.y;
    float pz = frame->origin.z;
    if (frame->axis0.x * dx + frame->axis0.y * dy + frame->axis0.z * dz > 0.0f) {
        px += frame->axis0.x;
        py += frame->axis0.y;
        pz += frame->axis0.z;
    }
    if (frame->axis1.x * dx + frame->axis1.y * dy + frame->axis1.z * dz > 0.0f) {
        px += frame->axis1.x;
        py += frame->axis1.y;
        pz += frame->axis1.z;
    }
    Vec3 result;
    result.x = base.x - px;
    result.y = base.y - py;
    result.z = base.z - pz;
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_141

// @f4 0x14092dcc0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_143 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri {
    uint64_t u00;
    uint64_t u08;
    uint64_t u10;
    uint64_t u18;
    uint64_t u20;
    uint64_t u28;
    uint64_t u30;
    uint64_t u38;
    uint64_t u40;
    uint64_t u48;
    uint64_t u50;
    uint64_t u58;
    uint64_t u60;
    uint64_t u68;
    Vec3 normal;
};

extern "C" Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(Vec3* out, void* a2, const Vec3* dir);
extern "C" Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(Vec3* out, const void* m, const Vec3* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_142(Vec3* out, void* a2, const Tri* tri, const Vec3* dir) {
    Vec3 a;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&a, a2, dir);
    Vec3 b;
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    Vec3 negDir(nx, ny, nz);
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&b, &tri->u10, &negDir);
    if (tri->normal.x * nx + tri->normal.y * ny + tri->normal.z * nz > 0.0f) {
        b.x += tri->normal.x;
        b.y += tri->normal.y;
        b.z += tri->normal.z;
    }
    out->x = a.x - b.x;
    out->y = a.y - b.y;
    out->z = a.z - b.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_143

// @f4 0x14092ddf0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_144 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri {
    uint32_t u00;
    uint32_t m00;
    uint32_t m04;
    uint32_t m08;
    uint32_t m0c;
    uint32_t m10;
    uint32_t m14;
    uint32_t m18;
    uint32_t m1c;
    uint32_t m20;
    Vec3 normal;
};

extern "C" Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(Vec3* out, void* a2, const Vec3* dir);
extern "C" Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(Vec3* out, const void* m, const Vec3* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_143(Vec3* out, void* a2, const Tri* tri, const Vec3* dir) {
    Vec3 a;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&a, a2, dir);
    Vec3 b;
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    Vec3 negDir(nx, ny, nz);
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&b, &tri->m00, &negDir);
    if (tri->normal.x * nx + tri->normal.y * ny + tri->normal.z * nz > 0.0f) {
        b.x += tri->normal.x;
        b.y += tri->normal.y;
        b.z += tri->normal.z;
    }
    out->x = a.x - b.x;
    out->y = a.y - b.y;
    out->z = a.z - b.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_144

// @f4 0x14092df20
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_145 {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Planes {
    char field_00[4];
    char block[0x28];
    Vector3 normal;
};

inline float Dot(const Vector3& left, float x, float y, float z) {
    return left.x * x + left.y * y + left.z * z;
}

inline Vector3& operator+=(Vector3& left, const Vector3& right) {
    left.x += right.x;
    left.y += right.y;
    left.z += right.z;
    return left;
}

void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(Vector3* result, const void* context, const Vector3* direction);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(Vector3* result, const void* block, const Vector3* direction);

// Subtracts a projected vector from a callee-built vector, adding a normal when it faces the direction.
Vector3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_144(const void* context, const Planes* planes, const Vector3* direction) {
    Vector3 start;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&start, context, direction);
    float nx = -direction->x;
    float ny = -direction->y;
    float nz = -direction->z;
    Vector3 negated = { nx, ny, nz };
    Vector3 vector;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&vector, planes->block, &negated);
    if (Dot(planes->normal, nx, ny, nz) > 0.0f) {
        vector += planes->normal;
    }
    Vector3 result = { start.x - vector.x, start.y - vector.y, start.z - vector.z };
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_145

// @f4 0x14092e050
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_146 {
// Generic: a point from one helper, offset by a second helper's result when a dot product is positive,
// and the difference written to the output.
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Context_record {
    uint32_t field_00;
    Vector3 field_04;
    uint32_t field_10;
    uint32_t field_14;
    uint32_t field_18;
    uint32_t field_1c;
    uint32_t field_20;
    Vector3 field_24;
};

void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(Vector3* result, const void* context, const Vector3* point);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(Vector3* result, const Vector3* origin, const Vector3* direction);

Vector3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_145(Vector3* result, const void* context, Context_record* record, const Vector3* input)
{
    Vector3 base;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&base, context, input);
    float negatedX = -input->x;
    float negatedY = -input->y;
    float negatedZ = -input->z;
    Vector3 negated = { negatedX, negatedY, negatedZ };
    Vector3 offset;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&offset, &record->field_04, &negated);
    if (record->field_24.x * negatedX + record->field_24.y * negatedY + record->field_24.z * negatedZ > 0.0f) {
        offset.x += record->field_24.x;
        offset.y += record->field_24.y;
        offset.z += record->field_24.z;
    }
    result->x = base.x - offset.x;
    result->y = base.y - offset.y;
    result->z = base.z - offset.z;
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_146

// @f4 0x14092e180
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_147 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(const void* shape, const Vec3& dir);
struct ShapeB {
    uint64_t headerData[1];
    Point base;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = base.Support(d);
        if (sweep1.Dot(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs point(s1))
Vec3 ComputeSupportDiff(const void* a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(a, dir);
    Vec3 negDir = -dir;
    Vec3 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_147

// @f4 0x14092e260
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_148 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float x, float y, float z) : x(x), y(y), z(z) {}

    Vec3 operator-() const {
        return Vec3(-x, -y, -z);
    }

    Vec3 operator-(const Vec3& rhs) const {
        return Vec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

struct BoxShape {
    uint32_t header;
    Vec3 min;
    Vec3 max;

    Vec3 Support(const Vec3& dir) const {
        return Vec3(
            dir.x > 0.0f ? max.x : min.x,
            dir.y > 0.0f ? max.y : min.y,
            dir.z > 0.0f ? max.z : min.z);
    }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(const void* shapeA, const Vec3& dir);

Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_146(const void* shapeA, const BoxShape* box, const Vec3& dir) {
    Vec3 pointA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(shapeA, dir);
    Vec3 pointB = box->Support(-dir);
    return pointA - pointB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_148

// @f4 0x14092e320
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_149 {
struct Object;

struct Vector3 {
    float x;
    float y;
    float z;
};

void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(Vector3* result, Object* object, const Vector3* vector);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_147(Object* first, Object* second, const Vector3& vector)
{
    Vector3 base;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&base, first, &vector);
    Vector3 negated = { -vector.x, -vector.y, -vector.z };
    Vector3 offset;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&offset, second, &negated);
    Vector3 result = { base.x - offset.x, base.y - offset.y, base.z - offset.z };
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_149

// @f4 0x14092e3d0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_150 {
struct Object;

struct Vector3 {
    float x;
    float y;
    float z;
};

void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(Vector3* result, Object* object, const Vector3* vector);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_148(Object* first, Object* second, const Vector3& vector)
{
    Vector3 base;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&base, first, &vector);
    Vector3 negated = { -vector.x, -vector.y, -vector.z };
    Vector3 offset;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&offset, second, &negated);
    Vector3 result = { base.x - offset.x, base.y - offset.y, base.z - offset.z };
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_150

// @f4 0x14092e480
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_151 {
struct Object;

struct Vector3 {
    float x;
    float y;
    float z;
};

void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(Vector3* result, Object* object, const Vector3* vector);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_149(Object* first, Object* second, const Vector3& vector)
{
    Vector3 base;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&base, first, &vector);
    Vector3 negated = { -vector.x, -vector.y, -vector.z };
    Vector3 offset;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&offset, second, &negated);
    Vector3 result = { base.x - offset.x, base.y - offset.y, base.z - offset.z };
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_151

// @f4 0x14092e530
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_152 {
struct Object;

struct Vector3 {
    float x;
    float y;
    float z;
};

void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(Vector3* result, Object* object, const Vector3* vector);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_150(Object* first, Object* second, const Vector3& vector)
{
    Vector3 base;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&base, first, &vector);
    Vector3 negated = { -vector.x, -vector.y, -vector.z };
    Vector3 offset;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&offset, second, &negated);
    Vector3 result = { base.x - offset.x, base.y - offset.y, base.z - offset.z };
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_152

// @f4 0x14092e5e0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_153 {
struct NiPoint3
{
    float x, y, z;

    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3 operator-(const NiPoint3& other) const
    {
        return NiPoint3(x - other.x, y - other.y, z - other.z);
    }
};

namespace CombatMathUtilities
{
    class AABB;
    template <class T> class SweptShape;
    class Point
    {
    public:
        unsigned shapeType;
        NiPoint3 position;
    };

    template <class Shape1, class Shape2>
    NiPoint3 CalculateSupport(const Shape1&, const Shape2&, const NiPoint3&);
}

extern NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(
    const CombatMathUtilities::SweptShape<CombatMathUtilities::AABB>&, const NiPoint3&);

namespace CombatMathUtilities
{
    template <>
    // src: PC_PDB_2019 0x14092e5e0
    NiPoint3 CalculateSupport<SweptShape<AABB>, Point>(
        const SweptShape<AABB>& arShape1, const Point& arShape2, const NiPoint3& arDirection)
    {
        NiPoint3 support1 = CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(arShape1, arDirection);
        return support1 - arShape2.position;
    }
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_153

// @f4 0x14092e640
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_154 {
uint64_t CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box(uint64_t, uint64_t);

uint64_t CombatMathUtilities_CalculateSupport_CombatMathUtilities_151(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box(arg1, (arg2 + 16));
    const float value2 = *reinterpret_cast<const float*>(arg2 + 0x90);
    const float value3 = *reinterpret_cast<const float*>(arg3 + 0x4);
    const float value4 = *reinterpret_cast<const float*>(arg3 + 0x8);
    const float value5 = *reinterpret_cast<const float*>(arg2 + 0x94);
    const float value6 = *reinterpret_cast<const float*>(arg2 + 0x98);
    const float value7 = *reinterpret_cast<const float*>(arg3);
    if (!((((value3 * value5) + (value2 * value7)) + (value4 * value6)) > _mm_cvtss_f32(_mm_setzero_ps()))) {
        return arg1;
    }
    const float value8 = *reinterpret_cast<const float*>(arg1 + 0x4);
    const float value9 = *reinterpret_cast<const float*>(arg1);
    *reinterpret_cast<float*>(arg1) = (value2 + value9);
    const float value11 = *reinterpret_cast<const float*>(arg2 + 0x94);
    *reinterpret_cast<float*>(arg1 + 0x4) = (value8 + value11);
    const float value13 = *reinterpret_cast<const float*>(arg2 + 0x98);
    const float value14 = *reinterpret_cast<const float*>(arg1 + 0x8);
    *reinterpret_cast<float*>(arg1 + 0x8) = (value13 + value14);
    return arg1;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_154

// @f4 0x14092e6e0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_155 {
struct _14092e6e0_Vec3 {
    float x, y, z;
};

struct _14092e6e0_A {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _14092e6e0_Vec3 ext;
};

struct _14092e6e0_B {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _14092e6e0_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(_14092e6e0_Vec3* out, void* obj, const _14092e6e0_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(_14092e6e0_Vec3* out, void* obj, const _14092e6e0_Vec3* dir);
}

static inline _14092e6e0_Vec3 _14092e6e0_SupA(void* inner, const _14092e6e0_Vec3& v, const _14092e6e0_Vec3& dir) {
    _14092e6e0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _14092e6e0_Vec3 _14092e6e0_SupB(void* inner, const _14092e6e0_Vec3& v, float dx, float dy, float dz) {
    _14092e6e0_Vec3 d = { dx, dy, dz };
    _14092e6e0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
_14092e6e0_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_152(_14092e6e0_Vec3* out, _14092e6e0_A* a, _14092e6e0_B* b, const _14092e6e0_Vec3* dir) {
    _14092e6e0_Vec3 sA = _14092e6e0_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _14092e6e0_Vec3 sB = _14092e6e0_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_155

// @f4 0x14092e890
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_156 {
struct SupportVector {
  float x, y, z;

  SupportVector(float x, float y, float z) : x(x), y(y), z(z) {}
  float dot(const SupportVector &v) const {
    const float projectedX = x * v.x;
    return projectedX + y * v.y + z * v.z;
  }
  SupportVector operator-() const { return SupportVector(-x, -y, -z); }
  SupportVector &operator+=(const SupportVector &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  SupportVector operator-(const SupportVector &v) const {
    return SupportVector(x - v.x, y - v.y, z - v.z);
  }
};

struct BoxAxis {
  float x, y, z;
  float w;
  operator SupportVector() const { return SupportVector(x, y, z); }
};
struct __declspec(align(16)) OrientedBox {
  BoxAxis origin;
  BoxAxis axes[3];
  SupportVector center;
  float extents[3];
};

struct SweptOrientedBox {
  BoxAxis bounds;
  OrientedBox box;
  SupportVector sweep;
};

extern SupportVector CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const OrientedBox &box, const SupportVector &direction);

struct SweptBounds {
  SupportVector normal, minimum, maximum, edge[2];
};

SupportVector CombatMathUtilities_CalculateSupport_CombatMathUtilities_153(const SweptOrientedBox &swept,
                            const SweptBounds &bounds,
                            const SupportVector &direction) {
  SupportVector left = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(swept.box, direction);
  if (swept.sweep.dot(direction) > 0.0f)
    left += swept.sweep;

  const SupportVector opposite = -direction;
  SupportVector right(opposite.x > 0.0f ? bounds.maximum.x : bounds.minimum.x,
                      opposite.y > 0.0f ? bounds.maximum.y : bounds.minimum.y,
                      opposite.z > 0.0f ? bounds.maximum.z : bounds.minimum.z);

  for (unsigned i = 0; i < 2; ++i) {
    const SupportVector &edge = bounds.edge[i];
    const float projectedY = opposite.y * edge.y;
    if (opposite.x * edge.x + projectedY + opposite.z * edge.z > 0.0f)
      right += edge;
  }

  return left - right;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_156

// @f4 0x14092ead0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_157 {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct BoxAxis {
  float x, y, z;
  float w;
};
struct __declspec(align(16)) OrientedBox {
  BoxAxis origin;
  BoxAxis axes[3];
  Point center;
  float extents[3];
};

struct SweptOrientedBox {
  BoxAxis bounds[2];
  OrientedBox box;
  struct __declspec(align(16)) Edge {
    Point value;
  };
  Edge edges[2];
};

struct SingleSweptBox {
  BoxAxis bounds;
  OrientedBox box;
  Point sweep;
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const OrientedBox &box, const Point &direction);

Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_154(const SingleSweptBox &left, const SweptOrientedBox &swept,
                    const Point &direction) {
  Point first;
  {
    Point support = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(left.box, direction);
    if (left.sweep.dot(direction) > 0.0f)
      support += left.sweep;
    first = support;
  }
  Point opposite(-direction.x, -direction.y, -direction.z);
  Point second;
  {
    Point support = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(swept.box, Point(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const Point &edge = swept.edges[i].value;
      if (edge.dot(opposite) > 0.0f)
        support += edge;
    }
    second = support;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_157

// @f4 0x14092ece0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_158 {
struct _14092ece0_Vec3 {
    float x, y, z;
};

struct _14092ece0_A {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _14092ece0_Vec3 v1;
};

struct _14092ece0_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    _14092ece0_Vec3 v1;
    _14092ece0_Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(_14092ece0_Vec3* out, void* obj, const _14092ece0_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_14092ece0_Vec3* out, void* obj, const _14092ece0_Vec3* dir);
}

static inline _14092ece0_Vec3 _14092ece0_SupA(void* inner, const _14092ece0_Vec3& v, const _14092ece0_Vec3& dir) {
    _14092ece0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _14092ece0_Vec3 _14092ece0_SupB(void* inner, const _14092ece0_Vec3& v1, const _14092ece0_Vec3& v2, float dx, float dy, float dz) {
    _14092ece0_Vec3 d = { dx, dy, dz };
    _14092ece0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_14092ece0_Vec3* GetNestedSupportDiff(_14092ece0_Vec3* out, _14092ece0_A* a, _14092ece0_B* b, const _14092ece0_Vec3* dir) {
    _14092ece0_Vec3 sA = _14092ece0_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _14092ece0_Vec3 sB = _14092ece0_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_158

// @f4 0x14092eed0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_159 {
struct _14092eed0_Vec3 {
    float x, y, z;
};

struct _14092eed0_A {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _14092eed0_Vec3 v1;
};

struct _14092eed0_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    _14092eed0_Vec3 v1;
    _14092eed0_Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(_14092eed0_Vec3* out, void* obj, const _14092eed0_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_14092eed0_Vec3* out, void* obj, const _14092eed0_Vec3* dir);
}

static inline _14092eed0_Vec3 _14092eed0_SupA(void* inner, const _14092eed0_Vec3& v, const _14092eed0_Vec3& dir) {
    _14092eed0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _14092eed0_Vec3 _14092eed0_SupB(void* inner, const _14092eed0_Vec3& v1, const _14092eed0_Vec3& v2, float dx, float dy, float dz) {
    _14092eed0_Vec3 d = { dx, dy, dz };
    _14092eed0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_14092eed0_Vec3* GetNestedSupportDiff(_14092eed0_Vec3* out, _14092eed0_A* a, _14092eed0_B* b, const _14092eed0_Vec3* dir) {
    _14092eed0_Vec3 sA = _14092eed0_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _14092eed0_Vec3 sB = _14092eed0_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_159

// @f4 0x14092f0c0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_160 {
struct _14092f0c0_Vec3 {
    float x, y, z;
};

struct _14092f0c0_A {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _14092f0c0_Vec3 v1;
};

struct _14092f0c0_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    _14092f0c0_Vec3 v1;
    _14092f0c0_Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(_14092f0c0_Vec3* out, void* obj, const _14092f0c0_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_14092f0c0_Vec3* out, void* obj, const _14092f0c0_Vec3* dir);
}

static inline _14092f0c0_Vec3 _14092f0c0_SupA(void* inner, const _14092f0c0_Vec3& v, const _14092f0c0_Vec3& dir) {
    _14092f0c0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _14092f0c0_Vec3 _14092f0c0_SupB(void* inner, const _14092f0c0_Vec3& v1, const _14092f0c0_Vec3& v2, float dx, float dy, float dz) {
    _14092f0c0_Vec3 d = { dx, dy, dz };
    _14092f0c0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_14092f0c0_Vec3* GetNestedSupportDiff(_14092f0c0_Vec3* out, _14092f0c0_A* a, _14092f0c0_B* b, const _14092f0c0_Vec3* dir) {
    _14092f0c0_Vec3 sA = _14092f0c0_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _14092f0c0_Vec3 sB = _14092f0c0_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_160

// @f4 0x14092f2b0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_161 {
struct _14092f2b0_Vec3 {
    float x, y, z;
};

struct _14092f2b0_A {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _14092f2b0_Vec3 v1;
};

struct _14092f2b0_B {
    uint8_t pad00[0xc];
    _14092f2b0_Vec3 c0c;
    _14092f2b0_Vec3 v1;
    _14092f2b0_Vec3 v2;
};

extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(_14092f2b0_Vec3* out, void* obj, const _14092f2b0_Vec3* dir);

static inline _14092f2b0_Vec3 _14092f2b0_SupA(void* inner, const _14092f2b0_Vec3& v, const _14092f2b0_Vec3& dir) {
    _14092f2b0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&s, inner, &dir);
    float d = v.x * dir.x;
    d += v.y * dir.y;
    d += v.z * dir.z;
    if (d > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _14092f2b0_Vec3 _14092f2b0_SupB(const _14092f2b0_B* b, float dx, float dy, float dz) {
    _14092f2b0_Vec3 s = b->c0c;
    float d1 = b->v1.y * dy;
    d1 += b->v1.x * dx;
    d1 += b->v1.z * dz;
    if (d1 > 0.0f) {
        s.x += b->v1.x;
        s.y += b->v1.y;
        s.z += b->v1.z;
    }
    float d2 = b->v2.y * dy;
    d2 += b->v2.x * dx;
    d2 += b->v2.z * dz;
    if (d2 > 0.0f) {
        s.x += b->v2.x;
        s.y += b->v2.y;
        s.z += b->v2.z;
    }
    return s;
}

// Returns support vertex difference between translated shape A and two-extent box B.
// src: reasoned name
_14092f2b0_Vec3* SupportDiff(_14092f2b0_Vec3* out, _14092f2b0_A* a, const _14092f2b0_B* b, const _14092f2b0_Vec3* dir) {
    _14092f2b0_Vec3 sA = _14092f2b0_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _14092f2b0_Vec3 sB = _14092f2b0_SupB(b, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_161

// @f4 0x14092f6b0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_163 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint64_t headerData[2];
    uint64_t baseShape[12];
    Vec3 sweep1;
};
struct ShapeB {
    uint64_t headerData[1];
    AABB box;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs aabb(s1))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3 negDir = -dir;
    Vec3 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_163

// @f4 0x14092f8a0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_164 {
struct _14092f8a0_Vec3 {
    float x, y, z;
};

struct _14092f8a0_A {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _14092f8a0_Vec3 ext;
};

struct _14092f8a0_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _14092f8a0_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(_14092f8a0_Vec3* out, void* obj, const _14092f8a0_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_14092f8a0_Vec3* out, void* obj, const _14092f8a0_Vec3* dir);
}

static inline _14092f8a0_Vec3 _14092f8a0_SupA(void* inner, const _14092f8a0_Vec3& v, const _14092f8a0_Vec3& dir) {
    _14092f8a0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _14092f8a0_Vec3 _14092f8a0_SupB(void* inner, const _14092f8a0_Vec3& v, float dx, float dy, float dz) {
    _14092f8a0_Vec3 d = { dx, dy, dz };
    _14092f8a0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
_14092f8a0_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_161(_14092f8a0_Vec3* out, _14092f8a0_A* a, _14092f8a0_B* b, const _14092f8a0_Vec3* dir) {
    _14092f8a0_Vec3 sA = _14092f8a0_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _14092f8a0_Vec3 sB = _14092f8a0_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_164

// @f4 0x14092fa50
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_165 {
struct _14092fa50_Vec3 {
    float x, y, z;
};

struct _14092fa50_A {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _14092fa50_Vec3 ext;
};

struct _14092fa50_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _14092fa50_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(_14092fa50_Vec3* out, void* obj, const _14092fa50_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_14092fa50_Vec3* out, void* obj, const _14092fa50_Vec3* dir);
}

static inline _14092fa50_Vec3 _14092fa50_SupA(void* inner, const _14092fa50_Vec3& v, const _14092fa50_Vec3& dir) {
    _14092fa50_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _14092fa50_Vec3 _14092fa50_SupB(void* inner, const _14092fa50_Vec3& v, float dx, float dy, float dz) {
    _14092fa50_Vec3 d = { dx, dy, dz };
    _14092fa50_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
_14092fa50_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_162(_14092fa50_Vec3* out, _14092fa50_A* a, _14092fa50_B* b, const _14092fa50_Vec3* dir) {
    _14092fa50_Vec3 sA = _14092fa50_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _14092fa50_Vec3 sB = _14092fa50_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_165

// @f4 0x14092fc00
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_166 {
struct _14092fc00_Vec3 {
    float x, y, z;
};

struct _14092fc00_A {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _14092fc00_Vec3 ext;
};

struct _14092fc00_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _14092fc00_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(_14092fc00_Vec3* out, void* obj, const _14092fc00_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_14092fc00_Vec3* out, void* obj, const _14092fc00_Vec3* dir);
}

static inline _14092fc00_Vec3 _14092fc00_SupA(void* inner, const _14092fc00_Vec3& v, const _14092fc00_Vec3& dir) {
    _14092fc00_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _14092fc00_Vec3 _14092fc00_SupB(void* inner, const _14092fc00_Vec3& v, float dx, float dy, float dz) {
    _14092fc00_Vec3 d = { dx, dy, dz };
    _14092fc00_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
_14092fc00_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_163(_14092fc00_Vec3* out, _14092fc00_A* a, _14092fc00_B* b, const _14092fc00_Vec3* dir) {
    _14092fc00_Vec3 sA = _14092fc00_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _14092fc00_Vec3 sB = _14092fc00_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_166

// @f4 0x14092fdb0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_167 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint64_t headerData[2];
    uint64_t baseShape[12];
    Vec3 sweep1;
};
struct ShapeB {
    uint64_t headerData[1];
    Point base;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = base.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs point(s1))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3 negDir = -dir;
    Vec3 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_167

// @f4 0x14092ff40
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_168 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint64_t headerData[2];
    uint64_t baseShape[12];
    Vec3 sweep1;
};
struct ShapeB {
    uint32_t headerData[1];
    AABB box;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs aabb(s0))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3 negDir = -dir;
    Vec3 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_168

// @f4 0x140930060
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_169 {
struct _140930060_Vec3 {
    float x, y, z;
};

struct _140930060_A {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _140930060_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(_140930060_Vec3* out, void* obj, const _140930060_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(_140930060_Vec3* out, void* obj, const _140930060_Vec3* dir);
}

static inline _140930060_Vec3 _140930060_SupA(void* inner, const _140930060_Vec3& v, const _140930060_Vec3& dir) {
    _140930060_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_140930060_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_166(_140930060_Vec3* out, _140930060_A* a, void* b, const _140930060_Vec3* dir) {
    _140930060_Vec3 sA = _140930060_SupA(a->inner, a->ext, *dir);
    _140930060_Vec3 sB;
    {
        _140930060_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_169

// @f4 0x140930190
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_170 {
struct _140930190_Vec3 {
    float x, y, z;
};

struct _140930190_A {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _140930190_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(_140930190_Vec3* out, void* obj, const _140930190_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_140930190_Vec3* out, void* obj, const _140930190_Vec3* dir);
}

static inline _140930190_Vec3 _140930190_SupA(void* inner, const _140930190_Vec3& v, const _140930190_Vec3& dir) {
    _140930190_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_140930190_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_167(_140930190_Vec3* out, _140930190_A* a, void* b, const _140930190_Vec3* dir) {
    _140930190_Vec3 sA = _140930190_SupA(a->inner, a->ext, *dir);
    _140930190_Vec3 sB;
    {
        _140930190_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_170

// @f4 0x1409302c0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_171 {
struct _1409302c0_Vec3 {
    float x, y, z;
};

struct _1409302c0_A {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _1409302c0_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(_1409302c0_Vec3* out, void* obj, const _1409302c0_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_1409302c0_Vec3* out, void* obj, const _1409302c0_Vec3* dir);
}

static inline _1409302c0_Vec3 _1409302c0_SupA(void* inner, const _1409302c0_Vec3& v, const _1409302c0_Vec3& dir) {
    _1409302c0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_1409302c0_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_168(_1409302c0_Vec3* out, _1409302c0_A* a, void* b, const _1409302c0_Vec3* dir) {
    _1409302c0_Vec3 sA = _1409302c0_SupA(a->inner, a->ext, *dir);
    _1409302c0_Vec3 sB;
    {
        _1409302c0_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_171

// @f4 0x1409303f0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_172 {
struct _1409303f0_Vec3 {
    float x, y, z;
};

struct _1409303f0_A {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _1409303f0_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(_1409303f0_Vec3* out, void* obj, const _1409303f0_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_1409303f0_Vec3* out, void* obj, const _1409303f0_Vec3* dir);
}

static inline _1409303f0_Vec3 _1409303f0_SupA(void* inner, const _1409303f0_Vec3& v, const _1409303f0_Vec3& dir) {
    _1409303f0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_1409303f0_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_169(_1409303f0_Vec3* out, _1409303f0_A* a, void* b, const _1409303f0_Vec3* dir) {
    _1409303f0_Vec3 sA = _1409303f0_SupA(a->inner, a->ext, *dir);
    _1409303f0_Vec3 sB;
    {
        _1409303f0_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_172

// @f4 0x140930520
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_173 {
class NiPoint3 {
public:
  float x, y, z;

  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  float dot(const NiPoint3 &v) const {
    return y * v.y + x * v.x + z * v.z;
  }
  NiPoint3 &operator+=(const NiPoint3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
};


namespace CombatMathUtilities {
template<class Derived>
class ShapeT {
    unsigned shapeType;
};

class Box : public ShapeT<Box> {
    __declspec(align(16)) float Orientation[3][4];
    NiPoint3 Center, HalfExtents;
};

template<class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T shape;
    NiPoint3 sweep;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 point;
};

template<class A, class B>
NiPoint3 CalculateSupport(const A&, const B&, const NiPoint3&);
}

extern NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const CombatMathUtilities::Box& arBox, const NiPoint3& arDirection);

namespace CombatMathUtilities {
template<>
// src: PC_PDB_2019 0x140930520
NiPoint3 CalculateSupport(const SweptShape<Box>& arShape1, const Point& arShape2, const NiPoint3& arDirection)
{
    NiPoint3 support1 = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(arShape1.shape, arDirection);
    if (arShape1.sweep.dot(arDirection) > 0.0f)
        support1 += arShape1.sweep;
    return support1 - arShape2.point;
}
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_173

// @f4 0x1409305e0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_174 {
// src: reasoned name. Three floats.
struct Float3 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

// src: reasoned name. A shape with a part at +4 and a direction at +0x38.
struct DirectedShape38 {
    uint32_t unk00;      // 00
    char part[0x34];     // 04
    Float3 direction;    // 38
};

Float3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule(Float3* result, void* part, const Float3* along);  // the part's extreme point along the vector

// src: reasoned name (one instance of a template). The shape's extreme point along the vector: the part's own, moved
// by the direction when the direction points along the vector.
Float3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_170(Float3* result, void* object, const Float3* along)
{
    DirectedShape38* shape = static_cast<DirectedShape38*>(object);
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule(result, shape->part, along);
    if (shape->direction.x * along->x + shape->direction.y * along->y + shape->direction.z * along->z > 0.0f) {
        result->x += shape->direction.x;
        result->y += shape->direction.y;
        result->z += shape->direction.z;
    }
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_174

// @f4 0x140930670
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_175 {
struct _140930670_Vec3 {
    float x, y, z;
};

struct _140930670_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _140930670_Vec3 ext;
};

struct _140930670_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _140930670_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_140930670_Vec3* out, void* obj, const _140930670_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_140930670_Vec3* out, void* obj, const _140930670_Vec3* dir);
}

static inline _140930670_Vec3 _140930670_SupA(void* inner, const _140930670_Vec3& v, const _140930670_Vec3& dir) {
    _140930670_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _140930670_Vec3 _140930670_SupB(void* inner, const _140930670_Vec3& v, float dx, float dy, float dz) {
    _140930670_Vec3 d = { dx, dy, dz };
    _140930670_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
_140930670_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_171(_140930670_Vec3* out, _140930670_A* a, _140930670_B* b, const _140930670_Vec3* dir) {
    _140930670_Vec3 sA = _140930670_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140930670_Vec3 sB = _140930670_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_175

// @f4 0x140930820
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_176 {
struct SupportVector {
  float x, y, z;

  SupportVector(float x, float y, float z) : x(x), y(y), z(z) {}
  float dot(const SupportVector &v) const {
    const float projectedX = x * v.x;
    return projectedX + y * v.y + z * v.z;
  }
  SupportVector operator-() const { return SupportVector(-x, -y, -z); }
  SupportVector &operator+=(const SupportVector &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  SupportVector operator-(const SupportVector &v) const {
    return SupportVector(x - v.x, y - v.y, z - v.z);
  }
};

struct Capsule {
  unsigned type;
  SupportVector origin, axis;
  float axisLengthSquared, radius;
};
struct SweptCapsule {
  unsigned shapeType;
  Capsule capsule;
  SupportVector sweep;
};

extern SupportVector CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(const Capsule &capsule, const SupportVector &direction);

struct SweptBounds {
  SupportVector normal, minimum, maximum, edge[2];
};

SupportVector CombatMathUtilities_CalculateSupport_CombatMathUtilities_172(const SweptCapsule &swept,
                            const SweptBounds &bounds,
                            const SupportVector &direction) {
  SupportVector left = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(swept.capsule, direction);
  if (swept.sweep.dot(direction) > 0.0f)
    left += swept.sweep;

  const SupportVector opposite = -direction;
  SupportVector right(opposite.x > 0.0f ? bounds.maximum.x : bounds.minimum.x,
                      opposite.y > 0.0f ? bounds.maximum.y : bounds.minimum.y,
                      opposite.z > 0.0f ? bounds.maximum.z : bounds.minimum.z);

  for (unsigned i = 0; i < 2; ++i) {
    const SupportVector &edge = bounds.edge[i];
    const float projectedY = opposite.y * edge.y;
    if (opposite.x * edge.x + projectedY + opposite.z * edge.z > 0.0f)
      right += edge;
  }

  return left - right;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_176

// @f4 0x140930a60
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_177 {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Capsule {
  unsigned type;
  Point origin, axis;
  float axisLengthSquared, radius;
};
struct SweptCapsule {
  unsigned shapeType;
  Capsule capsule;
  Point sweep;
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(const Capsule &capsule, const Point &direction);

struct BoxAxis {
  float x, y, z;
  float w;
  operator Point() const { return Point(x, y, z); }
};
struct __declspec(align(16)) OrientedBox {
  BoxAxis origin;
  BoxAxis axes[3];
  Point center;
  float extents[3];
};

struct SweptOrientedBox {
  BoxAxis bounds[2];
  OrientedBox box;
  struct __declspec(align(16)) Edge {
    Point value;
  };
  Edge edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const OrientedBox &box, const Point &direction);

// src: support routines for the two component shapes and their directed edges
Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_173(const SweptCapsule &swept,
                                       const SweptOrientedBox &other,
                                       const Point &direction) {
  Point first;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(swept.capsule, direction);
    if (swept.sweep.dot(direction) > 0.0f)
      supportPoint += swept.sweep;
    first = supportPoint;
  }
  Point opposite(-direction.x, -direction.y, -direction.z);
  Point second;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(other.box, Point(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const Point &edge = other.edges[i].value;
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_177

// @f4 0x140930c70
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_178 {
struct _140930c70_Vec3 {
    float x, y, z;
};

struct _140930c70_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _140930c70_Vec3 v1;
};

struct _140930c70_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    _140930c70_Vec3 v1;
    _140930c70_Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_140930c70_Vec3* out, void* obj, const _140930c70_Vec3* dir);
}

static inline _140930c70_Vec3 _140930c70_SupA(void* inner, const _140930c70_Vec3& v, const _140930c70_Vec3& dir) {
    _140930c70_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _140930c70_Vec3 _140930c70_SupB(void* inner, const _140930c70_Vec3& v1, const _140930c70_Vec3& v2, float dx, float dy, float dz) {
    _140930c70_Vec3 d = { dx, dy, dz };
    _140930c70_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_140930c70_Vec3* GetNestedSupportDiff(_140930c70_Vec3* out, _140930c70_A* a, _140930c70_B* b, const _140930c70_Vec3* dir) {
    _140930c70_Vec3 sA = _140930c70_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140930c70_Vec3 sB = _140930c70_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_178

// @f4 0x140930e60
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_179 {
struct _140930e60_Vec3 {
    float x, y, z;
};

struct _140930e60_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _140930e60_Vec3 v1;
};

struct _140930e60_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    _140930e60_Vec3 v1;
    _140930e60_Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_140930e60_Vec3* out, void* obj, const _140930e60_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_140930e60_Vec3* out, void* obj, const _140930e60_Vec3* dir);
}

static inline _140930e60_Vec3 _140930e60_SupA(void* inner, const _140930e60_Vec3& v, const _140930e60_Vec3& dir) {
    _140930e60_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _140930e60_Vec3 _140930e60_SupB(void* inner, const _140930e60_Vec3& v1, const _140930e60_Vec3& v2, float dx, float dy, float dz) {
    _140930e60_Vec3 d = { dx, dy, dz };
    _140930e60_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_140930e60_Vec3* GetNestedSupportDiff(_140930e60_Vec3* out, _140930e60_A* a, _140930e60_B* b, const _140930e60_Vec3* dir) {
    _140930e60_Vec3 sA = _140930e60_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140930e60_Vec3 sB = _140930e60_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_179

// @f4 0x140931050
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_180 {
struct _140931050_Vec3 {
    float x, y, z;
};

struct _140931050_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _140931050_Vec3 v1;
};

struct _140931050_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    _140931050_Vec3 v1;
    _140931050_Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_140931050_Vec3* out, void* obj, const _140931050_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_140931050_Vec3* out, void* obj, const _140931050_Vec3* dir);
}

static inline _140931050_Vec3 _140931050_SupA(void* inner, const _140931050_Vec3& v, const _140931050_Vec3& dir) {
    _140931050_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _140931050_Vec3 _140931050_SupB(void* inner, const _140931050_Vec3& v1, const _140931050_Vec3& v2, float dx, float dy, float dz) {
    _140931050_Vec3 d = { dx, dy, dz };
    _140931050_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_140931050_Vec3* GetNestedSupportDiff(_140931050_Vec3* out, _140931050_A* a, _140931050_B* b, const _140931050_Vec3* dir) {
    _140931050_Vec3 sA = _140931050_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140931050_Vec3 sB = _140931050_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_180

// @f4 0x140931240
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_181 {
struct _140931240_Vec3 {
    float x, y, z;
};

struct _140931240_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _140931240_Vec3 v1;
};

struct _140931240_B {
    uint8_t pad00[0xc];
    _140931240_Vec3 c0c;
    _140931240_Vec3 v1;
    _140931240_Vec3 v2;
};

extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_140931240_Vec3* out, void* obj, const _140931240_Vec3* dir);

static inline _140931240_Vec3 _140931240_SupA(void* inner, const _140931240_Vec3& v, const _140931240_Vec3& dir) {
    _140931240_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&s, inner, &dir);
    float d = v.x * dir.x;
    d += v.y * dir.y;
    d += v.z * dir.z;
    if (d > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _140931240_Vec3 _140931240_SupB(const _140931240_B* b, float dx, float dy, float dz) {
    _140931240_Vec3 s = b->c0c;
    float d1 = b->v1.y * dy;
    d1 += b->v1.x * dx;
    d1 += b->v1.z * dz;
    if (d1 > 0.0f) {
        s.x += b->v1.x;
        s.y += b->v1.y;
        s.z += b->v1.z;
    }
    float d2 = b->v2.y * dy;
    d2 += b->v2.x * dx;
    d2 += b->v2.z * dz;
    if (d2 > 0.0f) {
        s.x += b->v2.x;
        s.y += b->v2.y;
        s.z += b->v2.z;
    }
    return s;
}

// Returns support vertex difference between translated shape A and two-extent box B.
// src: reasoned name
_140931240_Vec3* SupportDiff(_140931240_Vec3* out, _140931240_A* a, const _140931240_B* b, const _140931240_Vec3* dir) {
    _140931240_Vec3 sA = _140931240_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140931240_Vec3 sB = _140931240_SupB(b, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_181

// @f4 0x140931640
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_183 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    uint32_t baseShape[9];
    Vec3 sweep1;
};
struct ShapeB {
    uint64_t headerData[1];
    AABB box;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs aabb(s1))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3 negDir = -dir;
    Vec3 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_183

// @f4 0x140931830
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_184 {
struct _140931830_Vec3 {
    float x, y, z;
};

struct _140931830_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _140931830_Vec3 ext;
};

struct _140931830_B {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _140931830_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_140931830_Vec3* out, void* obj, const _140931830_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(_140931830_Vec3* out, void* obj, const _140931830_Vec3* dir);
}

static inline _140931830_Vec3 _140931830_SupA(void* inner, const _140931830_Vec3& v, const _140931830_Vec3& dir) {
    _140931830_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _140931830_Vec3 _140931830_SupB(void* inner, const _140931830_Vec3& v, float dx, float dy, float dz) {
    _140931830_Vec3 d = { dx, dy, dz };
    _140931830_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
_140931830_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_180(_140931830_Vec3* out, _140931830_A* a, _140931830_B* b, const _140931830_Vec3* dir) {
    _140931830_Vec3 sA = _140931830_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140931830_Vec3 sB = _140931830_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_184

// @f4 0x1409319e0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_185 {
struct _1409319e0_Vec3 {
    float x, y, z;
};

struct _1409319e0_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _1409319e0_Vec3 ext;
};

struct _1409319e0_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _1409319e0_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_1409319e0_Vec3* out, void* obj, const _1409319e0_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_1409319e0_Vec3* out, void* obj, const _1409319e0_Vec3* dir);
}

static inline _1409319e0_Vec3 _1409319e0_SupA(void* inner, const _1409319e0_Vec3& v, const _1409319e0_Vec3& dir) {
    _1409319e0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _1409319e0_Vec3 _1409319e0_SupB(void* inner, const _1409319e0_Vec3& v, float dx, float dy, float dz) {
    _1409319e0_Vec3 d = { dx, dy, dz };
    _1409319e0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
_1409319e0_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_181(_1409319e0_Vec3* out, _1409319e0_A* a, _1409319e0_B* b, const _1409319e0_Vec3* dir) {
    _1409319e0_Vec3 sA = _1409319e0_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _1409319e0_Vec3 sB = _1409319e0_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_185

// @f4 0x140931b90
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_186 {
struct _140931b90_Vec3 {
    float x, y, z;
};

struct _140931b90_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _140931b90_Vec3 ext;
};

struct _140931b90_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _140931b90_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_140931b90_Vec3* out, void* obj, const _140931b90_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_140931b90_Vec3* out, void* obj, const _140931b90_Vec3* dir);
}

static inline _140931b90_Vec3 _140931b90_SupA(void* inner, const _140931b90_Vec3& v, const _140931b90_Vec3& dir) {
    _140931b90_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _140931b90_Vec3 _140931b90_SupB(void* inner, const _140931b90_Vec3& v, float dx, float dy, float dz) {
    _140931b90_Vec3 d = { dx, dy, dz };
    _140931b90_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
_140931b90_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_182(_140931b90_Vec3* out, _140931b90_A* a, _140931b90_B* b, const _140931b90_Vec3* dir) {
    _140931b90_Vec3 sA = _140931b90_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140931b90_Vec3 sB = _140931b90_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_186

// @f4 0x140931d40
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_187 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    uint32_t baseShape[9];
    Vec3 sweep1;
};
struct ShapeB {
    uint64_t headerData[1];
    Point base;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = base.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs point(s1))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3 negDir = -dir;
    Vec3 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_187

// @f4 0x140931ed0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_188 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    uint32_t baseShape[9];
    Vec3 sweep1;
};
struct ShapeB {
    uint32_t headerData[1];
    AABB box;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs aabb(s0))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3 negDir = -dir;
    Vec3 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_188

// @f4 0x140931ff0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_189 {
struct _140931ff0_Vec3 {
    float x, y, z;
};

struct _140931ff0_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _140931ff0_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_140931ff0_Vec3* out, void* obj, const _140931ff0_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(_140931ff0_Vec3* out, void* obj, const _140931ff0_Vec3* dir);
}

static inline _140931ff0_Vec3 _140931ff0_SupA(void* inner, const _140931ff0_Vec3& v, const _140931ff0_Vec3& dir) {
    _140931ff0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_140931ff0_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_185(_140931ff0_Vec3* out, _140931ff0_A* a, void* b, const _140931ff0_Vec3* dir) {
    _140931ff0_Vec3 sA = _140931ff0_SupA(a->inner, a->ext, *dir);
    _140931ff0_Vec3 sB;
    {
        _140931ff0_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_189

// @f4 0x140932120
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_190 {
struct _140932120_Vec3 {
    float x, y, z;
};

struct _140932120_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _140932120_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_140932120_Vec3* out, void* obj, const _140932120_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_140932120_Vec3* out, void* obj, const _140932120_Vec3* dir);
}

static inline _140932120_Vec3 _140932120_SupA(void* inner, const _140932120_Vec3& v, const _140932120_Vec3& dir) {
    _140932120_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_140932120_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_186(_140932120_Vec3* out, _140932120_A* a, void* b, const _140932120_Vec3* dir) {
    _140932120_Vec3 sA = _140932120_SupA(a->inner, a->ext, *dir);
    _140932120_Vec3 sB;
    {
        _140932120_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_190

// @f4 0x140932250
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_191 {
struct _140932250_Vec3 {
    float x, y, z;
};

struct _140932250_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _140932250_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_140932250_Vec3* out, void* obj, const _140932250_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_140932250_Vec3* out, void* obj, const _140932250_Vec3* dir);
}

static inline _140932250_Vec3 _140932250_SupA(void* inner, const _140932250_Vec3& v, const _140932250_Vec3& dir) {
    _140932250_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_140932250_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_187(_140932250_Vec3* out, _140932250_A* a, void* b, const _140932250_Vec3* dir) {
    _140932250_Vec3 sA = _140932250_SupA(a->inner, a->ext, *dir);
    _140932250_Vec3 sB;
    {
        _140932250_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_191

// @f4 0x140932380
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_192 {
struct _140932380_Vec3 {
    float x, y, z;
};

struct _140932380_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _140932380_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_140932380_Vec3* out, void* obj, const _140932380_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_140932380_Vec3* out, void* obj, const _140932380_Vec3* dir);
}

static inline _140932380_Vec3 _140932380_SupA(void* inner, const _140932380_Vec3& v, const _140932380_Vec3& dir) {
    _140932380_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_140932380_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_188(_140932380_Vec3* out, _140932380_A* a, void* b, const _140932380_Vec3* dir) {
    _140932380_Vec3 sA = _140932380_SupA(a->inner, a->ext, *dir);
    _140932380_Vec3 sB;
    {
        _140932380_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_192

// @f4 0x1409324b0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_193 {
struct Capsule { char m_data[0x24]; };
struct SweptShapeCapsule { int m_shapeType; Capsule mShape; NiPoint3 mTranslation; };
struct Point { int m_pad; NiPoint3 m_Point; };

void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(NiPoint3* result, const Capsule* shape, const NiPoint3* direction);

// CombatMathUtilities::CalculateSupport<SweptShape<Capsule>, Point>  // src: PDB 1.10.155
NiPoint3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_189(NiPoint3* result, const SweptShapeCapsule* arShape1, const Point* arShape2, const NiPoint3* arDirection)
{
    NiPoint3 support1;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&support1, &arShape1->mShape, arDirection);

    float dot = arShape1->mTranslation.y * arDirection->y
              + arShape1->mTranslation.x * arDirection->x
              + arShape1->mTranslation.z * arDirection->z;

    if (dot > 0.0f)
    {
        support1.x += arShape1->mTranslation.x;
        support1.y += arShape1->mTranslation.y;
        support1.z += arShape1->mTranslation.z;
    }

    NiPoint3 delta;
    delta.x = support1.x - arShape2->m_Point.x;
    delta.y = support1.y - arShape2->m_Point.y;
    delta.z = support1.z - arShape2->m_Point.z;

    result->x = delta.x;
    result->y = delta.y;
    result->z = delta.z;
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_193

// @f4 0x140932570
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_194 {
// src: reasoned name. Three floats.
struct Float3 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

// src: reasoned name. A shape with a part at +4 and a direction at +0x3c.
struct DirectedShape3c {
    uint32_t unk00;      // 00
    char part[0x38];     // 04
    Float3 direction;    // 3C
};

Float3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone(Float3* result, void* part, const Float3* along);  // the part's extreme point along the vector

// src: reasoned name (one instance of a template). The shape's extreme point along the vector: the part's own, moved
// by the direction when the direction points along the vector.
Float3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_190(Float3* result, void* object, const Float3* along)
{
    DirectedShape3c* shape = static_cast<DirectedShape3c*>(object);
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone(result, shape->part, along);
    if (shape->direction.x * along->x + shape->direction.y * along->y + shape->direction.z * along->z > 0.0f) {
        result->x += shape->direction.x;
        result->y += shape->direction.y;
        result->z += shape->direction.z;
    }
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_194

// @f4 0x140932600
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_195 {
struct _140932600_Vec3 {
    float x, y, z;
};

struct _140932600_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _140932600_Vec3 ext;
};

struct _140932600_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _140932600_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_140932600_Vec3* out, void* obj, const _140932600_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_140932600_Vec3* out, void* obj, const _140932600_Vec3* dir);
}

static inline _140932600_Vec3 _140932600_SupA(void* inner, const _140932600_Vec3& v, const _140932600_Vec3& dir) {
    _140932600_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _140932600_Vec3 _140932600_SupB(void* inner, const _140932600_Vec3& v, float dx, float dy, float dz) {
    _140932600_Vec3 d = { dx, dy, dz };
    _140932600_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
_140932600_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_191(_140932600_Vec3* out, _140932600_A* a, _140932600_B* b, const _140932600_Vec3* dir) {
    _140932600_Vec3 sA = _140932600_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140932600_Vec3 sB = _140932600_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_195

// @f4 0x1409327b0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_196 {
struct SupportVector {
  float x, y, z;

  SupportVector(float x, float y, float z) : x(x), y(y), z(z) {}
  float dot(const SupportVector &v) const {
    const float projectedX = x * v.x;
    return projectedX + y * v.y + z * v.z;
  }
  SupportVector operator-() const { return SupportVector(-x, -y, -z); }
  SupportVector &operator+=(const SupportVector &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  SupportVector operator-(const SupportVector &v) const {
    return SupportVector(x - v.x, y - v.y, z - v.z);
  }
};

struct ConeAxisSegment {
  SupportVector origin;
  SupportVector axis;
};

struct TruncatedCone {
  unsigned shapeType;
  ConeAxisSegment segment;
  float axisLength;
  float baseRadius, topRadius;
};

struct SweptCone {
  unsigned shapeType;
  TruncatedCone cone;
  SupportVector sweep;
};

extern SupportVector CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(const TruncatedCone &cone, const SupportVector &direction);

struct SweptBounds {
  SupportVector normal, minimum, maximum, edge[2];
};

SupportVector CombatMathUtilities_CalculateSupport_CombatMathUtilities_192(const SweptCone &swept,
                            const SweptBounds &bounds,
                            const SupportVector &direction) {
  SupportVector left = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(swept.cone, direction);
  if (swept.sweep.dot(direction) > 0.0f)
    left += swept.sweep;

  const SupportVector opposite = -direction;
  SupportVector right(opposite.x > 0.0f ? bounds.maximum.x : bounds.minimum.x,
                      opposite.y > 0.0f ? bounds.maximum.y : bounds.minimum.y,
                      opposite.z > 0.0f ? bounds.maximum.z : bounds.minimum.z);

  for (unsigned i = 0; i < 2; ++i) {
    const SupportVector &edge = bounds.edge[i];
    const float projectedY = opposite.y * edge.y;
    if (opposite.x * edge.x + projectedY + opposite.z * edge.z > 0.0f)
      right += edge;
  }

  return left - right;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_196

// @f4 0x1409329f0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_197 {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct ConeAxisSegment {
  Point origin;
  Point axis;
};

struct TruncatedCone {
  unsigned shapeType;
  ConeAxisSegment segment;
  float axisLength;
  float baseRadius, topRadius;
};

struct SweptCone {
  unsigned shapeType;
  TruncatedCone cone;
  Point sweep;
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(const TruncatedCone &cone, const Point &direction);

struct BoxAxis {
  float x, y, z;
  float w;
  operator Point() const { return Point(x, y, z); }
};
struct __declspec(align(16)) OrientedBox {
  BoxAxis origin;
  BoxAxis axes[3];
  Point center;
  float extents[3];
};

struct SweptOrientedBox {
  BoxAxis bounds[2];
  OrientedBox box;
  struct __declspec(align(16)) Edge {
    Point value;
  };
  Edge edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const OrientedBox &box, const Point &direction);

// src: support routines for the two component shapes and their directed edges
Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_193(const SweptCone &swept,
                                       const SweptOrientedBox &other,
                                       const Point &direction) {
  Point first;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(swept.cone, direction);
    if (swept.sweep.dot(direction) > 0.0f)
      supportPoint += swept.sweep;
    first = supportPoint;
  }
  Point opposite(-direction.x, -direction.y, -direction.z);
  Point second;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(other.box, Point(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const Point &edge = other.edges[i].value;
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_197

// @f4 0x140932c00
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_198 {
struct _140932c00_Vec3 {
    float x, y, z;
};

struct _140932c00_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _140932c00_Vec3 v1;
};

struct _140932c00_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    _140932c00_Vec3 v1;
    _140932c00_Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_140932c00_Vec3* out, void* obj, const _140932c00_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_140932c00_Vec3* out, void* obj, const _140932c00_Vec3* dir);
}

static inline _140932c00_Vec3 _140932c00_SupA(void* inner, const _140932c00_Vec3& v, const _140932c00_Vec3& dir) {
    _140932c00_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _140932c00_Vec3 _140932c00_SupB(void* inner, const _140932c00_Vec3& v1, const _140932c00_Vec3& v2, float dx, float dy, float dz) {
    _140932c00_Vec3 d = { dx, dy, dz };
    _140932c00_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_140932c00_Vec3* GetNestedSupportDiff(_140932c00_Vec3* out, _140932c00_A* a, _140932c00_B* b, const _140932c00_Vec3* dir) {
    _140932c00_Vec3 sA = _140932c00_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140932c00_Vec3 sB = _140932c00_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_198

// @f4 0x140932df0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_199 {
struct _140932df0_Vec3 {
    float x, y, z;
};

struct _140932df0_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _140932df0_Vec3 v1;
};

struct _140932df0_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    _140932df0_Vec3 v1;
    _140932df0_Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_140932df0_Vec3* out, void* obj, const _140932df0_Vec3* dir);
}

static inline _140932df0_Vec3 _140932df0_SupA(void* inner, const _140932df0_Vec3& v, const _140932df0_Vec3& dir) {
    _140932df0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _140932df0_Vec3 _140932df0_SupB(void* inner, const _140932df0_Vec3& v1, const _140932df0_Vec3& v2, float dx, float dy, float dz) {
    _140932df0_Vec3 d = { dx, dy, dz };
    _140932df0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_140932df0_Vec3* GetNestedSupportDiff(_140932df0_Vec3* out, _140932df0_A* a, _140932df0_B* b, const _140932df0_Vec3* dir) {
    _140932df0_Vec3 sA = _140932df0_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140932df0_Vec3 sB = _140932df0_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_199

// @f4 0x140932fe0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_200 {
struct _140932fe0_Vec3 {
    float x, y, z;
};

struct _140932fe0_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _140932fe0_Vec3 v1;
};

struct _140932fe0_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    _140932fe0_Vec3 v1;
    _140932fe0_Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_140932fe0_Vec3* out, void* obj, const _140932fe0_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_140932fe0_Vec3* out, void* obj, const _140932fe0_Vec3* dir);
}

static inline _140932fe0_Vec3 _140932fe0_SupA(void* inner, const _140932fe0_Vec3& v, const _140932fe0_Vec3& dir) {
    _140932fe0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _140932fe0_Vec3 _140932fe0_SupB(void* inner, const _140932fe0_Vec3& v1, const _140932fe0_Vec3& v2, float dx, float dy, float dz) {
    _140932fe0_Vec3 d = { dx, dy, dz };
    _140932fe0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_140932fe0_Vec3* GetNestedSupportDiff(_140932fe0_Vec3* out, _140932fe0_A* a, _140932fe0_B* b, const _140932fe0_Vec3* dir) {
    _140932fe0_Vec3 sA = _140932fe0_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140932fe0_Vec3 sB = _140932fe0_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_200

// @f4 0x1409331d0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_201 {
struct _1409331d0_Vec3 {
    float x, y, z;
};

struct _1409331d0_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _1409331d0_Vec3 v1;
};

struct _1409331d0_B {
    uint8_t pad00[0xc];
    _1409331d0_Vec3 c0c;
    _1409331d0_Vec3 v1;
    _1409331d0_Vec3 v2;
};

extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_1409331d0_Vec3* out, void* obj, const _1409331d0_Vec3* dir);

static inline _1409331d0_Vec3 _1409331d0_SupA(void* inner, const _1409331d0_Vec3& v, const _1409331d0_Vec3& dir) {
    _1409331d0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&s, inner, &dir);
    float d = v.x * dir.x;
    d += v.y * dir.y;
    d += v.z * dir.z;
    if (d > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _1409331d0_Vec3 _1409331d0_SupB(const _1409331d0_B* b, float dx, float dy, float dz) {
    _1409331d0_Vec3 s = b->c0c;
    float d1 = b->v1.y * dy;
    d1 += b->v1.x * dx;
    d1 += b->v1.z * dz;
    if (d1 > 0.0f) {
        s.x += b->v1.x;
        s.y += b->v1.y;
        s.z += b->v1.z;
    }
    float d2 = b->v2.y * dy;
    d2 += b->v2.x * dx;
    d2 += b->v2.z * dz;
    if (d2 > 0.0f) {
        s.x += b->v2.x;
        s.y += b->v2.y;
        s.z += b->v2.z;
    }
    return s;
}

// Returns support vertex difference between translated shape A and two-extent box B.
// src: reasoned name
_1409331d0_Vec3* SupportDiff(_1409331d0_Vec3* out, _1409331d0_A* a, const _1409331d0_B* b, const _1409331d0_Vec3* dir) {
    _1409331d0_Vec3 sA = _1409331d0_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _1409331d0_Vec3 sB = _1409331d0_SupB(b, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_201

// @f4 0x1409335d0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_203 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    uint32_t baseShape[10];
    Vec3 sweep1;
};
struct ShapeB {
    uint32_t headerData[2];
    AABB box;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs aabb(s1))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3 negDir = -dir;
    Vec3 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_203

// @f4 0x1409337c0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_204 {
struct _1409337c0_Vec3 {
    float x, y, z;
};

struct _1409337c0_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _1409337c0_Vec3 ext;
};

struct _1409337c0_B {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _1409337c0_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_1409337c0_Vec3* out, void* obj, const _1409337c0_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(_1409337c0_Vec3* out, void* obj, const _1409337c0_Vec3* dir);
}

static inline _1409337c0_Vec3 _1409337c0_SupA(void* inner, const _1409337c0_Vec3& v, const _1409337c0_Vec3& dir) {
    _1409337c0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _1409337c0_Vec3 _1409337c0_SupB(void* inner, const _1409337c0_Vec3& v, float dx, float dy, float dz) {
    _1409337c0_Vec3 d = { dx, dy, dz };
    _1409337c0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
_1409337c0_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_200(_1409337c0_Vec3* out, _1409337c0_A* a, _1409337c0_B* b, const _1409337c0_Vec3* dir) {
    _1409337c0_Vec3 sA = _1409337c0_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _1409337c0_Vec3 sB = _1409337c0_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_204

// @f4 0x140933970
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_205 {
struct _140933970_Vec3 {
    float x, y, z;
};

struct _140933970_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _140933970_Vec3 ext;
};

struct _140933970_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _140933970_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_140933970_Vec3* out, void* obj, const _140933970_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_140933970_Vec3* out, void* obj, const _140933970_Vec3* dir);
}

static inline _140933970_Vec3 _140933970_SupA(void* inner, const _140933970_Vec3& v, const _140933970_Vec3& dir) {
    _140933970_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _140933970_Vec3 _140933970_SupB(void* inner, const _140933970_Vec3& v, float dx, float dy, float dz) {
    _140933970_Vec3 d = { dx, dy, dz };
    _140933970_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
_140933970_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_201(_140933970_Vec3* out, _140933970_A* a, _140933970_B* b, const _140933970_Vec3* dir) {
    _140933970_Vec3 sA = _140933970_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140933970_Vec3 sB = _140933970_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_205

// @f4 0x140933b20
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_206 {
struct _140933b20_Vec3 {
    float x, y, z;
};

struct _140933b20_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _140933b20_Vec3 ext;
};

struct _140933b20_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _140933b20_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_140933b20_Vec3* out, void* obj, const _140933b20_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_140933b20_Vec3* out, void* obj, const _140933b20_Vec3* dir);
}

static inline _140933b20_Vec3 _140933b20_SupA(void* inner, const _140933b20_Vec3& v, const _140933b20_Vec3& dir) {
    _140933b20_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _140933b20_Vec3 _140933b20_SupB(void* inner, const _140933b20_Vec3& v, float dx, float dy, float dz) {
    _140933b20_Vec3 d = { dx, dy, dz };
    _140933b20_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
_140933b20_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_202(_140933b20_Vec3* out, _140933b20_A* a, _140933b20_B* b, const _140933b20_Vec3* dir) {
    _140933b20_Vec3 sA = _140933b20_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140933b20_Vec3 sB = _140933b20_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_206

// @f4 0x140933cd0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_207 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    uint32_t baseShape[10];
    Vec3 sweep1;
};
struct ShapeB {
    uint32_t headerData[2];
    Point base;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = base.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs point(s1))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3 negDir = -dir;
    Vec3 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_207

// @f4 0x140933e60
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_208 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    uint32_t baseShape[10];
    Vec3 sweep1;
};
struct ShapeB {
    uint32_t headerData[1];
    AABB box;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs aabb(s0))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3 negDir = -dir;
    Vec3 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_208

// @f4 0x140933f80
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_209 {
struct _140933f80_Vec3 {
    float x, y, z;
};

struct _140933f80_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _140933f80_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_140933f80_Vec3* out, void* obj, const _140933f80_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(_140933f80_Vec3* out, void* obj, const _140933f80_Vec3* dir);
}

static inline _140933f80_Vec3 _140933f80_SupA(void* inner, const _140933f80_Vec3& v, const _140933f80_Vec3& dir) {
    _140933f80_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_140933f80_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_205(_140933f80_Vec3* out, _140933f80_A* a, void* b, const _140933f80_Vec3* dir) {
    _140933f80_Vec3 sA = _140933f80_SupA(a->inner, a->ext, *dir);
    _140933f80_Vec3 sB;
    {
        _140933f80_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_209

// @f4 0x1409340b0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_210 {
struct _1409340b0_Vec3 {
    float x, y, z;
};

struct _1409340b0_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _1409340b0_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_1409340b0_Vec3* out, void* obj, const _1409340b0_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_1409340b0_Vec3* out, void* obj, const _1409340b0_Vec3* dir);
}

static inline _1409340b0_Vec3 _1409340b0_SupA(void* inner, const _1409340b0_Vec3& v, const _1409340b0_Vec3& dir) {
    _1409340b0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_1409340b0_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_206(_1409340b0_Vec3* out, _1409340b0_A* a, void* b, const _1409340b0_Vec3* dir) {
    _1409340b0_Vec3 sA = _1409340b0_SupA(a->inner, a->ext, *dir);
    _1409340b0_Vec3 sB;
    {
        _1409340b0_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_210

// @f4 0x1409341e0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_211 {
struct _1409341e0_Vec3 {
    float x, y, z;
};

struct _1409341e0_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _1409341e0_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_1409341e0_Vec3* out, void* obj, const _1409341e0_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_1409341e0_Vec3* out, void* obj, const _1409341e0_Vec3* dir);
}

static inline _1409341e0_Vec3 _1409341e0_SupA(void* inner, const _1409341e0_Vec3& v, const _1409341e0_Vec3& dir) {
    _1409341e0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_1409341e0_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_207(_1409341e0_Vec3* out, _1409341e0_A* a, void* b, const _1409341e0_Vec3* dir) {
    _1409341e0_Vec3 sA = _1409341e0_SupA(a->inner, a->ext, *dir);
    _1409341e0_Vec3 sB;
    {
        _1409341e0_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_211

// @f4 0x140934310
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_212 {
struct _140934310_Vec3 {
    float x, y, z;
};

struct _140934310_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _140934310_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_140934310_Vec3* out, void* obj, const _140934310_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_140934310_Vec3* out, void* obj, const _140934310_Vec3* dir);
}

static inline _140934310_Vec3 _140934310_SupA(void* inner, const _140934310_Vec3& v, const _140934310_Vec3& dir) {
    _140934310_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_140934310_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_208(_140934310_Vec3* out, _140934310_A* a, void* b, const _140934310_Vec3* dir) {
    _140934310_Vec3 sA = _140934310_SupA(a->inner, a->ext, *dir);
    _140934310_Vec3 sB;
    {
        _140934310_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_212

// @f4 0x140934440
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_213 {
struct Vec3
{
    float x;
    float y;
    float z;
};

struct AInner
{
    char pad[0x28];
};

struct A
{
    char pad[4];
    AInner inner;
    float vx;
    float vy;
    float vz;
};

struct B
{
    float pad;
    float x;
    float y;
    float z;
};

void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(Vec3* out, AInner* a, const Vec3* dir);

Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_209(Vec3* result, A* a, B* b, const Vec3* dir)
{
    Vec3 local;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&local, &a->inner, dir);

    float dot = a->vy * dir->y + a->vx * dir->x + a->vz * dir->z;

    if (dot > 0.0f)
    {
        local.x += a->vx;
        local.y += a->vy;
        local.z += a->vz;
    }

    Vec3 tmp;
    tmp.x = local.x - b->x;
    tmp.y = local.y - b->y;
    tmp.z = local.z - b->z;
    *result = tmp;
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_213

// @f4 0x140934500
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_214 {
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}

    float Dot(const NiPoint3& rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }

    NiPoint3& operator+=(const NiPoint3& rhs)
    {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
};

// Inner convex shape swept along an offset (0x30 bytes).
struct SweptCore
{
    uint32_t unk00;
    uint8_t core[0x20];
    NiPoint3 offset;
};

struct SweptShape
{
    uint32_t unk00;
    SweptCore inner;
    NiPoint3 offset;
};

NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace(const SweptCore& shape, const NiPoint3& direction);

// Support point in a direction: the inner shape's, moved by the offset when it faces that direction.
NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_210(const SweptShape& shape, const NiPoint3& direction)
{
    NiPoint3 support = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace(shape.inner, direction);
    if (shape.offset.Dot(direction) > 0.0f)
        support += shape.offset;
    return support;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_214

// @f4 0x140934590
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_215 {
struct _140934590_Vec3 {
    float x, y, z;
};

struct _140934590_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _140934590_Vec3 ext;
};

struct _140934590_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _140934590_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_140934590_Vec3* out, void* obj, const _140934590_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_140934590_Vec3* out, void* obj, const _140934590_Vec3* dir);
}

static inline _140934590_Vec3 _140934590_SupA(void* inner, const _140934590_Vec3& v, const _140934590_Vec3& dir) {
    _140934590_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _140934590_Vec3 _140934590_SupB(void* inner, const _140934590_Vec3& v, float dx, float dy, float dz) {
    _140934590_Vec3 d = { dx, dy, dz };
    _140934590_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
_140934590_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_211(_140934590_Vec3* out, _140934590_A* a, _140934590_B* b, const _140934590_Vec3* dir) {
    _140934590_Vec3 sA = _140934590_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140934590_Vec3 sB = _140934590_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_215

// @f4 0x140934740
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_216 {
struct SupportVector {
  float x, y, z;

  SupportVector(float x, float y, float z) : x(x), y(y), z(z) {}
  float dot(const SupportVector &v) const {
    const float projectedX = x * v.x;
    return projectedX + y * v.y + z * v.z;
  }
  SupportVector operator-() const { return SupportVector(-x, -y, -z); }
  SupportVector &operator+=(const SupportVector &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  SupportVector operator-(const SupportVector &v) const {
    return SupportVector(x - v.x, y - v.y, z - v.z);
  }
};

struct Plane {
  unsigned type;
  SupportVector normal;
  float planeConstant;
  SupportVector origin;
};
struct SweptPlane {
  unsigned shapeType;
  Plane plane;
  SupportVector sweep;
};

extern SupportVector CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(const Plane &plane, const SupportVector &direction);

struct SweptBounds {
  SupportVector normal, minimum, maximum, edge[2];
};

SupportVector CombatMathUtilities_CalculateSupport_CombatMathUtilities_212(const SweptPlane &swept,
                            const SweptBounds &bounds,
                            const SupportVector &direction) {
  SupportVector left = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(swept.plane, direction);
  if (swept.sweep.dot(direction) > 0.0f)
    left += swept.sweep;

  const SupportVector opposite = -direction;
  SupportVector right(opposite.x > 0.0f ? bounds.maximum.x : bounds.minimum.x,
                      opposite.y > 0.0f ? bounds.maximum.y : bounds.minimum.y,
                      opposite.z > 0.0f ? bounds.maximum.z : bounds.minimum.z);

  for (unsigned i = 0; i < 2; ++i) {
    const SupportVector &edge = bounds.edge[i];
    const float projectedY = opposite.y * edge.y;
    if (opposite.x * edge.x + projectedY + opposite.z * edge.z > 0.0f)
      right += edge;
  }

  return left - right;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_216

// @f4 0x140934980
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_217 {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Plane {
  unsigned type;
  Point normal;
  float planeConstant;
  Point origin;
};
struct SweptPlane {
  unsigned shapeType;
  Plane plane;
  Point sweep;
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(const Plane &plane, const Point &direction);

struct BoxAxis {
  float x, y, z;
  float w;
  operator Point() const { return Point(x, y, z); }
};
struct __declspec(align(16)) OrientedBox {
  BoxAxis origin;
  BoxAxis axes[3];
  Point center;
  float extents[3];
};

struct SweptOrientedBox {
  BoxAxis bounds[2];
  OrientedBox box;
  struct __declspec(align(16)) Edge {
    Point value;
  };
  Edge edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const OrientedBox &box, const Point &direction);

// src: support routines for the two component shapes and their directed edges
Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_213(const SweptPlane &swept,
                                       const SweptOrientedBox &other,
                                       const Point &direction) {
  Point first;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(swept.plane, direction);
    if (swept.sweep.dot(direction) > 0.0f)
      supportPoint += swept.sweep;
    first = supportPoint;
  }
  Point opposite(-direction.x, -direction.y, -direction.z);
  Point second;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(other.box, Point(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const Point &edge = other.edges[i].value;
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_217

// @f4 0x140934b90
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_218 {
struct _140934b90_Vec3 {
    float x, y, z;
};

struct _140934b90_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _140934b90_Vec3 v1;
};

struct _140934b90_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    _140934b90_Vec3 v1;
    _140934b90_Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_140934b90_Vec3* out, void* obj, const _140934b90_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_140934b90_Vec3* out, void* obj, const _140934b90_Vec3* dir);
}

static inline _140934b90_Vec3 _140934b90_SupA(void* inner, const _140934b90_Vec3& v, const _140934b90_Vec3& dir) {
    _140934b90_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _140934b90_Vec3 _140934b90_SupB(void* inner, const _140934b90_Vec3& v1, const _140934b90_Vec3& v2, float dx, float dy, float dz) {
    _140934b90_Vec3 d = { dx, dy, dz };
    _140934b90_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_140934b90_Vec3* GetNestedSupportDiff(_140934b90_Vec3* out, _140934b90_A* a, _140934b90_B* b, const _140934b90_Vec3* dir) {
    _140934b90_Vec3 sA = _140934b90_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140934b90_Vec3 sB = _140934b90_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_218

// @f4 0x140934d80
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_219 {
struct _140934d80_Vec3 {
    float x, y, z;
};

struct _140934d80_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _140934d80_Vec3 v1;
};

struct _140934d80_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    _140934d80_Vec3 v1;
    _140934d80_Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_140934d80_Vec3* out, void* obj, const _140934d80_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_140934d80_Vec3* out, void* obj, const _140934d80_Vec3* dir);
}

static inline _140934d80_Vec3 _140934d80_SupA(void* inner, const _140934d80_Vec3& v, const _140934d80_Vec3& dir) {
    _140934d80_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _140934d80_Vec3 _140934d80_SupB(void* inner, const _140934d80_Vec3& v1, const _140934d80_Vec3& v2, float dx, float dy, float dz) {
    _140934d80_Vec3 d = { dx, dy, dz };
    _140934d80_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_140934d80_Vec3* GetNestedSupportDiff(_140934d80_Vec3* out, _140934d80_A* a, _140934d80_B* b, const _140934d80_Vec3* dir) {
    _140934d80_Vec3 sA = _140934d80_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140934d80_Vec3 sB = _140934d80_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_219

// @f4 0x140934f70
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_220 {
struct _140934f70_Vec3 {
    float x, y, z;
};

struct _140934f70_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _140934f70_Vec3 v1;
};

struct _140934f70_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    _140934f70_Vec3 v1;
    _140934f70_Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_140934f70_Vec3* out, void* obj, const _140934f70_Vec3* dir);
}

static inline _140934f70_Vec3 _140934f70_SupA(void* inner, const _140934f70_Vec3& v, const _140934f70_Vec3& dir) {
    _140934f70_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _140934f70_Vec3 _140934f70_SupB(void* inner, const _140934f70_Vec3& v1, const _140934f70_Vec3& v2, float dx, float dy, float dz) {
    _140934f70_Vec3 d = { dx, dy, dz };
    _140934f70_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_140934f70_Vec3* GetNestedSupportDiff(_140934f70_Vec3* out, _140934f70_A* a, _140934f70_B* b, const _140934f70_Vec3* dir) {
    _140934f70_Vec3 sA = _140934f70_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140934f70_Vec3 sB = _140934f70_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_220

// @f4 0x140935160
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_221 {
struct _140935160_Vec3 {
    float x, y, z;
};

struct _140935160_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _140935160_Vec3 v1;
};

struct _140935160_B {
    uint8_t pad00[0xc];
    _140935160_Vec3 c0c;
    _140935160_Vec3 v1;
    _140935160_Vec3 v2;
};

extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_140935160_Vec3* out, void* obj, const _140935160_Vec3* dir);

static inline _140935160_Vec3 _140935160_SupA(void* inner, const _140935160_Vec3& v, const _140935160_Vec3& dir) {
    _140935160_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&s, inner, &dir);
    float d = v.x * dir.x;
    d += v.y * dir.y;
    d += v.z * dir.z;
    if (d > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _140935160_Vec3 _140935160_SupB(const _140935160_B* b, float dx, float dy, float dz) {
    _140935160_Vec3 s = b->c0c;
    float d1 = b->v1.y * dy;
    d1 += b->v1.x * dx;
    d1 += b->v1.z * dz;
    if (d1 > 0.0f) {
        s.x += b->v1.x;
        s.y += b->v1.y;
        s.z += b->v1.z;
    }
    float d2 = b->v2.y * dy;
    d2 += b->v2.x * dx;
    d2 += b->v2.z * dz;
    if (d2 > 0.0f) {
        s.x += b->v2.x;
        s.y += b->v2.y;
        s.z += b->v2.z;
    }
    return s;
}

// Returns support vertex difference between translated shape A and two-extent box B.
// src: reasoned name
_140935160_Vec3* SupportDiff(_140935160_Vec3* out, _140935160_A* a, const _140935160_B* b, const _140935160_Vec3* dir) {
    _140935160_Vec3 sA = _140935160_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140935160_Vec3 sB = _140935160_SupB(b, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_221

// @f4 0x140935560
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_223 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    uint32_t baseShape[8];
    Vec3 sweep1;
};
struct ShapeB {
    uint32_t headerData[2];
    AABB box;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs aabb(s1))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3 negDir = -dir;
    Vec3 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_223

// @f4 0x140935750
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_224 {
struct _140935750_Vec3 {
    float x, y, z;
};

struct _140935750_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _140935750_Vec3 ext;
};

struct _140935750_B {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    _140935750_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_140935750_Vec3* out, void* obj, const _140935750_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(_140935750_Vec3* out, void* obj, const _140935750_Vec3* dir);
}

static inline _140935750_Vec3 _140935750_SupA(void* inner, const _140935750_Vec3& v, const _140935750_Vec3& dir) {
    _140935750_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _140935750_Vec3 _140935750_SupB(void* inner, const _140935750_Vec3& v, float dx, float dy, float dz) {
    _140935750_Vec3 d = { dx, dy, dz };
    _140935750_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
_140935750_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_220(_140935750_Vec3* out, _140935750_A* a, _140935750_B* b, const _140935750_Vec3* dir) {
    _140935750_Vec3 sA = _140935750_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140935750_Vec3 sB = _140935750_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_224

// @f4 0x140935900
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_225 {
struct _140935900_Vec3 {
    float x, y, z;
};

struct _140935900_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _140935900_Vec3 ext;
};

struct _140935900_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    _140935900_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_140935900_Vec3* out, void* obj, const _140935900_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_140935900_Vec3* out, void* obj, const _140935900_Vec3* dir);
}

static inline _140935900_Vec3 _140935900_SupA(void* inner, const _140935900_Vec3& v, const _140935900_Vec3& dir) {
    _140935900_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _140935900_Vec3 _140935900_SupB(void* inner, const _140935900_Vec3& v, float dx, float dy, float dz) {
    _140935900_Vec3 d = { dx, dy, dz };
    _140935900_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
_140935900_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_221(_140935900_Vec3* out, _140935900_A* a, _140935900_B* b, const _140935900_Vec3* dir) {
    _140935900_Vec3 sA = _140935900_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140935900_Vec3 sB = _140935900_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_225

// @f4 0x140935ab0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_226 {
struct _140935ab0_Vec3 {
    float x, y, z;
};

struct _140935ab0_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _140935ab0_Vec3 ext;
};

struct _140935ab0_B {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    _140935ab0_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_140935ab0_Vec3* out, void* obj, const _140935ab0_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_140935ab0_Vec3* out, void* obj, const _140935ab0_Vec3* dir);
}

static inline _140935ab0_Vec3 _140935ab0_SupA(void* inner, const _140935ab0_Vec3& v, const _140935ab0_Vec3& dir) {
    _140935ab0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline _140935ab0_Vec3 _140935ab0_SupB(void* inner, const _140935ab0_Vec3& v, float dx, float dy, float dz) {
    _140935ab0_Vec3 d = { dx, dy, dz };
    _140935ab0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
_140935ab0_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_222(_140935ab0_Vec3* out, _140935ab0_A* a, _140935ab0_B* b, const _140935ab0_Vec3* dir) {
    _140935ab0_Vec3 sA = _140935ab0_SupA(a->inner, a->ext, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140935ab0_Vec3 sB = _140935ab0_SupB(b->inner, b->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_226

// @f4 0x140935c60
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_227 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    uint32_t baseShape[8];
    Vec3 sweep1;
};
struct ShapeB {
    uint32_t headerData[2];
    Point base;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = base.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs point(s1))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3 negDir = -dir;
    Vec3 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_227

// @f4 0x140935df0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_228 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    uint32_t baseShape[8];
    Vec3 sweep1;
};
struct ShapeB {
    uint32_t headerData[1];
    AABB box;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs aabb(s0))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(a.baseShape, dir);
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3 negDir = -dir;
    Vec3 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_228

// @f4 0x140935f10
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_229 {
struct _140935f10_Vec3 {
    float x, y, z;
};

struct _140935f10_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _140935f10_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_140935f10_Vec3* out, void* obj, const _140935f10_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(_140935f10_Vec3* out, void* obj, const _140935f10_Vec3* dir);
}

static inline _140935f10_Vec3 _140935f10_SupA(void* inner, const _140935f10_Vec3& v, const _140935f10_Vec3& dir) {
    _140935f10_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_140935f10_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_225(_140935f10_Vec3* out, _140935f10_A* a, void* b, const _140935f10_Vec3* dir) {
    _140935f10_Vec3 sA = _140935f10_SupA(a->inner, a->ext, *dir);
    _140935f10_Vec3 sB;
    {
        _140935f10_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_229

// @f4 0x140936040
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_230 {
struct _140936040_Vec3 {
    float x, y, z;
};

struct _140936040_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _140936040_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_140936040_Vec3* out, void* obj, const _140936040_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_140936040_Vec3* out, void* obj, const _140936040_Vec3* dir);
}

static inline _140936040_Vec3 _140936040_SupA(void* inner, const _140936040_Vec3& v, const _140936040_Vec3& dir) {
    _140936040_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_140936040_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_226(_140936040_Vec3* out, _140936040_A* a, void* b, const _140936040_Vec3* dir) {
    _140936040_Vec3 sA = _140936040_SupA(a->inner, a->ext, *dir);
    _140936040_Vec3 sB;
    {
        _140936040_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_230

// @f4 0x140936170
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_231 {
struct _140936170_Vec3 {
    float x, y, z;
};

struct _140936170_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _140936170_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_140936170_Vec3* out, void* obj, const _140936170_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_140936170_Vec3* out, void* obj, const _140936170_Vec3* dir);
}

static inline _140936170_Vec3 _140936170_SupA(void* inner, const _140936170_Vec3& v, const _140936170_Vec3& dir) {
    _140936170_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_140936170_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_227(_140936170_Vec3* out, _140936170_A* a, void* b, const _140936170_Vec3* dir) {
    _140936170_Vec3 sA = _140936170_SupA(a->inner, a->ext, *dir);
    _140936170_Vec3 sB;
    {
        _140936170_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_231

// @f4 0x1409362a0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_232 {
struct _1409362a0_Vec3 {
    float x, y, z;
};

struct _1409362a0_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    _1409362a0_Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_1409362a0_Vec3* out, void* obj, const _1409362a0_Vec3* dir);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_1409362a0_Vec3* out, void* obj, const _1409362a0_Vec3* dir);
}

static inline _1409362a0_Vec3 _1409362a0_SupA(void* inner, const _1409362a0_Vec3& v, const _1409362a0_Vec3& dir) {
    _1409362a0_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
_1409362a0_Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_228(_1409362a0_Vec3* out, _1409362a0_A* a, void* b, const _1409362a0_Vec3* dir) {
    _1409362a0_Vec3 sA = _1409362a0_SupA(a->inner, a->ext, *dir);
    _1409362a0_Vec3 sB;
    {
        _1409362a0_Vec3 neg = { -dir->x, -dir->y, -dir->z };
        CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&sB, b, &neg);
    }
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_232

// @f4 0x1409363d0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_233 {
class NiPoint3 {
public:
  float x, y, z;

  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  float dot(const NiPoint3 &v) const {
    return y * v.y + x * v.x + z * v.z;
  }
  NiPoint3 &operator+=(const NiPoint3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
};


namespace CombatMathUtilities {
template<class Derived>
class ShapeT {
    unsigned shapeType;
};

class Plane {
    NiPoint3 Normal;
    float fPosition;
};

class HalfSpace : public ShapeT<HalfSpace> {
    Plane m_Plane;
    NiPoint3 Point;
};

template<class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T shape;
    NiPoint3 sweep;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 point;
};

template<class A, class B>
NiPoint3 CalculateSupport(const A&, const B&, const NiPoint3&);
}

extern NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(const CombatMathUtilities::HalfSpace& arHalfSpace, const NiPoint3& arDirection);

namespace CombatMathUtilities {
template<>
// src: PC_PDB_2019 0x1409363d0
NiPoint3 CalculateSupport(const SweptShape<HalfSpace>& arShape1, const Point& arShape2, const NiPoint3& arDirection)
{
    NiPoint3 support1 = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(arShape1.shape, arDirection);
    if (arShape1.sweep.dot(arDirection) > 0.0f)
        support1 += arShape1.sweep;
    return support1 - arShape2.point;
}
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_233

// @f4 0x140936490
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_234 {
// src: reasoned name. Three floats.
struct Float3 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

// src: reasoned name. A shape with a part at +4 and a direction at +0x24.
struct DirectedShape24 {
    uint32_t unk00;      // 00
    char part[0x20];     // 04
    Float3 direction;    // 24
};

Float3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Point(Float3* result, void* part, const Float3* along);  // the part's extreme point along the vector

// src: reasoned name (one instance of a template). The shape's extreme point along the vector: the part's own, moved
// by the direction when the direction points along the vector.
Float3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_229(Float3* result, void* object, const Float3* along)
{
    DirectedShape24* shape = static_cast<DirectedShape24*>(object);
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Point(result, shape->part, along);
    if (shape->direction.x * along->x + shape->direction.y * along->y + shape->direction.z * along->z > 0.0f) {
        result->x += shape->direction.x;
        result->y += shape->direction.y;
        result->z += shape->direction.z;
    }
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_234

// @f4 0x140936520
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_235 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

struct ShapeA {
    uint64_t headerData[1];
    Vec3 pt;
    Vec3 sweep1;
};
struct ShapeB {
    uint64_t headerData[1];
    Point base;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = base.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for point(s1) vs point(s1))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = a.pt;
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3 negDir = -dir;
    Vec3 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_235

// @f4 0x140936670
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_236 {
class NiMatrix3 {
public:
    float entry[3][4];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }
    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
    NiPoint3 operator*(float s) const {
        return NiPoint3(x * s, y * s, z * s);
    }
    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
    float Unitize() {
        float len = sqrtf(x * x + y * y + z * z);
        if (len > 1e-6f) {
            float inv = 1.0f / len;
            x *= inv;
            y *= inv;
            z *= inv;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
        return len;
    }
};

namespace CombatMathUtilities {

template <class Derived>
class ShapeT {
public:
    uint32_t typeTag;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    NiPoint3 Axis;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
    float fRadius;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
    float fRadius;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
};

NiPoint3 CalculateSupport(const Box& arBox, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Capsule& arCapsule, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Cone& arCone, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const HalfSpace& arHalfSpace, const NiPoint3& arDirection);

__forceinline NiPoint3 CalculateSupport(const SweptShape<Point>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = arSweptShape.mShape.Position;
    if (arSweptShape.Translation.Dot(arDirection) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

__forceinline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection) {
    NiPoint3 dir = arDirection;
    dir.Unitize();
    return arSphere.Center + dir * arSphere.fRadius;
}

__forceinline NiPoint3 CalculateSupport(const AABB& arAABB, const NiPoint3& arDirection) {
    return NiPoint3(
        (arDirection.x > 0.0f) ? arAABB.Max.x : arAABB.Min.x,
        (arDirection.y > 0.0f) ? arAABB.Max.y : arAABB.Min.y,
        (arDirection.z > 0.0f) ? arAABB.Max.z : arAABB.Min.z);
}

template <class T>
__forceinline NiPoint3 CalculateSupport(const SweptShape<T>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = CalculateSupport(arSweptShape.mShape, arDirection);
    if (arSweptShape.Translation.Dot(arDirection) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class S1, class S2>
NiPoint3 CalculateSupport(const S1& arShape1, const S2& arShape2, const NiPoint3& arDirection);

// src: PC_PDB_2019 0x140936670
template <>
NiPoint3 CalculateSupport<
    SweptShape<Point>,
    SweptShape<SweptShape<AABB> >>(
    const SweptShape<Point>& arShape1,
    const SweptShape<SweptShape<AABB> >& arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
    NiPoint3 support2 = CalculateSupport(arShape2, -arDirection);
    return support1 - support2;
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_236

// @f4 0x140936870
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_237 {
struct _140936870_Vec3 {
    float x, y, z;
};

struct _140936870_A {
    uint8_t pad00[0x8];
    _140936870_Vec3 c08;
    _140936870_Vec3 v1;
};

struct _140936870_B {
    uint8_t pad00[0x20];
    uint8_t inner[0x60];
    _140936870_Vec3 v1;
    uint8_t pad_bv[0x4];
    _140936870_Vec3 v2;
};

extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(_140936870_Vec3* out, void* obj, const _140936870_Vec3* dir);

static __forceinline _140936870_Vec3 _140936870_SupA(const _140936870_Vec3& c08, const _140936870_Vec3& v1, const _140936870_Vec3& dir) {
    _140936870_Vec3 s = c08;
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    return s;
}

static __forceinline _140936870_Vec3 _140936870_SupB(void* inner, const _140936870_Vec3& v1, const _140936870_Vec3& v2, float dx, float dy, float dz) {
    _140936870_Vec3 d = { dx, dy, dz };
    _140936870_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between box A and nested two-extent shape B.
// src: reasoned name
_140936870_Vec3* SupportDiff(_140936870_Vec3* out, const _140936870_A* a, _140936870_B* b, const _140936870_Vec3* dir) {
    _140936870_Vec3 sA = _140936870_SupA(a->c08, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140936870_Vec3 sB = _140936870_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_237

// @f4 0x140936a60
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_238 {
struct _140936a60_Vec3 {
    float x, y, z;
};

struct _140936a60_A {
    uint8_t pad00[0x8];
    _140936a60_Vec3 c08;
    _140936a60_Vec3 v1;
};

struct _140936a60_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    _140936a60_Vec3 v1;
    _140936a60_Vec3 v2;
};

extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(_140936a60_Vec3* out, void* obj, const _140936a60_Vec3* dir);

static __forceinline _140936a60_Vec3 _140936a60_SupA(const _140936a60_Vec3& c08, const _140936a60_Vec3& v1, const _140936a60_Vec3& dir) {
    _140936a60_Vec3 s = c08;
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    return s;
}

static __forceinline _140936a60_Vec3 _140936a60_SupB(void* inner, const _140936a60_Vec3& v1, const _140936a60_Vec3& v2, float dx, float dy, float dz) {
    _140936a60_Vec3 d = { dx, dy, dz };
    _140936a60_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between box A and nested two-extent shape B.
// src: reasoned name
_140936a60_Vec3* SupportDiff(_140936a60_Vec3* out, const _140936a60_A* a, _140936a60_B* b, const _140936a60_Vec3* dir) {
    _140936a60_Vec3 sA = _140936a60_SupA(a->c08, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140936a60_Vec3 sB = _140936a60_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_238

// @f4 0x140936c30
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_239 {
struct _140936c30_Vec3 {
    float x, y, z;
};

struct _140936c30_A {
    uint8_t pad00[0x8];
    _140936c30_Vec3 c08;
    _140936c30_Vec3 v1;
};

struct _140936c30_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    _140936c30_Vec3 v1;
    _140936c30_Vec3 v2;
};

extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(_140936c30_Vec3* out, void* obj, const _140936c30_Vec3* dir);

static __forceinline _140936c30_Vec3 _140936c30_SupA(const _140936c30_Vec3& c08, const _140936c30_Vec3& v1, const _140936c30_Vec3& dir) {
    _140936c30_Vec3 s = c08;
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    return s;
}

static __forceinline _140936c30_Vec3 _140936c30_SupB(void* inner, const _140936c30_Vec3& v1, const _140936c30_Vec3& v2, float dx, float dy, float dz) {
    _140936c30_Vec3 d = { dx, dy, dz };
    _140936c30_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between box A and nested two-extent shape B.
// src: reasoned name
_140936c30_Vec3* SupportDiff(_140936c30_Vec3* out, const _140936c30_A* a, _140936c30_B* b, const _140936c30_Vec3* dir) {
    _140936c30_Vec3 sA = _140936c30_SupA(a->c08, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140936c30_Vec3 sB = _140936c30_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_239

// @f4 0x140936e00
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_240 {
struct _140936e00_Vec3 {
    float x, y, z;
};

struct _140936e00_A {
    uint8_t pad00[0x8];
    _140936e00_Vec3 c08;
    _140936e00_Vec3 v1;
};

struct _140936e00_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    _140936e00_Vec3 v1;
    _140936e00_Vec3 v2;
};

extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(_140936e00_Vec3* out, void* obj, const _140936e00_Vec3* dir);

static __forceinline _140936e00_Vec3 _140936e00_SupA(const _140936e00_Vec3& c08, const _140936e00_Vec3& v1, const _140936e00_Vec3& dir) {
    _140936e00_Vec3 s = c08;
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    return s;
}

static __forceinline _140936e00_Vec3 _140936e00_SupB(void* inner, const _140936e00_Vec3& v1, const _140936e00_Vec3& v2, float dx, float dy, float dz) {
    _140936e00_Vec3 d = { dx, dy, dz };
    _140936e00_Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between box A and nested two-extent shape B.
// src: reasoned name
_140936e00_Vec3* SupportDiff(_140936e00_Vec3* out, const _140936e00_A* a, _140936e00_B* b, const _140936e00_Vec3* dir) {
    _140936e00_Vec3 sA = _140936e00_SupA(a->c08, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _140936e00_Vec3 sB = _140936e00_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_240

// @f4 0x140936fd0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_241 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

struct ShapeA {
    uint64_t headerData[1];
    Vec3 pt;
    Vec3 sweep1;
};
struct ShapeB {
    uint32_t headerData[3];
    Vec3 pt;
    Vec3 sweep1;
    Vec3 sweep2;
};

// src: reasoned name (compute Minkowski support difference for point(s1) vs point(s2))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = a.pt;
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3 negDir = -dir;
    Vec3 supB = b.pt;
    if (b.sweep1.DotYXZ(negDir) > 0.0f) supB += b.sweep1;
    if (b.sweep2.DotYXZ(negDir) > 0.0f) supB += b.sweep2;
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_241

// @f4 0x140937360
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_243 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

struct ShapeA {
    uint64_t headerData[1];
    Vec3 pt;
    Vec3 sweep1;
};
struct ShapeB {
    uint64_t headerData[1];
    AABB box;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for point(s1) vs aabb(s1))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = a.pt;
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3 negDir = -dir;
    Vec3 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_243

// @f4 0x140937510
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_244 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint64_t headerData[1];
    Vec3 pt;
    Vec3 sweep1;
};
struct ShapeB {
    uint64_t headerData[2];
    uint64_t baseShape[12];
    Vec3 sweep1;
};

// src: reasoned name (compute Minkowski support difference for point(s1) vs ext(s1))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = a.pt;
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3 negDir = -dir;
    Vec3 supB = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(b.baseShape, Vec3(negDir));
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_244

// @f4 0x140937690
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_245 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint64_t headerData[1];
    Vec3 pt;
    Vec3 sweep1;
};
struct ShapeB {
    uint32_t headerData[1];
    uint32_t baseShape[9];
    Vec3 sweep1;
};

// src: reasoned name (compute Minkowski support difference for point(s1) vs ext(s1))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = a.pt;
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3 negDir = -dir;
    Vec3 supB = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(b.baseShape, Vec3(negDir));
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_245

// @f4 0x140937810
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_246 {
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float Dot(const NiPoint3& other) const { return x * other.x + y * other.y + z * other.z; }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator-(const NiPoint3& o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
};

// Point shape: support point is the point itself.
struct PointShape
{
    float radius;
    NiPoint3 point;

    NiPoint3 GetSupport(const NiPoint3&) const { return point; }
};

// Disc-like shape whose support point is computed out of line.
struct DiscShape
{
    float unk00;
    NiPoint3 center;
    NiPoint3 axis;
    float unk1C;
    float radius;
    float unk24;

    NiPoint3 GetSupport(const NiPoint3& direction) const;
};

NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(const DiscShape& shape, NiPoint3 direction);

inline NiPoint3 DiscShape::GetSupport(const NiPoint3& direction) const
{
    return CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(*this, direction);
}

// Shape swept along a translation: the support point moves by the sweep when it faces the direction.
template <class T>
struct SweptShape
{
    uint32_t type;
    T shape;
    NiPoint3 sweep;

    NiPoint3 GetSupport(const NiPoint3& direction) const
    {
        NiPoint3 support = shape.GetSupport(direction);
        if (sweep.Dot(direction) > 0.0f)
            support += sweep;
        return support;
    }
};

// Support point of the Minkowski difference of a swept point and a swept disc.
NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_241(const SweptShape<PointShape>& first, const SweptShape<DiscShape>& second, const NiPoint3& direction)
{
    NiPoint3 a = first.GetSupport(direction);
    NiPoint3 b = second.GetSupport(-direction);
    return a - b;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_246

// @f4 0x140937990
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_247 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[2];
    Vec3 pt;
    Vec3 sweep1;
};
struct ShapeB {
    uint32_t headerData[1];
    uint32_t baseShape[8];
    Vec3 sweep1;
};

// src: reasoned name (compute Minkowski support difference for point(s1) vs ext(s1))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = a.pt;
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3 negDir = -dir;
    Vec3 supB = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(b.baseShape, Vec3(negDir));
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_247

// @f4 0x140937b10
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_248 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

struct ShapeA {
    uint64_t headerData[1];
    Vec3 pt;
    Vec3 sweep1;
};
struct ShapeB {
    uint32_t headerData[1];
    AABB box;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for point(s1) vs aabb(s0))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = a.pt;
    if (a.sweep1.Dot(dir) > 0.0f) supA += a.sweep1;
    Vec3 negDir = -dir;
    Vec3 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_248

// @f4 0x140937c10
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_249 {
struct Vec3 {
    Vec3() {}
    Vec3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}
    Vec3(const Vec3& other) : x(other.x), y(other.y), z(other.z) {}

    Vec3& operator=(const Vec3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& other) const { return Vec3(x - other.x, y - other.y, z - other.z); }
    Vec3& operator+=(const Vec3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    float Dot(const Vec3& other) const { return x * other.x + y * other.y + z * other.z; }

    float x;
    float y;
    float z;
};

struct PlaneObject {
    uint64_t field_0000;
    Vec3 origin;
    Vec3 extent;
};

struct Transform;

Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const Transform* transform, const Vec3& vector);

// Returns the origin (advanced by the extent when the direction points along it) minus the transformed, negated direction.
Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_243(const PlaneObject* plane, const Transform* transform, const Vec3& direction)
{
    Vec3 corner = plane->origin;
    if (plane->extent.Dot(direction) > 0.0f) {
        corner += plane->extent;
    }
    Vec3 rotated = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(transform, -direction);
    return corner - rotated;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_249

// @f4 0x140937d00
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_250 {
struct Vec3 {
    Vec3() {}
    Vec3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}
    Vec3(const Vec3& other) : x(other.x), y(other.y), z(other.z) {}

    Vec3& operator=(const Vec3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& other) const { return Vec3(x - other.x, y - other.y, z - other.z); }
    Vec3& operator+=(const Vec3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    float Dot(const Vec3& other) const { return x * other.x + y * other.y + z * other.z; }

    float x;
    float y;
    float z;
};

struct PlaneObject {
    uint64_t field_0000;
    Vec3 origin;
    Vec3 extent;
};

struct Transform;

Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(const Transform* transform, const Vec3& vector);

// Returns the origin (advanced by the extent when the direction points along it) minus the transformed, negated direction.
Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_244(const PlaneObject* plane, const Transform* transform, const Vec3& direction)
{
    Vec3 corner = plane->origin;
    if (plane->extent.Dot(direction) > 0.0f) {
        corner += plane->extent;
    }
    Vec3 rotated = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(transform, -direction);
    return corner - rotated;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_250

// @f4 0x140937df0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_251 {
struct NiPoint3 {
    NiPoint3() {}
    NiPoint3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    float Dot(const NiPoint3& other) const { return x * other.x + y * other.y + z * other.z; }

    float x;
    float y;
    float z;
};

struct BoundsPlane {
    uint64_t field_0000;
    NiPoint3 origin;
    NiPoint3 extent;
};

struct Transform;

NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(const Transform* transform, const NiPoint3& vector);

// Returns the plane's origin (advanced by its extent when the direction points along it) minus the transformed,
// negated direction.
NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_245(const BoundsPlane* plane, const Transform* transform, const NiPoint3& direction)
{
    NiPoint3 corner = plane->origin;
    if (plane->extent.Dot(direction) > 0.0f) {
        corner += plane->extent;
    }
    NiPoint3 rotated = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(transform, -direction);
    return corner - rotated;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_251

// @f4 0x140937ee0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_252 {
struct Vec3 {
    Vec3() {}
    Vec3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}
    Vec3(const Vec3& other) : x(other.x), y(other.y), z(other.z) {}

    Vec3& operator=(const Vec3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& other) const { return Vec3(x - other.x, y - other.y, z - other.z); }
    Vec3& operator+=(const Vec3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    float Dot(const Vec3& other) const { return x * other.x + y * other.y + z * other.z; }

    float x;
    float y;
    float z;
};

struct PlaneObject {
    uint64_t field_0000;
    Vec3 origin;
    Vec3 extent;
};

struct Transform;

Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(const Transform* transform, const Vec3& vector);

// Returns the origin (advanced by the extent when the direction points along it) minus the transformed, negated direction.
Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_246(const PlaneObject* plane, const Transform* transform, const Vec3& direction)
{
    Vec3 corner = plane->origin;
    if (plane->extent.Dot(direction) > 0.0f) {
        corner += plane->extent;
    }
    Vec3 rotated = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(transform, -direction);
    return corner - rotated;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_252

// @f4 0x140938050
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_253 {
// src: reasoned name. Three floats.
struct Float3 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

// src: reasoned name. A shape with a part at +4 and a direction at +0x28.
struct DirectedShape28 {
    uint32_t unk00;      // 00
    char part[0x24];     // 04
    Float3 direction;    // 28
};

Float3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Sphere(Float3* result, void* part, const Float3* along);  // the part's extreme point along the vector

// src: reasoned name (one instance of a template). The shape's extreme point along the vector: the part's own, moved
// by the direction when the direction points along the vector.
Float3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_247(Float3* result, void* object, const Float3* along)
{
    DirectedShape28* shape = static_cast<DirectedShape28*>(object);
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Sphere(result, shape->part, along);
    if (shape->direction.x * along->x + shape->direction.y * along->y + shape->direction.z * along->z > 0.0f) {
        result->x += shape->direction.x;
        result->y += shape->direction.y;
        result->z += shape->direction.z;
    }
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_253

// @f4 0x1409382c0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB {
// src: PDB 1.10.155
namespace CombatMathUtilities
{
struct NiPoint3
{
    float x;
    float y;
    float z;
};

// src: PDB 1.10.155
struct AABB
{
    NiPoint3 Min;
    NiPoint3 Max;
};

// src: PDB 1.10.155
template <typename Shape>
struct SweptShape
{
    uint32_t m_unk000;
    uint32_t m_unk004;
    Shape mShape;
    NiPoint3 Translation;
};
} // namespace CombatMathUtilities

// Support point of the swept shape in the direction of travel: the far extent of
// the box for every axis that the move advances along, plus the translation when
// the move carries the shape forward.  // src: PDB 1.10.155
CombatMathUtilities::NiPoint3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(CombatMathUtilities::NiPoint3* apResult,
                                             const CombatMathUtilities::SweptShape<CombatMathUtilities::AABB>* apSweptShape,
                                             const CombatMathUtilities::NiPoint3* apDirection)
{
    const CombatMathUtilities::AABB& rShape = apSweptShape->mShape;

    float fDirectionZ = apDirection->z;
    float fBoundZ = fDirectionZ > 0.0f ? rShape.Max.z : rShape.Min.z;

    float fDirectionY = apDirection->y;
    float fBoundY = fDirectionY > 0.0f ? rShape.Max.y : rShape.Min.y;

    float fDirectionX = apDirection->x;
    float fBoundX = fDirectionX > 0.0f ? rShape.Max.x : rShape.Min.x;

    float fTranslationX = apSweptShape->Translation.x;
    float fTranslationY = apSweptShape->Translation.y;
    float fTranslationZ = apSweptShape->Translation.z;

    apResult->x = fBoundX;
    apResult->y = fBoundY;
    apResult->z = fBoundZ;

    // The translation only pushes the extent outward when the shape moves along the direction.
    if (fTranslationX * fDirectionX + fTranslationY * fDirectionY + fTranslationZ * fDirectionZ > 0.0f)
    {
        apResult->x = fTranslationX + fBoundX;
        apResult->y = fTranslationY + fBoundY;
        apResult->z = fTranslationZ + fBoundZ;
    }

    return apResult;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB

// @f4 0x1409383b0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_255 {
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator-(const NiPoint3& o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    NiPoint3& operator+=(const NiPoint3& o)
    {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
    float Dot(const NiPoint3& o) const { return x * o.x + y * o.y + z * o.z; }
};

// Axis-aligned box shape: support point is the corner furthest along the direction.
struct BoxShape
{
    uint32_t type;
    NiPoint3 min;
    NiPoint3 max;

    NiPoint3 GetSupport(const NiPoint3& dir) const
    {
        return NiPoint3(dir.x > 0.0f ? max.x : min.x, dir.y > 0.0f ? max.y : min.y, dir.z > 0.0f ? max.z : min.z);
    }
};

// A shape swept along a vector.
template <class T>
struct SweptShape
{
    uint32_t type;
    T shape;
    NiPoint3 sweep;

    NiPoint3 GetSupport(const NiPoint3& dir) const
    {
        NiPoint3 support = shape.GetSupport(dir);
        if (sweep.Dot(dir) > 0.0f)
            support += sweep;
        return support;
    }
};

// Support point of the Minkowski difference box - twice-swept box along dir.
NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_249(const BoxShape& a, const SweptShape<SweptShape<BoxShape> >& b, const NiPoint3& dir)
{
    NiPoint3 supportA = a.GetSupport(dir);
    NiPoint3 supportB = b.GetSupport(-dir);
    return supportA - supportB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_255

// @f4 0x140938590
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_256 {
class __declspec(align(16)) NiMatrix3 {
public:
    float entry[3][4];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }
    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
    NiPoint3 operator*(float s) const {
        return NiPoint3(x * s, y * s, z * s);
    }
    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
    float Unitize() {
        float len = sqrtf(x * x + y * y + z * z);
        if (len > 1e-6f) {
            float inv = 1.0f / len;
            x *= inv;
            y *= inv;
            z *= inv;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
        return len;
    }
};

namespace CombatMathUtilities {

template <class Derived>
class ShapeT {
public:
    uint32_t typeTag;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    float fLength;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
};

NiPoint3 CalculateSupport(const Box& arBox, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Capsule& arCapsule, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Cone& arCone, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const HalfSpace& arHalfSpace, const NiPoint3& arDirection);

__forceinline NiPoint3 GetPointSupport(const Point& arPoint) {
    return arPoint.Position;
}

__forceinline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection) {
    NiPoint3 dir = arDirection;
    dir.Unitize();
    return arSphere.Center + dir * arSphere.fRadius;
}

__forceinline NiPoint3 CalculateSupport(const AABB& arAABB, const NiPoint3& arDirection) {
    return NiPoint3(
        (arDirection.x > 0.0f) ? arAABB.Max.x : arAABB.Min.x,
        (arDirection.y > 0.0f) ? arAABB.Max.y : arAABB.Min.y,
        (arDirection.z > 0.0f) ? arAABB.Max.z : arAABB.Min.z);
}

__forceinline NiPoint3 CalculateSupport(const SweptShape<Point>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = GetPointSupport(arSweptShape.mShape);
    if (arSweptShape.Translation.Dot(arDirection) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class T>
__forceinline NiPoint3 CalculateSupport(const SweptShape<T>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = CalculateSupport(arSweptShape.mShape, NiPoint3(arDirection));
    if (arSweptShape.Translation.Dot(arDirection) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class S1, class S2>
NiPoint3 CalculateSupport(const S1& arShape1, const S2& arShape2, const NiPoint3& arDirection);

// src: PC_PDB_2019 0x140938590
template <>
NiPoint3 CalculateSupport<
    AABB,
    SweptShape<SweptShape<Box> >>(
    const AABB& arShape1,
    const SweptShape<SweptShape<Box> >& arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
    NiPoint3 support2 = CalculateSupport(arShape2, -arDirection);
    return support1 - support2;
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_256

// @f4 0x140938760
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_257 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    AABB box;
};
struct ShapeB {
    uint64_t headerData[1];
    uint32_t baseShape[9];
    Vec3 sweep1;
    Vec3 sweep2;
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs ext(s2))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = a.box.Support(dir);
    Vec3 negDir = -dir;
    Vec3 supB = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(b.baseShape, Vec3(negDir));
    if (b.sweep1.DotYXZ(negDir) > 0.0f) supB += b.sweep1;
    if (b.sweep2.DotYXZ(negDir) > 0.0f) supB += b.sweep2;
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_257

// @f4 0x140938910
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_258 {
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    float Dot(const NiPoint3& other) const { return x * other.x + y * other.y + z * other.z; }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
};

// Axis-aligned box shape: support point is the corner facing the direction.
struct BoxShape
{
    uint32_t unk00;
    NiPoint3 min;
    NiPoint3 max;

    NiPoint3 GetSupport(const NiPoint3& direction) const
    {
        return NiPoint3(direction.x > 0.0f ? max.x : min.x, direction.y > 0.0f ? max.y : min.y,
                        direction.z > 0.0f ? max.z : min.z);
    }
};

struct InnerShape
{
    uint64_t unk00;
};

// Shape swept along two offsets.
struct SweptShape
{
    uint64_t unk00;
    InnerShape inner;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    NiPoint3 sweepA;
    NiPoint3 sweepB;
};

NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(const InnerShape& shape, NiPoint3 direction);

// Support point of the box minus the swept shape (their Minkowski difference) in the given direction:
// the box corner facing the direction less the shape's support point in the opposite direction, each sweep
// offset added when it points that way.
NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_252(const BoxShape& box, const SweptShape& shape, const NiPoint3& direction)
{
    NiPoint3 boxPoint = box.GetSupport(direction);
    NiPoint3 back = -direction;
    NiPoint3 shapePoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(shape.inner, back);
    const NiPoint3& sweepA = shape.sweepA;
    if (sweepA.Dot(back) > 0.0f)
        shapePoint += sweepA;
    const NiPoint3& sweepB = shape.sweepB;
    if (sweepB.Dot(back) > 0.0f)
        shapePoint += sweepB;
    return boxPoint - shapePoint;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_258

// @f4 0x140938ac0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_259 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    AABB box;
};
struct ShapeB {
    uint64_t headerData[1];
    uint64_t baseShape[4];
    Vec3 sweep1;
    Vec3 sweep2;
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs ext(s2))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = a.box.Support(dir);
    Vec3 negDir = -dir;
    Vec3 supB = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(b.baseShape, Vec3(negDir));
    if (b.sweep1.DotYXZ(negDir) > 0.0f) supB += b.sweep1;
    if (b.sweep2.DotYXZ(negDir) > 0.0f) supB += b.sweep2;
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_259

// @f4 0x140938c70
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_260 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

struct ShapeA {
    uint32_t headerData[1];
    AABB box;
};
struct ShapeB {
    uint32_t headerData[3];
    Vec3 pt;
    Vec3 sweep1;
    Vec3 sweep2;
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs point(s2))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = a.box.Support(dir);
    Vec3 negDir = -dir;
    Vec3 supB = b.pt;
    if (b.sweep1.DotYXZ(negDir) > 0.0f) supB += b.sweep1;
    if (b.sweep2.DotYXZ(negDir) > 0.0f) supB += b.sweep2;
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_260

// @f4 0x140938fc0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_262 {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz) {}

    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    float Dot(const NiPoint3& other) const { return x * other.x + y * other.y + z * other.z; }
};

// Axis-aligned box shape: the corner furthest along a direction is its support point.
struct BoxShape {
    uint32_t type;
    NiPoint3 min;
    NiPoint3 max;

    NiPoint3 GetSupport(const NiPoint3& direction) const
    {
        return NiPoint3(direction.x > 0.0f ? max.x : min.x, direction.y > 0.0f ? max.y : min.y,
                        direction.z > 0.0f ? max.z : min.z);
    }
};

// Box swept along an offset: the swept end is used when the offset points along the direction.
struct SweptBoxShape {
    uint32_t type;
    BoxShape box;
    NiPoint3 sweep;

    NiPoint3 GetSupport(const NiPoint3& direction) const
    {
        NiPoint3 point = box.GetSupport(direction);
        if (sweep.Dot(direction) > 0.0f)
            point += sweep;
        return point;
    }
};

// Support point of the Minkowski difference of a box and a swept box.
NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_256(const BoxShape& box, const SweptBoxShape& swept, const NiPoint3& direction)
{
    NiPoint3 first = box.GetSupport(direction);
    NiPoint3 second = swept.GetSupport(-direction);
    return NiPoint3(first.x - second.x, first.y - second.y, first.z - second.z);
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_262

// @f4 0x140939140
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_263 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    AABB box;
};
struct ShapeB {
    uint64_t headerData[2];
    uint64_t baseShape[12];
    Vec3 sweep1;
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs ext(s1))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = a.box.Support(dir);
    Vec3 negDir = -dir;
    Vec3 supB = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(b.baseShape, Vec3(negDir));
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_263

// @f4 0x1409392b0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_264 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    AABB box;
};
struct ShapeB {
    uint32_t headerData[1];
    uint32_t baseShape[9];
    Vec3 sweep1;
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs ext(s1))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = a.box.Support(dir);
    Vec3 negDir = -dir;
    Vec3 supB = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(b.baseShape, Vec3(negDir));
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_264

// @f4 0x140939420
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_265 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    AABB box;
};
struct ShapeB {
    uint32_t headerData[1];
    uint32_t baseShape[10];
    Vec3 sweep1;
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs ext(s1))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = a.box.Support(dir);
    Vec3 negDir = -dir;
    Vec3 supB = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(b.baseShape, Vec3(negDir));
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_265

// @f4 0x140939590
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_266 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    AABB box;
};
struct ShapeB {
    uint32_t headerData[1];
    uint32_t baseShape[8];
    Vec3 sweep1;
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs ext(s1))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = a.box.Support(dir);
    Vec3 negDir = -dir;
    Vec3 supB = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(b.baseShape, Vec3(negDir));
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_266

// @f4 0x140939700
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_267 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

struct ShapeA {
    uint32_t headerData[1];
    AABB box;
};
struct ShapeB {
    uint64_t headerData[1];
    Point base;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = base.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs point(s1))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = a.box.Support(dir);
    Vec3 negDir = -dir;
    Vec3 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_267

// @f4 0x140939820
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB_CombatMathUtilities_Box_NiPoint3 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    AABB box;
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs ext(s0))
Vec3 ComputeSupportDiff(const ShapeA& a, const void* b, const Vec3& dir) {
    Vec3 supA = a.box.Support(dir);
    Vec3 negDir = -dir;
    Vec3 supB = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(b, negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB_CombatMathUtilities_Box_NiPoint3

// @f4 0x140939900
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_268 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    AABB box;
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs ext(s0))
Vec3 ComputeSupportDiff(const ShapeA& a, const void* b, const Vec3& dir) {
    Vec3 supA = a.box.Support(dir);
    Vec3 negDir = -dir;
    Vec3 supB = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(b, negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_268

// @f4 0x1409399e0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB_CombatMathUtilities_Cone_NiPoint3 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    AABB box;
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs ext(s0))
Vec3 ComputeSupportDiff(const ShapeA& a, const void* b, const Vec3& dir) {
    Vec3 supA = a.box.Support(dir);
    Vec3 negDir = -dir;
    Vec3 supB = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(b, negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB_CombatMathUtilities_Cone_NiPoint3

// @f4 0x140939ac0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_269 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    AABB box;
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs ext(s0))
Vec3 ComputeSupportDiff(const ShapeA& a, const void* b, const Vec3& dir) {
    Vec3 supA = a.box.Support(dir);
    Vec3 negDir = -dir;
    Vec3 supB = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(b, negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_269

// @f4 0x140939ba0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box {
struct Vec3
{
    Vec3() {}
    Vec3(const Vec3& other) : x(other.x), y(other.y), z(other.z) {}
    float x, y, z;
};

struct Object
{
    char pad00[0x10];
    char sub[0x60];                 // 0x10
    float nx, ny, nz;               // 0x70
};

Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const void* sub);

Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box(const Object* self, const Vec3* direction)
{
    Vec3 result = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(self->sub);
    if (self->nx * direction->x + self->ny * direction->y + self->nz * direction->z > 0.0f)
    {
        result.x = self->nx + result.x;
        result.y = result.y + self->ny;
        result.z = self->nz + result.z;
    }
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box

// @f4 0x140939c30
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_CombatMathUtilities_Box_NiPoint3 {
struct Object;

struct Vector3 {
    float x;
    float y;
    float z;
};

void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(Vector3* result, Object* object, const Vector3* vector);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_CombatMathUtilities_Box_NiPoint3(Object* first, Object* second, const Vector3& vector)
{
    Vector3 base;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&base, first, &vector);
    Vector3 negated = { -vector.x, -vector.y, -vector.z };
    Vector3 offset;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&offset, second, &negated);
    Vector3 result = { base.x - offset.x, base.y - offset.y, base.z - offset.z };
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_CombatMathUtilities_Box_NiPoint3

// @f4 0x140939ce0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_270 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeB {
    uint32_t headerData[3];
    AABB box;
    Vec3 sweep1;
    Vec3 sweep2;
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs aabb(s2))
Vec3 ComputeSupportDiff(const void* a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(a, dir);
    Vec3 negDir = -dir;
    Vec3 supB = b.box.Support(negDir);
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    if (b.sweep2.Dot(negDir) > 0.0f) supB += b.sweep2;
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_270

// @f4 0x140939e90
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_271 {
struct Vec3 {
    Vec3() {}
    float x;
    float y;
    float z;
};

struct Placement {
    uint32_t field_00[8];
    Vec3 anchor;
    uint32_t field_2c[21];
    Vec3 axisA;
    uint32_t field_8c;
    Vec3 axisB;
};

Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(void* owner, const Vec3* direction);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(Vec3* result, const Vec3* first, const Vec3* second);

// Offsets a point against a direction relative to a placement.
Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_263(void* owner, const Placement* placement, const Vec3* direction)
{
    Vec3 base = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(owner, direction);
    float reversedX = -direction->x;
    float reversedY = -direction->y;
    float reversedZ = -direction->z;
    Vec3 reversed;
    reversed.x = reversedX;
    reversed.y = reversedY;
    reversed.z = reversedZ;
    Vec3 offset;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&offset, &placement->anchor, &reversed);
    if (placement->axisA.x * reversedX + placement->axisA.y * reversedY + placement->axisA.z * reversedZ > 0) {
        offset.x += placement->axisA.x;
        offset.y += placement->axisA.y;
        offset.z += placement->axisA.z;
    }
    if (placement->axisB.x * reversedX + placement->axisB.y * reversedY + placement->axisB.z * reversedZ > 0) {
        offset.x += placement->axisB.x;
        offset.y += placement->axisB.y;
        offset.z += placement->axisB.z;
    }
    Vec3 result;
    result.x = base.x - offset.x;
    result.y = base.y - offset.y;
    result.z = base.z - offset.z;
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_271

// @f4 0x14093a030
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_272 {
// Minkowski difference support mapping for scaled convex shape vs normalized-base dual-swept shape  // src: reasoned
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xVal, float yVal, float zVal) : x(xVal), y(yVal), z(zVal) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }

    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
};

// src: reasoned
struct ScaledConvexShape;
// src: reasoned
struct NormalizedBaseShape {
    uint32_t shapeWords[9];
};

// src: reasoned
struct DualSweptNormalizedShape {
    uint64_t headerWord00;
    NormalizedBaseShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(NiPoint3* outSupport, const ScaledConvexShape* shapeA, const NiPoint3& direction);
// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(NiPoint3* outSupport, const NormalizedBaseShape* shapeB, NiPoint3 direction);

// ComputeScaledConvexNormalizedDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeScaledConvexNormalizedDualSweptMinkowskiSupport(
    const ScaledConvexShape* shapeA,
    const DualSweptNormalizedShape* shapeB,
    const NiPoint3& direction) {
    NiPoint3 supportA;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&supportA, shapeA, direction);

    NiPoint3 negDir = -direction;
    NiPoint3 supportB;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&supportB, &shapeB->baseShape, negDir);

    if (shapeB->sweepAxis1.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis1;
    }
    if (shapeB->sweepAxis2.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis2;
    }

    return supportA - supportB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_272

// @f4 0x14093a1b0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_273 {
// Minkowski difference support mapping for scaled convex shape vs convex dual-swept shape  // src: reasoned
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xVal, float yVal, float zVal) : x(xVal), y(yVal), z(zVal) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }

    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
};

// src: reasoned
struct ScaledConvexShape;
// src: reasoned
struct ConvexBaseShape {
    uint64_t shapeWords[5];
};

// src: reasoned
struct DualSweptConvexShape {
    uint64_t headerWord00;
    ConvexBaseShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(NiPoint3* outSupport, const ScaledConvexShape* shapeA, const NiPoint3& direction);
// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(NiPoint3* outSupport, const ConvexBaseShape* shapeB, NiPoint3 direction);

// ComputeScaledConvexVsConvexDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeScaledConvexVsConvexDualSweptMinkowskiSupport(
    const ScaledConvexShape* shapeA,
    const DualSweptConvexShape* shapeB,
    const NiPoint3& direction) {
    NiPoint3 supportA;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&supportA, shapeA, direction);

    NiPoint3 negDir = -direction;
    NiPoint3 supportB;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&supportB, &shapeB->baseShape, negDir);

    if (shapeB->sweepAxis1.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis1;
    }
    if (shapeB->sweepAxis2.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis2;
    }

    return supportA - supportB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_273

// @f4 0x14093a330
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_274 {
// Minkowski difference support mapping for scaled convex shape vs dual-swept shape  // src: reasoned
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xVal, float yVal, float zVal) : x(xVal), y(yVal), z(zVal) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }

    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
};

// src: reasoned
struct ScaledConvexShape;
// src: reasoned
struct SweptBaseShape {
    uint64_t shapeWords[4];
};

// src: reasoned
struct DualSweptShape {
    uint64_t headerWord00;
    SweptBaseShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(NiPoint3* outSupport, const ScaledConvexShape* shapeA, const NiPoint3& direction);
// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(NiPoint3* outSupport, const SweptBaseShape* shapeB, NiPoint3 direction);

// ComputeScaledConvexDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeScaledConvexDualSweptMinkowskiSupport(
    const ScaledConvexShape* shapeA,
    const DualSweptShape* shapeB,
    const NiPoint3& direction) {
    NiPoint3 supportA;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&supportA, shapeA, direction);

    NiPoint3 negDir = -direction;
    NiPoint3 supportB;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&supportB, &shapeB->baseShape, negDir);

    if (shapeB->sweepAxis1.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis1;
    }
    if (shapeB->sweepAxis2.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis2;
    }

    return supportA - supportB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_274

// @f4 0x14093a4b0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_275 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
};

struct Frame {
    float field_00;
    float field_04;
    float field_08;
    Vec3 origin;
    Vec3 axis0;
    Vec3 axis1;
};

Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const void* source, const Vec3* direction);

// Offsets a point by each frame axis that faces against the direction, and subtracts it from a derived point.
Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_267(const void* source, const Frame* frame, const Vec3* direction)
{
    Vec3 base = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(source, direction);
    float dx = -direction->x;
    float dy = -direction->y;
    float dz = -direction->z;
    float px = frame->origin.x;
    float py = frame->origin.y;
    float pz = frame->origin.z;
    if (frame->axis0.x * dx + frame->axis0.y * dy + frame->axis0.z * dz > 0.0f) {
        px += frame->axis0.x;
        py += frame->axis0.y;
        pz += frame->axis0.z;
    }
    if (frame->axis1.x * dx + frame->axis1.y * dy + frame->axis1.z * dz > 0.0f) {
        px += frame->axis1.x;
        py += frame->axis1.y;
        pz += frame->axis1.z;
    }
    Vec3 result;
    result.x = base.x - px;
    result.y = base.y - py;
    result.z = base.z - pz;
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_275

// @f4 0x14093a7a0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_277 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeB {
    uint64_t headerData[1];
    AABB box;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        if (sweep1.Dot(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs aabb(s1))
Vec3 ComputeSupportDiff(const void* a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(a, dir);
    Vec3 negDir = -dir;
    Vec3 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_277

// @f4 0x14093a8f0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_278 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 &operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

namespace CombatMathUtilities {
struct BoxAxis { float x, y, z, w; };
class __declspec(align(16)) Box {
public:
    BoxAxis origin, axes[3];
    NiPoint3 center;
    float extents[3];
};
template<class Shape> class SweptShape {
public:
    unsigned type;
    Shape shape;
    NiPoint3 sweep;
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const Box& arBox, const NiPoint3& arDirection);
template<class A, class B>
NiPoint3 CalculateSupport(const A&, const B&, const NiPoint3&);

template<>
// src: PC_PDB_2019 0x14093a8f0
NiPoint3 CalculateSupport(const Box& arShape1, const SweptShape<Box>& arShape2,
                          const NiPoint3& arDirection) {
    NiPoint3 support1 = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(arShape1, arDirection);
    NiPoint3 opposite(-arDirection.x, -arDirection.y, -arDirection.z);
    NiPoint3 support2 = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(arShape2.shape, NiPoint3(opposite));
    if (arShape2.sweep.dot(opposite) > 0.0f)
        support2 += arShape2.sweep;
    return support1 - support2;
}
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_278

// @f4 0x14093aa20
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_279 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri {
    uint32_t u00;
    uint32_t m00;
    uint32_t m04;
    uint32_t m08;
    uint32_t m0c;
    uint32_t m10;
    uint32_t m14;
    uint32_t m18;
    uint32_t m1c;
    uint32_t m20;
    Vec3 normal;
};

extern "C" Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(Vec3* out, void* a2, const Vec3* dir);
extern "C" Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(Vec3* out, const void* m, const Vec3* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_271(Vec3* out, void* a2, const Tri* tri, const Vec3* dir) {
    Vec3 a;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&a, a2, dir);
    Vec3 b;
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    Vec3 negDir(nx, ny, nz);
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&b, &tri->m00, &negDir);
    if (tri->normal.x * nx + tri->normal.y * ny + tri->normal.z * nz > 0.0f) {
        b.x += tri->normal.x;
        b.y += tri->normal.y;
        b.z += tri->normal.z;
    }
    out->x = a.x - b.x;
    out->y = a.y - b.y;
    out->z = a.z - b.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_279

// @f4 0x14093ab50
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_280 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri {
    uint32_t u00;
    uint32_t m00;
    uint32_t m04;
    uint32_t m08;
    uint32_t m0c;
    uint32_t m10;
    uint32_t m14;
    uint32_t m18;
    uint32_t m1c;
    uint32_t m20;
    uint32_t m24;
    Vec3 normal;
};

extern "C" Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(Vec3* out, void* a2, const Vec3* dir);
extern "C" Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(Vec3* out, const void* m, const Vec3* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_272(Vec3* out, void* a2, const Tri* tri, const Vec3* dir) {
    Vec3 a;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&a, a2, dir);
    Vec3 b;
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    Vec3 negDir(nx, ny, nz);
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&b, &tri->m00, &negDir);
    if (tri->normal.x * nx + tri->normal.y * ny + tri->normal.z * nz > 0.0f) {
        b.x += tri->normal.x;
        b.y += tri->normal.y;
        b.z += tri->normal.z;
    }
    out->x = a.x - b.x;
    out->y = a.y - b.y;
    out->z = a.z - b.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_280

// @f4 0x14093ac80
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_281 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri {
    uint32_t u00;
    uint32_t m00;
    uint32_t m04;
    uint32_t m08;
    uint32_t m0c;
    uint32_t m10;
    uint32_t m14;
    uint32_t m18;
    uint32_t m1c;
    Vec3 normal;
};

extern "C" Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(Vec3* out, void* a2, const Vec3* dir);
extern "C" Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(Vec3* out, const void* m, const Vec3* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_273(Vec3* out, void* a2, const Tri* tri, const Vec3* dir) {
    Vec3 a;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&a, a2, dir);
    Vec3 b;
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    Vec3 negDir(nx, ny, nz);
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&b, &tri->m00, &negDir);
    if (tri->normal.x * nx + tri->normal.y * ny + tri->normal.z * nz > 0.0f) {
        b.x += tri->normal.x;
        b.y += tri->normal.y;
        b.z += tri->normal.z;
    }
    out->x = a.x - b.x;
    out->y = a.y - b.y;
    out->z = a.z - b.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_281

// @f4 0x14093adb0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_282 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeB {
    uint64_t headerData[1];
    Point base;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = base.Support(d);
        if (sweep1.Dot(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs point(s1))
Vec3 ComputeSupportDiff(const void* a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(a, dir);
    Vec3 negDir = -dir;
    Vec3 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_282

// @f4 0x14093ae90
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_CombatMathUtilities_AABB_NiPoint3 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float x, float y, float z) : x(x), y(y), z(z) {}

    Vec3 operator-() const {
        return Vec3(-x, -y, -z);
    }

    Vec3 operator-(const Vec3& rhs) const {
        return Vec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

struct BoxShape {
    uint32_t header;
    Vec3 min;
    Vec3 max;

    Vec3 Support(const Vec3& dir) const {
        return Vec3(
            dir.x > 0.0f ? max.x : min.x,
            dir.y > 0.0f ? max.y : min.y,
            dir.z > 0.0f ? max.z : min.z);
    }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const void* shapeA, const Vec3& dir);

Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_CombatMathUtilities_AABB_NiPoint3(const void* shapeA, const BoxShape* box, const Vec3& dir) {
    Vec3 pointA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(shapeA, dir);
    Vec3 pointB = box->Support(-dir);
    return pointA - pointB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_CombatMathUtilities_AABB_NiPoint3

// @f4 0x14093af50
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_CombatMathUtilities_Capsule_NiPoint3 {
struct Object;

struct Vector3 {
    float x;
    float y;
    float z;
};

void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(Vector3* result, Object* object, const Vector3* vector);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_CombatMathUtilities_Capsule_NiPoint3(Object* first, Object* second, const Vector3& vector)
{
    Vector3 base;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&base, first, &vector);
    Vector3 negated = { -vector.x, -vector.y, -vector.z };
    Vector3 offset;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&offset, second, &negated);
    Vector3 result = { base.x - offset.x, base.y - offset.y, base.z - offset.z };
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_CombatMathUtilities_Capsule_NiPoint3

// @f4 0x14093b000
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_CombatMathUtilities_Cone_NiPoint3 {
struct Object;

struct Vector3 {
    float x;
    float y;
    float z;
};

void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(Vector3* result, Object* object, const Vector3* vector);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_CombatMathUtilities_Cone_NiPoint3(Object* first, Object* second, const Vector3& vector)
{
    Vector3 base;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&base, first, &vector);
    Vector3 negated = { -vector.x, -vector.y, -vector.z };
    Vector3 offset;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&offset, second, &negated);
    Vector3 result = { base.x - offset.x, base.y - offset.y, base.z - offset.z };
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_CombatMathUtilities_Cone_NiPoint3

// @f4 0x14093b0b0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_283 {
struct Object;

struct Vector3 {
    float x;
    float y;
    float z;
};

void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(Vector3* result, Object* object, const Vector3* vector);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_274(Object* first, Object* second, const Vector3& vector)
{
    Vector3 base;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&base, first, &vector);
    Vector3 negated = { -vector.x, -vector.y, -vector.z };
    Vector3 offset;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&offset, second, &negated);
    Vector3 result = { base.x - offset.x, base.y - offset.y, base.z - offset.z };
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_283

// @f4 0x14093b160
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule {
// src: reasoned name. Three floats.
struct Float3 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

// src: reasoned name. A shape with a part at +4 and a direction at +0x28.
struct DirectedShape28 {
    uint32_t unk00;      // 00
    char part[0x24];     // 04
    Float3 direction;    // 28
};

Float3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(Float3* result, void* part, const Float3* along);  // the part's extreme point along the vector

// src: reasoned name (one instance of a template). The shape's extreme point along the vector: the part's own, moved
// by the direction when the direction points along the vector.
Float3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule(Float3* result, void* object, const Float3* along)
{
    DirectedShape28* shape = static_cast<DirectedShape28*>(object);
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(result, shape->part, along);
    if (shape->direction.x * along->x + shape->direction.y * along->y + shape->direction.z * along->z > 0.0f) {
        result->x += shape->direction.x;
        result->y += shape->direction.y;
        result->z += shape->direction.z;
    }
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule

// @f4 0x14093b1f0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_284 {
struct Point3
{
    float x;
    float y;
    float z;
};

struct Transform;

Point3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(Point3* result, const Transform* transform, const Point3* vector);

// Difference between a vector transformed by one transform and its negation transformed by another.
Point3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_275(Point3* result, const Transform* first, const Transform* second, const Point3* vector)
{
    Point3 firstResult;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&firstResult, first, vector);
    Point3 negated;
    negated.x = -vector->x;
    negated.y = -vector->y;
    negated.z = -vector->z;
    Point3 secondResult;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&secondResult, second, &negated);
    result->x = firstResult.x - secondResult.x;
    result->y = firstResult.y - secondResult.y;
    result->z = firstResult.z - secondResult.z;
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_284

// @f4 0x14093b2a0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_285 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeB {
    uint32_t headerData[3];
    AABB box;
    Vec3 sweep1;
    Vec3 sweep2;
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs aabb(s2))
Vec3 ComputeSupportDiff(const void* a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(a, dir);
    Vec3 negDir = -dir;
    Vec3 supB = b.box.Support(negDir);
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    if (b.sweep2.Dot(negDir) > 0.0f) supB += b.sweep2;
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_285

// @f4 0x14093b450
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_286 {
struct Vec3 {
    Vec3() {}
    float x;
    float y;
    float z;
};

struct Placement {
    uint32_t field_00[8];
    Vec3 anchor;
    uint32_t field_2c[21];
    Vec3 axisA;
    uint32_t field_8c;
    Vec3 axisB;
};

Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(void* owner, const Vec3* direction);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(Vec3* result, const Vec3* first, const Vec3* second);

// Offsets a point against a direction relative to a placement.
Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_277(void* owner, const Placement* placement, const Vec3* direction)
{
    Vec3 base = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(owner, direction);
    float reversedX = -direction->x;
    float reversedY = -direction->y;
    float reversedZ = -direction->z;
    Vec3 reversed;
    reversed.x = reversedX;
    reversed.y = reversedY;
    reversed.z = reversedZ;
    Vec3 offset;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&offset, &placement->anchor, &reversed);
    if (placement->axisA.x * reversedX + placement->axisA.y * reversedY + placement->axisA.z * reversedZ > 0) {
        offset.x += placement->axisA.x;
        offset.y += placement->axisA.y;
        offset.z += placement->axisA.z;
    }
    if (placement->axisB.x * reversedX + placement->axisB.y * reversedY + placement->axisB.z * reversedZ > 0) {
        offset.x += placement->axisB.x;
        offset.y += placement->axisB.y;
        offset.z += placement->axisB.z;
    }
    Vec3 result;
    result.x = base.x - offset.x;
    result.y = base.y - offset.y;
    result.z = base.z - offset.z;
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_286

// @f4 0x14093b5f0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_287 {
// Minkowski difference support mapping for normalized convex shape vs normalized dual-swept shape  // src: reasoned
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xVal, float yVal, float zVal) : x(xVal), y(yVal), z(zVal) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }

    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
};

// src: reasoned
struct NormalizedBaseShape {
    uint32_t shapeWords[9];
};

// src: reasoned
struct DualSweptNormalizedShape {
    uint64_t headerWord00;
    NormalizedBaseShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(NiPoint3* outSupport, const NormalizedBaseShape* shape, const NiPoint3& direction);

// ComputeNormalizedVsNormalizedDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeNormalizedVsNormalizedDualSweptMinkowskiSupport(
    const NormalizedBaseShape* shapeA,
    const DualSweptNormalizedShape* shapeB,
    const NiPoint3& direction) {
    NiPoint3 supportA;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&supportA, shapeA, direction);

    NiPoint3 negDir = -direction;
    NiPoint3 supportB;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&supportB, &shapeB->baseShape, -direction);

    if (shapeB->sweepAxis1.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis1;
    }
    if (shapeB->sweepAxis2.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis2;
    }

    return supportA - supportB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_287

// @f4 0x14093b770
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_288 {
// Minkowski difference support mapping for normalized convex shape vs convex dual-swept shape  // src: reasoned
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xVal, float yVal, float zVal) : x(xVal), y(yVal), z(zVal) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }

    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
};

// src: reasoned
struct NormalizedShapeA;
// src: reasoned
struct ConvexBaseShape {
    uint64_t shapeWords[5];
};

// src: reasoned
struct DualSweptConvexShape {
    uint64_t headerWord00;
    ConvexBaseShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(NiPoint3* outSupport, const NormalizedShapeA* shapeA, const NiPoint3& direction);
// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(NiPoint3* outSupport, const ConvexBaseShape* shapeB, NiPoint3 direction);

// ComputeNormalizedConvexVsConvexDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeNormalizedConvexVsConvexDualSweptMinkowskiSupport(
    const NormalizedShapeA* shapeA,
    const DualSweptConvexShape* shapeB,
    const NiPoint3& direction) {
    NiPoint3 supportA;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&supportA, shapeA, direction);

    NiPoint3 negDir = -direction;
    NiPoint3 supportB;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&supportB, &shapeB->baseShape, negDir);

    if (shapeB->sweepAxis1.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis1;
    }
    if (shapeB->sweepAxis2.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis2;
    }

    return supportA - supportB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_288

// @f4 0x14093b8f0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_289 {
// Minkowski difference support mapping for normalized convex shape vs dual-swept shape  // src: reasoned
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xVal, float yVal, float zVal) : x(xVal), y(yVal), z(zVal) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }

    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
};

// src: reasoned
struct NormalizedShapeA;
// src: reasoned
struct SweptBaseShape {
    uint64_t shapeWords[4];
};

// src: reasoned
struct DualSweptShape {
    uint64_t headerWord00;
    SweptBaseShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(NiPoint3* outSupport, const NormalizedShapeA* shapeA, const NiPoint3& direction);
// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(NiPoint3* outSupport, const SweptBaseShape* shapeB, NiPoint3 direction);

// ComputeNormalizedShapeDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeNormalizedShapeDualSweptMinkowskiSupport(
    const NormalizedShapeA* shapeA,
    const DualSweptShape* shapeB,
    const NiPoint3& direction) {
    NiPoint3 supportA;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&supportA, shapeA, direction);

    NiPoint3 negDir = -direction;
    NiPoint3 supportB;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&supportB, &shapeB->baseShape, negDir);

    if (shapeB->sweepAxis1.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis1;
    }
    if (shapeB->sweepAxis2.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis2;
    }

    return supportA - supportB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_289

// @f4 0x14093ba70
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_290 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
};

struct Frame {
    float field_00;
    float field_04;
    float field_08;
    Vec3 origin;
    Vec3 axis0;
    Vec3 axis1;
};

Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(const void* source, const Vec3* direction);

// Offsets a point by each frame axis that faces against the direction, and subtracts it from a derived point.
Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_281(const void* source, const Frame* frame, const Vec3* direction)
{
    Vec3 base = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(source, direction);
    float dx = -direction->x;
    float dy = -direction->y;
    float dz = -direction->z;
    float px = frame->origin.x;
    float py = frame->origin.y;
    float pz = frame->origin.z;
    if (frame->axis0.x * dx + frame->axis0.y * dy + frame->axis0.z * dz > 0.0f) {
        px += frame->axis0.x;
        py += frame->axis0.y;
        pz += frame->axis0.z;
    }
    if (frame->axis1.x * dx + frame->axis1.y * dy + frame->axis1.z * dz > 0.0f) {
        px += frame->axis1.x;
        py += frame->axis1.y;
        pz += frame->axis1.z;
    }
    Vec3 result;
    result.x = base.x - px;
    result.y = base.y - py;
    result.z = base.z - pz;
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_290

// @f4 0x14093bd60
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_292 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeB {
    uint64_t headerData[1];
    AABB box;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        if (sweep1.Dot(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs aabb(s1))
Vec3 ComputeSupportDiff(const void* a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(a, dir);
    Vec3 negDir = -dir;
    Vec3 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_292

// @f4 0x14093beb0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_293 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri {
    uint64_t u00;
    uint64_t u08;
    uint64_t m00;
    uint64_t m08;
    uint64_t m10;
    uint64_t m18;
    uint64_t m20;
    uint64_t m28;
    uint64_t m30;
    uint64_t m38;
    uint64_t m40;
    uint64_t m48;
    uint64_t m50;
    uint64_t m58;
    Vec3 normal;
};

extern "C" Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(Vec3* out, void* a2, const Vec3* dir);
extern "C" Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(Vec3* out, const void* m, const Vec3* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_284(Vec3* out, void* a2, const Tri* tri, const Vec3* dir) {
    Vec3 a;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&a, a2, dir);
    Vec3 b;
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    Vec3 negDir(nx, ny, nz);
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&b, &tri->m00, &negDir);
    if (tri->normal.x * nx + tri->normal.y * ny + tri->normal.z * nz > 0.0f) {
        b.x += tri->normal.x;
        b.y += tri->normal.y;
        b.z += tri->normal.z;
    }
    out->x = a.x - b.x;
    out->y = a.y - b.y;
    out->z = a.z - b.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_293

// @f4 0x14093bfe0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_294 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri {
    uint32_t u00;
    uint32_t m00;
    uint32_t m04;
    uint32_t m08;
    uint32_t m0c;
    uint32_t m10;
    uint32_t m14;
    uint32_t m18;
    uint32_t m1c;
    uint32_t m20;
    uint32_t m24;
    Vec3 normal;
};

extern "C" Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(Vec3* out, void* a2, const Vec3* dir);
extern "C" Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(Vec3* out, const void* m, const Vec3* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_285(Vec3* out, void* a2, const Tri* tri, const Vec3* dir) {
    Vec3 a;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&a, a2, dir);
    Vec3 b;
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    Vec3 negDir(nx, ny, nz);
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&b, &tri->m00, &negDir);
    if (tri->normal.x * nx + tri->normal.y * ny + tri->normal.z * nz > 0.0f) {
        b.x += tri->normal.x;
        b.y += tri->normal.y;
        b.z += tri->normal.z;
    }
    out->x = a.x - b.x;
    out->y = a.y - b.y;
    out->z = a.z - b.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_294

// @f4 0x14093c110
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_295 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri {
    uint32_t u00;
    uint32_t m00;
    uint32_t m04;
    uint32_t m08;
    uint32_t m0c;
    uint32_t m10;
    uint32_t m14;
    uint32_t m18;
    uint32_t m1c;
    Vec3 normal;
};

extern "C" Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(Vec3* out, void* a2, const Vec3* dir);
extern "C" Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(Vec3* out, const void* m, const Vec3* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_286(Vec3* out, void* a2, const Tri* tri, const Vec3* dir) {
    Vec3 a;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&a, a2, dir);
    Vec3 b;
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    Vec3 negDir(nx, ny, nz);
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&b, &tri->m00, &negDir);
    if (tri->normal.x * nx + tri->normal.y * ny + tri->normal.z * nz > 0.0f) {
        b.x += tri->normal.x;
        b.y += tri->normal.y;
        b.z += tri->normal.z;
    }
    out->x = a.x - b.x;
    out->y = a.y - b.y;
    out->z = a.z - b.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_295

// @f4 0x14093c240
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_296 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeB {
    uint64_t headerData[1];
    Point base;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = base.Support(d);
        if (sweep1.Dot(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs point(s1))
Vec3 ComputeSupportDiff(const void* a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(a, dir);
    Vec3 negDir = -dir;
    Vec3 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_296

// @f4 0x14093c490
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_298 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float x, float y, float z) : x(x), y(y), z(z) {}

    Vec3 operator-() const {
        return Vec3(-x, -y, -z);
    }

    Vec3 operator-(const Vec3& rhs) const {
        return Vec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

struct BoxShape {
    uint32_t header;
    Vec3 min;
    Vec3 max;

    Vec3 Support(const Vec3& dir) const {
        return Vec3(
            dir.x > 0.0f ? max.x : min.x,
            dir.y > 0.0f ? max.y : min.y,
            dir.z > 0.0f ? max.z : min.z);
    }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(const void* shapeA, const Vec3& dir);

Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_289(const void* shapeA, const BoxShape* box, const Vec3& dir) {
    Vec3 pointA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(shapeA, dir);
    Vec3 pointB = box->Support(-dir);
    return pointA - pointB;
}

}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_298

// @f4 0x14093c550
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_CombatMathUtilities_Box_NiPoint3 {
struct Object;

struct Vector3 {
    float x;
    float y;
    float z;
};

void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(Vector3* result, Object* object, const Vector3* vector);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_CombatMathUtilities_Box_NiPoint3(Object* first, Object* second, const Vector3& vector)
{
    Vector3 base;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&base, first, &vector);
    Vector3 negated = { -vector.x, -vector.y, -vector.z };
    Vector3 offset;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&offset, second, &negated);
    Vector3 result = { base.x - offset.x, base.y - offset.y, base.z - offset.z };
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_CombatMathUtilities_Box_NiPoint3

// @f4 0x14093c600
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_299 {
struct Vec146 {
    float x;
    float y;
    float z;
};

extern void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(void*, void*, void*);
extern void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(void*, void*, void*);

Vec146 CombatMathUtilities_CalculateSupport_CombatMathUtilities_290(void* p2, void* p3, Vec146* v)
{
    Vec146 o1;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&o1, p2, v);
    Vec146 o2;
    o2.x = -v->x;
    o2.y = -v->y;
    o2.z = -v->z;
    Vec146 o3;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&o3, p3, &o2);
    Vec146 r;
    r.x = o1.x - o3.x;
    r.y = o1.y - o3.y;
    r.z = o1.z - o3.z;
    return r;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_299

// @f4 0x14093c6b0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_300 {
struct Object;

struct Vector3 {
    float x;
    float y;
    float z;
};

void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(Vector3* result, Object* object, const Vector3* vector);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_291(Object* first, Object* second, const Vector3& vector)
{
    Vector3 base;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&base, first, &vector);
    Vector3 negated = { -vector.x, -vector.y, -vector.z };
    Vector3 offset;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&offset, second, &negated);
    Vector3 result = { base.x - offset.x, base.y - offset.y, base.z - offset.z };
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_300

// @f4 0x14093c860
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone {
// src: reasoned name. Three floats.
struct Float3 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

// src: reasoned name. A shape with a part at +4 and a direction at +0x2c.
struct DirectedShape2c {
    uint32_t unk00;      // 00
    char part[0x28];     // 04
    Float3 direction;    // 2C
};

Float3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(Float3* result, void* part, const Float3* along);  // the part's extreme point along the vector

// src: reasoned name (one instance of a template). The shape's extreme point along the vector: the part's own, moved
// by the direction when the direction points along the vector.
Float3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone(Float3* result, void* object, const Float3* along)
{
    DirectedShape2c* shape = static_cast<DirectedShape2c*>(object);
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(result, shape->part, along);
    if (shape->direction.x * along->x + shape->direction.y * along->y + shape->direction.z * along->z > 0.0f) {
        result->x += shape->direction.x;
        result->y += shape->direction.y;
        result->z += shape->direction.z;
    }
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone

// @f4 0x14093c8f0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_CombatMathUtilities_Cone_NiPoint3 {
struct Object;

struct Vector3 {
    float x;
    float y;
    float z;
};

void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(Vector3* result, Object* object, const Vector3* vector);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_CombatMathUtilities_Cone_NiPoint3(Object* first, Object* second, const Vector3& vector)
{
    Vector3 base;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&base, first, &vector);
    Vector3 negated = { -vector.x, -vector.y, -vector.z };
    Vector3 offset;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&offset, second, &negated);
    Vector3 result = { base.x - offset.x, base.y - offset.y, base.z - offset.z };
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_CombatMathUtilities_Cone_NiPoint3

// @f4 0x14093c9a0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_302 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeB {
    uint32_t headerData[3];
    AABB box;
    Vec3 sweep1;
    Vec3 sweep2;
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs aabb(s2))
Vec3 ComputeSupportDiff(const void* a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(a, dir);
    Vec3 negDir = -dir;
    Vec3 supB = b.box.Support(negDir);
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    if (b.sweep2.Dot(negDir) > 0.0f) supB += b.sweep2;
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_302

// @f4 0x14093cb50
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_303 {
struct Vec3 {
    Vec3() {}
    float x;
    float y;
    float z;
};

struct Placement {
    uint32_t field_00[8];
    Vec3 anchor;
    uint32_t field_2c[21];
    Vec3 axisA;
    uint32_t field_8c;
    Vec3 axisB;
};

Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(void* owner, const Vec3* direction);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(Vec3* result, const Vec3* first, const Vec3* second);

// Offsets a point against a direction relative to a placement.
Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_293(void* owner, const Placement* placement, const Vec3* direction)
{
    Vec3 base = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(owner, direction);
    float reversedX = -direction->x;
    float reversedY = -direction->y;
    float reversedZ = -direction->z;
    Vec3 reversed;
    reversed.x = reversedX;
    reversed.y = reversedY;
    reversed.z = reversedZ;
    Vec3 offset;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&offset, &placement->anchor, &reversed);
    if (placement->axisA.x * reversedX + placement->axisA.y * reversedY + placement->axisA.z * reversedZ > 0) {
        offset.x += placement->axisA.x;
        offset.y += placement->axisA.y;
        offset.z += placement->axisA.z;
    }
    if (placement->axisB.x * reversedX + placement->axisB.y * reversedY + placement->axisB.z * reversedZ > 0) {
        offset.x += placement->axisB.x;
        offset.y += placement->axisB.y;
        offset.z += placement->axisB.z;
    }
    Vec3 result;
    result.x = base.x - offset.x;
    result.y = base.y - offset.y;
    result.z = base.z - offset.z;
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_303

// @f4 0x14093ccf0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_304 {
// Minkowski difference support mapping for convex shape vs normalized dual-swept shape  // src: reasoned
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xVal, float yVal, float zVal) : x(xVal), y(yVal), z(zVal) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }

    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
};

// src: reasoned
struct ConvexShapeA;
// src: reasoned
struct NormalizedBaseShape {
    uint32_t shapeWords[9];
};

// src: reasoned
struct DualSweptNormalizedShape {
    uint64_t headerWord00;
    NormalizedBaseShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(NiPoint3* outSupport, const ConvexShapeA* shapeA, const NiPoint3& direction);
// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(NiPoint3* outSupport, const NormalizedBaseShape* shapeB, NiPoint3 direction);

// ComputeConvexVsNormalizedDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeConvexVsNormalizedDualSweptMinkowskiSupport(
    const ConvexShapeA* shapeA,
    const DualSweptNormalizedShape* shapeB,
    const NiPoint3& direction) {
    NiPoint3 supportA;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&supportA, shapeA, direction);

    NiPoint3 negDir = -direction;
    NiPoint3 supportB;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&supportB, &shapeB->baseShape, negDir);

    if (shapeB->sweepAxis1.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis1;
    }
    if (shapeB->sweepAxis2.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis2;
    }

    return supportA - supportB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_304

// @f4 0x14093ce70
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_305 {
// Minkowski difference support mapping for convex shape vs convex dual-swept shape  // src: reasoned
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xVal, float yVal, float zVal) : x(xVal), y(yVal), z(zVal) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }

    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
};

// src: reasoned
struct ConvexBaseShape {
    uint64_t shapeWords[5];
};

// src: reasoned
struct DualSweptConvexShape {
    uint64_t headerWord00;
    ConvexBaseShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(NiPoint3* outSupport, const ConvexBaseShape* shape, const NiPoint3& direction);

// ComputeConvexVsConvexDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeConvexVsConvexDualSweptMinkowskiSupport(
    const ConvexBaseShape* shapeA,
    const DualSweptConvexShape* shapeB,
    const NiPoint3& direction) {
    NiPoint3 supportA;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&supportA, shapeA, direction);

    NiPoint3 negDir = -direction;
    NiPoint3 supportB;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&supportB, &shapeB->baseShape, -direction);

    if (shapeB->sweepAxis1.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis1;
    }
    if (shapeB->sweepAxis2.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis2;
    }

    return supportA - supportB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_305

// @f4 0x14093cff0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_306 {
// Minkowski difference support mapping for GJK collision shapes  // src: reasoned
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xVal, float yVal, float zVal) : x(xVal), y(yVal), z(zVal) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }

    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
};

struct ConvexShapeA;
struct SweptBaseShape {
    uint64_t shapeWords[4];
};

struct ExtrudedShapeB {
    uint64_t headerWord00;
    SweptBaseShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(NiPoint3* outSupport, const ConvexShapeA* shapeA, const NiPoint3& direction);
extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(NiPoint3* outSupport, const SweptBaseShape* shapeB, NiPoint3 direction);

// ComputeMinkowskiSupport  // src: reasoned
NiPoint3 ComputeMinkowskiSupport(
    const ConvexShapeA* shapeA,
    const ExtrudedShapeB* shapeB,
    const NiPoint3& direction) {
    NiPoint3 supportA;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&supportA, shapeA, direction);

    NiPoint3 negDir = -direction;
    NiPoint3 supportB;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&supportB, &shapeB->baseShape, negDir);

    if (shapeB->sweepAxis1.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis1;
    }
    if (shapeB->sweepAxis2.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis2;
    }

    return supportA - supportB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_306

// @f4 0x14093d170
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_307 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
};

struct Frame {
    float field_00;
    float field_04;
    float field_08;
    Vec3 origin;
    Vec3 axis0;
    Vec3 axis1;
};

Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(const void* source, const Vec3* direction);

// Offsets a point by each frame axis that faces against the direction, and subtracts it from a derived point.
Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_297(const void* source, const Frame* frame, const Vec3* direction)
{
    Vec3 base = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(source, direction);
    float dx = -direction->x;
    float dy = -direction->y;
    float dz = -direction->z;
    float px = frame->origin.x;
    float py = frame->origin.y;
    float pz = frame->origin.z;
    if (frame->axis0.x * dx + frame->axis0.y * dy + frame->axis0.z * dz > 0.0f) {
        px += frame->axis0.x;
        py += frame->axis0.y;
        pz += frame->axis0.z;
    }
    if (frame->axis1.x * dx + frame->axis1.y * dy + frame->axis1.z * dz > 0.0f) {
        px += frame->axis1.x;
        py += frame->axis1.y;
        pz += frame->axis1.z;
    }
    Vec3 result;
    result.x = base.x - px;
    result.y = base.y - py;
    result.z = base.z - pz;
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_307

// @f4 0x14093d460
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_309 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeB {
    uint64_t headerData[1];
    AABB box;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        if (sweep1.Dot(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs aabb(s1))
Vec3 ComputeSupportDiff(const void* a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(a, dir);
    Vec3 negDir = -dir;
    Vec3 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_309

// @f4 0x14093d5b0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_310 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri {
    uint64_t u00;
    uint64_t u08;
    uint64_t m00;
    uint64_t m08;
    uint64_t m10;
    uint64_t m18;
    uint64_t m20;
    uint64_t m28;
    uint64_t m30;
    uint64_t m38;
    uint64_t m40;
    uint64_t m48;
    uint64_t m50;
    uint64_t m58;
    Vec3 normal;
};

extern "C" Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(Vec3* out, void* a2, const Vec3* dir);
extern "C" Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(Vec3* out, const void* m, const Vec3* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_300(Vec3* out, void* a2, const Tri* tri, const Vec3* dir) {
    Vec3 a;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&a, a2, dir);
    Vec3 b;
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    Vec3 negDir(nx, ny, nz);
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&b, &tri->m00, &negDir);
    if (tri->normal.x * nx + tri->normal.y * ny + tri->normal.z * nz > 0.0f) {
        b.x += tri->normal.x;
        b.y += tri->normal.y;
        b.z += tri->normal.z;
    }
    out->x = a.x - b.x;
    out->y = a.y - b.y;
    out->z = a.z - b.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_310

// @f4 0x14093d6e0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_311 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri {
    uint32_t u00;
    uint32_t m00;
    uint32_t m04;
    uint32_t m08;
    uint32_t m0c;
    uint32_t m10;
    uint32_t m14;
    uint32_t m18;
    uint32_t m1c;
    uint32_t m20;
    Vec3 normal;
};

extern "C" Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(Vec3* out, void* a2, const Vec3* dir);
extern "C" Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(Vec3* out, const void* m, const Vec3* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_301(Vec3* out, void* a2, const Tri* tri, const Vec3* dir) {
    Vec3 a;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&a, a2, dir);
    Vec3 b;
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    Vec3 negDir(nx, ny, nz);
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&b, &tri->m00, &negDir);
    if (tri->normal.x * nx + tri->normal.y * ny + tri->normal.z * nz > 0.0f) {
        b.x += tri->normal.x;
        b.y += tri->normal.y;
        b.z += tri->normal.z;
    }
    out->x = a.x - b.x;
    out->y = a.y - b.y;
    out->z = a.z - b.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_311

// @f4 0x14093d810
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_312 {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Planes {
    char field_00[4];
    char block[0x28];
    Vector3 normal;
};

inline float Dot(const Vector3& left, float x, float y, float z) {
    return left.x * x + left.y * y + left.z * z;
}

inline Vector3& operator+=(Vector3& left, const Vector3& right) {
    left.x += right.x;
    left.y += right.y;
    left.z += right.z;
    return left;
}

void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(Vector3* result, const void* context, const Vector3* direction);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(Vector3* result, const void* block, const Vector3* direction);

// Subtracts a projected vector from a callee-built vector, adding a normal when it faces the direction.
Vector3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_302(const void* context, const Planes* planes, const Vector3* direction) {
    Vector3 start;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&start, context, direction);
    float nx = -direction->x;
    float ny = -direction->y;
    float nz = -direction->z;
    Vector3 negated = { nx, ny, nz };
    Vector3 vector;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&vector, planes->block, &negated);
    if (Dot(planes->normal, nx, ny, nz) > 0.0f) {
        vector += planes->normal;
    }
    Vector3 result = { start.x - vector.x, start.y - vector.y, start.z - vector.z };
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_312

// @f4 0x14093d940
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_313 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri {
    uint32_t u00;
    uint32_t m00;
    uint32_t m04;
    uint32_t m08;
    uint32_t m0c;
    uint32_t m10;
    uint32_t m14;
    uint32_t m18;
    uint32_t m1c;
    Vec3 normal;
};

extern "C" Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(Vec3* out, void* a2, const Vec3* dir);
extern "C" Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(Vec3* out, const void* m, const Vec3* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_303(Vec3* out, void* a2, const Tri* tri, const Vec3* dir) {
    Vec3 a;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&a, a2, dir);
    Vec3 b;
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    Vec3 negDir(nx, ny, nz);
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&b, &tri->m00, &negDir);
    if (tri->normal.x * nx + tri->normal.y * ny + tri->normal.z * nz > 0.0f) {
        b.x += tri->normal.x;
        b.y += tri->normal.y;
        b.z += tri->normal.z;
    }
    out->x = a.x - b.x;
    out->y = a.y - b.y;
    out->z = a.z - b.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_313

// @f4 0x14093da70
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_314 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeB {
    uint64_t headerData[1];
    Point base;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = base.Support(d);
        if (sweep1.Dot(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs point(s1))
Vec3 ComputeSupportDiff(const void* a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(a, dir);
    Vec3 negDir = -dir;
    Vec3 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_314

// @f4 0x14093db50
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_CombatMathUtilities_AABB_NiPoint3 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float x, float y, float z) : x(x), y(y), z(z) {}

    Vec3 operator-() const {
        return Vec3(-x, -y, -z);
    }

    Vec3 operator-(const Vec3& rhs) const {
        return Vec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

struct BoxShape {
    uint32_t header;
    Vec3 min;
    Vec3 max;

    Vec3 Support(const Vec3& dir) const {
        return Vec3(
            dir.x > 0.0f ? max.x : min.x,
            dir.y > 0.0f ? max.y : min.y,
            dir.z > 0.0f ? max.z : min.z);
    }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(const void* shapeA, const Vec3& dir);

Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_CombatMathUtilities_AABB_NiPoint3(const void* shapeA, const BoxShape* box, const Vec3& dir) {
    Vec3 pointA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(shapeA, dir);
    Vec3 pointB = box->Support(-dir);
    return pointA - pointB;
}

}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_CombatMathUtilities_AABB_NiPoint3

// @f4 0x14093dc10
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_CombatMathUtilities_Box_NiPoint3 {
struct Object;

struct Vector3 {
    float x;
    float y;
    float z;
};

void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(Vector3* result, Object* object, const Vector3* vector);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_CombatMathUtilities_Box_NiPoint3(Object* first, Object* second, const Vector3& vector)
{
    Vector3 base;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&base, first, &vector);
    Vector3 negated = { -vector.x, -vector.y, -vector.z };
    Vector3 offset;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&offset, second, &negated);
    Vector3 result = { base.x - offset.x, base.y - offset.y, base.z - offset.z };
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_CombatMathUtilities_Box_NiPoint3

// @f4 0x14093dcc0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_315 {
struct Vec3
{
    float x, y, z;
};

Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(Vec3* result, void* a, const Vec3* v);
Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(Vec3* result, void* b, const Vec3* v);

Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_304(Vec3* result, void* a, void* b, const Vec3* v)
{
    Vec3 first;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&first, a, v);
    Vec3 negated = { -v->x, -v->y, -v->z };
    Vec3 second;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&second, b, &negated);
    result->x = first.x - second.x;
    result->y = first.y - second.y;
    result->z = first.z - second.z;
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_315

// @f4 0x14093dd70
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_316 {
struct Object;

struct Vector3 {
    float x;
    float y;
    float z;
};

void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(Vector3* result, Object* object, const Vector3* vector);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_305(Object* first, Object* second, const Vector3& vector)
{
    Vector3 base;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&base, first, &vector);
    Vector3 negated = { -vector.x, -vector.y, -vector.z };
    Vector3 offset;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&offset, second, &negated);
    Vector3 result = { base.x - offset.x, base.y - offset.y, base.z - offset.z };
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_316

// @f4 0x14093df20
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace {
struct Vec3 { float x; float y; float z; };
struct Arg2 {
    float f00; float f04; float f08; float f0c;
    float f10; float f14; float f18; float f1c;
    float f20; float f24; float f28; float f2c;
};
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(Vec3* out, float* a, Vec3* dir);

Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace(Vec3* out, Arg2* a, Vec3* dir)
{
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(out, &a->f04, dir);
    float dot = a->f24 * dir->x + a->f28 * dir->y + a->f2c * dir->z;
    if (dot > 0.0f) {
        float& yr = out->y;
        float yv = yr;
        out->x += a->f24;
        yr = a->f28 + yv;
        __m128 vz = _mm_load_ss(&a->f2c);
        vz = _mm_add_ss(vz, _mm_load_ss(&out->z));
        _mm_store_ss(&out->z, vz);
    }
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace

// @f4 0x14093dfb0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_317 {
struct Point3 {
    Point3() {}
    Point3(float x, float y, float z) : x(x), y(y), z(z) {}

    Point3 operator-() const { return Point3(-x, -y, -z); }
    Point3 operator-(const Point3& other) const { return Point3(x - other.x, y - other.y, z - other.z); }

    float x;
    float y;
    float z;
};

struct Shape;

// The point of a shape that lies furthest along a direction.
Point3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(const Shape& shape, const Point3& direction);

// The furthest point of the first shape along the direction minus the furthest point of the second shape against
// it.
Point3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_306(const Shape& first, const Shape& second, const Point3& direction)
{
    Point3 firstPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(first, direction);
    Point3 secondPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(second, -direction);
    return firstPoint - secondPoint;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_317

// @f4 0x14093e060
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_318 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeB {
    uint32_t headerData[3];
    AABB box;
    Vec3 sweep1;
    Vec3 sweep2;
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs aabb(s2))
Vec3 ComputeSupportDiff(const void* a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(a, dir);
    Vec3 negDir = -dir;
    Vec3 supB = b.box.Support(negDir);
    if (b.sweep1.Dot(negDir) > 0.0f) supB += b.sweep1;
    if (b.sweep2.Dot(negDir) > 0.0f) supB += b.sweep2;
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_318

// @f4 0x14093e210
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_319 {
struct Vec3 {
    Vec3() {}
    float x;
    float y;
    float z;
};

struct Placement {
    uint32_t field_00[8];
    Vec3 anchor;
    uint32_t field_2c[21];
    Vec3 axisA;
    uint32_t field_8c;
    Vec3 axisB;
};

Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(void* owner, const Vec3* direction);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(Vec3* result, const Vec3* first, const Vec3* second);

// Offsets a point against a direction relative to a placement.
Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_308(void* owner, const Placement* placement, const Vec3* direction)
{
    Vec3 base = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(owner, direction);
    float reversedX = -direction->x;
    float reversedY = -direction->y;
    float reversedZ = -direction->z;
    Vec3 reversed;
    reversed.x = reversedX;
    reversed.y = reversedY;
    reversed.z = reversedZ;
    Vec3 offset;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&offset, &placement->anchor, &reversed);
    if (placement->axisA.x * reversedX + placement->axisA.y * reversedY + placement->axisA.z * reversedZ > 0) {
        offset.x += placement->axisA.x;
        offset.y += placement->axisA.y;
        offset.z += placement->axisA.z;
    }
    if (placement->axisB.x * reversedX + placement->axisB.y * reversedY + placement->axisB.z * reversedZ > 0) {
        offset.x += placement->axisB.x;
        offset.y += placement->axisB.y;
        offset.z += placement->axisB.z;
    }
    Vec3 result;
    result.x = base.x - offset.x;
    result.y = base.y - offset.y;
    result.z = base.z - offset.z;
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_319

// @f4 0x14093e3b0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_320 {
// Minkowski difference support mapping for swept base shape vs normalized dual-swept shape  // src: reasoned
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xVal, float yVal, float zVal) : x(xVal), y(yVal), z(zVal) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }

    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
};

// src: reasoned
struct SweptBaseShapeA;
// src: reasoned
struct NormalizedBaseShape {
    uint32_t shapeWords[9];
};

// src: reasoned
struct DualSweptNormalizedShape {
    uint64_t headerWord00;
    NormalizedBaseShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(NiPoint3* outSupport, const SweptBaseShapeA* shapeA, const NiPoint3& direction);
// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(NiPoint3* outSupport, const NormalizedBaseShape* shapeB, NiPoint3 direction);

// ComputeSweptBaseVsNormalizedDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeSweptBaseVsNormalizedDualSweptMinkowskiSupport(
    const SweptBaseShapeA* shapeA,
    const DualSweptNormalizedShape* shapeB,
    const NiPoint3& direction) {
    NiPoint3 supportA;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&supportA, shapeA, direction);

    NiPoint3 negDir = -direction;
    NiPoint3 supportB;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&supportB, &shapeB->baseShape, negDir);

    if (shapeB->sweepAxis1.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis1;
    }
    if (shapeB->sweepAxis2.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis2;
    }

    return supportA - supportB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_320

// @f4 0x14093e530
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_321 {
// Minkowski difference support mapping for swept base shape vs convex dual-swept shape  // src: reasoned
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xVal, float yVal, float zVal) : x(xVal), y(yVal), z(zVal) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }

    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
};

// src: reasoned
struct SweptBaseShapeA;
// src: reasoned
struct ConvexBaseShape {
    uint64_t shapeWords[5];
};

// src: reasoned
struct DualSweptConvexShape {
    uint64_t headerWord00;
    ConvexBaseShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(NiPoint3* outSupport, const SweptBaseShapeA* shapeA, const NiPoint3& direction);
// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(NiPoint3* outSupport, const ConvexBaseShape* shapeB, NiPoint3 direction);

// ComputeSweptBaseVsConvexDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeSweptBaseVsConvexDualSweptMinkowskiSupport(
    const SweptBaseShapeA* shapeA,
    const DualSweptConvexShape* shapeB,
    const NiPoint3& direction) {
    NiPoint3 supportA;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&supportA, shapeA, direction);

    NiPoint3 negDir = -direction;
    NiPoint3 supportB;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&supportB, &shapeB->baseShape, negDir);

    if (shapeB->sweepAxis1.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis1;
    }
    if (shapeB->sweepAxis2.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis2;
    }

    return supportA - supportB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_321

// @f4 0x14093e6b0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_322 {
// Minkowski difference support mapping for swept base shape vs dual-swept shape  // src: reasoned
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xVal, float yVal, float zVal) : x(xVal), y(yVal), z(zVal) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }

    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
};

// src: reasoned
struct SweptBaseShape {
    uint64_t shapeWords[4];
};

// src: reasoned
struct DualSweptShape {
    uint64_t headerWord00;
    SweptBaseShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(NiPoint3* outSupport, const SweptBaseShape* shape, const NiPoint3& direction);

// ComputeSweptBaseVsDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeSweptBaseVsDualSweptMinkowskiSupport(
    const SweptBaseShape* shapeA,
    const DualSweptShape* shapeB,
    const NiPoint3& direction) {
    NiPoint3 supportA;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&supportA, shapeA, direction);

    NiPoint3 negDir = -direction;
    NiPoint3 supportB;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&supportB, &shapeB->baseShape, -direction);

    if (shapeB->sweepAxis1.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis1;
    }
    if (shapeB->sweepAxis2.Dot(negDir) > 0.0f) {
        supportB += shapeB->sweepAxis2;
    }

    return supportA - supportB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_322

// @f4 0x14093e830
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_323 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
};

struct Frame {
    float field_00;
    float field_04;
    float field_08;
    Vec3 origin;
    Vec3 axis0;
    Vec3 axis1;
};

Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(const void* source, const Vec3* direction);

// Offsets a point by each frame axis that faces against the direction, and subtracts it from a derived point.
Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_312(const void* source, const Frame* frame, const Vec3* direction)
{
    Vec3 base = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(source, direction);
    float dx = -direction->x;
    float dy = -direction->y;
    float dz = -direction->z;
    float px = frame->origin.x;
    float py = frame->origin.y;
    float pz = frame->origin.z;
    if (frame->axis0.x * dx + frame->axis0.y * dy + frame->axis0.z * dz > 0.0f) {
        px += frame->axis0.x;
        py += frame->axis0.y;
        pz += frame->axis0.z;
    }
    if (frame->axis1.x * dx + frame->axis1.y * dy + frame->axis1.z * dz > 0.0f) {
        px += frame->axis1.x;
        py += frame->axis1.y;
        pz += frame->axis1.z;
    }
    Vec3 result;
    result.x = base.x - px;
    result.y = base.y - py;
    result.z = base.z - pz;
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_323

// @f4 0x14093eb20
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_325 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeB {
    uint64_t headerData[1];
    AABB box;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        if (sweep1.Dot(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs aabb(s1))
Vec3 ComputeSupportDiff(const void* a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(a, dir);
    Vec3 negDir = -dir;
    Vec3 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_325

// @f4 0x14093ec70
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_326 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri {
    uint64_t u00;
    uint64_t u08;
    uint64_t m00;
    uint64_t m08;
    uint64_t m10;
    uint64_t m18;
    uint64_t m20;
    uint64_t m28;
    uint64_t m30;
    uint64_t m38;
    uint64_t m40;
    uint64_t m48;
    uint64_t m50;
    uint64_t m58;
    Vec3 normal;
};

extern "C" Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(Vec3* out, void* a2, const Vec3* dir);
extern "C" Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(Vec3* out, const void* m, const Vec3* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_315(Vec3* out, void* a2, const Tri* tri, const Vec3* dir) {
    Vec3 a;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&a, a2, dir);
    Vec3 b;
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    Vec3 negDir(nx, ny, nz);
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(&b, &tri->m00, &negDir);
    if (tri->normal.x * nx + tri->normal.y * ny + tri->normal.z * nz > 0.0f) {
        b.x += tri->normal.x;
        b.y += tri->normal.y;
        b.z += tri->normal.z;
    }
    out->x = a.x - b.x;
    out->y = a.y - b.y;
    out->z = a.z - b.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_326

// @f4 0x14093eda0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_327 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri {
    uint32_t u00;
    uint32_t m00;
    uint32_t m04;
    uint32_t m08;
    uint32_t m0c;
    uint32_t m10;
    uint32_t m14;
    uint32_t m18;
    uint32_t m1c;
    uint32_t m20;
    Vec3 normal;
};

extern "C" Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(Vec3* out, void* a2, const Vec3* dir);
extern "C" Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(Vec3* out, const void* m, const Vec3* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_316(Vec3* out, void* a2, const Tri* tri, const Vec3* dir) {
    Vec3 a;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&a, a2, dir);
    Vec3 b;
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    Vec3 negDir(nx, ny, nz);
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&b, &tri->m00, &negDir);
    if (tri->normal.x * nx + tri->normal.y * ny + tri->normal.z * nz > 0.0f) {
        b.x += tri->normal.x;
        b.y += tri->normal.y;
        b.z += tri->normal.z;
    }
    out->x = a.x - b.x;
    out->y = a.y - b.y;
    out->z = a.z - b.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_327

// @f4 0x14093eed0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_328 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri {
    uint32_t u00;
    uint32_t m00;
    uint32_t m04;
    uint32_t m08;
    uint32_t m0c;
    uint32_t m10;
    uint32_t m14;
    uint32_t m18;
    uint32_t m1c;
    uint32_t m20;
    uint32_t m24;
    Vec3 normal;
};

extern "C" Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(Vec3* out, void* a2, const Vec3* dir);
extern "C" Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(Vec3* out, const void* m, const Vec3* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_317(Vec3* out, void* a2, const Tri* tri, const Vec3* dir) {
    Vec3 a;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&a, a2, dir);
    Vec3 b;
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    Vec3 negDir(nx, ny, nz);
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&b, &tri->m00, &negDir);
    if (tri->normal.x * nx + tri->normal.y * ny + tri->normal.z * nz > 0.0f) {
        b.x += tri->normal.x;
        b.y += tri->normal.y;
        b.z += tri->normal.z;
    }
    out->x = a.x - b.x;
    out->y = a.y - b.y;
    out->z = a.z - b.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_328

// @f4 0x14093f000
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_329 {
// Generic: a point from one helper, offset by a second helper's result when a dot product is positive,
// and the difference written to the output.
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Context_record {
    uint32_t field_00;
    Vector3 field_04;
    uint32_t field_10;
    uint32_t field_14;
    uint32_t field_18;
    uint32_t field_1c;
    uint32_t field_20;
    Vector3 field_24;
};

void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(Vector3* result, const void* context, const Vector3* point);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(Vector3* result, const Vector3* origin, const Vector3* direction);

Vector3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_318(Vector3* result, const void* context, Context_record* record, const Vector3* input)
{
    Vector3 base;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&base, context, input);
    float negatedX = -input->x;
    float negatedY = -input->y;
    float negatedZ = -input->z;
    Vector3 negated = { negatedX, negatedY, negatedZ };
    Vector3 offset;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&offset, &record->field_04, &negated);
    if (record->field_24.x * negatedX + record->field_24.y * negatedY + record->field_24.z * negatedZ > 0.0f) {
        offset.x += record->field_24.x;
        offset.y += record->field_24.y;
        offset.z += record->field_24.z;
    }
    result->x = base.x - offset.x;
    result->y = base.y - offset.y;
    result->z = base.z - offset.z;
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_329

// @f4 0x14093f130
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_330 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeB {
    uint64_t headerData[1];
    Point base;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = base.Support(d);
        if (sweep1.Dot(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs point(s1))
Vec3 ComputeSupportDiff(const void* a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(a, dir);
    Vec3 negDir = -dir;
    Vec3 supB = b.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_330

// @f4 0x14093f210
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_331 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float x, float y, float z) : x(x), y(y), z(z) {}

    Vec3 operator-() const {
        return Vec3(-x, -y, -z);
    }

    Vec3 operator-(const Vec3& rhs) const {
        return Vec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

struct BoxShape {
    uint32_t header;
    Vec3 min;
    Vec3 max;

    Vec3 Support(const Vec3& dir) const {
        return Vec3(
            dir.x > 0.0f ? max.x : min.x,
            dir.y > 0.0f ? max.y : min.y,
            dir.z > 0.0f ? max.z : min.z);
    }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(const void* shapeA, const Vec3& dir);

Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_319(const void* shapeA, const BoxShape* box, const Vec3& dir) {
    Vec3 pointA = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(shapeA, dir);
    Vec3 pointB = box->Support(-dir);
    return pointA - pointB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_331

// @f4 0x14093f2d0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_332 {
struct Point
{
    float x;
    float y;
    float z;

    Point() {}
    Point(float x, float y, float z) : x(x), y(y), z(z) {}

    Point operator-() const { return Point(-x, -y, -z); }
    Point operator-(const Point& other) const
    {
        return Point(x - other.x, y - other.y, z - other.z);
    }
};

struct FirstShape;
struct SecondShape;

Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(const FirstShape* shape, const Point& direction);
Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(const SecondShape* shape, const Point& direction);

Point CombatMathUtilities_CalculateSupport_CombatMathUtilities_320(const FirstShape* first, const SecondShape* second, const Point& direction)
{
    Point firstPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(first, direction);
    Point opposite = -direction;
    Point secondPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box_NiPoint3(second, opposite);
    return firstPoint - secondPoint;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_332

// @f4 0x14093f380
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_333 {
struct Object;

struct Vector3 {
    float x;
    float y;
    float z;
};

void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(Vector3* result, Object* object, const Vector3* vector);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_321(Object* first, Object* second, const Vector3& vector)
{
    Vector3 base;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&base, first, &vector);
    Vector3 negated = { -vector.x, -vector.y, -vector.z };
    Vector3 offset;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(&offset, second, &negated);
    Vector3 result = { base.x - offset.x, base.y - offset.y, base.z - offset.z };
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_333

// @f4 0x14093f430
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_334 {
struct Object;

struct Vector3 {
    float x;
    float y;
    float z;
};

void CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(Vector3* result, Object* object, const Vector3* vector);
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_322(Object* first, Object* second, const Vector3& vector)
{
    Vector3 base;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(&base, first, &vector);
    Vector3 negated = { -vector.x, -vector.y, -vector.z };
    Vector3 offset;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(&offset, second, &negated);
    Vector3 result = { base.x - offset.x, base.y - offset.y, base.z - offset.z };
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_334

// @f4 0x14093f4e0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_Point {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
    float Dot(const NiPoint3& point) const {
        return x * point.x + y * point.y + z * point.z;
    }
    NiPoint3& operator+=(const NiPoint3& other) {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
};

namespace CombatMathUtilities {
    class Point {
    public:
        unsigned int shapeType;
        NiPoint3 position;
    };

    template <class Shape> class SweptShape {
    public:
        unsigned int shapeType;
        Shape shape;
        NiPoint3 sweep;
    };

    template <class Shape>
    NiPoint3 CalculateSupport(const SweptShape<Shape>& arSweptShape, const NiPoint3& arDirection);

    template <>
    // src: PC_PDB_2019 0x14093f4e0
    NiPoint3 CalculateSupport<Point>(const SweptShape<Point>& arSweptShape, const NiPoint3& arDirection)
    {
        NiPoint3 support = arSweptShape.shape.position;
        if (arSweptShape.sweep.Dot(arDirection) > 0.0f)
            support += arSweptShape.sweep;
        return support;
    }
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_Point

// @f4 0x14093f5c0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_335 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

struct ShapeA {
    uint32_t headerData[1];
    Vec3 pt;
};
struct ShapeB {
    uint32_t headerData[3];
    AABB box;
    Vec3 sweep1;
    Vec3 sweep2;
};

// src: reasoned name (compute Minkowski support difference for point(s0) vs aabb(s2))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = a.pt;
    Vec3 negDir = -dir;
    Vec3 supB = b.box.Support(negDir);
    if (b.sweep1.DotYXZ(negDir) > 0.0f) supB += b.sweep1;
    if (b.sweep2.DotYXZ(negDir) > 0.0f) supB += b.sweep2;
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_335

// @f4 0x14093f770
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_336 {
class __declspec(align(16)) NiMatrix3 {
public:
    float entry[3][4];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }
    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
    NiPoint3 operator*(float s) const {
        return NiPoint3(x * s, y * s, z * s);
    }
    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
    float Unitize() {
        float len = sqrtf(x * x + y * y + z * z);
        if (len > 1e-6f) {
            float inv = 1.0f / len;
            x *= inv;
            y *= inv;
            z *= inv;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
        return len;
    }
};

namespace CombatMathUtilities {

template <class Derived>
class ShapeT {
public:
    uint32_t typeTag;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    float fLength;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
};

NiPoint3 CalculateSupport(const Box& arBox, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Capsule& arCapsule, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Cone& arCone, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const HalfSpace& arHalfSpace, const NiPoint3& arDirection);

__forceinline NiPoint3 GetPointSupport(const Point& arPoint) {
    return arPoint.Position;
}

__forceinline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection) {
    NiPoint3 dir = arDirection;
    dir.Unitize();
    return arSphere.Center + dir * arSphere.fRadius;
}

__forceinline NiPoint3 CalculateSupport(const AABB& arAABB, const NiPoint3& arDirection) {
    return NiPoint3(
        (arDirection.x > 0.0f) ? arAABB.Max.x : arAABB.Min.x,
        (arDirection.y > 0.0f) ? arAABB.Max.y : arAABB.Min.y,
        (arDirection.z > 0.0f) ? arAABB.Max.z : arAABB.Min.z);
}

__forceinline NiPoint3 CalculateSupport(const SweptShape<Point>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = GetPointSupport(arSweptShape.mShape);
    if (arSweptShape.Translation.Dot(arDirection) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class T>
__forceinline NiPoint3 CalculateSupport(const SweptShape<T>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = CalculateSupport(arSweptShape.mShape, NiPoint3(arDirection));
    if (arSweptShape.Translation.Dot(arDirection) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class S1, class S2>
NiPoint3 CalculateSupport(const S1& arShape1, const S2& arShape2, const NiPoint3& arDirection);

// src: PC_PDB_2019 0x14093f770
template <>
NiPoint3 CalculateSupport<
    Point,
    SweptShape<SweptShape<Box> >>(
    const Point& arShape1,
    const SweptShape<SweptShape<Box> >& arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1 = GetPointSupport(arShape1);
    NiPoint3 support2 = CalculateSupport(arShape2, -arDirection);
    return support1 - support2;
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_336

// @f4 0x14093f920
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_337 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    Vec3 pt;
};
struct ShapeB {
    uint64_t headerData[1];
    uint32_t baseShape[9];
    Vec3 sweep1;
    Vec3 sweep2;
};

// src: reasoned name (compute Minkowski support difference for point(s0) vs ext(s2))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = a.pt;
    Vec3 negDir = -dir;
    Vec3 supB = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3(b.baseShape, Vec3(negDir));
    if (b.sweep1.DotYXZ(negDir) > 0.0f) supB += b.sweep1;
    if (b.sweep2.DotYXZ(negDir) > 0.0f) supB += b.sweep2;
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_337

// @f4 0x14093fab0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_338 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    Vec3 pt;
};
struct ShapeB {
    uint64_t headerData[1];
    uint64_t baseShape[5];
    Vec3 sweep1;
    Vec3 sweep2;
};

// src: reasoned name (compute Minkowski support difference for point(s0) vs ext(s2))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = a.pt;
    Vec3 negDir = -dir;
    Vec3 supB = CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone_NiPoint3(b.baseShape, Vec3(negDir));
    if (b.sweep1.DotYXZ(negDir) > 0.0f) supB += b.sweep1;
    if (b.sweep2.DotYXZ(negDir) > 0.0f) supB += b.sweep2;
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_338

// @f4 0x14093fc40
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_339 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    Vec3 pt;
};
struct ShapeB {
    uint64_t headerData[1];
    uint64_t baseShape[4];
    Vec3 sweep1;
    Vec3 sweep2;
};

// src: reasoned name (compute Minkowski support difference for point(s0) vs ext(s2))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = a.pt;
    Vec3 negDir = -dir;
    Vec3 supB = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace_NiPoint3(b.baseShape, Vec3(negDir));
    if (b.sweep1.DotYXZ(negDir) > 0.0f) supB += b.sweep1;
    if (b.sweep2.DotYXZ(negDir) > 0.0f) supB += b.sweep2;
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_339

// @f4 0x14093fdd0
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_340 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

struct ShapeA {
    uint32_t headerData[1];
    Vec3 pt;
};
struct ShapeB {
    uint32_t headerData[3];
    Vec3 pt;
    Vec3 sweep1;
    Vec3 sweep2;
};

// src: reasoned name (compute Minkowski support difference for point(s0) vs point(s2))
Vec3 ComputeSupportDiff(const ShapeA& a, const ShapeB& b, const Vec3& dir) {
    Vec3 supA = a.pt;
    Vec3 negDir = -dir;
    Vec3 supB = b.pt;
    if (b.sweep1.DotYXZ(negDir) > 0.0f) supB += b.sweep1;
    if (b.sweep2.DotYXZ(negDir) > 0.0f) supB += b.sweep2;
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_340

// @f4 0x14097e540
namespace ns_CombatMathUtilities_CreateSweptShape_CombatMathUtilities_Cylinder {
void CombatMathUtilities_SweptShape_CombatMathUtilities_Cylinder_ctor(void*, void*, void*, int);

void* CombatMathUtilities_CreateSweptShape_CombatMathUtilities_Cylinder(void* apArg1, void* apArg2, void* apArg3)
{
    CombatMathUtilities_SweptShape_CombatMathUtilities_Cylinder_ctor(apArg1, apArg2, apArg3, 0);
    return apArg1;
}
}   // namespace ns_CombatMathUtilities_CreateSweptShape_CombatMathUtilities_Cylinder

// @f4 0x14097e6b0
namespace ns_CombatMathUtilities_GetShapeLocation_CombatMathUtilities_2 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Box : public Shape
{
public:
    NiMatrix3 rotation;
    NiPoint3 origin;
    NiPoint3 extents;

    void GetPosition(NiPoint3& position) const { position = origin; }
};

// A shape that moves along a straight line.
template <class ShapeT>
class SweptShape : public Shape
{
public:
    ShapeT shape;
    NiPoint3 movement;

    void GetPosition(NiPoint3& position) const { shape.GetPosition(position); }
};

template <class ShapeT>
void GetShapePosition(const Shape& shape, NiPoint3& position);

// src: reasoned name (the shape table's entry that returns the position of a shape)
template <>
void GetShapePosition<SweptShape<SweptShape<Box> >>(const Shape& shape, NiPoint3& position)
{
    static_cast<const SweptShape<SweptShape<Box> >&>(shape).GetPosition(position);
}

}
}   // namespace ns_CombatMathUtilities_GetShapeLocation_CombatMathUtilities_2

// @f4 0x14097e6d0
namespace ns_CombatMathUtilities_GetShapeLocation_CombatMathUtilities_3 {
struct Record { unsigned char unknown[0xc]; unsigned values[3]; };

void CombatMathUtilities_GetShapeLocation_CombatMathUtilities_3(const Record* record, unsigned* result)
{
    result[0] = record->values[0];
    result[1] = record->values[1];
    result[2] = record->values[2];
}
}   // namespace ns_CombatMathUtilities_GetShapeLocation_CombatMathUtilities_3

// @f4 0x14097e6f0
namespace ns_CombatMathUtilities_GetShapeLocation_CombatMathUtilities_4 {
struct Record { unsigned char unknown[0xc]; unsigned values[3]; };

void CombatMathUtilities_GetShapeLocation_CombatMathUtilities_4(const Record* record, unsigned* result)
{
    result[0] = record->values[0];
    result[1] = record->values[1];
    result[2] = record->values[2];
}
}   // namespace ns_CombatMathUtilities_GetShapeLocation_CombatMathUtilities_4

// @f4 0x14097e710
namespace ns_CombatMathUtilities_GetShapeLocation_CombatMathUtilities_5 {
struct Record { unsigned char unknown[0x1c]; unsigned values[3]; };

void CombatMathUtilities_GetShapeLocation_CombatMathUtilities_5(const Record* record, unsigned* result)
{
    result[0] = record->values[0];
    result[1] = record->values[1];
    result[2] = record->values[2];
}
}   // namespace ns_CombatMathUtilities_GetShapeLocation_CombatMathUtilities_5

// @f4 0x14097e730
namespace ns_CombatMathUtilities_GetShapeLocation_CombatMathUtilities_6 {
struct Record { unsigned char unknown[0xc]; unsigned values[3]; };

void CombatMathUtilities_GetShapeLocation_CombatMathUtilities_6(const Record* record, unsigned* result)
{
    result[0] = record->values[0];
    result[1] = record->values[1];
    result[2] = record->values[2];
}
}   // namespace ns_CombatMathUtilities_GetShapeLocation_CombatMathUtilities_6

// @f4 0x14097e750
namespace ns_CombatMathUtilities_GetShapeLocation_CombatMathUtilities_7 {
struct Record { unsigned char unknown[0xc]; unsigned values[3]; };

void CombatMathUtilities_GetShapeLocation_CombatMathUtilities_7(const Record* record, unsigned* result)
{
    result[0] = record->values[0];
    result[1] = record->values[1];
    result[2] = record->values[2];
}
}   // namespace ns_CombatMathUtilities_GetShapeLocation_CombatMathUtilities_7

// @f4 0x14097e7c0
namespace ns_CombatMathUtilities_GetShapeLocation_CombatMathUtilities_9 {
struct Record { unsigned char unknown[0x50]; unsigned values[3]; };

void CombatMathUtilities_GetShapeLocation_CombatMathUtilities_9(const Record* record, unsigned* result)
{
    result[0] = record->values[0];
    result[1] = record->values[1];
    result[2] = record->values[2];
}
}   // namespace ns_CombatMathUtilities_GetShapeLocation_CombatMathUtilities_9

// @f4 0x14097e7e0
namespace ns_CombatMathUtilities_GetShapeLocation_CombatMathUtilities_10 {
struct Record { unsigned char unknown[8]; unsigned values[3]; };

void CombatMathUtilities_GetShapeLocation_CombatMathUtilities_10(const Record* record, unsigned* result)
{
    result[0] = record->values[0];
    result[1] = record->values[1];
    result[2] = record->values[2];
}
}   // namespace ns_CombatMathUtilities_GetShapeLocation_CombatMathUtilities_10

// @f4 0x14097e800
namespace ns_CombatMathUtilities_GetShapeLocation_CombatMathUtilities_11 {
struct Record { unsigned char unknown[8]; unsigned values[3]; };

void CombatMathUtilities_GetShapeLocation_CombatMathUtilities_11(const Record* record, unsigned* result)
{
    result[0] = record->values[0];
    result[1] = record->values[1];
    result[2] = record->values[2];
}
}   // namespace ns_CombatMathUtilities_GetShapeLocation_CombatMathUtilities_11

// @f4 0x14097e820
namespace ns_CombatMathUtilities_GetShapeLocation_CombatMathUtilities_12 {
struct Record { unsigned char unknown[0x18]; unsigned values[3]; };

void CombatMathUtilities_GetShapeLocation_CombatMathUtilities_12(const Record* record, unsigned* result)
{
    result[0] = record->values[0];
    result[1] = record->values[1];
    result[2] = record->values[2];
}
}   // namespace ns_CombatMathUtilities_GetShapeLocation_CombatMathUtilities_12

// @f4 0x14097e840
namespace ns_CombatMathUtilities_GetShapeLocation_CombatMathUtilities_13 {
struct Record { unsigned char unknown[8]; unsigned values[3]; };

void CombatMathUtilities_GetShapeLocation_CombatMathUtilities_13(const Record* record, unsigned* result)
{
    result[0] = record->values[0];
    result[1] = record->values[1];
    result[2] = record->values[2];
}
}   // namespace ns_CombatMathUtilities_GetShapeLocation_CombatMathUtilities_13

// @f4 0x14097e860
namespace ns_CombatMathUtilities_GetShapeLocation_CombatMathUtilities_14 {
struct Record { unsigned char unknown[8]; unsigned values[3]; };

void CombatMathUtilities_GetShapeLocation_CombatMathUtilities_14(const Record* record, unsigned* result)
{
    result[0] = record->values[0];
    result[1] = record->values[1];
    result[2] = record->values[2];
}
}   // namespace ns_CombatMathUtilities_GetShapeLocation_CombatMathUtilities_14

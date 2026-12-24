// Functions of bspathfinding/BSNavmeshMath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <math.h>
#include <cmath>
#include <float.h>

// @f4 0x1424c5240
namespace ns_BSNavmeshMath_Get2DBaryCentricCoord_NiPoint2_NiPoint2_NiPoint2_NiPoint2_NiPoint3 {
struct Point2
{
    float x;
    float y;
};

struct Object
{
    float x;
    float y;
    float z;
};

bool BSNavmeshMath_Get2DBaryCentricCoord_NiPoint2_NiPoint2_NiPoint2_NiPoint2_NiPoint3(const Point2* a, const Point2* b, const Point2* c, const Point2* d, Object* result)
{
    float denom = (b->x - a->x) * (c->y - a->y) - (c->x - a->x) * (b->y - a->y);
    if (denom == 0.0f)
        return false;

    float inv = 1.0f / denom;

    float t = ((b->x - d->x) * (c->y - d->y) - (c->x - d->x) * (b->y - d->y)) * inv;
    result->x = t;

    float u = ((c->x - d->x) * (a->y - d->y) - (a->x - d->x) * (c->y - d->y)) * inv;
    result->y = u;

    float v = ((a->x - d->x) * (b->y - d->y) - (b->x - d->x) * (a->y - d->y)) * inv;
    result->z = v;

    return true;
}
}   // namespace ns_BSNavmeshMath_Get2DBaryCentricCoord_NiPoint2_NiPoint2_NiPoint2_NiPoint2_NiPoint3

// @f4 0x1424c55a0
namespace ns_BSNavmeshMath_ProjectPointOntoSegment_NiPoint3_NiPoint3_NiPoint3_float_NiPoint3 {
// src: PC_PDB_2019 0x1424c55a0

class NiPoint3 {
public:
	float x;
	float y;
	float z;

	NiPoint3 operator*(float afScalar) const
	{
		NiPoint3 r;
		r.x = x * afScalar;
		r.y = y * afScalar;
		r.z = z * afScalar;
		return r;
	}
	NiPoint3 operator+(const NiPoint3& arPt) const
	{
		NiPoint3 r;
		r.x = x + arPt.x;
		r.y = y + arPt.y;
		r.z = z + arPt.z;
		return r;
	}
};

class BSNavmeshMath {
public:
	static void ProjectPointOntoSegment(const NiPoint3& arPoint, const NiPoint3& arSegmentStart,
	                                    const NiPoint3& arSegmentEnd, float& arfRetPercent, NiPoint3& arRetPoint);
};

void BSNavmeshMath::ProjectPointOntoSegment(const NiPoint3& arPoint, const NiPoint3& arSegmentStart,
                                            const NiPoint3& arSegmentEnd, float& arfRetPercent, NiPoint3& arRetPoint)
{
	NiPoint3 seg;
	seg.x = arSegmentEnd.x - arSegmentStart.x;
	seg.y = arSegmentEnd.y - arSegmentStart.y;
	seg.z = arSegmentEnd.z - arSegmentStart.z;
	float lengthSq = seg.x * seg.x;
	lengthSq += seg.y * seg.y;
	lengthSq += seg.z * seg.z;
	if (lengthSq < 1.1920929e-7f) {
		arRetPoint.x = arSegmentEnd.x;
		arRetPoint.y = arSegmentEnd.y;
		arRetPoint.z = arSegmentEnd.z;
		arfRetPercent = 1.0f;
	} else {
		NiPoint3 diff;
		diff.x = arPoint.x - arSegmentStart.x;
		diff.y = arPoint.y - arSegmentStart.y;
		diff.z = arPoint.z - arSegmentStart.z;
		float dot = diff.x * seg.x + diff.y * seg.y + diff.z * seg.z;
		if (dot <= 0.0f) {
			arRetPoint.x = arSegmentStart.x;
			arRetPoint.y = arSegmentStart.y;
			arRetPoint.z = arSegmentStart.z;
			arfRetPercent = 0.0f;
		} else if (lengthSq <= dot) {
			arRetPoint.x = arSegmentEnd.x;
			arRetPoint.y = arSegmentEnd.y;
			arRetPoint.z = arSegmentEnd.z;
			arfRetPercent = 1.0f;
		} else {
			float t = dot / lengthSq;
			arfRetPercent = t;
			NiPoint3 projected = arSegmentStart + seg * t;
			arRetPoint.x = projected.x;
			arRetPoint.y = projected.y;
			arRetPoint.z = projected.z;
		}
	}
}
}   // namespace ns_BSNavmeshMath_ProjectPointOntoSegment_NiPoint3_NiPoint3_NiPoint3_float_NiPoint3

// @f4 0x1424c5970
namespace ns_BSNavmeshMath_GetIntersectionOfPlaneAndSegment {
extern const float real_3c23d70a;

__declspec(align(16)) class NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}

    NiPoint3A(__m128 aQuad)
    {
        _mm_store_ps(&x, aQuad);
    }

    NiPoint3A& operator=(const NiPoint3A& arOther)
    {
        _mm_store_ps(&x, arOther.Load());
        return *this;
    }

    __m128 Load() const
    {
        return _mm_load_ps(&x);
    }

    NiPoint3A operator-(const NiPoint3A& arOther) const
    {
        return NiPoint3A(_mm_sub_ps(Load(), arOther.Load()));
    }

    NiPoint3A operator+(const NiPoint3A& arOther) const
    {
        return NiPoint3A(_mm_add_ps(Load(), arOther.Load()));
    }

    NiPoint3A operator*(float afScalar) const
    {
        __m128 s = _mm_set_ss(afScalar);
        return NiPoint3A(_mm_mul_ps(_mm_shuffle_ps(s, s, 0), Load()));
    }

    float Dot(const NiPoint3A& arOther) const
    {
        __m128 m = _mm_mul_ps(Load(), arOther.Load());
        __m128 t = _mm_shuffle_ps(m, m, _MM_SHUFFLE(2, 1, 2, 1));
        m = _mm_add_ss(m, t);
        t = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
        return _mm_cvtss_f32(_mm_add_ss(m, t));
    }

    float pad;
};

class BSNavmeshMath
{
public:
    // src: PC_PDB_2019 0x1424c5970
    static bool GetIntersectionOfPlaneAndSegment(
        const NiPoint3A& arPlaneNormal,
        float afPlaneDistance,
        const NiPoint3A& arSegmentPos0,
        const NiPoint3A& arSegmentPos1,
        NiPoint3A& arOutIntersection);
};

// src: PC_PDB_2019 0x1424c5970
bool BSNavmeshMath::GetIntersectionOfPlaneAndSegment(
    const NiPoint3A& arPlaneNormal,
    float afPlaneDistance,
    const NiPoint3A& arSegmentPos0,
    const NiPoint3A& arSegmentPos1,
    NiPoint3A& arOutIntersection)
{
    NiPoint3A kDelta = arSegmentPos1 - arSegmentPos0;
    float fDot0 = arPlaneNormal.Dot(arSegmentPos0);
    float fDot1 = arPlaneNormal.Dot(arSegmentPos1);

    if ((fDot0 < afPlaneDistance && fDot1 > afPlaneDistance) ||
        (fDot1 < afPlaneDistance && fDot0 > afPlaneDistance))
    {
        float fDenom = kDelta.Dot(arPlaneNormal);
        if (fabsf(fDenom) > real_3c23d70a)
        {
            float fT = (afPlaneDistance - fDot0) / fDenom;
            if (fT >= 0.0f && fT <= 1.0f)
            {
                arOutIntersection = (kDelta * fT) + arSegmentPos0;
                return true;
            }
        }
    }

    return false;
}
}   // namespace ns_BSNavmeshMath_GetIntersectionOfPlaneAndSegment

// @f4 0x1424c70c0
namespace ns_BSNavmeshMath_LineSegment2DIntersection {
bool BSNavmeshMath_LineSegment2DIntersection(float *argument1,float *argument2,float *argument3,float *argument4)
{
  return ((*argument3 - *argument1) * (argument4[1] - argument1[1]) -
         (*argument4 - *argument1) * (argument3[1] - argument1[1])) *
         ((*argument3 - *argument2) * (argument4[1] - argument2[1]) -
         (*argument4 - *argument2) * (argument3[1] - argument2[1])) <= 0.0;
}
}   // namespace ns_BSNavmeshMath_LineSegment2DIntersection

// @f4 0x1424c7390
namespace ns_BSNavmeshMath_LineToLineSegment2DIntersection {
class NiPoint3 {
public:
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3 operator-(const NiPoint3& rhs) const { return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z); }
    NiPoint3 operator+(const NiPoint3& rhs) const { return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }

    float x;
    float y;
    float z;
};

class BSNavmeshMath {
public:
    static bool LineToLineSegment2DIntersection(const NiPoint3& lineStart, const NiPoint3& lineEnd,
                                                const NiPoint3& segmentStart, const NiPoint3& segmentEnd,
                                                NiPoint3* intersection);
};

// src: PC_PDB_2019 0x1424c7390
bool BSNavmeshMath::LineToLineSegment2DIntersection(const NiPoint3& lineStart, const NiPoint3& lineEnd,
                                                    const NiPoint3& segmentStart, const NiPoint3& segmentEnd,
                                                    NiPoint3* intersection)
{
    const NiPoint3 line = lineEnd - lineStart;
    const NiPoint3 segment = segmentEnd - segmentStart;
    const float determinant = line.x * segment.y - line.y * segment.x;
    if (determinant == 0.0f)
        return false;

    const NiPoint3 offset = segmentStart - lineStart;
    const float inverseDeterminant = 1.0f / determinant;
    const float segmentT = (offset.x * line.y - offset.y * line.x) * inverseDeterminant;
    if (segmentT >= 0.0f && segmentT <= 1.0f) {
        const float lineT = (offset.x * segment.y - offset.y * segment.x) * inverseDeterminant;
        if (intersection) {
            const NiPoint3 point = line * lineT + lineStart;
            intersection->z = point.z;
            intersection->x = point.x;
            intersection->y = point.y;
        }
        return true;
    }
    return false;
}
}   // namespace ns_BSNavmeshMath_LineToLineSegment2DIntersection

// @f4 0x1424c75f0
namespace ns_BSNavmeshMath_LineSegmentToLine2DIntersection_NiPoint3_NiPoint3_NiPoint3_NiPoint3_float {
class NiPoint3
{
public:
    float x, y, z;
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator-=(const NiPoint3& p) { x -= p.x; y -= p.y; z -= p.z; return *this; }
    NiPoint3 operator-(const NiPoint3& other) const
    {
        NiPoint3 v(x - other.x, y - other.y, z - other.z);
        return v;
    }
};
class BSNavmeshMath
{
public:
    static bool LineSegmentToLine2DIntersection(const NiPoint3& arSegment1, const NiPoint3& arSegment2,
        const NiPoint3& arLine1, const NiPoint3& arLine2, float& arfReturnParameter);
};

// src: PC_PDB_2019 0x1424c75f0
bool BSNavmeshMath::LineSegmentToLine2DIntersection(const NiPoint3& arSegment1, const NiPoint3& arSegment2,
    const NiPoint3& arLine1, const NiPoint3& arLine2, float& arfReturnParameter)
{
    const NiPoint3 line = arLine2 - arLine1;
    NiPoint3 segment = arSegment2;
    segment -= arSegment1;
    const float denominator = line.x * segment.y - line.y * segment.x;
    if (denominator != 0.0f) {
        const NiPoint3 origin = arSegment1 - arLine1;
        arfReturnParameter = (origin.x * line.y - origin.y * line.x) / denominator;
        if (arfReturnParameter >= 0.0f && arfReturnParameter <= 1.0f)
            return true;
    }
    return false;
}
}   // namespace ns_BSNavmeshMath_LineSegmentToLine2DIntersection_NiPoint3_NiPoint3_NiPoint3_NiPoint3_float

// @f4 0x1424c77c0
namespace ns_BSNavmeshMath_Find2DIntersectionStable {
struct Point{float x,y,z;Point(float a,float b,float c):x(a),y(b),z(c){}Point& operator=(const Point& b){x=b.x;y=b.y;z=b.z;return *this;}Point operator-(const Point& b)const{Point p(x-b.x,y-b.y,z-b.z);return p;}Point operator+(const Point& b)const{Point p(x+b.x,y+b.y,z+b.z);return p;}Point operator*(float t)const{Point p(x*t,y*t,z*t);return p;}};
bool BSNavmeshMath_Find2DIntersectionStable(const Point& a,const Point& b,const Point& start,const Point& end,Point& output){
 float fa1=(a.x-end.x)*(b.y-end.y)-(a.y-end.y)*(b.x-end.x);
 float fa2=(a.x-start.x)*(b.y-start.y)-(a.y-start.y)*(b.x-start.x);
 float fa3=(start.x-a.x)*(end.y-a.y)-(start.y-a.y)*(end.x-a.x);
 float fa4=(start.x-b.x)*(end.y-b.y)-(start.y-b.y)*(end.x-b.x);
 if(fa1*fa2<=0&&fa3*fa4<=0&&fa1!=0&&fa4!=0){float t=fa3/(fa3-fa4);output=(b-a)*t+a;return true;}return false;
}
}   // namespace ns_BSNavmeshMath_Find2DIntersectionStable

// @f4 0x1424c7980
namespace ns_BSNavmeshMath_ClosestPointOnSegmentToLine_NiPoint3_NiPoint3_NiPoint3_NiPoint3_NiPoint3 {
struct NavPoint3 {
    float x, y, z;
    NavPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NavPoint3& operator=(const NavPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }

    NavPoint3(const NavPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NavPoint3 operator-(const NavPoint3& q) const { return NavPoint3(x - q.x, y - q.y, z - q.z); }
    NavPoint3& operator+=(const NavPoint3& q) {
        x += q.x;
        y += q.y;
        z += q.z;
        return *this;
    }
    NavPoint3 operator*(float q) const { return NavPoint3(x * q, y * q, z * q); }
    float lengthSquared() const { return x * x + y * y + z * z; }
};

static inline float signedArea2D(const NavPoint3& origin, const NavPoint3& a, const NavPoint3& b) {
    return (a.x - origin.x) * (b.y - origin.y) - (a.y - origin.y) * (b.x - origin.x);
}

// src: reasoned from the planar signed areas and interpolation along the 3D segment.
void IntersectNavSegmentWithLine2D(const NavPoint3& a, const NavPoint3& b, const NavPoint3& c,
                   const NavPoint3& d, NavPoint3& result) {
    if (a.x == b.x && a.y == b.y && a.z == b.z) {
        result = a;
        return;
    }
    float sideB = signedArea2D(b, c, d);
    float sideA = signedArea2D(a, c, d);
    float fraction = sideA / (sideA - sideB);
    NavPoint3 hit(a);
    hit += (b - a) * fraction;
    if (sideA * sideB > 0.0f) {
        float distanceA = (hit - a).lengthSquared();
        float distanceB = (hit - b).lengthSquared();
        if (!(distanceA >= distanceB))
            result = a;
        else
            result = b;
    } else {
        result = hit;
    }
}
}   // namespace ns_BSNavmeshMath_ClosestPointOnSegmentToLine_NiPoint3_NiPoint3_NiPoint3_NiPoint3_NiPoint3

// @f4 0x1424c7ba0
namespace ns_BSNavmeshMath_ClosestPointBetweenSegments {
struct NavPoint3 {
    float x, y, z;
    NavPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NavPoint3& operator=(const NavPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }

    NavPoint3 operator-(const NavPoint3& rhs) const {
        return NavPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NavPoint3 operator+(const NavPoint3& rhs) const {
        return NavPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    NavPoint3 operator*(float scale) const {
        return NavPoint3(x * scale, y * scale, z * scale);
    }

    float Dot(const NavPoint3& other) const {
        return x * other.x + y * other.y + z * other.z;
    }
};

// src: reasoned from the closest-point equations and clamped segment parameters
void ClosestPointsOnNavSegments(const NavPoint3& a, const NavPoint3& b, const NavPoint3& c,
                             const NavPoint3& d, float& s, NavPoint3& firstPoint, float& t, NavPoint3& secondPoint)
{
    NavPoint3 u = b - a;
    NavPoint3 v = d - c;
    NavPoint3 w = a - c;
    float uu = u.Dot(u);
    float uv = u.Dot(v);
    float vv = v.Dot(v);
    float uw = u.Dot(w);
    float vw = v.Dot(w);
    float determinant = uu * vv - uv * uv;
    if (determinant < 0.001f) {
        s = 0.0f;
        t = uv > vv ? uw / uv : vw / vv;
    } else {
        float inverse = 1.0f / determinant;
        s = (uv * vw - vv * uw) * inverse;
        t = (uu * vw - uv * uw) * inverse;
    }
    if (s > 1.0f) s = 1.0f;
    else if (s < 0.0f) s = 0.0f;
    if (t > 1.0f) t = 1.0f;
    else if (t < 0.0f) t = 0.0f;
    firstPoint = a + u * s;
    secondPoint = c + v * t;
}
}   // namespace ns_BSNavmeshMath_ClosestPointBetweenSegments

// @f4 0x1424c7ee0
namespace ns_BSNavmeshMath_CheckSegmentsOverlap_NiPoint3_NiPoint3_NiPoint3_NiPoint3 {
class BSNavmeshMath
{
public:
    static bool CheckSegmentsOverlap(const NiPoint3& arSegment1Start, const NiPoint3& arSegment1End,
                                     const NiPoint3& arSegment2Start, const NiPoint3& arSegment2End);
};

// src: PC_PDB_2019 0x1424c7ee0
bool BSNavmeshMath::CheckSegmentsOverlap(const NiPoint3& arSegment1Start, const NiPoint3& arSegment1End,
                                         const NiPoint3& arSegment2Start, const NiPoint3& arSegment2End)
{
    const NiPoint3 direction = {arSegment1End.x - arSegment1Start.x, arSegment1End.y - arSegment1Start.y,
                                arSegment1End.z - arSegment1Start.z};
    const NiPoint3 start = {arSegment2Start.x - arSegment1Start.x, arSegment2Start.y - arSegment1Start.y,
                            arSegment2Start.z - arSegment1Start.z};
    const float startProjection = start.x * direction.x + start.y * direction.y + start.z * direction.z;
    const float lengthSquared = direction.x * direction.x + direction.y * direction.y + direction.z * direction.z;

    // Q14: Accumulate the overlap result rather than returning from each comparison.
    bool overlap = false;
    if (startProjection < lengthSquared)
    {
        const NiPoint3 end = {arSegment2End.x - arSegment1Start.x, arSegment2End.y - arSegment1Start.y,
                              arSegment2End.z - arSegment1Start.z};
        overlap = end.x * direction.x + end.y * direction.y + end.z * direction.z > 0.0f;
    }
    return overlap;
}
}   // namespace ns_BSNavmeshMath_CheckSegmentsOverlap_NiPoint3_NiPoint3_NiPoint3_NiPoint3

// @f4 0x1424c81f0
namespace ns_BSNavmeshMath_ComputeNormalAngleToTangentsFromPoint {
// src: PC_PDB_2019 0x1424c81f0 (function name, parameter names)
// src: PDB 1.10.155 (class and struct keys, members, layouts and sizes of NiPoint2, Sphere and AngleSinCos; NiPoint2's
// constructor from two floats and SqrLength with their parameter names; BSNavmeshMath's class key)

// src: PDB 1.10.155 (members, the constructor from two floats, SqrLength; the size, 8): a private stand-in until a
// shared NiPoint2 exists
class NiPoint2
{
public:
    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    float SqrLength() const { return x * x + y * y; }

    float x;
    float y;
};

// src: PDB 1.10.155 (members; the size, 0x10)
struct Sphere
{
    NiPoint3 Center;
    float fRadius;
};

// src: PDB 1.10.155 (members; the size, 8): an angle kept as its cosine and sine
struct AngleSinCos
{
    float fCos;
    float fSin;
};

// src: PDB 1.10.155 (class key, ComputeNormalAngleToTangentsFromPoint)
class BSNavmeshMath
{
public:
    static bool ComputeNormalAngleToTangentsFromPoint(const Sphere& arSphere, const NiPoint3& arPoint, AngleSinCos& arOutRightTangentNormAngle, AngleSinCos& arOutLeftTangentNormAngle);
};

// src: PC_PDB_2019 0x1424c81f0
// The directions of the normals of the two tangents from the point to the sphere's circle in the XY plane: the point's
// direction from the centre turned by the tangent's angle either way (the angle sum and difference, with the tangent's
// cosine and sine scaled by the inverse squared distance); false when the point is inside the circle.
bool BSNavmeshMath::ComputeNormalAngleToTangentsFromPoint(const Sphere& arSphere, const NiPoint3& arPoint, AngleSinCos& arOutRightTangentNormAngle, AngleSinCos& arOutLeftTangentNormAngle)
{
    // Q14: the PDB lists no locals for this function; each local below is ours (rounds without them in the notes)
    NiPoint2 kDelta(arPoint.x - arSphere.Center.x, arPoint.y - arSphere.Center.y);
    float fRadiusSquared = arSphere.fRadius;   // Q14
    fRadiusSquared *= fRadiusSquared;
    float fDistanceSquared = kDelta.SqrLength();   // Q14
    if (fDistanceSquared < fRadiusSquared || fRadiusSquared <= 0.0f)
        return false;
    float fCos = arSphere.fRadius / fDistanceSquared;   // Q14
    float fSin = sqrtf(fDistanceSquared - fRadiusSquared) / fDistanceSquared;   // Q14
    arOutRightTangentNormAngle.fCos = kDelta.x * fCos - kDelta.y * fSin;
    arOutRightTangentNormAngle.fSin = kDelta.y * fCos + kDelta.x * fSin;
    arOutLeftTangentNormAngle.fCos = kDelta.y * fSin + kDelta.x * fCos;
    arOutLeftTangentNormAngle.fSin = kDelta.y * fCos - kDelta.x * fSin;
    return true;
}
}   // namespace ns_BSNavmeshMath_ComputeNormalAngleToTangentsFromPoint

// @f4 0x1424c8440
namespace ns_BSNavmeshMath_ComputeTriangleXYArea {
// src: reasoned name unknown; kept as the placeholder.
// Area of the triangle a, b, c in the xy plane: half the length of the cross product of its edges.

struct Point2
{
    float x, y;
};

struct Vector3
{
    Vector3(float x, float y, float z) : x(x), y(y), z(z) {}

    Vector3 Cross(const Vector3& o) const
    {
        return Vector3(y * o.z - z * o.y, z * o.x - x * o.z, x * o.y - y * o.x);
    }

    float Length() const
    {
        return sqrtf(x * x + y * y + z * z);
    }

    float x, y, z;
};

float BSNavmeshMath_ComputeTriangleXYArea(const Point2* a, const Point2* b, const Point2* c)
{
    Vector3 ab(b->x - a->x, b->y - a->y, 0.0f);
    Vector3 ac(c->x - a->x, c->y - a->y, 0.0f);
    return ab.Cross(ac).Length() * 0.5f;
}
}   // namespace ns_BSNavmeshMath_ComputeTriangleXYArea

// @f4 0x1424c8650
namespace ns_BSNavmeshMath_IsSphereContained {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3 operator-(const NiPoint3& arOther) const {
        NiPoint3 result;
        result.x = x - arOther.x;
        result.y = y - arOther.y;
        result.z = z - arOther.z;
        return result;
    }

    float Length() const {
        return sqrtf(x * x + y * y + z * z);
    }
};

struct BSNavmeshMath {
    static bool IsSphereContained(
        const NiPoint3& arSphereACenter,
        float aSphereARadius,
        const NiPoint3& arSphereBCenter,
        float aSphereBRadius);
};

bool BSNavmeshMath::IsSphereContained(
    const NiPoint3& arSphereACenter,
    float aSphereARadius,
    const NiPoint3& arSphereBCenter,
    float aSphereBRadius)
{
    float fDistance = (arSphereBCenter - arSphereACenter).Length();
    float fMaxRadius = (aSphereARadius > aSphereBRadius) ? aSphereARadius : aSphereBRadius;
    float fMinRadius = (aSphereARadius < aSphereBRadius) ? aSphereARadius : aSphereBRadius;
    return fMaxRadius >= fMinRadius + fDistance;
}

bool BSNavmeshMath_IsSphereContained(
    const NiPoint3& arSphereACenter,
    float aSphereARadius,
    const NiPoint3& arSphereBCenter,
    float aSphereBRadius)
{
    return BSNavmeshMath::IsSphereContained(arSphereACenter, aSphereARadius, arSphereBCenter, aSphereBRadius);
}
}   // namespace ns_BSNavmeshMath_IsSphereContained

// @f4 0x1424c8830
namespace ns_BSNavmeshMath_CircleLineIntersection {
struct PlanePoint {
  float x, y;
  PlanePoint(float xValue, float yValue) : x(xValue), y(yValue) {}
  PlanePoint(const PlanePoint &p) : x(p.x), y(p.y) {}
  PlanePoint &operator=(const PlanePoint &p) {
    x = p.x;
    y = p.y;
    return *this;
  }
  PlanePoint &operator+=(const PlanePoint &p) {
    x += p.x;
    y += p.y;
    return *this;
  }
  PlanePoint operator-(const PlanePoint &p) const {
    return PlanePoint(x - p.x, y - p.y);
  }
  PlanePoint &operator*=(float scale) {
    x *= scale;
    y *= scale;
    return *this;
  }
  PlanePoint operator-() const { return PlanePoint(-x, -y); }
};
struct InputPoint : PlanePoint {
  float z;
};
struct Circle3 {
  InputPoint center;
  float radius;
};
struct Segment3 {
  InputPoint first, second;
};
struct LineCircleHit {
  int type;
  struct Intersection {
    int flags;
    PlanePoint point;
    float fraction;
  };
  Intersection first, second;
};

static inline void swapCoordinates(float &a, float &b) {
  float tmp = b;
  b = a;
  a = tmp;
}

bool BSNavmeshMath_CircleLineIntersection(const Circle3 &circle, const Segment3 &line,
                   LineCircleHit &hit) {
  bool found = false;
  hit.type = 0;
  if (circle.radius >= 0.001f) {
    PlanePoint start = line.first;
    PlanePoint end = line.second;
    PlanePoint offset = -circle.center;
    start += offset;
    end += offset;
    const float scale = 1.0f / circle.radius;
    start *= scale;
    end *= scale;
    PlanePoint delta = end - start;
    bool swapAxes = fabsf(delta.x) < fabsf(delta.y);
    if (swapAxes) {
      swapCoordinates(delta.x, delta.y);
      swapCoordinates(start.x, start.y);
    }
    const float invDx = 1.0f / delta.x;
    const float slope = delta.y * invDx;
    const float intercept = start.y - slope * start.x;
    const float norm = 1.0f + slope * slope;
    const float intercept2 = intercept * intercept;
    const float discriminant = norm - intercept2;
    if (discriminant >= -0.001f) {
      found = true;
      if (discriminant < 0.001f) {
        const float invNorm = 1.0f / norm;
        hit.type = 3;
        PlanePoint point(-(intercept * slope), intercept);
        point *= invNorm;
        hit.first.point = point;
        hit.first.fraction = (hit.first.point.x - start.x) * invDx;
      } else {
        const float invNorm = 1.0f / norm;
        float root = sqrtf(discriminant);
        float xPlus = (root - intercept * slope) * invNorm;
        float xMinus = (-(intercept * slope) - root) * invNorm;
        float yPlus = (root * slope + intercept) * invNorm;
        float yMinus = (intercept - root * slope) * invNorm;
        hit.type = 4;
        if (delta.x < 0.0f) {
          hit.first.point.x = xPlus;
          hit.first.point.y = yPlus;
          hit.second.point.x = xMinus;
          hit.second.point.y = yMinus;
        } else {
          hit.first.point.x = xMinus;
          hit.first.point.y = yMinus;
          hit.second.point.x = xPlus;
          hit.second.point.y = yPlus;
        }
        hit.first.fraction = (xPlus - start.x) * invDx;
        hit.second.fraction = (xMinus - start.x) * invDx;
      }
    }
    if (swapAxes) {
      swapCoordinates(hit.first.point.x, hit.first.point.y);
      swapCoordinates(hit.second.point.x, hit.second.point.y);
    }
  }
  return found;
}
}   // namespace ns_BSNavmeshMath_CircleLineIntersection

// @f4 0x1424c8ce0
namespace ns_BSNavmeshMath_ComputeTangentPoints {
class NiPoint3
{
  public:
    float x, y, z;
    NiPoint3 operator-(const NiPoint3& b) const {NiPoint3 r; r.x=x-b.x; r.y=y-b.y; r.z=z-b.z; return r;}
    float GetSquaredXYLength() const {return x*x+y*y;}
    void ScaleByInverse(float f) {float inv=1.0f/f; x*=inv; y*=inv; z*=inv;}
};
class SineCosine
{
  public:
    float fCos, fSin;
    SineCosine operator-(const SineCosine&) const;
    bool FUN_006a06f0(const SineCosine&) const;
};
class Sphere
{
  public:
    NiPoint3 Center;
    float fRadius;
};
enum ANGLE_DIRECTION
{
    CLOCKWISE,
    COUNTERCLOCKWISE
};
class SphereTangent
{
  public:
    ANGLE_DIRECTION direction;
    SineCosine start, end;
};
class SphereTangents
{
  public:
    int count;
    SphereTangent tangents[2];
};

inline float FUN_004019b0(float x) {return sqrtf(x);}
// @fnv 0x006bb570
int BSNavmeshMath_ComputeTangentPoints(const Sphere& aSphereA, const Sphere& aSphereB, ANGLE_DIRECTION direction,
                                         SphereTangents& aTangents)
{
    int sumSquared = 0;
    NiPoint3 r1 = aSphereB.Center - aSphereA.Center;
    float delta = aSphereA.fRadius;
    float count = aSphereB.fRadius;
    if (aSphereB.fRadius != 0.0)
    {
        count = 1.0f;
        delta = aSphereA.fRadius / aSphereB.fRadius;
        r1.ScaleByInverse(aSphereB.fRadius);
    }
    else if (aSphereA.fRadius != 0.0)
    {
        delta = 1.0f;
        count = aSphereB.fRadius / aSphereA.fRadius;
        r1.ScaleByInverse(aSphereA.fRadius);
    }
    float r2 = r1.GetSquaredXYLength();
    if (r2 == 0.0)
    {
        aTangents.count = 0;
        return 0;
    }
    float difference = delta - count;
    float distance = difference * difference;
    if (r2 >= distance)
    {
        float tangent = 1.0f / r2;
        float inverse = FUN_004019b0(r2 - distance);
        if (direction == 0)
        {
            aTangents.tangents[sumSquared].direction = CLOCKWISE;
            aTangents.tangents[sumSquared].start.fCos = (difference * r1.x + r1.y * inverse) * tangent;
            aTangents.tangents[sumSquared].start.fSin = (difference * r1.y - r1.x * inverse) * tangent;
        }
        else
        {
            aTangents.tangents[sumSquared].direction = COUNTERCLOCKWISE;
            aTangents.tangents[sumSquared].start.fCos = (difference * r1.x - r1.y * inverse) * tangent;
            aTangents.tangents[sumSquared].start.fSin = (difference * r1.y + r1.x * inverse) * tangent;
        }
        aTangents.tangents[sumSquared].end.fCos = aTangents.tangents[sumSquared].start.fCos;
        aTangents.tangents[sumSquared].end.fSin = aTangents.tangents[sumSquared].start.fSin;
        sumSquared++;
    }
    float sum = delta + count;
    float differenceSquared = sum * sum;
    if (r2 >= differenceSquared)
    {
        float inverse2 = 1.0f / r2;
        float tangent2 = FUN_004019b0(r2 - differenceSquared);
        if (direction == 0)
        {
            aTangents.tangents[sumSquared].direction = COUNTERCLOCKWISE;
            aTangents.tangents[sumSquared].start.fCos = (sum * r1.x + r1.y * tangent2) * inverse2;
            aTangents.tangents[sumSquared].start.fSin = (sum * r1.y - r1.x * tangent2) * inverse2;
        }
        else
        {
            aTangents.tangents[sumSquared].direction = CLOCKWISE;
            aTangents.tangents[sumSquared].start.fCos = (sum * r1.x - r1.y * tangent2) * inverse2;
            aTangents.tangents[sumSquared].start.fSin = (sum * r1.y + r1.x * tangent2) * inverse2;
        }
        aTangents.tangents[sumSquared].end.fCos = -aTangents.tangents[sumSquared].start.fCos;
        aTangents.tangents[sumSquared].end.fSin = -aTangents.tangents[sumSquared].start.fSin;
        sumSquared++;
    }
    aTangents.count = sumSquared;
    return sumSquared;
}
}   // namespace ns_BSNavmeshMath_ComputeTangentPoints

// @f4 0x1424c9160
namespace ns_BSNavmeshMath_AngleWithinRange {
extern "C" const float TWOPI_BSNavmeshMath;

bool BSNavmeshMath_AngleWithinRange(float value, float first, float second, bool flag)
{
    const float period = TWOPI_BSNavmeshMath;
    if (period >= 0.0f) {
        if (value > period) {
            value = fmodf(value, period);
        } else if (value < 0.0f) {
            value = fmodf(value, period) + period;
        }
    }

    if (flag) {
        if (first > second)
            return value >= first || value <= second;
        return value >= first && value <= second;
    }
    if (first < second)
        return value <= first || value >= second;
    return value >= second && value <= first;
}
}   // namespace ns_BSNavmeshMath_AngleWithinRange

// @f4 0x1424c93a0
namespace ns_BSNavmeshMath_RaySphereIntersection {
// src: PC_PDB_2019 BSNavmeshMath (static methods from the map)
class BSNavmeshMath
{
public:
    static unsigned int RaySphereIntersection(NiPoint3 const& arRayStart, NiPoint3 const& arRayDelta, NiPoint3 const& arSphereCenter, float afSphereRadius, float& arfRetTOI, float& arfRetTOE);
};

// Solves |start + t * delta - center|^2 = radius^2 in the XY plane; returns the number of hits (0 or 2).
// src: PC_PDB_2019 0x1424c93a0
unsigned int BSNavmeshMath::RaySphereIntersection(NiPoint3 const& arRayStart, NiPoint3 const& arRayDelta, NiPoint3 const& arSphereCenter, float afSphereRadius, float& arfRetTOI, float& arfRetTOE)
{
    arfRetTOI = FLT_MAX;
    arfRetTOE = FLT_MAX;

    float fRadiusSq = afSphereRadius * afSphereRadius;   // src: reasoned
    float fDeltaX = arRayDelta.x;   // src: reasoned
    float fDeltaY = arRayDelta.y;   // src: reasoned
    float fDiffX = arRayStart.x - arSphereCenter.x;   // src: reasoned (start relative to the center)
    float fDiffY = arRayStart.y - arSphereCenter.y;   // src: reasoned
    float fA = fDeltaY * fDeltaY + fDeltaX * fDeltaX;   // src: reasoned (quadratic a). Q14: y term first, the game's operand order
    float fDot = fDiffY * fDeltaY + fDiffX * fDeltaX;   // src: reasoned. Q14: y term first
    float fC = fDiffY * fDiffY + fDiffX * fDiffX - fRadiusSq;   // src: reasoned (quadratic c). Q14: y term first
    float fB = 2.0f * fDot;   // src: reasoned (quadratic b)
    float fDisc = fB * fB - 4.0f * fA * fC;   // src: reasoned (discriminant)

    if (fDisc > 0.0f)
    {
        float fInv = 1.0f / (2.0f * fA);   // src: reasoned. Q14: the reciprocal is written before the root, which keeps 2.0f in one register as the game does
        float fRoot = sqrtf(fDisc);   // src: reasoned
        arfRetTOI = (-fB - fRoot) * fInv;
        arfRetTOE = (fRoot - fB) * fInv;
        return 2;
    }

    return 0;
}
}   // namespace ns_BSNavmeshMath_RaySphereIntersection

// @f4 0x1424c9620
namespace ns_BSNavmeshMath_SnapPointToPlane {
// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3 operator-(const NiPoint3& arPt) const
    {
        NiPoint3 result;
        result.x = x - arPt.x;
        result.y = y - arPt.y;
        result.z = z - arPt.z;
        return result;
    }
};

// src: PC_PDB_2019 (BSNavmeshMath)
class BSNavmeshMath
{
public:
    static bool SnapPointToPlane(const NiPoint3& arPoint, const NiPoint3& arPointOnPlane, const NiPoint3& arPlaneNormal,
                                 float& arfOutPlaneZ);
};

// src: PC_PDB_2019 0x1424c9620
// Finds the height of the plane (through arPointOnPlane with normal arPlaneNormal) under arPoint's x/y. Fails for
// near-vertical planes.
bool BSNavmeshMath::SnapPointToPlane(const NiPoint3& arPoint, const NiPoint3& arPointOnPlane, const NiPoint3& arPlaneNormal,
                                     float& arfOutPlaneZ)
{
    bool bResult = fabsf(arPlaneNormal.z) > 0.001f;
    if (bResult)
        {
        NiPoint3 kDiff = arPoint - arPointOnPlane;
        arfOutPlaneZ = arPointOnPlane.z - (kDiff.x * arPlaneNormal.x + kDiff.y * arPlaneNormal.y) / arPlaneNormal.z;
    }
    return bResult;
}
}   // namespace ns_BSNavmeshMath_SnapPointToPlane

// @f4 0x1424ca030
namespace ns_BSNavmeshMath_DoTrianglesOverlap2D {
struct NiPoint3 {
    float x, y, z;

    float squaredDistanceXY(const NiPoint3& other) const
    {
        const float dx = x - other.x;
        const float dy = y - other.y;
        return dx * dx + dy * dy;
    }
};

extern bool BSNavmeshMath_IsPointInsideTriangle(const NiPoint3&, const NiPoint3&, const NiPoint3&,
                         const NiPoint3&, float& heightDifference, float above, float below);
extern bool BSNavmeshMath_Find2DIntersection_NiPoint3_NiPoint3_NiPoint3_NiPoint3(const NiPoint3&, const NiPoint3&, const NiPoint3&, const NiPoint3&);

bool BSNavmeshMath_DoTrianglesOverlap2D(const NiPoint3& a, const NiPoint3& b, const NiPoint3& c,
                   const NiPoint3& d, const NiPoint3& e, const NiPoint3& f)
{
    // Shared vertices do not count as overlap in the projected triangles.
    const float vertexTolerance = 0.1f;
    const bool ad = a.squaredDistanceXY(d) < vertexTolerance * vertexTolerance;
    const bool bd = b.squaredDistanceXY(d) < vertexTolerance * vertexTolerance;
    const bool cd = c.squaredDistanceXY(d) < vertexTolerance * vertexTolerance;
    const bool ae = a.squaredDistanceXY(e) < vertexTolerance * vertexTolerance;
    const bool be = b.squaredDistanceXY(e) < vertexTolerance * vertexTolerance;
    const bool ce = c.squaredDistanceXY(e) < vertexTolerance * vertexTolerance;
    const bool af = a.squaredDistanceXY(f) < vertexTolerance * vertexTolerance;
    const bool bf = b.squaredDistanceXY(f) < vertexTolerance * vertexTolerance;
    const bool cf = c.squaredDistanceXY(f) < vertexTolerance * vertexTolerance;

    float heightDifference;
    return (!ad && !bd && !cd &&
            BSNavmeshMath_IsPointInsideTriangle(a, b, c, d, heightDifference, FLT_MAX, FLT_MAX)) ||
        (!ae && !be && !ce &&
            BSNavmeshMath_IsPointInsideTriangle(a, b, c, e, heightDifference, FLT_MAX, FLT_MAX)) ||
        (!af && !bf && !cf &&
            BSNavmeshMath_IsPointInsideTriangle(a, b, c, f, heightDifference, FLT_MAX, FLT_MAX)) ||
        (!ad && !ae && !af &&
            BSNavmeshMath_IsPointInsideTriangle(d, e, f, a, heightDifference, FLT_MAX, FLT_MAX)) ||
        (!bd && !be && !bf &&
            BSNavmeshMath_IsPointInsideTriangle(d, e, f, b, heightDifference, FLT_MAX, FLT_MAX)) ||
        (!cd && !ce && !cf &&
            BSNavmeshMath_IsPointInsideTriangle(d, e, f, c, heightDifference, FLT_MAX, FLT_MAX)) ||
        (!ad && !be && !ae && !bd &&
            BSNavmeshMath_Find2DIntersection_NiPoint3_NiPoint3_NiPoint3_NiPoint3(a, b, d, e)) ||
        (!bd && !ce && !be && !cd &&
            BSNavmeshMath_Find2DIntersection_NiPoint3_NiPoint3_NiPoint3_NiPoint3(b, c, d, e)) ||
        (!cd && !ae && !ce && !ad &&
            BSNavmeshMath_Find2DIntersection_NiPoint3_NiPoint3_NiPoint3_NiPoint3(c, a, d, e)) ||
        (!ae && !bf && !af && !be &&
            BSNavmeshMath_Find2DIntersection_NiPoint3_NiPoint3_NiPoint3_NiPoint3(a, b, e, f)) ||
        (!be && !cf && !bf && !ce &&
            BSNavmeshMath_Find2DIntersection_NiPoint3_NiPoint3_NiPoint3_NiPoint3(b, c, e, f)) ||
        (!ce && !af && !cf && !ae &&
            BSNavmeshMath_Find2DIntersection_NiPoint3_NiPoint3_NiPoint3_NiPoint3(c, a, e, f)) ||
        (!af && !bd && !ad && !bf &&
            BSNavmeshMath_Find2DIntersection_NiPoint3_NiPoint3_NiPoint3_NiPoint3(a, b, f, d)) ||
        (!bf && !cd && !bd && !cf &&
            BSNavmeshMath_Find2DIntersection_NiPoint3_NiPoint3_NiPoint3_NiPoint3(b, c, f, d)) ||
        (!cf && !ad && !cd && !af &&
            BSNavmeshMath_Find2DIntersection_NiPoint3_NiPoint3_NiPoint3_NiPoint3(c, a, f, d));
}
}   // namespace ns_BSNavmeshMath_DoTrianglesOverlap2D

// @f4 0x1424ca750
namespace ns_BSNavmeshMath_ComputeIntervalIntersectionLine {
class BSNavmeshMath
{
public:
    static bool ComputeIntervalIntersectionLine(
        const float vertex0[3], const float vertex1[3], const float vertex2[3],
        float projection0, float projection1, float projection2,
        float distance0, float distance1, float distance2, float distance01, float distance02,
        float* interval0, float* interval1, float point0[3], float point1[3]);

    static void Intersect2(
        const float vertex0[3], const float vertex1[3], const float vertex2[3],
        float projection0, float projection1, float projection2,
        float distance0, float distance1, float distance2,
        float* interval0, float* interval1, float point0[3], float point1[3]);
};
// src: shared symbol map, 0x1424ca750

bool BSNavmeshMath::ComputeIntervalIntersectionLine(
    const float vertex0[3], const float vertex1[3], const float vertex2[3],
    float projection0, float projection1, float projection2,
    float distance0, float distance1, float distance2, float distance01, float distance02,
    float* interval0, float* interval1, float point0[3], float point1[3])
{
    if (distance01 > 0.0f) {
        Intersect2(vertex2, vertex0, vertex1, projection2, projection0, projection1,
                   distance2, distance0, distance1, interval0, interval1, point0, point1);
    } else if (distance02 > 0.0f) {
        Intersect2(vertex1, vertex0, vertex2, projection1, projection0, projection2,
                   distance1, distance0, distance2, interval0, interval1, point0, point1);
    } else if (distance1 * distance2 > 0.0f || distance0 != 0.0f) {
        Intersect2(vertex0, vertex1, vertex2, projection0, projection1, projection2,
                   distance0, distance1, distance2, interval0, interval1, point0, point1);
    } else if (distance1 != 0.0f) {
        Intersect2(vertex1, vertex0, vertex2, projection1, projection0, projection2,
                   distance1, distance0, distance2, interval0, interval1, point0, point1);
    } else if (distance2 != 0.0f) {
        Intersect2(vertex2, vertex0, vertex1, projection2, projection0, projection1,
                   distance2, distance0, distance1, interval0, interval1, point0, point1);
    } else {
        // All three vertices are coplanar with the other triangle.
        return true;
    }
    return false;
}
}   // namespace ns_BSNavmeshMath_ComputeIntervalIntersectionLine

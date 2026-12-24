// Functions of bspathfinding/BSNavmeshMath in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include <DirectXMath.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "NiPoint3A.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1424c4370
namespace ns_BSNavmeshMath_OrientedBoundingBox_Contains {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-2 (kylechoidev)

namespace BSNavmeshMath
{
class OrientedBoundingBox
{
public:
	bool Contains(NiPoint3 const& arPoint) const;

	NiTransform Transform;
	NiPoint3 MinLocalPos;
	NiPoint3 MaxLocalPos;
};
}

// Q14: Inlined NiPoint3A with 16-byte alignment and SIMD operators
// (shared NiPoint3A.h lacks align(16) and NiTransform.h declares Invert and operator* out of line).
struct __declspec(align(16)) OBB_AlignedPoint3 : public NiPoint3
{
	OBB_AlignedPoint3() {}
	OBB_AlignedPoint3(const NiPoint3& akPt) { x = akPt.x; y = akPt.y; z = akPt.z; }
	OBB_AlignedPoint3(float afX, float afY, float afZ) { x = afX; y = afY; z = afZ; }
	OBB_AlignedPoint3(const __m128& akVec) { *reinterpret_cast<__m128*>(this) = akVec; }

	OBB_AlignedPoint3 operator+(const OBB_AlignedPoint3& akOther) const
	{
		return OBB_AlignedPoint3(_mm_add_ps(*reinterpret_cast<const __m128*>(this), *reinterpret_cast<const __m128*>(&akOther)));
	}

	OBB_AlignedPoint3 operator*(float afScale) const
	{
		return OBB_AlignedPoint3(_mm_mul_ps(_mm_load_ps(&x), _mm_set_ps1(afScale)));
	}

	unsigned char pad_000c[0x4];
};

static inline void InvertTransform(const NiTransform& akSrc, NiTransform& arDest)
{
	using namespace DirectX;

	XMMATRIX mRotation(
		_mm_load_ps(akSrc.m_Rotate.m_pEntry[0].m_pt),
		_mm_load_ps(akSrc.m_Rotate.m_pEntry[1].m_pt),
		_mm_load_ps(akSrc.m_Rotate.m_pEntry[2].m_pt),
		g_XMIdentityR3.v);
	XMMATRIX mInverseRotation;

	// Q14: DirectX::XMMatrixTranspose expanded with vTranslateScale before vTemp4 and dead r[3] write.
	XMVECTOR vTemp1 = _mm_shuffle_ps(mRotation.r[0], mRotation.r[1], _MM_SHUFFLE(1, 0, 1, 0));
	XMVECTOR vTemp3 = _mm_shuffle_ps(mRotation.r[0], mRotation.r[1], _MM_SHUFFLE(3, 2, 3, 2));
	XMVECTOR vTemp2 = _mm_shuffle_ps(mRotation.r[2], mRotation.r[3], _MM_SHUFFLE(1, 0, 1, 0));
	XMVECTOR vTranslateScale = _mm_load_ps(&akSrc.m_Translate.x);
	XMVECTOR vTemp4 = _mm_shuffle_ps(mRotation.r[2], mRotation.r[3], _MM_SHUFFLE(3, 2, 3, 2));

	mInverseRotation.r[0] = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(2, 0, 2, 0));
	mInverseRotation.r[1] = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(3, 1, 3, 1));
	mInverseRotation.r[2] = _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(2, 0, 2, 0));
	mInverseRotation.r[3] = _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(3, 1, 3, 1));

	XMVECTOR vInvScale = XMVectorReciprocal(XMVectorSplatW(vTranslateScale));
	XMVECTOR vNegTranslate = XMVectorNegate(vTranslateScale);

	_mm_store_ps(arDest.m_Rotate.m_pEntry[0].m_pt, mInverseRotation.r[0]);
	_mm_store_ps(arDest.m_Rotate.m_pEntry[1].m_pt, mInverseRotation.r[1]);
	_mm_store_ps(arDest.m_Rotate.m_pEntry[2].m_pt, mInverseRotation.r[2]);

	XMVECTOR vRotatedTranslate =
		XMVectorSplatX(vNegTranslate) * mInverseRotation.r[0] +
		XMVectorSplatY(vNegTranslate) * mInverseRotation.r[1] +
		XMVectorSplatZ(vNegTranslate) * mInverseRotation.r[2];
	XMVECTOR vInvTranslate = XMVectorMultiply(vRotatedTranslate, vInvScale);

	XMVECTOR vSwapped = _mm_shuffle_ps(vInvTranslate, vInvTranslate, _MM_SHUFFLE(0, 2, 1, 3));
	vSwapped = _mm_move_ss(vSwapped, vInvScale);
	_mm_store_ps(&arDest.m_Translate.x, _mm_shuffle_ps(vSwapped, vSwapped, _MM_SHUFFLE(0, 2, 1, 3)));
}

static inline OBB_AlignedPoint3 TransformPoint(const NiTransform& akXF, const NiPoint3& akPoint)
{
	return OBB_AlignedPoint3(
		akXF.m_Rotate.m_pEntry[0].v.x * akPoint.x +
			akXF.m_Rotate.m_pEntry[1].v.x * akPoint.y +
			akXF.m_Rotate.m_pEntry[2].v.x * akPoint.z,
		akXF.m_Rotate.m_pEntry[0].v.y * akPoint.x +
			akXF.m_Rotate.m_pEntry[1].v.y * akPoint.y +
			akXF.m_Rotate.m_pEntry[2].v.y * akPoint.z,
		akXF.m_Rotate.m_pEntry[0].v.z * akPoint.x +
			akXF.m_Rotate.m_pEntry[1].v.z * akPoint.y +
			akXF.m_Rotate.m_pEntry[2].v.z * akPoint.z) *
		akXF.m_fScale +
		OBB_AlignedPoint3(akXF.m_Translate);
}

// src: PC_PDB_2019 0x1424c4370
bool BSNavmeshMath::OrientedBoundingBox::Contains(NiPoint3 const& arPoint) const
{
	NiTransform inverseXF;
	inverseXF.m_fScale = 1.0f;
	InvertTransform(Transform, inverseXF);

	OBB_AlignedPoint3 localPos = TransformPoint(inverseXF, arPoint);
	return localPos.x >= MinLocalPos.x && !(localPos.x > MaxLocalPos.x) &&
	       localPos.y >= MinLocalPos.y && !(localPos.y > MaxLocalPos.y) &&
	       localPos.z >= MinLocalPos.z && !(localPos.z > MaxLocalPos.z);
}
}   // namespace ns_BSNavmeshMath_OrientedBoundingBox_Contains

// @f4 0x1424c4a60
namespace ns_BSNavmeshMath_SqrDistanceFromLine {
class NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(__m128 v) { _mm_store_ps(&x, v); }

    __m128 Get() const { return _mm_load_ps(&x); }

    NiPoint3A operator-(const NiPoint3A& o) const { return NiPoint3A(_mm_sub_ps(Get(), o.Get())); }
    NiPoint3A operator+(const NiPoint3A& o) const { return NiPoint3A(_mm_add_ps(Get(), o.Get())); }
    NiPoint3A operator*(float s) const { return NiPoint3A(_mm_mul_ps(Get(), _mm_set1_ps(s))); }
    float Dot(const NiPoint3A& o) const
    {
        __m128 m = _mm_mul_ps(Get(), o.Get());
        __m128 t = _mm_shuffle_ps(m, m, 0x99);
        m = _mm_add_ss(m, t);
        t = _mm_shuffle_ps(t, t, 0x55);
        m = _mm_add_ss(m, t);
        return _mm_cvtss_f32(m);
    }
    float SqrLength() const { return Dot(*this); }
};

class BSNavmeshMath
{
public:
    static float SqrDistanceFromLine(const NiPoint3A& arPointC, const NiPoint3A& arLineStartC, const NiPoint3A& arSlopeC);
};

// src: PC_PDB_2019 0x1424c4a60
float BSNavmeshMath::SqrDistanceFromLine(const NiPoint3A& arPointC, const NiPoint3A& arLineStartC, const NiPoint3A& arSlopeC)
{
    float num = (arPointC - arLineStartC).Dot(arSlopeC);
    float den = arSlopeC.Dot(arSlopeC);
    float t = num / den;
    NiPoint3A d = arPointC - (arSlopeC * t + arLineStartC);
    return d.Dot(d);
}
}   // namespace ns_BSNavmeshMath_SqrDistanceFromLine

// @f4 0x1424c4d60
namespace ns_BSNavmeshMath_GetTriangleSmallestAngle {
class BSNavmeshMath
{
public:
    static float GetInnerAngle(const NiPoint3& aVertex, const NiPoint3& aV1, const NiPoint3& aV2);   // degrees
    static float GetTriangleSmallestAngle(const NiPoint3& aV0, const NiPoint3& aV1, const NiPoint3& aV2);
};

// BSNavmeshMath::GetTriangleSmallestAngle: the smallest inner angle of the triangle in degrees (0 for a degenerate
// one). The third angle is only measured when 180 minus the other two says it may be the smallest.
// src: PC_PDB_2019 0x1424c4d60
float BSNavmeshMath::GetTriangleSmallestAngle(const NiPoint3& aV0, const NiPoint3& aV1, const NiPoint3& aV2)
{
    float fAngle0 = GetInnerAngle(aV0, aV1, aV2);
    float fSmallest = fAngle0;
    float fAngle1 = GetInnerAngle(aV1, aV0, aV2);
    float fSum = fAngle0 + fAngle1;
    if (fSum >= 180.0f)
        return 0.0f;

    float fAngle2 = 180.0f - fSum;
    if (!(fAngle1 >= fSmallest))
        fSmallest = fAngle1;
    if (!(fAngle2 >= fSmallest))
        fSmallest = GetInnerAngle(aV2, aV1, aV0);
    return fSmallest;
}
}   // namespace ns_BSNavmeshMath_GetTriangleSmallestAngle

// @f4 0x1424c5010
namespace ns_BSNavmeshMath_IsPointLeft_NiPoint3 {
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
}   // namespace ns_BSNavmeshMath_IsPointLeft_NiPoint3

// @f4 0x1424c50a0
namespace ns_BSNavmeshMath_IsPointLeft_NiPoint2 {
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
}   // namespace ns_BSNavmeshMath_IsPointLeft_NiPoint2

// @f4 0x1424c5470
namespace ns_BSNavmeshMath_ProjectPointOntoSegment_2 {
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
}   // namespace ns_BSNavmeshMath_ProjectPointOntoSegment_2

// @f4 0x1424c57e0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_BSNavmeshMath_ProjectPointOntoLine {
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSNavmeshMath: static helpers only)
class BSNavmeshMath
{
public:
    static void ProjectPointOntoLine(const NiPoint3& aPoint, const NiPoint3& aLineStart, const NiPoint3& aLineEnd, NiPoint3& arRetPoint, bool* apRetInSegment);
};

// Projects aPoint onto the line through aLineStart and aLineEnd. *apRetInSegment (if given) tells whether the
// projection falls strictly between the two points.
// src: PC_PDB_2019 0x1424c57e0
void BSNavmeshMath::ProjectPointOntoLine(const NiPoint3& aPoint, const NiPoint3& aLineStart, const NiPoint3& aLineEnd, NiPoint3& arRetPoint, bool* apRetInSegment)
{
    NiPoint3 kDirection = aLineEnd - aLineStart;
    NiPoint3 kToPoint = aPoint;
    kToPoint -= aLineStart;
    if (apRetInSegment)
        *apRetInSegment = true;

    float fDot = kDirection.x * kToPoint.x + kDirection.y * kToPoint.y + kDirection.z * kToPoint.z;
    if (!(fDot > 0.0f) && apRetInSegment)
        *apRetInSegment = false;

    float fLengthSq = kDirection.x * kDirection.x;
    fLengthSq += kDirection.y * kDirection.y;
    fLengthSq += kDirection.z * kDirection.z;
    if (!(fLengthSq > fDot) && apRetInSegment)
        *apRetInSegment = false;

    // Q14: the result is written member by member through a __restrict pointer, so the three sums are formed
    // before the first store, as in the game
    NiPoint3* __restrict pRetPoint = &arRetPoint;
    kDirection *= fDot / fLengthSq;
    pRetPoint->x = aLineStart.x + kDirection.x;
    pRetPoint->y = aLineStart.y + kDirection.y;
    pRetPoint->z = aLineStart.z + kDirection.z;
}
}   // namespace ns_BSNavmeshMath_ProjectPointOntoLine
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x1424c6ea0
namespace ns_BSNavmeshMath_Find2DIntersection_NiPoint2_2 {
class NiPoint2 {
public:
    float x, y;
};

class BSNavmeshMath {
public:
    static bool Find2DIntersection(
        const NiPoint2& arP0,
        const NiPoint2& arP1,
        const NiPoint2& arQ0,
        const NiPoint2& arQ1);
};

bool BSNavmeshMath::Find2DIntersection(
    const NiPoint2& arP0,
    const NiPoint2& arP1,
    const NiPoint2& arQ0,
    const NiPoint2& arQ1)
{
    float a1 = (arP0.x - arQ1.x) * (arP1.y - arQ1.y) - (arP1.x - arQ1.x) * (arP0.y - arQ1.y);
    float a2 = (arP0.x - arQ0.x) * (arP1.y - arQ0.y) - (arP1.x - arQ0.x) * (arP0.y - arQ0.y);
    if (!(a2 * a1 > 0.0f)) {
        float a3 = (arQ0.x - arP0.x) * (arQ1.y - arP0.y) - (arQ1.x - arP0.x) * (arQ0.y - arP0.y);
        if (!((a3 + a2 - a1) * a3 >= 0.0f)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSNavmeshMath_Find2DIntersection_NiPoint2_2

// @f4 0x1424c6fb0
namespace ns_BSNavmeshMath_Find2DIntersection_NiPoint3A {
// src: reasoned (the unit's zero vector, read from a dynamically set global)
extern const __m128 ZeroVectorSC;

// src: PC_PDB_2019 BSNavmeshMath (static methods from the map)
class BSNavmeshMath {
public:
    static bool Find2DIntersection(const NiPoint3A& arSegmentAStart, const NiPoint3A& arSegmentAEnd, const NiPoint3A& arSegmentBStart, const NiPoint3A& arSegmentBEnd, NiPoint3A& arOutIntersection);
};

// src: reasoned (the 2D cross product a.x*b.y - a.y*b.x, splatted to all lanes)
static inline __m128 Cross2D(__m128 a, __m128 b)
{
    __m128 v = _mm_mul_ps(_mm_shuffle_ps(b, b, 0x11), a);
    v = _mm_sub_ss(v, _mm_shuffle_ps(v, v, 0x55));
    return _mm_shuffle_ps(v, v, 0);
}

// src: reasoned (true when x, y and z of a are all less than or equal to b)
static inline bool LessOrEqual3(__m128 a, __m128 b)
{
    return (_mm_movemask_ps(_mm_cmple_ps(a, b)) & 7) == 7;
}

// src: PC_PDB_2019 0x1424c6fb0
bool BSNavmeshMath::Find2DIntersection(const NiPoint3A& arSegmentAStart, const NiPoint3A& arSegmentAEnd, const NiPoint3A& arSegmentBStart, const NiPoint3A& arSegmentBEnd, NiPoint3A& arOutIntersection)
{
    static const __m128 vEpsilon = { 0.001f, 0.001f, 0.001f, 0.0f };   // src: reasoned (constant in the image)
    static const __m128 vOne = { 1.0f, 1.0f, 1.0f, 0.0f };             // src: reasoned (constant in the image)

    __m128 vAStart = _mm_load_ps(&arSegmentAStart.x);   // src: reasoned
    __m128 vA = _mm_sub_ps(_mm_load_ps(&arSegmentAEnd.x), vAStart);   // src: reasoned
    __m128 vBStart = _mm_load_ps(&arSegmentBStart.x);   // src: reasoned
    NiPoint3A kB;   // src: reasoned (segment B's direction)
    _mm_store_ps(&kB.x, _mm_sub_ps(_mm_load_ps(&arSegmentBEnd.x), vBStart));   // Q14: B's direction kept in a NiPoint3A and read again for each cross product, so its yxyx shuffle is done twice as in the game

    __m128 vDenom = Cross2D(vA, _mm_load_ps(&kB.x));   // src: reasoned
    __m128 vAbs = _mm_max_ps(_mm_sub_ps(_mm_setzero_ps(), vDenom), vDenom);   // src: reasoned
    if ((_mm_movemask_ps(_mm_cmpgt_ps(vAbs, vEpsilon)) & 7) != 7)
        return false;

    __m128 vDiff = _mm_sub_ps(vBStart, vAStart);   // src: reasoned
    __m128 vT = _mm_div_ps(Cross2D(vDiff, _mm_load_ps(&kB.x)), vDenom);   // src: reasoned
    __m128 vS = _mm_div_ps(Cross2D(vDiff, vA), vDenom);   // src: reasoned
    if (LessOrEqual3(ZeroVectorSC, vT) && LessOrEqual3(ZeroVectorSC, vS) && LessOrEqual3(vT, vOne) && LessOrEqual3(vS, vOne)) {
        _mm_store_ps(&arOutIntersection.x, _mm_add_ps(_mm_mul_ps(vT, vA), vAStart));
        return true;
    }
    return false;
}


}   // namespace ns_BSNavmeshMath_Find2DIntersection_NiPoint3A

// @f4 0x1424c7180
namespace ns_BSNavmeshMath_ClosestPointOnSegmentToLine_NiPoint2 {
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
}   // namespace ns_BSNavmeshMath_ClosestPointOnSegmentToLine_NiPoint2

// @f4 0x1424c7fb0
namespace ns_BSNavmeshMath_CheckSegmentsOverlap_float {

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
}   // namespace ns_BSNavmeshMath_CheckSegmentsOverlap_float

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

// @f4 0x1424c86b0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSNavmeshMath_DoCircleAndSegmentIntersect {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class BSNavmeshMath
{
public:
    static bool DoCircleAndSegmentIntersect(const NiPoint3& aCircleCenter, float afCircleRadius, const NiPoint3& aSegmentStart,
                                            const NiPoint3& aSegmentEnd);
};

// src: reasoned name (dot product; the engine's NiPoint3::Dot, which the shared NiPoint3.h does not declare)
inline float Dot(const NiPoint3& a, const NiPoint3& b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// src: PC_PDB_2019 0x1424c86b0
bool BSNavmeshMath::DoCircleAndSegmentIntersect(const NiPoint3& aCircleCenter, float afCircleRadius, const NiPoint3& aSegmentStart,
                                                const NiPoint3& aSegmentEnd)
{
    NiPoint3 kClosest = aSegmentStart;
    NiPoint3 kSegment = aSegmentEnd - aSegmentStart;
    float fT = Dot(aCircleCenter - aSegmentStart, kSegment);
    if (fT > 0.0f)
    {
        float fLengthSq = Dot(kSegment, kSegment);
        if (!(fLengthSq > fT))
            kClosest = aSegmentEnd;
        else
            kClosest = aSegmentStart + kSegment * (fT / fLengthSq);
    }
    NiPoint3 kDiff = aCircleCenter - kClosest;
    return afCircleRadius * afCircleRadius > Dot(kDiff, kDiff);
}
}   // namespace ns_BSNavmeshMath_DoCircleAndSegmentIntersect
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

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

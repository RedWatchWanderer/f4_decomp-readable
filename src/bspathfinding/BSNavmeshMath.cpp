// Functions of bspathfinding/BSNavmeshMath in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include <DirectXMath.h>
#include <float.h>
#include <xmmintrin.h>
#include <math.h>
#include <intrin.h>
#include <cmath>

// @f4 0x1424c4570
namespace ns_BSNavmeshMath_OrientedBoundingBox_Contains2D {
namespace BSNavmeshMath
{
class OrientedBoundingBox
{
public:
	bool Contains2D(NiPoint3 const& arPoint) const;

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

// src: PC_PDB_2019 0x1424c4570
bool BSNavmeshMath::OrientedBoundingBox::Contains2D(NiPoint3 const& arPoint) const
{
	NiTransform inverseXF;
	inverseXF.m_fScale = 1.0f;
	InvertTransform(Transform, inverseXF);

	OBB_AlignedPoint3 localPos = TransformPoint(inverseXF, arPoint);
	return localPos.x >= MinLocalPos.x && localPos.x <= MaxLocalPos.x &&
	       localPos.y >= MinLocalPos.y && localPos.y <= MaxLocalPos.y;
}
}   // namespace ns_BSNavmeshMath_OrientedBoundingBox_Contains2D

// @f4 0x1424c4760
namespace ns_BSNavmeshMath_AxisAlignedBoundingBox_ctor {
struct BoundsPoint {
  float x, y, z;
  BoundsPoint &operator=(const BoundsPoint &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  BoundsPoint() {}
  BoundsPoint(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct __declspec(align(16)) PackedBoxVector {
  union {
    float coordinates[3];
    __m128 packed;
  };

  PackedBoxVector operator*(float scale) const {
    PackedBoxVector result;
    result.packed =
        _mm_mul_ps(_mm_load_ps(packed.m128_f32), _mm_set1_ps(scale));
    return result;
  }

  PackedBoxVector &operator+=(PackedBoxVector rhs) {
    packed = _mm_add_ps(packed, rhs.packed);
    return *this;
  }

  PackedBoxVector operator+(PackedBoxVector rhs) const {
    PackedBoxVector sum = *this;
    sum += rhs;
    return sum;
  }
};

struct TransformedBounds {
  float basis[3][4];
  BoundsPoint translation;
  float scale;
  BoundsPoint lower, upper;
};

struct AxisBounds {
  BoundsPoint lower, upper;
};

// src: reasoned from the extrema of the eight transformed corners
AxisBounds &ComputeWorldBoxBounds(AxisBounds &result,
                                  const TransformedBounds &box) {
  result.lower = BoundsPoint(FLT_MAX, FLT_MAX, FLT_MAX);
  result.upper = BoundsPoint(-FLT_MAX, -FLT_MAX, -FLT_MAX);
  const BoundsPoint corners[8] = {
      BoundsPoint(box.lower.x, box.lower.y, box.lower.z),
      BoundsPoint(box.upper.x, box.lower.y, box.lower.z),
      BoundsPoint(box.lower.x, box.upper.y, box.lower.z),
      BoundsPoint(box.upper.x, box.upper.y, box.lower.z),
      BoundsPoint(box.lower.x, box.lower.y, box.upper.z),
      BoundsPoint(box.upper.x, box.lower.y, box.upper.z),
      BoundsPoint(box.lower.x, box.upper.y, box.upper.z),
      BoundsPoint(box.upper.x, box.upper.y, box.upper.z)};
  for (int i = 0; i < 8; ++i) {
    const BoundsPoint &p = corners[i];
    PackedBoxVector offset;
    offset.coordinates[0] = box.translation.x;
    offset.coordinates[1] = box.translation.y;
    offset.coordinates[2] = box.translation.z;
    PackedBoxVector rotation;
    const float y = p.y;
    const float x = p.x;
    const float z = p.z;
    for (int j = 0; j < 3; ++j)
      rotation.coordinates[j] =
          box.basis[0][j] * x + box.basis[1][j] * y + box.basis[2][j] * z;
    const PackedBoxVector world = offset + rotation * box.scale;
    const __m128 point = world.packed;
    result.lower.x = !(point.m128_f32[0] < result.lower.x) ? result.lower.x
                                                           : point.m128_f32[0];
    result.lower.y = !(point.m128_f32[1] < result.lower.y) ? result.lower.y
                                                           : point.m128_f32[1];
    result.lower.z = !(point.m128_f32[2] < result.lower.z) ? result.lower.z
                                                           : point.m128_f32[2];
    result.upper.x = !(point.m128_f32[0] > result.upper.x) ? result.upper.x
                                                           : point.m128_f32[0];
    result.upper.y = !(point.m128_f32[1] > result.upper.y) ? result.upper.y
                                                           : point.m128_f32[1];
    result.upper.z = !(point.m128_f32[2] > result.upper.z) ? result.upper.z
                                                           : point.m128_f32[2];
  }
  return result;
}
}   // namespace ns_BSNavmeshMath_AxisAlignedBoundingBox_ctor

// @f4 0x1424c49e0
namespace ns_BSNavmeshMath_DistanceFromLine {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};  // src: PC_PDB_2019

class BSNavmeshMath {  // src: PC_PDB_2019 0x1424c49e0
public:
    static float DistanceFromLine(const NiPoint3A& arPointC, const NiPoint3A& arLineStartC,
                                  const NiPoint3A& arLineEndC);
};

namespace {
inline float SumComponents(__m128 products) {  // src: reasoned name for summing three spatial components
    __m128 yz = _mm_shuffle_ps(products, products, _MM_SHUFFLE(2, 1, 2, 1));
    products = _mm_add_ss(products, yz);
    yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));
    products = _mm_add_ss(products, yz);
    return products.m128_f32[0];
}
}

// src: PC_PDB_2019 0x1424c49e0
float BSNavmeshMath::DistanceFromLine(const NiPoint3A& arPointC, const NiPoint3A& arLineStartC,
                                     const NiPoint3A& arLineEndC) {
    const __m128 start = _mm_load_ps(&arLineStartC.x);
    const __m128 point = _mm_load_ps(&arPointC.x);
    __m128 line = _mm_load_ps(&arLineEndC.x);
    line = _mm_sub_ps(line, start);
    __m128 offset = point;
    __m128 lineSquares = line;
    offset = _mm_sub_ps(offset, start);
    lineSquares = _mm_mul_ps(lineSquares, line);
    offset = _mm_mul_ps(offset, line);
    const float projection = SumComponents(offset) / SumComponents(lineSquares);
    const __m128 scaled = _mm_mul_ps(_mm_set1_ps(projection), line);
    const __m128 closest = _mm_add_ps(scaled, start);
    const __m128 displacement = _mm_sub_ps(point, closest);
    const float lengthSquared = SumComponents(_mm_mul_ps(displacement, displacement));
    return sqrtf(lengthSquared);
}
}   // namespace ns_BSNavmeshMath_DistanceFromLine

// @f4 0x1424c4ae0
namespace ns_BSNavmeshMath_DistanceFromSegment {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
  NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
  NiPoint3 operator+(const NiPoint3 &p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
  NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
  float Dot(const NiPoint3 &p) const { return x * p.x + y * p.y + z * p.z; }
  float SqrLength() const { return x * x + y * y + z * z; }
  float Length() const { return sqrtf(x * x + y * y + z * z); }
};

class BSNavmeshMath {
public:
  static float DistanceFromSegment(const NiPoint3 &aPoint, const NiPoint3 &aSegmentStart, const NiPoint3 &aSegmentEnd, bool *apRetInSegment, NiPoint3 *apPointOnSegment);
};

// src: PC_PDB_2019 0x1424c4ae0
float BSNavmeshMath::DistanceFromSegment(const NiPoint3 &aPoint, const NiPoint3 &aSegmentStart, const NiPoint3 &aSegmentEnd, bool *apRetInSegment, NiPoint3 *apPointOnSegment) {
  NiPoint3 segment = aSegmentEnd - aSegmentStart;
  float t = (aPoint.x - aSegmentStart.x) * segment.x + (aPoint.y - aSegmentStart.y) * segment.y + (aPoint.z - aSegmentStart.z) * segment.z;
  if (t <= 0.0f) {
    if (apRetInSegment)
      *apRetInSegment = false;
    if (apPointOnSegment)
      *apPointOnSegment = aSegmentStart;
    return (aPoint - aSegmentStart).Length();
  }
  float lengthSq = segment.SqrLength();
  if (lengthSq <= t) {
    if (apRetInSegment)
      *apRetInSegment = false;
    if (apPointOnSegment)
      *apPointOnSegment = aSegmentEnd;
    return (aPoint - aSegmentEnd).Length();
  }
  t /= lengthSq;
  NiPoint3 onSegment = segment * t + aSegmentStart;
  if (apRetInSegment)
    *apRetInSegment = true;
  if (apPointOnSegment)
    *apPointOnSegment = onSegment;
  return (aPoint - onSegment).Length();
}
}   // namespace ns_BSNavmeshMath_DistanceFromSegment

// @f4 0x1424c4ca0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSNavmeshMath_DistanceFromSegment2D {
#define NIPOINT3_SPECIAL_MEMBERS

class BSNavmeshMath
{
public:
    static float DistanceFromSegment2D(const NiPoint3& arPoint, const NiPoint3& arSegmentStart,
                                       const NiPoint3& arSegmentEnd);
};

// src: PC_PDB_2019 0x1424c4ca0
float BSNavmeshMath::DistanceFromSegment2D(const NiPoint3& arPoint, const NiPoint3& arSegmentStart,
                                           const NiPoint3& arSegmentEnd)
{
    NiPoint3 direction(arSegmentEnd.x - arSegmentStart.x, arSegmentEnd.y - arSegmentStart.y, 0.0f);
    float length = sqrtf(direction.y * direction.y + direction.x * direction.x);
    if (length > 1e-6f) {
        const float invLength = 1.0f / length;
        direction.x *= invLength;
        direction.y *= invLength;
    } else {
        direction.x = 0.0f;
        direction.y = 0.0f;
        length = 0.0f;
    }

    // Q14: Form the relative point in place before projecting it onto the segment.
    NiPoint3 relative(arPoint.x, arPoint.y, 0.0f);
    relative.x -= arSegmentStart.x;
    relative.y -= arSegmentStart.y;
    const float projection = direction.y * relative.y + direction.x * relative.x;
    if (projection <= length)
        length = projection < 0.0f ? 0.0f : projection;

    const float along = length;
    NiPoint3 delta(direction.x * along + arSegmentStart.x - arPoint.x,
                   direction.y * along + arSegmentStart.y - arPoint.y, 0.0f);
    return sqrtf(delta.x * delta.x + delta.y * delta.y);
}
}   // namespace ns_BSNavmeshMath_DistanceFromSegment2D
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1424c4df0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSNavmeshMath_GetInnerAngle {
#define NIPOINT3_SPECIAL_MEMBERS

extern "C" float acosf(float);
extern "C" float sqrtf(float);
extern const float RAD_TO_DEG_BSNavmeshMath; // RAD_TO_DEG

class BSNavmeshMath
{
public:
    static float GetInnerAngle(const NiPoint3& aVCenter, const NiPoint3& aV1, const NiPoint3& aV2);
};

// src: PC_PDB_2019 0x1424c4df0
float BSNavmeshMath::GetInnerAngle(const NiPoint3& aVCenter, const NiPoint3& aV1, const NiPoint3& aV2)
{
    const NiPoint3 first(aV1.x - aVCenter.x, aV1.y - aVCenter.y, aV1.z - aVCenter.z);
    const NiPoint3 second(aV2.x - aVCenter.x, aV2.y - aVCenter.y, aV2.z - aVCenter.z);
    // Q14: The first squared length sums Y before X; the second sums X before Y.
    const float firstLength = sqrtf(first.y * first.y + first.x * first.x + first.z * first.z);
    const float secondLength = sqrtf(second.x * second.x + second.y * second.y + second.z * second.z);
    const float dot = first.x * second.x + first.y * second.y + first.z * second.z;
    float cosine = dot / (firstLength * secondLength);
    if (cosine > 1.0f)
        cosine = 1.0f;
    else if (cosine < -1.0f)
        cosine = -1.0f;
    return acosf(cosine) * RAD_TO_DEG_BSNavmeshMath;
}
}   // namespace ns_BSNavmeshMath_GetInnerAngle
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1424c4ef0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSNavmeshMath_GetFullXYAngle {
// BSNavmeshMath::GetFullXYAngle: the angle in the XY plane from aV1 to aV2 around aVCenter, over the full 0-360 degrees
// (the inner angle, or 360 minus it when aV2 lies on the other side than abLeft asks for).
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern float RAD_TO_DEG_BSNavmeshMath;       // degrees per radian (57.29578), a writable global

// src: PC_PDB_2019 (class key)
class BSNavmeshMath {
public:
    static float GetFullXYAngle(const NiPoint3& aVCenter, const NiPoint3& aV1, const NiPoint3& aV2, bool abLeft);
};

inline float Dot3(const NiPoint3& a, const NiPoint3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float Length3(const NiPoint3& a) { return sqrtf(a.x * a.x + a.y * a.y + a.z * a.z); }

// src: PC_PDB_2019 0x1424c4ef0
float BSNavmeshMath::GetFullXYAngle(const NiPoint3& aVCenter, const NiPoint3& aV1, const NiPoint3& aV2, bool abLeft)
{
    const NiPoint3 kV1(aV1.x - aVCenter.x, aV1.y - aVCenter.y, 0.0f);
    const NiPoint3 kV2(aV2.x - aVCenter.x, aV2.y - aVCenter.y, 0.0f);
    const float fDot = Dot3(kV1, kV2);
    const float fLen = Length3(kV1) * Length3(kV2);
    float fCos = fDot / fLen;
    if (fCos > 1.0f)
        fCos = 1.0f;
    else if (fCos < -1.0f)
        fCos = -1.0f;
    const float fAngle = acosf(fCos) * RAD_TO_DEG_BSNavmeshMath;
    const float fCross = kV1.x * kV2.y - kV1.y * kV2.x;
    if ((fCross != 0.0f && abLeft && fCross < 0.0f) || (!abLeft && fCross > 0.0f))
        return 360.0f - fAngle;
    return fAngle;
}
}   // namespace ns_BSNavmeshMath_GetFullXYAngle
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1424c5240
namespace ns_BSNavmeshMath_Get2DBaryCentricCoord_NiPoint2 {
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

bool BSNavmeshMath_Get2DBaryCentricCoord_NiPoint2(const Point2* a, const Point2* b, const Point2* c, const Point2* d, Object* result)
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
}   // namespace ns_BSNavmeshMath_Get2DBaryCentricCoord_NiPoint2

// @f4 0x1424c55a0
namespace ns_BSNavmeshMath_ProjectPointOntoSegment_float {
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
}   // namespace ns_BSNavmeshMath_ProjectPointOntoSegment_float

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

// @f4 0x1424c6560
namespace ns_BSNavmeshMath_IsPointInsideTriangle_NiPoint3 {
class BSNavmeshMath
{
public:
    static bool IsPointInsideTriangle(NiPoint3 const& aTriVert1Loc, NiPoint3 const& aTriVert2Loc, NiPoint3 const& aTriVert3Loc, NiPoint3 const& aLocation, float& afZDiff, float afMaxZdistAbove, float afMaxZdistBelow);
};

extern float real_3f800000;

// src: PC_PDB_2019 0x1424c6560
bool BSNavmeshMath::IsPointInsideTriangle(NiPoint3 const& aTriVert1Loc, NiPoint3 const& aTriVert2Loc, NiPoint3 const& aTriVert3Loc, NiPoint3 const& aLocation, float& afZDiff, float afMaxZdistAbove, float afMaxZdistBelow)
{
    float y0 = aTriVert1Loc.y;
    float x0 = aTriVert1Loc.x;
    float y2 = aTriVert2Loc.y;
    float x2 = aTriVert2Loc.x;
    float y3 = aTriVert3Loc.y;
    float x3 = aTriVert3Loc.x;

    float area = (x2 - x0) * (y3 - y0) - (x3 - x0) * (y2 - y0);
    if (area == 0.0f)
        return false;

    float x1 = aLocation.x;
    float y1 = aLocation.y;
    float dx2 = x2 - x1;
    float dx3 = x3 - x1;
    float dy2 = y2 - y1;
    float dy3 = y3 - y1;
    float invArea = real_3f800000 / area;

    float w0 = (dy3 * dx2 - dy2 * dx3) * invArea;
    if (!(w0 >= 0.0f))
        return false;

    float dy0 = y0 - y1;
    float dx0 = x0 - x1;
    float w1 = (dy0 * dx3 - dx0 * dy3) * invArea;
    if (!(w1 >= 0.0f))
        return false;

    float w2 = (dx0 * dy2 - dy0 * dx2) * invArea;
    if (!(w2 >= 0.0f))
        return false;

    float z = aLocation.z - (w1 * aTriVert2Loc.z + w0 * aTriVert1Loc.z + w2 * aTriVert3Loc.z);
    if (z > afMaxZdistAbove)
        return false;

    float lower = -afMaxZdistBelow;
    if (!(z >= lower))
        return false;

    afZDiff = z;
    return true;
}
}   // namespace ns_BSNavmeshMath_IsPointInsideTriangle_NiPoint3

// @f4 0x1424c66e0
namespace ns_BSNavmeshMath_IsPointInsideTriangle_NiPoint3A {
class __declspec(align(16)) NiPoint3A {
public:
  float x, y, z, w;
  __m128 Get() const { return _mm_load_ps(&x); }
};

extern const NiPoint3A ZeroVectorSC;

static __forceinline __m128 Cross2D(__m128 aU, __m128 aV) {
  __m128 prod = _mm_mul_ps(_mm_shuffle_ps(aV, aV, 0x11), aU);
  prod = _mm_sub_ss(prod, _mm_shuffle_ps(prod, prod, 0x55));
  return _mm_shuffle_ps(prod, prod, 0);
}

static __forceinline bool Equal2D(__m128 aA, __m128 aB) {
  return (_mm_movemask_ps(_mm_cmpeq_ps(aA, aB)) & 3) == 3;
}

static __forceinline bool LessEqual2D(__m128 aA, __m128 aB) {
  return (_mm_movemask_ps(_mm_cmple_ps(aA, aB)) & 3) == 3;
}

class BSNavmeshMath {
public:
  static bool IsPointInsideTriangle(const NiPoint3A &arTriPos0, const NiPoint3A &arTriPos1,
                                    const NiPoint3A &arTriPos2, const NiPoint3A &arPoint,
                                    float &arOUTZDiff, float aMaxDistAbove, float aMaxDistBelow);
};

// src: PC_PDB_2019 0x1424c66e0
bool BSNavmeshMath::IsPointInsideTriangle(const NiPoint3A &arTriPos0, const NiPoint3A &arTriPos1,
                                          const NiPoint3A &arTriPos2, const NiPoint3A &arPoint,
                                          float &arOUTZDiff, float aMaxDistAbove, float aMaxDistBelow) {
  __m128 zero = ZeroVectorSC.Get();
  __m128 p0 = arTriPos0.Get();
  __m128 p1 = arTriPos1.Get();
  __m128 p2 = arTriPos2.Get();
  __m128 denom = Cross2D(_mm_sub_ps(p1, p0), _mm_sub_ps(p2, p0));
  if (!Equal2D(denom, zero)) {
    __m128 point = arPoint.Get();
    __m128 toP2 = _mm_sub_ps(p2, point);
    __m128 toP1 = _mm_sub_ps(p1, point);
    __m128 w0 = _mm_div_ps(Cross2D(toP1, toP2), denom);
    if (LessEqual2D(zero, w0)) {
      __m128 toP0 = _mm_sub_ps(p0, point);
      __m128 w1 = _mm_div_ps(Cross2D(toP2, toP0), denom);
      if (LessEqual2D(zero, w1)) {
        __m128 w2 = _mm_div_ps(Cross2D(toP0, toP1), denom);
        if (LessEqual2D(zero, w2)) {
          __m128 surface =
              _mm_add_ps(_mm_add_ps(_mm_mul_ps(w2, p2), _mm_mul_ps(w1, p1)), _mm_mul_ps(w0, p0));
          __m128 diff = _mm_sub_ps(arPoint.Get(), surface);
          float zDiff = _mm_cvtss_f32(_mm_shuffle_ps(diff, diff, 0xaa));
          arOUTZDiff = zDiff;
          if (zDiff < -aMaxDistBelow || zDiff > aMaxDistAbove)
            return false;
          return true;
        }
        return false;
      }
      return false;
    }
    return false;
  }
  return false;

}
}   // namespace ns_BSNavmeshMath_IsPointInsideTriangle_NiPoint3A

// @f4 0x1424c6880
namespace ns_BSNavmeshMath_SegmentPlaneIntersection {
class NiPoint3
{
public:
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3 operator-(const NiPoint3& rhs) const
    {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NiPoint3& operator+=(const NiPoint3& rhs)
    {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    float Dot(const NiPoint3& rhs) const
    {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }

    float x;
    float y;
    float z;
};

class BSNavmeshMath
{
public:
    static int SegmentPlaneIntersection(const NiPoint3& start, const NiPoint3& end,
                                        const NiPoint3& planePoint, const NiPoint3& normal,
                                        NiPoint3* intersection);
};

// src: reasoned (intersection of a segment with the plane through planePoint)
int BSNavmeshMath::SegmentPlaneIntersection(const NiPoint3& start, const NiPoint3& end,
                                            const NiPoint3& planePoint, const NiPoint3& normal,
                                            NiPoint3* intersection)
{
    NiPoint3 direction = end - start;
    const NiPoint3 offset = start - planePoint;
    const float denominator = direction.Dot(normal);
    const float numerator = -offset.Dot(normal);
    if (fabsf(denominator) < 1.0e-7f) {
        return numerator == 0.0f ? -1 : 0;
    }

    const float t = numerator / denominator;
    if (t >= 0.0f && t <= 1.0f) {
        direction *= t;
        direction += start;
        *intersection = direction;
        return 1;
    }
    return 0;
}
}   // namespace ns_BSNavmeshMath_SegmentPlaneIntersection

// @f4 0x1424c69e0
namespace ns_BSNavmeshMath_ClosestPointsBetweenLines {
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

// src: reasoned from the closest-point equations for two lines
void ClosestPointsOnNavLines(const NavPoint3& a, const NavPoint3& b, const NavPoint3& c,
                             const NavPoint3& d, NavPoint3& firstPoint, NavPoint3& secondPoint)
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
    float s, t;
    if (determinant < 1.0e-7f) {
        s = 0.0f;
        t = uv > vv ? uw / uv : vw / vv;
    } else {
        float inverse = 1.0f / determinant;
        s = (uv * vw - vv * uw) * inverse;
        t = (uu * vw - uv * uw) * inverse;
    }
    firstPoint = a + u * s;
    secondPoint = c + v * t;
}
}   // namespace ns_BSNavmeshMath_ClosestPointsBetweenLines

// @f4 0x1424c6c40
namespace ns_BSNavmeshMath_Find2DIntersection_NiPoint2 {
struct NavPoint2 {
    float x, y;

    NavPoint2& operator-=(const NavPoint2& other) {
        x -= other.x;
        y -= other.y;
        return *this;
    }

    NavPoint2& operator+=(const NavPoint2& other) {
        x += other.x;
        y += other.y;
        return *this;
    }

    NavPoint2 operator+(const NavPoint2& rhs) const {
        NavPoint2 copy(*this);
        copy += rhs;
        return copy;
    }
    NavPoint2 operator-(const NavPoint2& rhs) const {
        NavPoint2 copy(*this);
        copy -= rhs;
        return copy;
    }
    NavPoint2 operator*(float factor) const {
        NavPoint2 scaled = *this;
        scaled.x *= factor;
        scaled.y *= factor;
        return scaled;
    }
};

static inline float twiceArea(const NavPoint2& a, const NavPoint2& b, const NavPoint2& c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

bool BSNavmeshMath_Find2DIntersection_NiPoint2(const NavPoint2& a, const NavPoint2& b, const NavPoint2& c, const NavPoint2& d,
                   NavPoint2& result) {
    float sideD = twiceArea(d, a, b);
    float sideC = twiceArea(c, a, b);
    if (sideC * sideD < 0.0f || sideC == 0.0f) {
        float sideA = twiceArea(a, c, d);
        float sideB = sideA + sideC - sideD;
        if (fabsf(sideB) < 0.1f)
            sideB = twiceArea(b, c, d);
        if (sideA * sideB <= 0.0f) {
            float fraction = sideA / (sideA - sideB);
            result = a + (b - a) * fraction;
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSNavmeshMath_Find2DIntersection_NiPoint2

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

// @f4 0x1424c74d0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSNavmeshMath_LineSegmentToLine2DIntersection {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 BSNavmeshMath (static methods from the map)
class BSNavmeshMath {
public:
    static bool LineSegmentToLine2DIntersection(const NiPoint3& arSegmentStart, const NiPoint3& arSegmentEnd, const NiPoint3& arLineStart, const NiPoint3& arLineEnd, NiPoint3* apOutIntersection);
};

// src: PC_PDB_2019 0x1424c74d0
bool BSNavmeshMath::LineSegmentToLine2DIntersection(const NiPoint3& arSegmentStart, const NiPoint3& arSegmentEnd, const NiPoint3& arLineStart, const NiPoint3& arLineEnd, NiPoint3* apOutIntersection)
{
    NiPoint3 kStart = arSegmentStart;   // src: reasoned. Q14: the segment start is read once into a local, the game keeps its x and y in registers
    NiPoint3 kSeg = arSegmentEnd - kStart;   // src: reasoned (segment direction)
    NiPoint3 kLine = arLineEnd - arLineStart;   // src: reasoned (line direction)

    float fDenom = kLine.x * kSeg.y - kLine.y * kSeg.x;   // src: reasoned. Q14: operand order of the 2D cross product as the game multiplies it
    if (fDenom == 0.0f)
        return false;

    NiPoint3 kDiff = kStart - arLineStart;   // src: reasoned
    float fT = (kDiff.x * kLine.y - kDiff.y * kLine.x) / fDenom;   // src: reasoned (position along the segment)
    if (fT < 0.0f || fT > 1.0f)
        return false;

    if (apOutIntersection)
        *apOutIntersection = kStart + kSeg * fT;
    return true;
}
}   // namespace ns_BSNavmeshMath_LineSegmentToLine2DIntersection
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1424c75f0
namespace ns_BSNavmeshMath_LineSegmentToLine2DIntersection_float {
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
}   // namespace ns_BSNavmeshMath_LineSegmentToLine2DIntersection_float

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
namespace ns_BSNavmeshMath_ClosestPointOnSegmentToLine_NiPoint3 {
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
}   // namespace ns_BSNavmeshMath_ClosestPointOnSegmentToLine_NiPoint3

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

// @f4 0x1424c80d0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_BSNavmeshMath_ComputeTangentPointsToCircleFromPoint {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424c80d0 (function name, parameter names)
// src: PDB 1.10.155 (NiPoint2's class key, members, layout, size, its constructor from two floats and SqrLength with
// their parameter names; BSNavmeshMath's class key)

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

// src: PDB 1.10.155 (class key, ComputeTangentPointsToCircleFromPoint)
class BSNavmeshMath
{
public:
    static bool ComputeTangentPointsToCircleFromPoint(const NiPoint3& aCircleCenter, float afCircleRadius, const NiPoint3& aPoint, NiPoint3& aRetPoint1, NiPoint3& aRetPoint2);
};

// src: PC_PDB_2019 0x1424c80d0
// The two points where the tangents from the point touch the circle in the XY plane: the centre moved by the radius
// along the point's direction turned by the tangent's angle either way; false when the point is inside the circle.
bool BSNavmeshMath::ComputeTangentPointsToCircleFromPoint(const NiPoint3& aCircleCenter, float afCircleRadius, const NiPoint3& aPoint, NiPoint3& aRetPoint1, NiPoint3& aRetPoint2)
{
    // Q14: the PDB lists no locals for this function; each local below is ours (rounds without them in the notes)
    NiPoint2 kDelta(aPoint.x - aCircleCenter.x, aPoint.y - aCircleCenter.y);
    if (kDelta.SqrLength() >= afCircleRadius * afCircleRadius)
    {
        float fInv = 1.0f / kDelta.SqrLength();   // Q14
        float fRoot = sqrtf(kDelta.SqrLength() - afCircleRadius * afCircleRadius);   // Q14
        aRetPoint1 = aCircleCenter;
        aRetPoint2 = aCircleCenter;
        aRetPoint1.x += (kDelta.x * afCircleRadius - kDelta.y * fRoot) * afCircleRadius * fInv;
        aRetPoint1.y += (kDelta.y * afCircleRadius + kDelta.x * fRoot) * afCircleRadius * fInv;
        aRetPoint2.x += (kDelta.y * fRoot + kDelta.x * afCircleRadius) * afCircleRadius * fInv;
        aRetPoint2.y += (kDelta.y * afCircleRadius - kDelta.x * fRoot) * afCircleRadius * fInv;
        return true;
    }
    return false;
}
}   // namespace ns_BSNavmeshMath_ComputeTangentPointsToCircleFromPoint
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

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

// @f4 0x1424c84e0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSNavmeshMath_ComputeTriangleNormalAndXYArea {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424c84e0 (ComputeTriangleNormalAndXYArea and its parameter names); PDB 1.10.155 (the class key)
class BSNavmeshMath
{
public:
    static void ComputeTriangleNormalAndXYArea(const NiPoint3& aVert1, const NiPoint3& aVert2, const NiPoint3& aVert3,
                                               NiPoint3* apRetNormal, float* apRetArea);
};

// src: PC_PDB_2019 0x1424c84e0
// The triangle's unit normal (zero for a degenerate triangle) and its area projected on the XY plane.
void BSNavmeshMath::ComputeTriangleNormalAndXYArea(const NiPoint3& aVert1, const NiPoint3& aVert2, const NiPoint3& aVert3,
                                                   NiPoint3* apRetNormal, float* apRetArea)
{
    NiPoint3 kEdge1(aVert2.x - aVert1.x, aVert2.y - aVert1.y, aVert2.z - aVert1.z); // Q14: first edge, kept for the bytes (the PDB lists no such local); 359 B with it, 370 B without
    NiPoint3 kEdge2(aVert3.x - aVert1.x, aVert3.y - aVert1.y, aVert3.z - aVert1.z); // Q14: second edge, kept for the bytes (the PDB lists no such local); 359 B with it, 396 B without
    NiPoint3 kNormal = kEdge1.UnitCross(kEdge2); // Q14: cross product, kept for the bytes (the PDB lists no such local); 359 B either way, but without it the scheduled loads and the cross product's register copies move
    *apRetNormal = kNormal;
    kEdge1.z = 0.0f;
    kEdge2.z = 0.0f;
    *apRetArea = kEdge1.Cross(kEdge2).Length() * 0.5f;
}
}   // namespace ns_BSNavmeshMath_ComputeTriangleNormalAndXYArea
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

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

// @f4 0x1424c8f40
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_BSNavmeshMath_CheckArcAgainstCircle {
#define NIPOINT3OPS_SPECIAL_MEMBERS

struct Sphere
{
    NiPoint3 Center;
    float fRadius;
};

// src: PC_PDB_2019 0x142558790 (AngleSinCos fields)
struct AngleSinCos
{
    float fCos;
    float fSin;
};

struct AngleSinCosArc
{
    bool WithinRange(const AngleSinCos& angle) const;
};

class BSNavmeshMath
{
public:
    static bool CheckArcAgainstCircle(const Sphere& aCircle1, const AngleSinCosArc& aArc, const Sphere& aCircle2);
};

// src: PC_PDB_2019 0x1424c8f40
bool BSNavmeshMath::CheckArcAgainstCircle(const Sphere& aCircle1, const AngleSinCosArc& aArc, const Sphere& aCircle2)
{
    float radius1 = aCircle1.fRadius;
    if (radius1 == 0.0f)
        return true;

    float radius2 = aCircle2.fRadius;
    if (radius2 == 0.0f)
        return true;

    const NiPoint3 delta = aCircle2.Center - aCircle1.Center;
    float distanceXYSquared = delta.SqrXYLength();
    float distanceSquared = delta.Dot(delta);
    if (distanceXYSquared == 0.0f)
        return false;

    float sum = radius1 + radius2;
    float sumSquared = sum * sum;
    if (sumSquared < distanceXYSquared)
        return true;
    if (sumSquared < distanceSquared) // Q14: A separate guard keeps the shared return before the intersection math.
        return true;

    float difference = radius1 - radius2;
    float differenceSquared = difference * difference;
    if (differenceSquared > distanceXYSquared)
        return true;
    if (differenceSquared > distanceSquared) // Q14: A separate guard keeps the shared return before the intersection math.
        return true;

    float radiusSquared = radius1 * radius1;
    float inverseDistance = 1.0f / sqrtf(distanceXYSquared);
    float inverseRadius = 1.0f / radius1;
    float along = (radiusSquared - radius2 * radius2 + distanceXYSquared) * 0.5f * inverseDistance;
    float across = sqrtf(radiusSquared - along * along);

    const AngleSinCos angle1 = {
        (delta.x * along + delta.y * across) * inverseRadius * inverseDistance,
        (delta.y * along - delta.x * across) * inverseRadius * inverseDistance
    };
    const AngleSinCos angle2 = {
        (delta.x * along - delta.y * across) * inverseRadius * inverseDistance,
        (delta.y * along + delta.x * across) * inverseRadius * inverseDistance
    };

    if (aArc.WithinRange(angle1))
        return false;
    return !aArc.WithinRange(angle2);
}
}   // namespace ns_BSNavmeshMath_CheckArcAgainstCircle
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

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

// @f4 0x1424c94b0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSNavmeshMath_FindPointOnCircleAtGivenOffsetFromLine {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424c94b0 (FindPointOnCircleAtGivenOffsetFromLine and its parameter names)
// src: PC_PDB_2019 0x1424c93a0 (RaySphereIntersection); PDB 1.10.155 (class key, its parameter names)
class BSNavmeshMath
{
public:
    static unsigned int RaySphereIntersection(const NiPoint3& arRayStart, const NiPoint3& arRayDelta, const NiPoint3& arSphereCenter,
                                              float afSphereRadius, float& arfRetTOI, float& arfRetTOE);
    static bool FindPointOnCircleAtGivenOffsetFromLine(const NiPoint3& arPointOnLine, const NiPoint3& arLineTangent,
                                                       const NiPoint3& arLineOffset, const NiPoint3& arCircleCenter,
                                                       float afCircleRadius, NiPoint3& arOutPointOnCircle);
};

// src: PC_PDB_2019 0x1424c93a0 (function name); PDB 1.10.155 (parameter names)
// Where the ray start + t * delta enters and leaves the circle around the sphere's centre in the XY plane: the two
// roots of the quadratic, FLT_MAX when the ray misses; returns the number of roots found.
unsigned int BSNavmeshMath::RaySphereIntersection(const NiPoint3& arRayStart, const NiPoint3& arRayDelta, const NiPoint3& arSphereCenter,
                                                  float afSphereRadius, float& arfRetTOI, float& arfRetTOE)
{
    arfRetTOI = FLT_MAX;
    arfRetTOE = FLT_MAX;
    float fDeltaX = arRayDelta.x;   // Q14: ours, kept for the bytes (the PDB lists no locals)
    float fDeltaY = arRayDelta.y;   // Q14: ours, kept for the bytes (the PDB lists no locals)
    float fDx = arRayStart.x - arSphereCenter.x;   // Q14: ours, kept for the bytes (the PDB lists no locals)
    float fDy = arRayStart.y - arSphereCenter.y;   // Q14: ours, kept for the bytes (the PDB lists no locals)
    float fA = fDeltaX * fDeltaX + fDeltaY * fDeltaY;   // Q14: ours, kept for the bytes (the PDB lists no locals)
    float fB = (fDx * fDeltaX + fDy * fDeltaY) * 2.0f;   // Q14: ours, kept for the bytes (the PDB lists no locals)
    // Q14: ours, kept for the bytes (the PDB lists no locals)
    float fDiscriminant = fB * fB - 4.0f * fA * (fDx * fDx + fDy * fDy - afSphereRadius * afSphereRadius);
    unsigned int uiRoots = 0;   // Q14: ours, kept for the bytes (the PDB lists no locals)
    if (fDiscriminant > 0.0f)
    {
        float fInv = 1.0f / (2.0f * fA);   // Q14: ours, kept for the bytes (the PDB lists no locals)
        float fRoot = sqrtf(fDiscriminant);   // Q14: ours, kept for the bytes (the PDB lists no locals)
        arfRetTOI = (-fB - fRoot) * fInv;
        arfRetTOE = (fRoot - fB) * fInv;
        uiRoots = 2;
    }
    return uiRoots;
}

// src: PC_PDB_2019 0x1424c94b0
// The point where the line, moved by the offset, first enters the circle (XY plane); false when it misses the circle.
bool BSNavmeshMath::FindPointOnCircleAtGivenOffsetFromLine(const NiPoint3& arPointOnLine, const NiPoint3& arLineTangent,
                                                           const NiPoint3& arLineOffset, const NiPoint3& arCircleCenter,
                                                           float afCircleRadius, NiPoint3& arOutPointOnCircle)
{
    float fEnter;
    float fExit;
    // Q14: ours, kept for the bytes (the PDB lists no locals)
    bool bFound = RaySphereIntersection(arPointOnLine + arLineOffset, arLineTangent, arCircleCenter, afCircleRadius, fEnter, fExit) == 2;
    if (bFound)
        arOutPointOnCircle = arPointOnLine + arLineOffset + arLineTangent * fEnter;
    return bFound;
}
}   // namespace ns_BSNavmeshMath_FindPointOnCircleAtGivenOffsetFromLine
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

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

// @f4 0x1424c9720
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSNavmeshMath_DoNavmeshTrianglesIntersect {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424c9720 (class, member names and parameter names)
class BSNavmeshMath
{
public:
    static bool IsPointInsideTriangle(const NiPoint3& arTriP0, const NiPoint3& arTriP1, const NiPoint3& arTriP2,
        const NiPoint3& arPoint, float& afHeight, float afMaxAbove, float afMaxBelow);
    static bool Find2DIntersection(const NiPoint3& arSegAP0, const NiPoint3& arSegAP1, const NiPoint3& arSegBP0,
        const NiPoint3& arSegBP1);
    static bool DoNavmeshTrianglesIntersect(const NiPoint3& arTriAP0, const NiPoint3& arTriAP1,
        const NiPoint3& arTriAP2, const NiPoint3& arTriBP0, const NiPoint3& arTriBP1, const NiPoint3& arTriBP2,
        float afMinHeight, float afDistanceEpsilon);
};

// Q14: smaller and larger of two values, written as min and max helpers
inline float NavMin(float a, float b) { return a < b ? a : b; }
inline float NavMax(float a, float b) { return a > b ? a : b; }

// Two navmesh triangles intersect when their bounding boxes (raised by afMinHeight) overlap and either a corner of
// one lies inside the other or two of their edges cross in the xy plane. Corners closer than afDistanceEpsilon count
// as shared: tests that involve a shared corner are skipped.
// src: PC_PDB_2019 0x1424c9720
bool BSNavmeshMath::DoNavmeshTrianglesIntersect(const NiPoint3& arTriAP0, const NiPoint3& arTriAP1,
    const NiPoint3& arTriAP2, const NiPoint3& arTriBP0, const NiPoint3& arTriBP1, const NiPoint3& arTriBP2,
    float afMinHeight, float afDistanceEpsilon)
{
    bool bIntersect = false;  // Q14: one result, set before the bounding boxes (decides the register seats)
    NiPoint3 kMinA;
    NiPoint3 kMaxA;
    kMinA.x = NavMin(arTriAP0.x, NavMin(arTriAP1.x, arTriAP2.x));
    kMinA.y = NavMin(arTriAP0.y, NavMin(arTriAP1.y, arTriAP2.y));
    kMinA.z = NavMin(arTriAP0.z, NavMin(arTriAP1.z, arTriAP2.z));
    kMaxA.x = NavMax(arTriAP0.x, NavMax(arTriAP1.x, arTriAP2.x));
    kMaxA.y = NavMax(arTriAP0.y, NavMax(arTriAP1.y, arTriAP2.y));
    kMaxA.z = NavMax(arTriAP0.z, NavMax(arTriAP1.z, arTriAP2.z)) + afMinHeight;

    NiPoint3 kMinB;
    NiPoint3 kMaxB;
    kMinB.x = NavMin(arTriBP0.x, NavMin(arTriBP1.x, arTriBP2.x));
    kMinB.y = NavMin(arTriBP0.y, NavMin(arTriBP1.y, arTriBP2.y));
    kMinB.z = NavMin(arTriBP0.z, NavMin(arTriBP1.z, arTriBP2.z));
    kMaxB.x = NavMax(arTriBP0.x, NavMax(arTriBP1.x, arTriBP2.x));
    kMaxB.y = NavMax(arTriBP0.y, NavMax(arTriBP1.y, arTriBP2.y));
    kMaxB.z = NavMax(arTriBP0.z, NavMax(arTriBP1.z, arTriBP2.z)) + afMinHeight;

    if (!(kMinB.x > kMaxA.x || kMaxB.x < kMinA.x || kMinB.y > kMaxA.y || kMaxB.y < kMinA.y || kMinB.z > kMaxA.z ||
        kMaxB.z < kMinA.z))  // Q14: the tests nest in the overlap branch so both false exits share the epilogue order
    {
        float fEpsilonSqr = afDistanceEpsilon * afDistanceEpsilon;
        // Q14: scoped difference temporaries stored through bShared before the named flags match the original scheduling
        bool bShared[9];
        { NiPoint3 d = arTriAP0 - arTriBP0; bShared[0] = fEpsilonSqr > d.Dot(d); }
        { NiPoint3 d = arTriAP1 - arTriBP0; bShared[1] = fEpsilonSqr > d.Dot(d); }
        { NiPoint3 d = arTriAP2 - arTriBP0; bShared[2] = fEpsilonSqr > d.Dot(d); }
        { NiPoint3 d = arTriAP0 - arTriBP1; bShared[3] = fEpsilonSqr > d.Dot(d); }
        { NiPoint3 d = arTriAP1 - arTriBP1; bShared[4] = fEpsilonSqr > d.Dot(d); }
        { NiPoint3 d = arTriAP2 - arTriBP1; bShared[5] = fEpsilonSqr > d.Dot(d); }
        { NiPoint3 d = arTriAP0 - arTriBP2; bShared[6] = fEpsilonSqr > d.Dot(d); }
        { NiPoint3 d = arTriAP1 - arTriBP2; bShared[7] = fEpsilonSqr > d.Dot(d); }
        { NiPoint3 d = arTriAP2 - arTriBP2; bShared[8] = fEpsilonSqr > d.Dot(d); }
        bool bA0B0 = bShared[0], bA1B0 = bShared[1], bA2B0 = bShared[2];
        bool bA0B1 = bShared[3], bA1B1 = bShared[4], bA2B1 = bShared[5];
        bool bA0B2 = bShared[6], bA1B2 = bShared[7], bA2B2 = bShared[8];

        float fdontCare;
        if ((!bA0B0 && !bA1B0 && !bA2B0 &&
                   IsPointInsideTriangle(arTriAP0, arTriAP1, arTriAP2, arTriBP0, fdontCare, FLT_MAX, FLT_MAX)) ||
            (!bA0B1 && !bA1B1 && !bA2B1 &&
                IsPointInsideTriangle(arTriAP0, arTriAP1, arTriAP2, arTriBP1, fdontCare, FLT_MAX, FLT_MAX)) ||
            (!bA0B2 && !bA1B2 && !bA2B2 &&
                IsPointInsideTriangle(arTriAP0, arTriAP1, arTriAP2, arTriBP2, fdontCare, FLT_MAX, FLT_MAX)) ||
            (!bA0B0 && !bA0B1 && !bA0B2 &&
                IsPointInsideTriangle(arTriBP0, arTriBP1, arTriBP2, arTriAP0, fdontCare, FLT_MAX, FLT_MAX)) ||
            (!bA1B0 && !bA1B1 && !bA1B2 &&
                IsPointInsideTriangle(arTriBP0, arTriBP1, arTriBP2, arTriAP1, fdontCare, FLT_MAX, FLT_MAX)) ||
            (!bA2B0 && !bA2B1 && !bA2B2 &&
                IsPointInsideTriangle(arTriBP0, arTriBP1, arTriBP2, arTriAP2, fdontCare, FLT_MAX, FLT_MAX)) ||
            (!bA0B0 && !bA1B1 && !bA0B1 && !bA1B0 && Find2DIntersection(arTriAP0, arTriAP1, arTriBP0, arTriBP1)) ||
            (!bA1B0 && !bA2B1 && !bA1B1 && !bA2B0 && Find2DIntersection(arTriAP1, arTriAP2, arTriBP0, arTriBP1)) ||
            (!bA2B0 && !bA0B1 && !bA2B1 && !bA0B0 && Find2DIntersection(arTriAP2, arTriAP0, arTriBP0, arTriBP1)) ||
            (!bA0B1 && !bA1B2 && !bA0B2 && !bA1B1 && Find2DIntersection(arTriAP0, arTriAP1, arTriBP1, arTriBP2)) ||
            (!bA1B1 && !bA2B2 && !bA1B2 && !bA2B1 && Find2DIntersection(arTriAP1, arTriAP2, arTriBP1, arTriBP2)) ||
            (!bA2B1 && !bA0B2 && !bA2B2 && !bA0B1 && Find2DIntersection(arTriAP2, arTriAP0, arTriBP1, arTriBP2)) ||
            (!bA0B2 && !bA1B0 && !bA0B0 && !bA1B2 && Find2DIntersection(arTriAP0, arTriAP1, arTriBP2, arTriBP0)) ||
            (!bA1B2 && !bA2B0 && !bA1B0 && !bA2B2 && Find2DIntersection(arTriAP1, arTriAP2, arTriBP2, arTriBP0)) ||
            (!bA2B2 && !bA0B0 && !bA2B0 && !bA0B2 && Find2DIntersection(arTriAP2, arTriAP0, arTriBP2, arTriBP0)))
            bIntersect = true;
    }
    return bIntersect;
}
}   // namespace ns_BSNavmeshMath_DoNavmeshTrianglesIntersect
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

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
extern bool BSNavmeshMath_Find2DIntersection_BSPathfind(const NiPoint3&, const NiPoint3&, const NiPoint3&, const NiPoint3&);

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
            BSNavmeshMath_Find2DIntersection_BSPathfind(a, b, d, e)) ||
        (!bd && !ce && !be && !cd &&
            BSNavmeshMath_Find2DIntersection_BSPathfind(b, c, d, e)) ||
        (!cd && !ae && !ce && !ad &&
            BSNavmeshMath_Find2DIntersection_BSPathfind(c, a, d, e)) ||
        (!ae && !bf && !af && !be &&
            BSNavmeshMath_Find2DIntersection_BSPathfind(a, b, e, f)) ||
        (!be && !cf && !bf && !ce &&
            BSNavmeshMath_Find2DIntersection_BSPathfind(b, c, e, f)) ||
        (!ce && !af && !cf && !ae &&
            BSNavmeshMath_Find2DIntersection_BSPathfind(c, a, e, f)) ||
        (!af && !bd && !ad && !bf &&
            BSNavmeshMath_Find2DIntersection_BSPathfind(a, b, f, d)) ||
        (!bf && !cd && !bd && !cf &&
            BSNavmeshMath_Find2DIntersection_BSPathfind(b, c, f, d)) ||
        (!cf && !ad && !cd && !af &&
            BSNavmeshMath_Find2DIntersection_BSPathfind(c, a, f, d));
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

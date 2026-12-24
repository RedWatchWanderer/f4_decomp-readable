// Functions of bspathfinding/BSNavmeshMath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include <DirectXMath.h>
#include <xmmintrin.h>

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

// Functions of Havok/physics/internal/dynamics/solver/constraintatom/hknpBuildJacobiansFromAtoms in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1419d7a30
namespace ns_hknpBeginConstraints {
// Same code as 0x140043a30 (matched). Original name unknown.

void hknpBeginConstraints()
{
}
}   // namespace ns_hknpBeginConstraints

// @f4 0x1419d7e70
namespace ns_NpJacobianBuilder_setLocalTransformsFromAtom {
struct Vector4 {
	__m128 m_quad;
};

struct Matrix3 {
	Vector4 m_col0;
	Vector4 m_col1;
	Vector4 m_col2;
};

struct Transform {
	Matrix3 m_rotation;
	Vector4 m_translation;
};

static __forceinline void SetRotatedDir(Vector4& arOut, const Matrix3& arM, const Vector4& arB)
{
	const __m128 b1 = _mm_shuffle_ps(arB.m_quad, arB.m_quad, 0x55);
	const __m128 b0 = _mm_shuffle_ps(arB.m_quad, arB.m_quad, 0x00);
	const __m128 b2 = _mm_shuffle_ps(arB.m_quad, arB.m_quad, 0xaa);
	const __m128 r1 = _mm_mul_ps(b1, arM.m_col1.m_quad);
	const __m128 r0 = _mm_mul_ps(b0, arM.m_col0.m_quad);
	const __m128 r2 = _mm_mul_ps(b2, arM.m_col2.m_quad);
	arOut.m_quad = _mm_add_ps(_mm_add_ps(r1, r0), r2);
}

static __forceinline void RotatePoints(const Matrix3& arM, const Vector4* __restrict apIn, int aiNum, Vector4* __restrict apOut)
{
	Matrix3 m = arM;
	for (int i = aiNum - 1; i >= 0; i--)
		SetRotatedDir(apOut[i], m, apIn[i]);
}

static __forceinline void SetMul(Transform& arOut, const Transform& arA, const Transform& arB)
{
	RotatePoints(arA.m_rotation, &arB.m_rotation.m_col0, 4, &arOut.m_rotation.m_col0);
	arOut.m_translation.m_quad = _mm_add_ps(arA.m_translation.m_quad, arOut.m_translation.m_quad);
}

struct ConstraintAtom {
	void* unk00[8];
	const Transform* pTransformA;
	const Transform* pTransformB;
};

class JacobianBuilder {
public:
	void* unk00;
	void* unk08;
	Transform localA;
	Transform localB;

	void NpJacobianBuilder_setLocalTransformsFromAtom(const ConstraintAtom* apAtom, Transform& arOutA, Transform& arOutB);
};

void JacobianBuilder::NpJacobianBuilder_setLocalTransformsFromAtom(const ConstraintAtom* apAtom, Transform& arOutA, Transform& arOutB)
{
	SetMul(arOutA, *apAtom->pTransformA, localA);
	SetMul(arOutB, *apAtom->pTransformB, localB);
}
}   // namespace ns_NpJacobianBuilder_setLocalTransformsFromAtom

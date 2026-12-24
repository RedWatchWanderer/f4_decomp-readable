// Functions of Havok/physics/internal/dynamics/solver/constraintatom/hknpConstraintAtomSolver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417a2920
namespace ns_hknpAtomSolverFunctions_computeAngularInverseMass {
namespace hknpAtomSolverFunctions
{
	// src: PC_PDB_2019 0x1417a2920
	void computeAngularInverseMass(
		const hkVector4f& invIA,
		const hkVector4f& invIB,
		const hkMatrix3f& UA,
		const hkMatrix3f& UB,
		hkMatrix3f& K)
	{
		// Q14: binding the column references in interleaved A/B order fixes
		// MSVC 2012's CSE value-numbering and register coloring to 12 XMM
		// registers (xmm0-xmm11, frame 0x68) instead of spilling into xmm12.
		const hkVector4f& ua0 = UA.getColumn<0>();
		const hkVector4f& ub0 = UB.getColumn<0>();
		const hkVector4f& ua1 = UA.getColumn<1>();
		const hkVector4f& ub1 = UB.getColumn<1>();
		const hkVector4f& ua2 = UA.getColumn<2>();
		const hkVector4f& ub2 = UB.getColumn<2>();

		hkVector4f t00, t01, t02, t11, t12, t22;
		t00.setMul(ua0, ua0);
		t01.setMul(ua0, ua1);
		t02.setMul(ua0, ua2);
		t11.setMul(ua1, ua1);
		t12.setMul(ua1, ua2);
		t22.setMul(ua2, ua2);

		t00.mul(invIA);
		t01.mul(invIA);
		t02.mul(invIA);
		t11.mul(invIA);
		t12.mul(invIA);
		t22.mul(invIA);

		hkVector4f q00, q01, q02, q11, q12, q22;
		q00.setMul(ub0, ub0);
		q01.setMul(ub0, ub1);
		q02.setMul(ub0, ub2);
		q11.setMul(ub1, ub1);
		q12.setMul(ub1, ub2);
		q22.setMul(ub2, ub2);

		t00.addMul(q00, invIB);
		t01.addMul(q01, invIB);
		t02.addMul(q02, invIB);
		t11.addMul(q11, invIB);
		t12.addMul(q12, invIB);
		t22.addMul(q22, invIB);

		// Q14: inline expansion of Havok's HK_TRANSPOSE3f macro (matching the
		// _tmp/_ctmp locals); hkVector4UtilImpl::transpose alters register scheduling.
		{
			const hkQuadFloat32 _tmp = _mm_unpacklo_ps(t00.m_quad, t01.m_quad);
			const hkQuadFloat32 _ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(t00.m_quad, t01.m_quad), t02.m_quad, 0xe4);
			t00.m_quad = _mm_movelh_ps(_tmp, t02.m_quad);
			t01.m_quad = _mm_shuffle_ps(_mm_movehl_ps(t00.m_quad, _tmp), t02.m_quad, 0xd4);
			t02.m_quad = _ctmp;
		}
		{
			const hkQuadFloat32 _tmp = _mm_unpacklo_ps(t11.m_quad, t12.m_quad);
			const hkQuadFloat32 _ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(t11.m_quad, t12.m_quad), t22.m_quad, 0xe4);
			t11.m_quad = _mm_movelh_ps(_tmp, t22.m_quad);
			t12.m_quad = _mm_shuffle_ps(_mm_movehl_ps(t11.m_quad, _tmp), t22.m_quad, 0xd4);
			t22.m_quad = _ctmp;
		}

		hkVector4f dotsA;
		dotsA.setAdd(t00, t01);
		dotsA.add(t02);

		hkVector4f dotsB;
		dotsB.setAdd(t11, t12);
		dotsB.add(t22);

		K.setColumn<0>(dotsA);

		hkVector4f tmpB;
		t00.setBroadcast<1>(dotsA);
		tmpB.setPermutation<hkVectorPermutation::XXYY>(dotsB);
		tmpB.setSelect<hkVector4ComparisonMask::MASK_X>(t00, tmpB);
		K.setColumn<1>(tmpB);

		dotsA.setBroadcast<2>(dotsA);
		dotsB.setSelect<hkVector4ComparisonMask::MASK_X>(dotsA, dotsB);
		K.setColumn<2>(dotsB);
	}
}
}   // namespace ns_hknpAtomSolverFunctions_computeAngularInverseMass

// @f4 0x1417a2e30
namespace ns_hknpConstraintAtomSolver_solveJacobians_Impl_solveJacobians {
extern void hknpConstraintAtomSolver_solveJacobiansImpl(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hknpConstraintAtomSolver_solveJacobians_Impl_solveJacobians(uint64_t argument1,int64_t argument2,uint64_t argument3,int64_t argument4, uint64_t argument5,uint64_t argument6,int *argument7,int *argument8)
{
  hknpConstraintAtomSolver_solveJacobiansImpl((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 0x28)), (uint64_t)(argument3), (uint64_t)(argument4), (uint64_t)(argument4 + 0x30), (uint64_t)((int64_t)*argument7 * 0x20 + *(int64_t *)(argument2 + 0x88)), (uint64_t)(argument5), (uint64_t)((int64_t)*argument8 * 0x20 + *(int64_t *)(argument2 + 0x88)), (uint64_t)(argument6));
  return;
}
}   // namespace ns_hknpConstraintAtomSolver_solveJacobians_Impl_solveJacobians

// @f4 0x1417a2eb0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkSymmetricMatrixUtilImpl_float_solve_4 {
// hkSymmetricMatrixUtilImpl<float>::_solve<4>  // src: PC_PDB_2019 0x1417a2eb0
// Written after the Havok 2014.1.0 SDK headers (Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.h and
// hkSymmetricMatrix3Util.inl).
// Solves mtx * x = b for x with |x| <= vMax per component: the unbounded solution, then four Jacobi iterations that
// clamp it to the interval.
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.h (the member this file defines and
// the ones it calls); a private stand-in until include/ has the class
template <typename FT>
class hkSymmetricMatrixUtilImpl
{
public:
    /// Solves the linear system: mtx * v = b, for v.
    static __forceinline void _solve(const typename hkRealTypes<FT>::SymmetricMatrix3& mtx, typename hkRealTypes<FT>::VectorParameter b, typename hkRealTypes<FT>::Vector& solutionOut);

    /// Sets inverseOut = Inverse(t).
    static __forceinline void _computeInverse(const typename hkRealTypes<FT>::SymmetricMatrix3& origT, typename hkRealTypes<FT>::SymmetricMatrix3& inverseOut);

    /// Computes vOut = t * vIn
    static __forceinline void _multiply(const typename hkRealTypes<FT>::SymmetricMatrix3& t, typename hkRealTypes<FT>::VectorParameter vIn, typename hkRealTypes<FT>::Vector& vOut);

    /// Solves the linear system: mtx * v = b for v, where |v| < vMax per component.
    /// The problem is a LCP and the returned solution is an approximation computed via Jacobi iterations.
    /// The number of iterations is given as a template parameter
    template <int NIter>
    static __forceinline void _solve(const typename hkRealTypes<FT>::SymmetricMatrix3& mtx, typename hkRealTypes<FT>::VectorParameter b, typename hkRealTypes<FT>::VectorParameter vMax, typename hkRealTypes<FT>::Vector& solutionOut);

    /// Returns the element with maximum absolute value in the matrix
    static __forceinline const typename hkRealTypes<FT>::Scalar _getMaxAbsElement(const typename hkRealTypes<FT>::SymmetricMatrix3& t);
};

// src: Havok 2014.1.0 SDK, Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.inl (this and the members below)
template <typename FT>
__forceinline const typename hkRealTypes<FT>::Scalar hkSymmetricMatrixUtilImpl<FT>::_getMaxAbsElement(const typename hkRealTypes<FT>::SymmetricMatrix3& t)
{
    typename hkRealTypes<FT>::Vector d; d.setAbs(t.m_diag);
    typename hkRealTypes<FT>::Vector od; od.setAbs(t.m_offDiag);
    d.setMax(d, od);
    return d.template horizontalMax<3>();
}

template <typename FT>
__forceinline void hkSymmetricMatrixUtilImpl<FT>::_computeInverse(const typename hkRealTypes<FT>::SymmetricMatrix3& origT, typename hkRealTypes<FT>::SymmetricMatrix3& inverseOut)
{
    // We need to scale the elements to reduce precision errors!
    const typename hkRealTypes<FT>::Scalar pivot = _getMaxAbsElement(origT);
    typename hkRealTypes<FT>::Scalar invPivot; invPivot.template setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(pivot);

    typename hkRealTypes<FT>::Vector d_xyz; d_xyz.setMul(invPivot, origT.m_diag);                                   // [m00, m11, m22]
    typename hkRealTypes<FT>::Vector od_xyz; od_xyz.setMul(invPivot, origT.m_offDiag);                              // [m01, m12, m20]
    typename hkRealTypes<FT>::Vector d_yzx; d_yzx.template setPermutation<hkVectorPermutation::YZXW>(d_xyz);       // [m11, m22, m00]
    typename hkRealTypes<FT>::Vector d_zxy; d_zxy.template setPermutation<hkVectorPermutation::ZXYW>(d_xyz);       // [m22, m00, m11]
    typename hkRealTypes<FT>::Vector diag; diag.setMul(d_yzx, d_zxy);                                               // [m11 * m22, m22 * m00, m00 * m11]
    typename hkRealTypes<FT>::Vector det; det.setMul(d_xyz, diag);                                                  // [m00 * m11 * m22, *]

    typename hkRealTypes<FT>::Vector od_yzx; od_yzx.template setPermutation<hkVectorPermutation::YZXW>(od_xyz);    // [m12, m20, m01]
    typename hkRealTypes<FT>::Vector od_zxy; od_zxy.template setPermutation<hkVectorPermutation::ZXYW>(od_xyz);    // [m20, m01, m12]
    typename hkRealTypes<FT>::Vector od_yzx_Sq; od_yzx_Sq.setMul(od_yzx, od_yzx);                                   // [m12 * m12, m20 * m20, m01 * m01]
    diag.sub(od_yzx_Sq);                                                                                            // [m11 * m22 - m12 * m12, m22 * m00 - m20 * m20, m00 * m11 - m01 * m01]

    typename hkRealTypes<FT>::Vector offDiag; offDiag.setMul(od_yzx, od_zxy);                                       // [m12 * m20, m20 * m01, m01 * m12]
    typename hkRealTypes<FT>::Vector offDiagProd; offDiagProd.setMul(od_xyz, offDiag);                              // [m01 * m12 * m20, *]
    offDiagProd.add(offDiagProd);                                                                                   // 2x [m01 * m12 * m20, *]
    det.add(offDiagProd);                                                                                           // [m00 * m11 * m22 + 2 * m01 * m12 * m20, *]
    offDiag.subMul(d_zxy, od_xyz);                                                                                  // [m12 * m20 - m22 * m01, m20 * m01 - m00 * m12, m01 * m12 - m11 * m20]

    // Compute and invert determinant
    const typename hkRealTypes<FT>::Scalar determinant = det.template getComponent<0>() - d_xyz.template dot<3>(od_yzx_Sq);
    // m00 * m11 * m22 + 2 * m01 * m12 * m20 - m00 * m12 * m12 - m11 * m20 * m20 - m22 * m01 * m01
    typename hkRealTypes<FT>::Scalar absDet; absDet.setAbs(determinant);
    typename hkRealTypes<FT>::Scalar invDet; invDet.setReciprocal(determinant);
    invDet.zeroIfFalse(absDet.greater(hkRealTypes<FT>::Scalar::template getConstant<HK_QUADREAL_EPS>()));
    invDet.mul(invPivot);

    // Store inverse tensor
    inverseOut.m_diag.setMul(diag, invDet);
    inverseOut.m_offDiag.setMul(offDiag, invDet);
}

template <typename FT>
__forceinline void hkSymmetricMatrixUtilImpl<FT>::_multiply(const typename hkRealTypes<FT>::SymmetricMatrix3& t, typename hkRealTypes<FT>::VectorParameter vIn, typename hkRealTypes<FT>::Vector& vOut)
{
    typename hkRealTypes<FT>::Vector tmp0; tmp0.setMul(t.m_diag, vIn);       // [m00 * x, m11 * y, m22 * z]
    typename hkRealTypes<FT>::Vector tmp1; tmp1.setMul(t.m_offDiag, vIn);    // [m01 * x, m12 * y, m20 * z]
    typename hkRealTypes<FT>::Vector tmp2;
    tmp2.template setPermutation<hkVectorPermutation::YZXW>(vIn);             // [y, z, x, w]
    tmp1.template setPermutation<hkVectorPermutation::ZXYW>(tmp1);            // [m20 * z, m01 * x, m12 * y]

    tmp0.addMul(t.m_offDiag, tmp2);                                           // [m00 * x + m01 * y, m11 * y + m12 * z, m22 * z + m20 * x]
    vOut.setAdd(tmp0, tmp1);                                                  // [m00 * x + m01 * y + m20 * z, m01 * x + m11 * y + m12 * z, m20 * x + m12 * y + m22 * z]
}

template <typename FT>
__forceinline void hkSymmetricMatrixUtilImpl<FT>::_solve(const typename hkRealTypes<FT>::SymmetricMatrix3& mtx, typename hkRealTypes<FT>::VectorParameter b, typename hkRealTypes<FT>::Vector& solutionOut)
{
    typename hkRealTypes<FT>::SymmetricMatrix3 inv;
    _computeInverse(mtx, inv);
    _multiply(inv, b, solutionOut);
}

template <typename FT>
template <int NIter>
__forceinline void hkSymmetricMatrixUtilImpl<FT>::_solve(const typename hkRealTypes<FT>::SymmetricMatrix3& mtx, typename hkRealTypes<FT>::VectorParameter b, typename hkRealTypes<FT>::VectorParameter vMax, typename hkRealTypes<FT>::Vector& solutionOut)
{
    // Compute the unbounded solution
    typename hkRealTypes<FT>::Vector x; _solve(mtx, b, x);
    typename hkRealTypes<FT>::Vector vMin; vMin.template setNeg<3>(vMax);

    // Applying the limit makes the problem a LCP. Run a few Jacobi iterations
    // to compute an approximate solution that obeys the limits.
    typename hkRealTypes<FT>::Vector invD; invD.template setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(mtx.m_diag);
    for (int iter = NIter - 1; iter >= 0; iter--)
    {
        // Compute new solution
        typename hkRealTypes<FT>::Vector tmp1; tmp1.setMul(mtx.m_offDiag, x);    // [m01 * x, m12 * y, m20 * z]
        typename hkRealTypes<FT>::Vector tmp2;
        tmp2.template setPermutation<hkVectorPermutation::YZXW>(x);               // [y, z, x, w]
        tmp1.template setPermutation<hkVectorPermutation::ZXYW>(tmp1);            // [m20 * z, m01 * x, m12 * y]
        x.setAddMul(tmp1, mtx.m_offDiag, tmp2);                                   // [m01 * y + m20 * z, m01 * x + m12 * z, m20 * x + m12 * y]
        x.setSub(b, x);
        x.mul(invD);

        // Clamp to interval
        x.setMin(x, vMax);
        x.setMax(x, vMin);
    }

    solutionOut = x;
}

template void hkSymmetricMatrixUtilImpl<float>::_solve<4>(const hkSymmetricMatrix3f& mtx, const hkVector4f& b, const hkVector4f& vMax, hkVector4f& solutionOut);
}   // namespace ns_hkSymmetricMatrixUtilImpl_float_solve_4
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417a4220
namespace ns_hknpConstraintSolver_iterateSolveJacobians_hknpConstraintAtomSolver {
typedef uint64_t vfunc_t(...);

uint8_t * hknpConstraintSolver_iterateSolveJacobians_hknpConstraintAtomSolver(vfunc_t *a1,uint8_t *a2,uint8_t *a3, uint8_t *a4,uint8_t *a5,uint8_t *a6, uint8_t *a7,uint8_t *a8,uint8_t *a9)
{
    uint8_t v1;

    v1 = a5[0x20];
    do {
        if (a1 != (vfunc_t *)0x0) {
            (*(vfunc_t *)(a1))(a2,a3,a4,(uint8_t *)a5,a6,a7,a8, a9);
        }
        a5 = *(uint8_t **)(a5 + 0x10);
    } while ((a5 != (uint8_t *)0x0) && (a5[0x20] == v1));
    return a5;
}
}   // namespace ns_hknpConstraintSolver_iterateSolveJacobians_hknpConstraintAtomSolver

// @f4 0x1417a4650
namespace ns_hknpAtomSolverFunctions_solve1dAngular {
struct hkpSolverInfo;
struct hknpAtomSolverStep;

class hkp2AngJacobian
{
public:
	hkVector4f m_angular[2];

	__forceinline const hkSimdFloat32 getAngularDv0() const { return m_angular[1].getComponent<3>(); }
	__forceinline const hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
};

namespace hkpJacobianSchemaInfo
{
	struct Angular1D {};
}

class hkpJacobian1dAngularSchema : public hkpJacobianSchemaInfo::Angular1D
{
public:
	hkp2AngJacobian m_jac;
};

struct hkpSolverElemTemp
{
	union
	{
		hkReal m_impulseApplied;
		hkReal m_usedImpulseFactor;
	};
};

namespace
{
	class hknpVelocityAccumulator
	{
	public:
		hkVector4f m_linearVel;
		hkVector4f m_angularVel;
		hkVector4f m_invMasses;
	};
}

namespace hknpAtomSolverFunctions
{
	template <typename ACCUM, typename INFO, typename STEP>
	void solve1dAngular(const INFO& info, const STEP& temp, const hkpJacobian1dAngularSchema& schema,
		ACCUM* __restrict mA, ACCUM* __restrict mB, hkpSolverElemTemp* __restrict temps);

	// src: PC_PDB_2019 0x1417a4650
	template <typename ACCUM, typename INFO, typename STEP>
	void solve1dAngular(const INFO& info, const STEP& temp, const hkpJacobian1dAngularSchema& schema,
		ACCUM* __restrict mA, ACCUM* __restrict mB, hkpSolverElemTemp* __restrict temps)
	{
		const hkp2AngJacobian& jac = schema.m_jac;

		hkVector4f dv;
		dv.setMul(jac.m_angular[0], mA->m_angularVel);
		dv.addMul(jac.m_angular[1], mB->m_angularVel);

		hkSimdFloat32 impulse = (jac.getAngularDv0() - dv.horizontalAdd<3>()) * jac.getEffMassSr();

		hkVector4f impA; impA.setMul(mA->m_invMasses, impulse);
		hkVector4f impB; impB.setMul(mB->m_invMasses, impulse);
		mA->m_angularVel.addMul(impA, jac.m_angular[0]);
		mB->m_angularVel.addMul(impB, jac.m_angular[1]);

		hkSimdFloat32 applied; applied.load<1>(&temps->m_impulseApplied);
		applied.add(impulse);
		applied.store<1>(&temps->m_impulseApplied);
	}

	template void solve1dAngular<hknpVelocityAccumulator, hkpSolverInfo, hknpAtomSolverStep>(const hkpSolverInfo&, const hknpAtomSolverStep&,
		const hkpJacobian1dAngularSchema&, hknpVelocityAccumulator* __restrict, hknpVelocityAccumulator* __restrict, hkpSolverElemTemp* __restrict);
}
}   // namespace ns_hknpAtomSolverFunctions_solve1dAngular

// @f4 0x1417a4ae0
namespace ns_hknpAtomSolverFunctions_solve1dBilateralWithImpulseLimit {
struct hkpSolverInfo;
struct hknpAtomSolverStep;

struct hkpSolverElemTemp
{
    float m_impulseApplied;
};

namespace
{
    // Field names inferred from the velocity updates.
    struct hknpVelocityAccumulator
    {
        hkVector4f linearVelocity;
        hkVector4f angularVelocity;
        hkVector4f invMasses;
    };
}

class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    template <class Accumulator>
    hkSimdFloat32 getLinearDv0(const Accumulator* mA, const Accumulator* mB) const
    {
        hkVector4f linear, angular;
        linear.setSub(mA->linearVelocity, mB->linearVelocity);
        linear.mul(m_linear0);
        angular.setMul(m_angular[0], mA->angularVelocity);
        angular.addMul(m_angular[1], mB->angularVelocity);
        angular.add(linear);
        return m_linear0.getComponent<3>() - angular.horizontalAdd<3>();
    }

    hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
    hkSimdFloat32 getUserValueSr() const { return m_angular[1].getComponent<3>(); }

    template <class Accumulator>
    void applyImpulse(hkSimdFloat32Parameter impulse, Accumulator* mA, Accumulator* mB) const
    {
        hkVector4f scaleA, scaleB;
        scaleA.setMul(mA->invMasses, impulse);
        scaleB.setMul(mB->invMasses, impulse);
        mA->linearVelocity.addMul(scaleA.getComponent<3>(), m_linear0);
        mB->linearVelocity.subMul(scaleB.getComponent<3>(), m_linear0);
        mB->angularVelocity.addMul(scaleB, m_angular[1]);
        mA->angularVelocity.addMul(scaleA, m_angular[0]);
    }
};

class hkpJacobian1dBilateralSchema
{
public:
    hkp1Lin2AngJacobian m_jac;
};

namespace hknpAtomSolverFunctions
{
    template <class Accumulator, class SolverInfo, class SolverStep>
    void solve1dBilateralWithImpulseLimit(const SolverInfo& info, const SolverStep& temp,
        const hkpJacobian1dBilateralSchema& schema, Accumulator* __restrict mA, Accumulator* __restrict mB,
        hkpSolverElemTemp* __restrict temps);

    // src: PC_PDB_2019 0x1417a4ae0
    template <>
    void solve1dBilateralWithImpulseLimit<hknpVelocityAccumulator, hkpSolverInfo, hknpAtomSolverStep>(const hkpSolverInfo& info, const hknpAtomSolverStep& temp,
        const hkpJacobian1dBilateralSchema& schema, hknpVelocityAccumulator* __restrict mA, hknpVelocityAccumulator* __restrict mB,
        hkpSolverElemTemp* __restrict temps)
    {
        const hkSimdFloat32 vel = schema.m_jac.getLinearDv0(mA, mB);
        hkSimdFloat32 impulse = vel * schema.m_jac.getEffMassSr();
        hkSimdFloat32 applied;
        applied.load<1>(&temps->m_impulseApplied);
        const hkSimdFloat32 limit = schema.m_jac.getUserValueSr();
        const hkSimdFloat32 minImpulse = -limit - applied;
        const hkSimdFloat32 maxImpulse = limit - applied;
        impulse.setMax(minImpulse, impulse);
        impulse.setMin(maxImpulse, impulse);
        schema.m_jac.applyImpulse(impulse, mA, mB);
        applied.add(impulse);
        applied.store<1>(&temps->m_impulseApplied);
    }
}
}   // namespace ns_hknpAtomSolverFunctions_solve1dBilateralWithImpulseLimit

// @f4 0x1417a81d0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkSymmetricMatrixUtilImpl_float_solve {
// Bind the Havok constant tables to the game's data symbols.
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#undef hkSse_floatTwo
#undef g_vectorfConstants

// hkSymmetricMatrixUtilImpl<float>::_solve  // src: PC_PDB_2019 0x1417a81d0
// Solves mtx * x = b by inverting the symmetric matrix and multiplying.
void hkSymmetricMatrixUtilImpl_float_solve(const hkSymmetricMatrix3Impl<float>& mtx, const hkVector4f& b, hkVector4f& solutionOut)
{
	// Largest absolute matrix element; scale by its reciprocal first.
	hkVector4f d;
	d.setAbs(mtx.m_diag);
	hkVector4f od;
	od.setAbs(mtx.m_offDiag);
	d.setMax(d, od);
	hkSimdFloat32 pivot = d.horizontalMax<3>();

	hkSimdFloat32 invPivot;
	invPivot.setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(pivot);

	hkVector4f d_xyz;
	d_xyz.setMul(invPivot, mtx.m_diag);
	hkVector4f od_xyz;
	od_xyz.setMul(invPivot, mtx.m_offDiag);
	hkVector4f d_yzx;
	d_yzx.setPermutation<hkVectorPermutation::YZXW>(d_xyz);
	hkVector4f d_zxy;
	d_zxy.setPermutation<hkVectorPermutation::ZXYW>(d_xyz);
	hkVector4f diag;
	diag.setMul(d_yzx, d_zxy);
	hkVector4f det;
	det.setMul(d_xyz, diag);

	hkVector4f od_yzx;
	od_yzx.setPermutation<hkVectorPermutation::YZXW>(od_xyz);
	hkVector4f od_zxy;
	od_zxy.setPermutation<hkVectorPermutation::ZXYW>(od_xyz);
	hkVector4f od_yzx_Sq;
	od_yzx_Sq.setMul(od_yzx, od_yzx);
	diag.sub(od_yzx_Sq);

	hkVector4f offDiag;
	offDiag.setMul(od_yzx, od_zxy);
	hkVector4f offDiagProd;
	offDiagProd.setMul(od_xyz, offDiag);
	det.m_quad = _mm_add_ps(det.m_quad, _mm_add_ps(offDiagProd.m_quad, offDiagProd.m_quad));
	offDiag.subMul(d_zxy, od_xyz);

	hkSimdFloat32 determinant = det.getComponent<0>() - d_xyz.dot<3>(od_yzx_Sq);
	hkSimdFloat32 absDet;
	absDet.setAbs(determinant);
	hkSimdFloat32 invDet;
	invDet.setReciprocal(determinant);
	invDet.zeroIfFalse(absDet.greater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()));
	invDet.mul(invPivot);

	hkSymmetricMatrix3Impl<float> inv;
	inv.m_diag.setMul(diag, invDet);
	inv.m_offDiag.setMul(offDiag, invDet);

	// inv * b
	hkVector4f tmp0;
	tmp0.setMul(inv.m_diag, b);
	hkVector4f tmp1;
	tmp1.setMul(inv.m_offDiag, b);
	hkVector4f tmp2;
	tmp2.setPermutation<hkVectorPermutation::YZXW>(b);
	tmp1.setPermutation<hkVectorPermutation::ZXYW>(tmp1);
	tmp0.addMul(inv.m_offDiag, tmp2);
	solutionOut.setAdd(tmp0, tmp1);
}
}   // namespace ns_hkSymmetricMatrixUtilImpl_float_solve
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1417a83c0
namespace ns_hkBlockStreamCommandWriter_allocBuffer {
// src: Havok 2014.1.0 SDK, Common/Base/Container/CommandStream/hkCommandStream.h and hkCommandStream.inl,
// Common/Base/Container/BlockStream/hkBlockStream.h and hkBlockStream.inl,
// Common/Base/Container/BlockStream/hkBlockStreamBaseBlock.h and hkBlockStreamBaseBlock.inl,
// Common/Base/Container/BlockStream/hkBlockStreamBaseIterators.h and hkBlockStreamBaseIterators.inl,
// Common/Base/Object/hkBaseObject.h, Common/Base/Object/hkReferencedObject.h, Common/Base/Types/hkBaseDefs.h,
// Common/Base/Types/hkBaseTypes.h

typedef unsigned char hkUchar;
typedef unsigned int hkUint32;
typedef unsigned __int64 hkUlong;
typedef signed __int64 hkLong;

template <typename TYPE>
inline TYPE* hkAddByteOffset(TYPE* base, hkLong offset)
{
    return reinterpret_cast<TYPE*>(reinterpret_cast<hkUlong>(base) + offset);
}

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
private:
    hkUint32 m_memSizeAndRefCount;
};

class hkBlockStreamAllocator;
struct hkCommand;

namespace hkBlockStreamBase
{
    class Stream;

    struct Block
    {
    public:
        enum
        {
            BLOCK_TOTAL_SIZE = 1024 * 4,
            BLOCK_HEADER_SIZE = 32,
            BLOCK_DATA_SIZE = BLOCK_TOTAL_SIZE - BLOCK_HEADER_SIZE,
        };

        void* begin();

    protected:
        hkUint32 m_numElementsAndBytesUsed;

    public:
        int m_blockIndexInStream;
        Block* m_next;
        hkBlockStreamAllocator* m_allocator;
        Stream* m_blockStream;
        hkUchar m_data[BLOCK_DATA_SIZE];
    };

    inline void* Block::begin()
    {
        return m_data;
    }

    class Writer
    {
    public:
        void advance(int numBytes);
        void* reserveBytes(int numBytes);

    protected:
        // src: PC_PDB_2019 0x14175e7b0
        void* allocateAndAccessNewBlock();

    public:
        Stream* m_blockStream;

    protected:
        Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;
    };

    inline void Writer::advance(int numBytes)
    {
        int nextLocation = m_currentByteLocation + numBytes;
        int numElements = m_currentBlockNumElems + 1;

        m_currentByteLocation = nextLocation;
        m_currentBlockNumElems = numElements;
    }

    inline void* Writer::reserveBytes(int numBytes)
    {
        int nextLocation = m_currentByteLocation + numBytes;
        if (nextLocation <= Block::BLOCK_DATA_SIZE)
        {
            return hkAddByteOffset(m_currentBlock->begin(), m_currentByteLocation);
        }
        else
        {
            return allocateAndAccessNewBlock();
        }
    }
}

template <typename T>
class hkBlockStream
{
public:
    class Writer : public hkBlockStreamBase::Writer
    {
    public:
        T* reserve(int numBytes);
    };
};

template <typename T>
inline T* hkBlockStream<T>::Writer::reserve(int numBytes)
{
    return (T*)hkBlockStreamBase::Writer::reserveBytes(numBytes);
}

class hkSecondaryCommandDispatcher : public hkReferencedObject
{
};

class hkBlockStreamCommandWriter : public hkSecondaryCommandDispatcher
{
public:
    // src: PC_PDB_2019 0x1417a83c0
    void* allocBuffer(int size);

public:
    hkBlockStream<hkCommand>::Writer m_writer;
};

// src: PC_PDB_2019 0x1417a83c0 (function name)
void* hkBlockStreamCommandWriter::allocBuffer(int size)
{
    size = (size + 15) & ~15;
    void* data = m_writer.reserve(size);
    m_writer.advance(size);
    return data;
}
}   // namespace ns_hkBlockStreamCommandWriter_allocBuffer

// @f4 0x1417a8460
namespace ns_hknpSimulationThreadContext_beginCommand {
class hkCommand;
struct hkBlockStreamBase {
    struct Block {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint8_t m_data[0xfe0];   // 20
    };
    class Writer {
    public:
        void* reserve(int numBytes) {
            int loc = m_currentByteLocation;
            if (loc + numBytes <= 0xfe0)
                return &m_currentBlock->m_data[loc];
            return allocateAndAccessNewBlock();
        }
        void advance(int numBytes) {
            m_currentByteLocation += numBytes;
            m_numElementsInCurrentBlock++;
        }
    protected:
        void* allocateAndAccessNewBlock();
    public:
        void* m_blockStream;               // 00
        Block* m_currentBlock;             // 08
        int m_currentByteLocation;         // 10
        int m_numElementsInCurrentBlock;   // 14
    };
};
struct hkBlockStreamCommandWriter {
    void* m_vtable;   // 00
    void* m_unk08;    // 08
    hkBlockStreamBase::Writer m_writer;   // 10
};
class hknpSimulationThreadContext {
public:
    hkCommand* beginCommand(int size) const;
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    hkBlockStreamCommandWriter* m_commandWriter;   // 3a0
};

// src: PC_PDB_2019 0x1417a8460
hkCommand* hknpSimulationThreadContext::beginCommand(int size) const {
    hkBlockStreamBase::Writer& w = m_commandWriter->m_writer;
    size = (size + 15) & ~15;
    hkCommand* cmd = static_cast<hkCommand*>(w.reserve(size));
    w.advance(size);
    return cmd;
}
}   // namespace ns_hknpSimulationThreadContext_beginCommand

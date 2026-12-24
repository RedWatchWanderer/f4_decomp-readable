// Functions of Havok/geometry/internal/algorithms/distance/hkcdDistancePointConvex in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418905d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_projectPointOntoTwoPlanes {
// src: PC_PDB_2019 0x1418905d0
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x1418905d0
void projectPointOntoTwoPlanes(
    const hkVector4f& x,
    const hkVector4f& plane1,
    const hkVector4f& plane2,
    hkVector4f& lambdas,
    hkVector4f* __restrict intersectingPointOut)
{
    hkVector4f plane3;
    plane3.setCross(plane1, plane2);

    hkVector4f r0;
    r0.setCross(plane2, plane3);

    hkVector4f r1;
    r1.setCross(plane3, plane1);

    hkSimdFloat32 determinant = plane3.lengthSquared<3>();
    hkSimdFloat32 dinv;
    dinv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(determinant);

    hkMatrix3f mInv;
    mInv.getColumn<0>().setMul(dinv, r0);
    mInv.getColumn<1>().setMul(dinv, r1);
    mInv.getColumn<2>().setMul(dinv, plane3);

    hkMatrix3f mInvT;
    mInvT._setTranspose(mInv);

    hkVector4f rhs;
    rhs.set(
        -plane1.getComponent<3>(),
        -plane2.getComponent<3>(),
        x.dot<3>(plane3),
        hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    hkVector4f result;
    result._setRotatedDir(mInv, rhs);

    hkVector4f diff;
    diff.setSub(x, result);

    lambdas._setRotatedDir(mInvT, diff);
    *intersectingPointOut = result;
}
}   // namespace ns_projectPointOntoTwoPlanes
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

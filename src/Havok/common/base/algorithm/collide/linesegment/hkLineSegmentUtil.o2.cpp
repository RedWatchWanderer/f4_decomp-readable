// Functions of Havok/common/base/algorithm/collide/linesegment/hkLineSegmentUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <intrin.h>
#include <string.h>

// @f4 0x141891320
namespace ns_hkLineSegmentUtil_closestPointInfLineInfLine {
class hkLineSegmentUtil
{
public:
    struct ClosestPointInfLineInfLineResult
    {
        hkPadSpu<float> m_distanceSquared;
        hkPadSpu<float> m_fractionA;
        hkPadSpu<float> m_fractionB;
        hkVector4f m_closestPointA;
        hkVector4f m_closestPointB;
    };

    static hkResult closestPointInfLineInfLine(const hkVector4f& A, const hkVector4f& dA,
        const hkVector4f& B, const hkVector4f& dB, ClosestPointInfLineInfLineResult& result);
};

// src: PC_PDB_2019 0x141891320
hkResult hkLineSegmentUtil::closestPointInfLineInfLine(const hkVector4f& A, const hkVector4f& dA,
    const hkVector4f& B, const hkVector4f& dB, ClosestPointInfLineInfLineResult& result)
{
    hkVector4f offset;
    offset.setSub(B, A);
    const hkSimdFloat32 ab = dA.dot<3>(dB);
    const hkSimdFloat32 alongB = dB.dot<3>(offset);
    const hkSimdFloat32 alongA = dA.dot<3>(offset);
    const hkSimdFloat32 aa = dA.lengthSquared<3>();
    const hkSimdFloat32 bb = dB.lengthSquared<3>();
    const hkSimdFloat32 crossSquared = ab * ab;
    const hkSimdFloat32 determinant = aa * bb - crossSquared;
    hkSimdFloat32 absProduct, absDeterminant;
    absProduct.setAbs(aa * bb);
    absDeterminant.setAbs(determinant);
    const hkSimdFloat32 tolerance = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() *
        hkSimdFloat32::getConstant<HK_QUADREAL_8>();
    hkResult status;
    hkSimdFloat32 fractionA;
    if (absDeterminant.isGreater(tolerance * (crossSquared + absProduct)))
    {
        status = HK_SUCCESS;
        fractionA.setDiv(alongA * bb - alongB * ab, determinant);
    }
    else
    {
        fractionA.setZero();
        status = HK_FAILURE;
    }
    const hkSimdFloat32 fractionB = (ab * fractionA - alongB) / bb;
    hkVector4f pointA, pointB;
    pointA.setAddMul(A, dA, fractionA);
    pointB.setAddMul(B, dB, fractionB);
    hkVector4f separation;
    separation.setSub(pointA, pointB);
    result.m_closestPointA = pointA;
    result.m_closestPointB = pointB;
    const hkSimdFloat32 distance = separation.lengthSquared<3>();
    distance.store<1>(&result.m_distanceSquared.ref());
    fractionA.store<1>(&result.m_fractionA.ref());
    fractionB.store<1>(&result.m_fractionB.ref());
    return status;
}
}   // namespace ns_hkLineSegmentUtil_closestPointInfLineInfLine

// @f4 0x141891520
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkLineSegmentUtil_intersectionInfLinePlane {
// hkLineSegmentUtil::intersectionInfLinePlane  // src: PC_PDB_2019 0x141891520
// Written after the Havok 2014.1.0 SDK (Common/Base/Algorithm/Collide/LineSegment/hkLineSegmentUtil.h).
// Intersects the infinite line A + t * dA with a plane: the fraction t and the point on the plane; fails (with t = 0)
// when the line is parallel to the plane.
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Collide/LineSegment/hkLineSegmentUtil.h (the members this file
// uses); a private stand-in until include/ has the class
class hkLineSegmentUtil
{
	public:
		struct IntersectionInfLinePlaneResult
		{
			hkPadSpu<hkReal> m_fractionA;
			hkVector4 m_pointOnPlane;
		};

		static hkResult __cdecl intersectionInfLinePlane( const hkVector4& A, const hkVector4& dA, const hkVector4& planeEquation, IntersectionInfLinePlaneResult& result );
};

// src: Havok 2014.1.0 SDK, hkBase.lib (hkLineSegmentUtil.obj): the .cpp is not shipped; the body follows its debug
// build (statement order, calls and variable names)
hkResult __cdecl hkLineSegmentUtil::intersectionInfLinePlane( const hkVector4& A, const hkVector4& dA, const hkVector4& planeEquation, IntersectionInfLinePlaneResult& result )
{
	const hkSimdReal denom = dA.dot<3>( planeEquation );
	hkSimdReal denomAbs; denomAbs.setAbs( denom );

	hkResult returnVal;

	hkVector4Comparison denomBad = denomAbs.less( hkSimdReal::getConstant<HK_QUADREAL_EPS>() );
	hkSimdReal t;
	t = -planeEquation.dot4xyz1( A ) * denom.reciprocal();
	t.zeroIfTrue( denomBad );

	returnVal = denomBad.anyIsSet() ? HK_FAILURE : HK_SUCCESS;

	result.m_pointOnPlane.setAddMul( A, dA, t );
	t.store<1>( (hkReal*)&result.m_fractionA );

	return returnVal;
}
}   // namespace ns_hkLineSegmentUtil_intersectionInfLinePlane
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

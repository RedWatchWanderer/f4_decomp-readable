// Functions of Havok/geometry/collide/algorithms/triangle/hkcdTriangleUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416a2f20
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTriangleUtil_calcBarycentricCoordinatesDeprecated {
// src: Havok 2013.2.0 Geometry/Collide/Algorithms/Triangle/hkcdTriangleUtil.cpp:162 + PC_PDB_2019 0x1416a2f20
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

// src: Havok 2013.2.0 Geometry/Collide/Algorithms/Triangle/hkcdTriangleUtil.h
namespace hkcdTriangleUtil
{
	void calcBarycentricCoordinatesDeprecated(hkVector4Parameter pos, hkVector4Parameter t0, hkVector4Parameter t1, hkVector4Parameter t2, hkVector4& result);
}

// Previous version for computing barycentric coordinates, now deprecated.
void hkcdTriangleUtil::calcBarycentricCoordinatesDeprecated(hkVector4Parameter pos, hkVector4Parameter t0, hkVector4Parameter t1, hkVector4Parameter t2, hkVector4& result)
{
	hkVector4 R, Q;
	Q.setSub(t0, t1);
	R.setSub(t2, t1);

	const hkReal QQ = Q.lengthSquared<3>().getReal();
	const hkReal RR = R.lengthSquared<3>().getReal();
	const hkReal QR = R.dot<3>(Q).getReal();

	const hkReal QQRR = QQ * RR;
	const hkReal QRQR = QR * QR;
	const hkReal Det = (QQRR - QRQR);

	if ( Det > 0.0f )
	{
		const hkReal invDet = 1.0f / Det;

		hkVector4 relPos; relPos.setSub( t1, pos );
		hkReal sq = relPos.dot<3>(Q).getReal();
		hkReal sr = relPos.dot<3>(R).getReal();

		hkReal q = (sr * QR - RR * sq);
		hkReal r = (sq * QR - QQ * sr);

		result(0) = invDet * q;
		result(1) = invDet * (Det - q - r);
		result(2) = invDet * r;
		return;
	}

	hkVector4 S;
	S.setSub( t0, t2 );
	const hkReal SS = S.lengthSquared<3>().getReal();

	if ( QQ >= RR )
	{
		if ( SS >= QQ )
		{
			result(1) = 0.0f;
			if ( SS > 0.0f )
			{
				hkVector4 relPos; relPos.setSub( pos, t2 );
				hkReal p = relPos.dot<3>(S).getReal();
				result(0) = p / SS;
				result(2) = 1.0f - result(0);
				return;
			}
			result(0) = 0.0f;
			result(2) = 0.0f;
			return;
		}
		else
		{
			hkVector4 relPos; relPos.setSub( pos, t1 );
			hkReal p = relPos.dot<3>(Q).getReal();
			result(0) = p / QQ;
			result(1) = 1.0f - result(0);
			result(2) = 0.0f;
			return;
		}
	}
	else
	{
		if ( SS >= RR )
		{
			hkVector4 relPos; relPos.setSub( pos, t2 );
			hkReal p = relPos.dot<3>(S).getReal();
			result(0) = p / SS;
			result(1) = 0.0f;
			result(2) = 1.0f - result(0);
			return;
		}
		else
		{
			hkVector4 relPos; relPos.setSub( pos, t1 );
			hkReal p = relPos.dot<3>(R).getReal();
			result(0) = 0.0f;
			result(2) = p / RR;
			result(1) = 1.0f - result(2);
			return;
		}
	}
}
}   // namespace ns_hkcdTriangleUtil_calcBarycentricCoordinatesDeprecated
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416a3450
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTriangleUtil_checkForFlatConvexQuad {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2013.2 source, Geometry/Collide/Algorithms/Triangle/hkcdTriangleUtil.h
namespace hkcdTriangleUtil
{
	void calcUnitNormal(hkVector4Parameter vA, hkVector4Parameter vB, hkVector4Parameter vC, hkVector4& normal);
	hkBool32 checkForFlatConvexQuad(hkVector4Parameter a, hkVector4Parameter b, hkVector4Parameter c, hkVector4Parameter d, hkReal tolerance);
}

// src: Havok 2013.2 source, Geometry/Collide/Algorithms/Triangle/hkcdTriangleUtil.inl
inline void hkcdTriangleUtil::calcUnitNormal(hkVector4Parameter vA, hkVector4Parameter vB, hkVector4Parameter vC, hkVector4& normal)
{
	hkVector4 vAB;	vAB.setSub(vB, vA);
	hkVector4 vAC;	vAC.setSub(vC, vA);
	hkVector4 vN;	vN.setCross(vAB, vAC);

	vN.normalize<3>();
	normal = vN;
}

// src: Havok 2013.2 source, Geometry/Collide/Algorithms/Triangle/hkcdTriangleUtil.cpp:395
// src: PC_PDB_2019 0x1416a3450
hkBool32 hkcdTriangleUtil::checkForFlatConvexQuad(hkVector4Parameter a, hkVector4Parameter b, hkVector4Parameter c, hkVector4Parameter d, hkReal tolerance)
{
	hkVector4 normal; hkcdTriangleUtil::calcUnitNormal(a, b, c, normal);

	hkVector4 p30; p30.setSub(a, d);
	hkSimdReal outOfPlane; outOfPlane.setAbs(p30.dot<3>(normal));
	hkSimdReal eps; eps.setFromFloat(tolerance);

	if (outOfPlane > eps)
	{
		return false;
	}

	// check for convex
	hkVector4 p01; p01.setSub(b, a);
	hkVector4 p12; p12.setSub(c, b);
	hkVector4 en01; en01.setCross(normal, p01);
	hkVector4 en12; en12.setCross(normal, p12);
	en01.normalize<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
	en12.normalize<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();

	hkVector4 p32; p32.setSub(c, d);
	hkSimdReal d013 = en01.dot<3>(p30);
	hkSimdReal d123 = en12.dot<3>(p32);
	hkSimdReal md; md.setMax(d013, d123);
	return md.isLess(eps);
}
}   // namespace ns_hkcdTriangleUtil_checkForFlatConvexQuad
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

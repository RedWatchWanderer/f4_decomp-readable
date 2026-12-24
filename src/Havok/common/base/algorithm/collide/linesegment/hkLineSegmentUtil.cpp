// Functions of Havok/common/base/algorithm/collide/linesegment/hkLineSegmentUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141890830
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkLineSegmentUtil_closestLineSegLineSeg {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1.0 (Common/Base/Algorithm/Collide/LineSegment/hkLineSegmentUtil.h:15-46)
class hkLineSegmentUtil
{
public:
	enum
	{
		CLSLS_POINTA_START = 1,
		CLSLS_POINTA_END   = 2,
		CLSLS_POINTB_START = 4,
		CLSLS_POINTB_END   = 8
	};

	struct ClosestLineSegLineSegResult
	{
		hkVector4 m_closestPointA;
		hkVector4 m_closestAminusClosestB;
		hkPadSpu<hkReal> m_distanceSquared;
		hkSimdReal m_t;
		hkSimdReal m_u;
	};

	static int __cdecl closestLineSegLineSeg(hkVector4Parameter A, hkVector4Parameter dA, hkVector4Parameter B, hkVector4Parameter dB, ClosestLineSegLineSegResult& result);
};

int __cdecl hkLineSegmentUtil::closestLineSegLineSeg(hkVector4Parameter A, hkVector4Parameter dA, hkVector4Parameter B, hkVector4Parameter dB, ClosestLineSegLineSegResult& result)
{
	hkVector4 segDelta; segDelta.setSub(B, A);

	const hkSimdReal dotAB = dA.dot<3>(dB);
	const hkSimdReal dotADelta = dA.dot<3>(segDelta);
	const hkSimdReal dotBDelta = dB.dot<3>(segDelta);

	const hkSimdReal lenSqA = dA.lengthSquared<3>();
	const hkSimdReal lenSqB = dB.lengthSquared<3>();

	hkSimdReal paramA, paramB;
	int flags;

	hkSimdReal det; det.setAbs(lenSqA * lenSqB - dotAB * dotAB);

	{
		paramA = dotADelta * lenSqB - dotBDelta * dotAB;

		if (paramA * det >= det * det)
		{
			paramA = hkSimdReal::getConstant<HK_QUADREAL_1>();
			flags = CLSLS_POINTA_START;
		}
		else if (paramA.isLessEqualZero())
		{
			paramA.setZero();
			flags = CLSLS_POINTA_END;
		}
		else
		{
			const hkSimdReal tol = (lenSqA * lenSqB + dotAB * dotAB) * (hkSimdReal::getConstant<HK_QUADREAL_EPS>() * hkSimdReal::getConstant<HK_QUADREAL_8>());
			if (det > tol)
			{
				paramA.div(det);
				flags = 0;
			}
			else
			{
				paramA = hkSimdReal::getConstant<HK_QUADREAL_1>();
				flags = CLSLS_POINTA_START;
			}
		}
	}

	{
		paramB = paramA * dotAB - dotBDelta;

		if (paramB >= lenSqB)
		{
			paramB = hkSimdReal::getConstant<HK_QUADREAL_1>();
			flags = CLSLS_POINTB_START;
		}
		else if (paramB.isLessEqualZero())
		{
			paramB.setZero();
			flags = CLSLS_POINTB_END;
		}
		else
		{
			paramB.div(lenSqB);
			goto finish;
		}
	}

	{
		paramA = paramB * dotAB + dotADelta;
		if (paramA.isLessEqualZero())
		{
			paramA.setZero();
			flags |= CLSLS_POINTA_END;
		}
		else if (paramA >= lenSqA)
		{
			paramA = hkSimdReal::getConstant<HK_QUADREAL_1>();
			flags |= CLSLS_POINTA_START;
		}
		else
		{
			paramA.div(lenSqA);
		}
	}

finish:
	result.m_t = paramA;
	result.m_u = paramB;

	hkVector4 ptA; ptA.setAddMul(A, dA, paramA);
	hkVector4 ptB; ptB.setAddMul(B, dB, paramB);

	hkVector4 sep; sep.setSub(ptA, ptB);
	result.m_closestAminusClosestB = sep;
	result.m_closestPointA = ptA;
	const hkSimdReal distSq = sep.lengthSquared<3>();
	distSq.store<1>(&(hkReal&)result.m_distanceSquared);
	return flags;
}
}   // namespace ns_hkLineSegmentUtil_closestLineSegLineSeg
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141891260
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkLineSegmentUtil_closestPointLineSeg {
#define HK_DISABLE_MATH_CONSTRUCTORS
struct ClosestPointLineSegResult { hkVector4f m_pointOnEdge; };
// src: Havok 2013.2 hkLineSegmentUtil.h:25 (which end of segment B the closest point lies on)
enum ClosestLineSegLineSegResult { CLSLS_POINTA_START = 1, CLSLS_POINTA_END = 2, CLSLS_POINTB_START = 4, CLSLS_POINTB_END = 8 };
// src: Havok 2013.2 hkLineSegmentUtil.cpp closestPointLineSeg
int hkLineSegmentUtil_closestPointLineSeg(const hkVector4f& A, const hkVector4f& B, const hkVector4f& B2, ClosestPointLineSegResult& result)
{
    hkVector4f d12; d12.setSub(A, B);
    hkVector4f dB; dB.setSub(B2, B);
    hkSimdFloat32 S2 = dB.dot<3>(d12);
    hkSimdFloat32 D2 = dB.dot<3>(dB);
    if (S2.isLessEqualZero())
    {
        result.m_pointOnEdge = B;
        return CLSLS_POINTB_END;
    }
    else
    {
        if (S2 >= D2)
        {
            result.m_pointOnEdge = B2;
            return CLSLS_POINTB_START;
        }
        else
        {
            S2.div(D2);
            result.m_pointOnEdge.setAddMul(B, dB, S2);
            return 0;
        }
    }
}
}   // namespace ns_hkLineSegmentUtil_closestPointLineSeg
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

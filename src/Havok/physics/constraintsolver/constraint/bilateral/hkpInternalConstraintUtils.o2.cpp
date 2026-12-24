// Functions of Havok/physics/constraintsolver/constraint/bilateral/hkpInternalConstraintUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <time.h>
#include <intrin.h>

// @f4 0x1419322e0
namespace ns_hkInternalConstraintUtils_inlineCalcRelativeAngle {
// src: PC_PDB_2019 0x1419322e0

void hkInternalConstraintUtils_inlineCalcRelativeAngle(
	const hkVector4& twistAxisAinWorld, const hkVector4& twistAxisBinWorld,
	const hkVector4& planeAxisAinWorld, const hkVector4& planeAxisBinWorld,
	hkVector4& axisOut, hkPadSpu<hkReal>& angleOut, hkPadSpu<hkReal>& tauMaxOut )
{
	// Note : This algorithm is replicated inside the physics tools (max/maya)
	//		  Any changes should be ported there also.

	hkVector4 twist_axis_ws;	twist_axis_ws.setAdd( twistAxisBinWorld , twistAxisAinWorld );

	const hkSimdReal twist_axis_ws_length3 = twist_axis_ws.length<3>();
	if (twist_axis_ws_length3 > hkSimdReal::fromFloat(1e-16f) )
	{
		const hkSimdReal tauMax = twist_axis_ws_length3 * hkSimdReal::getConstant<HK_QUADREAL_INV_2>();
		tauMax.store<1>((hkReal*)&tauMaxOut);

		hkSimdReal invF; invF.setReciprocal(twist_axis_ws_length3);
		twist_axis_ws.mul(invF);
	}
	else
	{
		tauMaxOut = hkReal(0);
		twist_axis_ws = twistAxisBinWorld;
	}

	hkRotation m_ws_us;
	{
		hkVector4& c0 = m_ws_us.getColumn(0);
		hkVector4& c1 = m_ws_us.getColumn(1);
		hkVector4& c2 = m_ws_us.getColumn(2);
		c0 = twist_axis_ws;
		c1.setCross(twist_axis_ws, planeAxisBinWorld);
		c2.setCross(c1, c0);
	}

	hkSimdReal d1 = m_ws_us.getColumn<1>().dot<3>( planeAxisAinWorld );
	hkSimdReal d2 = m_ws_us.getColumn<2>().dot<3>( planeAxisAinWorld );
	hkSimdReal a = hkVector4Util::atan2(d1,d2);
	a.store<1>((hkReal*)&angleOut);
	axisOut = twist_axis_ws;
}
}   // namespace ns_hkInternalConstraintUtils_inlineCalcRelativeAngle

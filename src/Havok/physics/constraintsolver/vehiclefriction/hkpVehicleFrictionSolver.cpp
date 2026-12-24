// Functions of Havok/physics/constraintsolver/vehiclefriction/hkpVehicleFrictionSolver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <math.h>

// @f4 0x142011690
namespace ns_hkVehicleFrictionDescriptionInitValues {
// src: reasoned (layout from the field offsets this function uses)
struct hkVehicleFrictionDescription : public hkReferencedObject
{
	struct Cinfo
	{
		hkVector4 m_wheelPosition[2];
		hkVector4 m_chassisCenterOfMass;
		hkVector4 m_directionRight;
		hkVector4 m_directionFront;
		hkVector4 m_directionUp;
		hkMatrix3 m_chassisFrictionInertiaInv;
		hkReal m_chassisMassInv;
		hkReal m_wheelAxleAngularInertia[2];
		hkReal m_wheelRadius[2];
		hkReal m_frictionEqualizer;
	};

	struct AxisDescription
	{
		hkReal m_frictionCircleYtab[16];
		hkReal m_xStep;
		hkReal m_xStart;
		hkReal m_wheelSurfaceInertia;
		hkReal m_wheelSurfaceInertiaInv;
		hkReal m_wheelChassisMassRatio;
		hkReal m_wheelRadius;
		hkReal m_wheelRadiusInv;
		hkReal m_wheelDownForceFactor;
		hkReal m_wheelDownForceSumFactor;
	};

	hkReal m_wheelDistance;
	hkReal m_chassisMassInv;
	AxisDescription m_axleDescr[2];
};

// src: PC_PDB_2019 0x142011690
void hkVehicleFrictionDescriptionInitValues(const hkVehicleFrictionDescription::Cinfo& ci, hkVehicleFrictionDescription& out)
{
	out.m_chassisMassInv = ci.m_chassisMassInv;
	out.m_axleDescr[0].m_wheelRadius = ci.m_wheelRadius[0];
	out.m_axleDescr[1].m_wheelRadius = ci.m_wheelRadius[1];
	out.m_axleDescr[0].m_wheelRadiusInv = 1.0f / ci.m_wheelRadius[0];
	out.m_axleDescr[1].m_wheelRadiusInv = 1.0f / ci.m_wheelRadius[1];
	out.m_axleDescr[0].m_wheelSurfaceInertia = ci.m_wheelAxleAngularInertia[0] * out.m_axleDescr[0].m_wheelRadiusInv;
	out.m_axleDescr[1].m_wheelSurfaceInertia = ci.m_wheelAxleAngularInertia[1] * out.m_axleDescr[1].m_wheelRadiusInv;
	out.m_axleDescr[0].m_wheelSurfaceInertiaInv = 1.0f / out.m_axleDescr[0].m_wheelSurfaceInertia;
	out.m_axleDescr[1].m_wheelSurfaceInertiaInv = 1.0f / out.m_axleDescr[1].m_wheelSurfaceInertia;

	hkReal pos0 = ci.m_directionFront.dot<3>(ci.m_wheelPosition[0]).getReal();
	hkReal pos1 = ci.m_wheelPosition[1].dot<3>(ci.m_directionFront).getReal();
	out.m_wheelDistance = hkMath::fabs(pos0 - pos1);

	hkReal distInv = 1.0f / out.m_wheelDistance;
	hkReal weight0 = hkMath::fabs(-(distInv * pos1));
	hkReal weight1 = hkMath::fabs(distInv * pos0);
	out.m_axleDescr[0].m_wheelDownForceFactor = 1.0f - ci.m_frictionEqualizer;
	out.m_axleDescr[0].m_wheelDownForceSumFactor = weight0 * ci.m_frictionEqualizer;
	out.m_axleDescr[1].m_wheelDownForceFactor = 1.0f - ci.m_frictionEqualizer;
	out.m_axleDescr[1].m_wheelDownForceSumFactor = weight1 * ci.m_frictionEqualizer;

	hkReal virtInvMass[2];
	for (int i = 0; i < 2; i++)
	{
		hkVector4 arm;
		arm.setSub(ci.m_wheelPosition[i], ci.m_chassisCenterOfMass);
		hkSimdReal radius;
		radius.setFromFloat(-ci.m_wheelRadius[i]);
		arm.setAddMul(arm, ci.m_directionUp, radius);
		hkVector4 lever;
		lever.setCross(arm, ci.m_directionRight);
		hkVector4 rotated;
		ci.m_chassisFrictionInertiaInv.multiplyVector(lever, rotated);
		virtInvMass[i] = rotated.dot<3>(lever).getReal() + out.m_chassisMassInv;
	}

	for (int i = 0; i < 2; i++)
	{
		hkReal ratio = virtInvMass[i] * out.m_axleDescr[i].m_wheelSurfaceInertia;
		out.m_axleDescr[i].m_wheelChassisMassRatio = ratio;
		hkReal x = ratio * (1.0f / 16.0f);
		out.m_axleDescr[i].m_xStart = x;
		hkReal step = powf(1.0f / x, 1.0f / 15.0f);
		out.m_axleDescr[i].m_xStep = step;
		int j;
		for (j = 0; j < 15; j++)
		{
			out.m_axleDescr[i].m_frictionCircleYtab[j] = 1.0f - powf(1.0f - x, 1.0f / ratio);
			x *= step;
		}
		out.m_axleDescr[i].m_frictionCircleYtab[j] = 1.0f;
	}
}
}   // namespace ns_hkVehicleFrictionDescriptionInitValues

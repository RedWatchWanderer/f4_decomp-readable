// Functions of Havok/physics/constraintsolver/constraint/motor/hkpMotorBuildJacobian in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a7aeb0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hk1dLinearVelocityMotorBeginJacobian {
// src: PC_PDB_2019 0x141a7aeb0 (hk1dLinearVelocityMotorBeginJacobian, motor/hkpmotorbuildjacobian.cpp:167-174 per the PDB line map);
// declaration: Havok 2014.1 SDK Physics/ConstraintSolver/Constraint/Motor/hkpMotorConstraintInfo.h:103;
// accumulator layout: SDK Physics/ConstraintSolver/Accumulator/hkpVelocityAccumulator.h:70,83-85,114,182-185 (PDB-exact offsets)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

class hkpVelocityAccumulator
{
public:
    char m_head[0x30];
    hkVector4f m_invMasses;
    hkVector4f m_scratch0;
    hkVector4f m_scratch1;
    hkVector4f m_scratch2;
    hkVector4f m_scratch3;
    const hkVector4f& getCenterOfMassInWorld() const { return m_scratch3; }
    const hkMatrix3f& getRotation() const { return *(const hkMatrix3f*)&m_scratch0; }
};

class hkpConstraintQueryIn
{
public:
    char m_head[0x30];
    const hkpVelocityAccumulator* m_bodyA;
    const hkpVelocityAccumulator* m_bodyB;
};

class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];
};

class hkp1dBilateralConstraintStatus
{
public:
    float m_effMass;
};

extern const float real_3f800000; // 1.0f (game float constant table)

void hk1dLinearVelocityMotorBeginJacobian(const hkVector4f& directionOfConstraint, const hkVector4f& pivot, const hkpConstraintQueryIn& in, hkp1Lin2AngJacobian* __restrict jac, hkp1dBilateralConstraintStatus& statusOut);

void hk1dLinearVelocityMotorBeginJacobian(const hkVector4f& directionOfConstraint, const hkVector4f& pivot, const hkpConstraintQueryIn& in, hkp1Lin2AngJacobian* __restrict jac, hkp1dBilateralConstraintStatus& statusOut)
{
    const float oneF = real_3f800000;
    const hkpVelocityAccumulator* bodyA = in.m_bodyA;
    const hkpVelocityAccumulator* bodyB = in.m_bodyB;
    jac->m_linear0 = directionOfConstraint;

    hkVector4f armA; armA.setSub(pivot, bodyA->getCenterOfMassInWorld());
    hkVector4f armB; armB.setSub(pivot, bodyB->getCenterOfMassInWorld());
    hkVector4f angA; angA.setCross(armA, directionOfConstraint);
    hkVector4f angB; angB.setCross(directionOfConstraint, armB);

    hkVector4f rotA; rotA._setRotatedDir(bodyA->getRotation(), angA);
    hkVector4f rotB; rotB._setRotatedDir(bodyB->getRotation(), angB);

    hkVector4f sq; sq.setMul(rotB, rotB); sq.mul(bodyB->m_invMasses);
    hkVector4f sqA; sqA.setMul(rotA, rotA); sqA.mul(bodyA->m_invMasses);
    hkVector4f lin; lin.setAdd(bodyA->m_invMasses, bodyB->m_invMasses);
    lin.setMax(lin, hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
    sq.add(sqA);
    sq.setW(lin);
    hkSimdFloat32 invEff = sq.horizontalAdd<4>();
    jac->m_angular[1].setXYZ_W(rotB, invEff);
    hkSimdFloat32 one; one.setFromFloat(oneF);
    one.div(invEff);
    jac->m_angular[0].setXYZ_W(rotA, one);
    statusOut.m_effMass = jac->m_angular[0](3);
}
}   // namespace ns_hk1dLinearVelocityMotorBeginJacobian
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

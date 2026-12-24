// Functions of Havok/physics/physics/dynamics/solver/hknpSolverInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141764850
namespace ns_hknpSolverInfo_setTauAndDamping {
struct hknpSolverInfo
{
    float m_tau;
    float m_frictionTau;
    hkSimdFloat32 m_damping;
    hkSimdFloat32 m_deltaTime;
    hkSimdFloat32 m_invDeltaTime;
    hkSimdFloat32 m_subStepDeltaTime;
    hkSimdFloat32 m_subStepInvDeltaTime;
    hkSimdFloat32 m_distanceToLinearTim;
    hkSimdFloat32 m_linearTimToDistance;
    hkSimdFloat32 m_collisionTolerance;
    hkSimdFloat32 m_unitScale;
    hkSimdFloat32 m_collisionAccuracy;
    float m_maxApproachSpeedForHighQualitySolver;
    int m_numSteps;
    float m_invNumSteps;
    int m_numMicroSteps;
    float m_invNumMicroSteps;
    float m_nominalGravityLength;
    float m_expectedDeltaTime;
    unsigned int m_stepSolveCount;
    hkVector4f m_globalAccelerationPerSubStep;
    hkVector4f m_globalAccelerationPerStep;
    hkVector4f m_integrateVelocityFactor;
    hkVector4f m_invIntegrateVelocityFactor;
    hkSimdFloat32 m_rhsFactor;
    hkSimdFloat32 m_frictionRhsFactor;
    float m_dampDivTau;
    float m_tauDivDamp;
    float m_dampDivFrictionTau;
    float m_frictionTauDivDamp;

    void setTauAndDamping(float tau, float damping);
};

// src: PC_PDB_2019 0x141764850
void hknpSolverInfo::setTauAndDamping(float tau, float damping)
{
    m_tau = tau;
    m_frictionTau = 0.5f * tau;
    m_damping.setFromFloat(damping);
    m_dampDivTau = damping / tau;
    m_dampDivFrictionTau = damping / m_frictionTau;
    m_tauDivDamp = tau / damping;
    m_frictionTauDivDamp = m_frictionTau / damping;
    m_integrateVelocityFactor.setAll(m_tauDivDamp);
    m_integrateVelocityFactor.zeroComponent<3>();
    m_invIntegrateVelocityFactor.setAll(m_dampDivTau);
    m_invIntegrateVelocityFactor.zeroComponent<3>();
    m_rhsFactor.setFromFloat(m_subStepInvDeltaTime.getReal() * m_tauDivDamp);
    m_frictionRhsFactor.setFromFloat(-(m_frictionTauDivDamp * m_subStepInvDeltaTime.getReal()));
}
}   // namespace ns_hknpSolverInfo_setTauAndDamping

// Functions of Havok/physics/constraintsolver/constraint/motor/hkpMotorBuildJacobian in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141a7ac90
namespace ns_hkCalcMotorData {
struct hkpConstraintQueryParameters
{
    float m_subStepDeltaTime;
    float m_frameDeltaTime;
    float m_invSubStepDeltaTime;
    float m_invFrameDeltaTime;
    float m_invMicroStepDeltaTime;
};

struct hkpMotorSolverInput
{
    float m_effMass;
    const hkpConstraintQueryParameters* m_stepInfo;
    unsigned int m_solverFlags;
    float m_lastResults;
    float m_positionError;
    float m_deltaTarget;
};

struct hkpMotorSolverOutput
{
    float m_targetPosition;
    float m_targetVelocity;
    float m_maxForce;
    float m_minForce;
    float m_tau;
    float m_damping;
};

struct hkpConstraintMotor
{
    enum Type
    {
        TYPE_POSITION = 1,
        TYPE_VELOCITY,
        TYPE_SPRING_DAMPER,
        TYPE_CALLBACK
    };

    const void* m_vtable;
    unsigned int m_memSizeAndRefCount;
    unsigned int m_basePadding;
    signed char m_type;
    unsigned int m_motorPadding;
    float m_minForce;
    float m_maxForce;
};

struct hkpPositionConstraintMotor : hkpConstraintMotor
{
    float m_tau;
    float m_damping;
    float m_proportionalRecoveryVelocity;
    float m_constantRecoveryVelocity;
};

struct hkpVelocityConstraintMotor : hkpConstraintMotor
{
    float m_tau;
    float m_velocityTarget;
    bool m_useVelocityTargetFromConstraint;
};

struct hkpSpringDamperConstraintMotor : hkpConstraintMotor
{
    float m_springConstant;
    float m_springDamping;
};

struct hkpCallbackConstraintMotor : hkpConstraintMotor
{
    void (*m_callback)(const hkpConstraintMotor*, const hkpMotorSolverInput*, hkpMotorSolverOutput*);
};

// src: PC_PDB_2019 0x141a7ac90
extern "C" void hkCalcMotorData(const hkpConstraintMotor* someMotor,
    const hkpMotorSolverInput* input, hkpMotorSolverOutput* output)
{
    float targetPosition;
    float targetVelocity;
    float minForce;
    float maxForce;
    float tau;
    float damping;

    switch (someMotor->m_type)
    {
    case hkpConstraintMotor::TYPE_POSITION:
    {
        const hkpPositionConstraintMotor& motor = *static_cast<const hkpPositionConstraintMotor*>(someMotor);
        const float deltaTarget = input->m_deltaTarget;
        const hkpConstraintQueryParameters& step = *input->m_stepInfo;
        float recovery = deltaTarget * motor.m_proportionalRecoveryVelocity * step.m_invFrameDeltaTime;
        float limit = step.m_invFrameDeltaTime * motor.m_constantRecoveryVelocity;
        const float remaining = deltaTarget - recovery;
        if (hkMath::fabs(remaining) > limit)
        {
            recovery += (remaining > 0.0f) ? limit : -limit;
        }
        else
        {
            recovery = deltaTarget;
        }

        targetPosition = input->m_lastResults;
        const float tp = targetPosition;
        const float distance = hkMath::fabs(deltaTarget);
        const float upper = distance - tp;
        const float lower = -distance - tp;
        targetVelocity = (hkMath::clamp(recovery, lower, upper) + input->m_positionError)
            * step.m_invMicroStepDeltaTime;
        damping = motor.m_damping;
        maxForce = motor.m_maxForce;
        minForce = -maxForce;
        tau = motor.m_tau;
        break;
    }
    case hkpConstraintMotor::TYPE_VELOCITY:
    {
        const hkpVelocityConstraintMotor& motor = *static_cast<const hkpVelocityConstraintMotor*>(someMotor);
        if (motor.m_useVelocityTargetFromConstraint)
            targetVelocity = (input->m_deltaTarget + input->m_positionError) * input->m_stepInfo->m_invMicroStepDeltaTime;
        else
            targetVelocity = motor.m_velocityTarget;

        tau = motor.m_tau;
        targetPosition = input->m_lastResults;
        maxForce = motor.m_maxForce;
        damping = motor.m_tau;
        minForce = motor.m_minForce;
        break;
    }
    case hkpConstraintMotor::TYPE_SPRING_DAMPER:
    {
        const hkpSpringDamperConstraintMotor& motor = *static_cast<const hkpSpringDamperConstraintMotor*>(someMotor);
        const float invMass = 1.0f / input->m_effMass;
        const float timeStep = input->m_stepInfo->m_subStepDeltaTime;
        targetPosition = input->m_deltaTarget + input->m_positionError;
        targetVelocity = 0.0f;
        tau = hkMath::clamp(timeStep * motor.m_springConstant * timeStep * invMass, 0.0f, 1.0f);
        damping = hkMath::clamp(timeStep * motor.m_springDamping * invMass, 0.0f, 1.0f);
        maxForce = motor.m_maxForce;
        minForce = motor.m_minForce;
        break;
    }
    case hkpConstraintMotor::TYPE_CALLBACK:
        static_cast<const hkpCallbackConstraintMotor*>(someMotor)->m_callback(someMotor, input, output);
        return;
    default:
        return;
    }

    output->m_targetVelocity = targetVelocity;
    output->m_targetPosition = targetPosition;
    output->m_maxForce = maxForce;
    output->m_minForce = minForce;
    output->m_tau = tau;
    output->m_damping = damping;
}
}   // namespace ns_hkCalcMotorData

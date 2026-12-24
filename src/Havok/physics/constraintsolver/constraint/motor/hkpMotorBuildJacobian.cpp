// Functions of Havok/physics/constraintsolver/constraint/motor/hkpMotorBuildJacobian in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x141a7b000
namespace ns_hk1dLinearVelocityMotorCommitJacobian {
struct hk1dLinearVelocityMotorInfo {
    float targetVelocity;
    float tau;
    float minForce;
    float maxForce;
    float damping;
    float velocityTarget;
};

struct hkConstraintQueryIn {
    float pad00;
    float subStepDeltaTime;
    float subStepInvDeltaTime;
};

struct hkJacobian {
    union {
        float f00;
        uint8_t type;
    };
    uint8_t pad04[0x08];
    float rhs;
    uint8_t pad10[0x20];
    float minImpulse;
    float maxImpulse;
    float tau;
    float damping;
    float velocityTarget;
    uint8_t pad44[0x0c];
};

struct hkConstraintQueryOut {
    hkJacobian* jacobianSchemas;
};

// src: PC_PDB_2019 0x141a7b000
extern "C" void hk1dLinearVelocityMotorCommitJacobian(
    const hk1dLinearVelocityMotorInfo* info,
    const hkConstraintQueryIn* in,
    hkJacobian* jac,
    hkConstraintQueryOut* out)
{
    jac->rhs = in->subStepInvDeltaTime * info->targetVelocity;
    hkJacobian* schema = out->jacobianSchemas;
    schema->f00 += FLT_EPSILON;
    schema->type = 10;
    schema->minImpulse = info->minForce * in->subStepDeltaTime;
    schema->maxImpulse = info->maxForce * in->subStepDeltaTime;
    schema->tau = info->tau;
    schema->damping = info->damping;
    schema->velocityTarget = info->velocityTarget;
    out->jacobianSchemas = schema + 1;
}
}   // namespace ns_hk1dLinearVelocityMotorCommitJacobian

// @f4 0x141a7b070
namespace ns_hkPadSpu_hkpConstraintQueryStepInfo_operator_arrow {
// src: PC_PDB_2019 0x141a7b070  hkpConstraintQueryStepInfo const* hkPadSpu<hkpConstraintQueryStepInfo const*>::operator->(void) const
struct hkPadSpu_hkpConstraintQueryStepInfo_operator_arrow
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* hkPadSpu_hkpConstraintQueryStepInfo_operator_arrow::getPtr() const
{
    return ptr;
}
}   // namespace ns_hkPadSpu_hkpConstraintQueryStepInfo_operator_arrow

// @f4 0x141a7b080
namespace ns_hkpJacobian1dLinearMotorSchema_init1dLinearMotor {
struct hkp1dMotorSolverInfo;

struct hkp1Lin2AngJacobian
{
    union
    {
        float m_invMass;
        uint8_t m_type;
    };
};

struct hkpJacobian1dLinearMotorSchema
{
    hkp1Lin2AngJacobian m_jac;

    hkp1dMotorSolverInfo& init1dLinearMotor();
};

hkp1dMotorSolverInfo& hkpJacobian1dLinearMotorSchema::init1dLinearMotor()
{
    float invMass = m_jac.m_invMass;
    hkp1dMotorSolverInfo* motorSolverInfo = (hkp1dMotorSolverInfo*)((uint8_t*)this + 0x30);
    m_jac.m_invMass = invMass + 1.1920929e-07f;
    m_jac.m_type = (uint8_t)0xa;
    return *motorSolverInfo;
}
}   // namespace ns_hkpJacobian1dLinearMotorSchema_init1dLinearMotor

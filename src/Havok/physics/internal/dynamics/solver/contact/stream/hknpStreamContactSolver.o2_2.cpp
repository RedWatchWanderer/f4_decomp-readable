// Functions of Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x1416b3140
namespace ns_hknpStreamContactJacobianUtil_enableSticky {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt1Mask4(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[1] |= 0x4;
    } else {
        fields[1] &= ~0x4;
    }
}
}   // namespace ns_hknpStreamContactJacobianUtil_enableSticky

// @f4 0x1416b34a0
namespace ns_hknpStreamContactJacobianUtil_calcDistances {
struct hknpManifoldCollisionCache;

struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    unsigned int m_bodyA;
    unsigned int m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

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
};

struct hknpStreamContactJacobianUtil
{
    static void calcDistances(hknpStreamContactJacobian const* jh, hknpSolverInfo const& si, float* __restrict distancesOut);
};

// src: PC_PDB_2019 0x1416b34a0
void hknpStreamContactJacobianUtil::calcDistances(hknpStreamContactJacobian const* jh, hknpSolverInfo const& si, float* __restrict distancesOut)
{
    hkSimdFloat32 f = -(hkSimdFloat32::fromFloat(si.m_dampDivTau) * si.m_subStepDeltaTime);
    int numPoints = hkMath::min2(jh->m_numPoints, (hkUint8)4);
    const hkVector4f* jac = reinterpret_cast<const hkVector4f*>(jh + 1);
    for (int i = 0; i < numPoints; ++i)
    {
        hkSimdFloat32 rhs = jac[1].getComponent<3>();
        (rhs * f).store<1>(distancesOut);
        ++distancesOut;
        jac += 2;
    }
}
}   // namespace ns_hknpStreamContactJacobianUtil_calcDistances

// @f4 0x1416b3510
namespace ns_hknpStreamContactJacobianUtil_setDistances {
// src: PC_PDB_2019 0x1416b3510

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
};

struct hknpJacobianAngular
{
    hkVector4f m_angular0;
    float m_angular1[3];
    float m_distance;
};

struct hknpManifoldCollisionCache;
struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    uint32_t m_bodyA;
    uint32_t m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;
    uint16_t m_contactPlaneNormal[3];
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;

    hknpJacobianAngular* getJacAng()
    {
        return reinterpret_cast<hknpJacobianAngular*>(this + 1);
    }
};

struct hknpStreamContactJacobianUtil
{
    static void setDistances(const hknpSolverInfo& si, const float* distances, hknpStreamContactJacobian* __restrict jh);
};

void hknpStreamContactJacobianUtil::setDistances(const hknpSolverInfo& si, const float* distances, hknpStreamContactJacobian* __restrict jh)
{
    const float f = -si.m_rhsFactor.getReal();
    hknpJacobianAngular* ja = jh->getJacAng();
    const int numPoints = hkMath::min2<unsigned char>(jh->m_numPoints, 4);
    for (int i = 0; i < numPoints; ++i, ++ja)
    {
        ja->m_distance = f * distances[i];
    }
}
}   // namespace ns_hknpStreamContactJacobianUtil_setDistances

// @f4 0x1416b35e0
namespace ns_hknpStreamContactJacobianUtil_getCellIndexA {
uint32_t hknpStreamContactJacobianUtil_getCellIndexA(uint64_t arg1, uint64_t arg2)
{
    const int32_t value1 = *reinterpret_cast<const int32_t*>(arg2 + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    const int32_t value3 = *reinterpret_cast<const int32_t*>(value2 + ((static_cast<uint64_t>(static_cast<int64_t>(value1)) + (static_cast<uint64_t>(static_cast<int64_t>(value1)) * 8) + static_cast<uint64_t>(static_cast<int64_t>(value1)) + (static_cast<uint64_t>(static_cast<int64_t>(value1)) * 8)) * 8) + 0x68);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>((static_cast<uint64_t>(static_cast<int64_t>(value3)) << 7) + value4 + 0x3e);
    return static_cast<uint32_t>(value5);
}
}   // namespace ns_hknpStreamContactJacobianUtil_getCellIndexA

// @f4 0x1416b3610
namespace ns_hknpStreamContactJacobianUtil_getCellIndexB {
uint32_t hknpStreamContactJacobianUtil_getCellIndexB(uint64_t arg1, uint64_t arg2)
{
    const int32_t value1 = *reinterpret_cast<const int32_t*>(arg2 + 0xc);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    const int32_t value3 = *reinterpret_cast<const int32_t*>(value2 + ((static_cast<uint64_t>(static_cast<int64_t>(value1)) + (static_cast<uint64_t>(static_cast<int64_t>(value1)) * 8) + static_cast<uint64_t>(static_cast<int64_t>(value1)) + (static_cast<uint64_t>(static_cast<int64_t>(value1)) * 8)) * 8) + 0x68);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>((static_cast<uint64_t>(static_cast<int64_t>(value3)) << 7) + value4 + 0x3e);
    return static_cast<uint32_t>(value5);
}
}   // namespace ns_hknpStreamContactJacobianUtil_getCellIndexB

// @f4 0x1416b3640
namespace ns_hknpStreamContactJacobianUtil_getTotalSize {
extern const uint32_t StreamContactSolver_sizeoOfJacFriction_frictionDataSize[];

struct hknpBodyId;
class hkVector4f;
class hkPackedUnitVector3;
struct hknpManifoldCollisionCache;

struct hknpStreamContactJacobian
{
    uint8_t m_type;
    uint8_t m_flags;
    uint8_t m_numPoints;
    uint8_t m_frictionType;
    uint8_t m_modTypes;
    uint8_t m_manifoldType;
    uint8_t m_clipImpulseFraction;
    uint8_t m_padding0;
    hknpBodyId* m_bodyA;
    hknpBodyId* m_bodyB;
    uint32_t m_solverVelIdA;
    uint32_t m_solverVelIdB;
    float m_clipMaxImpulse;
    uint32_t m_padding1;
    hkVector4f* m_normal;
    hkPackedUnitVector3* m_contactPlaneNormal;
    uint16_t m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

struct hknpStreamContactJacobianUtil
{
    static int getTotalSize(hknpStreamContactJacobian const* jac);
};

// src: PC_PDB_2019 0x1416b3640
int hknpStreamContactJacobianUtil::getTotalSize(hknpStreamContactJacobian const* jac)
{
    uint8_t flags = jac->m_modTypes;
    uint8_t type = jac->m_frictionType;
    uint64_t base = StreamContactSolver_sizeoOfJacFriction_frictionDataSize[type];
    uint32_t extra;

    if (flags != 0)
    {
        uint64_t part1 = ((uint64_t)flags << 3) & 0x10;
        uint64_t part2 = ((uint64_t)flags << 4) & 0x10;
        uint32_t part3 = (flags & 0x1c) ? 0x10 : 0;
        extra = (uint32_t)(part1 + part2 + part3 + 0x10);
    }
    else
    {
        extra = 0;
    }

    uint32_t points = jac->m_numPoints;
    return ((points + 2u) << 5) + (uint32_t)base + extra;
}
}   // namespace ns_hknpStreamContactJacobianUtil_getTotalSize

// @f4 0x1416c5870
namespace ns_StreamContactSolver_buildLinearRhs_1_StreamContactSolver_JacAngular {
struct hknpSolverInfo
{
    hkReal m_tau;                                   // 0x00
    hkReal m_frictionTau;                           // 0x04
    hkUint8 pad08[0x08];
    hkSimdFloat32 m_damping;                        // 0x10
    hkSimdFloat32 m_deltaTime;                      // 0x20
    hkSimdFloat32 m_invDeltaTime;                   // 0x30
    hkSimdFloat32 m_subStepDeltaTime;               // 0x40
    hkSimdFloat32 m_subStepInvDeltaTime;            // 0x50
    hkSimdFloat32 m_distanceToLinearTim;            // 0x60
    hkSimdFloat32 m_linearTimToDistance;            // 0x70
    hkSimdFloat32 m_collisionTolerance;             // 0x80
    hkSimdFloat32 m_unitScale;                      // 0x90
    hkSimdFloat32 m_collisionAccuracy;              // 0xa0
    hkUint8 padB0[0x60];
    hkSimdFloat32 m_rhsFactor;                      // 0x110
    hkUint8 pad120[0x20];
};

struct hknpManifold
{
    hkUint8 pad00[0x10];
    hkVector4f m_normal;                            // 0x10
    hkUint8 pad20[0x10];
    hkReal m_distances[4];                          // 0x30
    hkUint8 pad40[0xc0];
};

namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];
    };

    template <int N, typename T>
    void buildLinearRhs(const hknpSolverInfo& si, hkVector4fParameter prevLinVelA, hkVector4fParameter prevAngVelA,
        hkVector4fParameter prevLinVelB, hkVector4fParameter prevAngVelB, const hknpManifold& manifold, hkUint8 reset,
        hkSimdFloat32Parameter linRecovVel, hkSimdFloat32Parameter expRecovVel, int pi, T* ja,
        hkReal* __restrict distanceOffsets, hkReal* __restrict prevFrameRhss);

    // src: PC_PDB_2019 0x1416c5870
    template <>
    void buildLinearRhs<1, JacAngular>(const hknpSolverInfo& si, hkVector4fParameter prevLinVelA, hkVector4fParameter prevAngVelA,
        hkVector4fParameter prevLinVelB, hkVector4fParameter prevAngVelB, const hknpManifold& manifold, hkUint8 reset,
        hkSimdFloat32Parameter linRecovVel, hkSimdFloat32Parameter expRecovVel, int pi, JacAngular* ja,
        hkReal* __restrict distanceOffsets, hkReal* __restrict prevFrameRhss)
    {
        hkSimdFloat32 distOffset; distOffset.load<1>(&distanceOffsets[pi]);
        hkSimdFloat32 prevRhs; prevRhs.load<1>(&prevFrameRhss[pi]);
        hkSimdFloat32 rhs; rhs.load<1>(&manifold.m_distances[pi]);
        hkVector4f angVel; angVel.setMul(ja->m_angular[0], prevAngVelA);
        hkVector4f linVel; linVel.setMul(manifold.m_normal, prevLinVelA);

        hkSimdFloat32 maxRecov = si.m_unitScale * si.m_deltaTime * linRecovVel;


        hkSimdFloat32 dpv0;
        if (!reset)
        {
            dpv0 = (linVel.horizontalAdd<3>() + angVel.horizontalAdd<3>()) * si.m_deltaTime + prevRhs;
        }
        else
        {
            dpv0 = prevRhs;
        }

        const hkSimdFloat32 minOffset = -hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();

        if (distOffset < minOffset || !(rhs > dpv0 - maxRecov))
        {
            const hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            hkSimdFloat32 factor;
            if (!reset)
            {
                factor.setMin(expRecovVel * distOffset, maxRecov);
            }
            else
            {
                hkSimdFloat32 f; f.setMin(expRecovVel * rhs, maxRecov);
                factor.setMax(zero, f);
            }
            const hkSimdFloat32 lowRhs = rhs - factor;
            hkSimdFloat32 clamped; clamped.setMin(dpv0, zero);
            const hkSimdFloat32 limit = factor * hkSimdFloat32::getConstant<HK_QUADREAL_2>() + maxRecov;
            const hkSimdFloat32 gap = rhs - distOffset;
            hkSimdFloat32 newOffset = distOffset + factor;
            const hkSimdFloat32 excess = clamped - gap;
            hkSimdFloat32 corr; corr.setSelect(limit.less(excess), excess, zero);
            newOffset = newOffset - corr;
            newOffset.setMax(newOffset, lowRhs);
            rhs = gap - factor;
            distOffset.setMin(newOffset, minOffset);
            rhs = rhs + corr;
        }

        distOffset.store<1>(&distanceOffsets[pi]);
        rhs.store<1>(&prevFrameRhss[pi]);
        const hkSimdFloat32 negRhsFactor = -si.m_rhsFactor;
        ja->m_angular[1].setW(negRhsFactor * rhs);
    }
}
}   // namespace ns_StreamContactSolver_buildLinearRhs_1_StreamContactSolver_JacAngular

// @f4 0x1416c5a40
namespace ns_StreamContactSolver_buildLinearRhs_0_StreamContactSolver_JacAngular {
struct hknpSolverInfo
{
    hkReal m_tau;                                   // 0x00
    hkReal m_frictionTau;                           // 0x04
    hkUint8 pad08[0x08];
    hkSimdFloat32 m_damping;                        // 0x10
    hkSimdFloat32 m_deltaTime;                      // 0x20
    hkSimdFloat32 m_invDeltaTime;                   // 0x30
    hkSimdFloat32 m_subStepDeltaTime;               // 0x40
    hkSimdFloat32 m_subStepInvDeltaTime;            // 0x50
    hkSimdFloat32 m_distanceToLinearTim;            // 0x60
    hkSimdFloat32 m_linearTimToDistance;            // 0x70
    hkSimdFloat32 m_collisionTolerance;             // 0x80
    hkSimdFloat32 m_unitScale;                      // 0x90
    hkSimdFloat32 m_collisionAccuracy;              // 0xa0
    hkUint8 padB0[0x60];
    hkSimdFloat32 m_rhsFactor;                      // 0x110
    hkUint8 pad120[0x20];
};

struct hknpManifold
{
    hkUint8 pad00[0x10];
    hkVector4f m_normal;                            // 0x10
    hkUint8 pad20[0x10];
    hkReal m_distances[4];                          // 0x30
    hkUint8 pad40[0xc0];
};

namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];
    };

    template <int N, typename T>
    void buildLinearRhs(const hknpSolverInfo& si, hkVector4fParameter prevLinVelA, hkVector4fParameter prevAngVelA,
        hkVector4fParameter prevLinVelB, hkVector4fParameter prevAngVelB, const hknpManifold& manifold, hkUint8 reset,
        hkSimdFloat32Parameter linRecovVel, hkSimdFloat32Parameter expRecovVel, int pi, T* ja,
        hkReal* __restrict distanceOffsets, hkReal* __restrict prevFrameRhss);

    // src: PC_PDB_2019 0x1416c5a40
    template <>
    void buildLinearRhs<0, JacAngular>(const hknpSolverInfo& si, hkVector4fParameter prevLinVelA, hkVector4fParameter prevAngVelA,
        hkVector4fParameter prevLinVelB, hkVector4fParameter prevAngVelB, const hknpManifold& manifold, hkUint8 reset,
        hkSimdFloat32Parameter linRecovVel, hkSimdFloat32Parameter expRecovVel, int pi, JacAngular* ja,
        hkReal* __restrict distanceOffsets, hkReal* __restrict prevFrameRhss)
    {
        hkVector4f dv; dv.setSub(prevLinVelA, prevLinVelB);
        hkVector4f angVel; angVel.setMul(ja->m_angular[0], prevAngVelA);
        hkSimdFloat32 distOffset; distOffset.load<1>(&distanceOffsets[pi]);
        hkSimdFloat32 prevRhs; prevRhs.load<1>(&prevFrameRhss[pi]);
        hkVector4f angVelB; angVelB.setMul(ja->m_angular[1], prevAngVelB);
        angVel.setAdd(angVelB, angVel);
        hkVector4f linVel; linVel.setMul(manifold.m_normal, dv);
        hkSimdFloat32 rhs; rhs.load<1>(&manifold.m_distances[pi]);

        hkSimdFloat32 maxRecov = si.m_unitScale * si.m_deltaTime * linRecovVel;

        hkSimdFloat32 dpv0;
        if (!reset)
        {
            dpv0 = (linVel.horizontalAdd<3>() + angVel.horizontalAdd<3>()) * si.m_deltaTime + prevRhs;
        }
        else
        {
            dpv0 = prevRhs;
        }

        const hkSimdFloat32 minOffset = -hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();

        if (distOffset < minOffset || !(rhs > dpv0 - maxRecov))
        {
            const hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            hkSimdFloat32 factor;
            if (!reset)
            {
                factor.setMin(expRecovVel * distOffset, maxRecov);
            }
            else
            {
                hkSimdFloat32 f; f.setMin(expRecovVel * rhs, maxRecov);
                factor.setMax(zero, f);
            }
            const hkSimdFloat32 lowRhs = rhs - factor;
            hkSimdFloat32 clamped; clamped.setMin(dpv0, zero);
            const hkSimdFloat32 limit = factor * hkSimdFloat32::getConstant<HK_QUADREAL_2>() + maxRecov;
            const hkSimdFloat32 gap = rhs - distOffset;
            hkSimdFloat32 newOffset = distOffset + factor;
            const hkSimdFloat32 excess = clamped - gap;
            hkSimdFloat32 corr; corr.setSelect(limit.less(excess), excess, zero);
            newOffset = newOffset - corr;
            newOffset.setMax(newOffset, lowRhs);
            rhs = gap - factor;
            distOffset.setMin(newOffset, minOffset);
            rhs = rhs + corr;
        }

        distOffset.store<1>(&distanceOffsets[pi]);
        rhs.store<1>(&prevFrameRhss[pi]);
        const hkSimdFloat32 negRhsFactor = -si.m_rhsFactor;
        ja->m_angular[1].setW(negRhsFactor * rhs);
    }
}
}   // namespace ns_StreamContactSolver_buildLinearRhs_0_StreamContactSolver_JacAngular

// @f4 0x1416c5c40
namespace ns_StreamContactSolver_buildPairEffMass_1_StreamContactSolver_JacAngular {
namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];

        inline void setEffMass(hkSimdFloat32Parameter effMass)
        {
            m_angular[0].setW(effMass);
        }
    };

    template <int N, typename T>
    void buildPairEffMass(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        T* __restrict ja0,
        T* __restrict ja1);

    // src: PC_PDB_2019 0x1416c5c40
    template <>
    void buildPairEffMass<1, JacAngular>(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        JacAngular* __restrict ja0,
        JacAngular* __restrict ja1)
    {
        hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
        hkVector4f effm0; effm0.setMul(angA0, invInertiaA);
        hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
        hkVector4f effm1; effm1.setMul(angA1, invInertiaA);
        hkVector4f sm = invInertiaA;
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 invEffm0;
        invEffm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 invEffm1;
        invEffm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(invEffm0);
        ja1->setEffMass(invEffm1);
    }
}
}   // namespace ns_StreamContactSolver_buildPairEffMass_1_StreamContactSolver_JacAngular

// @f4 0x1416c5d50
namespace ns_StreamContactSolver_buildPairEffMass_1_hkp1Lin2AngJacobian {
class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    inline void setEffMass(hkSimdFloat32Parameter effMass)
    {
        m_angular[0].setW(effMass);
    }
};

namespace StreamContactSolver
{
    template <int N, typename T>
    void buildPairEffMass(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        T* __restrict ja0,
        T* __restrict ja1);

    // src: PC_PDB_2019 0x1416c5d50
    template <>
    void buildPairEffMass<1, hkp1Lin2AngJacobian>(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkp1Lin2AngJacobian* __restrict ja0,
        hkp1Lin2AngJacobian* __restrict ja1)
    {
        hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
        hkVector4f effm0; effm0.setMul(angA0, invInertiaA);
        hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
        hkVector4f effm1; effm1.setMul(angA1, invInertiaA);
        hkVector4f sm = invInertiaA;
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 invEffm0;
        invEffm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 invEffm1;
        invEffm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(invEffm0);
        ja1->setEffMass(invEffm1);
    }
}
}   // namespace ns_StreamContactSolver_buildPairEffMass_1_hkp1Lin2AngJacobian

// @f4 0x1416c5e60
namespace ns_StreamContactSolver_buildPairEffMass_0_StreamContactSolver_JacAngular {
namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];

        inline void setEffMass(hkSimdFloat32Parameter effMass)
        {
            m_angular[0].setW(effMass);
        }
    };

    template <int N, typename T>
    void buildPairEffMass(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        T* __restrict ja0,
        T* __restrict ja1);

    // src: PC_PDB_2019 0x1416c5e60
    template <>
    void buildPairEffMass<0, JacAngular>(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        JacAngular* __restrict ja0,
        JacAngular* __restrict ja1)
    {
        hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
        hkVector4f effm0; effm0.setMul(angA0, invInertiaA);
        hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
        hkVector4f angB0; angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]); angB0.zeroComponent<3>();
        hkVector4f angB1; angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]); angB1.zeroComponent<3>();
        angB0.mul(invInertiaB);
        effm0.add(angB0);
        hkVector4f effm1; effm1.setMul(angA1, invInertiaA);
        angB1.mul(invInertiaB);
        effm1.add(angB1);
        hkVector4f sm; sm.setAdd(invInertiaA, invInertiaB);
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 invEffm0;
        invEffm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 invEffm1;
        invEffm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(invEffm0);
        ja1->setEffMass(invEffm1);
    }
}
}   // namespace ns_StreamContactSolver_buildPairEffMass_0_StreamContactSolver_JacAngular

// @f4 0x1416c5fa0
namespace ns_StreamContactSolver_buildPairEffMass_0_hkp1Lin2AngJacobian {
class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    inline void setEffMass(hkSimdFloat32Parameter effMass)
    {
        m_angular[0].setW(effMass);
    }
};

namespace StreamContactSolver
{
    template <int T, class Jacobian>
    void buildPairEffMass(
        hkVector4f const& invInertiaA,
        hkVector4f const& invInertiaB,
        hkSimdFloat32 const& effmFactor,
        Jacobian* __restrict ja0,
        Jacobian* __restrict ja1);

    // src: PC_PDB_2019 0x1416c5fa0
    template <>
    void buildPairEffMass<0, hkp1Lin2AngJacobian>(
        hkVector4f const& invInertiaA,
        hkVector4f const& invInertiaB,
        hkSimdFloat32 const& effmFactor,
        hkp1Lin2AngJacobian* __restrict ja0,
        hkp1Lin2AngJacobian* __restrict ja1)
    {
        hkVector4f angA0;
        angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]);
        angA0.zeroComponent<3>();
        angA0.mul(invInertiaA);

        hkVector4f angB0;
        angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]);
        angB0.zeroComponent<3>();
        angB0.mul(invInertiaB);

        hkVector4f angA1;
        angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]);
        angA1.zeroComponent<3>();
        angA1.mul(invInertiaA);

        hkVector4f angB1;
        angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]);
        angB1.zeroComponent<3>();
        angB1.mul(invInertiaB);

        hkVector4f effm0 = angB0;
        effm0.add(angA0);
        hkVector4f effm1 = angB1;
        effm1.add(angA1);

        hkVector4f sm;
        sm.setAdd(invInertiaA, invInertiaB);
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 e0;
        e0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 e1;
        e1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(e0);
        ja1->setEffMass(e1);
    }
}
}   // namespace ns_StreamContactSolver_buildPairEffMass_0_hkp1Lin2AngJacobian

// @f4 0x1416c7d90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_calcEffMassBlock2D_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkp1Lin2AngJacobian {
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    hkSimdFloat32 getEffMassSr() const {
        return m_angular[0].getComponent<3>();
    }
};

namespace StreamContactSolver {

template <int N>
static inline hkSimdFloat32 calcNonDiag(
    const hkVector4f& invInertiaA,
    const hkp1Lin2AngJacobian& jacA,
    const hkVector4f& invInertiaB,
    const hkp1Lin2AngJacobian& jacB)
{
    (void)invInertiaB;
    hkVector4f lin;
    lin.setMul(jacA.m_linear0, jacB.m_linear0);
    lin.setMul(invInertiaA.getComponent<3>(), lin);

    hkVector4f ang;
    ang.setMul(jacB.m_angular[0], jacA.m_angular[0]);
    ang.mul(invInertiaA);

    hkVector4f sum;
    sum.setAdd(lin, ang);
    return sum.horizontalAdd<3>();
}

template <int N>
void calcEffMassBlock2D(
    const hkVector4f& invInertiaA,
    const hkp1Lin2AngJacobian& jacA,
    const hkVector4f& invInertiaB,
    const hkp1Lin2AngJacobian& jacB,
    const hkSimdFloat32& effmFactor,
    hkSimdFloat32& invA,
    hkSimdFloat32& invC,
    hkSimdFloat32& invD);

// src: PC_PDB_2019 0x1416c7d90
template <>
void calcEffMassBlock2D<1>(
    const hkVector4f& invInertiaA,
    const hkp1Lin2AngJacobian& jacA,
    const hkVector4f& invInertiaB,
    const hkp1Lin2AngJacobian& jacB,
    const hkSimdFloat32& effmFactor,
    hkSimdFloat32& invA,
    hkSimdFloat32& invC,
    hkSimdFloat32& invD)
{
    hkSimdFloat32 nonDiag = calcNonDiag<1>(invInertiaA, jacA, invInertiaB, jacB);
    hkSimdFloat32 a = effmFactor * jacA.getEffMassSr().reciprocal();
    hkSimdFloat32 b = effmFactor * jacB.getEffMassSr().reciprocal();

    hkSimdFloat32 det = a * b - nonDiag * nonDiag;
    hkSimdFloat32 idet;
    idet.setDiv(effmFactor, det);

    invA = idet * b;
    invC = idet * a;
    invD = (-nonDiag) * idet;
}

} // namespace StreamContactSolver
}   // namespace ns_StreamContactSolver_calcEffMassBlock2D_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416c8600
#pragma push_macro("g_vectorfConstants")
namespace ns_StreamContactSolver_calcLinearRhs_StreamContactSolver_JacAngular {
#define g_vectorfConstants g_vectorfConstants_2

// src: PC_PDB_2019 0x1416c8600

typedef struct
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
} hknpSolverInfo;

namespace StreamContactSolver
{
    typedef struct
    {
        hkVector4f m_angular[2];
    } JacAngular;

    template <typename T>
    void calcLinearRhs(
        hknpSolverInfo const& si,
        unsigned char reset,
        hkSimdFloat32 const& linRecovVel,
        hkSimdFloat32 const& expRecovVel,
        hkSimdFloat32 const& dist,
        hkSimdFloat32 const& prevVel,
        hkSimdFloat32 const& prevRhs,
        T const* ja,
        hkSimdFloat32* __restrict distOffsetInOut,
        hkSimdFloat32* __restrict rhsOut)
    {
        hkSimdFloat32 linRecoveryDist = (si.m_unitScale * si.m_deltaTime) * linRecovVel;
        hkSimdFloat32 distOffset = *distOffsetInOut;
        hkSimdFloat32 estimRhs;
        if (!reset)
        {
            estimRhs = prevVel * si.m_deltaTime + prevRhs;
        }
        else
        {
            estimRhs = prevRhs;
        }
        hkSimdFloat32 secondOrderThreshold = -hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();

        if (distOffset >= secondOrderThreshold && dist > estimRhs - linRecoveryDist)
        {
            *rhsOut = dist;
        }
        else
        {
            hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            hkSimdFloat32 recoveryDist;
            if (!reset)
            {
                recoveryDist.setMin(expRecovVel * distOffset, linRecoveryDist);
            }
            else
            {
                recoveryDist.setMin(expRecovVel * dist, linRecoveryDist);
                recoveryDist.setMax(zero, recoveryDist);
            }

            hkSimdFloat32 negEstimRhs;
            negEstimRhs.setMin(estimRhs, zero);

            hkSimdFloat32 rhs;
            rhs.setSub(dist, distOffset);
            hkSimdFloat32 secondOrderError = negEstimRhs - rhs;
            rhs.sub(recoveryDist);

            secondOrderError.setSelect(
                secondOrderError.greater(recoveryDist * hkSimdFloat32::getConstant<HK_QUADREAL_2>() + linRecoveryDist),
                secondOrderError,
                zero);

            distOffset.setMax(distOffset + recoveryDist - secondOrderError, dist - recoveryDist);
            distOffset.setMin(distOffset, secondOrderThreshold);
            *distOffsetInOut = distOffset;
            *rhsOut = rhs + secondOrderError;
        }
    }

    template void calcLinearRhs<JacAngular>(
        hknpSolverInfo const& si,
        unsigned char reset,
        hkSimdFloat32 const& linRecovVel,
        hkSimdFloat32 const& expRecovVel,
        hkSimdFloat32 const& dist,
        hkSimdFloat32 const& prevVel,
        hkSimdFloat32 const& prevRhs,
        JacAngular const* ja,
        hkSimdFloat32* __restrict distOffsetInOut,
        hkSimdFloat32* __restrict rhsOut);
}
}   // namespace ns_StreamContactSolver_calcLinearRhs_StreamContactSolver_JacAngular
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1416c8d30
namespace ns_hknpConstraintSolver_iterateAllocateTemps_hknpStreamContactSolver {
struct Node
{
    uint64_t unk00;
    uint64_t unk08;
    Node* next;
    uint64_t unk18;
    uint8_t key;
};

typedef void (*Callback)(Node* node, void* arg);

Node* hknpConstraintSolver_iterateAllocateTemps_hknpStreamContactSolver(Callback callback, Node* node, void* arg)
{
    uint8_t key = node->key;

    while (node != 0)
    {
        if (callback != 0)
            callback(node, arg);

        node = node->next;
        if (node == 0 || node->key != key)
            break;
    }

    return node;
}
}   // namespace ns_hknpConstraintSolver_iterateAllocateTemps_hknpStreamContactSolver

// @f4 0x1416ccc20
#pragma push_macro("g_vectorfConstants")
namespace ns_StreamContactSolver_solveContactNormals_1_0_0_1_1_1 {
#define g_vectorfConstants g_vectorfConstants_2

class hknpCsUint8Reader;
struct hknpSolverVelocity;
struct hknpStreamContactJacobian {
    hkUint8 m_type, m_flags, m_numPoints, m_frictionType, m_modTypes, m_manifoldType, m_clipImpulseFraction,
        m_padding0;
    hkUint32 m_bodyA, m_bodyB, m_solverVelIdA, m_solverVelIdB;
    float m_clipMaxImpulse;
    hkUint32 m_padding1;
    hkVector4f m_normal;
    hkUint16 m_contactPlaneNormal[3], m_padding2;
    void *m_manifoldCache;
};
namespace StreamContactSolver {
struct PairVelocities {
    hkVector4f m_angVelA, m_angVelB, m_linVelA, m_linVelB;
};
struct VelocityAccumulator : PairVelocities {
    hkVector4f m_invMassA, m_invMassB;
    hknpSolverVelocity *m_velA;
    hknpSolverVelocity *m_velB;
    hkSimdFloat32 m_iterSumImpulses;
};
struct ImpulseClipper {
    hkSimdFloat32 maxImpulseThreshold, maxImpulseToAppply;
    float sumUnclipped, sumClipped;
    unsigned wasClipped;
    bool hasModifier, enableSticky;
    hkSimdFloat32 clipImpulse(hkSimdFloat32 impulse) {
        hkSimdFloat32 unclipped = impulse;
        hkSimdFloat32 limit = maxImpulseToAppply;
        wasClipped |= unclipped.isGreater(maxImpulseThreshold);
        hkVector4fComparison exceeds = unclipped.greater(maxImpulseThreshold);
        impulse.m_real = _mm_or_ps(_mm_and_ps(limit.m_real, exceeds.m_mask),
                                   _mm_andnot_ps(exceeds.m_mask, unclipped.m_real));
        hkSimdFloat32 clippedSum, unclippedSum;
        unclippedSum = hkSimdFloat32::fromFloat(sumUnclipped);
        unclippedSum.add(unclipped);
        clippedSum.load<1>(&sumClipped);
        clippedSum.add(impulse);
        unclippedSum.store<1>(&sumUnclipped);
        clippedSum.store<1>(&sumClipped);
        return impulse;
    }
};
struct SolveStateHdr {
    float frictionFraction, firstNormalImpulse;
    float *normalImpulse(int i) { return &firstNormalImpulse + i; }
};
struct ConvergeState {
    hkSimdFloat32 maxDv;
};
struct Stats;
struct JacAngular {
    hkVector4f m_angular[2];
    hkSimdFloat32 getEffMass() const { return m_angular[0].getComponent<3>(); }
};
template <int CLIP>
static __forceinline hkSimdFloat32 clipAndStoreImpulse(ImpulseClipper &clipper, hkSimdFloat32 &impulse,
                                                       hkSimdFloat32 &previous, float *storedImpulse) {
    hkSimdFloat32 lower;
    lower.setZero();
    if (clipper.enableSticky)
        lower = -previous;
    impulse.setMax(lower, impulse);
    if (CLIP) {
        impulse = clipper.clipImpulse(impulse);
    }
    (impulse + previous).store<1>(storedImpulse);
    return impulse;
}
template <int STATIC_B>
static __forceinline void applyImpulseBroadcast(const hkVector4f &normal, const JacAngular &aj,
                                                hkSimdFloat32 impulse, VelocityAccumulator &accum) {
    hkVector4f linVelA = accum.m_linVelA;
    hkVector4f angularVelocityB = accum.m_angVelB;
    hkVector4f scale[2];
    scale[0].setMul(impulse, accum.m_invMassA);
    if (!STATIC_B)
        scale[1].setMul(impulse, accum.m_invMassB);
    hkVector4f linVelB = accum.m_linVelB;
    linVelA.addMul(scale[0].getComponent<3>(), normal);
    accum.m_linVelA = linVelA;
    if (!STATIC_B) {
        linVelB.subMul(scale[1].getComponent<3>(), normal);
        accum.m_linVelB = linVelB;
    }
    accum.m_angVelA.addMul(scale[0], aj.m_angular[0]);
    if (!STATIC_B) {
        scale[1].mul(aj.m_angular[1]);
        scale[1].add(angularVelocityB);
        accum.m_angVelB = scale[1];
    }
    accum.m_iterSumImpulses.add(impulse);
}
template <int, int, int, int, int, int>
void solveContactNormals(hknpCsUint8Reader &, const hknpStreamContactJacobian *, VelocityAccumulator &,
                         ImpulseClipper &, SolveStateHdr *, ConvergeState &, Stats &);

// src: PC_PDB_2019 0x1416ccc20
template <>
void solveContactNormals<1, 0, 0, 1, 1, 1>(hknpCsUint8Reader &reader, const hknpStreamContactJacobian *jh,
                                           VelocityAccumulator &accum, ImpulseClipper &clipper,
                                           SolveStateHdr *state, ConvergeState &converge, Stats &stats) {
    // The variable-length array of angular rows immediately follows the contact header.
    const JacAngular *angular = reinterpret_cast<const JacAngular *>(jh + 1);
    for (int point = 0; point < jh->m_numPoints; ++point, ++angular) {
        enum { AngularA, AngularB, RelativeLinear };
        hkVector4f contributions[3] = {accum.m_angVelA, angular->m_angular[1], accum.m_linVelA};
        contributions[AngularA].mul(angular->m_angular[0]);
        contributions[AngularB].mul(accum.m_angVelB);
        contributions[RelativeLinear].sub(accum.m_linVelB);
        contributions[RelativeLinear].mul(jh->m_normal);
        contributions[AngularA].add(contributions[AngularB]);
        contributions[AngularA].add(contributions[RelativeLinear]);
        hkSimdFloat32 dv = angular->m_angular[1].getComponent<3>() - contributions[AngularA].horizontalAdd<3>();
        converge.maxDv.setMax(converge.maxDv, dv);
        hkSimdFloat32 previous, active;
        previous.load<1>(state->normalImpulse(point));
        active.setMax(previous, dv);
        if (active.isGreaterZero()) {
            hkSimdFloat32 impulse = angular->getEffMass() * dv;
            hkSimdFloat32 applied =
                clipAndStoreImpulse<1>(clipper, impulse, previous, state->normalImpulse(point));
            applyImpulseBroadcast<0>(jh->m_normal, *angular, applied, accum);
        }
    }
}
} // namespace StreamContactSolver
}   // namespace ns_StreamContactSolver_solveContactNormals_1_0_0_1_1_1
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1416ce060
#pragma push_macro("g_vectorfConstants")
namespace ns_StreamContactSolver_solveNormals_1_1_1_1_1 {
#define g_vectorfConstants g_vectorfConstants_2

class hknpCsUint8Reader;
struct hknpSolverVelocity;
struct hknpStreamContactJacobian {
  hkUint8 m_type, m_flags, m_numPoints, m_frictionType, m_modTypes,
      m_manifoldType, m_clipImpulseFraction, m_padding0;
  hkUint32 m_bodyA, m_bodyB, m_solverVelIdA, m_solverVelIdB;
  float m_clipMaxImpulse;
  hkUint32 m_padding1;
  hkVector4f m_normal;
  hkUint16 m_contactPlaneNormal[3], m_padding2;
  void *m_manifoldCache;
};
namespace StreamContactSolver {
struct PairVelocities {
  hkVector4f m_angVelA, m_angVelB, m_linVelA, m_linVelB;
};
struct VelocityAccumulator : PairVelocities {
  hkVector4f m_invMassA, m_invMassB;
  hknpSolverVelocity *m_velA;
  hknpSolverVelocity *m_velB;
  hkSimdFloat32 m_iterSumImpulses;
};
struct ImpulseClipper {
  hkSimdFloat32 maxImpulseThreshold, maxImpulseToAppply;
  float sumUnclipped, sumClipped;
  unsigned wasClipped;
  bool hasModifier, enableSticky;
  hkSimdFloat32 clipImpulse(hkSimdFloat32 impulse) {
    hkSimdFloat32 unclipped = impulse;
    hkSimdFloat32 limit = maxImpulseToAppply;
    wasClipped |= unclipped.isGreater(maxImpulseThreshold);
    hkVector4fComparison exceeds = unclipped.greater(maxImpulseThreshold);
    impulse.m_real = _mm_or_ps(_mm_and_ps(limit.m_real, exceeds.m_mask),
                               _mm_andnot_ps(exceeds.m_mask, unclipped.m_real));
    hkSimdFloat32 clippedSum, unclippedSum;
    unclippedSum = hkSimdFloat32::fromFloat(sumUnclipped);
    unclippedSum.add(unclipped);
    clippedSum.load<1>(&sumClipped);
    clippedSum.add(impulse);
    unclippedSum.store<1>(&sumUnclipped);
    clippedSum.store<1>(&sumClipped);
    return impulse;
  }
};
struct SolveStateHdr {
  float frictionFraction, firstNormalImpulse;
  float *normalImpulse(int i) { return &firstNormalImpulse + i; }
};
struct ConvergeState {
  hkSimdFloat32 maxDv;
};
struct Stats;
struct JacAngular {
  hkVector4f m_angular[2];
  hkSimdFloat32 getEffMass() const { return m_angular[0].getComponent<3>(); }
};
template <int CLIP>
static __forceinline hkSimdFloat32
clipAndStoreImpulse(ImpulseClipper &clipper, hkSimdFloat32 impulse,
                    hkSimdFloat32 previous, float *storedImpulse) {
  hkSimdFloat32 lower;
  lower.setZero();
  if (clipper.enableSticky)
    lower = -previous;
  impulse.setMax(lower, impulse);
  if (CLIP) {
    impulse = clipper.clipImpulse(impulse);
  }
  (impulse + previous).store<1>(storedImpulse);
  return impulse;
}
template <int STATIC_B>
static __forceinline void
applyImpulseBroadscast(const hkVector4f &normal, const JacAngular &aj,
                       hkSimdFloat32 impulse, VelocityAccumulator &accum) {
  hkVector4f scaleA, scaleB;
  scaleA.setMul(impulse, accum.m_invMassA);
  if (!STATIC_B)
    scaleB.setMul(impulse, accum.m_invMassB);
  accum.m_linVelA.addMul(scaleA.getComponent<3>(), normal);
  if (!STATIC_B)
    accum.m_linVelB.subMul(scaleB.getComponent<3>(), normal);
  accum.m_angVelA.addMul(scaleA, aj.m_angular[0]);
  if (!STATIC_B)
    accum.m_angVelB.addMul(scaleB, aj.m_angular[1]);
  accum.m_iterSumImpulses.add(impulse);
}
template <int StaticB, int Normal, int Clip, int Converge, int StatsEnabled>
void solveNormals(hknpCsUint8Reader &, const hknpStreamContactJacobian *,
                  VelocityAccumulator &, ImpulseClipper &, SolveStateHdr *,
                  ConvergeState &, Stats &);

// src: PC_PDB_2019 0x1416ce060
template <>
void solveNormals<1, 1, 1, 1, 1>(hknpCsUint8Reader &reader,
                                 const hknpStreamContactJacobian *header,
                                 VelocityAccumulator &accum,
                                 ImpulseClipper &clipper, SolveStateHdr *state,
                                 ConvergeState &converge, Stats &stats) {
  const JacAngular *aj = reinterpret_cast<const JacAngular *>(header + 1);
  for (int pi = 0; pi < header->m_numPoints; ++pi, ++aj) {
    hkVector4f linear, angularVelocity;
    linear.setMul(header->m_normal, accum.m_linVelA);
    angularVelocity.setMul(accum.m_angVelA, aj->m_angular[0]);
    angularVelocity.add(linear);
    hkSimdFloat32 dv =
        aj->m_angular[1].getComponent<3>() - angularVelocity.horizontalAdd<3>();
    converge.maxDv.setMax(converge.maxDv, dv);
    hkSimdFloat32 previous =
        hkSimdFloat32::fromFloat(*state->normalImpulse(pi));
    hkSimdFloat32 checkdv;
    checkdv.setMax(previous, dv);
    if (checkdv.isGreaterZero()) {
      hkSimdFloat32 impulse = clipAndStoreImpulse<1>(
          clipper, aj->getEffMass() * dv, previous, state->normalImpulse(pi));
      applyImpulseBroadscast<1>(header->m_normal, *aj, impulse, accum);
    }
  }
}
} // namespace StreamContactSolver
}   // namespace ns_StreamContactSolver_solveNormals_1_1_1_1_1
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1416cefb0
#pragma push_macro("g_vectorfConstants")
namespace ns_StreamContactSolver_solvePairNormal_1_1_0_1 {
#define g_vectorfConstants g_vectorfConstants_2

struct hknpSolverVelocity;
struct hknpStreamContactJacobian {
  hkUint8 m_type, m_flags, m_numPoints, m_frictionType, m_modTypes, m_manifoldType,
      m_clipImpulseFraction, m_padding0;
  hkUint32 m_bodyA, m_bodyB, m_solverVelIdA, m_solverVelIdB;
  float m_clipMaxImpulse;
  hkUint32 m_padding1;
  hkVector4f m_normal;
  hkUint16 m_contactPlaneNormal[3], m_padding2;
  void *m_manifoldCache;
};
namespace StreamContactSolver {
struct PairVelocities {
  hkVector4f m_angVelA, m_angVelB, m_linVelA, m_linVelB;
};
struct VelocityAccumulator : PairVelocities {
  hkVector4f m_invMassA, m_invMassB;
  hknpSolverVelocity *m_velA;
  hknpSolverVelocity *m_velB;
  hkSimdFloat32 m_iterSumImpulses;
};
struct ImpulseClipper {
  hkSimdFloat32 maxImpulseThreshold, maxImpulseToAppply;
  float sumUnclipped, sumClipped;
  unsigned wasClipped;
  bool hasModifier, enableSticky;
};
struct SolveStateHdr {
  float frictionFraction, firstNormalImpulse;
  float *normalImpulse(int i) { return &firstNormalImpulse + i; }
};
struct ConvergeState {
  hkSimdFloat32 maxDv;
};
struct Stats;
struct JacAngular {
  hkVector4f m_angular[2];
  hkSimdFloat32 getEffMass() const { return m_angular[0].getComponent<3>(); }
};
static __forceinline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian *header,
                                                     const JacAngular &aj,
                                                     const VelocityAccumulator &accum) {
  hkVector4f linear = accum.m_linVelA;
  linear.mul(header->m_normal);
  hkVector4f angular;
  angular.setMul(accum.m_angVelA, aj.m_angular[0]);
  angular.add(linear);
  return aj.m_angular[1].getComponent<3>() - angular.horizontalAdd<3>();
}
static __forceinline void clipAndStoreImpulse(ImpulseClipper &clipper, hkSimdFloat32 &impulse,
                                                       hkSimdFloat32 old, float *stored) {
  hkSimdFloat32 lower;
  lower.setZero();
  if (clipper.enableSticky)
    lower = -old;
  impulse.setMax(lower, impulse);
  (old + impulse).store<1>(stored);
}
static __forceinline void applyImpulseBroadcast(const hkVector4f &normal, const JacAngular &aj,
                                                 hkSimdFloat32 impulse, VelocityAccumulator &accum) {
  PairVelocities &velocity = accum;
  hkVector4f scaleA;
  scaleA.setMul(impulse, accum.m_invMassA);
  velocity.m_linVelA.addMul(scaleA.getComponent<3>(), normal);
  velocity.m_angVelA.addMul(scaleA, aj.m_angular[0]);
  hkSimdFloat32 sum = accum.m_iterSumImpulses;
  sum.add(impulse);
  accum.m_iterSumImpulses = sum;
}
static __forceinline hkSimdFloat32 calcPairDependency(const JacAngular &aj0, const JacAngular &aj1,
                                                      const VelocityAccumulator &accum) {
  hkVector4f crossMass;
  crossMass.setMul(aj0.m_angular[0], aj1.m_angular[0]);
  crossMass.setW(hkVector4f::getConstant<HK_QUADREAL_1>());
  hkSimdFloat32 coupling = crossMass.dot<4>(accum.m_invMassA);
  return coupling;
}
template <int, int, int, int>
void solvePairNormal(const hknpStreamContactJacobian *header, const JacAngular *aj0, int pi,
                     VelocityAccumulator &accum, ImpulseClipper &clipper, SolveStateHdr *state,
                     ConvergeState &converge, Stats &stats);

// src: PC_PDB_2019 0x1416cefb0
template <>
void solvePairNormal<1, 1, 0, 1>(const hknpStreamContactJacobian *header, const JacAngular *aj0, int pi,
                                VelocityAccumulator &accum, ImpulseClipper &clipper, SolveStateHdr *state,
                                ConvergeState &converge, Stats &stats) {
  hkSimdFloat32 dv0 = calcNormalVelDiff(header, aj0[0], accum);
  converge.maxDv.setMax(converge.maxDv, dv0);
  const JacAngular &second = aj0[1];
  hkSimdFloat32 dv1 = calcNormalVelDiff(header, second, accum);
  converge.maxDv.setMax(converge.maxDv, dv1);
  hkSimdFloat32 old0;
  old0.load<1>(state->normalImpulse(pi));
  hkSimdFloat32 impulse0 = dv0 * aj0[0].getEffMass();
  clipAndStoreImpulse(clipper, impulse0, old0, state->normalImpulse(pi));
  applyImpulseBroadcast(header->m_normal, aj0[0], impulse0, accum);
  dv1.subMul(impulse0, calcPairDependency(aj0[0], second, accum));
  hkSimdFloat32 old1, checkdv1;
  old1.load<1>(state->normalImpulse(pi + 1));
  checkdv1.setMax(old1, dv1);
  if (!checkdv1.isGreaterZero())
    return;
  hkSimdFloat32 impulse1 = dv1 * second.getEffMass();
  clipAndStoreImpulse(clipper, impulse1, old1, state->normalImpulse(pi + 1));
  applyImpulseBroadcast(header->m_normal, second, impulse1, accum);
}
} // namespace StreamContactSolver
}   // namespace ns_StreamContactSolver_solvePairNormal_1_1_0_1
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1416cf310
namespace ns_StreamContactSolver_solvePairNormal_0_1_1_1 {
struct hknpSolverVelocity;
struct hknpStreamContactJacobian {
  hkUint8 m_type, m_flags, m_numPoints, m_frictionType, m_modTypes, m_manifoldType,
      m_clipImpulseFraction, m_padding0;
  hkUint32 m_bodyA, m_bodyB, m_solverVelIdA, m_solverVelIdB;
  float m_clipMaxImpulse;
  hkUint32 m_padding1;
  hkVector4f m_normal;
  hkUint16 m_contactPlaneNormal[3], m_padding2;
  void *m_manifoldCache;
};
namespace StreamContactSolver {
struct PairVelocities {
  hkVector4f m_angVelA, m_angVelB, m_linVelA, m_linVelB;
};
struct VelocityAccumulator : PairVelocities {
  hkVector4f m_invMassA, m_invMassB;
  hknpSolverVelocity *m_velA;
  hknpSolverVelocity *m_velB;
  hkSimdFloat32 m_iterSumImpulses;
};
struct ImpulseClipper {
  hkSimdFloat32 maxImpulseThreshold, maxImpulseToApply;
  float sumUnclipped, sumClipped;
  unsigned wasClipped;
  bool hasModifier, enableSticky;
  hkSimdFloat32 clipImpulse(hkSimdFloat32 unclipped) {
    hkSimdFloat32 impulse;
    const hkSimdFloat32 threshold = maxImpulseThreshold;
    wasClipped |= unclipped.isGreater(threshold);
    hkVector4fComparison exceeds = unclipped.greater(threshold);
    impulse.m_real = _mm_or_ps(_mm_and_ps(exceeds.m_mask, maxImpulseToApply.m_real),
                               _mm_andnot_ps(exceeds.m_mask, unclipped.m_real));
    hkSimdFloat32 clippedSum, unclippedSum;
    unclippedSum = hkSimdFloat32::fromFloat(sumUnclipped);
    unclippedSum.add(unclipped);
    float &limitedTotal = sumClipped;
    clippedSum.load<1>(&limitedTotal);
    clippedSum.add(impulse);
    unclippedSum.store<1>(&sumUnclipped);
    clippedSum.store<1>(&limitedTotal);
    return impulse;
  }
};
struct SolveStateHdr {
  float frictionFraction;
  float normalImpulses[1];
  float *normalImpulse(int i) { return normalImpulses + i; }
};
struct ConvergeState {
  hkSimdFloat32 maxDv;
};
struct Stats;
struct JacAngular {
  hkVector4f m_angular[2];
  hkSimdFloat32 getEffMass() const { return m_angular[0].getComponent<3>(); }
};
static __forceinline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian *header,
                                                     const JacAngular &aj,
                                                     const VelocityAccumulator &accum) {
  hkVector4f linear;
  linear.setSub(accum.m_linVelA, accum.m_linVelB);
  linear.mul(header->m_normal);
  hkVector4f angular;
  angular.setMul(accum.m_angVelA, aj.m_angular[0]);
  angular.addMul(accum.m_angVelB, aj.m_angular[1]);
  angular.add(linear);
  return aj.m_angular[1].getComponent<3>() - angular.horizontalAdd<3>();
}

static __forceinline void clipAndStoreImpulse(ImpulseClipper &clipper, hkSimdFloat32 &impulse,
                                                       const hkSimdFloat32 &old, float *stored) {
  hkSimdFloat32 lower;
  lower.setZero();
  if (clipper.enableSticky)
    lower = -old;
  impulse.setMax(lower, impulse);
  impulse = clipper.clipImpulse(impulse);
  (old + impulse).store<1>(stored);
}

static __forceinline void applyImpulseBroadcast(const hkVector4f &normal, const JacAngular &aj,
                                                 const hkSimdFloat32 &impulse, VelocityAccumulator &accum) {
  PairVelocities &velocity = accum;
  hkVector4f &angularB = accum.m_angVelB;
  hkVector4f scale[2];
  scale[0].setMul(impulse, accum.m_invMassA);
  scale[1].setMul(impulse, accum.m_invMassB);
  velocity.m_linVelA.addMul(scale[0].getComponent<3>(), normal);
  velocity.m_linVelB.subMul(scale[1].getComponent<3>(), normal);
  velocity.m_angVelA.addMul(scale[0], aj.m_angular[0]);
  angularB.addMul(scale[1], aj.m_angular[1]);
  accum.m_iterSumImpulses.setAdd(impulse, accum.m_iterSumImpulses);
}

static __forceinline hkSimdFloat32 calcPairDependency(const JacAngular &aj0, const JacAngular &aj1,
                                                      const VelocityAccumulator &accum) {
  hkVector4f crossMass;
  crossMass.setMul(aj0.m_angular[0], aj1.m_angular[0]);
  // Both dot products use body A. The linear weight is set twice.
  crossMass.setW(hkVector4f::getConstant<HK_QUADREAL_1>());
  crossMass.setW(hkVector4f::getConstant<HK_QUADREAL_1>());
  hkSimdFloat32 coupling = crossMass.dot<4>(accum.m_invMassA);
  coupling.add(crossMass.dot<4>(accum.m_invMassA));
  return coupling;
}
template <int, int, int, int>
void solvePairNormal(const hknpStreamContactJacobian *header, const JacAngular *aj0, int pi,
                     VelocityAccumulator &accum, ImpulseClipper &clipper, SolveStateHdr *state,
                     ConvergeState &converge, Stats &stats);

// src: PC_PDB_2019 0x1416cf310
template <>
void solvePairNormal<0, 1, 1, 1>(const hknpStreamContactJacobian *header, const JacAngular *aj0, int pi,
                                VelocityAccumulator &accum, ImpulseClipper &clipper, SolveStateHdr *state,
                                ConvergeState &converge, Stats &stats) {
  hkSimdFloat32 dv0 = calcNormalVelDiff(header, aj0[0], accum);
  converge.maxDv.setMax(converge.maxDv, dv0);
  hkSimdFloat32 dv1 = calcNormalVelDiff(header, aj0[1], accum);
  converge.maxDv.setMax(converge.maxDv, dv1);
  hkSimdFloat32 old0 = hkSimdFloat32::fromFloat(*state->normalImpulse(pi));
  hkSimdFloat32 impulse0 = dv0 * aj0[0].getEffMass();
  clipAndStoreImpulse(clipper, impulse0, old0, state->normalImpulse(pi));
  applyImpulseBroadcast(header->m_normal, aj0[0], impulse0, accum);
  dv1.subMul(impulse0, calcPairDependency(aj0[0], aj0[1], accum));
  hkSimdFloat32 old1, checkdv1;
  old1.setFromFloat(*state->normalImpulse(pi + 1));
  checkdv1.setMax(old1, dv1);
  if (!checkdv1.isGreaterZero())
    return;
  hkSimdFloat32 impulse1 = dv1 * aj0[1].getEffMass();
  const JacAngular &second = aj0[1];
  clipAndStoreImpulse(clipper, impulse1, old1, state->normalImpulse(pi + 1));
  applyImpulseBroadcast(header->m_normal, second, impulse1, accum);
}
} // namespace StreamContactSolver
}   // namespace ns_StreamContactSolver_solvePairNormal_0_1_1_1

// @f4 0x1416d4980
namespace ns_StreamContactSolver_firePostBuildModifiers {
class hknpSimulationThreadContext;
struct hknpSolverInfo;
struct hknpManifold;
struct hknpCdBodyBase;
struct hknpManifoldCollisionCache;
class hknpModifierManager;

struct hknpStreamContactJacobian
{
	hkUint8 m_flags;
	char pad1[0x17];
	float m_clipMaxImpulse;
};

class hknpModifier
{
public:
	virtual ~hknpModifier();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void postContactJacobianSetup(const hknpSimulationThreadContext& tc, const hknpSolverInfo& solverInfo,
		const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, hknpManifoldCollisionCache* cache,
		const hknpManifold* manifold, hknpStreamContactJacobian* jacobian, int manifoldIndex);
};

class hknpModifierManager
{
public:
	enum FunctionType { FUNCTION_POST_CONTACT_JACOBIAN_SETUP = 1 };

	struct ModifierEntry
	{
		hkUint32 m_enabledFunctions;
		hknpModifier* m_modifier;
	};

	struct ModifierEntries
	{
		hkUint32 m_allEnabledFlags;
		int m_numModifiers;
		ModifierEntry m_entries[16];
		char pad108[8];
	};

	__forceinline bool isFunctionRegistered(FunctionType f, hkUint32 flags) const
	{
		return (m_modifiersPerFunction[f].m_allEnabledFlags & flags) != 0;
	}

	ModifierEntries m_modifiersPerFunction[5];
};

class hknpSimulationThreadContext
{
public:
	char pad0[0x30];
	hknpModifierManager* m_modifierManager;
};

namespace StreamContactSolver
{
	void firePostBuildModifiers(const hknpSimulationThreadContext* tc, const hknpModifierManager* modMan, const hknpSolverInfo& si,
		const hknpManifold* manifold, const hknpCdBodyBase& bodyA, const hknpCdBodyBase& bodyB, hknpStreamContactJacobian* jh,
		hknpManifoldCollisionCache* cache, unsigned int bodyFlags);
}

// src: PC_PDB_2019 0x1416d4980
void StreamContactSolver::firePostBuildModifiers(const hknpSimulationThreadContext* tc, const hknpModifierManager* modMan, const hknpSolverInfo& si,
	const hknpManifold* manifold, const hknpCdBodyBase& bodyA, const hknpCdBodyBase& bodyB, hknpStreamContactJacobian* jh,
	hknpManifoldCollisionCache* cache, unsigned int bodyFlags)
{
	if (modMan->isFunctionRegistered(hknpModifierManager::FUNCTION_POST_CONTACT_JACOBIAN_SETUP, bodyFlags))
	{
		const hknpModifierManager::ModifierEntries& entries = tc->m_modifierManager->m_modifiersPerFunction[hknpModifierManager::FUNCTION_POST_CONTACT_JACOBIAN_SETUP];
		int i = 0;
		do
		{
			const hknpModifierManager::ModifierEntry& entry = entries.m_entries[i];
			if (entry.m_enabledFunctions & bodyFlags)
			{
				entry.m_modifier->postContactJacobianSetup(*tc, si, bodyA, bodyB, cache, manifold, jh, 0);
			}
		} while (++i < entries.m_numModifiers);

		if (jh->m_clipMaxImpulse <= 1.8446726e+019f)
		{
			jh->m_flags &= ~0x08;
		}
	}
}
}   // namespace ns_StreamContactSolver_firePostBuildModifiers

// @f4 0x1416d4a70
namespace ns_StreamContactSolver_firePostSolveModifiers {
class hknpSimulationThreadContext;
struct hknpManifoldCollisionCache;

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;

    hknpBodyId() {}
    hknpBodyId(const hknpBodyId& other) : m_serialAndIndex(other.m_serialAndIndex) {}
    void operator=(const hknpBodyId& other) { m_serialAndIndex = other.m_serialAndIndex; }
};

struct hknpJacobianModifierHeader
{
    hkUint32 m_enabledFlags;
};

extern "C" const int StreamContactSolver_sizeoOfJacFriction_frictionDataSize[];

struct hknpStreamContactJacobian
{
    enum ModifierType
    {
        MOD_POST_SOLVE = 4,
        MOD_POST_SOLVE_CLIPPED = 8,
        MOD_IMPULSE_CLIPPED_EVENT = 16
    };

    hkUint8 m_type;
    hkUint8 m_flags;
    hkUint8 m_numPoints;
    hkUint8 m_frictionType;
    hkUint8 m_modTypes;
    hkUint8 m_manifoldType;
    hkUint8 m_clipImpulseFraction;
    hkUint8 m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    char pad10[0x28];
    hknpManifoldCollisionCache* m_manifoldCache;

    __forceinline const hknpJacobianModifierHeader* getJacModHdr() const
    {
        const int offset = (m_numPoints + 2) * 32 + StreamContactSolver_sizeoOfJacFriction_frictionDataSize[m_frictionType];
        return reinterpret_cast<const hknpJacobianModifierHeader*>(reinterpret_cast<const char*>(this) + offset);
    }
};

class hknpModifier
{
public:
    struct ContactSolverCallbackInput
    {
        const hknpStreamContactJacobian* m_contactJacobian;
        const hknpStreamContactJacobian* m_contactJacobianInMainMemory;
        hknpManifoldCollisionCache* m_collisionCache;
        int m_manifoldIndex;
        hkUint32 m_wasImpulseClipped;
    };

    virtual ~hknpModifier();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void postContactSolve(const hknpSimulationThreadContext& tc,
        const ContactSolverCallbackInput& input, const hkVector4f& contactImpulses, float frictionFraction);
    virtual void postContactSolveImpulseClipped(const hknpSimulationThreadContext& tc,
        const ContactSolverCallbackInput& input, const float& sumUnclipped, const float& sumClipped);
};

class hknpModifierManager
{
public:
    enum FunctionType { FUNCTION_POST_SOLVE = 2, FUNCTION_POST_SOLVE_CLIPPED = 3 };

    struct ModifierEntry
    {
        hkUint32 m_enabledFunctions;
        hknpModifier* m_modifier;
    };

    // Q14: Traverse the entries using the address of each modifier pointer.
    class UniqueIterator
    {
    public:
        __forceinline explicit UniqueIterator(const ModifierEntry& entry) : m_modifier(&entry.m_modifier) {}

        __forceinline hkUint32 getEnabledFlags() const
        {
            const char* member = reinterpret_cast<const char*>(m_modifier);
            const ModifierEntry* entry = reinterpret_cast<const ModifierEntry*>(member - offsetof(ModifierEntry, m_modifier));
            return entry->m_enabledFunctions;
        }

        __forceinline hknpModifier* operator->() const { return *m_modifier; }

        __forceinline void advance()
        {
            const char* member = reinterpret_cast<const char*>(m_modifier);
            m_modifier = reinterpret_cast<hknpModifier* const*>(member + sizeof(ModifierEntry));
        }

    private:
        hknpModifier* const* m_modifier;
    };

    struct ModifierEntries
    {
        hkUint32 m_allEnabledFlags;
        int m_numModifiers;
        ModifierEntry m_entries[8];
    };

    __forceinline bool isFunctionRegistered(FunctionType function, hkUint32 flags) const
    {
        return (getModifierEntries(function).m_allEnabledFlags & flags) != 0;
    }

    __forceinline const ModifierEntries& getModifierEntries(FunctionType function) const
    {
        return function == FUNCTION_POST_SOLVE ? m_postSolveModifiers : m_postSolveClippedModifiers;
    }

    char pad0[0x220];
    ModifierEntries m_postSolveModifiers;
    ModifierEntries m_postSolveClippedModifiers;
};

struct hkCommand
{
    hkUint16 m_sizePaddedTo16;
    hkUint8 m_filterBits;
    hkUint8 m_primaryType;
    hkUint16 m_secondaryType;
};

struct hknpContactImpulseClippedEvent : hkCommand
{
    __forceinline void initialize(hknpBodyId bodyA, hknpBodyId bodyB,
        const hknpModifier::ContactSolverCallbackInput& input)
    {
        m_jacobian = input.m_contactJacobian;
        m_bodyIds[0] = bodyA;
        // Q14: Read the manifold index between the body ID assignments.
        const hkUint8 manifoldIndex = hkUint8(input.m_manifoldIndex);
        m_bodyIds[1] = bodyB;
        m_filterBits = 0;
        m_primaryType = 2;
        m_secondaryType = 3;
        m_manifoldIndex = manifoldIndex;
        m_sizePaddedTo16 = sizeof(*this);
        m_contactSolverType = 0;
    }

    hknpBodyId m_bodyIds[2];
    const hknpStreamContactJacobian* m_jacobian;
    hkUint8 m_manifoldIndex;
    hkUint8 m_contactSolverType;
};

class hkBlockStreamCommandWriter
{
public:
    virtual ~hkBlockStreamCommandWriter();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void exec(const hkCommand& command, int size);
};

class hknpSimulationThreadContext
{
public:
    char pad0[0x30];
    hknpModifierManager* m_modifierManager;
    char pad38[0x368];
    hkBlockStreamCommandWriter* m_commandWriter;

    __forceinline void execCommand(const hkCommand& command, int size) const
    {
        m_commandWriter->exec(command, size);
    }
};

namespace StreamContactSolver
{
    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;
        hkSimdFloat32 maxImpulseToAppply;
        float sumUnclipped;
        float sumClipped;
        hkUint32 wasClipped;
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;
    };

    void firePostSolveModifiers(const hknpSimulationThreadContext& tc, const hknpStreamContactJacobian* jh,
        const hknpStreamContactJacobian* jhInMainMemory, const ImpulseClipper& clipper, const SolveStateHdr* state);
}

// src: PC_PDB_2019 0x1416d4a70
void StreamContactSolver::firePostSolveModifiers(const hknpSimulationThreadContext& tc,
    const hknpStreamContactJacobian* jh, const hknpStreamContactJacobian* jhInMainMemory,
    const ImpulseClipper& clipper, const SolveStateHdr* state)
{
    const hkUint8 modTypes = jh->m_modTypes;
    if (modTypes < hknpStreamContactJacobian::MOD_POST_SOLVE)
        return;

    const hknpJacobianModifierHeader* jmh = jh->getJacModHdr();
    hknpModifier::ContactSolverCallbackInput callbackInput;
    callbackInput.m_contactJacobian = jh;
    callbackInput.m_contactJacobianInMainMemory = jhInMainMemory;
    callbackInput.m_collisionCache = jh->m_manifoldCache;
    callbackInput.m_manifoldIndex = 0;
    callbackInput.m_wasImpulseClipped = clipper.wasClipped;

    if ((modTypes & hknpStreamContactJacobian::MOD_POST_SOLVE_CLIPPED) && callbackInput.m_wasImpulseClipped)
    {
        const hknpModifierManager& manager = *tc.m_modifierManager;
        const hknpModifierManager::FunctionType function = hknpModifierManager::FUNCTION_POST_SOLVE_CLIPPED;
        if (manager.isFunctionRegistered(function, jmh->m_enabledFlags))
        {
            const hknpModifierManager::ModifierEntries& entries = manager.getModifierEntries(function);
            int modifierIndex = 0;
            hknpModifierManager::UniqueIterator uniqueIterator(entries.m_entries[0]);
            do
            {
                const hkUint32 enabledFlags = uniqueIterator.getEnabledFlags();
                if (enabledFlags & jmh->m_enabledFlags)
                {
                    uniqueIterator->postContactSolveImpulseClipped(tc, callbackInput, clipper.sumUnclipped, clipper.sumClipped);
                }
                uniqueIterator.advance();
            } while (++modifierIndex < entries.m_numModifiers);
        }
    }

    if ((jh->m_modTypes & hknpStreamContactJacobian::MOD_IMPULSE_CLIPPED_EVENT)
        && jh->m_manifoldType == 2 && clipper.wasClipped)
    {
        hknpContactImpulseClippedEvent event;
        event.initialize(jh->m_bodyA, jh->m_bodyB, callbackInput);
        tc.execCommand(event, sizeof(event));
    }

    if (jh->m_modTypes & hknpStreamContactJacobian::MOD_POST_SOLVE)
    {
        const hknpModifierManager& manager = *tc.m_modifierManager;
        const hknpModifierManager::FunctionType function = hknpModifierManager::FUNCTION_POST_SOLVE;
        if (manager.isFunctionRegistered(function, jmh->m_enabledFlags))
        {
            hkVector4f contactImpulses;
            contactImpulses.setZero();
            const float* normalImpulses = &state->firstNormalImpulse;
            switch (jh->m_numPoints)
            {
            case 0: break;
            case 1: contactImpulses.load<1>(normalImpulses); break;
            case 2: contactImpulses.load<2>(normalImpulses); break;
            case 3: contactImpulses.load<3>(normalImpulses); break;
            default: contactImpulses.load<4, HK_IO_NATIVE_ALIGNED>(normalImpulses); break;
            }

            const hknpModifierManager::ModifierEntries& entries = manager.getModifierEntries(function);
            int modifierIndex = 0;
            hknpModifierManager::UniqueIterator uniqueIterator(entries.m_entries[0]);
            do
            {
                const hkUint32 enabledFlags = uniqueIterator.getEnabledFlags();
                if (enabledFlags & jmh->m_enabledFlags)
                {
                    uniqueIterator->postContactSolve(tc, callbackInput, contactImpulses, state->frictionFraction);
                }
                uniqueIterator.advance();
            } while (++modifierIndex < entries.m_numModifiers);
        }
    }
}
}   // namespace ns_StreamContactSolver_firePostSolveModifiers

// @f4 0x1416d4f70
namespace ns_StreamContactSolver_getJacCrossGridTarget {
class hknpCsContactJacGrid;
class hknpCsContactJacWriter;
class hknpSimulationThreadContext;
struct hknpStreamContactJacobian;
namespace StreamContactSolver { void getJacCrossGridTarget(hknpSimulationThreadContext * tc, hknpStreamContactJacobian const * jh, hknpCsContactJacWriter * fixedWriter, hknpCsContactJacGrid * fixedGrid, hknpCsContactJacWriter * movingWriter, hknpCsContactJacGrid * movingGrid, hknpCsContactJacWriter *& writer, hknpCsContactJacGrid *& grid, int & linkIdx); }

extern uint8_t hknpSpaceSplitter_s_cellPairToLinkIdlookup;

// src: PC_PDB_2019 0x1416d4f70
void StreamContactSolver::getJacCrossGridTarget(hknpSimulationThreadContext * tc, hknpStreamContactJacobian const * jh, hknpCsContactJacWriter * fixedWriter, hknpCsContactJacGrid * fixedGrid, hknpCsContactJacWriter * movingWriter, hknpCsContactJacGrid * movingGrid, hknpCsContactJacWriter *& writer, hknpCsContactJacGrid *& grid, int & linkIdx)
{
    uint8_t * a1 = (uint8_t *)tc;
    uint8_t * a2 = (uint8_t *)jh;
    uint8_t * a3 = (uint8_t *)fixedWriter;
    uint8_t * a4 = (uint8_t *)fixedGrid;
    uint8_t * a5 = (uint8_t *)movingWriter;
    uint8_t * a6 = (uint8_t *)movingGrid;
    uint8_t ** a7 = (uint8_t **)&writer;
    uint8_t ** a8 = (uint8_t **)&grid;
    int * a9 = (int *)&linkIdx;
    uint32_t v1;
    uint32_t v2;
    int64_t v3;
    int64_t v4;

    v3 = *(int64_t *)(*(int64_t *)a1 + 0xe0);
    v4 = *(int64_t *)(*(int64_t *)a1 + 0x20);
    v1 = *(uint8_t *)((int64_t)*(int *)(v4 + 0x68 + (int64_t)*(int *)(a2 + 8) * 0x90) * 0x80 + 0x3e + v3);
    v2 = *(uint8_t *)((int64_t)*(int *)(v4 + 0x68 + (int64_t)*(int *)(a2 + 0xc) * 0x90) * 0x80 + 0x3e + v3);
    *a7 = a3;
    *a8 = a4;
    if (v1 != 0xff) {
        if (v2 == 0xff) {
            *a9 = (uint32_t)v1;
            return;
        }
        *a7 = a5;
        *a8 = a6;
        v2 = (&hknpSpaceSplitter_s_cellPairToLinkIdlookup)[(uint64_t)(v2 + 1 & 0xff) * 0x11 + (uint64_t)(v1 + 1 & 0xff)];
    }
    *a9 = (uint32_t)v2;
    return;
}
}   // namespace ns_StreamContactSolver_getJacCrossGridTarget

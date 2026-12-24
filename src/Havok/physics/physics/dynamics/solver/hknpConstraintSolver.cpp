// Functions of Havok/physics/physics/dynamics/solver/hknpConstraintSolver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <new>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141764bd0
namespace ns_hknpSolverStep_init {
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

struct hknpSolverStep
{
    // Flag values; the names are guesses from how init sets them.
    enum
    {
        FIRST_STEP = 1,
        LAST_STEP = 2
    };

    void init(const hknpSolverInfo& solverInfo, int iStep, int iMicroStep);

    hkPadSpu<int> m_currentStep;
    hkSimdFloat32 m_intregratePositionFactor;
    hkPadSpu<int> m_flags;
};

// src: PC_PDB_2019 0x141764bd0
void hknpSolverStep::init(const hknpSolverInfo& solverInfo, int iStep, int iMicroStep)
{
    hkSimdFloat32 step;
    step.setFromInt32(iStep);
    m_currentStep = iStep;
    m_intregratePositionFactor = solverInfo.m_integrateVelocityFactor.getComponent<0>() * step + hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    m_flags = 0;
    m_flags |= (iStep == 0 && iMicroStep == 0) ? FIRST_STEP : 0;
    m_flags |= (iStep == solverInfo.m_numSteps - 1 && iMicroStep == solverInfo.m_numMicroSteps - 1) ? LAST_STEP : 0;
}
}   // namespace ns_hknpSolverStep_init

// @f4 0x141764c50
namespace ns_hknpConstraintSolver_allocateTemps {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hknpCsUint8Writer;

struct hknpCsJacRange
{
    uint8_t unknown000[0x10];
    hknpCsJacRange* unknown010;
    uint8_t unknown018[0x8];
    uint8_t unknown020;
};

struct hknpConstraintSolver
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual hknpCsJacRange* allocateTemps(hknpCsJacRange* jacRange, hknpCsUint8Writer** writers);
};

hknpCsJacRange* hknpConstraintSolver_allocateTemps(hknpConstraintSolver* object, hknpCsJacRange* jacRange, hknpCsUint8Writer** writers)
{
    uint8_t value = jacRange->unknown020;
    hknpCsJacRange* next = jacRange;
    do
    {
        next = next->unknown010;
    } while (next != NULL && next->unknown020 == value);
    return next;
}
}   // namespace ns_hknpConstraintSolver_allocateTemps

// @f4 0x141764c70
namespace ns_hknpConstraintSolver_solveJacobians {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hknpSimulationThreadContext;
struct hknpSolverStepInfo;
struct hknpSolverStep;
struct hknpSolverVelocity;
struct hknpIdxRange;

struct hknpCsJacRange
{
    uint8_t unknown000[0x10];
    const hknpCsJacRange* unknown010;
    uint8_t unknown018[0x8];
    uint8_t unknown020;
};

struct hknpConstraintSolver
{
    uint8_t unknown000[0x10];
};

const hknpCsJacRange* hknpConstraintSolver_solveJacobians(hknpConstraintSolver* object, const hknpSimulationThreadContext& tl, const hknpSolverStepInfo& stepInfo, const hknpSolverStep& solverStep, const hknpCsJacRange* jacRange, hknpSolverVelocity* solverVelA, hknpSolverVelocity* solverVelB, const hknpIdxRange& motionEntryA, const hknpIdxRange& motionEntryB)
{
    uint8_t type = jacRange->unknown020;
    const hknpCsJacRange* current = jacRange;
    do
    {
        current = current->unknown010;
    } while (current != nullptr && current->unknown020 == type);
    return current;
}
}   // namespace ns_hknpConstraintSolver_solveJacobians

// @f4 0x141764c90
namespace ns_hknpConstraintSolver_iterateAllocateTemps_void_void_void_hknpCsJacRange_hknpCsUint8Writer {
struct Node
{
    uint64_t unk00;
    uint64_t unk08;
    Node* next;
    uint64_t unk18;
    uint8_t key;
};

typedef void (*Callback)(Node* node, void* arg);

Node* hknpConstraintSolver_iterateAllocateTemps_void_void_void_hknpCsJacRange_hknpCsUint8Writer(Callback callback, Node* node, void* arg)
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
}   // namespace ns_hknpConstraintSolver_iterateAllocateTemps_void_void_void_hknpCsJacRange_hknpCsUint8Writer

// @f4 0x141764cf0
namespace ns_hknpConstraintSolver_iterateSolveJacobians_hknpConstraintSolver {
typedef uint64_t vfunc_t(...);

uint8_t * hknpConstraintSolver_iterateSolveJacobians_hknpConstraintSolver(vfunc_t *a1,uint8_t *a2,uint8_t *a3, uint8_t *a4,uint8_t *a5,uint8_t *a6, uint8_t *a7,uint8_t *a8,uint8_t *a9)
{
    uint8_t v1;

    v1 = a5[0x20];
    do {
        if (a1 != (vfunc_t *)0x0) {
            (*(vfunc_t *)(a1))(a2,a3,a4,a5,a6,a7,a8,a9);
        }
        a5 = *(uint8_t **)(a5 + 0x10);
    } while ((a5 != (uint8_t *)0x0) && (a5[0x20] == v1));
    return a5;
}
}   // namespace ns_hknpConstraintSolver_iterateSolveJacobians_hknpConstraintSolver

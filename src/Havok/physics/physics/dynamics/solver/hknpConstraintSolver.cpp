// Functions of Havok/physics/physics/dynamics/solver/hknpConstraintSolver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hknpSolverInfo.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <new>
#include <intrin.h>
#include <xmmintrin.h>
#include "fields/hknpCsJacRange.h"

// @f4 0x141764bd0
namespace ns_hknpSolverStep_init {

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
    hknpCsJacRange* m_next;
    uint8_t deleteThisReferencedObject[0x8];
    uint8_t m_solverId;
};

struct hknpConstraintSolver
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual hknpCsJacRange* allocateTemps(hknpCsJacRange* jacRange, hknpCsUint8Writer** writers);
};

hknpCsJacRange* hknpConstraintSolver_allocateTemps(hknpConstraintSolver* object, hknpCsJacRange* jacRange, hknpCsUint8Writer** writers)
{
    uint8_t value = jacRange->m_solverId;
    hknpCsJacRange* next = jacRange;
    do
    {
        next = next->m_next;
    } while (next != NULL && next->m_solverId == value);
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
    const hknpCsJacRange* m_next;
    uint8_t unknown018[0x8];
    uint8_t m_solverId;
};

struct hknpConstraintSolver
{
    uint8_t unknown000[0x10];
};

const hknpCsJacRange* hknpConstraintSolver_solveJacobians(hknpConstraintSolver* object, const hknpSimulationThreadContext& tl, const hknpSolverStepInfo& stepInfo, const hknpSolverStep& solverStep, const hknpCsJacRange* jacRange, hknpSolverVelocity* solverVelA, hknpSolverVelocity* solverVelB, const hknpIdxRange& motionEntryA, const hknpIdxRange& motionEntryB)
{
    uint8_t type = jacRange->m_solverId;
    const hknpCsJacRange* current = jacRange;
    do
    {
        current = current->m_next;
    } while (current != nullptr && current->m_solverId == type);
    return current;
}
}   // namespace ns_hknpConstraintSolver_solveJacobians

// @f4 0x141764c90
namespace ns_hknpConstraintSolver_iterateAllocateTemps {
struct Node
{
    uint64_t unk00;
    uint64_t unk08;
    Node* next;
    uint64_t unk18;
    uint8_t key;
};

typedef void (*Callback)(Node* node, void* arg);

Node* hknpConstraintSolver_iterateAllocateTemps(Callback callback, Node* node, void* arg)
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
}   // namespace ns_hknpConstraintSolver_iterateAllocateTemps

// @f4 0x141764cf0
namespace ns_hknpConstraintSolver_iterateSolveJacobians {
typedef uint64_t vfunc_t(...);

uint8_t * hknpConstraintSolver_iterateSolveJacobians(vfunc_t *impl,uint8_t *tl,uint8_t *stepInfo, uint8_t *solverStep,uint8_t *jacRange_,uint8_t *solverVelA, uint8_t *solverVelB,uint8_t *motionEntryA,uint8_t *motionEntryB)
{
    uint8_t v1;

    v1 = jacRange_[0x20];
    do {
        if (impl != (vfunc_t *)0x0) {
            (*(vfunc_t *)(impl))(tl,stepInfo,solverStep,jacRange_,solverVelA,solverVelB,motionEntryA,motionEntryB);
        }
        jacRange_ = *(uint8_t * *)&((fields::hknpCsJacRange *)jacRange_)->m_next;
    } while ((jacRange_ != (uint8_t *)0x0) && (jacRange_[0x20] == v1));
    return jacRange_;
}
}   // namespace ns_hknpConstraintSolver_iterateSolveJacobians

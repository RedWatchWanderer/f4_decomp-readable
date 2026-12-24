// Functions of Havok/physics/internal/dynamics/solver/constraintatom/hknpConstraintAtomSolver in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1417a0db0
namespace ns_hknpConstraintAtomSolver_setupConstraints {
extern void hknpConstraintAtomSolverSetup_buildJacobiansSt(uint64_t, uint64_t, uint64_t, uint32_t, uint64_t, uint64_t, uint64_t);

void hknpConstraintAtomSolver_setupConstraints(uint64_t argument1,int64_t *argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5)
{
  int64_t value1;

  value1 = *argument2;
  hknpConstraintAtomSolverSetup_buildJacobiansSt((uint64_t)(value1), (uint64_t)(value1 + 0x330), (uint64_t)(*(uint64_t *)(value1 + 0x128)), (uint32_t)(*(int *)(value1 + 0x148) + 1), (uint64_t)(argument3), (uint64_t)(argument4), (uint64_t)(argument5));
  return;
}
}   // namespace ns_hknpConstraintAtomSolver_setupConstraints

// @f4 0x1417a0e00
namespace ns_hknpConstraintAtomSolver_solveJacobians {
struct hknpSimulationThreadContext;
struct hknpSolverStep;
struct hknpSolverInfo;

// src: PC_PDB_2019 0x1417a0e00
struct hknpConstraintAtomSolver
{
    virtual const void* solveJacobians(const hknpSimulationThreadContext& tl, const void* stepInfo,
                                       const hknpSolverStep& solverStep, const void* jacRange, void* solverVelA,
                                       void* solverVelB, const void* motionEntryA, const void* motionEntryB) const;
};

// src: PDB 1.10.155
struct hknpSolverSumVelocity
{
    float m_linear[3];
    float m_angular[3];
    float m_extra[2];
};

// src: PDB 1.10.155 (hkBlockStreamBase::Range)
struct hkBlockStreamRange
{
    void* m_startBlock;
    int m_startByteLocation;
    int m_numElements;
};

// src: PDB 1.10.155
struct hknpCsJacRange
{
    void* m_startBlock;
    int m_startByteLocation;
    int m_numElements;
    hknpCsJacRange* m_next;
    void* m_reserved;
    unsigned char m_solverId;
    char m_pad[15];
    hkBlockStreamRange m_tempsRange;
};

// src: PDB 1.10.155
struct hknpIdxRange
{
    int m_start;
    int m_size;
};

// src: PDB 1.10.155
struct hknpSolverStepInfo
{
    char m_pad00[0x28];
    const hknpSolverInfo* m_solverInfo;
    char m_pad30[0x58];
    const hknpSolverSumVelocity* m_solverSumVelocities;
};

extern "C"
{
    extern unsigned char HK_flyingcolors_newphysics_hknpConstraintAtomSolver;
    void hknpCheckKeycode_hknpInternal(hknpConstraintAtomSolver* self);
    void hknpProcessFlyingColors_hknpInternal(unsigned char* flag);
    const hknpCsJacRange* hknpConstraintAtomSolver_solveJacobiansImpl(const hknpSimulationThreadContext* tl, const hknpSolverInfo* solverInfo,
                                        const hknpSolverStep* solverStep, const hknpCsJacRange* jacRange,
                                        const hkBlockStreamRange* tempsRange,
                                        const hknpSolverSumVelocity* sumVelocitiesA, void* solverVelA,
                                        const hknpSolverSumVelocity* sumVelocitiesB, void* solverVelB);
    void hknpConstraintAtomSolver_solveJacobians_Impl_solveJacobians();
}

const void* hknpConstraintAtomSolver::solveJacobians(const hknpSimulationThreadContext& tl, const void* stepInfo,
                                                    const hknpSolverStep& solverStep, const void* jacRange,
                                                    void* solverVelA, void* solverVelB,
                                                    const void* motionEntryA, const void* motionEntryB) const
{
    if (HK_flyingcolors_newphysics_hknpConstraintAtomSolver == 0)
    {
        hknpCheckKeycode_hknpInternal(const_cast<hknpConstraintAtomSolver*>(this));
        hknpProcessFlyingColors_hknpInternal(&HK_flyingcolors_newphysics_hknpConstraintAtomSolver);
        if (HK_flyingcolors_newphysics_hknpConstraintAtomSolver == 0)
            return nullptr;
    }

    const hknpSolverStepInfo* info = static_cast<const hknpSolverStepInfo*>(stepInfo);
    const hknpIdxRange* entryA = static_cast<const hknpIdxRange*>(motionEntryA);
    const hknpIdxRange* entryB = static_cast<const hknpIdxRange*>(motionEntryB);
    const hknpCsJacRange* range = static_cast<const hknpCsJacRange*>(jacRange);
    unsigned char solverId = range->m_solverId;
    do
    {
        if (&hknpConstraintAtomSolver_solveJacobians_Impl_solveJacobians != nullptr)
        {
            hknpConstraintAtomSolver_solveJacobiansImpl(&tl, info->m_solverInfo, &solverStep, range, &range->m_tempsRange,
                          &info->m_solverSumVelocities[entryA->m_start], solverVelA,
                          &info->m_solverSumVelocities[entryB->m_start], solverVelB);
        }
        range = range->m_next;
    } while (range != nullptr && range->m_solverId == solverId);
    return range;
}
}   // namespace ns_hknpConstraintAtomSolver_solveJacobians

// @f4 0x1417a5ca0
namespace ns_hknpAtomSolverFunctions_solveDeformableAngConstraintNpStub {
extern void hknpAtomSolverFunctions_getFuturePositions(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void hknpAtomSolverFunctions_solveDeformableAngConstraint(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hknpAtomSolverFunctions_solveDeformableAngConstraintNpStub(uint64_t argument1,uint64_t argument2,int64_t argument3,uint64_t argument4, uint64_t argument5,uint64_t argument6)
{
  uint8_t buffer48 [32];
  uint8_t buffer28 [32];

  hknpAtomSolverFunctions_getFuturePositions((uint64_t)(argument1), (uint64_t)(argument4), (uint64_t)(argument3 + 0x80), (uint64_t)(argument3 + 0xa0), (uint64_t)(argument5), (uint64_t)(argument3 + 0x90), (uint64_t)(argument3 + 0xb0), (uint64_t)(buffer28), (uint64_t)(buffer48));
  hknpAtomSolverFunctions_solveDeformableAngConstraint((uint64_t)(buffer28), (uint64_t)(buffer48), (uint64_t)(argument3), (uint64_t)(argument4), (uint64_t)(argument5), (uint64_t)(argument6));
  return;
}
}   // namespace ns_hknpAtomSolverFunctions_solveDeformableAngConstraintNpStub

// @f4 0x1417a6440
namespace ns_hknpAtomSolverFunctions_solveDeformableLinConstraintNpStub {
extern void hknpAtomSolverFunctions_getFuturePositions(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void hknpAtomSolverFunctions_solveDeformableLinConstraint(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hknpAtomSolverFunctions_solveDeformableLinConstraintNpStub(uint64_t argument1,uint64_t argument2,int64_t argument3,uint64_t argument4, uint64_t argument5,uint64_t argument6)
{
  uint8_t buffer48 [32];
  uint8_t buffer28 [32];

  hknpAtomSolverFunctions_getFuturePositions((uint64_t)(argument1), (uint64_t)(argument4), (uint64_t)(argument3 + 0x80), (uint64_t)(argument3 + 0xa0), (uint64_t)(argument5), (uint64_t)(argument3 + 0x90), (uint64_t)(argument3 + 0xb0), (uint64_t)(buffer28), (uint64_t)(buffer48));
  hknpAtomSolverFunctions_solveDeformableLinConstraint((uint64_t)(buffer28), (uint64_t)(buffer48), (uint64_t)(argument3), (uint64_t)(argument4), (uint64_t)(argument5), (uint64_t)(argument6));
  return;
}
}   // namespace ns_hknpAtomSolverFunctions_solveDeformableLinConstraintNpStub

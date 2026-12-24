// Functions of Havok/physics/physics/dynamics/simulation/multithreaded/hknpMultithreadedSimulation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <windows.h>
#include <new>

// @f4 0x141778ef0
namespace ns_hknpMultithreadedSimulation_ctor {
class hknpConstraintAtomSolverSetup
{
public:
    struct ConstraintStates
    {
        ConstraintStates() throw();
        char data[24];
    };
    struct ConstraintGroups
    {
        ConstraintGroups() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
        void* m_data;
        int m_size;
        int m_capacityAndFlags;
    };
};

template <class T>
struct hkBlockStream
{
    hkBlockStream() throw() : m_blocks(m_inplace), m_numBlocks(0), m_capacityAndFlags(0x80000018) {}
    char m_pad[0x20];
    void** m_blocks;                    // +0x20
    int m_numBlocks;                    // +0x28
    int m_capacityAndFlags;             // +0x2c
    char m_pad30[0x10];
    void* m_inplace[24];                // +0x40
};

class hknpSolverData;
class hknpPrepareNarrowPhaseTask;
class hknpNarrowPhaseTask;
class hknpPrepare2ndRoundNarrowPhaseTask;
class hknpPrepareConstraintsTask;
class hknpBuildConstraintJacobiansTask;
class hknpSolverTask;
struct hknpBodyIdPair;

template <class T>
struct hkRefPtr
{
    hkRefPtr() : m_pntr(0) {}
    T* m_pntr;
};

class hknpSimulation
{
public:
    virtual ~hknpSimulation();
};

class hknpMultithreadedSimulation : public hknpSimulation
{
public:
    hknpMultithreadedSimulation() throw();

    int m_nextStage;                                                        // 0x08
    hkBlockStream<hknpBodyIdPair> m_newBroadPhasePairs;                     // 0x10
    hknpConstraintAtomSolverSetup::ConstraintStates m_constraintStates;     // 0x110
    hknpConstraintAtomSolverSetup::ConstraintGroups m_activeConstraintGroups;       // 0x128
    hknpConstraintAtomSolverSetup::ConstraintGroups m_reactivatedConstraintGroups;  // 0x138
    char pad148[8];
    hknpSolverData* m_solverData;                                           // 0x150
    hkRefPtr<hknpPrepareNarrowPhaseTask> m_prepareNarrowPhaseTask;          // 0x158
    hkRefPtr<hknpNarrowPhaseTask> m_narrowPhaseTask;
    hkRefPtr<hknpPrepare2ndRoundNarrowPhaseTask> m_prepare2ndRoundNarrowPhaseTask;
    hkRefPtr<hknpNarrowPhaseTask> m_2ndRoundNarrowPhaseTask;
    hkRefPtr<hknpPrepareConstraintsTask> m_prepareConstraintsTask;
    hkRefPtr<hknpBuildConstraintJacobiansTask> m_buildConstraintsTask;
    hkRefPtr<hknpBuildConstraintJacobiansTask> m_2ndRoundBuildConstraintsTask;
    hkRefPtr<hknpSolverTask> m_solverTask;                                  // 0x190
};

// src: PC_PDB_2019 0x141778ef0
hknpMultithreadedSimulation::hknpMultithreadedSimulation() throw()
    : m_nextStage(0)
{
}
}   // namespace ns_hknpMultithreadedSimulation_ctor

// @f4 0x141778fb0
namespace ns_hknpMultithreadedSimulation_collide {
// src: PC_PDB_2019 0x141778fb0

class hknpSimulationThreadContext;
class hknpSolverData;

class hknpSimulationContext
{
public:
    hknpSimulationThreadContext* getThreadContext();
};

class hknpMultithreadedSimulation
{
public:
    virtual void collide(hknpSimulationContext& simulationContext, hknpSolverData*& solverDataOut);

protected:
    hknpSolverData* collideStage1(hknpSimulationThreadContext const& threadContext, hknpSimulationContext& simulationContext);
    hknpSolverData* collideStage2(hknpSimulationThreadContext const& threadContext, hknpSimulationContext& simulationContext);
    hknpSolverData* collideStage3(hknpSimulationThreadContext const& threadContext, hknpSimulationContext& simulationContext);

    int m_collideStage;
};

void hknpMultithreadedSimulation::collide(hknpSimulationContext& simulationContext, hknpSolverData*& solverDataOut)
{
    hknpSimulationThreadContext* pThreadContext = simulationContext.getThreadContext();

    hknpSolverData* pSolverData = nullptr;

    switch (m_collideStage)
    {
    case 0:
        pSolverData = collideStage1(*pThreadContext, simulationContext);
        break;

    case 1:
        pSolverData = collideStage2(*pThreadContext, simulationContext);
        break;

    case 2:
        pSolverData = collideStage3(*pThreadContext, simulationContext);
        break;

    default:
        return;
    }

    if (pSolverData)
        solverDataOut = pSolverData;
}
}   // namespace ns_hknpMultithreadedSimulation_collide

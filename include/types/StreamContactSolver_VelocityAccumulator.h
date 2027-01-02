// StreamContactSolver::VelocityAccumulator: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "types/StreamContactSolver_PairVelocities.h"
#include "types/hkVector4f.h"
#include "types/hkSimdFloat32.h"

class hknpSolverVelocity;

namespace StreamContactSolver {
struct VelocityAccumulator : public StreamContactSolver::PairVelocities
{
public:
    hkVector4f m_invMassA;   // 0x40
    hkVector4f m_invMassB;   // 0x50
    hknpSolverVelocity * m_velA;   // 0x60
    hknpSolverVelocity * m_velB;   // 0x68
    hkSimdFloat32 m_iterSumImpulses;   // 0x70
};   // size 0x80
}

static_assert(sizeof(StreamContactSolver::VelocityAccumulator) == 0x80, "sizeof(StreamContactSolver::VelocityAccumulator)");
static_assert(offsetof(StreamContactSolver::VelocityAccumulator, m_invMassA) == 0x40, "offsetof(StreamContactSolver::VelocityAccumulator, m_invMassA)");
static_assert(offsetof(StreamContactSolver::VelocityAccumulator, m_invMassB) == 0x50, "offsetof(StreamContactSolver::VelocityAccumulator, m_invMassB)");
static_assert(offsetof(StreamContactSolver::VelocityAccumulator, m_velA) == 0x60, "offsetof(StreamContactSolver::VelocityAccumulator, m_velA)");
static_assert(offsetof(StreamContactSolver::VelocityAccumulator, m_velB) == 0x68, "offsetof(StreamContactSolver::VelocityAccumulator, m_velB)");
static_assert(offsetof(StreamContactSolver::VelocityAccumulator, m_iterSumImpulses) == 0x70, "offsetof(StreamContactSolver::VelocityAccumulator, m_iterSumImpulses)");

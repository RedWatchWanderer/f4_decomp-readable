// StreamContactSolver::PairVelocities: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"



namespace StreamContactSolver {
struct PairVelocities
{
public:
    hkVector4f m_angVelA;   // 0x0
    hkVector4f m_angVelB;   // 0x10
    hkVector4f m_linVelA;   // 0x20
    hkVector4f m_linVelB;   // 0x30
};   // size 0x40
}

static_assert(sizeof(StreamContactSolver::PairVelocities) == 0x40, "sizeof(StreamContactSolver::PairVelocities)");
static_assert(offsetof(StreamContactSolver::PairVelocities, m_angVelA) == 0x0, "offsetof(StreamContactSolver::PairVelocities, m_angVelA)");
static_assert(offsetof(StreamContactSolver::PairVelocities, m_angVelB) == 0x10, "offsetof(StreamContactSolver::PairVelocities, m_angVelB)");
static_assert(offsetof(StreamContactSolver::PairVelocities, m_linVelA) == 0x20, "offsetof(StreamContactSolver::PairVelocities, m_linVelA)");
static_assert(offsetof(StreamContactSolver::PairVelocities, m_linVelB) == 0x30, "offsetof(StreamContactSolver::PairVelocities, m_linVelB)");

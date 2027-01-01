// hknpWorld: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/hknpBodyManager.h"
#include "layout/hknpConstraintManager.h"
#include "layout/hknpMotionManager.h"
#include "layout/hknpSolverInfo.h"
#include "layout/hknpThreadSafetyCheck.h"
#include "layout/hknpWorldSignals.h"

namespace layout {
struct hknpWorld
{
    char pad00[0x10];
    hknpBodyManager m_bodyManager;   // 0x10
    hknpMotionManager m_motionManager;   // 0xd8
    hknpConstraintManager m_constraintManager;   // 0x120
    char pad150[0x1e0];
    hknpSolverInfo m_solverInfo;   // 0x330
    char pad470[0x40];
    hknpWorldSignals m_signals;   // 0x4b0
    char pad598[0xf8];
    hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
    char pad6c8[0x8];
};   // 0x6d0
}

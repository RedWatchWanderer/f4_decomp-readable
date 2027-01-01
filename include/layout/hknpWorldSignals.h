// hknpWorldSignals: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/hknpWorldSignals_ConstraintDisabledSignal.h"
#include "layout/hknpWorldSignals_PostSolveSignal.h"
#include "layout/hknpWorldSignals_PreCollideSignal.h"

namespace layout {
struct hknpWorldSignals
{
    char pad00[0xb8];
    hknpWorldSignals_ConstraintDisabledSignal m_constraintDisabled;   // 0xb8
    char padc0[0x8];
    hknpWorldSignals_PreCollideSignal m_preCollide;   // 0xc8
    char padd0[0x10];
    hknpWorldSignals_PostSolveSignal m_postSolve;   // 0xe0
};   // 0xe8
}

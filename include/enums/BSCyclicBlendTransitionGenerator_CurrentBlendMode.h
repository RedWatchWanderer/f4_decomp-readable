// BSCyclicBlendTransitionGenerator::CurrentBlendMode
// src: PC_PDB_2019
#pragma once

namespace BSCyclicBlendTransitionGenerator_CurrentBlendMode
{
    enum CurrentBlendMode
    {
        MODE_INACTIVE = -1,
        MODE_DEFAULT,
        MODE_FROZEN,
        MODE_BLENDING,
        MODE_WAITINGFORBLENDING,
        MODE_LOCKED,
        MODE_LOCKED_WAITINGFORBLENDING,
    };
}

// ActorMagicCaster::Flags
// src: PC_PDB_2019
#pragma once

namespace ActorMagicCaster_Flags
{
    enum Flags
    {
        DUAL_CAST = 1,
        SKIP_CHECK_CAST,
        START_CLONE_TASK = 4,
        CASTING_ART_ATTACHED = 8,
        CHECK_DEFERRED_INTERRUPT = 16,
        DEFER_INTERRUPT = 32,
    };
}

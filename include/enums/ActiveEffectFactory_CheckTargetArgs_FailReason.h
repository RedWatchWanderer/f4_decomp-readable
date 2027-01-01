// ActiveEffectFactory::CheckTargetArgs::FailReason
// src: PC_PDB_2019
#pragma once

namespace ActiveEffectFactory
{
    namespace CheckTargetArgs_FailReason
    {
        enum FailReason
        {
            CTFR_OK,
            CTFR_UNKNOWN,
            CTFR_TARGET_LEVEL_TOO_HIGH,
        };
    }
}

// Explosion::Flags
// src: PC_PDB_2019
#pragma once

namespace Explosion_Flags
{
    enum Flags
    {
        DECALS_PLACED = 1,
        TARGETS_FOUND,
        TARGETS_PROCESSED = 4,
        FORCES_APPLIED = 8,
        IGNORE_IS_SWAP = 16,
        UNDERWATER = 32,
        INITIALIZED = 64,
        NON_HOSTILE = 128,
        WATER_TEST_DONE = 256,
        SOUND_TEST_DONE = 512,
    };
}

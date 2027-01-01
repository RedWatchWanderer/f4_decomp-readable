#pragma once
#include "f4_common.h"

class EffectSetting {
public:
    // src: PC_PDB_2019
    enum EffectFlag
    {
        HOSTILE = 1,
        RECOVER,
        DETRIMENTAL = 4,
        SNAP_TO_NAVMESH = 8,
        NO_HIT_EVENT = 16,
        DYNAMIC_RESTART = 32,
        DISPEL_SAME_KEYWORD = 256,
        NO_DURATION = 512,
        NO_MAGNITUDE = 1024,
        NO_AREA = 2048,
        PERSIST = 4096,
        CREATE_SPELLMAKING = 8192,
        GORY_VISUALS = 16384,
        HIDDEN = 32768,
        NO_RECAST = 0x20000,
        USE_ASSOCIATED_WEAPON = 0x40000,
        DIFFICULTY_AFFECTS_MAGNITUDE = 0x80000,
        DIFFICULTY_AFFECTS_DURATION = 0x100000,
        POWER_AFFECTS_MAGNITUDE = 0x200000,
        POWER_AFFECTS_DURATION = 0x400000,
        DISABLED = 0x1000000,
        BARRIER_EFFECT = 0x2000000,
        PAINLESS = 0x4000000,
        NO_HIT_EFFECT = 0x8000000,
        NO_DEATH_DISPEL = 0x10000000,
        HAVOK_EXPLOSION = 0x20000000,
        ACCUMULATE = 0x40000000,
    };

    unsigned char precedingData[0x70];
    struct EffectSettingData {
        unsigned char precedingArchetype[0x60];
        int archetype;
    } data;
};

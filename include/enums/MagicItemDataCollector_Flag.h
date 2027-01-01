// MagicItemDataCollector::Flag
// src: PC_PDB_2019
#pragma once

namespace MagicItemDataCollector_Flag
{
    enum Flag
    {
        DC_SKIP_COST_CHECK = 1,
        DC_SKIP_PROJECTILE_CHECK,
        DC_SKIP_AREA_CHECK = 4,
        DC_FIRST_EFFECT_ONLY = 8,
    };
}

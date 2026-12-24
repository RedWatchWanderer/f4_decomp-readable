#pragma once
#include "f4_common.h"

// A behavior that waits.  src: RTTI (name); layout src: reasoned (8 bytes)
class CombatBehaviorIdle {
public:
    CombatBehaviorIdle(float duration = 0.25f) { CombatBehaviorIdle_ctor(duration); }

    // CombatBehaviorIdle::CombatBehaviorIdle(float)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorIdle* CombatBehaviorIdle_ctor(float duration);

    uint8_t data[8];
};

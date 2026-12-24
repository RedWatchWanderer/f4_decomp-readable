#pragma once
#include "f4_common.h"

struct CombatTargetLocationSearch {
    uint64_t aPrefix[13];
    uint32_t eState;
    uint32_t uiGoalLocationIndex;
    uint64_t uiLock;
};

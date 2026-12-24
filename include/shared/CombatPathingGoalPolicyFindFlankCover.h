#pragma once
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "shared/CombatPathPolicyPointer.h"

// src: RTTI (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
    uint32_t flags;
};

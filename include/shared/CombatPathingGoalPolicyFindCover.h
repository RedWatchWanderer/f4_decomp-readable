#pragma once
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "shared/CombatPathPolicyPointer.h"

// src: RTTI (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
};

#pragma once
#include "f4_common.h"

// src: RTTI (CombatPathRequestMultiGoal)
class CombatPathRequestMultiGoal
{
public:
    CombatPathRequestMultiGoal() : goals(0) {}

    void* goals;   // +00
};

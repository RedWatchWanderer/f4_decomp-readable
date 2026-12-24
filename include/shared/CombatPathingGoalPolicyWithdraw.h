#pragma once
#include "f4_common.h"

// src: RTTI (CombatPathingGoalPolicyWithdraw)
class CombatPathingGoalPolicyWithdraw {
public:
    void* owner;
    float x;
    float y;
    float z;
    float minDistance;
    float maxDistance;
    float angle;
    float weight;
    CombatPathingGoalPolicyWithdraw(const CombatPathingGoalPolicyWithdraw& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), minDistance(other.minDistance),
          maxDistance(other.maxDistance), angle(other.angle), weight(other.weight) {}
};

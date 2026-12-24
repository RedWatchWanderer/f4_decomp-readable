#pragma once
#include "f4_common.h"

// src: RTTI (CombatPathingGoalPolicyFlankDistant)
class CombatPathingGoalPolicyFlankDistant {
public:
    void* owner;
    float x;
    float y;
    float z;
    float minDistance;
    float maxDistance;
    float angle;
    float weight;
    CombatPathingGoalPolicyFlankDistant(const CombatPathingGoalPolicyFlankDistant& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), minDistance(other.minDistance),
          maxDistance(other.maxDistance), angle(other.angle), weight(other.weight) {}
};

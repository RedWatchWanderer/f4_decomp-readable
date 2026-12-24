// Functions of shared/tesforms/gameplay/FOScriptFunctions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x1404c6c00
namespace ns_CombatUtilities_CalculateMeleeRange {
float CombatUtilities_CalculateMeleeDistanceSquared_Actor_Actor(void* aA);
float CombatUtilities_GetAttackerTargetExtents_Actor_Actor(void* aA, void* aB);

// The positive square root of the difference between the two measures.
// src: reasoned name
float CombatUtilities_CalculateMeleeRange(void* aA, void* aB)
{
    float first = CombatUtilities_CalculateMeleeDistanceSquared_Actor_Actor(aA);
    float second = CombatUtilities_GetAttackerTargetExtents_Actor_Actor(aA, aB);
    float root = sqrtf(first - second);
    float result = 0.0f;
    if (root > 0.0f)
        result = root;
    return result;
}
}   // namespace ns_CombatUtilities_CalculateMeleeRange

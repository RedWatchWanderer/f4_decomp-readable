// Functions of game/ai/combat/CombatAIFormulas_Magic in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "Setting.h"

// @f4 0x14123d8f0
namespace ns_CombatAIFormulas_CalcCastOffensiveImmediateMagicHoldTime {
class CombatUtilities {
public:
    static float GetAttackerTargetExtents(const TESObjectREFR*, const TESObjectREFR*);
    static float CalculateDistanceSquared(const TESObjectREFR*, const TESObjectREFR*);
};

class CombatAIFormulas {
public:
    static float CalcModifiedOffensiveMult(Actor*);
    static float CalcCastOffensiveImmediateMagicHoldTime(Actor* apActor, Actor* apTarget);
};

namespace BSRandom {
    float Float(float, float);
}

float LerpByFactor(float, float, float);

extern float fCombatCastImmediateOffensiveMagicHoldTimeMinDistance_uValue_str;
extern float real_3f800000;
extern float fCombatCastImmediateOffensiveMagicHoldTimeMax_uValue_str;
extern float fCombatCastImmediateOffensiveMagicHoldTimeMin_uValue_str;
extern float fCombatCastImmediateOffensiveMagicHoldTimeAbsoluteMin_uValue_str;

// src: PC_PDB_2019 0x14123d8f0
float CombatAIFormulas::CalcCastOffensiveImmediateMagicHoldTime(Actor* apActor, Actor* apTarget)
{
    float modifiedMult = CombatAIFormulas::CalcModifiedOffensiveMult(apActor);
    float constVal = fCombatCastImmediateOffensiveMagicHoldTimeMinDistance_uValue_str;
    float extents = CombatUtilities::GetAttackerTargetExtents(apActor, apTarget);
    float distSq = CombatUtilities::CalculateDistanceSquared(apActor, apTarget);
    float threshold = extents + constVal + (distSq - distSq);
    threshold = threshold * threshold;
    float val = modifiedMult;
    if (!(distSq >= threshold)) {
        val = real_3f800000;
    }
    float lerped = LerpByFactor(val, fCombatCastImmediateOffensiveMagicHoldTimeMax_uValue_str, fCombatCastImmediateOffensiveMagicHoldTimeMin_uValue_str);
    return BSRandom::Float(fCombatCastImmediateOffensiveMagicHoldTimeAbsoluteMin_uValue_str, lerped);
}
}   // namespace ns_CombatAIFormulas_CalcCastOffensiveImmediateMagicHoldTime

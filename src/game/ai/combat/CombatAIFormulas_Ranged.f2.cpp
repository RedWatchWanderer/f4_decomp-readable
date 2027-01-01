// Functions of game/ai/combat/CombatAIFormulas_Ranged in the original source (src: PDB 1.10.155).
#include <float.h>
#include "f4_common.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "types/CombatInventory.h"
#include "types/CombatController.h"
#include "types/CombatUtilities.h"
#include "types/CombatAIFormulas.h"
#include "enums/BSContainer.h"

// @f4 0x14123f570  game/ai/combat/CombatAIFormulas_Ranged.cpp:132
namespace ns_CombatAIFormulas_CalcRangedModifiedOffensiveMult {
// Tuning constants and bounds used by the ranged offensive multiplier.
extern float fCombatRangedTargetCloseOffsensiveMult_uValue_str;
extern float fCombatRangedTargetCloseDistanceMin_uValue_str;
extern float fCombatRangedTargetCloseDistanceMax_uValue_str;

extern "C" float CombatAIFormulas_CalcModifiedOffensiveMult(void* actor);
extern "C" float CombatAIFormulas_Interpolate_2(float value, float min, float max, float weight, float base);
extern "C" float CombatAIFormulas_Approach(float from, float to, float t);




// CombatAIFormulas::CalcRangedModifiedOffensiveMult  // src: PDB 1.10.155
float CombatAIFormulas_CalcRangedModifiedOffensiveMult(Actor* arActor)
{
    float fmodifiedOffensiveMult = CombatAIFormulas_CalcModifiedOffensiveMult(arActor);
    if (fmodifiedOffensiveMult < fCombatRangedTargetCloseOffsensiveMult_uValue_str)
    {
        float feffectiveDistance;
        if (arActor->pCombatController != nullptr)
            feffectiveDistance = arActor->pCombatController->pCombatInventory->fEffectiveDistanceMin;
        else
            feffectiveDistance = FLT_MAX;

        float fdistancePercent = CombatAIFormulas_Interpolate_2(feffectiveDistance, fCombatRangedTargetCloseDistanceMin_uValue_str, fCombatRangedTargetCloseDistanceMax_uValue_str, 1.0f, 0.0f);
        return CombatAIFormulas_Approach(fmodifiedOffensiveMult, fCombatRangedTargetCloseOffsensiveMult_uValue_str, fdistancePercent);
    }
    return fmodifiedOffensiveMult;
}
}   // namespace ns_CombatAIFormulas_CalcRangedModifiedOffensiveMult

// @f4 0x14123f6b0  game/ai/combat/CombatAIFormulas_Ranged.cpp:171


namespace BSRandom {
    float Float(float, float);
}

float LerpByFactor(float, float, float);

extern float fCombatRangedBowAttackHoldTimeMinDistance_uValue_str;
extern float fCombatRangedBowAttackHoldTimeMin_uValue_str;
extern float fCombatRangedBowAttackHoldTimeMax_uValue_str;
extern float fCombatRangedBowAttackHoldTimeAbsoluteMin_uValue_str;

// src: PC_PDB_2019 0x14123f6b0
float CombatAIFormulas::CalcRangedBowAttackHoldTime(Actor* apActor, Actor* apTarget)
{
    float modifiedMult = CombatAIFormulas::CalcRangedModifiedOffensiveMult(*apActor);
    float constVal = fCombatRangedBowAttackHoldTimeMinDistance_uValue_str;
    float extents = CombatUtilities::GetAttackerTargetExtents(apActor, apTarget);
    float distSq = CombatUtilities::CalculateDistanceSquared(apActor, apTarget);
    float threshold = extents + constVal + (distSq - distSq);
    threshold = threshold * threshold;
    float val = modifiedMult;
    if (distSq < threshold) {
        val = 1.0f;
    }
    float ftime = LerpByFactor(val, fCombatRangedBowAttackHoldTimeMax_uValue_str, fCombatRangedBowAttackHoldTimeMin_uValue_str);
    return BSRandom::Float(fCombatRangedBowAttackHoldTimeAbsoluteMin_uValue_str, ftime);
}

// @f4 0x141240b20  game/ai/combat/CombatAIFormulas_Ranged.cpp:446
namespace ns_CombatAIFormulas_Ranged_lambda_c794d273_operator_call {
// Stand-ins for the owner and its collaborators (Q5 flagged until include/ has them).
struct Node {
    void* f00;              // +0x00
};

struct Other {
    uint64_t unk00;         // +0x00
    uint64_t unk08;         // +0x08
    uint64_t unk10;         // +0x10
    uint32_t f18;           // +0x18
};

class Owner {
public:
    Node* apActor;    // +0x00
    float* ftime;            // +0x08

    int CombatAIFormulas_Ranged_lambda_c794d273_operator_call(Other* o);
};

extern float CombatAIFormulas_CalcTimeUntilReload_BGSObjectInstanceT(void*, Other*, uint32_t);

int Owner::CombatAIFormulas_Ranged_lambda_c794d273_operator_call(Other* arEquippedWeapon)
{
    float fweaponReloadTime = CombatAIFormulas_CalcTimeUntilReload_BGSObjectInstanceT(apActor->f00, arEquippedWeapon, arEquippedWeapon->f18);
    float cur = *ftime;
    *ftime = (cur < fweaponReloadTime) ? cur : fweaponReloadTime;
    return BSContainer::Continue;
}
}   // namespace ns_CombatAIFormulas_Ranged_lambda_c794d273_operator_call

// @f4 0x141240e60  game/ai/AIProcess.h:1453
namespace ns_CombatAIFormulas_Ranged_lambda_4a42bf54_operator_call {
struct Actor;

struct WeaponEntry {
    uint64_t uiPad00[3];
    uint32_t uiEquipIndex;
};

struct ActorHolder {
    Actor* pActor;
};

struct Context {
    ActorHolder* apActor;
    float* ftime;
};

struct Functor {
    Context* arFunctor;
};

float CombatAIFormulas_CalcTimeUntilReload_BGSObjectInstanceT(Actor* apActor, const WeaponEntry& arWeapon, uint32_t auiEquipIndex);

int32_t CombatAIFormulas_Ranged_lambda_4a42bf54_operator_call(const Functor* apFunctor, const WeaponEntry& arEquippedItem)
{
    Context* pContext = apFunctor->arFunctor;
    float fTime = CombatAIFormulas_CalcTimeUntilReload_BGSObjectInstanceT(pContext->apActor->pActor, arEquippedItem, arEquippedItem.uiEquipIndex);
    float* pMinTime = pContext->ftime;
    *pMinTime = (*pMinTime < fTime) ? *pMinTime : fTime;
    return BSContainer::Continue;
}
}   // namespace ns_CombatAIFormulas_Ranged_lambda_4a42bf54_operator_call

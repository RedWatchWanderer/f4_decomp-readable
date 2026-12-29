// CombatAIFormulas: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSObjectInstanceT.h"
#include "shared/TESObjectWEAP.h"

class Actor;
class ActorValueInfo;
class BGSAttackData;
class BGSEquipIndex;
class CombatRange;
class MagicItem;
class NiPoint3;
class TESObjectREFR;

class CombatAIFormulas
{
public:
    static float CalcDefensiveMultOffset(Actor *);
    static float CalcModifiedOffensiveMult(Actor *);
    static float CalcGroupOffensiveMult(const Actor *);
    static void CalcAdvanceRanges(Actor *, Actor *, CombatRange &);
    static float CalcFallbackChance(Actor *);
    static float CalcFallbackDistance(Actor *);
    static float CalcFallbackWaitTime(Actor *);
    static float CalcCircleChance(Actor *);
    static float CalcCircleAngle(Actor *, Actor *);
    static float CalcFlankDistance(Actor *, Actor *);
    static float CalcDistractChance(Actor *, Actor *);
    static float CalcDistractDistance(Actor *, Actor *);
    static unsigned int CalcThrowMaxTargets(Actor *);
    static float CalcRelentDistance(Actor *, Actor *);
    static float CalcGoCloseIfNotHittingDistance(Actor *, Actor *);
    static float CalcCrouchTime(Actor *);
    static void CalcOptimalRanges(Actor *, const NiPoint3 &, CombatRange &);
    static void CalcActiveOptimalRanges(Actor *, const NiPoint3 &, CombatRange &);
    static float CalcOptimalMaxRange(Actor &, const NiPoint3 &);
    static float CalcFindAttackLocationSearchDistance(Actor *);
    static void CalcCoverRanges(Actor *, const NiPoint3 &, CombatRange &);
    static float CalcCoverSearchDistance(Actor *);
    static float CalcCoverWaitTime(Actor *);
    static float CalcCoverAttackTime(Actor *);
    static float CalcCoverAttackStopChance(Actor *);
    static float CalcCoverBlindFireChance(Actor *);
    static float CalcCoverBlindFireTime();
    static float CalcCoverChangeCoverChance();
    static float CalcCoverPairedRushChance(Actor *);
    static float CalcOrbitTime(Actor *);
    static float CalcGroundAttackTime(Actor *);
    static float CalcPerchAttackTime(Actor *);
    static float CalcMeleeAttackChance(Actor *, Actor *);
    static float CalcAttackChance(Actor *, Actor *, BGSAttackData *);
    static float CalcMeleeRetargetAttackChance(Actor *);
    static float CalcBlockAttackChance(Actor *);
    static float CalcBlockChance(Actor *);
    static float CalcBlockStartDistance(Actor *, Actor *);
    static float CalcBlockStopDistance(Actor *, Actor *);
    static float CalcBlockTime(Actor *);
    static float CalcRangedModifiedOffensiveMult(Actor &);
    static float CalcRangedBowAttackHoldTime(Actor *, Actor *);
    static float CalcRangedGunFireWaitTime(Actor *, const BGSObjectInstanceT<TESObjectWEAP> &);
    static float CalcRangedGunSuppressionFireWaitTime(Actor *, const BGSObjectInstanceT<TESObjectWEAP> &);
    static float CalcRangedGunBurstFireTime(Actor *, Actor *, const BGSObjectInstanceT<TESObjectWEAP> &);
    static float CalcRangedGunSuppressionBurstFireTime(Actor *, Actor *, const BGSObjectInstanceT<TESObjectWEAP> &);
    static float CalcRangedGunCooldownTime(Actor *, const BGSObjectInstanceT<TESObjectWEAP> &);
    static float CalcRangedGunRecoil(Actor *, const BGSObjectInstanceT<TESObjectWEAP> &);
    static float CalcRangedGunAccurateRange(Actor &, TESObjectREFR *, const BGSObjectInstanceT<TESObjectWEAP> &);
    static float CalcTimeUntilReload(Actor *, const BGSObjectInstanceT<TESObjectWEAP> &, BGSEquipIndex);
    static float CalcTimeUntilReload(Actor *);
    static float CalcCastOffensiveImmediateMagicChance(Actor *);
    static float CalcCastOffensiveImmediateMagicHoldTime(Actor *, Actor *);
    static float CalcCastOffensiveConcentrationMagicChance(Actor *);
    static float CalcCastOffensiveConcentrationMagicCastTime(Actor *, const MagicItem *);
    static float CalcCastOffensiveConcentrationMagicWaitTime(Actor *, const MagicItem *);
    static float CalcRestorePercentage(Actor *, const ActorValueInfo *);
    static float CalcRestoreRestrictTime(const ActorValueInfo *);
    static float CalcDetectionRange(Actor &, Actor &);
    static float CalcMinimumRange(Actor *);
    static float CalcOptimalRangeMult(Actor *);
    static void CalcEffectiveDistance(Actor *, Actor *, float &, float &);
    static float CalcDesiredRangeScoreMult(Actor *);
    static void CalcAcquireObjectRanges(Actor *, Actor *, CombatRange &);
    static float CalcPathRefLocationUpdateTime(Actor *, TESObjectREFR *);
    static float CalcEvadeChance(Actor *);
    static float Interpolate(float, float, float, float, float, float, float);
    static float Interpolate(float, float, float, float);
    static float Interpolate(float, float, float, float, float);
    static float Interpolate(float, float, float);
    static float Approach(float, float, float);
};   // 0x1

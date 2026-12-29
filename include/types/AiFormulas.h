// AiFormulas: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class Actor;
class ActorValueInfo;
class ActorValueOwner;
struct DetectionFormulaData;
class TESActorBase;
class TESClass;
class TESForm;
class TESObjectREFR;

class AiFormulas
{
public:
    static float GetDetectionDistance(int, bool, bool, bool);
    static float CalculateDetectionDistanceAttenuation(float, float);
    static float CalculateDetectionDistanceAttenuation(Actor *, Actor *);
    static bool GetInDetectionExterior(Actor *);
    static void CalculateDetectionEventFormula(DetectionFormulaData &);
    static void CalculateDetectionFormula(Actor &, Actor &, DetectionFormulaData &);
    static float CalculateDetectionRange(const DetectionFormulaData &, float);
    static float CalculateSoundDetectionRange(const DetectionFormulaData &, float);
    static int GetSoundLevelValue(int, float);
    static float GetSpeechChallengeChance(float, int, TESObjectREFR *);
    static float GetBarterValue(float, float, bool, TESObjectREFR *);
    static float GetFollowRadiusFudgeForMultipleFollowers(Actor *, Actor *);
    static int ComputePickpocketSuccess(float, float, unsigned int, float, Actor *, Actor *, TESForm *, bool);
    static float ComputeTimeTillNextWander(int);
    static void ComputeRandomSandboxActivityStartAndDuration(int, float &, float &);
    static float ComputeRandomSandboxSubProcessDuration(float, int);
    static float CalcBleedoutHealth(ActorValueOwner *, TESActorBase *, TESClass *);
    static float AVDeriveFatigueAPMax(const ActorValueOwner *, const ActorValueInfo &);
    static void ModEarnedExperience(float, float &);
    static int GetIntelligenceLevel(unsigned int);
};   // 0x1

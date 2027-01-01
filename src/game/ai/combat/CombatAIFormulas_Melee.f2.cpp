// Functions of game/ai/combat/CombatAIFormulas_Melee in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "Setting.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <math.h>
#include "types/CombatController.h"
#include "types/CombatStyleMeleeData.h"
#include "types/CombatAIFormulas.h"
#include "AITimeStamp.h"

// @f4 0x14123dfc0  game/ai/combat/CombatAIFormulas_Melee.cpp:68
namespace ns_CombatAIFormulas_CalcMeleeAttackChance {
extern float AITimer_fTimer;

class AITimeStamp {
public:
  float fTimeStamp;
  float GetAge() const { return AITimer_fTimer - fTimeStamp; }
};
class CombatState {
public:
  char stateData[0x58];
  AITimeStamp fLastAttackTimeStamp;
  char moreState[0x64 - 0x5c];
  AITimeStamp fLastIncapacitatedTimeStamp;
};
class CombatController {
public:
  char controllerState[0x48];
  CombatState *pCombatState;
};
class TESRace {
public:
  char raceComponents[0x1d8];
  unsigned Data_uiFlags2;
  bool HasFlag(unsigned bit) const { return ((Data_uiFlags2 >> bit) & 1) != 0; }
};
class TESCombatStyle {
public:
  char formData[0x50];
  float MeleeData_fAttackIncapacitatedMult;
  float MeleeData_fPowerAttackIncapacitatedMult;
  char moreData[0x74 - 0x58];
  float MeleeData_fAttackWhenIncapacitatedMult;
};
class TESObjectREFR {};
class Actor : public TESObjectREFR {
public:
  char refrState[0x130];
  unsigned actorStateFlags;
  char actorState[0x328 - 0x134];
  CombatController *pCombatController;
  char moreState[0x418 - 0x330];
  TESRace *pRace;
  unsigned GetMeleeAttackState() const { return (actorStateFlags >> 25) & 7; }
  TESCombatStyle *GetCombatStyle() const;
  bool GetBlocking() const;
};

extern SettingT<GameSettingCollection> fCombatAttackChanceMin;
extern SettingT<GameSettingCollection> fCombatAttackChanceMax;
extern SettingT<GameSettingCollection> fCombatAttackChanceBlockingSwingMult;
extern SettingT<GameSettingCollection> fCombatAttackChanceBlockingMultMin;
extern SettingT<GameSettingCollection> fCombatAttackChanceBlockingMultMax;
extern SettingT<GameSettingCollection> fCombatAttackWhenIncapacitatedTimeLimit;
extern SettingT<GameSettingCollection> fCombatAttackChanceCrippledMultipleMult;
extern SettingT<GameSettingCollection> fCombatAttackChanceCrippledSingleMult;
extern SettingT<GameSettingCollection> fCombatAttackChanceLastAttackBonusTime;
extern SettingT<GameSettingCollection> fCombatAttackChanceLastAttackBonus;

extern float CombatAIFormulas_CalcModifiedOffensiveMult(Actor *apActor);
extern float CombatAIFormulas_Interpolate(float afValue, float afOutputRangeMin, float afOutputRangeMax);
extern bool CombatUtilities_IsTargetIncapacitated(Actor *apTarget);
extern bool CombatUtilities_IsActorUsingMagic(Actor *apActor);
extern float CombatAIFormulas_CalcDefensiveMult(Actor *apActor);
extern unsigned int CombatFormulas_GetNumCrippledAttackConditions(const Actor &arActor);
extern float CombatAIFormulas_Interpolate_2(float afValue, float afInputRangeMin, float afInputRangeMax, float afOutputRangeMin, float afOutputRangeMax);

static inline float Max(float a, float b) { return a > b ? a : b; }

static inline float GetCrippledMult(Actor *apActor) {
  if (apActor->pRace->HasFlag(19)) {
    unsigned uiCrippled = CombatFormulas_GetNumCrippledAttackConditions(*apActor);
    if (uiCrippled > 1)
      return fCombatAttackChanceCrippledMultipleMult.uValue.f;
    if (uiCrippled)
      return fCombatAttackChanceCrippledSingleMult.uValue.f;
  }
  return 1.0f;
}

class CombatAIFormulas {
public:
  static float CalcMeleeAttackChance(Actor *apActor, Actor *apTarget);
};

// src: PC_PDB_2019 0x14123dfc0
float CombatAIFormulas::CalcMeleeAttackChance(Actor *apActor, Actor *apTarget) {
  float fChance = CombatAIFormulas_Interpolate(CombatAIFormulas_CalcModifiedOffensiveMult(apActor), fCombatAttackChanceMin.uValue.f,
                                fCombatAttackChanceMax.uValue.f);
  if (CombatUtilities_IsTargetIncapacitated(apTarget)) {
    TESCombatStyle *pcombatStyle = apActor->GetCombatStyle();
    fChance *= Max(pcombatStyle->MeleeData_fAttackIncapacitatedMult, pcombatStyle->MeleeData_fPowerAttackIncapacitatedMult);
  } else if (apActor->GetBlocking()) {
    unsigned eState = apTarget->GetMeleeAttackState();
    if (eState - 1 <= 1)
      fChance *= fCombatAttackChanceBlockingSwingMult.uValue.f;
    else if (!CombatUtilities_IsActorUsingMagic(apTarget))
      fChance *= CombatAIFormulas_Interpolate(CombatAIFormulas_CalcDefensiveMult(apActor), fCombatAttackChanceBlockingMultMax.uValue.f,
                               fCombatAttackChanceBlockingMultMin.uValue.f);
  }
  if (apActor->pCombatController) {
    AITimeStamp incapacitated = apActor->pCombatController->pCombatState->fLastIncapacitatedTimeStamp;
    if (incapacitated.GetAge() < fCombatAttackWhenIncapacitatedTimeLimit.uValue.f)
      fChance *= apActor->GetCombatStyle()->MeleeData_fAttackWhenIncapacitatedMult;
  }
  fChance *= GetCrippledMult(apActor);
  if (apActor->pCombatController) {
    AITimeStamp lastAttack = apActor->pCombatController->pCombatState->fLastAttackTimeStamp;
    float flastAttackTime = lastAttack.GetAge();
    float fBonusTime = fCombatAttackChanceLastAttackBonusTime.uValue.f;
    flastAttackTime = flastAttackTime < fBonusTime ? flastAttackTime : fBonusTime;
    fChance *= CombatAIFormulas_Interpolate_2(flastAttackTime, 0.0f, fBonusTime, 1.0f, fCombatAttackChanceLastAttackBonus.uValue.f);
  }
  return fChance;
}
}   // namespace ns_CombatAIFormulas_CalcMeleeAttackChance

// @f4 0x14123e370  game/ai/combat/CombatAIFormulas_Melee.cpp:185
namespace ns_CombatAIFormulas_CalcBlockAttackChance {
extern float fCombatBlockAttackChanceMax_uValue_str;
extern float fCombatBlockAttackChanceMin_uValue_str;
extern float AITimer_fTimer;
extern float fCombatBlockWhenIncapacitatedTimeLimit_uValue_str;

float LerpByFactor(float a, float b, float c);

class Actor;

struct CombatStyleStub
{
    char pad00[0x70];
    float fMult;        // 0x70
};

class TESCombatStyle : public CombatStyleStub {};

float CombatAIFormulas_CalcDefensiveMult(Actor* apActor);

struct AITimeStamp
{
    float fTimeStamp;
};

struct CombatState
{
    char pad00[0x64];
    AITimeStamp fLastIncapacitatedTimeStamp;  // 0x64
};

inline float TimeSince(AITimeStamp ts) { return AITimer_fTimer - ts.fTimeStamp; }

struct CombatController
{
    char pad00[0x48];
    CombatState* pCombatState; // 0x48
};

class Actor
{
public:
    TESCombatStyle* GetCombatStyle() const;

    char pad00[0x328];
    CombatController* pCombatController;  // 0x328
};

struct CombatAIFormulas
{
    static float CalcBlockAttackChance(Actor* apActor);
};

// src: PC_PDB_2019 0x14123e370
float CombatAIFormulas::CalcBlockAttackChance(Actor* apActor)
{
    float fchance = LerpByFactor(CombatAIFormulas_CalcDefensiveMult(apActor), fCombatBlockAttackChanceMin_uValue_str, fCombatBlockAttackChanceMax_uValue_str);
    if (apActor->pCombatController)
    {
        float fElapsed = TimeSince(apActor->pCombatController->pCombatState->fLastIncapacitatedTimeStamp);
        if (fElapsed < fCombatBlockWhenIncapacitatedTimeLimit_uValue_str)
            fchance *= apActor->GetCombatStyle()->fMult;
    }
    return fchance;
}
}   // namespace ns_CombatAIFormulas_CalcBlockAttackChance

// @f4 0x14123e420  game/ai/combat/CombatAIFormulas_Melee.cpp:211
struct BlockChanceShield;
struct BlockChanceCombatStyle;

extern "C"
{
    extern float fCombatBlockChanceMin_uValue_str;
    extern float fCombatBlockChanceMax_uValue_str;
    extern float fCombatBlockChanceWeaponMult_uValue_str;
    extern float fCombatBlockWhenIncapacitatedTimeLimit_uValue_str;
    extern float AITimer_fTimer;

    float CombatAIFormulas_CalcDefensiveMult(Actor* apActor);
    float CombatAIFormulas_Interpolate(float value, float minimum, float maximum);
    BlockChanceShield* Actor_GetCurrentShield(Actor* apActor, BlockChanceShield* shield);
    BlockChanceCombatStyle* Actor_GetCombatStyle(Actor* apActor);
}

struct CombatState
{
    char pad[0x64];
    struct AITimeStamp
    {
        float fTimeStamp;
    } fLastIncapacitatedTimeStamp;
};



struct ShieldInstanceData
{
    void** vtable;
    long uiRefCount;
};

struct ShieldInstanceRef
{
    ShieldInstanceData* pPtr;
};

struct BlockChanceShield
{
    void* pObject;
    ShieldInstanceRef spInstanceData;
};


struct BlockChanceCombatStyle
{
    char pad[0x50];
    CombatStyleMeleeData MeleeData;
};


// src: PC_PDB_2019 0x14123e420
float CombatAIFormulas::CalcBlockChance(Actor* apActor)
{
    float defensiveMult = CombatAIFormulas_CalcDefensiveMult(apActor);
    float blockChance = CombatAIFormulas_Interpolate(defensiveMult, fCombatBlockChanceMin_uValue_str, fCombatBlockChanceMax_uValue_str);
    BlockChanceShield currentShield;
    BlockChanceShield* shield = Actor_GetCurrentShield(apActor, &currentShield);
    ShieldInstanceData* instanceData = currentShield.spInstanceData.pPtr;
    bool noShield = shield->pObject == nullptr;

    if (instanceData != nullptr && _InterlockedDecrement(&instanceData->uiRefCount) == 0)
    {
        reinterpret_cast<void (__fastcall *)(ShieldInstanceData*, unsigned int)>(instanceData->vtable[0])(instanceData, 1);
    }

    if (noShield)
    {
        blockChance *= fCombatBlockChanceWeaponMult_uValue_str;
    }

    CombatController* combatController = apActor->pCombatController;
    if (combatController != nullptr)
    {
        CombatState::AITimeStamp lastIncapacitatedTimeStamp = combatController->pCombatState->fLastIncapacitatedTimeStamp;
        float timeSinceIncapacitated = AITimer_fTimer - lastIncapacitatedTimeStamp.fTimeStamp;
        if (timeSinceIncapacitated < fCombatBlockWhenIncapacitatedTimeLimit_uValue_str)
        {
            return blockChance * Actor_GetCombatStyle(apActor)->MeleeData.fBlockWhenIncapacitatedMult;
        }
    }

    return blockChance;
}

// @f4 0x14123e780  game/ai/combat/CombatAIFormulas_Melee.cpp:327
namespace ns_CombatAIFormulas_CalcParryChance {
float LerpByFactor(float factor, float from, float to); // src: the import's mangled name

extern float AITimer_fTimer; // the running game time, in seconds
extern float fCombatParryChanceMin_uValue_str; // 0.0
extern float fCombatParryChanceMax_uValue_str; // 1.0
extern float fCombatBlockWhenIncapacitatedTimeLimit_uValue_str; // 1.0 (seconds)


struct CombatState
{
    uint8_t             unk00[0x64];
    AITimeStamp fLastIncapacitatedTimeStamp; // 0x64
};

struct CombatController
{
    uint8_t              unk00[0x48];
    CombatState* pCombatState; // 0x48
};

struct TESCombatStyle
{
    uint8_t unk00[0x70];
    float   MeleeData_fBlockWhenIncapacitatedMult; // 0x70
};

// Reasoned: a factor from 0 to 1, scaled down for one second after the last hit.
struct Actor
{
    float                   CombatAIFormulas_CalcDefensiveMult();
    TESCombatStyle* Actor_GetCombatStyle();
    float                   CombatAIFormulas_CalcParryChance();

    uint8_t             unk000[0x328];
    CombatController* pCombatController; // 0x328
};

float Actor::CombatAIFormulas_CalcParryChance()
{
    float fchance = LerpByFactor(CombatAIFormulas_CalcDefensiveMult(), fCombatParryChanceMin_uValue_str, fCombatParryChanceMax_uValue_str);
    if (pCombatController)
    {
        AITimeStamp stamp = pCombatController->pCombatState->fLastIncapacitatedTimeStamp;
        if (AITimer_fTimer - stamp.fTimeStamp < fCombatBlockWhenIncapacitatedTimeLimit_uValue_str)
            fchance *= Actor_GetCombatStyle()->MeleeData_fBlockWhenIncapacitatedMult;
    }
    return fchance;
}
}   // namespace ns_CombatAIFormulas_CalcParryChance

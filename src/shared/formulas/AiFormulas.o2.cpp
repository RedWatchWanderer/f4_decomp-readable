// Functions of shared/formulas/AiFormulas in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <math.h>
#include <type_traits>
#include <intrin.h>
#include <emmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include "shared/ArrayCount.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/SortList.h"
#include "shared/Sorter.h"
#include "ActorState.h"
#include "Actor.h"
#include "BSTSingletonImplicit.h"
#include "ENUM_FORM_ID.h"
#include "shared/Less.h"
#include "types/BGSLightingTemplate.h"
#include "TESObjectREFR.h"
#include "types/AiFormulas.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"

// @f4 0x14065c0c0  shared/formulas/AiFormulas.cpp:1039
namespace ns_AiFormulas_GetDetectionDistance {
enum RACE_SIZE {
    RACE_SIZE_SMALL = 0,
    RACE_SIZE_MEDIUM = 1,
    RACE_SIZE_LARGE = 2,
    RACE_SIZE_EXTRA_LARGE = 3,
};

extern SettingT<GameSettingCollection> fSneakMaxDistance;
extern SettingT<GameSettingCollection> fSneakExteriorDistanceMult;
extern SettingT<GameSettingCollection> fSneakTargetObservedDistanceMult;
extern SettingT<GameSettingCollection> fSneakFlyingDistanceMult;
extern SettingT<GameSettingCollection> fSneakDetectionSizeSmall;
extern SettingT<GameSettingCollection> fSneakDetectionSizeNormal;
extern SettingT<GameSettingCollection> fSneakDetectionSizeLarge;
extern SettingT<GameSettingCollection> fSneakDetectionSizeVeryLarge;
extern SettingT<GameSettingCollection> fSneakLargeActorDistanceMult;

class AiFormulas {
public:
    static float GetDetectionDistance(RACE_SIZE aeTargetSize, bool abExterior, bool abFlying, bool abTargetObserved);
};

// src: PC_PDB_2019 0x14065c0c0
float AiFormulas::GetDetectionDistance(RACE_SIZE aeTargetSize, bool abExterior, bool abFlying, bool abTargetObserved) {
    float fDistance = fSneakMaxDistance.uValue.f;
    if (abExterior) {
        fDistance *= fSneakExteriorDistanceMult.uValue.f;
    }
    fDistance *= abTargetObserved ? fSneakTargetObservedDistanceMult.uValue.f : 1.0f;
    fDistance *= abFlying ? fSneakFlyingDistanceMult.uValue.f : 1.0f;

    float fSizeMult;
    switch (aeTargetSize) {
    case RACE_SIZE_SMALL:
        fSizeMult = fSneakDetectionSizeSmall.uValue.f;
        break;
    case RACE_SIZE_MEDIUM:
        fSizeMult = fSneakDetectionSizeNormal.uValue.f;
        break;
    case RACE_SIZE_LARGE:
        fSizeMult = fSneakDetectionSizeLarge.uValue.f;
        break;
    case RACE_SIZE_EXTRA_LARGE:
        fSizeMult = fSneakDetectionSizeVeryLarge.uValue.f;
        break;
    default:
        return fDistance;
    }
    if (fSizeMult > 1.0f) {
        fDistance *= fSneakLargeActorDistanceMult.uValue.f * fSizeMult;
    }
    return fDistance;
}
}   // namespace ns_AiFormulas_GetDetectionDistance

// @f4 0x14065c160  shared/formulas/AiFormulas.cpp:1055
namespace ns_AiFormulas_CalculateDetectionDistanceAttenuation {
class Actor;

// src: PC_PDB_2019 0x1410287b0
class CombatGroup
{
public:
    bool GetTargetObserved(Actor* apTarget) const;
};

// src: reasoned layout, with the interior flag in the cell record.
class TESObjectCELL
{
    std::aligned_storage<0x40, 8>::type cellForm;

public:
    enum CellFlag
    {
        kInterior = 1
    };
    unsigned short sCellFlags;
};

// src: reasoned layout, with the lighting template used for interior lighting.
class TESWorldSpace
{
    std::aligned_storage<0x190, 8>::type worldSpaceData;

public:
    BGSLightingTemplate* pLightingTemplate;
};

// src: PDB 1.10.155
enum RACE_SIZE : int;

struct RACE_DATA
{
    std::aligned_storage<0x2C, 4>::type raceAttributes;
    RACE_SIZE eRaceSize;
};

class TESRace
{
    std::aligned_storage<0x180, 8>::type raceForm;

public:
    RACE_DATA Data;
};

// src: reasoned declaration for virtual slots whose signatures are unrecovered.
template <unsigned int Count>
class ActorVirtualSlots : public ActorVirtualSlots<Count - 1>
{
    virtual void UnidentifiedVirtual(ActorVirtualSlots<Count>*) = 0;
};

template <>
class ActorVirtualSlots<0>
{};

// src: PC_PDB_2019 0x14040f290, 0x14040f620
class TESObjectREFR : public ActorVirtualSlots<242>
{
    std::aligned_storage<0xB0, 8>::type referenceData;

public:
    TESWorldSpace* GetWorldspace();
    float GetDistanceFromReference(const TESObjectREFR* apReference, bool abIgnoreWorldSpace,
                                   bool abIgnoreZ) const;

    TESObjectCELL* pParentCell;

private:
    std::aligned_storage<0x50, 8>::type referenceRuntimeData;
};


// src: PC_PDB_2019 0x14065c160
class Actor : public TESObjectREFR
{
    std::aligned_storage<0x18, 8>::type magicTarget;

public:
    virtual CombatGroup* GetCombatGroup();

    ActorState actorState;

private:
    std::aligned_storage<0x2E0, 8>::type actorData;

public:
    TESRace* pRace;
};

// src: PC_PDB_2019 0x14065c0c0, 0x14065c160
class AiFormulas
{
public:
    static float GetDetectionDistance(RACE_SIZE aeRaceSize, bool abExterior, bool abFlying,
                                      bool abTargetObserved);
    static float CalculateDetectionDistanceAttenuation(Actor* apActor, Actor* apTarget);
};

extern SettingT<GameSettingCollection> fSneakDistanceAttenuationExponent;

// src: reasoned name for the exterior detection rules.
static inline bool IsExteriorForDetection(Actor* apTarget)
{
    TESObjectCELL* pParentCell = apTarget->pParentCell;
    bool bExterior;
    if (pParentCell)
        bExterior = (pParentCell->sCellFlags & TESObjectCELL::kInterior) == 0;
    else
        bExterior = true;
    if (bExterior) {
        TESWorldSpace* pWorldSpace = apTarget->GetWorldspace();
        bExterior = !pWorldSpace || !pWorldSpace->pLightingTemplate;
    }

    return bExterior;
}

// src: PC_PDB_2019 0x14065c160
float AiFormulas::CalculateDetectionDistanceAttenuation(Actor* apActor, Actor* apTarget)
{
    CombatGroup* pcombatGroup;
    float fdetectionDistance =
        GetDetectionDistance(apTarget->pRace->Data.eRaceSize, IsExteriorForDetection(apTarget),
                             (apActor->actorState.nFlyState != 0 && apActor->actorState.nFlyState != 5) ||
         (apTarget->actorState.nFlyState != 0 && apTarget->actorState.nFlyState != 5),
                             (pcombatGroup = apActor->GetCombatGroup()) && pcombatGroup->GetTargetObserved(apTarget));
    float fDistance = apActor->GetDistanceFromReference(apTarget, false, false);
    float fAttenuation = (fdetectionDistance - fDistance) / fdetectionDistance;
    if (!(fAttenuation > 0.0f))
        fAttenuation = 0.0f;
    return powf(fAttenuation, fSneakDistanceAttenuationExponent.uValue.f);
}
}   // namespace ns_AiFormulas_CalculateDetectionDistanceAttenuation

// @f4 0x14065c2b0  shared/formulas/AiFormulas.cpp:1077
namespace ns_AiFormulas_GetInDetectionExterior {
class TESWorldSpace;

struct TESObjectCELL
{
    uint8_t unk00[0x40];
    uint8_t loaded3D : 1; // 0x40 bit 0
    uint8_t unk40_1 : 7;
};

// src: Bethesda's TESObjectREFR (GetWorldspace is a named function)
class TESObjectREFR
{
public:
    TESWorldSpace* GetWorldspace();
    bool AiFormulas_GetInDetectionExterior();

    uint8_t               unk000[0xb8];
    TESObjectCELL* pParentCell; // 0xb8
};

struct WorldSpace
{
    uint8_t unk000[0x190];
    void*   pLightingTemplate; // 0x190
};

bool TESObjectREFR::AiFormulas_GetInDetectionExterior()
{
    bool result = true;
    if (pParentCell)
    {
        result = !pParentCell->loaded3D;
    }
    if (result)
    {
        WorldSpace* pworld = (WorldSpace*)GetWorldspace();
        result = !pworld || !pworld->pLightingTemplate;
    }
    return result;
}
}   // namespace ns_AiFormulas_GetInDetectionExterior

// @f4 0x14065cb60  shared/formulas/AiFormulas.cpp:824
namespace ns_AiFormulas_GetSoundLevelValue {
enum SOUND_LEVEL { SOUND_LEVEL_LOUD, SOUND_LEVEL_NORMAL, SOUND_LEVEL_SILENT, SOUND_LEVEL_VERY_LOUD, SOUND_LEVEL_QUIET };

extern Setting iSoundLevelLoud;
extern Setting iSoundLevelNormal;
extern Setting iSoundLevelSilent;
extern Setting iSoundLevelVeryLoud;
extern Setting iSoundLevelQuiet;

class AiFormulas
{
public:
    static int GetSoundLevelValue(SOUND_LEVEL aeSoundLevel, float afSoundLevelMult);
};

// src: PC_PDB_2019 0x14065cb60
int AiFormulas::GetSoundLevelValue(SOUND_LEVEL aeSoundLevel, float afSoundLevelMult)
{
    int isoundLevel = 0;
    switch (aeSoundLevel)
    {
    case SOUND_LEVEL_LOUD: isoundLevel = iSoundLevelLoud.uValue.i; break;
    case SOUND_LEVEL_NORMAL: isoundLevel = iSoundLevelNormal.uValue.i; break;
    case SOUND_LEVEL_SILENT: isoundLevel = iSoundLevelSilent.uValue.i; break;
    case SOUND_LEVEL_VERY_LOUD: isoundLevel = iSoundLevelVeryLoud.uValue.i; break;
    case SOUND_LEVEL_QUIET: isoundLevel = iSoundLevelQuiet.uValue.i; break;
    }
    return (int)(isoundLevel * afSoundLevelMult);
}
}   // namespace ns_AiFormulas_GetSoundLevelValue

// @f4 0x14065cd20  shared/formulas/AiFormulas.cpp:893
namespace ns_AiFormulas_GetSpeechChallangeXP {
extern float fAVDCharismaXPEasy_uValue_str;
extern float fAVDCharismaXPMedium_uValue_str;
extern float fAVDCharismaXPHard_uValue_str;
class PlayerCharacter;
extern PlayerCharacter* pPlayer;

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    volatile long uiRefCount;     // 0x08
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(void* source, void* flags) throw();
    ~BGSObjectInstance() throw()
    {
        TBO_InstanceData* p = spInstanceData;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }

    void* unused;
    TBO_InstanceData* spInstanceData;  // 0x08
};

void BGSEntryPoint_HandleEntryPoint(uint32_t id, void* context, BGSObjectInstance* handle, float* value) throw();

float AiFormulas_GetSpeechChallangeXP(uint32_t kind, TESObjectREFR* apRefTarget)
{
    float value = 0.0f;
    switch (kind)
    {
    case 1:
    case 4:
        value = fAVDCharismaXPEasy_uValue_str;
        break;
    case 2:
        value = fAVDCharismaXPMedium_uValue_str;
        break;
    case 3:
        value = fAVDCharismaXPHard_uValue_str;
        break;
    }
    BGSObjectInstance instance(apRefTarget, 0);
    BGSEntryPoint_HandleEntryPoint(0x79, pPlayer, &instance, &value);
    return value;
}
}   // namespace ns_AiFormulas_GetSpeechChallangeXP

// @f4 0x14065cf60  shared/formulas/AiFormulas.cpp:1008
namespace ns_AiFormulas_GetWaterKnockdownMult {
enum RACE_SIZE { RACE_SIZE_SMALL, RACE_SIZE_MEDIUM, RACE_SIZE_LARGE, RACE_SIZE_EXTRA_LARGE };

extern float fWaterKnockdownSizeSmall_uValue_str;  // fWaterKnockdownSizeSmall
extern float fWaterKnockdownSizeNormal_uValue_str;  // fWaterKnockdownSizeNormal
extern float fWaterKnockdownSizeLarge_uValue_str;  // fWaterKnockdownSizeLarge
extern float fWaterKnockdownSizeVeryLarge_uValue_str;  // fWaterKnockdownSizeHuge

namespace AiFormulas
{
	float GetWaterKnockdownMult(RACE_SIZE aeSize);

	// src: PC_PDB_2019 0x14065cf60
	float GetWaterKnockdownMult(RACE_SIZE aeSize)
	{
		float fMult = 1.0f;
		switch (aeSize) {
		case RACE_SIZE_SMALL:
			fMult = fWaterKnockdownSizeSmall_uValue_str;
			break;
		case RACE_SIZE_MEDIUM:
			fMult = fWaterKnockdownSizeNormal_uValue_str;
			break;
		case RACE_SIZE_LARGE:
			fMult = fWaterKnockdownSizeLarge_uValue_str;
			break;
		case RACE_SIZE_EXTRA_LARGE:
			fMult = fWaterKnockdownSizeVeryLarge_uValue_str;
			break;
		}
		return fMult;
	}
}
}   // namespace ns_AiFormulas_GetWaterKnockdownMult

// @f4 0x14065cfb0  shared/formulas/AiFormulas.cpp:1433
extern "C" float fFollowStopZoneMinMult_uValue_str;
extern "C" float fFollowSlowdownZoneWidth_uValue_str;

extern "C" float AiFormulas_GetFollowRadiusStop(float afbasePackRadius)
{
    float half = fFollowStopZoneMinMult_uValue_str;
    float threshold = fFollowSlowdownZoneWidth_uValue_str;

    float diff = afbasePackRadius - threshold;
    float product = half * afbasePackRadius;

    if (product > diff)
    {
        return product;
    }

    return diff;
}

// @f4 0x14065cfe0  shared/formulas/AiFormulas.cpp:1446
// Gives the radius back as it is.
float AiFormulas_GetFollowRadiusSlow(float afbasePackRadius)
{
    return afbasePackRadius;
}

// @f4 0x14065cff0  shared/formulas/AiFormulas.cpp:1453

extern const float fFollowMatchSpeedZoneWidth_uValue_str;

float AiFormulas::GetFollowRadiusStartMoving(float afbasePackRadius)
{
    return (0.5f * fFollowMatchSpeedZoneWidth_uValue_str) + afbasePackRadius;
}


// @f4 0x14065d010  shared/formulas/AiFormulas.cpp:1460
namespace ns_AiFormulas_GetFollowRadiusMatchSpeed {
extern "C" float fFollowMatchSpeedZoneWidth_uValue_str;

float AiFormulas_GetFollowRadiusMatchSpeed(float afbasePackRadius)
{
    float val = fFollowMatchSpeedZoneWidth_uValue_str;
    return val + afbasePackRadius;
}
}   // namespace ns_AiFormulas_GetFollowRadiusMatchSpeed

// @f4 0x14065d030  shared/formulas/AiFormulas.cpp:1440
extern "C" float fFollowWalkZoneMult_uValue_str;

float AiFormulas_GetFollowRadiusWalk(float afbasePackRadius)
{
    float factor = fFollowWalkZoneMult_uValue_str;
    return afbasePackRadius * factor;
}

// @f4 0x14065d360  shared/formulas/AiFormulas.cpp:1288
namespace ns_AiFormulas_ComputePickpocketSuccess {
extern float fPickPocketActorSkillBase_uValue_str;
extern float fPickPocketActorSkillMult_uValue_str;
extern float fPickPocketTargetSkillBase_uValue_str;
extern float fPickPocketTargetSkillMult_uValue_str;
extern float fPickPocketAmountBase_uValue_str;
extern float fPickPocketAmountMult_uValue_str;
extern float fPickPocketWeightBase_uValue_str;
extern float fPickPocketWeightMult_uValue_str;
extern float fPickPocketMinChance_uValue_str;
extern float fPickPocketMaxChance_uValue_str;
extern float fPickPocketPlaceChanceMult_uValue_str;

struct TBO_InstanceData
{
    virtual void unk00(uint32_t flags) = 0;

    long uiRefCount;

    void DecRef()
    {
        uint32_t newRefCount = _InterlockedDecrement(&uiRefCount);
        if (newRefCount == 0)
            unk00(1);
    }
};

class TESForm;
struct BGSObjectInstance
{
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

void BGSObjectInstance_ctor_TESForm(BGSObjectInstance* ref, void* source, bool flag);
void BGSEntryPoint_HandleEntryPoint(uint32_t code, void* context, BGSObjectInstance* first,
                   BGSObjectInstance* second, float* result);

// src: PC_PDB_2019 0x14065d360
int AiFormulas_ComputePickpocketSuccess(float first, float afTargetSkill, uint32_t auiValueStolen, float afWeightStolen,
                  Actor* apThief, Actor* apTarget, TESForm* apItemPickpocketing, bool aPlacingItem)
{
    BGSObjectInstance targetInstance;
    BGSObjectInstance itemInstance;

    float value = fPickPocketActorSkillMult_uValue_str * first + fPickPocketActorSkillBase_uValue_str;
    value = value + (fPickPocketTargetSkillMult_uValue_str * afTargetSkill + fPickPocketTargetSkillBase_uValue_str);
    value = value + (static_cast<float>(auiValueStolen) * fPickPocketAmountMult_uValue_str + fPickPocketAmountBase_uValue_str);
    value = value + (fPickPocketWeightMult_uValue_str * afWeightStolen + fPickPocketWeightBase_uValue_str);

    BGSObjectInstance_ctor_TESForm(&targetInstance, apTarget, false);
    BGSObjectInstance_ctor_TESForm(&itemInstance, apItemPickpocketing, false);
    BGSEntryPoint_HandleEntryPoint(0x38, apThief, &targetInstance, &itemInstance, &value);

    if (aPlacingItem)
        value *= fPickPocketPlaceChanceMult_uValue_str;

    value = value > fPickPocketMaxChance_uValue_str ? fPickPocketMaxChance_uValue_str
          : (value >= fPickPocketMinChance_uValue_str ? value : fPickPocketMinChance_uValue_str);

    int truncated = static_cast<int>(value);
    int adjusted = truncated + (value - static_cast<float>(truncated) >= 0.5f ? 1 : 0);
    float rounded = static_cast<float>(adjusted);
    int result = static_cast<int>(rounded);
    if (itemInstance.spInstanceData) itemInstance.spInstanceData->DecRef();
    if (targetInstance.spInstanceData) targetInstance.spInstanceData->DecRef();
    return result;
}
}   // namespace ns_AiFormulas_ComputePickpocketSuccess

// @f4 0x14065d510  shared/formulas/AiFormulas.cpp:1326
namespace ns_AiFormulas_ComputeTimeTillNextWander {
extern "C" float fAIMaxWanderTime_uValue_str;
extern "C" float fAIEnergyLevelMult_uValue_str;
extern "C" float fAIEnergyLevelBase_uValue_str;
extern "C" float BSRandom_Float(float a, float b);

float AiFormulas_ComputeTimeTillNextWander(int aiEngergyLevel)
{
    float xf = (float)aiEngergyLevel;
    float v = fAIMaxWanderTime_uValue_str - (xf * fAIEnergyLevelMult_uValue_str + fAIEnergyLevelBase_uValue_str);
    v *= 0.5f;
    return BSRandom_Float(0.0f, v);
}
}   // namespace ns_AiFormulas_ComputeTimeTillNextWander

// @f4 0x14065d5c0  shared/formulas/AiFormulas.cpp:1349
namespace ns_AiFormulas_ComputeRandomSandboxActivityStartAndDuration {
struct SettingValue // src: reasoned
{
    char pad[8];
    float f;
};

struct PerActivitySettings // src: reasoned
{
    SettingValue* StartMin;
    SettingValue* StartMax;
    SettingValue* DurMin;
    SettingValue* DurMax;
};

extern PerActivitySettings SandboxActivitySettings[];

float BSRandom_Float(float min, float max);

// AiFormulas::ComputeRandomSandboxActivityStartAndDuration // src: PDB 1.10.155
void __fastcall AiFormulas_ComputeRandomSandboxActivityStartAndDuration(
    int aiActivity,
    float* afStartOut,
    float* afDurationOut)
{
    PerActivitySettings* settings = &SandboxActivitySettings[aiActivity];
    float fStartMax = settings->StartMax->f;
    float fStartMin = settings->StartMin->f;
    if (fStartMin > fStartMax)
        fStartMax = fStartMax + 24.0f;
    float fStart = BSRandom_Float(fStartMin, fStartMax);
    if ((fStart - 24.0f) >= 0.0f)
        fStart = fStart - 24.0f;
    *afStartOut = fStart;
    *afDurationOut = BSRandom_Float(settings->DurMin->f, settings->DurMax->f);
}
}   // namespace ns_AiFormulas_ComputeRandomSandboxActivityStartAndDuration

// @f4 0x14065d660  shared/formulas/AiFormulas.cpp:1357
namespace ns_AiFormulas_ComputeRandomSandboxSubProcessDuration {
extern SettingT<GameSettingCollection> fSandboxDurationBase;
extern SettingT<GameSettingCollection> fSandboxEnergyMult;
extern SettingT<GameSettingCollection> fSandboxDurationRangeMult;

// Per sandbox sub-process type: the fSandboxDurationMult* and fSandboxEnergyMult* settings.
extern Setting* fSandboxDurationMultProc[7];
extern Setting* fSandboxEnergyMultProc[7];

namespace BSRandom {
float Float(float min, float max);
}

class AiFormulas
{
public:
    static float ComputeRandomSandboxSubProcessDuration(float energy, int type);
};

// src: PC_PDB_2019 0x14065d660
float AiFormulas::ComputeRandomSandboxSubProcessDuration(float afEngergyLevel, int aiProcIndex)
{
    float duration = (fSandboxEnergyMult.uValue.f * fSandboxEnergyMultProc[aiProcIndex]->uValue.f * afEngergyLevel + 1.0f) * (fSandboxDurationBase.uValue.f * fSandboxDurationMultProc[aiProcIndex]->uValue.f);
    float fdurationMin = (1.0f - fSandboxDurationRangeMult.uValue.f) * duration;
    float fdurationMax = (fSandboxDurationRangeMult.uValue.f + 1.0f) * duration;
    return BSRandom::Float(fdurationMin, fdurationMax);
}
}   // namespace ns_AiFormulas_ComputeRandomSandboxSubProcessDuration

// @f4 0x14065d6d0  shared/formulas/AiFormulas.cpp:1374
namespace ns_AiFormulas_AVDeriveUnarmedDamage {
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" float fAVDUnarmedDamageMult_uValue_str;

struct Vtbl {
    void* unk00;
    float (__fastcall* fn08)(void* self, void* arg);
};

struct Obj {
    uint64_t unk_field_1[11];
    Vtbl* vtbl;
};

extern "C" float AiFormulas_AVDeriveUnarmedDamage(void* apActor)
{
    Obj* pactor;
    if (apActor != nullptr) {
        pactor = reinterpret_cast<Obj*>(reinterpret_cast<uint8_t*>(apActor) - 0x58);
    } else {
        pactor = nullptr;
    }
    float half = fAVDUnarmedDamageMult_uValue_str;
    void* result = BSTSingletonImplicit_ActorValue_QInstance();
    void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(result) + 0x248);
    Vtbl* vtbl = pactor->vtbl;
    float value = vtbl->fn08(&pactor->vtbl, arg);
    return value * half;
}
}   // namespace ns_AiFormulas_AVDeriveUnarmedDamage

// @f4 0x14065d720  shared/formulas/AiFormulas.cpp:1392
namespace ns_AiFormulas_AVDeriveMeleeDamage {
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" float fAVDMeleeDamageMult_uValue_str;

struct Vtbl {
    void* unk00;
    float (__fastcall* fn08)(void* self, void* arg);
};

struct Obj {
    uint64_t unk_field_1[11];
    Vtbl* vtbl;
};

extern "C" float AiFormulas_AVDeriveMeleeDamage(void* apActor)
{
    Obj* pactor;
    if (apActor != nullptr) {
        pactor = reinterpret_cast<Obj*>(reinterpret_cast<uint8_t*>(apActor) - 0x58);
    } else {
        pactor = nullptr;
    }
    float half = fAVDMeleeDamageMult_uValue_str;
    void* result = BSTSingletonImplicit_ActorValue_QInstance();
    void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(result) + 0x248);
    Vtbl* vtbl = pactor->vtbl;
    float value = vtbl->fn08(&pactor->vtbl, arg);
    return value * half;
}
}   // namespace ns_AiFormulas_AVDeriveMeleeDamage

// @f4 0x14065d770  shared/formulas/AiFormulas.cpp:1598
struct Primary
{
    char pad[0x418];
    char* pRace;
};

bool AVDeriveRegenRate_CheckException_Actor_ActorValueInfo(Primary* self);
float BGSPropertySheet_GetPropertyValue(void* component, void* arg);

float AiFormulas_AVDeriveRegenRate(void* secondary, void* arg)
{
    float result = 0.0f;
    if (secondary)
    {
        Primary* pactor = (Primary*)((char*)secondary - 0x58);
        if (pactor && !AVDeriveRegenRate_CheckException_Actor_ActorValueInfo(pactor))
            result = BGSPropertySheet_GetPropertyValue(pactor->pRace + 0xa8, arg);
    }
    return result;
}

// @f4 0x14065d7e0  shared/formulas/AiFormulas.cpp:1411
// Same code as 0x14007b910 (matched). Original name unknown.

extern float fVoiceRateBase_uValue_str;

float AiFormulas_AVDeriveVoiceRate(const ActorValueOwner* apActor, const ActorValueInfo& arInfo)
{
    return fVoiceRateBase_uValue_str;
}

// @f4 0x14065d7f0  shared/formulas/AiFormulas.cpp:1668
// Same code as 0x14007b910 (matched). Original name unknown.

extern float fDefaultBowSpeedBonus_uValue_str;

float AiFormulas_AVDeriveBowSpeedBonus(const ActorValueOwner* apActor, const ActorValueInfo& arInfo)
{
    return fDefaultBowSpeedBonus_uValue_str;
}

// @f4 0x14065da30  shared/formulas/AiFormulas.cpp:1734
namespace ns_AiFormulas_AVDeriveActionPoints {
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance(void* self);
extern "C" float ActorValueOwner_GetClampedActorValue(void* self, void* param);
extern "C" float fAVDActionPointsMult_uValue_str;
extern "C" float fAVDActionPointsBase_uValue_str;

extern "C" float AiFormulas_AVDeriveActionPoints(void* apOwner)
{
    void* p = BSTSingletonImplicit_ActorValue_QInstance(apOwner);
    void* param = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x18);
    float c6 = fAVDActionPointsMult_uValue_str;
    float c7 = fAVDActionPointsBase_uValue_str;
    float v = ActorValueOwner_GetClampedActorValue(apOwner, param);
    return v * c6 + c7;
}
}   // namespace ns_AiFormulas_AVDeriveActionPoints

// @f4 0x14065da90  shared/formulas/AiFormulas.cpp:1746
namespace ns_AiFormulas_AVDeriveCarryWeight {
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance(void* self);
extern "C" float ActorValueOwner_GetClampedActorValue(void* self, void* param);
extern "C" float fAVDCarryWeightMult_uValue_str;
extern "C" float fAVDCarryWeightBase_uValue_str;

extern "C" float AiFormulas_AVDeriveCarryWeight(void* apOwner)
{
    void* p = BSTSingletonImplicit_ActorValue_QInstance(apOwner);
    void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x248);
    float k6 = fAVDCarryWeightMult_uValue_str;
    float k7 = fAVDCarryWeightBase_uValue_str;
    float v = ActorValueOwner_GetClampedActorValue(apOwner, arg);
    return v * k6 + k7;
}
}   // namespace ns_AiFormulas_AVDeriveCarryWeight

// @f4 0x14065daf0  shared/formulas/AiFormulas.cpp:1822
namespace ns_AiFormulas_AVDeriveHealth {
// addr: 0x14065daf0
// src: PC_PDB_2019 0x14065daf0
// src: public symbol name, PC_PDB_2019 0x14065daf0
// AiFormulas::AVDeriveHealth(apOwner, arInfo)

class LocalActorValueInfo;

class LocalActorValue
{
public:
    char pad00[0xc0];
    const LocalActorValueInfo* pEndurance;     // 0xc0
};

class ActorValueOwner
{
public:
    virtual void slot0();
    virtual float GetValue(const LocalActorValueInfo* akInfo) const;
    virtual float GetBaseValue(const LocalActorValueInfo* akInfo) const;
};

class ActorBase
{
public:
    virtual void v0();
    char pad08[0x50];
};

class Actor : public ActorBase, public ActorValueOwner
{
};

// BSTSingletonImplicit<ActorValue>::QInstance
LocalActorValue& BSTSingletonImplicit_ActorValue_QInstance();
// ActorValueInfo::ClampActorValue
float ActorValueInfo_ClampActorValue(const LocalActorValueInfo* apInfo, float afValue);
// Actor::GetLevel
uint16_t Actor_GetLevel(const Actor* apActor);

extern Actor* TESObjectREFR_pPlayerRefr;  // player
extern float fHealthEnduranceMult_uValue_str;             // health gained per endurance point per level
extern float fAVDHealthStartEndMult_uValue_str;             // health gained per endurance point
extern float fHealthEnduranceOffset_uValue_str;             // health gained per level

float AiFormulas_AVDeriveHealth(const ActorValueOwner* apOwner, const LocalActorValueInfo& arInfo)
{
    float fHealth = 0.0f;
    const Actor* pActor = static_cast<const Actor*>(apOwner);
    if (pActor && pActor == TESObjectREFR_pPlayerRefr)
    {
        const LocalActorValueInfo* pAV = BSTSingletonImplicit_ActorValue_QInstance().pEndurance;
        const LocalActorValueInfo* pClamp = BSTSingletonImplicit_ActorValue_QInstance().pEndurance;
        float fendurance = ActorValueInfo_ClampActorValue(pClamp, pActor->GetBaseValue(pAV));
        int iLevel = Actor_GetLevel(pActor) - 1;
        int iBonus = iLevel > 0 ? iLevel : 0;
        fHealth = (fHealthEnduranceMult_uValue_str * fendurance + fHealthEnduranceOffset_uValue_str) * (float)iBonus + fAVDHealthStartEndMult_uValue_str * fendurance;
    }
    return fHealth;
}
}   // namespace ns_AiFormulas_AVDeriveHealth

// @f4 0x14065dbe0  shared/formulas/AiFormulas.cpp:1759
namespace ns_AiFormulas_AVDeriveFatigueAPMax {
extern float fLethalFatigue_uValue_str;
extern float fFatigueAPMin_uValue_str;
extern float fFatigueAPCurve_uValue_str;

class ActorValueInfo;

class ActorValue
{
public:
    char pad00[8];
    const ActorValueInfo* pHealth;          // 0x08
    char pad10[0x1e0 - 0x10];
    const ActorValueInfo* pFatigue;         // 0x1e0
};


class ActorValueOwner
{
public:
    virtual void slot0();
    virtual float GetActorValue(const ActorValueInfo* akInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo* akInfo) const;
    virtual void GetBaseActorValue();
    virtual void SetBaseActorValue();
    virtual void ModBaseActorValue();
    virtual void ModActorValue();
    virtual float GetModifier(uint32_t aeModifier, const ActorValueInfo* akInfo) const;
};

class BGSEntryPoint
{
public:
    enum ENTRY_POINT { kAPMax = 0x9c };
    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apActor, ...);
};

class AiFormulas
{
public:
    static float AVDeriveFatigueAPMax(const ActorValueOwner* apOwner, const ActorValueInfo&);
};

// src: PC_PDB_2019 0x14065dbe0
float AiFormulas::AVDeriveFatigueAPMax(const ActorValueOwner* apOwner, const ActorValueInfo&)
{
    const ActorValueInfo* pInfo = BSTSingletonImplicit<ActorValue>::QInstance().pHealth;
    float fbaseMaxAP = apOwner->GetPermanentActorValue(pInfo);
    pInfo = BSTSingletonImplicit<ActorValue>::QInstance().pHealth;
    float ftempMaxAP = apOwner->GetModifier(1, pInfo);
    float ftotalMaxAP = ftempMaxAP + fbaseMaxAP;
    pInfo = BSTSingletonImplicit<ActorValue>::QInstance().pFatigue;
    float ffatigue = apOwner->GetActorValue(pInfo);
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kAPMax, (Actor*)((char*)apOwner - 0x58), &ffatigue);
    float fMin = fFatigueAPMin_uValue_str * ftotalMaxAP;
    float fResult = powf((fLethalFatigue_uValue_str - ffatigue) / fLethalFatigue_uValue_str, fFatigueAPCurve_uValue_str) * (ftotalMaxAP - fMin) + fMin;
    return fResult >= 0.0f ? fResult : 0.0f;
}
}   // namespace ns_AiFormulas_AVDeriveFatigueAPMax

// @f4 0x14065dd80  shared/formulas/AiFormulas.cpp:1853
namespace ns_AiFormulas_ModEarnedExperience {
extern const float fXPModMult_uValue_str;
extern const float real_3f800000;
extern const float fXPModBase_uValue_str;

void AiFormulas_ModEarnedExperience(float afXPModifier, float* arfXPOut)
{
    float result = (fXPModMult_uValue_str * afXPModifier + fXPModBase_uValue_str) * *arfXPOut;
    float one = real_3f800000;
    *arfXPOut = result;
    if (result > one)
        *arfXPOut = result;
    else
        *arfXPOut = one;
}
}   // namespace ns_AiFormulas_ModEarnedExperience

// @f4 0x14065ddc0  shared/formulas/AiFormulas.cpp:1869
namespace ns_AiFormulas_GetIntelligenceLevel {
// Threshold record: the intelligence-value threshold lives at +0x08.
struct IntelligenceThreshold {
    unsigned long long unk00;
    unsigned int threshold;
};

// Last (highest-priority) pointer of a three-entry descending pointer table.
extern IntelligenceThreshold* pActorIntelligenceArray_3;

// src: PC_PDB_2019 0x14065ddc0
class AiFormulas {
public:
    static unsigned int GetIntelligenceLevel(unsigned int auiIntelligenceValue);
};
unsigned int AiFormulas::GetIntelligenceLevel(unsigned int auiIntelligenceValue)
{
    unsigned int level = 0;
    unsigned int i = 3;
    IntelligenceThreshold** entry = &pActorIntelligenceArray_3;
    do {
        if (level != 0) return level;
        IntelligenceThreshold* p = *entry;
        if (auiIntelligenceValue >= p->threshold) level = i;
        --entry;
        --i;
    } while (i != 0);
    return level;
}
}   // namespace ns_AiFormulas_GetIntelligenceLevel

// @f4 0x14065ddf0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* AiFormulas_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x14065de00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AiFormulas_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, layout::BSResource_Entry_NiNode* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool AiFormulas_lambda_3917b636_operator_call(lambda_3917b636* key, layout::BSResource_RHandleType_Entry_NiNode* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, aHandle->pEntry, key->aeNewPriority);
    }
    return false;
}
}   // namespace ns_AiFormulas_lambda_3917b636_operator_call

// @f4 0x14065de50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AiFormulas_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool AiFormulas_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_AiFormulas_lambda_4b841932_operator_call

// @f4 0x14065dec0  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* bres;            // 0x00
    MaskResponder14b5* __this;    // 0x08
};

int AiFormulas_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->__this;
        unsigned char* flags = self->bres;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x14065df20  bsmain/Setting.h:728
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* bres;
    Checker* __this;
};

// Folds the checker's answer for the item into the result; always continues.
int AiFormulas_lambda_8070c6ed_operator_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->bres &= state->__this->Check(item);
    return 1;
}

// @f4 0x14065df90  shared/formulas/AiFormulas.cpp:1588
namespace ns_AVDeriveRegenRate_CheckException {
class ActorValueInfo;
class ActorValue;


class ActorValue {
public:
    char pad00[0x2a0];
    ActorValueInfo* pTarget;            // 0x2a0
};

class TESRace
{
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual bool Check(int arg);        // 0xe8
};

class Actor
{
public:
    bool GetEssential(bool arFlag) const;

    char pad00[0x418];
    TESRace* pRace;                     // 0x418
};

extern bool bHealthRegenFromRacePlayerOnly_uValue_str;
extern Actor* TESObjectREFR_pPlayerRefr;

namespace {

// src: PC_PDB_2019 0x14065df90
bool AVDeriveRegenRate_CheckException(const Actor& arActor, const ActorValueInfo& arInfo)
{
    if (&arInfo == BSTSingletonImplicit<ActorValue>::QInstance().pTarget
        && bHealthRegenFromRacePlayerOnly_uValue_str
        && &arActor != TESObjectREFR_pPlayerRefr
        && arActor.pRace->Check(0)
        && !arActor.GetEssential(true))
        return true;
    return false;
}

}
}   // namespace ns_AVDeriveRegenRate_CheckException

// @f4 0x14065e090  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AiFormulas_lambda_3f39df3e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool AiFormulas_lambda_3f39df3e_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_AiFormulas_lambda_3f39df3e_operator_call

// @f4 0x14065e110  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AiFormulas_lambda_63250898_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, layout::BSResource_Entry_BSAnimationDBData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool AiFormulas_lambda_63250898_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_AiFormulas_lambda_63250898_operator_call

// @f4 0x14065e1a0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool AiFormulas_lambda_87fd7ffc_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x14065e1c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AiFormulas_lambda_87fd7ffc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool AiFormulas_lambda_87fd7ffc_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_AiFormulas_lambda_87fd7ffc_helper_func_cdecl

// @f4 0x14065e230  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AiFormulas_lambda_7acc6c16_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool AiFormulas_lambda_7acc6c16_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_AiFormulas_lambda_7acc6c16_operator_call

// @f4 0x14065e280  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AiFormulas_lambda_7acc6c16_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AiFormulas_lambda_7acc6c16_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_AiFormulas_lambda_7acc6c16_helper_func_cdecl

// @f4 0x14065e5e0  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_FollowerDist {
uint32_t ArrayPartitionRecursive_FollowerDist(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_FollowerDist(Sorter* arArray, void* arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    if (aiLowIndex < aiHighIndex) {
        do {
            uint32_t pivotPosition = ArrayPartitionRecursive_FollowerDist(arArray, arFunctor, aiLowIndex, aiHighIndex);
            if (pivotPosition != 0)
                ArrayQuickSortRecursive_FollowerDist(arArray, arFunctor, aiLowIndex, pivotPosition - 1);
            if (pivotPosition >= arArray->count - 1)
                break;
            aiLowIndex = pivotPosition + 1;
        } while (aiLowIndex < aiHighIndex);
    }
}
}   // namespace ns_ArrayQuickSortRecursive_FollowerDist

// @f4 0x14065e740  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_cebdbe90 {

class TESForm {
public:
    uint64_t pad00[45];
    uint32_t pad168;
    uint32_t uFlags;
    uint32_t eAVType;
};

class ActorValueInfo : public TESForm {
public:
    bool IsRestricted() const {
        return ((uFlags >> 1) & 1) != 0;
    }
};

class Actor {
public:
    float GetActorValuePercentage(const ActorValueInfo& arInfo) const;
};

struct StimpakFunctor {
    Actor* pActor;
    float* pfLowestPct;
    ActorValueInfo** ppResult;

    void operator()(ActorValueInfo* apInfo) const {
        float fPct = pActor->GetActorValuePercentage(*apInfo);
        if (fPct >= *pfLowestPct) {
            return;
        }
        *pfLowestPct = fPct;
        *ppResult = apInfo;
    }
};

struct ForEachActorValueLambda {
    const int32_t* peAVType;
    const StimpakFunctor* pFunctor;

    void operator()(TESForm* apForm) const {
        ActorValueInfo* pInfo = static_cast<ActorValueInfo*>(apForm);
        if (pInfo) {
            int32_t eType = *peAVType;
            if (eType == 10 || static_cast<int32_t>(pInfo->eAVType) == eType) {
                if (!pInfo->IsRestricted()) {
                    (*pFunctor)(pInfo);
                }
            }
        }
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct iterator {
        T* pCur;
        iterator(T* apCur = nullptr) : pCur(apCur) {}
        T& operator*() const { return *pCur; }
        iterator& operator++() { ++pCur; return *this; }
        bool operator!=(const iterator& arOther) const { return pCur != arOther.pCur; }
    };
    iterator begin() {
        T* pResult = nullptr;
        if (size) {
            pResult = static_cast<T*>(data);
        }
        return iterator(pResult);
    }
    iterator end() {
        T* pResult = nullptr;
        if (size) {
            pResult = static_cast<T*>(data) + size;
        }
        return iterator(pResult);
    }
};

class TESDataHandler {
public:
    uint64_t eventSourceData[11];
    uint64_t singletonPad;
    void* pObjectList;
    BSTArray<TESForm*> pFormArrayA[159];

    // src: PC_PDB_2019 0x14065e740
    void ForEachFormOfType(ENUM_FORM_ID aeType, const ForEachActorValueLambda& arFunc);
};

void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, const ForEachActorValueLambda& arFunc) {
    for (TESForm* pform : pFormArrayA[aeType]) {
        arFunc(pform);
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_cebdbe90

// @f4 0x14065e800  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_FollowerDist {
uint32_t ArrayPartitionRecursive_FollowerDist(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_FollowerDist(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_FollowerDist(SortList* arArray, void* arFunctor)
{
    uint32_t count = arArray->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_FollowerDist(arArray, arFunctor, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_FollowerDist(arArray, arFunctor, 0, pivot - 1);
            if (pivot < arArray->count - 1)
                ArrayQuickSortRecursive_FollowerDist(arArray, arFunctor, pivot + 1, last);
        }
    }
}
}   // namespace ns_QuickSort_FollowerDist

// @f4 0x14065e880  bscore/bstarrayalg.inl:107
namespace ns_QuickSort_FollowerDist_BSScrapArrayAllocator {

// An array sorted in place; the element count sits at +0x18.  src: reasoned name
struct BSTArray_FollowerDist_BSScrapArrayAllocator {
    char unknown000[0x18];
    uint32_t iSize;

    void QuickSort_FollowerDist_BSScrapArrayAllocator();
};

uint32_t ArrayPartitionRecursive_FollowerDist(BSTArray_FollowerDist_BSScrapArrayAllocator* array, Less* less, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_FollowerDist(BSTArray_FollowerDist_BSScrapArrayAllocator* array, Less* less, uint32_t low, uint32_t high);

// Quick-sorts the whole array with the given ordering: partition, then sort each side.  src: reasoned name
template <class Compare>
inline void SortAll(BSTArray_FollowerDist_BSScrapArrayAllocator* array, Compare* compare)
{
    uint32_t count = array->iSize;
    if (count > 1) {
        uint32_t high = count - 1;
        if (0 < high) {
            uint32_t pivot = ArrayPartitionRecursive_FollowerDist(array, compare, 0, high);
            if (0 < pivot)
                ArrayQuickSortRecursive_FollowerDist(array, compare, 0, pivot - 1);
            if (pivot < array->iSize - 1)
                ArrayQuickSortRecursive_FollowerDist(array, compare, pivot + 1, high);
        }
    }
}

// Sorts the whole array.
void BSTArray_FollowerDist_BSScrapArrayAllocator::QuickSort_FollowerDist_BSScrapArrayAllocator()
{
    SortAll(this, &Less());
}
}   // namespace ns_QuickSort_FollowerDist_BSScrapArrayAllocator

// @f4 0x14065e900  bscore/BSScrapArray.inl:48
namespace ns_BSScrapArray_FollowerDist_ctor {
void BSTArray_FollowerDist_BSScrapArrayAllocator_ctor(void* apThis, unsigned int, unsigned int);

void* BSScrapArray_FollowerDist_ctor(void* apThis, unsigned int auiReserveSize, unsigned int auiInitialSize)
{
	BSTArray_FollowerDist_BSScrapArrayAllocator_ctor(apThis, auiReserveSize, auiInitialSize);
	return apThis;
}
}   // namespace ns_BSScrapArray_FollowerDist_ctor

// @f4 0x14065e920  bscore/BSTArray.inl:72
namespace ns_BSTArray_FollowerDist_BSScrapArrayAllocator_ctor {
class BSScrapArrayAllocator {
};

extern void BSTArrayBase_ctor(BSTArrayBase*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t);

class BSTArray_FollowerDist_BSScrapArrayAllocator : public BSScrapArrayAllocator {
public:
    uint64_t pScrapHeap;
    uint64_t pBuffer;
    uint32_t uiAllocSize;
    uint32_t unk14;
    BSTArrayBase base;

    BSTArray_FollowerDist_BSScrapArrayAllocator* BSTArray_FollowerDist_BSScrapArrayAllocator_ctor(uint32_t a2, uint32_t a3);
};

BSTArray_FollowerDist_BSScrapArrayAllocator* BSTArray_FollowerDist_BSScrapArrayAllocator::BSTArray_FollowerDist_BSScrapArrayAllocator_ctor(uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    BSTArrayBase_ctor(&base);
    uint32_t cap = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    bool ok = BSTArrayBase_InitialReserve(&base, functor, cap, 0x18);
    if (ok && aiInitialSize != 0) { base.size = aiInitialSize; }
    return this;
}
}   // namespace ns_BSTArray_FollowerDist_BSScrapArrayAllocator_ctor

// @f4 0x14065e9d0
namespace ns_BSScrapArray_FollowerDist_dtor {
struct FollowerDist;  // FollowerDist
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<FollowerDist, BSScrapArrayAllocator>
struct FollowerDistArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_FollowerDist_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void FollowerDistArrayScrap::BSScrapArray_FollowerDist_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_FollowerDist_dtor

// @f4 0x14065ea00  bscore/BSTArray.inl:155
namespace ns_BSTArray_FollowerDist_BSScrapArrayAllocator_dtor {
struct BSTArray_FollowerDist_BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_FollowerDist_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSTArray_FollowerDist_BSScrapArrayAllocator* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray_FollowerDist_BSScrapArrayAllocator::BSTArray_FollowerDist_BSScrapArrayAllocator_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_FollowerDist_BSScrapArrayAllocator_dtor

// @f4 0x14065ead0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_FollowerDist_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_FollowerDist_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_FollowerDist_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_FollowerDist_BSScrapArrayAllocator_Clear

// @f4 0x14065eb30  bscore/BSTArray.inl:1486
namespace ns_BSTArray_FollowerDist_BSScrapArrayAllocator_InitialReserve {
class ScrapArray : public BSScrapArrayAllocator
{
public:
    void BSTArray_FollowerDist_BSScrapArrayAllocator_InitialReserve(uint32_t count);

    BSTArrayBase base;      // 0x18
};

// BSTArrayBase member (not declared in BSTArray.h yet): sizes the block for count items.
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// Reserves room for count 24-byte items.
void ScrapArray::BSTArray_FollowerDist_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 0x18);
}
}   // namespace ns_BSTArray_FollowerDist_BSScrapArrayAllocator_InitialReserve

// @f4 0x14065eb70  bscore/BSTArray.inl:1495
namespace ns_BSTArray_FollowerDist_BSScrapArrayAllocator_InitialSetup {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vftable, addressed directly
// (the checker compares resolved addresses).
extern char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;

// Stand-ins (Q5 flagged until include/ has the classes).
struct Base {
    uint32_t iSize;          // +0x00
};

class Cls {
public:
    void* pScrapHeap;            // +0x00
    void* pBuffer;            // +0x08
    void* unk10;            // +0x10
    Base f18;      // +0x18

    bool BSTArray_FollowerDist_BSScrapArrayAllocator_InitialSetup(uint32_t a2, uint32_t a3);
};

struct FunctorF {
    void* vtbl;
    void* owner;
};

extern bool BSTArrayBase_InitialReserve(Base*, FunctorF*, uint32_t, uint32_t);

bool Cls::BSTArray_FollowerDist_BSScrapArrayAllocator_InitialSetup(uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    FunctorF functor;
    functor.owner = this;
    f18.iSize = 0;
    functor.vtbl = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    uint32_t m = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
    bool bres = BSTArrayBase_InitialReserve(&f18, &functor, m, 0x18);
    if (bres && aiInitialSize != 0) {
        f18.iSize = aiInitialSize;
    }
    return bres;
}
}   // namespace ns_BSTArray_FollowerDist_BSScrapArrayAllocator_InitialSetup

// @f4 0x14065ebd0  shared/ai/ActorValue.h:194
namespace ns_ActorValue_QAGILITY {
struct LookupResult
{
    uint64_t unk00[3];
    void*    value; // 0x18
};

struct LookupSource;
LookupResult* BSTSingletonImplicit_ActorValue_QInstance(LookupSource* source);

// Returns the value field of the source's lookup result.
void* ActorValue_QAGILITY(LookupSource* source)
{
    return BSTSingletonImplicit_ActorValue_QInstance(source)->value;
}
}   // namespace ns_ActorValue_QAGILITY

// @f4 0x14065ec00  shared/ai/ActorValue.h:215
namespace ns_ActorValue_QENDURANCE {
// ActorValue_QENDURANCE: the pointer at +0xC0 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct ActorValue {
    uint64_t pABSORB_CHANCE;  // 00
    uint64_t pACTION_POINTS;  // 08
    uint64_t pAGGRESSION;  // 10
    uint64_t pAGILITY;  // 18
    uint64_t pAIM_STABILITY;  // 20
    uint64_t pALCHEMY;  // 28
    uint64_t pANIMATION_MULT;  // 30
    uint64_t pARMOR_PERKS;  // 38
    uint64_t pASSISTANCE;  // 40
    uint64_t pATTACK_DAMAGE_MULT;  // 48
    uint64_t pBLINDNESS;  // 50
    uint64_t pBLOCK;  // 58
    uint64_t pBLOODY_MESS;  // 60
    uint64_t pBOW_SPEED_BONUS;  // 68
    uint64_t pBOW_STAGGER_BONUS;  // 70
    uint64_t pBRAIN_CONDITION;  // 78
    uint64_t pCARRY_WEIGHT;  // 80
    uint64_t pCHARISMA;  // 88
    uint64_t pCOMBAT_HEALTH_REGEN_MULT;  // 90
    uint64_t pCONFIDENCE;  // 98
    uint64_t pCRITICAL_CHANCE;  // A0
    uint64_t pDAMAGE_RESISTANCE;  // A8
    uint64_t pDEAFNESS;  // B0
    uint64_t pENCHANTING;  // B8
    void*    pENDURANCE;  // C0
};

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QENDURANCE()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->pENDURANCE;
}
}   // namespace ns_ActorValue_QENDURANCE

// @f4 0x14065ec20  shared/ai/ActorValue.h:251
namespace ns_ActorValue_QFATIGUE {
// ActorValue_QFATIGUE: the pointer at +0x1E0 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct ActorValue {
    uint64_t pABSORB_CHANCE;  // 00
    uint64_t pACTION_POINTS;  // 08
    uint64_t pAGGRESSION;  // 10
    uint64_t pAGILITY;  // 18
    uint64_t pAIM_STABILITY;  // 20
    uint64_t pALCHEMY;  // 28
    uint64_t pANIMATION_MULT;  // 30
    uint64_t pARMOR_PERKS;  // 38
    uint64_t pASSISTANCE;  // 40
    uint64_t pATTACK_DAMAGE_MULT;  // 48
    uint64_t pBLINDNESS;  // 50
    uint64_t pBLOCK;  // 58
    uint64_t pBLOODY_MESS;  // 60
    uint64_t pBOW_SPEED_BONUS;  // 68
    uint64_t pBOW_STAGGER_BONUS;  // 70
    uint64_t pBRAIN_CONDITION;  // 78
    uint64_t pCARRY_WEIGHT;  // 80
    uint64_t pCHARISMA;  // 88
    uint64_t pCOMBAT_HEALTH_REGEN_MULT;  // 90
    uint64_t pCONFIDENCE;  // 98
    uint64_t pCRITICAL_CHANCE;  // A0
    uint64_t pDAMAGE_RESISTANCE;  // A8
    uint64_t pDEAFNESS;  // B0
    uint64_t pENCHANTING;  // B8
    uint64_t pENDURANCE;  // C0
    uint64_t pENDURANCE_CONDITION;  // C8
    uint64_t pEXPERIENCE;  // D0
    uint64_t pHEALTH;  // D8
    uint64_t pHEAL_RATE_MULT;  // E0
    uint64_t pIDLE_CHATTER_TIME_MIN;  // E8
    uint64_t pIDLE_CHATTER_TIME_MAX;  // F0
    uint64_t pIGNORE_CRIPPLED_LIMBS;  // F8
    uint64_t pINTELLIGENCE;  // 100
    uint64_t pINVISIBILITY;  // 108
    uint64_t pKARMA;  // 110
    uint64_t pLEFT_ATTACK_CONDITION;  // 118
    uint64_t pLEFT_ITEM_CHARGE;  // 120
    uint64_t pLEFT_MOBILITY_CONDITION;  // 128
    uint64_t pLEFT_WEAPON_SPEED_MULT;  // 130
    uint64_t pLOCKPICKING;  // 138
    uint64_t pLUCK;  // 140
    uint64_t pMASS;  // 148
    uint64_t pMELEE_DAMAGE;  // 150
    uint64_t pMORALITY;  // 158
    uint64_t pMOVEMENT_NOISE_MULT;  // 160
    uint64_t pNIGHT_EYE_BONUS;  // 168
    uint64_t pPERCEPTION;  // 170
    uint64_t pPERCEPTION_CONDITION;  // 178
    uint64_t pPICKPOCKET;  // 180
    uint64_t pPOISON_RESISTANCE;  // 188
    uint64_t pPOWER_ARMOR_BATTERY;  // 190
    uint64_t pPOWER_ARMOR_HEAD_CONDITION;  // 198
    uint64_t pPOWER_ARMOR_TORSO_CONDITION;  // 1A0
    uint64_t pPOWER_ARMOR_LEFT_ARM_CONDITION;  // 1A8
    uint64_t pPOWER_ARMOR_RIGHT_ARM_CONDITION;  // 1B0
    uint64_t pPOWER_ARMOR_LEFT_LEG_CONDITION;  // 1B8
    uint64_t pPOWER_ARMOR_RIGHT_LEG_CONDITION;  // 1C0
    uint64_t pRAD_HEALTH_MAX;  // 1C8
    uint64_t pRADS;  // 1D0
    uint64_t pFATIGUE_AP_MAX;  // 1D8
    void*    pFATIGUE;  // 1E0
};

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QFATIGUE()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->pFATIGUE;
}
}   // namespace ns_ActorValue_QFATIGUE

// @f4 0x14065ec40  shared/ai/ActorValue.h:249
namespace ns_ActorValue_QRADS {
// ActorValue_QRADS: the pointer at +0x1D0 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct ActorValue {
    uint64_t pABSORB_CHANCE;  // 00
    uint64_t pACTION_POINTS;  // 08
    uint64_t pAGGRESSION;  // 10
    uint64_t pAGILITY;  // 18
    uint64_t pAIM_STABILITY;  // 20
    uint64_t pALCHEMY;  // 28
    uint64_t pANIMATION_MULT;  // 30
    uint64_t pARMOR_PERKS;  // 38
    uint64_t pASSISTANCE;  // 40
    uint64_t pATTACK_DAMAGE_MULT;  // 48
    uint64_t pBLINDNESS;  // 50
    uint64_t pBLOCK;  // 58
    uint64_t pBLOODY_MESS;  // 60
    uint64_t pBOW_SPEED_BONUS;  // 68
    uint64_t pBOW_STAGGER_BONUS;  // 70
    uint64_t pBRAIN_CONDITION;  // 78
    uint64_t pCARRY_WEIGHT;  // 80
    uint64_t pCHARISMA;  // 88
    uint64_t pCOMBAT_HEALTH_REGEN_MULT;  // 90
    uint64_t pCONFIDENCE;  // 98
    uint64_t pCRITICAL_CHANCE;  // A0
    uint64_t pDAMAGE_RESISTANCE;  // A8
    uint64_t pDEAFNESS;  // B0
    uint64_t pENCHANTING;  // B8
    uint64_t pENDURANCE;  // C0
    uint64_t pENDURANCE_CONDITION;  // C8
    uint64_t pEXPERIENCE;  // D0
    uint64_t pHEALTH;  // D8
    uint64_t pHEAL_RATE_MULT;  // E0
    uint64_t pIDLE_CHATTER_TIME_MIN;  // E8
    uint64_t pIDLE_CHATTER_TIME_MAX;  // F0
    uint64_t pIGNORE_CRIPPLED_LIMBS;  // F8
    uint64_t pINTELLIGENCE;  // 100
    uint64_t pINVISIBILITY;  // 108
    uint64_t pKARMA;  // 110
    uint64_t pLEFT_ATTACK_CONDITION;  // 118
    uint64_t pLEFT_ITEM_CHARGE;  // 120
    uint64_t pLEFT_MOBILITY_CONDITION;  // 128
    uint64_t pLEFT_WEAPON_SPEED_MULT;  // 130
    uint64_t pLOCKPICKING;  // 138
    uint64_t pLUCK;  // 140
    uint64_t pMASS;  // 148
    uint64_t pMELEE_DAMAGE;  // 150
    uint64_t pMORALITY;  // 158
    uint64_t pMOVEMENT_NOISE_MULT;  // 160
    uint64_t pNIGHT_EYE_BONUS;  // 168
    uint64_t pPERCEPTION;  // 170
    uint64_t pPERCEPTION_CONDITION;  // 178
    uint64_t pPICKPOCKET;  // 180
    uint64_t pPOISON_RESISTANCE;  // 188
    uint64_t pPOWER_ARMOR_BATTERY;  // 190
    uint64_t pPOWER_ARMOR_HEAD_CONDITION;  // 198
    uint64_t pPOWER_ARMOR_TORSO_CONDITION;  // 1A0
    uint64_t pPOWER_ARMOR_LEFT_ARM_CONDITION;  // 1A8
    uint64_t pPOWER_ARMOR_RIGHT_ARM_CONDITION;  // 1B0
    uint64_t pPOWER_ARMOR_LEFT_LEG_CONDITION;  // 1B8
    uint64_t pPOWER_ARMOR_RIGHT_LEG_CONDITION;  // 1C0
    uint64_t pRAD_HEALTH_MAX;  // 1C8
    void*    pRADS;  // 1D0
};

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QRADS()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->pRADS;
}
}   // namespace ns_ActorValue_QRADS

// @f4 0x14065ec60  shared/ai/ActorValue.h:265
namespace ns_ActorValue_QSTRENGTH {
// ActorValue_QSTRENGTH: the pointer at +0x248 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct ActorValue {
    uint64_t pABSORB_CHANCE;  // 00
    uint64_t pACTION_POINTS;  // 08
    uint64_t pAGGRESSION;  // 10
    uint64_t pAGILITY;  // 18
    uint64_t pAIM_STABILITY;  // 20
    uint64_t pALCHEMY;  // 28
    uint64_t pANIMATION_MULT;  // 30
    uint64_t pARMOR_PERKS;  // 38
    uint64_t pASSISTANCE;  // 40
    uint64_t pATTACK_DAMAGE_MULT;  // 48
    uint64_t pBLINDNESS;  // 50
    uint64_t pBLOCK;  // 58
    uint64_t pBLOODY_MESS;  // 60
    uint64_t pBOW_SPEED_BONUS;  // 68
    uint64_t pBOW_STAGGER_BONUS;  // 70
    uint64_t pBRAIN_CONDITION;  // 78
    uint64_t pCARRY_WEIGHT;  // 80
    uint64_t pCHARISMA;  // 88
    uint64_t pCOMBAT_HEALTH_REGEN_MULT;  // 90
    uint64_t pCONFIDENCE;  // 98
    uint64_t pCRITICAL_CHANCE;  // A0
    uint64_t pDAMAGE_RESISTANCE;  // A8
    uint64_t pDEAFNESS;  // B0
    uint64_t pENCHANTING;  // B8
    uint64_t pENDURANCE;  // C0
    uint64_t pENDURANCE_CONDITION;  // C8
    uint64_t pEXPERIENCE;  // D0
    uint64_t pHEALTH;  // D8
    uint64_t pHEAL_RATE_MULT;  // E0
    uint64_t pIDLE_CHATTER_TIME_MIN;  // E8
    uint64_t pIDLE_CHATTER_TIME_MAX;  // F0
    uint64_t pIGNORE_CRIPPLED_LIMBS;  // F8
    uint64_t pINTELLIGENCE;  // 100
    uint64_t pINVISIBILITY;  // 108
    uint64_t pKARMA;  // 110
    uint64_t pLEFT_ATTACK_CONDITION;  // 118
    uint64_t pLEFT_ITEM_CHARGE;  // 120
    uint64_t pLEFT_MOBILITY_CONDITION;  // 128
    uint64_t pLEFT_WEAPON_SPEED_MULT;  // 130
    uint64_t pLOCKPICKING;  // 138
    uint64_t pLUCK;  // 140
    uint64_t pMASS;  // 148
    uint64_t pMELEE_DAMAGE;  // 150
    uint64_t pMORALITY;  // 158
    uint64_t pMOVEMENT_NOISE_MULT;  // 160
    uint64_t pNIGHT_EYE_BONUS;  // 168
    uint64_t pPERCEPTION;  // 170
    uint64_t pPERCEPTION_CONDITION;  // 178
    uint64_t pPICKPOCKET;  // 180
    uint64_t pPOISON_RESISTANCE;  // 188
    uint64_t pPOWER_ARMOR_BATTERY;  // 190
    uint64_t pPOWER_ARMOR_HEAD_CONDITION;  // 198
    uint64_t pPOWER_ARMOR_TORSO_CONDITION;  // 1A0
    uint64_t pPOWER_ARMOR_LEFT_ARM_CONDITION;  // 1A8
    uint64_t pPOWER_ARMOR_RIGHT_ARM_CONDITION;  // 1B0
    uint64_t pPOWER_ARMOR_LEFT_LEG_CONDITION;  // 1B8
    uint64_t pPOWER_ARMOR_RIGHT_LEG_CONDITION;  // 1C0
    uint64_t pRAD_HEALTH_MAX;  // 1C8
    uint64_t pRADS;  // 1D0
    uint64_t pFATIGUE_AP_MAX;  // 1D8
    uint64_t pFATIGUE;  // 1E0
    uint64_t pREFLECT_DAMAGE;  // 1E8
    uint64_t pRESTORE_CONDITION_RATE;  // 1F0
    uint64_t pRIGHT_ATTACK_CONDITION;  // 1F8
    uint64_t pRIGHT_ITEM_CHARGE;  // 200
    uint64_t pRIGHT_MOBILITY_CONDITION;  // 208
    uint64_t pROTATION_SPEED_CONDITION;  // 210
    uint64_t pSHIELD_PERKS;  // 218
    uint64_t pSHOUT_RECOVERY_MULT;  // 220
    uint64_t pSNEAK;  // 228
    uint64_t pSPEECHCRAFT;  // 230
    uint64_t pSPEED_MULT;  // 238
    uint64_t pSTAMINA;  // 240
    void*    pSTRENGTH;  // 248
};

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QSTRENGTH()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->pSTRENGTH;
}
}   // namespace ns_ActorValue_QSTRENGTH

// @f4 0x14065ec80  bscore/BSTArray.inl:380
namespace ns_BSTArray_FollowerDist_BSScrapArrayAllocator_SetSize {
struct FollowerDist;  // FollowerDist
class ScrapHeap;

// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<FollowerDist, BSScrapArrayAllocator>
struct FollowerDistArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool FollowerDistArrayScrap::SetSize(uint32_t aiNewSize)
{
    bool bres = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        bres = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            bres = BSScrapArrayAllocator_Allocate(this, aiNewSize, 24  /* sizeof(FollowerDist) */);
        } else {
            bres = BSScrapArrayAllocator_Reallocate(this, aiNewSize, size, 0, 0, 24  /* sizeof(FollowerDist) */);
        }
    }
    if (bres) {
        size = aiNewSize;
    }
    return bres;
}
}   // namespace ns_BSTArray_FollowerDist_BSScrapArrayAllocator_SetSize

// @f4 0x14065ed10  bscore/BSTArray.inl:1300
namespace ns_BSTArray_FollowerDist_BSScrapArrayAllocator_Swap {
struct Entry
{
    uint8_t unknown000[0x18];
};

struct BSTArray_FollowerDist_BSScrapArrayAllocator
{
    uint8_t unknown000[8];
    Entry* pBuffer;
};

void BSTArrayInternal_SwapElements(const Entry* first, const Entry* second, uint8_t* result, uint32_t size);

void BSTArray_FollowerDist_BSScrapArrayAllocator_Swap(BSTArray_FollowerDist_BSScrapArrayAllocator* object, uint32_t aiIndex1, uint32_t aiIndex2)
{
    uint8_t result[0x18];
    BSTArrayInternal_SwapElements(&object->pBuffer[aiIndex1], &object->pBuffer[aiIndex2], result, 0x18);
}
}   // namespace ns_BSTArray_FollowerDist_BSScrapArrayAllocator_Swap

// @f4 0x14065ed50  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_FollowerDist_24_Swap {
void BSTArrayInternal_SwapElements(void* apA, void* apB, void* apBuffer, unsigned int auiSize);

void BSTArrayInternal_SwapItems_FollowerDist_24_Swap(void* apItem1, void* apItem2)
{
	char tempBuffer[24];
	BSTArrayInternal_SwapElements(apItem1, apItem2, tempBuffer, 24);
}
}   // namespace ns_BSTArrayInternal_SwapItems_FollowerDist_24_Swap

// @f4 0x1429dc0f0  shared/formulas/AiFormulas.cpp:735
namespace ns_init_CommandModeActivatePackageDO_SC {
extern unsigned char CommandModeActivatePackageDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_CommandModeActivatePackageDO_SC();

void init_CommandModeActivatePackageDO_SC()
{
    BGSDefaultObject_ctor(CommandModeActivatePackageDO_SC, "CommandModeActivatePackage_DO", 0x52, "Package used when the player gives a companion the command to activate something.");
    atexit_atonexit(atexit_CommandModeActivatePackageDO_SC);
}
}   // namespace ns_init_CommandModeActivatePackageDO_SC

// @f4 0x1429dc130  shared/formulas/AiFormulas.cpp:734
namespace ns_init_CommandModeTravelPackageDO_SC {
extern unsigned char CommandModeTravelPackageDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_CommandModeTravelPackageDO_SC();

void init_CommandModeTravelPackageDO_SC()
{
    BGSDefaultObject_ctor(CommandModeTravelPackageDO_SC, "CommandModeTravelPackage_DO", 0x52, "Package used when the player gives a companion the command to travel to somewhere.");
    atexit_atonexit(atexit_CommandModeTravelPackageDO_SC);
}
}   // namespace ns_init_CommandModeTravelPackageDO_SC

// @f4 0x1429dc170  bscore/bscoremath.h:47
namespace ns_init_DEG_15_AiFormulas {
extern float DEG_1_AiFormulas;
extern float DEG_15_AiFormulas;

// Recomputes the derived value as fifteen times the base value.
void init_DEG_15_AiFormulas()
{
    DEG_15_AiFormulas = DEG_1_AiFormulas * 15.0f;
}
}   // namespace ns_init_DEG_15_AiFormulas

// @f4 0x1429dc190  bscore/bscoremath.h:44
namespace ns_init_DEG_1_AiFormulas {
extern float DEG_TO_RAD_AiFormulas;
extern float DEG_1_AiFormulas;

void init_DEG_1_AiFormulas()
{
    DEG_1_AiFormulas = DEG_TO_RAD_AiFormulas;
}
}   // namespace ns_init_DEG_1_AiFormulas

// @f4 0x1429dc1b0  bscore/bscoremath.h:52
namespace ns_init_DEG_90_AiFormulas {
extern float DEG_1_AiFormulas;
extern float DEG_90_AiFormulas;

void init_DEG_90_AiFormulas()
{
	DEG_90_AiFormulas = 90.0f * DEG_1_AiFormulas;
}
}   // namespace ns_init_DEG_90_AiFormulas

// @f4 0x1429dc1d0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_AiFormulas[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AiFormulas()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_AiFormulas, 0);
}

// @f4 0x1429dc1e0  shared/formulas/AiFormulas.cpp:736
namespace ns_init_LeaveWorkstationPackageDO_SC {
extern unsigned char LeaveWorkstationPackageDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_LeaveWorkstationPackageDO_SC();

void init_LeaveWorkstationPackageDO_SC()
{
    BGSDefaultObject_ctor(LeaveWorkstationPackageDO_SC, "LeaveWorkstationPackage_DO", 0x52, "Package used when the player activates a crafting station or terminal that is in use.");
    atexit_atonexit(atexit_LeaveWorkstationPackageDO_SC);
}
}   // namespace ns_init_LeaveWorkstationPackageDO_SC

// @f4 0x1429dc220  shared/formulas/AiFormulas.cpp:737
namespace ns_init_LinkedRefBroadcastSpeaker_DO {
extern unsigned char LinkedRefBroadcastSpeaker_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_LinkedRefBroadcastSpeaker_DO();

void init_LinkedRefBroadcastSpeaker_DO()
{
    BGSDefaultObject_ctor(LinkedRefBroadcastSpeaker_DO, "LinkedRefBroadcastSpeakerKeyword", 4, "Keyword used to have a linked ref say the same line of as its linked Ref");
    atexit_atonexit(atexit_LinkedRefBroadcastSpeaker_DO);
}
}   // namespace ns_init_LinkedRefBroadcastSpeaker_DO

// @f4 0x1429dc260  shared/formulas/AiFormulas.cpp:1578
namespace ns_init_bHealthRegenFromRacePlayerOnly {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bHealthRegenFromRacePlayerOnly;   // INISetting "bHealthRegenFromRacePlayerOnly:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bHealthRegenFromRacePlayerOnly();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bHealthRegenFromRacePlayerOnly:General": registers it with the INISettingCollection.
// src: STRING "bHealthRegenFromRacePlayerOnly:General" (the key of the setting at bHealthRegenFromRacePlayerOnly)
void InitINISetting_bHealthRegenFromRacePlayerOnly_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bHealthRegenFromRacePlayerOnly);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bHealthRegenFromRacePlayerOnly);
}
}   // namespace ns_init_bHealthRegenFromRacePlayerOnly

// @f4 0x1429e0c40  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_AiFormulas;
extern float fBS2HkScaleSC_AiFormulas;

void init_bhkConvert_fBS2HkScaleSC_AiFormulas()
{
    fBS2HkScaleSC_AiFormulas = 1.0f / fHk2BSScaleSC_AiFormulas;
}

// @f4 0x1429e41c0  shared/formulas/AiFormulas.cpp:485
namespace ns_init_fFlyingActorDefaultTurningSpeed {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void Add(void*);
};

extern Object* SettingT_GameSettingCollection_pCollection;
extern __declspec(thread) int etMemContextS;
extern float fFlyingActorDefaultTurningSpeed_uValue_str;
extern float DEG_90_AiFormulas;
extern unsigned char fFlyingActorDefaultTurningSpeed[];
void SettingT_GameSettingCollection_InitCollection(float);
void atexit_atonexit(void (*)());
void atexit_fFlyingActorDefaultTurningSpeed();

void init_fFlyingActorDefaultTurningSpeed()
{
    fFlyingActorDefaultTurningSpeed_uValue_str = DEG_90_AiFormulas;
    int value = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection(DEG_90_AiFormulas);
    SettingT_GameSettingCollection_pCollection->Add(fFlyingActorDefaultTurningSpeed);
    etMemContextS = value;
    atexit_atonexit(atexit_fFlyingActorDefaultTurningSpeed);
}
}   // namespace ns_init_fFlyingActorDefaultTurningSpeed

// @f4 0x1429e5cf0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AiFormulas {
extern float DEG_15_AiFormulas;
extern float fMaxAngleToConsiderForwardC_AiFormulas;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_AiFormulas()
{
    fMaxAngleToConsiderForwardC_AiFormulas = DEG_15_AiFormulas;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AiFormulas

// @f4 0x1429e86a0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_AiFormulas {
extern float DEG_1_AiFormulas;
extern float fSmallAngleS_AiFormulas;

void init_Movement_Constants_fSmallAngleS_AiFormulas()
{
    fSmallAngleS_AiFormulas = DEG_1_AiFormulas;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_AiFormulas

// @f4 0x1429e86c0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AiFormulas {
extern float DEG_1_AiFormulas;
extern float fSmallAngleSpeedS_AiFormulas;

void init_Movement_Constants_fSmallAngleSpeedS_AiFormulas()
{
    fSmallAngleSpeedS_AiFormulas = DEG_1_AiFormulas;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AiFormulas

// @f4 0x1429ec260  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_AiFormulas {
extern float fBS2HkScaleSC_AiFormulas;
extern float vBS2HkScaleSC_AiFormulas;
extern float vBS2HkScaleSC_m128_f32_1_AiFormulas;
extern float vBS2HkScaleSC_m128_f32_2_AiFormulas;

void init_bhkConvert_vBS2HkScaleSC_AiFormulas()
{
	vBS2HkScaleSC_AiFormulas = fBS2HkScaleSC_AiFormulas;
	vBS2HkScaleSC_m128_f32_1_AiFormulas = fBS2HkScaleSC_AiFormulas;
	vBS2HkScaleSC_m128_f32_2_AiFormulas = fBS2HkScaleSC_AiFormulas;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_AiFormulas

// @f4 0x1429ec290  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_AiFormulas {
extern float fHk2BSScaleSC_AiFormulas;
extern float vHk2BSScaleSC_AiFormulas;
extern float vHk2BSScaleSC_m128_f32_1_AiFormulas;
extern float vHk2BSScaleSC_m128_f32_2_AiFormulas;

void init_bhkConvert_vHk2BSScaleSC_AiFormulas()
{
	vHk2BSScaleSC_AiFormulas = fHk2BSScaleSC_AiFormulas;
	vHk2BSScaleSC_m128_f32_1_AiFormulas = fHk2BSScaleSC_AiFormulas;
	vHk2BSScaleSC_m128_f32_2_AiFormulas = fHk2BSScaleSC_AiFormulas;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_AiFormulas

// @f4 0x142b71a90
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142b71b50
namespace ns_atexit_CommandModeActivatePackageDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CommandModeActivatePackageDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_CommandModeActivatePackageDO_SC() { BGSDefaultObject_dtor(&CommandModeActivatePackageDO_SC); }
}   // namespace ns_atexit_CommandModeActivatePackageDO_SC

// @f4 0x142b71b60
namespace ns_atexit_CommandModeTravelPackageDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CommandModeTravelPackageDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_CommandModeTravelPackageDO_SC() { BGSDefaultObject_dtor(&CommandModeTravelPackageDO_SC); }
}   // namespace ns_atexit_CommandModeTravelPackageDO_SC

// @f4 0x142b71b70
namespace ns_atexit_LeaveWorkstationPackageDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LeaveWorkstationPackageDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_LeaveWorkstationPackageDO_SC() { BGSDefaultObject_dtor(&LeaveWorkstationPackageDO_SC); }
}   // namespace ns_atexit_LeaveWorkstationPackageDO_SC

// @f4 0x142b71b80
namespace ns_atexit_LinkedRefBroadcastSpeaker_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LinkedRefBroadcastSpeaker_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_LinkedRefBroadcastSpeaker_DO() { BGSDefaultObject_dtor(&LinkedRefBroadcastSpeaker_DO); }
}   // namespace ns_atexit_LinkedRefBroadcastSpeaker_DO

// @f4 0x142b71b90
namespace ns_atexit_bHealthRegenFromRacePlayerOnly {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void Remove(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->Remove(this);
        Setting_dtor(this);
    }
};

// The INI setting "bHealthRegenFromRacePlayerOnly:General".
extern SettingT<INISettingCollection> bHealthRegenFromRacePlayerOnly;

// Exit-time destructor of the INI setting "bHealthRegenFromRacePlayerOnly:General".  src: STRING "bHealthRegenFromRacePlayerOnly:General" (the setting's key)
void DestroyINISetting_bHealthRegenFromRacePlayerOnly_General()
{
    bHealthRegenFromRacePlayerOnly.~SettingT();
}
}   // namespace ns_atexit_bHealthRegenFromRacePlayerOnly

// @f4 0x142b76450
namespace ns_atexit_fFlyingActorDefaultTurningSpeed {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting fFlyingActorDefaultTurningSpeed;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_fFlyingActorDefaultTurningSpeed()
{
    fFlyingActorDefaultTurningSpeed.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&fFlyingActorDefaultTurningSpeed);
    Setting_dtor(&fFlyingActorDefaultTurningSpeed);
}
}   // namespace ns_atexit_fFlyingActorDefaultTurningSpeed

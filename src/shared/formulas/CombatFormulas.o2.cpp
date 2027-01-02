// Functions of shared/formulas/CombatFormulas in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "ActorValueOwner.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include <xmmintrin.h>
#include "Setting.h"
#include <emmintrin.h>
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/Point3.h"
#include "Actor.h"
#include "TESForm.h"
#include "shared/TESObjectWEAP.h"
#include "BSTSingletonImplicit.h"
#include "AIProcess.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "types/BGSEquipSlot.h"
#include "types/BGSKeyword.h"
#include "types/AttackData.h"
#include "types/BGSAttackData.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/TESObjectCELL.h"
#include "types/LOADED_REF_DATA.h"
#include "types/ExtraDataList.h"
#include "IMovementState.h"
#include "types/BGSLocation.h"
#include "types/ActorMover.h"
#include "types/CombatController.h"
#include "types/TESFaction.h"
#include "types/BGSDialogueBranch.h"
#include "types/CastPowerItem.h"
#include "types/Perks.h"
#include "types/BipedAnim.h"
#include "types/BGSMaterialSwap.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSImpactDataSet.h"
#include "types/BGSMaterialType.h"
#include "types/BGSInstanceNamingRules.h"
#include "types/TESPackage.h"
#include "types/TESRace.h"
#include "types/TeleportPath.h"
#include "types/BGSTransform.h"
#include "types/DestructibleObjectData.h"
#include "enums/BSContainer.h"
#include "types/BGSEntryPoint.h"
#include "enums/ActorValue_AVType.h"
#include "enums/WEAPON_TYPE.h"
#include "types/BGSBodyPart.h"
#include "types/PART_DATA.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "shared/bscoremath.h"

// @f4 0x14065ef90  shared/formulas/CombatFormulas.cpp:1176
namespace ns_CombatFormulas_GetDamageSkillMultiplier {


extern float fDamageSkillMin_uValue_str;
extern float fDamageSkillMax_uValue_str;
extern float fDamagePCSkillMin_uValue_str;
extern float fDamagePCSkillMax_uValue_str;

float CombatFormulas_GetDamageSkillMultiplier(ActorValueOwner* apActor, float afSkillValue)
{
    if (apActor != 0)
    {
        if (apActor->GetIsPlayerOwner() != 0)
        {
            return ((fDamagePCSkillMax_uValue_str - fDamagePCSkillMin_uValue_str) * (afSkillValue * 0.01f)) + fDamagePCSkillMin_uValue_str;
        }
    }
    return ((fDamageSkillMax_uValue_str - fDamageSkillMin_uValue_str) * (afSkillValue * 0.01f)) + fDamageSkillMin_uValue_str;
}
}   // namespace ns_CombatFormulas_GetDamageSkillMultiplier

// @f4 0x14065f010  shared/formulas/CombatFormulas.cpp:1194
void CombatFormulas_CalcWeaponDamage_TESAmmo(void* a, void* b, void* c, float d, float e);

// Reasoned: CombatFormulas_CalcWeaponDamage_TESAmmo without the third argument.
void CombatFormulas_CalcWeaponDamage(void* apActorForm, void* apWeapon, float afCondition, float afDamageMultiplier)
{
    CombatFormulas_CalcWeaponDamage_TESAmmo(apActorForm, apWeapon, NULL, afCondition, afDamageMultiplier);
}

// @f4 0x14065f030  shared/formulas/CombatFormulas.cpp:1206
namespace ns_CombatFormulas_CalcWeaponDamage_TESAmmo {
class TESAmmo;
class ActorValueInfo {
public:
  char definition[0x170];
  int eAVType;
};
class ActorValue {
public:
  char attributes[0x150];
  ActorValueInfo *pMELEE_DAMAGE;
  char damageValues[0xf0];
  ActorValueInfo *pSTRENGTH;
  char specialValues[0x10];
  ActorValueInfo *pUNARMED_DAMAGE;
};
class ActorValueOwner;
struct ActorValueOps {
  void (*destroy)(ActorValueOwner *);
  float (*getValue)(const ActorValueOwner *, const ActorValueInfo &);
  void (*otherValueOperations[8])();
  bool (*isPlayer)(const ActorValueOwner *);
};
class ActorValueOwner {
public:
  ActorValueOps *ops;
  float get(const ActorValueInfo *value) const {
    return ops->getValue(this, *value);
  }
};
class TESForm {
public:
  char formData[0x1a];
  unsigned char cFormType;
  const ActorValueOwner *valueOwner() const {
    if (cFormType == 45)
      return reinterpret_cast<const ActorValueOwner *>(
          reinterpret_cast<const char *>(this) + 0x130);
    return reinterpret_cast<const ActorValueOwner *>(
        reinterpret_cast<const char *>(this) + 0x58);
  }
};
class TESObjectWEAP {
public:
  struct InstanceData {
    char attackData[0x120];
    ActorValueInfo *pSkill;
    char weaponProperties[0xf];
    signed char eType;
  };
};
extern float GamePlayFormulas_CalculateItemHealthDamageBonus(float);
extern float CombatFormulas_GetDamageSkillMultiplier(const ActorValueOwner *, float);
extern float TESObjectWEAP_CalculateAttackDamage(const TESObjectWEAP::InstanceData &,
                           const TESAmmo *);
extern ActorValue &BSTSingletonImplicit_ActorValue_QInstance();
extern float ActorValueOwner_GetClampedActorValue(const ActorValueOwner *, const ActorValueInfo &);
extern float fDamageWeaponMult_uValue_str, fDamageStrengthMult_uValue_str, fDamageStrengthBase_uValue_str;
class CombatFormulas {
public:
  static float CalcWeaponDamage(const TESForm *,
                                const TESObjectWEAP::InstanceData *,
                                const TESAmmo *, float, float);
};
// src: PC_PDB_2019 0x14065f030
float CombatFormulas::CalcWeaponDamage(
    const TESForm *apActorForm, const TESObjectWEAP::InstanceData *apWeapon,
    const TESAmmo *apAmmo, float afCondition, float afDamageMultiplier) {
  const ActorValueInfo *pskill = apWeapon ? apWeapon->pSkill : 0;
  const ActorValueOwner *actor = apActorForm ? apActorForm->valueOwner() : 0;
  float bonus = 0, meleeMult = 1, conditionBonus = 0;
  if (apWeapon) {
    switch (apWeapon->eType) {
    case WEAPON_ONE_HAND_SWORD:
    case WEAPON_ONE_HAND_DAGGER:
    case WEAPON_ONE_HAND_AXE:
    case WEAPON_ONE_HAND_MACE:
    case WEAPON_TWO_HAND_SWORD:
    case WEAPON_TWO_HAND_AXE:
      conditionBonus = GamePlayFormulas_CalculateItemHealthDamageBonus(afCondition);
      if (actor)
        meleeMult += actor->get(BSTSingletonImplicit_ActorValue_QInstance().pMELEE_DAMAGE);
      break;
    case WEAPON_NONE:
    case WEAPON_HAND_TO_HAND:
      if (actor)
        bonus = actor->get(BSTSingletonImplicit_ActorValue_QInstance().pUNARMED_DAMAGE);
      conditionBonus = GamePlayFormulas_CalculateItemHealthDamageBonus(afCondition);
      break;
    case WEAPON_BOW:
      conditionBonus = GamePlayFormulas_CalculateItemHealthDamageBonus(afCondition);
      break;
    case WEAPON_GUN:
      if (actor && !apAmmo)
        meleeMult += actor->get(BSTSingletonImplicit_ActorValue_QInstance().pMELEE_DAMAGE);
      break;
    }
  } else if (actor && !apAmmo) {
    bonus = actor->get(BSTSingletonImplicit_ActorValue_QInstance().pUNARMED_DAMAGE);
  }
  float fskill = actor && pskill && pskill->eAVType == ActorValue_AVType::SKILL
                         ? ActorValueOwner_GetClampedActorValue(actor, *pskill)
                         : 100.0f;
  float skillMult = actor && pskill && pskill->eAVType == 2
                        ? CombatFormulas_GetDamageSkillMultiplier(actor, fskill)
                        : 1.0f;
  float fdamageMult = skillMult * afDamageMultiplier * meleeMult;
  float fdamageWeapon = 0;
  if (apWeapon) {
    float baseMultiplier = fDamageWeaponMult_uValue_str;
    fdamageWeapon = TESObjectWEAP_CalculateAttackDamage(*apWeapon, apAmmo) * baseMultiplier;
  }
  if (actor && actor->ops->isPlayer(actor) && apWeapon &&
      apWeapon->eType == WEAPON_HAND_TO_HAND) {
    float strengthMult = fDamageStrengthMult_uValue_str;
    const ActorValueInfo *value = BSTSingletonImplicit_ActorValue_QInstance().pSTRENGTH;
    float strengthBase = fDamageStrengthBase_uValue_str;
    fdamageWeapon *= actor->get(value) * strengthMult + strengthBase;
  }
  return (fdamageWeapon + conditionBonus + bonus) * fdamageMult;
}
}   // namespace ns_CombatFormulas_CalcWeaponDamage_TESAmmo

// @f4 0x14065f2f0  shared/formulas/CombatFormulas.cpp:1327
namespace ns_CombatFormulas_CalcWeaponDamagePerSecond {
extern "C" float HitData_PredictBaseDamage(void* self, void* arg);
extern "C" float CombatFormulas_CalcWeaponAttacksPerSecond(void* self, void* arg);

extern "C" float CombatFormulas_CalcWeaponDamagePerSecond(void* apActorForm, void* apTargetForm, void* arWeapon)
{
    float scale = HitData_PredictBaseDamage(apActorForm, apTargetForm);
    float fattacksPerSecond = CombatFormulas_CalcWeaponAttacksPerSecond(apActorForm, arWeapon);
    return fattacksPerSecond * scale;
}
}   // namespace ns_CombatFormulas_CalcWeaponDamagePerSecond

// @f4 0x14065f6d0  shared/formulas/CombatFormulas.cpp:1396
namespace ns_CombatFormulas_CalcWeaponAccuracy {
struct BGSAimModel {
  unsigned char form[0x20];
  float AimModelData_fAimModelMinConeDegrees, AimModelData_fAimModelMaxConeDegrees;
  float AimModelData_fAimModelConeIncreasePerShot, AimModelData_fAimModelConeDecreasePerSec;
  unsigned AimModelData_uAimModelConeDecreaseDelayMs;
  float AimModelData_fAimModelConeSneakMultiplier, AimModelData_fAimModelRecoilDiminishSpringForce, AimModelData_fAimModelRecoilDiminishSightsMult;
  float AimModelData_fAimModelRecoilMaxDegPerShot, AimModelData_fAimModelRecoilMinDegPerShot, AimModelData_fAimModelRecoilHipMult;
  unsigned AimModelData_uAimModelRecoilShotsForRunaway;
  float AimModelData_fAimModelRecoilArcDeg, AimModelData_fAimModelRecoilArcRotateDeg, AimModelData_fAimModelConeIronSightsMultiplier, AimModelData_fAimModelBaseStability;
};

struct Data {
  unsigned char handling[0x88];
  BGSAimModel *aimModel;
  unsigned char properties[0xa6];
  unsigned char cAccuracyBonus;
  signed char eType;
};
struct TESObjectWEAP {
  unsigned char form[0x198];
  Data data;
};
struct BGSObjectInstanceT_TESObjectWEAP {
  TESObjectWEAP *pObject;
  Data *spInstanceData;
  BGSAimModel *aimModel() const {
    return spInstanceData ? spInstanceData->aimModel : pObject->data.aimModel;
  }
  unsigned char bonus() const {
    return spInstanceData ? spInstanceData->cAccuracyBonus : pObject->data.cAccuracyBonus;
  }
};
extern void BGSEntryPoint_HandleEntryPoint(unsigned, Actor *, const BGSObjectInstanceT_TESObjectWEAP *, float &);
extern float TESObjectWEAP_GetShotsPerSecond(TESObjectWEAP *, Data *);
extern float TESObjectWEAP_GetIronSightFOV(TESObjectWEAP *, Data *);
extern float fWeaponAccuracyConeOfFireNormalizationMin_uValue_str, fWeaponAccuracyConeOfFireNormalizationMax_uValue_str, fWeaponAccuracyRecoilNormalizationMin_uValue_str, fWeaponAccuracyRecoilNormalizationMax_uValue_str;
extern float fWeaponAccuracyFOVNormalizationMin_uValue_str, fWeaponAccuracyFOVNormalizationMax_uValue_str, fWeaponAccuracyConeOfFireWeight_uValue_str, fWeaponAccuracyRecoilWeight_uValue_str,
    fWeaponAccuracyFOVWeight_uValue_str;
extern float fVATSMeleeChanceToHit_uValue_str;
inline float normalizedAccuracy(float value, float minimum, float maximum) {
  float fraction = (value - minimum) / (maximum - minimum);
  if (fraction > 0.0f) {
    if (fraction >= 1.0f)
      return 1.0f;
  } else {
    fraction = 0.0f;
  }
  return fraction;
}

// src: weapon accuracy game settings and the public aim model layout
float ComputeWeaponAccuracy(const BGSObjectInstanceT_TESObjectWEAP *weapon, Actor *apActor) {
  float faccuracy = 0.0f;
  BGSAimModel *paimModel = weapon->aimModel();
  if (paimModel) {
    float modifier = 1.0f;
    if (apActor)
      BGSEntryPoint_HandleEntryPoint(0x86, apActor, weapon, modifier);
    float cone =
        (paimModel->AimModelData_fAimModelMinConeDegrees + paimModel->AimModelData_fAimModelMaxConeDegrees) * paimModel->AimModelData_fAimModelConeIronSightsMultiplier * modifier;
    float coneScore =
        1.0f - normalizedAccuracy(cone, fWeaponAccuracyConeOfFireNormalizationMin_uValue_str, fWeaponAccuracyConeOfFireNormalizationMax_uValue_str);
    float recoilMultiplier = TESObjectWEAP_GetShotsPerSecond(weapon->pObject, weapon->spInstanceData);
    float fshotsForRunaway = float(paimModel->AimModelData_uAimModelRecoilShotsForRunaway);
    float recoil = (paimModel->AimModelData_fAimModelRecoilMaxDegPerShot + paimModel->AimModelData_fAimModelRecoilMinDegPerShot) * recoilMultiplier /
                   (fshotsForRunaway > 0.0f ? fshotsForRunaway : 1.0f);
    float recoilScore =
        1.0f - normalizedAccuracy(recoil, fWeaponAccuracyRecoilNormalizationMin_uValue_str, fWeaponAccuracyRecoilNormalizationMax_uValue_str);
    float viewScore =
        normalizedAccuracy(TESObjectWEAP_GetIronSightFOV(weapon->pObject, weapon->spInstanceData),
                           fWeaponAccuracyFOVNormalizationMin_uValue_str, fWeaponAccuracyFOVNormalizationMax_uValue_str);
    faccuracy = fWeaponAccuracyConeOfFireWeight_uValue_str * coneScore + fWeaponAccuracyRecoilWeight_uValue_str * recoilScore +
            fWeaponAccuracyFOVWeight_uValue_str * viewScore;
    faccuracy += weapon->bonus() * 0.01f;
  } else {
    int type = weapon->pObject->data.eType;
    if (static_cast<unsigned>(type + 1) <= 7)
      faccuracy = fVATSMeleeChanceToHit_uValue_str;
  }
  return faccuracy;
}
}   // namespace ns_CombatFormulas_CalcWeaponAccuracy

// @f4 0x14065f920  shared/formulas/CombatFormulas.cpp:1440
namespace ns_CombatFormulas_CalcCombatWeaponDPS {
class TESAmmo;
// Per-weapon noise data: multipliers at +0x2C, +0x34 and +0x3C.
struct TESCombatStyle {
    char unk00[0x2C];        // 00
    float GeneralData_fMeleeScoreMult;            // 2C
    char unk30[0x04];        // 30
    float GeneralData_fRangedScoreMult;          // 34
    char unk38[0x04];        // 38
    float GeneralData_fUnarmedScoreMult;             // 3C
};

// The weapon as this code reads it: slot 104 (vtable offset 0x340) gives its noise data, +0x1B8 its mods.
class TESNPC {
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk005();
    virtual void Unk006();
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
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk050();
    virtual void Unk051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void Unk078();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void Unk082();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible();
    virtual void SetAttachedMarkersVisible();
    virtual void QSupportsCountPerInstance();
    virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType();
    virtual void GetSoundForTag();
    virtual void Unk094();
    virtual void Unk095();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual void GetHasPLSpecTex();
    virtual TESCombatStyle* GetNoiseData();  // 104

    char unk008[0x1B0];      // 008
    void* pFormRace;              // 1B8
};

// The base object a type-0x41 item gives through slot 51 (its weapon at +0xE0).
struct N_F920Base {
    char unk000[0xE0];       // 000
    TESNPC* weapon;    // 0E0
};

// The item: its type at +0x1A; slot 51 (vtable offset 0x198) gives its base.
class TESForm {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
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
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk50();
    virtual N_F920Base* IsReference();  // 51

    char unk08[0x12];        // 08
    uint8_t cFormType;        // 1A
};

// The actor making the noise: flags at +0x2A8 (bit 6: silent, bit 13: loud) and its stance at +0x2CF.
struct N_F920Actor {
    char unk000[0x2A8];      // 000
    uint32_t flags;          // 2A8
    char unk2AC[0x23];       // 2AC
    int8_t stance;           // 2CF
};

// What the noise is computed for.
struct BGSObjectInstanceT_TESObjectWEAP {
    N_F920Actor* pObject;      // 00
};

extern float fDamageUnarmedPenalty_uValue_str;  // the silenced multiplier
extern float fCombatBoundWeaponDPSBonus_uValue_str;  // the loud bonus

float HitData_PredictBaseDamage(TESForm* item);                           // the item's base noise
float CombatFormulas_CalcWeaponAttacksPerSecond(TESForm* item, BGSObjectInstanceT_TESObjectWEAP* context);   // the context's noise factor
TESCombatStyle* Actor_GetCombatStyle(TESForm* item);                     // a type-0x41 item's noise data
bool TESRace_QCanUseMeleeWeapons(void* mods);                                  // whether the mods silence the weapon

inline bool N_F920Bit(uint32_t flags, int bit)
{
    return (flags >> bit) & 1;
}

// src: reasoned name (the noise an item makes; the real name is not known yet).
// 0 for a silent actor; otherwise the item's noise times the context factor, silenced by the weapon's mods unless the
// actor has a stance, scaled by the noise data for the stance and raised for a loud actor.
float CombatFormulas_CalcCombatWeaponDPS(TESForm* apActorForm, TESForm* apTargetForm, BGSObjectInstanceT_TESObjectWEAP* arWeapon, const TESAmmo* apAmmo, TESCombatStyle* apCombatStyle)
{
    if (arWeapon->pObject && N_F920Bit(arWeapon->pObject->flags, 6)) {
        return 0.0f;
    }
    const float base = HitData_PredictBaseDamage(apActorForm);
    float fdamagePerSecond = CombatFormulas_CalcWeaponAttacksPerSecond(apActorForm, arWeapon) * base;
    TESNPC* pnpc;
    if (apActorForm->cFormType == NPC__ID) {
        pnpc = reinterpret_cast<TESNPC*>(apActorForm);
    } else if (apActorForm->cFormType == ACHR_ID) {
        pnpc = apActorForm->IsReference()->weapon;
    } else {
        pnpc = NULL;
    }
    if (!apCombatStyle) {
        if (apActorForm->cFormType == ACHR_ID) {
            apCombatStyle = Actor_GetCombatStyle(apActorForm);
        } else if (pnpc) {
            apCombatStyle = pnpc->GetNoiseData();
        } else {
            goto done;
        }
    }
    if (pnpc && !(arWeapon->pObject && arWeapon->pObject->stance) && pnpc->pFormRace && TESRace_QCanUseMeleeWeapons(pnpc->pFormRace)) {
        fdamagePerSecond *= fDamageUnarmedPenalty_uValue_str;
    }
    if (apCombatStyle) {
        const int32_t stance = arWeapon->pObject ? arWeapon->pObject->stance : 0;
        if (stance) {
            if (static_cast<uint32_t>(stance - 7) <= 3) {
                fdamagePerSecond *= apCombatStyle->GeneralData_fRangedScoreMult;
            } else {
                fdamagePerSecond *= apCombatStyle->GeneralData_fMeleeScoreMult;
            }
        } else {
            fdamagePerSecond *= apCombatStyle->GeneralData_fUnarmedScoreMult;
        }
    }
done:
    if (arWeapon->pObject && N_F920Bit(arWeapon->pObject->flags, 13)) {
        fdamagePerSecond += fCombatBoundWeaponDPSBonus_uValue_str;
    }
    return fdamagePerSecond;
}
}   // namespace ns_CombatFormulas_CalcCombatWeaponDPS

// @f4 0x14065fef0  shared/formulas/CombatFormulas.cpp:1745
namespace ns_CombatFormulas_CalcArmorSkillFactor {


extern float fArmorRatingMax_uValue_str;
extern float fArmorRatingBase_uValue_str;
extern float fArmorRatingPCMax_uValue_str;
extern float fArmorRatingPCBase_uValue_str;

float CombatFormulas_CalcArmorSkillFactor(ActorValueOwner* apActor, float afArmorSkill)
{
    if (apActor != 0)
    {
        if (apActor->GetIsPlayerOwner() != 0)
        {
            return ((fArmorRatingPCMax_uValue_str - fArmorRatingPCBase_uValue_str) * (afArmorSkill * 0.01f)) + fArmorRatingPCBase_uValue_str;
        }
    }
    return ((fArmorRatingMax_uValue_str - fArmorRatingBase_uValue_str) * (afArmorSkill * 0.01f)) + fArmorRatingBase_uValue_str;
}
}   // namespace ns_CombatFormulas_CalcArmorSkillFactor

// @f4 0x14065ff70  shared/formulas/CombatFormulas.cpp:1773
namespace ns_CombatFormulas_CalcBlock {
extern float fArmorRatingMax_uValue_str;
extern float fArmorRatingBase_uValue_str;
extern float fShieldScalingFactor_uValue_str;
extern float fShieldBaseFactor_uValue_str;
extern float fBlockWeaponScaling_uValue_str;
extern float fBlockWeaponBase_uValue_str;
extern float fBlockPowerAttackMult_uValue_str;

float CombatFormulas_CalcBlock(float afRating, float afBlockSkill, float afShieldPerks, bool abUsingWeapon, bool abUsingHands, bool abIncomingPowerAttack)
{
    float value = (fArmorRatingMax_uValue_str - fArmorRatingBase_uValue_str) * afBlockSkill * 0.01f + fArmorRatingBase_uValue_str;

    if (!abUsingHands && !abUsingWeapon) {
        value = (value + afShieldPerks) * afRating * fShieldScalingFactor_uValue_str + fShieldBaseFactor_uValue_str;
    }
    else {
        value = value * afRating * fBlockWeaponScaling_uValue_str + fBlockWeaponBase_uValue_str;
    }

    if (abIncomingPowerAttack)
        value *= fBlockPowerAttackMult_uValue_str;

    return value;
}
}   // namespace ns_CombatFormulas_CalcBlock

// @f4 0x14065fff0  shared/formulas/CombatFormulas.cpp:1801
extern "C" float fCombatDistance_uValue_str;

float CombatFormulas_CalcWeaponReach(float afReachMultiplier)
{
    float factor = fCombatDistance_uValue_str;
    return afReachMultiplier * factor;
}

// @f4 0x1406601f0  shared/formulas/CombatFormulas.cpp:1837
uint64_t CombatFormulas_CalcStagger(uint32_t, uint64_t, uint32_t, uint64_t);

extern float fCombatExplosionStaggerPowerThreshold_uValue_str;

uint64_t CombatFormulas_CalcExplosionStagger(uint64_t apTarget, uint64_t apExplosion, float afPower, uint64_t arg4)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(apExplosion + 0x140);
    if (value1 != 0) {
        if (!(!(afPower > fCombatExplosionStaggerPowerThreshold_uValue_str))) {
            return CombatFormulas_CalcStagger(0, apTarget, value1, arg4);
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}

// @f4 0x140660220  shared/formulas/CombatFormulas.cpp:1850
namespace ns_CombatFormulas_CalcStagger {

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData() throw();
    long uiRefCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData) throw();
    ~BGSObjectInstance() throw()
    {
        TBO_InstanceData* pData = spInstanceData;
        if (pData && _InterlockedDecrement(&pData->uiRefCount) == 0)
            delete pData;
    }

    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

class TESActorBase {
public:
    uint8_t unk00[0x1ac];
    int iLevel;
};

class Actor {
public:
    virtual void vfunc0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vfunc5();
    virtual void vfunc6();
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
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vfunc50();
    virtual void vfunc51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vfunc76();
    virtual void vfunc77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vfunc112();
    virtual void vfunc113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void vfunc139();
    virtual void vfunc140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual TESActorBase* GetActorBase() throw();
};


class BGSEntryPoint {
public:
    enum ENTRY_POINT {
        kModStaggerTarget = 0x21,
        kModStaggerAttacker = 0x22
    };
    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...) throw();
};

enum STAGGER_MAGNITUDE {
    STAGGER_NONE = 0,
    STAGGER_EXTRA_LARGE = 4
};

class CombatFormulas {
public:
    static STAGGER_MAGNITUDE CalcStagger(ActorValueOwner* apAttacker, ActorValueOwner* apTarget, int aiStaggerMagnitude);
};

static inline Actor* ActorFromOwner(ActorValueOwner* apOwner)
{
    return apOwner ? (Actor*)((char*)apOwner - 0x58) : 0;
}

// src: PC_PDB_2019 0x140660220
STAGGER_MAGNITUDE CombatFormulas::CalcStagger(ActorValueOwner* apAttacker, ActorValueOwner* apTarget, int aiStaggerMagnitude)
{
    Actor* pattackerActor = ActorFromOwner(apAttacker);
    Actor* ptargetActor = ActorFromOwner(apTarget);
    int attackerLevel = pattackerActor ? pattackerActor->GetActorBase()->iLevel : 1;
    aiStaggerMagnitude += attackerLevel;
    int targetLevel = ptargetActor ? ptargetActor->GetActorBase()->iLevel : 1;
    float ftempMagnitude = (float)(aiStaggerMagnitude - targetLevel);
    BGSObjectInstance attackerInstance((TESForm*)pattackerActor, 0);
    BGSObjectInstance targetInstance((TESForm*)ptargetActor, 0);
    if (attackerInstance.pObject)
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModStaggerAttacker, (Actor*)attackerInstance.pObject, &targetInstance, &ftempMagnitude);
    if (targetInstance.pObject)
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModStaggerTarget, (Actor*)targetInstance.pObject, &attackerInstance, &ftempMagnitude);
    int estaggerMagnitude = (int)ftempMagnitude;
    if (estaggerMagnitude > 4)
        estaggerMagnitude = 4;
    else if (estaggerMagnitude < 0)
        estaggerMagnitude = 0;
    return (STAGGER_MAGNITUDE)estaggerMagnitude;
}
}   // namespace ns_CombatFormulas_CalcStagger

// @f4 0x140660370  shared/formulas/CombatFormulas.cpp:2264
namespace ns_CombatFormulas_CalcAttackActionPointsDrain {
extern float fActionPointsBashBase_uValue_str;
extern float fActionPointsPowerBashBase_uValue_str;
extern float fActionPointsAttackWeaponBase_uValue_str;
extern float fActionPointsAttackWeaponMult_uValue_str;
extern float fPowerAttackActionPointsPenalty_uValue_str;

class SpellItem;

// src: PDB 1.10.155
class TBO_InstanceData
{
public:
	virtual void Release(int a_delete);
	long uiRefCount;  // 08
};

// src: PDB 1.10.155
template <class T>
class BSTSmartPointer
{
public:
	T* pPtr;  // 00
};

// src: PDB 1.10.155
class BGSObjectInstance
{
public:
	TESForm* pObject;                                  // 00
	BSTSmartPointer<TBO_InstanceData> spInstanceData;  // 08
};

// src: PDB 1.10.155
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};




extern "C" float TESWeightForm_GetFormWeight(TESForm* apObject, TBO_InstanceData* apInstanceData);
extern "C" const BGSObjectInstanceT<TESObjectWEAP>* Actor_GetUnarmedWeapon(Actor* apActor, BGSObjectInstanceT<TESObjectWEAP>* apResult);
extern "C" void BGSObjectInstance_ctor(BGSObjectInstance* apInstance, const BGSObjectInstanceT<TESObjectWEAP>* apWeapon);
extern "C" void BGSEntryPoint_HandleEntryPoint(int aiEntryPoint, Actor* apActor, const BGSObjectInstance* apInstance, float* apValue);

static inline void ReleaseInstanceData(TBO_InstanceData* apInstanceData)
{
	if (apInstanceData != nullptr && _InterlockedDecrement(&apInstanceData->uiRefCount) == 0)
		apInstanceData->Release(1);
}

struct CombatFormulas
{
	// src: PC_PDB_2019 0x140660370
	static float CalcAttackActionPointsDrain(ActorValueOwner* apActor, BGSAttackData* apAttackData, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
};

float CombatFormulas::CalcAttackActionPointsDrain(ActorValueOwner* apActor, BGSAttackData* apAttackData, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
	float fresult = 0.0f;

	// ActorValueOwner is a base subobject at offset 0x58 inside Actor
	Actor* pactor = apActor != nullptr ? reinterpret_cast<Actor*>(reinterpret_cast<char*>(apActor) - 0x58) : nullptr;

	if (((unsigned char)(apAttackData->Data.uiFlags >> 1) & 1) != 0)
	{
		if (((unsigned char)(apAttackData->Data.uiFlags >> 2) & 1) != 0)
			fresult = fActionPointsPowerBashBase_uValue_str;
		else
			fresult = fActionPointsBashBase_uValue_str;
	}
	else if (((unsigned char)(apAttackData->Data.uiFlags >> 2) & 1) != 0)
	{
		BGSObjectInstanceT<TESObjectWEAP> weaponInstance;
		BGSObjectInstance unarmedInstance;

		float fweaponWeight = TESWeightForm_GetFormWeight(arWeapon.pObject, arWeapon.spInstanceData.pPtr);
		fweaponWeight = fweaponWeight > 0.0f ? fweaponWeight : 1.0f;
		fresult = (fActionPointsAttackWeaponMult_uValue_str * fweaponWeight + fActionPointsAttackWeaponBase_uValue_str) * fPowerAttackActionPointsPenalty_uValue_str;

		const BGSObjectInstanceT<TESObjectWEAP>* pUnarmedWeapon = Actor_GetUnarmedWeapon(pactor, &weaponInstance);
		BGSObjectInstance_ctor(&unarmedInstance, pUnarmedWeapon);
		ReleaseInstanceData(weaponInstance.spInstanceData.pPtr);

		const BGSObjectInstance* pInstance = &unarmedInstance;
		if (arWeapon.pObject != nullptr)
			pInstance = &arWeapon;

		BGSEntryPoint_HandleEntryPoint(27, pactor, pInstance, &fresult);

		ReleaseInstanceData(unarmedInstance.spInstanceData.pPtr);
	}

	return fresult * apAttackData->Data.fActionPointsMult;
}
}   // namespace ns_CombatFormulas_CalcAttackActionPointsDrain

// @f4 0x1406604c0  shared/formulas/CombatFormulas.cpp:2296
extern "C" float fActionPointsBlockStaggerMult_uValue_str;
extern "C" float fActionPointsBlockDmgMult_uValue_str;
extern "C" float fActionPointsBlockBase_uValue_str;

struct CombatFormulas_CalcBlockActionPointsDrain_Struct {
    uint8_t unk00[0x94];
    float fTotalDamage;
    uint8_t unk98[0x08];
    float fPercentBlocked;
    uint8_t unka4[0x08];
    int32_t eStagger;
};

extern "C" float CombatFormulas_CalcBlockActionPointsDrain(CombatFormulas_CalcBlockActionPointsDrain_Struct* arHitData)
{
    float fblockedDamage = arHitData->fPercentBlocked * arHitData->fTotalDamage;
    float b = (float)arHitData->eStagger * fActionPointsBlockStaggerMult_uValue_str + fActionPointsBlockBase_uValue_str;
    return fblockedDamage * fActionPointsBlockDmgMult_uValue_str + b;
}

// @f4 0x140660500  shared/formulas/CombatFormulas.cpp:1882
namespace ns_CombatFormulas_CheckKnockdown {
extern float real_42c80000;
extern float fKnockdownBaseHealthThreshold_uValue_str;
extern float fKnockdownCurrentHealthThreshold_uValue_str;
extern float fKnockdownDamageMult_uValue_str;
extern float fKnockdownAgilMult_uValue_str;
extern float fKnockdownChance_uValue_str;
extern float fKnockdownDamageBase_uValue_str;
extern float fKnockdownAgilBase_uValue_str;
extern float real_447a0000;

struct Value {
    uint64_t pABSORB_CHANCE;
    uint64_t pACTION_POINTS;
    uint64_t pAGGRESSION;
    uint64_t pAGILITY;
    uint64_t pAIM_STABILITY;
    uint64_t pALCHEMY;
    uint64_t pANIMATION_MULT;
    uint64_t pARMOR_PERKS;
    uint64_t pASSISTANCE;
    uint64_t pATTACK_DAMAGE_MULT;
    uint64_t pBLINDNESS;
    uint64_t pBLOCK;
    uint64_t pBLOODY_MESS;
    uint64_t pBOW_SPEED_BONUS;
    uint64_t pBOW_STAGGER_BONUS;
    uint64_t pBRAIN_CONDITION;
    uint64_t pCARRY_WEIGHT;
    uint64_t pCHARISMA;
    uint64_t pCOMBAT_HEALTH_REGEN_MULT;
    uint64_t pCONFIDENCE;
    uint64_t pCRITICAL_CHANCE;
    uint64_t pDAMAGE_RESISTANCE;
    uint64_t pDEAFNESS;
    uint64_t pENCHANTING;
    uint64_t pENDURANCE;
    uint64_t pENDURANCE_CONDITION;
    uint64_t pEXPERIENCE;
    uint64_t pHEALTH;
};

Value* BSTSingletonImplicit_ActorValue_QInstance();

struct ActorValueOwner {
    virtual void unk00();
    virtual float GetActorValue(uint64_t id);
    virtual void GetPermanentActorValue();
    virtual float GetBaseActorValue(uint64_t id);
};

uint32_t BSRandom_UnsignedInt_uint(uint32_t max);

bool CombatFormulas_CheckKnockdown(ActorValueOwner* apActor, int aiDamage)
{
    bool bresult = false;
    uint64_t id = BSTSingletonImplicit_ActorValue_QInstance()->pHEALTH;
    float fcurrentHealth = apActor->GetActorValue(id);
    if (fcurrentHealth > 0.0f && (fcurrentHealth - static_cast<float>(aiDamage)) > 0.0f) {
        id = BSTSingletonImplicit_ActorValue_QInstance()->pHEALTH;
        float max = apActor->GetBaseActorValue(id);
        if (static_cast<float>(aiDamage) / max * real_42c80000 > fKnockdownBaseHealthThreshold_uValue_str) {
            bresult = true;
        } else if (static_cast<float>(aiDamage) / fcurrentHealth * real_42c80000 > fKnockdownCurrentHealthThreshold_uValue_str) {
            float chance = (static_cast<float>(aiDamage) * fKnockdownDamageMult_uValue_str + fKnockdownDamageBase_uValue_str) /
                           (50.0f * fKnockdownAgilMult_uValue_str + fKnockdownAgilBase_uValue_str);
            if (chance >= fKnockdownChance_uValue_str)
                (&chance)[0] = fKnockdownChance_uValue_str;
            unsigned int roll = BSRandom_UnsignedInt_uint(0xFFFFFFFFu) % 1000;
            chance *= real_447a0000;
            if (static_cast<int>(roll) < static_cast<int>(chance))
                bresult = true;
        }
    }
    return bresult;
}
}   // namespace ns_CombatFormulas_CheckKnockdown

// @f4 0x140660660  shared/formulas/CombatFormulas.cpp:1945
namespace ns_CombatFormulas_GetKnockbackSpeed {
extern float fKnockbackAgilMult_uValue_str;
extern float fKnockbackAgilBase_uValue_str;
extern float fKnockbackDamageMult_uValue_str;
extern float fKnockbackDamageBase_uValue_str;
// src: reasoned — evaluates an integer-scaled value with shared affine factors.
float EvaluateScaledIntegerValue(void *context, int32_t aiDamage) {
  (void)context;
  float fagility = 50.0f * fKnockbackAgilMult_uValue_str + fKnockbackAgilBase_uValue_str;
  float fdamage = static_cast<float>(aiDamage) * fKnockbackDamageMult_uValue_str + fKnockbackDamageBase_uValue_str;
  return fdamage * fagility;
}
}   // namespace ns_CombatFormulas_GetKnockbackSpeed

// @f4 0x1406606d0  shared/formulas/CombatFormulas.cpp:1975
namespace ns_CombatFormulas_GetArrowGravity {
extern "C" float fArrowGravityMult_uValue_str;
extern "C" float fArrowGravityBase_uValue_str;
extern "C" float fArrowWeakGravity_uValue_str;

extern "C" float CombatFormulas_GetArrowGravity(float afArrowPower, float afMarksmanSkill)
{
    float fgravity = (fArrowGravityBase_uValue_str - fArrowGravityMult_uValue_str * afMarksmanSkill) * afArrowPower + (1.0f - afArrowPower) * fArrowWeakGravity_uValue_str;
    return fgravity >= 0.0f ? fgravity : 0.0f;
}
}   // namespace ns_CombatFormulas_GetArrowGravity

// @f4 0x140660720  shared/formulas/CombatFormulas.cpp:1994
namespace ns_CombatFormulas_CalcArrowPower {
extern float fArrowBowMinTime_uValue_str;
extern float real_3f800000;
extern float fArrowMinPower_uValue_str;
extern float fBowDrawTime_uValue_str;

float CombatFormulas_CalcArrowPower(float afButtonHeldSecs, float afWeaponSpeedMult, float fallbackRange)
{
    float low = fArrowBowMinTime_uValue_str;
    float delta = afButtonHeldSecs - low;
    float result = real_3f800000;

    if (!(0.0f < delta))
        return fArrowMinPower_uValue_str;

    if (!(0.0f < afWeaponSpeedMult))
        afWeaponSpeedMult = result;

    float span = (fBowDrawTime_uValue_str - low) / afWeaponSpeedMult;

    if (!(span <= delta))
    {
        result = (result - fArrowMinPower_uValue_str) * (delta / span) + fArrowMinPower_uValue_str;
    }

    return result;
}
}   // namespace ns_CombatFormulas_CalcArrowPower

// @f4 0x140660790  shared/formulas/CombatFormulas.cpp:2033
namespace ns_CombatFormulas_GetArrowPowerSpeedMult {
extern float fArrowMinPower_uValue_str;
extern float fArrowMinVelocity_uValue_str;

float CombatFormulas_GetArrowPowerSpeedMult(float afProjectilePower)
{
    return (afProjectilePower - fArrowMinPower_uValue_str) / (1.0f - fArrowMinPower_uValue_str) * (1.0f - fArrowMinVelocity_uValue_str) + fArrowMinVelocity_uValue_str;
}
}   // namespace ns_CombatFormulas_GetArrowPowerSpeedMult

// @f4 0x1406607d0  shared/formulas/CombatFormulas.cpp:2039
namespace ns_CombatFormulas_GetArrowWeaponSpeedMult {
extern uint32_t S5_CombatFormulas;
extern float fconst;
extern float fArrowBowFastMult_uValue_str;
extern float fArrowBowSlowMult_uValue_str;
extern float fArrowMinBowVelocity_uValue_str;

float CombatFormulas_GetArrowWeaponSpeedMult(float afWeaponSpeed)
{
    float upper = fArrowBowFastMult_uValue_str;
    float lower = fArrowBowSlowMult_uValue_str;
    float one = 1.0f;
    float clamped = afWeaponSpeed;
    float scale;

    if ((S5_CombatFormulas & 1) == 0)
    {
        scale = (one - fArrowMinBowVelocity_uValue_str) / (upper - lower);
        S5_CombatFormulas |= 1;
        fconst = scale;
    }
    else
    {
        scale = fconst;
    }

    if (clamped >= upper)
        clamped = upper;
    if (clamped > lower)
        ;
    else
        clamped = lower;

    return one + (lower - clamped) * scale;
}
}   // namespace ns_CombatFormulas_GetArrowWeaponSpeedMult

// @f4 0x1406608f0  shared/formulas/CombatFormulas.cpp:2066
namespace ns_CombatFormulas_GetInitialTargetValue {
// addr: 0x1406608f0
// src: reasoned from disassembly, names from PC_PDB_2019 0x1406608f0
extern "C" float powf(float, float);
extern "C" float fCombatDistanceMin_uValue_str;
extern "C" float fCombatVulnerabilityMod_uValue_str;
extern "C" float fCombatRelativeDamageMod_uValue_str;
extern "C" float fCombatDamageScale_uValue_str;
float CombatFormulas_GetInitialTargetValue(float afTargetBaseHealth, float afTargetCurrentHealth, float afActorBaseHealth, float afTargetModfiedDamage, float afDistance) {
    float fvulnerability = (afTargetBaseHealth - afTargetCurrentHealth) * fCombatVulnerabilityMod_uValue_str;
    float fthreat = (afTargetModfiedDamage / afActorBaseHealth) * fCombatRelativeDamageMod_uValue_str;
    float fdistancefactor = afDistance - fCombatDistanceMin_uValue_str;
    float fScaled = (BSMAX(fdistancefactor, 0.0f)) * 0.01f;
    return powf(1.0f / (fScaled + 1.0f), fCombatDamageScale_uValue_str) * (fthreat + fvulnerability);
}
}   // namespace ns_CombatFormulas_GetInitialTargetValue

// @f4 0x140660980  shared/formulas/CombatFormulas.cpp:2084
namespace ns_CombatFormulas_GetCriticalChance {
extern void *BSTSingletonImplicit_ActorValue_QInstance();
// src: reasoned — evaluates an optional object's interface with a shared
// context.
float EvaluateOptionalObjectInterface(void *apActor) {
  if (apActor) {
    void *manager = BSTSingletonImplicit_ActorValue_QInstance();
    void *context =
        *reinterpret_cast<void **>(static_cast<uint8_t *>(manager) + 0xA0);
    void *component = static_cast<uint8_t *>(apActor) + 0x58;
    return ((ActorValueOwner *)component)->GetActorValue(*(const ActorValueInfo *)context);
  }
  return 0.0f;
}
}   // namespace ns_CombatFormulas_GetCriticalChance

// @f4 0x140660af0  shared/formulas/CombatFormulas.cpp:1091
namespace ns_CombatFormulas_CalcExplosionPower {
// The unit value.  src: reasoned name

// Blends a value between two bounds and returns the falloff weight.
// src: reasoned name
float CombatFormulas_CalcExplosionPower(float afExplosionInnerRadius, float afExplosionOuterRadius, float afDistance)
{
    if (afExplosionInnerRadius >= afDistance)
        return 1.0f;

    if (afExplosionOuterRadius >= afDistance) {
        float t = (afDistance - afExplosionInnerRadius) / (afExplosionOuterRadius - afExplosionInnerRadius);
        return 1.0f - t * t;
    }

    return 0.0f;
}
}   // namespace ns_CombatFormulas_CalcExplosionPower

// @f4 0x140660ba0  shared/formulas/CombatFormulas.cpp:1146
extern float fCombatGrenadeBounceTimeMin_uValue_str;
extern float fCombatGrenadeBounceTimeMax_uValue_str;

float CombatFormulas_GetGrenadeBounceTime(ActorValueOwner*)
{
    return ((fCombatGrenadeBounceTimeMax_uValue_str - fCombatGrenadeBounceTimeMin_uValue_str) * 0.5f) + fCombatGrenadeBounceTimeMin_uValue_str;
}

// @f4 0x140660bd0  shared/formulas/CombatFormulas.cpp:1078
// Does nothing (an empty override or callback).
float CombatFormulas_GetBaseChanceToHitFromSize(float afScreenPercentage)
{
    return afScreenPercentage;
}

// @f4 0x140660c80  shared/formulas/CombatFormulas.cpp:1157
extern float fBloodSplatterCountRandomMargin_uValue_str;
extern float fBloodSplatterCountBase_uValue_str;
extern float fBloodSplatterCountDamageMult_uValue_str;
extern float fBloodSplatterCountDamageBase_uValue_str;

float BSRandom_Float(float lo, float hi);

int CombatFormulas_GetScreenSplatterCount(float fDamage)
{
    float range = fBloodSplatterCountRandomMargin_uValue_str;
    float fbase = fBloodSplatterCountBase_uValue_str;
    float fdamage = fBloodSplatterCountDamageMult_uValue_str * fDamage + fBloodSplatterCountDamageBase_uValue_str;
    float frandom = BSRandom_Float(-range, range);
    int value = (int)((fdamage + fbase) + frandom);
    return value < 0 ? 0 : value;
}

// @f4 0x140661300  shared/formulas/CombatFormulas.cpp:2414
namespace ns_CombatFormulas_CalculateActorAccuracyMult {
struct ValueHolder {
    char pad[0x78];
    float value;
};

struct CombatState {
    char pad[0x21];
    uint8_t bTargetLost;
};

struct CombatController {
    char pad[0x48];
    CombatState* pCombatState;
};

struct Actor {
    char pad[0x328];
    CombatController* pCombatController;
};

extern float fCombatAccuracyGroupMultMin_uValue_str;
extern float fCombatAccuracyGroupMultMax_uValue_str;
extern float fCombatAccuracyBlindFireMult_uValue_str;
extern float fCombatAccuracyTargetLostMult_uValue_str;

extern ValueHolder* Actor_GetCombatStyle();
extern float CombatAIFormulas_CalcGroupOffensiveMult(Actor* owner);
extern float CombatAIFormulas_Interpolate(float a, float b, float c);
extern bool Actor_IsBlindFiring(Actor* owner);

float CombatFormulas_CalculateActorAccuracyMult(Actor* arActor) {
    float faccuracyMult = Actor_GetCombatStyle()->value;
    faccuracyMult *= CombatAIFormulas_Interpolate(CombatAIFormulas_CalcGroupOffensiveMult(arActor), fCombatAccuracyGroupMultMin_uValue_str, fCombatAccuracyGroupMultMax_uValue_str);
    if (Actor_IsBlindFiring(arActor))
        faccuracyMult *= fCombatAccuracyBlindFireMult_uValue_str;
    CombatController* sub = arActor->pCombatController;
    if (sub && sub->pCombatState->bTargetLost != 0)
        faccuracyMult *= fCombatAccuracyTargetLostMult_uValue_str;
    return faccuracyMult;
}
}   // namespace ns_CombatFormulas_CalculateActorAccuracyMult

// @f4 0x140661380  shared/formulas/CombatFormulas.cpp:2438
namespace ns_CombatFormulas_CalculateActorAimStability {
extern SettingT<GameSettingCollection> fAimStabilityCrippledArmPenalty;

class ActorValueInfo;
class BGSBodyPartData;


// The table of the game's actor value forms; this function reads the one at +0x20.
class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    ActorValueInfo* pUnknown00;
    ActorValueInfo* pUnknown08;
    ActorValueInfo* pUnknown10;
    ActorValueInfo* pUnknown18;
    ActorValueInfo* pUnknown20;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo) const;
};

// Everything of Actor before its ActorValueOwner base (+0x58).
class ActorBase58 {
public:
    virtual ~ActorBase58();

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
};

class Actor : public ActorBase58, public ActorValueOwner {
public:
    BGSBodyPartData* GetBodyPartData() const;
};

// <lambda_057807cb1de61585380160c06cc4c0cd>: counts the actor's crippled arm parts. Its third capture is not read by
// the ForEachPart instance this function calls.
struct CrippledArmCounter {
    uint32_t& uicount;
    const Actor& arActor;
    uint16_t& arFunc;
};

class BGSBodyPartData {
public:
    // BGSBodyPartData::ForEachPart<<lambda_057807cb1de61585380160c06cc4c0cd> >
    void BGSBodyPartData_ForEachPart_lambda_057807cb(const CrippledArmCounter& arFunctor);
};

class CombatFormulas {
public:
    static float CalculateActorAimStability(const Actor& arActor);
};

// src: PC_PDB_2019 0x140661380
float CombatFormulas::CalculateActorAimStability(const Actor& arActor) {
    const ActorValueInfo& rStabilityInfo = *ActorValue::QInstance().pUnknown20;
    float fbaseStability = arActor.GetBaseActorValue(rStabilityInfo);
    uint32_t uiCrippledArms = 0;
    uint16_t usUnused;
    BGSBodyPartData* pBodyPartData = arActor.GetBodyPartData();
    if (pBodyPartData) {
        CrippledArmCounter counter = { uiCrippledArms, arActor, usUnused };
        pBodyPartData->BGSBodyPartData_ForEachPart_lambda_057807cb(counter);
    }
    float fStability = static_cast<float>(uiCrippledArms) * fAimStabilityCrippledArmPenalty.uValue.f + fbaseStability;
    if (fStability > 1.0f) {
        return 1.0f;
    }
    if (fStability >= 0.0f) {
        return fStability;
    }
    return 0.0f;
}
}   // namespace ns_CombatFormulas_CalculateActorAimStability

// @f4 0x140661430  shared/formulas/CombatFormulas.cpp:2449
namespace ns_CombatFormulas_CalculateAimModelWobble {
class ActorValueInfo;


class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    ActorValueInfo* pUnknown000;
    ActorValueInfo* pUnknown008;
    ActorValueInfo* pUnknown010;
    ActorValueInfo* pUnknown018;
    ActorValueInfo* pUnknown020;
};

class TESFileArray;


struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
struct Event;
}




class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo);
};

class TESBoundObject;
class BGSInventoryList;
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
public:
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    TESObjectCELL* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    TESBoundObject* pUnknown0E0;
    void* pUnknown0E8;
    LOADED_REF_DATA* pUnknown0F0;
    BGSInventoryList* pUnknown0F8;
    ExtraDataList* pUnknown100;
    void* pUnknown108;
};



class ActorState : public IMovementState {
public:
    unsigned int GetFlags2Bits11() const { return (uiFlags2 >> 11) & 7; }

    unsigned int uiFlags1;
    unsigned int uiFlags2;
};

class MovementControllerNPC;
class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    void* pUnknown198;
    void* pUnknown1A0;
    void* pUnknown1A8;
    void* pUnknown1B0;
    void* pUnknown1B8;
    void* pUnknown1C0;
    void* pUnknown1C8;
    void* pUnknown1D0;
    void* pUnknown1D8;
    void* pUnknown1E0;
    void* pUnknown1E8;
    void* pUnknown1F0;
    void* pUnknown1F8;
    void* pUnknown200;
    void* pUnknown208;
    void* pUnknown210;
    void* pUnknown218;
    void* pUnknown220;
    void* pUnknown228;
    void* pUnknown230;
    void* pUnknown238;
    void* pUnknown240;
    void* pUnknown248;
    void* pUnknown250;
    void* pUnknown258;
    void* pUnknown260;
    void* pUnknown268;
    void* pUnknown270;
    void* pUnknown278;
    void* pUnknown280;
    void* pUnknown288;
    void* pUnknown290;
    void* pUnknown298;
    void* pUnknown2A0;
    void* pUnknown2A8;
    void* pUnknown2B0;
    void* pUnknown2B8;
    void* pUnknown2C0;
    void* pUnknown2C8;
    void* pUnknown2D0;
    void* pUnknown2D8;
    void* pUnknown2E0;
    void* pUnknown2E8;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;    // +0x300
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    MovementControllerNPC* spMovementController;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
    TESFaction* pVendorFaction;
    void* AVStorage_BaseValuesA_pBuffer;
    void* pUnknown340;
    void* pUnknown348;
    void* AVStorage_ModifiersA_pBuffer;
    void* pUnknown358;
    void* pUnknown360;
    void* pUnknown368;
    BGSDialogueBranch* pExclusiveBranch;
    void* pUnknown378;
    void* pUnknown380;
    void* pUnknown388;
    void* pUnknown390;
    void* pUnknown398;
    void* pUnknown3A0;
    void* pUnknown3A8;
    void* pUnknown3B0;
    void* pUnknown3B8;
    void* pUnknown3C0;
    void* pUnknown3C8;
    void* pUnknown3D0;
    void* pUnknown3D8;
    void* pUnknown3E0;
    void* pUnknown3E8;
    void* pUnknown3F0;
    void* pUnknown3F8;
    void* pUnknown400;
    CastPowerItem* pCastPowerItems;
    TESForm* pSelectedPower;
    TESRace* pRace;
    Perks* pPerks;
    BipedAnim* spBiped;
    void* pUnknown430;
    void* pUnknown438;
    void* pUnknown440;
    void* pUnknown448;
    void* pUnknown450;
    void* pUnknown458;
    void* pUnknown460;
    void* pUnknown468;
    void* pUnknown470;
    void* pUnknown478;
    void* pUnknown480;
    void* pUnknown488;
};

struct UnknownBlock100 {
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
};

class PlayerCharacter : public Actor {
public:
    UnknownBlock100 Unknown490[9];
    void* pUnknownD90;
    TeleportPath* pUnknownD98;
    TESObjectWEAP* pUnknownDA0;
    void* pUnknownDA8;
    void* pUnknownDB0;
    void* pUnknownDB8;
    void* pUnknownDC0;
    void* pUnknownDC8;
    void* pUnknownDD0;
    void* pUnknownDD8;
    void* pUnknownDE0;
    void* pUnknownDE8;
    void* pUnknownDF0;
    void* pUnknownDF8;
    unsigned char ucUnknownE00;
    unsigned char ucFlagsE01;
};

// Actor pointer in uninitialized data (set at runtime).
extern Actor* TESObjectREFR_pPlayerRefr;

// PlayerCharacter pointer in uninitialized data (set at runtime).
extern PlayerCharacter* pPlayer;

// Multiplier applied to the stability factor in the case below (initialized data; 1.0 in the file).
extern float fAimStabilityCrouchedScopeMult_uValue_str;

class BGSEntryPoint {
public:
    enum ENTRY_POINT {
        ENTRY_POINT_UNKNOWN
    };

    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

// Capture chain of the per-item callback. AIProcess_ForEachEquippedItem_lambda_54d8df1c (AIProcess::ForEachEquippedItem<lambda>) visits the
// equipped items whose form type matches (0x2b here) and, through this chain, lowers *pStability to a per-item
// float (item entry +0x20, then +0x20, then +0x3c) when that is smaller.
struct WeaponStabilityCallback {
    float* pStability;
};

struct EquippedWeaponCallback {
    WeaponStabilityCallback* pCallback;
};

struct EquippedItemCallback {
    EquippedWeaponCallback* arFunctor;
};

void AIProcess_ForEachEquippedItem_lambda_54d8df1c(AIProcess* apProcess, unsigned char aeFormType, EquippedItemCallback& arCallback);

class CombatFormulas {
public:
    static float CalculateAimModelWobble(Actor& arActor);
};

// src: PC_PDB_2019 0x140661430
float CombatFormulas::CalculateAimModelWobble(Actor& arActor)
{
    ActorValue& rActorValue = ActorValue::QInstance();
    float factorStability = arActor.GetActorValue(*rActorValue.pUnknown020);
    if (&arActor == TESObjectREFR_pPlayerRefr && arActor.GetFlags2Bits11() - 1 <= 3 && (pPlayer->ucFlagsE01 & 4)) {
        factorStability *= fAimStabilityCrouchedScopeMult_uValue_str;
    }

    float fweaponStability = 1.0f;
    if (arActor.pCurrentProcess) {
        WeaponStabilityCallback kStability = {&fweaponStability};
        EquippedWeaponCallback kWeapon = {&kStability};
        EquippedItemCallback kItem = {&kWeapon};
        AIProcess_ForEachEquippedItem_lambda_54d8df1c(arActor.pCurrentProcess, 0x2b, kItem);
    }
    BGSEntryPoint::HandleEntryPoint(static_cast<BGSEntryPoint::ENTRY_POINT>(::BGSEntryPoint::MOD_ACTOR_SCOPE_STABILITY), &arActor, &factorStability);

    float fWobble = 1.0f - fweaponStability * factorStability;
    if (fWobble > 1.0f) {
        return 1.0f;
    }
    return fWobble >= 0.0f ? fWobble : 0.0f;
}
}   // namespace ns_CombatFormulas_CalculateAimModelWobble

// @f4 0x140661530  shared/formulas/CombatFormulas.cpp:2468
namespace ns_CombatFormulas_CalculateAimCrippleWobble {
// addr: 0x140661530
// src: reasoned; PC_PDB_2019 0x140661530 (CombatFormulas::CalculateAimCrippleWobble, param arActor, local weapon)

struct BGSBodyPartData;

// weapon flag word
struct WeaponFlags {
    uint32_t uiLow : 21;
    uint32_t bFlag21 : 1;
};

// BSIntrusiveRefCounted with a virtual deleting destructor
struct TBO_InstanceData {
    virtual ~TBO_InstanceData();
    long uiRefCount;
};

// TESObjectWEAP::InstanceData
struct WeaponInstanceData : TBO_InstanceData {
    char pad10[0x100];
    WeaponFlags flags;
};

// TESObjectWEAP
struct LocalTESObjectWEAP {
    char pad00[0x2a8];
    WeaponFlags flags;
};

// BGSObjectInstanceT<TESObjectWEAP>
struct BGSObjectInstanceT_TESObjectWEAP {
    LocalTESObjectWEAP* pObject;
    WeaponInstanceData* spInstanceData;

    ~BGSObjectInstanceT_TESObjectWEAP() throw() {
        WeaponInstanceData* data = spInstanceData;
        if (data) {
            if (_InterlockedDecrement(&data->uiRefCount) == 0) {
                delete data;
            }
        }
    }
};

// BGSEquipIndex
struct LocalBGSEquipIndex {
    uint32_t uiIndex;
};

// Actor
struct Actor {
    char pad00[0x134];
    uint32_t uiStateFlags;

    // GetBodyPartData
    BGSBodyPartData* Actor_GetBodyPartData() const;
    // GetCurrentWeapon
    BGSObjectInstanceT_TESObjectWEAP Actor_GetCurrentWeapon(LocalBGSEquipIndex aIndex) const;
};

struct EmptyFunctor {
};

// captured lambda state
struct Closure {
    uint32_t* uicount;
    Actor* arActor;
    EmptyFunctor* arFunc;
};

void BGSBodyPartData_ForEachPart_lambda_057807cb(BGSBodyPartData* apData, Closure& arClosure);

extern float fAimCrippleWobbleMultipleLimbs_uValue_str;
extern float fAimCrippleWobbleSingleLimb_uValue_str;
extern float fAimCrippleWobbleScopeMult_uValue_str;
extern float fAimCrippleWobbleIronSightMult_uValue_str;
extern float fAimCrippleWobbleHipMult_uValue_str;
extern LocalBGSEquipIndex BGSEquipIndex_DEFAULT;

float CombatFormulas_CalculateAimCrippleWobble(Actor& arActor) {
    uint32_t count = 0;
    BGSBodyPartData* data = arActor.Actor_GetBodyPartData();
    if (data) {
        EmptyFunctor functor;
        Closure closure;
        closure.uicount = &count;
        closure.arActor = &arActor;
        closure.arFunc = &functor;
        BGSBodyPartData_ForEachPart_lambda_057807cb(data, closure);
    }
    float fwobble;
    if (count > 1) {
        fwobble = fAimCrippleWobbleMultipleLimbs_uValue_str;
    } else if (count != 0) {
        fwobble = fAimCrippleWobbleSingleLimb_uValue_str;
    } else {
        fwobble = 0.0f;
    }
    BGSObjectInstanceT_TESObjectWEAP weapon = arActor.Actor_GetCurrentWeapon(BGSEquipIndex_DEFAULT);
    uint32_t state = (arActor.uiStateFlags >> 14) & 0xf;
    if (((state - 6) & 0xfffffffd) == 0) {
        bool flagSet = false;
        if (weapon.pObject) {
            if (weapon.spInstanceData) {
                flagSet = weapon.spInstanceData->flags.bFlag21;
            } else {
                flagSet = weapon.pObject->flags.bFlag21;
            }
        }
        if (flagSet) {
            fwobble *= fAimCrippleWobbleScopeMult_uValue_str;
        } else {
            fwobble *= fAimCrippleWobbleIronSightMult_uValue_str;
        }
    } else {
        fwobble *= fAimCrippleWobbleHipMult_uValue_str;
    }
    return fwobble;
}
}   // namespace ns_CombatFormulas_CalculateAimCrippleWobble

// @f4 0x140661640  shared/formulas/CombatFormulas.cpp:2523
namespace ns_CombatFormulas_GetNumCrippledForCondition {
struct Slot {
    char pad[0x100];
    void* link;
};

struct Mgr {
    char pad[0x58];
    Slot* slots[26];
};

Mgr* Actor_GetBodyPartData();
bool Actor_IsCrippled(void* self, void* link);

int CombatFormulas_GetNumCrippledForCondition(void* arActor, void* arActorValue) {
    int count = 0;
    Mgr* mgr = Actor_GetBodyPartData();
    if (mgr) {
        for (int i = 0; i < 26; ++i) {
            Slot* s = mgr->slots[i];
            if (s && s->link && s->link == arActorValue) {
                if (Actor_IsCrippled(arActor, s->link))
                    ++count;
            }
        }
    }
    return count;
}
}   // namespace ns_CombatFormulas_GetNumCrippledForCondition

// @f4 0x1406616d0  shared/formulas/CombatFormulas.cpp:2543
namespace ns_CombatFormulas_IsConditionCrippled {
// src: PC_PDB_2019 0x1406616d0

class ActorValueInfo;

class BGSBodyPart {
public:
    uint8_t unk000[0x100];
    const ActorValueInfo* pActorValue;
};

class BGSBodyPartData {
public:
    uint8_t unk00[0x58];
    BGSBodyPart* pPartArray[26];
};

class ActorValueOwner {
public:
    virtual void V00();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
};

class Actor {
public:
    virtual void V00();
    BGSBodyPartData* GetBodyPartData() const;

    uint8_t unk08[0x58 - 0x08];
    ActorValueOwner ValueOwner;
};

class CombatFormulas {
public:
    static bool IsConditionCrippled(const Actor& arActor, const ActorValueInfo& arActorValue);
};

// True when a body part tracked by this condition value has the value at or below zero.
bool CombatFormulas::IsConditionCrippled(const Actor& arActor, const ActorValueInfo& arActorValue)
{
    bool bcrippled = false;
    BGSBodyPartData* pbodyPartData = arActor.GetBodyPartData();
    if (pbodyPartData) {
        bool bContinue = true;
        for (uint32_t i = 0; i < 26 && bContinue; ++i) {
            BGSBodyPart* pPart = pbodyPartData->pPartArray[i];
            if (pPart) {
                const ActorValueInfo* pValue = pPart->pActorValue;
                if (pValue && pValue == &arActorValue) {
                    if (!(arActor.ValueOwner.GetActorValue(*pValue) > 0.0f))
                        bcrippled = true;
                }
                bContinue = !bcrippled;
            }
        }
    }
    return bcrippled;
}
}   // namespace ns_CombatFormulas_IsConditionCrippled

// @f4 0x140661790  shared/formulas/CombatFormulas.cpp:2533
namespace ns_CombatFormulas_GetNumCrippledAttackConditions {
struct Functor
{
    int* uicount;
    void* arActor;
    bool* arFunc;
};

void* Actor_GetBodyPartData();
void BGSBodyPartData_ForEachPart_lambda_057807cb(void* obj, Functor* f);

int CombatFormulas_GetNumCrippledAttackConditions(void* arActor)
{
    bool getNumAttackCrippled;
    int result = 0;
    void* obj = Actor_GetBodyPartData();
    if (obj) {
        Functor f = { &result, arActor, &getNumAttackCrippled };
        BGSBodyPartData_ForEachPart_lambda_057807cb(obj, &f);
    }
    return result;
}
}   // namespace ns_CombatFormulas_GetNumCrippledAttackConditions

// @f4 0x140661a00  shared/formulas/CombatFormulas.cpp:2604
namespace ns_CombatFormulas_CalcWeaponRanges {
class Actor;
extern "C" void BGSEntryPoint_HandleEntryPoint(int a, void* b, void* c, float* d);

struct BGSObjectInstanceT_TESObjectWEAP {
    void* pObject;
    uint8_t* spInstanceData;
};

extern "C" void CombatFormulas_CalcWeaponRanges(Actor* apActor, BGSObjectInstanceT_TESObjectWEAP* arWeapon, float* arfMinRange, float* arfMaxRange)
{
    *arfMaxRange = 0.0f;
    *arfMinRange = 0.0f;
    if (arWeapon->pObject == nullptr) {
        return;
    }
    float frangeMult = 1.0f;
    if (apActor != nullptr) {
        BGSEntryPoint_HandleEntryPoint(0x8d, apActor, arWeapon, &frangeMult);
    }
    uint8_t* p = arWeapon->spInstanceData;
    float v0;
    if (p != nullptr) {
        v0 = *reinterpret_cast<float*>(p + 0xd0);
    } else {
        v0 = *reinterpret_cast<float*>(static_cast<uint8_t*>(arWeapon->pObject) + 0x268);
    }
    *arfMinRange = v0 * frangeMult;
    float v1;
    if (p != nullptr) {
        v1 = *reinterpret_cast<float*>(p + 0xd4);
    } else {
        v1 = *reinterpret_cast<float*>(static_cast<uint8_t*>(arWeapon->pObject) + 0x26c);
    }
    *arfMaxRange = v1 * frangeMult;
}
}   // namespace ns_CombatFormulas_CalcWeaponRanges

// @f4 0x140661be0  shared/formulas/CombatFormulas.cpp:2655
struct ObjectReference;
extern const float real_3f800000;
extern float fScopeSteadyAPDrainPerSec_uValue_str;

bool BGSEntryPoint_HandleEntryPoint(int32_t condition, ObjectReference* subject, float* result, ...);

float CombatFormulas_CalcScopeSteadyActionPointDrain(ObjectReference* arActor, float afDeltaSec)
{
    float fdrainMult = 1.0f;
    BGSEntryPoint_HandleEntryPoint(BGSEntryPoint::MOD_SCOPE_HOLD_BREATH_AP_DRAIN_MULT, arActor, &fdrainMult);
    return -(fScopeSteadyAPDrainPerSec_uValue_str * fdrainMult * afDeltaSec);
}

// @f4 0x140661c40  shared/formulas/CombatFormulas.cpp:2670
namespace ns_CombatFormulas_GetWeaponDisplayDamage {
class TESForm;
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long uiRefCount;
};
struct TESFormVtbl {
  void *slots[0x57];
  TBO_InstanceData *(*GetBaseInstanceData)(const TESForm *);
};
class TESForm {
public:
  TESFormVtbl *vtbl;
  TBO_InstanceData *GetBaseInstanceData() const {
    return vtbl->GetBaseInstanceData(this);
  }
};
class ActorValueInfo;
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &) const;
  float GetValue(const ActorValueInfo &info) const { return GetActorValue(info); }
};
class TESObjectREFR : public TESForm {
public:
  char refrData[0x58 - 8];
  ActorValueOwner actorValues;
  float GetActorValue(const ActorValueInfo &info) const {
    return actorValues.GetActorValue(info);
  }
};
class Actor : public TESObjectREFR {};
class PlayerCharacter : public Actor {};
extern PlayerCharacter *pPlayer;
inline PlayerCharacter *GetPlayer() { return pPlayer; }

class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
  char values[0x48];
  ActorValueInfo *pDamageValue;
};

class TESAmmo;
class BGSExplosion {
public:
  char formData[0x120];
  float fDamage;
};
class BGSProjectile {
public:
  char formData[0xc0];
  unsigned int Data_iFlags;
  char projectileData[0xe8 - 0xc4];
  BGSExplosion *pExplosionType;
  bool IsExplosion() const { return (Data_iFlags >> 1) & 1; }
  BGSExplosion *GetExplosion() const {
    if (IsExplosion() && pExplosionType)
      return pExplosionType;
    return 0;
  }
};
class TESObjectWEAP : public TESForm {
public:
  struct InstanceData : public TBO_InstanceData {};
  BGSProjectile *GetProjectile(const TESAmmo *apAmmo,
                               const InstanceData *apData) const throw();
};

class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *pInstanceData;
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *data = pInstanceData;
    if (data && _InterlockedDecrement(&data->uiRefCount) == 0)
      delete data;
  }
  TBO_InstanceData *GetInstanceData() const {
    if (pInstanceData)
      return pInstanceData;
    return pObject ? pObject->GetBaseInstanceData() : 0;
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};

class BGSEntryPoint {
public:
  enum ENTRY_POINT { MOD_WEAPON_DAMAGE = 0x23, MOD_EXPLOSION_DAMAGE = 0x63 };
  static bool HandleEntryPoint(ENTRY_POINT aEntryPoint, Actor *apPerkOwner,
                               ...) throw();
};


class CombatFormulas {
public:
  static float CalcWeaponDamage(const TESForm *apActorForm,
                                const TESObjectWEAP::InstanceData *apWeapon,
                                const TESAmmo *apAmmo, float afCondition,
                                float afDamageMultiplier) throw();
  static float
  GetWeaponDisplayDamage(const BGSObjectInstanceT<TESObjectWEAP> &arWeapon,
                         const TESAmmo *apAmmo, float aCondition);
};

static inline float ModExplosionDamage(const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, float afDamage) {
  BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_EXPLOSION_DAMAGE, pPlayer, &arWeapon, &afDamage);
  return afDamage;
}
// src: PC_PDB_2019 0x140661c40
float CombatFormulas::GetWeaponDisplayDamage(
    const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, const TESAmmo *apAmmo,
    float aCondition) {
  float fretVal = 0.0f;
  float explosionDmg = 0.0f;
  fretVal = CalcWeaponDamage(
      pPlayer,
      static_cast<const TESObjectWEAP::InstanceData *>(
          arWeapon.GetInstanceData()),
      apAmmo, aCondition, 1.0f);
  if (arWeapon.pObject) {
    BGSObjectInstance playerInstance(pPlayer, 0);
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_WEAPON_DAMAGE,
                                    pPlayer, &arWeapon, 0, &fretVal);
  }
  fretVal *= GetPlayer()->actorValues.GetValue(*ActorValue::QInstance().pDamageValue);
  BGSProjectile *pprojectile = arWeapon.pObject ? static_cast<TESObjectWEAP *>(arWeapon.pObject)->GetProjectile(apAmmo, static_cast<const TESObjectWEAP::InstanceData *>(arWeapon.pInstanceData)) : 0;
  BGSExplosion *pexplosion = pprojectile ? pprojectile->GetExplosion() : 0;
  if (pexplosion)
    explosionDmg = pexplosion->fDamage;
  fretVal += ModExplosionDamage(arWeapon, explosionDmg);
  return fretVal;
}
}   // namespace ns_CombatFormulas_GetWeaponDisplayDamage

// @f4 0x140661dd0  shared/formulas/CombatFormulas.cpp:2710
namespace ns_CombatFormulas_GetWeaponDisplayRange {
class TBO_InstanceData;

class BGSObjectInstance {
public:
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class TESObjectWEAP;

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    T* GetObject() const { return reinterpret_cast<T*>(pObject); }
};

class TESFileArray;
class EnchantmentItem;
class TESObjectWEAP {
public:
    class InstanceData {
    public:
        void* pUnknown00;
        void* pUnknown08;
        void* pAttackSound;
        void* pAttackSound2D;
        void* pAttackLoop;
        void* pAttackFailSound;
        void* pIdleSound;
        void* pEquipSound;
        void* pUnEquipSound;
        void* pFastEquipSound;
        void* pBlockBashData;
        void* pImpactDataSet;
        void* pNPCAddAmmoList;
        void* pAmmo;
        void* pEquipSlot;
        void* pEffect;
        void* pKeywords;
        void* pAimModel;
        void* pZoomData;
        void* pRangedData;
        void* pEnchantments;
        void* pMaterialSwapA;
        void* pDamageTypesA;
        void* pActorValuesA;
        void* pUnknownC0;
        void* pUnknownC8;
        float fMinRange;
        float fMaxRange;
    };

    static float GetMinRange(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) {
        const InstanceData* pData = reinterpret_cast<const InstanceData*>(arWeapon.pInstanceData);
        return pData ? pData->fMinRange : arWeapon.GetObject()->weaponData.fMinRange;
    }
    static float GetMaxRange(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) {
        const InstanceData* pData = reinterpret_cast<const InstanceData*>(arWeapon.pInstanceData);
        return pData ? pData->fMaxRange : arWeapon.GetObject()->weaponData.fMaxRange;
    }

    void* pUnknown000;
    TESFileArray* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    BGSTransform* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    BGSMaterialSwap* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    EnchantmentItem* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    DestructibleObjectData* pUnknown0E8;
    void* pUnknown0F0;
    BGSEquipSlot* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    BGSSoundDescriptorForm* pUnknown128;
    BGSSoundDescriptorForm* pUnknown130;
    void* pUnknown138;
    BGSImpactDataSet* pUnknown140;
    BGSMaterialType* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    BGSInstanceNamingRules* pUnknown190;
    InstanceData weaponData;
};

class BGSEntryPoint {
public:
    enum ENTRY_POINT {
        ENTRY_POINT_UNKNOWN
    };

    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apActor, ...);
};

class CombatFormulas {
public:
    static float GetWeaponDisplayRange(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
};

// Actor pointer in uninitialized data (set at runtime), passed as HandleEntryPoint's Actor argument.
extern Actor* pPlayer;
extern SettingT<GameSettingCollection> fDispRangeMinRangeMult;
extern SettingT<GameSettingCollection> fDispRangeMaxRangeMult;

// src: PC_PDB_2019 0x140661dd0
float CombatFormulas::GetWeaponDisplayRange(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) {
    float fmaxRange;
    float fminRange = fmaxRange = 0.0f;
    if (arWeapon.pObject) {
        float fRangeMult = 1.0f;
        if (pPlayer) {
            BGSEntryPoint::HandleEntryPoint(static_cast<BGSEntryPoint::ENTRY_POINT>(0x8D), pPlayer, &arWeapon, &fRangeMult);
        }
        fminRange = TESObjectWEAP::GetMinRange(arWeapon) * fRangeMult;
        fmaxRange = TESObjectWEAP::GetMaxRange(arWeapon) * fRangeMult;
    }
    return fDispRangeMaxRangeMult.uValue.f * fmaxRange + fDispRangeMinRangeMult.uValue.f * fminRange;
}
}   // namespace ns_CombatFormulas_GetWeaponDisplayRange

// @f4 0x140661e80  shared/formulas/CombatFormulas.cpp:2727
namespace ns_CombatFormulas_GetWeaponDisplayRateOfFire {
extern "C" float fDispRoFMult_uValue_str;

extern "C" float TESObjectWEAP_GetShotsPerSecond();

float CombatFormulas_GetWeaponDisplayRateOfFire(float arWeapon)
{
    float fshotsPerSec = TESObjectWEAP_GetShotsPerSecond();
    float factor = fDispRoFMult_uValue_str;
    return fshotsPerSec * factor;
}
}   // namespace ns_CombatFormulas_GetWeaponDisplayRateOfFire

// @f4 0x140661eb0  shared/formulas/CombatFormulas.cpp:2737
namespace ns_CombatFormulas_GetWeaponDisplayAccuracy {
extern "C" float CombatFormulas_CalcWeaponAccuracy(void* self);

// The tag word of the shared value object.  src: reasoned name
extern "C" const uint64_t IgnoreWeapAccBonusInUI_pForm;

// Per-unit conversion factors: -0.01 and 100.  src: reasoned name
extern "C" const float real_bc23d70a;

// The embedded object the node exposes at +0x08.  src: reasoned name
struct BGSKeywordForm
{
    virtual void v0();
    virtual bool Check(uint64_t uiTag, void* pOwner);   // slot +0x08
};

// The node returned by the holder's query.  src: reasoned name
struct Node
{
    uint64_t  m_uiUnknown00;
    BGSKeywordForm m_inner;      // +0x08
};

// The holder stored at owner+0x08.  src: reasoned name
struct InstanceData
{
    virtual void v0();
    virtual Node* GetKeywordData();   // slot +0x08
    uint8_t m_auGap08[0x136 - 8];
    uint8_t cAccuracyBonus;    // +0x136
};

// The owner's alternate source of the index.  src: reasoned name
struct Fallback
{
    uint8_t m_auGap00[0x2ce];
    uint8_t m_ucIndex2ce;    // +0x2ce
};

// The object this conversion runs on.  src: reasoned name
struct BGSObjectInstanceT_TESObjectWEAP
{
    Fallback* pObject;   // +0x00
    InstanceData*   spInstanceData;     // +0x08
};

// Returns the unit's condition offset scaled to a percentage.  src: reasoned name
float CombatFormulas_GetWeaponDisplayAccuracy(BGSObjectInstanceT_TESObjectWEAP* arWeapon)
{
    float fValue = CombatFormulas_CalcWeaponAccuracy(arWeapon);

    if (arWeapon->spInstanceData != 0)
    {
        Node* pkeywords = arWeapon->spInstanceData->GetKeywordData();
        if (pkeywords != 0 && pkeywords->m_inner.Check(IgnoreWeapAccBonusInUI_pForm, arWeapon->spInstanceData))
        {
            uint8_t ucIndex;
            if (arWeapon->spInstanceData != 0)
                ucIndex = arWeapon->spInstanceData->cAccuracyBonus;
            else
                ucIndex = arWeapon->pObject->m_ucIndex2ce;

            fValue += (float)ucIndex * real_bc23d70a;
        }
    }

    float& refValue = fValue;
    refValue *= 100.0f;
    return fValue;
}
}   // namespace ns_CombatFormulas_GetWeaponDisplayAccuracy

// @f4 0x140661f60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatFormulas_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, layout::BSResource_Entry_NiNode* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool CombatFormulas_lambda_3917b636_operator_call(lambda_3917b636* key, layout::BSResource_RHandleType_Entry_NiNode* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, aHandle->pEntry, key->aeNewPriority);
    }
    return false;
}
}   // namespace ns_CombatFormulas_lambda_3917b636_operator_call

// @f4 0x140661fb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatFormulas_lambda_4b841932_operator_call {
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

bool CombatFormulas_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_CombatFormulas_lambda_4b841932_operator_call

// @f4 0x140662020  bsmain/Setting.h:704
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

int CombatFormulas_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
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

// @f4 0x140662080  bsmain/Setting.h:728
namespace ns_CombatFormulas_lambda_8070c6ed_operator_call {
// CombatFormulas_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Add();
    virtual void Remove();
    virtual void WriteSetting();
    virtual bool ReadSetting(Item* a_item);  // 20
};

struct Callback {
    bool*              bres;   // 00
    Checker* __this;  // 08

    uint32_t CombatFormulas_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::CombatFormulas_lambda_8070c6ed_operator_call(void* a_key, Item* apSetting)
{
    if (apSetting) {
        *bres &= __this->ReadSetting(apSetting);
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatFormulas_lambda_8070c6ed_operator_call

// @f4 0x1406620d0  game/ai/AIProcess.h:1380
namespace ns_CombatFormulas_lambda_b9c944ed_operator_call {
// BSTArray<EquippedItem, BSScrapArrayAllocator>::Add; adds one item and returns its index.  // src: PDB 1.10.155
extern "C" int BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* array, const void* item);

// CombatFormulas_lambda_b9c944ed_operator_call  // src: PDB 1.10.155 (<lambda_b9c944ed12adca13f3e08d8c84a6d106>::operator())
__int64 CombatFormulas_lambda_b9c944ed_operator_call(void** arEquippedItem, const void* item) {
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*arEquippedItem, item);
    return BSContainer::Continue;
}
}   // namespace ns_CombatFormulas_lambda_b9c944ed_operator_call

// @f4 0x140662100  game/ai/AIProcess.h:1395
namespace ns_CombatFormulas_lambda_30d350e1_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int CombatFormulas_lambda_30d350e1_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_CombatFormulas_lambda_30d350e1_operator_call

// @f4 0x140662210  shared/formulas/CombatFormulas.cpp:1611
namespace ns_GetResistanceFactors {
struct ActorValueInfo {
    enum { Resistance = 4 };
    unsigned char formAndValueData[0x16c];
    unsigned flagBits : 24;
    unsigned percentage : 1;
    unsigned upperFlags : 7;
    unsigned eAVType;
};

struct ActorValueRegistry {
    enum Builtin {
        Physical = 21, Poison = 49, Fire = 92, Electrical = 93, Frost = 94,
        RadiationIngestion = 96, RadiationExposure = 97, Energy = 99
    };
    ActorValueInfo* values[132];
};
ActorValueRegistry* BSTSingletonImplicit_ActorValue_QInstance();

struct ResistanceSettings {
    float fDamageFactor, fDamageBase;
    float fResistanceFactor, fResistanceBase, fReductionExp;
    float fMinDamageReduction, fMaxDamageReduction;
};

// Physical resistance settings.
extern float fPhysicalDamageFactor_uValue_str, fPhysicalDamageBase_uValue_str, fPhysicalArmorFactor_uValue_str, fPhysicalArmorBase_uValue_str, fPhysicalArmorDmgReductionExp_uValue_str, fPhysicalMaxDamageReduction_uValue_str, fPhysicalMinDamageReduction_uValue_str;

// Fire resistance settings.
extern float fFireDamageFactor_uValue_str, fFireDamageBase_uValue_str, fFireArmorFactor_uValue_str, fFireArmorBase_uValue_str, fFireArmorDmgReductionExp_uValue_str, fFireMaxDamageReduction_uValue_str, fFireMinDamageReduction_uValue_str;

// Frost resistance settings.
extern float fFrostDamageFactor_uValue_str, fFrostDamageBase_uValue_str, fFrostArmorFactor_uValue_str, fFrostArmorBase_uValue_str, fFrostArmorDmgReductionExp_uValue_str, fFrostMaxDamageReduction_uValue_str, fFrostMinDamageReduction_uValue_str;

// Energy resistance settings.
extern float fEnergyDamageFactor_uValue_str, fEnergyDamageBase_uValue_str, fEnergyArmorFactor_uValue_str, fEnergyArmorBase_uValue_str, fEnergyArmorDmgReductionExp_uValue_str, fEnergyMaxDamageReduction_uValue_str, fEnergyMinDamageReduction_uValue_str;

// Electrical resistance settings.
extern float fShockDamageFactor_uValue_str, fShockDamageBase_uValue_str, fShockArmorFactor_uValue_str, fShockArmorBase_uValue_str, fShockArmorDmgReductionExp_uValue_str, fShockMaxDamageReduction_uValue_str, fShockMinDamageReduction_uValue_str;

// Radiation resistance settings.
extern float fRadsDamageFactor_uValue_str, fRadsDamageBase_uValue_str, fRadsArmorFactor_uValue_str, fRadsArmorBase_uValue_str, fRadsArmorDmgReductionExp_uValue_str, fRadsMaxDamageReduction_uValue_str, fRadsMinDamageReduction_uValue_str;

// Poison resistance settings.
extern float fPoisonDamageFactor_uValue_str, fPoisonDamageBase_uValue_str, fPoisonArmorFactor_uValue_str, fPoisonArmorBase_uValue_str, fPoisonArmorDmgReductionExp_uValue_str, fPoisonMaxDamageReduction_uValue_str, fPoisonMinDamageReduction_uValue_str;

bool GetResistanceFactors(const ActorValueInfo* arResistance, ResistanceSettings* arFactors)
{
    bool bresult = false;
    if (!arResistance->percentage && arResistance->eAVType == ActorValueInfo::Resistance) {
        bresult = true;
        if (arResistance == BSTSingletonImplicit_ActorValue_QInstance()->values[ActorValueRegistry::Physical]) {
            arFactors->fDamageFactor = fPhysicalDamageFactor_uValue_str;
            arFactors->fDamageBase = fPhysicalDamageBase_uValue_str;
            arFactors->fResistanceFactor = fPhysicalArmorFactor_uValue_str;
            arFactors->fResistanceBase = fPhysicalArmorBase_uValue_str;
            arFactors->fReductionExp = fPhysicalArmorDmgReductionExp_uValue_str;
            arFactors->fMinDamageReduction = fPhysicalMinDamageReduction_uValue_str;
            arFactors->fMaxDamageReduction = fPhysicalMaxDamageReduction_uValue_str;
        } else if (arResistance == BSTSingletonImplicit_ActorValue_QInstance()->values[ActorValueRegistry::Fire]) {
            arFactors->fDamageFactor = fFireDamageFactor_uValue_str;
            arFactors->fDamageBase = fFireDamageBase_uValue_str;
            arFactors->fResistanceFactor = fFireArmorFactor_uValue_str;
            arFactors->fResistanceBase = fFireArmorBase_uValue_str;
            arFactors->fReductionExp = fFireArmorDmgReductionExp_uValue_str;
            arFactors->fMinDamageReduction = fFireMinDamageReduction_uValue_str;
            arFactors->fMaxDamageReduction = fFireMaxDamageReduction_uValue_str;
        } else if (arResistance == BSTSingletonImplicit_ActorValue_QInstance()->values[ActorValueRegistry::Frost]) {
            arFactors->fDamageFactor = fFrostDamageFactor_uValue_str;
            arFactors->fDamageBase = fFrostDamageBase_uValue_str;
            arFactors->fResistanceFactor = fFrostArmorFactor_uValue_str;
            arFactors->fResistanceBase = fFrostArmorBase_uValue_str;
            arFactors->fReductionExp = fFrostArmorDmgReductionExp_uValue_str;
            arFactors->fMinDamageReduction = fFrostMinDamageReduction_uValue_str;
            arFactors->fMaxDamageReduction = fFrostMaxDamageReduction_uValue_str;
        } else if (arResistance == BSTSingletonImplicit_ActorValue_QInstance()->values[ActorValueRegistry::Energy]) {
            arFactors->fDamageFactor = fEnergyDamageFactor_uValue_str;
            arFactors->fDamageBase = fEnergyDamageBase_uValue_str;
            arFactors->fResistanceFactor = fEnergyArmorFactor_uValue_str;
            arFactors->fResistanceBase = fEnergyArmorBase_uValue_str;
            arFactors->fReductionExp = fEnergyArmorDmgReductionExp_uValue_str;
            arFactors->fMinDamageReduction = fEnergyMinDamageReduction_uValue_str;
            arFactors->fMaxDamageReduction = fEnergyMaxDamageReduction_uValue_str;
        } else if (arResistance == BSTSingletonImplicit_ActorValue_QInstance()->values[ActorValueRegistry::Electrical]) {
            arFactors->fDamageFactor = fShockDamageFactor_uValue_str;
            arFactors->fDamageBase = fShockDamageBase_uValue_str;
            arFactors->fResistanceFactor = fShockArmorFactor_uValue_str;
            arFactors->fResistanceBase = fShockArmorBase_uValue_str;
            arFactors->fReductionExp = fShockArmorDmgReductionExp_uValue_str;
            arFactors->fMinDamageReduction = fShockMinDamageReduction_uValue_str;
            arFactors->fMaxDamageReduction = fShockMaxDamageReduction_uValue_str;
        } else if (arResistance == BSTSingletonImplicit_ActorValue_QInstance()->values[ActorValueRegistry::RadiationIngestion] ||
                   arResistance == BSTSingletonImplicit_ActorValue_QInstance()->values[ActorValueRegistry::RadiationExposure]) {
            arFactors->fDamageFactor = fRadsDamageFactor_uValue_str;
            arFactors->fDamageBase = fRadsDamageBase_uValue_str;
            arFactors->fResistanceFactor = fRadsArmorFactor_uValue_str;
            arFactors->fResistanceBase = fRadsArmorBase_uValue_str;
            arFactors->fReductionExp = fRadsArmorDmgReductionExp_uValue_str;
            arFactors->fMinDamageReduction = fRadsMinDamageReduction_uValue_str;
            arFactors->fMaxDamageReduction = fRadsMaxDamageReduction_uValue_str;
        } else if (arResistance == BSTSingletonImplicit_ActorValue_QInstance()->values[ActorValueRegistry::Poison]) {
            arFactors->fDamageFactor = fPoisonDamageFactor_uValue_str;
            arFactors->fDamageBase = fPoisonDamageBase_uValue_str;
            arFactors->fResistanceFactor = fPoisonArmorFactor_uValue_str;
            arFactors->fResistanceBase = fPoisonArmorBase_uValue_str;
            arFactors->fReductionExp = fPoisonArmorDmgReductionExp_uValue_str;
            arFactors->fMinDamageReduction = fPoisonMinDamageReduction_uValue_str;
            arFactors->fMaxDamageReduction = fPoisonMaxDamageReduction_uValue_str;
        } else {
            bresult = false;
        }
    }
    return bresult;
}
}   // namespace ns_GetResistanceFactors

// @f4 0x140662680  shared/formulas/CombatFormulas.cpp:2383
namespace ns_CombatFormulas_lambda_c6672402_operator_call {
// The float combiner.  src: traced callee
extern "C" float CombatFormulas_lambda_a0c20160_operator_call(void* p0, float value, void* p20);

// The argument object.  src: reasoned name
struct ArgObject {
    uint8_t m_pad000[0x1a];
    uint8_t cFormType;   // +0x1a
    uint8_t m_pad01b[5];
    void* m_pField20;     // +0x20
};

// The accumulator object.  src: reasoned name
struct Accumulator {
    void* calcLimbDamage;   // +0x00
    float* ftotalLimbDamage;  // +0x08
};

// Combines the float into the accumulator.  src: reasoned name
uint32_t CombatFormulas_lambda_c6672402_operator_call(Accumulator* self, ArgObject* apDamageTypeForm, float afDamageValue)
{
    if (apDamageTypeForm && apDamageTypeForm->cFormType == 0xc) {
        float result = afDamageValue;
        if (apDamageTypeForm->m_pField20)
            result = CombatFormulas_lambda_a0c20160_operator_call(self->calcLimbDamage, afDamageValue, apDamageTypeForm->m_pField20);

        float* pOut = self->ftotalLimbDamage;
        *pOut += result;
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatFormulas_lambda_c6672402_operator_call

// @f4 0x140662740  shared/formulas/CombatFormulas.cpp:2534
namespace ns_CombatFormulas_lambda_3309ef2b_operator_call {
struct ActorValue
{
    char pad0[0x118];
    int64_t pLEFT_ATTACK_CONDITION; // +0x118
    char pad120[0xD8];
    int64_t pRIGHT_ATTACK_CONDITION; // +0x1F8
    char pad200[0x128];
    int64_t pATTACK_CONDITION_ALT1; // +0x328
    int64_t pATTACK_CONDITION_ALT2; // +0x330
};

uint64_t BSTSingletonImplicit_ActorValue_QInstance();

uint8_t CombatFormulas_lambda_3309ef2b_operator_call(uint64_t self,int64_t apInfo)
{
  int64_t instance = BSTSingletonImplicit_ActorValue_QInstance();

  if (reinterpret_cast<ActorValue*>(instance)->pRIGHT_ATTACK_CONDITION != apInfo) {
    instance = BSTSingletonImplicit_ActorValue_QInstance();
    if (reinterpret_cast<ActorValue*>(instance)->pLEFT_ATTACK_CONDITION != apInfo) {
      instance = BSTSingletonImplicit_ActorValue_QInstance();
      if (reinterpret_cast<ActorValue*>(instance)->pATTACK_CONDITION_ALT1 != apInfo) {
        instance = BSTSingletonImplicit_ActorValue_QInstance();
        if (reinterpret_cast<ActorValue*>(instance)->pATTACK_CONDITION_ALT2 != apInfo) {
          return 0;
        }
      }
    }
  }
  return 1;
}
}   // namespace ns_CombatFormulas_lambda_3309ef2b_operator_call

// @f4 0x1406627a0  shared/formulas/CombatFormulas.cpp:2534
namespace ns_CombatFormulas_lambda_3309ef2b_helper_func_cdecl {
struct ActorValue
{
    char pad0[0x118];
    int64_t pLEFT_ATTACK_CONDITION; // +0x118
    char pad120[0xD8];
    int64_t pRIGHT_ATTACK_CONDITION; // +0x1F8
    char pad200[0x128];
    int64_t pATTACK_CONDITION_ALT1; // +0x328
    int64_t pATTACK_CONDITION_ALT2; // +0x330
};

uint64_t BSTSingletonImplicit_ActorValue_QInstance();

uint8_t CombatFormulas_lambda_3309ef2b_helper_func_cdecl(int64_t apInfo)
{
  int64_t instance = BSTSingletonImplicit_ActorValue_QInstance();

  if (reinterpret_cast<ActorValue*>(instance)->pRIGHT_ATTACK_CONDITION != apInfo) {
    instance = BSTSingletonImplicit_ActorValue_QInstance();
    if (reinterpret_cast<ActorValue*>(instance)->pLEFT_ATTACK_CONDITION != apInfo) {
      instance = BSTSingletonImplicit_ActorValue_QInstance();
      if (reinterpret_cast<ActorValue*>(instance)->pATTACK_CONDITION_ALT1 != apInfo) {
        instance = BSTSingletonImplicit_ActorValue_QInstance();
        if (reinterpret_cast<ActorValue*>(instance)->pATTACK_CONDITION_ALT2 != apInfo) {
          return 0;
        }
      }
    }
  }
  return 1;
}
}   // namespace ns_CombatFormulas_lambda_3309ef2b_helper_func_cdecl

// @f4 0x140662830  shared/formulas/CombatFormulas.cpp:2551
namespace ns_CombatFormulas_lambda_ccbd8470_operator_call {
class ActorValueInfo;
struct PART_DATA { char pad00[0x80]; ActorValueInfo* pActorValue; char pad88[0x20]; };   // the members used here
struct BGSBodyPart { char pad00[0x80]; PART_DATA Data; };   // the members used here
struct lambda_ccbd8470 { bool* bcrippled; const Actor* arActor; const ActorValueInfo* arActorValue; };   // the members used here

typedef float (*MemberCallback_27)(uint64_t, uint64_t);

uint64_t CombatFormulas_lambda_ccbd8470_operator_call(lambda_ccbd8470* self, BGSBodyPart* arBodyPart)
{
    ActorValueInfo* actorValue = arBodyPart->Data.pActorValue;
    if (actorValue != 0) {
        if (actorValue == self->arActorValue) {
            const Actor* actor = self->arActor;
            const uint64_t value311 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<uint64_t>(actor) + 0x58);
            const float callResult391 = (*reinterpret_cast<const MemberCallback_27*>(value311 + 0x8))((reinterpret_cast<uint64_t>(actor) + 0x58), reinterpret_cast<uint64_t>(actorValue));
            if (!(callResult391 > _mm_cvtss_f32(_mm_setzero_ps()))) {
                *reinterpret_cast<uint8_t*>(self->bcrippled) = 1;
            }
        }
    }
    const uint8_t value611 = *reinterpret_cast<const uint8_t*>(self->bcrippled);
    return static_cast<uint8_t>(value611 == static_cast<uint8_t>(0));
}
}   // namespace ns_CombatFormulas_lambda_ccbd8470_operator_call

// @f4 0x140662890  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatFormulas_lambda_d02714e6_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, layout::BSResource_Entry_CpuBuffer* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool CombatFormulas_lambda_d02714e6_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_CombatFormulas_lambda_d02714e6_operator_call

// @f4 0x140662910  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatFormulas_lambda_055bd46b_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, layout::BSResource_Entry_BSAnimationDBData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool CombatFormulas_lambda_055bd46b_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_CombatFormulas_lambda_055bd46b_operator_call

// @f4 0x1406629a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatFormulas_lambda_2238e371_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool CombatFormulas_lambda_2238e371_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatFormulas_lambda_2238e371_operator_call

// @f4 0x1406629c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatFormulas_lambda_2238e371_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool CombatFormulas_lambda_2238e371_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatFormulas_lambda_2238e371_helper_func_cdecl

// @f4 0x140662a30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatFormulas_lambda_9505c0fb_operator_call {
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

bool CombatFormulas_lambda_9505c0fb_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_CombatFormulas_lambda_9505c0fb_operator_call

// @f4 0x140662a80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatFormulas_lambda_9505c0fb_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatFormulas_lambda_9505c0fb_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatFormulas_lambda_9505c0fb_helper_func_cdecl

// @f4 0x140662b00  game/ai/AIProcess.h:1441
namespace ns_CombatFormulas_lambda_82c4be2d_operator_call {
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& arEquippedItem)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(arEquippedItem.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatFormulas_lambda_82c4be2d_operator_call

// @f4 0x140662b40  game/ai/AIProcess.h:1453
namespace ns_CombatFormulas_lambda_c6a13caa_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int CombatFormulas_lambda_c6a13caa_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_CombatFormulas_lambda_c6a13caa_operator_call

// @f4 0x140662bd0  shared/formulas/CombatFormulas.cpp:2504
namespace ns_CombatFormulas_lambda_8b8b7bb9_operator_call {
// The object the counter lives on.  src: reasoned name
struct CountHolder
{
    int* uicount;   // +0x00
    void* arActor;   // +0x08
    void* arFunc;  // +0x10
};

// The candidate that is checked.  src: reasoned name
struct BGSBodyPart
{
    char pad0[0x100];
    void* Data_pActorValue;  // +0x100
};

bool Actor_IsCrippled(void* aField8, void* aCandidate);

// Counts the candidate when it is the current one.  src: reasoned name
bool CombatFormulas_lambda_8b8b7bb9_operator_call(CountHolder* self, BGSBodyPart* arBodyPart)
{
    void* candidate = arBodyPart->Data_pActorValue;
    if (candidate)
    {
        if (candidate == *(void**)self->arFunc)
        {
            if (Actor_IsCrippled(self->arActor, candidate))
                ++*self->uicount;
        }
    }
    return true;
}
}   // namespace ns_CombatFormulas_lambda_8b8b7bb9_operator_call

// @f4 0x140662c30  shared/formulas/CombatFormulas.cpp:2504
namespace ns_CombatFormulas_lambda_057807cb_operator_call {
struct ActorValue
{
    char pad0[0x118];
    int64_t pLEFT_ATTACK_CONDITION; // +0x118
    char pad120[0xD8];
    int64_t pRIGHT_ATTACK_CONDITION; // +0x1F8
    char pad200[0x128];
    int64_t pATTACK_CONDITION_ALT1; // +0x328
    int64_t pATTACK_CONDITION_ALT2; // +0x330
};

class ActorValueInfo;
struct PART_DATA { char pad00[0x80]; ActorValueInfo* pActorValue; char pad88[0x20]; };   // the members used here
struct BGSBodyPart { char pad00[0x80]; PART_DATA Data; };   // the members used here
struct lambda_057807cb { unsigned int* uicount; const Actor* arActor; };   // the members used here

uint64_t BSTSingletonImplicit_ActorValue_QInstance();
uint64_t Actor_IsCrippled(uint64_t, uint64_t);

uint8_t CombatFormulas_lambda_057807cb_operator_call(lambda_057807cb* self,BGSBodyPart* arBodyPart)

{
  char crippled;
  int64_t value3;

  ActorValueInfo* pinfo = arBodyPart->Data.pActorValue;
  if (pinfo != 0) {
    value3 = BSTSingletonImplicit_ActorValue_QInstance();
    if ((((reinterpret_cast<ActorValue*>(value3)->pRIGHT_ATTACK_CONDITION != reinterpret_cast<int64_t>(pinfo)) &&
         (value3 = BSTSingletonImplicit_ActorValue_QInstance(), reinterpret_cast<ActorValue*>(value3)->pLEFT_ATTACK_CONDITION != reinterpret_cast<int64_t>(pinfo))) &&
        (value3 = BSTSingletonImplicit_ActorValue_QInstance(), reinterpret_cast<ActorValue*>(value3)->pATTACK_CONDITION_ALT1 != reinterpret_cast<int64_t>(pinfo))) &&
       (value3 = BSTSingletonImplicit_ActorValue_QInstance(), reinterpret_cast<ActorValue*>(value3)->pATTACK_CONDITION_ALT2 != reinterpret_cast<int64_t>(pinfo))) {
      return static_cast<uint8_t>(1);
    }
    crippled = (char)(Actor_IsCrippled((uint64_t)(self->arActor),(uint64_t)(pinfo)));
    if (crippled != '\0') {
      ++*(int *)self->uicount;
    }
  }
  return static_cast<uint8_t>(1);
}
}   // namespace ns_CombatFormulas_lambda_057807cb_operator_call

// @f4 0x140662cd0  game/ai/AIProcess.h:1441
namespace ns_CombatFormulas_lambda_1f64d414_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int CombatFormulas_lambda_1f64d414_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_CombatFormulas_lambda_1f64d414_operator_call

// @f4 0x140662e80  game/ai/AIProcess.h:1457
namespace ns_AIProcess_ForEachAimModel_lambda_db94416c {
void AIProcess_ForEachEquippedItem_lambda_54d8df1c(void* owner, uint8_t kind, void* argument);   // the general form

// src: the function's name is not known. AIProcess_ForEachEquippedItem_lambda_54d8df1c with kind 0x2B and the address of a pointer to the second argument.
void AIProcess_ForEachAimModel_lambda_db94416c(void* owner, void* arFunctor)
{
    void* copy = arFunctor;
    void* pointer = &copy;
    AIProcess_ForEachEquippedItem_lambda_54d8df1c(owner, 0x2b, &pointer);
}
}   // namespace ns_AIProcess_ForEachAimModel_lambda_db94416c

// @f4 0x140662fa0  game/ai/AIProcess.h:1452
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_54d8df1c(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_94251721(void* process, const void* arFunctor)
{
    const void* slot = arFunctor;
    return AIProcess_ForEachEquippedItem_lambda_54d8df1c(process, 0x2b, &slot);
}

// @f4 0x140662fc0  shared/formcomponents/TESForm.h:1585
namespace ns_BGSTypedFormValuePair_ForEachPairFloat_lambda_c6672402 {
struct Form
{
    uint8_t unk00[0x1a];
    uint8_t cFormType;
    uint8_t unk1b[5];
    void* ptr;
};

struct BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal
{
    Form* First;
    uint32_t Second;
};

struct BSTArray_BSTTuple_TESForm_BGSTypedFormValuePair_SharedVal
{
    BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* pBuffer;
    uint8_t unk08[8];
    uint32_t iSize;
};

struct Context
{
    void* calcLimbDamage;
    float* ftotalLimbDamage;
};

extern "C" float CombatFormulas_lambda_a0c20160_operator_call(void* target, float value, void* data);

void BGSTypedFormValuePair_ForEachPairFloat_lambda_c6672402(Context* arFunc, BSTArray_BSTTuple_TESForm_BGSTypedFormValuePair_SharedVal* apPairs)
{
    if (!apPairs)
        return;

    BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* end = 0;
    BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* begin = 0;
    if (apPairs->iSize != 0)
    {
        begin = apPairs->pBuffer;
        end = begin + apPairs->iSize;
    }

    for (BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* pair = begin; pair != end; ++pair)
    {
        uint32_t valueBits = pair->Second;
        Form* form = pair->First;
        if (form && form->cFormType == 0xc)
        {
            void* ptr = form->ptr;
            float value;
            if (ptr)
                value = CombatFormulas_lambda_a0c20160_operator_call(arFunc->calcLimbDamage, *(float*)&valueBits, ptr);
            else
                value = *(float*)&valueBits;
            *arFunc->ftotalLimbDamage = value + *arFunc->ftotalLimbDamage;
        }
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPairFloat_lambda_c6672402

// @f4 0x140663060  shared/tesforms/character/BGSBodyPartData.h:75
namespace ns_BGSBodyPartData_ForEachPart_lambda_057807cb {
// An entry in the owner's tracked-reference table.  The interesting handle is kept at +0x100.
class ActorValueInfo;
struct BGSBodyPart {
    char beforeHandle[0x100];
    ActorValueInfo* Data_pActorValue; // +0x100
};

// The owner of the tracked-reference table.
struct BGSBodyPartData {
    char beforeRefs[0x58];
    BGSBodyPart* pPartArray[26]; // +0x58
};

// The shared reference registry queried by BSTSingletonImplicit_ActorValue_QInstance.
struct ActorValue {
    char beforeNear[0x118];
    void* pLEFT_ATTACK_CONDITION;      // +0x118
    char beforePrimary[0xd8];
    void* pRIGHT_ATTACK_CONDITION;   // +0x1f8
    char beforeExtra[0x128];
    void* pATTACK_CONDITION_ALT1;     // +0x328
    void* pATTACK_CONDITION_ALT2;    // +0x330
};

// State supplied by the caller: a counter to bump and a probe reference.
struct CountState {
    int* uicount;   // +0x0
    void* arActor;  // +0x8
};

extern ActorValue* BSTSingletonImplicit_ActorValue_QInstance();
extern bool Actor_IsCrippled(void* probe, void* handle);

// BGSBodyPartData_ForEachPart_lambda_057807cb
void BGSBodyPartData_ForEachPart_lambda_057807cb(BGSBodyPartData* owner, CountState* arFunctor)
{
    for (int i = 0; i < 26; ++i) {
        BGSBodyPart* ref = owner->pPartArray[i];
        if (!ref)
            continue;
        void* handle = ref->Data_pActorValue;
        if (!handle)
            continue;
        if (BSTSingletonImplicit_ActorValue_QInstance()->pRIGHT_ATTACK_CONDITION == handle ||
            BSTSingletonImplicit_ActorValue_QInstance()->pLEFT_ATTACK_CONDITION == handle ||
            BSTSingletonImplicit_ActorValue_QInstance()->pATTACK_CONDITION_ALT1 == handle ||
            BSTSingletonImplicit_ActorValue_QInstance()->pATTACK_CONDITION_ALT2 == handle) {
            if (Actor_IsCrippled(arFunctor->arActor, handle))
                ++*arFunctor->uicount;
        }
    }
}
}   // namespace ns_BGSBodyPartData_ForEachPart_lambda_057807cb

// @f4 0x140663110  shared/tesforms/character/BGSBodyPartData.h:75
namespace ns_BGSBodyPartData_ForEachPart_lambda_ccbd8470 {
struct BGSBodyPart
{
    char pad0[0x100];
    __int64 Data_pActorValue; // +0x100
};

void BGSBodyPartData_ForEachPart_lambda_ccbd8470(__int64 obj, __int64 arFunctor)
{
    __int64 ptr;
    __int64 value;
    __int64 actor;
    unsigned char result = 1;
    unsigned int index = 0;
    __int64 cursor = obj + 88;
    again:
    if (result != 0) {
        ptr = *(__int64*)cursor;
        if (ptr != 0) {
            value = reinterpret_cast<BGSBodyPart*>(ptr)->Data_pActorValue;
            if (value != 0) {
                if (value == *(__int64*)(arFunctor + 0x10)) {
                    actor = *(__int64*)(arFunctor + 8);
                    if (!(((ActorValueOwner *)(actor + 88))->GetActorValue(*(const ActorValueInfo *)value) > (float)0)) {
                        *(unsigned char*)*(__int64*)arFunctor = 1;
                    }
                }
            }
            result = *(unsigned char*)*(__int64*)arFunctor == 0;
        }
        ++index;
        cursor += 8;
        if (index < 26) goto again;
    }
}
}   // namespace ns_BGSBodyPartData_ForEachPart_lambda_ccbd8470

// @f4 0x1406631a0  shared/tesforms/character/BGSBodyPartData.h:75
namespace ns_BGSBodyPartData_ForEachPart_lambda_8b8b7bb9 {
// Forward declarations
struct BGSBodyPart; // src: PDB 1.10.155
struct ActorValueInfo; // src: PDB 1.10.155

struct BGSBodyPartData // src: PDB 1.10.155
{
    char pad[0x58];
    BGSBodyPart *pPartArray[26];
};

struct BGSBodyPart // src: reasoned
{
    char pad[0x100];
    const ActorValueInfo *pActorValue;
};

// Lambda captured by value for GetCount (offsets from disassembly) // src: reasoned
struct Lambda_8b8b7bb
{
    unsigned int *uicount;          // +0
    Actor *arActor;                 // +8
    const ActorValueInfo **arFunc; // +0x10 (pointer to pointer, per disassembly)
};

// Actor::IsCrippled // src: PDB 1.10.155
char __fastcall Actor_IsCrippled(Actor *actor, const ActorValueInfo *pActorValue);

// BGSBodyPartData::ForEachPart<<lambda_8b8b7bb...>> // src: PDB 1.10.155
void __fastcall BGSBodyPartData_ForEachPart_lambda_8b8b7bb9(BGSBodyPartData *thisPtr, const Lambda_8b8b7bb *arFunctor)
{
    BGSBodyPart **pPartArray = thisPtr->pPartArray;
    for (__int64 i = 26; i != 0; --i)
    {
        if (*pPartArray != nullptr)
        {
            const ActorValueInfo *pActorValue = (*pPartArray)->pActorValue;
            if (pActorValue != nullptr
                && pActorValue == *arFunctor->arFunc
                && Actor_IsCrippled(arFunctor->arActor, pActorValue))
            {
                ++*arFunctor->uicount;
            }
        }
        ++pPartArray;
    }
}
}   // namespace ns_BGSBodyPartData_ForEachPart_lambda_8b8b7bb9

// @f4 0x140663210  shared/formulas/CombatFormulas.cpp:2498
namespace ns_GetCount_lambda_3309ef2b {
uint64_t Actor_GetBodyPartData(uint64_t);
uint64_t BGSBodyPartData_ForEachPart_lambda_057807cb(uint64_t, uint64_t);

uint32_t GetCount_lambda_3309ef2b(uint64_t arFunc, uint64_t arActor)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        uint64_t value3;
    };
    LocalHelperState1 numCrippled;
    uint32_t uicount = 0;
    const uint64_t callResult1 = Actor_GetBodyPartData(arActor);
    if (callResult1 == 0) {
        return uicount;
    }
    numCrippled.value2 = arActor;
    numCrippled.value1 = reinterpret_cast<uintptr_t>(&uicount);
    numCrippled.value3 = arFunc;
    BGSBodyPartData_ForEachPart_lambda_057807cb(callResult1, reinterpret_cast<uintptr_t>(&numCrippled));
    return uicount;
}
}   // namespace ns_GetCount_lambda_3309ef2b

// @f4 0x140663270  shared/formulas/CombatFormulas.cpp:2498
namespace ns_GetCount_lambda_5e3d6897 {
uint64_t Actor_GetBodyPartData(uint64_t);
uint64_t Actor_IsCrippled(uint64_t, uint64_t);

int GetCount_lambda_5e3d6897(int64_t *arFunc,uint64_t arActor)
{
  uint64_t value2;
  int64_t *value3;
  int64_t i;

  int result = 0;
  int64_t value1 = Actor_GetBodyPartData(arActor);
  if (value1 != 0) {
    i = 0x1a;
    value3 = (int64_t *)(value1 + 0x58);
    do {
      if ((((*value3 != 0) && (value1 = *(int64_t *)(*value3 + 0x100), value1 != 0)) &&
          (value1 == *arFunc)) && (value2 = Actor_IsCrippled(arActor, (uint64_t)(value1)), (char)value2 != 0)) {
        ++result;
      }
      ++value3;
      --i;
    } while (i != 0);
  }
  return result;
}
}   // namespace ns_GetCount_lambda_5e3d6897

// @f4 0x140663400  shared/tesforms/objects/TESObjectWEAP.h:545
namespace ns_TESObjectWEAP_GetFireTime {
// The default value.  src: reasoned name
extern "C" float TESObjectWEAP_fDefaultFireSeconds;

// The value holder.  src: reasoned name
struct RangedData
{
    char pad000[8];
    float fFireSeconds;   // 0x08
};

// The optional source.  src: reasoned name
struct InstanceData
{
    char pad000[0x98];
    RangedData* pRangedData;   // 0x98
    char pad0a0[0x28];
    float fSpeed;     // 0xc8
};

// The owner.  src: reasoned name
struct TESObjectWEAP
{
    char pad000[0x230];
    RangedData* WeaponData_pRangedData;   // 0x230
    char pad238[0x28];
    float WeaponData_fSpeed;     // 0x260
    float GetFireTime(InstanceData* apData);
};

// Picks the value and divides it by the matching scale.
// src: PDB 1.10.155 (name)
float TESObjectWEAP::GetFireTime(InstanceData* apData)
{
    float v = TESObjectWEAP_fDefaultFireSeconds;

    if (apData != NULL && apData->pRangedData != NULL)
        v = apData->pRangedData->fFireSeconds;
    else if (WeaponData_pRangedData != NULL)
        v = WeaponData_pRangedData->fFireSeconds;

    float d = (apData != NULL) ? apData->fSpeed : WeaponData_fSpeed;
    return v / d;
}
}   // namespace ns_TESObjectWEAP_GetFireTime

// @f4 0x140663450  shared/tesforms/objects/TESObjectWEAP.h:515
namespace ns_TESObjectWEAP_GetFullPowerSeconds {
struct TESObjectWEAP {
    uint8_t unk00[0x290];
    float WeaponData_fFullPowerSeconds;
};

struct InstanceData {
    uint8_t unk00[0xf8];
    float fFullPowerSeconds;
};

extern "C" float TESObjectWEAP_GetFullPowerSeconds(const TESObjectWEAP* self, InstanceData* apData)
{
    if (apData != nullptr) {
        return apData->fFullPowerSeconds;
    }
    return self->WeaponData_fFullPowerSeconds;
}
}   // namespace ns_TESObjectWEAP_GetFullPowerSeconds

// @f4 0x140663470  shared/tesforms/character/BGSBodyPart.h:159
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0x116.
uint8_t BGSBodyPart_GetHealthPercent(BGSBodyPart* object)
{
    return object->Data.cHealthPercent;
}

// @f4 0x140663480  shared/tesforms/objects/TESObjectWEAP.h:731
struct TargetStruct
{
    uint64_t unk00[0x2b0 / 8];
    uint32_t WeaponData_eHitBehavior;
};

struct SourceStruct
{
    uint64_t unk00[0x118 / 8];
    uint32_t eHitBehavior;
};

extern "C" int32_t TESObjectWEAP_GetHitBehavior(TargetStruct* self, SourceStruct* apData)
{
    if (apData != nullptr)
    {
        return (int32_t)apData->eHitBehavior;
    }

    return (int32_t)self->WeaponData_eHitBehavior;
}

// @f4 0x1406634a0  shared/tesforms/objects/TESObjectWEAP.h:691
namespace ns_TESObjectWEAP_GetMaxRange {
// src: reasoned name. Returns the effective value held by the optional source
// record, falling back to this object's own value when no source is supplied.
struct TESObjectWEAP_InstanceData {
    char pad[0xd4];
    float fMaxRange;
};

struct TESObjectWEAP {
    char pad[0x26c];
    float WeaponData_fMaxRange;

    float GetEffectiveValue(const TESObjectWEAP_InstanceData* source) const;
};

float TESObjectWEAP::GetEffectiveValue(const TESObjectWEAP_InstanceData* apData) const {
    return apData ? apData->fMaxRange : this->WeaponData_fMaxRange;
}
}   // namespace ns_TESObjectWEAP_GetMaxRange

// @f4 0x1406634c0  shared/tesforms/objects/TESObjectWEAP.h:686
namespace ns_TESObjectWEAP_GetMinRange {
struct TESObjectWEAP {
    uint8_t unk00[0x268];
    float WeaponData_fMinRange;
};

struct InstanceData {
    uint8_t unk00[0xd0];
    float fMinRange;
};

extern "C" float TESObjectWEAP_GetMinRange(const TESObjectWEAP* self, InstanceData* apData)
{
    if (apData != nullptr) {
        return apData->fMinRange;
    }
    return self->WeaponData_fMinRange;
}
}   // namespace ns_TESObjectWEAP_GetMinRange

// @f4 0x1406634e0  shared/tesforms/objects/BGSObjectInstance.h:71
class BGSObjectInstanceT_TESObjectWEAP_GetObjectInstanceData_Source
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();    virtual void* GetValue(); // 0x2b8
};

// Reasoned: the cached value (0x08), else the source's value, else none.
struct BGSObjectInstanceT_TESObjectWEAP_GetObjectInstanceData_Object
{
    void* BGSObjectInstanceT_TESObjectWEAP_GetObjectInstanceData() const;

    BGSObjectInstanceT_TESObjectWEAP_GetObjectInstanceData_Source* pObject; // 0x00
    void*                 spInstanceData; // 0x08
};

void* BGSObjectInstanceT_TESObjectWEAP_GetObjectInstanceData_Object::BGSObjectInstanceT_TESObjectWEAP_GetObjectInstanceData() const
{
    if (spInstanceData)
        return spInstanceData;
    if (pObject)
        return pObject->GetValue();
    return NULL;
}

// @f4 0x140663500  shared/tesforms/character/BGSBodyPart.h:160
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0x117.
uint8_t BGSBodyPart_GetToHitChance(BGSBodyPart* object)
{
    return object->Data.cToHitChance;
}

// @f4 0x140663510  game/ai/ActorState.h:121
bool ActorState_IsCrouching(uint64_t self)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0xc);
    return (((value1 >> 11) & 7) - 1) <= 3;
}

// @f4 0x140663530  shared/tesforms/objects/TESObjectWEAP.h:848
struct UnknownData
{
    uint8_t unknown000[0xf8];
    float unknown0f8;
    uint8_t unknown0fc[0x194];
    float unknown290;
    uint8_t unknown294[0x3b];
    uint8_t unknown2cf;
};

bool TESObjectWEAP_IsVariablePowerWeapon(UnknownData* object, UnknownData* apData)
{
    return object->unknown2cf == 7 ||
           (apData != nullptr ? apData->unknown0f8 : object->unknown290) > 0.0f;
}

// @f4 0x140663560  gamebryo/corelibs/nimain/win32/NiMath.inl:142
// Returns the larger of the two values.
int NiMax(int iA, int iB) {
    return iA > iB ? iA : iB;
}

// @f4 0x140663570  shared/ai/ActorValue.h:195
namespace ns_ActorValue_QAIM_STABILITY {
// The engine's process-wide singleton. Only the fields this unit touches are named.
struct ActorValue {
    void* pABSORB_CHANCE;
    void* pACTION_POINTS;
    void* pAGGRESSION;
    void* pAGILITY;
    void* pAIM_STABILITY;
};

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();

// Returns the pointer stored at offset 0x20 of the process-wide singleton.
void* ActorValue_QAIM_STABILITY()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->pAIM_STABILITY;
}
}   // namespace ns_ActorValue_QAIM_STABILITY

// @f4 0x140663590  shared/ai/ActorValue.h:293
namespace ns_ActorValue_QATTACK_CONDITION_ALT1 {
// ActorValue_QATTACK_CONDITION_ALT1: the pointer at +0x328 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: PDB 1.10.155 (name); layout src: reasoned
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
    uint64_t pSTRENGTH;  // 248
    uint64_t pSUSPICIOUS;  // 250
    uint64_t pTELEKINESIS;  // 258
    uint64_t pUNARMED_DAMAGE;  // 260
    uint64_t pVANS_PERK;  // 268
    uint64_t pWARD_POWER;  // 270
    uint64_t pWAITING_FOR_PLAYER;  // 278
    uint64_t pWATER_BREATHING;  // 280
    uint64_t pWATER_WALKING;  // 288
    uint64_t pWEAPON_SPEED_MULT;  // 290
    uint64_t pWEAP_RELOAD_SPEED_MULT;  // 298
    uint64_t pRESTORE_HEALTH_RATE;  // 2A0
    uint64_t pRESTORE_AP_RATE;  // 2A8
    uint64_t pAP_RATE_MULT;  // 2B0
    uint64_t pRESTORE_RADS_RATE;  // 2B8
    uint64_t pRADS_RATE_MULT;  // 2C0
    uint64_t pRESTORE_FATIGUE_RATE;  // 2C8
    uint64_t pFATIGUE_RATE_MULT;  // 2D0
    uint64_t pCONDITION_RATE_MULT;  // 2D8
    uint64_t pFIRE_RESISTANCE;  // 2E0
    uint64_t pELECTRICAL_RESISTANCE;  // 2E8
    uint64_t pFROST_RESISTANCE;  // 2F0
    uint64_t pMAGIC_RESISTANCE;  // 2F8
    uint64_t pRAD_INGESTION_RESISTANCE;  // 300
    uint64_t pRAD_EXPOSURE_RESISTANCE;  // 308
    uint64_t pENERGY;  // 310
    uint64_t pENERGY_RESISTANCE;  // 318
    uint64_t pPARALYSIS;  // 320
    void*    pATTACK_CONDITION_ALT1;  // 328
};

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QATTACK_CONDITION_ALT1()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->pATTACK_CONDITION_ALT1;
}
}   // namespace ns_ActorValue_QATTACK_CONDITION_ALT1

// @f4 0x1406635b0  shared/ai/ActorValue.h:294
namespace ns_ActorValue_QATTACK_CONDITION_ALT2 {
// ActorValue_QATTACK_CONDITION_ALT2: the pointer at +0x330 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: PDB 1.10.155 (name); layout src: reasoned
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
    uint64_t pSTRENGTH;  // 248
    uint64_t pSUSPICIOUS;  // 250
    uint64_t pTELEKINESIS;  // 258
    uint64_t pUNARMED_DAMAGE;  // 260
    uint64_t pVANS_PERK;  // 268
    uint64_t pWARD_POWER;  // 270
    uint64_t pWAITING_FOR_PLAYER;  // 278
    uint64_t pWATER_BREATHING;  // 280
    uint64_t pWATER_WALKING;  // 288
    uint64_t pWEAPON_SPEED_MULT;  // 290
    uint64_t pWEAP_RELOAD_SPEED_MULT;  // 298
    uint64_t pRESTORE_HEALTH_RATE;  // 2A0
    uint64_t pRESTORE_AP_RATE;  // 2A8
    uint64_t pAP_RATE_MULT;  // 2B0
    uint64_t pRESTORE_RADS_RATE;  // 2B8
    uint64_t pRADS_RATE_MULT;  // 2C0
    uint64_t pRESTORE_FATIGUE_RATE;  // 2C8
    uint64_t pFATIGUE_RATE_MULT;  // 2D0
    uint64_t pCONDITION_RATE_MULT;  // 2D8
    uint64_t pFIRE_RESISTANCE;  // 2E0
    uint64_t pELECTRICAL_RESISTANCE;  // 2E8
    uint64_t pFROST_RESISTANCE;  // 2F0
    uint64_t pMAGIC_RESISTANCE;  // 2F8
    uint64_t pRAD_INGESTION_RESISTANCE;  // 300
    uint64_t pRAD_EXPOSURE_RESISTANCE;  // 308
    uint64_t pENERGY;  // 310
    uint64_t pENERGY_RESISTANCE;  // 318
    uint64_t pPARALYSIS;  // 320
    uint64_t pATTACK_CONDITION_ALT1;  // 328
    void*    pATTACK_CONDITION_ALT2;  // 330
};

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QATTACK_CONDITION_ALT2()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->pATTACK_CONDITION_ALT2;
}
}   // namespace ns_ActorValue_QATTACK_CONDITION_ALT2

// @f4 0x1406635d0  shared/ai/ActorValue.h:200
namespace ns_ActorValue_QATTACK_DAMAGE_MULT {
struct Ret {
    char m_pad_0x0[0x48];
    void* m_value;
};

extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
void* ActorValue_QATTACK_DAMAGE_MULT() { return *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x48); }
}   // namespace ns_ActorValue_QATTACK_DAMAGE_MULT

// @f4 0x140663610  shared/ai/ActorValue.h:202
namespace ns_ActorValue_QBLOCK {
struct Ret {
    char m_pad_0x0[0x58];
    void* m_value;
};

extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
void* ActorValue_QBLOCK() { return *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x58); }
}   // namespace ns_ActorValue_QBLOCK

// @f4 0x140663630  shared/ai/ActorValue.h:211
namespace ns_ActorValue_QCRITICAL_CHANCE {
// ActorValue_QCRITICAL_CHANCE: the pointer at +0xA0 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: PDB 1.10.155 (name); layout src: reasoned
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
    void*    pCRITICAL_CHANCE;  // A0
};

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QCRITICAL_CHANCE()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->pCRITICAL_CHANCE;
}
}   // namespace ns_ActorValue_QCRITICAL_CHANCE

// @f4 0x140663690  shared/ai/ActorValue.h:285
namespace ns_ActorValue_QELECTRICAL_RESISTANCE {
struct ActorValue;

struct ActorValueCatalog {
    enum { ValueIndex = 0x5d };
    ActorValue* entries[ValueIndex + 1];
};

ActorValueCatalog* BSTSingletonImplicit_ActorValue_QInstance();

ActorValue* ActorValue_QELECTRICAL_RESISTANCE()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->entries[ActorValueCatalog::ValueIndex];
}
}   // namespace ns_ActorValue_QELECTRICAL_RESISTANCE

// @f4 0x1406636b0  shared/ai/ActorValue.h:291
namespace ns_ActorValue_QENERGY_RESISTANCE {
// ActorValue_QENERGY_RESISTANCE: the pointer at +0x318 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: PDB 1.10.155 (name); layout src: reasoned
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
    uint64_t pSTRENGTH;  // 248
    uint64_t pSUSPICIOUS;  // 250
    uint64_t pTELEKINESIS;  // 258
    uint64_t pUNARMED_DAMAGE;  // 260
    uint64_t pVANS_PERK;  // 268
    uint64_t pWARD_POWER;  // 270
    uint64_t pWAITING_FOR_PLAYER;  // 278
    uint64_t pWATER_BREATHING;  // 280
    uint64_t pWATER_WALKING;  // 288
    uint64_t pWEAPON_SPEED_MULT;  // 290
    uint64_t pWEAP_RELOAD_SPEED_MULT;  // 298
    uint64_t pRESTORE_HEALTH_RATE;  // 2A0
    uint64_t pRESTORE_AP_RATE;  // 2A8
    uint64_t pAP_RATE_MULT;  // 2B0
    uint64_t pRESTORE_RADS_RATE;  // 2B8
    uint64_t pRADS_RATE_MULT;  // 2C0
    uint64_t pRESTORE_FATIGUE_RATE;  // 2C8
    uint64_t pFATIGUE_RATE_MULT;  // 2D0
    uint64_t pCONDITION_RATE_MULT;  // 2D8
    uint64_t pFIRE_RESISTANCE;  // 2E0
    uint64_t pELECTRICAL_RESISTANCE;  // 2E8
    uint64_t pFROST_RESISTANCE;  // 2F0
    uint64_t pMAGIC_RESISTANCE;  // 2F8
    uint64_t pRAD_INGESTION_RESISTANCE;  // 300
    uint64_t pRAD_EXPOSURE_RESISTANCE;  // 308
    uint64_t pENERGY;  // 310
    void*    pENERGY_RESISTANCE;  // 318
};

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QENERGY_RESISTANCE()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->pENERGY_RESISTANCE;
}
}   // namespace ns_ActorValue_QENERGY_RESISTANCE

// @f4 0x1406636e0  shared/ai/ActorValue.h:284
namespace ns_ActorValue_QFIRE_RESISTANCE {
// ActorValue_QFIRE_RESISTANCE: the pointer at +0x2E0 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: PDB 1.10.155 (name); layout src: reasoned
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
    uint64_t pSTRENGTH;  // 248
    uint64_t pSUSPICIOUS;  // 250
    uint64_t pTELEKINESIS;  // 258
    uint64_t pUNARMED_DAMAGE;  // 260
    uint64_t pVANS_PERK;  // 268
    uint64_t pWARD_POWER;  // 270
    uint64_t pWAITING_FOR_PLAYER;  // 278
    uint64_t pWATER_BREATHING;  // 280
    uint64_t pWATER_WALKING;  // 288
    uint64_t pWEAPON_SPEED_MULT;  // 290
    uint64_t pWEAP_RELOAD_SPEED_MULT;  // 298
    uint64_t pRESTORE_HEALTH_RATE;  // 2A0
    uint64_t pRESTORE_AP_RATE;  // 2A8
    uint64_t pAP_RATE_MULT;  // 2B0
    uint64_t pRESTORE_RADS_RATE;  // 2B8
    uint64_t pRADS_RATE_MULT;  // 2C0
    uint64_t pRESTORE_FATIGUE_RATE;  // 2C8
    uint64_t pFATIGUE_RATE_MULT;  // 2D0
    uint64_t pCONDITION_RATE_MULT;  // 2D8
    void*    pFIRE_RESISTANCE;  // 2E0
};

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QFIRE_RESISTANCE()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->pFIRE_RESISTANCE;
}
}   // namespace ns_ActorValue_QFIRE_RESISTANCE

// @f4 0x140663700  shared/ai/ActorValue.h:286
namespace ns_ActorValue_QFROST_RESISTANCE {
// ActorValue_QFROST_RESISTANCE: the pointer at +0x2F0 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: PDB 1.10.155 (name); layout src: reasoned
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
    uint64_t pSTRENGTH;  // 248
    uint64_t pSUSPICIOUS;  // 250
    uint64_t pTELEKINESIS;  // 258
    uint64_t pUNARMED_DAMAGE;  // 260
    uint64_t pVANS_PERK;  // 268
    uint64_t pWARD_POWER;  // 270
    uint64_t pWAITING_FOR_PLAYER;  // 278
    uint64_t pWATER_BREATHING;  // 280
    uint64_t pWATER_WALKING;  // 288
    uint64_t pWEAPON_SPEED_MULT;  // 290
    uint64_t pWEAP_RELOAD_SPEED_MULT;  // 298
    uint64_t pRESTORE_HEALTH_RATE;  // 2A0
    uint64_t pRESTORE_AP_RATE;  // 2A8
    uint64_t pAP_RATE_MULT;  // 2B0
    uint64_t pRESTORE_RADS_RATE;  // 2B8
    uint64_t pRADS_RATE_MULT;  // 2C0
    uint64_t pRESTORE_FATIGUE_RATE;  // 2C8
    uint64_t pFATIGUE_RATE_MULT;  // 2D0
    uint64_t pCONDITION_RATE_MULT;  // 2D8
    uint64_t pFIRE_RESISTANCE;  // 2E0
    uint64_t pELECTRICAL_RESISTANCE;  // 2E8
    void*    pFROST_RESISTANCE;  // 2F0
};

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QFROST_RESISTANCE()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->pFROST_RESISTANCE;
}
}   // namespace ns_ActorValue_QFROST_RESISTANCE

// @f4 0x140663720  shared/ai/ActorValue.h:226
namespace ns_ActorValue_QLEFT_ATTACK_CONDITION {
// ActorValue_QLEFT_ATTACK_CONDITION: the pointer at +0x118 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: PDB 1.10.155 (name); layout src: reasoned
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
    void*    pLEFT_ATTACK_CONDITION;  // 118
};

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QLEFT_ATTACK_CONDITION()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->pLEFT_ATTACK_CONDITION;
}
}   // namespace ns_ActorValue_QLEFT_ATTACK_CONDITION

// @f4 0x140663740  shared/ai/ActorValue.h:229
namespace ns_ActorValue_QLEFT_WEAPON_SPEED_MULT {
// ActorValue_QLEFT_WEAPON_SPEED_MULT: the pointer at +0x130 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: PDB 1.10.155 (name); layout src: reasoned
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
    void*    pLEFT_WEAPON_SPEED_MULT;  // 130
};

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QLEFT_WEAPON_SPEED_MULT()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->pLEFT_WEAPON_SPEED_MULT;
}
}   // namespace ns_ActorValue_QLEFT_WEAPON_SPEED_MULT

// @f4 0x140663770  shared/ai/ActorValue.h:233
namespace ns_ActorValue_QMELEE_DAMAGE {
struct UnkStruct {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t pMELEE_DAMAGE;
};

extern "C" UnkStruct* BSTSingletonImplicit_ActorValue_QInstance();

extern "C" uint64_t ActorValue_QMELEE_DAMAGE()
{
    UnkStruct* ptr = BSTSingletonImplicit_ActorValue_QInstance();
    return ptr->pMELEE_DAMAGE;
}
}   // namespace ns_ActorValue_QMELEE_DAMAGE

// @f4 0x1406637b0  shared/ai/ActorValue.h:237
namespace ns_ActorValue_QPERCEPTION {
// ActorValue_QPERCEPTION: the pointer at +0x170 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: PDB 1.10.155 (name); layout src: reasoned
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
    void*    pPERCEPTION;  // 170
};

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QPERCEPTION()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->pPERCEPTION;
}
}   // namespace ns_ActorValue_QPERCEPTION

// @f4 0x1406637d0  shared/ai/ActorValue.h:240
namespace ns_ActorValue_QPOISON_RESISTANCE {
// ActorValue_QPOISON_RESISTANCE: the pointer at +0x188 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: PDB 1.10.155 (name); layout src: reasoned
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
    void*    pPOISON_RESISTANCE;  // 188
};

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QPOISON_RESISTANCE()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->pPOISON_RESISTANCE;
}
}   // namespace ns_ActorValue_QPOISON_RESISTANCE

// @f4 0x140663800  shared/ai/ActorValue.h:289
namespace ns_ActorValue_QRAD_EXPOSURE_RESISTANCE {
// ActorValue_QRAD_EXPOSURE_RESISTANCE: the pointer at +0x308 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: PDB 1.10.155 (name); layout src: reasoned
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
    uint64_t pSTRENGTH;  // 248
    uint64_t pSUSPICIOUS;  // 250
    uint64_t pTELEKINESIS;  // 258
    uint64_t pUNARMED_DAMAGE;  // 260
    uint64_t pVANS_PERK;  // 268
    uint64_t pWARD_POWER;  // 270
    uint64_t pWAITING_FOR_PLAYER;  // 278
    uint64_t pWATER_BREATHING;  // 280
    uint64_t pWATER_WALKING;  // 288
    uint64_t pWEAPON_SPEED_MULT;  // 290
    uint64_t pWEAP_RELOAD_SPEED_MULT;  // 298
    uint64_t pRESTORE_HEALTH_RATE;  // 2A0
    uint64_t pRESTORE_AP_RATE;  // 2A8
    uint64_t pAP_RATE_MULT;  // 2B0
    uint64_t pRESTORE_RADS_RATE;  // 2B8
    uint64_t pRADS_RATE_MULT;  // 2C0
    uint64_t pRESTORE_FATIGUE_RATE;  // 2C8
    uint64_t pFATIGUE_RATE_MULT;  // 2D0
    uint64_t pCONDITION_RATE_MULT;  // 2D8
    uint64_t pFIRE_RESISTANCE;  // 2E0
    uint64_t pELECTRICAL_RESISTANCE;  // 2E8
    uint64_t pFROST_RESISTANCE;  // 2F0
    uint64_t pMAGIC_RESISTANCE;  // 2F8
    uint64_t pRAD_INGESTION_RESISTANCE;  // 300
    void*    pRAD_EXPOSURE_RESISTANCE;  // 308
};

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QRAD_EXPOSURE_RESISTANCE()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->pRAD_EXPOSURE_RESISTANCE;
}
}   // namespace ns_ActorValue_QRAD_EXPOSURE_RESISTANCE

// @f4 0x140663820  shared/ai/ActorValue.h:288
namespace ns_ActorValue_QRAD_INGESTION_RESISTANCE {
struct UnkStruct {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
    uint64_t unk_field_59;
    uint64_t unk_field_60;
    uint64_t unk_field_61;
    uint64_t unk_field_62;
    uint64_t unk_field_63;
    uint64_t unk_field_64;
    uint64_t unk_field_65;
    uint64_t unk_field_66;
    uint64_t unk_field_67;
    uint64_t unk_field_68;
    uint64_t unk_field_69;
    uint64_t unk_field_70;
    uint64_t unk_field_71;
    uint64_t unk_field_72;
    uint64_t unk_field_73;
    uint64_t unk_field_74;
    uint64_t unk_field_75;
    uint64_t unk_field_76;
    uint64_t unk_field_77;
    uint64_t unk_field_78;
    uint64_t unk_field_79;
    uint64_t unk_field_80;
    uint64_t unk_field_81;
    uint64_t unk_field_82;
    uint64_t unk_field_83;
    uint64_t unk_field_84;
    uint64_t unk_field_85;
    uint64_t unk_field_86;
    uint64_t unk_field_87;
    uint64_t unk_field_88;
    uint64_t unk_field_89;
    uint64_t unk_field_90;
    uint64_t unk_field_91;
    uint64_t unk_field_92;
    uint64_t unk_field_93;
    uint64_t unk_field_94;
    uint64_t unk_field_95;
    uint64_t unk_field_96;
    uint64_t pRAD_INGESTION_RESISTANCE;
};

extern "C" UnkStruct* BSTSingletonImplicit_ActorValue_QInstance();

extern "C" uint64_t ActorValue_QRAD_INGESTION_RESISTANCE()
{
    UnkStruct* ptr = BSTSingletonImplicit_ActorValue_QInstance();
    return ptr->pRAD_INGESTION_RESISTANCE;
}
}   // namespace ns_ActorValue_QRAD_INGESTION_RESISTANCE

// @f4 0x140663840  shared/ai/ActorValue.h:255
namespace ns_ActorValue_QRIGHT_ATTACK_CONDITION {
// ActorValue_QRIGHT_ATTACK_CONDITION: the pointer at +0x1F8 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: PDB 1.10.155 (name); layout src: reasoned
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
    void*    pRIGHT_ATTACK_CONDITION;  // 1F8
};

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QRIGHT_ATTACK_CONDITION()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->pRIGHT_ATTACK_CONDITION;
}
}   // namespace ns_ActorValue_QRIGHT_ATTACK_CONDITION

// @f4 0x1406638b0  game/ai/combat/CombatState.h:100
struct CombatState
{
    unsigned char unknown[0x21];
    unsigned char bTargetLost;
    unsigned char QTargetLost() const;
};

unsigned char CombatState::QTargetLost() const
{
    return bTargetLost;
}

// @f4 0x1406638d0  shared/ai/ActorValue.h:268
namespace ns_ActorValue_QUNARMED_DAMAGE {
struct ActorValue
{
    char pad0[0x260];
    void* pUNARMED_DAMAGE; // +0x260
};

void *BSTSingletonImplicit_ActorValue_QInstance();

void *ActorValue_QUNARMED_DAMAGE() {
  char *result = static_cast<char *>(BSTSingletonImplicit_ActorValue_QInstance());
  return reinterpret_cast<ActorValue*>(result)->pUNARMED_DAMAGE;
}
}   // namespace ns_ActorValue_QUNARMED_DAMAGE

// @f4 0x142a14910  shared/formulas/CombatFormulas.cpp:989
namespace ns_init_ActionAttackMissed {
extern unsigned char ActionAttackMissed[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActionAttackMissed();

void init_ActionAttackMissed()
{
    BGSDefaultObject_ctor(ActionAttackMissed, "ActionAttackMissed_DO", 6, "Action sent when the actor performs an attack, but misses");
    atexit_atonexit(atexit_ActionAttackMissed);
}
}   // namespace ns_init_ActionAttackMissed

// @f4 0x142a14950  shared/formulas/CombatFormulas.cpp:986
namespace ns_init_ActionLegsCritical {
struct DefaultObjectDefinition;
extern DefaultObjectDefinition ActionLegsCritical;

void BGSDefaultObject_ctor(DefaultObjectDefinition* definition, const char* key, uint8_t formType,
                   const char* description);
void atexit_ActionLegsCritical();
int atexit_atonexit(void (*cleanup)());

void init_ActionLegsCritical()
{
    BGSDefaultObject_ctor(&ActionLegsCritical, "ActionLegsCritical_DO", 6,
                   "Action performed when an actor's legs hit critical condition");
    atexit_atonexit(atexit_ActionLegsCritical);
}
}   // namespace ns_init_ActionLegsCritical

// @f4 0x142a14990  shared/formulas/CombatFormulas.cpp:987
namespace ns_init_ActionLegsHeal {
extern unsigned char ActionLegsHeal[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActionLegsHeal();

void init_ActionLegsHeal()
{
    BGSDefaultObject_ctor(ActionLegsHeal, "ActionLegsHeal_DO", 6, "Action performed when an actor's legs recover from critical condition");
    atexit_atonexit(atexit_ActionLegsHeal);
}
}   // namespace ns_init_ActionLegsHeal

// @f4 0x142a149d0  shared/formulas/CombatFormulas.cpp:994
namespace ns_init_ActorAllowSubsegmentDamage_DO {
extern unsigned char ActorAllowSubsegmentDamage_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActorAllowSubsegmentDamage_DO();

void init_ActorAllowSubsegmentDamage_DO()
{
    BGSDefaultObject_ctor(ActorAllowSubsegmentDamage_DO, "ActorAllowSubsegmentDamage_DO", 4, "Actors with this keyword will take subsegment damage even if they are the player's teammate.");
    atexit_atonexit(atexit_ActorAllowSubsegmentDamage_DO);
}
}   // namespace ns_init_ActorAllowSubsegmentDamage_DO

// @f4 0x142a14a10  shared/formulas/CombatFormulas.cpp:993
namespace ns_init_ActorPreventSubsegmentDamage_DO {
extern unsigned char ActorPreventSubsegmentDamage_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActorPreventSubsegmentDamage_DO();

void init_ActorPreventSubsegmentDamage_DO()
{
    BGSDefaultObject_ctor(ActorPreventSubsegmentDamage_DO, "ActorPreventSubsegmentDamage_DO", 4, "Actors with this keyword will not take subsegment damage.");
    atexit_atonexit(atexit_ActorPreventSubsegmentDamage_DO);
}
}   // namespace ns_init_ActorPreventSubsegmentDamage_DO

// @f4 0x142a14a50  shared/formulas/CombatFormulas.cpp:981
namespace ns_init_AttackInjuredAlt1 {
struct StringSetting;
extern StringSetting AttackInjuredAlt1;

void BGSDefaultObject_ctor(StringSetting* setting, const char* key, uint8_t type, const char* defaultValue);
void atexit_AttackInjuredAlt1();
int atexit_atonexit(void (*cleanup)());

void init_AttackInjuredAlt1()
{
    BGSDefaultObject_ctor(&AttackInjuredAlt1, "AttackInjuredAlt1", 4, "Keyword applied to indicate actor's Alt1 attack condition has been injured");
    atexit_atonexit(atexit_AttackInjuredAlt1);
}
}   // namespace ns_init_AttackInjuredAlt1

// @f4 0x142a14a90  shared/formulas/CombatFormulas.cpp:982
namespace ns_init_AttackInjuredAlt2 {
extern unsigned char AttackInjuredAlt2[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_AttackInjuredAlt2();

void init_AttackInjuredAlt2()
{
    BGSDefaultObject_ctor(AttackInjuredAlt2, "AttackInjuredAlt2", 4, "Keyword applied to indicate actor's Alt2 attack condition has been injured");
    atexit_atonexit(atexit_AttackInjuredAlt2);
}
}   // namespace ns_init_AttackInjuredAlt2

// @f4 0x142a14ad0  shared/formulas/CombatFormulas.cpp:980
namespace ns_init_AttackInjuredLeft {
extern unsigned char AttackInjuredLeft[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_AttackInjuredLeft();

void init_AttackInjuredLeft()
{
    BGSDefaultObject_ctor(AttackInjuredLeft, "AttackInjuredLeft", 4, "Keyword applied to indicate actor's left attack condition has been injured");
    atexit_atonexit(atexit_AttackInjuredLeft);
}
}   // namespace ns_init_AttackInjuredLeft

// @f4 0x142a14b10  shared/formulas/CombatFormulas.cpp:979
extern unsigned char AttackInjuredRight[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_AttackInjuredRight();

void init_AttackInjuredRight()
{
    BGSDefaultObject_ctor(AttackInjuredRight, "AttackInjuredRight", 4, "Keyword applied to indicate actor's right attack condition has been injured");
    atexit_atonexit(atexit_AttackInjuredRight);
}

// @f4 0x142a14b50  shared/formulas/CombatFormulas.cpp:1011
namespace ns_init_CombatGunButtImageSpaceModifier_DO {
extern unsigned char CombatGunButtImageSpaceModifier_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatGunButtImageSpaceModifier_DO();

void init_CombatGunButtImageSpaceModifier_DO()
{
    BGSDefaultObject_ctor(CombatGunButtImageSpaceModifier_DO, "CombatGunButtImageSpaceModifier_DO", 0x5d, "Imagespace modifier applied when a gun butt attack is used.");
    atexit_atonexit(atexit_CombatGunButtImageSpaceModifier_DO);
}
}   // namespace ns_init_CombatGunButtImageSpaceModifier_DO

// @f4 0x142a14b90  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatFormulas {
extern float DEG_1_CombatFormulas;
extern float DEG_15_CombatFormulas;

void init_DEG_15_CombatFormulas()
{
	DEG_15_CombatFormulas = 15.0f * DEG_1_CombatFormulas;
}
}   // namespace ns_init_DEG_15_CombatFormulas

// @f4 0x142a14bb0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatFormulas {
extern float DEG_TO_RAD_CombatFormulas;
extern float DEG_1_CombatFormulas;

void init_DEG_1_CombatFormulas()
{
    DEG_1_CombatFormulas = DEG_TO_RAD_CombatFormulas;
}
}   // namespace ns_init_DEG_1_CombatFormulas

// @f4 0x142a14bd0  shared/formulas/CombatFormulas.cpp:991
namespace ns_init_DeathclawAOEAttackExplosion {
extern unsigned char DeathclawAOEAttackExplosion[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_DeathclawAOEAttackExplosion();

void init_DeathclawAOEAttackExplosion()
{
    BGSDefaultObject_ctor(DeathclawAOEAttackExplosion, "DeathclawAOEAttackExplosion_DO", 0x5a, "Explosion effect used by the deathclaw's area-of-effect attack");
    atexit_atonexit(atexit_DeathclawAOEAttackExplosion);
}
}   // namespace ns_init_DeathclawAOEAttackExplosion

// @f4 0x142a14c10  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatFormulas[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatFormulas()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatFormulas, 0);
}

// @f4 0x142a14c20  shared/formulas/CombatFormulas.cpp:233
namespace ns_init_FailSafeCameraPath_DO {
extern unsigned char FailSafeCameraPath_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_FailSafeCameraPath_DO();

void init_FailSafeCameraPath_DO()
{
    BGSDefaultObject_ctor(FailSafeCameraPath_DO, "FailSafeCameraPath_DO", 0x64, "Dialogue CameraPath to use if all else fails");
    atexit_atonexit(atexit_FailSafeCameraPath_DO);
}
}   // namespace ns_init_FailSafeCameraPath_DO

// @f4 0x142a14c60  shared/formulas/CombatFormulas.cpp:1001
namespace ns_init_FatManExplosionsFormList_DO {
extern unsigned char FatManExplosionsFormList_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_FatManExplosionsFormList_DO();

void init_FatManExplosionsFormList_DO()
{
    BGSDefaultObject_ctor(FatManExplosionsFormList_DO, "FatManExplosionsFormList_DO", 0x5e, "The list of explosions which can spawn from a fatman shell.");
    atexit_atonexit(atexit_FatManExplosionsFormList_DO);
}
}   // namespace ns_init_FatManExplosionsFormList_DO

// @f4 0x142a14ca0  shared/formulas/CombatFormulas.cpp:999
namespace ns_init_IgnoreExplosionKnockdownAV_DO {
extern unsigned char IgnoreExplosionKnockdownAV_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_IgnoreExplosionKnockdownAV_DO();

void init_IgnoreExplosionKnockdownAV_DO()
{
    BGSDefaultObject_ctor(IgnoreExplosionKnockdownAV_DO, "IgnoreExplosionKnockdownAV_DO", 0x62, "if not zero for an actor, the actor will never be knocked down by explosions");
    atexit_atonexit(atexit_IgnoreExplosionKnockdownAV_DO);
}
}   // namespace ns_init_IgnoreExplosionKnockdownAV_DO

// @f4 0x142a14ce0  shared/formulas/CombatFormulas.cpp:1009
namespace ns_init_IgnoreWeapAccBonusInUI {
// Initialises the global default object named "IgnoreWeapAccBonusInUI" and
// registers its destructor.  src: string in the executable

extern char IgnoreWeapAccBonusInUI;              // storage of the global default object
extern void atexit_IgnoreWeapAccBonusInUI();            // destructor thunk for the global

void* BGSDefaultObject_ctor(void* storage, const char* name, unsigned char formType, const char* description);
int atexit_atonexit(void (*function)());

void init_IgnoreWeapAccBonusInUI()
{
    BGSDefaultObject_ctor(&IgnoreWeapAccBonusInUI, "IgnoreWeapAccBonusInUI", 4, "If a weapon has this keyword, its accuracy bonus is ignored in the UI.  (Still used in combat accuracy formulas.)");
    atexit_atonexit(atexit_IgnoreWeapAccBonusInUI);
}
}   // namespace ns_init_IgnoreWeapAccBonusInUI

// @f4 0x142a14d20  shared/formulas/CombatFormulas.cpp:995
namespace ns_init_KeywordCanBeThrownDO_SC {
// A default object slot registered by name (BGSDefaultObject).
struct BGSDefaultObject;

extern BGSDefaultObject KeywordCanBeThrownDO_SC;

void BGSDefaultObject_ctor(BGSDefaultObject* object, const char* name, uint8_t formType, const char* description);
int atexit_atonexit(void (*function)());
void atexit_KeywordCanBeThrownDO_SC();

// Dynamic initializer: registers the "KeywordCanBeThrown_DO" keyword slot and its release at exit.
void init_KeywordCanBeThrownDO_SC()
{
    BGSDefaultObject_ctor(&KeywordCanBeThrownDO_SC, "KeywordCanBeThrown_DO", 4, "Keyword used to denote movable statics that can be thrown by an actor using the 'charging' combat style.");
    atexit_atonexit(atexit_KeywordCanBeThrownDO_SC);
}
}   // namespace ns_init_KeywordCanBeThrownDO_SC

// @f4 0x142a14d60  shared/formulas/CombatFormulas.cpp:1004
namespace ns_init_KeywordCanUnarmedBlock_DO {
extern unsigned char KeywordCanUnarmedBlock_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordCanUnarmedBlock_DO();

void init_KeywordCanUnarmedBlock_DO()
{
    BGSDefaultObject_ctor(KeywordCanUnarmedBlock_DO, "KeywordCanUnarmedBlock_DO", 4, "Keyword to indicate an unarmed weapon can be used for blocking");
    atexit_atonexit(atexit_KeywordCanUnarmedBlock_DO);
}
}   // namespace ns_init_KeywordCanUnarmedBlock_DO

// @f4 0x142a14da0  shared/formulas/CombatFormulas.cpp:1007
namespace ns_init_KeywordCannotUsePowerArmor_DO {
extern unsigned char KeywordCannotUsePowerArmor_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordCannotUsePowerArmor_DO();

void init_KeywordCannotUsePowerArmor_DO()
{
    BGSDefaultObject_ctor(KeywordCannotUsePowerArmor_DO, "KeywordCannotUsePowerArmor_DO", 4, "Keyword for preventing an actor from being able to use power armor");
    atexit_atonexit(atexit_KeywordCannotUsePowerArmor_DO);
}
}   // namespace ns_init_KeywordCannotUsePowerArmor_DO

// @f4 0x142a14de0  shared/formulas/CombatFormulas.cpp:1003
namespace ns_init_KeywordDisableTunneling_DO {
extern unsigned char KeywordDisableTunneling_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordDisableTunneling_DO();

void init_KeywordDisableTunneling_DO()
{
    BGSDefaultObject_ctor(KeywordDisableTunneling_DO, "KeywordDisableTunneling_DO", 4, "Keyword used to disable tunneling for an actor");
    atexit_atonexit(atexit_KeywordDisableTunneling_DO);
}
}   // namespace ns_init_KeywordDisableTunneling_DO

// @f4 0x142a14e20  shared/formulas/CombatFormulas.cpp:1005
namespace ns_init_KeywordTeammateDontUseAmmo_DO {
extern unsigned char KeywordTeammateDontUseAmmo_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordTeammateDontUseAmmo_DO();

void init_KeywordTeammateDontUseAmmo_DO()
{
    BGSDefaultObject_ctor(KeywordTeammateDontUseAmmo_DO, "KeywordTeammateDontUseAmmo_DO", 4, "Keyword to indicate a teammate who shouldn't use ammo");
    atexit_atonexit(atexit_KeywordTeammateDontUseAmmo_DO);
}
}   // namespace ns_init_KeywordTeammateDontUseAmmo_DO

// @f4 0x142a14e60  shared/formulas/CombatFormulas.cpp:984
namespace ns_init_MobilityInjuredLeft {
extern unsigned char MobilityInjuredLeft[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_MobilityInjuredLeft();

void init_MobilityInjuredLeft()
{
    BGSDefaultObject_ctor(MobilityInjuredLeft, "MobilityInjuredLeft", 4, "Keyword applied to indicate actor's left mobility condition has been injured");
    atexit_atonexit(atexit_MobilityInjuredLeft);
}
}   // namespace ns_init_MobilityInjuredLeft

// @f4 0x142a14ea0  shared/formulas/CombatFormulas.cpp:983
extern unsigned char MobilityInjuredRight[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_MobilityInjuredRight();

void init_MobilityInjuredRight()
{
    BGSDefaultObject_ctor(MobilityInjuredRight, "MobilityInjuredRight", 4, "Keyword applied to indicate actor's right mobility condition has been injured");
    atexit_atonexit(atexit_MobilityInjuredRight);
}

// @f4 0x142a14ee0  shared/formulas/CombatFormulas.cpp:997
namespace ns_init_OneHandBlockEquipSlot {
extern unsigned char OneHandBlockEquipSlot[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_OneHandBlockEquipSlot();

void init_OneHandBlockEquipSlot()
{
    BGSDefaultObject_ctor(OneHandBlockEquipSlot, "OneHandBlockEquipSlot_DO", 0x7c, "Equip slot used for blocking with one-handed weapons");
    atexit_atonexit(atexit_OneHandBlockEquipSlot);
}
}   // namespace ns_init_OneHandBlockEquipSlot

// @f4 0x142a14f20  shared/formulas/CombatFormulas.cpp:936
namespace ns_init_PlayerCoverSoundWeaponAIn {
extern unsigned char PlayerCoverSoundWeaponAIn[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PlayerCoverSoundWeaponAIn();

void init_PlayerCoverSoundWeaponAIn()
{
    BGSDefaultObject_ctor(PlayerCoverSoundWeaponAIn, "PlayerCoverSoundWeaponAIn", 0x84, "Sound played when entering cover with Weapon A");
    atexit_atonexit(atexit_PlayerCoverSoundWeaponAIn);
}
}   // namespace ns_init_PlayerCoverSoundWeaponAIn

// @f4 0x142a14f60  shared/formulas/CombatFormulas.cpp:941
namespace ns_init_PlayerCoverSoundWeaponAKeyword {
extern unsigned char PlayerCoverSoundWeaponAKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PlayerCoverSoundWeaponAKeyword();

void init_PlayerCoverSoundWeaponAKeyword()
{
    BGSDefaultObject_ctor(PlayerCoverSoundWeaponAKeyword, "PlayerCoverSoundWeaponAKeyword", 4, "Keyword used to identify weapons that play cover sounds");
    atexit_atonexit(atexit_PlayerCoverSoundWeaponAKeyword);
}
}   // namespace ns_init_PlayerCoverSoundWeaponAKeyword

// @f4 0x142a14fa0  shared/formulas/CombatFormulas.cpp:937
namespace ns_init_PlayerCoverSoundWeaponAOut {
extern unsigned char PlayerCoverSoundWeaponAOut[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PlayerCoverSoundWeaponAOut();

void init_PlayerCoverSoundWeaponAOut()
{
    BGSDefaultObject_ctor(PlayerCoverSoundWeaponAOut, "PlayerCoverSoundWeaponAOut", 0x84, "Sound played when exiting cover with Weapon A");
    atexit_atonexit(atexit_PlayerCoverSoundWeaponAOut);
}
}   // namespace ns_init_PlayerCoverSoundWeaponAOut

// @f4 0x142a14fe0  shared/formulas/CombatFormulas.cpp:938
namespace ns_init_PlayerCoverSoundWeaponDefaultIn {
extern unsigned char PlayerCoverSoundWeaponDefaultIn[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PlayerCoverSoundWeaponDefaultIn();

void init_PlayerCoverSoundWeaponDefaultIn()
{
    BGSDefaultObject_ctor(PlayerCoverSoundWeaponDefaultIn, "PlayerCoverSoundWeaponDefaultIn", 0x84, "Sound played when entering cover with default weapon");
    atexit_atonexit(atexit_PlayerCoverSoundWeaponDefaultIn);
}
}   // namespace ns_init_PlayerCoverSoundWeaponDefaultIn

// @f4 0x142a15020  shared/formulas/CombatFormulas.cpp:939
namespace ns_init_PlayerCoverSoundWeaponDefaultOut {
extern unsigned char PlayerCoverSoundWeaponDefaultOut[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PlayerCoverSoundWeaponDefaultOut();

void init_PlayerCoverSoundWeaponDefaultOut()
{
    BGSDefaultObject_ctor(PlayerCoverSoundWeaponDefaultOut, "PlayerCoverSoundWeaponDefaultOut", 0x84, "Sound played when exiting cover with default weapon");
    atexit_atonexit(atexit_PlayerCoverSoundWeaponDefaultOut);
}
}   // namespace ns_init_PlayerCoverSoundWeaponDefaultOut

// @f4 0x142a15060  shared/formulas/CombatFormulas.cpp:943
namespace ns_init_PlayerGrenadeMineArmedSound_DO {
extern unsigned char PlayerGrenadeMineArmedSound_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PlayerGrenadeMineArmedSound_DO();

void init_PlayerGrenadeMineArmedSound_DO()
{
    BGSDefaultObject_ctor(PlayerGrenadeMineArmedSound_DO, "PlayerGrenadeMineArmedSound_DO", 0x84, "Sound played when the player's grenade/mine is armed and ready to throw");
    atexit_atonexit(atexit_PlayerGrenadeMineArmedSound_DO);
}
}   // namespace ns_init_PlayerGrenadeMineArmedSound_DO

// @f4 0x142a150a0  shared/formulas/CombatFormulas.cpp:988
namespace ns_init_StumbleStartAction {
extern unsigned char StumbleStartAction[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_StumbleStartAction();

void init_StumbleStartAction()
{
    BGSDefaultObject_ctor(StumbleStartAction, "ActionStumbleStart_DO", 6, "Action sent when the actor should attempt to stumble after being hit.");
    atexit_atonexit(atexit_StumbleStartAction);
}
}   // namespace ns_init_StumbleStartAction

// @f4 0x142a150e0  shared/formulas/CombatFormulas.cpp:992
namespace ns_init_SubsegmentDefaultExplosion {
extern unsigned char SubsegmentDefaultExplosion[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_SubsegmentDefaultExplosion();

void init_SubsegmentDefaultExplosion()
{
    BGSDefaultObject_ctor(SubsegmentDefaultExplosion, "SubsegmentDefaultExplosion_DO", 0x5a, "Default explosion effect used when we remove a subsegment based on limb damage.");
    atexit_atonexit(atexit_SubsegmentDefaultExplosion);
}
}   // namespace ns_init_SubsegmentDefaultExplosion

// @f4 0x142a15120  shared/formulas/CombatFormulas.cpp:335
namespace ns_init_VATSStrangerChance {
extern unsigned char VATSStrangerChance[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_VATSStrangerChance();

void init_VATSStrangerChance()
{
    BGSDefaultObject_ctor(VATSStrangerChance, "VATSStrangerChance", 0xb, "Global variable for odds of Mysterious Stranger");
    atexit_atonexit(atexit_VATSStrangerChance);
}
}   // namespace ns_init_VATSStrangerChance

// @f4 0x142a17a00  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatFormulas {
extern float fHk2BSScaleSC_CombatFormulas;
extern float fBS2HkScaleSC_CombatFormulas;

void init_bhkConvert_fBS2HkScaleSC_CombatFormulas()
{
    fBS2HkScaleSC_CombatFormulas = 1.0f / fHk2BSScaleSC_CombatFormulas;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatFormulas

// @f4 0x142a209a0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatFormulas {
extern float DEG_15_CombatFormulas;
extern float fMaxAngleToConsiderForwardC_CombatFormulas;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatFormulas()
{
    fMaxAngleToConsiderForwardC_CombatFormulas = DEG_15_CombatFormulas;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatFormulas

// @f4 0x142a209c0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatFormulas {
extern float DEG_15_CombatFormulas;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatFormulas;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatFormulas()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatFormulas = DEG_15_CombatFormulas;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatFormulas

// @f4 0x142a23df0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatFormulas {
extern float DEG_1_CombatFormulas;
extern float fSmallAngleS_CombatFormulas;

void init_Movement_Constants_fSmallAngleS_CombatFormulas()
{
    fSmallAngleS_CombatFormulas = DEG_1_CombatFormulas;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatFormulas

// @f4 0x142a23e10  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatFormulas {
extern float DEG_1_CombatFormulas;
extern float fSmallAngleSpeedS_CombatFormulas;

void init_Movement_Constants_fSmallAngleSpeedS_CombatFormulas()
{
    fSmallAngleSpeedS_CombatFormulas = DEG_1_CombatFormulas;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatFormulas

// @f4 0x142a29780  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_CombatFormulas;
extern Point3 vBS2HkScaleSC_CombatFormulas;

// Static initializer: a uniform vector built from the base value.
void init_bhkConvert_vBS2HkScaleSC_CombatFormulas()
{
    float value = fBS2HkScaleSC_CombatFormulas;
    vBS2HkScaleSC_CombatFormulas.x = value;
    vBS2HkScaleSC_CombatFormulas.y = value;
    vBS2HkScaleSC_CombatFormulas.z = value;
}

// @f4 0x142a297b0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatFormulas {
extern float fHk2BSScaleSC_CombatFormulas;
extern float vHk2BSScaleSC_CombatFormulas;
extern float vHk2BSScaleSC_m128_f32_1_CombatFormulas;
extern float vHk2BSScaleSC_m128_f32_2_CombatFormulas;

void init_bhkConvert_vHk2BSScaleSC_CombatFormulas()
{
	vHk2BSScaleSC_CombatFormulas = fHk2BSScaleSC_CombatFormulas;
	vHk2BSScaleSC_m128_f32_1_CombatFormulas = fHk2BSScaleSC_CombatFormulas;
	vHk2BSScaleSC_m128_f32_2_CombatFormulas = fHk2BSScaleSC_CombatFormulas;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatFormulas

// @f4 0x142b92290
struct HandleObject {
    virtual void Destroy();
    virtual void DeleteThis();

    long referenceState;

    void Release() {
        const uint32_t remaining = _InterlockedExchangeAdd(&referenceState, -1) - 1;
        if (!(remaining & 0x3ff)) {
            DeleteThis();
        }
    }
};

struct ObjectHandleSlot {
    HandleObject* object;
    uint32_t generation;
    uint32_t nextFreeSlot;
};

const int32_t HandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[HandleSlotCount];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatFormulas() {
    int32_t index = HandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + HandleSlotCount;
    do {
        HandleObject* object = (--slot)->object;
        if (object) {
            object->Release();
        }
    } while (--index >= 0);
}

// @f4 0x142b92330
namespace ns_atexit_ActionAttackMissed {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'ActionAttackMissed'

extern char ActionAttackMissed;
void BGSDefaultObject_dtor(void *object);

void atexit_ActionAttackMissed() { BGSDefaultObject_dtor(&ActionAttackMissed); }
}   // namespace ns_atexit_ActionAttackMissed

// @f4 0x142b92340
namespace ns_atexit_ActionLegsCritical {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'ActionLegsCritical'

extern char ActionLegsCritical;
void BGSDefaultObject_dtor(void *object);

void atexit_ActionLegsCritical() { BGSDefaultObject_dtor(&ActionLegsCritical); }
}   // namespace ns_atexit_ActionLegsCritical

// @f4 0x142b92350
namespace ns_atexit_ActionLegsHeal {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'ActionLegsHeal'

extern char ActionLegsHeal;
void BGSDefaultObject_dtor(void *object);

void atexit_ActionLegsHeal() { BGSDefaultObject_dtor(&ActionLegsHeal); }
}   // namespace ns_atexit_ActionLegsHeal

// @f4 0x142b92360
namespace ns_atexit_ActorAllowSubsegmentDamage_DO {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'ActorAllowSubsegmentDamage_DO'

extern char ActorAllowSubsegmentDamage_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_ActorAllowSubsegmentDamage_DO() { BGSDefaultObject_dtor(&ActorAllowSubsegmentDamage_DO); }
}   // namespace ns_atexit_ActorAllowSubsegmentDamage_DO

// @f4 0x142b92370
namespace ns_atexit_ActorPreventSubsegmentDamage_DO {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'ActorPreventSubsegmentDamage_DO'

extern char ActorPreventSubsegmentDamage_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_ActorPreventSubsegmentDamage_DO() { BGSDefaultObject_dtor(&ActorPreventSubsegmentDamage_DO); }
}   // namespace ns_atexit_ActorPreventSubsegmentDamage_DO

// @f4 0x142b92380
namespace ns_atexit_AttackInjuredAlt1 {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'AttackInjuredAlt1'

extern char AttackInjuredAlt1;
void BGSDefaultObject_dtor(void *object);

void atexit_AttackInjuredAlt1() { BGSDefaultObject_dtor(&AttackInjuredAlt1); }
}   // namespace ns_atexit_AttackInjuredAlt1

// @f4 0x142b92390
namespace ns_atexit_AttackInjuredAlt2 {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'AttackInjuredAlt2'

extern char AttackInjuredAlt2;
void BGSDefaultObject_dtor(void *object);

void atexit_AttackInjuredAlt2() { BGSDefaultObject_dtor(&AttackInjuredAlt2); }
}   // namespace ns_atexit_AttackInjuredAlt2

// @f4 0x142b923a0
namespace ns_atexit_AttackInjuredLeft {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'AttackInjuredLeft'

extern char AttackInjuredLeft;
void BGSDefaultObject_dtor(void *object);

void atexit_AttackInjuredLeft() { BGSDefaultObject_dtor(&AttackInjuredLeft); }
}   // namespace ns_atexit_AttackInjuredLeft

// @f4 0x142b923b0
namespace ns_atexit_AttackInjuredRight {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'AttackInjuredRight'

extern char AttackInjuredRight;
void BGSDefaultObject_dtor(void *object);

void atexit_AttackInjuredRight() { BGSDefaultObject_dtor(&AttackInjuredRight); }
}   // namespace ns_atexit_AttackInjuredRight

// @f4 0x142b923c0
namespace ns_atexit_CombatGunButtImageSpaceModifier_DO {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'CombatGunButtImageSpaceModifier_DO'

extern char CombatGunButtImageSpaceModifier_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_CombatGunButtImageSpaceModifier_DO() { BGSDefaultObject_dtor(&CombatGunButtImageSpaceModifier_DO); }
}   // namespace ns_atexit_CombatGunButtImageSpaceModifier_DO

// @f4 0x142b923d0
namespace ns_atexit_DeathclawAOEAttackExplosion {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'DeathclawAOEAttackExplosion'

extern char DeathclawAOEAttackExplosion;
void BGSDefaultObject_dtor(void *object);

void atexit_DeathclawAOEAttackExplosion() { BGSDefaultObject_dtor(&DeathclawAOEAttackExplosion); }
}   // namespace ns_atexit_DeathclawAOEAttackExplosion

// @f4 0x142b923e0
namespace ns_atexit_FailSafeCameraPath_DO {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'FailSafeCameraPath_DO'

extern char FailSafeCameraPath_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_FailSafeCameraPath_DO() { BGSDefaultObject_dtor(&FailSafeCameraPath_DO); }
}   // namespace ns_atexit_FailSafeCameraPath_DO

// @f4 0x142b923f0
namespace ns_atexit_FatManExplosionsFormList_DO {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'FatManExplosionsFormList_DO'

extern char FatManExplosionsFormList_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_FatManExplosionsFormList_DO() { BGSDefaultObject_dtor(&FatManExplosionsFormList_DO); }
}   // namespace ns_atexit_FatManExplosionsFormList_DO

// @f4 0x142b92400
namespace ns_atexit_IgnoreExplosionKnockdownAV_DO {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'IgnoreExplosionKnockdownAV_DO'

extern char IgnoreExplosionKnockdownAV_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_IgnoreExplosionKnockdownAV_DO() { BGSDefaultObject_dtor(&IgnoreExplosionKnockdownAV_DO); }
}   // namespace ns_atexit_IgnoreExplosionKnockdownAV_DO

// @f4 0x142b92410
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'IgnoreWeapAccBonusInUI'

extern char IgnoreWeapAccBonusInUI;
void BGSDefaultObject_dtor(void *object);

void atexit_IgnoreWeapAccBonusInUI() { BGSDefaultObject_dtor(&IgnoreWeapAccBonusInUI); }

// @f4 0x142b92420
namespace ns_atexit_KeywordCanBeThrownDO_SC {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'KeywordCanBeThrownDO_SC'

extern char KeywordCanBeThrownDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordCanBeThrownDO_SC() { BGSDefaultObject_dtor(&KeywordCanBeThrownDO_SC); }
}   // namespace ns_atexit_KeywordCanBeThrownDO_SC

// @f4 0x142b92430
namespace ns_atexit_KeywordCanUnarmedBlock_DO {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'KeywordCanUnarmedBlock_DO'

extern char KeywordCanUnarmedBlock_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordCanUnarmedBlock_DO() { BGSDefaultObject_dtor(&KeywordCanUnarmedBlock_DO); }
}   // namespace ns_atexit_KeywordCanUnarmedBlock_DO

// @f4 0x142b92440
namespace ns_atexit_KeywordCannotUsePowerArmor_DO {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'KeywordCannotUsePowerArmor_DO'

extern char KeywordCannotUsePowerArmor_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordCannotUsePowerArmor_DO() { BGSDefaultObject_dtor(&KeywordCannotUsePowerArmor_DO); }
}   // namespace ns_atexit_KeywordCannotUsePowerArmor_DO

// @f4 0x142b92450
namespace ns_atexit_KeywordDisableTunneling_DO {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'KeywordDisableTunneling_DO'

extern char KeywordDisableTunneling_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordDisableTunneling_DO() { BGSDefaultObject_dtor(&KeywordDisableTunneling_DO); }
}   // namespace ns_atexit_KeywordDisableTunneling_DO

// @f4 0x142b92460
namespace ns_atexit_KeywordTeammateDontUseAmmo_DO {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'KeywordTeammateDontUseAmmo_DO'

extern char KeywordTeammateDontUseAmmo_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordTeammateDontUseAmmo_DO() { BGSDefaultObject_dtor(&KeywordTeammateDontUseAmmo_DO); }
}   // namespace ns_atexit_KeywordTeammateDontUseAmmo_DO

// @f4 0x142b92470
namespace ns_atexit_MobilityInjuredLeft {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'MobilityInjuredLeft'

extern char MobilityInjuredLeft;
void BGSDefaultObject_dtor(void *object);

void atexit_MobilityInjuredLeft() { BGSDefaultObject_dtor(&MobilityInjuredLeft); }
}   // namespace ns_atexit_MobilityInjuredLeft

// @f4 0x142b92480
namespace ns_atexit_MobilityInjuredRight {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'MobilityInjuredRight'

extern char MobilityInjuredRight;
void BGSDefaultObject_dtor(void *object);

void atexit_MobilityInjuredRight() { BGSDefaultObject_dtor(&MobilityInjuredRight); }
}   // namespace ns_atexit_MobilityInjuredRight

// @f4 0x142b92490
namespace ns_atexit_OneHandBlockEquipSlot {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'OneHandBlockEquipSlot'

extern char OneHandBlockEquipSlot;
void BGSDefaultObject_dtor(void *object);

void atexit_OneHandBlockEquipSlot() { BGSDefaultObject_dtor(&OneHandBlockEquipSlot); }
}   // namespace ns_atexit_OneHandBlockEquipSlot

// @f4 0x142b924a0
namespace ns_atexit_PlayerCoverSoundWeaponAIn {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'PlayerCoverSoundWeaponAIn'

extern char PlayerCoverSoundWeaponAIn;
void BGSDefaultObject_dtor(void *object);

void atexit_PlayerCoverSoundWeaponAIn() { BGSDefaultObject_dtor(&PlayerCoverSoundWeaponAIn); }
}   // namespace ns_atexit_PlayerCoverSoundWeaponAIn

// @f4 0x142b924b0
namespace ns_atexit_PlayerCoverSoundWeaponAKeyword {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'PlayerCoverSoundWeaponAKeyword'

extern char PlayerCoverSoundWeaponAKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_PlayerCoverSoundWeaponAKeyword() { BGSDefaultObject_dtor(&PlayerCoverSoundWeaponAKeyword); }
}   // namespace ns_atexit_PlayerCoverSoundWeaponAKeyword

// @f4 0x142b924c0
namespace ns_atexit_PlayerCoverSoundWeaponAOut {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'PlayerCoverSoundWeaponAOut'

extern char PlayerCoverSoundWeaponAOut;
void BGSDefaultObject_dtor(void *object);

void atexit_PlayerCoverSoundWeaponAOut() { BGSDefaultObject_dtor(&PlayerCoverSoundWeaponAOut); }
}   // namespace ns_atexit_PlayerCoverSoundWeaponAOut

// @f4 0x142b924d0
namespace ns_atexit_PlayerCoverSoundWeaponDefaultIn {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'PlayerCoverSoundWeaponDefaultIn'

extern char PlayerCoverSoundWeaponDefaultIn;
void BGSDefaultObject_dtor(void *object);

void atexit_PlayerCoverSoundWeaponDefaultIn() { BGSDefaultObject_dtor(&PlayerCoverSoundWeaponDefaultIn); }
}   // namespace ns_atexit_PlayerCoverSoundWeaponDefaultIn

// @f4 0x142b924e0
namespace ns_atexit_PlayerCoverSoundWeaponDefaultOut {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'PlayerCoverSoundWeaponDefaultOut'

extern char PlayerCoverSoundWeaponDefaultOut;
void BGSDefaultObject_dtor(void *object);

void atexit_PlayerCoverSoundWeaponDefaultOut() { BGSDefaultObject_dtor(&PlayerCoverSoundWeaponDefaultOut); }
}   // namespace ns_atexit_PlayerCoverSoundWeaponDefaultOut

// @f4 0x142b924f0
namespace ns_atexit_PlayerGrenadeMineArmedSound_DO {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'PlayerGrenadeMineArmedSound_DO'

extern char PlayerGrenadeMineArmedSound_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_PlayerGrenadeMineArmedSound_DO() { BGSDefaultObject_dtor(&PlayerGrenadeMineArmedSound_DO); }
}   // namespace ns_atexit_PlayerGrenadeMineArmedSound_DO

// @f4 0x142b92500
namespace ns_atexit_StumbleStartAction {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'StumbleStartAction'

extern char StumbleStartAction;
void BGSDefaultObject_dtor(void *object);

void atexit_StumbleStartAction() { BGSDefaultObject_dtor(&StumbleStartAction); }
}   // namespace ns_atexit_StumbleStartAction

// @f4 0x142b92510
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'SubsegmentDefaultExplosion'

extern char SubsegmentDefaultExplosion;
void BGSDefaultObject_dtor(void *object);

void atexit_SubsegmentDefaultExplosion() { BGSDefaultObject_dtor(&SubsegmentDefaultExplosion); }

// @f4 0x142b92520
namespace ns_atexit_VATSStrangerChance {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'VATSStrangerChance'

extern char VATSStrangerChance;
void BGSDefaultObject_dtor(void *object);

void atexit_VATSStrangerChance() { BGSDefaultObject_dtor(&VATSStrangerChance); }
}   // namespace ns_atexit_VATSStrangerChance

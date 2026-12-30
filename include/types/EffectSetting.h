// EffectSetting: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSimpleList.h"
#include "TESForm.h"
#include "shared/BGSLocalizedString.h"
#include "shared/TESCondition.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSMenuDisplayObject.h"
#include "types/TESFullName.h"

class ActorValueInfo;
class BGSArtObject;
class BGSExplosion;
class BGSImpactDataSet;
class BGSKeyword;
class BGSProjectile;
class BGSSoundDescriptorForm;
class TBO_InstanceData;
class TESEffectShader;
class TESFile;
class TESForm;
class TESObjectREFR;

class BGSImpactData;
class SpellItem;
class EffectSetting : public TESForm, public TESFullName, public BGSMenuDisplayObject, public BGSKeywordForm
{
public:
    virtual ~EffectSetting();
    virtual bool Load(TESFile *);
    virtual void Copy(TESForm *);
    virtual void ClearData();
    bool IsFlagSet(int) const;
    bool ShouldNegateMagnitude(const ActorValueInfo &);
    const ActorValueInfo *QPrimaryAV() const;
    const ActorValueInfo *QSecondaryAV() const;
    float GetSecondaryAVWeight() const;
    float GetTaperDuration() const;
    float GetTaperWeight() const;
    float GetTaperCurve() const;
    const ActorValueInfo *GetResistanceVariable() const;
    int QEffectArchetype() const;
    virtual bool HasKeyword(const BGSKeyword *, const TBO_InstanceData *) const;
    BGSSoundDescriptorForm *GetSound(int) const;
    void SetSound(int, BGSSoundDescriptorForm *);
    BGSProjectile *GetProjectile(bool);
    BGSExplosion *GetExplosion(bool);
    TESEffectShader *GetEffectShader(bool);
    BGSArtObject *GetHitEffectArt(bool);
    BGSImpactDataSet *GetImpactDataSet(bool);
    bool DoesExplosionHandleMagicFindTargets() const;
    bool IsExplosionScaleOverridden() const;
    bool RewardsSkillUseWithoutTarget() const;
    bool CheckConditions(TESObjectREFR *, TESObjectREFR *);
    unsigned int QFlags();

    void *pFilterValidationFunction;   // function *, 0x60
    void *pFilterValidationItem;   // 0x68
    __declspec(align(8)) uint8_t data[0x100];   // EffectSetting::EffectSettingData, 0x70
    BSSimpleList<EffectSetting *> counterEffects;   // 0x170
    __declspec(align(8)) uint8_t EffectSounds[0x18];   // BSTArray<EffectSetting::SoundPair,BSTArrayHeapAllocator>, 0x180
    BGSLocalizedString strMagicItemDescription;   // 0x198
    int iEffectLoadedCount;   // 0x1a0
    int iAssociatedItemLoadedCount;   // 0x1a4
    TESCondition Conditions;   // 0x1a8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool IsAssociatedActorValueUsed() const;
    bool IsSecondaryActorValueUsed() const;
    bool IsKeywordUsed() const;
    bool IsSummonCreatureEffect() const;
    void SetEffectName(const char *);
    void SetCounterEffects(const BSSimpleList<EffectSetting *> &);
    static EffectSetting *CreateFilter();
    bool FilterCompare(EffectSetting *, bool, unsigned int);
    BGSArtObject *QCastingArt() const;
    BGSImpactData *GetImpactData(bool, unsigned int);
    BGSKeyword *GetAssociatedKeyword() const;
    SpellItem *QEquipAbility() const;
    bool IsHitEffectArtScaleOverridden() const;
    bool IsProjectileScaleOverridden() const;
    const char *QMagicItemDescription() const;
    bool HasConditions() const;
    bool IsAssociatedItemLoaded();
    bool IsAssociatedItemQueued();
    int DecAssociatedItemLoadedCount();
    int QueueAssociatedItem();
    int QueueAssociatedItemFinished();
    bool IsEffectLoaded();
    bool IsEffectQueued();
    int DecEffectLoadedCount();
    int QueueEffect();
    int QueueEffectFinished();
};   // 0x1b0

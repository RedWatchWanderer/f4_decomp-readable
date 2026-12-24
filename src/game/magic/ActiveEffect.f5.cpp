// Functions of game/magic/ActiveEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140c50190
namespace ns_ActiveEffect_UpdateEffect {

struct BSHandleRefObject;
struct BSHandleRefObject_vtbl
{
    void (*Destructor)(BSHandleRefObject* self);
    void (*DeleteThis)(BSHandleRefObject* self);
};

// Reference-counted base of every handle-managed reference.  // src: PDB 1.10.155
struct BSHandleRefObject
{
    BSHandleRefObject_vtbl* vtbl;
    volatile long m_uiRefCount;
};

struct TESObjectREFR
{
    void* vtbl;
    char unk08[0x18];
    BSHandleRefObject handleRefObject;
};

struct Actor;
struct Actor_vtbl
{
    void* unk000[192];
    bool (*IsDead)(Actor* self, bool notEssential);  // src: reasoned
};

struct Actor
{
    Actor_vtbl* vtbl;
    char unk08[0x18];
    BSHandleRefObject handleRefObject;
};

template <class T> struct NiPointer
{
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
        {
            BSHandleRefObject* refObject = &m_pObject->handleRefObject;
            if ((_InterlockedDecrement(&refObject->m_uiRefCount) & 0x3FF) == 0)
                refObject->vtbl->DeleteThis(refObject);
        }
    }
};

struct BSPointerHandle
{
    unsigned int iBits;
};

struct BSSoundHandle
{
    unsigned int uiID;
    unsigned char bAssumeSuccess;
    unsigned char unk05[3];
};

struct BGSKeyword;
struct IKeywordFormBase
{
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(BGSKeyword* keyword, void* context) const = 0;
};

struct BGSKeywordForm : IKeywordFormBase
{
    virtual bool HasKeyword(BGSKeyword* keyword, void* context) const;  // src: PC_PDB_2019 0x140141320
};

// The form part of a magic item; its virtual functions before IsFood are not used here.
struct MagicItemForm
{
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual bool IsFood() const;  // src: reasoned

    char unk08[0x78];
};

struct MagicItem : MagicItemForm, BGSKeywordForm
{
    virtual bool HasKeyword(BGSKeyword* keyword, void* context) const;  // src: PC_PDB_2019 0x140079130
};

struct BGSPerk;

struct EffectSetting
{
    char unk00[0x10];
    unsigned int iFormFlags;  // src: PDB 1.10.155
    char unk14[0x5C];
    unsigned int iFlags;  // src: PDB 1.10.155
    char unk74[0x7C];
    int eCastingType;  // src: reasoned
    char unkF4[0x64];
    BGSPerk* pPerk;  // src: PDB 1.10.155
};

struct EffectItem
{
    char unk00[0x10];
    EffectSetting* pEffectSetting;  // src: PDB 1.10.155
};

struct MagicTarget;
struct MagicTarget_vtbl
{
    void* unk00[2];
    TESObjectREFR* (*GetTargetStatsObject)(MagicTarget* self);  // src: PDB 1.10.155
};

struct MagicTarget
{
    MagicTarget_vtbl* vtbl;
};

inline bool TestBit(unsigned int flags, int bit)
{
    return ((flags >> bit) & 1) != 0;
}

inline bool IsBitClear(unsigned int flags, int bit)
{
    return !TestBit(flags, bit);
}

struct ActiveEffect;
struct ActiveEffect_vtbl
{
    void* unk00[5];
    void (*Update)(ActiveEffect* self, float afSecondsElapsed);  // src: reasoned
    void* unk30;
    void (*EvaluateActiveStatus)(ActiveEffect* self, float afSecondsElapsed, bool abFirstUpdate);  // src: PDB 1.10.155
    void* unk40[11];
    bool (*CanDispel)(ActiveEffect* self);  // src: reasoned
    void* unkA0[2];
    void (*Start)(ActiveEffect* self);  // src: PDB 1.10.155
    void (*Finish)(ActiveEffect* self);  // src: reasoned
    bool (*CheckCanFinish)(ActiveEffect* self);  // src: reasoned
};

struct ActiveEffect
{
    ActiveEffect_vtbl* vtbl;
    unsigned int refCount;
    char unk0C[0x24];
    BSSoundHandle PersistentSound;  // src: PDB 1.10.155
    BSPointerHandle hCaster;
    void* spSourceNode;
    MagicItem* pSpell;
    EffectItem* pEffect;
    MagicTarget* pTarget;
    void* pSource;
    void* pHitEffects;
    MagicItem* pDisplacementSpell;
    float fElapsedSeconds;
    float fDuration;
    float fMagnitude;
    unsigned int uiFlags;
    int eConditionStatus;
    unsigned short usUniqueID;
    int eCastingSource;

    bool GetFlag(int bit) const { return TestBit(uiFlags, bit); }
    bool IsNotSuspended() const { return !GetFlag(15); }  // src: reasoned
protected:
    void UpdateEffect(float afSecondsElapsed);
};

struct BGSDefaultObjectManager
{
    char unk000[0xC30];
    BGSKeyword* expiredFeedbackKeyword;  // src: reasoned
    BGSKeyword* expiredFeedbackKeywordAlt;  // src: reasoned
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle* handle, NiPointer<TESObjectREFR>* out);
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const BSPointerHandle* handle, NiPointer<Actor>* out);
BGSDefaultObjectManager* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
bool MagicItem_IsLoading(MagicItem* spell);
void* TESObjectREFR_Get3D_void(TESObjectREFR* ref);
const BSPointerHandle* TESObjectREFR_GetHandle(void* ref, BSPointerHandle* result);
void TESObjectREFR_Events_SendActiveEffectApplyRemoveEvent(NiPointer<TESObjectREFR>* caster, NiPointer<TESObjectREFR>* target, unsigned short id, bool applied);
void ActiveEffect_StopHitEffects(ActiveEffect* effect);
bool ActiveEffect_IsExpired(ActiveEffect* effect);
bool ActiveEffect_InRange(ActiveEffect* effect, Actor* caster);
void ActiveEffect_StartSound(ActiveEffect* effect);
void ActiveEffect_StartHitEffects(ActiveEffect* effect);
unsigned short ActiveEffect_FindNextUniqueID(ActiveEffect* effect);
Actor* MagicTarget_GetTargetAsActor(MagicTarget* target);
void Actor_AddTemporaryPerk(Actor* actor, BGSPerk* perk);
void Actor_RemoveTemporaryPerk(Actor* actor, BGSPerk* perk);
bool Actor_IsCasting(Actor* actor, MagicItem* spell);
void PlayerCharacter_RequestSpellExpiredFeedback(MagicItem* spell);
void BSSoundHandle_Stop(BSSoundHandle* sound);
bool BSSoundHandle_IsValid(BSSoundHandle* sound);

extern float fMagicConcentrationNotCasterMaintainedTimer_uValue_str;
extern Actor* TESObjectREFR_pPlayerRefr;

static inline bool HasSpellKeyword(BGSKeyword* kw, const BGSKeywordForm& form)
{
    return form.HasKeyword(kw, 0);
}

// src: PC_PDB_2019 0x140c50190
void ActiveEffect::UpdateEffect(float afSecondsElapsed)
{
    ActiveEffect* effect = this;
    BSPointerHandle casterHandle = effect->hCaster;
    NiPointer<Actor> caster;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&casterHandle, &caster);
    Actor* casterActor = caster.m_pObject;
    if (casterActor && effect->GetFlag(13) &&
        (!Actor_IsCasting(casterActor, effect->pSpell) || !ActiveEffect_InRange(effect, casterActor)))
    {
        effect->uiFlags |= 0x40000;
    }

    if (!effect->GetFlag(31))
        effect->vtbl->EvaluateActiveStatus(effect, afSecondsElapsed, afSecondsElapsed == 0.0f);

    if (!effect->GetFlag(18))
    {
        MagicTarget* target = effect->pTarget;
        MagicItem* spell = effect->pSpell;
        TESObjectREFR* targetRef;
        Actor* targetActor;
        if (target)
        {
            targetRef = target->vtbl->GetTargetStatsObject(target);
            targetActor = MagicTarget_GetTargetAsActor(target);
        }
        else
        {
            targetRef = 0;
            targetActor = 0;
        }

        if (!effect->GetFlag(16) && !effect->GetFlag(17) && effect->IsNotSuspended())
        {
            bool delayed;
            if (targetRef && !TESObjectREFR_Get3D_void(targetRef))
            {
                effect->uiFlags |= 0x20;
                delayed = true;
            }
            else
            {
                delayed = false;
                ActiveEffect_StartSound(effect);
            }
            effect->vtbl->Start(effect);
            if (!effect->GetFlag(18) && !effect->GetFlag(17))
            {
                if (!effect->GetFlag(0) && !TestBit(effect->pEffect->pEffectSetting->iFlags, 27) &&
                    !spell->IsFood())
                {
                    if (delayed || MagicItem_IsLoading(effect->pSpell))
                        effect->uiFlags |= 0x40;
                    else if (!effect->GetFlag(6))
                        ActiveEffect_StartHitEffects(effect);
                }
                effect->uiFlags |= 0x10000;
                if (targetActor)
                {
                    BGSPerk* perk = effect->pEffect->pEffectSetting->pPerk;
                    if (perk)
                        Actor_AddTemporaryPerk(targetActor, perk);
                }
            }

            EffectSetting* setting = effect->pEffect->pEffectSetting;
            if (targetActor && setting && TestBit(setting->iFormFlags, 22))
            {
                effect->usUniqueID = ActiveEffect_FindNextUniqueID(effect);
                if (effect->usUniqueID)
                {
                    BSPointerHandle applyCasterHandle = effect->hCaster;
                    BSPointerHandle targetHandle;
                    const BSPointerHandle* targetHandlePtr = TESObjectREFR_GetHandle(targetActor, &targetHandle);
                    NiPointer<TESObjectREFR> applyTarget;
                    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(targetHandlePtr, &applyTarget);
                    NiPointer<TESObjectREFR> applyCaster;
                    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&applyCasterHandle, &applyCaster);
                    TESObjectREFR_Events_SendActiveEffectApplyRemoveEvent(&applyCaster, &applyTarget, effect->usUniqueID, true);
                }
            }
        }

        unsigned int flags = effect->uiFlags;
        if (!TestBit(flags, 18))
        {
            float duration = effect->fDuration;
            if (duration > 0.0f && !TestBit(flags, 14) && !TestBit(flags, 8) &&
                effect->fElapsedSeconds + afSecondsElapsed > duration)
            {
                afSecondsElapsed = duration - effect->fElapsedSeconds;
                if (afSecondsElapsed < 0.0f)
                    afSecondsElapsed = 0.0f;
                effect->fElapsedSeconds = duration;
            }
            else
            {
                effect->fElapsedSeconds = afSecondsElapsed + effect->fElapsedSeconds;
            }

            if (IsBitClear(flags, 15))
            {
                bool restartHitEffects = TestBit(flags, 6);
                bool restartSound = TestBit(flags, 5);
                if ((restartHitEffects || restartSound) && (!targetRef || TESObjectREFR_Get3D_void(targetRef)))
                {
                    if (restartHitEffects)
                    {
                        ActiveEffect_StartHitEffects(effect);
                        effect->uiFlags &= ~0x40u;
                    }
                    if (restartSound)
                    {
                        ActiveEffect_StartSound(effect);
                        effect->uiFlags &= ~0x20u;
                    }
                }
                effect->vtbl->Update(effect, afSecondsElapsed);
            }

            if (!effect->GetFlag(18))
            {
                EffectSetting* effectSetting = effect->pEffect->pEffectSetting;
                bool expired;
                if (effectSetting->eCastingType == 2 && !effect->GetFlag(13) && effect->fDuration == 0.0f)
                    expired = effect->fElapsedSeconds >= fMagicConcentrationNotCasterMaintainedTimer_uValue_str;
                else if (effect->GetFlag(14) || effect->GetFlag(8))
                    expired = false;
                else
                    expired = TestBit(effectSetting->iFlags, 9) || effect->fElapsedSeconds >= effect->fDuration;

                if (expired || (targetActor && targetActor->vtbl->IsDead(targetActor, true) &&
                                effect->vtbl->CanDispel(effect)))
                    effect->uiFlags |= 0x40000;
                else
                    effect->uiFlags &= ~0x40000u;
            }
        }
    }

    if (effect->GetFlag(16) && (effect->GetFlag(18) || !effect->IsNotSuspended()) && !effect->GetFlag(17))
    {
        if (effect->vtbl->CheckCanFinish(effect))
        {
            Actor* targetActor = effect->pTarget ? MagicTarget_GetTargetAsActor(effect->pTarget) : 0;
            if (targetActor)
            {
                BGSPerk* perk = effect->pEffect->pEffectSetting->pPerk;
                if (perk)
                    Actor_RemoveTemporaryPerk(targetActor, perk);
            }
            effect->vtbl->Finish(effect);
            effect->uiFlags |= 0x20000;
            ActiveEffect_StopHitEffects(effect);
            if (BSSoundHandle_IsValid(&effect->PersistentSound))
                BSSoundHandle_Stop(&effect->PersistentSound);

            if (targetActor && targetActor == TESObjectREFR_pPlayerRefr && effect->fDuration > 0.0f && ActiveEffect_IsExpired(effect) &&
                effect->pSpell)
            {
                MagicItem* spell = effect->pSpell;
                __assume(spell != 0);
                if (HasSpellKeyword(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->expiredFeedbackKeyword, *spell))
                {
                    PlayerCharacter_RequestSpellExpiredFeedback(effect->pSpell);
                }
                else
                {
                    MagicItem* spell2 = effect->pSpell;
                    __assume(spell2 != 0);
                    if (HasSpellKeyword(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->expiredFeedbackKeywordAlt, *spell2))
                        PlayerCharacter_RequestSpellExpiredFeedback(effect->pSpell);
                }
            }

            if (effect->usUniqueID != 0 && targetActor)
            {
                BSPointerHandle removeCasterHandle = effect->hCaster;
                BSPointerHandle targetHandle;
                const BSPointerHandle* targetHandlePtr = TESObjectREFR_GetHandle(targetActor, &targetHandle);
                NiPointer<TESObjectREFR> removeTarget;
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(targetHandlePtr, &removeTarget);
                NiPointer<TESObjectREFR> removeCaster;
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&removeCasterHandle, &removeCaster);
                TESObjectREFR_Events_SendActiveEffectApplyRemoveEvent(&removeCaster, &removeTarget, effect->usUniqueID, false);
            }
        }
        else
        {
            effect->uiFlags &= ~0x40000u;
        }
    }
}
}   // namespace ns_ActiveEffect_UpdateEffect

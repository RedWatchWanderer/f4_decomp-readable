// Functions of shared/formulas/CombatFormulas in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "BSIntrusiveRefCounted.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "IKeywordFormBase.h"
#include "Setting.h"
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x14065f340
namespace ns_CombatFormulas_CalcWeaponAttacksPerSecond {
class ActorValueInfo;
class BGSImpactDataSet;
class BGSAimModel;
class BGSKeyword;
class BGSMaterialSwap;
class BGSSoundDescriptorForm;
class BGSZoomData;
class BGSEquipSlot;
class BGSProjectile;
class DestructibleObjectData;
class EnchantmentItem;
class TESAmmo;
class TESLevItem;
class SpellItem;
namespace BSResource { struct ID; }
namespace BGSTypedFormValuePair { union SharedVal; }
template<class T, class U> struct BSTTuple;
enum STAGGER_MAGNITUDE : int;
enum SOUND_LEVEL : int;
enum WEAPONHITBEHAVIOR : int;

namespace BGSMod {
namespace Template {
class Item;
class Items : public BaseFormComponent {
    BSTArray<Item*, BSTArrayHeapAllocator> uiUnknown08; // meaning unknown
};
}
}

class BGSPreviewTransform : public BaseFormComponent {
    void* uiUnknown08; // meaning unknown
};

class BGSSoundTagComponent : public BaseFormComponent {};
class TESObject : public TESForm {};

// Layout from the PC_PDB_2019 class data for 0x14003cdc0.
class TESBoundObject : public TESObject {
    struct BOUND_DATA {
        int16_t uiUnknown00; // meaning unknown
        int16_t uiUnknown02; // meaning unknown
        int16_t uiUnknown04; // meaning unknown
        int16_t uiUnknown06; // meaning unknown
        int16_t uiUnknown08; // meaning unknown
        int16_t uiUnknown0A; // meaning unknown
    };
    BOUND_DATA BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};

class BGSLocalizedString {
    BSFixedString uiUnknown00; // meaning unknown
};

class TESFullName : public BaseFormComponent {
    BGSLocalizedString uiUnknown08; // meaning unknown
};

class TESModel : public BaseFormComponent {
    BSFixedString cModel;
    BSResource::ID* pTexturesA;
    BSResource::ID* pMaterialsA;
    unsigned int* pAddonsA;
    unsigned char uiNumTextures;
    unsigned char uiNumTexturesSRGB;
    unsigned char uiNumAddons;
    unsigned char NumMaterials;
    unsigned char cFlags;
};

class BGSModelMaterialSwap : public TESModel {
    BGSMaterialSwap* uiUnknown30; // meaning unknown
    float uiUnknown38; // meaning unknown
};

class TESTexture : public BaseFormComponent {
    BSFixedString uiUnknown08; // meaning unknown
};

class TESIcon : public TESTexture {};

class TESEnchantableForm : public BaseFormComponent {
    EnchantmentItem* uiUnknown08; // meaning unknown
    uint32_t uiUnknown10; // meaning unknown
};

class BGSDestructibleObjectForm : public BaseFormComponent {
    DestructibleObjectData* pData;
};

class BGSEquipType : public BaseFormComponent {
    BGSEquipSlot* uiUnknown08; // meaning unknown
};

class BGSPreloadable : public BaseFormComponent {};

class BGSMessageIcon : public BaseFormComponent {
    TESIcon uiUnknown08; // meaning unknown
};

class BGSPickupPutdownSounds : public BaseFormComponent {
    BGSSoundDescriptorForm* uiUnknown08; // meaning unknown
    BGSSoundDescriptorForm* uiUnknown10; // meaning unknown
};

class BGSBlockBashData : public BaseFormComponent {
    BGSImpactDataSet* uiUnknown08; // meaning unknown
    void* uiUnknown10; // meaning unknown
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
    BGSKeyword** pKeywordsA;
    unsigned int uiNumKeywords;
};

class BGSLocalizedStringDL {
    unsigned int uiID;
};

class TESDescription : public BaseFormComponent {
    unsigned int uiFileOffset;
    unsigned int uiChunkOffset;
    BGSLocalizedStringDL DescriptionText;
};

class BGSInstanceNamingRulesForm : public BaseFormComponent {
    void* uiUnknown08; // meaning unknown
};

extern const float TESObjectWEAP_fDefaultFireSeconds;
extern const float TESObjectWEAP_fDefaultReloadSeconds;
extern SettingT<GameSettingCollection> fCombatRangedGunShotTime;
extern SettingT<GameSettingCollection> fCombatAttacksPerSecondMin;
extern SettingT<GameSettingCollection> fDispMeleeRoFHitsPerFile;
extern SettingT<GameSettingCollection> fDispRoFShotsPerFile;

class TESObjectWEAP;

class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
};

template<class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* apPtr) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&apPtr->uiRefCount)) == 0)
            delete apPtr;
    }
};

template<class T, template<class> class RefManager>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        T* pObject = pPtr;
        if (pObject)
            RefManager<T>::Release(pObject);
    }

    T* pPtr;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(const BGSObjectInstance& arOther);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

template<class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT(const BGSObjectInstanceT& arOther) : BGSObjectInstance(arOther) {}
};

// Bases and instance data from the PC_PDB_2019 class data for 0x14034ce10.
class TESObjectWEAP :
    public TESBoundObject,
    public TESFullName,
    public BGSModelMaterialSwap,
    public TESIcon,
    public TESEnchantableForm,
    public BGSDestructibleObjectForm,
    public BGSEquipType,
    public BGSPreloadable,
    public BGSMessageIcon,
    public BGSPickupPutdownSounds,
    public BGSBlockBashData,
    public BGSKeywordForm,
    public TESDescription,
    public BGSInstanceNamingRulesForm
{
public:
    struct RangedData {
        BGSProjectile* uiUnknown00; // meaning unknown
        float uiUnknown08; // meaning unknown
        float uiUnknown0C; // meaning unknown
        float uiUnknown10; // meaning unknown
        float uiUnknown14; // meaning unknown
        float uiUnknown18; // meaning unknown
        float uiUnknown1C; // meaning unknown
    };

    struct InstanceData : public TBO_InstanceData {
        BGSSoundDescriptorForm* pAttackSound;
        BGSSoundDescriptorForm* pAttackSound2D;
        BGSSoundDescriptorForm* pAttackLoop;
        BGSSoundDescriptorForm* pAttackFailSound;
        BGSSoundDescriptorForm* pIdleSound;
        BGSSoundDescriptorForm* pEquipSound;
        BGSSoundDescriptorForm* pUnEquipSound;
        BGSSoundDescriptorForm* pFastEquipSound;
        BGSBlockBashData* pBlockBashData;
        BGSImpactDataSet* pImpactDataSet;
        TESLevItem* pNPCAddAmmoList;
        TESAmmo* pAmmo;
        BGSEquipSlot* pEquipSlot;
        SpellItem* pEffect;
        BGSKeywordForm* pKeywords;
        BGSAimModel* pAimModel;
        BGSZoomData* pZoomData;
        RangedData* pRangedData;
        BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>* pEnchantments;
        BSTArray<BGSMaterialSwap *,BSTArrayHeapAllocator>* pMaterialSwapA;
        BSTArray<BSTTuple<TESForm *,BGSTypedFormValuePair::SharedVal>,BSTArrayHeapAllocator>* pDamageTypesA;
        BSTArray<BSTTuple<TESForm *,BGSTypedFormValuePair::SharedVal>,BSTArrayHeapAllocator>* pActorValuesA;
        float fAttackSeconds;
        float fReloadSpeed;
        float fSpeed;
        float fReach;
        float fMinRange;
        float fMaxRange;
        float fAttackDelaySec;
        float fDamageToWeaponMult;
        float fOutOfRangeDamageMult;
        float fSecondaryDamage;
        float fCriticalChargeBonus;
        float fWeight;
        float fSoundLevelMult;
        float fAttackActionPointCost;
        float fFullPowerSeconds;
        float fMinPowerPerShot;
        float fColorRemappingIndex;
        float fCriticalDamageMult;
        STAGGER_MAGNITUDE eStaggerValue;
        unsigned int uiValue;
        unsigned int uiFlags;
        SOUND_LEVEL eSoundLevel;
        WEAPONHITBEHAVIOR eHitBehavior;
        ActorValueInfo* pSkill;
        ActorValueInfo* pResistance;
        unsigned short usAmmoCapacity;
        unsigned short usAttackDamage;
        unsigned short usRank;
        unsigned char cAccuracyBonus;
        char eType;
    };

    struct Data : public InstanceData {};
    Data WeaponData;

    float GetBoltChargeTime(const InstanceData* apData) const;
    float GetFireTime(const InstanceData* apData) const;
};

BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon_CombatFormulas(TESForm* apActorForm);

class CombatFormulas {
public:
    static float CalcWeaponAttacksPerSecond(
        TESForm* apActorForm, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
};

// @f4-second-body 0x140359760
float TESObjectWEAP::GetBoltChargeTime(const InstanceData* apData) const
{
    float fBoltCharge;
    if (apData && apData->pRangedData)
        fBoltCharge = apData->pRangedData->uiUnknown1C;
    else if (WeaponData.pRangedData)
        fBoltCharge = WeaponData.pRangedData->uiUnknown1C;
    else
        fBoltCharge = 0.0f;
    return fBoltCharge / (apData ? apData->fSpeed : WeaponData.fSpeed);
}

// @f4-second-body 0x140663400
float TESObjectWEAP::GetFireTime(const InstanceData* apData) const
{
    float fFireSeconds = TESObjectWEAP_fDefaultFireSeconds;
    const RangedData* pRanged =
        apData && apData->pRangedData ? apData->pRangedData : WeaponData.pRangedData;
    if (pRanged)
        fFireSeconds = pRanged->uiUnknown08;
    return fFireSeconds / (apData ? apData->fSpeed : WeaponData.fSpeed);
}

// src: PC_PDB_2019 0x14065f340
float CombatFormulas::CalcWeaponAttacksPerSecond(
    TESForm* apActorForm, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
    const BGSObjectInstanceT<TESObjectWEAP> weapon(
        arWeapon.pObject ? arWeapon : GetUnarmedWeapon_CombatFormulas(apActorForm));
    const TESObjectWEAP* pWeapon = static_cast<const TESObjectWEAP*>(weapon.pObject);
    const TESObjectWEAP::InstanceData* pData =
        static_cast<const TESObjectWEAP::InstanceData*>(weapon.spInstanceData.pPtr);
    float fResult;
    const char eType = pWeapon->WeaponData.eType;
    const bool bUsesBurstTiming = eType == 7 || eType == 9;
    if (bUsesBurstTiming) {
        float fTime = (pData ? pData->fAttackSeconds : pWeapon->WeaponData.fAttackSeconds)
            / (pData ? pData->fSpeed : pWeapon->WeaponData.fSpeed);
        uint32_t uiBurst;
        if (pData ? static_cast<bool>((pData->uiFlags >> 3) & 1)
                  : static_cast<bool>((pWeapon->WeaponData.uiFlags >> 3) & 1))
            uiBurst = 1;
        else
            uiBurst = pData ? pData->usAmmoCapacity : pWeapon->WeaponData.usAmmoCapacity;
        uint32_t uiShots = 1;
        if (uiBurst > 1)
            uiShots = uiBurst;
        if (pData ? static_cast<bool>((pData->uiFlags >> 15) & 1)
                  : static_cast<bool>((pWeapon->WeaponData.uiFlags >> 15) & 1)) {
            fTime *= static_cast<float>(uiShots) / fDispRoFShotsPerFile.uValue.f;
        } else if (pData ? static_cast<bool>((pData->uiFlags >> 22) & 1)
                  : static_cast<bool>((pWeapon->WeaponData.uiFlags >> 22) & 1)) {
            const float fAttack = pData ? pData->fAttackSeconds : pWeapon->WeaponData.fAttackSeconds;
            fTime = (pWeapon->GetBoltChargeTime(pData) + fAttack) * static_cast<float>(uiBurst);
        } else {
            const float fAttackDelay = pData ? pData->fAttackDelaySec : pWeapon->WeaponData.fAttackDelaySec;
            const float fSpeed = pData ? pData->fSpeed : pWeapon->WeaponData.fSpeed;
            const float fFireTime = pWeapon->GetFireTime(pData);
            const float fAttackTime = fAttackDelay / fSpeed;
            float fDelay = fAttackTime > fFireTime ? fAttackTime : fFireTime;
            fDelay += fCombatRangedGunShotTime.uValue.f;
            if (fDelay >= fTime)
                fDelay = fTime;
            if (uiBurst != 0)
                fTime += static_cast<float>(uiBurst - 1) * fDelay;
            else
                fTime = fDelay;
        }
        fResult = 0.0f;
        float fReload;
        if (uiBurst != 0) {
            float fReloadSeconds = TESObjectWEAP_fDefaultReloadSeconds;
            const TESObjectWEAP::RangedData* pRanged =
                pData && pData->pRangedData ? pData->pRangedData : pWeapon->WeaponData.pRangedData;
            if (pRanged)
                fReloadSeconds = pRanged->uiUnknown18;
            fReload = fReloadSeconds / (pData ? pData->fReloadSpeed : pWeapon->WeaponData.fReloadSpeed);
        } else {
            fReload = 0.0f;
        }
        fTime += fReload;
        if (fTime > 0.0f)
            fResult = static_cast<float>(uiShots) / fTime;
    } else {
        float fTime = (pData ? pData->fAttackSeconds : pWeapon->WeaponData.fAttackSeconds)
            / (pData ? pData->fSpeed : pWeapon->WeaponData.fSpeed);
        if (static_cast<uint32_t>(eType + 1) <= 7
            && (pData ? static_cast<bool>((pData->uiFlags >> 15) & 1)
                      : static_cast<bool>((pWeapon->WeaponData.uiFlags >> 15) & 1)))
            fTime /= fDispMeleeRoFHitsPerFile.uValue.f;
        fResult = 0.0f;
        if (fTime > 0.0f)
            fResult = 1.0f / fTime;
    }
    return fResult > fCombatAttacksPerSecondMin.uValue.f ? fResult : fCombatAttacksPerSecondMin.uValue.f;
}
}   // namespace ns_CombatFormulas_CalcWeaponAttacksPerSecond

// @f4 0x140660010
namespace ns_CombatFormulas_CalcAttackStagger {
struct InstanceData
{
    virtual void unk00(uint32_t flags) = 0;
    long refCount;
    uint8_t unk0c[0xfc];
    int32_t unk108;
};

struct Object
{
    uint8_t unk00[0x1a];
    uint8_t formType;
    uint8_t unk1b[0x285];
    int32_t unk2a0;
};

struct Object3;

void BGSObjectInstance_ctor_BGSObjectInstance(Object3* dest, const Object3* src);
void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(Object3* dest, Object* form, InstanceData* data);

struct Object3
{
    Object3(const Object3& other) { BGSObjectInstance_ctor_BGSObjectInstance(this, &other); }
    Object3(Object* form, InstanceData* data) { BGSObjectInstance_ctor_TESForm_TBO_InstanceData(this, form, data); }
    ~Object3()
    {
        InstanceData* value = data;
        if (value)
        {
            long remaining = _InterlockedDecrement((long*)&value->refCount);
            if (remaining == 0)
                value->unk00(1);
        }
    }

    Object* form;
    InstanceData* data;
};

struct AttackData
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    long refCount;
    uint8_t unk0c[0x28];
    int32_t unk34;
};

struct Object2
{
    AttackData* ptr;
};

struct AttackDataRef
{
    AttackDataRef(const Object2& other)
    {
        AttackData* value = other.ptr;
        if (value)
            _InterlockedIncrement((long*)&value->refCount);
        ptr = value;
    }
    AttackDataRef() : ptr(0) {}
    AttackDataRef(const AttackDataRef& other)
    {
        AttackData* value = other.ptr;
        if (value)
            _InterlockedIncrement((long*)&value->refCount);
        ptr = value;
    }
    ~AttackDataRef()
    {
        AttackData* value = ptr;
        if (value)
        {
            long remaining = _InterlockedDecrement((long*)&value->refCount);
            if (remaining == 0)
                value->unk08();
        }
    }

    AttackData* ptr;
};

struct Object4
{
    uint64_t unk00;
};

struct Base
{
    uint8_t unk00[0x58];
};

struct Object5 : Base, Object4
{
};

const Object2& Actor_GetCurrentAttackData(const Object5* actor);
int32_t CombatFormulas_CalcStagger(Object4* victim, Object4* attacker, int32_t damage);

int32_t CombatFormulas_CalcAttackStagger(Object4* victim, Object4* attacker,
                      const Object3& weapon)
{
    Object* form = weapon.form;
    int32_t attackDamage = 0;

    Object3 instance =
        (form != 0 && form->formType == 0x2b)
        ? Object3(weapon)
        : Object3(0, 0);

    int32_t weaponDamage = instance.form
        ? (instance.data ? instance.data->unk108 : instance.form->unk2a0)
        : 0;

    AttackDataRef attack =
        (static_cast<Object5*>(victim) != 0)
        ? AttackDataRef(Actor_GetCurrentAttackData(static_cast<Object5*>(victim)))
        : AttackDataRef();

    if (attack.ptr)
        attackDamage = attack.ptr->unk34;

    return CombatFormulas_CalcStagger(victim, attacker, weaponDamage + attackDamage);
}
}   // namespace ns_CombatFormulas_CalcAttackStagger

// @f4 0x1406617f0
namespace ns_CombatFormulas_CalcWeaponPower {
struct TBO_InstanceData {
    virtual ~TBO_InstanceData();

    int32_t refCount;
    uint8_t pad0C[0xEC];
    float chargeTime;
    uint8_t padFC[0x14];
    uint32_t flags;
};

struct TESObjectWEAP {
    uint8_t pad00[0x290];
    float chargeTime;
    uint8_t pad294[0x14];
    uint32_t flags;
    uint8_t pad2AC[0x23];
    uint8_t weaponType;
};

struct BGSObjectInstance {
    TESObjectWEAP* object;
    TBO_InstanceData* instanceData;

    ~BGSObjectInstance() {
        TBO_InstanceData* ptr = instanceData;
        if (ptr && _InterlockedDecrement(reinterpret_cast<long*>(&ptr->refCount)) == 0) {
            delete ptr;
        }
    }

    float GetChargeTime() const {
        return instanceData ? instanceData->chargeTime : object->chargeTime;
    }

    bool HasChargingAttack() const {
        return (instanceData ? static_cast<uint8_t>((instanceData->flags >> 11) & 1)
                             : static_cast<uint8_t>((object->flags >> 11) & 1)) != 0;
    }
};

struct WeaponChargeState {
    uint8_t pad00[0x94];
    float chargeElapsedMs;
};

struct EquippedWeaponData {
    uint8_t pad00[0x20];
    WeaponChargeState* chargeState;
};

struct EquippedItem {
    uint8_t pad00[0x18];
    uint32_t equipIndex;
    uint8_t pad1C[0x04];
    EquippedWeaponData* data;
};

struct Actor;

struct CombatModeState {
    uint8_t pad00[0x40];
    int32_t mode;
};

extern CombatModeState* BSTSingletonSDMBase_pinstanceS_57;
extern Actor* TESObjectREFR_pPlayerRefr;
extern uint32_t BGSEquipIndex_DEFAULT;
extern void* pPlayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_85;

extern BGSObjectInstance BGSObjectInstance_ctor_BGSObjectInstance(const EquippedItem* equippedItem);
extern int32_t Actor_GetCurrentAmmoCount(void* manager, uint32_t actionId);
extern float PlayerControls_GetRightAttackLastHeldSeconds(void* controls);
extern float PlayerControls_GetRightAttackHeldSeconds(void* controls);
extern float CombatFormulas_CalcWeaponAnimationSpeed(void* manager, const BGSObjectInstance* instance, uint32_t equipIndex);
extern float CombatFormulas_CalcArrowPower(float heldTime, float maxTime);

// Computes the normalized weapon charge progress in [0.0, 1.0].  // src: reasoned name
float GetEquippedWeaponChargeProgress(const EquippedItem* equippedItem, const Actor* actor,
                                      bool useAltTimer) {
    float chargeProgress = 1.0f;
    BGSObjectInstance instance = BGSObjectInstance_ctor_BGSObjectInstance(equippedItem);

    if (instance.object &&
        (instance.object->weaponType == 7 || instance.GetChargeTime() > 0.0f) &&
        BSTSingletonSDMBase_pinstanceS_57->mode != 1) {
        float chargeTime = instance.GetChargeTime();
        if (actor == TESObjectREFR_pPlayerRefr && instance.HasChargingAttack()) {
            chargeProgress = 0.0f;
            if (Actor_GetCurrentAmmoCount(pPlayer_2, BGSEquipIndex_DEFAULT)) {
                float heldTime = useAltTimer ? PlayerControls_GetRightAttackLastHeldSeconds(BSTSingletonSDMBase_pinstanceS_85)
                                             : PlayerControls_GetRightAttackHeldSeconds(BSTSingletonSDMBase_pinstanceS_85);
                if (instance.object->weaponType == 7) {
                    float maxTime =
                        CombatFormulas_CalcWeaponAnimationSpeed(pPlayer_2, &instance, equippedItem->equipIndex);
                    chargeProgress = CombatFormulas_CalcArrowPower(heldTime, maxTime);
                } else if (chargeTime > 0.0f) {
                    chargeProgress = heldTime / chargeTime;
                }
            }
        } else {
            WeaponChargeState* chargeState = equippedItem->data->chargeState;
            if (chargeState && chargeTime > 0.0f) {
                chargeProgress = chargeState->chargeElapsedMs / (chargeTime * 1000.0f);
            }
        }
    }

    return (chargeProgress > 1.0f) ? 1.0f : (chargeProgress >= 0.0f ? chargeProgress : 0.0f);
}
}   // namespace ns_CombatFormulas_CalcWeaponPower

// @f4 0x140662120
namespace ns_GetUnarmedWeapon {
struct RefObject
{
    virtual void* Delete(uint32_t flags);
    volatile long refCount;     // 0x08
};

struct Handle;
void BGSObjectInstance_ctor_BGSObjectInstance(Handle* self, const Handle* source) throw();
void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(Handle* self, void* key, int flags) throw();

struct Handle
{
    Handle() throw() {}
    Handle(const Handle& other) throw() { BGSObjectInstance_ctor_BGSObjectInstance(this, &other); }
    Handle(void* key, int flags) throw() { BGSObjectInstance_ctor_TESForm_TBO_InstanceData(this, key, flags); }
    ~Handle() throw()
    {
        RefObject* p = second;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Delete(1);
    }

    void* first;                    // 0x00
    RefObject* second;    // 0x08
};

struct Source;
void Actor_GetUnarmedWeapon(Source* source, Handle* out) throw();
extern void* pDefaultUnarmedWeapon_2;

Handle GetUnarmedWeapon_CombatFormulas(Source* source)
{
    Handle local;
    Actor_GetUnarmedWeapon(source, &local);
    return local.first ? Handle(local) : Handle(pDefaultUnarmedWeapon_2, 0);
}
}   // namespace ns_GetUnarmedWeapon

// @f4 0x140662eb0
namespace ns_AIProcess_ForEachEquippedItem_lambda_54d8df1c {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        T& operator*() const { return *pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
        T* pEntry;
    };
    iterator begin() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size); }
};

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class TESForm {
public:
    uint8_t auiData00[0x1A];
    uint8_t ucFormType;  // +0x1A
};

class Unknown_Data {
public:
    uint8_t auiData00[0x3C];
    float fData3C;  // +0x3C
};

class EquippedWeaponData {
public:
    uint8_t auiData00[0x20];
    Unknown_Data* pData20;  // +0x20
};

class EquippedItem {
public:
    TESForm* pObject;
    uint8_t auiData08[0x18];
    EquippedWeaponData* pData;  // +0x20
};

struct Unknown_Lambda {
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        Unknown_Data* pData = arItem.pData->pData20;
        if (pData) {
            float& rfValue = ***pppfValue;
            rfValue = !(rfValue >= pData->fData3C) ? rfValue : pData->fData3C;
        }
        return BSContainer::kContinue;
    }

    float*** pppfValue;
};

class AIProcess {
public:
    BSSpinLock* GetEquippedItemArrayLock() const;
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* GetEquippedItemArray() const;

    template <class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;
};

// src: PC_PDB_2019 0x140662eb0
template <>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<Unknown_Lambda>(unsigned char aeFormType, const Unknown_Lambda& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    BSAutoLock<BSSpinLock> kAutoLock(GetEquippedItemArrayLock());
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* pArray = GetEquippedItemArray();
    if (pArray) {
        for (EquippedItem& rItem : *pArray) {
            if (rItem.pObject->ucFormType == aeFormType) {
                eResult = arFunctor(rItem);
                if (eResult != BSContainer::kContinue)
                    break;
            }
        }
    }
    return eResult;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_54d8df1c

// @f4 0x142a15160
namespace ns_init_bAutoAimBasedOnDistance {
// src: PC_PDB_2019 0x142a15160: bAutoAimBasedOnDistance. One definition, two functions: its dynamic initializer 0x142a15160 and its atexit
// destructor 0x142b92530.
SettingT<GameSettingCollection> bAutoAimBasedOnDistance("bAutoAimBasedOnDistance", false);
}   // namespace ns_init_bAutoAimBasedOnDistance

// @f4 0x142a15230
namespace ns_init_fAICombatNoAreaEffectAllyDistance {
// src: PC_PDB_2019 0x142a15230: fAICombatNoAreaEffectAllyDistance. One definition, two functions: its dynamic initializer 0x142a15230 and its atexit
// destructor 0x142b925b0.
SettingT<GameSettingCollection> fAICombatNoAreaEffectAllyDistance("fAICombatNoAreaEffectAllyDistance", 350.0f);
}   // namespace ns_init_fAICombatNoAreaEffectAllyDistance

// @f4 0x142a15380
namespace ns_init_fAICombatTargetUnreachablePriorityMult {
// src: PC_PDB_2019 0x142a15380: fAICombatTargetUnreachablePriorityMult. One definition, two functions: its dynamic initializer 0x142a15380 and its atexit
// destructor 0x142b92670.
SettingT<GameSettingCollection> fAICombatTargetUnreachablePriorityMult("fAICombatTargetUnreachablePriorityMult", 0.25f);
}   // namespace ns_init_fAICombatTargetUnreachablePriorityMult

// @f4 0x142a153f0
namespace ns_init_fAICombatUnreachableTargetPriorityMult {
// src: PC_PDB_2019 0x142a153f0: fAICombatUnreachableTargetPriorityMult. One definition, two functions: its dynamic initializer 0x142a153f0 and its atexit
// destructor 0x142b926b0.
SettingT<GameSettingCollection> fAICombatUnreachableTargetPriorityMult("fAICombatUnreachableTargetPriorityMult", 0.9f);
}   // namespace ns_init_fAICombatUnreachableTargetPriorityMult

// @f4 0x142a15460
namespace ns_init_fAIDodgeDecisionBase {
// src: PC_PDB_2019 0x142a15460: fAIDodgeDecisionBase. One definition, two functions: its dynamic initializer 0x142a15460 and its atexit
// destructor 0x142b926f0.
SettingT<GameSettingCollection> fAIDodgeDecisionBase("fAIDodgeDecisionBase", 10.0f);
}   // namespace ns_init_fAIDodgeDecisionBase

// @f4 0x142a154d0
namespace ns_init_fAIDodgeFavorLeftRightMult {
// src: PC_PDB_2019 0x142a154d0: fAIDodgeFavorLeftRightMult. One definition, two functions: its dynamic initializer 0x142a154d0 and its atexit
// destructor 0x142b92730.
SettingT<GameSettingCollection> fAIDodgeFavorLeftRightMult("fAIDodgeFavorLeftRightMult", 2.0f);
}   // namespace ns_init_fAIDodgeFavorLeftRightMult

// @f4 0x142a15700
namespace ns_init_fAIFaceTargetAnimationAngle {
// src: PC_PDB_2019 0x142a15700: fAIFaceTargetAnimationAngle. One definition, two functions: its dynamic initializer 0x142a15700 and its atexit
// destructor 0x142b92870.
SettingT<GameSettingCollection> fAIFaceTargetAnimationAngle("fAIFaceTargetAnimationAngle", 35.0f);
}   // namespace ns_init_fAIFaceTargetAnimationAngle

// @f4 0x142a15770
namespace ns_init_fAIFleeConfBase {
// src: PC_PDB_2019 0x142a15770: fAIFleeConfBase. One definition, two functions: its dynamic initializer 0x142a15770 and its atexit
// destructor 0x142b928b0.
SettingT<GameSettingCollection> fAIFleeConfBase("fAIFleeConfBase", 40.0f);
}   // namespace ns_init_fAIFleeConfBase

// @f4 0x142a157e0
namespace ns_init_fAIFleeConfMult {
// src: PC_PDB_2019 0x142a157e0: fAIFleeConfMult. One definition, two functions: its dynamic initializer 0x142a157e0 and its atexit
// destructor 0x142b928f0.
SettingT<GameSettingCollection> fAIFleeConfMult("fAIFleeConfMult", -0.5f);
}   // namespace ns_init_fAIFleeConfMult

// @f4 0x142a15850
namespace ns_init_fAIFleeHealthMult {
// src: PC_PDB_2019 0x142a15850: fAIFleeHealthMult. One definition, two functions: its dynamic initializer 0x142a15850 and its atexit
// destructor 0x142b92930.
SettingT<GameSettingCollection> fAIFleeHealthMult("fAIFleeHealthMult", 20.0f);
}   // namespace ns_init_fAIFleeHealthMult

// @f4 0x142a158c0
namespace ns_init_fAIFleeSuccessTimeout {
// src: PC_PDB_2019 0x142a158c0: fAIFleeSuccessTimeout. One definition, two functions: its dynamic initializer 0x142a158c0 and its atexit
// destructor 0x142b92970.
SettingT<GameSettingCollection> fAIFleeSuccessTimeout("fAIFleeSuccessTimeout", 120.0f);
}   // namespace ns_init_fAIFleeSuccessTimeout

// @f4 0x142a15930
namespace ns_init_fAIMagicSpellMult {
// src: PC_PDB_2019 0x142a15930: fAIMagicSpellMult. One definition, two functions: its dynamic initializer 0x142a15930 and its atexit
// destructor 0x142b929b0.
SettingT<GameSettingCollection> fAIMagicSpellMult("fAIMagicSpellMult", 3.0f);
}   // namespace ns_init_fAIMagicSpellMult

// @f4 0x142a159a0
namespace ns_init_fAIMagicTimer {
// src: PC_PDB_2019 0x142a159a0: fAIMagicTimer. One definition, two functions: its dynamic initializer 0x142a159a0 and its atexit
// destructor 0x142b929f0.
SettingT<GameSettingCollection> fAIMagicTimer("fAIMagicTimer", 3.0f);
}   // namespace ns_init_fAIMagicTimer

// @f4 0x142a15af0
namespace ns_init_fAIMeleeWeaponMult {
// src: PC_PDB_2019 0x142a15af0: fAIMeleeWeaponMult. One definition, two functions: its dynamic initializer 0x142a15af0 and its atexit
// destructor 0x142b92ab0.
SettingT<GameSettingCollection> fAIMeleeWeaponMult("fAIMeleeWeaponMult", 2.0f);
}   // namespace ns_init_fAIMeleeWeaponMult

// @f4 0x142a15b60
namespace ns_init_fAIPowerAttackCreatureChance {
// src: PC_PDB_2019 0x142a15b60: fAIPowerAttackCreatureChance. One definition, two functions: its dynamic initializer 0x142a15b60 and its atexit
// destructor 0x142b92af0.
SettingT<GameSettingCollection> fAIPowerAttackCreatureChance("fAIPowerAttackCreatureChance", 75.0f);
}   // namespace ns_init_fAIPowerAttackCreatureChance

// @f4 0x142a15bd0
namespace ns_init_fAIPowerAttackKnockdownBonus {
// src: PC_PDB_2019 0x142a15bd0: fAIPowerAttackKnockdownBonus. One definition, two functions: its dynamic initializer 0x142a15bd0 and its atexit
// destructor 0x142b92b30.
SettingT<GameSettingCollection> fAIPowerAttackKnockdownBonus("fAIPowerAttackKnockdownBonus", 15.0f);
}   // namespace ns_init_fAIPowerAttackKnockdownBonus

// @f4 0x142a15c40
namespace ns_init_fAIPowerAttackNPCChance {
// src: PC_PDB_2019 0x142a15c40: fAIPowerAttackNPCChance. One definition, two functions: its dynamic initializer 0x142a15c40 and its atexit
// destructor 0x142b92b70.
SettingT<GameSettingCollection> fAIPowerAttackNPCChance("fAIPowerAttackNPCChance", 20.0f);
}   // namespace ns_init_fAIPowerAttackNPCChance

// @f4 0x142a15cb0
namespace ns_init_fAIPowerAttackRecoilBonus {
// src: PC_PDB_2019 0x142a15cb0: fAIPowerAttackRecoilBonus. One definition, two functions: its dynamic initializer 0x142a15cb0 and its atexit
// destructor 0x142b92bb0.
SettingT<GameSettingCollection> fAIPowerAttackRecoilBonus("fAIPowerAttackRecoilBonus", 10.0f);
}   // namespace ns_init_fAIPowerAttackRecoilBonus

// @f4 0x142a15d90
namespace ns_init_fAIRangedWeaponMult {
// src: PC_PDB_2019 0x142a15d90: fAIRangedWeaponMult. One definition, two functions: its dynamic initializer 0x142a15d90 and its atexit
// destructor 0x142b92c30.
SettingT<GameSettingCollection> fAIRangedWeaponMult("fAIRangedWeaponMult", 5.0f);
}   // namespace ns_init_fAIRangedWeaponMult

// @f4 0x142a15e70
namespace ns_init_fActionPointsAttackWeaponBase {
// src: PC_PDB_2019 0x142a15e70: fActionPointsAttackWeaponBase. One definition, two functions: its dynamic initializer 0x142a15e70 and its atexit
// destructor 0x142b92cb0.
SettingT<GameSettingCollection> fActionPointsAttackWeaponBase("fActionPointsAttackWeaponBase", 7.0f);
}   // namespace ns_init_fActionPointsAttackWeaponBase

// @f4 0x142a15ee0
namespace ns_init_fActionPointsAttackWeaponMult {
// src: PC_PDB_2019 0x142a15ee0: fActionPointsAttackWeaponMult. One definition, two functions: its dynamic initializer 0x142a15ee0 and its atexit
// destructor 0x142b92cf0.
SettingT<GameSettingCollection> fActionPointsAttackWeaponMult("fActionPointsAttackWeaponMult", 0.1f);
}   // namespace ns_init_fActionPointsAttackWeaponMult

// @f4 0x142a161f0
namespace ns_init_fAimCrippleWobbleIronSightMult {
// src: PC_PDB_2019 0x142a161f0: fAimCrippleWobbleIronSightMult. One definition, two functions: its dynamic initializer 0x142a161f0 and its atexit
// destructor 0x142b92eb0.
SettingT<GameSettingCollection> fAimCrippleWobbleIronSightMult("fAimCrippleWobbleIronSightMult", 1.0f);
}   // namespace ns_init_fAimCrippleWobbleIronSightMult

// @f4 0x142a16260
namespace ns_init_fAimCrippleWobbleMultipleLimbs {
// src: PC_PDB_2019 0x142a16260: fAimCrippleWobbleMultipleLimbs. One definition, two functions: its dynamic initializer 0x142a16260 and its atexit
// destructor 0x142b92ef0.
SettingT<GameSettingCollection> fAimCrippleWobbleMultipleLimbs("fAimCrippleWobbleMultipleLimbs", 1.0f);
}   // namespace ns_init_fAimCrippleWobbleMultipleLimbs

// @f4 0x142a16340
namespace ns_init_fAimCrippleWobbleSingleLimb {
// src: PC_PDB_2019 0x142a16340: fAimCrippleWobbleSingleLimb. One definition, two functions: its dynamic initializer 0x142a16340 and its atexit
// destructor 0x142b92f70.
SettingT<GameSettingCollection> fAimCrippleWobbleSingleLimb("fAimCrippleWobbleSingleLimb", 0.5f);
}   // namespace ns_init_fAimCrippleWobbleSingleLimb

// @f4 0x142a16500
namespace ns_init_fAimModelMaxConeMultipleCrippledLimbMult {
// src: PC_PDB_2019 0x142a16500: fAimModelMaxConeMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16500 and its atexit
// destructor 0x142b93070.
SettingT<GameSettingCollection> fAimModelMaxConeMultipleCrippledLimbMult("fAimModelMaxConeMultipleCrippledLimbMult", 3.0f);
}   // namespace ns_init_fAimModelMaxConeMultipleCrippledLimbMult

// @f4 0x142a165e0
namespace ns_init_fAimModelMinConeMultipleCrippledLimbMult {
// src: PC_PDB_2019 0x142a165e0: fAimModelMinConeMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a165e0 and its atexit
// destructor 0x142b930f0.
SettingT<GameSettingCollection> fAimModelMinConeMultipleCrippledLimbMult("fAimModelMinConeMultipleCrippledLimbMult", 3.0f);
}   // namespace ns_init_fAimModelMinConeMultipleCrippledLimbMult

// @f4 0x142a16650
namespace ns_init_fAimModelMinConeSingleCrippledLimbMult {
// src: PC_PDB_2019 0x142a16650: fAimModelMinConeSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16650 and its atexit
// destructor 0x142b93130.
SettingT<GameSettingCollection> fAimModelMinConeSingleCrippledLimbMult("fAimModelMinConeSingleCrippledLimbMult", 2.0f);
}   // namespace ns_init_fAimModelMinConeSingleCrippledLimbMult

// @f4 0x142a166c0
namespace ns_init_fAimModelPlayerMovementIronSightsConeMult {
// src: PC_PDB_2019 0x142a166c0: fAimModelPlayerMovementIronSightsConeMult. One definition, two functions: its dynamic initializer 0x142a166c0 and its atexit
// destructor 0x142b93170.
SettingT<GameSettingCollection> fAimModelPlayerMovementIronSightsConeMult("fAimModelPlayerMovementIronSightsConeMult", 0.0f);
}   // namespace ns_init_fAimModelPlayerMovementIronSightsConeMult

// @f4 0x142a16730
namespace ns_init_fAimModelRecoilArcDegMultipleCrippledLimbMult {
// src: PC_PDB_2019 0x142a16730: fAimModelRecoilArcDegMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16730 and its atexit
// destructor 0x142b931b0.
SettingT<GameSettingCollection> fAimModelRecoilArcDegMultipleCrippledLimbMult("fAimModelRecoilArcDegMultipleCrippledLimbMult", 3.0f);
}   // namespace ns_init_fAimModelRecoilArcDegMultipleCrippledLimbMult

// @f4 0x142a167a0
namespace ns_init_fAimModelRecoilArcDegSingleCrippledLimbMult {
// src: PC_PDB_2019 0x142a167a0: fAimModelRecoilArcDegSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a167a0 and its atexit
// destructor 0x142b931f0.
SettingT<GameSettingCollection> fAimModelRecoilArcDegSingleCrippledLimbMult("fAimModelRecoilArcDegSingleCrippledLimbMult", 2.0f);
}   // namespace ns_init_fAimModelRecoilArcDegSingleCrippledLimbMult

// @f4 0x142a16810
namespace ns_init_fAimModelRecoilMaxDegMultipleCrippledLimbMult {
// src: PC_PDB_2019 0x142a16810: fAimModelRecoilMaxDegMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16810 and its atexit
// destructor 0x142b93230.
SettingT<GameSettingCollection> fAimModelRecoilMaxDegMultipleCrippledLimbMult("fAimModelRecoilMaxDegMultipleCrippledLimbMult", 3.0f);
}   // namespace ns_init_fAimModelRecoilMaxDegMultipleCrippledLimbMult

// @f4 0x142a16880
namespace ns_init_fAimModelRecoilMaxDegSingleCrippledLimbMult {
// src: PC_PDB_2019 0x142a16880: fAimModelRecoilMaxDegSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16880 and its atexit
// destructor 0x142b93270.
SettingT<GameSettingCollection> fAimModelRecoilMaxDegSingleCrippledLimbMult("fAimModelRecoilMaxDegSingleCrippledLimbMult", 2.0f);
}   // namespace ns_init_fAimModelRecoilMaxDegSingleCrippledLimbMult

// @f4 0x142a168f0
namespace ns_init_fAimModelRecoilMinDegMultipleCrippledLimbMult {
// src: PC_PDB_2019 0x142a168f0: fAimModelRecoilMinDegMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a168f0 and its atexit
// destructor 0x142b932b0.
SettingT<GameSettingCollection> fAimModelRecoilMinDegMultipleCrippledLimbMult("fAimModelRecoilMinDegMultipleCrippledLimbMult", 3.0f);
}   // namespace ns_init_fAimModelRecoilMinDegMultipleCrippledLimbMult

// @f4 0x142a16960
namespace ns_init_fAimModelRecoilMinDegSingleCrippledLimbMult {
// src: PC_PDB_2019 0x142a16960: fAimModelRecoilMinDegSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16960 and its atexit
// destructor 0x142b932f0.
SettingT<GameSettingCollection> fAimModelRecoilMinDegSingleCrippledLimbMult("fAimModelRecoilMinDegSingleCrippledLimbMult", 2.0f);
}   // namespace ns_init_fAimModelRecoilMinDegSingleCrippledLimbMult

// @f4 0x142a169d0
namespace ns_init_fAimStabilityCrippledArmPenalty {
// src: PC_PDB_2019 0x142a169d0: fAimStabilityCrippledArmPenalty. One definition, two functions: its dynamic initializer 0x142a169d0 and its atexit
// destructor 0x142b93330.
SettingT<GameSettingCollection> fAimStabilityCrippledArmPenalty("fAimStabilityCrippledArmPenalty", -0.2f);
}   // namespace ns_init_fAimStabilityCrippledArmPenalty

// @f4 0x142a16a40
namespace ns_init_fAimStabilityCrouchedScopeMult {
// src: PC_PDB_2019 0x142a16a40: fAimStabilityCrouchedScopeMult. One definition, two functions: its dynamic initializer 0x142a16a40 and its atexit
// destructor 0x142b93370.
SettingT<GameSettingCollection> fAimStabilityCrouchedScopeMult("fAimStabilityCrouchedScopeMult", 1.0f);
}   // namespace ns_init_fAimStabilityCrouchedScopeMult

// @f4 0x142a16ab0
namespace ns_init_fAimStabilityHoldBreathSpeed {
// src: PC_PDB_2019 0x142a16ab0: fAimStabilityHoldBreathSpeed. One definition, two functions: its dynamic initializer 0x142a16ab0 and its atexit
// destructor 0x142b933b0.
SettingT<GameSettingCollection> fAimStabilityHoldBreathSpeed("fAimStabilityHoldBreathSpeed", 1.33f);
}   // namespace ns_init_fAimStabilityHoldBreathSpeed

// @f4 0x142a17da0
namespace ns_init_fBlockWeaponBase {
// src: PC_PDB_2019 0x142a17da0: fBlockWeaponBase. One definition, two functions: its dynamic initializer 0x142a17da0 and its atexit
// destructor 0x142b93e70.
SettingT<GameSettingCollection> fBlockWeaponBase("fBlockWeaponBase", 0.05f);
}   // namespace ns_init_fBlockWeaponBase

// @f4 0x142a180b0
namespace ns_init_fBloodSplatterFadeStart {
// src: PC_PDB_2019 0x142a180b0: fBloodSplatterFadeStart. One definition, two functions: its dynamic initializer 0x142a180b0 and its atexit
// destructor 0x142b94030.
SettingT<GameSettingCollection> fBloodSplatterFadeStart("fBloodSplatterFadeStart", 0.8f);
}   // namespace ns_init_fBloodSplatterFadeStart

// @f4 0x142a18120
namespace ns_init_fBloodSplatterFlareMult {
// src: PC_PDB_2019 0x142a18120: fBloodSplatterFlareMult. One definition, two functions: its dynamic initializer 0x142a18120 and its atexit
// destructor 0x142b94070.
SettingT<GameSettingCollection> fBloodSplatterFlareMult("fBloodSplatterFlareMult", 1.0f);
}   // namespace ns_init_fBloodSplatterFlareMult

// @f4 0x142a18190
namespace ns_init_fBloodSplatterFlareOffsetScale {
// src: PC_PDB_2019 0x142a18190: fBloodSplatterFlareOffsetScale. One definition, two functions: its dynamic initializer 0x142a18190 and its atexit
// destructor 0x142b940b0.
SettingT<GameSettingCollection> fBloodSplatterFlareOffsetScale("fBloodSplatterFlareOffsetScale", 0.43f);
}   // namespace ns_init_fBloodSplatterFlareOffsetScale

// @f4 0x142a18200
namespace ns_init_fBloodSplatterFlareSize {
// src: PC_PDB_2019 0x142a18200: fBloodSplatterFlareSize. One definition, two functions: its dynamic initializer 0x142a18200 and its atexit
// destructor 0x142b940f0.
SettingT<GameSettingCollection> fBloodSplatterFlareSize("fBloodSplatterFlareSize", 0.065f);
}   // namespace ns_init_fBloodSplatterFlareSize

// @f4 0x142a18270
namespace ns_init_fBloodSplatterMaxOpacity2 {
// src: PC_PDB_2019 0x142a18270: fBloodSplatterMaxOpacity2. One definition, two functions: its dynamic initializer 0x142a18270 and its atexit
// destructor 0x142b94130.
SettingT<GameSettingCollection> fBloodSplatterMaxOpacity2("fBloodSplatterMaxOpacity2", 1.0f);
}   // namespace ns_init_fBloodSplatterMaxOpacity2

// @f4 0x142a182e0
namespace ns_init_fBloodSplatterMaxOpacity {
// src: PC_PDB_2019 0x142a182e0: fBloodSplatterMaxOpacity. One definition, two functions: its dynamic initializer 0x142a182e0 and its atexit
// destructor 0x142b94170.
SettingT<GameSettingCollection> fBloodSplatterMaxOpacity("fBloodSplatterMaxOpacity", 1.0f);
}   // namespace ns_init_fBloodSplatterMaxOpacity

// @f4 0x142a18350
namespace ns_init_fBloodSplatterMaxSize {
// src: PC_PDB_2019 0x142a18350: fBloodSplatterMaxSize. One definition, two functions: its dynamic initializer 0x142a18350 and its atexit
// destructor 0x142b941b0.
SettingT<GameSettingCollection> fBloodSplatterMaxSize("fBloodSplatterMaxSize", 0.125f);
}   // namespace ns_init_fBloodSplatterMaxSize

// @f4 0x142a183c0
namespace ns_init_fBloodSplatterMinOpacity2 {
// src: PC_PDB_2019 0x142a183c0: fBloodSplatterMinOpacity2. One definition, two functions: its dynamic initializer 0x142a183c0 and its atexit
// destructor 0x142b941f0.
SettingT<GameSettingCollection> fBloodSplatterMinOpacity2("fBloodSplatterMinOpacity2", 0.1f);
}   // namespace ns_init_fBloodSplatterMinOpacity2

// @f4 0x142a18430
namespace ns_init_fBloodSplatterMinOpacity {
// src: PC_PDB_2019 0x142a18430: fBloodSplatterMinOpacity. One definition, two functions: its dynamic initializer 0x142a18430 and its atexit
// destructor 0x142b94230.
SettingT<GameSettingCollection> fBloodSplatterMinOpacity("fBloodSplatterMinOpacity", 0.1f);
}   // namespace ns_init_fBloodSplatterMinOpacity

// @f4 0x142a184a0
namespace ns_init_fBloodSplatterMinSize {
// src: PC_PDB_2019 0x142a184a0: fBloodSplatterMinSize. One definition, two functions: its dynamic initializer 0x142a184a0 and its atexit
// destructor 0x142b94270.
SettingT<GameSettingCollection> fBloodSplatterMinSize("fBloodSplatterMinSize", 0.025f);
}   // namespace ns_init_fBloodSplatterMinSize

// @f4 0x142a18510
namespace ns_init_fBloodSplatterOpacityChance {
// src: PC_PDB_2019 0x142a18510: fBloodSplatterOpacityChance. One definition, two functions: its dynamic initializer 0x142a18510 and its atexit
// destructor 0x142b942b0.
SettingT<GameSettingCollection> fBloodSplatterOpacityChance("fBloodSplatterOpacityChance", 0.8f);
}   // namespace ns_init_fBloodSplatterOpacityChance

// @f4 0x142a18580
namespace ns_init_fBowDrawTime {
// src: PC_PDB_2019 0x142a18580: fBowDrawTime. One definition, two functions: its dynamic initializer 0x142a18580 and its atexit
// destructor 0x142b942f0.
SettingT<GameSettingCollection> fBowDrawTime("fBowDrawTime", 1.6667f);
}   // namespace ns_init_fBowDrawTime

// @f4 0x142a18740
namespace ns_init_fCombatAccuracyGroupMultMax {
// src: PC_PDB_2019 0x142a18740: fCombatAccuracyGroupMultMax. One definition, two functions: its dynamic initializer 0x142a18740 and its atexit
// destructor 0x142b943f0.
SettingT<GameSettingCollection> fCombatAccuracyGroupMultMax("fCombatAccuracyGroupMultMax", 1.0f);
}   // namespace ns_init_fCombatAccuracyGroupMultMax

// @f4 0x142a18820
namespace ns_init_fCombatAccuracyTargetLostMult {
// src: PC_PDB_2019 0x142a18820: fCombatAccuracyTargetLostMult. One definition, two functions: its dynamic initializer 0x142a18820 and its atexit
// destructor 0x142b94470.
SettingT<GameSettingCollection> fCombatAccuracyTargetLostMult("fCombatAccuracyTargetLostMult", 0.0f);
}   // namespace ns_init_fCombatAccuracyTargetLostMult

// @f4 0x142a18890
namespace ns_init_fCombatActiveCombatantAttackRangeDistance {
// src: PC_PDB_2019 0x142a18890: fCombatActiveCombatantAttackRangeDistance. One definition, two functions: its dynamic initializer 0x142a18890 and its atexit
// destructor 0x142b944b0.
SettingT<GameSettingCollection> fCombatActiveCombatantAttackRangeDistance("fCombatActiveCombatantAttackRangeDistance", 512.0f);
}   // namespace ns_init_fCombatActiveCombatantAttackRangeDistance

// @f4 0x142a18900
namespace ns_init_fCombatActiveCombatantLastSeenTime {
// src: PC_PDB_2019 0x142a18900: fCombatActiveCombatantLastSeenTime. One definition, two functions: its dynamic initializer 0x142a18900 and its atexit
// destructor 0x142b944f0.
SettingT<GameSettingCollection> fCombatActiveCombatantLastSeenTime("fCombatActiveCombatantLastSeenTime", 5.0f);
}   // namespace ns_init_fCombatActiveCombatantLastSeenTime

// @f4 0x142a18970
namespace ns_init_fCombatAdvanceNormalAttackChance {
// src: PC_PDB_2019 0x142a18970: fCombatAdvanceNormalAttackChance. One definition, two functions: its dynamic initializer 0x142a18970 and its atexit
// destructor 0x142b94530.
SettingT<GameSettingCollection> fCombatAdvanceNormalAttackChance("fCombatAdvanceNormalAttackChance", 0.0f);
}   // namespace ns_init_fCombatAdvanceNormalAttackChance

// @f4 0x142a189e0
namespace ns_init_fCombatAttacksPerSecondMin {
// src: PC_PDB_2019 0x142a189e0: fCombatAttacksPerSecondMin. One definition, two functions: its dynamic initializer 0x142a189e0 and its atexit
// destructor 0x142b94570.
SettingT<GameSettingCollection> fCombatAttacksPerSecondMin("fCombatAttacksPerSecondMin", 0.001f);
}   // namespace ns_init_fCombatAttacksPerSecondMin

// @f4 0x142a18a50
namespace ns_init_fCombatAvoidThreatsChance {
// src: PC_PDB_2019 0x142a18a50: fCombatAvoidThreatsChance. One definition, two functions: its dynamic initializer 0x142a18a50 and its atexit
// destructor 0x142b945b0.
SettingT<GameSettingCollection> fCombatAvoidThreatsChance("fCombatAvoidThreatsChance", 0.5f);
}   // namespace ns_init_fCombatAvoidThreatsChance

// @f4 0x142a18ac0
namespace ns_init_fCombatBashReach {
// src: PC_PDB_2019 0x142a18ac0: fCombatBashReach. One definition, two functions: its dynamic initializer 0x142a18ac0 and its atexit
// destructor 0x142b945f0.
SettingT<GameSettingCollection> fCombatBashReach("fCombatBashReach", 128.0f);
}   // namespace ns_init_fCombatBashReach

// @f4 0x142a18ba0
namespace ns_init_fCombatBoundWeaponDPSBonus {
// src: PC_PDB_2019 0x142a18ba0: fCombatBoundWeaponDPSBonus. One definition, two functions: its dynamic initializer 0x142a18ba0 and its atexit
// destructor 0x142b94670.
SettingT<GameSettingCollection> fCombatBoundWeaponDPSBonus("fCombatBoundWeaponDPSBonus", 100000.0f);
}   // namespace ns_init_fCombatBoundWeaponDPSBonus

// @f4 0x142a18c10
namespace ns_init_fCombatBuffMaxTimer {
// src: PC_PDB_2019 0x142a18c10: fCombatBuffMaxTimer. One definition, two functions: its dynamic initializer 0x142a18c10 and its atexit
// destructor 0x142b946b0.
SettingT<GameSettingCollection> fCombatBuffMaxTimer("fCombatBuffMaxTimer", 6.0f);
}   // namespace ns_init_fCombatBuffMaxTimer

// @f4 0x142a18c80
namespace ns_init_fCombatBuffStandoffTimer {
// src: PC_PDB_2019 0x142a18c80: fCombatBuffStandoffTimer. One definition, two functions: its dynamic initializer 0x142a18c80 and its atexit
// destructor 0x142b946f0.
SettingT<GameSettingCollection> fCombatBuffStandoffTimer("fCombatBuffStandoffTimer", 3.0f);
}   // namespace ns_init_fCombatBuffStandoffTimer

// @f4 0x142a18f20
namespace ns_init_fCombatCurrentWeaponAbsoluteMaxRangeMult {
// src: PC_PDB_2019 0x142a18f20: fCombatCurrentWeaponAbsoluteMaxRangeMult. One definition, two functions: its dynamic initializer 0x142a18f20 and its atexit
// destructor 0x142b94870.
SettingT<GameSettingCollection> fCombatCurrentWeaponAbsoluteMaxRangeMult("fCombatCurrentWeaponAbsoluteMaxRangeMult", 1.5f);
}   // namespace ns_init_fCombatCurrentWeaponAbsoluteMaxRangeMult

// @f4 0x142a190e0
namespace ns_init_fCombatDamageMeleeCrippledSingleMult {
// src: PC_PDB_2019 0x142a190e0: fCombatDamageMeleeCrippledSingleMult. One definition, two functions: its dynamic initializer 0x142a190e0 and its atexit
// destructor 0x142b94970.
SettingT<GameSettingCollection> fCombatDamageMeleeCrippledSingleMult("fCombatDamageMeleeCrippledSingleMult", 0.67f);
}   // namespace ns_init_fCombatDamageMeleeCrippledSingleMult

// @f4 0x142a19150
namespace ns_init_fCombatDamageScale {
// src: PC_PDB_2019 0x142a19150: fCombatDamageScale. One definition, two functions: its dynamic initializer 0x142a19150 and its atexit
// destructor 0x142b949b0.
SettingT<GameSettingCollection> fCombatDamageScale("fCombatDamageScale", 0.5f);
}   // namespace ns_init_fCombatDamageScale

// @f4 0x142a191c0
namespace ns_init_fCombatDeadActorHitConeMult {
// src: PC_PDB_2019 0x142a191c0: fCombatDeadActorHitConeMult. One definition, two functions: its dynamic initializer 0x142a191c0 and its atexit
// destructor 0x142b949f0.
SettingT<GameSettingCollection> fCombatDeadActorHitConeMult("fCombatDeadActorHitConeMult", 2.0f);
}   // namespace ns_init_fCombatDeadActorHitConeMult

// @f4 0x142a19230
namespace ns_init_fCombatDetectionDialogueGlobalElapsedTime {
// src: PC_PDB_2019 0x142a19230: fCombatDetectionDialogueGlobalElapsedTime. One definition, two functions: its dynamic initializer 0x142a19230 and its atexit
// destructor 0x142b94a30.
SettingT<GameSettingCollection> fCombatDetectionDialogueGlobalElapsedTime("fCombatDetectionDialogueGlobalElapsedTime", 1.0f);
}   // namespace ns_init_fCombatDetectionDialogueGlobalElapsedTime

// @f4 0x142a192a0
namespace ns_init_fCombatDetectionDialogueIdleMaxElapsedTime {
// src: PC_PDB_2019 0x142a192a0: fCombatDetectionDialogueIdleMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a192a0 and its atexit
// destructor 0x142b94a70.
SettingT<GameSettingCollection> fCombatDetectionDialogueIdleMaxElapsedTime("fCombatDetectionDialogueIdleMaxElapsedTime", 10.0f);
}   // namespace ns_init_fCombatDetectionDialogueIdleMaxElapsedTime

// @f4 0x142a19310
namespace ns_init_fCombatDetectionDialogueIdleMinElapsedTime {
// src: PC_PDB_2019 0x142a19310: fCombatDetectionDialogueIdleMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19310 and its atexit
// destructor 0x142b94ab0.
SettingT<GameSettingCollection> fCombatDetectionDialogueIdleMinElapsedTime("fCombatDetectionDialogueIdleMinElapsedTime", 3.0f);
}   // namespace ns_init_fCombatDetectionDialogueIdleMinElapsedTime

// @f4 0x142a194d0
namespace ns_init_fCombatDialogueAllyKilledDistanceMult {
// src: PC_PDB_2019 0x142a194d0: fCombatDialogueAllyKilledDistanceMult. One definition, two functions: its dynamic initializer 0x142a194d0 and its atexit
// destructor 0x142b94bb0.
SettingT<GameSettingCollection> fCombatDialogueAllyKilledDistanceMult("fCombatDialogueAllyKilledDistanceMult", 0.75f);
}   // namespace ns_init_fCombatDialogueAllyKilledDistanceMult

// @f4 0x142a19620
namespace ns_init_fCombatDialogueAttackDistanceMult {
// src: PC_PDB_2019 0x142a19620: fCombatDialogueAttackDistanceMult. One definition, two functions: its dynamic initializer 0x142a19620 and its atexit
// destructor 0x142b94c70.
SettingT<GameSettingCollection> fCombatDialogueAttackDistanceMult("fCombatDialogueAttackDistanceMult", 0.33f);
}   // namespace ns_init_fCombatDialogueAttackDistanceMult

// @f4 0x142a197e0
namespace ns_init_fCombatDialogueAvoidThreatMaxElapsedTime {
// src: PC_PDB_2019 0x142a197e0: fCombatDialogueAvoidThreatMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a197e0 and its atexit
// destructor 0x142b94d70.
SettingT<GameSettingCollection> fCombatDialogueAvoidThreatMaxElapsedTime("fCombatDialogueAvoidThreatMaxElapsedTime", 5.0f);
}   // namespace ns_init_fCombatDialogueAvoidThreatMaxElapsedTime

// @f4 0x142a19850
namespace ns_init_fCombatDialogueAvoidThreatMinElapsedTime {
// src: PC_PDB_2019 0x142a19850: fCombatDialogueAvoidThreatMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19850 and its atexit
// destructor 0x142b94db0.
SettingT<GameSettingCollection> fCombatDialogueAvoidThreatMinElapsedTime("fCombatDialogueAvoidThreatMinElapsedTime", 3.0f);
}   // namespace ns_init_fCombatDialogueAvoidThreatMinElapsedTime

// @f4 0x142a198c0
namespace ns_init_fCombatDialogueBashDistanceMult {
// src: PC_PDB_2019 0x142a198c0: fCombatDialogueBashDistanceMult. One definition, two functions: its dynamic initializer 0x142a198c0 and its atexit
// destructor 0x142b94df0.
SettingT<GameSettingCollection> fCombatDialogueBashDistanceMult("fCombatDialogueBashDistanceMult", 0.33f);
}   // namespace ns_init_fCombatDialogueBashDistanceMult

// @f4 0x142a199a0
namespace ns_init_fCombatDialogueBleedOutMinElapsedTime {
// src: PC_PDB_2019 0x142a199a0: fCombatDialogueBleedOutMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a199a0 and its atexit
// destructor 0x142b94e70.
SettingT<GameSettingCollection> fCombatDialogueBleedOutMinElapsedTime("fCombatDialogueBleedOutMinElapsedTime", 1.0f);
}   // namespace ns_init_fCombatDialogueBleedOutMinElapsedTime

// @f4 0x142a19a80
namespace ns_init_fCombatDialogueBlockDistanceMult {
// src: PC_PDB_2019 0x142a19a80: fCombatDialogueBlockDistanceMult. One definition, two functions: its dynamic initializer 0x142a19a80 and its atexit
// destructor 0x142b94ef0.
SettingT<GameSettingCollection> fCombatDialogueBlockDistanceMult("fCombatDialogueBlockDistanceMult", 0.33f);
}   // namespace ns_init_fCombatDialogueBlockDistanceMult

// @f4 0x142a19b60
namespace ns_init_fCombatDialogueFleeDistanceMult {
// src: PC_PDB_2019 0x142a19b60: fCombatDialogueFleeDistanceMult. One definition, two functions: its dynamic initializer 0x142a19b60 and its atexit
// destructor 0x142b94f70.
SettingT<GameSettingCollection> fCombatDialogueFleeDistanceMult("fCombatDialogueFleeDistanceMult", 1.0f);
}   // namespace ns_init_fCombatDialogueFleeDistanceMult

// @f4 0x142a19bd0
namespace ns_init_fCombatDialogueFleeMaxElapsedTime {
// src: PC_PDB_2019 0x142a19bd0: fCombatDialogueFleeMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a19bd0 and its atexit
// destructor 0x142b94fb0.
SettingT<GameSettingCollection> fCombatDialogueFleeMaxElapsedTime("fCombatDialogueFleeMaxElapsedTime", 5.0f);
}   // namespace ns_init_fCombatDialogueFleeMaxElapsedTime

// @f4 0x142a19c40
namespace ns_init_fCombatDialogueFleeMinElapsedTime {
// src: PC_PDB_2019 0x142a19c40: fCombatDialogueFleeMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19c40 and its atexit
// destructor 0x142b94ff0.
SettingT<GameSettingCollection> fCombatDialogueFleeMinElapsedTime("fCombatDialogueFleeMinElapsedTime", 3.0f);
}   // namespace ns_init_fCombatDialogueFleeMinElapsedTime

// @f4 0x142a19cb0
namespace ns_init_fCombatDialogueHitDistanceMult {
// src: PC_PDB_2019 0x142a19cb0: fCombatDialogueHitDistanceMult. One definition, two functions: its dynamic initializer 0x142a19cb0 and its atexit
// destructor 0x142b95030.
SettingT<GameSettingCollection> fCombatDialogueHitDistanceMult("fCombatDialogueHitDistanceMult", 0.5f);
}   // namespace ns_init_fCombatDialogueHitDistanceMult

// @f4 0x142a19d20
namespace ns_init_fCombatDialoguePowerAttackDistanceMult {
// src: PC_PDB_2019 0x142a19d20: fCombatDialoguePowerAttackDistanceMult. One definition, two functions: its dynamic initializer 0x142a19d20 and its atexit
// destructor 0x142b95070.
SettingT<GameSettingCollection> fCombatDialoguePowerAttackDistanceMult("fCombatDialoguePowerAttackDistanceMult", 0.5f);
}   // namespace ns_init_fCombatDialoguePowerAttackDistanceMult

// @f4 0x142a19e00
namespace ns_init_fCombatDialogueStandardMaxElapsedTime {
// src: PC_PDB_2019 0x142a19e00: fCombatDialogueStandardMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a19e00 and its atexit
// destructor 0x142b950f0.
SettingT<GameSettingCollection> fCombatDialogueStandardMaxElapsedTime("fCombatDialogueStandardMaxElapsedTime", 5.0f);
}   // namespace ns_init_fCombatDialogueStandardMaxElapsedTime

// @f4 0x142a19e70
namespace ns_init_fCombatDialogueStandardMinElapsedTime {
// src: PC_PDB_2019 0x142a19e70: fCombatDialogueStandardMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19e70 and its atexit
// destructor 0x142b95130.
SettingT<GameSettingCollection> fCombatDialogueStandardMinElapsedTime("fCombatDialogueStandardMinElapsedTime", 3.0f);
}   // namespace ns_init_fCombatDialogueStandardMinElapsedTime

// @f4 0x142a19ee0
namespace ns_init_fCombatDialogueTauntDistanceMult {
// src: PC_PDB_2019 0x142a19ee0: fCombatDialogueTauntDistanceMult. One definition, two functions: its dynamic initializer 0x142a19ee0 and its atexit
// destructor 0x142b95170.
SettingT<GameSettingCollection> fCombatDialogueTauntDistanceMult("fCombatDialogueTauntDistanceMult", 0.75f);
}   // namespace ns_init_fCombatDialogueTauntDistanceMult

// @f4 0x142a19f50
namespace ns_init_fCombatDialogueTauntMaxElapsedTime {
// src: PC_PDB_2019 0x142a19f50: fCombatDialogueTauntMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a19f50 and its atexit
// destructor 0x142b951b0.
SettingT<GameSettingCollection> fCombatDialogueTauntMaxElapsedTime("fCombatDialogueTauntMaxElapsedTime", 10.0f);
}   // namespace ns_init_fCombatDialogueTauntMaxElapsedTime

// @f4 0x142a19fc0
namespace ns_init_fCombatDialogueTauntMaxRetryTime {
// src: PC_PDB_2019 0x142a19fc0: fCombatDialogueTauntMaxRetryTime. One definition, two functions: its dynamic initializer 0x142a19fc0 and its atexit
// destructor 0x142b951f0.
SettingT<GameSettingCollection> fCombatDialogueTauntMaxRetryTime("fCombatDialogueTauntMaxRetryTime", 1.0f);
}   // namespace ns_init_fCombatDialogueTauntMaxRetryTime

// @f4 0x142a1a030
namespace ns_init_fCombatDialogueTauntMinElapsedTime {
// src: PC_PDB_2019 0x142a1a030: fCombatDialogueTauntMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a1a030 and its atexit
// destructor 0x142b95230.
SettingT<GameSettingCollection> fCombatDialogueTauntMinElapsedTime("fCombatDialogueTauntMinElapsedTime", 3.0f);
}   // namespace ns_init_fCombatDialogueTauntMinElapsedTime

// @f4 0x142a1a0a0
namespace ns_init_fCombatDialogueTauntMinRetryTime {
// src: PC_PDB_2019 0x142a1a0a0: fCombatDialogueTauntMinRetryTime. One definition, two functions: its dynamic initializer 0x142a1a0a0 and its atexit
// destructor 0x142b95270.
SettingT<GameSettingCollection> fCombatDialogueTauntMinRetryTime("fCombatDialogueTauntMinRetryTime", 0.25f);
}   // namespace ns_init_fCombatDialogueTauntMinRetryTime

// @f4 0x142a1b5a0
namespace ns_init_fCombatMusicGroupThreatRatioMin {
// src: PC_PDB_2019 0x142a1b5a0: fCombatMusicGroupThreatRatioMin. One definition, two functions: its dynamic initializer 0x142a1b5a0 and its atexit
// destructor 0x142b95e70.
SettingT<GameSettingCollection> fCombatMusicGroupThreatRatioMin("fCombatMusicGroupThreatRatioMin", 0.5f);
}   // namespace ns_init_fCombatMusicGroupThreatRatioMin

// @f4 0x142a1b610
namespace ns_init_fCombatMusicGroupThreatRatioTimer {
// src: PC_PDB_2019 0x142a1b610: fCombatMusicGroupThreatRatioTimer. One definition, two functions: its dynamic initializer 0x142a1b610 and its atexit
// destructor 0x142b95eb0.
SettingT<GameSettingCollection> fCombatMusicGroupThreatRatioTimer("fCombatMusicGroupThreatRatioTimer", 1.0f);
}   // namespace ns_init_fCombatMusicGroupThreatRatioTimer

// @f4 0x142a1b680
namespace ns_init_fCombatMusicNearCombatInnerRadius {
// src: PC_PDB_2019 0x142a1b680: fCombatMusicNearCombatInnerRadius. One definition, two functions: its dynamic initializer 0x142a1b680 and its atexit
// destructor 0x142b95ef0.
SettingT<GameSettingCollection> fCombatMusicNearCombatInnerRadius("fCombatMusicNearCombatInnerRadius", 2500.0f);
}   // namespace ns_init_fCombatMusicNearCombatInnerRadius

// @f4 0x142a1b6f0
namespace ns_init_fCombatMusicNearCombatOuterRadius {
// src: PC_PDB_2019 0x142a1b6f0: fCombatMusicNearCombatOuterRadius. One definition, two functions: its dynamic initializer 0x142a1b6f0 and its atexit
// destructor 0x142b95f30.
SettingT<GameSettingCollection> fCombatMusicNearCombatOuterRadius("fCombatMusicNearCombatOuterRadius", 3500.0f);
}   // namespace ns_init_fCombatMusicNearCombatOuterRadius

// @f4 0x142a1b760
namespace ns_init_fCombatMusicPlayerCombatStrengthCap {
// src: PC_PDB_2019 0x142a1b760: fCombatMusicPlayerCombatStrengthCap. One definition, two functions: its dynamic initializer 0x142a1b760 and its atexit
// destructor 0x142b95f70.
SettingT<GameSettingCollection> fCombatMusicPlayerCombatStrengthCap("fCombatMusicPlayerCombatStrengthCap", 35000.0f);
}   // namespace ns_init_fCombatMusicPlayerCombatStrengthCap

// @f4 0x142a1b7d0
namespace ns_init_fCombatMusicPlayerNearStrengthMult {
// src: PC_PDB_2019 0x142a1b7d0: fCombatMusicPlayerNearStrengthMult. One definition, two functions: its dynamic initializer 0x142a1b7d0 and its atexit
// destructor 0x142b95fb0.
SettingT<GameSettingCollection> fCombatMusicPlayerNearStrengthMult("fCombatMusicPlayerNearStrengthMult", 1.0f);
}   // namespace ns_init_fCombatMusicPlayerNearStrengthMult

// @f4 0x142a1b8b0
namespace ns_init_fCombatMusicStopTime {
// src: PC_PDB_2019 0x142a1b8b0: fCombatMusicStopTime. One definition, two functions: its dynamic initializer 0x142a1b8b0 and its atexit
// destructor 0x142b96030.
SettingT<GameSettingCollection> fCombatMusicStopTime("fCombatMusicStopTime", 5.0f);
}   // namespace ns_init_fCombatMusicStopTime

// @f4 0x142a1b920
namespace ns_init_fCombatMusicUpdateTime {
// src: PC_PDB_2019 0x142a1b920: fCombatMusicUpdateTime. One definition, two functions: its dynamic initializer 0x142a1b920 and its atexit
// destructor 0x142b96070.
SettingT<GameSettingCollection> fCombatMusicUpdateTime("fCombatMusicUpdateTime", 1.0f);
}   // namespace ns_init_fCombatMusicUpdateTime

// @f4 0x142a1b990
namespace ns_init_fCombatPathingLookAheadDelta {
// src: PC_PDB_2019 0x142a1b990: fCombatPathingLookAheadDelta. One definition, two functions: its dynamic initializer 0x142a1b990 and its atexit
// destructor 0x142b960b0.
SettingT<GameSettingCollection> fCombatPathingLookAheadDelta("fCombatPathingLookAheadDelta", 0.5f);
}   // namespace ns_init_fCombatPathingLookAheadDelta

// @f4 0x142a1ba00
namespace ns_init_fCombatPlayerBleedoutHealthDamageMult {
// src: PC_PDB_2019 0x142a1ba00: fCombatPlayerBleedoutHealthDamageMult. One definition, two functions: its dynamic initializer 0x142a1ba00 and its atexit
// destructor 0x142b960f0.
SettingT<GameSettingCollection> fCombatPlayerBleedoutHealthDamageMult("fCombatPlayerBleedoutHealthDamageMult", 1.0f);
}   // namespace ns_init_fCombatPlayerBleedoutHealthDamageMult

// @f4 0x142a1bb50
namespace ns_init_fCombatPredictDamageExplosionAltDistance {
// src: PC_PDB_2019 0x142a1bb50: fCombatPredictDamageExplosionAltDistance. One definition, two functions: its dynamic initializer 0x142a1bb50 and its atexit
// destructor 0x142b961b0.
SettingT<GameSettingCollection> fCombatPredictDamageExplosionAltDistance("fCombatPredictDamageExplosionAltDistance", 192.0f);
}   // namespace ns_init_fCombatPredictDamageExplosionAltDistance

// @f4 0x142a1bbc0
namespace ns_init_fCombatPredictDamageExplosionDistance {
// src: PC_PDB_2019 0x142a1bbc0: fCombatPredictDamageExplosionDistance. One definition, two functions: its dynamic initializer 0x142a1bbc0 and its atexit
// destructor 0x142b961f0.
SettingT<GameSettingCollection> fCombatPredictDamageExplosionDistance("fCombatPredictDamageExplosionDistance", 64.0f);
}   // namespace ns_init_fCombatPredictDamageExplosionDistance

// @f4 0x142a1bc30
namespace ns_init_fCombatProjectileMaxRangeOptimalMult {
// src: PC_PDB_2019 0x142a1bc30: fCombatProjectileMaxRangeOptimalMult. One definition, two functions: its dynamic initializer 0x142a1bc30 and its atexit
// destructor 0x142b96230.
SettingT<GameSettingCollection> fCombatProjectileMaxRangeOptimalMult("fCombatProjectileMaxRangeOptimalMult", 0.85f);
}   // namespace ns_init_fCombatProjectileMaxRangeOptimalMult

// @f4 0x142a1bca0
namespace ns_init_fCombatRadiusMinMult {
// src: PC_PDB_2019 0x142a1bca0: fCombatRadiusMinMult. One definition, two functions: its dynamic initializer 0x142a1bca0 and its atexit
// destructor 0x142b96270.
SettingT<GameSettingCollection> fCombatRadiusMinMult("fCombatRadiusMinMult", 0.9f);
}   // namespace ns_init_fCombatRadiusMinMult

// @f4 0x142a1bd10
namespace ns_init_fCombatRangedStandoffTimer {
// src: PC_PDB_2019 0x142a1bd10: fCombatRangedStandoffTimer. One definition, two functions: its dynamic initializer 0x142a1bd10 and its atexit
// destructor 0x142b962b0.
SettingT<GameSettingCollection> fCombatRangedStandoffTimer("fCombatRangedStandoffTimer", 6.0f);
}   // namespace ns_init_fCombatRangedStandoffTimer

// @f4 0x142a1bd80
namespace ns_init_fCombatRelativeDamageMod {
// src: PC_PDB_2019 0x142a1bd80: fCombatRelativeDamageMod. One definition, two functions: its dynamic initializer 0x142a1bd80 and its atexit
// destructor 0x142b962f0.
SettingT<GameSettingCollection> fCombatRelativeDamageMod("fCombatRelativeDamageMod", 100.0f);
}   // namespace ns_init_fCombatRelativeDamageMod

// @f4 0x142a1bdf0
namespace ns_init_fCombatSneakAttackBonusMult {
// src: PC_PDB_2019 0x142a1bdf0: fCombatSneakAttackBonusMult. One definition, two functions: its dynamic initializer 0x142a1bdf0 and its atexit
// destructor 0x142b96330.
SettingT<GameSettingCollection> fCombatSneakAttackBonusMult("fCombatSneakAttackBonusMult", 3.0f);
}   // namespace ns_init_fCombatSneakAttackBonusMult

// @f4 0x142a1bed0
namespace ns_init_fCombatSpeakAttackChance {
// src: PC_PDB_2019 0x142a1bed0: fCombatSpeakAttackChance. One definition, two functions: its dynamic initializer 0x142a1bed0 and its atexit
// destructor 0x142b963b0.
SettingT<GameSettingCollection> fCombatSpeakAttackChance("fCombatSpeakAttackChance", 0.1f);
}   // namespace ns_init_fCombatSpeakAttackChance

// @f4 0x142a1bf40
namespace ns_init_fCombatSpeakHitChance {
// src: PC_PDB_2019 0x142a1bf40: fCombatSpeakHitChance. One definition, two functions: its dynamic initializer 0x142a1bf40 and its atexit
// destructor 0x142b963f0.
SettingT<GameSettingCollection> fCombatSpeakHitChance("fCombatSpeakHitChance", 0.35f);
}   // namespace ns_init_fCombatSpeakHitChance

// @f4 0x142a1bfb0
namespace ns_init_fCombatSpeakHitThreshold {
// src: PC_PDB_2019 0x142a1bfb0: fCombatSpeakHitThreshold. One definition, two functions: its dynamic initializer 0x142a1bfb0 and its atexit
// destructor 0x142b96430.
SettingT<GameSettingCollection> fCombatSpeakHitThreshold("fCombatSpeakHitThreshold", 0.1f);
}   // namespace ns_init_fCombatSpeakHitThreshold

// @f4 0x142a1c100
namespace ns_init_fCombatSplashDamageMaxSpeed {
// src: PC_PDB_2019 0x142a1c100: fCombatSplashDamageMaxSpeed. One definition, two functions: its dynamic initializer 0x142a1c100 and its atexit
// destructor 0x142b964f0.
SettingT<GameSettingCollection> fCombatSplashDamageMaxSpeed("fCombatSplashDamageMaxSpeed", 3000.0f);
}   // namespace ns_init_fCombatSplashDamageMaxSpeed

// @f4 0x142a1c330
namespace ns_init_fCombatTeammateFollowRadiusBase {
// src: PC_PDB_2019 0x142a1c330: fCombatTeammateFollowRadiusBase. One definition, two functions: its dynamic initializer 0x142a1c330 and its atexit
// destructor 0x142b96630.
SettingT<GameSettingCollection> fCombatTeammateFollowRadiusBase("fCombatTeammateFollowRadiusBase", 512.0f);
}   // namespace ns_init_fCombatTeammateFollowRadiusBase

// @f4 0x142a1c790
namespace ns_init_fCoverWaitReloadClipPercent {
// src: PC_PDB_2019 0x142a1c790: fCoverWaitReloadClipPercent. One definition, two functions: its dynamic initializer 0x142a1c790 and its atexit
// destructor 0x142b968b0.
SettingT<GameSettingCollection> fCoverWaitReloadClipPercent("fCoverWaitReloadClipPercent", 0.33f);
}   // namespace ns_init_fCoverWaitReloadClipPercent

// @f4 0x142a1c800
namespace ns_init_fCoveredAdvanceMinAdvanceDistanceMax {
// src: PC_PDB_2019 0x142a1c800: fCoveredAdvanceMinAdvanceDistanceMax. One definition, two functions: its dynamic initializer 0x142a1c800 and its atexit
// destructor 0x142b968f0.
SettingT<GameSettingCollection> fCoveredAdvanceMinAdvanceDistanceMax("fCoveredAdvanceMinAdvanceDistanceMax", 512.0f);
}   // namespace ns_init_fCoveredAdvanceMinAdvanceDistanceMax

// @f4 0x142a1c870
namespace ns_init_fCoveredAdvanceMinAdvanceDistanceMin {
// src: PC_PDB_2019 0x142a1c870: fCoveredAdvanceMinAdvanceDistanceMin. One definition, two functions: its dynamic initializer 0x142a1c870 and its atexit
// destructor 0x142b96930.
SettingT<GameSettingCollection> fCoveredAdvanceMinAdvanceDistanceMin("fCoveredAdvanceMinAdvanceDistanceMin", 256.0f);
}   // namespace ns_init_fCoveredAdvanceMinAdvanceDistanceMin

// @f4 0x142a1c8e0
namespace ns_init_fCreatureDefaultTurningSpeed {
// src: PC_PDB_2019 0x142a1c8e0: fCreatureDefaultTurningSpeed. One definition, two functions: its dynamic initializer 0x142a1c8e0 and its atexit
// destructor 0x142b96970.
SettingT<GameSettingCollection> fCreatureDefaultTurningSpeed("fCreatureDefaultTurningSpeed", 45.0f);
}   // namespace ns_init_fCreatureDefaultTurningSpeed

// @f4 0x142a1c950
namespace ns_init_fCritEffectOnDeathPercent {
// src: PC_PDB_2019 0x142a1c950: fCritEffectOnDeathPercent. One definition, two functions: its dynamic initializer 0x142a1c950 and its atexit
// destructor 0x142b969b0.
SettingT<GameSettingCollection> fCritEffectOnDeathPercent("fCritEffectOnDeathPercent", 10.0f);
}   // namespace ns_init_fCritEffectOnDeathPercent

// @f4 0x142a1c9c0
namespace ns_init_fDamageArmConditionBase {
// src: PC_PDB_2019 0x142a1c9c0: fDamageArmConditionBase. One definition, two functions: its dynamic initializer 0x142a1c9c0 and its atexit
// destructor 0x142b969f0.
SettingT<GameSettingCollection> fDamageArmConditionBase("fDamageArmConditionBase", 0.2f);
}   // namespace ns_init_fDamageArmConditionBase

// @f4 0x142a1ca30
namespace ns_init_fDamageArmConditionMult {
// src: PC_PDB_2019 0x142a1ca30: fDamageArmConditionMult. One definition, two functions: its dynamic initializer 0x142a1ca30 and its atexit
// destructor 0x142b96a30.
SettingT<GameSettingCollection> fDamageArmConditionMult("fDamageArmConditionMult", 0.8f);
}   // namespace ns_init_fDamageArmConditionMult

// @f4 0x142a1caa0
namespace ns_init_fDamageGunWeapCondBase {
// src: PC_PDB_2019 0x142a1caa0: fDamageGunWeapCondBase. One definition, two functions: its dynamic initializer 0x142a1caa0 and its atexit
// destructor 0x142b96a70.
SettingT<GameSettingCollection> fDamageGunWeapCondBase("fDamageGunWeapCondBase", 0.0f);
}   // namespace ns_init_fDamageGunWeapCondBase

// @f4 0x142a1cb10
namespace ns_init_fDamageGunWeapCondMult {
// src: PC_PDB_2019 0x142a1cb10: fDamageGunWeapCondMult. One definition, two functions: its dynamic initializer 0x142a1cb10 and its atexit
// destructor 0x142b96ab0.
SettingT<GameSettingCollection> fDamageGunWeapCondMult("fDamageGunWeapCondMult", 1.0f);
}   // namespace ns_init_fDamageGunWeapCondMult

// @f4 0x142a1cb80
namespace ns_init_fDamageMeleeWeapCondBase {
// src: PC_PDB_2019 0x142a1cb80: fDamageMeleeWeapCondBase. One definition, two functions: its dynamic initializer 0x142a1cb80 and its atexit
// destructor 0x142b96af0.
SettingT<GameSettingCollection> fDamageMeleeWeapCondBase("fDamageMeleeWeapCondBase", 0.0f);
}   // namespace ns_init_fDamageMeleeWeapCondBase

// @f4 0x142a1cbf0
namespace ns_init_fDamageMeleeWeapCondMult {
// src: PC_PDB_2019 0x142a1cbf0: fDamageMeleeWeapCondMult. One definition, two functions: its dynamic initializer 0x142a1cbf0 and its atexit
// destructor 0x142b96b30.
SettingT<GameSettingCollection> fDamageMeleeWeapCondMult("fDamageMeleeWeapCondMult", 1.0f);
}   // namespace ns_init_fDamageMeleeWeapCondMult

// @f4 0x142a1cd40
namespace ns_init_fDamageSkillMax {
// src: PC_PDB_2019 0x142a1cd40: fDamageSkillMax. One definition, two functions: its dynamic initializer 0x142a1cd40 and its atexit
// destructor 0x142b96bf0.
SettingT<GameSettingCollection> fDamageSkillMax("fDamageSkillMax", 3.0f);
}   // namespace ns_init_fDamageSkillMax

// @f4 0x142a1cdb0
namespace ns_init_fDamageSkillMin {
// src: PC_PDB_2019 0x142a1cdb0: fDamageSkillMin. One definition, two functions: its dynamic initializer 0x142a1cdb0 and its atexit
// destructor 0x142b96c30.
SettingT<GameSettingCollection> fDamageSkillMin("fDamageSkillMin", 1.0f);
}   // namespace ns_init_fDamageSkillMin

// @f4 0x142a1ce90
namespace ns_init_fDamageStrengthBase {
// src: PC_PDB_2019 0x142a1ce90: fDamageStrengthBase. One definition, two functions: its dynamic initializer 0x142a1ce90 and its atexit
// destructor 0x142b96cb0.
SettingT<GameSettingCollection> fDamageStrengthBase("fDamageStrengthBase", 1.0f);
}   // namespace ns_init_fDamageStrengthBase

// @f4 0x142a1cf00
namespace ns_init_fDamageStrengthMult {
// src: PC_PDB_2019 0x142a1cf00: fDamageStrengthMult. One definition, two functions: its dynamic initializer 0x142a1cf00 and its atexit
// destructor 0x142b96cf0.
SettingT<GameSettingCollection> fDamageStrengthMult("fDamageStrengthMult", 1.0f);
}   // namespace ns_init_fDamageStrengthMult

// @f4 0x142a1cf70
namespace ns_init_fDamageToArmorPercentage {
// src: PC_PDB_2019 0x142a1cf70: fDamageToArmorPercentage. One definition, two functions: its dynamic initializer 0x142a1cf70 and its atexit
// destructor 0x142b96d30.
SettingT<GameSettingCollection> fDamageToArmorPercentage("fDamageToArmorPercentage", 0.5f);
}   // namespace ns_init_fDamageToArmorPercentage

// @f4 0x142a1d050
namespace ns_init_fDamageWeaponMult {
// src: PC_PDB_2019 0x142a1d050: fDamageWeaponMult. One definition, two functions: its dynamic initializer 0x142a1d050 and its atexit
// destructor 0x142b96db0.
SettingT<GameSettingCollection> fDamageWeaponMult("fDamageWeaponMult", 1.0f);
}   // namespace ns_init_fDamageWeaponMult

// @f4 0x142a1d130
namespace ns_init_fDangerousObjectExplosionRadius {
// src: PC_PDB_2019 0x142a1d130: fDangerousObjectExplosionRadius. One definition, two functions: its dynamic initializer 0x142a1d130 and its atexit
// destructor 0x142b96e30.
SettingT<GameSettingCollection> fDangerousObjectExplosionRadius("fDangerousObjectExplosionRadius", 100.0f);
}   // namespace ns_init_fDangerousObjectExplosionRadius

// @f4 0x142a1d1a0
namespace ns_init_fDangerousProjectileExplosionDamage {
// src: PC_PDB_2019 0x142a1d1a0: fDangerousProjectileExplosionDamage. One definition, two functions: its dynamic initializer 0x142a1d1a0 and its atexit
// destructor 0x142b96e70.
SettingT<GameSettingCollection> fDangerousProjectileExplosionDamage("fDangerousProjectileExplosionDamage", 5.0f);
}   // namespace ns_init_fDangerousProjectileExplosionDamage

// @f4 0x142a1d210
namespace ns_init_fDangerousProjectileExplosionRadius {
// src: PC_PDB_2019 0x142a1d210: fDangerousProjectileExplosionRadius. One definition, two functions: its dynamic initializer 0x142a1d210 and its atexit
// destructor 0x142b96eb0.
SettingT<GameSettingCollection> fDangerousProjectileExplosionRadius("fDangerousProjectileExplosionRadius", 30.0f);
}   // namespace ns_init_fDangerousProjectileExplosionRadius

// @f4 0x142a1d590
namespace ns_init_fDeathForceRangedDamageMin {
// src: PC_PDB_2019 0x142a1d590: fDeathForceRangedDamageMin. One definition, two functions: its dynamic initializer 0x142a1d590 and its atexit
// destructor 0x142b970b0.
SettingT<GameSettingCollection> fDeathForceRangedDamageMin("fDeathForceRangedDamageMin", 0.1f);
}   // namespace ns_init_fDeathForceRangedDamageMin

// @f4 0x142a1d8a0
namespace ns_init_fDispMeleeRoFHitsPerFile {
// src: PC_PDB_2019 0x142a1d8a0: fDispMeleeRoFHitsPerFile. One definition, two functions: its dynamic initializer 0x142a1d8a0 and its atexit
// destructor 0x142b97270.
SettingT<GameSettingCollection> fDispMeleeRoFHitsPerFile("fDispMeleeRoFHitsPerFile", 5.0f);
}   // namespace ns_init_fDispMeleeRoFHitsPerFile

// @f4 0x142a1d980
namespace ns_init_fDispRangeMinRangeMult {
// src: PC_PDB_2019 0x142a1d980: fDispRangeMinRangeMult. One definition, two functions: its dynamic initializer 0x142a1d980 and its atexit
// destructor 0x142b972f0.
SettingT<GameSettingCollection> fDispRangeMinRangeMult("fDispRangeMinRangeMult", 0.0468f);
}   // namespace ns_init_fDispRangeMinRangeMult

// @f4 0x142a1d9f0
namespace ns_init_fDispRoFMaxShotsPerSecond {
// src: PC_PDB_2019 0x142a1d9f0: fDispRoFMaxShotsPerSecond. One definition, two functions: its dynamic initializer 0x142a1d9f0 and its atexit
// destructor 0x142b97330.
SettingT<GameSettingCollection> fDispRoFMaxShotsPerSecond("fDispRoFMaxShotsPerSecond", 10.0f);
}   // namespace ns_init_fDispRoFMaxShotsPerSecond

// @f4 0x142a1da60
namespace ns_init_fDispRoFMult {
// src: PC_PDB_2019 0x142a1da60: fDispRoFMult. One definition, two functions: its dynamic initializer 0x142a1da60 and its atexit
// destructor 0x142b97370.
SettingT<GameSettingCollection> fDispRoFMult("fDispRoFMult", 10.0f);
}   // namespace ns_init_fDispRoFMult

// @f4 0x142a1dad0
namespace ns_init_fDispRoFShotsPerFile {
// src: PC_PDB_2019 0x142a1dad0: fDispRoFShotsPerFile. One definition, two functions: its dynamic initializer 0x142a1dad0 and its atexit
// destructor 0x142b973b0.
SettingT<GameSettingCollection> fDispRoFShotsPerFile("fDispRoFShotsPerFile", 20.0f);
}   // namespace ns_init_fDispRoFShotsPerFile

// @f4 0x142a1db40
namespace ns_init_fEmbeddedWeaponSwitchChance {
// src: PC_PDB_2019 0x142a1db40: fEmbeddedWeaponSwitchChance. One definition, two functions: its dynamic initializer 0x142a1db40 and its atexit
// destructor 0x142b973f0.
SettingT<GameSettingCollection> fEmbeddedWeaponSwitchChance("fEmbeddedWeaponSwitchChance", 0.5f);
}   // namespace ns_init_fEmbeddedWeaponSwitchChance

// @f4 0x142a1dbb0
namespace ns_init_fEmbeddedWeaponSwitchTime {
// src: PC_PDB_2019 0x142a1dbb0: fEmbeddedWeaponSwitchTime. One definition, two functions: its dynamic initializer 0x142a1dbb0 and its atexit
// destructor 0x142b97430.
SettingT<GameSettingCollection> fEmbeddedWeaponSwitchTime("fEmbeddedWeaponSwitchTime", 5.0f);
}   // namespace ns_init_fEmbeddedWeaponSwitchTime

// @f4 0x142a1dc20
namespace ns_init_fEnemyHealthBarTimer {
// src: PC_PDB_2019 0x142a1dc20: fEnemyHealthBarTimer. One definition, two functions: its dynamic initializer 0x142a1dc20 and its atexit
// destructor 0x142b97470.
SettingT<GameSettingCollection> fEnemyHealthBarTimer("fEnemyHealthBarTimer", 5.5f);
}   // namespace ns_init_fEnemyHealthBarTimer

// @f4 0x142a1dc90
namespace ns_init_fEnergyArmorBase {
// src: PC_PDB_2019 0x142a1dc90: fEnergyArmorBase. One definition, two functions: its dynamic initializer 0x142a1dc90 and its atexit
// destructor 0x142b974b0.
SettingT<GameSettingCollection> fEnergyArmorBase("fEnergyArmorBase", 0.0f);
}   // namespace ns_init_fEnergyArmorBase

// @f4 0x142a1dd70
namespace ns_init_fEnergyArmorFactor {
// src: PC_PDB_2019 0x142a1dd70: fEnergyArmorFactor. One definition, two functions: its dynamic initializer 0x142a1dd70 and its atexit
// destructor 0x142b97530.
SettingT<GameSettingCollection> fEnergyArmorFactor("fEnergyArmorFactor", 1.0f);
}   // namespace ns_init_fEnergyArmorFactor

// @f4 0x142a1ebe0
namespace ns_init_fGrenadeHighArcSpeedMult {
// src: PC_PDB_2019 0x142a1ebe0: fGrenadeHighArcSpeedMult. One definition, two functions: its dynamic initializer 0x142a1ebe0 and its atexit
// destructor 0x142b97d70.
SettingT<GameSettingCollection> fGrenadeHighArcSpeedMult("fGrenadeHighArcSpeedPercentage", 0.67f);
}   // namespace ns_init_fGrenadeHighArcSpeedMult

// @f4 0x142a1ecc0
namespace ns_init_fGrenadeInitialLinearDamping {
// src: PC_PDB_2019 0x142a1ecc0: fGrenadeInitialLinearDamping. One definition, two functions: its dynamic initializer 0x142a1ecc0 and its atexit
// destructor 0x142b97df0.
SettingT<GameSettingCollection> fGrenadeInitialLinearDamping("fGrenadeInitialLinearDamping", 0.0f);
}   // namespace ns_init_fGrenadeInitialLinearDamping

// @f4 0x142a1ed30
namespace ns_init_fGrenadeLinearDamping {
// src: PC_PDB_2019 0x142a1ed30: fGrenadeLinearDamping. One definition, two functions: its dynamic initializer 0x142a1ed30 and its atexit
// destructor 0x142b97e30.
SettingT<GameSettingCollection> fGrenadeLinearDamping("fGrenadeLinearDamping", 2.0f);
}   // namespace ns_init_fGrenadeLinearDamping

// @f4 0x142a1ee80
namespace ns_init_fGunDecalCameraDistance {
// src: PC_PDB_2019 0x142a1ee80: fGunDecalCameraDistance. One definition, two functions: its dynamic initializer 0x142a1ee80 and its atexit
// destructor 0x142b97ef0.
SettingT<GameSettingCollection> fGunDecalCameraDistance("fGunDecalCameraDistance", 2048.0f);
}   // namespace ns_init_fGunDecalCameraDistance

// @f4 0x142a1eef0
namespace ns_init_fGunDownCollisionRadiusDown {
// src: PC_PDB_2019 0x142a1eef0: fGunDownCollisionRadiusDown. One definition, two functions: its dynamic initializer 0x142a1eef0 and its atexit
// destructor 0x142b97f30.
SettingT<GameSettingCollection> fGunDownCollisionRadiusDown("fGunDownCollisionRadiusDown", 10.0f);
}   // namespace ns_init_fGunDownCollisionRadiusDown

// @f4 0x142a1efd0
namespace ns_init_fGunDownCollisionVerticalOffset {
// src: PC_PDB_2019 0x142a1efd0: fGunDownCollisionVerticalOffset. One definition, two functions: its dynamic initializer 0x142a1efd0 and its atexit
// destructor 0x142b97fb0.
SettingT<GameSettingCollection> fGunDownCollisionVerticalOffset("fGunDownCollisionVerticalOffset", 4.0f);
}   // namespace ns_init_fGunDownCollisionVerticalOffset

// @f4 0x142a1f040
namespace ns_init_fGunDownCombatUpdateTimeDown {
// src: PC_PDB_2019 0x142a1f040: fGunDownCombatUpdateTimeDown. One definition, two functions: its dynamic initializer 0x142a1f040 and its atexit
// destructor 0x142b97ff0.
SettingT<GameSettingCollection> fGunDownCombatUpdateTimeDown("fGunDownCombatUpdateTimeDown", 0.25f);
}   // namespace ns_init_fGunDownCombatUpdateTimeDown

// @f4 0x142a1f0b0
namespace ns_init_fGunDownCombatUpdateTimeUp {
// src: PC_PDB_2019 0x142a1f0b0: fGunDownCombatUpdateTimeUp. One definition, two functions: its dynamic initializer 0x142a1f0b0 and its atexit
// destructor 0x142b98030.
SettingT<GameSettingCollection> fGunDownCombatUpdateTimeUp("fGunDownCombatUpdateTimeUp", 0.05f);
}   // namespace ns_init_fGunDownCombatUpdateTimeUp

// @f4 0x142a20230
namespace ns_init_fKnockbackTime {
// src: PC_PDB_2019 0x142a20230: fKnockbackTime. One definition, two functions: its dynamic initializer 0x142a20230 and its atexit
// destructor 0x142b98a30.
SettingT<GameSettingCollection> fKnockbackTime("fKnockbackTime", 1.0f);
}   // namespace ns_init_fKnockbackTime

// @f4 0x142a20dd0
namespace ns_init_fMinesDelayMin {
// src: PC_PDB_2019 0x142a20dd0: fMinesDelayMin. One definition, two functions: its dynamic initializer 0x142a20dd0 and its atexit
// destructor 0x142b990b0.
SettingT<GameSettingCollection> fMinesDelayMin("fMinesDelayMin", 0.1f);
}   // namespace ns_init_fMinesDelayMin

// @f4 0x142a212a0
namespace ns_init_fPerkGrenadeTrajectorySplineSegmentLength {
// src: PC_PDB_2019 0x142a212a0: fPerkGrenadeTrajectorySplineSegmentLength. One definition, two functions: its dynamic initializer 0x142a212a0 and its atexit
// destructor 0x142b99370.
SettingT<GameSettingCollection> fPerkGrenadeTrajectorySplineSegmentLength("fPerkGrenadeTrajectorySplineSegmentLength", 1.0f);
}   // namespace ns_init_fPerkGrenadeTrajectorySplineSegmentLength

// @f4 0x142a21310
namespace ns_init_fPerkGrenadeTrajectorySplineSegmentLengthMult {
// src: PC_PDB_2019 0x142a21310: fPerkGrenadeTrajectorySplineSegmentLengthMult. One definition, two functions: its dynamic initializer 0x142a21310 and its atexit
// destructor 0x142b993b0.
SettingT<GameSettingCollection> fPerkGrenadeTrajectorySplineSegmentLengthMult("fPerkGrenadeTrajectorySplineSegmentLengthMult", 1.1f);
}   // namespace ns_init_fPerkGrenadeTrajectorySplineSegmentLengthMult

// @f4 0x142a21690
namespace ns_init_fPerkLightArmorMasterRatingMult {
// src: PC_PDB_2019 0x142a21690: fPerkLightArmorMasterRatingMult. One definition, two functions: its dynamic initializer 0x142a21690 and its atexit
// destructor 0x142b995b0.
SettingT<GameSettingCollection> fPerkLightArmorMasterRatingMult("fPerkLightArmorMasterRatingMult", 1.5f);
}   // namespace ns_init_fPerkLightArmorMasterRatingMult

// @f4 0x142a21700
namespace ns_init_fPhysicalArmorBase {
// src: PC_PDB_2019 0x142a21700: fPhysicalArmorBase. One definition, two functions: its dynamic initializer 0x142a21700 and its atexit
// destructor 0x142b995f0.
SettingT<GameSettingCollection> fPhysicalArmorBase("fPhysicalArmorBase", 0.0f);
}   // namespace ns_init_fPhysicalArmorBase

// @f4 0x142a221f0
namespace ns_init_fPickupWeaponRangedMeleeDPSRatioThreshold {
// src: PC_PDB_2019 0x142a221f0: fPickupWeaponRangedMeleeDPSRatioThreshold. One definition, two functions: its dynamic initializer 0x142a221f0 and its atexit
// destructor 0x142b99c30.
SettingT<GameSettingCollection> fPickupWeaponRangedMeleeDPSRatioThreshold("fPickupWeaponRangedMeleeDPSRatioThreshold", 0.5f);
}   // namespace ns_init_fPickupWeaponRangedMeleeDPSRatioThreshold

// @f4 0x142a22260
namespace ns_init_fPickupWeaponTargetUnreachableDistanceMult {
// src: PC_PDB_2019 0x142a22260: fPickupWeaponTargetUnreachableDistanceMult. One definition, two functions: its dynamic initializer 0x142a22260 and its atexit
// destructor 0x142b99c70.
SettingT<GameSettingCollection> fPickupWeaponTargetUnreachableDistanceMult("fPickupWeaponTargetUnreachableDistanceMult", 4.0f);
}   // namespace ns_init_fPickupWeaponTargetUnreachableDistanceMult

// @f4 0x142a223b0
namespace ns_init_fPlayerCoverGunBlockedDistance {
// src: PC_PDB_2019 0x142a223b0: fPlayerCoverGunBlockedDistance. One definition, two functions: its dynamic initializer 0x142a223b0 and its atexit
// destructor 0x142b99d30.
SettingT<GameSettingCollection> fPlayerCoverGunBlockedDistance("fPlayerCoverGunBlockedDistance", 96.0f);
}   // namespace ns_init_fPlayerCoverGunBlockedDistance

// @f4 0x142a22420
namespace ns_init_fPlayerCoverGunDownDelayTime {
// src: PC_PDB_2019 0x142a22420: fPlayerCoverGunDownDelayTime. One definition, two functions: its dynamic initializer 0x142a22420 and its atexit
// destructor 0x142b99d70.
SettingT<GameSettingCollection> fPlayerCoverGunDownDelayTime("fPlayerCoverGunDownDelayTime", 0.25f);
}   // namespace ns_init_fPlayerCoverGunDownDelayTime

// @f4 0x142a22490
namespace ns_init_fPlayerCoverGunUpDelayTime {
// src: PC_PDB_2019 0x142a22490: fPlayerCoverGunUpDelayTime. One definition, two functions: its dynamic initializer 0x142a22490 and its atexit
// destructor 0x142b99db0.
SettingT<GameSettingCollection> fPlayerCoverGunUpDelayTime("fPlayerCoverGunUpDelayTime", 0.1f);
}   // namespace ns_init_fPlayerCoverGunUpDelayTime

// @f4 0x142a22500
namespace ns_init_fPlayerCoverMoveHeightCheck {
// src: PC_PDB_2019 0x142a22500: fPlayerCoverMoveHeightCheck. One definition, two functions: its dynamic initializer 0x142a22500 and its atexit
// destructor 0x142b99df0.
SettingT<GameSettingCollection> fPlayerCoverMoveHeightCheck("fPlayerCoverMoveHeightCheck", 32.0f);
}   // namespace ns_init_fPlayerCoverMoveHeightCheck

// @f4 0x142a22570
namespace ns_init_fPlayerCoverPeekBufferDistance {
// src: PC_PDB_2019 0x142a22570: fPlayerCoverPeekBufferDistance. One definition, two functions: its dynamic initializer 0x142a22570 and its atexit
// destructor 0x142b99e30.
SettingT<GameSettingCollection> fPlayerCoverPeekBufferDistance("fPlayerCoverPeekBufferDistance", 4.0f);
}   // namespace ns_init_fPlayerCoverPeekBufferDistance

// @f4 0x142a226c0
namespace ns_init_fPlayerCoverPeekMaxMovementDistance {
// src: PC_PDB_2019 0x142a226c0: fPlayerCoverPeekMaxMovementDistance. One definition, two functions: its dynamic initializer 0x142a226c0 and its atexit
// destructor 0x142b99ef0.
SettingT<GameSettingCollection> fPlayerCoverPeekMaxMovementDistance("fPlayerCoverPeekMaxMovementDistance", 16.0f);
}   // namespace ns_init_fPlayerCoverPeekMaxMovementDistance

// @f4 0x142a22810
namespace ns_init_fPlayerDialogueGunDownAimConeAngle {
// src: PC_PDB_2019 0x142a22810: fPlayerDialogueGunDownAimConeAngle. One definition, two functions: its dynamic initializer 0x142a22810 and its atexit
// destructor 0x142b99fb0.
SettingT<GameSettingCollection> fPlayerDialogueGunDownAimConeAngle("fPlayerDialogueGunDownAimConeAngle", 90.0f);
}   // namespace ns_init_fPlayerDialogueGunDownAimConeAngle

// @f4 0x142a22880
namespace ns_init_fPlayerDialogueGunDownDistance {
// src: PC_PDB_2019 0x142a22880: fPlayerDialogueGunDownDistance. One definition, two functions: its dynamic initializer 0x142a22880 and its atexit
// destructor 0x142b99ff0.
SettingT<GameSettingCollection> fPlayerDialogueGunDownDistance("fPlayerDialogueGunDownDistance", 192.0f);
}   // namespace ns_init_fPlayerDialogueGunDownDistance

// @f4 0x142a228f0
namespace ns_init_fPlayerTargetCombatDistance {
// src: PC_PDB_2019 0x142a228f0: fPlayerTargetCombatDistance. One definition, two functions: its dynamic initializer 0x142a228f0 and its atexit
// destructor 0x142b9a030.
SettingT<GameSettingCollection> fPlayerTargetCombatDistance("fPlayerTargetCombatDistance", 3000.0f);
}   // namespace ns_init_fPlayerTargetCombatDistance

// @f4 0x142a22960
namespace ns_init_fPoisonArmorBase {
// src: PC_PDB_2019 0x142a22960: fPoisonArmorBase. One definition, two functions: its dynamic initializer 0x142a22960 and its atexit
// destructor 0x142b9a070.
SettingT<GameSettingCollection> fPoisonArmorBase("fPoisonArmorBase", 0.0f);
}   // namespace ns_init_fPoisonArmorBase

// @f4 0x142a22a40
namespace ns_init_fPoisonArmorFactor {
// src: PC_PDB_2019 0x142a22a40: fPoisonArmorFactor. One definition, two functions: its dynamic initializer 0x142a22a40 and its atexit
// destructor 0x142b9a0f0.
SettingT<GameSettingCollection> fPoisonArmorFactor("fPoisonArmorFactor", 1.0f);
}   // namespace ns_init_fPoisonArmorFactor

// @f4 0x142a22ab0
namespace ns_init_fPoisonDamageBase {
// src: PC_PDB_2019 0x142a22ab0: fPoisonDamageBase. One definition, two functions: its dynamic initializer 0x142a22ab0 and its atexit
// destructor 0x142b9a130.
SettingT<GameSettingCollection> fPoisonDamageBase("fPoisonDamageBase", 0.0f);
}   // namespace ns_init_fPoisonDamageBase

// @f4 0x142a22b20
namespace ns_init_fPoisonDamageFactor {
// src: PC_PDB_2019 0x142a22b20: fPoisonDamageFactor. One definition, two functions: its dynamic initializer 0x142a22b20 and its atexit
// destructor 0x142b9a170.
SettingT<GameSettingCollection> fPoisonDamageFactor("fPoisonDamageFactor", 1.0f);
}   // namespace ns_init_fPoisonDamageFactor

// @f4 0x142a22d50
namespace ns_init_fPowerAttackDefaultBonus {
// src: PC_PDB_2019 0x142a22d50: fPowerAttackDefaultBonus. One definition, two functions: its dynamic initializer 0x142a22d50 and its atexit
// destructor 0x142b9a2b0.
SettingT<GameSettingCollection> fPowerAttackDefaultBonus("fPowerAttackDefaultBonus", 3.0f);
}   // namespace ns_init_fPowerAttackDefaultBonus

// @f4 0x142a22dc0
namespace ns_init_fProjectileCollisionImpulseScale {
// src: PC_PDB_2019 0x142a22dc0: fProjectileCollisionImpulseScale. One definition, two functions: its dynamic initializer 0x142a22dc0 and its atexit
// destructor 0x142b9a2f0.
SettingT<GameSettingCollection> fProjectileCollisionImpulseScale("fProjectileCollisionImpulseScale", 1.0f);
}   // namespace ns_init_fProjectileCollisionImpulseScale

// @f4 0x142a22e30
namespace ns_init_fProjectileDeflectionTime {
// src: PC_PDB_2019 0x142a22e30: fProjectileDeflectionTime. One definition, two functions: its dynamic initializer 0x142a22e30 and its atexit
// destructor 0x142b9a330.
SettingT<GameSettingCollection> fProjectileDeflectionTime("fProjectileDeflectionTime", 1.0f);
}   // namespace ns_init_fProjectileDeflectionTime

// @f4 0x142a22ea0
namespace ns_init_fProjectileInventoryGrenadeFreakoutTime {
// src: PC_PDB_2019 0x142a22ea0: fProjectileInventoryGrenadeFreakoutTime. One definition, two functions: its dynamic initializer 0x142a22ea0 and its atexit
// destructor 0x142b9a370.
SettingT<GameSettingCollection> fProjectileInventoryGrenadeFreakoutTime("fProjectileInventoryGrenadeFreakoutTime", 0.5f);
}   // namespace ns_init_fProjectileInventoryGrenadeFreakoutTime

// @f4 0x142a23060
namespace ns_init_fProjectileKnockMultClutter {
// src: PC_PDB_2019 0x142a23060: fProjectileKnockMultClutter. One definition, two functions: its dynamic initializer 0x142a23060 and its atexit
// destructor 0x142b9a470.
SettingT<GameSettingCollection> fProjectileKnockMultClutter("fProjectileKnockMultClutter", 0.15f);
}   // namespace ns_init_fProjectileKnockMultClutter

// @f4 0x142a23300
namespace ns_init_fRadsArmorDmgReductionExp {
// src: PC_PDB_2019 0x142a23300: fRadsArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a23300 and its atexit
// destructor 0x142b9a5f0.
SettingT<GameSettingCollection> fRadsArmorDmgReductionExp("fRadsArmorDmgReductionExp", 0.5f);
}   // namespace ns_init_fRadsArmorDmgReductionExp

// @f4 0x142a23370
namespace ns_init_fRadsArmorFactor {
// src: PC_PDB_2019 0x142a23370: fRadsArmorFactor. One definition, two functions: its dynamic initializer 0x142a23370 and its atexit
// destructor 0x142b9a630.
SettingT<GameSettingCollection> fRadsArmorFactor("fRadsArmorFactor", 1.0f);
}   // namespace ns_init_fRadsArmorFactor

// @f4 0x142a233e0
namespace ns_init_fRadsDamageBase {
// src: PC_PDB_2019 0x142a233e0: fRadsDamageBase. One definition, two functions: its dynamic initializer 0x142a233e0 and its atexit
// destructor 0x142b9a670.
SettingT<GameSettingCollection> fRadsDamageBase("fRadsDamageBase", 0.0f);
}   // namespace ns_init_fRadsDamageBase

// @f4 0x142a23450
namespace ns_init_fRadsDamageFactor {
// src: PC_PDB_2019 0x142a23450: fRadsDamageFactor. One definition, two functions: its dynamic initializer 0x142a23450 and its atexit
// destructor 0x142b9a6b0.
SettingT<GameSettingCollection> fRadsDamageFactor("fRadsDamageFactor", 1.0f);
}   // namespace ns_init_fRadsDamageFactor

// @f4 0x142a234c0
namespace ns_init_fRadsMaxDamageReduction {
// src: PC_PDB_2019 0x142a234c0: fRadsMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a234c0 and its atexit
// destructor 0x142b9a6f0.
SettingT<GameSettingCollection> fRadsMaxDamageReduction("fRadsMaxDamageReduction", 0.85f);
}   // namespace ns_init_fRadsMaxDamageReduction

// @f4 0x142a23530
namespace ns_init_fRadsMinDamageReduction {
// src: PC_PDB_2019 0x142a23530: fRadsMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a23530 and its atexit
// destructor 0x142b9a730.
SettingT<GameSettingCollection> fRadsMinDamageReduction("fRadsMinDamageReduction", 0.01f);
}   // namespace ns_init_fRadsMinDamageReduction

// @f4 0x142a235a0
namespace ns_init_fRicochetMaxChanceMult {
// src: PC_PDB_2019 0x142a235a0: fRicochetMaxChanceMult. One definition, two functions: its dynamic initializer 0x142a235a0 and its atexit
// destructor 0x142b9a770.
SettingT<GameSettingCollection> fRicochetMaxChanceMult("fRicochetMaxChanceMult", 0.25f);
}   // namespace ns_init_fRicochetMaxChanceMult

// @f4 0x142a23610
namespace ns_init_fRockitDamageBonusWeightMin {
// src: PC_PDB_2019 0x142a23610: fRockitDamageBonusWeightMin. One definition, two functions: its dynamic initializer 0x142a23610 and its atexit
// destructor 0x142b9a7b0.
SettingT<GameSettingCollection> fRockitDamageBonusWeightMin("fRockitDamageBonusWeightMin", 0.0f);
}   // namespace ns_init_fRockitDamageBonusWeightMin

// @f4 0x142a23680
namespace ns_init_fRockitDamageBonusWeightMult {
// src: PC_PDB_2019 0x142a23680: fRockitDamageBonusWeightMult. One definition, two functions: its dynamic initializer 0x142a23680 and its atexit
// destructor 0x142b9a7f0.
SettingT<GameSettingCollection> fRockitDamageBonusWeightMult("fRockitDamageBonusWeightMult", 0.0f);
}   // namespace ns_init_fRockitDamageBonusWeightMult

// @f4 0x142a236f0
namespace ns_init_fScopeSteadyAPDrainPerSec {
// src: PC_PDB_2019 0x142a236f0: fScopeSteadyAPDrainPerSec. One definition, two functions: its dynamic initializer 0x142a236f0 and its atexit
// destructor 0x142b9a830.
SettingT<GameSettingCollection> fScopeSteadyAPDrainPerSec("fScopeSteadyAPDrainPerSec", 10.0f);
}   // namespace ns_init_fScopeSteadyAPDrainPerSec

// @f4 0x142a23760
namespace ns_init_fShieldBaseFactor {
// src: PC_PDB_2019 0x142a23760: fShieldBaseFactor. One definition, two functions: its dynamic initializer 0x142a23760 and its atexit
// destructor 0x142b9a870.
SettingT<GameSettingCollection> fShieldBaseFactor("fShieldBaseFactor", 0.08f);
}   // namespace ns_init_fShieldBaseFactor

// @f4 0x142a237d0
namespace ns_init_fShieldBashMax {
// src: PC_PDB_2019 0x142a237d0: fShieldBashMax. One definition, two functions: its dynamic initializer 0x142a237d0 and its atexit
// destructor 0x142b9a8b0.
SettingT<GameSettingCollection> fShieldBashMax("fShieldBashMax", 0.5f);
}   // namespace ns_init_fShieldBashMax

// @f4 0x142a23840
namespace ns_init_fShieldBashMin {
// src: PC_PDB_2019 0x142a23840: fShieldBashMin. One definition, two functions: its dynamic initializer 0x142a23840 and its atexit
// destructor 0x142b9a8f0.
SettingT<GameSettingCollection> fShieldBashMin("fShieldBashMin", 0.1f);
}   // namespace ns_init_fShieldBashMin

// @f4 0x142a238b0
namespace ns_init_fShieldBashPCMax {
// src: PC_PDB_2019 0x142a238b0: fShieldBashPCMax. One definition, two functions: its dynamic initializer 0x142a238b0 and its atexit
// destructor 0x142b9a930.
SettingT<GameSettingCollection> fShieldBashPCMax("fShieldBashPCMax", 0.5f);
}   // namespace ns_init_fShieldBashPCMax

// @f4 0x142a23920
namespace ns_init_fShieldBashPCMin {
// src: PC_PDB_2019 0x142a23920: fShieldBashPCMin. One definition, two functions: its dynamic initializer 0x142a23920 and its atexit
// destructor 0x142b9a970.
SettingT<GameSettingCollection> fShieldBashPCMin("fShieldBashPCMin", 0.1f);
}   // namespace ns_init_fShieldBashPCMin

// @f4 0x142a23990
namespace ns_init_fShieldBashSkillUseBase {
// src: PC_PDB_2019 0x142a23990: fShieldBashSkillUseBase. One definition, two functions: its dynamic initializer 0x142a23990 and its atexit
// destructor 0x142b9a9b0.
SettingT<GameSettingCollection> fShieldBashSkillUseBase("fShieldBashSkillUseBase", 5.0f);
}   // namespace ns_init_fShieldBashSkillUseBase

// @f4 0x142a23a00
namespace ns_init_fShieldBashSkillUseMult {
// src: PC_PDB_2019 0x142a23a00: fShieldBashSkillUseMult. One definition, two functions: its dynamic initializer 0x142a23a00 and its atexit
// destructor 0x142b9a9f0.
SettingT<GameSettingCollection> fShieldBashSkillUseMult("fShieldBashSkillUseMult", 0.0f);
}   // namespace ns_init_fShieldBashSkillUseMult

// @f4 0x142a23a70
namespace ns_init_fShieldScalingFactor {
// src: PC_PDB_2019 0x142a23a70: fShieldScalingFactor. One definition, two functions: its dynamic initializer 0x142a23a70 and its atexit
// destructor 0x142b9aa30.
SettingT<GameSettingCollection> fShieldScalingFactor("fShieldScalingFactor", 0.25f);
}   // namespace ns_init_fShieldScalingFactor

// @f4 0x142a23ae0
namespace ns_init_fShockArmorBase {
// src: PC_PDB_2019 0x142a23ae0: fShockArmorBase. One definition, two functions: its dynamic initializer 0x142a23ae0 and its atexit
// destructor 0x142b9aa70.
SettingT<GameSettingCollection> fShockArmorBase("fShockArmorBase", 0.0f);
}   // namespace ns_init_fShockArmorBase

// @f4 0x142a23b50
namespace ns_init_fShockArmorDmgReductionExp {
// src: PC_PDB_2019 0x142a23b50: fShockArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a23b50 and its atexit
// destructor 0x142b9aab0.
SettingT<GameSettingCollection> fShockArmorDmgReductionExp("fShockArmorDmgReductionExp", 0.5f);
}   // namespace ns_init_fShockArmorDmgReductionExp

// @f4 0x142a23bc0
namespace ns_init_fShockArmorFactor {
// src: PC_PDB_2019 0x142a23bc0: fShockArmorFactor. One definition, two functions: its dynamic initializer 0x142a23bc0 and its atexit
// destructor 0x142b9aaf0.
SettingT<GameSettingCollection> fShockArmorFactor("fShockArmorFactor", 1.0f);
}   // namespace ns_init_fShockArmorFactor

// @f4 0x142a240d0
namespace ns_init_fVATSAutomaticMeleeDamageMult {
// src: PC_PDB_2019 0x142a240d0: fVATSAutomaticMeleeDamageMult. One definition, two functions: its dynamic initializer 0x142a240d0 and its atexit
// destructor 0x142b9adb0.
SettingT<GameSettingCollection> fVATSAutomaticMeleeDamageMult("fVATSAutomaticMeleeDamageMult", 2.0f);
}   // namespace ns_init_fVATSAutomaticMeleeDamageMult

// @f4 0x142a24220
namespace ns_init_fVATSCamTransRBRampDown {
// src: PC_PDB_2019 0x142a24220: fVATSCamTransRBRampDown. One definition, two functions: its dynamic initializer 0x142a24220 and its atexit
// destructor 0x142b9ae70.
SettingT<GameSettingCollection> fVATSCamTransRBRampDown("fVATSCamTransRBRampDown", 0.0f);
}   // namespace ns_init_fVATSCamTransRBRampDown

// @f4 0x142a24290
namespace ns_init_fVATSCamTransRBRampup {
// src: PC_PDB_2019 0x142a24290: fVATSCamTransRBRampup. One definition, two functions: its dynamic initializer 0x142a24290 and its atexit
// destructor 0x142b9aeb0.
SettingT<GameSettingCollection> fVATSCamTransRBRampup("fVATSCamTransRBRampup", 2.0f);
}   // namespace ns_init_fVATSCamTransRBRampup

// @f4 0x142a24300
namespace ns_init_fVATSCamTransRBStart {
// src: PC_PDB_2019 0x142a24300: fVATSCamTransRBStart. One definition, two functions: its dynamic initializer 0x142a24300 and its atexit
// destructor 0x142b9aef0.
SettingT<GameSettingCollection> fVATSCamTransRBStart("fVATSCamTransRBStart", 0.0f);
}   // namespace ns_init_fVATSCamTransRBStart

// @f4 0x142a243e0
namespace ns_init_fVATSCameraAutoMeleeHitTimeSec {
// src: PC_PDB_2019 0x142a243e0: fVATSCameraAutoMeleeHitTimeSec. One definition, two functions: its dynamic initializer 0x142a243e0 and its atexit
// destructor 0x142b9af70.
SettingT<GameSettingCollection> fVATSCameraAutoMeleeHitTimeSec("fVATSCameraAutoMeleeHitTimeSec", 1.0f);
}   // namespace ns_init_fVATSCameraAutoMeleeHitTimeSec

// @f4 0x142a244c0
namespace ns_init_fVATSCameraDollyMin {
// src: PC_PDB_2019 0x142a244c0: fVATSCameraDollyMin. One definition, two functions: its dynamic initializer 0x142a244c0 and its atexit
// destructor 0x142b9aff0.
SettingT<GameSettingCollection> fVATSCameraDollyMin("fVATSCameraDollyMin", 256.0f);
}   // namespace ns_init_fVATSCameraDollyMin

// @f4 0x142a24530
namespace ns_init_fVATSCameraDollyTime {
// src: PC_PDB_2019 0x142a24530: fVATSCameraDollyTime. One definition, two functions: its dynamic initializer 0x142a24530 and its atexit
// destructor 0x142b9b030.
SettingT<GameSettingCollection> fVATSCameraDollyTime("fVATSCameraDollyTime", 1.0f);
}   // namespace ns_init_fVATSCameraDollyTime

// @f4 0x142a245a0
namespace ns_init_fVATSCameraHitSec {
// src: PC_PDB_2019 0x142a245a0: fVATSCameraHitSec. One definition, two functions: its dynamic initializer 0x142a245a0 and its atexit
// destructor 0x142b9b070.
SettingT<GameSettingCollection> fVATSCameraHitSec("fVATSCameraHitSec", 2.0f);
}   // namespace ns_init_fVATSCameraHitSec

// @f4 0x142a246f0
namespace ns_init_fVATSCameraIntroShootHitSec {
// src: PC_PDB_2019 0x142a246f0: fVATSCameraIntroShootHitSec. One definition, two functions: its dynamic initializer 0x142a246f0 and its atexit
// destructor 0x142b9b130.
SettingT<GameSettingCollection> fVATSCameraIntroShootHitSec("fVATSCameraIntroShootHitSec", 1.5f);
}   // namespace ns_init_fVATSCameraIntroShootHitSec

// @f4 0x142a24760
namespace ns_init_fVATSCameraIntroShootMissSec {
// src: PC_PDB_2019 0x142a24760: fVATSCameraIntroShootMissSec. One definition, two functions: its dynamic initializer 0x142a24760 and its atexit
// destructor 0x142b9b170.
SettingT<GameSettingCollection> fVATSCameraIntroShootMissSec("fVATSCameraIntroShootMissSec", 1.0f);
}   // namespace ns_init_fVATSCameraIntroShootMissSec

// @f4 0x142a247d0
namespace ns_init_fVATSCameraMinTime {
// src: PC_PDB_2019 0x142a247d0: fVATSCameraMinTime. One definition, two functions: its dynamic initializer 0x142a247d0 and its atexit
// destructor 0x142b9b1b0.
SettingT<GameSettingCollection> fVATSCameraMinTime("fVATSCameraMinTime", 0.1f);
}   // namespace ns_init_fVATSCameraMinTime

// @f4 0x142a24b50
namespace ns_init_fVATSChanceConeDistanceMult {
// src: PC_PDB_2019 0x142a24b50: fVATSChanceConeDistanceMult. One definition, two functions: its dynamic initializer 0x142a24b50 and its atexit
// destructor 0x142b9b3b0.
SettingT<GameSettingCollection> fVATSChanceConeDistanceMult("fVATSChanceConeDistanceMult", 400.0f);
}   // namespace ns_init_fVATSChanceConeDistanceMult

// @f4 0x142a24c30
namespace ns_init_fVATSChanceDistanceMultiplier {
// src: PC_PDB_2019 0x142a24c30: fVATSChanceDistanceMultiplier. One definition, two functions: its dynamic initializer 0x142a24c30 and its atexit
// destructor 0x142b9b430.
SettingT<GameSettingCollection> fVATSChanceDistanceMultiplier("fVATSChanceDistanceMultiplier", 1.0f);
}   // namespace ns_init_fVATSChanceDistanceMultiplier

// @f4 0x142a24ca0
namespace ns_init_fVATSChanceDistanceOffset {
// src: PC_PDB_2019 0x142a24ca0: fVATSChanceDistanceOffset. One definition, two functions: its dynamic initializer 0x142a24ca0 and its atexit
// destructor 0x142b9b470.
SettingT<GameSettingCollection> fVATSChanceDistanceOffset("fVATSChanceDistanceOffset", 0.001f);
}   // namespace ns_init_fVATSChanceDistanceOffset

// @f4 0x142a24d10
namespace ns_init_fVATSChanceDistanceTermMin {
// src: PC_PDB_2019 0x142a24d10: fVATSChanceDistanceTermMin. One definition, two functions: its dynamic initializer 0x142a24d10 and its atexit
// destructor 0x142b9b4b0.
SettingT<GameSettingCollection> fVATSChanceDistanceTermMin("fVATSChanceDistanceTermMin", 0.01f);
}   // namespace ns_init_fVATSChanceDistanceTermMin

// @f4 0x142a24d80
namespace ns_init_fVATSChanceNonActorBodyTerm {
// src: PC_PDB_2019 0x142a24d80: fVATSChanceNonActorBodyTerm. One definition, two functions: its dynamic initializer 0x142a24d80 and its atexit
// destructor 0x142b9b4f0.
SettingT<GameSettingCollection> fVATSChanceNonActorBodyTerm("fVATSChanceNonActorBodyTerm", 100.0f);
}   // namespace ns_init_fVATSChanceNonActorBodyTerm

// @f4 0x142a24e60
namespace ns_init_fVATSChancePartVisibilityMax {
// src: PC_PDB_2019 0x142a24e60: fVATSChancePartVisibilityMax. One definition, two functions: its dynamic initializer 0x142a24e60 and its atexit
// destructor 0x142b9b570.
SettingT<GameSettingCollection> fVATSChancePartVisibilityMax("fVATSChancePartVisibilityMax", 0.8f);
}   // namespace ns_init_fVATSChancePartVisibilityMax

// @f4 0x142a25090
namespace ns_init_fVATSChanceWeaponPerceptionOffset {
// src: PC_PDB_2019 0x142a25090: fVATSChanceWeaponPerceptionOffset. One definition, two functions: its dynamic initializer 0x142a25090 and its atexit
// destructor 0x142b9b6b0.
SettingT<GameSettingCollection> fVATSChanceWeaponPerceptionOffset("fVATSChanceWeaponPerceptionOffset", 0.0f);
}   // namespace ns_init_fVATSChanceWeaponPerceptionOffset

// @f4 0x142a25100
namespace ns_init_fVATSCommandIntroTime {
// src: PC_PDB_2019 0x142a25100: fVATSCommandIntroTime. One definition, two functions: its dynamic initializer 0x142a25100 and its atexit
// destructor 0x142b9b6f0.
SettingT<GameSettingCollection> fVATSCommandIntroTime("fVATSCommandIntroTime", 0.1f);
}   // namespace ns_init_fVATSCommandIntroTime

// @f4 0x142a25aa0
namespace ns_init_fVATSPlayerMenuDamageMult {
// src: PC_PDB_2019 0x142a25aa0: fVATSPlayerMenuDamageMult. One definition, two functions: its dynamic initializer 0x142a25aa0 and its atexit
// destructor 0x142b9bc70.
SettingT<GameSettingCollection> fVATSPlayerMenuDamageMult("fVATSPlayerMenuDamageMult", 1.0f);
}   // namespace ns_init_fVATSPlayerMenuDamageMult

// @f4 0x142a25b10
namespace ns_init_fVATSRangeSpreadMax {
// src: PC_PDB_2019 0x142a25b10: fVATSRangeSpreadMax. One definition, two functions: its dynamic initializer 0x142a25b10 and its atexit
// destructor 0x142b9bcb0.
SettingT<GameSettingCollection> fVATSRangeSpreadMax("fVATSRangeSpreadMax", 2.0f);
}   // namespace ns_init_fVATSRangeSpreadMax

// @f4 0x142a25b80
namespace ns_init_fVATSRangeSpreadUncertainty {
// src: PC_PDB_2019 0x142a25b80: fVATSRangeSpreadUncertainty. One definition, two functions: its dynamic initializer 0x142a25b80 and its atexit
// destructor 0x142b9bcf0.
SettingT<GameSettingCollection> fVATSRangeSpreadUncertainty("fVATSRangeSpreadUncertainty", 0.2f);
}   // namespace ns_init_fVATSRangeSpreadUncertainty

// @f4 0x142a25bf0
namespace ns_init_fVATSSafetyMaxAttackTime {
// src: PC_PDB_2019 0x142a25bf0: fVATSSafetyMaxAttackTime. One definition, two functions: its dynamic initializer 0x142a25bf0 and its atexit
// destructor 0x142b9bd30.
SettingT<GameSettingCollection> fVATSSafetyMaxAttackTime("fVATSSafetyMaxAttackTime", 8.0f);
}   // namespace ns_init_fVATSSafetyMaxAttackTime

// @f4 0x142a25e90
namespace ns_init_fVATSSkillFactor {
// src: PC_PDB_2019 0x142a25e90: fVATSSkillFactor. One definition, two functions: its dynamic initializer 0x142a25e90 and its atexit
// destructor 0x142b9beb0.
SettingT<GameSettingCollection> fVATSSkillFactor("fVATSSkillFactor", 1.0f);
}   // namespace ns_init_fVATSSkillFactor

// @f4 0x142a25f70
namespace ns_init_fVATSStealthMult {
// src: PC_PDB_2019 0x142a25f70: fVATSStealthMult. One definition, two functions: its dynamic initializer 0x142a25f70 and its atexit
// destructor 0x142b9bf30.
SettingT<GameSettingCollection> fVATSStealthMult("fVATSStealthMult", 0.5f);
}   // namespace ns_init_fVATSStealthMult

// @f4 0x142a25fe0
namespace ns_init_fVATSStrangerDistance {
// src: PC_PDB_2019 0x142a25fe0: fVATSStrangerDistance. One definition, two functions: its dynamic initializer 0x142a25fe0 and its atexit
// destructor 0x142b9bf70.
SettingT<GameSettingCollection> fVATSStrangerDistance("fVATSStrangerDistance", 256.0f);
}   // namespace ns_init_fVATSStrangerDistance

// @f4 0x142a26050
namespace ns_init_fVATSStrangerMaxDistance {
// src: PC_PDB_2019 0x142a26050: fVATSStrangerMaxDistance. One definition, two functions: its dynamic initializer 0x142a26050 and its atexit
// destructor 0x142b9bfb0.
SettingT<GameSettingCollection> fVATSStrangerMaxDistance("fVATSStrangerMaxDistance", 1000.0f);
}   // namespace ns_init_fVATSStrangerMaxDistance

// @f4 0x142a260c0
namespace ns_init_fVATSStrangerMaxHPPerc {
// src: PC_PDB_2019 0x142a260c0: fVATSStrangerMaxHPPerc. One definition, two functions: its dynamic initializer 0x142a260c0 and its atexit
// destructor 0x142b9bff0.
SettingT<GameSettingCollection> fVATSStrangerMaxHPPerc("fVATSStrangerMaxHPPerc", 0.0f);
}   // namespace ns_init_fVATSStrangerMaxHPPerc

// @f4 0x142a26130
namespace ns_init_fVATSTargetMaxNavmeshZOffsetAbove {
// src: PC_PDB_2019 0x142a26130: fVATSTargetMaxNavmeshZOffsetAbove. One definition, two functions: its dynamic initializer 0x142a26130 and its atexit
// destructor 0x142b9c030.
SettingT<GameSettingCollection> fVATSTargetMaxNavmeshZOffsetAbove("fVATSTargetMaxNavmeshZOffsetAbove", 200.0f);
}   // namespace ns_init_fVATSTargetMaxNavmeshZOffsetAbove

// @f4 0x142a261a0
namespace ns_init_fVATSTargetMaxNavmeshZOffsetBelow {
// src: PC_PDB_2019 0x142a261a0: fVATSTargetMaxNavmeshZOffsetBelow. One definition, two functions: its dynamic initializer 0x142a261a0 and its atexit
// destructor 0x142b9c070.
SettingT<GameSettingCollection> fVATSTargetMaxNavmeshZOffsetBelow("fVATSTargetMaxNavmeshZOffsetBelow", 30.0f);
}   // namespace ns_init_fVATSTargetMaxNavmeshZOffsetBelow

// @f4 0x142a26210
namespace ns_init_fVATSThrownWeaponRangeMult {
// src: PC_PDB_2019 0x142a26210: fVATSThrownWeaponRangeMult. One definition, two functions: its dynamic initializer 0x142a26210 and its atexit
// destructor 0x142b9c0b0.
SettingT<GameSettingCollection> fVATSThrownWeaponRangeMult("fVATSThrownWeaponRangeMult", 2.0f);
}   // namespace ns_init_fVATSThrownWeaponRangeMult

// @f4 0x142a26280
namespace ns_init_fWeaponAccuracyConeOfFireNormalizationMax {
// src: PC_PDB_2019 0x142a26280: fWeaponAccuracyConeOfFireNormalizationMax. One definition, two functions: its dynamic initializer 0x142a26280 and its atexit
// destructor 0x142b9c0f0.
SettingT<GameSettingCollection> fWeaponAccuracyConeOfFireNormalizationMax("fWeaponAccuracyConeOfFireNormalizationMax", 20.0f);
}   // namespace ns_init_fWeaponAccuracyConeOfFireNormalizationMax

// @f4 0x142a262f0
namespace ns_init_fWeaponAccuracyConeOfFireNormalizationMin {
// src: PC_PDB_2019 0x142a262f0: fWeaponAccuracyConeOfFireNormalizationMin. One definition, two functions: its dynamic initializer 0x142a262f0 and its atexit
// destructor 0x142b9c130.
SettingT<GameSettingCollection> fWeaponAccuracyConeOfFireNormalizationMin("fWeaponAccuracyConeOfFireNormalizationMin", 0.0f);
}   // namespace ns_init_fWeaponAccuracyConeOfFireNormalizationMin

// @f4 0x142a26360
namespace ns_init_fWeaponAccuracyConeOfFireWeight {
// src: PC_PDB_2019 0x142a26360: fWeaponAccuracyConeOfFireWeight. One definition, two functions: its dynamic initializer 0x142a26360 and its atexit
// destructor 0x142b9c170.
SettingT<GameSettingCollection> fWeaponAccuracyConeOfFireWeight("fWeaponAccuracyConeOfFireWeight", 0.6f);
}   // namespace ns_init_fWeaponAccuracyConeOfFireWeight

// @f4 0x142a26440
namespace ns_init_fWeaponAccuracyFOVNormalizationMin {
// src: PC_PDB_2019 0x142a26440: fWeaponAccuracyFOVNormalizationMin. One definition, two functions: its dynamic initializer 0x142a26440 and its atexit
// destructor 0x142b9c1f0.
SettingT<GameSettingCollection> fWeaponAccuracyFOVNormalizationMin("fWeaponAccuracyFOVNormalizationMin", 0.0f);
}   // namespace ns_init_fWeaponAccuracyFOVNormalizationMin

// @f4 0x142a26520
namespace ns_init_fWeaponAccuracyRecoilNormalizationMax {
// src: PC_PDB_2019 0x142a26520: fWeaponAccuracyRecoilNormalizationMax. One definition, two functions: its dynamic initializer 0x142a26520 and its atexit
// destructor 0x142b9c270.
SettingT<GameSettingCollection> fWeaponAccuracyRecoilNormalizationMax("fWeaponAccuracyRecoilNormalizationMax", 30.0f);
}   // namespace ns_init_fWeaponAccuracyRecoilNormalizationMax

// @f4 0x142a26590
namespace ns_init_fWeaponAccuracyRecoilNormalizationMin {
// src: PC_PDB_2019 0x142a26590: fWeaponAccuracyRecoilNormalizationMin. One definition, two functions: its dynamic initializer 0x142a26590 and its atexit
// destructor 0x142b9c2b0.
SettingT<GameSettingCollection> fWeaponAccuracyRecoilNormalizationMin("fWeaponAccuracyRecoilNormalizationMin", 0.0f);
}   // namespace ns_init_fWeaponAccuracyRecoilNormalizationMin

// @f4 0x142a26600
namespace ns_init_fWeaponAccuracyRecoilWeight {
// src: PC_PDB_2019 0x142a26600: fWeaponAccuracyRecoilWeight. One definition, two functions: its dynamic initializer 0x142a26600 and its atexit
// destructor 0x142b9c2f0.
SettingT<GameSettingCollection> fWeaponAccuracyRecoilWeight("fWeaponAccuracyRecoilWeight", 0.2f);
}   // namespace ns_init_fWeaponAccuracyRecoilWeight

// @f4 0x142a266e0
namespace ns_init_fWeaponBashMin {
// src: PC_PDB_2019 0x142a266e0: fWeaponBashMin. One definition, two functions: its dynamic initializer 0x142a266e0 and its atexit
// destructor 0x142b9c370.
SettingT<GameSettingCollection> fWeaponBashMin("fWeaponBashMin", 0.1f);
}   // namespace ns_init_fWeaponBashMin

// @f4 0x142a267c0
namespace ns_init_fWeaponBashPCMin {
// src: PC_PDB_2019 0x142a267c0: fWeaponBashPCMin. One definition, two functions: its dynamic initializer 0x142a267c0 and its atexit
// destructor 0x142b9c3f0.
SettingT<GameSettingCollection> fWeaponBashPCMin("fWeaponBashPCMin", 0.1f);
}   // namespace ns_init_fWeaponBashPCMin

// @f4 0x142a26830
namespace ns_init_fWeaponBashSkillUseBase {
// src: PC_PDB_2019 0x142a26830: fWeaponBashSkillUseBase. One definition, two functions: its dynamic initializer 0x142a26830 and its atexit
// destructor 0x142b9c430.
SettingT<GameSettingCollection> fWeaponBashSkillUseBase("fWeaponBashSkillUseBase", 1.0f);
}   // namespace ns_init_fWeaponBashSkillUseBase

// @f4 0x142a268a0
namespace ns_init_fWeaponBashSkillUseMult {
// src: PC_PDB_2019 0x142a268a0: fWeaponBashSkillUseMult. One definition, two functions: its dynamic initializer 0x142a268a0 and its atexit
// destructor 0x142b9c470.
SettingT<GameSettingCollection> fWeaponBashSkillUseMult("fWeaponBashSkillUseMult", 0.0f);
}   // namespace ns_init_fWeaponBashSkillUseMult

// @f4 0x142a26910
namespace ns_init_fWeaponBlockSkillUseBase {
// src: PC_PDB_2019 0x142a26910: fWeaponBlockSkillUseBase. One definition, two functions: its dynamic initializer 0x142a26910 and its atexit
// destructor 0x142b9c4b0.
SettingT<GameSettingCollection> fWeaponBlockSkillUseBase("fWeaponBlockSkillUseBase", 0.0f);
}   // namespace ns_init_fWeaponBlockSkillUseBase

// @f4 0x142a26980
namespace ns_init_fWeaponBlockSkillUseMult {
// src: PC_PDB_2019 0x142a26980: fWeaponBlockSkillUseMult. One definition, two functions: its dynamic initializer 0x142a26980 and its atexit
// destructor 0x142b9c4f0.
SettingT<GameSettingCollection> fWeaponBlockSkillUseMult("fWeaponBlockSkillUseMult", 1.0f);
}   // namespace ns_init_fWeaponBlockSkillUseMult

// @f4 0x142a269f0
namespace ns_init_fWeaponClutterKnockBipedScale {
// src: PC_PDB_2019 0x142a269f0: fWeaponClutterKnockBipedScale. One definition, two functions: its dynamic initializer 0x142a269f0 and its atexit
// destructor 0x142b9c530.
SettingT<GameSettingCollection> fWeaponClutterKnockBipedScale("fWeaponClutterKnockBipedScale", 5.0f);
}   // namespace ns_init_fWeaponClutterKnockBipedScale

// @f4 0x142a26a60
namespace ns_init_fWeaponClutterKnockMaxWeaponMass {
// src: PC_PDB_2019 0x142a26a60: fWeaponClutterKnockMaxWeaponMass. One definition, two functions: its dynamic initializer 0x142a26a60 and its atexit
// destructor 0x142b9c570.
SettingT<GameSettingCollection> fWeaponClutterKnockMaxWeaponMass("fWeaponClutterKnockMaxWeaponMass", 5.0f);
}   // namespace ns_init_fWeaponClutterKnockMaxWeaponMass

// @f4 0x142a26ad0
namespace ns_init_fWeaponClutterKnockMinClutterMass {
// src: PC_PDB_2019 0x142a26ad0: fWeaponClutterKnockMinClutterMass. One definition, two functions: its dynamic initializer 0x142a26ad0 and its atexit
// destructor 0x142b9c5b0.
SettingT<GameSettingCollection> fWeaponClutterKnockMinClutterMass("fWeaponClutterKnockMinClutterMass", 15.0f);
}   // namespace ns_init_fWeaponClutterKnockMinClutterMass

// @f4 0x142a26d00
namespace ns_init_fWeaponConditionJam3 {
// src: PC_PDB_2019 0x142a26d00: fWeaponConditionJam3. One definition, two functions: its dynamic initializer 0x142a26d00 and its atexit
// destructor 0x142b9c6f0.
SettingT<GameSettingCollection> fWeaponConditionJam3("fWeaponConditionJam3", 0.1f);
}   // namespace ns_init_fWeaponConditionJam3

// @f4 0x142a26d70
namespace ns_init_fWeaponConditionJam4 {
// src: PC_PDB_2019 0x142a26d70: fWeaponConditionJam4. One definition, two functions: its dynamic initializer 0x142a26d70 and its atexit
// destructor 0x142b9c730.
SettingT<GameSettingCollection> fWeaponConditionJam4("fWeaponConditionJam4", 0.05f);
}   // namespace ns_init_fWeaponConditionJam4

// @f4 0x142a26de0
namespace ns_init_fWeaponConditionJam5 {
// src: PC_PDB_2019 0x142a26de0: fWeaponConditionJam5. One definition, two functions: its dynamic initializer 0x142a26de0 and its atexit
// destructor 0x142b9c770.
SettingT<GameSettingCollection> fWeaponConditionJam5("fWeaponConditionJam5", 0.0f);
}   // namespace ns_init_fWeaponConditionJam5

// @f4 0x142a26e50
namespace ns_init_fWeaponConditionJam6 {
// src: PC_PDB_2019 0x142a26e50: fWeaponConditionJam6. One definition, two functions: its dynamic initializer 0x142a26e50 and its atexit
// destructor 0x142b9c7b0.
SettingT<GameSettingCollection> fWeaponConditionJam6("fWeaponConditionJam6", 0.0f);
}   // namespace ns_init_fWeaponConditionJam6

// @f4 0x142a26f30
namespace ns_init_fWeaponConditionJam8 {
// src: PC_PDB_2019 0x142a26f30: fWeaponConditionJam8. One definition, two functions: its dynamic initializer 0x142a26f30 and its atexit
// destructor 0x142b9c830.
SettingT<GameSettingCollection> fWeaponConditionJam8("fWeaponConditionJam8", 0.0f);
}   // namespace ns_init_fWeaponConditionJam8

// @f4 0x142a27080
namespace ns_init_fWeaponConditionRateOfFire1 {
// src: PC_PDB_2019 0x142a27080: fWeaponConditionRateOfFire1. One definition, two functions: its dynamic initializer 0x142a27080 and its atexit
// destructor 0x142b9c8f0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire1("fWeaponConditionRateOfFire1", 0.5f);
}   // namespace ns_init_fWeaponConditionRateOfFire1

// @f4 0x142a27160
namespace ns_init_fWeaponConditionRateOfFire3 {
// src: PC_PDB_2019 0x142a27160: fWeaponConditionRateOfFire3. One definition, two functions: its dynamic initializer 0x142a27160 and its atexit
// destructor 0x142b9c970.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire3("fWeaponConditionRateOfFire3", 0.6f);
}   // namespace ns_init_fWeaponConditionRateOfFire3

// @f4 0x142a271d0
namespace ns_init_fWeaponConditionRateOfFire4 {
// src: PC_PDB_2019 0x142a271d0: fWeaponConditionRateOfFire4. One definition, two functions: its dynamic initializer 0x142a271d0 and its atexit
// destructor 0x142b9c9b0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire4("fWeaponConditionRateOfFire4", 0.65f);
}   // namespace ns_init_fWeaponConditionRateOfFire4

// @f4 0x142a27240
namespace ns_init_fWeaponConditionRateOfFire5 {
// src: PC_PDB_2019 0x142a27240: fWeaponConditionRateOfFire5. One definition, two functions: its dynamic initializer 0x142a27240 and its atexit
// destructor 0x142b9c9f0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire5("fWeaponConditionRateOfFire5", 0.7f);
}   // namespace ns_init_fWeaponConditionRateOfFire5

// @f4 0x142a272b0
namespace ns_init_fWeaponConditionRateOfFire6 {
// src: PC_PDB_2019 0x142a272b0: fWeaponConditionRateOfFire6. One definition, two functions: its dynamic initializer 0x142a272b0 and its atexit
// destructor 0x142b9ca30.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire6("fWeaponConditionRateOfFire6", 0.75f);
}   // namespace ns_init_fWeaponConditionRateOfFire6

// @f4 0x142a27320
namespace ns_init_fWeaponConditionRateOfFire7 {
// src: PC_PDB_2019 0x142a27320: fWeaponConditionRateOfFire7. One definition, two functions: its dynamic initializer 0x142a27320 and its atexit
// destructor 0x142b9ca70.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire7("fWeaponConditionRateOfFire7", 0.8f);
}   // namespace ns_init_fWeaponConditionRateOfFire7

// @f4 0x142a27390
namespace ns_init_fWeaponConditionRateOfFire8 {
// src: PC_PDB_2019 0x142a27390: fWeaponConditionRateOfFire8. One definition, two functions: its dynamic initializer 0x142a27390 and its atexit
// destructor 0x142b9cab0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire8("fWeaponConditionRateOfFire8", 0.85f);
}   // namespace ns_init_fWeaponConditionRateOfFire8

// @f4 0x142a27400
namespace ns_init_fWeaponConditionRateOfFire9 {
// src: PC_PDB_2019 0x142a27400: fWeaponConditionRateOfFire9. One definition, two functions: its dynamic initializer 0x142a27400 and its atexit
// destructor 0x142b9caf0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire9("fWeaponConditionRateOfFire9", 0.9f);
}   // namespace ns_init_fWeaponConditionRateOfFire9

// @f4 0x142a27470
namespace ns_init_fWeaponConditionReloadJam10 {
// src: PC_PDB_2019 0x142a27470: fWeaponConditionReloadJam10. One definition, two functions: its dynamic initializer 0x142a27470 and its atexit
// destructor 0x142b9cb30.
SettingT<GameSettingCollection> fWeaponConditionReloadJam10("fWeaponConditionReloadJam10", 0.0f);
}   // namespace ns_init_fWeaponConditionReloadJam10

// @f4 0x142a274e0
namespace ns_init_fWeaponConditionReloadJam1 {
// src: PC_PDB_2019 0x142a274e0: fWeaponConditionReloadJam1. One definition, two functions: its dynamic initializer 0x142a274e0 and its atexit
// destructor 0x142b9cb70.
SettingT<GameSettingCollection> fWeaponConditionReloadJam1("fWeaponConditionReloadJam1", 1.0f);
}   // namespace ns_init_fWeaponConditionReloadJam1

// @f4 0x142a27550
namespace ns_init_fWeaponConditionReloadJam2 {
// src: PC_PDB_2019 0x142a27550: fWeaponConditionReloadJam2. One definition, two functions: its dynamic initializer 0x142a27550 and its atexit
// destructor 0x142b9cbb0.
SettingT<GameSettingCollection> fWeaponConditionReloadJam2("fWeaponConditionReloadJam2", 0.75f);
}   // namespace ns_init_fWeaponConditionReloadJam2

// @f4 0x142a275c0
namespace ns_init_fWeaponConditionReloadJam3 {
// src: PC_PDB_2019 0x142a275c0: fWeaponConditionReloadJam3. One definition, two functions: its dynamic initializer 0x142a275c0 and its atexit
// destructor 0x142b9cbf0.
SettingT<GameSettingCollection> fWeaponConditionReloadJam3("fWeaponConditionReloadJam3", 0.5f);
}   // namespace ns_init_fWeaponConditionReloadJam3

// @f4 0x142a276a0
namespace ns_init_fWeaponConditionReloadJam5 {
// src: PC_PDB_2019 0x142a276a0: fWeaponConditionReloadJam5. One definition, two functions: its dynamic initializer 0x142a276a0 and its atexit
// destructor 0x142b9cc70.
SettingT<GameSettingCollection> fWeaponConditionReloadJam5("fWeaponConditionReloadJam5", 0.1f);
}   // namespace ns_init_fWeaponConditionReloadJam5

// @f4 0x142a27710
namespace ns_init_fWeaponConditionReloadJam6 {
// src: PC_PDB_2019 0x142a27710: fWeaponConditionReloadJam6. One definition, two functions: its dynamic initializer 0x142a27710 and its atexit
// destructor 0x142b9ccb0.
SettingT<GameSettingCollection> fWeaponConditionReloadJam6("fWeaponConditionReloadJam6", 0.0f);
}   // namespace ns_init_fWeaponConditionReloadJam6

// @f4 0x142a27780
namespace ns_init_fWeaponConditionReloadJam7 {
// src: PC_PDB_2019 0x142a27780: fWeaponConditionReloadJam7. One definition, two functions: its dynamic initializer 0x142a27780 and its atexit
// destructor 0x142b9ccf0.
SettingT<GameSettingCollection> fWeaponConditionReloadJam7("fWeaponConditionReloadJam7", 0.0f);
}   // namespace ns_init_fWeaponConditionReloadJam7

// @f4 0x142a277f0
namespace ns_init_fWeaponConditionReloadJam8 {
// src: PC_PDB_2019 0x142a277f0: fWeaponConditionReloadJam8. One definition, two functions: its dynamic initializer 0x142a277f0 and its atexit
// destructor 0x142b9cd30.
SettingT<GameSettingCollection> fWeaponConditionReloadJam8("fWeaponConditionReloadJam8", 0.0f);
}   // namespace ns_init_fWeaponConditionReloadJam8

// @f4 0x142a27860
namespace ns_init_fWeaponConditionReloadJam9 {
// src: PC_PDB_2019 0x142a27860: fWeaponConditionReloadJam9. One definition, two functions: its dynamic initializer 0x142a27860 and its atexit
// destructor 0x142b9cd70.
SettingT<GameSettingCollection> fWeaponConditionReloadJam9("fWeaponConditionReloadJam9", 0.0f);
}   // namespace ns_init_fWeaponConditionReloadJam9

// @f4 0x142a278d0
namespace ns_init_fWeaponConditionSpread10 {
// src: PC_PDB_2019 0x142a278d0: fWeaponConditionSpread10. One definition, two functions: its dynamic initializer 0x142a278d0 and its atexit
// destructor 0x142b9cdb0.
SettingT<GameSettingCollection> fWeaponConditionSpread10("fWeaponConditionSpread10", 0.0f);
}   // namespace ns_init_fWeaponConditionSpread10

// @f4 0x142a27b00
namespace ns_init_fWeaponConditionSpread5 {
// src: PC_PDB_2019 0x142a27b00: fWeaponConditionSpread5. One definition, two functions: its dynamic initializer 0x142a27b00 and its atexit
// destructor 0x142b9cef0.
SettingT<GameSettingCollection> fWeaponConditionSpread5("fWeaponConditionSpread5", 0.5f);
}   // namespace ns_init_fWeaponConditionSpread5

// @f4 0x142a27be0
namespace ns_init_fWeaponConditionSpread7 {
// src: PC_PDB_2019 0x142a27be0: fWeaponConditionSpread7. One definition, two functions: its dynamic initializer 0x142a27be0 and its atexit
// destructor 0x142b9cf70.
SettingT<GameSettingCollection> fWeaponConditionSpread7("fWeaponConditionSpread7", 0.3f);
}   // namespace ns_init_fWeaponConditionSpread7

// @f4 0x142a27c50
namespace ns_init_fWeaponConditionSpread8 {
// src: PC_PDB_2019 0x142a27c50: fWeaponConditionSpread8. One definition, two functions: its dynamic initializer 0x142a27c50 and its atexit
// destructor 0x142b9cfb0.
SettingT<GameSettingCollection> fWeaponConditionSpread8("fWeaponConditionSpread8", 0.2f);
}   // namespace ns_init_fWeaponConditionSpread8

// @f4 0x142a27d30
namespace ns_init_fWeaponTwoHandedAnimationSpeedMult {
// src: PC_PDB_2019 0x142a27d30: fWeaponTwoHandedAnimationSpeedMult. One definition, two functions: its dynamic initializer 0x142a27d30 and its atexit
// destructor 0x142b9d030.
SettingT<GameSettingCollection> fWeaponTwoHandedAnimationSpeedMult("fWeaponTwoHandedAnimationSpeedMult", 1.5f);
}   // namespace ns_init_fWeaponTwoHandedAnimationSpeedMult

// @f4 0x142a27da0
namespace ns_init_iAICombatMaxAllySummonCount {
// src: PC_PDB_2019 0x142a27da0: iAICombatMaxAllySummonCount. One definition, two functions: its dynamic initializer 0x142a27da0 and its atexit
// destructor 0x142b9d070.
SettingT<GameSettingCollection> iAICombatMaxAllySummonCount("iAICombatMaxAllySummonCount", 3);
}   // namespace ns_init_iAICombatMaxAllySummonCount

// @f4 0x142a27e00
namespace ns_init_iAICombatMinDetection {
// src: PC_PDB_2019 0x142a27e00: iAICombatMinDetection. One definition, two functions: its dynamic initializer 0x142a27e00 and its atexit
// destructor 0x142b9d0b0.
SettingT<GameSettingCollection> iAICombatMinDetection("iAICombatMinDetection", -50);
}   // namespace ns_init_iAICombatMinDetection

// @f4 0x142a27e60
namespace ns_init_iAICombatRestoreHealthPercentage {
// src: PC_PDB_2019 0x142a27e60: iAICombatRestoreHealthPercentage. One definition, two functions: its dynamic initializer 0x142a27e60 and its atexit
// destructor 0x142b9d0f0.
SettingT<GameSettingCollection> iAICombatRestoreHealthPercentage("iAICombatRestoreHealthPercentage", 30);
}   // namespace ns_init_iAICombatRestoreHealthPercentage

// @f4 0x142a27ec0
namespace ns_init_iAICombatRestoreMagickaPercentage {
// src: PC_PDB_2019 0x142a27ec0: iAICombatRestoreMagickaPercentage. One definition, two functions: its dynamic initializer 0x142a27ec0 and its atexit
// destructor 0x142b9d130.
SettingT<GameSettingCollection> iAICombatRestoreMagickaPercentage("iAICombatRestoreMagickaPercentage", 30);
}   // namespace ns_init_iAICombatRestoreMagickaPercentage

// @f4 0x142a27f20
namespace ns_init_iAIFleeMaxHitCount {
// src: PC_PDB_2019 0x142a27f20: iAIFleeMaxHitCount. One definition, two functions: its dynamic initializer 0x142a27f20 and its atexit
// destructor 0x142b9d170.
SettingT<GameSettingCollection> iAIFleeMaxHitCount("iAIFleeMaxHitCount", 3);
}   // namespace ns_init_iAIFleeMaxHitCount

// @f4 0x142a27f80
namespace ns_init_iAINPCRacePowerChance {
// src: PC_PDB_2019 0x142a27f80: iAINPCRacePowerChance. One definition, two functions: its dynamic initializer 0x142a27f80 and its atexit
// destructor 0x142b9d1b0.
SettingT<GameSettingCollection> iAINPCRacePowerChance("iAINPCRacePowerChance", 5);
}   // namespace ns_init_iAINPCRacePowerChance

// @f4 0x142a27fe0
namespace ns_init_iAimingNumIterations {
// src: PC_PDB_2019 0x142a27fe0: iAimingNumIterations. One definition, two functions: its dynamic initializer 0x142a27fe0 and its atexit
// destructor 0x142b9d1f0.
SettingT<GameSettingCollection> iAimingNumIterations("iAimingNumIterations", 10);
}   // namespace ns_init_iAimingNumIterations

// @f4 0x142a28040
namespace ns_init_iArmorDamageBootsChance {
// src: PC_PDB_2019 0x142a28040: iArmorDamageBootsChance. One definition, two functions: its dynamic initializer 0x142a28040 and its atexit
// destructor 0x142b9d230.
SettingT<GameSettingCollection> iArmorDamageBootsChance("iArmorDamageBootsChance", 10);
}   // namespace ns_init_iArmorDamageBootsChance

// @f4 0x142a280a0
namespace ns_init_iArmorDamageCuirassChance {
// src: PC_PDB_2019 0x142a280a0: iArmorDamageCuirassChance. One definition, two functions: its dynamic initializer 0x142a280a0 and its atexit
// destructor 0x142b9d270.
SettingT<GameSettingCollection> iArmorDamageCuirassChance("iArmorDamageCuirassChance", 25);
}   // namespace ns_init_iArmorDamageCuirassChance

// @f4 0x142a28100
namespace ns_init_iArmorDamageGauntletsChance {
// src: PC_PDB_2019 0x142a28100: iArmorDamageGauntletsChance. One definition, two functions: its dynamic initializer 0x142a28100 and its atexit
// destructor 0x142b9d2b0.
SettingT<GameSettingCollection> iArmorDamageGauntletsChance("iArmorDamageGauntletsChance", 10);
}   // namespace ns_init_iArmorDamageGauntletsChance

// @f4 0x142a28160
namespace ns_init_iArmorDamageGreavesChance {
// src: PC_PDB_2019 0x142a28160: iArmorDamageGreavesChance. One definition, two functions: its dynamic initializer 0x142a28160 and its atexit
// destructor 0x142b9d2f0.
SettingT<GameSettingCollection> iArmorDamageGreavesChance("iArmorDamageGreavesChance", 15);
}   // namespace ns_init_iArmorDamageGreavesChance

// @f4 0x142a281c0
namespace ns_init_iArmorDamageHelmChance {
// src: PC_PDB_2019 0x142a281c0: iArmorDamageHelmChance. One definition, two functions: its dynamic initializer 0x142a281c0 and its atexit
// destructor 0x142b9d330.
SettingT<GameSettingCollection> iArmorDamageHelmChance("iArmorDamageHelmChance", 10);
}   // namespace ns_init_iArmorDamageHelmChance

// @f4 0x142a28220
namespace ns_init_iArmorDamageShieldChance {
// src: PC_PDB_2019 0x142a28220: iArmorDamageShieldChance. One definition, two functions: its dynamic initializer 0x142a28220 and its atexit
// destructor 0x142b9d370.
SettingT<GameSettingCollection> iArmorDamageShieldChance("iArmorDamageShieldChance", 30);
}   // namespace ns_init_iArmorDamageShieldChance

// @f4 0x142a28280
namespace ns_init_iArrowInventoryChance {
// src: PC_PDB_2019 0x142a28280: iArrowInventoryChance. One definition, two functions: its dynamic initializer 0x142a28280 and its atexit
// destructor 0x142b9d3b0.
SettingT<GameSettingCollection> iArrowInventoryChance("iArrowInventoryChance", 50);
}   // namespace ns_init_iArrowInventoryChance

// @f4 0x142a282e0
namespace ns_init_iArrowMaxCount {
// src: PC_PDB_2019 0x142a282e0: iArrowMaxCount. One definition, two functions: its dynamic initializer 0x142a282e0 and its atexit
// destructor 0x142b9d3f0.
SettingT<GameSettingCollection> iArrowMaxCount("iArrowMaxCount", 32);
}   // namespace ns_init_iArrowMaxCount

// @f4 0x142a28340
namespace ns_init_iAvoidHurtingNonTargetsResponsibility {
// src: PC_PDB_2019 0x142a28340: iAvoidHurtingNonTargetsResponsibility. One definition, two functions: its dynamic initializer 0x142a28340 and its atexit
// destructor 0x142b9d430.
SettingT<GameSettingCollection> iAvoidHurtingNonTargetsResponsibility("iAvoidHurtingNonTargetsResponsibility", 50);
}   // namespace ns_init_iAvoidHurtingNonTargetsResponsibility

// @f4 0x142a283a0
namespace ns_init_iBallisticProjectilePathPickSegments {
// src: PC_PDB_2019 0x142a283a0: iBallisticProjectilePathPickSegments. One definition, two functions: its dynamic initializer 0x142a283a0 and its atexit
// destructor 0x142b9d470.
SettingT<GameSettingCollection> iBallisticProjectilePathPickSegments("iBallisticProjectilePathPickSegments", 4);
}   // namespace ns_init_iBallisticProjectilePathPickSegments

// @f4 0x142a28400
namespace ns_init_iBallisticProjectilePathPickSegmentsPlayer {
// src: PC_PDB_2019 0x142a28400: iBallisticProjectilePathPickSegmentsPlayer. One definition, two functions: its dynamic initializer 0x142a28400 and its atexit
// destructor 0x142b9d4b0.
SettingT<GameSettingCollection> iBallisticProjectilePathPickSegmentsPlayer("iBallisticProjectilePathPickSegmentsPlayer", 32);
}   // namespace ns_init_iBallisticProjectilePathPickSegmentsPlayer

// @f4 0x142a28460
namespace ns_init_iBloodSplatterMaxCount {
// src: PC_PDB_2019 0x142a28460: iBloodSplatterMaxCount. One definition, two functions: its dynamic initializer 0x142a28460 and its atexit
// destructor 0x142b9d4f0.
SettingT<GameSettingCollection> iBloodSplatterMaxCount("iBloodSplatterMaxCount", 10);
}   // namespace ns_init_iBloodSplatterMaxCount

// @f4 0x142a284c0
namespace ns_init_iCombatCastDrainMinimumValue {
// src: PC_PDB_2019 0x142a284c0: iCombatCastDrainMinimumValue. One definition, two functions: its dynamic initializer 0x142a284c0 and its atexit
// destructor 0x142b9d530.
SettingT<GameSettingCollection> iCombatCastDrainMinimumValue("iCombatCastDrainMinimumValue", 1);
}   // namespace ns_init_iCombatCastDrainMinimumValue

// @f4 0x142a28520
namespace ns_init_iCombatDismemberPartChance {
// src: PC_PDB_2019 0x142a28520: iCombatDismemberPartChance. One definition, two functions: its dynamic initializer 0x142a28520 and its atexit
// destructor 0x142b9d570.
SettingT<GameSettingCollection> iCombatDismemberPartChance("iCombatDismemberPartChance", 25);
}   // namespace ns_init_iCombatDismemberPartChance

// @f4 0x142a28580
namespace ns_init_iCombatExplodePartChance {
// src: PC_PDB_2019 0x142a28580: iCombatExplodePartChance. One definition, two functions: its dynamic initializer 0x142a28580 and its atexit
// destructor 0x142b9d5b0.
SettingT<GameSettingCollection> iCombatExplodePartChance("iCombatExplodePartChance", 5);
}   // namespace ns_init_iCombatExplodePartChance

// @f4 0x142a285e0
namespace ns_init_iCombatHighPriorityModifier {
// src: PC_PDB_2019 0x142a285e0: iCombatHighPriorityModifier. One definition, two functions: its dynamic initializer 0x142a285e0 and its atexit
// destructor 0x142b9d5f0.
SettingT<GameSettingCollection> iCombatHighPriorityModifier("iCombatHighPriorityModifier", 100);
}   // namespace ns_init_iCombatHighPriorityModifier

// @f4 0x142a28640
namespace ns_init_iCombatTargetPlayerSoftCap {
// src: PC_PDB_2019 0x142a28640: iCombatTargetPlayerSoftCap. One definition, two functions: its dynamic initializer 0x142a28640 and its atexit
// destructor 0x142b9d630.
SettingT<GameSettingCollection> iCombatTargetPlayerSoftCap("iCombatTargetPlayerSoftCap", 15);
}   // namespace ns_init_iCombatTargetPlayerSoftCap

// @f4 0x142a286a0
namespace ns_init_iDebrisMaxCount {
// src: PC_PDB_2019 0x142a286a0: iDebrisMaxCount. One definition, two functions: its dynamic initializer 0x142a286a0 and its atexit
// destructor 0x142b9d670.
SettingT<GameSettingCollection> iDebrisMaxCount("iDebrisMaxCount", 25);
}   // namespace ns_init_iDebrisMaxCount

// @f4 0x142a28700
namespace ns_init_iDismemberBloodDecalCount {
// src: PC_PDB_2019 0x142a28700: iDismemberBloodDecalCount. One definition, two functions: its dynamic initializer 0x142a28700 and its atexit
// destructor 0x142b9d6b0.
SettingT<GameSettingCollection> iDismemberBloodDecalCount("iDismemberBloodDecalCount", 10);
}   // namespace ns_init_iDismemberBloodDecalCount

// @f4 0x142a28760
namespace ns_init_iIronSightsDOFMode {
// src: PC_PDB_2019 0x142a28760: iIronSightsDOFMode. One definition, two functions: its dynamic initializer 0x142a28760 and its atexit
// destructor 0x142b9d6f0.
SettingT<GameSettingCollection> iIronSightsDOFMode("iIronSightsDOFMode", 1);
}   // namespace ns_init_iIronSightsDOFMode

// @f4 0x142a287c0
namespace ns_init_iKillCamLevelOffset {
// src: PC_PDB_2019 0x142a287c0: iKillCamLevelOffset. One definition, two functions: its dynamic initializer 0x142a287c0 and its atexit
// destructor 0x142b9d730.
SettingT<GameSettingCollection> iKillCamLevelOffset("iKillCamLevelOffset", 4);
}   // namespace ns_init_iKillCamLevelOffset

// @f4 0x142a28820
namespace ns_init_iLargeProjectilePickCount {
// src: PC_PDB_2019 0x142a28820: iLargeProjectilePickCount. One definition, two functions: its dynamic initializer 0x142a28820 and its atexit
// destructor 0x142b9d770.
SettingT<GameSettingCollection> iLargeProjectilePickCount("iLargeProjectilePickCount", 4);
}   // namespace ns_init_iLargeProjectilePickCount

// @f4 0x142a28880
namespace ns_init_iMessCrippledLimbExplodeBonus {
// src: PC_PDB_2019 0x142a28880: iMessCrippledLimbExplodeBonus. One definition, two functions: its dynamic initializer 0x142a28880 and its atexit
// destructor 0x142b9d7b0.
SettingT<GameSettingCollection> iMessCrippledLimbExplodeBonus("iMessCrippledLimbExplodeBonus", 50);
}   // namespace ns_init_iMessCrippledLimbExplodeBonus

// @f4 0x142a288e0
namespace ns_init_iMessIntactLimbDismemberChance {
// src: PC_PDB_2019 0x142a288e0: iMessIntactLimbDismemberChance. One definition, two functions: its dynamic initializer 0x142a288e0 and its atexit
// destructor 0x142b9d7f0.
SettingT<GameSettingCollection> iMessIntactLimbDismemberChance("iMessIntactLimbDismemberChance", 75);
}   // namespace ns_init_iMessIntactLimbDismemberChance

// @f4 0x142a28940
namespace ns_init_iMessIntactLimbExplodeBonus {
// src: PC_PDB_2019 0x142a28940: iMessIntactLimbExplodeBonus. One definition, two functions: its dynamic initializer 0x142a28940 and its atexit
// destructor 0x142b9d830.
SettingT<GameSettingCollection> iMessIntactLimbExplodeBonus("iMessIntactLimbExplodeBonus", 50);
}   // namespace ns_init_iMessIntactLimbExplodeBonus

// @f4 0x142a289a0
namespace ns_init_iMessTargetedLimbExplodeBonus {
// src: PC_PDB_2019 0x142a289a0: iMessTargetedLimbExplodeBonus. One definition, two functions: its dynamic initializer 0x142a289a0 and its atexit
// destructor 0x142b9d870.
SettingT<GameSettingCollection> iMessTargetedLimbExplodeBonus("iMessTargetedLimbExplodeBonus", 50);
}   // namespace ns_init_iMessTargetedLimbExplodeBonus

// @f4 0x142a28a00
namespace ns_init_iMessTorsoExplodeChance {
// src: PC_PDB_2019 0x142a28a00: iMessTorsoExplodeChance. One definition, two functions: its dynamic initializer 0x142a28a00 and its atexit
// destructor 0x142b9d8b0.
SettingT<GameSettingCollection> iMessTorsoExplodeChance("iMessTorsoExplodeChance", 50);
}   // namespace ns_init_iMessTorsoExplodeChance

// @f4 0x142a28a60
namespace ns_init_iMineDisarmExperience {
// src: PC_PDB_2019 0x142a28a60: iMineDisarmExperience. One definition, two functions: its dynamic initializer 0x142a28a60 and its atexit
// destructor 0x142b9d8f0.
SettingT<GameSettingCollection> iMineDisarmExperience("iMineDisarmExperience", 0);
}   // namespace ns_init_iMineDisarmExperience

// @f4 0x142a28ac0
namespace ns_init_iPartialCrippleAV {
// src: PC_PDB_2019 0x142a28ac0: iPartialCrippleAV. One definition, two functions: its dynamic initializer 0x142a28ac0 and its atexit
// destructor 0x142b9d930.
SettingT<GameSettingCollection> iPartialCrippleAV("iPartialCrippleAV", 30);
}   // namespace ns_init_iPartialCrippleAV

// @f4 0x142a28b20
namespace ns_init_iPerkAttackDisarmChance {
// src: PC_PDB_2019 0x142a28b20: iPerkAttackDisarmChance. One definition, two functions: its dynamic initializer 0x142a28b20 and its atexit
// destructor 0x142b9d970.
SettingT<GameSettingCollection> iPerkAttackDisarmChance("iPerkAttackDisarmChance", 5);
}   // namespace ns_init_iPerkAttackDisarmChance

// @f4 0x142a28b80
namespace ns_init_iPerkBlockDisarmChance {
// src: PC_PDB_2019 0x142a28b80: iPerkBlockDisarmChance. One definition, two functions: its dynamic initializer 0x142a28b80 and its atexit
// destructor 0x142b9d9b0.
SettingT<GameSettingCollection> iPerkBlockDisarmChance("iPerkBlockDisarmChance", 5);
}   // namespace ns_init_iPerkBlockDisarmChance

// @f4 0x142a28be0
namespace ns_init_iPerkBlockStaggerChance {
// src: PC_PDB_2019 0x142a28be0: iPerkBlockStaggerChance. One definition, two functions: its dynamic initializer 0x142a28be0 and its atexit
// destructor 0x142b9d9f0.
SettingT<GameSettingCollection> iPerkBlockStaggerChance("iPerkBlockStaggerChance", 5);
}   // namespace ns_init_iPerkBlockStaggerChance

// @f4 0x142a28c40
namespace ns_init_iPerkGrenadeTrajectorySplineColor {
// src: PC_PDB_2019 0x142a28c40: iPerkGrenadeTrajectorySplineColor. One definition, two functions: its dynamic initializer 0x142a28c40 and its atexit
// destructor 0x142b9da30.
SettingT<GameSettingCollection> iPerkGrenadeTrajectorySplineColor("iPerkGrenadeTrajectorySplineColor", 7076989);
}   // namespace ns_init_iPerkGrenadeTrajectorySplineColor

// @f4 0x142a28ca0
namespace ns_init_iPerkGrenadeTrajectorySplineSliceCount {
// src: PC_PDB_2019 0x142a28ca0: iPerkGrenadeTrajectorySplineSliceCount. One definition, two functions: its dynamic initializer 0x142a28ca0 and its atexit
// destructor 0x142b9da70.
SettingT<GameSettingCollection> iPerkGrenadeTrajectorySplineSliceCount("iPerkGrenadeTrajectorySplineSliceCount", 12);
}   // namespace ns_init_iPerkGrenadeTrajectorySplineSliceCount

// @f4 0x142a28d00
namespace ns_init_iPerkGrenadeTrajectoryStartSegmentCount {
// src: PC_PDB_2019 0x142a28d00: iPerkGrenadeTrajectoryStartSegmentCount. One definition, two functions: its dynamic initializer 0x142a28d00 and its atexit
// destructor 0x142b9dab0.
SettingT<GameSettingCollection> iPerkGrenadeTrajectoryStartSegmentCount("iPerkGrenadeTrajectoryStartSegmentCount", 10);
}   // namespace ns_init_iPerkGrenadeTrajectoryStartSegmentCount

// @f4 0x142a28d60
namespace ns_init_iPerkHandToHandBlockRecoilChance {
// src: PC_PDB_2019 0x142a28d60: iPerkHandToHandBlockRecoilChance. One definition, two functions: its dynamic initializer 0x142a28d60 and its atexit
// destructor 0x142b9daf0.
SettingT<GameSettingCollection> iPerkHandToHandBlockRecoilChance("iPerkHandToHandBlockRecoilChance", 25);
}   // namespace ns_init_iPerkHandToHandBlockRecoilChance

// @f4 0x142a28dc0
namespace ns_init_iPerkLightArmorMasterMinSum {
// src: PC_PDB_2019 0x142a28dc0: iPerkLightArmorMasterMinSum. One definition, two functions: its dynamic initializer 0x142a28dc0 and its atexit
// destructor 0x142b9db30.
SettingT<GameSettingCollection> iPerkLightArmorMasterMinSum("iPerkLightArmorMasterMinSum", 5);
}   // namespace ns_init_iPerkLightArmorMasterMinSum

// @f4 0x142a28e20
namespace ns_init_iPerkMarksmanKnockdownChance {
// src: PC_PDB_2019 0x142a28e20: iPerkMarksmanKnockdownChance. One definition, two functions: its dynamic initializer 0x142a28e20 and its atexit
// destructor 0x142b9db70.
SettingT<GameSettingCollection> iPerkMarksmanKnockdownChance("iPerkMarksmanKnockdownChance", 5);
}   // namespace ns_init_iPerkMarksmanKnockdownChance

// @f4 0x142a28e80
namespace ns_init_iPerkMarksmanParalyzeChance {
// src: PC_PDB_2019 0x142a28e80: iPerkMarksmanParalyzeChance. One definition, two functions: its dynamic initializer 0x142a28e80 and its atexit
// destructor 0x142b9dbb0.
SettingT<GameSettingCollection> iPerkMarksmanParalyzeChance("iPerkMarksmanParalyzeChance", 5);
}   // namespace ns_init_iPerkMarksmanParalyzeChance

// @f4 0x142a28ee0
namespace ns_init_iPlayerCoverPeekIntervalCount {
// src: PC_PDB_2019 0x142a28ee0: iPlayerCoverPeekIntervalCount. One definition, two functions: its dynamic initializer 0x142a28ee0 and its atexit
// destructor 0x142b9dbf0.
SettingT<GameSettingCollection> iPlayerCoverPeekIntervalCount("iPlayerCoverPeekIntervalCount", 8);
}   // namespace ns_init_iPlayerCoverPeekIntervalCount

// @f4 0x142a28f40
namespace ns_init_iPlayerCoverPeekOverIntervalCount {
// src: PC_PDB_2019 0x142a28f40: iPlayerCoverPeekOverIntervalCount. One definition, two functions: its dynamic initializer 0x142a28f40 and its atexit
// destructor 0x142b9dc30.
SettingT<GameSettingCollection> iPlayerCoverPeekOverIntervalCount("iPlayerCoverPeekOverIntervalCount", 2);
}   // namespace ns_init_iPlayerCoverPeekOverIntervalCount

// @f4 0x142a28fa0
namespace ns_init_iProjectileMaxRefCount {
// src: PC_PDB_2019 0x142a28fa0: iProjectileMaxRefCount. One definition, two functions: its dynamic initializer 0x142a28fa0 and its atexit
// destructor 0x142b9dc70.
SettingT<GameSettingCollection> iProjectileMaxRefCount("iProjectileMaxRefCount", 15);
}   // namespace ns_init_iProjectileMaxRefCount

// @f4 0x142a29000
namespace ns_init_iProjectileMineShooterCanTrigger {
// src: PC_PDB_2019 0x142a29000: iProjectileMineShooterCanTrigger. One definition, two functions: its dynamic initializer 0x142a29000 and its atexit
// destructor 0x142b9dcb0.
SettingT<GameSettingCollection> iProjectileMineShooterCanTrigger("iProjectileMineShooterCanTrigger", 0);
}   // namespace ns_init_iProjectileMineShooterCanTrigger

// @f4 0x142a29060
namespace ns_init_iStaggerAttackChance {
// src: PC_PDB_2019 0x142a29060: iStaggerAttackChance. One definition, two functions: its dynamic initializer 0x142a29060 and its atexit
// destructor 0x142b9dcf0.
SettingT<GameSettingCollection> iStaggerAttackChance("iStaggerAttackChance", 100);
}   // namespace ns_init_iStaggerAttackChance

// @f4 0x142a290c0
namespace ns_init_iStaggerBlockOffset {
// src: PC_PDB_2019 0x142a290c0: iStaggerBlockOffset. One definition, two functions: its dynamic initializer 0x142a290c0 and its atexit
// destructor 0x142b9dd30.
SettingT<GameSettingCollection> iStaggerBlockOffset("iStaggerBlockOffset", 1);
}   // namespace ns_init_iStaggerBlockOffset

// @f4 0x142a29120
namespace ns_init_iVATSCameraHitDist {
// src: PC_PDB_2019 0x142a29120: iVATSCameraHitDist. One definition, two functions: its dynamic initializer 0x142a29120 and its atexit
// destructor 0x142b9dd70.
SettingT<GameSettingCollection> iVATSCameraHitDist("iVATSCameraHitDist", 100);
}   // namespace ns_init_iVATSCameraHitDist

// @f4 0x142a29180
namespace ns_init_iVATSStrangerMaxHP {
// src: PC_PDB_2019 0x142a29180: iVATSStrangerMaxHP. One definition, two functions: its dynamic initializer 0x142a29180 and its atexit
// destructor 0x142b9ddb0.
SettingT<GameSettingCollection> iVATSStrangerMaxHP("iVATSStrangerMaxHP", 50);
}   // namespace ns_init_iVATSStrangerMaxHP

// @f4 0x142a291e0
namespace ns_init_iWeaponCriticalHitDropChance {
// src: PC_PDB_2019 0x142a291e0: iWeaponCriticalHitDropChance. One definition, two functions: its dynamic initializer 0x142a291e0 and its atexit
// destructor 0x142b9ddf0.
SettingT<GameSettingCollection> iWeaponCriticalHitDropChance("iWeaponCriticalHitDropChance", 100);
}   // namespace ns_init_iWeaponCriticalHitDropChance

// @f4 0x142a29240
namespace ns_init_sActivateCreatureCalmed {
// src: PC_PDB_2019 0x142a29240: sActivateCreatureCalmed. One definition, two functions: its dynamic initializer 0x142a29240 and its atexit
// destructor 0x142b9de30.
SettingT<GameSettingCollection> sActivateCreatureCalmed("sActivateCreatureCalmed", "The creature is calmed and cannot respond.");
}   // namespace ns_init_sActivateCreatureCalmed

// @f4 0x142a292a0
namespace ns_init_sActivateNPCCalmed {
// src: PC_PDB_2019 0x142a292a0: sActivateNPCCalmed. One definition, two functions: its dynamic initializer 0x142a292a0 and its atexit
// destructor 0x142b9de70.
SettingT<GameSettingCollection> sActivateNPCCalmed("sActivateNPCCalmed", "is calmed and cannot respond.");
}   // namespace ns_init_sActivateNPCCalmed

// @f4 0x142a29300
namespace ns_init_sBloodParticleDefault {
// src: PC_PDB_2019 0x142a29300: sBloodParticleDefault. One definition, two functions: its dynamic initializer 0x142a29300 and its atexit
// destructor 0x142b9deb0.
SettingT<GameSettingCollection> sBloodParticleDefault("sBloodParticleDefault", "Effects\\BloodSpray.nif");
}   // namespace ns_init_sBloodParticleDefault

// @f4 0x142a29360
namespace ns_init_sBloodParticleMeleeDefault {
// src: PC_PDB_2019 0x142a29360: sBloodParticleMeleeDefault. One definition, two functions: its dynamic initializer 0x142a29360 and its atexit
// destructor 0x142b9def0.
SettingT<GameSettingCollection> sBloodParticleMeleeDefault("sBloodParticleMeleeDefault", "Effects\\ImpactMeleeBloodSpray01.nif");
}   // namespace ns_init_sBloodParticleMeleeDefault

// @f4 0x142a293c0
namespace ns_init_sBloodSplatterAlpha01OPTFilename {
// src: PC_PDB_2019 0x142a293c0: sBloodSplatterAlpha01OPTFilename. One definition, two functions: its dynamic initializer 0x142a293c0 and its atexit
// destructor 0x142b9df30.
SettingT<GameSettingCollection> sBloodSplatterAlpha01OPTFilename("sBloodSplatterAlpha01OPTFilename", "Textures\\Gore\\ScreenBloodAlpha01OPT.dds");
}   // namespace ns_init_sBloodSplatterAlpha01OPTFilename

// @f4 0x142a29420
namespace ns_init_sBloodSplatterColor01OPTFilename {
// src: PC_PDB_2019 0x142a29420: sBloodSplatterColor01OPTFilename. One definition, two functions: its dynamic initializer 0x142a29420 and its atexit
// destructor 0x142b9df70.
SettingT<GameSettingCollection> sBloodSplatterColor01OPTFilename("sBloodSplatterColor01OPTFilename", "Textures\\Gore\\ScreenBloodColor01OPT.dds");
}   // namespace ns_init_sBloodSplatterColor01OPTFilename

// @f4 0x142a29480
namespace ns_init_sBloodSplatterFlare01Filename {
// src: PC_PDB_2019 0x142a29480: sBloodSplatterFlare01Filename. One definition, two functions: its dynamic initializer 0x142a29480 and its atexit
// destructor 0x142b9dfb0.
SettingT<GameSettingCollection> sBloodSplatterFlare01Filename("sBloodSplatterFlare01Filename", "Textures\\Effects\\FXBloodFlare.dds");
}   // namespace ns_init_sBloodSplatterFlare01Filename

// @f4 0x142a294e0
namespace ns_init_sBloodTextureDefault {
// src: PC_PDB_2019 0x142a294e0: sBloodTextureDefault. One definition, two functions: its dynamic initializer 0x142a294e0 and its atexit
// destructor 0x142b9dff0.
SettingT<GameSettingCollection> sBloodTextureDefault("sBloodTextureDefault", "Effects\\blooddecal.dds");
}   // namespace ns_init_sBloodTextureDefault

// @f4 0x142a29540
namespace ns_init_sDismemberParticleDefault {
// src: PC_PDB_2019 0x142a29540: sDismemberParticleDefault. One definition, two functions: its dynamic initializer 0x142a29540 and its atexit
// destructor 0x142b9e030.
SettingT<GameSettingCollection> sDismemberParticleDefault("sDismemberParticleDefault", "Gore\\BloodSprayLimb01.nif");
}   // namespace ns_init_sDismemberParticleDefault

// @f4 0x142a295a0
namespace ns_init_sDismemberRobotParticleDefault {
// src: PC_PDB_2019 0x142a295a0: sDismemberRobotParticleDefault. One definition, two functions: its dynamic initializer 0x142a295a0 and its atexit
// destructor 0x142b9e070.
SettingT<GameSettingCollection> sDismemberRobotParticleDefault("sDismemberRobotParticleDefault", "Gore\\RobotLimbSpray01.nif");
}   // namespace ns_init_sDismemberRobotParticleDefault

// @f4 0x142a29600
namespace ns_init_sImpactParticleConcreteDefault {
// src: PC_PDB_2019 0x142a29600: sImpactParticleConcreteDefault. One definition, two functions: its dynamic initializer 0x142a29600 and its atexit
// destructor 0x142b9e0b0.
SettingT<GameSettingCollection> sImpactParticleConcreteDefault("sImpactParticleConcreteDefault", "Effects\\ImpactBallisticConcrete01.nif");
}   // namespace ns_init_sImpactParticleConcreteDefault

// @f4 0x142a29660
namespace ns_init_sImpactParticleMetalDefault {
// src: PC_PDB_2019 0x142a29660: sImpactParticleMetalDefault. One definition, two functions: its dynamic initializer 0x142a29660 and its atexit
// destructor 0x142b9e0f0.
SettingT<GameSettingCollection> sImpactParticleMetalDefault("sImpactParticleMetalDefault", "Effects\\ImpactBallisticMetal01.nif");
}   // namespace ns_init_sImpactParticleMetalDefault

// @f4 0x142a296c0
namespace ns_init_sImpactParticleWoodDefault {
// src: PC_PDB_2019 0x142a296c0: sImpactParticleWoodDefault. One definition, two functions: its dynamic initializer 0x142a296c0 and its atexit
// destructor 0x142b9e130.
SettingT<GameSettingCollection> sImpactParticleWoodDefault("sImpactParticleWoodDefault", "Effects\\ImpactBallisticWood01.nif");
}   // namespace ns_init_sImpactParticleWoodDefault

// @f4 0x142a29720
namespace ns_init_sNormalWeaponsResisted {
// src: PC_PDB_2019 0x142a29720: sNormalWeaponsResisted. One definition, two functions: its dynamic initializer 0x142a29720 and its atexit
// destructor 0x142b9e170.
SettingT<GameSettingCollection> sNormalWeaponsResisted("sNormalWeaponsResisted", "Your attack has no effect.");
}   // namespace ns_init_sNormalWeaponsResisted

// @f4 0x142b92530
namespace ns_atexit_bAutoAimBasedOnDistance {
// src: PC_PDB_2019 0x142a15160: bAutoAimBasedOnDistance. One definition, two functions: its dynamic initializer 0x142a15160 and its atexit
// destructor 0x142b92530.
SettingT<GameSettingCollection> bAutoAimBasedOnDistance("bAutoAimBasedOnDistance", false);
}   // namespace ns_atexit_bAutoAimBasedOnDistance

// @f4 0x142b92570
namespace ns_atexit_fAICombatFleeScoreThreshold {
// src: PC_PDB_2019 0x142a151c0: fAICombatFleeScoreThreshold. One definition, two functions: its dynamic initializer 0x142a151c0 and its atexit
// destructor 0x142b92570.
SettingT<GameSettingCollection> fAICombatFleeScoreThreshold("fAICombatFleeScoreThreshold", 10.0f);
}   // namespace ns_atexit_fAICombatFleeScoreThreshold

// @f4 0x142b925b0
namespace ns_atexit_fAICombatNoAreaEffectAllyDistance {
// src: PC_PDB_2019 0x142a15230: fAICombatNoAreaEffectAllyDistance. One definition, two functions: its dynamic initializer 0x142a15230 and its atexit
// destructor 0x142b925b0.
SettingT<GameSettingCollection> fAICombatNoAreaEffectAllyDistance("fAICombatNoAreaEffectAllyDistance", 350.0f);
}   // namespace ns_atexit_fAICombatNoAreaEffectAllyDistance

// @f4 0x142b925f0
namespace ns_atexit_fAICombatNoTargetLOSPriorityMult {
// src: PC_PDB_2019 0x142a152a0: fAICombatNoTargetLOSPriorityMult. One definition, two functions: its dynamic initializer 0x142a152a0 and its atexit
// destructor 0x142b925f0.
SettingT<GameSettingCollection> fAICombatNoTargetLOSPriorityMult("fAICombatNoTargetLOSPriorityMult", 1.0f);
}   // namespace ns_atexit_fAICombatNoTargetLOSPriorityMult

// @f4 0x142b92630
namespace ns_atexit_fAICombatSlopeDifference {
// src: PC_PDB_2019 0x142a15310: fAICombatSlopeDifference. One definition, two functions: its dynamic initializer 0x142a15310 and its atexit
// destructor 0x142b92630.
SettingT<GameSettingCollection> fAICombatSlopeDifference("fAICombatSlopeDifference", 48.0f);
}   // namespace ns_atexit_fAICombatSlopeDifference

// @f4 0x142b92670
namespace ns_atexit_fAICombatTargetUnreachablePriorityMult {
// src: PC_PDB_2019 0x142a15380: fAICombatTargetUnreachablePriorityMult. One definition, two functions: its dynamic initializer 0x142a15380 and its atexit
// destructor 0x142b92670.
SettingT<GameSettingCollection> fAICombatTargetUnreachablePriorityMult("fAICombatTargetUnreachablePriorityMult", 0.25f);
}   // namespace ns_atexit_fAICombatTargetUnreachablePriorityMult

// @f4 0x142b926b0
namespace ns_atexit_fAICombatUnreachableTargetPriorityMult {
// src: PC_PDB_2019 0x142a153f0: fAICombatUnreachableTargetPriorityMult. One definition, two functions: its dynamic initializer 0x142a153f0 and its atexit
// destructor 0x142b926b0.
SettingT<GameSettingCollection> fAICombatUnreachableTargetPriorityMult("fAICombatUnreachableTargetPriorityMult", 0.9f);
}   // namespace ns_atexit_fAICombatUnreachableTargetPriorityMult

// @f4 0x142b926f0
namespace ns_atexit_fAIDodgeDecisionBase {
// src: PC_PDB_2019 0x142a15460: fAIDodgeDecisionBase. One definition, two functions: its dynamic initializer 0x142a15460 and its atexit
// destructor 0x142b926f0.
SettingT<GameSettingCollection> fAIDodgeDecisionBase("fAIDodgeDecisionBase", 10.0f);
}   // namespace ns_atexit_fAIDodgeDecisionBase

// @f4 0x142b92730
namespace ns_atexit_fAIDodgeFavorLeftRightMult {
// src: PC_PDB_2019 0x142a154d0: fAIDodgeFavorLeftRightMult. One definition, two functions: its dynamic initializer 0x142a154d0 and its atexit
// destructor 0x142b92730.
SettingT<GameSettingCollection> fAIDodgeFavorLeftRightMult("fAIDodgeFavorLeftRightMult", 2.0f);
}   // namespace ns_atexit_fAIDodgeFavorLeftRightMult

// @f4 0x142b92770
namespace ns_atexit_fAIDodgeVerticalRangedAttackMult {
// src: PC_PDB_2019 0x142a15540: fAIDodgeVerticalRangedAttackMult. One definition, two functions: its dynamic initializer 0x142a15540 and its atexit
// destructor 0x142b92770.
SettingT<GameSettingCollection> fAIDodgeVerticalRangedAttackMult("fAIDodgeVerticalRangedAttackMult", 0.1f);
}   // namespace ns_atexit_fAIDodgeVerticalRangedAttackMult

// @f4 0x142b927b0
namespace ns_atexit_fAIDodgeWalkChance {
// src: PC_PDB_2019 0x142a155b0: fAIDodgeWalkChance. One definition, two functions: its dynamic initializer 0x142a155b0 and its atexit
// destructor 0x142b927b0.
SettingT<GameSettingCollection> fAIDodgeWalkChance("fAIDodgeWalkChance", 75.0f);
}   // namespace ns_atexit_fAIDodgeWalkChance

// @f4 0x142b927f0
namespace ns_atexit_fAIExplosiveWeaponDamageMult {
// src: PC_PDB_2019 0x142a15620: fAIExplosiveWeaponDamageMult. One definition, two functions: its dynamic initializer 0x142a15620 and its atexit
// destructor 0x142b927f0.
SettingT<GameSettingCollection> fAIExplosiveWeaponDamageMult("fAIExplosiveWeaponDamageMult", 1.0f);
}   // namespace ns_atexit_fAIExplosiveWeaponDamageMult

// @f4 0x142b92830
namespace ns_atexit_fAIExplosiveWeaponRangeMult {
// src: PC_PDB_2019 0x142a15690: fAIExplosiveWeaponRangeMult. One definition, two functions: its dynamic initializer 0x142a15690 and its atexit
// destructor 0x142b92830.
SettingT<GameSettingCollection> fAIExplosiveWeaponRangeMult("fAIExplosiveWeaponRangeMult", 1.0f);
}   // namespace ns_atexit_fAIExplosiveWeaponRangeMult

// @f4 0x142b92870
namespace ns_atexit_fAIFaceTargetAnimationAngle {
// src: PC_PDB_2019 0x142a15700: fAIFaceTargetAnimationAngle. One definition, two functions: its dynamic initializer 0x142a15700 and its atexit
// destructor 0x142b92870.
SettingT<GameSettingCollection> fAIFaceTargetAnimationAngle("fAIFaceTargetAnimationAngle", 35.0f);
}   // namespace ns_atexit_fAIFaceTargetAnimationAngle

// @f4 0x142b928b0
namespace ns_atexit_fAIFleeConfBase {
// src: PC_PDB_2019 0x142a15770: fAIFleeConfBase. One definition, two functions: its dynamic initializer 0x142a15770 and its atexit
// destructor 0x142b928b0.
SettingT<GameSettingCollection> fAIFleeConfBase("fAIFleeConfBase", 40.0f);
}   // namespace ns_atexit_fAIFleeConfBase

// @f4 0x142b928f0
namespace ns_atexit_fAIFleeConfMult {
// src: PC_PDB_2019 0x142a157e0: fAIFleeConfMult. One definition, two functions: its dynamic initializer 0x142a157e0 and its atexit
// destructor 0x142b928f0.
SettingT<GameSettingCollection> fAIFleeConfMult("fAIFleeConfMult", -0.5f);
}   // namespace ns_atexit_fAIFleeConfMult

// @f4 0x142b92930
namespace ns_atexit_fAIFleeHealthMult {
// src: PC_PDB_2019 0x142a15850: fAIFleeHealthMult. One definition, two functions: its dynamic initializer 0x142a15850 and its atexit
// destructor 0x142b92930.
SettingT<GameSettingCollection> fAIFleeHealthMult("fAIFleeHealthMult", 20.0f);
}   // namespace ns_atexit_fAIFleeHealthMult

// @f4 0x142b92970
namespace ns_atexit_fAIFleeSuccessTimeout {
// src: PC_PDB_2019 0x142a158c0: fAIFleeSuccessTimeout. One definition, two functions: its dynamic initializer 0x142a158c0 and its atexit
// destructor 0x142b92970.
SettingT<GameSettingCollection> fAIFleeSuccessTimeout("fAIFleeSuccessTimeout", 120.0f);
}   // namespace ns_atexit_fAIFleeSuccessTimeout

// @f4 0x142b929b0
namespace ns_atexit_fAIMagicSpellMult {
// src: PC_PDB_2019 0x142a15930: fAIMagicSpellMult. One definition, two functions: its dynamic initializer 0x142a15930 and its atexit
// destructor 0x142b929b0.
SettingT<GameSettingCollection> fAIMagicSpellMult("fAIMagicSpellMult", 3.0f);
}   // namespace ns_atexit_fAIMagicSpellMult

// @f4 0x142b929f0
namespace ns_atexit_fAIMagicTimer {
// src: PC_PDB_2019 0x142a159a0: fAIMagicTimer. One definition, two functions: its dynamic initializer 0x142a159a0 and its atexit
// destructor 0x142b929f0.
SettingT<GameSettingCollection> fAIMagicTimer("fAIMagicTimer", 3.0f);
}   // namespace ns_atexit_fAIMagicTimer

// @f4 0x142b92a30
namespace ns_atexit_fAIMeleeArmorMult {
// src: PC_PDB_2019 0x142a15a10: fAIMeleeArmorMult. One definition, two functions: its dynamic initializer 0x142a15a10 and its atexit
// destructor 0x142b92a30.
SettingT<GameSettingCollection> fAIMeleeArmorMult("fAIMeleeArmorMult", 1.0f);
}   // namespace ns_atexit_fAIMeleeArmorMult

// @f4 0x142b92a70
namespace ns_atexit_fAIMeleeHandMult {
// src: PC_PDB_2019 0x142a15a80: fAIMeleeHandMult. One definition, two functions: its dynamic initializer 0x142a15a80 and its atexit
// destructor 0x142b92a70.
SettingT<GameSettingCollection> fAIMeleeHandMult("fAIMeleeHandMult", 1.3f);
}   // namespace ns_atexit_fAIMeleeHandMult

// @f4 0x142b92ab0
namespace ns_atexit_fAIMeleeWeaponMult {
// src: PC_PDB_2019 0x142a15af0: fAIMeleeWeaponMult. One definition, two functions: its dynamic initializer 0x142a15af0 and its atexit
// destructor 0x142b92ab0.
SettingT<GameSettingCollection> fAIMeleeWeaponMult("fAIMeleeWeaponMult", 2.0f);
}   // namespace ns_atexit_fAIMeleeWeaponMult

// @f4 0x142b92af0
namespace ns_atexit_fAIPowerAttackCreatureChance {
// src: PC_PDB_2019 0x142a15b60: fAIPowerAttackCreatureChance. One definition, two functions: its dynamic initializer 0x142a15b60 and its atexit
// destructor 0x142b92af0.
SettingT<GameSettingCollection> fAIPowerAttackCreatureChance("fAIPowerAttackCreatureChance", 75.0f);
}   // namespace ns_atexit_fAIPowerAttackCreatureChance

// @f4 0x142b92b30
namespace ns_atexit_fAIPowerAttackKnockdownBonus {
// src: PC_PDB_2019 0x142a15bd0: fAIPowerAttackKnockdownBonus. One definition, two functions: its dynamic initializer 0x142a15bd0 and its atexit
// destructor 0x142b92b30.
SettingT<GameSettingCollection> fAIPowerAttackKnockdownBonus("fAIPowerAttackKnockdownBonus", 15.0f);
}   // namespace ns_atexit_fAIPowerAttackKnockdownBonus

// @f4 0x142b92b70
namespace ns_atexit_fAIPowerAttackNPCChance {
// src: PC_PDB_2019 0x142a15c40: fAIPowerAttackNPCChance. One definition, two functions: its dynamic initializer 0x142a15c40 and its atexit
// destructor 0x142b92b70.
SettingT<GameSettingCollection> fAIPowerAttackNPCChance("fAIPowerAttackNPCChance", 20.0f);
}   // namespace ns_atexit_fAIPowerAttackNPCChance

// @f4 0x142b92bb0
namespace ns_atexit_fAIPowerAttackRecoilBonus {
// src: PC_PDB_2019 0x142a15cb0: fAIPowerAttackRecoilBonus. One definition, two functions: its dynamic initializer 0x142a15cb0 and its atexit
// destructor 0x142b92bb0.
SettingT<GameSettingCollection> fAIPowerAttackRecoilBonus("fAIPowerAttackRecoilBonus", 10.0f);
}   // namespace ns_atexit_fAIPowerAttackRecoilBonus

// @f4 0x142b92bf0
namespace ns_atexit_fAIRangMagicSpellMult {
// src: PC_PDB_2019 0x142a15d20: fAIRangMagicSpellMult. One definition, two functions: its dynamic initializer 0x142a15d20 and its atexit
// destructor 0x142b92bf0.
SettingT<GameSettingCollection> fAIRangMagicSpellMult("fAIRangMagicSpellMult", 5.0f);
}   // namespace ns_atexit_fAIRangMagicSpellMult

// @f4 0x142b92c30
namespace ns_atexit_fAIRangedWeaponMult {
// src: PC_PDB_2019 0x142a15d90: fAIRangedWeaponMult. One definition, two functions: its dynamic initializer 0x142a15d90 and its atexit
// destructor 0x142b92c30.
SettingT<GameSettingCollection> fAIRangedWeaponMult("fAIRangedWeaponMult", 5.0f);
}   // namespace ns_atexit_fAIRangedWeaponMult

// @f4 0x142b92c70
namespace ns_atexit_fAIUpdateMovementRestrictionsDistance {
// src: PC_PDB_2019 0x142a15e00: fAIUpdateMovementRestrictionsDistance. One definition, two functions: its dynamic initializer 0x142a15e00 and its atexit
// destructor 0x142b92c70.
SettingT<GameSettingCollection> fAIUpdateMovementRestrictionsDistance("fAIUpdateMovementRestrictionsDistance", 48.0f);
}   // namespace ns_atexit_fAIUpdateMovementRestrictionsDistance

// @f4 0x142b92cb0
namespace ns_atexit_fActionPointsAttackWeaponBase {
// src: PC_PDB_2019 0x142a15e70: fActionPointsAttackWeaponBase. One definition, two functions: its dynamic initializer 0x142a15e70 and its atexit
// destructor 0x142b92cb0.
SettingT<GameSettingCollection> fActionPointsAttackWeaponBase("fActionPointsAttackWeaponBase", 7.0f);
}   // namespace ns_atexit_fActionPointsAttackWeaponBase

// @f4 0x142b92cf0
namespace ns_atexit_fActionPointsAttackWeaponMult {
// src: PC_PDB_2019 0x142a15ee0: fActionPointsAttackWeaponMult. One definition, two functions: its dynamic initializer 0x142a15ee0 and its atexit
// destructor 0x142b92cf0.
SettingT<GameSettingCollection> fActionPointsAttackWeaponMult("fActionPointsAttackWeaponMult", 0.1f);
}   // namespace ns_atexit_fActionPointsAttackWeaponMult

// @f4 0x142b92d30
namespace ns_atexit_fActionPointsBashBase {
// src: PC_PDB_2019 0x142a15f50: fActionPointsBashBase. One definition, two functions: its dynamic initializer 0x142a15f50 and its atexit
// destructor 0x142b92d30.
SettingT<GameSettingCollection> fActionPointsBashBase("fActionPointsBashBase", 5.0f);
}   // namespace ns_atexit_fActionPointsBashBase

// @f4 0x142b92d70
namespace ns_atexit_fActionPointsBlockBase {
// src: PC_PDB_2019 0x142a15fc0: fActionPointsBlockBase. One definition, two functions: its dynamic initializer 0x142a15fc0 and its atexit
// destructor 0x142b92d70.
SettingT<GameSettingCollection> fActionPointsBlockBase("fActionPointsBlockBase", 10.0f);
}   // namespace ns_atexit_fActionPointsBlockBase

// @f4 0x142b92db0
namespace ns_atexit_fActionPointsBlockDmgMult {
// src: PC_PDB_2019 0x142a16030: fActionPointsBlockDmgMult. One definition, two functions: its dynamic initializer 0x142a16030 and its atexit
// destructor 0x142b92db0.
SettingT<GameSettingCollection> fActionPointsBlockDmgMult("fActionPointsBlockDmgMult", 0.25f);
}   // namespace ns_atexit_fActionPointsBlockDmgMult

// @f4 0x142b92df0
namespace ns_atexit_fActionPointsBlockStaggerMult {
// src: PC_PDB_2019 0x142a160a0: fActionPointsBlockStaggerMult. One definition, two functions: its dynamic initializer 0x142a160a0 and its atexit
// destructor 0x142b92df0.
SettingT<GameSettingCollection> fActionPointsBlockStaggerMult("fActionPointsBlockStaggerMult", 5.0f);
}   // namespace ns_atexit_fActionPointsBlockStaggerMult

// @f4 0x142b92e30
namespace ns_atexit_fActionPointsPowerBashBase {
// src: PC_PDB_2019 0x142a16110: fActionPointsPowerBashBase. One definition, two functions: its dynamic initializer 0x142a16110 and its atexit
// destructor 0x142b92e30.
SettingT<GameSettingCollection> fActionPointsPowerBashBase("fActionPointsPowerBashBase", 10.0f);
}   // namespace ns_atexit_fActionPointsPowerBashBase

// @f4 0x142b92e70
namespace ns_atexit_fAimCrippleWobbleHipMult {
// src: PC_PDB_2019 0x142a16180: fAimCrippleWobbleHipMult. One definition, two functions: its dynamic initializer 0x142a16180 and its atexit
// destructor 0x142b92e70.
SettingT<GameSettingCollection> fAimCrippleWobbleHipMult("fAimCrippleWobbleHipMult", 1.0f);
}   // namespace ns_atexit_fAimCrippleWobbleHipMult

// @f4 0x142b92eb0
namespace ns_atexit_fAimCrippleWobbleIronSightMult {
// src: PC_PDB_2019 0x142a161f0: fAimCrippleWobbleIronSightMult. One definition, two functions: its dynamic initializer 0x142a161f0 and its atexit
// destructor 0x142b92eb0.
SettingT<GameSettingCollection> fAimCrippleWobbleIronSightMult("fAimCrippleWobbleIronSightMult", 1.0f);
}   // namespace ns_atexit_fAimCrippleWobbleIronSightMult

// @f4 0x142b92ef0
namespace ns_atexit_fAimCrippleWobbleMultipleLimbs {
// src: PC_PDB_2019 0x142a16260: fAimCrippleWobbleMultipleLimbs. One definition, two functions: its dynamic initializer 0x142a16260 and its atexit
// destructor 0x142b92ef0.
SettingT<GameSettingCollection> fAimCrippleWobbleMultipleLimbs("fAimCrippleWobbleMultipleLimbs", 1.0f);
}   // namespace ns_atexit_fAimCrippleWobbleMultipleLimbs

// @f4 0x142b92f30
namespace ns_atexit_fAimCrippleWobbleScopeMult {
// src: PC_PDB_2019 0x142a162d0: fAimCrippleWobbleScopeMult. One definition, two functions: its dynamic initializer 0x142a162d0 and its atexit
// destructor 0x142b92f30.
SettingT<GameSettingCollection> fAimCrippleWobbleScopeMult("fAimCrippleWobbleScopeMult", 1.0f);
}   // namespace ns_atexit_fAimCrippleWobbleScopeMult

// @f4 0x142b92f70
namespace ns_atexit_fAimCrippleWobbleSingleLimb {
// src: PC_PDB_2019 0x142a16340: fAimCrippleWobbleSingleLimb. One definition, two functions: its dynamic initializer 0x142a16340 and its atexit
// destructor 0x142b92f70.
SettingT<GameSettingCollection> fAimCrippleWobbleSingleLimb("fAimCrippleWobbleSingleLimb", 0.5f);
}   // namespace ns_atexit_fAimCrippleWobbleSingleLimb

// @f4 0x142b92fb0
namespace ns_atexit_fAimModelConeIronSightsSingleCrippledLimbMult {
// src: PC_PDB_2019 0x142a163b0: fAimModelConeIronSightsSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a163b0 and its atexit
// destructor 0x142b92fb0.
SettingT<GameSettingCollection> fAimModelConeIronSightsSingleCrippledLimbMult("fAimModelConeIronSightsSingleCrippledLimbMult", 2.0f);
}   // namespace ns_atexit_fAimModelConeIronSightsSingleCrippledLimbMult

// @f4 0x142b92ff0
namespace ns_atexit_fAimModelConeIronsightsMultipleCrippledLimbMult {
// src: PC_PDB_2019 0x142a16420: fAimModelConeIronsightsMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16420 and its atexit
// destructor 0x142b92ff0.
SettingT<GameSettingCollection> fAimModelConeIronsightsMultipleCrippledLimbMult("fAimModelConeIronsightsMultipleCrippledLimbMult", 3.0f);
}   // namespace ns_atexit_fAimModelConeIronsightsMultipleCrippledLimbMult

// @f4 0x142b93030
namespace ns_atexit_fAimModelConePerceptionCrippledLimbMult {
// src: PC_PDB_2019 0x142a16490: fAimModelConePerceptionCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16490 and its atexit
// destructor 0x142b93030.
SettingT<GameSettingCollection> fAimModelConePerceptionCrippledLimbMult("fAimModelConePerceptionCrippledLimbMult", 1.5f);
}   // namespace ns_atexit_fAimModelConePerceptionCrippledLimbMult

// @f4 0x142b93070
namespace ns_atexit_fAimModelMaxConeMultipleCrippledLimbMult {
// src: PC_PDB_2019 0x142a16500: fAimModelMaxConeMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16500 and its atexit
// destructor 0x142b93070.
SettingT<GameSettingCollection> fAimModelMaxConeMultipleCrippledLimbMult("fAimModelMaxConeMultipleCrippledLimbMult", 3.0f);
}   // namespace ns_atexit_fAimModelMaxConeMultipleCrippledLimbMult

// @f4 0x142b930b0
namespace ns_atexit_fAimModelMaxConeSingleCrippledLimbMult {
// src: PC_PDB_2019 0x142a16570: fAimModelMaxConeSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16570 and its atexit
// destructor 0x142b930b0.
SettingT<GameSettingCollection> fAimModelMaxConeSingleCrippledLimbMult("fAimModelMaxConeSingleCrippledLimbMult", 2.0f);
}   // namespace ns_atexit_fAimModelMaxConeSingleCrippledLimbMult

// @f4 0x142b930f0
namespace ns_atexit_fAimModelMinConeMultipleCrippledLimbMult {
// src: PC_PDB_2019 0x142a165e0: fAimModelMinConeMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a165e0 and its atexit
// destructor 0x142b930f0.
SettingT<GameSettingCollection> fAimModelMinConeMultipleCrippledLimbMult("fAimModelMinConeMultipleCrippledLimbMult", 3.0f);
}   // namespace ns_atexit_fAimModelMinConeMultipleCrippledLimbMult

// @f4 0x142b93130
namespace ns_atexit_fAimModelMinConeSingleCrippledLimbMult {
// src: PC_PDB_2019 0x142a16650: fAimModelMinConeSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16650 and its atexit
// destructor 0x142b93130.
SettingT<GameSettingCollection> fAimModelMinConeSingleCrippledLimbMult("fAimModelMinConeSingleCrippledLimbMult", 2.0f);
}   // namespace ns_atexit_fAimModelMinConeSingleCrippledLimbMult

// @f4 0x142b93170
namespace ns_atexit_fAimModelPlayerMovementIronSightsConeMult {
// src: PC_PDB_2019 0x142a166c0: fAimModelPlayerMovementIronSightsConeMult. One definition, two functions: its dynamic initializer 0x142a166c0 and its atexit
// destructor 0x142b93170.
SettingT<GameSettingCollection> fAimModelPlayerMovementIronSightsConeMult("fAimModelPlayerMovementIronSightsConeMult", 0.0f);
}   // namespace ns_atexit_fAimModelPlayerMovementIronSightsConeMult

// @f4 0x142b931b0
namespace ns_atexit_fAimModelRecoilArcDegMultipleCrippledLimbMult {
// src: PC_PDB_2019 0x142a16730: fAimModelRecoilArcDegMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16730 and its atexit
// destructor 0x142b931b0.
SettingT<GameSettingCollection> fAimModelRecoilArcDegMultipleCrippledLimbMult("fAimModelRecoilArcDegMultipleCrippledLimbMult", 3.0f);
}   // namespace ns_atexit_fAimModelRecoilArcDegMultipleCrippledLimbMult

// @f4 0x142b931f0
namespace ns_atexit_fAimModelRecoilArcDegSingleCrippledLimbMult {
// src: PC_PDB_2019 0x142a167a0: fAimModelRecoilArcDegSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a167a0 and its atexit
// destructor 0x142b931f0.
SettingT<GameSettingCollection> fAimModelRecoilArcDegSingleCrippledLimbMult("fAimModelRecoilArcDegSingleCrippledLimbMult", 2.0f);
}   // namespace ns_atexit_fAimModelRecoilArcDegSingleCrippledLimbMult

// @f4 0x142b93230
namespace ns_atexit_fAimModelRecoilMaxDegMultipleCrippledLimbMult {
// src: PC_PDB_2019 0x142a16810: fAimModelRecoilMaxDegMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16810 and its atexit
// destructor 0x142b93230.
SettingT<GameSettingCollection> fAimModelRecoilMaxDegMultipleCrippledLimbMult("fAimModelRecoilMaxDegMultipleCrippledLimbMult", 3.0f);
}   // namespace ns_atexit_fAimModelRecoilMaxDegMultipleCrippledLimbMult

// @f4 0x142b93270
namespace ns_atexit_fAimModelRecoilMaxDegSingleCrippledLimbMult {
// src: PC_PDB_2019 0x142a16880: fAimModelRecoilMaxDegSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16880 and its atexit
// destructor 0x142b93270.
SettingT<GameSettingCollection> fAimModelRecoilMaxDegSingleCrippledLimbMult("fAimModelRecoilMaxDegSingleCrippledLimbMult", 2.0f);
}   // namespace ns_atexit_fAimModelRecoilMaxDegSingleCrippledLimbMult

// @f4 0x142b932b0
namespace ns_atexit_fAimModelRecoilMinDegMultipleCrippledLimbMult {
// src: PC_PDB_2019 0x142a168f0: fAimModelRecoilMinDegMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a168f0 and its atexit
// destructor 0x142b932b0.
SettingT<GameSettingCollection> fAimModelRecoilMinDegMultipleCrippledLimbMult("fAimModelRecoilMinDegMultipleCrippledLimbMult", 3.0f);
}   // namespace ns_atexit_fAimModelRecoilMinDegMultipleCrippledLimbMult

// @f4 0x142b932f0
namespace ns_atexit_fAimModelRecoilMinDegSingleCrippledLimbMult {
// src: PC_PDB_2019 0x142a16960: fAimModelRecoilMinDegSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16960 and its atexit
// destructor 0x142b932f0.
SettingT<GameSettingCollection> fAimModelRecoilMinDegSingleCrippledLimbMult("fAimModelRecoilMinDegSingleCrippledLimbMult", 2.0f);
}   // namespace ns_atexit_fAimModelRecoilMinDegSingleCrippledLimbMult

// @f4 0x142b93330
namespace ns_atexit_fAimStabilityCrippledArmPenalty {
// src: PC_PDB_2019 0x142a169d0: fAimStabilityCrippledArmPenalty. One definition, two functions: its dynamic initializer 0x142a169d0 and its atexit
// destructor 0x142b93330.
SettingT<GameSettingCollection> fAimStabilityCrippledArmPenalty("fAimStabilityCrippledArmPenalty", -0.2f);
}   // namespace ns_atexit_fAimStabilityCrippledArmPenalty

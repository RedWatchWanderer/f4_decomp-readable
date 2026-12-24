// Functions of game/ai/Actor_ActorValueOwner in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <emmintrin.h>

// @f4 0x140dfb070
namespace ns_BSTArray_ForEach_HoldWardSpellsActiveEffectVisitor {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

class ActorValueInfo;

// src: PC_PDB_2019 (class name).  Reasoned field: the effect archetype.
class EffectSetting {
public:
    enum EffectArchetype {
        kArchetype_AccumulateMagnitude = 0x20
    };

    uint8_t unk00[0xd0];
    EffectArchetype eArchetype;
};

// src: PC_PDB_2019 (class and member names).  Reasoned field.
class ActiveEffect {
public:
    EffectSetting* QEffectSetting() const;

    uint8_t unk00[0x98];
    ActorValueInfo* pModifiedActorValue;
};

// src: PC_PDB_2019 (class and member names)
class AccumulatingValueModifierEffect : public ActiveEffect {
public:
    void BeginHold();
};

// src: PC_PDB_2019 (class name).  Reasoned field.
class ActorValue {
public:
    uint8_t unk00[0x270];
    ActorValueInfo* pWardPower;
};

// src: PC_PDB_2019 (class and member names)
template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

// src: PC_PDB_2019 (class names)
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != nullptr; }

    T* pPtr;
};

// Starts holding every ward spell.  src: PC_PDB_2019 (class name)
class HoldWardSpellsActiveEffectVisitor {
public:
    BSContainer::ForEachResult operator()(BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect)
    {
        if (arspEffect && arspEffect->QEffectSetting()->eArchetype == EffectSetting::kArchetype_AccumulateMagnitude) {
            AccumulatingValueModifierEffect* pEffect = static_cast<AccumulatingValueModifierEffect*>(arspEffect.get());
            if (pEffect->pModifiedActorValue == BSTSingletonImplicit<ActorValue>::QInstance().pWardPower) {
                pEffect->BeginHold();
            }
        }
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x140dfb070
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach(HoldWardSpellsActiveEffectVisitor&);
}   // namespace ns_BSTArray_ForEach_HoldWardSpellsActiveEffectVisitor

// @f4 0x140dfb100
namespace ns_ActiveEffectList_ForEach_HoldWardSpellsActiveEffectVisitor {
class TESObjectREFR;

void BSTArray_ForEach_HoldWardSpellsActiveEffectVisitor(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_HoldWardSpellsActiveEffectVisitor();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_HoldWardSpellsActiveEffectVisitor()
{
    unk18++;
    BSTArray_ForEach_HoldWardSpellsActiveEffectVisitor(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_HoldWardSpellsActiveEffectVisitor

// @f4 0x140dfb120
namespace ns_MagicTarget_ForEachActiveEffect_HoldWardSpellsActiveEffectVisitor {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_HoldWardSpellsActiveEffectVisitor(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_HoldWardSpellsActiveEffectVisitor(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_HoldWardSpellsActiveEffectVisitor(node, arg);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_HoldWardSpellsActiveEffectVisitor

// @f4 0x140dfb160
namespace ns_ActorValue_ForEachActorValue_lambda_14b1c3db {
struct ActorValueInfo {
    uint8_t unk000[0x16c];
    uint32_t flags;
    int32_t kind;
};
typedef ActorValueInfo AVI;

struct ArrayIter {
    AVI** ptr;
    AVI* operator*() const { return *ptr; }
    void operator++() { ++ptr; }
    bool operator!=(const ArrayIter& o) const { return ptr != o.ptr; }
};

struct AVArray {
    AVI** data;
    uint64_t capacity;
    uint32_t size;
    ArrayIter begin() { AVI** first = 0; if (size) first = data; ArrayIter r = { first }; return r; }
    ArrayIter end() { AVI** last; if (!size) last = 0; else last = data + size; ArrayIter r = { last }; return r; }
};

struct Bridge { uint8_t unk000[0x58]; void* sink; };
struct Storage { uint32_t unk; };
struct OwnerLink {
    uint8_t unk000[0x300];
    Bridge* bridge;
    uint8_t unk308[0x30];
    uint32_t unk338;
};
struct Owner { OwnerLink* link; };

struct ActorValue {
    uint8_t unk000[0x438];
    AVArray mode5;
};
struct GlobalConfig {
    uint8_t unk000[0x998];
    AVArray all;
};

extern GlobalConfig* BSTSingletonSDMBase_pinstanceS_17;

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();
int lambda_14b1c3db_operator_call(Owner* owner, AVI* item);
void CachedValues_SetActorValueDirty(void* sink, AVI* item);
void CachedValues_SetPermanentActorValueDirty(void* sink, AVI* item);
void ActorValueStorage_RemoveBaseActorValue(uint32_t* field, AVI* item);

void ActorValue_ForEachActorValue_lambda_14b1c3db(Owner* owner, int type)
{
    if (type == 5) {
        ActorValue* av = BSTSingletonImplicit_ActorValue_QInstance();
        for (AVI* info : av->mode5) {
            if (!info)
                continue;
            if (!lambda_14b1c3db_operator_call(owner, info))
                return;
        }
        return;
    }
    GlobalConfig* cfg = BSTSingletonSDMBase_pinstanceS_17;
    for (AVI* info : cfg->all) {
        if (!info)
            continue;
        if (type == 10 || info->kind == type) {
            uint32_t flags = info->flags;
            if (!((uint8_t)(flags >> 1) & 1) && ((uint8_t)(flags >> 15) & 1)) {
                if (owner->link->bridge && owner->link->bridge->sink) {
                    CachedValues_SetActorValueDirty(owner->link->bridge->sink, info);
                    CachedValues_SetPermanentActorValueDirty(owner->link->bridge->sink, info);
                }
                ActorValueStorage_RemoveBaseActorValue(&owner->link->unk338, info);
            }
        }
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_14b1c3db

// @f4 0x140dfb2a0
namespace ns_ActorValue_ForEachActorValue_lambda_2af2606a {
// addr: 0x140bb2c10
// src: public symbol name, PC_PDB_2019 0x140bb2c10
// ActorValue::ForEachActorValue<lambda>(arFunctor, aeType)

struct ActorValueInfo
{
    char pad000[0x16c];
    unsigned int flags;
    int type;
};

struct AVInfoArray
{
    ActorValueInfo** data;
    unsigned int capacity;
    unsigned int pad;
    unsigned int size;
};

struct ActorValue_140bb2c10
{
    char pad000[0x438];
    AVInfoArray avList;
};

struct ActorValueOwnerList
{
    char pad000[0x998];
    AVInfoArray avList;
};

struct Lambda;

// BSTSingletonImplicit<ActorValue>::QInstance
ActorValue_140bb2c10& BSTSingletonImplicit_ActorValue_QInstance();
// lambda operator()
int lambda_2af2606a_operator_call(const Lambda* functor, ActorValueInfo* info);
extern ActorValueOwnerList* BSTSingletonSDMBase_pinstanceS_17;

void ActorValue_ForEachActorValue_lambda_2af2606a(const Lambda& arFunctor, int aeType)
{
    if (aeType == 5)
    {
        AVInfoArray& arr = BSTSingletonImplicit_ActorValue_QInstance().avList;
        ActorValueInfo** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo* info = *it;
            if (info)
            {
                if (!lambda_2af2606a_operator_call(&arFunctor, info))
                    return;
            }
        }
    }
    else
    {
        AVInfoArray& arr = BSTSingletonSDMBase_pinstanceS_17->avList;
        ActorValueInfo** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo* info = *it;
            if (info && (aeType == 10 || info->type == aeType) && !(bool)((info->flags >> 1) & 1))
            {
                if (!lambda_2af2606a_operator_call(&arFunctor, info))
                    return;
            }
        }
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_2af2606a

// @f4 0x140dfb380
namespace ns_ActorValue_ForEachActorValue_lambda_8e475e2e {
class ActorValueInfo;

// src: PC_PDB_2019 (singleton accessor)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: reasoned from the actor-value and form array layouts
template <class T>
struct FormArray : BSTArrayHeapAllocator, BSTArrayBase
{
    const T* begin() const { return size == 0 ? 0 : static_cast<const T*>(data); }
    const T* end() const { return size == 0 ? 0 : static_cast<const T*>(data) + size; }
};

// src: PC_PDB_2019 (class and singleton fields)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    enum AVType
    {
        kCondition = 5,
        kAll = 10
    };

    template <class Functor>
    static void ForEachActorValue(const Functor& arFunctor, AVType aeType);

    ActorValueInfo* pABSORB_CHANCE;
    ActorValueInfo* pACTION_POINTS;
    ActorValueInfo* pAGGRESSION;
    ActorValueInfo* pAGILITY;
    ActorValueInfo* pAIM_STABILITY;
    ActorValueInfo* pALCHEMY;
    ActorValueInfo* pANIMATION_MULT;
    ActorValueInfo* pARMOR_PERKS;
    ActorValueInfo* pASSISTANCE;
    ActorValueInfo* pATTACK_DAMAGE_MULT;
    ActorValueInfo* pBLINDNESS;
    ActorValueInfo* pBLOCK;
    ActorValueInfo* pBLOODY_MESS;
    ActorValueInfo* pBOW_SPEED_BONUS;
    ActorValueInfo* pBOW_STAGGER_BONUS;
    ActorValueInfo* pBRAIN_CONDITION;
    ActorValueInfo* pCARRY_WEIGHT;
    ActorValueInfo* pCHARISMA;
    ActorValueInfo* pCOMBAT_HEALTH_REGEN_MULT;
    ActorValueInfo* pCONFIDENCE;
    ActorValueInfo* pCRITICAL_CHANCE;
    ActorValueInfo* pDAMAGE_RESISTANCE;
    ActorValueInfo* pDEAFNESS;
    ActorValueInfo* pENCHANTING;
    ActorValueInfo* pENDURANCE;
    ActorValueInfo* pENDURANCE_CONDITION;
    ActorValueInfo* pEXPERIENCE;
    ActorValueInfo* pHEALTH;
    ActorValueInfo* pHEAL_RATE_MULT;
    ActorValueInfo* pIDLE_CHATTER_TIME_MIN;
    ActorValueInfo* pIDLE_CHATTER_TIME_MAX;
    ActorValueInfo* pIGNORE_CRIPPLED_LIMBS;
    ActorValueInfo* pINTELLIGENCE;
    ActorValueInfo* pINVISIBILITY;
    ActorValueInfo* pKARMA;
    ActorValueInfo* pLEFT_ATTACK_CONDITION;
    ActorValueInfo* pLEFT_ITEM_CHARGE;
    ActorValueInfo* pLEFT_MOBILITY_CONDITION;
    ActorValueInfo* pLEFT_WEAPON_SPEED_MULT;
    ActorValueInfo* pLOCKPICKING;
    ActorValueInfo* pLUCK;
    ActorValueInfo* pMASS;
    ActorValueInfo* pMELEE_DAMAGE;
    ActorValueInfo* pMORALITY;
    ActorValueInfo* pMOVEMENT_NOISE_MULT;
    ActorValueInfo* pNIGHT_EYE_BONUS;
    ActorValueInfo* pPERCEPTION;
    ActorValueInfo* pPERCEPTION_CONDITION;
    ActorValueInfo* pPICKPOCKET;
    ActorValueInfo* pPOISON_RESISTANCE;
    ActorValueInfo* pPOWER_ARMOR_BATTERY;
    ActorValueInfo* pPOWER_ARMOR_HEAD_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_TORSO_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_LEFT_ARM_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_RIGHT_ARM_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_LEFT_LEG_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_RIGHT_LEG_CONDITION;
    ActorValueInfo* pRAD_HEALTH_MAX;
    ActorValueInfo* pRADS;
    ActorValueInfo* pFATIGUE_AP_MAX;
    ActorValueInfo* pFATIGUE;
    ActorValueInfo* pREFLECT_DAMAGE;
    ActorValueInfo* pRESTORE_CONDITION_RATE;
    ActorValueInfo* pRIGHT_ATTACK_CONDITION;
    ActorValueInfo* pRIGHT_ITEM_CHARGE;
    ActorValueInfo* pRIGHT_MOBILITY_CONDITION;
    ActorValueInfo* pROTATION_SPEED_CONDITION;
    ActorValueInfo* pSHIELD_PERKS;
    ActorValueInfo* pSHOUT_RECOVERY_MULT;
    ActorValueInfo* pSNEAK;
    ActorValueInfo* pSPEECHCRAFT;
    ActorValueInfo* pSPEED_MULT;
    ActorValueInfo* pSTAMINA;
    ActorValueInfo* pSTRENGTH;
    ActorValueInfo* pSUSPICIOUS;
    ActorValueInfo* pTELEKINESIS;
    ActorValueInfo* pUNARMED_DAMAGE;
    ActorValueInfo* pVANS_PERK;
    ActorValueInfo* pWARD_POWER;
    ActorValueInfo* pWAITING_FOR_PLAYER;
    ActorValueInfo* pWATER_BREATHING;
    ActorValueInfo* pWATER_WALKING;
    ActorValueInfo* pWEAPON_SPEED_MULT;
    ActorValueInfo* pWEAP_RELOAD_SPEED_MULT;
    ActorValueInfo* pRESTORE_HEALTH_RATE;
    ActorValueInfo* pRESTORE_AP_RATE;
    ActorValueInfo* pAP_RATE_MULT;
    ActorValueInfo* pRESTORE_RADS_RATE;
    ActorValueInfo* pRADS_RATE_MULT;
    ActorValueInfo* pRESTORE_FATIGUE_RATE;
    ActorValueInfo* pFATIGUE_RATE_MULT;
    ActorValueInfo* pCONDITION_RATE_MULT;
    ActorValueInfo* pFIRE_RESISTANCE;
    ActorValueInfo* pELECTRICAL_RESISTANCE;
    ActorValueInfo* pFROST_RESISTANCE;
    ActorValueInfo* pMAGIC_RESISTANCE;
    ActorValueInfo* pRAD_INGESTION_RESISTANCE;
    ActorValueInfo* pRAD_EXPOSURE_RESISTANCE;
    ActorValueInfo* pENERGY;
    ActorValueInfo* pENERGY_RESISTANCE;
    ActorValueInfo* pPARALYSIS;
    ActorValueInfo* pATTACK_CONDITION_ALT1;
    ActorValueInfo* pATTACK_CONDITION_ALT2;
    ActorValueInfo* pATTACK_CONDITION_ALT3;
    ActorValueInfo* pPOWER_GENERATED;
    ActorValueInfo* pPOWER_RADIATION;
    ActorValueInfo* pPOWER_REQUIRED;
    ActorValueInfo* pRESOURCE_FOOD;
    ActorValueInfo* pRESOURCE_WATER;
    ActorValueInfo* pRESOURCE_SAFETY;
    ActorValueInfo* pRESOURCE_BED;
    ActorValueInfo* pRESOURCE_HAPPINESS;
    ActorValueInfo* pRESOURCE_ARTILLERY;
    ActorValueInfo* pWORKSHOP_ITEM_OVERLAP;
    ActorValueInfo* pWORKSHOP_ITEM_CLAMP_DIRECTION;
    ActorValueInfo* pWORKSHOP_ITEM_Z_OFFSET;
    ActorValueInfo* pWORKSHOP_PLAYER_OWNED;
    ActorValueInfo* pWORKSHOP_ACTOR_WOUNDED;
    ActorValueInfo* pWORKSHOP_STACKABLE_ITEM;
    ActorValueInfo* pWORKSHOP_SNAP_POINT_RADIUS;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    FormArray<ActorValueInfo*> conditionValues;
};

// src: RTTI (base classes) and reasoned member layout
class TESFullName : public BaseFormComponent
{
    BSFixedString fullName;
};

class TESDescription : public BaseFormComponent
{
    uint64_t unk08;
    uint64_t unk10;
};

class ActorValueInfo : public TESForm, public TESFullName, public TESDescription
{
    BSFixedString editorID;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint32_t unk168;

public:
    enum FlagBit { kSkipTypeScanBit = 1, kNoRestoreBit = 28 };

    uint32_t flags;
    ActorValue::AVType type;
};

// src: RTTI (owner interface) and PC_PDB_2019 (RestoreActorValue)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&) const;
    virtual float GetBaseActorValue(const ActorValueInfo&) const;
    virtual void SetBaseActorValue(const ActorValueInfo&, float);
    virtual void SetActorValue(const ActorValueInfo&, float);
    virtual void ActorValueOperation6();
    virtual void ActorValueOperation7();
    virtual void RestoreActorValue(const ActorValueInfo&, float);
};

// src: RTTI (base subobjects)
class BSHandleRefObject : public NiRefObject {};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner
{};

// src: PC_PDB_2019 (restore rate accessor)
class Actor : public TESObjectREFR
{
public:
    float GetRestoreActorValueRate(const ActorValueInfo&);
};

// src: reasoned from TESDataHandler's form arrays and the actor-value form ID
class TESDataHandler
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;

public:
    enum { kActorValueInfo = 0x62, kFormTypeCount = 0xA2 };
    FormArray<TESForm*> forms[kFormTypeCount];
};

extern "C" TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;

// src: PC_PDB_2019 0x140dfb380
class lambda_8e475e2eb9a25bc1d065771c1bee637f
{
public:
    Actor* actor;
    const float* elapsedTime;
};

// src: PC_PDB_2019 0x140dfb380
template <>
void ActorValue::ForEachActorValue(const lambda_8e475e2eb9a25bc1d065771c1bee637f& arFunctor,
                                  ActorValue::AVType aeType)
{
    if (aeType == kCondition) {
        const auto& values = QInstance().conditionValues;
        for (const ActorValueInfo* info : values) {
            if (info) {
                const auto flags = info->flags;
                const auto restoreFlag = static_cast<uint8_t>(flags >> ActorValueInfo::kNoRestoreBit);
                if (!(restoreFlag & 1)) {
                    Actor* actor = arFunctor.actor;
                    const __m128 elapsed = _mm_load_ss(arFunctor.elapsedTime);
                    const __m128 rate = _mm_set1_ps(actor->GetRestoreActorValueRate(*info));
                    if (_mm_cvtss_f32(rate) > 0.0f) {
                        const float amount = _mm_cvtss_f32(_mm_mul_ss(elapsed, rate));
                        actor->RestoreActorValue(*info, amount);
                    }
                }
            }
        }
        return;
    }

    const auto& forms = BSTSingletonSDMBase_pinstanceS_17->forms[TESDataHandler::kActorValueInfo];
    for (const TESForm* form : forms) {
        const auto* info = static_cast<const ActorValueInfo*>(form);
        if (info && (aeType == kAll || info->type == aeType)) {
            const auto flags = info->flags;
            const auto typeFlag = static_cast<uint8_t>(flags >> ActorValueInfo::kSkipTypeScanBit);
            if (!(typeFlag & 1)) {
                const auto restoreFlag = static_cast<uint8_t>(flags >> ActorValueInfo::kNoRestoreBit);
                if (!(restoreFlag & 1)) {
                    Actor* actor = arFunctor.actor;
                    const float elapsed = _mm_cvtss_f32(_mm_load_ss(arFunctor.elapsedTime));
                    float rate = actor->GetRestoreActorValueRate(*info);
                    if (rate > 0.0f) {
                        rate *= elapsed;
                        actor->RestoreActorValue(*info, rate);
                    }
                }
            }
        }
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_8e475e2e

// @f4 0x140dfb5f0
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_c2498440 {
// IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_c2498440: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph_lambda_c2498440, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result {
public:
    virtual ~Result();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph_lambda_c2498440(Result* a_result, void* a_arg);

class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_c2498440(void* a_arg);
};

void Object::IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_c2498440(void* a_arg)
{
    Result* result = 0;
    if (Unk04(&result)) {
        BSAnimationGraphManager_ForEachAnimationGraph_lambda_c2498440(result, a_arg);
    }
    Result* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_c2498440

// @f4 0x140dfb640
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_eaa6391d_lambda_ebdcf8e3 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_eaa6391d_lambda_ebdcf8e3(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_eaa6391d_lambda_ebdcf8e3(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_eaa6391d_lambda_ebdcf8e3

// @f4 0x140dfb710
namespace ns_TESDataHandler_ForEachFormOfType_lambda_0a1bb529 {
struct Item {
    uint8_t field_000[0x16c];
    uint32_t flags;
    uint32_t kind;
};

struct ItemList {
    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    ItemList lists[1];
};

struct Query {
    const int* wanted;
    void* target;
};

int lambda_2af2606a_operator_call(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void TESDataHandler_ForEachFormOfType_lambda_0a1bb529(Owner* owner, int index, Query* query) {
    for (Item* item : owner->lists[index]) {
        if (item) {
            int kind = *query->wanted;
            if (kind == 10 || item->kind == kind) {
                bool disabled = ((item->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (lambda_2af2606a_operator_call(query->target, item) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_0a1bb529

// @f4 0x140dfb7a0
namespace ns_TESDataHandler_ForEachFormOfType_lambda_2a9eff19 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int lambda_2a9eff19_operator_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType_lambda_2a9eff19(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && lambda_2a9eff19_operator_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_2a9eff19

// @f4 0x140dfb810
namespace ns_TESDataHandler_ForEachFormOfType_lambda_3523f550 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int lambda_3523f550_operator_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType_lambda_3523f550(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && lambda_3523f550_operator_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_3523f550

// @f4 0x140dfb880
namespace ns_ProcessLists_ForEachHighActor_lambda_41b1ae8c {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x40.  src: reasoned name
struct Owner {
    char unknown000[0x40];
    Member member;

    void ProcessLists_ForEachHighActor_lambda_41b1ae8c(Arg* arg);
};

void BSTArray_ForEach_lambda_9e2b9b08(Member* member, Arg** arg);

// Hands the member a copy of the argument by address.
void Owner::ProcessLists_ForEachHighActor_lambda_41b1ae8c(Arg* arg)
{
    Arg* copy = arg;
    BSTArray_ForEach_lambda_9e2b9b08(&member, &copy);
}
}   // namespace ns_ProcessLists_ForEachHighActor_lambda_41b1ae8c

// @f4 0x140dfb8a0
namespace ns_Actor_ForEachMagicCaster_InterruptWardSpellsMagicCasterVisitor {
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" bool MagicItem_HasActorValueEffect(void* a, void* b);
extern "C" void MagicCaster_InterruptCast(void* self, int flag);

struct Cls {
    uint8_t unk00[0x3c8];
    void* slots[4];
};

extern "C" void Actor_ForEachMagicCaster_InterruptWardSpellsMagicCasterVisitor(Cls* self)
{
    void** slot = self->slots;
    uint64_t count = 4;
    do {
        void* rbx = *slot;
        if (rbx != nullptr) {
            void* rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0x28);
            if (rcx != nullptr) {
                void** vtbl = *reinterpret_cast<void***>(rcx);
                int result = reinterpret_cast<int(*)(void*)>(vtbl[0x348 / 8])(rcx);
                if (result == 2) {
                    void* rax = BSTSingletonImplicit_ActorValue_QInstance();
                    void* rcx2 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0x28);
                    void* rdx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x270);
                    if (MagicItem_HasActorValueEffect(rcx2, rdx)) {
                        MagicCaster_InterruptCast(rbx, 0);
                    }
                }
            }
        }
        ++slot;
        --count;
    } while (count != 0);
}
}   // namespace ns_Actor_ForEachMagicCaster_InterruptWardSpellsMagicCasterVisitor

// @f4 0x140dfb920
namespace ns_BGSBodyPartData_ForEachPart_lambda_2ce5df49 {
// A body part carries the actor value owner used by the crippling test.
// src: PDB 1.10.155
struct BodyPart
{
    uint8_t pad00[0x100]; // 0x00
    void* actorValue;     // 0x100 Data.pActorValue
};

// The body part data holds the array of parts scanned by the visitor.
// src: PDB 1.10.155
struct BodyPartData
{
    uint8_t pad00[0x58];       // 0x00
    BodyPart* parts[26];       // 0x58 pPartArray
};

// The owner exposes an actor value subobject with a virtual table.
struct ValueOwner
{
    void** vtable; // 0x00
};

// The actor value subobject lives at +0x58 on the captured actor.
struct ActorValueHolder
{
    uint8_t pad00[0x58];   // 0x00
    ValueOwner valueOwner; // 0x58
};

// The visitor keeps a result byte and the actor whose values it reads.
struct CrippledVisitor
{
    uint8_t* result;       // 0x00 bresult
    ActorValueHolder* actor; // 0x08 __this
};

// Visits each body part until the visitor asks to stop.
// BGSBodyPartData::ForEachPart<Actor::IsCrippled::lambda>  src: PDB 1.10.155
void BGSBodyPartData_ForEachPart_lambda_2ce5df49(BodyPartData* self, CrippledVisitor* visitor)
{
    bool keepGoing = true;
    unsigned int index = 0;
    BodyPart** part = self->parts;
    do
    {
        if (!keepGoing)
            break;
        if (*part != nullptr)
        {
            void* actorValue = (*part)->actorValue;
            int crippled = actorValue != nullptr &&
                !(((float (*)(ValueOwner*, void*))visitor->actor->valueOwner.vtable[1])(
                    &visitor->actor->valueOwner, actorValue) > 0.0f);
            *visitor->result = static_cast<uint8_t>(crippled);
            keepGoing = !*visitor->result;
        }
        ++index;
        ++part;
    } while (index < 26);
}
}   // namespace ns_BGSBodyPartData_ForEachPart_lambda_2ce5df49

// @f4 0x140dfb9b0
namespace ns_IsInArray_Actor_ActorValueOwner {
struct BSTEventSinkDragonSoulGained_Event;  // BSTEventSink<DragonSoulGained::Event>

// BSTArray<BSTEventSink<DragonSoulGained::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDragonSoulGained_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<DragonSoulGained::Event>*, BSTEventSink<DragonSoulGained::Event>*>: tells whether two items are the same.
struct BSTEventSinkDragonSoulGained_EventEqualFunctor {
    bool operator()(const BSTEventSinkDragonSoulGained_Event* a, const BSTEventSinkDragonSoulGained_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkDragonSoulGained_EventPtrArray& array, BSTEventSinkDragonSoulGained_Event*& key, BSTEventSinkDragonSoulGained_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkDragonSoulGained_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Actor_ActorValueOwner

// @f4 0x140dfba10
namespace ns_IsInArray_Actor_ActorValueOwner_2 {
struct BSTEventSinkDragonSoulGained_Event;  // BSTEventSink<DragonSoulGained::Event>

// BSTArray<BSTEventSink<DragonSoulGained::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDragonSoulGained_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkDragonSoulGained_EventPtrArray& array, BSTEventSinkDragonSoulGained_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkDragonSoulGained_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Actor_ActorValueOwner_2

// @f4 0x140dfba70
namespace ns_BSTArray_BSTEventSink_DragonSoulGained_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_DragonSoulGained_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_DragonSoulGained_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140dfbab0
namespace ns_BSTEventSource_DragonSoulGained_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DFBAB0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DFBAB0();
};

// Starts unlocked with empty lists.
LockedLists140DFBAB0::LockedLists140DFBAB0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_DragonSoulGained_Event_ctor

// @f4 0x140dfbb60
namespace ns_BSTArray_BSTEventSink_DragonSoulGained_Event_BSTArrayHeapAllocator_dtor {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTArray_BSTEventSink_DragonSoulGained_Event_BSTArrayHeapAllocator_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_BSTEventSink_DragonSoulGained_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140dfbbc0
namespace ns_BSTEventSource_DragonSoulGained_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_DragonSoulGained_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_DragonSoulGained_Event_dtor

// @f4 0x140dfbcb0
namespace ns_HoldWardSpellsActiveEffectVisitor_operator_call {
extern "C" void* ActiveEffect_QEffectSetting(void* self);
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" void AccumulatingValueModifierEffect_BeginHold(void* self);

extern "C" int HoldWardSpellsActiveEffectVisitor_operator_call(void* a1, void** a2)
{
    void* p = *a2;
    if (p != nullptr) {
        void* r = ActiveEffect_QEffectSetting(p);
        if (*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(r) + 0xd0) == 0x20) {
            void* q = *a2;
            void* s = BSTSingletonImplicit_ActorValue_QInstance();
            void* t = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(s) + 0x270);
            if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(q) + 0x98) == t) {
                AccumulatingValueModifierEffect_BeginHold(q);
            }
        }
    }
    return 1;
}
}   // namespace ns_HoldWardSpellsActiveEffectVisitor_operator_call

// @f4 0x140dfbd00
namespace ns_InterruptWardSpellsMagicCasterVisitor_operator_call {
// Dispatch table of the renderable object; the state query occupies slot 0x348.
struct GameObj;

struct GameObjVTable {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    int (*slot348)(GameObj* self);
};

// The object carries its dispatch table at offset 0.
struct GameObj {
    GameObjVTable* vtable;
};

// Process-wide table returned by the initializer; the lookup key sits at 0x270.
struct ProcessTable {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    void* key;
};

// The caller's argument holds the target object at offset 0x28.
struct CallerArg {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    GameObj* obj;
};

extern "C" ProcessTable* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" bool MagicItem_HasActorValueEffect(GameObj* object, void* key);
extern "C" void MagicCaster_InterruptCast(CallerArg* arg, int mode);

// Returns true on every path; the checks gate the side effects only.
bool InterruptWardSpellsMagicCasterVisitor_operator_call(void* owner, CallerArg* arg) {
    if (!arg)
        return true;

    GameObj* obj = arg->obj;
    if (!obj)
        return true;

    GameObjVTable* vt = obj->vtable;
    if (vt->slot348(obj) != 2)
        return true;

    ProcessTable* table = BSTSingletonImplicit_ActorValue_QInstance();
    if (!MagicItem_HasActorValueEffect(arg->obj, table->key))
        return true;

    MagicCaster_InterruptCast(arg, 0);
    return true;
}
}   // namespace ns_InterruptWardSpellsMagicCasterVisitor_operator_call

// @f4 0x140dfbd70
namespace ns_ModBaseActorValueFunctor_operator_call {
extern "C" void ActorValueStorage_GetBaseValueAt(void* self, void* a, float* out);
extern "C" void ActorValueStorage_SetBaseActorValue(void* self, void* a, float value);

struct Cls {
    void* unk00;
    void* unk08;
    float unk10;
};

extern "C" float ModBaseActorValueFunctor_operator_call(Cls* self)
{
    float local = 0.0f;
    ActorValueStorage_GetBaseValueAt(static_cast<uint8_t*>(self->unk00) + 0x338, self->unk08, &local);
    float value = local + self->unk10;
    ActorValueStorage_SetBaseActorValue(static_cast<uint8_t*>(self->unk00) + 0x338, self->unk08, value);
    return value - local;
}
}   // namespace ns_ModBaseActorValueFunctor_operator_call

// @f4 0x140dfbde0
namespace ns_SetBaseActorValueFunctor_operator_call {
extern "C" void ActorValueStorage_GetBaseValueAt(void* self, void* a, float* out);
extern "C" void ActorValueStorage_SetBaseActorValue(void* self, void* a, float b);

struct Cls {
    void* ptr00;
    void* ptr08;
    float f10;
};

extern "C" float SetBaseActorValueFunctor_operator_call(Cls* self)
{
    float local = 0.0f;
    ActorValueStorage_GetBaseValueAt(reinterpret_cast<uint8_t*>(self->ptr00) + 0x338, self->ptr08, &local);
    ActorValueStorage_SetBaseActorValue(reinterpret_cast<uint8_t*>(self->ptr00) + 0x338, self->ptr08, self->f10);
    return self->f10 - local;
}
}   // namespace ns_SetBaseActorValueFunctor_operator_call

// @f4 0x140dfbe40
namespace ns_BSTArray_BSTEventSink_DragonSoulGained_Event_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_DragonSoulGained_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_DragonSoulGained_Event_BSTArrayHeapAllocator_Add

// @f4 0x140dfbea0
namespace ns_BSTArray_AddUninitialized_Actor_ActorValueOwner {
struct BSTEventSinkDragonSoulGained_Event;  // BSTEventSink<DragonSoulGained::Event>

// BSTArray<BSTEventSink<DragonSoulGained::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDragonSoulGained_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkDragonSoulGained_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkDragonSoulGained_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_Actor_ActorValueOwner

// @f4 0x140dfbee0
namespace ns_BSTArray_BSTEventSink_DragonSoulGained_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkDragonSoulGained_Event;  // BSTEventSink<DragonSoulGained::Event>

// BSTArray<BSTEventSink<DragonSoulGained::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDragonSoulGained_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkDragonSoulGained_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_DragonSoulGained_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140dfbf10
namespace ns_BSTArray_DestructItems_Actor_ActorValueOwner {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_Actor_ActorValueOwner()
{
}
}   // namespace ns_BSTArray_DestructItems_Actor_ActorValueOwner

// @f4 0x140dfbf20
namespace ns_Actor_GetBaseActorValueDirect {
struct Object;

struct Object
{
    uint8_t pad0[0x338];
    unsigned char m8; // +0x8
};

void ActorValueStorage_GetBaseValueAt(void*);

void Actor_GetBaseActorValueDirect(Object* apArg1)
{
    ActorValueStorage_GetBaseValueAt(&apArg1->m8);
}
}   // namespace ns_Actor_GetBaseActorValueDirect

// @f4 0x140dfbf30
namespace ns_BSTArray_MoveItems_Actor_ActorValueOwner {
struct BSTEventSinkDragonSoulGained_Event;  // BSTEventSink<DragonSoulGained::Event>

// BSTArray<BSTEventSink<DragonSoulGained::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDragonSoulGained_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkDragonSoulGained_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkDragonSoulGained_Event*));
}
}   // namespace ns_BSTArray_MoveItems_Actor_ActorValueOwner

// @f4 0x140dfbf60
namespace ns_BSTEventSource_DragonSoulGained_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_DragonSoulGained_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_DragonSoulGained_Event_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_DragonSoulGained_Event_Notify

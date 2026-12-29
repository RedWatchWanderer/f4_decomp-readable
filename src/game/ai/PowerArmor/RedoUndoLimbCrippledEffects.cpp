#include "f4_common.h"
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "Actor.h"

void BSTArrayBase_ctor(BSTArrayBase* apArray);
void BSTArrayBase_dtor(BSTArrayBase* apArray);

class ActorValueInfo;

// Range-for support of BSTArray.  src: PC_PDB_2019 (BSTArray iterator)
template <class T> class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }

    T* pItem;
};

template <class T, class A> inline BSTArrayIterator<T> begin(BSTArray<T, A>& arArray)
{
    return BSTArrayIterator<T>(arArray.size == 0 ? 0 : static_cast<T*>(arArray.data));
}
template <class T, class A> inline BSTArrayIterator<T> end(BSTArray<T, A>& arArray)
{
    return BSTArrayIterator<T>(arArray.size == 0 ? 0 : static_cast<T*>(arArray.data) + arArray.size);
}

// src: PC_PDB_2019 (BSScrapArray)
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() { BSTArrayBase_ctor(this); }
    ~BSScrapArray()
    {
        if (this->data)
        {
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    void SetSize(uint32_t auiSize)
    {
        if (auiSize && auiSize != this->size && auiSize > this->capacity)
        {
            bool bAllocated = this->capacity == 0 ? this->Allocate(auiSize, sizeof(T)) : this->Reallocate(auiSize, this->size, 0, 0, sizeof(T));
            if (!bAllocated)
                return;
        }
        this->size = auiSize;
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

// src: PC_PDB_2019 (ActorValue)
class ActorValue
{
public:
    enum AVType
    {
        AVTYPE_CONDITION = 5
    };

    static unsigned int GetAVTypeCount(AVType aeType);
    template <class F> static void ForEachActorValue(const F& arFunctor, AVType aeType);

    void* pABSORB_CHANCE;
    void* pACTION_POINTS;
    void* pAGGRESSION;
    void* pAGILITY;
    void* pAIM_STABILITY;
    void* pALCHEMY;
    void* pANIMATION_MULT;
    void* pARMOR_PERKS;
    void* pASSISTANCE;
    void* pATTACK_DAMAGE_MULT;
    void* pBLINDNESS;
    void* pBLOCK;
    void* pBLOODY_MESS;
    void* pBOW_SPEED_BONUS;
    void* pBOW_STAGGER_BONUS;
    void* pBRAIN_CONDITION;
    void* pCARRY_WEIGHT;
    void* pCHARISMA;
    void* pCOMBAT_HEALTH_REGEN_MULT;
    void* pCONFIDENCE;
    void* pCRITICAL_CHANCE;
    void* pDAMAGE_RESISTANCE;
    void* pDEAFNESS;
    void* pENCHANTING;
    void* pENDURANCE;
    void* pENDURANCE_CONDITION;
    void* pEXPERIENCE;
    void* pHEALTH;
    void* pHEAL_RATE_MULT;
    void* pIDLE_CHATTER_TIME_MIN;
    void* pIDLE_CHATTER_TIME_MAX;
    ActorValueInfo* pIGNORE_CRIPPLED_LIMBS;
    void* pINTELLIGENCE;
    void* pINVISIBILITY;
    void* pKARMA;
    void* pLEFT_ATTACK_CONDITION;
    void* pLEFT_ITEM_CHARGE;
    void* pLEFT_MOBILITY_CONDITION;
    void* pLEFT_WEAPON_SPEED_MULT;
    void* pLOCKPICKING;
    void* pLUCK;
    void* pMASS;
    void* pMELEE_DAMAGE;
    void* pMORALITY;
    void* pMOVEMENT_NOISE_MULT;
    void* pNIGHT_EYE_BONUS;
    void* pPERCEPTION;
    void* pPERCEPTION_CONDITION;
    void* pPICKPOCKET;
    void* pPOISON_RESISTANCE;
    void* pPOWER_ARMOR_BATTERY;
    void* pPOWER_ARMOR_HEAD_CONDITION;
    void* pPOWER_ARMOR_TORSO_CONDITION;
    void* pPOWER_ARMOR_LEFT_ARM_CONDITION;
    void* pPOWER_ARMOR_RIGHT_ARM_CONDITION;
    void* pPOWER_ARMOR_LEFT_LEG_CONDITION;
    void* pPOWER_ARMOR_RIGHT_LEG_CONDITION;
    void* pRAD_HEALTH_MAX;
    void* pRADS;
    void* pFATIGUE_AP_MAX;
    void* pFATIGUE;
    void* pREFLECT_DAMAGE;
    void* pRESTORE_CONDITION_RATE;
    void* pRIGHT_ATTACK_CONDITION;
    void* pRIGHT_ITEM_CHARGE;
    void* pRIGHT_MOBILITY_CONDITION;
    void* pROTATION_SPEED_CONDITION;
    void* pSHIELD_PERKS;
    void* pSHOUT_RECOVERY_MULT;
    void* pSNEAK;
    void* pSPEECHCRAFT;
    void* pSPEED_MULT;
    void* pSTAMINA;
    void* pSTRENGTH;
    void* pSUSPICIOUS;
    void* pTELEKINESIS;
    void* pUNARMED_DAMAGE;
    void* pVANS_PERK;
    void* pWARD_POWER;
    void* pWAITING_FOR_PLAYER;
    void* pWATER_BREATHING;
    void* pWATER_WALKING;
    void* pWEAPON_SPEED_MULT;
    void* pWEAP_RELOAD_SPEED_MULT;
    void* pRESTORE_HEALTH_RATE;
    void* pRESTORE_AP_RATE;
    void* pAP_RATE_MULT;
    void* pRESTORE_RADS_RATE;
    void* pRADS_RATE_MULT;
    void* pRESTORE_FATIGUE_RATE;
    void* pFATIGUE_RATE_MULT;
    void* pCONDITION_RATE_MULT;
    void* pFIRE_RESISTANCE;
    void* pELECTRICAL_RESISTANCE;
    void* pFROST_RESISTANCE;
    void* pMAGIC_RESISTANCE;
    void* pRAD_INGESTION_RESISTANCE;
    void* pRAD_EXPOSURE_RESISTANCE;
    void* pENERGY;
    void* pENERGY_RESISTANCE;
    void* pPARALYSIS;
    void* pATTACK_CONDITION_ALT1;
    void* pATTACK_CONDITION_ALT2;
    void* pATTACK_CONDITION_ALT3;
    void* pPOWER_GENERATED;
    void* pPOWER_RADIATION;
    void* pPOWER_REQUIRED;
    void* pRESOURCE_FOOD;
    void* pRESOURCE_WATER;
    void* pRESOURCE_SAFETY;
    void* pRESOURCE_BED;
    void* pRESOURCE_HAPPINESS;
    void* pRESOURCE_ARTILLERY;
    void* pWORKSHOP_ITEM_OVERLAP;
    void* pWORKSHOP_ITEM_CLAMP_DIRECTION;
    void* pWORKSHOP_ITEM_Z_OFFSET;
    void* pWORKSHOP_PLAYER_OWNED;
    void* pWORKSHOP_ACTOR_WOUNDED;
    void* pWORKSHOP_STACKABLE_ITEM;
    void* pWORKSHOP_SNAP_POINT_RADIUS;
    void* pWORKSHOP_ANYTHING_IS_GROUND;
    void* pWORKSHOP_MAX_TRIANGLES;
    void* pWORKSHOP_MAX_DRAWS;
    void* pWORKSHOP_CURRENT_TRIANGLES;
    void* pWORKSHOP_CURRENT_DRAWS;
    void* pWORKSHOP_IGNORE_SIMPLE_INTERSECTIONS;
    void* pWORKSHOP_ALLOW_UNSUPPORTED_STACKING;
    void* pWORKSHOP_SNAP_TRANSMITS_POWER;
    void* pWORKSHOP_POWER_CONNECTION;
    void* pLOGIC_OPERATION;
    void* pLOGIC_OUTPUT;
    void* pIGNORE_PLAYER_WHILE_FRENZIED;
    void* kHardcodedActorValuesA_pBuffer;
    void* unk428;
    void* unk430;
    BSTArray<ActorValueInfo*, BSTArrayHeapAllocator> ConditionActorValuesA;
};

// src: PC_PDB_2019 (BSTSingletonImplicit)
template <class T> class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// ActorValueOwner's virtual functions up to ModActorValue.  src: vtable of ActorValueOwner
class ActorValueOwnerInterface
{
public:
    virtual ~ActorValueOwnerInterface();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual void Unk010();
    virtual void Unk018();
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo& arInfo, float afDelta);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo& arInfo, float afDelta);
};

// A reference seen with the actor value owner part above, for the slot the shared header leaves unnamed.
class ActorValueOwnerReference : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwnerInterface
{
};

extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
void TESDataHandler_ForEachFormOfType_lambda_8d7b9fb9(void* apMap, unsigned int auiKey, void* apFunctor);

// Wraps the caller's functor for the actor value map walk.
template <class F> struct ActorValueOfTypeFunctor
{
    ActorValue::AVType* peType;
    const F* pFunctor;
};

// src: PC_PDB_2019 (ActorValue::ForEachActorValue)
template <class F> void ActorValue::ForEachActorValue(const F& arFunctor, AVType aeType)
{
    if (aeType == AVTYPE_CONDITION)
    {
        for (ActorValueInfo* pInfo : BSTSingletonImplicit<ActorValue>::QInstance().ConditionActorValuesA)
        {
            if (pInfo)
                arFunctor(*pInfo);
        }
    }
    else
    {
        ActorValueOfTypeFunctor<F> kFunctor = { &aeType, &arFunctor };
        TESDataHandler_ForEachFormOfType_lambda_8d7b9fb9(BSTSingletonSDMBase_pinstanceS_TESDataHandler, 0x62, &kFunctor);
    }
}

// Second pass: breaks again the condition values that were at zero.
struct RestoreConditionFunctor
{
    BSScrapArray<float>& rValues;
    uint32_t& ri;
    Actor& rActor;

    void operator()(const ActorValueInfo& arInfo) const
    {
        if (!(rValues[ri] > 0.0f))
            reinterpret_cast<ActorValueOwnerReference&>(rActor).ModActorValue(ACTOR_VALUE_MODIFIER(2), arInfo, rValues[ri] - 1.0f);
        ++ri;
    }
};

namespace
{
// src: PC_PDB_2019 0x1409d48b0
void RedoUndoLimbCrippledEffects(Actor& arActor, bool abRedo)
{
    BSScrapArray<float> fPreModifiedConditionValues;
    fPreModifiedConditionValues.SetSize(ActorValue::GetAVTypeCount(ActorValue::AVTYPE_CONDITION));
    uint32_t i = 0;
    for (ActorValueInfo* pInfo : BSTSingletonImplicit<ActorValue>::QInstance().ConditionActorValuesA)
    {
        if (pInfo)
        {
            float fValue = arActor.GetActorValue(*pInfo);
            fPreModifiedConditionValues[i] = fValue;
            if (!(fPreModifiedConditionValues[i] > 0.0f))
                reinterpret_cast<ActorValueOwnerReference&>(arActor).ModActorValue(ACTOR_VALUE_MODIFIER(2), *pInfo, 1.0f - fPreModifiedConditionValues[i]);
            ++i;
        }
    }
    if (abRedo)
    {
        const ActorValueInfo& rIgnoreCrippledLimbs = *BSTSingletonImplicit<ActorValue>::QInstance().pIGNORE_CRIPPLED_LIMBS;
        arActor.SetActorValue(rIgnoreCrippledLimbs, 0.0f);
    }
    else
    {
        const ActorValueInfo& rIgnoreCrippledLimbs = *BSTSingletonImplicit<ActorValue>::QInstance().pIGNORE_CRIPPLED_LIMBS;
        arActor.SetActorValue(rIgnoreCrippledLimbs, 1.0f);
    }
    i = 0;
    RestoreConditionFunctor kRestore = { fPreModifiedConditionValues, i, arActor };
    ActorValue::ForEachActorValue(kRestore, ActorValue::AVTYPE_CONDITION);
}
}

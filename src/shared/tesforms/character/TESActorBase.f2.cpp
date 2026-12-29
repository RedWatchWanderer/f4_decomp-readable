// Functions of shared/tesforms/character/TESActorBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x1405a26e0
namespace ns_TESActorBase_SetBaseActorValue {
class ActorValueInfo;

// The actor value singleton: one ActorValueInfo pointer per hard-coded actor value.
class ActorValue
{
public:
    ActorValueInfo* pVTable;
    ActorValueInfo* pUnused08;
    ActorValueInfo* pAggression;            // 0x10
    ActorValueInfo* pPrecedingAssistance[5];
    ActorValueInfo* pAssistance;            // 0x40
    ActorValueInfo* pPrecedingConfidence[10];
    ActorValueInfo* pConfidence;            // 0x98
    ActorValueInfo* pPrecedingMorality[23];
    ActorValueInfo* pMorality;              // 0x158
    ActorValueInfo* pPrecedingEnergy[54];
    ActorValueInfo* pEnergy;                // 0x310
};

// BSTSingletonImplicit<ActorValue>::QInstance
ActorValue& BSTSingletonImplicit_ActorValue_QInstance();

class TESPackage;
class TESAIForm
{
public:
    virtual ~TESAIForm();
    uint64_t uiAIData;
    uint32_t uiNoiseInfo;
    uint32_t uiUnused14;
    TESPackage* pAIPackList;
    void* pAIPackListNext;

    void SetAggression(uint8_t aucAggression, bool abSet);   // SetAggression
    void SetAssistance(uint8_t aucAssistance);               // SetAssistance
    void SetConfidence(uint8_t aucConfidence, bool abSet);   // SetConfidence
    void SetEnergy(uint8_t aucEnergy, bool abSet);       // SetEnergy
    void SetMorality(uint8_t aucMorality, bool abSet);     // SetMorality
};

class TESFullName
{
public:
    virtual ~TESFullName();
    const char* pFullName;
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo);
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo);
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo);
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
};

class DestructibleObjectData;
class BGSDestructibleObjectForm
{
public:
    virtual ~BGSDestructibleObjectForm();
    DestructibleObjectData* pData;
};

class TESObjectARMO;
class BGSSkinForm
{
public:
    virtual ~BGSSkinForm();
    TESObjectARMO* pFormSkin;
};

class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();
    void* pKeywords;
    uint32_t uiNumKeywords;
    uint32_t uiUnused14;
    void* pUnused18;
};

class BGSAttackDataMap;
class BGSAttackDataForm
{
public:
    virtual ~BGSAttackDataForm();
    BGSAttackDataMap* pAttackDataMap;
};

class PerkRankData;
class BGSPerkRankArray
{
public:
    virtual ~BGSPerkRankArray();
    PerkRankData* pPerkRanks;
    uint32_t uiPerkRankCount;
};

class BGSPropertySheet
{
public:
    virtual ~BGSPropertySheet();
    void* pProperties;

    void SetPropertyValue(const ActorValueInfo& arInfo, float afValue);   // SetPropertyValue
};

class TESActorBase :
    public TESAIForm,
    public TESFullName,
    public ActorValueOwner,
    public BGSDestructibleObjectForm,
    public BGSSkinForm,
    public BGSKeywordForm,
    public BGSAttackDataForm,
    public BGSPerkRankArray,
    public BGSPropertySheet
{
public:
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
};

// src: PC_PDB_2019 0x1405a26e0
void TESActorBase::SetBaseActorValue(const ActorValueInfo& arInfo, float afValue)
{
    if (&arInfo == BSTSingletonImplicit_ActorValue_QInstance().pAggression)
    {
        SetAggression(static_cast<uint8_t>(afValue), true);
    }
    else if (&arInfo == BSTSingletonImplicit_ActorValue_QInstance().pAssistance)
    {
        SetAssistance(static_cast<uint8_t>(afValue));
    }
    else if (&arInfo == BSTSingletonImplicit_ActorValue_QInstance().pConfidence)
    {
        SetConfidence(static_cast<uint8_t>(afValue), true);
    }
    else if (&arInfo == BSTSingletonImplicit_ActorValue_QInstance().pEnergy)
    {
        SetEnergy(static_cast<uint8_t>(afValue), true);
    }
    else if (&arInfo == BSTSingletonImplicit_ActorValue_QInstance().pMorality)
    {
        SetMorality(static_cast<uint8_t>(afValue), true);
    }
    else
    {
        BGSPropertySheet::SetPropertyValue(arInfo, floorf(afValue));
    }
}
}   // namespace ns_TESActorBase_SetBaseActorValue

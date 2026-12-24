// Functions of game/ai/combat/CombatMagicCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <type_traits>
#include "Setting.h"
#include <string.h>
#include "TESForm.h"
#include "NiPointer.h"
#include <stdint.h>
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include <stddef.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>

// @f4 0x141053a70
namespace ns_lambda_3917b636_operator_call_CombatMagicCaster {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_CombatMagicCaster(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_CombatMagicCaster

// @f4 0x141053ac0
namespace ns_lambda_4b841932_operator_call_CombatMagicCaster {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_4;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_operator_call_CombatMagicCaster(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_4;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_CombatMagicCaster

// @f4 0x141053b10
namespace ns_CombatMagicItemData_ctor {
class MagicItem {
public:
    const void* const* methods;
    int GetCastingType() const {
        typedef int (*Query)(const MagicItem*);
        return reinterpret_cast<Query>(const_cast<void*>(methods[105]))(this);
    }
    int GetDelivery() const {
        typedef int (*Query)(const MagicItem*);
        return reinterpret_cast<Query>(const_cast<void*>(methods[107]))(this);
    }
};
class Actor;
class EffectItem;
class CombatController;
class CombatMagicEffectData;
template<class T> class NiPointer {T* ptr;public:NiPointer():ptr(0) {}};
class MagicItemTraversalFunctor {
public:
    SETTING_VALUE result;
    MagicItemTraversalFunctor(){memset(&result,0,sizeof(result));}
    virtual bool Visit(EffectItem*)=0;
};
class CombatMagicItemData:public MagicItemTraversalFunctor {
public:
    const MagicItem* pMagic;
    CombatController* pCombatController;
    NiPointer<Actor> spAttacker,spTarget;
    EffectItem* pBestEffect;
    float fBestEffectScore;
    CombatMagicEffectData* pBestEffectData;
    float fTotalScore;
    bool bSelf,bConcentration;
    CombatMagicItemData(const MagicItem* magic,CombatController* controller);
    virtual bool Visit(EffectItem*);
};
// src: PC_PDB_2019 0x141053b10
CombatMagicItemData::CombatMagicItemData(const MagicItem* magic,CombatController* controller)
    :pMagic(magic),pCombatController(controller),pBestEffect(0),fBestEffectScore(-1.0f),pBestEffectData(0),fTotalScore(0) {
    bConcentration=pMagic->GetCastingType()==2;
    bSelf=pMagic->GetDelivery()==0;
}
}   // namespace ns_CombatMagicItemData_ctor

// @f4 0x141053d70
namespace ns_CombatMagicItemData_operator_call {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}
namespace EffectArchetypes {
enum ArchetypeID {};
bool IsFlagSet(ArchetypeID aeID, unsigned int aiFlag);
} // namespace EffectArchetypes
namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, uint64_t auiData, unsigned int aInitialValue);
}
class ActorValueInfo : public TESForm {};

class EffectSetting : public TESForm {
public:
  struct EffectSettingData {
    char pad00[0x5c];
    float fSecondaryAVWeight;
    EffectArchetypes::ArchetypeID eArchetype;
    ActorValueInfo *pPrimaryAV;
    class BGSProjectile *pProjectileBase;
    class BGSExplosion *pExplosion;
    unsigned int eCastingType;
    unsigned int eDelivery;
    ActorValueInfo *pSecondaryAV;
  };
  char components[0x40];
  void *pFilterValidationFunction;
  void *pFilterValidationItem;
  EffectSettingData data;
  ActorValueInfo *GetPrimaryActorValue() const { return data.pPrimaryAV; }
};

struct EffectItemData {
  float fMagnitude;
  int iArea;
  int iDuration;
};

class EffectItem {
public:
  EffectItemData data;
  EffectSetting *pEffectSetting;
  bool IsHostile();
};

struct CombatMagicEffectData;
struct CombatMagicEffectKey {
  bool bHostile;
  bool bSelf;
  EffectArchetypes::ArchetypeID eArchetype;
  unsigned int uiActorValueID;
  CombatMagicEffectKey(bool abHostile, bool abSelf, EffectArchetypes::ArchetypeID aeArchetype,
                       unsigned int auiActorValueID)
      : bHostile(abHostile), bSelf(abSelf), eArchetype(aeArchetype), uiActorValueID(auiActorValueID) {}

  uint64_t GetKey() const {
    return (uint64_t(uiActorValueID) << 32) | (uint64_t(eArchetype & 0xffff) << 16) |
           (uint64_t(bHostile) << 1) | uint64_t(bSelf);
  }
};

struct EffectDataEntry {
  uint64_t key;
  CombatMagicEffectData *pData;
  EffectDataEntry *pNext;
};

class CombatMagicEffectDataManager {
public:
  char pad00[0x14];
  unsigned int uiCapacity;
  unsigned int uiFree, uiGood;
  EffectDataEntry *pSentinel;
  uint64_t allocator;
  EffectDataEntry *pEntries;
  bool GetAt(const uint64_t &aKey, CombatMagicEffectData *&apData) {
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, aKey, 0);
    EffectDataEntry *pFound = 0;
    if (pEntries) {
      EffectDataEntry *pEntry = pEntries + ((uiCapacity - 1) & uiHash);
      if (pEntry && pEntry->pNext) {
        do {
          if (pEntry->key == aKey) {
            pFound = pEntry;
            break;
          }
          pEntry = pEntry->pNext;
        } while (pEntry && pEntry != pSentinel);
      }
    }
    bool bFound = pFound != 0;
    if (bFound)
      apData = pFound->pData;
    return bFound;
  }
};
extern CombatMagicEffectDataManager *BSTSingletonSDMBase_pinstanceS_302;

class MagicItemTraversalFunctor {
public:
  virtual BSContainer::ForEachResult operator()(EffectItem *apEffect) = 0;
  char pad08[8];
};

class MagicItem;
class CombatController;
class Actor;
template <class T> class NiPointer {
public:
  T *m_pObject;
};

class CombatMagicItemData : public MagicItemTraversalFunctor {
public:
  const MagicItem *pMagic;
  CombatController *pCombatController;
  NiPointer<Actor> spAttacker;
  NiPointer<Actor> spTarget;
  EffectItem *pBestEffect;
  float fBestEffectScore;
  CombatMagicEffectData *pBestEffectData;
  float fTotalScore;
  bool bSelf;
  bool bConcentration;
  virtual BSContainer::ForEachResult operator()(EffectItem *apEffect);

protected:
  void AddEffect(EffectItem *apEffect, CombatMagicEffectData *apEffectData, float afWeight);
};

// src: PC_PDB_2019 0x141053d70
BSContainer::ForEachResult CombatMagicItemData::operator()(EffectItem *apEffect) {
  EffectSetting *pEffectSetting = apEffect->pEffectSetting;
  bool bValueModifier = EffectArchetypes::IsFlagSet(pEffectSetting->data.eArchetype, 2);
  ActorValueInfo *pPrimaryAV = bValueModifier ? pEffectSetting->GetPrimaryActorValue() : 0;
  CombatMagicEffectData *pEffectData;
  if (BSTSingletonSDMBase_pinstanceS_302->GetAt(CombatMagicEffectKey(apEffect->IsHostile(), bSelf, pEffectSetting->data.eArchetype,
                                                pPrimaryAV ? pPrimaryAV->iFormID : 0)
                               .GetKey(),
                           pEffectData))
    AddEffect(apEffect, pEffectData, 1.0f);
  if (bValueModifier && pEffectSetting->data.pSecondaryAV) {
    if (BSTSingletonSDMBase_pinstanceS_302->GetAt(CombatMagicEffectKey(apEffect->IsHostile(), bSelf,
                                                  pEffectSetting->data.eArchetype,
                                                  pEffectSetting->data.pSecondaryAV->iFormID)
                                 .GetKey(),
                             pEffectData))
      AddEffect(apEffect, pEffectData,
                pEffectSetting->data.pSecondaryAV ? pEffectSetting->data.fSecondaryAVWeight : 0.0f);
  }
  return BSContainer::kContinue;
}
}   // namespace ns_CombatMagicItemData_operator_call

// @f4 0x141053f70
namespace ns_CombatMagicItemData_CreateMagicItem {
class CombatInventoryItemMagic;
class CombatMagicItemData;
class EffectItem;
class TESForm;
namespace CombatInventoryItem {
enum TYPE {};
}
class CombatMagicItemData {
public:
    CombatInventoryItemMagic * CreateMagicItem(CombatInventoryItem::TYPE aeType, TESForm * apItem, float afScore) const;
};
class EffectItem {
public:
    float GetMagnitude() const;
    int GetDuration() const;
};

// src: PC_PDB_2019 0x141053f70
CombatInventoryItemMagic * CombatMagicItemData::CreateMagicItem(CombatInventoryItem::TYPE aeType, TESForm * apItem, float afScore) const
{
    uint8_t *self = (uint8_t *)this;
    uint32_t a1 = (uint32_t)aeType;
    uint8_t * a2 = (uint8_t *)apItem;
    int v1;
    uint8_t *v2;
    float v3;
    float v4;
    float v5;

    v2 = (uint8_t *)(*(uint64_t (**)(uint32_t, uint8_t *, float))(*(int64_t *)(self + 0x40) + 0x18))(a1,a2,afScore);
    if (self[0x4d] != (uint8_t)0x0) {
        v4 = 0.0f;
    }
    else {
        v1 = ((EffectItem *)(*(uint8_t **)(self + 0x30)))->GetDuration();
        v4 = (float)v1;
    }
    *(uint64_t *)(v2 + 0x38) = *(uint64_t *)(self + 0x30);
    v5 = 1.0f;
    if (v4 > 1.0f) {
        v5 = v4;
    }
    v3 = ((EffectItem *)(*(uint8_t **)(self + 0x30)))->GetMagnitude();
    *(float *)(v2 + 0x44) = v3 * v5;
    *(float *)(v2 + 0x40) = v4;
    return (CombatInventoryItemMagic *)(v2);
}
}   // namespace ns_CombatMagicItemData_CreateMagicItem

// @f4 0x141054010
namespace ns_CombatMagicItemData_CalculateCost {
struct Weapon;
struct ContextGate;

struct HandleReference {
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long referenceState;
};

struct ObjectReference {
    void* dispatch;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    void* baseObject;
    HandleReference handleReference;
};

struct TargetSource {
    uint8_t sourceState[0x68];
    uint32_t targetHandle;
    uint8_t targetingState[0x10c];
    ObjectReference* target;
};

struct DamageScale {
    void* dispatch;
    float multiplier;
};

struct DamageSettings {
    void* dispatch;
    void* owner;
    DamageScale* scale;
};

struct AttackInfo {
    void* attacker;
    void* combatState;
    Weapon* weapon;
    TargetSource* targetSource;
    void* animation;
    void* attackData;
    ContextGate* activeAttack;
    void* effect;
    DamageSettings* settings;

    float CombatMagicItemData_CalculateCost();
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const uint32_t* handle, ObjectReference** target);
extern void* MagicUtilities_GetAssociatedResource(Weapon* weapon, int32_t slot);
extern float MagicItem_GetCost(Weapon* weapon, ObjectReference* target);
extern bool MagicUtilities_UsesResourceWhileCasting(Weapon* weapon, int32_t slot);

struct AttackTarget {
    ObjectReference* retained;
    ObjectReference* selected;
    ObjectReference* direct;
    uint32_t handle;

    void Resolve(const TargetSource& source) {
        uint32_t sourceHandle = source.targetHandle;
        ObjectReference* directTarget = source.target;
        const uint32_t& lookupHandle = directTarget ? BSUntypedPointerHandle_21_5_hNull : sourceHandle;
        direct = directTarget;
        handle = lookupHandle;
        retained = 0;
        if (handle) {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&handle, &retained);
            selected = retained;
        } else {
            selected = direct;
        }
    }

    static void Release(ObjectReference* object) {
        if (object) {
            HandleReference* reference = &object->handleReference;
            const long remaining = _InterlockedExchangeAdd(&reference->referenceState, -1) - 1;
            if ((remaining & 0x3ff) == 0)
                reference->DeleteThis();
        }
    }
};

float AttackInfo::CombatMagicItemData_CalculateCost() {
    void* projectile = MagicUtilities_GetAssociatedResource(weapon, 0);
    if (!activeAttack || !projectile)
        return 0.0f;

    AttackTarget target;
    target.Resolve(*targetSource);
    ObjectReference* retained = target.retained;
    float damage = MagicItem_GetCost(weapon, target.selected);
    if (MagicUtilities_UsesResourceWhileCasting(weapon, 0))
        damage *= settings->scale->multiplier;
    target.Release(retained);
    return damage;
}
}   // namespace ns_CombatMagicItemData_CalculateCost

// @f4 0x141054140
namespace ns_CombatMagicItemData_AddEffect {
struct EffectItemData
{
    unsigned char pad00[0x10];
};

struct TESCondition
{
    unsigned char pad00[8];
};

struct MagicItem
{
    unsigned char pad00[0x70];
    unsigned int flags;
    unsigned char pad74[0x2c];
    float fA0;
    unsigned char padA4[0x24];
    float fC8;
};

struct EffectItem
{
    EffectItemData data;
    MagicItem* pEffectSetting;
    float fRawCost;
    unsigned int pad1C;
    TESCondition Conditions;
};

class CombatMagicItemData;

struct CombatMagicEffectData
{
    unsigned int eArchetype;
    unsigned int ActorValueID;
    bool bSelf;
    bool bHostile;
    unsigned char pad0A[2];
    float fScoreMult;
    void* pMinimumCastTime;
    void* CreateItem;
    float (*GetEffectMagnitude)();
    float (*GetEffectScore)(CombatMagicItemData*, EffectItem*, CombatMagicEffectData*, float);
};

class CombatMagicItemData
{
 public:
    unsigned char pad00[0x10];
    const MagicItem* pMagic;
    void* pCombatController;
    void* spAttacker;
    void* spTarget;
    EffectItem* pBestEffect;
    float fBestEffectScore;
    CombatMagicEffectData* pBestEffectData;
    float fTotalScore;
    bool bSelf;
    bool bConcentration;

    void AddEffect(EffectItem* apEffect, CombatMagicEffectData* apEffectData, float afWeight);
};

extern "C" float fCombatMagicConcentrationScoreDuration_uValue_str;
extern "C" const float real_3f800000;
extern "C" const float real_3f000000;
extern "C" int EffectItem_GetDuration(EffectItem* apEffect);

// src: PC_PDB_2019 0x141054140
void CombatMagicItemData::AddEffect(EffectItem* apEffect, CombatMagicEffectData* apEffectData, float afWeight)
{
    float score = apEffectData->GetEffectMagnitude() * afWeight;

    float weight;
    if (bConcentration)
    {
        weight = fCombatMagicConcentrationScoreDuration_uValue_str;
    }
    else
    {
        weight = (float)EffectItem_GetDuration(apEffect);
        weight = (weight > real_3f800000) ? weight : real_3f800000;
    }

    MagicItem* setting = apEffect->pEffectSetting;
    if ((setting->flags & 0x600) == 0)
    {
        float fC8 = setting->fC8;
        if (fC8 > 0.0f)
        {
            MagicItem* settingAgain = apEffect->pEffectSetting;
            float fA0 = 0.0f;
            if ((settingAgain->flags & 0x600) == 0)
                fA0 = settingAgain->fA0;
            weight += fA0 * fC8 * real_3f000000;
        }
    }
    weight *= score;

    float effectScore = apEffectData->GetEffectScore(this, apEffect, apEffectData, weight);
    effectScore *= apEffectData->fScoreMult;

    bool better = effectScore > fBestEffectScore;
    fTotalScore += effectScore;
    if (better && apEffectData->CreateItem != nullptr)
    {
        fBestEffectScore = effectScore;
        pBestEffect = apEffect;
        pBestEffectData = apEffectData;
    }
}
}   // namespace ns_CombatMagicItemData_AddEffect

// @f4 0x141054240
namespace ns_CombatMagicEffectDataManager_ctor {
// src: PC_PDB_2019 0x141054240 (function name)
// src: PDB 1.10.155 (class, struct, enumeration, enumerator, member, method and parameter names, and the layouts of the
// stand-in types; untouched ranges are gaps named by their offset)

class CombatMagicEffectDataManager;
struct CombatMagicEffectData;

// The static-buffer singleton instance pointer (pinstanceS, src: PDB 1.10.155; no shared-map name).
extern CombatMagicEffectDataManager* BSTSingletonSDMBase_pinstanceS_302;

// src: PDB 1.10.155 (struct template BSTSingletonSDMOpStaticBuffer)
template <class TManager>
struct BSTSingletonSDMOpStaticBuffer
{
};

// src: PDB 1.10.155 (struct template BSTSDMTraits)
template <class TManager, class TSingletonOp>
struct BSTSDMTraits
{
};

// src: PDB 1.10.155 (struct template BSTSingletonSDMBase)
template <class TTraits>
struct BSTSingletonSDMBase;

// src: PDB 1.10.155 (struct template BSTSingletonSDMBase specialization over BSTSDMTraits)
template <class TManager, class TSingletonOp>
struct BSTSingletonSDMBase<BSTSDMTraits<TManager, TSingletonOp> > : public BSTSDMTraits<TManager, TSingletonOp>, public TSingletonOp
{
};

// src: PDB 1.10.155 (class template BSTSingletonSDM; private copy of flag-only BSTSingletonSDM.h so the base constructor
// records the instance pointer where the game emits the store)
template <class TManager, template <class> class TSingletonOp>
class BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<TManager, TSingletonOp<TManager> > >
{
public:
    BSTSingletonSDM()
    {
        BSTSingletonSDMBase_pinstanceS_302 = static_cast<TManager*>(this);
    }
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiInitialValue);
}

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    // src: PDB 1.10.155 (CRC size-dispatch helper)
    template <class TCrcData>
    unsigned int CRC(const TCrcData& arData, unsigned int auiInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&arData), auiInitialValue);
        return uiCRC;
    }

    // src: PDB 1.10.155 (CRC helper)
    template <class TCrcData>
    unsigned int CRC(const TCrcData& arData, unsigned int auiInitialValue)
    {
        return CRC(arData, auiInitialValue, BSIntToType<sizeof(TCrcData)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: Key and Value)
template <class TScatterKey, class TScatterValue>
struct BSTScatterTableDefaultKVStorage
{
    TScatterKey Key;
    TScatterValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TScatterKey>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TScatterKey& arKey) const
    {
        return BSCRC32::CRC(arKey, 0);
    }
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: protected storage base and pNext)
template <class TScatterKey, class TScatterValue, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TScatterKey, TScatterValue>
{
    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// The terminator entry every scatter table points at before it has a table (src: PDB 1.10.155; no shared-map name).
extern BSTScatterTableEntry<unsigned __int64, CombatMagicEffectData*, BSTScatterTableDefaultKVStorage> BSTScatterTableKernel_deadbeef_260;

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TScatterKey, class TScatterValue, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int uiMinSize>
struct BSTScatterTableTraits
{
    typedef TScatterKey KeyType;
    typedef TScatterValue ValueType;
    typedef BSTScatterTableEntry<TScatterKey, TScatterValue, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: bases, members, NoOpPreviousValueFunctor, SetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct NoOpPreviousValueFunctor
    {
    };

    // src: PC_PDB_2019 0x14105d010 (the instance for CombatMagicEffectData*)
    template <class TPreviousFunctor>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& arKey, const ValueType& arValue, TPreviousFunctor& arPreviousFunctor);

    BSTScatterTableKernel()
        : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(&BSTScatterTableKernel_deadbeef_260)
    {
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: bases, pTable, SetAtImpl, Rehash)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public BSTScatterTableHeapAllocator<typename TTraits::EntryType>
{
public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    BSTScatterTableBase()
        : pTable(0)
    {
    }

protected:
    template <class TPreviousFunctor>
    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue, TPreviousFunctor& arPreviousValue)
    {
        unsigned int uiHash = this->Hash(aKey);
        bool bSuccess = KernelType::SetAt(pTable, uiHash, aKey, aValue, arPreviousValue);
        while (!bSuccess)
        {
            Rehash();
            bSuccess = KernelType::SetAt(pTable, uiHash, aKey, aValue, arPreviousValue);
        }
        return bSuccess;
    }

    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue)
    {
        typename KernelType::NoOpPreviousValueFunctor previousFunctor;
        return SetAtImpl(aKey, aValue, previousFunctor);
    }

public:
    EntryType* pTable;

private:
    // src: PC_PDB_2019 0x141083740 (the instance for CombatMagicEffectData*)
    void Rehash();
};

// src: PDB 1.10.155 (class template BSTScatterTable)
template <class TScatterKey, class TScatterValue, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TScatterKey, TScatterValue, TStorage, THashPolicy<TScatterKey>, TAllocator<BSTScatterTableEntry<TScatterKey, TScatterValue, TStorage> >, uiMinSize> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable)
template <class TScatterKey, class TScatterValue>
struct BSTDefaultScatterTable : public BSTScatterTable<TScatterKey, TScatterValue, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TScatterKey, class TScatterValue, class TTable>
struct BSTHashMapTraits
{
    typedef TScatterKey KeyType;
    typedef TScatterValue ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool SetAt(const typename TTraits::KeyType& arKey, const typename TTraits::ValueType& arValue)
    {
        return TTraits::TableType::SetAtImpl(arKey, arValue);
    }
};

// src: PDB 1.10.155 (class template BSTHashMap)
template <class TScatterKey, class TScatterValue, template <class, class> class TTable = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TScatterKey, TScatterValue, TTable<TScatterKey, TScatterValue> > >
{
};

// src: PDB 1.10.155 (class CombatInventoryItem and nested enum TYPE)
class CombatInventoryItem
{
public:
    enum TYPE
    {
    };
};

struct CombatInventoryItemMagic;
class TESForm;
class EffectItem;
class MagicItem;
class CombatController;
class Actor;
template <class TSettingData> struct SettingT;
class GameSettingCollection;

// src: PDB 1.10.155 (class MagicItemTraversalFunctor; size 0x10)
class MagicItemTraversalFunctor
{
public:
    uint8_t unknown000[0x10];
};

// src: PDB 1.10.155 (namespace EffectArchetypes, enum ArchetypeID and the enumerators used here)
namespace EffectArchetypes
{
    enum ArchetypeID : int
    {
        VALUE_MODIFIER = 0,
        ABSORB = 4,
        DUAL_VALUE_MODIFIER = 5,
        ACCUMULATING_MAGNITUDE = 32,
        PEAK_VALUE_MODIFIER = 34
    };
}

// src: PDB 1.10.155 (struct CombatMagicEffectData, all members; size 0x30)
struct CombatMagicEffectData
{
    EffectArchetypes::ArchetypeID eArchetype;     // 0x00
    unsigned int ActorValueID;                    // 0x04
    bool bSelf;                                   // 0x08
    bool bHostile;                                // 0x09
    float fScoreMult;                             // 0x0c
    SettingT<GameSettingCollection>* pMinimumCastTime;  // 0x10
    CombatInventoryItemMagic* (*CreateItem)(CombatInventoryItem::TYPE, TESForm*, float);  // 0x18
    float (*GetEffectMagnitude)(const class CombatMagicItemData*, EffectItem*, CombatMagicEffectData*);  // 0x20
    float (*GetEffectScore)(const class CombatMagicItemData*, EffectItem*, CombatMagicEffectData*, float);  // 0x28
};

// src: PDB 1.10.155 (class template NiPointer: m_pObject)
// src: PDB 1.10.155 (class CombatMagicItemData, base, all members, CalculateEffectKey; size 0x50)
class CombatMagicItemData : public MagicItemTraversalFunctor
{
public:
    static unsigned __int64 CalculateEffectKey(EffectArchetypes::ArchetypeID aeArchetype, unsigned int aActorValueID, bool abHostile, bool abSelf)
    {
        return (static_cast<unsigned __int64>(aActorValueID) << 32) |
               (static_cast<unsigned __int64>(aeArchetype & 0xffff) << 16) |  // the key's archetype field is sixteen bits wide
               (static_cast<unsigned __int64>(abHostile) << 1) |
               static_cast<unsigned __int64>(abSelf);
    }

    const MagicItem* pMagic;                        // 0x10
    CombatController* pCombatController;            // 0x18
    NiPointer<Actor> spAttacker;                    // 0x20
    NiPointer<Actor> spTarget;                      // 0x28
    EffectItem* pBestEffect;                        // 0x30
    float fBestEffectScore;                         // 0x38
    CombatMagicEffectData* pBestEffectData;         // 0x40
    float fTotalScore;                              // 0x48
    bool bSelf;                                     // 0x4c
    bool bConcentration;                            // 0x4d
};

// CombatMagicEffectDataArray (src: PDB 1.10.155; no shared-map name): the registered effect data table.
extern CombatMagicEffectData CombatMagicEffectDataArray_CombatMagicCaster[];
// File-static entry count of CombatMagicEffectDataArray (27 entries; no shared-map name): internal linkage lets the
// compiler prove the map-constructor stores cannot alias the count and schedule the loop-entry compare ahead of them.
static unsigned int uiCombatMagicEffectDataCount = 27;

// src: PDB 1.10.155 (class CombatMagicEffectDataManager, base, EffectDataMap, AddEffectData; size 0x38)
class CombatMagicEffectDataManager : public BSTSingletonSDM<CombatMagicEffectDataManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    CombatMagicEffectDataManager();
    // src: PC_PDB_2019 0x141076160 (defined in the class, as the original header defines it: the compiler inlines it at
    // the first call in the constructor and keeps the other four calls out of line)
    void AddEffectData(unsigned __int64 auiKey, CombatMagicEffectData* apEffectData)
    {
        EffectDataMap.SetAt(auiKey, apEffectData);
    }

    BSTHashMap<unsigned __int64, CombatMagicEffectData*> EffectDataMap;  // 0x08
};

// src: PC_PDB_2019 0x141054240
CombatMagicEffectDataManager::CombatMagicEffectDataManager()
{
    for (unsigned int uiIndex = 0; uiIndex < uiCombatMagicEffectDataCount; ++uiIndex)  // index of the registered entry being recorded
    {
        CombatMagicEffectData* pEffectData = &CombatMagicEffectDataArray_CombatMagicCaster[uiIndex];  // the entry being recorded, used at every registration below
        AddEffectData(CombatMagicItemData::CalculateEffectKey(pEffectData->eArchetype, pEffectData->ActorValueID, pEffectData->bHostile, pEffectData->bSelf), pEffectData);
        if (pEffectData->eArchetype == EffectArchetypes::VALUE_MODIFIER)
        {
            AddEffectData(CombatMagicItemData::CalculateEffectKey(EffectArchetypes::DUAL_VALUE_MODIFIER, pEffectData->ActorValueID, pEffectData->bHostile, pEffectData->bSelf), pEffectData);
            AddEffectData(CombatMagicItemData::CalculateEffectKey(EffectArchetypes::ACCUMULATING_MAGNITUDE, pEffectData->ActorValueID, pEffectData->bHostile, pEffectData->bSelf), pEffectData);
            AddEffectData(CombatMagicItemData::CalculateEffectKey(EffectArchetypes::ABSORB, pEffectData->ActorValueID, pEffectData->bHostile, pEffectData->bSelf), pEffectData);
            AddEffectData(CombatMagicItemData::CalculateEffectKey(EffectArchetypes::PEAK_VALUE_MODIFIER, pEffectData->ActorValueID, pEffectData->bHostile, pEffectData->bSelf), pEffectData);
        }
    }
}
}   // namespace ns_CombatMagicEffectDataManager_ctor

// @f4 0x141054430
namespace ns_CombatMagicItemSkillChecker_ctor {
struct Actor;
struct MagicItem;

class SkillChecker {
public:
    SkillChecker(Actor* a) { memset(&unk08, 0, 8); actor = a; }
    virtual ~SkillChecker();

    void*  unk08; // 0x08
    Actor* actor; // 0x10
};

class CombatMagicItemSkillChecker : public SkillChecker {
public:
    CombatMagicItemSkillChecker(Actor* a, MagicItem* i);
    virtual ~CombatMagicItemSkillChecker();

    MagicItem* item;    // 0x18
    bool       enabled; // 0x20
};

CombatMagicItemSkillChecker::CombatMagicItemSkillChecker(Actor* a, MagicItem* i)
    : SkillChecker(a), item(i), enabled(true)
{
}
}   // namespace ns_CombatMagicItemSkillChecker_ctor

// @f4 0x141054460
namespace ns_CombatMagicItemSkillChecker_operator_call {
// src: PC_PDB_2019 0x141054460

struct BSContainer {
    enum ForEachResult { kContinue = 0, kStop = 1 };
};

struct EffectSetting {
    char pad0[0x80];
    void* pField80;
    char pad1[0xb8 - 0x88];
    int skillLevel;  // 0xb8
};

struct EffectItem {
    char pad0[16];
    EffectSetting* pEffectSetting;  // 0x10
};

struct SkillValueSource {
    virtual void Slot0() {}
    virtual float GetValue(void* p) { return 0.0f; }
};

struct Actor {
    char pad0[0x58];
    SkillValueSource source;  // 0x58
};

struct MagicItemTraversalFunctor {
    virtual void Slot0();
    char pad0[8];
};

struct CombatMagicItemSkillChecker : MagicItemTraversalFunctor {
    Actor* pCaster;       // 0x10
    const void* pMagic;   // 0x18
    bool bValid;          // 0x20

    virtual BSContainer::ForEachResult operator()(EffectItem* apEffect);
};

BSContainer::ForEachResult CombatMagicItemSkillChecker::operator()(EffectItem* apEffect) {
    EffectSetting* setting = apEffect->pEffectSetting;
    void* f80 = setting->pField80;
    if (f80 != 0) {
        int level = setting->skillLevel;
        float value = pCaster->source.GetValue(f80);
        bValid = value >= (float)level;
    }
    return static_cast<BSContainer::ForEachResult>(bValid != false);
}
}   // namespace ns_CombatMagicItemSkillChecker_operator_call

// @f4 0x1410544c0
namespace ns_CombatMagicItemSkillChecker_CheckValid {
struct Object;

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	unsigned char u20;
};

void MagicItem_Traverse(unsigned __int64, Object*);

unsigned int CombatMagicItemSkillChecker_CheckValid(Object* apThis)
{
	MagicItem_Traverse(apThis->u18, apThis);
	return apThis->u20;
}
}   // namespace ns_CombatMagicItemSkillChecker_CheckValid

// @f4 0x1410544f0
namespace ns_CombatMagicCaster_ctor {
extern long NiRefObject_ms_uiObjects;
extern const void* const NiRefObject_vftable[];
extern const void* const CombatMagicCaster_vftable[];

struct RefObject
{
    const void* const* dispatch;
    long referenceCount;

    RefObject() : dispatch(NiRefObject_vftable), referenceCount(0)
    {
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
};

struct MagicItem : RefObject
{
    const void* GetEffect()
    {
        typedef const void* (*GetEffectFunction)(MagicItem*);
        return reinterpret_cast<GetEffectFunction>(dispatch[22])(this);
    }
};

struct MagicItemPointer
{
    MagicItem* item;

    explicit MagicItemPointer(MagicItem* value) : item(value)
    {
        if (value)
            _InterlockedIncrement(&value->referenceCount);
    }
};

struct CombatMagicCaster : RefObject
{
    MagicItemPointer magicItem;
    const void* effect;

    CombatMagicCaster* CombatMagicCaster_ctor(MagicItem* item);
};

CombatMagicCaster* CombatMagicCaster::CombatMagicCaster_ctor(MagicItem* item)
{
    this->RefObject::RefObject();
    dispatch = CombatMagicCaster_vftable;
    magicItem.MagicItemPointer::MagicItemPointer(item);
    effect = magicItem.item->GetEffect();
    return this;
}
}   // namespace ns_CombatMagicCaster_ctor

// @f4 0x141054550
namespace ns_CombatMagicCaster_dtor {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatMagicCasterRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatMagicCasterRefObject* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const CombatMagicCaster_vftable[];
// base-class destructor
void CombatObjectBase_dtor(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster(CombatMagicCaster* caster)
{
    caster->vtable = CombatMagicCaster_vftable;
    CombatMagicCasterRefObject* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    CombatObjectBase_dtor(caster);
}
}   // namespace ns_CombatMagicCaster_dtor

// @f4 0x141054590
namespace ns_CombatMagicCaster_CheckStartCast {
void CombatMagicCaster_CheckCost_CombatController();

void CombatMagicCaster_CheckStartCast(void)
{
    CombatMagicCaster_CheckCost_CombatController();
    return;
}
}   // namespace ns_CombatMagicCaster_CheckStartCast

// @f4 0x1410545a0
namespace ns_CombatMagicCaster_CheckStopCast {
class CombatMagicCaster;

bool CombatMagicCaster_CheckStopCast(const CombatMagicCaster*)
{
    return false;
}
}   // namespace ns_CombatMagicCaster_CheckStopCast

// @f4 0x1410545b0
namespace ns_CombatMagicCaster_CalcCastMagicChance {
extern "C" float real_3f800000;

// src: reasoned — getter for a global float
float CombatMagicCaster_CalcCastMagicChance()
{
    return real_3f800000;
}
}   // namespace ns_CombatMagicCaster_CalcCastMagicChance

// @f4 0x1410545c0
namespace ns_CombatMagicCaster_CalcMagicHoldTime {
extern "C" float real_3c23d70a;

// src: reasoned — getter for a global float
float CombatMagicCaster_CalcMagicHoldTime()
{
    return real_3c23d70a;
}
}   // namespace ns_CombatMagicCaster_CalcMagicHoldTime

// @f4 0x1410545d0
namespace ns_CombatMagicCaster_GetMagicTarget_CombatController {
struct Object;

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
};

void CombatMagicCaster_GetMagicTarget_CombatController_MagicItem(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned __int64 CombatMagicCaster_GetMagicTarget_CombatController(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	CombatMagicCaster_GetMagicTarget_CombatController_MagicItem(auiArg1, auiArg2, apThis->u18);
	return auiArg1;
}
}   // namespace ns_CombatMagicCaster_GetMagicTarget_CombatController

// @f4 0x141054600
namespace ns_CombatMagicCaster_NotifyStartCast {
class CombatMagicCaster;

// src: RTTI (slot 11 of CombatMagicCaster's vtable, shared with 14 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void CombatMagicCaster_NotifyStartCast(CombatMagicCaster* object)
{
}
}   // namespace ns_CombatMagicCaster_NotifyStartCast

// @f4 0x141054610
namespace ns_CombatMagicCaster_NotifyStopCast {
class CombatMagicCaster;

// src: RTTI (slot 12 of CombatMagicCaster's vtable, shared with 8 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void CombatMagicCaster_NotifyStopCast(CombatMagicCaster* object)
{
}
}   // namespace ns_CombatMagicCaster_NotifyStopCast

// @f4 0x141054620
namespace ns_CombatMagicCaster_SetupAimController {
class CombatMagicCaster;

// src: RTTI (slot 13 of CombatMagicCaster's vtable, shared with 15 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void CombatMagicCaster_SetupAimController(CombatMagicCaster* object)
{
}
}   // namespace ns_CombatMagicCaster_SetupAimController

// @f4 0x141054630
namespace ns_CombatMagicCaster_SaveGame {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

void CombatObjectT_SaveGame_BGSSaveFormBuffer();
void CombatObjectT_Save_BGSSaveFormBuffer_CombatFormObject(unsigned __int64, unsigned __int64);

void CombatMagicCaster_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatObjectT_SaveGame_BGSSaveFormBuffer();
	CombatObjectT_Save_BGSSaveFormBuffer_CombatFormObject(auiArg1, apThis->u10);
}
}   // namespace ns_CombatMagicCaster_SaveGame

// @f4 0x141054670
namespace ns_CombatMagicCaster_LoadGame {
uint64_t CombatObjectT_LoadGame_BGSLoadFormBuffer();
uint64_t CombatObjectT_Load_BGSLoadFormBuffer(uint64_t);
class DispatchInterface_4b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual uint64_t Invoke() = 0;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_41 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t CombatMagicCaster_LoadGame(uint64_t arg1, uint64_t arg2)
{
    CombatObjectT_LoadGame_BGSLoadFormBuffer();
    const uint64_t callResult241 = CombatObjectT_Load_BGSLoadFormBuffer(arg2);
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value291 == callResult241)) {
        if (!(callResult241 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult241)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = callResult241;
        if (!(value291 == 0)) {
            const uint32_t atomicValue561 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value291)->value));
            if (!(atomicValue561 != 0)) {
                const uint64_t value621 = *reinterpret_cast<const uint64_t*>(value291);
                reinterpret_cast<DispatchInterface_41*>(value291)->Invoke();
            }
        }
    }
    const uint64_t value681 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t callResult751 = reinterpret_cast<DispatchInterface_4b*>(value681)->Invoke();
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = callResult751;
    return callResult751;
}
}   // namespace ns_CombatMagicCaster_LoadGame

// @f4 0x141054980
namespace ns_CombatMagicCaster_CheckAlreadyCast_Actor_MagicItem {
class MagicItem
{
public:
    virtual ~MagicItem();
    virtual void vfn01() = 0; virtual void vfn02() = 0; virtual void vfn03() = 0; virtual void vfn04() = 0;
    virtual void vfn05() = 0; virtual void vfn06() = 0; virtual void vfn07() = 0; virtual void vfn08() = 0;
    virtual void vfn09() = 0; virtual void vfn0a() = 0; virtual void vfn0b() = 0; virtual void vfn0c() = 0;
    virtual void vfn0d() = 0; virtual void vfn0e() = 0; virtual void vfn0f() = 0; virtual void vfn10() = 0;
    virtual void vfn11() = 0; virtual void vfn12() = 0; virtual void vfn13() = 0; virtual void vfn14() = 0;
    virtual void vfn15() = 0; virtual void vfn16() = 0; virtual void vfn17() = 0; virtual void vfn18() = 0;
    virtual void vfn19() = 0; virtual void vfn1a() = 0; virtual void vfn1b() = 0; virtual void vfn1c() = 0;
    virtual void vfn1d() = 0; virtual void vfn1e() = 0; virtual void vfn1f() = 0; virtual void vfn20() = 0;
    virtual void vfn21() = 0; virtual void vfn22() = 0; virtual void vfn23() = 0; virtual void vfn24() = 0;
    virtual void vfn25() = 0; virtual void vfn26() = 0; virtual void vfn27() = 0; virtual void vfn28() = 0;
    virtual void vfn29() = 0; virtual void vfn2a() = 0; virtual void vfn2b() = 0; virtual void vfn2c() = 0;
    virtual void vfn2d() = 0; virtual void vfn2e() = 0; virtual void vfn2f() = 0; virtual void vfn30() = 0;
    virtual void vfn31() = 0; virtual void vfn32() = 0; virtual void vfn33() = 0; virtual void vfn34() = 0;
    virtual void vfn35() = 0; virtual void vfn36() = 0; virtual void vfn37() = 0; virtual void vfn38() = 0;
    virtual void vfn39() = 0; virtual void vfn3a() = 0; virtual void vfn3b() = 0; virtual void vfn3c() = 0;
    virtual void vfn3d() = 0; virtual void vfn3e() = 0; virtual void vfn3f() = 0; virtual void vfn40() = 0;
    virtual void vfn41() = 0; virtual void vfn42() = 0; virtual void vfn43() = 0; virtual void vfn44() = 0;
    virtual void vfn45() = 0; virtual void vfn46() = 0; virtual void vfn47() = 0; virtual void vfn48() = 0;
    virtual void vfn49() = 0; virtual void vfn4a() = 0; virtual void vfn4b() = 0; virtual void vfn4c() = 0;
    virtual void vfn4d() = 0; virtual void vfn4e() = 0; virtual void vfn4f() = 0; virtual void vfn50() = 0;
    virtual void vfn51() = 0; virtual void vfn52() = 0; virtual void vfn53() = 0; virtual void vfn54() = 0;
    virtual void vfn55() = 0; virtual void vfn56() = 0; virtual void vfn57() = 0; virtual void vfn58() = 0;
    virtual void vfn59() = 0; virtual void vfn5a() = 0; virtual void vfn5b() = 0; virtual void vfn5c() = 0;
    virtual void vfn5d() = 0; virtual void vfn5e() = 0; virtual void vfn5f() = 0; virtual void vfn60() = 0;
    virtual void vfn61() = 0; virtual void vfn62() = 0; virtual void vfn63() = 0; virtual void vfn64() = 0;
    virtual void vfn65() = 0; virtual void vfn66() = 0; virtual void vfn67() = 0; virtual void vfn68() = 0;
    virtual int GetCastingType() const = 0;
};

struct ActiveEffect
{
    void* vftable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    const MagicItem* pSpell;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct It { T* p; It(T* a) : p(a) {} bool operator!=(const It& o) const { return p != o.p; } void operator++() { ++p; } T& operator*() const { return *p; } };
    It begin() { return !size ? 0 : static_cast<T*>(data); }
    It end() { return !size ? 0 : static_cast<T*>(data) + size; }
};

struct ActiveEffectList
{
    BSTArray<ActiveEffect*> effects;
    uint8_t cIterating;
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void vfn01() = 0;
    virtual void vfn02() = 0;
    virtual void vfn03() = 0;
    virtual void vfn04() = 0;
    virtual void vfn05() = 0;
    virtual void vfn06() = 0;
    virtual ActiveEffectList* GetActiveEffectList() = 0;
};

class Actor : public TESObjectREFR, public MagicTarget
{
};

class CombatMagicCaster
{
protected:
    static bool CheckAlreadyCast(Actor* apTarget, MagicItem const* apMagic);
};

// src: PC_PDB_2019 0x141054980
bool CombatMagicCaster::CheckAlreadyCast(Actor* apTarget, MagicItem const* apMagic)
{
    bool bResult = false;
    if (apTarget && apMagic->GetCastingType() != 2)
    {
        ActiveEffectList* pList = apTarget->GetActiveEffectList();
        if (pList)
        {
            ++pList->cIterating;
            for (ActiveEffect* pEffect : pList->effects)
            {
                if (pEffect && pEffect->pSpell == apMagic)
                {
                    bResult = true;
                    break;
                }
                bResult = false;
            }
            --pList->cIterating;
        }
    }
    return bResult;
}
}   // namespace ns_CombatMagicCaster_CheckAlreadyCast_Actor_MagicItem

// @f4 0x141054a30
namespace ns_CombatMagicCaster_GetMagicTarget_CombatController_MagicItem {
extern unsigned int BSUntypedPointerHandle_21_5_hNull;

struct Actor;
struct CombatGroup;
struct CombatState;
struct CombatInventory;
struct CombatBlackboard;
struct CombatBehaviorController;
struct TESCombatStyle;
struct CombatAimController;
struct CombatViewController;
struct CombatArea;
struct CombatTargetSelector;
struct CombatObject;

template <class T>
struct CombatHandlePtrProxy {
  T* pObject;
  unsigned int hObject;

  CombatHandlePtrProxy() : pObject(0), hObject(0) {}

  CombatHandlePtrProxy(const CombatHandlePtrProxy& other)
      : pObject(other.pObject), hObject(other.hObject) {}

  CombatHandlePtrProxy(T* object, unsigned int handle)
      : pObject(object), hObject(0) {
    const unsigned int& chosen = object ? BSUntypedPointerHandle_21_5_hNull : handle;
    hObject = chosen;
  }
};

class MagicItem {
 public:
  virtual void Slot0();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void Slot14();
  virtual void Slot15();
  virtual void Slot16();
  virtual void Slot17();
  virtual void Slot18();
  virtual void Slot19();
  virtual void Slot20();
  virtual void Slot21();
  virtual void Slot22();
  virtual void Slot23();
  virtual void Slot24();
  virtual void Slot25();
  virtual void Slot26();
  virtual void Slot27();
  virtual void Slot28();
  virtual void Slot29();
  virtual void Slot30();
  virtual void Slot31();
  virtual void Slot32();
  virtual void Slot33();
  virtual void Slot34();
  virtual void Slot35();
  virtual void Slot36();
  virtual void Slot37();
  virtual void Slot38();
  virtual void Slot39();
  virtual void Slot40();
  virtual void Slot41();
  virtual void Slot42();
  virtual void Slot43();
  virtual void Slot44();
  virtual void Slot45();
  virtual void Slot46();
  virtual void Slot47();
  virtual void Slot48();
  virtual void Slot49();
  virtual void Slot50();
  virtual void Slot51();
  virtual void Slot52();
  virtual void Slot53();
  virtual void Slot54();
  virtual void Slot55();
  virtual void Slot56();
  virtual void Slot57();
  virtual void Slot58();
  virtual void Slot59();
  virtual void Slot60();
  virtual void Slot61();
  virtual void Slot62();
  virtual void Slot63();
  virtual void Slot64();
  virtual void Slot65();
  virtual void Slot66();
  virtual void Slot67();
  virtual void Slot68();
  virtual void Slot69();
  virtual void Slot70();
  virtual void Slot71();
  virtual void Slot72();
  virtual void Slot73();
  virtual void Slot74();
  virtual void Slot75();
  virtual void Slot76();
  virtual void Slot77();
  virtual void Slot78();
  virtual void Slot79();
  virtual void Slot80();
  virtual void Slot81();
  virtual void Slot82();
  virtual void Slot83();
  virtual void Slot84();
  virtual void Slot85();
  virtual void Slot86();
  virtual void Slot87();
  virtual void Slot88();
  virtual void Slot89();
  virtual void Slot90();
  virtual void Slot91();
  virtual void Slot92();
  virtual void Slot93();
  virtual void Slot94();
  virtual void Slot95();
  virtual void Slot96();
  virtual void Slot97();
  virtual void Slot98();
  virtual void Slot99();
  virtual void Slot100();
  virtual void Slot101();
  virtual void Slot102();
  virtual void Slot103();
  virtual void Slot104();
  virtual void Slot105();
  virtual void Slot106();
  virtual int GetMagicTargetType();  // reasoned name; slot at 0x358
};

struct CombatArray {
  void* pEntries;
  unsigned long long uiCapacity;
  unsigned long long uiSize;
};

struct CombatController {
  char eventSource[64];
  CombatGroup* pCombatGroup;
  CombatState* pCombatState;
  CombatInventory* pCombatInventory;
  CombatBlackboard* pCombatBlackboard;
  CombatBehaviorController* pBehaviorController;
  unsigned int hAttacker;
  unsigned int hTarget;
  unsigned int hLastTarget;
  int eCurrentStance;
  int eDesiredStance;
  TESCombatStyle* pCurrentCombatStyle;
  char timer[8];
  float fLowMovementDelta;
  unsigned int pad98;
  CombatArray AimControllerArray;
  CombatAimController* pActiveAimController;
  CombatAimController* pCurrentAimController;
  CombatArray ViewControllerArray;
  CombatViewController* pActiveViewController;
  CombatArray CombatAreaArray;
  CombatArea* pActiveCombatArea;
  CombatArray TargetSelectorArray;
  CombatTargetSelector* spDefaultTargetSelector;
  CombatTargetSelector* pActiveTargetSelector;
  CombatArray CombatObjectArray;
  char behaviorTreeMap[48];
  unsigned int uiCacheCount;
  Actor* spCachedAttacker;
  Actor* spCachedTarget;
};

class CombatMagicCaster {
 public:
  static CombatHandlePtrProxy<Actor> GetMagicTarget(
      const CombatController* apCombatController, const MagicItem* apMagic);
};

// src: PC_PDB_2019 0x141054a30
CombatHandlePtrProxy<Actor> CombatMagicCaster::GetMagicTarget(
    const CombatController* apCombatController, const MagicItem* apMagic) {
  return const_cast<MagicItem*>(apMagic)->GetMagicTargetType() == 0
             ? CombatHandlePtrProxy<Actor>(apCombatController->spCachedAttacker,
                                           apCombatController->hAttacker)
             : CombatHandlePtrProxy<Actor>(apCombatController->spCachedTarget,
                                           apCombatController->hTarget);
}
}   // namespace ns_CombatMagicCaster_GetMagicTarget_CombatController_MagicItem

// @f4 0x141054de0
namespace ns_CombatMagicCaster_CheckTargetValid_CombatController {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual Object2* vf10(void*, void*);
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};


void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(Object3*, void*);
unsigned char CombatMagicCaster_CheckTargetValid_CombatController_Actor_CombatInventoryItemMagic(void*, void*, void*);

int CombatMagicCaster_CheckTargetValid_CombatController(Object* apArg1, void* apArg2)
{
    unsigned char tmp[16];
    StackObj20 tmp2;
    Object2* result = (Object2*)(apArg1->vf10(tmp, apArg2));
    tmp2.m0 = 0;
    Object3* sub = (Object3*)&result->m8;
    Object4* value5;
    void* value6;
    if (sub->m0 != 0)
    {
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(sub, &tmp2);
        value5 = (Object4*)tmp2.m0;
        value6 = tmp2.m0;
    }
    else
    {
        value5 = 0;
        value6 = result->m0;
    }
    void* value7 = apArg1->m10;
    tmp2.m8 = value6;
    unsigned char result3 = CombatMagicCaster_CheckTargetValid_CombatController_Actor_CombatInventoryItemMagic(apArg2, value6, value7);
    if (value5 != 0)
    {
        Object5* sub2 = (Object5*)&value5->m20;
        long result4 = _InterlockedExchangeAdd((long*)&sub2->m8, -1);
        if (((result4 - 1) & 0x3ff) == 0)
        {
            sub2->vf1();
        }
    }
    return result3;
}
}   // namespace ns_CombatMagicCaster_CheckTargetValid_CombatController

// @f4 0x141054e80
namespace ns_CombatMagicCaster_CheckAlreadyCast_CombatController {
struct ObjectRefPointer
{
    TESObjectREFR* object;
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const uint32_t& handle, ObjectRefPointer& out);

struct CombatTargetRef
{
    TESObjectREFR* ref;
    uint32_t handle;
};

class Actor;

bool CombatMagicCaster_CheckAlreadyCast_Actor_MagicItem(TESObjectREFR* target, Actor* actor);

struct ResolvedTarget
{
    ObjectRefPointer holder;
    TESObjectREFR* ref;

    ResolvedTarget(const CombatTargetRef& target)
    {
        holder.object = 0;
        if (target.handle) {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(target.handle, holder);
            ref = holder.object;
        } else {
            ref = target.ref;
        }
    }
};

class CombatMagicCaster
{
public:
    virtual ~CombatMagicCaster();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual CombatTargetRef GetTarget(void* context);

    uint32_t refCount;
    void* unk10;
    Actor* actor;

    bool CheckAlreadyCast(void* context);
};

// Resolves the current target (by handle when one is set) and tests it against the caster's actor.
bool CombatMagicCaster::CheckAlreadyCast(void* context)
{
    ResolvedTarget resolved(GetTarget(context));
    TESObjectREFR* held = resolved.holder.object;
    bool result = CombatMagicCaster_CheckAlreadyCast_Actor_MagicItem(resolved.ref, actor);
    if (held)
        held->DecRefCount();
    return result;
}
}   // namespace ns_CombatMagicCaster_CheckAlreadyCast_CombatController

// @f4 0x141054f10
namespace ns_CombatMagicCasterOffensive_GetCategory_void {
class CombatMagicCasterOffensive;

int CombatMagicCasterOffensive_GetCategory_void(const CombatMagicCasterOffensive*)
{
    return 0;
}
}   // namespace ns_CombatMagicCasterOffensive_GetCategory_void

// @f4 0x141054f20
namespace ns_CombatMagicCasterOffensive_CheckStartCast {
// Whether the caster should start casting: the time since the start at +0x28 has reached the wait at +0x2C, and the cost check passes.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

extern float AITimer_fTimer;   // the current time

class CombatController;

// src: RTTI (CombatMagicCasterOffensive; base CombatMagicCaster); the timer fields are named by their offset
class CombatMagicCasterOffensive
{
public:
    virtual ~CombatMagicCasterOffensive();
    bool CheckStartCast(CombatController* controller);
    bool CombatMagicCaster_CheckCost_CombatController(CombatController* controller);   // checks the cost

    unsigned char unknown008[0x20];
    float unknown028;   // 028
    float unknown02C;   // 02C
};

bool CombatMagicCasterOffensive::CheckStartCast(CombatController* controller)
{
    return AITimer_fTimer - unknown028 >= unknown02C && CombatMagicCaster_CheckCost_CombatController(controller);
}
}   // namespace ns_CombatMagicCasterOffensive_CheckStartCast

// @f4 0x141054f60
namespace ns_CombatMagicCasterOffensive_CheckStopCast {
// Whether the caster should stop casting: the time since the start at +0x20 has reached the duration at +0x24.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

extern float AITimer_fTimer;   // the current time

class CombatController;

// src: RTTI (CombatMagicCasterOffensive; base CombatMagicCaster); the timer fields are named by their offset
class CombatMagicCasterOffensive
{
public:
    virtual ~CombatMagicCasterOffensive();
    bool CheckStopCast(CombatController*);

    unsigned char unknown008[0x18];
    float unknown020;   // 020
    float unknown024;   // 024
};

bool CombatMagicCasterOffensive::CheckStopCast(CombatController*)
{
    return AITimer_fTimer - unknown020 >= unknown024;
}
}   // namespace ns_CombatMagicCasterOffensive_CheckStopCast

// @f4 0x141055180
namespace ns_CombatMagicCasterOffensive_NotifyStartCast {
struct Object2;

struct Object2Vtbl
{
    void* pad0[105];
    int (*vf105)(Object2*, void*);
};

struct Object2
{
    Object2Vtbl* vtbl;
};

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18;
    float m20;
    float m24;
};

struct Object3
{
    uint8_t pad0[0x68];
    int m68;
    uint8_t pad6c[0x10c];
    void* m178;
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

struct StackObj20
{
    void* m0;
    void* m8;
    void* m10;
    int m18;
};

extern int BSUntypedPointerHandle_21_5_hNull;
extern float AITimer_fTimer;
extern "C" void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void*, void*);
extern "C" float CombatAIFormulas_CalcCastOffensiveConcentrationMagicCastTime(void*, void*);

void CombatMagicCasterOffensive_NotifyStartCast(Object* apArg1, Object3* apArg2)
{
    int tmp;
    StackObj20 tmp2;
    Object2* obj = apArg1->m18;
    int result = obj->vtbl->vf105(obj, apArg2);
    if (result == 2)
    {
        void* value2 = apArg2->m178;
        tmp = apArg2->m68;
        tmp2.m10 = value2;
        int* sub = value2 != 0 ? &BSUntypedPointerHandle_21_5_hNull : &tmp;
        int value4 = *sub;
        tmp2.m0 = 0;
        tmp2.m18 = value4;
        void* value6;
        Object5* value8;
        if (value4 != 0)
        {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&tmp2.m18, &tmp2);
            value8 = (Object5*)tmp2.m0;
            value6 = value8;
            tmp2.m8 = value8;
        }
        else
        {
            value6 = value2;
            value8 = 0;
            tmp2.m8 = value2;
        }
        float result3 = CombatAIFormulas_CalcCastOffensiveConcentrationMagicCastTime(value6, apArg1->m18);
        apArg1->m20 = AITimer_fTimer;
        apArg1->m24 = result3;
        if (value8 != 0)
        {
            Object6* sub2 = (Object6*)&value8->m20;
            long result4 = _InterlockedExchangeAdd((long*)&sub2->m8, -1);
            if (((result4 - 1) & 0x3ff) == 0)
            {
                sub2->vf1();
            }
        }
    }
}
}   // namespace ns_CombatMagicCasterOffensive_NotifyStartCast

// @f4 0x141055330
namespace ns_CombatMagicCasterOffensive_SaveGame {
struct Object;

struct Member20_Object
{
	char data[0x8];
};

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	char pad18[0x8];
	Member20_Object k20;
	Member28_Object k28;
};

void CombatObjectT_SaveGame_BGSSaveFormBuffer();
void CombatObjectT_Save_BGSSaveFormBuffer_CombatFormObject(unsigned __int64, unsigned __int64);
void AITimer_SaveGame(void*, unsigned __int64);

void CombatMagicCasterOffensive_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatObjectT_SaveGame_BGSSaveFormBuffer();
	CombatObjectT_Save_BGSSaveFormBuffer_CombatFormObject(auiArg1, apThis->u10);
	AITimer_SaveGame(&apThis->k20, auiArg1);
	AITimer_SaveGame(&apThis->k28, auiArg1);
}
}   // namespace ns_CombatMagicCasterOffensive_SaveGame

// @f4 0x141055380
namespace ns_CombatMagicCasterOffensive_LoadGame {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveFormBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public NiRefObject {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);

    // The base LoadGame, which reads nothing.
    void CombatObjectT_LoadGame_BGSLoadFormBuffer(LoadBuffer* apLoadGameBuffer);
};

// A combat object tied to forms.  src: PC_PDB_2019 CombatFormObject
class CombatFormObject : public CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer> {
};

class MagicItem;

// An inventory item of the combat AI.  src: PC_PDB_2019 (CombatInventoryItem)
class CombatInventoryItem : public CombatFormObject {
public:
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
};

// A spell, staff or potion as a combat inventory item.  src: PC_PDB_2019 (CombatInventoryItemMagic)
class CombatInventoryItemMagic : public CombatInventoryItem {
public:
    virtual MagicItem* Unk_16() const;
};

// A timer of the combat AI.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fStartTime;
    float fTargetTime;
};

// Casts the magic of an inventory item.  src: PC_PDB_2019 CombatMagicCaster
class CombatMagicCaster : public CombatFormObject {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
    {
        CombatObjectT_LoadGame_BGSLoadFormBuffer(apLoadGameBuffer);
        spMagicItem = static_cast<CombatInventoryItemMagic*>(CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>::Load(apLoadGameBuffer));
        pMagic = spMagicItem->Unk_16();
    }

    NiPointer<CombatInventoryItemMagic> spMagicItem;
    MagicItem* pMagic;
};

// Casts an offensive spell.  src: PC_PDB_2019 CombatMagicCasterOffensive
class CombatMagicCasterOffensive : public CombatMagicCaster {
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    AITimer CastTimer;
    AITimer WaitTimer;
};

// Reads the magic item and both timers from a save game.  src: PC_PDB_2019 0x141055380
void CombatMagicCasterOffensive::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatMagicCaster::LoadGame(apLoadGameBuffer);
    CastTimer.LoadGame(apLoadGameBuffer);
    WaitTimer.LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatMagicCasterOffensive_LoadGame

// @f4 0x141055400
namespace ns_CombatMagicCasterOffensive_GetObjectType {
extern uint32_t CombatMagicCasterOffensive_GetClassType_local_static_guard, CombatMagicCasterOffensive_GetClassType_uiclassType;
extern const char string_912[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterOffensive; caches the registered type ID.
uint32_t CombatMagicCasterOffensive_GetObjectType() {
    if (!(CombatMagicCasterOffensive_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterOffensive_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterOffensive_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_912);
    }
    return CombatMagicCasterOffensive_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterOffensive_GetObjectType

// @f4 0x141055460
namespace ns_CombatMagicCasterWard_GetCategory {
extern float fCombatMagicBuffDuration_uValue_str; // the threshold

struct CombatMagicCasterWard_GetCategory_Data
{
    uint8_t unk00[0x40];
    float   value; // 0x40
};

// Reasoned: 3 when the data's value (0x10) is below the threshold, else 2.
struct CombatMagicCasterWard_GetCategory_Owner
{
    int32_t CombatMagicCasterWard_GetCategory() const;

    uint8_t             unk00[0x10];
    CombatMagicCasterWard_GetCategory_Data* data; // 0x10
};

int32_t CombatMagicCasterWard_GetCategory_Owner::CombatMagicCasterWard_GetCategory() const
{
    return (fCombatMagicBuffDuration_uValue_str > data->value) + 2;
}
}   // namespace ns_CombatMagicCasterWard_GetCategory

// @f4 0x141055480
namespace ns_CombatMagicCasterWard_CheckShouldEquip {
class HandleManager;
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class ActorValueInfo;
class ActorValue {
public:
  ActorValueInfo *pABSORB_CHANCE, *pACTION_POINTS;
};
template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}

  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(reinterpret_cast<long *>(&value->m_uiRefCount));
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
  const unsigned *Raw() const { return &this->value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xd0 - 0x30];
  NiPoint3 location;
};
class Actor : public TESObjectREFR {
public:
  float GetActorValuePercentage(const ActorValueInfo &) const;
  bool IsPointInAimCone(const NiPoint3 &, float) const;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

class CombatState {
public:
  char targetState[0x20];
  bool bTargetDetected;
  bool CheckTargetEngaged() const;
};
class CombatController {
public:
  char state[0x48];
  CombatState *pCombatState;
  class CombatInventory *pCombatInventory;
  char state2[0x10];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() const throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
  CombatState *GetState() const { return pCombatState; }
  ActorSource Target() const throw() {
    return ActorSource(spCachedTarget, ActorHandle(hTarget));
  }
};
class MagicItem;
class CombatInventoryItemMagic {
public:
  struct Methods {
    void *inventoryItemMethods[22];
    MagicItem *(*GetMagicItem)(const CombatInventoryItemMagic *) throw();
  } *methods;
  char itemData[0x38];
  float fDuration;
  MagicItem *GetMagicItem() const throw() {
    return methods->GetMagicItem(this);
  }
};

class CombatUtilities {
public:
  static bool IsInAttackRange(Actor *, TESObjectREFR *, float);
};
class CombatMagicCaster {
protected:
  static bool CheckAlreadyCast(Actor *, const MagicItem *);
  static bool CheckTargetValid(const CombatController *, Actor *,
                               const CombatInventoryItemMagic *);
};
class CombatMagicCasterWard : public CombatMagicCaster {
public:
  static bool CheckShouldEquip(const CombatController *,
                               const CombatInventoryItemMagic *) throw();
};
extern float fCombatMagicWardMagickaEquipLimit_uValue_str, fCombatMagicWardAttackRangeDistance_uValue_str, fCombatMagicDefaultLongDuration_uValue_str, fCombatMagicDefaultShortDuration_uValue_str,
    DEG_120_CombatMagicCaster;
// src: PC_PDB_2019 0x141055480
bool CombatMagicCasterWard::CheckShouldEquip(
    const CombatController *apCombatController,
    const CombatInventoryItemMagic *apMagicItem) throw() {
  bool equip = false;
  ActorRef spattacker(apCombatController->Attacker());
  ActorValue &values = BSTSingletonImplicit<ActorValue>::QInstance();
  float minimum = fCombatMagicWardMagickaEquipLimit_uValue_str;
  if (spattacker.actor->GetActorValuePercentage(*values.pACTION_POINTS) >
          minimum &&
      !CheckAlreadyCast(spattacker.actor, apMagicItem->GetMagicItem()) &&
      CheckTargetValid(apCombatController, spattacker.actor, apMagicItem)) {
    ActorRef sptarget(apCombatController->Target());
    if (CombatUtilities::IsInAttackRange(sptarget.actor, spattacker.actor,
                                         fCombatMagicWardAttackRangeDistance_uValue_str)) {
      if (apMagicItem->fDuration > fCombatMagicDefaultLongDuration_uValue_str)
        equip = apCombatController->GetState()->bTargetDetected;
      else if (apMagicItem->fDuration > fCombatMagicDefaultShortDuration_uValue_str)
        equip = apCombatController->GetState()->CheckTargetEngaged();
      else
        equip = sptarget.actor->IsPointInAimCone(spattacker.actor->location,
                                                 DEG_120_CombatMagicCaster);
    }
  }
  return equip;
}
}   // namespace ns_CombatMagicCasterWard_CheckShouldEquip

// @f4 0x1410556a0
namespace ns_CombatMagicCasterWard_CheckStartCast {
// src: reasoned layout from this function: the caster's spell data (a float at +0x40)
struct WardCasterData {
    uint8_t unk00[0x40];
    float unk40;   // 40
};

// src: reasoned layout from this function: the target's data (a flag at +0x20)
struct WardTargetData {
    uint8_t unk00[0x20];
    bool unk20;    // 20
};

// src: reasoned layout from this function: the combat context (the target's data at +0x48)
struct WardContext {
    uint8_t unk00[0x48];
    WardTargetData* target;   // 48
};

// src: RTTI (.?AVCombatMagicCasterWard@@, a CombatMagicCaster); fields from this function
struct CombatMagicCasterWardView {
    uint8_t unk00[0x10];
    WardCasterData* data;   // 10
};

extern float fCombatMagicDefaultLongDuration_uValue_str;   // the upper threshold
extern float fCombatMagicDefaultShortDuration_uValue_str;   // the lower threshold
bool CombatMagicCaster_CheckCost_CombatController(CombatMagicCasterWardView* caster, WardContext* context);                 // first base check
bool CombatMagicCaster_CheckAlreadyCast_CombatController(CombatMagicCasterWardView* caster, WardContext* context);                 // the blocking check
bool CombatMagicCaster_CheckTargetValid_CombatController(CombatMagicCasterWardView* caster, WardContext* context);                 // second base check
bool CombatState_CheckTargetEngaged(WardTargetData* target);                                                  // the target test
bool CombatMagicCasterWard_CheckForHostileTarget(CombatMagicCasterWardView* caster, WardContext* context, uint32_t flags);  // a further check
bool CombatMagicCasterWard_CheckForIncomingProjectile(CombatMagicCasterWardView* caster, WardContext* context);                 // the last check

// src: RTTI (slot 6 of CombatMagicCasterWard's vtable); the function's name is not known. After the three base
// checks, answers by the caster's +0x40 value: above the upper threshold the target's flag, above the lower one the
// target test, otherwise either of the two further checks.
bool CombatMagicCasterWard_CheckStartCast(CombatMagicCasterWardView* caster, WardContext* context)
{
    if (!CombatMagicCaster_CheckCost_CombatController(caster, context) || CombatMagicCaster_CheckAlreadyCast_CombatController(caster, context) || !CombatMagicCaster_CheckTargetValid_CombatController(caster, context)) {
        return false;
    }
    float value = caster->data->unk40;
    if (value > fCombatMagicDefaultLongDuration_uValue_str) {
        return context->target->unk20;
    }
    if (value > fCombatMagicDefaultShortDuration_uValue_str) {
        return CombatState_CheckTargetEngaged(context->target);
    }
    if (CombatMagicCasterWard_CheckForHostileTarget(caster, context, 0) || CombatMagicCasterWard_CheckForIncomingProjectile(caster, context)) {
        return true;
    }
    return false;
}
}   // namespace ns_CombatMagicCasterWard_CheckStartCast

// @f4 0x1410558c0
namespace ns_CombatMagicCasterWard_SaveGame {
struct Object;

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	char pad18[0x8];
	Member20_Object k20;
};

void CombatObjectT_SaveGame_BGSSaveFormBuffer();
void CombatObjectT_Save_BGSSaveFormBuffer_CombatFormObject(unsigned __int64, unsigned __int64);
void AITimer_SaveGame(void*, unsigned __int64);

void CombatMagicCasterWard_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatObjectT_SaveGame_BGSSaveFormBuffer();
	CombatObjectT_Save_BGSSaveFormBuffer_CombatFormObject(auiArg1, apThis->u10);
	AITimer_SaveGame(&apThis->k20, auiArg1);
}
}   // namespace ns_CombatMagicCasterWard_SaveGame

// @f4 0x141055900
namespace ns_CombatMagicCasterWard_LoadGame {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveFormBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public NiRefObject {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);

    // The base LoadGame, which reads nothing.
    void CombatObjectT_LoadGame_BGSLoadFormBuffer(LoadBuffer* apLoadGameBuffer);
};

// A combat object tied to forms.  src: PC_PDB_2019 CombatFormObject
class CombatFormObject : public CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer> {
};

class MagicItem;

// An inventory item of the combat AI.  src: PC_PDB_2019 (CombatInventoryItem)
class CombatInventoryItem : public CombatFormObject {
public:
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
};

// A spell, staff or potion as a combat inventory item.  src: PC_PDB_2019 (CombatInventoryItemMagic)
class CombatInventoryItemMagic : public CombatInventoryItem {
public:
    virtual MagicItem* Unk_16() const;
};

// A timer of the combat AI.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fStartTime;
    float fTargetTime;
};

// Casts the magic of an inventory item.  src: PC_PDB_2019 CombatMagicCaster
class CombatMagicCaster : public CombatFormObject {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
    {
        CombatObjectT_LoadGame_BGSLoadFormBuffer(apLoadGameBuffer);
        spMagicItem = static_cast<CombatInventoryItemMagic*>(CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>::Load(apLoadGameBuffer));
        pMagic = spMagicItem->Unk_16();
    }

    NiPointer<CombatInventoryItemMagic> spMagicItem;
    MagicItem* pMagic;
};

// Casts a ward.  src: PC_PDB_2019 CombatMagicCasterWard
class CombatMagicCasterWard : public CombatMagicCaster {
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    AITimer CooldownTimer;
};

// Reads the magic item and the cooldown timer from a save game.  src: PC_PDB_2019 0x141055900
void CombatMagicCasterWard::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatMagicCaster::LoadGame(apLoadGameBuffer);
    CooldownTimer.LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatMagicCasterWard_LoadGame

// @f4 0x141055980
namespace ns_CombatMagicCasterWard_GetObjectType {
extern uint32_t CombatMagicCasterWard_GetClassType_local_static_guard, CombatMagicCasterWard_GetClassType_uiclassType;
extern const char string_913[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterWard; caches the registered type ID.
uint32_t CombatMagicCasterWard_GetObjectType() {
    if (!(CombatMagicCasterWard_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterWard_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterWard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_913);
    }
    return CombatMagicCasterWard_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterWard_GetObjectType

// @f4 0x141055e30
namespace ns_CombatMagicCasterRestore_ctor {
// addr: 0x141055e30
// src: public symbol PC_PDB_2019 0x141055e30
// CombatMagicCasterRestore::CombatMagicCasterRestore(CombatInventoryItemMagic*)

extern void* NiRefObject_vftable[];
extern void* CombatMagicCaster_vftable[];
extern void* CombatMagicCasterRestore_vftable[];
extern volatile long NiRefObject_ms_uiObjects;

struct ActorValueInfo_141055e30;
struct EffectSetting_141055e30 { unsigned char pad[0xd8]; ActorValueInfo_141055e30* pPrimaryAV; };
struct EffectItem_141055e30 { unsigned char pad[0x10]; EffectSetting_141055e30* pSetting; };

struct Item_141055e30 {
    void** vftable;
    long m_uiRefCount;
    void* GetItem() throw() { return ((void* (*)(Item_141055e30*))vftable[0xb0 / 8])(this); }
};

struct MagicItem_141055e30 : Item_141055e30 {
    unsigned char pad2[0x38 - 0x10];
    EffectItem_141055e30* pEffect;
};

struct RefObj_141055e30 {
    void** vftable;
    long m_uiRefCount;
    __forceinline RefObj_141055e30() throw() : vftable(NiRefObject_vftable), m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
};

struct ItemPtr_141055e30 {
    Item_141055e30* m_pObject;
    __forceinline ItemPtr_141055e30(Item_141055e30* p) throw() : m_pObject(p) { if (m_pObject) _InterlockedIncrement(&m_pObject->m_uiRefCount); }
    __forceinline Item_141055e30* operator->() const throw() { return m_pObject; }
};

struct Caster_141055e30 : RefObj_141055e30 {
    ItemPtr_141055e30 pItem;
    void* pData;
    __forceinline Caster_141055e30(Item_141055e30* apItem) throw() : pItem((vftable = CombatMagicCaster_vftable, apItem)) {
        pData = pItem->GetItem();
    }
};

struct TimeStamp_141055e30 { float fTime; __forceinline TimeStamp_141055e30(float f) throw() : fTime(f) {} };

struct CasterRestore_141055e30 : Caster_141055e30 {
    TimeStamp_141055e30 fCastStartTimeStamp;
    float fTotalMagnitude;
    ActorValueInfo_141055e30* pActorValue;
    CasterRestore_141055e30(MagicItem_141055e30* apMagicItem) throw();
};

CasterRestore_141055e30::CasterRestore_141055e30(MagicItem_141055e30* apMagicItem) throw() : Caster_141055e30(apMagicItem), fCastStartTimeStamp((vftable = CombatMagicCasterRestore_vftable, -FLT_MAX))
{
    fTotalMagnitude = 0.0f;
    pActorValue = apMagicItem->pEffect->pSetting->pPrimaryAV;
}
}   // namespace ns_CombatMagicCasterRestore_ctor

// @f4 0x141055ec0
namespace ns_CombatMagicCasterRestore_GetCategory_void {
class CombatMagicCasterRestore;

unsigned int CombatMagicCasterRestore_GetCategory_void(const CombatMagicCasterRestore*)
{
    return 0x1u;
}
}   // namespace ns_CombatMagicCasterRestore_GetCategory_void

// @f4 0x1410560a0
namespace ns_CombatMagicCasterRestore_CheckStartCast {
class HandleManager;
class ActorValueInfo;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (Actor: its TESObjectREFR base is at 0; its own members are not used here)
class Actor : public TESObjectREFR
{
};

// src: RTTI (EffectSetting: TESForm at 0; its own members are not used here)
class EffectSetting : public TESForm
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by the caller.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtr
{
public:
    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: the looked-up object at 00, the object it stands for at 08)
template <class T>
class CombatHandlePtrProxy
{
public:
    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: reasoned name (the address of an object, also of a temporary)
template <class T>
inline const T* AddressOf(const T& arObject)
{
    return &arObject;
}

// src: reasoned name (the clock the combat timers are measured against)
extern float AITimer_fTimer;

// src: PC_PDB_2019 (AITimer; 8 bytes)
// src: reasoned name (the two times the timer keeps)
class AITimer
{
public:
    // src: reasoned name (the time since the start has reached the target time)
    bool IsExpired() const { return AITimer_fTimer - fStartTime >= fTargetTime; }

    float fStartTime;           // 00
    float fTargetTime;          // 04
};

// src: PC_PDB_2019 (CombatBlackboardKey<AITimer>)
template <class T>
class CombatBlackboardKey
{
};

// src: PC_PDB_2019 (CombatBlackboard)
class CombatBlackboard
{
public:
    template <class T>
    T GetValue(const CombatBlackboardKey<T>& arKey) const;
};

// src: PC_PDB_2019 0x1409baf30
template <>
AITimer CombatBlackboard::GetValue<AITimer>(const CombatBlackboardKey<AITimer>& arKey) const;

// src: reasoned name (the blackboard key of the timer that spaces out the casts)
extern CombatBlackboardKey<AITimer> MagicRestoreRestrictionTimerKey;

// src: PC_PDB_2019 (CombatController; its blackboard at 58)
class CombatController
{
public:
    uint64_t unk00;                         // 00
    uint64_t unk08;                         // 08
    uint64_t unk10;                         // 10
    uint64_t unk18;                         // 18
    uint64_t unk20;                         // 20
    uint64_t unk28;                         // 28
    uint64_t unk30;                         // 30
    uint64_t unk38;                         // 38
    void* pCombatGroup;                     // 40
    void* pCombatState;                     // 48
    void* pCombatInventory;                 // 50
    CombatBlackboard* pCombatBlackboard;    // 58
};

// src: PC_PDB_2019 (EffectItem)
// src: modding-community layout (magnitude, area and duration, then the effect setting at 10)
class EffectItem
{
public:
    float fMagnitude;                   // 00
    uint32_t uiArea;                    // 04
    uint32_t uiDuration;                // 08
    EffectSetting* pEffectSetting;      // 10
};

// src: PC_PDB_2019 (CombatInventoryItemMagic)
// src: reasoned layout (the effect of the spell at 38)
class CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemMagic();

    uint64_t unk08;                     // 08
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    EffectItem* pEffect;                // 38
};

// src: PC_PDB_2019 (CombatMagicCaster: its CombatFormObject base, a counted object, is at 0)
// src: RTTI (the virtual functions: CheckStartCast in slot 6)
class CombatMagicCaster
{
public:
    virtual ~CombatMagicCaster();                                               // 00
    virtual void unk08();                                                       // 08
    virtual void unk10();                                                       // 10
    virtual void unk18();                                                       // 18
    virtual void unk20();                                                       // 20
    virtual void unk28();                                                       // 28
    virtual bool CheckStartCast(const CombatController* apCombatController);   // 30
    virtual void unk38();                                                       // 38
    virtual void unk40();                                                       // 40
    virtual void unk48();                                                       // 48
    // src: reasoned name (the actor the caster aims its spell at)
    virtual CombatHandlePtr<Actor> GetTarget(const CombatController* apCombatController) const;   // 50

protected:
    bool CheckCost(const CombatController* apCombatController) const;          // src: PC_PDB_2019 0x141054cc0
    bool CheckTargetValid(const CombatController* apCombatController) const;   // src: PC_PDB_2019 0x141054de0
    bool CheckAlreadyCast(const CombatController* apCombatController) const;   // src: PC_PDB_2019 0x141054e80

    long m_uiRefCount;                          // 08
    CombatInventoryItemMagic* pMagicItem;       // 10
    void* pMagic;                               // 18
};

// src: PC_PDB_2019 (AITimeStamp)
class AITimeStamp
{
public:
    float fTime;                // 00
};

// src: PC_PDB_2019 (CombatMagicCasterRestore; 0x30 bytes)
class CombatMagicCasterRestore : public CombatMagicCaster
{
public:
    virtual bool CheckStartCast(const CombatController* apCombatController);

    // src: PC_PDB_2019 0x1410563d0
    static bool CheckRestoreTarget(const CombatController* apCombatController, Actor* apTarget,
        const EffectSetting& arEffectSetting, const ActorValueInfo* apActorValue, bool abCheckMagnitude);

    AITimeStamp fCastStartTimeStamp;        // 20
    float fTotalMagnitude;                  // 24
    const ActorValueInfo* pActorValue;      // 28
};

// src: PC_PDB_2019 0x1410560a0
bool CombatMagicCasterRestore::CheckStartCast(const CombatController* apCombatController)
{
    // Q14: one result local and one return; with an early return of the result and a separate return of false,
    // the release loads the virtual table into rdx instead of rax.
    bool bResult = false;
    // Cast only when the wait since the last cast is over, the cost can be paid, the spell is not already
    // working and the target is valid.
    if (apCombatController->pCombatBlackboard->GetValue<AITimer>(MagicRestoreRestrictionTimerKey).IsExpired() &&
        CheckCost(apCombatController) &&
        !CheckAlreadyCast(apCombatController) &&
        CheckTargetValid(apCombatController))
    {
        // Q14: the target is read through a pointer to the returned value; read from a named copy, the handle
        // and the cached pointer are addressed through the stack and the code is 5 bytes longer.
        const CombatHandlePtr<Actor>* pTargetPtr = AddressOf(GetTarget(apCombatController));
        // The target is looked up by its handle when it has one, else the cached pointer is used.
        // Q14: the looked-up pointer is also kept in a plain local that is released by hand; released through the
        // proxy's own pointer, that pointer is zeroed and reloaded through the stack.
        Actor* pLookedUp = 0;
        CombatHandlePtrProxy<Actor> sptarget;
        if (pTargetPtr->hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(pTargetPtr->hObject,
                sptarget.spObject);
            pLookedUp = sptarget.spObject;
            sptarget.pObject = pLookedUp;
        } else {
            sptarget.pObject = pTargetPtr->pObject;
        }
        Actor* pTarget = sptarget.pObject;
        // Q14: the effect setting is read into a local before the call; passed as an argument expression, its
        // loads take other registers.
        const EffectSetting* pEffectSetting = pMagicItem->pEffect->pEffectSetting;
        // See whether the target needs the restore.
        bResult = CheckRestoreTarget(apCombatController, pTarget, *pEffectSetting, pActorValue, false);
        // Drop the reference the lookup added.
        if (pLookedUp)
            pLookedUp->DecRefCount();
    }
    return bResult;
}
}   // namespace ns_CombatMagicCasterRestore_CheckStartCast

// @f4 0x1410562e0
namespace ns_CombatMagicCasterRestore_NotifyStartCast {
extern float AITimer_fTimer;

struct Actor
{
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual void V58();
    virtual void V59();
    virtual void V60();
    virtual void V61();
    virtual void V62();
    virtual void V63();
    virtual void V64();
    virtual void V65();
    virtual void V66();
    virtual void V67();
    virtual void V68();
    virtual void V69();
    virtual void V70();
    virtual void V71();
    virtual void V72();
    virtual void V73();
    virtual void V74();
    virtual void V75();
    virtual void V76();
    virtual void V77();
    virtual void V78();
    virtual void V79();
    virtual void V80();
    virtual void V81();
    virtual void V82();
    virtual void V83();
    virtual void V84();
    virtual void V85();
    virtual void V86();
    virtual void V87();
    virtual void V88();
    virtual void V89();
    virtual void V90();
    virtual void V91();
    virtual void V92();
    virtual void V93();
    virtual void V94();
    virtual void V95();
    virtual void V96();
    virtual void V97();
    virtual void V98();
    virtual void V99();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual int GetState();
};

struct Config
{
    char pad[0x44];
    float delay;            // 0x44
};

struct CombatMagicCasterRestore
{
    virtual void Pad0();
    char pad08[8];
    Config* config;       // 0x10
    Actor* actor;         // 0x18
    uint32_t timer;                 // 0x20
    float elapsed;                  // 0x24

    void CombatMagicCasterRestore_NotifyStartCast(void* context);
};

void CombatMagicCasterRestore_CheckTotalMagnitude(CombatMagicCasterRestore* self, void* context, float value);

void CombatMagicCasterRestore::CombatMagicCasterRestore_NotifyStartCast(void* context)
{
    union { float f; uint32_t u; } start;
    start.f = AITimer_fTimer;
    timer = start.u;
    if (actor->GetState() != 2)
    {
        elapsed = config->delay + elapsed;
        CombatMagicCasterRestore_CheckTotalMagnitude(this, context, 0.0f);
    }
}
}   // namespace ns_CombatMagicCasterRestore_NotifyStartCast

// @f4 0x141056520
namespace ns_CombatMagicCasterRestore_Unequip {
extern "C" float CombatAIFormulas_CalcRestoreRestrictTime(void* self);
extern "C" void CombatBlackboard_Set_AITimer(void* self, void* a, void* b);
extern "C" float AITimer_fTimer;
extern "C" char MagicRestoreRestrictionTimerKey;

struct Cls {
    uint8_t unk00[0x58];
    void* field58;
};

struct Cls_arg {
    uint8_t unk00[0x38];
    void* field38;
};

extern "C" void CombatMagicCasterRestore_Unequip(Cls* self, Cls_arg* arg)
{
    void* rax = arg->field38;
    void* rdx = *reinterpret_cast<void**>(static_cast<uint8_t*>(rax) + 0x10);
    void* rcx = *reinterpret_cast<void**>(static_cast<uint8_t*>(rdx) + 0xd8);
    float xmm0 = CombatAIFormulas_CalcRestoreRestrictTime(rcx);
    float buf[2];
    buf[0] = AITimer_fTimer;
    buf[1] = xmm0;
    CombatBlackboard_Set_AITimer(self->field58, &MagicRestoreRestrictionTimerKey, buf);
}
}   // namespace ns_CombatMagicCasterRestore_Unequip

// @f4 0x141056580
namespace ns_CombatMagicCasterRestore_SaveGame {
// src: reasoned layout from these functions: the save buffer (data at +8, capacity at +0x10, size at +0x14)
struct CasterRestoreSaveBuffer {
    void* vtable;
    char* data;         // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14
};

void BGSSaveGameBuffer_ExpandBuffer(CasterRestoreSaveBuffer* buffer, uint32_t size);  // grows the buffer to at least the size

// src: reasoned name: appends one value to the buffer, growing it first when needed
template <class T>
inline void CasterRestoreWrite(CasterRestoreSaveBuffer* buffer, T value)
{
    uint32_t size = buffer->size + sizeof(T);
    if (size > buffer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->data + buffer->size) = value;
    buffer->size = size;
}

void CombatObjectT_Save_BGSSaveFormBuffer_CombatFormObject(CasterRestoreSaveBuffer* buffer, void* object);       // writes a combat object reference
void AITimeStamp_SaveGame(void* value, CasterRestoreSaveBuffer* buffer);         // saves the member at +0x20
void BGSSaveGameBuffer_SaveFormID_TESForm_u_int(CasterRestoreSaveBuffer* buffer, void* form, int unk);  // writes a form reference

// src: RTTI (.?AVCombatMagicCasterRestore@@, a CombatMagicCaster); fields from this function
struct CombatMagicCasterRestoreSaveView {
    void* vtable;
    void* unk08;
    void* unk10;         // 10
    void* unk18;
    uint32_t unk20;      // 20
    float unk24;         // 24
    void* unk28;         // 28
};

void CombatObjectT_SaveGame_BGSSaveFormBuffer(CombatMagicCasterRestoreSaveView* caster, CasterRestoreSaveBuffer* buffer);  // CombatObject's save

// src: RTTI (slot 3 of CombatMagicCasterRestore's vtable); the function's name is not known. Saves the base object,
// the object at +0x10, the member at +0x20, the float at +0x24 and the form at +0x28.
void CombatMagicCasterRestore_SaveGame(CombatMagicCasterRestoreSaveView* caster, CasterRestoreSaveBuffer* buffer)
{
    CombatObjectT_SaveGame_BGSSaveFormBuffer(caster, buffer);
    CombatObjectT_Save_BGSSaveFormBuffer_CombatFormObject(buffer, caster->unk10);
    AITimeStamp_SaveGame(&caster->unk20, buffer);
    CasterRestoreWrite(buffer, caster->unk24);
    BGSSaveGameBuffer_SaveFormID_TESForm_u_int(buffer, caster->unk28, 0);
}
}   // namespace ns_CombatMagicCasterRestore_SaveGame

// @f4 0x141056610
namespace ns_CombatMagicCasterRestore_LoadGame {
class CasterRestoreLoadBuffer;

class ActorValueInfo : public TESForm {
};

// src: modding community (NiRefObject: vtable, then the reference count at +8; slot 1 deletes the object)
class CasterRestoreCaster {
public:
    virtual void v00();
    virtual void DeleteThis();
    virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06();
    virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void* v22();   // slot 22: the value stored at +0x18
    volatile long refCount;  // 08
};

// src: modding community (NiPointer: holds one reference)
struct CasterRestorePointer {
    CasterRestoreCaster* object;
    CasterRestorePointer& operator=(CasterRestoreCaster* other) throw()
    {
        CasterRestoreCaster* old = object;
        if (old != other) {
            if (other) {
                _InterlockedIncrement(&other->refCount);
            }
            object = other;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }
};

CasterRestoreCaster* CombatObjectT_Load_BGSLoadFormBuffer(CasterRestoreLoadBuffer* buffer);                                     // reads a caster
void BGSLoadGameBuffer_LoadFormID(CasterRestoreLoadBuffer* buffer, uint32_t* formID);                                   // reads a form ID
void BGSLoadGameBuffer_LoadDataEndian(CasterRestoreLoadBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);    // reads raw bytes
TESForm* TESForm_GetFormByNumericID(uint32_t formID);                                                                 // TESForm::GetFormByID (modding-community name)

// src: RTTI (.?AVCombatMagicCasterRestore@@, a CombatMagicCaster); fields from this function
struct CasterRestoreLoadView {
    uint8_t unk00[0x10];
    CasterRestorePointer unk10;   // 10
    void* unk18;                  // 18
    uint8_t unk20[4];             // 20
    uint32_t unk24;               // 24
    ActorValueInfo* unk28;        // 28
};

void CombatObjectT_LoadGame_BGSLoadFormBuffer(CasterRestoreLoadView* caster, CasterRestoreLoadBuffer* buffer);  // the base class's load
void AITimeStamp_LoadGame(void* value, CasterRestoreLoadBuffer* buffer);                    // loads the member at +0x20

// src: RTTI (slot 4 of CombatMagicCasterRestore's vtable); the function's name is not known. Loads the base, the
// caster at +0x10 (and the value its slot 22 gives, at +0x18), the member at +0x20, the field at +0x24 and the
// actor value at +0x28 (read as a form ID).
void CombatMagicCasterRestore_LoadGame(CasterRestoreLoadView* restore, CasterRestoreLoadBuffer* buffer)
{
    CombatObjectT_LoadGame_BGSLoadFormBuffer(restore, buffer);
    restore->unk10 = CombatObjectT_Load_BGSLoadFormBuffer(buffer);
    restore->unk18 = restore->unk10.object->v22();
    AITimeStamp_LoadGame(restore->unk20, buffer);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &restore->unk24, 4, 4);
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(buffer, &formID);
    restore->unk28 = dynamic_cast<ActorValueInfo*>(TESForm_GetFormByNumericID(formID));
}
}   // namespace ns_CombatMagicCasterRestore_LoadGame

// @f4 0x1410566e0
namespace ns_CombatMagicCasterRestore_GetObjectType {
extern uint32_t CombatMagicCasterRestore_GetClassType_local_static_guard, CombatMagicCasterRestore_GetClassType_uiclassType;
extern const char string_914[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterRestore; caches the registered type ID.
uint32_t CombatMagicCasterRestore_GetObjectType() {
    if (!(CombatMagicCasterRestore_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterRestore_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterRestore_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_914);
    }
    return CombatMagicCasterRestore_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterRestore_GetObjectType

// @f4 0x141056940
namespace ns_CombatMagicCasterSummon_GetCategory {
extern float fCombatMagicTacticalDuration_uValue_str;

struct Object
{
    uint8_t pad0[0x10];
    void* field;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int CombatMagicCasterSummon_GetCategory(Object* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->field);
    if (fCombatMagicTacticalDuration_uValue_str > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace ns_CombatMagicCasterSummon_GetCategory

// @f4 0x141056c10
namespace ns_CombatMagicCasterSummon_NotifyStopCast {
struct Arg1;
struct Local10;

struct Arg1
{
	char pad00[0x58];
	unsigned __int64 u58;
};

struct Local10
{
	float f0;
	float f4;
};

extern float AITimer_fTimer;
extern char MagicSummonRestrictionTimerKey[];
void CombatBlackboard_Set_AITimer(unsigned __int64, void*, void*);

void CombatMagicCasterSummon_NotifyStopCast(void*, Arg1* apArg1)
{
	Local10 kLocal10;
	unsigned __int64 v0 = apArg1->u58;
	float v1 = AITimer_fTimer;
	kLocal10.f0 = v1;
	kLocal10.f4 = 30.0f;
	CombatBlackboard_Set_AITimer(v0, MagicSummonRestrictionTimerKey, &kLocal10);
}
}   // namespace ns_CombatMagicCasterSummon_NotifyStopCast

// @f4 0x141056c50
namespace ns_CombatMagicCasterSummon_GetObjectType {
extern uint32_t CombatMagicCasterSummon_GetClassType_local_static_guard, CombatMagicCasterSummon_GetClassType_uiclassType;
extern const char string_915[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterSummon; caches the registered type ID.
uint32_t CombatMagicCasterSummon_GetObjectType() {
    if (!(CombatMagicCasterSummon_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterSummon_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterSummon_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_915);
    }
    return CombatMagicCasterSummon_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterSummon_GetObjectType

// @f4 0x141056cb0
namespace ns_CombatMagicCasterStagger_GetCategory {
extern float fCombatMagicTacticalDuration_uValue_str;

struct Object
{
    uint8_t pad0[0x10];
    void* field;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int CombatMagicCasterStagger_GetCategory(Object* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->field);
    if (fCombatMagicTacticalDuration_uValue_str > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace ns_CombatMagicCasterStagger_GetCategory

// @f4 0x141056cd0
namespace ns_CombatMagicCasterStagger_CheckShouldEquip {
struct TimeRange {
    float start;
    float duration;
};

struct TimerKey;
extern TimerKey MagicStaggerRestrictionTimerKey_2;
extern float AITimer_fTimer;

struct TimerList {
    TimeRange* CombatBlackboard_GetValue_AITimer(TimeRange* out, const TimerKey& key);
};

struct Timed {
    bool CombatController_IsFleeing();
    bool CombatMagicCasterStagger_CheckShouldEquip(void* unused);

    uint8_t unk00[0x58];
    TimerList* timers;
};

// Returns whether the timer has expired.
bool Timed::CombatMagicCasterStagger_CheckShouldEquip(void* unused) {
    if (!CombatController_IsFleeing()) {
        TimeRange range;
        const TimeRange* current = timers->CombatBlackboard_GetValue_AITimer(&range, MagicStaggerRestrictionTimerKey_2);
        if (AITimer_fTimer - current->start >= current->duration) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatMagicCasterStagger_CheckShouldEquip

// @f4 0x141056d20
namespace ns_CombatMagicCasterStagger_CheckStartCast {
class CombatBlackboard;
class CombatController;
class MagicItem;

class AITimer {
public:
    float fStartTime;
    float fTimer;

    bool IsFinished() const;
};

extern float AITimer_fTimer;

inline bool AITimer::IsFinished() const {
    return (AITimer_fTimer - fStartTime) >= fTimer;
}

template <class T>
class CombatBlackboardKey {
public:
    uint32_t uiKey;
};

extern CombatBlackboardKey<AITimer> MagicStaggerRestrictionTimerKey_2;

class CombatBlackboard {
public:
    template <class T>
    T GetValue(const CombatBlackboardKey<T>& arKey) const;
};

class CombatEventSource {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

class CombatController : public CombatEventSource {
public:
    void* pCombatGroup;
    void* pCombatState;
    void* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
};

struct StaggerTargetFilter {
};

extern bool CombatMagicCaster_CheckTargetValid_lambda_f3c0c492(const CombatController* apCombatController,
                          const MagicItem* apMagicItem,
                          const StaggerTargetFilter& arFilter);

class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster();

protected:
    bool CheckCost(const CombatController* apCombatController) const;
    bool CheckAlreadyCast(const CombatController* apCombatController) const;

    uint64_t unk08;
    MagicItem* pMagicItem;
    uint64_t unk18;
};

class CombatMagicCasterStagger : public CombatMagicCaster {
public:
    virtual bool CheckStartCast(const CombatController* apCombatController);
};

// src: PC_PDB_2019 0x141056d20
bool CombatMagicCasterStagger::CheckStartCast(const CombatController* apCombatController) {
    bool bResult = false;
    if (apCombatController->pCombatBlackboard->GetValue(MagicStaggerRestrictionTimerKey_2).IsFinished() &&
        CheckCost(apCombatController) &&
        !CheckAlreadyCast(apCombatController)) {
        if (CombatMagicCaster_CheckTargetValid_lambda_f3c0c492(apCombatController, pMagicItem, StaggerTargetFilter())) {
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_CombatMagicCasterStagger_CheckStartCast

// @f4 0x141056dd0
namespace ns_CombatMagicCasterStagger_CheckStopCast {
// The engine's type-cast helper: the address of a type-id field is resolved to
// an intrusive reference-counted object, which is written through out.
// src: RTTI (call site and type-id layout)
extern void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const uint32_t* typeId, struct CountedObject** out);

// The counted part of an engine object.  Its second virtual slot releases the
// object when the low ten bits of the count reach zero.  src: RTTI (vtable)
struct RefCounted
{
    virtual void slot00() {}
    virtual void release() {}
    volatile long refCount; // +0x08
};

// An engine object with the counted header embedded at +0x20.  src: RTTI
struct CountedObject
{
    uint64_t unk00, unk08, unk10, unk18;
    RefCounted header; // +0x20
    uint8_t pad[0x104];
    uint32_t flags;
};

// The descriptor returned by the caster lookup.  src: reasoned name
struct CasterLookup
{
    CountedObject* object; // +0x00
    uint32_t typeId;       // +0x08
};

// The lookup output the virtual call fills.  src: reasoned name
struct LookupOutput
{
    uint64_t value;
};

// Locals grouped for the lookup.  src: reasoned name
struct CallLocals
{
    CountedObject* counted; // +0x00
    CountedObject* target;  // +0x08
    LookupOutput output;    // +0x10
};

// The virtual table of the caster.  src: RTTI
struct CasterVTable
{
    void (*vf00)(void*);
    void (*vf01)(void*);
    void (*vf02)(void*);
    void (*vf03)(void*);
    void (*vf04)(void*);
    void (*vf05)(void*);
    void (*vf06)(void*);
    void (*vf07)(void*);
    void (*vf08)(void*);
    void (*vf09)(void*);
    CasterLookup* (*getLookup)(void* self, LookupOutput* out, void* arg); // +0x50
};

// A magic caster whose first word is its virtual table.  src: reasoned name
struct MagicCaster
{
    CasterVTable* vtable;
};

// CombatMagicCasterStagger, virtual function slot 7.  src: RTTI + owner
bool CombatMagicCasterStagger_IsStaggered(MagicCaster* self, void* arg)
{
    CallLocals locals;
    bool result = false;
    CasterLookup* lookup = self->vtable->getLookup(self, &locals.output, arg);

    locals.counted = nullptr;
    uint32_t typeId = lookup->typeId;
    if (typeId != 0)
    {
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&lookup->typeId, &locals.counted);
        locals.target = locals.counted;
    }
    else
    {
        locals.target = lookup->object;
    }

    if (locals.target == nullptr || ((uint8_t)(locals.target->flags >> 9) & 1))
        result = true;

    if (locals.counted != nullptr)
    {
        RefCounted* header = &locals.counted->header;
        long remaining = _InterlockedDecrement(&header->refCount);
        if ((remaining & 0x3ff) == 0)
            header->release();
    }
    return result;
}
}   // namespace ns_CombatMagicCasterStagger_CheckStopCast

// @f4 0x141056e60
namespace ns_CombatMagicCasterStagger_NotifyStopCast {
float BSRandom_Float(float minimum, float maximum);
void CombatBlackboard_Set_AITimer(void* graph, const void* variable, const float* values);

extern float fCombatMagicStaggerRestrictTimeMin_uValue_str;
extern float fCombatMagicStaggerRestrictTimeMax_uValue_str;
extern float AITimer_fTimer;
extern char MagicStaggerRestrictionTimerKey_2;

struct CombatActorState {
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
    void* graph;
};

// The stagger reaction of a combat magic caster.  src: RTTI
class CombatMagicCasterStagger {
public:
    void NotifyStopCast(CombatActorState* state);
};

// Picks a random stagger strength and sends it with the fixed direction to the actor's graph.
void CombatMagicCasterStagger::NotifyStopCast(CombatActorState* state) {
    float strength = BSRandom_Float(fCombatMagicStaggerRestrictTimeMin_uValue_str, fCombatMagicStaggerRestrictTimeMax_uValue_str);
    float values[2] = { AITimer_fTimer, strength };
    CombatBlackboard_Set_AITimer(state->graph, &MagicStaggerRestrictionTimerKey_2, values);
}
}   // namespace ns_CombatMagicCasterStagger_NotifyStopCast

// @f4 0x141056ec0
namespace ns_CombatMagicCasterStagger_GetObjectType {
extern uint32_t CombatMagicCasterStagger_GetClassType_local_static_guard, CombatMagicCasterStagger_GetClassType_uiclassType;
extern const char string_916[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterStagger; caches the registered type ID.
uint32_t CombatMagicCasterStagger_GetObjectType() {
    if (!(CombatMagicCasterStagger_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterStagger_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterStagger_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_916);
    }
    return CombatMagicCasterStagger_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterStagger_GetObjectType

// @f4 0x141056f00
namespace ns_CombatMagicCasterDisarm_GetCategory_void {
class CombatMagicCasterDisarm;

unsigned int CombatMagicCasterDisarm_GetCategory_void(const CombatMagicCasterDisarm*)
{
    return 0x4u;
}
}   // namespace ns_CombatMagicCasterDisarm_GetCategory_void

// @f4 0x141056f10
namespace ns_CombatMagicCasterDisarm_CheckShouldEquip {
class HandleManager;
class BSHandleRefObject : public NiRefObject {
public:
  void Release() throw() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}

  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    if (ptr != value) {
      T *old = ptr;
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
  const unsigned *Raw() const { return &this->value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
};
class Actor : public TESObjectREFR {
public:
  bool CanBeDisarmed() const throw();
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  // @f4-second-body 0x140023870
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

extern float AITimer_fTimer;
class AITimer {
public:
  float fStartTime, fTargetTime;
  bool IsExpired() const throw() {
    return AITimer_fTimer - fStartTime >= fTargetTime;
  }
};
template <class T> class CombatBlackboardKey;
class CombatBlackboard {
public:
  template <class T>
  T GetValue(const CombatBlackboardKey<T> &arKey) const throw();
};
extern const CombatBlackboardKey<AITimer> MagicDisarmRestrictionTimerKey;

struct CombatInventory {
  char inventoryState[0x1c4];
  float fEffectiveDistanceMin;
};
extern float CombatUtilities_CalculateItemAttackRange(Actor *, TESObjectREFR *) throw();
extern float fCombatMagicDisarmDistance_uValue_str;
class CombatController {
public:
  char state[0x50];
  CombatInventory *pCombatInventory;
  CombatBlackboard *pBlackboard; // 58
  char state2[0x8];
  unsigned hAttacker, hTarget; // 68
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget; // 178
  ActorSource Attacker() const throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
  ActorSource Target() const throw() {
    return ActorSource(spCachedTarget, ActorHandle(hTarget));
  }
  bool IsFleeing() const throw();
};

class MagicItem {
public:
  struct Methods {
    void *magicItemMethods[107];
    int (*GetDelivery)(const MagicItem *) throw();
  } *methods;
  int GetDelivery() const throw() { return methods->GetDelivery(this); }
};
class CombatInventoryItemMagic {
public:
  struct Methods {
    void *inventoryItemMethods[22];
    MagicItem *(*GetMagicItem)(const CombatInventoryItemMagic *) throw();
  } *methods;
  MagicItem *GetMagicItem() const throw() {
    return methods->GetMagicItem(this);
  }
};

class CombatMagicCaster {
protected:
  static bool CheckCost(const CombatController *apCombatController,
                        const CombatInventoryItemMagic *apMagicItem) throw();
  static bool
  CheckTargetValid(const CombatController *apCombatController, Actor *apTarget,
                   const CombatInventoryItemMagic *apMagicItem) throw();
};
class CombatMagicCasterDisarm : public CombatMagicCaster {
public:
  static bool
  CheckShouldEquip(const CombatController *apCombatController,
                   const CombatInventoryItemMagic *apMagicItem) throw();
};

// src: PC_PDB_2019 0x141056f10
bool CombatMagicCasterDisarm::CheckShouldEquip(
    const CombatController *apCombatController,
    const CombatInventoryItemMagic *apMagicItem) throw() {
  bool result = false;
  if (!apCombatController->IsFleeing() &&
      apCombatController->pBlackboard->GetValue(MagicDisarmRestrictionTimerKey).IsExpired()) {
    ActorSource target = apMagicItem->GetMagicItem()->GetDelivery() == 0
                             ? apCombatController->Attacker()
                             : apCombatController->Target();
    ActorRef sptarget(target);
    if (sptarget.actor && sptarget.actor->CanBeDisarmed()) {
      ActorRef spattacker(apCombatController->Attacker());
      if (CheckCost(apCombatController, apMagicItem) &&
          CheckTargetValid(apCombatController, sptarget.actor, apMagicItem)) {
        float range = CombatUtilities_CalculateItemAttackRange(sptarget.actor, spattacker.actor);
        if (range + fCombatMagicDisarmDistance_uValue_str >
            apCombatController->pCombatInventory->fEffectiveDistanceMin)
          result = true;
      }
    }
  }
  return result;
}
}   // namespace ns_CombatMagicCasterDisarm_CheckShouldEquip

// @f4 0x1410573d0
namespace ns_CombatMagicCasterDisarm_NotifyStopCast {
extern float AITimer_fTimer;
extern float fCombatMagicDisarmRestrictTime_uValue_str;
extern char MagicDisarmRestrictionTimerKey;

struct DisarmSource { char pad[0x58]; void* caster; };

// Applies a disarm effect to the caster held by the source object.
void CombatBlackboard_Set_AITimer(void* caster, const char* keyword, float* values);

void CombatMagicCasterDisarm_NotifyStopCast(void* /*self*/, DisarmSource* source)
{
    float values[2] = { AITimer_fTimer, fCombatMagicDisarmRestrictTime_uValue_str };
    CombatBlackboard_Set_AITimer(source->caster, &MagicDisarmRestrictionTimerKey, values);
}
}   // namespace ns_CombatMagicCasterDisarm_NotifyStopCast

// @f4 0x141057410
namespace ns_CombatMagicCasterDisarm_GetObjectType {
uint32_t CombatObjectBase_GenerateClassType(const char* name);

extern uint32_t CombatMagicCasterDisarm_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterDisarm_GetClassType_local_static_guard;

// Returns the type id of the combat disarm behaviour, looked up by name on first use.
uint32_t CombatMagicCasterDisarm_GetObjectType()
{
    if (!(CombatMagicCasterDisarm_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterDisarm_GetClassType_local_static_guard |= 1;
        CombatMagicCasterDisarm_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterDisarm");
    }
    return CombatMagicCasterDisarm_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterDisarm_GetObjectType

// @f4 0x141057470
namespace ns_CombatMagicCasterCloak_GetCategory {
extern float fCombatMagicTacticalDuration_uValue_str;

struct Object
{
    uint8_t pad0[0x10];
    void* field;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int CombatMagicCasterCloak_GetCategory(Object* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->field);
    if (fCombatMagicTacticalDuration_uValue_str > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace ns_CombatMagicCasterCloak_GetCategory

// @f4 0x141057910
namespace ns_CombatMagicCasterCloak_CheckStopCast {
extern float fCombatMagicCloakDistanceMax_uValue_str;
extern float fMagicUnitsPerFoot_uValue_str;

struct EffectItem
{
    float GetMagnitude() const;
};

struct MagicItemObject
{
    char pad[0x38];
    EffectItem* pEffect;
};

struct CombatInventory
{
    char pad[0x1c4];
    float fEffectiveDistanceMin;
};

struct CombatController
{
    char pad[0x50];
    CombatInventory* pCombatInventory;
};

struct MagicItemHandle
{
    MagicItemObject* m_pObject;
    MagicItemObject* operator->() const { return m_pObject; }
};

struct CombatMagicCasterCloak
{
    virtual bool CheckStopCast(CombatController const* apCombatController);
    char pad[8];
    MagicItemHandle spMagicItem;
};

// src: PC_PDB_2019 0x141057910
bool CombatMagicCasterCloak::CheckStopCast(CombatController const* apCombatController)
{
    float factor = fMagicUnitsPerFoot_uValue_str;
    bool bResult = false;
    EffectItem* pEffect = spMagicItem->pEffect;
    float magnitude = pEffect->GetMagnitude();
    float scaled = magnitude * factor;
    float sum = fCombatMagicCloakDistanceMax_uValue_str + scaled;
    if (!(sum >= apCombatController->pCombatInventory->fEffectiveDistanceMin))
        bResult = true;
    return bResult;
}
}   // namespace ns_CombatMagicCasterCloak_CheckStopCast

// @f4 0x141057980
namespace ns_CombatMagicCasterCloak_GetObjectType {
extern uint32_t CombatMagicCasterCloak_GetClassType_local_static_guard, CombatMagicCasterCloak_GetClassType_uiclassType;
extern const char string_918[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterCloak; caches the registered type ID.
uint32_t CombatMagicCasterCloak_GetObjectType() {
    if (!(CombatMagicCasterCloak_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterCloak_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterCloak_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_918);
    }
    return CombatMagicCasterCloak_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterCloak_GetObjectType

// @f4 0x1410579c0
namespace ns_CombatMagicCasterLight_GetCategory_void {
class CombatMagicCasterLight;

unsigned int CombatMagicCasterLight_GetCategory_void(const CombatMagicCasterLight*)
{
    return 0x4u;
}
}   // namespace ns_CombatMagicCasterLight_GetCategory_void

// @f4 0x1410579d0
namespace ns_CombatMagicCasterLight_CheckShouldEquip {
// CombatMagicCasterTargetEffect::CheckShouldEquip  // src: PC_PDB_2019 0x1410579d0

class Actor;
class MagicItem;
class CombatController;
class CombatInventoryItemMagic;

extern unsigned char BSUntypedPointerHandle_21_5_hNull[];  // the invalid handle value

// src: PDB 1.10.155
template <unsigned int INDEX_BITS = 21, unsigned int FLAG_BITS = 3>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle()
    {
        iBits = *reinterpret_cast<const unsigned int *>(BSUntypedPointerHandle_21_5_hNull);
    }

    BSUntypedPointerHandle(const BSUntypedPointerHandle &a_rhs) : iBits(a_rhs.iBits) {}

    unsigned int iBits;  // 0x00
};

// src: PDB 1.10.155
class HandleManager
{
};

// src: PDB 1.10.155
template <class T, class Handle = BSUntypedPointerHandle<21, 3> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const Handle &a_rhs) : Handle(a_rhs) {}
};

// src: PDB 1.10.155
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer &a_rhs) : m_pObject(a_rhs.m_pObject) {}

    T *m_pObject;  // 0x00
};

class CombatHandlePtr;

// src: PDB 1.10.155
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 3> > &a_handle,
                                NiPointer<T> &a_spObject);
};

// src: PDB 1.10.155
class BSHandleRefObject
{
public:
    virtual void slot0();
    virtual void DeleteThis();

    unsigned int m_uiRefCount;  // 0x08

    void DecRefHandle()  // src: F4SE
    {
        if ((_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155
class Actor
{
public:
    unsigned char pad00[0x20];          // 0x00
    BSHandleRefObject handleRefObject;  // 0x20
};

// src: PDB 1.10.155
struct MagicItemVtbl
{
    unsigned char pad00[0x358];                      // 0x00
    int(__fastcall *GetDelivery)(const MagicItem *);  // 0x358
};

// src: PDB 1.10.155
class MagicItem
{
public:
    MagicItemVtbl *vtable;  // 0x00
};

// src: reasoned
struct InventoryItemMagicVtbl
{
    unsigned char pad00[0xb0];                                              // 0x00
    MagicItem *(__fastcall *GetMagic)(const CombatInventoryItemMagic *);    // 0xb0
};

// src: PDB 1.10.155
class CombatInventoryItemMagic
{
public:
    InventoryItemMagicVtbl *vtable;  // 0x00
};

// src: PDB 1.10.155
class CombatController
{
public:
    unsigned char pad00[0x68];           // 0x00
    BSUntypedPointerHandle<> hAttacker;  // 0x68
    BSUntypedPointerHandle<> hTarget;    // 0x6c
    unsigned char pad70[0x108];          // 0x70
    NiPointer<Actor> spCachedAttacker;   // 0x178
    NiPointer<Actor> spCachedTarget;     // 0x180

    bool IsSearching() const;
    bool IsFleeing() const;
};

// src: PDB 1.10.155
class CombatMagicCaster
{
public:
    static bool CheckCost(const CombatController *apCombatController,
                          const CombatInventoryItemMagic *apMagicItem);
    static bool CheckAlreadyCast(Actor *apActor, const MagicItem *apMagicItem);
    static bool CheckTargetValid(const CombatController *apCombatController, Actor *apActor,
                                 const CombatInventoryItemMagic *apMagicItem);
};

// A handle together with the cached pointer it stands for.
// src: reasoned
class CombatHandleSource
{
public:
    CombatHandleSource(Actor *apObject, BSPointerHandle<Actor> a_handle)
        : pObject(apObject),
          hHandle(apObject != nullptr
                      ? *reinterpret_cast<const BSPointerHandle<Actor> *>(BSUntypedPointerHandle_21_5_hNull)
                      : a_handle)
    {
    }

    Actor *pObject;                  // 0x00
    BSPointerHandle<Actor> hHandle;  // 0x08
};

// A handle that has been turned into a smart pointer.
// src: reasoned
class CombatHandlePtr
{
public:
    NiPointer<Actor> spObject;  // 0x00
    Actor *pObject;             // 0x08
};

// src: PDB 1.10.155
class CombatMagicCasterTargetEffect : public CombatMagicCaster
{
public:
    static bool CheckShouldEquip(const CombatController *apCombatController,
                                 const CombatInventoryItemMagic *apMagicItem);
};

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const BSPointerHandle<Actor> &a_handle, NiPointer<Actor> &a_spObject) throw();
bool CombatMagicCaster_CheckCost_CombatController_CombatInventoryItemMagic(const CombatController *apController, const CombatInventoryItemMagic *apItem) throw();
bool CombatMagicCaster_CheckAlreadyCast_Actor_MagicItem(Actor *apActor, const MagicItem *apMagicItem) throw();
bool CombatMagicCaster_CheckTargetValid_CombatController_Actor_CombatInventoryItemMagic(const CombatController *apController, Actor *apActor, const CombatInventoryItemMagic *apItem) throw();

bool Actor_CalculateDarkEnoughForTorch(Actor *apActor) throw();

class CombatMagicCasterLight
{
public:
    static bool CheckShouldEquip(const CombatController *apCombatController,
                                 const CombatInventoryItemMagic *apMagicItem);
};


// src: PC_PDB_2019 0x1410579d0
bool CombatMagicCasterLight::CheckShouldEquip(const CombatController *apCombatController,
                                             const CombatInventoryItemMagic *apMagicItem)
{
    bool bShouldEquip = false;
    if (apCombatController->IsSearching() && !apCombatController->IsFleeing())
    {
        CombatHandleSource source(apCombatController->spCachedAttacker.m_pObject,
                                  apCombatController->hAttacker);
        Actor *pResolved = nullptr;
        Actor *pActor = source.pObject;
        CombatHandlePtr sptarget;
        sptarget.spObject.m_pObject = nullptr;

        if (source.hHandle.iBits != 0)
        {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.hHandle, sptarget.spObject);
            pResolved = sptarget.spObject.m_pObject;
            pActor = sptarget.spObject.m_pObject ? pResolved : nullptr;
            sptarget.pObject = pActor;
        }
        else
        {
            sptarget.pObject = pActor;
        }

        if (CombatMagicCaster_CheckCost_CombatController_CombatInventoryItemMagic(apCombatController, apMagicItem))
        {
            MagicItem *pMagic = apMagicItem->vtable->GetMagic(apMagicItem);
            if (!CombatMagicCaster_CheckAlreadyCast_Actor_MagicItem(pActor, pMagic))
            {
                if (Actor_CalculateDarkEnoughForTorch(pActor))
                    bShouldEquip = true;
            }
        }

        if (pResolved != nullptr)
            pResolved->handleRefObject.DecRefHandle();
    }
    return bShouldEquip;
}
}   // namespace ns_CombatMagicCasterLight_CheckShouldEquip

// @f4 0x141057af0
namespace ns_CombatMagicCasterLight_CheckStartCast {
// The object these tests run on (nothing of its layout is read here).
struct CheckedObject
{
	bool CombatMagicCaster_CheckCost_CombatController(void* a_target);
	bool CombatMagicCaster_CheckAlreadyCast_CombatController(void* a_target);

	bool CombatMagicCasterLight_CheckStartCast(void* a_target);
};

// True when CombatMagicCaster_CheckCost_CombatController passes for the target and CombatMagicCaster_CheckAlreadyCast_CombatController fails for the target.
bool CheckedObject::CombatMagicCasterLight_CheckStartCast(void* a_target)
{
	bool result = false;
	if (CombatMagicCaster_CheckCost_CombatController(a_target)) {
		if (!CombatMagicCaster_CheckAlreadyCast_CombatController(a_target)) {
			result = true;
		}
	}
	return result;
}
}   // namespace ns_CombatMagicCasterLight_CheckStartCast

// @f4 0x141057b60
namespace ns_CombatMagicCasterLight_CheckStopCast {
uint8_t CombatController_IsSearching(void*);

bool CombatMagicCasterLight_CheckStopCast(void*, void* object)
{
    return CombatController_IsSearching(object) == 0;
}
}   // namespace ns_CombatMagicCasterLight_CheckStopCast

// @f4 0x141057b80
namespace ns_CombatMagicCasterLight_GetObjectType {
extern uint32_t CombatMagicCasterLight_GetClassType_local_static_guard, CombatMagicCasterLight_GetClassType_uiclassType;
extern const char string_919[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterLight; caches the registered type ID.
uint32_t CombatMagicCasterLight_GetObjectType() {
    if (!(CombatMagicCasterLight_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterLight_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterLight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_919);
    }
    return CombatMagicCasterLight_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterLight_GetObjectType

// @f4 0x141057be0
namespace ns_CombatMagicCasterInvisibility_GetCategory {
extern float fCombatMagicTacticalDuration_uValue_str;

struct Object
{
    uint8_t pad0[0x10];
    void* field;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int CombatMagicCasterInvisibility_GetCategory(Object* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->field);
    if (fCombatMagicTacticalDuration_uValue_str > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace ns_CombatMagicCasterInvisibility_GetCategory

// @f4 0x141057d30
namespace ns_CombatMagicCasterInvisibility_CheckStartCast {
// The object these tests run on (nothing of its layout is read here).
struct CheckedObject
{
	bool CombatMagicCaster_CheckCost_CombatController(void* a_target);
	bool CombatMagicCaster_CheckAlreadyCast_CombatController(void* a_target);

	bool CombatMagicCasterInvisibility_CheckStartCast(void* a_target);
};

// True when CombatMagicCaster_CheckCost_CombatController passes for the target and CombatMagicCaster_CheckAlreadyCast_CombatController fails for the target.
bool CheckedObject::CombatMagicCasterInvisibility_CheckStartCast(void* a_target)
{
	bool result = false;
	if (CombatMagicCaster_CheckCost_CombatController(a_target)) {
		if (!CombatMagicCaster_CheckAlreadyCast_CombatController(a_target)) {
			result = true;
		}
	}
	return result;
}
}   // namespace ns_CombatMagicCasterInvisibility_CheckStartCast

// @f4 0x141057da0
namespace ns_CombatMagicCasterInvisibility_GetObjectType {
extern uint32_t CombatMagicCasterInvisibility_GetClassType_local_static_guard, CombatMagicCasterInvisibility_GetClassType_uiclassType;
extern const char string_920[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterInvisibility; caches the registered type ID.
uint32_t CombatMagicCasterInvisibility_GetObjectType() {
    if (!(CombatMagicCasterInvisibility_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterInvisibility_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterInvisibility_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_920);
    }
    return CombatMagicCasterInvisibility_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterInvisibility_GetObjectType

// @f4 0x141057e00
namespace ns_CombatMagicCasterChameleon_GetCategory {
extern float fCombatMagicTacticalDuration_uValue_str;

struct Object
{
    uint8_t pad0[0x10];
    void* field;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int CombatMagicCasterChameleon_GetCategory(Object* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->field);
    if (fCombatMagicTacticalDuration_uValue_str > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace ns_CombatMagicCasterChameleon_GetCategory

// @f4 0x141057f10
namespace ns_CombatMagicCasterChameleon_CheckStartCast {
// The object these tests run on (nothing of its layout is read here).
struct CheckedObject
{
	bool CombatMagicCaster_CheckCost_CombatController(void* a_target);
	bool CombatMagicCaster_CheckAlreadyCast_CombatController(void* a_target);

	bool CombatMagicCasterChameleon_CheckStartCast(void* a_target);
};

// True when CombatMagicCaster_CheckCost_CombatController passes for the target and CombatMagicCaster_CheckAlreadyCast_CombatController fails for the target.
bool CheckedObject::CombatMagicCasterChameleon_CheckStartCast(void* a_target)
{
	bool result = false;
	if (CombatMagicCaster_CheckCost_CombatController(a_target)) {
		if (!CombatMagicCaster_CheckAlreadyCast_CombatController(a_target)) {
			result = true;
		}
	}
	return result;
}
}   // namespace ns_CombatMagicCasterChameleon_CheckStartCast

// @f4 0x141057f80
namespace ns_CombatMagicCasterChameleon_GetObjectType {
extern uint32_t CombatMagicCasterChameleon_GetClassType_local_static_guard, CombatMagicCasterChameleon_GetClassType_uiclassType;
extern const char string_921[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterChameleon; caches the registered type ID.
uint32_t CombatMagicCasterChameleon_GetObjectType() {
    if (!(CombatMagicCasterChameleon_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterChameleon_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterChameleon_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_921);
    }
    return CombatMagicCasterChameleon_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterChameleon_GetObjectType

// @f4 0x141057fe0
namespace ns_CombatMagicCasterBoundItem_GetCategory {
extern float fCombatMagicTacticalDuration_uValue_str;

struct Object
{
    uint8_t pad0[0x10];
    void* field;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int CombatMagicCasterBoundItem_GetCategory(Object* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->field);
    if (fCombatMagicTacticalDuration_uValue_str > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace ns_CombatMagicCasterBoundItem_GetCategory

// @f4 0x141058000
namespace ns_CombatMagicCasterBoundItem_CheckShouldEquip {
class CombatController;
class CombatGroup;
class CombatState;
class CombatInventory;
class CombatBlackboard;
class CombatBehaviorController;
class CombatInventoryItemMagic;
class CombatAimController;
class CombatViewController;
class CombatArea;
class CombatTargetSelector;
class CombatObject;
class TESCombatStyle;
class MagicItem;
class TESAmmo;
class HandleManager;

// src: modding community, handle-managed reference counting on world references
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: modding community for the form type and weapon ammunition
class TESForm {
public:
    enum FormType : uint8_t {
        Weapon = 0x2b
    };

    virtual ~TESForm();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};

// src: RTTI and modding community, the handle reference-counting base
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

// src: PC_PDB_2019 0x140023870
template <class T>
class NiPointer {
public:
    NiPointer() : ptr(nullptr) {}

    void Release()
    {
        if (ptr)
            ptr->DecRefCount();
    }

    T* ptr;
};

// src: PC_PDB_2019 0x140023870
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() : handle() {}
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

    Handle handle;

    bool HasValue() const { return handle.value != 0; }
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& result);
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;
extern const float fCombatBoundWeaponDPSBonus_uValue_str;
extern const float fCombatMagicBoundItemDistance_uValue_str;

// src: PC_PDB_2019 0x140898120 and 0x1408aab30
struct CombatTargetPtrProxy {
    CombatTargetPtrProxy(Actor* cached, const BSPointerHandle<Actor>& targetHandle)
        : cachedActor(cached), handle(targetHandle)
    {}

    Actor* cachedActor;
    BSPointerHandle<Actor> handle;
};

struct CombatTargetPtr {
    explicit CombatTargetPtr(const CombatTargetPtrProxy& actorHandle)
    {
        if (actorHandle.handle.HasValue()) {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(actorHandle.handle, ownedActor);
            actor = ownedActor.ptr;
        } else {
            actor = actorHandle.cachedActor;
        }
    }

    Actor* get() const { return actor; }

    NiPointer<Actor> ownedActor;
    Actor* actor;
};

// src: PC_PDB_2019 0x141058000
class CombatController {
public:
    bool IsFleeing() const;
    bool IsTargetReachable(float range) const;

    CombatTargetPtrProxy GetAttackerHandle() const
    {
        const BSPointerHandle<Actor> attackerHandle = hAttacker;
        Actor* cachedAttacker = spCachedAttacker.ptr;
        const BSPointerHandle<Actor>& handle = cachedAttacker ? BSUntypedPointerHandle_21_5_hNull : attackerHandle;
        return CombatTargetPtrProxy(cachedAttacker, handle);
    }

    std::aligned_storage<0x40, 8>::type combatEventSource;
    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    int eCurrentStance;
    int eDesiredStance;
    TESCombatStyle* pCurrentCombatStyle;
    std::aligned_storage<8, 4>::type UpdateTimer;
    float fLowMovementDelta;
    std::aligned_storage<24, 8>::type AimControllerArray;
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    std::aligned_storage<24, 8>::type ViewControllerArray;
    CombatViewController* pActiveViewController;
    std::aligned_storage<24, 8>::type CombatAreaArray;
    CombatArea* pActiveCombatArea;
    std::aligned_storage<24, 8>::type TargetSelectorArray;
    CombatTargetSelector* spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    std::aligned_storage<24, 8>::type CombatObjectArray;
    std::aligned_storage<48, 8>::type BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
};

class TESObjectWEAP : public TESForm {
public:
    std::aligned_storage<0x1e0, 8>::type weaponComponents;
    TESAmmo* ammo;
};

// src: PC_PDB_2019 0x1402f7b50 and reasoned reference counting
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    long refCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* form, TBO_InstanceData* data = nullptr);

    void Release()
    {
        TBO_InstanceData* data = instanceData;
        if (data && _InterlockedDecrement(&data->refCount) == 0)
            delete data;
    }

    TESForm* object;
    TBO_InstanceData* instanceData;
};

// src: reasoned name for the form associated with the bound-item effect
class EffectSetting {
public:
    std::aligned_storage<0x78, 8>::type effectProperties;
    TESForm* associatedForm;
};

class EffectItem {
public:
    float magnitude;
    uint32_t area;
    uint32_t duration;
    float rawCost;
    EffectSetting* effectSetting;
};

// src: PC_PDB_2019 0x141058000 and reasoned name for the virtual magic accessor
class CombatInventoryItem {
public:
    enum CATEGORY {
        Weapon
    };

    virtual ~CombatInventoryItem();

    // The remaining base-class virtual slots have yet to be identified.
    virtual void UnidentifiedSlot01();
    virtual void UnidentifiedSlot02();
    virtual void UnidentifiedSlot03();
    virtual void UnidentifiedSlot04();
    virtual void UnidentifiedSlot05();
    virtual void UnidentifiedSlot06();
    virtual void UnidentifiedSlot07();
    virtual void UnidentifiedSlot08();
    virtual void UnidentifiedSlot09();
    virtual void UnidentifiedSlot10();
    virtual void UnidentifiedSlot11();
    virtual void UnidentifiedSlot12();
    virtual void UnidentifiedSlot13();
    virtual void UnidentifiedSlot14();
    virtual void UnidentifiedSlot15();
    virtual void UnidentifiedSlot16();
    virtual void UnidentifiedSlot17();
    virtual void UnidentifiedSlot18();
    virtual void UnidentifiedSlot19();
    virtual void UnidentifiedSlot20();

    std::aligned_storage<0x30, 8>::type inventoryItemState;
};

class CombatInventoryItemMagic : public CombatInventoryItem {
public:
    virtual void UnidentifiedMagicSlot();
    virtual const MagicItem* GetMagicItem() const;

    EffectItem* pEffect;
};

// src: PC_PDB_2019 0x14103f730, with a reasoned name for the range threshold
class CombatInventory {
public:
    float GetMaximumScore(CombatInventoryItem::CATEGORY category) const;
    float CalculateItemScore(const BGSObjectInstance& instance, TESForm* ammo) const;

    std::aligned_storage<0x1c4, 4>::type inventoryState;
    float fMinimumWeaponRange;
};

class CombatUtilities {
public:
    static float CalculateItemMaxRange(Actor* actor, const BGSObjectInstance& instance, TESForm* ammo);
};

class CombatMagicCaster {
protected:
    static bool CheckCost(const CombatController* controller, const CombatInventoryItemMagic* item);
    static bool CheckAlreadyCast(Actor* actor, const MagicItem* magic);
    static bool CheckTargetValid(const CombatController* controller, Actor* actor, const CombatInventoryItemMagic* item);
};

class CombatMagicCasterBoundItem : public CombatMagicCaster {
public:
    static bool CheckShouldEquip(const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem);
};

// src: PC_PDB_2019 0x141058000
bool CombatMagicCasterBoundItem::CheckShouldEquip(
    const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem)
{
    bool shouldEquip = false;
    if (!apCombatController->IsFleeing() && CheckCost(apCombatController, apMagicItem)) {
        CombatTargetPtr spattacker(apCombatController->GetAttackerHandle());
        Actor* attacker = spattacker.get();
        if (!CheckAlreadyCast(attacker, apMagicItem->GetMagicItem())
            && CheckTargetValid(apCombatController, attacker, apMagicItem)) {
            TESForm* form = apMagicItem->pEffect->effectSetting->associatedForm;
            if (form) {
                const CombatInventory* inventory = apCombatController->pCombatInventory;
                TESForm* ammo = nullptr;
                if (form->formType == TESForm::Weapon)
                    ammo = reinterpret_cast<TESForm*>(static_cast<TESObjectWEAP*>(form)->ammo);

                float score;
                {
                    BGSObjectInstance instance(form);
                    score = apCombatController->pCombatInventory->CalculateItemScore(instance, ammo);
                    if (instance.instanceData) {
                        instance.Release();
                        attacker = spattacker.get();
                    }
                }
                if (score - fCombatBoundWeaponDPSBonus_uValue_str > apCombatController->pCombatInventory->GetMaximumScore(CombatInventoryItem::Weapon)) {
                    float range;
                    {
                        BGSObjectInstance instance(form);
                        range = CombatUtilities::CalculateItemMaxRange(attacker, instance, ammo);
                        instance.Release();
                    }
                    if (fCombatMagicBoundItemDistance_uValue_str + range > inventory->fMinimumWeaponRange
                        && apCombatController->IsTargetReachable(range))
                        shouldEquip = true;
                }
            }
        }
        spattacker.ownedActor.Release();
    }
    return shouldEquip;
}
}   // namespace ns_CombatMagicCasterBoundItem_CheckShouldEquip

// @f4 0x141058340
namespace ns_CombatMagicCasterBoundItem_GetObjectType {
extern uint32_t CombatMagicCasterBoundItem_GetClassType_local_static_guard, CombatMagicCasterBoundItem_GetClassType_uiclassType;
extern const char string_922[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterBoundItem; caches the registered type ID.
uint32_t CombatMagicCasterBoundItem_GetObjectType() {
    if (!(CombatMagicCasterBoundItem_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterBoundItem_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterBoundItem_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_922);
    }
    return CombatMagicCasterBoundItem_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterBoundItem_GetObjectType

// @f4 0x1410583a0
namespace ns_CombatMagicCasterArmor_GetCategory {
extern float fCombatMagicTacticalDuration_uValue_str;

struct Object
{
    uint8_t pad0[0x10];
    void* field;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int CombatMagicCasterArmor_GetCategory(Object* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->field);
    if (fCombatMagicTacticalDuration_uValue_str > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace ns_CombatMagicCasterArmor_GetCategory

// @f4 0x1410583c0
namespace ns_CombatMagicCasterArmor_CheckShouldEquip {
class TESObjectCELL;

class BSFixedString;

class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}

  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
  const unsigned *Raw() const { return &this->value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
};
class Actor : public TESObjectREFR {
public:
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ObjectManager;

class CombatInventory {
public:
  char itemAndRangeState[0x1c4];
  float fEffectiveDistanceMin;
};
class CombatController {
public:
  char state[0x50];
  CombatInventory *pCombatInventory;
  char state2[0x10];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() const throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
  ActorSource Target() const throw() {
    return ActorSource(spCachedTarget, ActorHandle(hTarget));
  }
  bool IsFleeing() const throw();
};
class MagicItem;
class CombatInventoryItemMagic {
public:
  struct Methods {
    void *inventoryItemMethods[22];
    MagicItem *(*GetMagicItem)(const CombatInventoryItemMagic *) throw();
  } *methods;
  char itemData[0x38];
  float fDuration;
  MagicItem *GetMagicItem() const throw() { return methods->GetMagicItem(this); }
};
class CombatUtilities {
public:
  static float CalculatePhysicalAttackRange(Actor *apAttacker,
                                            TESObjectREFR *apTarget) throw();
};
extern float CombatUtilities_CalculatePhysicalAttackRange(Actor *apAttacker, TESObjectREFR *apTarget) throw();
extern float fCombatMagicTacticalDuration_uValue_str, fCombatMagicArmorDistanceMin_uValue_str;
class CombatMagicCaster {
protected:
  static bool CheckCost(const CombatController *apCombatController,
                        const CombatInventoryItemMagic *apMagicItem) throw();
  static bool CheckAlreadyCast(Actor *apTarget, const MagicItem *apMagic) throw();
};
class CombatMagicCasterArmor : public CombatMagicCaster {
public:
  static bool CheckShouldEquip(const CombatController *apCombatController,
                               const CombatInventoryItemMagic *apMagicItem) throw();
};
// src: PC_PDB_2019 0x1410583c0
bool CombatMagicCasterArmor::CheckShouldEquip(
    const CombatController *apCombatController,
    const CombatInventoryItemMagic *apMagicItem) throw() {
  bool result = false;
  if (!apCombatController->IsFleeing()) {
    ActorRef spattacker(apCombatController->Attacker());
    if (CheckCost(apCombatController, apMagicItem) &&
        !CheckAlreadyCast(spattacker.actor, apMagicItem->GetMagicItem())) {
      ActorRef sptarget(apCombatController->Target());
      float fRange = CombatUtilities_CalculatePhysicalAttackRange(sptarget.actor, spattacker.actor);
      if (fRange > 0.0f) {
        if (!(fCombatMagicTacticalDuration_uValue_str > apMagicItem->fDuration))
          result = true;
        else if (fRange + fCombatMagicArmorDistanceMin_uValue_str >
                 apCombatController->pCombatInventory->fEffectiveDistanceMin)
          result = true;
      }
    }
  }
  return result;
}
}   // namespace ns_CombatMagicCasterArmor_CheckShouldEquip

// @f4 0x1410585d0
namespace ns_CombatMagicCasterArmor_CheckStartCast {
// The object these tests run on (nothing of its layout is read here).
struct CheckedObject
{
	bool CombatMagicCaster_CheckCost_CombatController(void* a_target);
	bool CombatMagicCaster_CheckAlreadyCast_CombatController(void* a_target);

	bool CombatMagicCasterArmor_CheckStartCast(void* a_target);
};

// True when CombatMagicCaster_CheckCost_CombatController passes for the target and CombatMagicCaster_CheckAlreadyCast_CombatController fails for the target.
bool CheckedObject::CombatMagicCasterArmor_CheckStartCast(void* a_target)
{
	bool result = false;
	if (CombatMagicCaster_CheckCost_CombatController(a_target)) {
		if (!CombatMagicCaster_CheckAlreadyCast_CombatController(a_target)) {
			result = true;
		}
	}
	return result;
}
}   // namespace ns_CombatMagicCasterArmor_CheckStartCast

// @f4 0x1410587d0
namespace ns_CombatMagicCasterArmor_GetObjectType {
extern uint32_t CombatMagicCasterArmor_GetClassType_local_static_guard, CombatMagicCasterArmor_GetClassType_uiclassType;
extern const char string_923[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterArmor; caches the registered type ID.
uint32_t CombatMagicCasterArmor_GetObjectType() {
    if (!(CombatMagicCasterArmor_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterArmor_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterArmor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_923);
    }
    return CombatMagicCasterArmor_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterArmor_GetObjectType

// @f4 0x141058870
namespace ns_CombatMagicCasterTargetEffect_CheckShouldEquip {
// CombatMagicCasterTargetEffect::CheckShouldEquip  // src: PC_PDB_2019 0x141058870

class Actor;
class MagicItem;
class CombatController;
class CombatInventoryItemMagic;

extern unsigned char BSUntypedPointerHandle_21_5_hNull[];  // the invalid handle value

// src: PDB 1.10.155
template <unsigned int INDEX_BITS = 21, unsigned int FLAG_BITS = 3>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle()
    {
        iBits = *reinterpret_cast<const unsigned int *>(BSUntypedPointerHandle_21_5_hNull);
    }

    BSUntypedPointerHandle(const BSUntypedPointerHandle &a_rhs) : iBits(a_rhs.iBits) {}

    unsigned int iBits;  // 0x00
};

// src: PDB 1.10.155
class HandleManager
{
};

// src: PDB 1.10.155
template <class T, class Handle = BSUntypedPointerHandle<21, 3> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const Handle &a_rhs) : Handle(a_rhs) {}
};

// src: PDB 1.10.155
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer &a_rhs) : m_pObject(a_rhs.m_pObject) {}

    T *m_pObject;  // 0x00
};

class CombatHandlePtr;

// src: PDB 1.10.155
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 3> > &a_handle,
                                NiPointer<T> &a_spObject);
};

// src: PDB 1.10.155
class BSHandleRefObject
{
public:
    virtual void slot0();
    virtual void DeleteThis();

    unsigned int m_uiRefCount;  // 0x08

    void DecRefHandle()  // src: F4SE
    {
        if ((_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155
class Actor
{
public:
    unsigned char pad00[0x20];          // 0x00
    BSHandleRefObject handleRefObject;  // 0x20
};

// src: PDB 1.10.155
struct MagicItemVtbl
{
    unsigned char pad00[0x358];                      // 0x00
    int(__fastcall *GetDelivery)(const MagicItem *);  // 0x358
};

// src: PDB 1.10.155
class MagicItem
{
public:
    MagicItemVtbl *vtable;  // 0x00
};

// src: reasoned
struct InventoryItemMagicVtbl
{
    unsigned char pad00[0xb0];                                              // 0x00
    MagicItem *(__fastcall *GetMagic)(const CombatInventoryItemMagic *);    // 0xb0
};

// src: PDB 1.10.155
class CombatInventoryItemMagic
{
public:
    InventoryItemMagicVtbl *vtable;  // 0x00
};

// src: PDB 1.10.155
class CombatController
{
public:
    unsigned char pad00[0x68];           // 0x00
    BSUntypedPointerHandle<> hAttacker;  // 0x68
    BSUntypedPointerHandle<> hTarget;    // 0x6c
    unsigned char pad70[0x108];          // 0x70
    NiPointer<Actor> spCachedAttacker;   // 0x178
    NiPointer<Actor> spCachedTarget;     // 0x180

    bool IsFleeing() const;
};

// src: PDB 1.10.155
class CombatMagicCaster
{
public:
    static bool CheckCost(const CombatController *apCombatController,
                          const CombatInventoryItemMagic *apMagicItem);
    static bool CheckAlreadyCast(Actor *apActor, const MagicItem *apMagicItem);
    static bool CheckTargetValid(const CombatController *apCombatController, Actor *apActor,
                                 const CombatInventoryItemMagic *apMagicItem);
};

// A handle together with the cached pointer it stands for.
// src: reasoned
class CombatHandleSource
{
public:
    CombatHandleSource(Actor *apObject, BSPointerHandle<Actor> a_handle)
        : pObject(apObject),
          hHandle(apObject != nullptr
                      ? *reinterpret_cast<const BSPointerHandle<Actor> *>(BSUntypedPointerHandle_21_5_hNull)
                      : a_handle)
    {
    }

    Actor *pObject;                  // 0x00
    BSPointerHandle<Actor> hHandle;  // 0x08
};

// A handle that has been turned into a smart pointer.
// src: reasoned
class CombatHandlePtr
{
public:
    NiPointer<Actor> spObject;  // 0x00
    Actor *pObject;             // 0x08
};

// src: PDB 1.10.155
class CombatMagicCasterTargetEffect : public CombatMagicCaster
{
public:
    static bool CheckShouldEquip(const CombatController *apCombatController,
                                 const CombatInventoryItemMagic *apMagicItem);
};

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const BSPointerHandle<Actor> &a_handle, NiPointer<Actor> &a_spObject) throw();
bool CombatMagicCaster_CheckCost_CombatController_CombatInventoryItemMagic(const CombatController *apController, const CombatInventoryItemMagic *apItem) throw();
bool CombatMagicCaster_CheckAlreadyCast_Actor_MagicItem(Actor *apActor, const MagicItem *apMagicItem) throw();
bool CombatMagicCaster_CheckTargetValid_CombatController_Actor_CombatInventoryItemMagic(const CombatController *apController, Actor *apActor, const CombatInventoryItemMagic *apItem) throw();

// src: PC_PDB_2019 0x141058870
bool CombatMagicCasterTargetEffect::CheckShouldEquip(const CombatController *apCombatController,
                                                     const CombatInventoryItemMagic *apMagicItem)
{
    bool bShouldEquip = false;

    if (!apCombatController->IsFleeing())
    {
        MagicItem *pMagic = apMagicItem->vtable->GetMagic(apMagicItem);
        CombatHandleSource source =
            pMagic->vtable->GetDelivery(pMagic) == 0
                ? CombatHandleSource(apCombatController->spCachedAttacker.m_pObject,
                                     apCombatController->hAttacker)
                : CombatHandleSource(apCombatController->spCachedTarget.m_pObject,
                                     apCombatController->hTarget);

        Actor *pResolved = nullptr;
        CombatHandlePtr sptarget;
        sptarget.spObject.m_pObject = nullptr;
        Actor *pActor = source.pObject;

        if (source.hHandle.iBits != 0)
        {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.hHandle,
                                                                                  sptarget.spObject);
            pResolved = sptarget.spObject.m_pObject;
            pActor = sptarget.spObject.m_pObject ? pResolved : nullptr;
            sptarget.pObject = pActor;
        }
        else
        {
            sptarget.pObject = pActor;
        }

        if (CombatMagicCaster_CheckCost_CombatController_CombatInventoryItemMagic(apCombatController, apMagicItem))
        {
            MagicItem *pCastedMagic = apMagicItem->vtable->GetMagic(apMagicItem);
            if (!CombatMagicCaster_CheckAlreadyCast_Actor_MagicItem(pActor, pCastedMagic))
            {
                if (CombatMagicCaster_CheckTargetValid_CombatController_Actor_CombatInventoryItemMagic(apCombatController, pActor, apMagicItem))
                    bShouldEquip = true;
            }
        }

        if (pResolved != nullptr)
            pResolved->handleRefObject.DecRefHandle();
    }

    return bShouldEquip;
}
}   // namespace ns_CombatMagicCasterTargetEffect_CheckShouldEquip

// @f4 0x141058a00
namespace ns_CombatMagicCasterTargetEffect_CheckStartCast {
class CombatMagicCasterTargetEffect
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual bool CheckStartCast(void* target);       // slot 6

    bool CombatMagicCaster_CheckCost_CombatController(void* target);
    bool CombatMagicCaster_CheckAlreadyCast_CombatController(void* target);
    bool CombatMagicCaster_CheckTargetValid_CombatController(void* target);
};

bool CombatMagicCasterTargetEffect::CheckStartCast(void* target)
{
    bool result = false;
    if (CombatMagicCaster_CheckCost_CombatController(target) && !CombatMagicCaster_CheckAlreadyCast_CombatController(target))
    {
        if (CombatMagicCaster_CheckTargetValid_CombatController(target))
            result = true;
    }
    return result;
}
}   // namespace ns_CombatMagicCasterTargetEffect_CheckStartCast

// @f4 0x141058a80
namespace ns_CombatMagicCasterTargetEffect_GetObjectType {
extern uint32_t CombatMagicCasterTargetEffect_GetClassType_local_static_guard, CombatMagicCasterTargetEffect_GetClassType_uiclassType;
extern const char string_924[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterTargetEffect; caches the registered type ID.
uint32_t CombatMagicCasterTargetEffect_GetObjectType() {
    if (!(CombatMagicCasterTargetEffect_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterTargetEffect_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterTargetEffect_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_924);
    }
    return CombatMagicCasterTargetEffect_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterTargetEffect_GetObjectType

// @f4 0x141058b00
namespace ns_CombatMagicCasterReanimate_ctor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    Object3* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    int m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void* vf22(Object2*);
};


extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char CombatMagicCaster_vftable[];
extern unsigned char CombatMagicCasterReanimate_vftable[];

void* CombatMagicCasterReanimate_ctor(Object* apArg1, Object2* apArg2)
{
    apArg1->m8 = 0;
    apArg1->m0 = NiRefObject_vftable;
    _InterlockedIncrement((long*)&NiRefObject_ms_uiObjects);
    apArg1->m0 = CombatMagicCaster_vftable;
    (&apArg1->m10)[0] = (Object3*)apArg2;
    if (apArg2 != 0)
    {
        _InterlockedIncrement((long*)&apArg2->m8);
    }
    apArg1->m18 = apArg1->m10->vf22(apArg2);
    apArg1->m0 = CombatMagicCasterReanimate_vftable;
    (&apArg1->m20)[0] = 0;
    apArg1->m28 = 0;
    return apArg1;
}
}   // namespace ns_CombatMagicCasterReanimate_ctor

// @f4 0x141058b80
namespace ns_CombatMagicCasterReanimate_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object3* m10; // +0x10
    uint8_t pad18[0x8];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern unsigned char CombatMagicCaster_vftable[];
extern unsigned char CombatMagicCasterReanimate_vftable[];
void CombatObjectBase_dtor(void*);

void CombatMagicCasterReanimate_dtor(Object* apArg1)
{
    apArg1->m0 = CombatMagicCasterReanimate_vftable;
    if (apArg1->m20 != 0)
    {
        Object2* value = apArg1->m20;
        if (_InterlockedDecrement((long*)&apArg1->m20->m8) == 0)
        {
            value->vf1();
        }
    }
    Object3* value3 = apArg1->m10;
    apArg1->m0 = CombatMagicCaster_vftable;
    if (value3 != 0)
    {
        long count1 = _InterlockedDecrement((long*)&value3->m8);
        if (count1 == 0)
        {
            value3->vf1();
        }
    }
    CombatObjectBase_dtor(apArg1);
}
}   // namespace ns_CombatMagicCasterReanimate_dtor

// @f4 0x141058c40
namespace ns_CombatMagicCasterReanimate_GetCategory {
extern float fCombatMagicTacticalDuration_uValue_str;

class EffectSetting {
public:
    char precedingFields[0xD0];
    uint32_t archetype;
};

struct EffectItem {
    float magnitude;
    unsigned int area;
    unsigned int duration;
    EffectSetting* baseEffect;
};

class CombatInventoryItem {
public:
    enum CATEGORY { LongRangeMagic = 4, ShortRangeMagic = 5 };
};

class CombatInventoryItemMagic : public CombatInventoryItem {
public:
    char precedingFields[0x38];
    EffectItem* effect;
    float range;

    float GetReanimateRange() const {
        const uint32_t unlimitedRangeArchetype = 0x2f;
        return effect->baseEffect->archetype == unlimitedRangeArchetype ? FLT_MAX : range;
    }
};

class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster();

protected:
    uint32_t refCount;
    CombatInventoryItemMagic* item;
};

class CombatMagicCasterReanimate : public CombatMagicCaster {
public:
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
};

// src: PC_PDB_2019 0x141058c40
CombatInventoryItem::CATEGORY CombatMagicCasterReanimate::GetCategory() const {
    return item->GetReanimateRange() >= fCombatMagicTacticalDuration_uValue_str ? CombatInventoryItem::LongRangeMagic
                                                   : CombatInventoryItem::ShortRangeMagic;
}
}   // namespace ns_CombatMagicCasterReanimate_GetCategory

// @f4 0x141058c90
namespace ns_CombatMagicCasterReanimate_GetMagicTarget {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x28];
	unsigned int u28;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
};

Arg1* CombatMagicCasterReanimate_GetMagicTarget(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->u28;
	apArg1->u0 = 0;
	apArg1->u8 = v0;
	return apArg1;
}
}   // namespace ns_CombatMagicCasterReanimate_GetMagicTarget

// @f4 0x141058df0
namespace ns_CombatMagicCasterReanimate_CheckStartCast {
class TESObjectCELL;


class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}

  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *const &value) throw() {
    if (ptr != value) {
      T *old = ptr;
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:

};
class Actor : public TESObjectREFR {
public:
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(ActorHandle h) throw() {
    ActorManager::GetSmartPointer(h, held);
    actor = held.ptr;
  }
  void Assign(const ActorRef& rhs) throw() {
    held.Set(rhs.held.ptr);
    actor = rhs.actor;
  }
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

extern float AITimer_fTimer;
class AITimer {
public:
  float fStartTime, fTargetTime;
  bool IsExpired() const throw() { return AITimer_fTimer - fStartTime >= fTargetTime; }
};
template <class T> class CombatBlackboardKey;
class CombatBlackboard {
public:
  template <class T> T GetValue(const CombatBlackboardKey<T> &arKey) const throw();
};
extern const CombatBlackboardKey<AITimer> MagicReanimateRestrictionTimerKey;

class CombatController {
public:
  char state[0x58];
  CombatBlackboard *pBlackboard;   // 58
  char state2[0x8];
  unsigned hAttacker, hTarget;     // 68
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;   // 178
  ActorSource Attacker() const throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }

};

class CombatInventoryItemMagic;
class MagicItem;
class CombatProjectileAimController {
public:
  char aimState[0x24];
  ActorHandle hTarget;
  void SetTarget(ActorHandle h) { hTarget = h; }
};
class CombatMagicCaster {
protected:
  virtual ~CombatMagicCaster();
  char casterState[8];
  CombatInventoryItemMagic* pMagicItem;
  MagicItem* pMagic;
  bool CheckCost(const CombatController*) const throw();
  static bool CheckAlreadyCast(Actor*, const MagicItem*) throw();
};
class CombatMagicCasterReanimate : public CombatMagicCaster {
protected:
  static ActorHandle FindTarget(const CombatController*, const CombatInventoryItemMagic*) throw();
  static bool IsTargetValid(const CombatController*, const CombatInventoryItemMagic*, Actor*) throw();
  CombatProjectileAimController* spAimController;
  ActorHandle hTarget;
public:
  virtual bool CheckStartCast(const CombatController* apCombatController);
};

// src: PC_PDB_2019 0x141058df0
bool CombatMagicCasterReanimate::CheckStartCast(const CombatController* apCombatController) {
  bool result = false;
  ActorRef spattacker(apCombatController->Attacker());
  if (apCombatController->pBlackboard->GetValue(MagicReanimateRestrictionTimerKey).IsExpired() &&
      CheckCost(apCombatController) && !CheckAlreadyCast(spattacker.actor, pMagic)) {
    ActorRef sptarget(hTarget);
    if (!IsTargetValid(apCombatController, pMagicItem, sptarget.actor)) {
      hTarget = FindTarget(apCombatController, pMagicItem);
      sptarget.Assign(ActorRef(hTarget));
      if (spAimController) spAimController->SetTarget(hTarget);
    }
    if (sptarget.actor) result = true;
  }
  return result;
}
}   // namespace ns_CombatMagicCasterReanimate_CheckStartCast

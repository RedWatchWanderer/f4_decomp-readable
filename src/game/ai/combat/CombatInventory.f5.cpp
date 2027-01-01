// Functions of game/ai/combat/CombatInventory in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "AITimer.h"
#include "BSScrapArray.h"
#include "Setting.h"
#include "BSTArray_inst.h"
#include "Actor.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSIntrusiveRefCounted.h"
#include <new>
#include <string.h>
#include <utility>
#include "TESForm.h"
#include "shared/HandleManager.h"
#include "types/CombatController.h"
#include "types/EquipSlotData.h"
#include "types/TBO_InstanceData.h"

// @f4 0x14103f5c0  game/ai/combat/CombatInventory.cpp:1597
namespace ns_CombatInventory_FindCurrentMaximumScoreItem {

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData() {}
    long uiRefCount;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& arOther);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = spInstanceData;
        if (pData)
        {
            if (_InterlockedDecrement(&pData->uiRefCount) == 0)
            {
                delete pData;
            }
        }
    }

    bool operator==(const BGSObjectInstance& arOther) const
    {
        return pObject == arOther.pObject && spInstanceData == arOther.spInstanceData;
    }

    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const
    {
        return static_cast<const T*>(data)[auiIndex];
    }

    int32_t Find(const T& arItem) const
    {
        int32_t iIndex = -1;
        for (uint32_t i = 0; i < size && iIndex == -1; ++i)
        {
            if (arItem == static_cast<const T*>(data)[i])
            {
                iIndex = static_cast<int32_t>(i);
            }
        }
        return iIndex;
    }
};

class CombatInventoryItemSlot
{
public:
    unsigned int GetSlotCount() const;

    bool CheckSlotsAvailable(uint16_t ausAvailableSlots) const
    {
        return usRequiredSlots != 0
            ? ((usRequiredSlots & ausAvailableSlots) == usRequiredSlots)
            : ((usEquipSlotMask & ausAvailableSlots) != 0 || GetSlotCount() == 1);
    }

    uint64_t pSlotData;
    uint16_t usEquipSlotMask;
    uint16_t usRequiredSlots;
    uint32_t uiPad0C;
};

class CombatInventoryItem
{
public:
    enum CATEGORY
    {
        CATEGORY_MELEE = 0
    };

    BGSObjectInstance GetItem() const
    {
        return Item;
    }

    uint64_t pVtable;
    uint64_t uiRefCount;
    BGSObjectInstance Item;
    float fScore;
    uint32_t Flags;
    CombatInventoryItemSlot Slot;
};


class CombatInventory
{
public:
    CombatInventoryItem* FindCurrentMaximumScoreItem(CombatInventoryItem::CATEGORY aeCategory) const;

    CombatController* pCombatController;
    BSTArray<CombatInventoryItem*> InventoryArray[7];
    BSTArray<BGSObjectInstance> PrimaryItemArray;
    BSTArray<TESForm*> SecondaryItemArray;
    uint64_t pEquipSlotArray;
    uint64_t uiItemDataMap0;
    uint64_t uiItemDataMap1;
    uint64_t uiItemDataMap2;
    uint64_t ItemDataMap_Map_pTerminator;
    uint64_t uiItemDataMap4;
    uint64_t ItemDataMap_Map_pTable;
    BSTArray<BGSObjectInstance> DefaultEquipmentArray;
    uint64_t DesiredEquipment_ItemArray_pBuffer;
    uint64_t uiDesiredEquipment1;
    uint64_t uiDesiredEquipment2;
    uint64_t uiDesiredEquipment3;
    uint64_t uiDesiredEquipment4;
    uint64_t uiDesiredEquipment5;
    uint64_t CurrentEquipment_ItemArray_pBuffer;
    uint64_t uiCurrentEquipment1;
    uint64_t uiCurrentEquipment2;
    uint64_t uiCurrentEquipment3;
    uint64_t uiCurrentEquipment4;
    uint64_t uiCurrentEquipment5;
    uint64_t EquippedItemArray_pBuffer;
    uint64_t uiEquippedItemArray1;
    uint64_t uiEquippedItemArray2;
    uint64_t UpdateTimer;
    float fMaxRange;
    float fOptimalMinRange;
    float fOptimalMaxRange;
    float fActorExtents;
    float fActorCollisionExtents;
    float fEffectiveDistanceMin;
    float fEffectiveDistanceMax;
    float fMaximumOffensiveRange;
    float fMaximumOptimalOffensiveRange;
    float fMinimumRange;
    float fOptimalRangeMult;
    float fDetectionRange;
    unsigned int uiItemRestrictions;
    unsigned short usAvailableEquipSlots;
    unsigned short usDefaultEquipmentSlots;
};

// src: PC_PDB_2019 0x14103f5c0
CombatInventoryItem* CombatInventory::FindCurrentMaximumScoreItem(CombatInventoryItem::CATEGORY aeCategory) const
{
    CombatInventoryItem* pResult = 0;
    const BSTArray<CombatInventoryItem*>& rItems = InventoryArray[aeCategory];
    for (uint32_t i = 0; i < rItems.size; ++i)
    {
        CombatInventoryItem* const& rpItem = rItems[i];
        CombatInventoryItem* pItem = rpItem;
        if (0.0f < pItem->fScore &&
            pItem->Slot.CheckSlotsAvailable(usAvailableEquipSlots) &&
            ((pItem->Slot.usEquipSlotMask & usDefaultEquipmentSlots) == 0 ||
             DefaultEquipmentArray.Find(pItem->GetItem()) != -1))
        {
            pResult = rpItem;
            break;
        }
    }
    return pResult;
}
}   // namespace ns_CombatInventory_FindCurrentMaximumScoreItem

// @f4 0x141042a20  game/ai/combat/CombatInventory.cpp:1267
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatInventory_DetermineEquipment {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

class CombatController;
class ActorValueInfo;
class TESBoundObject;
class CombatInventoryItem;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template<class Handle> class BSPointerHandleManager;
template<>
class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template<class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    // @f4-second-body 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }
};

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

template <class T>
class CombatHandlePtrProxy {
public:
    T* direct;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle;
};

template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr() {}
    CombatHandlePtr(const CombatHandlePtrProxy<T>& proxy) { *this = proxy; }
    CombatHandlePtr& operator=(const CombatHandlePtrProxy<T>& proxy)
    {
        if (proxy.handle.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(proxy.handle, spObject);
            pObject = spObject;
        } else {
            pObject = proxy.direct;
        }
        return *this;
    }

    NiPointer<T> spObject;
    T* pObject;
};

class CombatController {
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        const ActorHandle handle = hAttacker;
        Actor* actor = spCachedAttacker;
        CombatHandlePtrProxy<Actor> result;
        result.direct = actor;
        result.handle.iBits = (actor ? BSUntypedPointerHandle_21_5_hNull : handle).iBits;
        return result;
    }
    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        const ActorHandle handle = hTarget;
        Actor* actor = spCachedTarget;
        CombatHandlePtrProxy<Actor> result;
        result.direct = actor;
        result.handle.iBits = (actor ? BSUntypedPointerHandle_21_5_hNull : handle).iBits;
        return result;
    }

    unsigned char beforeActorHandles[0x68];
    ActorHandle hAttacker;
    ActorHandle hTarget;
    unsigned char beforeDirectActors[0x178 - 0x70];
    Actor* spCachedAttacker;
    Actor* spCachedTarget;
};

// Actor::CanMove  src: PC_PDB_2019 0x140d89c60
bool Actor_CanMove(const Actor* actor);


class BGSObjectInstance {
public:
    BGSObjectInstance(const BGSObjectInstance&);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* inst = spInstanceData;
        if (inst && !inst->DecRef())
            delete inst;
    }

    bool Equals(const BGSObjectInstance& other) const
    {
        return pObject == other.pObject && spInstanceData == other.spInstanceData;
    }

    TESBoundObject* pObject;
    TBO_InstanceData* spInstanceData;
};
typedef BGSObjectInstance ItemKey;

struct BSTScatterTableEntry_BGSObjectInstance_unsigned_int {
    ItemKey Key;
    unsigned Value;
    BSTScatterTableEntry_BGSObjectInstance_unsigned_int* pNext;
};

struct ItemTable {
    unsigned policy, capacity, freeCount, nextFree;
    BSTScatterTableEntry_BGSObjectInstance_unsigned_int* sentinel;
    void* allocator;
    BSTScatterTableEntry_BGSObjectInstance_unsigned_int* entries;
    BSTScatterTableEntry_BGSObjectInstance_unsigned_int* Find(const ItemKey&, size_t) const;
    unsigned Size() const { return capacity - freeCount; }
};
void BSTScatterTableBase_dtor_BGSObjectInstance(ItemTable*);

class CombatInventoryItemDataMap {
public:
    explicit CombatInventoryItemDataMap(CombatInventoryItemDataMap& source);
    ~CombatInventoryItemDataMap() { BSTScatterTableBase_dtor_BGSObjectInstance(&table); }
    void DecrementCount(const ItemKey&);

    void* owner;
    ItemTable table;
};
typedef CombatInventoryItemDataMap Inventory;

namespace BSCRC32 {
    void GenerateCRC(unsigned& result, const void* __restrict data, unsigned size, unsigned seed);
}
void BSTScatterTableBase_Rehash_BGSObjectInstance_uint(ItemTable*);
struct NoOpPreviousValue {};

inline uint64_t Hash(const ItemKey& key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, &key, sizeof(key), 0);
    return hash;
}

inline BSTScatterTableEntry_BGSObjectInstance_unsigned_int* ItemTable::Find(const ItemKey& key, size_t hash) const {
    BSTScatterTableEntry_BGSObjectInstance_unsigned_int* found = 0;
    if (entries) {
        BSTScatterTableEntry_BGSObjectInstance_unsigned_int* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->pNext) {
            do {
                if (key.Equals(entry->Key)) { found = entry; break; }
                entry = entry->pNext;
            } while (entry && entry != sentinel);
        }
    }
    return found;
}

inline void SetEntry(BSTScatterTableEntry_BGSObjectInstance_unsigned_int* entry, const ItemKey& key, unsigned quantity, BSTScatterTableEntry_BGSObjectInstance_unsigned_int* next) {
    new (&entry->Key) ItemKey(key);
    entry->Value = quantity;
    entry->pNext = next;
}

struct ResourceCost { const ActorValueInfo* resource; float amount; };

class CombatInventoryItem : public NiRefObject {
public:
    enum CATEGORY { kOffensive };

    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void GetMinRange();
    virtual float GetMaxRange() const;
    virtual void GetOptimalRange();
    virtual void GetEquipRange();
    virtual void CalculateScore();
    virtual void Clone();
    virtual void CheckBusy();
    virtual bool CheckCondition(CombatController* controller);
    virtual bool GetResourceCost(CombatController* controller, ResourceCost* cost);

    BGSObjectInstance item;
    float fScore;
    unsigned Flags;
    uint32_t unk28;
    uint32_t unk2C;
    unsigned short equipSlots;

    BGSObjectInstance GetObjectInstance() const { return item; }
};
typedef CombatInventoryItem Option;

typedef BSTArray<NiPointer<Option>, BSTArrayHeapAllocator> OptionArray;
extern float fCombatMaximumRange_uValue_str;

inline void ClearItems(OptionArray& items)
{
    if (items.data) {
        NiPointer<Option>* item = static_cast<NiPointer<Option>*>(items.data);
        const uint32_t count = items.size;
        for (uint32_t i = 0; i < count; ++i)
            item[i].~NiPointer();
        items.size = 0;
    }
}

class CombatEquipment {
public:
    bool CheckItemRange(Option*) const;
    bool AddItem(Option*);
    void Clear()
    {
        usUsedSlots = 0;
        fEquipmentScore = 0;
        fEquipmentMaxRange = fCombatMaximumRange_uValue_str;
        fEquipmentOptimalRange = fCombatMaximumRange_uValue_str;
        fEquipmentMinimumRange = 0;
    }

    OptionArray ItemArray;
    float fEquipmentScore, fEquipmentMaxRange, fEquipmentOptimalRange, fEquipmentMinimumRange;
    unsigned short usUsedSlots;
};
typedef CombatEquipment OptionSet;

struct RankedOption { float priority; Option* option; };

struct Scratch : BSScrapArrayAllocator, BSTArrayBase {
    void Reserve() {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> storage(this);
        InitialReserve(storage, 16, sizeof(Option*));
    }
    void Add(Option* option) {
        unsigned i;
        {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> storage(this);
            i = AddUninitialized(storage, capacity, sizeof(Option*));
        }
        if (i != ~0u) {
            Option** slot = static_cast<Option**>(data) + i;
            if (slot) *slot = option;
        }
    }
    Option* At(unsigned i) { return static_cast<Option**>(data)[i]; }
    Option* Pop() { Option* opt = static_cast<RankedOption*>(data)[size - 1].option; --size; return opt; }
    void Clear() { if (data) size = 0; }
    ~Scratch() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

class CombatSortedInventoryItemArray : public Scratch {};
class CombatInventory;
typedef CombatInventory Equipment;

class CombatInventoryResourceManager {
public:
    struct ActorValueEntry {
        const ActorValueInfo* resource;
        float initial, remaining, limit;
    };

    CombatInventoryResourceManager(Actor* attacker, Equipment* inventory, float cost, float limit)
        : pOwner(attacker), pInventory(inventory), fRequiredMult(cost), fRegenTime(limit) {}

    ActorValueEntry& GetActorValueEntry(Option*, const ActorValueInfo*);
    bool CheckResource(Option*);

    Scratch ActorValueArray;
    Actor* pOwner;
    Equipment* pInventory;
    float fRequiredMult, fRegenTime;
};
typedef CombatInventoryResourceManager BudgetList;

class CombatInventory {
public:
    Option* FindCurrentMaximumRangeItem(CombatInventoryItem::CATEGORY) const;

protected:
    void DetermineEquipment();
    void SetupItemRestrictions();
    void CalculateAvailableEquipSlots();
    void SetupDefaultEquipment();
    float CalculateModifiedOptimalRange(const Option*) const;

public:
    CombatController* GetController() const { return pCombatController; }
    CombatController* pCombatController;
    OptionArray InventoryArray[7];
    BSTArray<ItemKey, BSTArrayHeapAllocator> PrimaryItemArray;
    BSTArray<TESForm*, BSTArrayHeapAllocator> SecondaryItemArray;
    const BSTArray<EquipSlotData, BSTArrayHeapAllocator>* equipSlots;
    Inventory ItemDataMap;
    BSTArray<ItemKey, BSTArrayHeapAllocator> DefaultEquipmentArray;
    OptionSet DesiredEquipment;
    OptionSet CurrentEquipment;
    BSTArray<void*, BSTArrayHeapAllocator> EquippedItemArray;
    AITimer UpdateTimer;
    float fMaxRange, fOptimalMinRange, fOptimalMaxRange;
    float fActorExtents, fActorCollisionExtents, fEffectiveDistanceMin, fEffectiveDistanceMax;
    float fMaximumOffensiveRange, fMaximumOptimalOffensiveRange, fMinimumRange, fOptimalRangeMult, fDetectionRange;
    unsigned uiItemRestrictions;
    unsigned short usAvailableEquipSlots;
    unsigned short usDefaultEquipmentSlots;
    short Flags;
    uint32_t lockState[3];
};

static_assert(sizeof(CombatController) == 0x188, "Combat controller layout");
static_assert(offsetof(Option, equipSlots) == 0x30, "Combat item layout");
static_assert(sizeof(OptionSet) == 0x30, "Equipment layout");
static_assert(offsetof(CombatInventory, ItemDataMap) == 0xe8 &&
              offsetof(CombatInventory, DesiredEquipment) == 0x130 &&
              offsetof(CombatInventory, CurrentEquipment) == 0x160 &&
              offsetof(CombatInventory, fMaxRange) == 0x1b0 &&
              sizeof(CombatInventory) == 504, "Combat inventory layout");

struct AllocationContext {
    explicit AllocationContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AllocationContext() { etMemContextS = previous; }
    uint32_t previous;
};

extern unsigned uicategoryOrderCount;
extern int categoryOrderArray[];
extern unsigned char bcategoryAllowMultipleItemsArray[];
extern float fCombatInventoryAttackRangeModifier_uValue_str, fCombatInventoryResourceRegenTime_uValue_str, fCombatInventoryResourceDesiredRequiredMult_uValue_str, fCombatInventoryResourceCurrentRequiredMult_uValue_str, fCombatInventoryEquipmentMinScoreMult_uValue_str, fCombatInventoryOptimalRangeMultMin_uValue_str, fCombatMaximumOptimalRange_uValue_str, fCombatInventoryOptimalRangeCollisionOffset_uValue_str;

class CombatUtilities {
public:
    static float GetAttackerTargetExtents(const Actor*, const Actor*);
    static float GetAttackerTargetCollisionExtents(TESObjectREFR*, TESObjectREFR*);
    static float CombatUtilities_CalculateAttackRange_(Actor*, Actor*);
};

class CombatAIFormulas {
public:
    static float CalcDetectionRange(Actor&, Actor&);
    static float CalcMinimumRange(Actor*);
    static float CalcOptimalRangeMult(Actor*);
    static float CalcDesiredRangeScoreMult(Actor*);
    static void CalcEffectiveDistance(Actor*, Actor*, float&, float&);
};

void BSTScatterTableBase_ctor_BGSObjectInstance(ItemTable*, unsigned), BSTScatterTableBase_ForEachImpl_BGSObjectInstance_BSTDefaultScatterTable(ItemTable*, Inventory**);
struct CalculateDesiredEquipmentScoreFunctor { CombatInventory* inventory; };
struct CalculateCurrentEquipmentScoreFunctor { CombatInventory* inventory; };
template <class ScoreFunctor>
void SortEquipmentItems(const OptionArray&, CombatSortedInventoryItemArray&, const ScoreFunctor&);

inline bool TableGetAt(const ItemTable& table, const ItemKey& key, unsigned& value) {
    BSTScatterTableEntry_BGSObjectInstance_unsigned_int* entry = table.Find(key, Hash(key));
    bool found = entry != 0;
    if (found) value = entry->Value;
    return found;
}

inline unsigned Available(ItemTable& table, const ItemKey& key) {
    unsigned value = 0;
    bool found = TableGetAt(table, key, value);
    return found ? value : ~0u;
}

inline bool WithinBudget(BudgetList& list, Option* option, bool lastChance) {
    ResourceCost cost = { 0, 0 };
    if (!option->GetResourceCost(list.pInventory->GetController(), &cost)) return true;
    CombatInventoryResourceManager::ActorValueEntry& budget = list.GetActorValueEntry(option, cost.resource);
    if (lastChance) {
        if (budget.remaining != budget.initial)
            return false;
    } else if (cost.amount * list.fRequiredMult >= budget.remaining && cost.amount >= list.fRegenTime * budget.limit) {
        return false;
    }
    budget.remaining -= cost.amount;
    return true;
}

inline bool PrimaryFits(OptionSet& selected, Option* option) {
    float rating = option->GetMaxRange();
    return !(rating > 0 && selected.fEquipmentScore > 0 && rating < selected.fEquipmentOptimalRange &&
        (rating < selected.fEquipmentMinimumRange || (option->Flags & 15) || selected.fEquipmentScore * fCombatInventoryEquipmentMinScoreMult_uValue_str > option->fScore));
}

inline void AddSecondary(OptionSet& selected, Inventory& stock, Option* option) {
    selected.AddItem(option);
    stock.DecrementCount(option->GetObjectInstance());
}

bool BSTScatterTableKernel_SetAt_BGSObjectInstance_NoOpPreviousValueFunctor(ItemTable*, BSTScatterTableEntry_BGSObjectInstance_unsigned_int*, unsigned, const ItemKey&, const unsigned&, NoOpPreviousValue&);

inline BSTScatterTableEntry_BGSObjectInstance_unsigned_int* GetNewEntry(ItemTable* table, BSTScatterTableEntry_BGSObjectInstance_unsigned_int* entries) {
    BSTScatterTableEntry_BGSObjectInstance_unsigned_int* unused = 0;
    if (table->freeCount) {
        unsigned mask = table->capacity - 1;
        do {
            table->nextFree = (table->nextFree - 1) & mask;
            BSTScatterTableEntry_BGSObjectInstance_unsigned_int* cand = &entries[table->nextFree];
            if (!cand->pNext)
                unused = cand;
        } while (!unused);
        --table->freeCount;
    }
    return unused;
}

inline bool SetAtInlined(ItemTable* table, BSTScatterTableEntry_BGSObjectInstance_unsigned_int* entries, uint64_t hash, const ItemKey& key, const unsigned& value, NoOpPreviousValue&)
{
    if (!entries)
        return false;
    BSTScatterTableEntry_BGSObjectInstance_unsigned_int* bucket = &entries[(table->capacity - 1) & hash];
    if (!bucket->pNext) {
        SetEntry(bucket, key, value, table->sentinel);
        --table->freeCount;
        return true;
    }
    BSTScatterTableEntry_BGSObjectInstance_unsigned_int* found = bucket;
    do {
        if (key.Equals(found->Key)) {
            found->Value = value;
            return true;
        }
        found = found->pNext;
    } while (found != table->sentinel);
    BSTScatterTableEntry_BGSObjectInstance_unsigned_int* freeEntry = GetNewEntry(table, entries);
    if (!freeEntry)
        return false;
    BSTScatterTableEntry_BGSObjectInstance_unsigned_int* home = &entries[Hash(bucket->Key) & (table->capacity - 1)];
    if (bucket == home) {
        SetEntry(freeEntry, key, value, bucket->pNext);
        bucket->pNext = freeEntry;
    } else {
        while (home->pNext != bucket)
            home = home->pNext;
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->pNext = freeEntry;
        SetEntry(bucket, key, value, table->sentinel);
    }
    return true;
}

inline void DecrementCountFull(Inventory& stock, const ItemKey& key)
{
    unsigned count;
    if (TableGetAt(stock.table, key, count)) {
        const unsigned amount = count - 1;
        const uint64_t hash = Hash(key);
        NoOpPreviousValue unused;
        while (!SetAtInlined(&stock.table, stock.table.entries, hash, key, amount, unused))
            BSTScatterTableBase_Rehash_BGSObjectInstance_uint(&stock.table);
    }
}

inline void DecrementCountOuter(Inventory& stock, const ItemKey& key)
{
    unsigned count;
    if (TableGetAt(stock.table, key, count)) {
        const unsigned amount = count - 1;
        const uint64_t hash = Hash(key);
        NoOpPreviousValue unused;
        while (!BSTScatterTableKernel_SetAt_BGSObjectInstance_NoOpPreviousValueFunctor(&stock.table, stock.table.entries, static_cast<unsigned>(hash), key, amount, unused))
            BSTScatterTableBase_Rehash_BGSObjectInstance_uint(&stock.table);
    }
}

inline CombatInventoryItemDataMap::CombatInventoryItemDataMap(CombatInventoryItemDataMap& source)
{
    BSTScatterTableBase_ctor_BGSObjectInstance(&table, source.table.Size());
    Inventory* visitor = this;
    BSTScatterTableBase_ForEachImpl_BGSObjectInstance_BSTDefaultScatterTable(&source.table, &visitor);
}

inline float ClampRange(float value, float minimum) {
    float r = fCombatMaximumOptimalRange_uValue_str;
    if (value <= r) r = value < minimum ? minimum : value;
    return r;
}

inline bool DesiredOutscoresCurrent(const CombatEquipment& desired, const CombatEquipment& current, Actor* attacker)
{
    const float desiredScore = desired.fEquipmentScore;
    const float currentScore = current.fEquipmentScore;
    return desiredScore > currentScore * CombatAIFormulas::CalcDesiredRangeScoreMult(attacker);
}

// src: PC_PDB_2019 0x141042a20
void CombatInventory::DetermineEquipment() {
    AllocationContext allocation(0x71);
    CombatHandlePtr<Actor> spattacker(pCombatController->GetAttacker());
    CombatHandlePtr<Actor> sptarget(pCombatController->GetTarget());
    fActorExtents = CombatUtilities::GetAttackerTargetExtents(spattacker.pObject, sptarget.pObject);
    fActorCollisionExtents = CombatUtilities::GetAttackerTargetCollisionExtents(spattacker.pObject, sptarget.pObject);
    SetupItemRestrictions();
    CalculateAvailableEquipSlots();
    if (Actor_CanMove(spattacker.pObject))
        Flags |= 2;
    else
        Flags &= ~2;
    CombatAIFormulas::CalcEffectiveDistance(spattacker.pObject, sptarget.pObject, fEffectiveDistanceMin, fEffectiveDistanceMax);
    fMinimumRange = CombatAIFormulas::CalcMinimumRange(spattacker.pObject);
    fMinimumRange = fMinimumRange > fActorCollisionExtents ? fMinimumRange : fActorCollisionExtents;
    fOptimalRangeMult = CombatAIFormulas::CalcOptimalRangeMult(spattacker.pObject);
    Option* current = FindCurrentMaximumRangeItem(CombatInventoryItem::kOffensive);
    fMaximumOffensiveRange = current ? current->GetMaxRange() : 0;
    fMaximumOptimalOffensiveRange = current ? CalculateModifiedOptimalRange(current) : 0.0f;
    fDetectionRange = CombatAIFormulas::CalcDetectionRange(*spattacker.pObject, *sptarget.pObject);
    fDetectionRange = fDetectionRange > fActorCollisionExtents ? fDetectionRange : fActorCollisionExtents;
    const float rangeModifier = fCombatInventoryAttackRangeModifier_uValue_str;
    const float fmodifiedTargetAttackRange = CombatUtilities::CombatUtilities_CalculateAttackRange_(sptarget.pObject, spattacker.pObject) + rangeModifier;
    bool binTargetAttackRange = fmodifiedTargetAttackRange > fEffectiveDistanceMin;
    ClearItems(DesiredEquipment.ItemArray);
    DesiredEquipment.Clear();
    ClearItems(CurrentEquipment.ItemArray);
    CurrentEquipment.Clear();
    CurrentEquipment.fEquipmentMinimumRange = binTargetAttackRange ? 0 : fmodifiedTargetAttackRange;
    SetupDefaultEquipment();
    BudgetList desiredEquipmentResourceManager(spattacker.pObject, this, fCombatInventoryResourceDesiredRequiredMult_uValue_str, fCombatInventoryResourceRegenTime_uValue_str);
    Inventory desiredItemDataMap(ItemDataMap);
    Scratch outOfRangeItemQueue;
    outOfRangeItemQueue.Reserve();
    Scratch outOfResourcesItemQueue;
    outOfResourcesItemQueue.Reserve();
    CombatSortedInventoryItemArray sortedItemArrays[7];
    const CalculateDesiredEquipmentScoreFunctor desiredScore = { this };
    for (unsigned i = 0; i < 7; ++i)
        SortEquipmentItems(InventoryArray[i], sortedItemArrays[i], desiredScore);
    for (unsigned i = 0; i < uicategoryOrderCount; ++i) {
        const int category = categoryOrderArray[i];
        while (sortedItemArrays[category].size) {
            Option* option = sortedItemArrays[category].Pop();
            if (!(DesiredEquipment.usUsedSlots & option->equipSlots) && Available(desiredItemDataMap.table, option->GetObjectInstance())) {
                if (PrimaryFits(DesiredEquipment, option)) {
                    if (option->CheckCondition(pCombatController)) {
                        if (WithinBudget(desiredEquipmentResourceManager, option, false)) {
                            DesiredEquipment.AddItem(option);
                            DecrementCountFull(desiredItemDataMap, option->GetObjectInstance());
                            if (!bcategoryAllowMultipleItemsArray[i]) break;
                        } else {
                            outOfResourcesItemQueue.Add(option);
                        }
                    }
                } else {
                    outOfRangeItemQueue.Add(option);
                }
            }
        }
    }
    for (unsigned i = 0; i < outOfRangeItemQueue.size; ++i) {
        Option* option = outOfRangeItemQueue.At(i);
        if (!(DesiredEquipment.usUsedSlots & option->equipSlots) && Available(desiredItemDataMap.table, option->GetObjectInstance()) &&
            option->CheckCondition(pCombatController)) {
            if (!WithinBudget(desiredEquipmentResourceManager, option, false)) { outOfResourcesItemQueue.Add(option); continue; }
            DesiredEquipment.AddItem(option);
            DecrementCountFull(desiredItemDataMap, option->GetObjectInstance());
        }
    }
    for (unsigned i = 0; i < outOfResourcesItemQueue.size; ++i) {
        Option* option = outOfResourcesItemQueue.At(i);
        if (!(DesiredEquipment.usUsedSlots & option->equipSlots) && Available(desiredItemDataMap.table, option->GetObjectInstance()) &&
            WithinBudget(desiredEquipmentResourceManager, option, true)) {
            DesiredEquipment.AddItem(option);
            DecrementCountOuter(desiredItemDataMap, option->GetObjectInstance());
        }
    }
    BudgetList currentEquipmentResourceManager(spattacker.pObject, this, fCombatInventoryResourceCurrentRequiredMult_uValue_str, fCombatInventoryResourceRegenTime_uValue_str);
    Inventory currentItemDataMap(ItemDataMap);
    outOfRangeItemQueue.Clear(); outOfResourcesItemQueue.Clear();
    const CalculateCurrentEquipmentScoreFunctor currentScore = { this };
    for (unsigned i = 0; i < 7; ++i)
        SortEquipmentItems(InventoryArray[i], sortedItemArrays[i], currentScore);
    for (unsigned i = 0; i < uicategoryOrderCount; ++i) {
        const int category = categoryOrderArray[i];
        while (sortedItemArrays[category].size) {
            Option* option = sortedItemArrays[category].Pop();
            if (!(CurrentEquipment.usUsedSlots & option->equipSlots) && Available(currentItemDataMap.table, option->GetObjectInstance())) {
                if (CurrentEquipment.CheckItemRange(option)) {
                    if (option->CheckCondition(pCombatController)) {
                        if (currentEquipmentResourceManager.CheckResource(option)) {
                            AddSecondary(CurrentEquipment, currentItemDataMap, option);
                            if (!bcategoryAllowMultipleItemsArray[i]) break;
                        } else {
                            outOfResourcesItemQueue.Add(option);
                        }
                    }
                } else {
                    outOfRangeItemQueue.Add(option);
                }
            }
        }
    }
    for (unsigned i = 0; i < outOfRangeItemQueue.size; ++i) {
        Option* option = outOfRangeItemQueue.At(i);
        if (!(CurrentEquipment.usUsedSlots & option->equipSlots) && Available(currentItemDataMap.table, option->GetObjectInstance()) &&
            option->CheckCondition(pCombatController)) {
            if (currentEquipmentResourceManager.CheckResource(option)) AddSecondary(CurrentEquipment, currentItemDataMap, option);
            else outOfResourcesItemQueue.Add(option);
        }
    }
    for (unsigned i = 0; i < outOfResourcesItemQueue.size; ++i) {
        Option* option = outOfResourcesItemQueue.At(i);
        if (!(CurrentEquipment.usUsedSlots & option->equipSlots) && Available(currentItemDataMap.table, option->GetObjectInstance()) &&
            WithinBudget(currentEquipmentResourceManager, option, true))
            AddSecondary(CurrentEquipment, currentItemDataMap, option);
    }
    if (CurrentEquipment.ItemArray.size || DesiredEquipment.ItemArray.size) {
        const float fdesiredMaxRange = fActorExtents + DesiredEquipment.fEquipmentMaxRange;
        const float dMin = DesiredEquipment.fEquipmentOptimalRange < fCombatInventoryOptimalRangeMultMin_uValue_str ? DesiredEquipment.fEquipmentOptimalRange : fCombatInventoryOptimalRangeMultMin_uValue_str;
        const float scale = fOptimalRangeMult;
        const float dScaled = scale * DesiredEquipment.fEquipmentOptimalRange;
        const float dMax = dScaled > dMin ? dScaled : dMin;
        float primaryEnd = binTargetAttackRange ? fActorExtents : fActorExtents;
        primaryEnd += dMax;
        const float fcurrentMaxRange = fActorExtents + CurrentEquipment.fEquipmentMaxRange;
        const float cMin = CurrentEquipment.fEquipmentOptimalRange < fCombatInventoryOptimalRangeMultMin_uValue_str ? CurrentEquipment.fEquipmentOptimalRange : fCombatInventoryOptimalRangeMultMin_uValue_str;
        const float cScaled = scale * CurrentEquipment.fEquipmentOptimalRange;
        float secondaryEnd = fActorExtents;
        secondaryEnd += (cScaled > cMin ? cScaled : cMin);
        fMaxRange = fcurrentMaxRange;
        fOptimalMinRange = ClampRange(primaryEnd, fActorCollisionExtents + fCombatInventoryOptimalRangeCollisionOffset_uValue_str);
        fOptimalMaxRange = ClampRange(secondaryEnd, fActorCollisionExtents + fCombatInventoryOptimalRangeCollisionOffset_uValue_str);
        if (fcurrentMaxRange > fdesiredMaxRange && (binTargetAttackRange || DesiredOutscoresCurrent(DesiredEquipment, CurrentEquipment, spattacker.pObject))) {
            fMaxRange = fdesiredMaxRange;
            fOptimalMaxRange = fOptimalMinRange;
        }
        if (fOptimalMinRange > fOptimalMaxRange)
            std::swap(fOptimalMaxRange, fOptimalMinRange);
    }
}
}   // namespace ns_CombatInventory_DetermineEquipment
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

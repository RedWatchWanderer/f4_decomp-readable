// BGSInventoryList: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
// Not written, because a type in it has no shared header yet: 4 x function: nested type of another class, 2 x function: enum without a header, 1 x virtual function with a type that has no header, 1 x function: template without a shared header, 1 x function: function pointer.
#pragma once
#include "f4_common.h"
#include "shared/BGSObjectInstance.h"
#include "types/BGSInventoryEquipSlotIndex.h"
#include "BSTEventSource.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSReadWriteLock.h"

class AlchemyItem;
class BGSEquipIndex;
class BGSInventoryEquipSlotIndex;
class BGSInventoryItem;
class BGSLoadFormBuffer;
class BGSObjectInstance;
class BGSRefAlias;
class BGSSaveFormBuffer;
class BSReadWriteLock;
class EnchantmentItem;
class ExtraDataList;
class TESBoundObject;
class TESContainer;
class TESForm;
class TESObjectREFR;
namespace BGSInventoryListEvent { struct Event; }

class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event>
{
public:
    class CanUnequipObjectFunctor;
    class InventoryWeightFunctor;
    class IsQuestObjectFunctor;
    class CanUnequipObjectFunctor
    {
    public:
        CanUnequipObjectFunctor(const BGSObjectInstance &, BGSInventoryEquipSlotIndex);
        bool QOK() const;
        BGSObjectInstance Object;   // 0x0
        BGSInventoryEquipSlotIndex SlotIndex;   // 0x10
        bool bOK;   // 0x14
    };   // size 0x18
    class InventoryWeightFunctor
    {
    public:
        // virtual functions of this class in vftable order
        virtual void Slot0();   // BSContainer::ForEachResult operator()(const BGSInventoryItem &)
        virtual float CalcItemWeight(const BGSInventoryItem &) = 0;
        InventoryWeightFunctor();
        float QWeight() const;
        float fWeight;   // 0x8
    };   // size 0x10
    class IsQuestObjectFunctor
    {
    public:
        IsQuestObjectFunctor(const BGSInventoryList::IsQuestObjectFunctor &);
        IsQuestObjectFunctor(TESBoundObject *, unsigned int);
        bool QResult() const;
        BGSInventoryList::IsQuestObjectFunctor & operator=(const BGSInventoryList::IsQuestObjectFunctor &);
        TESBoundObject * pObj;   // 0x0
        unsigned int uiStackID;   // 0x8
        bool bResult;   // 0xc
    };   // size 0x10
    BGSInventoryList(const TESContainer *, BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >);
    BGSInventoryList();
    void BuildFromContainer(const TESContainer &);
    void AddItem(const BGSInventoryItem &);
    void AddItem(TESBoundObject *, unsigned int, ExtraDataList *, unsigned short);
    void Clear();
    unsigned int GetCount(const TESBoundObject *) const;
    unsigned int GetQuestItemCount(const TESBoundObject *) const;
    const BGSInventoryItem * GetItemAt(unsigned int) const;
    unsigned int FindItemIndex(const TESBoundObject *) const;
    bool QEmpty() const;
    unsigned int QItemCount() const;
    void EquipItem(TESBoundObject *, unsigned int, const ExtraDataList *, BGSEquipIndex, bool);
    void SetEquipStateLocked(TESBoundObject *, bool);
    unsigned int RemoveFromItem(TESBoundObject *, unsigned int, unsigned int, bool);
    void RemoveTemporaryItems();
    void RemoveDefaultLeveledItems();
    void RemoveNonAliasItems();
    void SetTorchTimer(float);
    float ModTorchTimer(float);
    void ProcessWeaponStrikeMagic(TESBoundObject *, EnchantmentItem *&, AlchemyItem *&);
    const char * GetDisplayFullName(TESBoundObject *, unsigned int) const;
    void PoisonObject(TESBoundObject *, AlchemyItem *, unsigned int);
    void EnchantObject(TESBoundObject *, EnchantmentItem *);
    bool RefreshItemCharge(TESBoundObject *, float);
    static bool StandardObjectCompareCallbackFn(TESBoundObject *, TESBoundObject *);
    float GetWeight(BGSInventoryList::InventoryWeightFunctor &) const;
    static void SetPlayerPreviousWeight(float);
    static float QPlayerPreviousWeight();
    void SetCachedWeightDirty();
    bool GetCacheDirty();
    void SetItemOwnership(TESBoundObject *, unsigned int, TESForm *);
    void SetItemOriginalReference(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, bool, TESForm *);
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);
    void InitLoadGame(BGSLoadFormBuffer *);
    void FinishLoadGame(BGSLoadFormBuffer *);
    void RemoveQuestAlias(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, const BGSRefAlias &);
    BSReadWriteLock & QLock() const;
protected:
    void RemoveItem(unsigned int);
public:
    static const float CACHED_WEIGHT_DIRTY;
    static float fPreviousPlayerInventoryWeight;
    BSTArray<BGSInventoryItem,BSTArrayHeapAllocator> DataA;   // 0x58
    float fCachedWeight;   // 0x70
    BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hOwner;   // 0x74
    BSReadWriteLock RWLock;   // 0x78
};   // size 0x80

static_assert(sizeof(BGSInventoryList) == 0x80, "sizeof(BGSInventoryList)");
static_assert(offsetof(BGSInventoryList, DataA) == 0x58, "offsetof(BGSInventoryList, DataA)");
static_assert(offsetof(BGSInventoryList, fCachedWeight) == 0x70, "offsetof(BGSInventoryList, fCachedWeight)");
static_assert(offsetof(BGSInventoryList, hOwner) == 0x74, "offsetof(BGSInventoryList, hOwner)");
static_assert(offsetof(BGSInventoryList, RWLock) == 0x78, "offsetof(BGSInventoryList, RWLock)");

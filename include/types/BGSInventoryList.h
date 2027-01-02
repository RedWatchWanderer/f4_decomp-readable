// BGSInventoryList: class, the objects that a reference carries
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "enums/BSContainer.h"
#include "shared/BGSObjectInstance.h"
#include "types/BGSInventoryEquipSlotIndex.h"
#include "BSTEventSource.h"
#include "types/BGSInventoryItem.h"
#include "shared/BSTTuple.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"

template<class T0> class BSScrapArray;
template<int V0, int V1> class BSUntypedPointerHandle;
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
        BSContainer::ForEachResult operator()(const BGSInventoryItem &);
        bool QOK() const;
        BGSObjectInstance Object;   // 0x0
        BGSInventoryEquipSlotIndex SlotIndex;   // 0x10
        bool bOK;   // 0x14
    };   // 0x18
    class InventoryWeightFunctor
    {
    public:
        // virtual functions of this class in vftable order
        virtual BSContainer::ForEachResult operator()(const BGSInventoryItem &);
        virtual float CalcItemWeight(const BGSInventoryItem &) = 0;
        InventoryWeightFunctor();
        float QWeight() const;
        float fWeight;   // 0x8
    };   // 0x10
    class IsQuestObjectFunctor
    {
    public:
        IsQuestObjectFunctor(const BGSInventoryList::IsQuestObjectFunctor &);
        IsQuestObjectFunctor(TESBoundObject *, unsigned int);
        BSContainer::ForEachResult operator()(const BGSInventoryItem &);
        bool QResult() const;
        BGSInventoryList::IsQuestObjectFunctor &operator=(const BGSInventoryList::IsQuestObjectFunctor &);
        TESBoundObject *pObj;   // 0x0
        unsigned int uiStackID;   // 0x8
        bool bResult;   // 0xc
    };   // 0x10
    BGSInventoryList(const TESContainer *, BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >);
    ~BGSInventoryList();
    void BuildFromContainer(const TESContainer &);
    void AddItem(const BGSInventoryItem &);
    void AddItem(TESBoundObject *, unsigned int, ExtraDataList *, unsigned short);
    void AddItem(TESBoundObject *, const BGSInventoryItem::Stack &, unsigned int *, unsigned int *);
    void Clear();
    unsigned int GetCount(const TESBoundObject *) const;
    unsigned int GetQuestItemCount(const TESBoundObject *) const;
    const BGSInventoryItem *GetItemAt(unsigned int) const;
    unsigned int FindItemIndex(const TESBoundObject *) const;
    bool QEmpty() const;
    unsigned int QItemCount() const;
    void EquipItem(TESBoundObject *, unsigned int, const ExtraDataList *, BGSEquipIndex, bool);
    void SetEquipStateLocked(TESBoundObject *, bool);
    void ProcessShouldEquipItems(BSScrapArray<BSTTuple<unsigned int,unsigned int> > &);
    unsigned int RemoveFromItem(TESBoundObject *, unsigned int, unsigned int, bool);
    void RemoveItemsConditionally(bool (*)(const BGSInventoryItem::Stack &));
    void RemoveTemporaryItems();
    void RemoveDefaultLeveledItems();
    void RemoveNonAliasItems();
    void SetTorchTimer(float);
    float ModTorchTimer(float);
    void ProcessWeaponStrikeMagic(TESBoundObject *, EnchantmentItem *&, AlchemyItem *&);
    const char *GetDisplayFullName(TESBoundObject *, unsigned int) const;
    void PoisonObject(TESBoundObject *, AlchemyItem *, unsigned int);
    void EnchantObject(TESBoundObject *, EnchantmentItem *);
    bool RefreshItemCharge(TESBoundObject *, float);
    static bool StandardObjectCompareCallbackFn(TESBoundObject *, TESBoundObject *);
    void FindAndWriteStackDataForItem(BGSInventoryItem::StackDataCompareFunctor &, BGSInventoryItem::StackDataWriteFunctor &, bool);
    void FindAndWriteStackDataForItem(TESBoundObject *, BGSInventoryItem::StackDataCompareFunctor &, BGSInventoryItem::StackDataWriteFunctor &, bool (*)(TESBoundObject *, TESBoundObject *), bool);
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
    BSReadWriteLock &QLock() const;
protected:
    void RemoveItem(unsigned int);
    void AddItem_PostLock(TESBoundObject *, const BGSInventoryItem::Stack &, unsigned int *, unsigned int *);
public:
    template <class F> void ForEach(F &);
    template <class F> void ForEach(const F &);
public:
    static const float CACHED_WEIGHT_DIRTY;
    static float fPreviousPlayerInventoryWeight;
    BSTArray<BGSInventoryItem,BSTArrayHeapAllocator> DataA;   // 0x58
    float fCachedWeight;   // 0x70
    BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hOwner;   // 0x74
    BSReadWriteLock RWLock;   // 0x78
};   // 0x80

// Functions of game/ai/ActorEquipManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray.h"
#include "ENUM_FORM_ID.h"

// @f4 0x140e1c0b0
namespace ns_ActorEquipManager_UnequipObject {
class Actor;
class BGSEquipSlot;
class TESBoundObject;
class TBO_InstanceData;

class BGSObjectInstance {
public:
    TESBoundObject* object;
    TBO_InstanceData* instanceData;
    BGSObjectInstance(const BGSObjectInstance&);
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT(const BGSObjectInstance& arInstance) : BGSObjectInstance(arInstance) {}
};

class Actor {
public:
    bool ShouldQueueEquipObject(TESBoundObject* apObject) const;
};

struct ObjectEquipParams {
    unsigned uiStackID;
    unsigned uiNumber;
    const BGSEquipSlot* pEquipSlot;
    const BGSEquipSlot* pSlotBeingReplaced;
    bool bQueueEquip;
    bool bForceEquip;
    bool bPlayEquipSounds;
    bool bApplyNow;
    bool bLocked;
    bool bExtraWasDeleted;

};

namespace ActorEquipManagerEvent {
struct Event {
    unsigned short changeType;
    const BGSObjectInstance* pItem;
    Actor* pActor;
    unsigned uiStackID;
};
}

template <class T>
class BSTEventSource {
public:
    void Notify(const T& arEvent);
    char pad[0x58];
};

template <class T, class S>
class BSTSingletonSDM {
public:
    char pad[8];
};
struct BSTSingletonSDMOpStaticBuffer;

extern BSSpinLock EquipLock_ActorEquipManager;
extern __declspec(thread) const BGSEquipSlot* pSlotCurrentlyBeingReplaced;

class ActorEquipManager : public BSTSingletonSDM<ActorEquipManager, BSTSingletonSDMOpStaticBuffer>,
                          public BSTEventSource<ActorEquipManagerEvent::Event> {
public:
    bool UnequipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned auiNumber, const BGSEquipSlot* apSlot,
                       unsigned auiStackID, bool abQueueEquip, bool abForceEquip, bool abPlaySounds, bool abApplyNow,
                       const BGSEquipSlot* apSlotBeingReplaced);
protected:
    const BGSEquipSlot* GetDesiredUnequipSlot(Actor* apEquipper, const BGSObjectInstance& arItem);
    template <class T, class P>
    void Unequip(Actor* apEquipper, T apEquipItem, P& arParams);
};

// src: PC_PDB_2019 0x140e1c0b0
bool ActorEquipManager::UnequipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned auiNumber,
                                      const BGSEquipSlot* apSlot, unsigned auiStackID, bool abQueueEquip,
                                      bool abForceEquip, bool abPlaySounds, bool abApplyNow,
                                      const BGSEquipSlot* apSlotBeingReplaced)
{
    bool bResult = false;
    if (apActor && arObject.object) {
        BSAutoLock<BSSpinLock> lock(EquipLock_ActorEquipManager);
        if (!apSlot)
            apSlot = GetDesiredUnequipSlot(apActor, arObject);
        bool bQueue = abQueueEquip && apActor->ShouldQueueEquipObject(arObject.object);
        ObjectEquipParams params = {auiStackID, auiNumber, apSlot, 0, bQueue, abForceEquip, abPlaySounds, abApplyNow, false, false};
        const BGSEquipSlot* pOldSlot = pSlotCurrentlyBeingReplaced;
        if (apSlotBeingReplaced)
            pSlotCurrentlyBeingReplaced = apSlotBeingReplaced;
        Unequip(apActor, BGSObjectInstanceT<TESBoundObject>(arObject), params);
        ActorEquipManagerEvent::Event event;
        event.changeType = 1;
        event.pItem = &arObject;
        event.pActor = apActor;
        event.uiStackID = 0;
        Notify(event);
        pSlotCurrentlyBeingReplaced = pOldSlot;
        bResult = params.bExtraWasDeleted;
    }
    return bResult;

}
}   // namespace ns_ActorEquipManager_UnequipObject

// @f4 0x140e1c270
namespace ns_ActorEquipManager_UnequipSpell_Actor_SpellItem_BGSEquipSlot {
class Actor;
class BGSEquipSlot;

class SpellItem : public TESForm
{
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    long iRefCount;   // BSIntrusiveRefCounted
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData = 0);
    ~BGSObjectInstance() {
        TBO_InstanceData* pData = spInstanceData;
        if (pData && _InterlockedDecrement(&pData->iRefCount) == 0) {
            delete pData;
        }
    }

    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

struct MagicEquipParams {
    MagicEquipParams(const BGSEquipSlot* apSlot) : pEquipSlot(apSlot), bQueueEquip(false), bPlayEquipSounds(false) {}

    const BGSEquipSlot* pEquipSlot;
    bool bQueueEquip;
    bool bPlayEquipSounds;
};

class ActorEquipManager {
public:
    void UnequipSpell(Actor* apActor, SpellItem* apSpell, const BGSEquipSlot* apSlot);

protected:
    const BGSEquipSlot* GetDesiredUnequipSlot(Actor* apActor, const BGSObjectInstance& arObject);
    template <class T, class P>
    void Unequip(Actor* apActor, T aItem, P& arParams);
};

// src: PC_PDB_2019 0x140e1c270
void ActorEquipManager::UnequipSpell(Actor* apActor, SpellItem* apSpell, const BGSEquipSlot* apSlot)
{
    if (apActor && apSpell) {
        const BGSEquipSlot* pSlot =
            apSlot ? apSlot : GetDesiredUnequipSlot(apActor, apSpell);
        MagicEquipParams kParams(pSlot);
        Unequip<SpellItem*, MagicEquipParams>(apActor, apSpell, kParams);
    }
}
}   // namespace ns_ActorEquipManager_UnequipSpell_Actor_SpellItem_BGSEquipSlot

// @f4 0x140e1c690
namespace ns_ActorEquipManager_UnequipFormType {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

enum ENUM_FORM_ID
{
};

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

class TESBoundObject;

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    struct Stack;

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

// src: PC_PDB_2019 (TESObjectREFR::inventoryList at 0xf8)
class Actor
{
public:
    char cTESObjectREFR[0xf8];
    BGSInventoryList* inventoryList;
};

bool HasIndexedStackActivity(const void* apItem, unsigned int auiIndex);

struct UnequipFormTypeFunctor
{
    UnequipFormTypeFunctor(Actor& arActor, ENUM_FORM_ID aeFormType, bool abMultiple)
        : rActor(arActor), eFormType(aeFormType), bMultiple(abMultiple)
    {
    }
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

    Actor& rActor;
    ENUM_FORM_ID eFormType;
    bool bMultiple;
};

class ActorEquipManager
{
public:
    void UnequipFormType(Actor& arActor, ENUM_FORM_ID aeFormType, bool abMultiple);
};

// Unequips the items of one form type (all of them, or the first).
// src: PC_PDB_2019 0x140e1c690
void ActorEquipManager::UnequipFormType(Actor& arActor, ENUM_FORM_ID aeFormType, bool abMultiple)
{
    UnequipFormTypeFunctor kFunctor(arActor, aeFormType, abMultiple);
    BGSInventoryList* pList = arActor.inventoryList;
    if (pList)
    {
        BSAutoReadLock kLock(pList->rwLock);
        for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
        {
            const BGSInventoryItem* pItem = &*it;
            if (HasIndexedStackActivity(pItem, 0) && kFunctor(*pItem) != BSContainer::Continue)
                break;
        }
    }
}
}   // namespace ns_ActorEquipManager_UnequipFormType

// @f4 0x140e1c750
namespace ns_ActorEquipManager_ToggleEquipItem {
class Actor;
class BGSEquipSlot;
struct BGSInventoryInterface;
class ActorEquipManager;
class InventoryInterface { public: class Handle { public: unsigned id; }; };
class TESForm { public: char formHeader[0x1a]; unsigned char formType; };
class TESBoundObject : public TESForm {};
struct RefCounted {
    virtual ~RefCounted();
    mutable long refs;
    void release() const { if (!_InterlockedDecrement(&refs)) delete this; }
};
class TBO_InstanceData : public RefCounted {};
class BGSObjectInstance { public:
    TESBoundObject* object;
    TBO_InstanceData* instanceData;
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
    ~BGSObjectInstance() { TBO_InstanceData* data = instanceData; if (data && !_InterlockedDecrement(&data->refs)) delete data; }
};
struct EquippedItemData {
    BGSObjectInstance item;
    unsigned count;
    unsigned slots[1];
    bool equipped, locked;
    EquippedItemData() : item(0,0), count(0), equipped(false), locked(false) { slots[0] = 0; }
};
class BGSInventoryItem { public:
    class Stack : public RefCounted { public:
        Stack* nextStack;
    };
    TESBoundObject* object;
    Stack* stackData;
    template<class Visitor> void ForEachStack(const Visitor& visit) const {
        bool keepGoing = true;
        for (Stack* current = stackData; keepGoing && current; current = current->nextStack)
            keepGoing = visit(*current);
    }
    const Stack* GetStackAt(unsigned) const;
};
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_49;
struct BGSInventoryInterface {
    const BGSInventoryItem* RequestInventoryItem(const unsigned&) const;
    bool ForceMergeStacks(const unsigned&);
    void GetEquippedItemData(const unsigned&, unsigned, EquippedItemData&);
};
class BGSEquipSlot {
public:
    unsigned GetSlotCount() const;
    const BGSEquipSlot* GetBaseSlot(unsigned) const;
};
class Actor { public: bool ShouldQueueEquipObject(TESBoundObject*) const; };
extern BGSEquipSlot* BGSEquipType_GetEquipSlotForForm(TESBoundObject*,const TBO_InstanceData*);
extern void SendHUDMessage_ShowHUDMessage(const char*,const char*,bool,bool);
extern const char string_588[];
extern const char *sCantEquipGeneric_uValue_str,*sCantUnequipGeneric_uValue_str,*sCantEquipBrokenItem_uValue_str,*sCantEquipNonPA_uValue_str,*sCantEquipPA_uValue_str,*sCantEquipMods_uValue_str;
struct UnequipSlots {
    ActorEquipManager* manager;
    Actor*& actor;
    EquippedItemData& data;
    unsigned& amount;
    BGSEquipSlot*& slot;
    bool& queue;
};
extern void BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_919b325d(unsigned&, const UnequipSlots&);
extern bool BGSInventoryItem_Stack_operator_eq(const BGSInventoryItem::Stack*, const BGSInventoryItem::Stack&);
struct FindStack {
    const BGSInventoryItem::Stack* stack;
    unsigned& newStackID;
    bool operator()(const BGSInventoryItem::Stack& current) const {
        bool same = BGSInventoryItem_Stack_operator_eq(&current,*stack);
        if (!same) ++newStackID;
        return !same;
    }
};
class ActorEquipManager {
public:
    int CanEquip(Actor&,const InventoryInterface::Handle&,unsigned);
    bool EquipObject(Actor*,const BGSObjectInstance&,unsigned,unsigned,const BGSEquipSlot*,bool,bool,bool,bool,bool);
    bool UnequipObject(Actor*,const BGSObjectInstance&,unsigned,const BGSEquipSlot*,unsigned,bool,bool,bool,bool,const BGSEquipSlot*);
    bool ToggleEquipItem(Actor*,const InventoryInterface::Handle&,unsigned,const BGSEquipSlot*,bool,bool);
};

// src: PC_PDB_2019 0x140e1c750
bool ActorEquipManager::ToggleEquipItem(Actor* apActor, const InventoryInterface::Handle& arhItem, unsigned auiStackID, const BGSEquipSlot* apSlot, bool abAllowUnequip, bool abForceEquip)
{
    bool success = false;
    const BGSInventoryItem* item = BSTSingletonSDMBase_pinstanceS_49->RequestInventoryItem(arhItem.id);
    if (item) {
        const BGSInventoryItem::Stack* stack = item->GetStackAt(auiStackID);
        if (stack) {
            _InterlockedIncrement(&stack->refs);
            if (BSTSingletonSDMBase_pinstanceS_49->ForceMergeStacks(arhItem.id)) {
                unsigned newStackID = 0;
                FindStack find = {stack,newStackID};
                item->ForEachStack(find);
                auiStackID = newStackID;
            }
            stack->release();
        }
    }
    EquippedItemData equippedItemData;
    BSTSingletonSDMBase_pinstanceS_49->GetEquippedItemData(arhItem.id,auiStackID,equippedItemData);
    if (apActor && equippedItemData.item.object) {
        unsigned iamount = equippedItemData.item.object->formType == 44 ? equippedItemData.count : 1;
        BGSEquipSlot* pitemEquipSlot = BGSEquipType_GetEquipSlotForForm(equippedItemData.item.object,equippedItemData.item.instanceData);
        unsigned slotCount = pitemEquipSlot ? pitemEquipSlot->GetSlotCount() : 1;
        unsigned equippedCount = 0;
        for (unsigned bits=equippedItemData.slots[0]; bits; bits &= bits-1) ++equippedCount;
        bool shouldQueueEquip = apActor && apActor->ShouldQueueEquipObject(equippedItemData.item.object);
        int result = CanEquip(*apActor,arhItem,auiStackID);
        if (!result || (result == 5 && abForceEquip)) {
            success = true;
            if (slotCount > 1 && slotCount == equippedCount) {
                if (abAllowUnequip) {
                    if (!apSlot) {
                        UnequipSlots each = {this, apActor, equippedItemData, iamount, pitemEquipSlot, shouldQueueEquip};
                        BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_919b325d(equippedItemData.slots[0],each);
                    } else UnequipObject(apActor,equippedItemData.item,iamount,apSlot,~0u,shouldQueueEquip,false,true,false,0);
                } else success = false;
            } else if (equippedCount) {
                unsigned firstSlot = ~0u;
                for (unsigned i=0; i<3 && firstSlot>3; ++i)
                    firstSlot = (equippedItemData.slots[0] & (1u << (i))) ? i : ~0u;
                const BGSEquipSlot* oldSlot = pitemEquipSlot ? pitemEquipSlot->GetBaseSlot(firstSlot) : 0;
                bool changeSlot = apSlot && apSlot != oldSlot && slotCount>1;
                if (equippedItemData.count>equippedCount && changeSlot)
                    EquipObject(apActor,equippedItemData.item,auiStackID,iamount,apSlot,shouldQueueEquip,abForceEquip,true,false,abForceEquip);
                else if (abAllowUnequip) {
                    UnequipObject(apActor,equippedItemData.item,iamount,oldSlot,~0u,shouldQueueEquip,abForceEquip,true,false,0);
                    if (changeSlot)
                        EquipObject(apActor,equippedItemData.item,auiStackID,iamount,apSlot,shouldQueueEquip,abForceEquip,true,false,abForceEquip);
                } else success = false;
            } else EquipObject(apActor,equippedItemData.item,auiStackID,iamount,apSlot,shouldQueueEquip,abForceEquip,true,false,abForceEquip);
        } else {
            success = false;
            switch (result) {
            case 2: SendHUDMessage_ShowHUDMessage(sCantEquipMods_uValue_str,string_588,true,true); break;
            case 3: SendHUDMessage_ShowHUDMessage(sCantEquipPA_uValue_str,string_588,true,true); break;
            case 4: SendHUDMessage_ShowHUDMessage(sCantEquipNonPA_uValue_str,string_588,true,true); break;
            case 6: SendHUDMessage_ShowHUDMessage(sCantEquipBrokenItem_uValue_str,string_588,true,true); break;
            default: SendHUDMessage_ShowHUDMessage(equippedCount ? sCantUnequipGeneric_uValue_str : sCantEquipGeneric_uValue_str,string_588,true,true); break;
            }
        }
    }
    return success;
}
}   // namespace ns_ActorEquipManager_ToggleEquipItem

// @f4 0x140e1d780
namespace ns_ActorEquipManager_DoUnequip {
struct TESBoundObject
{
    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    long refCount;  // 08
};

struct InstanceDataPointer
{
    TBO_InstanceData* object;

    ~InstanceDataPointer()
    {
        TBO_InstanceData* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            delete current;
    }
};

struct BGSObjectInstance
{
    TESBoundObject* object;            // 00
    InstanceDataPointer instanceData;  // 08
};

struct ObjectEquipParams
{
    void* unk00;          // 00
    void* ammo;           // 08
    void* source;         // 10
    bool queueEquip;      // 18
};

class ActorHandleResult
{
public:
    ActorHandleResult();
    void SendUIMessage_SendInventoryUpdateMessage(TESBoundObject* object);

    uint32_t value;
};

class Actor
{
public:
    ActorHandleResult TESObjectREFR_GetHandle();
};

extern __declspec(thread) void* pSlotCurrentlyBeingReplaced;

void Actor_QueueUnequipObject(Actor* equipper, TESBoundObject* object, ObjectEquipParams& params);
void Actor_UnequipObject(Actor* equipper, TESBoundObject* object, ObjectEquipParams& params);
uint32_t Actor_GetMagicCastingSource_BGSEquipSlot(Actor* equipper, void* ammo);
void Actor_SetSelectedSpell(Actor* equipper, uint32_t count, void* extra);

class ActorEquipManager
{
public:
    void DoUnequip(Actor* equipper, BGSObjectInstance object, ObjectEquipParams& params) const;
};

// Unequips an object instance from the actor (the DoUnequip step for BGSObjectInstanceT<TESBoundObject>).
void ActorEquipManager::DoUnequip(Actor* equipper, BGSObjectInstance object, ObjectEquipParams& params) const
{
    if (params.queueEquip)
    {
        params.source = pSlotCurrentlyBeingReplaced;
        Actor_QueueUnequipObject(equipper, object.object, params);
    }
    else
        Actor_UnequipObject(equipper, object.object, params);
    if (object.object->formType == 0x1a && params.ammo)
        Actor_SetSelectedSpell(equipper, Actor_GetMagicCastingSource_BGSEquipSlot(equipper, params.ammo), 0);
    TESBoundObject* item = object.object;
    equipper->TESObjectREFR_GetHandle().SendUIMessage_SendInventoryUpdateMessage(item);
}
}   // namespace ns_ActorEquipManager_DoUnequip

// @f4 0x140e1fd50
namespace ns_AIProcess_ForEachEquippedItem_lambda_3891cba9 {
// AIProcess_ForEachEquippedItem_lambda_3891cba9: under the owner's spin lock, hands the owner's container and the visitor to BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3891cba9 and
// returns its result; 1 when there is no container. The owner, the container and the visitor are
// private stand-ins; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            BSSpinLock_Lock(lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

class Owner;
class Container;

class Visitor;

BSSpinLock* AIProcess_GetEquippedItemArrayLock(Owner* owner);
Container* AIProcess_GetEquippedItemArray(Owner* owner);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3891cba9(Container* container, Visitor& visitor);

uint32_t AIProcess_ForEachEquippedItem_lambda_3891cba9(Owner* owner, Visitor& visitor)
{
    AutoLock guard(AIProcess_GetEquippedItemArrayLock(owner));
    Container* container = AIProcess_GetEquippedItemArray(owner);
    uint32_t result;
    if (container)
    {
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3891cba9(container, visitor);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_3891cba9

// @f4 0x140e1fe90
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_cc268e97 {
struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_cc268e97(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_49ed00ed(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_lambda_cc268e97(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_cc268e97(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_lambda_49ed00ed(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_cc268e97

// @f4 0x140e20840
namespace ns_UnequipFormTypeFunctor_operator_call {
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
};
}

// src: PC_PDB_2019 (TESForm: the form type at 0x1a)
class TESForm
{
public:
    char cTESForm[0x1a];
    unsigned char cFormType;   // 0x1a
};

class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (TBO_InstanceData : BSIntrusiveRefCounted, virtual destructor)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long uiRefCount;   // 0x08
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }

    T* pPtr;
};

// src: PC_PDB_2019 (BGSObjectInstance: an object and its instance data)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance(const BGSObjectInstance& arInstance);

    TESForm* pObject;                                   // 0x00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;   // 0x08
};

// src: PC_PDB_2019 (BGSObjectInstanceT<T>)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(const BGSObjectInstance& arInstance) : BGSObjectInstance(arInstance) {}
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        enum Flag
        {
            FLAG_3 = 3,   // src: reasoned (the flag value this functor passes; its PDB name is not known)
        };
    };

    bool IsAnyStackFlagged(Stack::Flag aeFlag) const;

    TESBoundObject* pObject;   // 0x00
    void* spStackData;         // 0x08
};

class BGSEquipSlot;

// src: PC_PDB_2019 (Actor)
class Actor
{
public:
    bool ShouldQueueEquipObject(TESBoundObject* apObject) const;
};

// src: reasoned layout (the equip request ActorEquipManager::Unequip takes)
struct ObjectEquipParams
{
    unsigned int uiStackID;              // 0x00
    unsigned int uiCount;                // 0x04
    const BGSEquipSlot* pEquipSlot;      // 0x08
    const BGSEquipSlot* pSlotBeingReplaced;   // 0x10
    bool bQueueEquip;                    // 0x18
    bool bForceEquip;                    // 0x19
    bool bPlaySounds;                    // 0x1a
    bool bApplyNow;                      // 0x1b
    bool bLocked;                        // 0x1c
    bool bExtraWasDeleted;               // 0x1d
};

namespace ActorEquipManagerEvent
{
// src: reasoned layout (what ActorEquipManager sends when an object is equipped or unequipped)
struct Event
{
    unsigned short usChangeType;                // 0x00
    const BGSObjectInstance* pObjectInstance;   // 0x08
    Actor* pActor;                              // 0x10
    unsigned int uiStackID;                     // 0x18
};
}

template <class T>
class BSTEventSource
{
public:
    void Notify(const T& arEvent);
};

extern BSSpinLock EquipLock_ActorEquipManager;   // ActorEquipManager's equip lock
extern __declspec(thread) const BGSEquipSlot* pSlotCurrentlyBeingReplaced;   // the thread's slot being replaced

// src: PC_PDB_2019 (ActorEquipManager)
class ActorEquipManager
{
public:
    // src: PC_PDB_2019 0x140e1c0b0 (out of line in the game, where the functor's unit inlines it; defined in the class here
    // so that only the target is defined out of line)
    bool UnequipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiCount, const BGSEquipSlot* apSlot,
                           unsigned int auiStackID, bool abQueueEquip, bool abForceEquip, bool abPlaySounds, bool abApplyNow,
                           const BGSEquipSlot* apSlotBeingReplaced)
    {
        bool bResult = false;
        if (apActor && arObject.pObject)
        {
            BSAutoLock<BSSpinLock> kLock(EquipLock_ActorEquipManager);
            if (!apSlot)
                apSlot = GetDesiredUnequipSlot(apActor, arObject);
            ObjectEquipParams kParams;
            kParams.uiStackID = auiStackID;
            kParams.uiCount = auiCount;
            kParams.pEquipSlot = apSlot;
            kParams.pSlotBeingReplaced = 0;
            kParams.bQueueEquip = abQueueEquip && apActor->ShouldQueueEquipObject(static_cast<TESBoundObject*>(arObject.pObject));
            kParams.bForceEquip = abForceEquip;
            kParams.bPlaySounds = abPlaySounds;
            kParams.bApplyNow = abApplyNow;
            kParams.bLocked = false;
            kParams.bExtraWasDeleted = false;
            const BGSEquipSlot* pPrevious = pSlotCurrentlyBeingReplaced;
            if (apSlotBeingReplaced)
                pSlotCurrentlyBeingReplaced = apSlotBeingReplaced;
            Unequip(apActor, BGSObjectInstanceT<TESBoundObject>(arObject), kParams);
            ActorEquipManagerEvent::Event kEvent;
            kEvent.usChangeType = 1;
            kEvent.pObjectInstance = &arObject;
            kEvent.pActor = apActor;
            kEvent.uiStackID = 0;
            kEventSource.Notify(kEvent);
            pSlotCurrentlyBeingReplaced = pPrevious;
            bResult = kParams.bExtraWasDeleted;
        }
        return bResult;
    }

protected:
    const BGSEquipSlot* GetDesiredUnequipSlot(Actor* apActor, const BGSObjectInstance& arObject);
    template <class T, class P>
    void Unequip(Actor* apActor, T aObject, P& arParams);

public:
    char cPad00[8];
    BSTEventSource<ActorEquipManagerEvent::Event> kEventSource;   // 0x08
};

extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_71;   // the ActorEquipManager singleton

// src: PC_PDB_2019 (UnequipFormTypeFunctor, 16 bytes)
class UnequipFormTypeFunctor
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

    Actor& rActor;            // 0x00
    ENUM_FORM_ID eFormType;   // 0x08
    bool bMultiple;           // 0x0c
};

// src: PC_PDB_2019 0x140e20840
BSContainer::ForEachResult UnequipFormTypeFunctor::operator()(const BGSInventoryItem& arItem)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    if (arItem.pObject && arItem.pObject->cFormType == eFormType && !arItem.IsAnyStackFlagged(BGSInventoryItem::Stack::FLAG_3))
    {
        {   // Q14: the instance in its own scope (released before the bMultiple test, as in the game)
            BGSObjectInstance kInstance(arItem.pObject, 0);
            BSTSingletonSDMBase_pinstanceS_71->UnequipObject(&rActor, kInstance, 1, 0, 0xffffffff, false, false, true, false, 0);
        }
        if (!bMultiple)
            eResult = BSContainer::Stop;
    }
    return eResult;
}
}   // namespace ns_UnequipFormTypeFunctor_operator_call

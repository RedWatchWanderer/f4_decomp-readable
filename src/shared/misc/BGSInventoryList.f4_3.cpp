// Functions of shared/misc/BGSInventoryList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x1401abb40
namespace ns_BGSInventoryList_GetCount {
// The engine's reader/writer lock.  src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes: the owning thread's id,
// then the lock count). LockForRead is 0x141b10930 and UnlockRead is 0x141b10bf0.
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t owningThread;
    volatile uint32_t lockCount;
};

// The scoped guard policy that takes the reader side of the lock.
// src: PC_PDB_2019 (BSAutoLockReadLockPolicy<BSReadWriteLock>; the game inlines both halves at the call site,
// its out-of-line forms are 0x14000af90-style entries in the symbol registry).
template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

// src: PC_PDB_2019 (class TESBoundObject, 104 bytes, base TESObject)
class TESBoundObject;

// One entry of an actor's inventory.  src: PC_PDB_2019 (class BGSInventoryItem, 16 bytes)
class BGSInventoryItem {
public:
    unsigned int SumStackCounts() const;  // 0x1401a61d0

    class TESBoundObject* object;
    uint32_t count;
    uint32_t flags;
};

// The engine's dynamic array: the allocator's block first, then the shared element count.
// src: PC_PDB_2019 (class BSTArray<T, Allocator>, base BSTArrayHeapAllocator at 0, BSTArrayBase at 0x10)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const { return static_cast<T*>(this->data); }
    T& operator[](uint32_t index) const { return begin()[index]; }
};

// src: PC_PDB_2019 (struct BGSInventoryListEvent, nested Event)
struct BGSInventoryListEvent {
    struct Event {
        enum EventID id;
    };

    enum EventID { kAdd, kRemove, kMove, kEquip, kUnk };
};

// The engine's event dispatcher.  src: PC_PDB_2019 (class BSTEventSource<T>, 0x58 bytes: the lock at +0,
// the sink list at +8, the pending registers at +0x20, the pending unregisters at +0x38, the notify depth at +0x50)
template <class Event>
class BSTEventSource {
public:
    BSSpinLock kLock;
    BSSimpleList<Event*> sinks;
    BSSimpleList<Event*>* reg;
    BSSimpleList<Event*> pendingSinks;
    BSSimpleList<Event*>* unreg;
    BSSimpleList<Event*> pendingUnreg;
    BSSimpleList<Event*>* pendingUnregTail;
    uint8_t notifyDepth;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 4 bytes)
template <class T, class Base>
class BSPointerHandle {
public:
    uint32_t id;
};

// src: PC_PDB_2019 (class BGSInventoryList, 128 bytes, base BSTEventSource<BGSInventoryListEvent::Event>)
class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event> {
public:
    // src: PC_PDB_2019 0x1401abb40
    unsigned int GetCount(const TESBoundObject* apObject) const;

    unsigned int FindItemIndex(const TESBoundObject* apObject) const;  // 0x1401abc40

    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;
    float fCachedWeight;
    BSPointerHandle<class TESObjectREFR, class BSUntypedPointerHandle> hOwner;
    mutable BSReadWriteLock RWLock;
};

// The total stack count of one object in the inventory, read under the lock's reader side.
// src: PC_PDB_2019 0x1401abb40
unsigned int BGSInventoryList::GetCount(const TESBoundObject* apObject) const
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(RWLock);
    const uint32_t index = FindItemIndex(apObject);
    if (index < DataA.size) {
        return DataA[index].SumStackCounts();
    }
    return 0;
}
}   // namespace ns_BGSInventoryList_GetCount

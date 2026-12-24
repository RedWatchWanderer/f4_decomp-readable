// Functions of game/ai/combat/CombatPositionMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <new>
#include "Setting.h"

// @f4 0x1408c04f0
namespace ns_CombatPositionMap_HasReservedPosition {
// The handle value types.  src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 4 bytes)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
};

class Actor {
public:
    BSPointerHandle<Actor> GetActorHandle();
};

// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes; the field names are reasoned).
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

// The read-lock policy of the engine's scoped lock guard.  src: PC_PDB_2019 (BSAutoLockReadLockPolicy<BSReadWriteLock>)
template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// The reserved position value (16 bytes per the entry size; its fields are not used here).
struct CombatPosition {
    uint64_t uiData0;  // 00 (placeholder: not used here)
    uint64_t uiData8;  // 08 (placeholder: not used here)
};

class CombatPositionMap {
public:
    enum POSITION {
        POSITION_0,  // value names are guesses
        POSITION_1,
        POSITION_COUNT
    };

    // The map key: the actor's handle and the position (field names are guesses).
    struct Key {
        Key(const BSPointerHandle<Actor>& ahActor, POSITION aePosition) : hActor(ahActor), ePosition(aePosition) {}

        bool operator==(const Key& aRhs) const
        {
            return hActor.uiHandle == aRhs.hActor.uiHandle && ePosition == aRhs.ePosition;
        }

        BSPointerHandle<Actor> hActor;  // 00
        POSITION ePosition;             // 04
    };

    // BSTHashMap<Key,CombatPosition,BSTDefaultScatterTable>: only what the lookup reads (names are guesses).
    struct Entry {
        Key key;               // 00
        CombatPosition value;  // 08
        Entry* pNext;          // 18
    };

    struct PositionTable {
        Entry* Find(const Key& aKey) const
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&aKey), 0);
            Entry* pFound = 0;
            if (pTable) {
                Entry* pEntry = &pTable[uiHash & (uiSize - 1)];
                if (pEntry && pEntry->pNext) {
                    do {
                        if (pEntry->key == aKey) {
                            pFound = pEntry;
                            break;
                        }
                        pEntry = pEntry->pNext;
                    } while (pEntry && pEntry != pTerminator);
                }
            }
            return pFound;
        }

        uint64_t uiHashPolicy;      // 00 (placeholder: the empty hash policy base)
        uint32_t uiPad08;           // 08 (placeholder)
        uint32_t uiSize;            // 0C
        uint32_t uiFree;            // 10
        uint32_t uiLastFree;        // 14
        Entry* pTerminator;         // 18
        uint64_t uiAllocator;       // 20 (placeholder: the allocator's state)
        Entry* pTable;              // 28
    };

    bool HasReservedPosition(Actor* apActor, POSITION aePosition) const;

    uint64_t uiSingleton;           // 00 (placeholder: the BSTSingletonSDM base)
    PositionTable Map;              // 08
    mutable BSReadWriteLock Lock;   // 38
};

// src: PC_PDB_2019 0x1408c04f0
bool CombatPositionMap::HasReservedPosition(Actor* apActor, POSITION aePosition) const
{
    bool bResult = false;
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(Lock);
    BSPointerHandle<Actor> hactor = apActor->GetActorHandle();
    if (aePosition < POSITION_COUNT) {
        bResult = Map.Find(Key(hactor, aePosition)) != 0;
    } else {
        for (unsigned int i = 0; i < POSITION_COUNT; ++i) {
            if (bResult)
                break;
            bResult = Map.Find(Key(hactor, (POSITION)i)) != 0;
        }
    }
    return bResult;
}
}   // namespace ns_CombatPositionMap_HasReservedPosition

// @f4 0x1408c08d0
namespace ns_CombatPositionMap_UnreservePosition_CombatPositionMap {
// The handle value types.  src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 4 bytes)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
};

class Actor;

// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes; the field names are reasoned).
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

// The write-lock policy of the engine's scoped lock guard.  src: PC_PDB_2019 (BSAutoLockWriteLockPolicy<BSReadWriteLock>)
template <class T>
struct BSAutoLockWriteLockPolicy {
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// The reserved position value (16 bytes per the entry size; its fields are not used here).
struct CombatPosition {
    uint64_t uiData0;  // 00 (placeholder: not used here)
    uint64_t uiData8;  // 08 (placeholder: not used here)
};

class CombatPositionMap {
public:
    enum POSITION {
        POSITION_0,  // value names are guesses
        POSITION_1,
        POSITION_COUNT
    };

    // The map key: the actor's handle and the position (field names are guesses).
    struct Key {
        Key(BSPointerHandle<Actor> ahActor, POSITION aePosition) : hActor(ahActor), ePosition(aePosition) {}

        bool operator==(const Key& aRhs) const
        {
            return hActor.uiHandle == aRhs.hActor.uiHandle && ePosition == aRhs.ePosition;
        }

        BSPointerHandle<Actor> hActor;  // 00
        POSITION ePosition;             // 04
    };

    // Entry layout for BSTHashMap<Key,CombatPosition,BSTDefaultScatterTable> (field names inferred).
    struct Entry {
        Key key;               // 00
        CombatPosition value;  // 08
        Entry* pNext;          // 18
    };

    struct PositionTable {
        __forceinline void Remove(const Key& aKey)
        {
            unsigned int hash;
            BSCRC32::GenerateCRC(hash, *reinterpret_cast<const uint64_t*>(&aKey), 0);
            if (!pTable)
                return;
            Entry* entry = &pTable[hash & (uiSize - 1)];
            if (!entry->pNext)
                return;
            Entry* previous = 0;
            while (!(entry->key == aKey)) {
                previous = entry;
                entry = entry->pNext;
                if (entry == pTerminator)
                    return;
            }
            Entry* next = entry->pNext;
            if (next == pTerminator) {
                if (previous)
                    previous->pNext = pTerminator;
                entry->pNext = 0;
            } else {
                entry->pNext = 0;
                memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                next->pNext = 0;
            }
            ++uiFree;
        }

        uint64_t tableState;        // 00 (opaque table state)
        char kernelTraits;          // 08 placeholder (scatter kernel traits; meaning unknown)
        uint32_t uiSize;            // 0C
        uint32_t uiFree;            // 10
        uint32_t uiLastFree;        // 14
        Entry* pTerminator;         // 18
        char allocatorState;        // 20 placeholder (allocator; meaning unknown)
        Entry* pTable;              // 28
    };

    void UnreservePosition(BSPointerHandle<Actor> ahActor, POSITION aePosition);

    char singletonState;        // 00 placeholder (BSTSingletonSDM base)
    PositionTable Map;          // 08
    BSReadWriteLock Lock;       // 38
};

// src: PC_PDB_2019 0x1408c08d0
void CombatPositionMap::UnreservePosition(BSPointerHandle<Actor> ahActor, POSITION aePosition)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(Lock);
    if (aePosition < POSITION_COUNT) {
        Map.Remove(Key(ahActor, aePosition));
    } else {
        for (unsigned int i = 0; i < POSITION_COUNT; ++i)
            Map.Remove(Key(ahActor, static_cast<POSITION>(i)));
    }
}
}   // namespace ns_CombatPositionMap_UnreservePosition_CombatPositionMap

// @f4 0x1408c1650
namespace ns_CombatPositionMap_SaveGame {
class HandleManager;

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

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};


// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(BSPointerHandle<Actor> handle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BGSSaveGameBuffer; its members are not needed here)
class BGSSaveGameBuffer
{
public:
    // src: PC_PDB_2019 0x140d09c70
    void SaveVariableSizedValue(unsigned int auiValue);
    // src: PC_PDB_2019 0x140d09aa0
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);
    // src: PC_PDB_2019 0x140d09eb0
    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiAlign, unsigned int auiFlags);
};

// src: PC_PDB_2019 (CombatPosition; 0x10 bytes)
// src: reasoned names (four values its own SaveGame writes; they are not read here)
class CombatPosition
{
public:
    // src: PC_PDB_2019 0x1408bf8a0
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    float fData0;               // 00
    float fData1;               // 04
    float fData2;               // 08
    float fData3;               // 0c
};

// src: PC_PDB_2019 (BSTScatterTableDefaultKVStorage)
struct BSTScatterTableDefaultKVStorage
{
};

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<Key>)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key,Value,BSTScatterTableDefaultKVStorage>: key 00, value 08, link 18)
// src: modding-community layout (a slot is free while its chain link is empty)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* pNext;    // 18
};

// src: PC_PDB_2019 (BSTScatterTableHeapAllocator<Entry>)
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: PC_PDB_2019 (BSTScatterTableTraits<Key,Value,Storage,HashPolicy,Allocator,8>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

// src: PC_PDB_2019 (BSTScatterTableBase<Traits>; 0x28 bytes, the entries at 20)
// src: modding-community layout (the BSTScatterTableKernel members)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::EntryType EntryType;

    // src: reasoned name (walks the used slots; it stops at the end of the slot array)
    struct const_iterator
    {
        const_iterator(EntryType* apEntry, EntryType* apEnd) : pEntry(apEntry), pEnd(apEnd) {}

        const EntryType& operator*() const { return *pEntry; }
        const_iterator& operator++()
        {
            do {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

        EntryType* pEntry;
        EntryType* pEnd;
    };

    // src: reasoned name (the first used slot, or no slot when the table has no slot array)
    const_iterator begin() const
    {
        const_iterator it(0, 0);
        if (pTable) {
            it.pEnd = pTable + uiCapacity;
            it.pEntry = pTable;
            // Q14: the search for the first used slot stops through a found flag; the plain
            // 'while (entry < end && entry is free) ++entry;' is compiled with its test moved to the bottom.
            bool bFound = false;
            while (!bFound && it.pEntry < it.pEnd) {
                if (it.pEntry->pNext)
                    bFound = true;
                else
                    ++it.pEntry;
            }
        }
        return it;
    }

    // src: reasoned name (one past the last slot, or no slot when the table has no slot array)
    const_iterator end() const
    {
        EntryType* pEnd = pTable ? pTable + uiCapacity : 0;
        return const_iterator(pEnd, pEnd);
    }

    // src: reasoned name (the number of used slots)
    unsigned int QSize() const { return uiCapacity - uiFree; }

    // Calls the functor for every used slot of the table.
    template <class F>
    void ForEachImpl(const F& aFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
            aFunctor(*it);
    }

    uint32_t uiPad00;           // 00
    uint32_t uiCapacity;        // 04  number of slots
    uint32_t uiFree;            // 08  number of free slots
    uint32_t uiLastFree;        // 0c
    void* pSentinel;            // 10
    void* pAllocatorPad;        // 18
    EntryType* pTable;          // 20
};

// src: PC_PDB_2019 (BSTSingletonSDMOpStaticBuffer<T>)
template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

// src: PC_PDB_2019 (BSTSingletonSDMBase)
struct BSTSingletonSDMBase
{
};

// src: PC_PDB_2019 (BSTSingletonSDM<T,Policy>)
template <class T, template <class> class Policy>
struct BSTSingletonSDM : public Policy<T>, public BSTSingletonSDMBase
{
};

// src: PC_PDB_2019 (BSReadWriteLock; 8 bytes)
// src: modding-community layout (the writer thread and the lock count)
class BSReadWriteLock
{
public:
    uint32_t uiWriterThread;    // 00
    uint32_t uiLockValue;       // 04
};

// src: PC_PDB_2019 (CombatPositionMap; 0x40 bytes, Map at 08, Lock at 38)
class CombatPositionMap : public BSTSingletonSDM<CombatPositionMap, BSTSingletonSDMOpStaticBuffer>
{
public:
    // src: PC_PDB_2019 (CombatPositionMap::Key; 8 bytes)
    // src: reasoned names (the actor the position belongs to and the kind of position)
    struct Key
    {
        BSPointerHandle<Actor> hActor;  // 00
        uint32_t uiType;                // 04
    };

    typedef BSTScatterTableEntry<Key, CombatPosition, BSTScatterTableDefaultKVStorage> EntryType;
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, CombatPosition, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<Key>, BSTScatterTableHeapAllocator<EntryType>, 8> > TableType;

    // src: PC_PDB_2019 (BSTHashMap<CombatPositionMap::Key,CombatPosition,BSTDefaultScatterTable>; 0x30 bytes)
    // src: modding-community layout (eight bytes ahead of the scatter table)
    struct HashMap
    {
        void* pHashPolicyPad;   // 00
        TableType kTable;       // 08
    };

    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    HashMap Map;                // 08
    BSReadWriteLock Lock;       // 38
};

// src: reasoned name (the closure type of the lambda SaveGame hands to ForEachImpl; it saves each entry into the
// save buffer it captured by reference)
struct CombatPositionMapSaveLambda
{
    BGSSaveGameBuffer*& rpSaveGameBuffer;

    template <class Entry>
    void operator()(const Entry& arEntry) const
    {
        // Q14: the position is bound to a reference before the actor is saved; naming arEntry.value at the call
        // leaves one saved register out and the frame shrinks.
        const CombatPosition& rPosition = arEntry.value;
        // Save the actor as its form ID; the holder drops the reference again.
        // Q14: the holder lives in a block of its own so the reference is dropped before the type is saved;
        // without the block the release moves to the end of the entry.
        {
            // Q14: the looked-up pointer is copied into a second holder that owns the release; one holder
            // handed straight to the lookup is compiled with other registers and stack slots.
            BSScopedHandleRef<Actor> spref(LookupActorByHandle(arEntry.key.hActor));
            rpSaveGameBuffer->SaveFormID(spref, 0);
        }
        // Then the kind of position and the position itself.
        rpSaveGameBuffer->SaveDataEndian(&arEntry.key.uiType, 4, 4, 0);
        rPosition.SaveGame(rpSaveGameBuffer);
    }
};

// src: PC_PDB_2019 0x1408c1650
void CombatPositionMap::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    // Save the number of positions, then every position with its actor and type.
    apSaveGameBuffer->SaveVariableSizedValue(Map.kTable.QSize());
    CombatPositionMapSaveLambda save = {apSaveGameBuffer};
    Map.kTable.ForEachImpl(save);
}
}   // namespace ns_CombatPositionMap_SaveGame

// @f4 0x1408c1d10
namespace ns_CombatPositionTracker_ctor {
// src: PC_PDB_2019 (CombatPositionTracker::CombatPositionTracker(CombatController*)): tracks the position of a combat
// controller's actor; listens for its path-state and movement events and reserves the actor's current position in the
// combat position map.

extern volatile long NiRefObject_ms_uiObjects;   // NiRefObject::ms_uiObjects

// src: modding community (NiRefObject)
class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSHandleRefObject: the low 10 bits of the count are references)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    virtual ~TESForm();

    char unk08[0x20 - 0x08];
};

// src: PC_PDB_2019 (Actor, reduced: TESObjectREFR's BSHandleRefObject base at +0x20, data.location at +0xd0)
class Actor : public TESForm, public BSHandleRefObject
{
public:
    char unk30[0xd0 - 0x30];
    NiPoint3 location;   // d0 data.location
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(NiPointer&& arPointer)
    {
        T* p = arPointer.m_pObject;
        arPointer.m_pObject = 0;
        m_pObject = p;
        return *this;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (handle templates, as the callee's name spells them)
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle hHandle;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arSmartPointer);
};

// Reasoned: looks an actor up through its handle; the reference it took is held by spActor.
struct ActorLookup
{
    ActorLookup(BSPointerHandle<Actor> ahActor)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spActor);
        pActor = spActor;
    }

    NiPointer<Actor> spActor;   // 00
    Actor* pActor;              // 08
};

// Reasoned: keeps an actor looked up through its handle alive while it is used.
struct ActorReferenceLock
{
    ActorReferenceLock(BSPointerHandle<Actor> ahActor)
    {
        ActorLookup lookup(ahActor);
        pActor = lookup.pActor;
        spActor = static_cast<NiPointer<Actor>&&>(lookup.spActor);
    }

    NiPointer<Actor> spActor;   // 00
    Actor* pActor;              // 08
};

// src: PC_PDB_2019 (CombatPositionMap)
class CombatPositionMap
{
public:
    enum POSITION
    {
        POSITION_CURRENT
    };

    void ReservePosition(Actor* apActor, const NiPoint3& arPosition, POSITION aePosition);
};

extern CombatPositionMap* BSTSingletonSDMBase_pinstanceS_114;   // the combat position map

// src: PC_PDB_2019 (CombatPtr, reduced)
class CombatPtr
{
public:
    CombatPtr* CombatPtr_ctor_void(void* apObject);

    void* pThread;   // 00
    void* pObject;   // 08
};

// src: PC_PDB_2019
class CombatDelegateBase
{
public:
    CombatPtr Ptr;   // 00
};

template <class Event>
class CombatDelegate : public CombatDelegateBase
{
public:
    void (*pFunction)(const CombatPtr&, Event&);   // 10
};

class CombatPositionTracker;

// src: PC_PDB_2019
class CombatEventSource
{
protected:
    void Register(unsigned int auiEventID, const CombatDelegateBase& arDelegate);

    friend class CombatPositionTracker;
};

// src: PC_PDB_2019 (CombatController, reduced)
class CombatController : public CombatEventSource
{
public:
    char unk00[0x68];
    BSPointerHandle<Actor> hActor;   // 68
};

class CombatPathStateChangeEvent;
class CombatMovementEvent;

extern unsigned int CombatEventT_CombatPathStateChangeEvent_uiEventID;   // CombatPathStateChangeEvent's combat event ID
extern unsigned int CombatEventT_CombatMovementEvent_uiEventID;   // CombatMovementEvent's combat event ID

// src: PC_PDB_2019
namespace CombatDelegateUtilities
{
    template <class Object, class Result, class Arg>
    class CombatDelegateFactory1
    {
    public:
        template <Result (Object::*Function)(Arg)>
        static void EvaluateFunction(const CombatPtr& arPtr, Arg aArg);
    };
}

// src: PC_PDB_2019
class CombatPositionTracker : public NiRefObject
{
public:
    CombatPositionTracker(CombatController* apController);
    virtual ~CombatPositionTracker();

    void ProcessEvent(const CombatPathStateChangeEvent& arEvent);
    void ProcessEvent(const CombatMovementEvent& arEvent);

    BSPointerHandle<Actor> hActor;   // 10
};

CombatPositionTracker::CombatPositionTracker(CombatController* apController) : hActor(apController->hActor)
{
    CombatDelegate<const CombatPathStateChangeEvent> pathDelegate;
    pathDelegate.Ptr.CombatPtr_ctor_void(this);
    pathDelegate.pFunction = &CombatDelegateUtilities::CombatDelegateFactory1<
        CombatPositionTracker, void, const CombatPathStateChangeEvent&>::EvaluateFunction<&CombatPositionTracker::ProcessEvent>;
    apController->Register(CombatEventT_CombatPathStateChangeEvent_uiEventID, pathDelegate);

    CombatDelegate<const CombatMovementEvent> movementDelegate;
    movementDelegate.Ptr.CombatPtr_ctor_void(this);
    movementDelegate.pFunction = &CombatDelegateUtilities::CombatDelegateFactory1<
        CombatPositionTracker, void, const CombatMovementEvent&>::EvaluateFunction<&CombatPositionTracker::ProcessEvent>;
    apController->Register(CombatEventT_CombatMovementEvent_uiEventID, movementDelegate);

    ActorReferenceLock actorLock(hActor);
    BSTSingletonSDMBase_pinstanceS_114->ReservePosition(actorLock.pActor, actorLock.pActor->location, CombatPositionMap::POSITION_CURRENT);
}
}   // namespace ns_CombatPositionTracker_ctor

// @f4 0x1408c1e20
namespace ns_CombatPositionTracker_dtor {
class HandleManager;
class CombatObject;
class CombatEventSource;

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
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0, the members start at 2d0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 (base sub-objects: MagicTarget at 110, ActorState at 128, six event sinks from 138,
    // IPostAnimationChannelUpdateFunctor at 168 and four event sources of 0x58 bytes each from 170)
    void* magicTarget;                      // 110  MagicTarget (its virtual table pointer)
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    void* actorState;                       // 128  ActorState (its virtual table pointer)
    uint64_t unk130;                        // 130
    void* movementDataChangedEventSink;     // 138  BSTEventSink<BSMovementDataChangedEvent>
    void* transformDeltaEventSink;          // 140  BSTEventSink<BSTransformDeltaEvent>
    void* subGraphActivationUpdateSink;     // 148  BSTEventSink<BSSubGraphActivationUpdate>
    void* characterMoveFinishEventSink;     // 150  BSTEventSink<bhkCharacterMoveFinishEvent>
    void* nonSupportContactEventSink;       // 158  BSTEventSink<bhkNonSupportContactEvent>
    void* characterStateChangeEventSink;    // 160  BSTEventSink<bhkCharacterStateChangeEvent>
    void* postAnimationChannelUpdateFunctor;   // 168  IPostAnimationChannelUpdateFunctor
    // BSTEventSource<MovementMessageUpdateRequestImmediate>, 170 to 1c8
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    uint64_t unk1a8;                        // 1a8
    uint64_t unk1b0;                        // 1b0
    uint64_t unk1b8;                        // 1b8
    uint64_t unk1c0;                        // 1c0
    // BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, 1c8 to 220
    uint64_t unk1c8;                        // 1c8
    uint64_t unk1d0;                        // 1d0
    uint64_t unk1d8;                        // 1d8
    uint64_t unk1e0;                        // 1e0
    uint64_t unk1e8;                        // 1e8
    uint64_t unk1f0;                        // 1f0
    uint64_t unk1f8;                        // 1f8
    uint64_t unk200;                        // 200
    uint64_t unk208;                        // 208
    uint64_t unk210;                        // 210
    uint64_t unk218;                        // 218
    // BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, 220 to 278
    uint64_t unk220;                        // 220
    uint64_t unk228;                        // 228
    uint64_t unk230;                        // 230
    uint64_t unk238;                        // 238
    uint64_t unk240;                        // 240
    uint64_t unk248;                        // 248
    uint64_t unk250;                        // 250
    uint64_t unk258;                        // 258
    uint64_t unk260;                        // 260
    uint64_t unk268;                        // 268
    uint64_t unk270;                        // 270
    // BSTEventSource<ActorCPMEvent>, 278 to 2d0
    uint64_t unk278;                        // 278
    uint64_t unk280;                        // 280
    uint64_t unk288;                        // 288
    uint64_t unk290;                        // 290
    uint64_t unk298;                        // 298
    uint64_t unk2a0;                        // 2a0
    uint64_t unk2a8;                        // 2a8
    uint64_t unk2b0;                        // 2b0
    uint64_t unk2b8;                        // 2b8
    uint64_t unk2c0;                        // 2c0
    uint64_t unk2c8;                        // 2c8
    // src: PC_PDB_2019 (the members)
    uint32_t m_uFlags;                      // 2d0  NiTFlags<unsigned int,Actor>

    uint32_t unk2d4;                        // 2d4
    uint64_t unk2d8;                        // 2d8
    uint64_t unk2e0;                        // 2e0
    uint64_t unk2e8;                        // 2e8
    uint64_t unk2f0;                        // 2f0
    uint64_t unk2f8;                        // 2f8
    uint64_t unk300;                        // 300
    uint64_t unk308;                        // 308
    uint64_t unk310;                        // 310
    uint64_t unk318;                        // 318
    uint64_t unk320;                        // 320
    // src: reasoned name (the object that sends this actor's combat events; trackers watching the actor
    // register with it)
    CombatEventSource* pCombatEventSource;  // 328
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtrProxy
{
public:
    // src: reasoned name (looks the object up by a copy of its handle; the pointer comes back holding one reference)
    // Q14: only the looked-up pointer is filled in; also setting pObject, as the proxy built from a cached pointer
    // does, compiles to one store more (the plain pointer is written to the stack and never read).
    explicit CombatHandlePtrProxy(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
    }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

class CombatPtr;

// src: PC_PDB_2019 0x1409b3be0 (CombatPtr's constructor from a combat object)
void CombatPtr_ctor_void(CombatPtr* apPtr, CombatObject* apObject);

// src: PC_PDB_2019 (CombatPtr: the reference to a combat object that combat events are registered with)
// src: reasoned layout (two words, 0x10 bytes)
class CombatPtr
{
public:
    CombatPtr(CombatObject* apObject) { CombatPtr_ctor_void(this, apObject); }

    void* pObject;                      // 00
    void* pManager;                     // 08
};

// src: PC_PDB_2019 (CombatEventSource)
class CombatEventSource
{
    friend class CombatPositionTracker;

protected:
    // src: PC_PDB_2019 0x14087ecd0
    void Unregister(uint32_t auiEventType, const CombatPtr& arObject);
};

// src: PC_PDB_2019 (CombatPositionMap)
class CombatPositionMap
{
public:
    // src: PC_PDB_2019 (CombatPositionMap::POSITION)
    // src: reasoned names (the kinds of position an actor can hold reserved)
    enum POSITION
    {
        POSITION_MOVE = 0,
        POSITION_LOF = 1,
        POSITION_ANY = 2
    };

    // src: PC_PDB_2019 0x1408c08d0
    void UnreservePosition(BSPointerHandle<Actor> ahActor, POSITION aePosition);
};

// src: reasoned name (the two combat event types the tracker listens for)
extern uint32_t CombatEventT_CombatPathStateChangeEvent_uiEventID;
extern uint32_t CombatEventT_CombatMovementEvent_uiEventID;
// src: PC_PDB_2019 (CombatPositionMap* pinstanceS)
extern CombatPositionMap* BSTSingletonSDMBase_pinstanceS_114;

// src: PC_PDB_2019 (CombatObjectBase)
// src: reasoned layout (the virtual table, then a reference count)
class CombatObjectBase
{
public:
    // src: PC_PDB_2019 0x14108a530
    virtual ~CombatObjectBase();

    uint32_t uiRefCount;                // 08
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public CombatObjectBase
{
};

// src: PC_PDB_2019 (CombatPositionTracker; 0x18 bytes)
class CombatPositionTracker : public CombatObject
{
public:
    virtual ~CombatPositionTracker();

    BSPointerHandle<Actor> hActor;      // 10
};

// src: PC_PDB_2019 0x1408c1e20
CombatPositionTracker::~CombatPositionTracker()
{
    // Look up the tracked actor.
    CombatHandlePtrProxy<Actor> actor(hActor);
    // Q14: the looked-up reference is handed to a separate owning holder; with one 8-byte holder alone the pointer
    // is kept in a parameter home slot instead of the frame (the stack layout differs).
    BSScopedHandleRef<Actor> spactor(actor.spObject);
    // Stop listening to the actor's combat events.
    if (spactor && spactor->pCombatEventSource) {
        spactor->pCombatEventSource->Unregister(CombatEventT_CombatPathStateChangeEvent_uiEventID, CombatPtr(this));
        spactor->pCombatEventSource->Unregister(CombatEventT_CombatMovementEvent_uiEventID, CombatPtr(this));
    }
    // Give up any position the actor still holds reserved.
    BSTSingletonSDMBase_pinstanceS_114->UnreservePosition(hActor, CombatPositionMap::POSITION_ANY);
}
}   // namespace ns_CombatPositionTracker_dtor

// @f4 0x1408c1f10
namespace ns_CombatPositionTracker_ProcessEvent {
class NiPoint3A // src: PDB 1.10.155
{
public:
    float x, y, z, w;
};

class BSPathingLocation // src: PDB 1.10.155
{
public:
    NiPoint3 Location;
    const void* pNavMesh;
    const void* pNavMeshes;
    void* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;

    BSPathingLocation();
    ~BSPathingLocation();
};

class OBJ_REFR // src: PDB 1.10.155
{
public:
    NiPoint3A Angle;
    NiPoint3 Location;
    float LocationPad;
    void* pObjectReference;
};

class Actor // src: PDB 1.10.155
{
public:
    char unused[0xc0];
    OBJ_REFR data;
};

class CombatFlagsT // src: PDB 1.10.155
{
public:
    unsigned int Flags;
};

class CombatRequestFlags // src: PDB 1.10.155
{
public:
    unsigned int Flags;
};

class CombatPathingRequest // src: PDB 1.10.155
{
public:
    char unused[0x144];
    CombatRequestFlags Flags;
};

class CombatPath // src: PDB 1.10.155
{
public:
    virtual ~CombatPath();
    virtual void DeleteThis();
    virtual unsigned int GetObjectType();
    virtual void SaveGame(void* buffer);
    virtual void LoadGame(void* buffer);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void* GetPathDestination(unsigned int index);
    virtual bool GetPathDestination_2(BSPathingLocation* destination);
    virtual bool GetPathDistance(float* distance);
    virtual bool CheckFinalPathSegment();
    virtual bool CalculatePathLocation(float t, NiPoint3* location);
    virtual void SetSpeed(float speed);
    virtual void SetSpeed_2(unsigned int speed);
    virtual void SetAccelerationDecelerationMult(float accel, float decel);
    virtual void* GetPathRequest(unsigned int index);
    virtual CombatPathingRequest* GetRequest();

    unsigned int uiRefCount;
    unsigned int uiUnused0;
    unsigned __int64 hActor;
    unsigned int eState;
    unsigned int eLastState;
    unsigned int eSpeed;
    unsigned int RetryTimer;
    unsigned int WaitTimer;
    unsigned int uiUnused1;
    void* spPathController;
    CombatFlagsT Flags;
};

class CombatAnimatedPath // src: PDB 1.10.155
{
public:
    static unsigned int GetClassType();
};

class CombatPathUtilities // src: PDB 1.10.155
{
public:
    static CombatPath* GetChildPath(const CombatPath* pPath);
};

class CombatPathStateChangeEvent // src: PDB 1.10.155
{
public:
    Actor* pAttacker;
    CombatPath* pPath;
    unsigned int uiOldState;
    unsigned int uiNewState;
};

struct CombatPositionMap // src: PDB 1.10.155
{
    enum POSITION { PRIMARY = 0, SECONDARY = 1 };

    void ReservePosition(Actor* pAttacker, const NiPoint3& location, POSITION position);
    void UnreservePosition(Actor* pAttacker, POSITION position);
};

extern CombatPositionMap* BSTSingletonSDMBase_pinstanceS_114; // src: PDB 1.10.155 (pinstanceS)

class CombatPositionTracker // src: PC_PDB_2019 0x1408c1f10
{
public:
    void ProcessEvent(const CombatPathStateChangeEvent& arEvent);
};

// src: PC_PDB_2019 0x1408c1f10
void CombatPositionTracker::ProcessEvent(const CombatPathStateChangeEvent& arEvent)
{
    BSPathingLocation destination;
    CombatPath* pPath = arEvent.pPath;

    if (arEvent.uiNewState == 2 && pPath->GetPathDestination_2(&destination))
    {
        CombatPositionMap::POSITION position;
        unsigned int requestFlags;
        if (pPath->GetRequest() == nullptr)
            goto primary;
        requestFlags = pPath->GetRequest()->Flags.Flags;
        if (((unsigned char)(requestFlags >> 21) & 1) == 0)
            goto primary;
        position = CombatPositionMap::SECONDARY;
        goto havePosition;
    primary:
        position = CombatPositionMap::PRIMARY;
    havePosition:
        BSTSingletonSDMBase_pinstanceS_114->ReservePosition(arEvent.pAttacker, destination.Location, position);
        unsigned int pathFlags = pPath->Flags.Flags;
        if (((unsigned char)(pathFlags >> 1) & 1) == 0)
            goto done;
        if (CombatPathUtilities::GetChildPath(pPath) != nullptr)
            goto done;
        goto unreserve;
    }
    else if ((arEvent.uiOldState - 1) <= 3 && arEvent.uiNewState >= 5)
    {
        unsigned int pathType = pPath->GetObjectType();
        if (pathType != CombatAnimatedPath::GetClassType() || arEvent.uiNewState == 5)
        {
            bool bSecondary;
            if (pPath->GetRequest() != nullptr)
            {
                bSecondary = ((unsigned char)(pPath->GetRequest()->Flags.Flags >> 21) & 1) != 0;
                if (bSecondary && arEvent.uiNewState == 6)
                    goto unreserve;
            }
            else
            {
                bSecondary = false;
            }
            BSTSingletonSDMBase_pinstanceS_114->ReservePosition(arEvent.pAttacker, arEvent.pAttacker->data.Location,
                bSecondary ? CombatPositionMap::SECONDARY : CombatPositionMap::PRIMARY);
        }
    }
    goto done;

unreserve:
    BSTSingletonSDMBase_pinstanceS_114->UnreservePosition(arEvent.pAttacker, CombatPositionMap::SECONDARY);

done:
    ;
}
}   // namespace ns_CombatPositionTracker_ProcessEvent

// @f4 0x1408c2b90
namespace ns_BSTScatterTableKernel_SetAt_CombatPositionMap {
struct Key
{
    int a;
    int b;

    Key(const Key& o) : a(o.a), b(o.b) {}
};

struct Value
{
    float v0;
    float v1;
    float v2;
    float v3;

    Value(const Value& o) : v0(o.v0), v1(o.v1), v2(o.v2), v3(o.v3) {}
    Value& operator=(const Value& o)
    {
        v0 = o.v0;
        v1 = o.v1;
        v2 = o.v2;
        v3 = o.v3;
        return *this;
    }
};

struct Entry
{
    Key key;
    Value value;
    Entry* next;

    Entry(const Key& newKey, const Value& newValue, Entry* nextEntry)
        : key(newKey), value(newValue)
    {
        (&next)[0] = nextEntry;
    }
};

struct Table;
extern Entry* BSTScatterTableKernel_GetNewEntry_CombatPositionMap(Table*, Entry*);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t*, uint64_t, uint32_t);
extern "C" __declspec(dllimport) errno_t __stdcall memcpy_s(void*, size_t, const void*, size_t);

struct Table
{
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    Entry* sentinel;

    bool SetAt(Entry* entries, uint32_t hash, const Key& key, const Value& value);
};

bool Table::SetAt(Entry* entries, uint32_t hash, const Key& key, const Value& value)
{
    bool result = false;
    if (entries)
    {
        Entry* entry = (Entry*)((uint8_t*)entries + (((uint64_t)(capacity - 1) & (uint64_t)hash) << 5));
        if (!entry->next)
        {
            new (entry) Entry(key, value, sentinel);
            --freeCount;
            result = true;
        }
        else
        {
            Entry* cur = entry;
            do
            {
                if (cur->key.a == key.a && cur->key.b == key.b)
                {
                    cur->value = value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result)
            {
                Entry* freeEntry = BSTScatterTableKernel_GetNewEntry_CombatPositionMap(this, entries);
                if (freeEntry)
                {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, *(uint64_t*)&entry->key, 0);
                    Entry* home = (Entry*)((uint8_t*)entries + (((uint64_t)(capacity - 1) & (uint64_t)existingHash) << 5));
                    if (entry == home)
                    {
                        new (freeEntry) Entry(key, value, entry->next);
                        entry->next = freeEntry;
                    }
                    else
                    {
                        while (home->next != entry)
                        {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(Entry), entry, sizeof(Entry));
                        home->next = freeEntry;
                        new (entry) Entry(key, value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_CombatPositionMap

// @f4 0x142a72950
namespace ns_init_bDebugCombatPositionReservations {
// src: PC_PDB_2019 0x142a72950: bDebugCombatPositionReservations. One definition, two functions: its dynamic initializer 0x142a72950 and its atexit
// destructor 0x142bc5bc0.
SettingT<INISettingCollection> bDebugCombatPositionReservations("bDebugCombatPositionReservations:Combat", false);
}   // namespace ns_init_bDebugCombatPositionReservations

// @f4 0x142bc5bc0
namespace ns_atexit_bDebugCombatPositionReservations {
// src: PC_PDB_2019 0x142a72950: bDebugCombatPositionReservations. One definition, two functions: its dynamic initializer 0x142a72950 and its atexit
// destructor 0x142bc5bc0.
SettingT<INISettingCollection> bDebugCombatPositionReservations("bDebugCombatPositionReservations:Combat", false);
}   // namespace ns_atexit_bDebugCombatPositionReservations

// Functions of bsanimation/BSSubBehaviorGraphSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141711380
namespace ns_AddSubBehaviorGraphSingletonDataToQueue {
// src: PC_PDB_2019 0x141711380 (function name, parameter and the iterator local)
// src: PDB 1.10.155 (class, struct, member, method and layout names of the stand-in types; untouched ranges are gaps named by their offset; template parameter and typedef names are ours)

// src: PDB 1.10.155 (enumeration IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};

// src: PDB 1.10.155 (enumeration BS_TASK_STATE)
enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVING = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHED = 4,
    BS_TASK_STATE_COMPLETED = 5,
    BS_TASK_STATE_CANCELED = 6,
    BS_TASK_STATE_POST_PROCESSING = 7,
    BS_TASK_STATE_FORCE_DWORD = 0x7fffffff
};

class hkbBehaviorGraph;
class hkbStateMachine;
class BShkbGlobalTransitionData;

// src: PDB 1.10.155 (struct template: Acquire and Release with their parameter, over the Havok reference count)
template <class T>
struct BSTSmartPointerHavokRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->addReference();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr)
            apPtr->removeReference();
    }
};

// src: PDB 1.10.155 (class template: the member, the constructors, the destructor, the assignments, GetPtr and the dereference)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(RefCountPolicy<T>::Acquire(arspOther.pPtr)) {}
    BSTSmartPointer(T* apPtr) : pPtr(RefCountPolicy<T>::Acquire(apPtr)) {}
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arspOther)
    {
        if (arspOther.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(arspOther.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        if (apPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(apPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }
    bool operator!() const { return pPtr == 0; }

    T* pPtr;
};

// src: PDB 1.10.155 (class hkaAnimationBinding: base, the size 0x58; untouched members are a gap named by their offset)
class hkaAnimationBinding : public hkReferencedObject
{
public:
    uint8_t unknown010[0x48];
};

// src: PDB 1.10.155 (class hkbAnimationBindingWithTriggers: base, the binding member at its offset, the size 0x30; the untouched tail is a gap named by its offset)
class hkbAnimationBindingWithTriggers : public hkReferencedObject
{
public:
    hkRefPtr<hkaAnimationBinding> m_binding;
    uint8_t unknown018[0x18];
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the key, the value, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base, the link, the destructor, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    ~BSTScatterTableEntry() { pNext = 0; }

    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator: Deallocate)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
    void Deallocate(TEntry* apBlock) const { MemoryManager::Instance().Deallocate(apBlock, false); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const;
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members, NoOpFunctor, IsEmptySlot and GetOccupied)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;

    // BSTScatterTableKernel<...>::NoOpFunctor for the state-machine map (src: PDB 1.10.155): the shared map names a sibling instance at this address, so this instance names its placeholder.
    static void BSTScatterTableKernel_NoOpFunctor_u_short_hkbStateMachine(const typename TTraits::LookupType&, const typename TTraits::StoredType&);
    // src: PDB 1.10.155 (BSTScatterTableKernel<...>::NoOpFunctor: the static member that does nothing)
    static void NoOpFunctor(const typename TTraits::LookupType&, const typename TTraits::StoredType&);

    static bool IsEmptySlot(EntryType* apCurr, const EntryType* apEnd)
    {
        return apCurr < apEnd && apCurr->pNext == 0;
    }

    static EntryType* GetOccupied(EntryType* apBegin, const EntryType* apEnd)
    {
        while (IsEmptySlot(apBegin, apEnd))
            ++apBegin;
        return apBegin;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table, the nested iterators, BeginImpl, EndImpl, GetValueImpl, ClearImpl and KillTable)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::EntryType EntryType;

    struct ConstIterator
    {
        ConstIterator() : pCurr(0), pEnd(0) {}
        ConstIterator(EntryType* apCurr, const EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}
        ~ConstIterator() {}

        bool IsEmptySlot() const { return pCurr < pEnd && pCurr->pNext == 0; }
        bool operator!=(const ConstIterator& arOther) const { return pCurr != arOther.pCurr; }
        ConstIterator& operator++()
        {
            do { ++pCurr; } while (IsEmptySlot());
            return *this;
        }

        EntryType* pCurr;
        const EntryType* pEnd;
    };

    struct Iterator : public ConstIterator
    {
        Iterator() : ConstIterator() {}
        Iterator(EntryType* apCurr, const EntryType* apEnd) : ConstIterator(apCurr, apEnd) {}

        Iterator& operator++()
        {
            ConstIterator::operator++();
            return *this;
        }
    };

protected:
    Iterator BeginImpl()
    {
        EntryType* pCurr = 0;
        const EntryType* pEnd = 0;
        if (pTable)
        {
            pEnd = &pTable[this->uiSize];
            pCurr = this->GetOccupied(pTable, pEnd);
        }
        return Iterator(pCurr, pEnd);
    }

    Iterator EndImpl()
    {
        EntryType* pEnd = pTable ? &pTable[this->uiSize] : 0;
        return Iterator(pEnd, pEnd);
    }

    void GetValueImpl(const ConstIterator& arIterator, typename TTraits::ValueType& aValue) const
    {
        if (arIterator.pCurr)
            aValue = arIterator.pCurr->QValue();
    }

    void ClearImpl(bool abFreeMemory) { KillTable(BSTScatterTableKernel<TTraits>::NoOpFunctor, abFreeMemory); }

private:
    template <class TFunctor>
    void KillTable(TFunctor& aFunctor, bool abFreeMemory)
    {
        EntryType* pEntry = pTable;
        if (pEntry)
        {
            unsigned int uiCount = this->uiSize;
            while (uiCount--)
            {
                if (pEntry->pNext)
                {
                    aFunctor(pEntry->QKey(), pEntry->QValue());
                    pEntry->~EntryType();
                }
                ++pEntry;
            }
            if (abFreeMemory)
            {
                this->Deallocate(pTable);
                this->uiSize = 0;
                pTable = 0;
            }
        }
        else
        {
            this->uiSize = 0;
        }
        this->uiFree = this->uiSize;
        this->uiLastFree = this->uiSize;
    }

public:
    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: the base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>,
                                                                              TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases, Clear, begin, end and GetValue)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::TableType::Iterator Iterator;
    typedef typename TTraits::TableType::ConstIterator ConstIterator;

    void Clear(bool abFreeMemory) { this->ClearImpl(abFreeMemory); }

    Iterator begin() { return this->BeginImpl(); }
    Iterator end() { return this->EndImpl(); }

    void GetValue(const ConstIterator& arIterator, typename TTraits::StoredType& aValue) const
    {
        this->GetValueImpl(arIterator, aValue);
    }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (class IOTask: virtual slots, members at their offsets, the size 0x40, IncRefCount and DecRefCount)
class IOTask
{
public:
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    virtual ~IOTask();
    virtual bool GetDescription(char* apDescription, unsigned int aiSize) const;
    virtual void Run();
    virtual void Finish() = 0;
    virtual void Cancel(BS_TASK_STATE aeState, void* apTaskOwner);
    virtual bool Process();
    virtual void PostProcess();
    virtual void Requeue(IO_TASK_PRIORITY aeNewPriority);
    virtual void GenerateKey();
    virtual bool TryCompleteTask();

    void IncRefCount() { _InterlockedIncrement((long*)&iRefCount); }
    void DecRefCount()
    {
        long lRefCount = _InterlockedDecrement((long*)&iRefCount);   // Q14: the decrement result, kept for the bytes (the PDB lists no such local); 630 B with it (exact), 630 B without it with 6 bytes differing
        if (lRefCount == 0)
            delete this;
    }

    unsigned __int64 iKey;
    uint8_t unknown010[0x20];
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
    uint8_t unknown039[7];
};

// src: PDB 1.10.155 (class template NiPointer: the member, the constructors, the destructor, the assignments, the conversion and the dereference)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TObject* apObject) : m_pObject(apObject) { if (apObject) apObject->IncRefCount(); }
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            Release(pOldObject);
        }
        return *this;
    }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject& operator*() const { return *m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator!() const { return m_pObject == 0; }

protected:
    TObject* Acquire(TObject* apObject) { if (apObject) apObject->IncRefCount(); return apObject; }
    void Release(TObject* apObject) { if (apObject) apObject->DecRefCount(); }

    TObject* m_pObject;
};

namespace
{
// src: PDB 1.10.155 (class QueuedSubBehaviorHandles: base IOTask through its collection bases, the size 0xe8; untouched members are a gap named by their offset)
class QueuedSubBehaviorHandles : public IOTask
{
public:
    uint8_t unknown040[0xa8];
};
}

// src: PDB 1.10.155 (struct template BSTArray over the kit's allocator and base: Clear with its parameter)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory);
};

// src: PDB 1.10.155 (class BSTSmallArrayHeapAllocatorCore: members, Initialize, QAllocSize, QBuffer and the buffer union)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (class template BSTSmallArrayHeapAllocator: the buffer union, the constructor, QBuffer and QAllocSize)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (class template BSTSmallArray: base, the default constructor)
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

// src: PDB 1.10.155 (struct LoadedBehavior: the member)
struct LoadedBehavior
{
    BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount> spLoadedBehavior;
};

// src: PDB 1.10.155 (struct SubgraphIdentifier: the member)
struct SubgraphIdentifier
{
    unsigned __int64 ulIdentifier;
};

// src: PDB 1.10.155 (struct SharedBehaviorGraphData: members at their offsets, the size 0x118)
struct SharedBehaviorGraphData
{
    BSTHashMap<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, BSTSmartPointerHavokRefCount>, BSTDefaultScatterTable> AnimationBindingMap;
    BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> mNameToEventID;
    BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> mNameToVariableID;
    BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> mNameToCharacterPropertyID;
    hkbBehaviorGraph* pRootSubGraph;
    BSTSmallArray<LoadedBehavior, 1> LoadedSubBehaviorA;
    BSTHashMap<unsigned short, hkbStateMachine*, BSTDefaultScatterTable> StateMachineTemplateMap;
    BSTSmartPointer<BShkbGlobalTransitionData, BSTSmartPointerHavokRefCount> spGlobalTransitionData;
};

// src: PDB 1.10.155 (class BSSubBehaviorGraphSingletonData: base, virtual overrides, members at their offsets, the size 0x1a8)
class BSSubBehaviorGraphSingletonData : public IOTask
{
public:
    virtual ~BSSubBehaviorGraphSingletonData();
    virtual void Run();
    virtual void Finish();
    virtual void Cancel(BS_TASK_STATE aeState, void* apTaskOwner);

    SharedBehaviorGraphData SharedData;
    NiPointer<QueuedSubBehaviorHandles> spSubBehaviorHandles;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> LoadedBehaviorFileA;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> AnimationPathA;
    const BSFixedString GraphNameC;
    const SubgraphIdentifier IdentifierC;
    unsigned short usUseCount;
    unsigned char ucID;
    bool bFinishedLoading;
    bool bFoundSubgraphFilenames;
    uint8_t unknown1a5[3];
};

// The state-machine map's instance of the kernel's NoOpFunctor has no shared-map name, so this instance's ClearImpl
// names its placeholder (src: PDB 1.10.155 for ClearImpl and NoOpFunctor).
template <>
inline void BSTScatterTableBase<BSTScatterTableTraits<unsigned short, hkbStateMachine*, BSTScatterTableDefaultKVStorage,
                                                       BSTScatterTableDefaultHashPolicy<unsigned short>,
                                                       BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine*, BSTScatterTableDefaultKVStorage> >,
                                                       8> >::ClearImpl(bool abFreeMemory)
{
    KillTable(BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, hkbStateMachine*, BSTScatterTableDefaultKVStorage,
                                                           BSTScatterTableDefaultHashPolicy<unsigned short>,
                                                           BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine*, BSTScatterTableDefaultKVStorage> >,
                                                           8> >::BSTScatterTableKernel_NoOpFunctor_u_short_hkbStateMachine,
              abFreeMemory);
}

namespace UniqueBehaviorServer
{
// src: PC_PDB_2019 0x141717990 (ReturnBehaviors with its parameter)
void ReturnBehaviors(const BSTSmallArray<LoadedBehavior, 1>& arBehaviorToReturnA);
}

template <class TQueuePolicy>
class DoNothingCleanupPolicy;
template <class TQueuePolicy>
class DoNothingProcessPolicy;
template <class TQueuePolicy>
class DoNothingPostCleanupPolicy;

namespace
{
// src: PDB 1.10.155 (struct BSSubBehaviorGraphSingletonDataQueuePolicy: the item type and the queue size)
struct BSSubBehaviorGraphSingletonDataQueuePolicy
{
    typedef NiPointer<BSSubBehaviorGraphSingletonData> ItemType;
    enum { QueueSizeC = 64 };
};
}

// src: PDB 1.10.155 (class template CleanupQueue: the size 0xf80; untouched members are a gap named by their offset)
template <class TQueuePolicy, template <class> class CleanupPolicy, template <class> class ProcessPolicy,
          template <class> class PostCleanupPolicy>
class CleanupQueue
{
public:
    uint8_t unknown000[0xf80];
};

typedef CleanupQueue<BSSubBehaviorGraphSingletonDataQueuePolicy, DoNothingCleanupPolicy, DoNothingProcessPolicy,
                     DoNothingPostCleanupPolicy> SubBehaviorCleanupQueue;

class IDDQueueCollection;

// The IDDQueueCollection singleton's instance pointer, read at its use through its placeholder because the checker binds only
// placeholders: the zero-initialised static of its QInstancePtr (src: PDB 1.10.155).
extern IDDQueueCollection* BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;
// The cleanup queue singleton's instance pointer, read at its use through its placeholder for the same reason (src: PDB 1.10.155).
extern SubBehaviorCleanupQueue* BSTSingletonSDMBase_pinstanceS_331;

// src: PDB 1.10.155 (class IDDQueueCollection: the virtual slot, the size 0x20; the member template AddToQueue with its parameters)
class IDDQueueCollection
{
public:
    virtual bool IsDeletingDefferred() const = 0;

    template <class T, class TQueue>
    void AddToQueue(const T& aObject, TQueue& aQueue);

    uint8_t unknown008[0x18];
};

namespace
{
// src: PC_PDB_2019 0x141711380
void AddSubBehaviorGraphSingletonDataToQueue(NiPointer<BSSubBehaviorGraphSingletonData> aspSubBehaviorData)
{
    if (aspSubBehaviorData)
    {
        if (aspSubBehaviorData->bFinishedLoading)
            UniqueBehaviorServer::ReturnBehaviors(aspSubBehaviorData->SharedData.LoadedSubBehaviorA);
        aspSubBehaviorData->SharedData.LoadedSubBehaviorA.Clear(true);
        aspSubBehaviorData->SharedData.StateMachineTemplateMap.Clear(false);
        aspSubBehaviorData->SharedData.pRootSubGraph = 0;
        BSTHashMap<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, BSTSmartPointerHavokRefCount>, BSTDefaultScatterTable>::Iterator itbinding = aspSubBehaviorData->SharedData.AnimationBindingMap.begin();
        for (; itbinding != aspSubBehaviorData->SharedData.AnimationBindingMap.end(); ++itbinding)
        {
            BSTSmartPointer<hkbAnimationBindingWithTriggers, BSTSmartPointerHavokRefCount> spBinding;
            aspSubBehaviorData->SharedData.AnimationBindingMap.GetValue(itbinding, spBinding);
            if (spBinding.GetPtr())
                spBinding->m_binding = 0;
        }
        aspSubBehaviorData->spSubBehaviorHandles = 0;
        if (BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS)
            BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS->AddToQueue(aspSubBehaviorData, *BSTSingletonSDMBase_pinstanceS_331);
    }
}
}
}   // namespace ns_AddSubBehaviorGraphSingletonDataToQueue

// @f4 0x141713780
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSSubBehaviorGraphSingleton {
// src: PC_PDB_2019 0x141713780
// A BSFixedString owns a string-table entry released by the engine's destructor.
class BSFixedString {
public:
    ~BSFixedString();
};

// Havok reference-counted objects keep a 16-bit count and a 16-bit flag word together.
class hkbAnimationBindingWithTriggers {
public:
    void** vftable;
    unsigned short refCount;
    unsigned short flags;
};

struct BSTSmartPointerHavokRefCount {};

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* ptr;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage {
    Key Key;
    Value Value;
    ~BSTScatterTableDefaultKVStorage();
};

// The storage releases its value before the string key is destroyed.
template <class Key, class Value>
BSTScatterTableDefaultKVStorage<Key, Value>::~BSTScatterTableDefaultKVStorage()
{
    hkbAnimationBindingWithTriggers* value = (hkbAnimationBindingWithTriggers*)this->Value.ptr;
    if (value && value->flags) {
        unsigned long current, updated;
        do {
            current = *(unsigned long*)&value->refCount;
            updated = current ^ (((unsigned short)(current - 1) ^ current) & 0xfffful);
        } while (_InterlockedCompareExchange((long*)&value->refCount, (long)updated, (long)current) != (long)current);
        if ((unsigned short)updated == 0)
            ((void(__fastcall**)(hkbAnimationBindingWithTriggers*))value->vftable)[3](value);
    }
}

template struct BSTScatterTableDefaultKVStorage<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, BSTSmartPointerHavokRefCount> >;
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSSubBehaviorGraphSingleton

// @f4 0x141713af0
namespace ns_QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_dtor {
// src: PC_PDB_2019 (BSSubBehaviorGraphSingletonData: deleted through its virtual destructor when the
// reference count at +0x30 drops to zero)
class BSSubBehaviorGraphSingletonData
{
public:
    virtual ~BSSubBehaviorGraphSingletonData();

    long& RefCount() { return *(long*)((char*)this + 0x30); }

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&RefCount());
        if (count == 0)
            delete this;
    }
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }

    T* m_pObject;
};

struct BSTObjectArenaHeapAlloc;

template <class T, class ALLOC, unsigned int PAGE_SIZE>
class BSTObjectArena
{
public:
    ~BSTObjectArena();
};

namespace BSTLocklessQueue
{
// src: PC_PDB_2019 (ObjMultiProdCons: the item slots come first)
template <class T, unsigned int SIZE, unsigned int FLAGS>
class ObjMultiProdCons
{
public:
    T Items[SIZE];
};
}

// src: PC_PDB_2019 (ItemQueue at +0, OverflowA at +0xe08)
template <class T, unsigned int SIZE>
class QueueWithOverflow
{
public:
    ~QueueWithOverflow();

    typedef BSTObjectArena<T, BSTObjectArenaHeapAlloc, 256> OverflowArena;
    OverflowArena& GetOverflowA() { return *(OverflowArena*)((char*)this + 0xe08); }

    BSTLocklessQueue::ObjMultiProdCons<T, SIZE, 0> ItemQueue;   // 00
};

// src: PC_PDB_2019 0x141713af0
template <class T, unsigned int SIZE>
QueueWithOverflow<T, SIZE>::~QueueWithOverflow()
{
    GetOverflowA().~OverflowArena();
}

template class QueueWithOverflow<NiPointer<BSSubBehaviorGraphSingletonData>, 64>;
}   // namespace ns_QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_dtor

// @f4 0x141713d30
namespace ns_SharedBehaviorGraphData_dtor {
class hkbAnimationBindingWithTriggers;
class hkbStateMachine;
class hkbBehaviorGraph;
class BShkbGlobalTransitionData : public hkReferencedObject {};
struct BSTSmartPointerHavokRefCount {
    template<class T> static void Release(T* pointer) { pointer->removeReference(); }
};
template<class T,class RefPolicy> class BSTSmartPointer {
public:
    ~BSTSmartPointer() { if(pointer) RefPolicy::Release(pointer); }
    T* pointer;
};
typedef BSTSmartPointer<hkbAnimationBindingWithTriggers,BSTSmartPointerHavokRefCount> AnimationPointer;
void BSTScatterTableKernel_NoOpFunctor_BSSubBehaviorGraphSingleton(const BSFixedString&,const AnimationPointer&);
struct BSTScatterTableDefaultKVStorage {};
template<class Key> struct BSTScatterTableDefaultHashPolicy {};
template<class Key,class Value,class Storage> struct BSTScatterTableEntry {};
template<class Entry> struct BSTScatterTableHeapAllocator {};
template<class Key,class Value,class Storage,class Hash,class Allocator,unsigned int Alignment> struct BSTScatterTableTraits {};
template<class Key,class Value> struct ScatterTraitsFor {
    typedef BSTScatterTableDefaultKVStorage Storage;
    typedef BSTScatterTableTraits<Key,Value,Storage,BSTScatterTableDefaultHashPolicy<Key>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key,Value,Storage> >,8> Type;
};
template<class Traits> class BSTScatterTableBase {
protected:
    ~BSTScatterTableBase();
    unsigned char tableState[40];
private:
    template<class F> void KillTable(F& callback,bool freeMemory);
};
typedef ScatterTraitsFor<BSFixedString,AnimationPointer>::Type AnimationTraits;
template<> inline BSTScatterTableBase<AnimationTraits>::~BSTScatterTableBase() { KillTable(BSTScatterTableKernel_NoOpFunctor_BSSubBehaviorGraphSingleton,true); }
template<class Key,class Value> struct ScatterStorage : BSTScatterTableBase<typename ScatterTraitsFor<Key,Value>::Type> {};
template<class Key,class Value> struct BehaviorMap {
    unsigned char traits[8];
    ScatterStorage<Key,Value> table;
};
template<unsigned int Bytes> class BSTSmallArrayHeapAllocator {
public:
    unsigned int capacity;
    union { void* heap; unsigned char local[Bytes]; } storage;
};
void BSTArrayBase_dtor(BSTArrayBase*);
struct LoadedBehavior;
template<class T,class Allocator> class BSTArray : public Allocator {
public:
    void Clear(bool freeMemory);
    ~BSTArray() { Clear(true); BSTArrayBase_dtor(&base); }
    BSTArrayBase base;
};
struct SharedBehaviorGraphData {
    ~SharedBehaviorGraphData();
    BehaviorMap<BSFixedString,AnimationPointer> AnimationBindingMap;
    BehaviorMap<BSFixedString,int> mNameToEventID,mNameToVariableID,mNameToCharacterPropertyID;
    hkbBehaviorGraph* pRootSubGraph;
    BSTArray<LoadedBehavior,BSTSmallArrayHeapAllocator<8> > LoadedSubBehaviorA;
    BehaviorMap<unsigned short,hkbStateMachine*> StateMachineTemplateMap;
    BSTSmartPointer<BShkbGlobalTransitionData,BSTSmartPointerHavokRefCount> spGlobalTransitionData;
};
// src: PC_PDB_2019 0x141713d30
SharedBehaviorGraphData::~SharedBehaviorGraphData() {}
}   // namespace ns_SharedBehaviorGraphData_dtor

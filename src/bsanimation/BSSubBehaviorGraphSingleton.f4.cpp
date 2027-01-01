// Functions of bsanimation/BSSubBehaviorGraphSingleton in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define HKVOLATILE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "NiPointer_NiTexture.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include <string.h>
#include <new>
#include "havok_base.h"
#include "shared/FixedStr.h"
#include "shared/IOTask.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/SubgraphHandle.h"
#include "shared/SubgraphIdentifier.h"
#include "NiPointer.h"
#include "shared/BSTSmallArrayHeapAllocatorCore.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "shared/BSStaticStringT.h"
#include "types/SharedBehaviorGraphData.h"
#include "types/hkLoader.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"

// @f4 0x141710dc0  bsanimation/BSSubBehaviorGraphSingleton.cpp:398
namespace ns_BSSubBehaviorGraphSingleton_RemoveSubGraph {
inline bool operator==(const SubgraphHandle& arLeft, const SubgraphHandle& arRight)
{
    return arLeft.ulHandle == arRight.ulHandle;
}

enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_HIGH = 2
};

namespace BSCRC32
{
// src: PC_PDB_2019 0x141b10830
void GenerateCRC(unsigned int& arOutCRC, unsigned __int64 aKey, unsigned int aSeed);
}

// src: PC_PDB_2019 0x141ca4bd0
class IOTask
{
public:
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    virtual ~IOTask();

    unsigned int IncRefCount() { return _InterlockedIncrement(&iRefCount); }
    unsigned int DecRefCount()
    {
        unsigned int uiCount = _InterlockedDecrement(&iRefCount);
        if (uiCount == 0)
            delete this;
        return uiCount;
    }

private:
    uint64_t iKey;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    uint64_t uiParentAndBlack;
    long iRefCount;
    uint32_t eState;
    bool bPausable;
};

// src: PC_PDB_2019 0x141713200
class BSSubBehaviorGraphSingletonData : public IOTask
{
public:
    virtual ~BSSubBehaviorGraphSingletonData();

    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t SharedData_AnimationBindingMap_pTerminator;
    uint64_t unk60;
    uint64_t SharedData_AnimationBindingMap_pTable;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t SharedData_mNameToEventID_pTerminator;
    uint64_t unk90;
    uint64_t SharedData_mNameToEventID_pTable;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t SharedData_mNameToVariableID_pTerminator;
    uint64_t unkC0;
    uint64_t SharedData_mNameToVariableID_pTable;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t SharedData_mNameToCharacterPropertyID_pTerminator;
    uint64_t unkF0;
    uint64_t SharedData_mNameToCharacterPropertyID_pTable;
    uint64_t SharedData_pRootSubGraph;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t SharedData_StateMachineTemplateMap_pTerminator;
    uint64_t unk140;
    uint64_t SharedData_StateMachineTemplateMap_pTable;
    uint64_t SharedData_spGlobalTransitionData_pPtr;
    void* spSubBehaviorHandles;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> LoadedBehaviorFileA;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> AnimationPathA;
    BSFixedString GraphNameC;
    uint64_t IdentifierC_ulIdentifier;
    unsigned __int16 usUseCount;
    unsigned char ucID;
    bool bFinishedLoading;
    bool bFoundSubgraphFilenames;
};

template <>
class NiPointer<BSSubBehaviorGraphSingletonData>
{
public:
    NiPointer(BSSubBehaviorGraphSingletonData* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        m_pObject = apObject;
    }

    NiPointer(const NiPointer& arOther)
    {
        m_pObject = arOther.m_pObject;
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    NiPointer() : m_pObject(nullptr) {}

    ~NiPointer()
    {
        BSSubBehaviorGraphSingletonData* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }

    NiPointer& operator=(BSSubBehaviorGraphSingletonData* apObject)
    {
        BSSubBehaviorGraphSingletonData* pOldObject = m_pObject;
        if (pOldObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }

    BSSubBehaviorGraphSingletonData* operator->() const { return m_pObject; }

    BSSubBehaviorGraphSingletonData* m_pObject;
};

// src: PC_PDB_2019 0x142dc1fc8
class BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask : public IOTask
{
public:
    BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask(const NiPointer<BSSubBehaviorGraphSingletonData>& arData);

    virtual ~BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask();

    NiPointer<BSSubBehaviorGraphSingletonData> spDataToDelete;
};

template <>
class NiPointer<BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask>
{
public:
    NiPointer(BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        m_pObject = apObject;
    }

    NiPointer() : m_pObject(nullptr) {}

    ~NiPointer()
    {
        BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }

    BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask* m_pObject;
};

namespace
{
// src: PC_PDB_2019 0x141711380
void AddSubBehaviorGraphSingletonDataToQueue(NiPointer<BSSubBehaviorGraphSingletonData> apData);
}

// src: PC_PDB_2019 0x141ca3220, 0x141ca3420
class IOManager
{
public:
    bool AddTask(IOTask* apTask);
    void CancelTask(IOTask* apTask, void* apUserData);
};

extern "C"
{
extern IOManager* pIOManager_2;
}

template <class K, class V>
struct BSTDefaultScatterTable
{
    struct Entry
    {
        K Key;
        V Value;
        Entry* pNext;
    };

    uint64_t unk00;
    uint32_t iKey;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    uint64_t ppRoot;
    Entry* pTable;
};

template <class K, class V, class Table>
struct BSTHashMapTraits
{
    typedef K key_type;
    typedef V mapped_type;
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits::table_type
{
public:
    typedef typename Traits::key_type K;
    typedef typename Traits::mapped_type V;
    typedef typename Traits::table_type::Entry Entry;

    // src: PC_PDB_2019 0x141716e50
    bool Remove(const K& arKey);
};

template <>
class BSTArray<unsigned char, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019 0x141714fc0
    unsigned int Add(const unsigned char& arItem);
};

// src: PC_PDB_2019 0x141710dc0
class BSSubBehaviorGraphSingleton
    : public BSTSingletonSDM<BSSubBehaviorGraphSingleton, BSTSingletonSDMOpStaticBuffer>
{
public:
    void RemoveSubGraph(const SubgraphHandle& arHandleC);

private:
    typedef BSTHashMapBase<BSTHashMapTraits<
        SubgraphHandle,
        NiPointer<BSSubBehaviorGraphSingletonData>,
        BSTDefaultScatterTable<SubgraphHandle, NiPointer<BSSubBehaviorGraphSingletonData> > > >
        MapType;

    bool FindData(unsigned int uiHash, const SubgraphHandle& arKey, NiPointer<BSSubBehaviorGraphSingletonData>& arValue);

    MapType SubBehaviorMap;
    BSTArray<unsigned char, BSTArrayHeapAllocator> SubBehaviorIDSetA;
    BSSpinLock InternalsLock;
};

void BSSubBehaviorGraphSingleton::RemoveSubGraph(const SubgraphHandle& arHandleC)
{
    BSAutoLock<BSSpinLock> autoLock(InternalsLock);

    // Q14: folded branch before first read of arHandleC keeps arHandleC$ reserved for rbp spill
    bool bSkip = false;
    if (bSkip)
        return;

    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, arHandleC.ulHandle, 0);

    NiPointer<BSSubBehaviorGraphSingletonData> spData;
    bool bFoundEntry = FindData(uiHash, arHandleC, spData);
    if (bFoundEntry)
    {
        if (spData.m_pObject != nullptr)
        {
            if (--spData->usUseCount == 0)
            {
                if (!spData->bFinishedLoading)
                    pIOManager_2->CancelTask(spData.m_pObject, nullptr);

                SubBehaviorMap.Remove(arHandleC);
                SubBehaviorIDSetA.Add(spData->ucID);

                if (pIOManager_2 != nullptr)
                {
                    NiPointer<BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask> spdeleter(
                        new BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask(spData));
                    pIOManager_2->AddTask(spdeleter.m_pObject);
                }
                else
                {
                    AddSubBehaviorGraphSingletonDataToQueue(spData.m_pObject);
                }
            }
        }
    }
}

inline bool BSSubBehaviorGraphSingleton::FindData(
    unsigned int uiHash,
    const SubgraphHandle& arKey,
    NiPointer<BSSubBehaviorGraphSingletonData>& arValue)
{
    MapType::Entry* pEntry = nullptr;
    MapType::Entry* pTable = SubBehaviorMap.pTable;
    if (pTable != nullptr)
    {
        MapType::Entry* pCandidate = &pTable[uiHash & (SubBehaviorMap.uiSize - 1)];
        if (pCandidate != nullptr && pCandidate->pNext != nullptr)
        {
            do
            {
                if (pCandidate->Key == arKey)
                {
                    pEntry = pCandidate;
                    break;
                }
                pCandidate = pCandidate->pNext;
            } while (pCandidate != nullptr && pCandidate != SubBehaviorMap.pTerminator);
        }
    }
    bool bFoundEntry = (pEntry != nullptr);
    if (bFoundEntry)
        arValue = pEntry->Value.m_pObject;
    return bFoundEntry;
}

inline BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask::BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask(
    const NiPointer<BSSubBehaviorGraphSingletonData>& arData)
    : IOTask(IO_TASK_PRIORITY_HIGH, true)
    , spDataToDelete(arData)
{
    // Q14: the game re-stores the member after the copy constructor's refcount increment
    spDataToDelete.m_pObject = arData.m_pObject;
}
}   // namespace ns_BSSubBehaviorGraphSingleton_RemoveSubGraph

// @f4 0x141710fa0  bsanimation/BSSubBehaviorGraphSingleton.cpp:431
namespace ns_BSSubBehaviorGraphSingleton_GetDataIfLoaded {
namespace BSCRC32
{
void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiValue, unsigned int auiStart);
}

// src: PC_PDB_2019 (IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_INVALID = 7
};

// src: PC_PDB_2019 (IOTask: vtable, the scheduling key at 0x08, the count at 0x30)
class IOTask
{
public:
    virtual ~IOTask();
    virtual void GetDescription();
    virtual void Process();
    virtual void Run() = 0;
    virtual void Cancel();
    virtual void PostProcess();
    virtual void PostProcess2();
    virtual void Requeue(IO_TASK_PRIORITY aePriority);   // slot 7

    // The priority is the top byte of the scheduling key.
    IO_TASK_PRIORITY GetPriority() const { return static_cast<IO_TASK_PRIORITY>(iKey >> 56); }

    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount()
    {
        if (!_InterlockedDecrement(&iRefCount))
            delete this;
    }

    unsigned __int64 iKey;              // 0x08
    IOTask* pLeft;                      // 0x10
    IOTask* pRight;                     // 0x18
    IOTask** ppRoot;                    // 0x20
    unsigned __int64 uiParentAndBlack;  // 0x28
    long iRefCount;                     // 0x30
    int eState;                         // 0x34
    bool bPausable;                     // 0x38
};

template <class T>
struct ArrayLayout : BSTArrayHeapAllocator, BSTArrayBase {};


// src: PC_PDB_2019 (BSSubBehaviorGraphSingletonData)
class BSSubBehaviorGraphSingletonData : public IOTask
{
public:
    SharedBehaviorGraphData SharedData;   // 0x40
    class QueuedSubBehaviorHandles* spSubBehaviorHandles;
    ArrayLayout<BSFixedString> LoadedBehaviorFileA;
    ArrayLayout<BSFixedString> AnimationPathA;
    const BSFixedString GraphNameC;
    const unsigned __int64 IdentifierC;
    unsigned short usUseCount;
    unsigned char ucID;
    bool bFinishedLoading;                // 0x1a3
    bool bFoundSubgraphFilenames;
};


// src: PC_PDB_2019 (BSTScatterTableEntry<SubgraphHandle,NiPointer<BSSubBehaviorGraphSingletonData>,BSTScatterTableDefaultKVStorage>)
struct SubBehaviorEntry
{
    SubgraphHandle key;                              // 0x00
    NiPointer<BSSubBehaviorGraphSingletonData> value;   // 0x08
    SubBehaviorEntry* pNext;                         // 0x10
};

// src: PC_PDB_2019 (BSTScatterTableKernel: the capacity at 0x04, the sentinel at 0x10)
class SubBehaviorKernel
{
public:
    // src: PC_PDB_2019 (BSTScatterTableKernel<...>::GetAt<NiPointer<BSSubBehaviorGraphSingletonData> >, kept copy 0x141711ef0)
    bool GetAt(const SubBehaviorEntry* apTable, unsigned int auiHashValue, const SubgraphHandle& aKey,
        NiPointer<BSSubBehaviorGraphSingletonData>& aValue) const
    {
        const SubBehaviorEntry* pFound = 0;
        if (apTable)
        {
            const SubBehaviorEntry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                const SubgraphHandle key = aKey; // Q14: Copy the search key once before walking the chain.
                do
                {
                    if (pEntry->key.ulHandle == key.ulHandle)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != 0;
        if (bFound)
            aValue = pFound->value;
        return bFound;
    }

    unsigned int uiPad00;                // 0x00
    unsigned int uiCapacity;             // 0x04
    unsigned int uiFree;                 // 0x08
    unsigned int uiLastFree;             // 0x0c
    SubBehaviorEntry* pSentinel;         // 0x10
};

// src: PC_PDB_2019 (BSTHashMap<SubgraphHandle,NiPointer<BSSubBehaviorGraphSingletonData>,BSTDefaultScatterTable>)
class SubBehaviorMap
{
public:
    bool GetAt(const SubgraphHandle& aKey, NiPointer<BSSubBehaviorGraphSingletonData>& aValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey.ulHandle, 0);
        return kKernel.GetAt(pEntries, uiHash, aKey, aValue);
    }

    unsigned __int64 uiPad00;            // 0x00
    SubBehaviorKernel kKernel;           // 0x08
    unsigned __int64 uiAllocatorPad;     // 0x20
    SubBehaviorEntry* pEntries;          // 0x28
};

// src: PC_PDB_2019 (BSSubBehaviorGraphSingleton)
class BSSubBehaviorGraphSingleton
{
public:
    const SharedBehaviorGraphData* GetDataIfLoaded(const SubgraphHandle& arHandleC, const IO_TASK_PRIORITY& arePriorityC) const;

    unsigned __int64 uiSingletonPad;     // 0x00
    SubBehaviorMap SubBehaviorMap;       // 0x08
    ArrayLayout<unsigned char> ucIDSetA;
    mutable BSSpinLock InternalsLock;    // 0x50
};

// src: PC_PDB_2019 0x141710fa0
const SharedBehaviorGraphData* BSSubBehaviorGraphSingleton::GetDataIfLoaded(const SubgraphHandle& arHandleC,
    const IO_TASK_PRIORITY& arePriorityC) const
{
    const SharedBehaviorGraphData* pData = 0;
    BSAutoLock<BSSpinLock> kLock(InternalsLock);
    NiPointer<BSSubBehaviorGraphSingletonData> spData;
    if (SubBehaviorMap.GetAt(arHandleC, spData))
    {
        // Q14: Select the loaded data or null before checking priority.
        pData = spData && spData->bFinishedLoading ? &spData->SharedData : 0;
        if (!pData && spData && arePriorityC != IO_TASK_PRIORITY_INVALID && spData->GetPriority() > arePriorityC)
            spData->Requeue(arePriorityC);
    }
    return pData;
}
}   // namespace ns_BSSubBehaviorGraphSingleton_GetDataIfLoaded

// @f4 0x141711380  bsanimation/BSSubBehaviorGraphSingleton.cpp:257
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
    static void BSTScatterTableKernel_NoOpFunctor_hkbStateMachine(const typename TTraits::LookupType&, const typename TTraits::StoredType&);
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
                                                           8> >::BSTScatterTableKernel_NoOpFunctor_hkbStateMachine,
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
extern SubBehaviorCleanupQueue* BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingletonDataQueuePolicy;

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
            BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS->AddToQueue(aspSubBehaviorData, *BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingletonDataQueuePolicy);
    }
}
}
}   // namespace ns_AddSubBehaviorGraphSingletonDataToQueue

// @f4 0x141712170  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_hkbAnimationBindingWithTriggers {
extern void BSFixedString_dtor(void* str);
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* initState);
extern void MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);

extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

__forceinline void BSFree(void* p) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
}

struct BSFixedString {
    uint64_t pData;
    __forceinline ~BSFixedString() {
        BSFixedString_dtor(this);
    }
};

struct hkbAnimationBindingWithTriggers {
    virtual ~hkbAnimationBindingWithTriggers();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        volatile long memAndRef;
    };
};

struct BSTSmartPointer {
    hkbAnimationBindingWithTriggers* pPtr;

    __forceinline ~BSTSmartPointer() {
        hkbAnimationBindingWithTriggers* p = pPtr;
        if (p && p->memSizeAndFlags != 0) {
            long prev;
            long nextVal;
            do {
                prev = p->memAndRef;
                nextVal = prev ^ ((prev ^ (prev - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&p->memAndRef, nextVal, prev) != prev);
            if ((uint16_t)nextVal == 0) {
                p->deleteThisReferencedObject();
            }
        }
    }
};

struct BSTScatterTableEntry {
    BSFixedString Key;
    BSTSmartPointer Value;
    BSTScatterTableEntry* pNext;

    __forceinline ~BSTScatterTableEntry() {
        pNext = 0;
    }
};

typedef void (*Callback)(const BSFixedString&, const BSTSmartPointer&);

struct ScatterTableBase {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry* sentinel;
    uint64_t unk18;
    BSTScatterTableEntry* entries;

    void KillTable(Callback fn, bool freeMem);
};

// src: PC_PDB_2019 0x141712170
void ScatterTableBase::KillTable(Callback aFunctor, bool abFreeMemory) {
    BSTScatterTableEntry* pentry = entries;
    if (pentry) {
        uint32_t uisize = capacity;
        while (uisize) {
            --uisize;
            if (pentry->pNext) {
                aFunctor(pentry->Key, pentry->Value);
                pentry->~BSTScatterTableEntry();
            }
            ++pentry;
        }
        if (abFreeMemory) {
            BSFree(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    lastFreeIndex = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_hkbAnimationBindingWithTriggers

// @f4 0x141712710  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSSubBehaviorGraphSingleton {
struct ValPtr { void* pPtr; };
struct BSTScatterTableEntry;

extern "C" {
void BSTScatterTableEntry_ctor_hkbAnimationBindingWithTriggers(BSTScatterTableEntry* dst, BSTScatterTableEntry* next, const FixedStr* key, const ValPtr* value);
void BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton(ValPtr* dst, const ValPtr* src);
}

struct BSTScatterTableEntry {
    FixedStr Key;
    ValPtr Value;
    BSTScatterTableEntry* pNext;
    __forceinline BSTScatterTableEntry(BSTScatterTableEntry* nextEntry, const FixedStr& newKey, const ValPtr& newValue) {
        BSTScatterTableEntry_ctor_hkbAnimationBindingWithTriggers(this, nextEntry, &newKey, &newValue);
    }
};

struct ScatterTable;
extern BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_hkbAnimationBindingWithTriggers(ScatterTable* table, BSTScatterTableEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry* sentinel;
    bool SetAt(BSTScatterTableEntry* entries, uint32_t hash, const FixedStr* key, const ValPtr* value);
};

// src: PC_PDB_2019 0x141712710
bool ScatterTable::SetAt(BSTScatterTableEntry* entries, uint32_t auiHashValue, const FixedStr* aKey, const ValPtr* aValue) {
    bool result = false;
    if (entries) {
        BSTScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->pNext) {
            new (entry) BSTScatterTableEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry* cur = entry;
            do {
                if (cur->Key.pData == aKey->pData) {
                    BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton(&cur->Value, aValue);
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);
            if (!result) {
                BSTScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_hkbAnimationBindingWithTriggers(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->Key.pData, 0);
                    BSTScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) BSTScatterTableEntry(entry->pNext, *aKey, *aValue);
                        entry->pNext = freeEntry;
                    } else {
                        while (home->pNext != entry) {
                            home = home->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry), entry, sizeof(BSTScatterTableEntry));
                        home->pNext = freeEntry;
                        new (entry) BSTScatterTableEntry(sentinel, *aKey, *aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSSubBehaviorGraphSingleton

// @f4 0x141713780
namespace ns_BSTScatterTableDefaultKVStorage_dtor_hkbAnimationBindingWithTriggers {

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
    hkbAnimationBindingWithTriggers* value = this->Value.ptr;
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
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_hkbAnimationBindingWithTriggers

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

// @f4 0x1417141d0  bsanimation/BSSubBehaviorGraphSingleton.cpp:478
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
namespace ns_LoadAppropriateDataFunctor_operator_call {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define HKVOLATILE_SPECIAL_MEMBERS

namespace BSContainer { enum ForEachResult : int { kStop, kContinue }; }
class hkRootLevelContainer;
class BSAnimationDBData {
public:
    virtual ~BSAnimationDBData();
    virtual const BSFixedString& GetDataName() const = 0;
};
namespace BShkbHkxDB {
struct DBTraits;
class hkxDBData : public hkLoader, public BSAnimationDBData {
public:
    hkRootLevelContainer *pContainer;
};
class QueuedHandles {
public:
    bool AddhkxRequestExtensionFixed(const char *apFilename);
};
}
namespace BSResource {
template<class Traits> class EntryDB;
template<class Traits, class DB> struct EntryDBTraits { struct CArgs; };
struct EntryBase {
    unsigned NameID[3];
    volatile unsigned Ctrl;
    void *pStream;
};
template<class T, class Args> class Entry : public EntryBase {
public:
    Entry *pNext;
    T Data;
    unsigned UserFlags;
};
template<class E, class DB> class RHandleType {
public:
    E *pEntry;
    bool IsLoaded() const {
        if (!pEntry)
            return false;
        const unsigned state = pEntry->Ctrl & 0x70000000;
        return state == 0x30000000 || state == 0x40000000;
    }
};
}
typedef BSResource::EntryDB<BShkbHkxDB::DBTraits> AnimationDB;
typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, AnimationDB>::CArgs> AnimationEntry;
typedef BSResource::RHandleType<AnimationEntry, AnimationDB> AnimationHandle;
namespace BShkbHkxDBUtils { const BSFixedString& QhkxDBDataName(); }

extern const char str_empty[];
typedef BSStaticStringT<260> PathString;
namespace FilePathUtilities {
bool SplitPath(const char *, PathString&, PathString&);
bool SplitExt(const char *, PathString&, PathString&);
bool Join(const char *, const char *, PathString&);
}
// The string setter receives the base address of the fixed buffer.
extern bool BSStringT_char_260_FixedLengthMemoryManagementPol_Set(void *self, const char *apString, unsigned __int64 auiMaxLen);
extern void GetAnimationFilenameFromPath(const char *apAnimationFilePath, PathString& arFilenameWithExtension,
                          BSFixedString& arFilenameSansExtension);

class hkaAnimationBinding : public hkReferencedObject {};
class hkbAnimationBindingWithTriggers : public hkReferencedObject {
public:
    struct Trigger;
    hkRefPtr<hkaAnimationBinding> m_binding;
    hkArray<Trigger> m_triggers;
    hkStringPtr m_name;
    hkbAnimationBindingWithTriggers();
};
class hkbNodeInfo;
class hkbNode : public hkReferencedObject {
public:
    char bindableState[0x20];
    unsigned __int64 m_userData;
    hkStringPtr m_name;
    unsigned short m_id;
    signed char m_cloneState;
    unsigned char m_type;
    hkbNodeInfo* m_nodeInfo;
};
class hkbBehaviorGraph : public hkbNode {};
class hkbGeneratorSyncInfo;
class hkbGenerator : public hkbNode {
    char m_partitionInfo[40];
    hkbGeneratorSyncInfo* m_syncInfo;
    int m_pad;
};
class hkbClipGenerator : public hkbGenerator {
public:
    hkStringPtr m_animationBundleName, m_animationName;
};
class hkbBehaviorReferenceGenerator : public hkbGenerator {
public:
    hkStringPtr m_behaviorName;
};
enum hkbNodeType { HKB_NODE_TYPE_BEHAVIOR_REFERENCE_GENERATOR = 2, HKB_NODE_TYPE_CLIP_GENERATOR = 4 };

extern const hkClass hkbBehaviorGraphClass;
extern const char *hkClass_getName(const hkClass *self);
extern void *hkRootLevelContainer_findObjectByType(const hkRootLevelContainer *self, const char *typeName, const void *prevObject);
// Cleanup receives the addresses of the node set and arena subobjects.
extern void BSTBTreePolicy_dtor_hkbNode(void *seenNodes);
extern void BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_dtor(void *visitQueue);
namespace BShkbUtils {
unsigned RetrieveBindingFromContainer(hkRootLevelContainer&, hkaAnimationBinding*&, const char *);
class GraphTraverser {
    struct NodeArena { void *storage[8]; } VisitQueue;
    struct NodeSet { void *Map[4]; } SeenNodes;
    int Flags;
public:
    GraphTraverser(int, hkbNode*);
    hkbNode *Next();
    ~GraphTraverser() {
        BSTBTreePolicy_dtor_hkbNode(&SeenNodes);
        BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_dtor(&VisitQueue);
    }
};
}

struct LoadedBehavior;
// Construction passes the address of the destination followed by the referenced graph.
extern void LoadedBehavior_ctor_hkbBehaviorGraph(LoadedBehavior*, hkReferencedObject*);
struct LoadedBehavior {
    hkbBehaviorGraph *spLoadedBehavior;
    explicit LoadedBehavior(hkbBehaviorGraph *graph) { LoadedBehavior_ctor_hkbBehaviorGraph(this, graph); }
    ~LoadedBehavior() {
        if (spLoadedBehavior)
            spLoadedBehavior->removeReference();
    }
};

typedef BSTArray<BSFixedString, BSTArrayHeapAllocator> StringArray;

static __forceinline const BSFixedString& GetPath(const StringArray& array, unsigned index) {
    const BSFixedString *paths = static_cast<const BSFixedString*>(array.data);
    return paths[index];
}

typedef BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8> > BehaviorArray;
extern unsigned BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_Add(BehaviorArray *self, const LoadedBehavior& aValue);
extern bool IsInArray_BSFixedString_BSTArrayHeapAllocator_hkStringPtr(const StringArray& arArray, const hkStringPtr& arValue);
extern unsigned BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_hkStringPtr(StringArray *self, hkStringPtr name);
namespace BSCRC32 { void GenerateCRC(unsigned& aiCRC, unsigned __int64 auiData, unsigned aInitialValue); }

struct BehaviorRef {
    hkbBehaviorGraph *pPtr;
    BehaviorRef() : pPtr(0) {}
    ~BehaviorRef() {
        if (pPtr)
            pPtr->removeReference();
    }
    __forceinline hkbBehaviorGraph *operator=(hkbBehaviorGraph *rhs) {
        hkbBehaviorGraph *old = pPtr;
        pPtr = rhs;  // Q14: store before addReference keeps r15 and dead old-ref alignment pad
        if (rhs)
            rhs->addReference();
        if (old)
            old->removeReference();
        return pPtr;
    }
    operator hkbBehaviorGraph*() const { return pPtr; }
};

struct BSTSmartPointer {
    hkbAnimationBindingWithTriggers *pPtr;
    BSTSmartPointer() : pPtr(0) {}
    void release() {
        if (pPtr)
            pPtr->removeReference();
    }
    void acquire(hkbAnimationBindingWithTriggers *binding) {
        if (binding) {
            binding->addReference();
            pPtr = binding;
        }
    }
};
struct ScopedBindingPtr : BSTSmartPointer {
    ~ScopedBindingPtr() { release(); }
};
struct BSTScatterTableEntry {
    BSFixedString Key;
    BSTSmartPointer Value;
    BSTScatterTableEntry *pNext;
};
struct BindingKernel;
// The insert takes the kernel and table separately and reads a single binding pointer by reference.
extern bool BSTScatterTableKernel_SetAt_BSSubBehaviorGraphSingleton(BindingKernel *self, BSTScatterTableEntry *apTable, unsigned auiHashValue,
                          const BSFixedString& aKey, const BSTSmartPointer& aValue, NoOpPreviousValueFunctor& arPreviousValueHandler);
// Rehash receives the same kernel as the insert.
extern void BSTScatterTableBase_Rehash_hkbAnimationBindingWithTriggers(BindingKernel *self);
struct BindingKernel {
    unsigned uiOffset, uiSize, uiFree, uiLastFree;
    BSTScatterTableEntry *pSentinel;
    void *pAllocator;
    BSTScatterTableEntry *pTable;

    __forceinline bool GetAt(const BSFixedString& key, BSTSmartPointer& value, bool requireBinding = false) const {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
        BSTScatterTableEntry *found = 0;
        if (pTable) {
            BSTScatterTableEntry *slot = &pTable[hash & (uiSize - 1)];
            if (slot && slot->pNext) {
                do {
                    if (slot->Key.pData == key.pData) {
                        found = slot;
                        break;
                    }
                    slot = slot->pNext;
                } while (slot && slot != pSentinel);
            }
        }
        BSTScatterTableEntry *entry = found;
        bool ok = entry != 0;
        if (ok) {
            hkbAnimationBindingWithTriggers* binding = entry->Value.pPtr;
            if (!binding)
                return !requireBinding;
            value.acquire(binding);
        }
        return ok;
    }
    __forceinline void SetAt(const BSFixedString& key, const BSTSmartPointer& value) {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
        const unsigned savedHash = hash;
        NoOpPreviousValueFunctor previous;
        while (!BSTScatterTableKernel_SetAt_BSSubBehaviorGraphSingleton(this, pTable, savedHash, key, value, previous))
            BSTScatterTableBase_Rehash_hkbAnimationBindingWithTriggers(this);
    }
};
extern BSTScatterTableEntry *BSTScatterTableKernel_GetNewEntry_hkbAnimationBindingWithTriggers(BindingKernel *self, BSTScatterTableEntry *apTable);
extern BSFixedString *BSFixedString_ctor_2(BSFixedString *self, const BSFixedString& aRhs);

// @f4-second-body 0x141712c50
BSTScatterTableEntry *BSTScatterTableEntry_ctor_hkbAnimationBindingWithTriggers(BSTScatterTableEntry *self, BSTScatterTableEntry *apNext, const BSFixedString& aKey, const BSTSmartPointer& aValue) {
    BSFixedString_ctor_2(&self->Key, aKey);  // Q14: direct copy-ctor call avoids placement-new null test
    self->Value.pPtr = aValue.pPtr;
    if (aValue.pPtr)
        aValue.pPtr->addReference();
    self->pNext = apNext;
    return self;
}

// @f4-second-body 0x1416f9220
const BSTSmartPointer& BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton(BSTSmartPointer *self, const BSTSmartPointer& aRhs) {
    hkbAnimationBindingWithTriggers *rhs = aRhs.pPtr;
    hkbAnimationBindingWithTriggers *old = self->pPtr;
    if (rhs != old) {
        if (rhs)
            rhs->addReference();
        self->pPtr = rhs;
        if (old)
            old->removeReference();
    }
    return *self;
}

// @f4-second-body 0x141712710
bool BSTScatterTableKernel_SetAt_BSSubBehaviorGraphSingleton(BindingKernel *self, BSTScatterTableEntry *apTable, unsigned auiHashValue,
                   const BSFixedString& aKey, const BSTSmartPointer& aValue,
                   NoOpPreviousValueFunctor& arPreviousValueHandler) {
    (void)arPreviousValueHandler;
    bool result = false;
    if (apTable) {
        BSTScatterTableEntry *slot = &apTable[(self->uiSize - 1) & size_t(auiHashValue)];
        if (!slot->pNext) {
            BSTScatterTableEntry_ctor_hkbAnimationBindingWithTriggers(slot, self->pSentinel, aKey, aValue);
            --self->uiFree;
            result = true;
        } else {
            BSTScatterTableEntry *current = slot;
            do {
                if (current->Key.pData == aKey.pData) {
                    BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton(&current->Value, aValue);
                    result = true;
                    break;
                }
                current = current->pNext;
            } while (current != self->pSentinel);
            if (!result) {
                BSTScatterTableEntry *available = BSTScatterTableKernel_GetNewEntry_hkbAnimationBindingWithTriggers(self, apTable);
                if (available) {
                    unsigned hash;
                    BSCRC32::GenerateCRC(hash, reinterpret_cast<size_t>(slot->Key.pData), 0);
                    BSTScatterTableEntry *head = &apTable[(self->uiSize - 1) & size_t(hash)];
                    if (slot == head) {
                        BSTScatterTableEntry_ctor_hkbAnimationBindingWithTriggers(available, slot->pNext, aKey, aValue);
                        slot->pNext = available;
                    } else {
                        while (head->pNext != slot)
                            head = head->pNext;
                        memcpy_s(available, sizeof(BSTScatterTableEntry), slot, sizeof(BSTScatterTableEntry));
                        head->pNext = available;
                        BSTScatterTableEntry_ctor_hkbAnimationBindingWithTriggers(slot, self->pSentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}

struct BindingMap {
    void *policy;
    BindingKernel kernel;
};
struct SharedBehaviorGraphData {
    BindingMap AnimationBindingMap;
    char mNameToEventID[48], mNameToVariableID[48], mNameToCharacterPropertyID[48];
    hkbBehaviorGraph *pRootSubGraph;
    BehaviorArray LoadedSubBehaviorA;
    char StateMachineTemplateMap[48];
    hkReferencedObject *spGlobalTransitionData;
};
class BSSubBehaviorGraphSingletonData {
public:
    char taskState[64];
    SharedBehaviorGraphData SharedData;
    void *spSubBehaviorHandles;
    StringArray LoadedBehaviorFileA, AnimationPathA;
    const BSFixedString GraphNameC;
    unsigned __int64 IdentifierC;
    unsigned short usUseCount;
    unsigned char ucID;
    bool bFinishedLoading, bFoundSubgraphFilenames;
};
class QueuedSubBehaviorHandles : public BShkbHkxDB::QueuedHandles {};
class SubBehaviorCollection;
// Both callers dereference the returned smart pointer once to reach the queue.
extern QueuedSubBehaviorHandles *const &BSAutoQueuedResourceCollection_QueuedSubBehaviorHandles_operator_arrow(SubBehaviorCollection *self);

namespace {
// The call operator reads the data and queue pointers before updating the queued flag.
struct LoadAppropriateDataFunctor {
    BSSubBehaviorGraphSingletonData *pData;
    SubBehaviorCollection *pQueue;
    bool bQueued;
    BSContainer::ForEachResult operator()(const BSFixedString& arName, const AnimationHandle& arHandle);
};

// src: PC_PDB_2019 0x1417141d0
BSContainer::ForEachResult LoadAppropriateDataFunctor::operator()(const BSFixedString& arName, const AnimationHandle& arHandle) {
    hkRootLevelContainer *container;
    if (arHandle.IsLoaded() && arHandle.pEntry->Data &&
        arHandle.pEntry->Data->GetDataName().pData == BShkbHkxDBUtils::QhkxDBDataName().pData) {
        BShkbHkxDB::hkxDBData *data = static_cast<BShkbHkxDB::hkxDBData*>(arHandle.pEntry->Data);
        container = data ? data->pContainer : 0;
    } else {
        container = 0;
    }
    BehaviorRef behavior;
    if (!container)
        return BSContainer::kContinue;
    hkaAnimationBinding *pbinding = 0;
    BShkbUtils::RetrieveBindingFromContainer(*container, pbinding, arName.QString());
    if (pbinding) {
        PathString tempString;
        BSFixedString animationNameMapLookup;
        {
            const char *file = arName.QString();
            PathString root, path;
            BSStringT_char_260_FixedLengthMemoryManagementPol_Set(&tempString, file, 0);
            FilePathUtilities::SplitPath(tempString.c_str(), path, tempString);
            FilePathUtilities::SplitExt(tempString.c_str(), root, path);
            animationNameMapLookup = BSFixedString(root.c_str());
        }
        ScopedBindingPtr spbwt;
        if (!pData->SharedData.AnimationBindingMap.kernel.GetAt(animationNameMapLookup, spbwt, true)) {
            hkRefPtr<hkbAnimationBindingWithTriggers> binding;
            hkbAnimationBindingWithTriggers *raw = new hkbAnimationBindingWithTriggers;
            spbwt.acquire(raw);
            binding.setAndDontIncrementRefCount(raw);  // Q14: dead old-ref check after acquire aligns +0x0280
            spbwt.pPtr->m_binding = pbinding;
            pData->SharedData.AnimationBindingMap.kernel.SetAt(animationNameMapLookup, spbwt);
        }
    } else {
        hkbBehaviorGraph *graph = static_cast<hkbBehaviorGraph*>(
            hkRootLevelContainer_findObjectByType(container, hkClass_getName(&hkbBehaviorGraphClass), 0));
        if (behavior = graph) {
            LoadedBehavior temp(behavior);
            BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_Add(&pData->SharedData.LoadedSubBehaviorA, temp);
        }
        if (!pData->bFoundSubgraphFilenames) {
            BShkbUtils::GraphTraverser traverser(12, behavior);
            PathString animationFileWithExtension, animationFullPath;
            BSFixedString mapNameLookup;
            while (hkbNode *node = traverser.Next()) {
                if (node->m_type == HKB_NODE_TYPE_CLIP_GENERATOR && pData->AnimationPathA.size) {
                    const char *animation = static_cast<hkbClipGenerator*>(node)->m_animationName.cString();
                    if (!animation)
                        continue;
                    GetAnimationFilenameFromPath(animation, animationFileWithExtension, mapNameLookup);
                    ScopedBindingPtr spbwt;
                    // A present key with a null value already has a pending request.
                    BSTSmartPointer empty;
                    if (!pData->SharedData.AnimationBindingMap.kernel.GetAt(mapNameLookup, spbwt)) {
                        pData->SharedData.AnimationBindingMap.kernel.SetAt(mapNameLookup, empty);
                        bool queued = false;
                        for (unsigned i = 0; i < pData->AnimationPathA.size && !queued; ++i) {
                            FilePathUtilities::Join(GetPath(pData->AnimationPathA, i).QString(),
                                                    animationFileWithExtension.c_str(), animationFullPath);
                            queued = BSAutoQueuedResourceCollection_QueuedSubBehaviorHandles_operator_arrow(pQueue)->AddhkxRequestExtensionFixed(animationFullPath.c_str());
                        }
                        bQueued = bQueued || queued;
                    }
                } else if (node->m_type == HKB_NODE_TYPE_BEHAVIOR_REFERENCE_GENERATOR) {
                    const hkStringPtr& name = static_cast<hkbBehaviorReferenceGenerator*>(node)->m_behaviorName;
                    if (!IsInArray_BSFixedString_BSTArrayHeapAllocator_hkStringPtr(pData->LoadedBehaviorFileA, name)) {
                        BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_hkStringPtr(&pData->LoadedBehaviorFileA, name);
                        PathString path, behaviorFile, temp;
                        FilePathUtilities::SplitPath(arName.QString(), path, temp);
                        FilePathUtilities::SplitPath(name.cString(), temp, behaviorFile);
                        FilePathUtilities::Join(path.c_str(), behaviorFile.c_str(), behaviorFile);
                        bQueued = BSAutoQueuedResourceCollection_QueuedSubBehaviorHandles_operator_arrow(pQueue)->AddhkxRequestExtensionFixed(behaviorFile.c_str()) || bQueued;
                    }
                }
            }
        }
    }
    return BSContainer::kContinue;
}

}
}   // namespace ns_LoadAppropriateDataFunctor_operator_call
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")

// @f4 0x141715420  bssystem/IDeferredDeleter.h:553
namespace ns_CleanupQueue_CleanupNow_BSSubBehaviorGraphSingletonDataQueuePolicy {
typedef uint64_t vfunc_t(...);

extern __declspec(thread) uint32_t etMemContextS;


class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void CleanupQueue_CleanupNow_BSSubBehaviorGraphSingletonDataQueuePolicy(uint64_t self,int64_t *aItem)
{
    int *v1;
    uint64_t *v3;

    MemoryContextScope ctx0(0x73);
    v3 = (uint64_t *)*aItem;
    if (v3 != (uint64_t *)0x0) {
        _InterlockedIncrement((long *)&*(int *)(v3 + 6));
        v1 = (int *)(v3 + 6);
        if (_InterlockedDecrement((long *)&*v1) == 0) {
            (*(vfunc_t *)(*(vfunc_t **)*v3))(v3,1);
        }
    }
    return;
}
}   // namespace ns_CleanupQueue_CleanupNow_BSSubBehaviorGraphSingletonDataQueuePolicy

// @f4 0x1417160e0  bsanimation/BSSubBehaviorGraphSingleton.cpp:121
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSSubBehaviorGraphSingletonData_OnLoadFinished {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

namespace BSCRC32
{
void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

class hkbBehaviorGraphStringData : public hkReferencedObject
{
public:
    hkArray<hkStringPtr> m_eventNames;               // 10
    hkArray<hkStringPtr> m_attributeNames;           // 20
    hkArray<hkStringPtr> m_variableNames;            // 30
    hkArray<hkStringPtr> m_characterPropertyNames;   // 40
};

class hkbBehaviorGraphData : public hkReferencedObject
{
public:
    unsigned __int64 m_attributeDefaults_m_data;
    unsigned __int64 unk18;
    unsigned __int64 m_variableInfos_m_data;
    unsigned __int64 unk28;
    unsigned __int64 m_characterPropertyInfos_m_data;
    unsigned __int64 unk38;
    unsigned __int64 m_eventInfos_m_data;
    unsigned __int64 unk48;
    unsigned __int64 m_variableBounds_m_data;
    unsigned __int64 unk58;
    unsigned __int64 m_variableInitialValues;
    hkRefPtr<hkbBehaviorGraphStringData> m_stringData;   // 68
};

class hkbAnimationBindingWithTriggers : public hkReferencedObject
{
};

class hkbBehaviorGraph : public hkReferencedObject
{
public:
    class GlobalTransitionData : public hkReferencedObject
    {
    };

    const char* getName() const { return m_name.cString(); }
    void initializeGlobalTransitionData();
    void setGlobalTransitionData(GlobalTransitionData* apData);

    unsigned __int64 m_variableBindingSet_m_pntr;
    unsigned __int64 m_cachedBindables_m_data;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    hkUlong m_userData;     // 30
    hkStringPtr m_name;     // 38
    unsigned __int64 unk40;
    unsigned __int64 m_nodeInfo;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 m_syncInfo;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 m_uniqueIdPool_m_data;
    unsigned __int64 unk98;
    unsigned __int64 m_idToStateMachineTemplateMap;
    unsigned __int64 m_mirroredExternalIdMap_m_data;
    unsigned __int64 unkb0;
    unsigned __int64 m_pseudoRandomGenerator;
    unsigned __int64 m_rootGenerator_m_pntr;
    hkRefPtr<hkbBehaviorGraphData> m_data;   // c8
    unsigned __int64 m_template_m_pntr;
    unsigned __int64 m_rootGeneratorClone;
    unsigned __int64 m_activeNodes;
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;   // e8
};

// Q14: the engine's smart pointer over a Havok reference count
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            pPtr->removeReference();
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (arOther.pPtr != pPtr)
        {
            T* pOld = pPtr;
            pPtr = Acquire(arOther.pPtr);
            if (pOld)
                pOld->removeReference();
        }
        return *this;
    }
    BSTSmartPointer& operator=(T* apPtr)
    {
        if (apPtr != pPtr)
        {
            T* pOld = pPtr;
            pPtr = Acquire(apPtr);
            if (pOld)
                pOld->removeReference();
        }
        return *this;
    }
    static T* Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->addReference();
        return apPtr;
    }    operator T*() const { return pPtr; }
    T& operator*() const { return *pPtr; }

    T* pPtr;
};


struct BSTScatterTableEntry_BSFixedString_int
{
    BSFixedString Key;
    int Value;
    BSTScatterTableEntry_BSFixedString_int* pNext;
};

// Q14: the name-to-index scatter table with its inline insert loop and kernel entry points
class NameToIDTable
{
public:
    static unsigned int Hash(const BSFixedString& arKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, (unsigned __int64)arKey.pData, 0);
        return uiCRC;
    }

    bool BSTScatterTableKernel_SetAt_BSFixedString_int_NoOpPreviousValueFunctor(BSTScatterTableEntry_BSFixedString_int* apEntries, unsigned int auiHash, const BSFixedString& arKey, const int& arValue,
        NoOpPreviousValueFunctor& arFunctor);
    void BSTScatterTableBase_Rehash_BSFixedString_int();
    BSTScatterTableEntry_BSFixedString_int* GetNewEntry(BSTScatterTableEntry_BSFixedString_int* apIdeal);

    __forceinline void Insert(const BSFixedString& arKey, const int& arValue)
    {
        const unsigned int uiHash = Hash(arKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!BSTScatterTableKernel_SetAt_BSFixedString_int_NoOpPreviousValueFunctor(pEntries, uiHash, arKey, arValue, kFunctor))
            BSTScatterTableBase_Rehash_BSFixedString_int();
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    BSTScatterTableEntry_BSFixedString_int* pSentinel;
    unsigned __int64 uiAllocatorPad;
    BSTScatterTableEntry_BSFixedString_int* pEntries;
};

// Q14: same-unit body of the table's insert (the kernel's SetAt): it only reads the key and the value it is given
bool NameToIDTable::BSTScatterTableKernel_SetAt_BSFixedString_int_NoOpPreviousValueFunctor(BSTScatterTableEntry_BSFixedString_int* apEntries, unsigned int auiHash, const BSFixedString& arKey,
    const int& arValue, NoOpPreviousValueFunctor&)
{
    if (!apEntries)
        return false;
    BSTScatterTableEntry_BSFixedString_int* pIdeal = &apEntries[auiHash & (uiCapacity - 1)];
    if (!pIdeal->pNext)
    {
        BSTScatterTableEntry_BSFixedString_int* pEnd = pSentinel;
        new (&pIdeal->Key) BSFixedString(arKey);
        pIdeal->Value = arValue;
        pIdeal->pNext = pEnd;
        --uiFree;
        return true;
    }
    for (BSTScatterTableEntry_BSFixedString_int* pEntry = pIdeal; pEntry != pSentinel; pEntry = pEntry->pNext)
    {
        if (pEntry->Key.pData == arKey.pData)
        {
            pEntry->Value = arValue;
            return true;
        }
    }
    BSTScatterTableEntry_BSFixedString_int* pFree = GetNewEntry(pIdeal);
    if (!pFree)
        return false;
    BSTScatterTableEntry_BSFixedString_int* pHome = &apEntries[Hash(pIdeal->Key) & (uiCapacity - 1)];
    if (pHome == pIdeal)
    {
        BSTScatterTableEntry_BSFixedString_int* pNext = pIdeal->pNext;
        new (&pFree->Key) BSFixedString(arKey);
        pFree->Value = arValue;
        pFree->pNext = pNext;
        pIdeal->pNext = pFree;
    }
    else
    {
        BSTScatterTableEntry_BSFixedString_int* pPrev = pHome;
        while (pPrev->pNext != pIdeal)
            pPrev = pPrev->pNext;
        memcpy(pFree, pIdeal, sizeof(BSTScatterTableEntry_BSFixedString_int));
        pPrev->pNext = pFree;
        BSTScatterTableEntry_BSFixedString_int* pEnd = pSentinel;
        new (&pIdeal->Key) BSFixedString(arKey);
        pIdeal->Value = arValue;
        pIdeal->pNext = pEnd;
    }
    return true;
}
class NameToIDMap
{
public:
    unsigned __int64 unk00;
    NameToIDTable kTable;
};

struct AnimationEntry
{
    BSFixedString key;
    BSTSmartPointer<hkbAnimationBindingWithTriggers> value;
    AnimationEntry* pNext;
};

// Q14: the scatter table's iterator
class AnimationIterator
{
public:
    AnimationIterator(AnimationEntry* apEntries, unsigned int auiCapacity)
    {
        AnimationEntry* pFirst = 0;
        AnimationEntry* pBound = 0;
        if (apEntries)
        {
            pBound = apEntries + auiCapacity;
            pFirst = apEntries;
            while (IsEmpty(pFirst, pBound))
                ++pFirst;
        }
        pEntry = pFirst;
        pEnd = pBound;
    }
    AnimationIterator(AnimationEntry* apEnd) : pEntry(apEnd), pEnd(apEnd) {}
    AnimationIterator(const AnimationIterator& arOther) : pEntry(arOther.pEntry), pEnd(arOther.pEnd) {}
    static bool IsEmpty(const AnimationEntry* apEntry, const AnimationEntry* apEnd) { return apEntry < apEnd && !apEntry->pNext; }
    AnimationIterator& operator++()
    {
        do
        {
            ++pEntry;
        } while (pEntry < pEnd && !pEntry->pNext);
        return *this;
    }
    bool operator!=(const AnimationIterator& arOther) const { return pEntry != arOther.pEntry; }
    AnimationEntry* operator->() const { return pEntry; }

    AnimationEntry* pEntry;
    AnimationEntry* pEnd;
};
class AnimationMap
{
public:
    AnimationIterator begin() { return AnimationIterator(pEntries, uiCapacity); }
    AnimationIterator end() { return AnimationIterator(pEntries ? pEntries + uiCapacity : 0); }

    unsigned __int64 unk00;
    unsigned int uiPad08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    void* pSentinel;
    unsigned __int64 uiAllocatorPad;
    AnimationEntry* pEntries;
};
class StateMachineTemplateMap
{
public:
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 pTerminator;
    unsigned __int64 unk20;
    unsigned __int64 pTable;
};

struct LoadedBehavior
{
    hkbBehaviorGraph* pGraph;
};

// Q14: the small array with one inline element
class BSTSmallArray_LoadedBehavior_1
{
public:
    LoadedBehavior* QBuffer() { return uiUsingInternalBuffer ? reinterpret_cast<LoadedBehavior*>(Buffer.InternalA) : Buffer.pExternal; }
    LoadedBehavior& operator[](unsigned int auiIndex) { return QBuffer()[auiIndex]; }
    unsigned int GetSize() const { return iSize; }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        LoadedBehavior* pExternal;
    } Buffer;
    unsigned int iSize;
};


class AnimationSpeedInformation;

void UniqueBehaviorServer_GetUniqueBehaviors(BSTSmallArray_LoadedBehavior_1& arBehaviors);   // UniqueBehaviorServer::GetUniqueBehaviors
void BShkbUtils_LinkSubBehavior(hkbBehaviorGraph& arGraph, const BSTSmallArray_LoadedBehavior_1& arBehaviors, unsigned char aucID);   // BShkbUtils::LinkSubBehavior
const AnimationSpeedInformation* AnimationSpeedInformationSingleton_GetSpeedInformationForSubgraph(const SubgraphIdentifier& arID);   // GetSpeedInformationForSubgraph
void AnimationSpeedInformationUtils_SetupGraphForSpeedInformation(hkbBehaviorGraph& arGraph, const AnimationSpeedInformation& arInfo);   // SetupGraphForSpeedInformation
void BShkbUtils_SetupStateMachineTemplateMap(hkbBehaviorGraph& arNode, StateMachineTemplateMap& arMap);   // BShkbUtils::SetupStateMachineTemplateMap
void BShkbUtils_ConvertAnimationAnnotations(const NameToIDMap& arEventMap, hkbAnimationBindingWithTriggers& arBinding, const char* apAnimationName,
    const char* apGraphName);   // BShkbUtils::ConvertAnimationAnnotations

struct SharedBehaviorGraphData
{
    AnimationMap AnimationBindingMap;                                    // 00
    NameToIDMap mNameToEventID;                                        // 30
    NameToIDMap mNameToVariableID;                                     // 60
    NameToIDMap mNameToCharacterPropertyID;                            // 90
    hkbBehaviorGraph* pRootSubGraph;                                        // c0
    BSTSmallArray_LoadedBehavior_1 LoadedSubBehaviorA;                              // c8
    StateMachineTemplateMap StateMachineTemplates;                       // e0
    BSTSmartPointer<hkbBehaviorGraph::GlobalTransitionData> spGlobalTransitionData;   // 110
};

class BSSubBehaviorGraphSingletonData
{
public:
    void OnLoadFinished();

    unsigned __int64 unk00;
    unsigned __int64 iKey;
    unsigned __int64 pLeft;
    unsigned __int64 pRight;
    unsigned __int64 ppRoot;
    unsigned __int64 uiParentAndBlack;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    SharedBehaviorGraphData SharedData;            // 40
    void* spSubBehaviorHandles;                    // 158
    void* LoadedBehaviorFileA_pBuffer;                  // 160
    unsigned int LoadedBehaviorFileA_iAllocSize;     // 168
    unsigned int uiLoadedBehaviorFilePad;          // 16c
    unsigned int LoadedBehaviorFileA_iSize;        // 170
    unsigned int uiLoadedBehaviorFilePad2;         // 174
    void* AnimationPathA_pBuffer;                       // 178
    unsigned int AnimationPathA_iAllocSize;          // 180
    unsigned int uiAnimationPathPad;               // 184
    unsigned int AnimationPathA_iSize;             // 188
    unsigned int uiAnimationPathPad2;              // 18c
    const BSFixedString GraphNameC;                // 190
    const SubgraphIdentifier IdentifierC;          // 198
    unsigned short usUseCount;                     // 1a0
    unsigned char ucID;                            // 1a2
    bool bFinishedLoading;                         // 1a3
    bool bFoundSubgraphFilenames;                  // 1a4
};

// src: PC_PDB_2019 0x1417160e0
void BSSubBehaviorGraphSingletonData::OnLoadFinished()
{
    UniqueBehaviorServer_GetUniqueBehaviors(SharedData.LoadedSubBehaviorA);
    if (SharedData.LoadedSubBehaviorA.GetSize() > 0)
        SharedData.pRootSubGraph = SharedData.LoadedSubBehaviorA[0].pGraph;

    if (SharedData.pRootSubGraph)
    {
        for (unsigned int i = 0; i < SharedData.LoadedSubBehaviorA.GetSize(); ++i)
        {
            if (SharedData.LoadedSubBehaviorA[i].pGraph)
                SharedData.LoadedSubBehaviorA[i].pGraph->m_userData = (hkUlong)SharedData.pRootSubGraph;
        }
        BShkbUtils_LinkSubBehavior(*SharedData.pRootSubGraph, SharedData.LoadedSubBehaviorA, ucID);

        const AnimationSpeedInformation* pspeedInfo = AnimationSpeedInformationSingleton_GetSpeedInformationForSubgraph(IdentifierC);
        if (pspeedInfo)
            AnimationSpeedInformationUtils_SetupGraphForSpeedInformation(*SharedData.pRootSubGraph, *pspeedInfo);

        hkbBehaviorGraphStringData* pStringData =
            SharedData.pRootSubGraph->m_data ? SharedData.pRootSubGraph->m_data->m_stringData.val() : 0;

        for (int iEvent = 0; pStringData && iEvent < pStringData->m_eventNames.getSize(); ++iEvent)
            SharedData.mNameToEventID.kTable.Insert(BSFixedString(pStringData->m_eventNames[iEvent].cString()), iEvent);
        for (int iVariable = 0; pStringData && iVariable < pStringData->m_variableNames.getSize(); ++iVariable)
            SharedData.mNameToVariableID.kTable.Insert(BSFixedString(pStringData->m_variableNames[iVariable].cString()), iVariable);
        for (int iProperty = 0; pStringData && iProperty < pStringData->m_characterPropertyNames.getSize(); ++iProperty)
            SharedData.mNameToCharacterPropertyID.kTable.Insert(
                BSFixedString(pStringData->m_characterPropertyNames[iProperty].cString()), iProperty);

        BShkbUtils_SetupStateMachineTemplateMap(*SharedData.pRootSubGraph, SharedData.StateMachineTemplates);
        SharedData.pRootSubGraph->initializeGlobalTransitionData();
        SharedData.spGlobalTransitionData = SharedData.pRootSubGraph->m_globalTransitionData;
        SharedData.pRootSubGraph->setGlobalTransitionData(0);
    }

    BSFixedString animationName;
    BSTSmartPointer<hkbAnimationBindingWithTriggers> spBinding;
    for (AnimationIterator it = SharedData.AnimationBindingMap.begin(); it != SharedData.AnimationBindingMap.end(); ++it)
    {
        // Q14: the entry read through a reference to the iterator's position keeps that position in its stack slot
        AnimationEntry* const& pEntry = it.pEntry;
        if (pEntry)
        {
            animationName = pEntry->key;
            spBinding = pEntry->value;
        }
        if (spBinding)
        {
            // Q14: the empty-name literal (not hoisted out of the loop)
            const char* pGraphName = SharedData.pRootSubGraph ? SharedData.pRootSubGraph->getName() : "";
            BShkbUtils_ConvertAnimationAnnotations(SharedData.mNameToEventID, *spBinding, animationName.QString(), pGraphName);
        }
    }
    bFinishedLoading = true;
}
}   // namespace ns_BSSubBehaviorGraphSingletonData_OnLoadFinished
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x1417166e0  bssystem/IDeferredDeleter.h:294
namespace ns_QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_Pop {
class MemoryManager {
protected:
    static void UpdateInitState(char* apMem, uint32_t* apState);
public:
    void Deallocate(void* apMem, bool abAligned);
    static __forceinline MemoryManager* GetSingleton();
};

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

__forceinline MemoryManager* MemoryManager::GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

namespace BSTLocklessQueue {

template <class T, uint32_t SIZE, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    uint8_t unk00[((SIZE * 8 + 0x7f) & ~0x7f) + 0x200];
    T* Next();
    void Add(T* apData);
};

} // namespace BSTLocklessQueue


template <class T, uint32_t PAGE_SIZE = 256>
class BSTObjectArena : public BSTObjectArenaHeapAlloc {
public:
    struct Page {
        T cBuffer[PAGE_SIZE];
        Page* pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    uint64_t pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    uint32_t Size;

    __forceinline void PopFront() {
        pCurrHeadPos->~T();
        Page* pPage = pHead;
        pCurrHeadPos++;
        if (pCurrHeadPos >= &pPage->cBuffer[PAGE_SIZE]) {
            Page* pNext = pPage->pNext;
            if (pPage == pCurr) {
                pCurrAddPos = 0;
                pCurrHeadPos = 0;
                ppTail = &pHead;
                pCurr = 0;
            } else {
                pCurrHeadPos = pNext->cBuffer;
            }
            Deallocate(pPage);
            pHead = pNext;
        }
        --Size;
    }
};

template <class T, uint32_t N>
class QueueWithOverflow {
public:
    uint8_t ItemQueue_ObjectA[(sizeof(T) * N + 0x7f) & ~0x7f];
    BSTLocklessQueue::PtrMultiProdCons<T, N * 2, 0> ItemQueue_Queued;
    BSTLocklessQueue::PtrMultiProdCons<T, N * 2, 0> ItemQueue_Free;
    BSSpinLock OverflowLock;
    BSTObjectArena<T, 256> OverflowA;

    bool Pop(T& arOut);
};

class NiRefObjectVDel {
public:
    virtual ~NiRefObjectVDel();
    uint8_t unk08[0x28];
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    __forceinline NiPointer() : m_pObject(0) {}
    __forceinline ~NiPointer() {
        T* p = m_pObject;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->m_uiRefCount, -1) - 1;
            if (c == 0) {
                delete p;
            }
        }
    }
    __forceinline NiPointer& operator=(T* p) {
        if (m_pObject != p) {
            T* old = m_pObject;
            if (p) {
                _InterlockedIncrement(&p->m_uiRefCount);
            }
            m_pObject = p;
            if (old) {
                long c = _InterlockedExchangeAdd(&old->m_uiRefCount, -1) - 1;
                if (c == 0) {
                    delete old;
                }
            }
        }
        return *this;
    }
    __forceinline NiPointer& operator=(const NiPointer& o) {
        T* old = m_pObject;
        T* p = o.m_pObject;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->m_uiRefCount);
            }
            m_pObject = p;
            if (old) {
                long c = _InterlockedExchangeAdd(&old->m_uiRefCount, -1) - 1;
                if (c == 0) {
                    delete old;
                }
            }
        }
        return *this;
    }
};
class BSSubBehaviorGraphSingletonData : public NiRefObjectVDel {};

typedef QueueWithOverflow<NiPointer<BSSubBehaviorGraphSingletonData>, 64> TargetQueue;

// src: PC_PDB_2019 0x1417166e0
template <>
bool TargetQueue::Pop(NiPointer<BSSubBehaviorGraphSingletonData>& arItem)
{
    bool bPopped = false;
    NiPointer<BSSubBehaviorGraphSingletonData>* pItem = ItemQueue_Queued.Next();
    if (pItem) {
        arItem = *pItem;
        *pItem = 0;
        ItemQueue_Free.Add(pItem);
        bPopped = true;
    } else {
        BSAutoLock<BSSpinLock> lock(OverflowLock);
        if (OverflowA.Size != 0) {
            arItem = *OverflowA.pCurrHeadPos;
            OverflowA.PopFront();
            bPopped = true;
        }
    }
    return bPopped;
}
}   // namespace ns_QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_Pop

// @f4 0x141716910  bssystem/IDeferredDeleter.h:567
namespace ns_CleanupQueue_PumpQueue_BSSubBehaviorGraphSingletonDataQueuePolicy {
// addr: 0x140d33590
// src: public symbols, PC_PDB_2019 0x140d33590
// CleanupQueue<QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::PumpQueue

extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_140d33590
{
    explicit ScopedMemoryContext_140d33590(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140d33590() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class IOTask
{
public:
    virtual void* DeleteThis(unsigned int flags);
    char pad[0x28];
    volatile long m_uiRefCount;
};

inline long AtomicDecrement_140d33590(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

template <class T>
class NiPointer_140d33590
{
public:
    NiPointer_140d33590() throw() : m_pObject(0) {}
    ~NiPointer_140d33590() throw()
    {
        if (m_pObject && AtomicDecrement_140d33590(&m_pObject->m_uiRefCount) == 0)
            m_pObject->DeleteThis(1);
    }
    T* m_pObject;
};

struct Queue_140d33590 { char data[0xf00]; };
bool QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_Pop(Queue_140d33590* q, NiPointer_140d33590<IOTask>& out) throw();

struct CleanupQueue_140d33590
{
    char pad[0x80];
    Queue_140d33590 ItemQueue;

    // Pops one queued entry; the entry is released when it leaves scope.
    bool PopItem()
    {
        NiPointer_140d33590<IOTask> item;
        return QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_Pop(&ItemQueue, item);
    }

    bool CleanupQueue_PumpQueue_BSSubBehaviorGraphSingletonDataQueuePolicy();
};

bool CleanupQueue_140d33590::CleanupQueue_PumpQueue_BSSubBehaviorGraphSingletonDataQueuePolicy()
{
    ScopedMemoryContext_140d33590 scope(0x73);
    if (PopItem())
        return true;
    return false;
}
}   // namespace ns_CleanupQueue_PumpQueue_BSSubBehaviorGraphSingletonDataQueuePolicy

// @f4 0x141716fa0  bsanimation/BSSubBehaviorGraphSingleton.cpp:96
namespace ns_BSSubBehaviorGraphSingletonData_RequestAdditionalFiles {
class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

enum IO_TASK_PRIORITY {
    IO_TASK_PRIORITY_CRITICAL,
    IO_TASK_PRIORITY_VERY_HIGH,
    IO_TASK_PRIORITY_HIGH,
    IO_TASK_PRIORITY_MID,
    IO_TASK_PRIORITY_LOW,
    IO_TASK_PRIORITY_VERY_LOW
};

class QueuedFile : public IOTask {
public:
    void DeleteThis() { delete this; }
    uint32_t DecRefCount() {
        uint32_t uiCount = _InterlockedDecrement(&iRefCount);
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }
    void QueueMe();
};

struct BSTSmartPointerGamebryoRefCount {
    template <class T> static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T> static void Release(T* apObject) {
        apObject->DecRefCount();
    }
};

template <class T, class RefManager = BSTSmartPointerGamebryoRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() {
        T* p = pPtr;
        if (p)
            RefManager::Release(p);
    }
    BSTSmartPointer& operator=(T* apRhs) {
        if (apRhs != pPtr) {
            T* pOld = pPtr;
            if (apRhs)
                RefManager::Acquire(apRhs);
            pPtr = apRhs;
            if (pOld)
                RefManager::Release(pOld);
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};


namespace BShkbHkxDB {
    class QueuedHandles : public QueuedFile {
    public:
        QueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent);
        bool AddhkxRequestExtensionFixed(const char* apName);

        uint8_t pad40[0x40];
        bool bFlag80;
        uint8_t pad81[0x5f];
    };
}

template <class T>
class BSAutoQueuedResourceCollection {
public:
    BSAutoQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
        : pParent(apParent), ePriority(aePriority) {}
    virtual ~BSAutoQueuedResourceCollection() {
        if (spCollection)
            spCollection->QueueMe();
    }
    const BSTSmartPointer<T>& operator->();

    BSTSmartPointer<T> spCollection;
    QueuedFile* pParent;
    IO_TASK_PRIORITY ePriority;
};

template <class T>
inline const BSTSmartPointer<T>& BSAutoQueuedResourceCollection<T>::operator->() {
    if (!spCollection) {
        void* pMemory = MemoryManager::GetSingleton().Allocate(sizeof(T), 0, false);
        spCollection = pMemory ? new (pMemory) T(ePriority, pParent) : 0;
    }
    return spCollection;
}


template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    struct Page {
        char cBuffer[N * sizeof(T)];
        Page* pNext;
    };

    class const_iterator {
    public:
        const_iterator(T* apCurr, Page* apPage) : pCurr(apCurr), pPage(apPage) {}
        const T* operator->() const { return pCurr; }
        bool operator!=(const const_iterator& aRhs) const { return pCurr != aRhs.pCurr; }
        const_iterator& operator++() {
            ++pCurr;
            if ((char*)pCurr >= pPage->cBuffer + sizeof(pPage->cBuffer)) {
                pPage = pPage->pNext;
                if (pPage)
                    pCurr = (T*)pPage->cBuffer;
            }
            return *this;
        }

        T* pCurr;
        Page* pPage;
    };

    char* GetAddPos() const {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->cBuffer + sizeof(pCurr->cBuffer) && pCurr->pNext)
            pPos = pCurr->pNext->cBuffer;
        return pPos;
    }
    const_iterator begin() const {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? (T*)pCurrHeadPos : 0, pHead);
    }
    const_iterator end() const { return const_iterator((T*)GetAddPos(), 0); }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};

namespace {
    class QueuedSubBehaviorHandles : public QueuedFile {
    };
}




class BSSubBehaviorGraphSingletonData : public IOTask {
public:
    void RequestAdditionalFiles(const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arAddtionalFileToRequestAC);

    SharedBehaviorGraphData SharedData;
    NiPointer<QueuedSubBehaviorHandles> spSubBehaviorHandles;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> LoadedBehaviorFileA;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> AnimationPathA;
    const BSFixedString GraphNameC;
    const SubgraphIdentifier IdentifierC;
    uint16_t usUseCount;
    uint8_t ucID;
    bool bFinishedLoading;
    bool bFoundSubgraphFilenames;
};

// src: PC_PDB_2019 0x141716fa0
void BSSubBehaviorGraphSingletonData::RequestAdditionalFiles(const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arAddtionalFileToRequestAC)
{
    if (arAddtionalFileToRequestAC.Size) {
        BSAutoQueuedResourceCollection<BShkbHkxDB::QueuedHandles> autoQueue((IO_TASK_PRIORITY)ePriority, spSubBehaviorHandles);
        autoQueue->bFlag80 = false;
        BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::const_iterator it = arAddtionalFileToRequestAC.begin();
        BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::const_iterator itEnd = arAddtionalFileToRequestAC.end();
        for (; it != itEnd; ++it) {
            const char* pName = it->QString();
            autoQueue->AddhkxRequestExtensionFixed(pName);
        }
    }
}
}   // namespace ns_BSSubBehaviorGraphSingletonData_RequestAdditionalFiles

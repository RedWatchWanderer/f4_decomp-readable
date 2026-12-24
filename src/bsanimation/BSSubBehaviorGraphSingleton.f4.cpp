// Functions of bsanimation/BSSubBehaviorGraphSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "NiPointer_NiTexture.h"
#include <intrin.h>
#include "BSTArray.h"
#include <string.h>
#include <new>

// @f4 0x141710dc0
namespace ns_BSSubBehaviorGraphSingleton_RemoveSubGraph {
// src: PC_PDB_2019 0x141710dc0
struct SubgraphHandle
{
    unsigned __int64 ulHandle;
};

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
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long iRefCount;
    uint32_t unk34;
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    void* pQueuedHandles;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> unk160;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> unk178;
    BSFixedString unk190;
    uint64_t unk198;
    unsigned __int16 usUseCount;
    unsigned char ucID;
    bool bFinishedLoading;
    bool unk1A4;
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
    uint32_t unk08;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    uint64_t unk20;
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
                    NiPointer<BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask> spTask(
                        new BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask(spData));
                    pIOManager_2->AddTask(spTask.m_pObject);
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

// @f4 0x141710fa0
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

// src: PC_PDB_2019 (SharedBehaviorGraphData)
struct SharedBehaviorGraphData
{
    // Only the layout of the embedded containers is needed here.
    struct MapStorage
    {
        unsigned __int64 allocator;
        unsigned int reserved, capacity, freeCount, lastFree;
        void* sentinel;
        unsigned __int64 allocatorState;
        void* entries;
    };
    MapStorage AnimationBindingMap;
    MapStorage mNameToEventID;
    MapStorage mNameToVariableID;
    MapStorage mNameToCharacterPropertyID;
    class hkbBehaviorGraph* pRootSubGraph;
    unsigned char LoadedSubBehaviorA[0x18];
    MapStorage StateMachineTemplateMap;
    class BShkbGlobalTransitionData* spGlobalTransitionData;
};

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

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& arOther)
    {
        T* pOld = m_pObject;
        if (pOld != arOther.m_pObject)
        {
            m_pObject = arOther.m_pObject;
            if (m_pObject)
                m_pObject->IncRefCount();
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (SubgraphHandle)
struct SubgraphHandle
{
    unsigned __int64 ulHandle;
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

// @f4 0x141712170
namespace ns_BSTScatterTableBase_KillTable_BSSubBehaviorGraphSingleton_2 {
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

struct FixedStr {
    uint64_t data;
    __forceinline ~FixedStr() {
        BSFixedString_dtor(this);
    }
};

struct HkObj {
    virtual ~HkObj();
    virtual void vf1();
    virtual void vf2();
    virtual void OnZeroRef();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        volatile long memAndRef;
    };
};

struct HkPtr {
    HkObj* ptr;

    __forceinline ~HkPtr() {
        HkObj* p = ptr;
        if (p && p->memSizeAndFlags != 0) {
            long prev;
            long nextVal;
            do {
                prev = p->memAndRef;
                nextVal = prev ^ ((prev ^ (prev - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&p->memAndRef, nextVal, prev) != prev);
            if ((uint16_t)nextVal == 0) {
                p->OnZeroRef();
            }
        }
    }
};

struct ScatterEntry {
    FixedStr key;
    HkPtr value;
    ScatterEntry* next;

    __forceinline ~ScatterEntry() {
        next = 0;
    }
};

typedef void (*Callback)(const FixedStr&, const HkPtr&);

struct ScatterTableBase {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    uint64_t unk18;
    ScatterEntry* entries;

    void KillTable(Callback fn, bool freeMem);
};

// src: PC_PDB_2019 0x141712170
void ScatterTableBase::KillTable(Callback fn, bool freeMem) {
    ScatterEntry* cur = entries;
    if (cur) {
        uint32_t rem = capacity;
        while (rem) {
            --rem;
            if (cur->next) {
                fn(cur->key, cur->value);
                cur->~ScatterEntry();
            }
            ++cur;
        }
        if (freeMem) {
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
}   // namespace ns_BSTScatterTableBase_KillTable_BSSubBehaviorGraphSingleton_2

// @f4 0x141712710
namespace ns_BSTScatterTableKernel_SetAt_BSSubBehaviorGraphSingleton_2 {
struct FixedStr { void* pData; };
struct ValPtr { void* ptr; };
struct ScatterEntry;

extern "C" {
void BSTScatterTableEntry_ctor_BSSubBehaviorGraphSingleton(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const ValPtr* value);
void BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton(ValPtr* dst, const ValPtr* src);
}

struct ScatterEntry {
    FixedStr key;
    ValPtr value;
    ScatterEntry* next;
    __forceinline ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const ValPtr& newValue) {
        BSTScatterTableEntry_ctor_BSSubBehaviorGraphSingleton(this, nextEntry, &newKey, &newValue);
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSSubBehaviorGraphSingleton_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const ValPtr* value);
};

// src: PC_PDB_2019 0x141712710
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const ValPtr* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSSubBehaviorGraphSingleton_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(entry->next, *key, *value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(sentinel, *key, *value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSSubBehaviorGraphSingleton_2

// @f4 0x141715420
namespace ns_CleanupQueue_CleanupNow_NiPointer_BSSubBehaviorGraphSingletonData {
typedef uint64_t vfunc_t(...);

extern __declspec(thread) uint32_t etMemContextS_2;


class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};
void CleanupQueue_CleanupNow_NiPointer_BSSubBehaviorGraphSingletonData(uint64_t a1,int64_t *a2)
{
    int *v1;
    uint64_t *v3;

    MemoryContextScope ctx0(0x73);
    v3 = (uint64_t *)*a2;
    if (v3 != (uint64_t *)0x0) {
        _InterlockedIncrement((long *)&*(int *)(v3 + 6));
        v1 = (int *)(v3 + 6);
        if (_InterlockedDecrement((long *)&*v1) == 0) {
            (*(vfunc_t *)(*(vfunc_t **)*v3))(v3,1);
        }
    }
    return;
}
}   // namespace ns_CleanupQueue_CleanupNow_NiPointer_BSSubBehaviorGraphSingletonData

// @f4 0x141715f20
namespace ns_BSTSingletonSDM_KillSDM_BSSubBehaviorGraphSingleton_2 {
// addr: 0x141715fb0
// src: public symbol names (singleton teardown)

extern void BSTArrayBase_dtor(BSTArrayBase*) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();
extern void BSTScatterTableBase_dtor_BSSubBehaviorGraphSingleton(void*) throw();

struct Table
{
    ~Table() { BSTScatterTableBase_dtor_BSSubBehaviorGraphSingleton(this); }
    uint8_t unk00[0x28];
};

struct AllocHolder : BSTArrayHeapAllocator
{
    ~AllocHolder() { BSTArrayHeapAllocator_dtor(this); }
};

struct BaseHolder : BSTArrayBase
{
    ~BaseHolder() { BSTArrayBase_dtor(this); }
};

struct Array : AllocHolder, BaseHolder
{
    ~Array()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

struct Singleton
{
    uint8_t unk00[0x10];
    Table table;
    Array array;
};

extern Singleton* BSTSingletonSDMBase_pinstanceS_328;

void BSTSingletonSDM_KillSDM_BSSubBehaviorGraphSingleton_2()
{
    Singleton* instance = BSTSingletonSDMBase_pinstanceS_328;
    if (instance)
    {
        instance->~Singleton();
        BSTSingletonSDMBase_pinstanceS_328 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSSubBehaviorGraphSingleton_2

// @f4 0x141715fb0
namespace ns_BSTSingletonSDMBase_KillSDM_BSSubBehaviorGraphSingleton_2 {
// addr: 0x141715fb0
// src: public symbol names (singleton teardown)

extern void BSTArrayBase_dtor(BSTArrayBase*) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();
extern void BSTScatterTableBase_dtor_BSSubBehaviorGraphSingleton(void*) throw();

struct Table
{
    ~Table() { BSTScatterTableBase_dtor_BSSubBehaviorGraphSingleton(this); }
    uint8_t unk00[0x28];
};

struct AllocHolder : BSTArrayHeapAllocator
{
    ~AllocHolder() { BSTArrayHeapAllocator_dtor(this); }
};

struct BaseHolder : BSTArrayBase
{
    ~BaseHolder() { BSTArrayBase_dtor(this); }
};

struct Array : AllocHolder, BaseHolder
{
    ~Array()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

struct Singleton
{
    uint8_t unk00[0x10];
    Table table;
    Array array;
};

extern Singleton* BSTSingletonSDMBase_pinstanceS_328;

void BSTSingletonSDMBase_KillSDM_BSSubBehaviorGraphSingleton_2()
{
    Singleton* instance = BSTSingletonSDMBase_pinstanceS_328;
    if (instance)
    {
        instance->~Singleton();
        BSTSingletonSDMBase_pinstanceS_328 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSSubBehaviorGraphSingleton_2

// @f4 0x1417166e0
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

class BSTObjectArenaHeapAlloc {
public:
    void Deallocate(void* apMem) const;
};

template <class T, uint32_t PAGE_SIZE = 256>
class BSTObjectArena : public BSTObjectArenaHeapAlloc {
public:
    struct Page {
        T aData[PAGE_SIZE];
        Page* pNext;
    };

    Page* pFirstPage;
    Page** ppLastPageNext;
    Page* pLastPage;
    uint64_t unk18;
    T* pEnd;
    T* pCur;
    uint32_t uiCount;

    __forceinline void PopFront() {
        pCur->~T();
        Page* pPage = pFirstPage;
        pCur++;
        if (pCur >= &pPage->aData[PAGE_SIZE]) {
            Page* pNext = pPage->pNext;
            if (pPage == pLastPage) {
                pEnd = 0;
                pCur = 0;
                ppLastPageNext = &pFirstPage;
                pLastPage = 0;
            } else {
                pCur = pNext->aData;
            }
            Deallocate(pPage);
            pFirstPage = pNext;
        }
        --uiCount;
    }
};

template <class T, uint32_t N>
class QueueWithOverflow {
public:
    uint8_t m_aStorage[(sizeof(T) * N + 0x7f) & ~0x7f];
    BSTLocklessQueue::PtrMultiProdCons<T, N * 2, 0> m_kQueue;
    BSTLocklessQueue::PtrMultiProdCons<T, N * 2, 0> m_kFree;
    BSSpinLock m_kLock;
    BSTObjectArena<T, 256> m_kOverflow;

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
bool TargetQueue::Pop(NiPointer<BSSubBehaviorGraphSingletonData>& arOut)
{
    bool bPopped = false;
    NiPointer<BSSubBehaviorGraphSingletonData>* pItem = m_kQueue.Next();
    if (pItem) {
        arOut = *pItem;
        *pItem = 0;
        m_kFree.Add(pItem);
        bPopped = true;
    } else {
        BSAutoLock<BSSpinLock> lock(m_kLock);
        if (m_kOverflow.uiCount != 0) {
            arOut = *m_kOverflow.pCur;
            m_kOverflow.PopFront();
            bPopped = true;
        }
    }
    return bPopped;
}
}   // namespace ns_QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_Pop

// @f4 0x141716910
namespace ns_CleanupQueue_PumpQueue_BSSubBehaviorGraphSingleton {
// addr: 0x140d33590
// src: public symbols, PC_PDB_2019 0x140d33590
// CleanupQueue<QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::PumpQueue

extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

struct ScopedMemoryContext_140d33590
{
    explicit ScopedMemoryContext_140d33590(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext_140d33590() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

class QueuedFile_140d33590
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
bool QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_Pop(Queue_140d33590* q, NiPointer_140d33590<QueuedFile_140d33590>& out) throw();

struct CleanupQueue_140d33590
{
    char pad[0x80];
    Queue_140d33590 ItemQueue;

    // Pops one queued entry; the entry is released when it leaves scope.
    bool PopItem()
    {
        NiPointer_140d33590<QueuedFile_140d33590> item;
        return QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_Pop(&ItemQueue, item);
    }

    bool CleanupQueue_PumpQueue_BSSubBehaviorGraphSingleton();
};

bool CleanupQueue_140d33590::CleanupQueue_PumpQueue_BSSubBehaviorGraphSingleton()
{
    ScopedMemoryContext_140d33590 scope(0x73);
    if (PopItem())
        return true;
    return false;
}
}   // namespace ns_CleanupQueue_PumpQueue_BSSubBehaviorGraphSingleton

// @f4 0x141716fa0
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

class BSFixedString {
public:
    const char* QString() const;

    const char* pData;
};

enum IO_TASK_PRIORITY {
    IO_TASK_PRIORITY_CRITICAL,
    IO_TASK_PRIORITY_VERY_HIGH,
    IO_TASK_PRIORITY_HIGH,
    IO_TASK_PRIORITY_MID,
    IO_TASK_PRIORITY_LOW,
    IO_TASK_PRIORITY_VERY_LOW
};

class IOTask {
public:
    virtual ~IOTask();

    uint32_t uiState;
    uint8_t pad0C[3];
    uint8_t ePriority;
    uint8_t pad10[0x20];
    volatile long iRefCount;
    uint8_t pad34[0xc];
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
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        T* p = pObject;
        if (p)
            RefManager::Release(p);
    }
    BSTSmartPointer& operator=(T* apRhs) {
        if (apRhs != pObject) {
            T* pOld = pObject;
            if (apRhs)
                RefManager::Acquire(apRhs);
            pObject = apRhs;
            if (pOld)
                RefManager::Release(pOld);
        }
        return *this;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

template <class T>
class NiPointer {
public:
    operator T*() const { return pObject; }

    T* pObject;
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
        if (spQueue)
            spQueue->QueueMe();
    }
    const BSTSmartPointer<T>& operator->();

    BSTSmartPointer<T> spQueue;
    QueuedFile* pParent;
    IO_TASK_PRIORITY ePriority;
};

template <class T>
inline const BSTSmartPointer<T>& BSAutoQueuedResourceCollection<T>::operator->() {
    if (!spQueue) {
        void* pMemory = MemoryManager::GetSingleton().Allocate(sizeof(T), 0, false);
        spQueue = pMemory ? new (pMemory) T(ePriority, pParent) : 0;
    }
    return spQueue;
}

struct BSTObjectArenaScrapAlloc {
    void* pAllocator;
};

template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    struct Page {
        char aData[N * sizeof(T)];
        Page* pNext;
    };

    class const_iterator {
    public:
        const_iterator(T* apCurr, Page* apPage) : pCurr(apCurr), pPage(apPage) {}
        const T* operator->() const { return pCurr; }
        bool operator!=(const const_iterator& aRhs) const { return pCurr != aRhs.pCurr; }
        const_iterator& operator++() {
            ++pCurr;
            if ((char*)pCurr >= pPage->aData + sizeof(pPage->aData)) {
                pPage = pPage->pNext;
                if (pPage)
                    pCurr = (T*)pPage->aData;
            }
            return *this;
        }

        T* pCurr;
        Page* pPage;
    };

    char* GetAddPos() const {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->aData + sizeof(pCurr->aData) && pCurr->pNext)
            pPos = pCurr->pNext->aData;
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

class SharedBehaviorGraphData {
public:
    uint8_t aData[0x118];
};

template <class T, class Allocator>
class BSTArray {
public:
    T* pData;
    uint32_t uiCapacity;
    uint32_t pad0C;
    uint32_t uiSize;
    uint32_t pad14;
};

struct SubgraphIdentifier {
    uint64_t uiIdentifier;
};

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

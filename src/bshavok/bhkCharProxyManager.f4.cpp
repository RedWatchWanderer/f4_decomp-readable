// Functions of bshavok/bhkCharProxyManager in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "BSTAlignedHeapArrayAllocator_16.h"
#include "hkPlanarPrelude.h"
#include <string.h>
#include <new>

// @f4 0x141dd2380
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_bhkCharProxyManager_BeforeWholePhysicsUpdate_GenerateGraphImpl {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMonitorStream_m_instance;    // hkMonitorStream's thread-local slot
extern const char str_TtbhkCharProxyManager_BeforeWholePhysics[];     // timer begin command string
extern const char str_Et[];     // timer end command string

// Havok's per-thread timer stream (hk2014 layout: start, end, capacity, capacity minus 16)
class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;
    };

    static hkMonitorStream* getInstancePtr() { return static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

class hkTask : public hkReferencedObject
{
public:
    virtual void process() = 0;
};

struct hkTaskGraph
{
    struct TaskIdDiscriminant;
    typedef hkHandle<hkUint16, 0xffff, TaskIdDiscriminant> TaskId;

    struct TaskInfo
    {
        hkRefPtr<hkTask> m_task;
        int m_multiplicity;
    };

    struct Dependency
    {
        TaskId m_parentId;
        TaskId m_childId;
    };

    TaskId addTaskAndDontIncrementReference(hkTask* task, int multiplicity)
    {
        TaskId taskId(m_tasks.getSize());
        TaskInfo& taskInfo = m_tasks.expandOne();
        taskInfo.m_task.setAndDontIncrementRefCount(task);
        taskInfo.m_multiplicity = multiplicity;
        return taskId;
    }

    hkArray<TaskInfo, hkContainerHeapAllocator> m_tasks;
    hkArray<Dependency, hkContainerHeapAllocator> m_dependencies;
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}

    T& operator*() const { return *pEntry; }
    T* operator->() const { return pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    ~BSTArray()
    {
        if (this->QBuffer()) {
            T* pItems = static_cast<T*>(this->QBuffer());
            uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pItems[i].~T();
            this->Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    template <class U> uint32_t GetItemIndex(const U& item) const
    {
        uint32_t uiIndex = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiIndex == 0xFFFFFFFF; ++i) {
            if (static_cast<const T*>(this->data)[i] == item)
                uiIndex = i;
        }
        return uiIndex;
    }
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// The hash table of a BSTHashMap (48 bytes); field names are guesses, the map is not used here.
template <class K, class V>
class BSTDefaultScatterTable
{
public:
    uint64_t uiUnknown00;
    uint32_t uiUnknown08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pSentinel;
    void* pAllocatorUnknown;
    void* pEntries;
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap : public Table<K, V>
{
};

class bhkCharacterController : public NiRefObject
{
public:
    // slots 2 to 63 are not used here
    virtual void Unk_02(); virtual void Unk_03(); virtual void Unk_04(); virtual void Unk_05(); virtual void Unk_06();
    virtual void Unk_07(); virtual void Unk_08(); virtual void Unk_09(); virtual void Unk_0A(); virtual void Unk_0B();
    virtual void Unk_0C(); virtual void Unk_0D(); virtual void Unk_0E(); virtual void Unk_0F(); virtual void Unk_10();
    virtual void Unk_11(); virtual void Unk_12(); virtual void Unk_13(); virtual void Unk_14(); virtual void Unk_15();
    virtual void Unk_16(); virtual void Unk_17(); virtual void Unk_18(); virtual void Unk_19(); virtual void Unk_1A();
    virtual void Unk_1B(); virtual void Unk_1C(); virtual void Unk_1D(); virtual void Unk_1E(); virtual void Unk_1F();
    virtual void Unk_20(); virtual void Unk_21(); virtual void Unk_22(); virtual void Unk_23(); virtual void Unk_24();
    virtual void Unk_25(); virtual void Unk_26(); virtual void Unk_27(); virtual void Unk_28(); virtual void Unk_29();
    virtual void Unk_2A(); virtual void Unk_2B(); virtual void Unk_2C(); virtual void Unk_2D(); virtual void Unk_2E();
    virtual void Unk_2F(); virtual void Unk_30(); virtual void Unk_31(); virtual void Unk_32(); virtual void Unk_33();
    virtual void Unk_34(); virtual void Unk_35(); virtual void Unk_36(); virtual void Unk_37(); virtual void Unk_38();
    virtual void Unk_39(); virtual void Unk_3A(); virtual void Unk_3B(); virtual void Unk_3C(); virtual void Unk_3D();
    virtual void Unk_3E(); virtual void Unk_3F();
    virtual void* GetTriggerSeen();   // slot 64 (+0x200); name is a guess from the task it gates
};

class hknpCharacterProxyListener
{
public:
    virtual ~hknpCharacterProxyListener();
    void* pUnknown08;   // meaning unknown
};

class bhkCharProxyController : public hknpCharacterProxyListener, public bhkCharacterController
{
public:
    static void GetProxies(BSScrapArray<NiPointer<bhkCharProxyController> >& arProxiesA);
};

class bhkWorld;

bool BSTArray_SetSize_bhkCharProxyManager(void* apArray, uint32_t auiSize);   // BSTArray<ThreadLocalCharRBDeferredCmds, ...>::SetSize

class bhkIWorldStepListener
{
public:
    virtual void BeforeWholePhysicsUpdate_GenerateGraphImpl(int aiNumThreads, hkTaskGraph* apTaskGraphOut) = 0;

    bhkWorld* pWorld;   // name is a guess
};

class bhkCharProxyManager : public bhkIWorldStepListener
{
public:
    struct ThreadLocalCharRBDeferredCmds;
    typedef BSTArray<ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> DeferredCmdsArray;

    virtual void BeforeWholePhysicsUpdate_GenerateGraphImpl(int aiNumThreads, hkTaskGraph* apTaskGraphOut);

    BSTArray<bhkCharProxyController*, BSTArrayHeapAllocator> ProxyControllersA;
    BSTHashMap<bhkCharProxyController*, unsigned int, BSTDefaultScatterTable> mProxyControllerIndex;
    DeferredCmdsArray DeferredCommandsA;
};

namespace {

class CharProxyBeforeWholePhysicsUpdateTask : public hkTask
{
public:
    CharProxyBeforeWholePhysicsUpdateTask(bhkCharProxyController* apController,
                                          bhkCharProxyManager::DeferredCmdsArray* apDeferredCommandsA, bhkWorld* apWorld)
        : pController(apController), pDeferredCommandsA(apDeferredCommandsA), pWorld(apWorld)
    {
    }

    virtual void process();

    bhkCharProxyController* pController;
    bhkCharProxyManager::DeferredCmdsArray* pDeferredCommandsA;
    bhkWorld* pWorld;
    uint64_t uiUnknown28;   // not set by the constructor; meaning unknown
};

class CharProxyBeforeWholePhysicsUpdateTriggerSeenTask : public hkTask
{
public:
    CharProxyBeforeWholePhysicsUpdateTriggerSeenTask(bhkCharProxyController* apController,
                                                     bhkCharProxyManager::DeferredCmdsArray* apDeferredCommandsA)
        : pController(apController), pDeferredCommandsA(apDeferredCommandsA)
    {
    }

    virtual void process();

    bhkCharProxyController* pController;
    bhkCharProxyManager::DeferredCmdsArray* pDeferredCommandsA;
};

}

// src: PC_PDB_2019 0x141dd2380
void bhkCharProxyManager::BeforeWholePhysicsUpdate_GenerateGraphImpl(int aiNumThreads, hkTaskGraph* apTaskGraphOut)
{
    hkMonitorStream* pStream = hkMonitorStream::getInstancePtr();
    if (pStream->m_end < pStream->m_capacityMinus16) {
        hkMonitorStream::TimerCommand* pCommand = reinterpret_cast<hkMonitorStream::TimerCommand*>(pStream->m_end);
        pCommand->m_commandAndMonitor = str_TtbhkCharProxyManager_BeforeWholePhysics;
        pCommand->m_time0 = static_cast<hkUint32>(__rdtsc());
        pStream->m_end = reinterpret_cast<char*>(pCommand + 1);
    }

    BSTArray_SetSize_bhkCharProxyManager(&DeferredCommandsA, aiNumThreads + 1);

    for (uint32_t i = 0; i < ProxyControllersA.size; ++i) {
        bhkCharProxyController* pController = ProxyControllersA[i];
        apTaskGraphOut->addTaskAndDontIncrementReference(
            new CharProxyBeforeWholePhysicsUpdateTask(pController, &DeferredCommandsA, pWorld), 1);
    }

    {
        BSScrapArray<NiPointer<bhkCharProxyController> > allCharProxyA;
        bhkCharProxyController::GetProxies(allCharProxyA);
        for (BSScrapArray<NiPointer<bhkCharProxyController> >::iterator&& it = allCharProxyA.begin(), && itEnd = allCharProxyA.end();
             it != itEnd; ++it) {
            uint32_t uiIndex = ProxyControllersA.GetItemIndex(*it);
            if (uiIndex == 0xFFFFFFFF && (*it)->GetTriggerSeen()) {
                apTaskGraphOut->addTaskAndDontIncrementReference(
                    new CharProxyBeforeWholePhysicsUpdateTriggerSeenTask(*it, &DeferredCommandsA), 1);
            }
        }
    }

    if (pStream->m_end < pStream->m_capacityMinus16) {
        hkMonitorStream::TimerCommand* pCommand = reinterpret_cast<hkMonitorStream::TimerCommand*>(pStream->m_end);
        pCommand->m_commandAndMonitor = str_Et;
        pCommand->m_time0 = static_cast<hkUint32>(__rdtsc());
        pStream->m_end = reinterpret_cast<char*>(pCommand + 1);
    }
}
}   // namespace ns_bhkCharProxyManager_BeforeWholePhysicsUpdate_GenerateGraphImpl
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141dd2d40
namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_bhkCharProxyController {
struct ScatterEntry {
    uint64_t key;
    uint32_t value;
    ScatterEntry* next;
    ScatterEntry(const uint64_t& newKey, const uint32_t& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_bhkCharProxyController(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    int SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x141dd2d40
int ScatterTable::SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value) {
    int result = 0;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, *value, sentinel);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_bhkCharProxyController(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, *value, sentinel);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_bhkCharProxyController

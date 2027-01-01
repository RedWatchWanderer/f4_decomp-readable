// Functions of bsshader/visibility/BSPrecomputedVisibility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "types/ScrapHeap.h"

// @f4 0x1427ad260  bsshader/visibility/BSPrecomputedVisibility.cpp:2105
namespace ns_BSPrecomputedVisibility_TomeCollection_ctor {
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);
extern "C" __declspec(thread) unsigned etMemContextS;
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned MemoryManager_Instance_uiinitFence;

class MemoryManager {
protected:
    static void UpdateInitState(char* buffer, unsigned* fence);

public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t size, unsigned alignment, bool aligned);
};

class MemoryContext {
    unsigned previous;

public:
    explicit MemoryContext(unsigned context) : previous(etMemContextS)
    {
        etMemContextS = context;
    }
    ~MemoryContext() { etMemContextS = previous; }
};

namespace Umbra {
class Allocator;
class __declspec(align(16)) TomeCollection {
    unsigned char m_mem[0x80];

public:
    explicit TomeCollection(Allocator* allocator);
    void init(Allocator* allocator);
};
}

namespace BSPrecomputedVisibility {
class TomeArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

public:
    TomeArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

class TomeCollection {
    unsigned uiRefCount;
    Umbra::TomeCollection* pUmbraTomeCollection;
    TomeArray CellVisibilityDataA;
    unsigned eBuildResult;

public:
    TomeCollection();
};

// src: PC_PDB_2019 0x1427ad260
TomeCollection::TomeCollection() : uiRefCount(0)
{
    eBuildResult = 10;
    MemoryContext memoryContext(0x27);
    void* storage = MemoryManager::GetSingleton().Allocate(sizeof(Umbra::TomeCollection),
                                                          __alignof(Umbra::TomeCollection), true);
    pUmbraTomeCollection = storage ? new (storage) Umbra::TomeCollection(nullptr) : nullptr;
    pUmbraTomeCollection->init(nullptr);
}
}
}   // namespace ns_BSPrecomputedVisibility_TomeCollection_ctor

// @f4 0x1427ad500  bsshader/visibility/BSPrecomputedVisibility.cpp:2151
namespace ns_BSPrecomputedVisibility_TomeCollection_Build {
// src: PC_PDB_2019 0x1427ad500

extern __declspec(thread) uint32_t etMemContextS;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSTArrayBase_ctor(BSTArrayBase* apBase);
void BSTArrayBase_dtor(BSTArrayBase* apBase);

extern const void* const BSTArrayBase_IAllocatorFunctor_vftable[];   // BSTArrayBase::IAllocatorFunctor vtable
extern const void* const BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];   // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable

static inline void HeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

class AutoMemContext {
public:
    AutoMemContext(uint32_t aeContext)
    {
        ePrevious = etMemContextS;
        etMemContextS = aeContext;
    }
    ~AutoMemContext() { etMemContextS = ePrevious; }
    uint32_t ePrevious;
};

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(nullptr), pBuffer(nullptr), uiAllocSize(0) {}
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

struct ScrapAllocatorFunctorBase {
    ScrapAllocatorFunctorBase(BSScrapArrayAllocator* apAllocator) : pVTable(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable), allocator(apAllocator) {}

    operator BSTArrayBase::IAllocatorFunctor&() { return *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(this); }

    const void* pVTable;
    BSScrapArrayAllocator* allocator;
};

struct ScrapAllocatorFunctor : ScrapAllocatorFunctorBase {
    ScrapAllocatorFunctor(BSScrapArrayAllocator* apAllocator) : ScrapAllocatorFunctorBase(apAllocator) {}
    ~ScrapAllocatorFunctor() { pVTable = BSTArrayBase_IAllocatorFunctor_vftable; }
};

struct BSTArrayBasePart : BSTArrayBase {
    BSTArrayBasePart() { BSTArrayBase_ctor(this); }
    ~BSTArrayBasePart() { BSTArrayBase_dtor(this); }
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBasePart {
public:
    ~BSScrapArray()
    {
        if (this->pBuffer) {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
    }

    uint32_t Find(const T& aItem) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        uint32_t i = 0;
        if (i < size) {
            const T* pData = static_cast<const T*>(this->pBuffer);
            for (; i < size && uiIndex == (uint32_t)-1; ++i, ++pData) {
                if (*pData == aItem)
                    uiIndex = i;
            }
        }
        return uiIndex;
    }

    void push_back(T aItem)
    {
        uint32_t index = AddUninitialized(ScrapAllocatorFunctor(this), this->uiAllocSize, sizeof(T));
        if (index != (uint32_t)-1)
            new (&static_cast<T*>(this->pBuffer)[index]) T(aItem);
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apItem) { pItem[0] = apItem; }
        T& operator*() const { return *pItem[0]; }
        iterator& operator++()
        {
            ++pItem[0];
            return *this;
        }
        bool operator!=(const iterator& aRhs) const { return pItem[0] != aRhs.pItem[0]; }

        T* pItem[1];
    };

    iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
    iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }
};

namespace Umbra {
class Tome;
class TomeCollection {
public:
    int build(const Tome** appTomes, int aiCount, void* apAllocator, const TomeCollection* apPrevious);
};
}

class BSIntrusiveRefCounted {
public:
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->uiRefCount) == 0) {
            apObject->~T();
            HeapFree(apObject);
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager<T>::Release(pPtr);
    }
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }

    T* pPtr;
};

namespace BSPrecomputedVisibility {

class CellVisibilityData {
public:
    char pad00[8];
    const Umbra::Tome* pTome;
};

struct CellVisibilityDataRecord {
    CellVisibilityData* pData;
    uint64_t uiExtra;
};

class TomeCollection : public BSIntrusiveRefCounted {
public:
    ~TomeCollection();
    bool Build(BSTSmartPointer<TomeCollection, BSTSmartPointerIntrusiveRefCount> aspPreviousTomeCollection);

    Umbra::TomeCollection* pUmbraTomeCollection;
    BSTArray<CellVisibilityDataRecord, BSTArrayHeapAllocator> CellVisibilityDataA;
    uint32_t eBuildResult;
};

bool TomeCollection::Build(BSTSmartPointer<TomeCollection, BSTSmartPointerIntrusiveRefCount> aspPreviousTomeCollection)
{
    AutoMemContext context(0x27);
    BSScrapArray<const Umbra::Tome*> tomesA;
    for (CellVisibilityDataRecord& record : CellVisibilityDataA) {
        const Umbra::Tome* pTome = record.pData->pTome;
        if (tomesA.Find(pTome) == (uint32_t)-1)
            tomesA.push_back(pTome);
    }
    eBuildResult = pUmbraTomeCollection->build((const Umbra::Tome**)tomesA.pBuffer, tomesA.size, 0,
                                                       aspPreviousTomeCollection.get() ? aspPreviousTomeCollection->pUmbraTomeCollection : 0);
    return eBuildResult == 0;
}

}
}   // namespace ns_BSPrecomputedVisibility_TomeCollection_Build

// @f4 0x1427ad730  bsshader/visibility/BSPrecomputedVisibility.cpp:1168
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_ctor {
typedef void* HANDLE;
struct CRITICAL_SECTION { void* debugInfo; long lockCount; long recursionCount; void* owningThread; void* lockSemaphore; uint64_t spinCount; };
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) HANDLE __stdcall CreateEventA(void* attributes, int manualReset, int initialState, const char* name);

// Sets up the visibility system: registers itself, makes its lock and the two
// wake-up events, starts the visibility query and shadow query threads, and
// creates its work buffers and the two arrays of numbered job slots.

extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);

inline void* HeapAllocate(uint64_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return ((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
}

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();

    const char* data;
};

class BSPrecomputedVisibility_BackgroundQuery
{
public:
    BSPrecomputedVisibility_BackgroundQuery();
    ~BSPrecomputedVisibility_BackgroundQuery();
    static void* operator new[](size_t size) { return HeapAllocate(size); }

    uint64_t data[0x19210 / 8];
    uint32_t LastError;
    uint32_t JobIndex;                 // +0x19214
    uint8_t  pad[8];
};

class ShadowPart_Umbra_QueryExt_ctor
{
public:
    ShadowPart_Umbra_QueryExt_ctor();
    uint8_t data[0x19000];
};

class ShadowList_Umbra_IndexList_ctor
{
public:
    ShadowList_Umbra_IndexList_ctor();
    uint8_t data[0x20];
};

class BSPrecomputedVisibility_BackgroundShadowQuery
{
public:
    BSPrecomputedVisibility_BackgroundShadowQuery() : pShadowCuller(0), pStaticCasterBuffer(0), ObjectCount(0), JobIndex(-1) {}
    ~BSPrecomputedVisibility_BackgroundShadowQuery();
    static void* operator new[](size_t size) { return HeapAllocate(size); }

    ShadowPart_Umbra_QueryExt_ctor QueryObject;
    uint64_t                 pShadowCuller;
    ShadowList_Umbra_IndexList_ctor StaticCasters;
    uint64_t                 pStaticCasterBuffer;
    uint32_t                 ObjectCount;
    int32_t                  JobIndex;     // +0x19034
};

void  BSTArrayHeapAllocator_ctor(void* alloc);
void  BSTArrayBase_ctor(void* base);
class BSThread_BSJobs_JobList_ctor
{
public:
    BSThread_BSJobs_JobList_ctor(const BSFixedString& name, bool flag, uint32_t a, uint32_t b, uint32_t c, bool d, HANDLE* wake, bool e);
    static void* operator new(size_t size) { return HeapAllocate(size); }

    void* pJob;
};
void* Umbra_ShadowCullerExt_ctor_2(void* memory);
void* Umbra_OcclusionBuffer_ctor_2(void* memory);
extern void* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
extern char BSTScatterTableKernel_deadbeef_NiAVObject_BSTSetKeyValuePolicy[];

// Registers the one instance as soon as it is built.
class VisibilitySingleton
{
public:
    VisibilitySingleton() { BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData = this; }
};

class CriticalSectionLock
{
public:
    CriticalSectionLock() { InitializeCriticalSection(&section); }

    CRITICAL_SECTION section;
};

struct UpdateLocks {
    BSSpinLock tome;
    uint32_t dynamicLock;
    UpdateLocks() { tome.owningThread = 0; tome.lockCount = 0; tome; dynamicLock = 0; }  // the lock is read back once after it is cleared
};

// A wake-up event and the thread that waits on it.
class ThreadSlot
{
public:
    ThreadSlot() : wake(CreateEventA(0, 0, 0, 0)) {}

    HANDLE                  wake;
    BSThread_BSJobs_JobList_ctor* thread;
};

class HeapArray
{
public:
    HeapArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;
};

namespace BSPrecomputedVisibility {

class MultiCellVisibilityData : public VisibilitySingleton
{
public:
    MultiCellVisibilityData();

    uint64_t            unk00;
    CriticalSectionLock kUpdateAllLock;           // 08
    UpdateLocks         updateLocks;       // 30
    ThreadSlot          query;          // 40
    ThreadSlot          shadow;         // 50
    uint64_t            DuplicateMask_pBuffer;
    uint32_t            DuplicateMask_CurrentBufferSize;
    HeapArray           array70;        // 70
    uint64_t            unk88;
    uint32_t            unk90;
    uint32_t            DynamicObjectsA_uiSize;
    uint32_t            DynamicObjectsA_uiFree;
    uint32_t            DynamicObjectsA_uiLastFree;
    void*               DynamicObjectsA_pTerminator;
    uint64_t            unka8;
    uint64_t            DynamicObjectsA_pTable;
    HeapArray           arrayb8;        // b8
    uint64_t            spTomeCollectionBuildTask;
    uint64_t            pSingleCellUmbraTome;
    uint64_t            spUmbraTomeCollection;
    uint64_t            spPendingUmbraTomeCollection;
    void*               pShadowCuller;        // f0
    void*               pRainCuller;        // f8
    uint32_t            CurrentQueryMode;
    bool                bIsPaused;
    bool                bNeedsBuild;
    BSPrecomputedVisibility_BackgroundQuery* pBackgroundQueriesA;  // 108
    BSPrecomputedVisibility_BackgroundShadowQuery*          pBackgroundShadowQueriesA;     // 110
    void*               pUmbraOcclusionBuffer;        // 118
};

}  // namespace BSPrecomputedVisibility

// src: PC_PDB_2019 0x1427ad730
BSPrecomputedVisibility::MultiCellVisibilityData::MultiCellVisibilityData()
    : DuplicateMask_pBuffer(0), DuplicateMask_CurrentBufferSize(0), DynamicObjectsA_uiSize(0), DynamicObjectsA_uiFree(0), DynamicObjectsA_uiLastFree(0), DynamicObjectsA_pTerminator(BSTScatterTableKernel_deadbeef_NiAVObject_BSTSetKeyValuePolicy), DynamicObjectsA_pTable(0),
      spTomeCollectionBuildTask(0), pSingleCellUmbraTome(0), spUmbraTomeCollection(0), spPendingUmbraTomeCollection(0), CurrentQueryMode(0), bIsPaused(false), bNeedsBuild(false)
{
    query.thread = new BSThread_BSJobs_JobList_ctor(BSFixedString("VisibilityQuery"), true, 4, 1, 0, false, &query.wake, false);
    {
        shadow.thread = new BSThread_BSJobs_JobList_ctor(BSFixedString("VisibilityShadowQuery"), false, 5, 5, 0, false, &shadow.wake, false);
    }

    void* memory = HeapAllocate(0xd000);
    pShadowCuller = memory ? Umbra_ShadowCullerExt_ctor_2(memory) : 0;
    memory = HeapAllocate(0xd000);
    pRainCuller = memory ? Umbra_ShadowCullerExt_ctor_2(memory) : 0;

    pBackgroundQueriesA = new BSPrecomputedVisibility_BackgroundQuery[4];
    pBackgroundQueriesA[0].JobIndex = 0;
    pBackgroundQueriesA[1].JobIndex = 1;
    pBackgroundQueriesA[2].JobIndex = 2;
    pBackgroundQueriesA[3].JobIndex = 3;

    memory = HeapAllocate(0x10800);
    pUmbraOcclusionBuffer = memory ? Umbra_OcclusionBuffer_ctor_2(memory) : 0;

    pBackgroundShadowQueriesA = new BSPrecomputedVisibility_BackgroundShadowQuery[5];
    pBackgroundShadowQueriesA[0].JobIndex = 0;
    pBackgroundShadowQueriesA[1].JobIndex = 1;
    pBackgroundShadowQueriesA[2].JobIndex = 2;
    pBackgroundShadowQueriesA[3].JobIndex = 3;
    pBackgroundShadowQueriesA[4].JobIndex = 4;
}
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_ctor

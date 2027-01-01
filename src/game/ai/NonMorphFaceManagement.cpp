// Functions of game/ai/NonMorphFaceManagement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <string.h>
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include "shared/ManagedObject.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "types/LipSynchAnim.h"
#include "enums/BSContainer.h"
#include "layout/NonMorphFaceManagement_InstanceData.h"

// @f4 0x1409c4330  game/ai/NonMorphFaceManagement.cpp:185
namespace ns_NonMorphFaceManagement_InstanceData_dtor {
extern bool bInitialized;  // whether the call is enabled

void ReleaseInternalHandle_NMFM_InternalInstanceData(void* object);  // the call

// src: reasoned name. Calls 0x1409c4a10 on the held object while bInitialized is set.
void NonMorphFaceManagement_InstanceData_dtor(const layout::NonMorphFaceManagement_InstanceData* holder)
{
    if (bInitialized) {
        ReleaseInternalHandle_NMFM_InternalInstanceData(holder->pInstanceData);
    }
}
}   // namespace ns_NonMorphFaceManagement_InstanceData_dtor

// @f4 0x1409c4350  game/ai/NonMorphFaceManagement.cpp:193
void* NonMorphFaceManagement_InstanceData_ctor(layout::NonMorphFaceManagement_InstanceData* rcx, layout::NonMorphFaceManagement_InstanceData* arData)
{
    void* temp = arData->pInstanceData;
    rcx->pInstanceData = temp;
    arData->pInstanceData = nullptr;
    return rcx;
}

// @f4 0x1409c4370  game/ai/NonMorphFaceManagement.cpp:199
namespace ns_NonMorphFaceManagement_InstanceData_operator_assign {
extern "C" void ReleaseInternalHandle_NMFM_InternalInstanceData(void* self);
extern "C" uint8_t bInitialized;

struct NonMorphFaceManagement_InstanceData {
    void* pInstanceData;
};

extern "C" NonMorphFaceManagement_InstanceData* NonMorphFaceManagement_InstanceData_operator_assign(NonMorphFaceManagement_InstanceData* self, NonMorphFaceManagement_InstanceData* arData)
{
    if (bInitialized != 0) {
        ReleaseInternalHandle_NMFM_InternalInstanceData(self->pInstanceData);
        self->pInstanceData = arData->pInstanceData;
        arData->pInstanceData = nullptr;
    } else {
        arData->pInstanceData = nullptr;
    }
    return self;
}
}   // namespace ns_NonMorphFaceManagement_InstanceData_operator_assign

// @f4 0x1409c43d0  game/ai/NonMorphFaceManagement.cpp:158
namespace ns_NonMorphFaceManagement_InitSDM {
extern BSSpinLock ProtectInternalDataLock; // guards the one-time setup
extern bool       bInitialized; // set once the setup ran

void BSSpinLock_Lock(BSSpinLock* lock, const char* name); // lock
void InitializeInternalHandleData();                                   // the setup

// Runs the setup once, under its lock.
void NonMorphFaceManagement_InitSDM()
{
    BSSpinLock_Lock(&ProtectInternalDataLock, NULL);
    if (!bInitialized)
    {
        InitializeInternalHandleData();
        bInitialized = true;
    }
    uint32_t count = ProtectInternalDataLock.lockCount;
    uint32_t remaining = count - 1;
    if (remaining == 0)
    {
        ProtectInternalDataLock.owningThread = remaining;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&ProtectInternalDataLock.lockCount, remaining, count);
    }
    else
    {
        _InterlockedDecrement((long*)&ProtectInternalDataLock.lockCount);
    }
}
}   // namespace ns_NonMorphFaceManagement_InitSDM

// @f4 0x1409c4430  game/ai/NonMorphFaceManagement.cpp:167
extern BSSpinLock ProtectInternalDataLock;
extern unsigned char bInitialized;
extern unsigned char InternalStore;
extern unsigned long long pUpdateList;
extern unsigned long long pFreeList;

extern void ReleaseInternalHandleData();
extern void NMFM_InternalInstanceData_dtor(void*);

void NonMorphFaceManagement_KillSDM()
{
    ProtectInternalDataLock.Lock(0);
    if (bInitialized)
    {
        ReleaseInternalHandleData();
        unsigned char* p = &InternalStore;
        for (int i = 0; i < 32; ++i)
        {
            NMFM_InternalInstanceData_dtor(p);
            p += 0x80;
        }
        pUpdateList = 0;
        pFreeList = 0;
        bInitialized = 0;
    }
    ProtectInternalDataLock.Unlock();
}

// @f4 0x1409c44d0  game/ai/NonMorphFaceManagement.cpp:216
namespace ns_NonMorphFaceManagement_RequestInstanceHandle {
// src: PDB 1.10.155
extern bool bInitialized;   // `anonymous namespace'::bInitialized

void ReleaseInternalHandle_NMFM_InternalInstanceData(void* apInstanceData);   // `anonymous namespace'::ReleaseInternalHandle  // src: PDB 1.10.155
void BSFixedString_operator_assign(BSFixedString* apDest, const BSFixedString* apSource);   // BSFixedString::operator=  // src: PDB 1.10.155

// src: PDB 1.10.155
class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();

    volatile long uiRefCount;   // 0x08
};

// src: PDB 1.10.155
template <class T>
class BSTSmartPointerIntrusiveRefCount
{
public:
    static void AddRef(T* apPtr)
    {
        _InterlockedIncrement(&apPtr->uiRefCount);
    }

    static void Release(T* apPtr)
    {
        if (_InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
    {
        T* pNew = arRHS.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                RefCountPolicy<T>::AddRef(pNew);
            pPtr = pNew;
            if (pOld)
                RefCountPolicy<T>::Release(pOld);
        }
        return *this;
    }

    void Release()
    {
        T* pGraph = pPtr;
        if (pGraph)
            RefCountPolicy<T>::Release(pGraph);
    }

    T* pPtr;   // 0x00
};

// src: PDB 1.10.155
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& arEventName);   // 0x08
    virtual void EventSuccessfullyProcessed();                                // 0x10
    virtual void ModifyInitialAnimationStateImpl(bool abFirstPerson);         // 0x18
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arManager) const;   // 0x20
};

// src: PDB 1.10.155
struct NMFM_InternalInstanceData
{
    NMFM_InternalInstanceData* pNext;                                        // 0x00
    BSTSmartPointer<BSAnimationGraphManager> spGraphManager;                 // 0x08
    float* pChannelData;                                                     // 0x10
    BSFixedString* pChannelNames;                                            // 0x18
};

NMFM_InternalInstanceData* RetrieveInternalHandle_uint(unsigned int auiNumChannels);   // `anonymous namespace'::RetrieveInternalHandle  // src: PDB 1.10.155

// src: PDB 1.10.155
class NonMorphFaceManagement
{
public:
    struct InstanceData
    {
        void* pInstanceData;   // 0x00
    };

    static void RequestInstanceHandle(InstanceData& arResult, unsigned int auiNumChannels, const BSFixedString* apChannelNames, IAnimationGraphManagerHolder& arGraphHolder);
};

// src: PC_PDB_2019 0x1409c44d0
void NonMorphFaceManagement::RequestInstanceHandle(InstanceData& arResult, unsigned int auiNumChannels, const BSFixedString* apChannelNames, IAnimationGraphManagerHolder& arGraphHolder)
{
    if (!bInitialized)
        return;

    ReleaseInternalHandle_NMFM_InternalInstanceData(arResult.pInstanceData);

    BSTSmartPointer<BSAnimationGraphManager> spanimGraph;
    if (arGraphHolder.GetAnimationGraphManagerImpl(spanimGraph) && spanimGraph.pPtr)
    {
        NMFM_InternalInstanceData* pHandle = RetrieveInternalHandle_uint(auiNumChannels);
        pHandle->spGraphManager = spanimGraph;
        for (unsigned int i = 0; i < auiNumChannels; i++)
            BSFixedString_operator_assign(&pHandle->pChannelNames[i], &apChannelNames[i]);
        arResult.pInstanceData = pHandle;
    }
    spanimGraph.Release();
}
}   // namespace ns_NonMorphFaceManagement_RequestInstanceHandle

// @f4 0x1409c45e0  game/ai/NonMorphFaceManagement.cpp:235
namespace ns_NonMorphFaceManagement_SpeakSound {
namespace BSResource
{
    template <class Traits> class EntryDB;
    template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };
    template <class T, class Args> class Entry;
    template <class EntryType, class DB> class RHandleType
    {
    public:
        RHandleType& operator=(const RHandleType& other);

    private:
        EntryType* pEntry;
    };
}

namespace LipSynchAnimDB { struct DBTraits; }
class LipSynchAnim;
typedef BSResource::EntryDB<LipSynchAnimDB::DBTraits> LipDB;
typedef BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, LipDB>::CArgs LipArgs;
typedef BSResource::RHandleType<BSResource::Entry<LipSynchAnim*, LipArgs>, LipDB> LipHandle;


class BSAnimationGraphManager;
class BSFixedString;

extern "C" bool bInitialized;

namespace NonMorphFaceManagement
{
    struct FaceInstance
    {
        FaceInstance* next;
        BSAnimationGraphManager* graphManager;
        float* channelValues;
        BSFixedString* channelNames;
        LipHandle animation;
        BSSoundHandle sound;
        uint32_t channelCount;
        float elapsedTime;
    };

    struct InstanceData
    {
        FaceInstance* pInstanceData;
    };

    // src: PC_PDB_2019 0x1409c45e0
    void SpeakSound(InstanceData& arIntoInstance, const LipHandle& ahAnim, BSSoundHandle ahSound)
    {
        if (bInitialized) {
            FaceInstance* pdata = arIntoInstance.pInstanceData;
            if (pdata) {
                pdata->animation = ahAnim;
                pdata->sound = ahSound;
                pdata->elapsedTime = 0.0f;
            }
        }
    }
}
}   // namespace ns_NonMorphFaceManagement_SpeakSound

// @f4 0x1409c4810  game/ai/NonMorphFaceManagement.cpp:52
namespace ns_NMFM_InternalInstanceData_ctor {
// Stand-in for BSFixedString; its default constructor is BSFixedString_ctor.
class BSFixedString_ctor_
{
public:
    BSFixedString_ctor_() throw();

    const char* data;
};

// A header followed in the same block by count indices and count names.
class NameTable_NMFM_InternalInstanceData_ctor
{
public:
    explicit NameTable_NMFM_InternalInstanceData_ctor(uint32_t count);

    void* pNext;                                // 0x00
    void* spGraphManager;                               // 0x08
    uint32_t* pChannelData;                          // 0x10
    BSFixedString_ctor_* pChannelNames;         // 0x18
    void* hAnim;                            // 0x20
    struct Selection
    {
        Selection() : index(0xFFFFFFFF), flags(0) {}

        uint32_t index;
        uint16_t flags;
    } hSound;                                // 0x28
    uint32_t uiNumChannels;                             // 0x30
    // 0x38: indices[count], then names[count]
};

NameTable_NMFM_InternalInstanceData_ctor::NameTable_NMFM_InternalInstanceData_ctor(uint32_t count)
    : pNext(0), spGraphManager(0), hAnim(0), uiNumChannels(count)
{
    pChannelData = (uint32_t*)((char*)this + 0x38);
    memset(pChannelData, 0, count * sizeof(uint32_t));
    pChannelNames = (BSFixedString_ctor_*)(pChannelData + this->uiNumChannels);
    for (uint32_t i = 0; i < this->uiNumChannels; ++i)
        new (&pChannelNames[i]) BSFixedString_ctor_;
}
}   // namespace ns_NMFM_InternalInstanceData_ctor

// @f4 0x1409c4a10  game/ai/NonMorphFaceManagement.cpp:86
namespace ns_ReleaseInternalHandle_NMFM_InternalInstanceData {
namespace LipSynchAnimDB { struct DBTraits; }

namespace BSResource
{
    struct EntryBase {};

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template<class Traits> class EntryDB;
    template<class Traits, class DB> struct EntryDBTraits { struct CArgs; };

    template<class Resource, class Args> class Entry : public EntryBase
    {
    };

    template<class T> class EntryQueue
    {
    public:
        void Push(T* apEntry);

        T* pHead;
        T* pTail;
        uint64_t uiCount;
    };

    template<class T, unsigned int N> class EntryBucketQueue
    {
    public:
        void Push(T* apEntry) { const unsigned int uiNext = uiStep + 1; Buckets[uiNext % N].Push(apEntry); }

        EntryQueue<T> Buckets[N];
        volatile unsigned int uiStep;
    };

    typedef EntryDB<LipSynchAnimDB::DBTraits> LipDB;
    typedef Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, LipDB>::CArgs> LipEntry;

    template<> class EntryDB<LipSynchAnimDB::DBTraits>
    {
    public:
        char pad0000[0x2700];
        EntryBucketQueue<LipEntry, 2> ReleaseQueue;
    };

    template<class T, class DB> class RHandleType
    {
    public:
        __forceinline void Release()
        {
            T* entry = pEntry;
            if (entry)
            {
                pEntry = 0;
                DB* db = BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;
                if (EntryDBBaseUtil::ReleaseEntryAction(entry))
                    db->ReleaseQueue.Push(entry);
            }
        }

        T* pEntry;
        static DB* BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;
    };
}

class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();

    volatile long uiRefCount;
};

template<class T> class BSTSmartPointer
{
public:
    void Reset()
    {
        T* object = pPtr;
        if (object)
        {
            pPtr = 0;
            if (_InterlockedDecrement(&object->uiRefCount) == 0)
                delete object;
        }
    }

    operator T*() const { return pPtr; }

    T* pPtr;
};

namespace
{
    struct NMFM_InternalInstanceData
    {
        ~NMFM_InternalInstanceData();

        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

        NMFM_InternalInstanceData* pNext;
        BSTSmartPointer<BSAnimationGraphManager> spGraphManager;
        uint32_t* pChannelValues;
        void* pChannelNames;
        BSResource::RHandleType<BSResource::LipEntry, BSResource::LipDB> hAnim;
    };
}

extern BSSpinLock ProtectInternalDataLock;
extern NMFM_InternalInstanceData* pUpdateList;
extern NMFM_InternalInstanceData* pFreeList;
extern char InternalStore[0x1000];

namespace
{
    // src: PC_PDB_2019 0x1409c4a10
    void ReleaseInternalHandle(NMFM_InternalInstanceData* apData)
    {
        ProtectInternalDataLock.Lock();

        NMFM_InternalInstanceData* pupdate = pUpdateList;
        NMFM_InternalInstanceData* previous = 0;
        while (pupdate)
        {
            if (pupdate == apData)
            {
                if (pupdate == pUpdateList)
                    pUpdateList = pUpdateList->pNext;
                else
                    previous->pNext = pupdate->pNext;
                break;
            }
            previous = pupdate;
            pupdate = pupdate->pNext;
        }

        char* address = reinterpret_cast<char*>(apData);
        if (address >= InternalStore && address < InternalStore + sizeof(InternalStore))
        {
            apData->hAnim.Release();
            apData->pNext = pFreeList;
            apData->spGraphManager.Reset();
            pFreeList = apData;
        }
        else
        {
            delete apData;
        }

        ProtectInternalDataLock.Unlock();
    }
}
}   // namespace ns_ReleaseInternalHandle_NMFM_InternalInstanceData

// @f4 0x1409c4eb0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_NonMorphFaceManagement_lambda_74b4fbc4_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool NonMorphFaceManagement_lambda_74b4fbc4_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_NonMorphFaceManagement_lambda_74b4fbc4_operator_call

// @f4 0x1409c4f60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NonMorphFaceManagement_lambda_9d90c14a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NonMorphFaceManagement_lambda_9d90c14a_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_NonMorphFaceManagement_lambda_9d90c14a_operator_call

// @f4 0x1409c4fb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NonMorphFaceManagement_lambda_9d90c14a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NonMorphFaceManagement_lambda_9d90c14a_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_NonMorphFaceManagement_lambda_9d90c14a_helper_func_cdecl

// @f4 0x1409c5210  game/ai/NonMorphFaceManagement.cpp:33
namespace ns_NMFM_InternalInstanceData_dtor {
extern "C" void BSFixedString_dtor(void* str);

struct LipSynchAnimEntryBase
{
    char pad[0x10];
};

struct EntryQueue
{
    void* pHead;
    void* pTail;
    uint64_t uiLock;
};

// A double-buffered entry queue: index selects the queue currently being drained, so pushes go to the other one.
struct QueuePair
{
    EntryQueue& GetNext() { uint32_t i = index + 1; return aQueues[i % 2]; }
    EntryQueue aQueues[2];
    volatile uint32_t index;
};
struct LipSynchAnimEntryQueue
{
    char pad[0x2700];
    QueuePair kQueues;
};

extern "C" LipSynchAnimEntryQueue* BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(LipSynchAnimEntryBase* entry);
extern "C" void BSResource_EntryQueue_Push_LipSynchAnim(EntryQueue* queue, LipSynchAnimEntryBase* entry);

struct BSAnimationGraphManager
{
    virtual void Destroy(unsigned int arg) = 0;
    long uiRefCount;
};

namespace {

struct NMFM_InternalInstanceData
{
    char pad00[8];
    BSAnimationGraphManager* owner;
    char pad10[8];
    BSFixedString* names;
    LipSynchAnimEntryBase* target;
    char pad28[8];
    uint32_t count;

    ~NMFM_InternalInstanceData();
};

// src: PC_PDB_2019 0x1409c5210
NMFM_InternalInstanceData::~NMFM_InternalInstanceData()
{
    uint32_t i = 0;
    if (count > 0) {
        do {
            BSFixedString* name = names + i;
            BSFixedString_dtor(name);
            ++i;
        } while (i < count);
    }

    LipSynchAnimEntryBase* entry = target;
    if (entry) {
        LipSynchAnimEntryQueue* queue = BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
            BSResource_EntryQueue_Push_LipSynchAnim(&queue->kQueues.GetNext(), entry);
        }
    }

    BSAnimationGraphManager* ownerRef = owner;
    if (ownerRef && _InterlockedDecrement(&ownerRef->uiRefCount) == 0)
        ownerRef->Destroy(1);
}

}
}   // namespace ns_NMFM_InternalInstanceData_dtor

// @f4 0x1409c5310  game/ai/NonMorphFaceManagement.cpp:143
class VisitedItem;
class VisitContext;

void BSAnimationGraphManager_ForEachAnimationGraph_float(VisitedItem* item, VisitContext* context);  // handles one item in the context

// src: reasoned name (one instance of a visitor functor template). Hands the item and its context to the handler
// and asks for the next item.
struct ContextVisitor {
    uint32_t EachGraphMgrFunctor_operator_call(VisitedItem* arGraphManager);

    VisitContext* rFunctor;  // 00
};

uint32_t ContextVisitor::EachGraphMgrFunctor_operator_call(VisitedItem* arGraphManager)
{
    BSAnimationGraphManager_ForEachAnimationGraph_float(arGraphManager, rFunctor);
    return BSContainer::Continue;
}

// @f4 0x1409c5330
namespace ns_BSTSmartPointer_scalar_deleting_dtor_BSAnimationGraphManager {
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    long uiRefCount;  // 08
};

// src: modding community (BSTSmartPointer with the intrusive reference count: one counted reference)
struct BSTSmartPointer_BSAnimationGraphManager {
    BSAnimationGraphManager* pPtr;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// Original: BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>::scalar deleting destructor. src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one intrusively counted
// reference, written out). Drops the reference, deleting the object when it was the last, and returns the holder's
// memory to the engine heap when bit 0 of flags is set.
BSTSmartPointer_BSAnimationGraphManager* BSTSmartPointer_scalar_deleting_dtor_BSAnimationGraphManager(BSTSmartPointer_BSAnimationGraphManager* holder, uint32_t flags)
{
    BSAnimationGraphManager* object = holder->pPtr;
    if (object && _InterlockedDecrement(&object->uiRefCount) == 0) {
        delete object;
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_BSAnimationGraphManager

// @f4 0x1409c53a0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void NMFM_InternalInstanceData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NMFM_InternalInstanceData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NMFM_InternalInstanceData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x142a73d80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NonMorphFaceManagement {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NonMorphFaceManagement;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NonMorphFaceManagement()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NonMorphFaceManagement);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NonMorphFaceManagement

// @f4 0x142a73d90  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NonMorphFaceManagement {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NonMorphFaceManagement;

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NonMorphFaceManagement()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NonMorphFaceManagement);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NonMorphFaceManagement

// @f4 0x142a73da0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_NonMorphFaceManagement[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_NonMorphFaceManagement()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_NonMorphFaceManagement, 0);
}

// @f4 0x142a73db0  game/ai/NonMorphFaceManagement.cpp:45
extern int ProtectInternalDataLock_uiLockCount_NonMorphFaceManagement;

void init_ProtectInternalDataLock_NonMorphFaceManagement()
{
    ProtectInternalDataLock_uiLockCount_NonMorphFaceManagement = 0;
}

// @f4 0x142bc6250
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NonMorphFaceManagement {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NonMorphFaceManagement()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NonMorphFaceManagement

// @f4 0x142bc6260
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NonMorphFaceManagement {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSync...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NonMorphFaceManagement()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NonMorphFaceManagement

// Functions of bsmain/BSTextureStreamer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <memory>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new.h>
#include <string.h>
#include <new>
#include "BSReadWriteLock.h"
#include "BSTArray_inst.h"

// @f4 0x141cb0360
namespace ns_lambda_b91db845_operator_call {
extern int64_t * IRendererResourceManager_pInstance;
extern __declspec(thread) uint32_t etMemContextS_2;


class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};
inline uint32_t decref_15(int64_t * v1, int64_t * v3)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v3 + 8))(v3);
    }
    return count;
}

void lambda_b91db845_operator_call(int64_t *a1,int64_t *a2)
{
    int64_t *v1;
    int64_t *v3;

    MemoryContextScope ctx0(0x2a);
    v3 = IRendererResourceManager_pInstance;
    (*(void (**)(int64_t *, int64_t))(*v3 + 0xf8))(v3,*a1);
    a1 = (int64_t *)*a1;
    v3 = (int64_t *)*a2;
    if (v3 != a1) {
        if (a1 != (int64_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(a1 + 1));
        }
        *a2 = (int64_t)a1;
        if (v3 != (int64_t *)0x0) {
            v1 = v3 + 1;
            decref_15(v1, v3);
        }
    }
    return;
}
}   // namespace ns_lambda_b91db845_operator_call

// @f4 0x141cb0410
namespace ns_lambda_629cb2bb_operator_call {
extern int64_t * IRendererResourceManager_pInstance;
extern __declspec(thread) uint32_t etMemContextS_2;


class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};
inline uint32_t decref_16(int64_t * v1, int64_t * v3, int64_t * v4)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *, int64_t *))(*v3 + 8))(v3,v4);
    }
    return count;
}

void lambda_629cb2bb_operator_call(int64_t *a1,int64_t *a2)
{
    int64_t *v1;
    int64_t *v3;
    int64_t *v4;

    MemoryContextScope ctx0(0x2a);
    v3 = IRendererResourceManager_pInstance;
    (*(void (**)(int64_t *, uint64_t))(*v3 + 0xf8))(v3,*(uint64_t *)(*a1 + 200));
    v3 = (int64_t *)*a2;
    v4 = *(int64_t **)(*a1 + 200);
    if (v3 != v4) {
        if (v4 != (int64_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v4 + 1));
        }
        *a2 = (int64_t)v4;
        if (v3 != (int64_t *)0x0) {
            v1 = v3 + 1;
            decref_16(v1, v3, v4);
        }
    }
    return;
}
}   // namespace ns_lambda_629cb2bb_operator_call

// @f4 0x141cb04d0
namespace ns_lambda_b977ca9a_operator_call {
extern int64_t * IRendererResourceManager_pInstance;
extern __declspec(thread) uint32_t etMemContextS_2;


class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};
inline uint32_t decref_16(int64_t * v1, int64_t * v3, int64_t * v4)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *, int64_t *))(*v3 + 8))(v3,v4);
    }
    return count;
}

void lambda_b977ca9a_operator_call(int64_t *a1,int64_t *a2)
{
    int64_t *v1;
    int64_t *v3;
    int64_t *v4;

    MemoryContextScope ctx0(0x2a);
    v3 = IRendererResourceManager_pInstance;
    (*(void (**)(int64_t *, uint64_t))(*v3 + 0xf8))(v3,*(uint64_t *)(*a1 + 200));
    v3 = (int64_t *)*a2;
    v4 = *(int64_t **)(*a1 + 200);
    if (v3 != v4) {
        if (v4 != (int64_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v4 + 1));
        }
        *a2 = (int64_t)v4;
        if (v3 != (int64_t *)0x0) {
            v1 = v3 + 1;
            decref_16(v1, v3, v4);
        }
    }
    return;
}
}   // namespace ns_lambda_b977ca9a_operator_call

// @f4 0x141cb0aa0
namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_DemandUserCreate_lambda_b91db845 {
// src: PC_PDB_2019 0x141cb0aa0

extern "C" __declspec(thread) int etMemContextS_2;

struct MemoryContextScope
{
    MemoryContextScope(int aiContext) : iOld(etMemContextS_2) { etMemContextS_2 = aiContext; }
    ~MemoryContextScope() { etMemContextS_2 = iOld; }
    int iOld;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(const NiPointer& arOther)
    {
        T* pOld = m_pObject;
        if (pOld != arOther.m_pObject) {
            if (arOther.m_pObject)
                arOther.m_pObject->IncRefCount();
            m_pObject = arOther.m_pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

class NiTexture : public NiRefObject {};

class lambda_renderer
{
public:
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78();
    virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98();
    virtual void va0(); virtual void va8(); virtual void vb0(); virtual void vb8();
    virtual void vc0(); virtual void vc8(); virtual void vd0(); virtual void vd8();
    virtual void ve0(); virtual void ve8(); virtual void vf0();
    virtual void CreateTexture(NiTexture* apTexture);   // +0xf8
};

extern "C" lambda_renderer* IRendererResourceManager_pInstance;

namespace BSResource
{
    struct EntryBase;

    struct EntryDBBaseUtil
    {
        enum RequestAction { kNone = 0, kCreate = 1 };
        static RequestAction DemandUserCreateAction(EntryBase* apEntry);
        static void PostDemandEntryAction(EntryBase* apEntry);
    };

    struct EntryBase
    {
        char pad00[0x20];
    };

    template <class T>
    struct Entry : public EntryBase
    {
        T data;   // +0x20
    };

    template <class E>
    struct RHandleType
    {
        E* pEntry;
    };

    template <class Traits>
    class EntryDB
    {
    public:
        typedef Entry<NiPointer<NiTexture> > EntryType;
        template <class F>
        bool DemandUserCreate(const RHandleType<EntryType>& arHandle, const F& arCreate);
    };
}

namespace BSTextureDB { struct DBTraits; }

struct lambda
{
    NiTexture* operator()() const
    {
        IRendererResourceManager_pInstance->CreateTexture(pTexture);
        return pTexture;
    }
    NiTexture* pTexture;
};

template <class Traits>
template <class F>
bool BSResource::EntryDB<Traits>::DemandUserCreate(const RHandleType<EntryType>& arHandle, const F& arCreate)
{
    bool bResult = false;
    if (arHandle.pEntry && EntryDBBaseUtil::DemandUserCreateAction(arHandle.pEntry) == EntryDBBaseUtil::kCreate) {
        NiPointer<NiTexture> spData;
        {
            MemoryContextScope kScope(0x2a);
            spData = arCreate();
        }
        arHandle.pEntry->data = spData;
        EntryDBBaseUtil::PostDemandEntryAction(arHandle.pEntry);
        bResult = true;
    }
    return bResult;
}

template bool BSResource::EntryDB<BSTextureDB::DBTraits>::DemandUserCreate<lambda>(const RHandleType<EntryType>&, const lambda&);
}   // namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_DemandUserCreate_lambda_b91db845

// @f4 0x141cb0ba0
namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_DemandUserCreate_lambda_b977ca9a {
// src: PC_PDB_2019 0x141cb0ba0
// BSResource::EntryDB<BSTextureDB::DBTraits>::DemandUserCreate<<lambda_b977ca9ad0805a0c8373a66c37715ab1> >
// (the lambda's operator() is lambda_b977ca9a_operator_call; the decorated name carries the lambda's hash, so FUN_ names stand in)

struct NiTextureRef
{
    virtual ~NiTextureRef();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~NiPointer()
    {
        if (m_pObject && _InterlockedDecrement(&m_pObject->m_uiRefCount) == 0)
            m_pObject->DeleteThis();
    }
    NiPointer& operator=(const NiPointer& arOther)
    {
        T* pOld = m_pObject;
        if (pOld != arOther.m_pObject)
        {
            if (arOther.m_pObject)
                _InterlockedIncrement(&arOther.m_pObject->m_uiRefCount);
            m_pObject = arOther.m_pObject;
            if (pOld)
            {
                long lCount = _InterlockedExchangeAdd(&pOld->m_uiRefCount, -1) - 1;
                if (lCount == 0)
                    pOld->DeleteThis();
            }
        }
        return *this;
    }
    T* m_pObject;
};

namespace BSResource
{
    struct EntryBase;
    enum RequestAction { RA_NONE = 0, RA_CREATE = 1 };
    struct EntryDBBaseUtil
    {
        static RequestAction DemandUserCreateAction(EntryBase* apEntry);
        static void PostDemandEntryAction(EntryBase* apEntry);
    };
    struct TextureEntry
    {
        uint8_t pad_00[0x20];
        NiPointer<NiTextureRef> data;   // 0x20
    };
    struct TextureHandle
    {
        TextureEntry* pEntry;
    };
}

struct TextureCreateLambda
{
    void* pCapture;
    // Q14: the lambda's operator() lives in the original unit, where the compiler sees that it only writes through
    // arData; the checker binds callees only by name, so it is declared here and noalias stands in for that knowledge.
    __declspec(noalias) void lambda_b977ca9a_operator_call(NiPointer<NiTextureRef>& arData) const;
    __forceinline void operator()(NiPointer<NiTextureRef>& arData) const { lambda_b977ca9a_operator_call(arData); }
};

struct TextureEntryDB
{
    bool BSResource_EntryDB_BSTextureDB_DBTraits_DemandUserCreate_lambda_b977ca9a(const BSResource::TextureHandle& arHandle, const TextureCreateLambda& arCreate);
};

bool TextureEntryDB::BSResource_EntryDB_BSTextureDB_DBTraits_DemandUserCreate_lambda_b977ca9a(const BSResource::TextureHandle& arHandle, const TextureCreateLambda& arCreate)
{
    bool bResult = false;
    if (arHandle.pEntry && BSResource::EntryDBBaseUtil::DemandUserCreateAction((BSResource::EntryBase*)arHandle.pEntry) == BSResource::RA_CREATE)
    {
        NiPointer<NiTextureRef> data;
        arCreate(data);
        arHandle.pEntry->data = data;
        BSResource::EntryDBBaseUtil::PostDemandEntryAction((BSResource::EntryBase*)arHandle.pEntry);
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_DemandUserCreate_lambda_b977ca9a

// @f4 0x141cb12f0
namespace ns_BSResource_Replicate_BSTextureStreamer {
class NiTexture;
template <class T> class NiPointer;

namespace BSTextureDB
{
    struct DBTraits;
}

namespace BSResource
{
    struct EntryBase
    {
        void* pVTable;
        uint32_t uiCtrl;
        volatile long iRefCount;
    };

    // src: RTTI (a base of EntryDBBase)
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class T_CArgs>
    class Entry : public EntryBase
    {
    };

    template <class T_Entry>
    class EntryQueue
    {
    public:
        void Push(T_Entry* apEntry);

        T_Entry* pHead;
        T_Entry* pTail;
        uint64_t uiCount;
    };

    // N rotating queues; an entry pushed with offset k lands k buckets after the current one.
    template <class T_Entry, uint32_t N>
    class EntryBucketQueue
    {
    public:
        void Push(T_Entry* apEntry, uint32_t auiOffset)
        {
            // Q14: the offset is copied, then the current bucket added, as the game's out-of-line Push does.
            uint32_t uiBucket = auiOffset;
            uiBucket += uiCurrentBucket;
            Buckets[uiBucket % N].Push(apEntry);
        }

        EntryQueue<T_Entry> Buckets[N];
        volatile uint32_t uiCurrentBucket;
    };

    template <class T_DBTraits>
    class EntryDB;

    typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs> TexEntry;

    template <class T_Traits>
    struct EntryDBBase : public EntryDBBaseUtil
    {
        // Entries whose last handle went away wait one full turn of the release queue.
        void Release(TexEntry* apEntry)
        {
            if (ReleaseEntryAction(apEntry))
            {
                ReleaseQueue.Push(apEntry, 63);
            }
        }

        uint8_t pad0[0x22600];
        EntryBucketQueue<TexEntry, 64> ReleaseQueue;
    };

    // src: RTTI (the first base of EntryDB)
    class IEntryDB
    {
    public:
        uint8_t pad0[0x100];
    };

    template <class T_DBTraits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<T_DBTraits, EntryDB<T_DBTraits> > >
    {
    public:
        static EntryDB* QInstance();
    };
}

extern BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_23;

namespace BSResource
{
    template <class T_DBTraits>
    EntryDB<T_DBTraits>* EntryDB<T_DBTraits>::QInstance()
    {
        return BSTSingletonSDMBase_pinstanceS_23;
    }

    template <class T_Entry, class T_EntryDB>
    class RHandleType
    {
    public:
        RHandleType() : pEntry(0) {}

        explicit RHandleType(T_Entry* apEntry)
        {
            if (apEntry)
            {
                _InterlockedIncrement(&apEntry->iRefCount);
            }
            pEntry = apEntry;
        }

        ~RHandleType()
        {
            Release(pEntry);
        }

        void Swap(RHandleType& arOther)
        {
            if (arOther.pEntry != pEntry)
            {
                T_Entry* pPrevious = pEntry;
                pEntry = arOther.pEntry;
                arOther.pEntry = pPrevious;
            }
        }

        T_Entry* pEntry;

    private:
        static void Release(T_Entry* apEntry)
        {
            if (apEntry)
            {
                T_EntryDB::QInstance()->Release(apEntry);
            }
        }
    };

    template <class T_Entry, class T_EntryDB>
    void Replicate(RHandleType<T_Entry, T_EntryDB>& arDest, const RHandleType<T_Entry, T_EntryDB>& arSource);

    typedef RHandleType<TexEntry, EntryDB<BSTextureDB::DBTraits> > TexHandle;

    // Gives arDest its own reference to arSource's entry; the handle it held before is released.
    // src: PC_PDB_2019 0x141cb12f0
    template <>
    void Replicate<TexEntry, EntryDB<BSTextureDB::DBTraits> >(TexHandle& arDest, const TexHandle& arSource)
    {
        arDest.Swap(arSource.pEntry ? TexHandle(arSource.pEntry) : TexHandle());
    }
}
}   // namespace ns_BSResource_Replicate_BSTextureStreamer

// @f4 0x141cb2740
namespace ns_BSTextureStreamer_Manager_ctor {
typedef void* HANDLE;
extern "C" __declspec(dllimport) HANDLE __stdcall CreateEventA(void*, int, int, const char*);

class BSThread {
    unsigned char threadData[72];
public:
    BSThread();
    virtual ~BSThread();
};
namespace BSResource {
    struct NameFoundEvent;
    namespace Archive2 { class RegisteredEvent; struct ClearRegistryEvent; }
}
template<class T> class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual unsigned ProcessEvent(const T&, void*) = 0;
};
namespace BSTextureStreamer { class Manager; }
extern BSTextureStreamer::Manager* BSTSingletonSDMBase_pinstanceS_345;
template<class T> class BSTSingletonSDM {
public:
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_345 = static_cast<T*>(this); }
};
class MemoryManager;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char*, unsigned*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);
inline void* Allocate(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), size, 0, false);
}
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned id) : previous(etMemContextS_2) { etMemContextS_2 = id; }
    ~MemoryContext() { etMemContextS_2 = previous; }
};
struct BSEventFlag {
    HANDLE handle;
    BSEventFlag(bool manual = false) : handle(CreateEventA(0, manual, false, 0)) {}
};
class BSReadWriteLock {
    unsigned uiWriterThread;
    volatile unsigned uiLock;
public:
    BSReadWriteLock();
};
namespace BSBTreeFile { class MemoryPager { public: unsigned uiPageSize; protected: MemoryPager(unsigned, unsigned); }; }
extern char BSTScatterTableKernel_deadbeef_232;
extern bool BSTextureStreamer_HasAManager;
extern void BSTLocklessQueue_ObjQueueBase_ctor_BSTextureStreamer_2(void*);
extern void BSTLocklessQueue_ObjQueueBase_ctor_BSTextureStreamer(void*);
extern void BSTextureIndex_Index_ctor(void*, void*);
extern void BSResource_RegisterNameFoundEventSink(void*);
extern void BSResource_RegisterArchive2RegisteredEvent(void*);
extern void BSResource_RegisterClearArchiveRegistryEventSink(void*);
extern bool BSThread_Initialize(BSThread*, int, const char*);
extern void BSThread_SetThreadPriority(BSThread*, int);
extern void* simpleMalloc(void*, unsigned, unsigned);
extern void simpleFree(void*, void*);
namespace BSTextureStreamer {
class StreamDetailI {
    bool active;
public:
    StreamDetailI() : active(true) {}
    virtual ~StreamDetailI();
    virtual void SetAllocator(void* (*)(void*,unsigned,unsigned),void (*)(void*,void*)) = 0;
    virtual void Initialize(void*) = 0;
    virtual void Start() = 0;
    virtual void Stop() = 0;
    virtual void Reset() = 0;
    virtual void Finish() = 0;
    virtual bool IsReady() = 0;
};
class zlibStreamDetail : public StreamDetailI {
    unsigned char stream[88];
public:
    zlibStreamDetail() {}
    virtual ~zlibStreamDetail();
    virtual void SetAllocator(void* (*)(void*,unsigned,unsigned),void (*)(void*,void*));
    virtual void Initialize(void*);
    virtual void Start();
    virtual void Stop();
    virtual void Reset();
    virtual void Finish();
    virtual bool IsReady();
    static void* operator new(size_t size) { return Allocate(size); }
};
struct RequestQueueType {
    unsigned char requests[623616];
    RequestQueueType() { BSTLocklessQueue_ObjQueueBase_ctor_BSTextureStreamer_2(this); }
};
struct EscalateQueueType {
    unsigned char requests[2304];
    EscalateQueueType() { BSTLocklessQueue_ObjQueueBase_ctor_BSTextureStreamer(this); }
};
class Pager : public BSBTreeFile::MemoryPager {
    unsigned pageState;
public:
    Pager() : MemoryPager(0, 4096) {}
};
struct TextureIndex {
    unsigned char index[3168];
    TextureIndex(Pager* pager) { BSTextureIndex_Index_ctor(this,pager); }
};
struct LooseTextureSet {
    void* policy;
    unsigned flags, capacity, freeCount, lastFree;
    void* sentinel;
    void* allocator;
    void* entries;
    LooseTextureSet() : capacity(0), freeCount(0), lastFree(0), sentinel(&BSTScatterTableKernel_deadbeef_232), entries(0) {}
};
typedef BSTEventSink<BSResource::NameFoundEvent> NameSink;
typedef BSTEventSink<BSResource::Archive2::RegisteredEvent> RegisteredSink;
typedef BSTEventSink<BSResource::Archive2::ClearRegistryEvent> ClearSink;
class Manager : public BSThread, public NameSink, public RegisteredSink, public ClearSink, public BSTSingletonSDM<Manager> {
    __declspec(align(128)) RequestQueueType RequestQueue;
    EscalateQueueType EscalateQueue;
    std::unique_ptr<StreamDetailI> pThreadZStream;
    void* pThreadShadowBuffer;
    void* pRootRequest;
    void* pLowestRequest;
    BSEventFlag HasWork, AnyTextureComplete;
    BSReadWriteLock StreamArrayLock;
    Pager Pg;
    TextureIndex Tr;
    LooseTextureSet LooseTexturesToRemove;
    bool bRun;
    volatile bool bThreadActive;
public:
    virtual ~Manager();
    virtual unsigned ProcessEvent(const BSResource::NameFoundEvent&, void*);
    virtual unsigned ProcessEvent(const BSResource::Archive2::RegisteredEvent&, void*);
    virtual unsigned ProcessEvent(const BSResource::Archive2::ClearRegistryEvent&, void*);
    Manager();
};

// src: PC_PDB_2019 0x141cb2740
Manager::Manager() : pThreadShadowBuffer(0), HasWork(false), AnyTextureComplete(true),
    StreamArrayLock(BSReadWriteLock()), Tr(&Pg), bRun(true), bThreadActive(false) {
    BSTextureStreamer_HasAManager = true;
    MemoryContext context(42);
    pThreadZStream.reset(new zlibStreamDetail);
    pThreadZStream->SetAllocator(simpleMalloc, simpleFree);
    pThreadZStream->Initialize(0);
    pThreadShadowBuffer = Allocate(0x80000);
    if (pThreadZStream->IsReady()) {
        BSResource_RegisterNameFoundEventSink(static_cast<NameSink*>(this));
        BSResource_RegisterArchive2RegisteredEvent(static_cast<RegisteredSink*>(this));
        BSResource_RegisterClearArchiveRegistryEventSink(static_cast<ClearSink*>(this));
        BSThread_Initialize(this, 0x10000, "BSTextureStreamer");
        BSThread_SetThreadPriority(this, 0);
    }
}
}
}   // namespace ns_BSTextureStreamer_Manager_ctor

// @f4 0x141cb30c0
namespace ns_BSTextureStreamer_Manager_dtor {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void*);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);
extern void BSResource_UnregisterClearArchiveRegistryEventSink(void *);
extern void BSResource_UnregisterArchive2RegisteredEvent(void *);
extern void BSResource_UnregisterNameFoundEventSink(void *);
extern void BSTScatterTableBase_dtor_AppResourceCaching_3(void *);
extern void BSTArray_dtor_BSTextureStreamer(void *);
extern void BSTSmallIndexScatterTableUtil_DeleteTable(unsigned *);
extern void BSFixedString_dtor(BSFixedString *);
extern bool BSTextureStreamer_HasAManager;
class BSThread {
    unsigned char threadData[72];
public:
    virtual ~BSThread();
};
namespace BSResource {
    struct NameFoundEvent;
    namespace Archive2 { class RegisteredEvent; struct ClearRegistryEvent; }
}
template<class T> class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual unsigned ProcessEvent(const T&, void*) = 0;
};
namespace BSTextureStreamer { class Manager; }
extern BSTextureStreamer::Manager* BSTSingletonSDMBase_pinstanceS_345;
template<class T> class BSTSingletonSDM {
public:
    ~BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_345 = 0; }
};
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct TextureEntry {
  char resourceState[0x18];
  TextureEntry *nextRelease;
};
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(TextureEntry *);
struct SafeSleep {
  unsigned count;
  SafeSleep() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else
      Sleep(1);
  }
};
struct QueueLock {
  volatile long value;
  void acquire() {
    SafeSleep backoff;
    while (_InterlockedCompareExchange(&value, 1, 0)) {
      backoff.wait();
    }
    _mm_mfence();
  }
  void release() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};
template <class Mutex> struct LockPolicy {
  static void Lock(Mutex &m) { m.acquire(); }
  static void Unlock(Mutex &m) { m.release(); }
};
struct ReleaseQueue {
  QueueLock lock;
  TextureEntry *head;
  TextureEntry **tail;
  void append(TextureEntry *entry) {
    BSAutoLock<QueueLock, LockPolicy> guard(lock);
    *tail = entry;
    tail = &entry->nextRelease;
  }
};
struct TextureDatabase {
  char entryStorage[0x22700];
  ReleaseQueue queues[64];
  volatile unsigned current;
  void enqueue(TextureEntry *entry, unsigned index) {
    queues[index % 64].append(entry);
  }
  void release(TextureEntry *entry) { enqueue(entry, current + 63); }
};
extern TextureDatabase *BSTSingletonSDMBase_pinstanceS_23;
struct TextureHandle {
  TextureEntry *entry;
  __forceinline ~TextureHandle() {
    if (entry) {
      TextureEntry *old = entry;
      TextureDatabase *database = BSTSingletonSDMBase_pinstanceS_23;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(old)) database->release(old);
    }
  }
};
struct BSEventFlag { void *handle; ~BSEventFlag() { CloseHandle(handle); } };
class BSReadWriteLock { unsigned uiWriterThread; volatile unsigned uiLock; };
namespace BSBTreeFile { class MemoryPager { unsigned uiPageSize; protected: ~MemoryPager(); }; }
namespace BSResource {
class Stream {
public:
    virtual ~Stream() throw();
    virtual unsigned DoOpen();
    virtual void DoClose();
    unsigned uiTotalSize;
    long uiFlags;

    void Close() {
        long flags;
        do {
            flags = uiFlags;
        } while (_InterlockedCompareExchange(&uiFlags, flags & ~14L, flags) != flags);
        DoClose();
    }
    void IncRef() throw() {
        long current = uiFlags;
        long expected;
        do {
            expected = current;
            current = _InterlockedCompareExchange(&uiFlags, expected + 0x1000, expected);
        } while (current != expected);
    }
    void DecRef() throw() {
        long current = uiFlags;
        long expected, updated;
        do {
            expected = current;
            updated = current - 0x1000;
            current = _InterlockedCompareExchange(&uiFlags, updated, expected);
        } while (current != expected);
        if ((updated & 0xfffff000) == 0)
            delete this;
    }
};
}
template <class T>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() throw() {
        if (ptr)
            ptr->DecRef();
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs) throw() {
        T* old = ptr;
        if (old != rhs.ptr) {
            ptr = rhs.ptr;
            if (ptr)
                ptr->IncRef();
            if (old)
                old->DecRef();
        }
        return *this;
    }
    T* operator->() const { return ptr; }
};

namespace BSTextureStreamer {
class StreamDetailI {
public:
  virtual ~StreamDetailI();
  virtual void SetAllocator();
  virtual void Initialize();
  virtual void Start();
  virtual void Stop();
  virtual void Reset();
  virtual void Finish();
  virtual bool IsReady();
  virtual void Shutdown();
};
class Pager : public BSBTreeFile::MemoryPager { unsigned pageState; };
struct TextureIndex {
  void *pager;
  struct IndexTable { unsigned *entries; ~IndexTable() { BSTSmallIndexScatterTableUtil_DeleteTable(entries); } } table;
  char dataFiles[0x10];
  struct StreamArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~StreamArray() { BSTArray_dtor_BSTextureStreamer(this); }
  } streams;
  char tree[3168-56];
  bool GetStream(unsigned i, BSTSmartPointer<BSResource::Stream> &stream) {
    bool found = i < streams.size;
    if (found) stream = static_cast<BSTSmartPointer<BSResource::Stream> *>(streams.data)[i];
    return found;
  }
};
struct LooseTextureSet { void *policy; char table[40]; ~LooseTextureSet() { BSTScatterTableBase_dtor_AppResourceCaching_3(table); } };
struct ChunkDesc {
  unsigned __int64 uiOffset;
  unsigned uiSize;
  char chunkState[12];
  ~ChunkDesc();
};
struct TextureName : BSFixedString { ~TextureName() { BSFixedString_dtor(this); } };
struct NativeDesc { __forceinline ~NativeDesc() {} char entryHeader[24]; ChunkDesc chunks[4]; TextureName name; };
struct TexturePtr {
  NiRefObject *pObject;
  __forceinline ~TexturePtr() { if (pObject) pObject->DecRefCount(); }
};
struct TextureRequest {
  __forceinline ~TextureRequest() {}
  NativeDesc Desc;
  unsigned uiUncompressedSizesA[4];
  uintptr_t uiParentAndBlack;
  TextureRequest *pLeft, *pRight, **ppRoot, *pNext, *pAuxBatchLink;
  TextureHandle Handle;
  TexturePtr spTexture;
  TextureName Name;
  volatile unsigned *puiUserTag;
  void *pInputBuffer;
  unsigned uiMinLODOrSlice, uiPriority, uiReqID, uiTotalLoadSize;
  volatile unsigned uiIoTag;
  unsigned uiIoTagValue;
  unsigned short usFirstDesiredChunk, usLastDesiredChunk;
  int eType;
  bool bForceSRGB, bAllowDegrade, bEscalated, bQueueAllocated, bNeedTagSignal,
      bDegradeInProgress;
};
struct TextureEscalateRequest {
  TextureHandle Handle;
};

struct RequestQueues {
  __forceinline ~RequestQueues() {}
  TextureRequest requests[2048];
  char pending[0x8200], free[0x8200];
};
struct EscalationQueues {
  TextureEscalateRequest requests[32];
  char pending[0x400], free[0x400];
};
typedef BSTEventSink<BSResource::NameFoundEvent> NameSink;
typedef BSTEventSink<BSResource::Archive2::RegisteredEvent> RegisteredSink;
typedef BSTEventSink<BSResource::Archive2::ClearRegistryEvent> ClearSink;
class Manager : public BSThread, public NameSink, public RegisteredSink, public ClearSink, public BSTSingletonSDM<Manager> {
    __declspec(align(128)) RequestQueues RequestQueue;
    EscalationQueues EscalateQueue;
    std::unique_ptr<StreamDetailI> pThreadZStream;
    void* pThreadShadowBuffer;
    void* pRootRequest;
    void* pLowestRequest;
    BSEventFlag HasWork, AnyTextureComplete;
    BSReadWriteLock StreamArrayLock;
    Pager Pg;
    TextureIndex Tr;
    LooseTextureSet LooseTexturesToRemove;
    bool bRun;
    volatile bool bThreadActive;
public:
    virtual ~Manager();
    virtual unsigned ProcessEvent(const BSResource::NameFoundEvent&, void*);
    virtual unsigned ProcessEvent(const BSResource::Archive2::RegisteredEvent&, void*);
    virtual unsigned ProcessEvent(const BSResource::Archive2::ClearRegistryEvent&, void*);
};

// src: PC_PDB_2019 0x141cb30c0
Manager::~Manager() {
  if (bRun) {
    bRun = false;
    SetEvent(HasWork.handle);
    while (bThreadActive == true) Sleep(16);
  }
  for (unsigned i = 0; i < Tr.streams.size; ++i) {
    BSTSmartPointer<BSResource::Stream> stream;
    if (Tr.GetStream(i, stream)) stream->Close();
  }
  pThreadZStream->Shutdown();
  void *buffer = pThreadShadowBuffer;
  MemoryManager::Instance().Deallocate(buffer, false);
  BSResource_UnregisterClearArchiveRegistryEventSink(static_cast<ClearSink *>(this));
  BSResource_UnregisterArchive2RegisteredEvent(static_cast<RegisteredSink *>(this));
  BSResource_UnregisterNameFoundEventSink(static_cast<NameSink *>(this));
  BSTextureStreamer_HasAManager = false;
}
}
}   // namespace ns_BSTextureStreamer_Manager_dtor

// @f4 0x141cb3630
namespace ns_BSTextureStreamer_TextureRequest_dtor {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    uint32_t uiRefCount;
};

class NiTexture : public NiRefObject {
};

template <class T> class NiPointer {
public:
    ~NiPointer() {
        T* pObject = m_pObject;
        if (pObject) {
            uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&pObject->uiRefCount));
            if (newRefCount == 0) {
                pObject->DeleteThis();
            }
        }
    }
    T* m_pObject;
};

namespace BSGraphics { struct TextureHeader {}; }
namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
    struct EntryBase;

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    template <class T, class A> class Entry {};

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

}

typedef BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> TextureEntry;

namespace BSResource {
    template <> class EntryDB<BSTextureDB::DBTraits> {
    public:
        uint8_t unk000[0x22700];
        EntryQueue<TextureEntry> aQueues[64];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_23;

namespace BSResource {
    template <class T, class DB> class RHandleType {
    public:
        ~RHandleType() {
            T* pEntry = this->pEntry;
            if (pEntry) {
                DB* pDB = BSTSingletonSDMBase_pinstanceS_23;
                if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)pEntry)) {
                    const uint64_t& ruiPrev = pDB->uiQueueIndex + 63;
                    pDB->aQueues[ruiPrev & 63].Push(pEntry);
                }
            }
        }
        T* pEntry;
    };
}

namespace BSTextureStreamer {
    struct NativeDescHeader {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
        BSFixedString Name;
    };

    class TextureRequest {
    public:
        // src: PC_PDB_2019 0x141cb3630
        ~TextureRequest();

        NativeDescHeader Desc;
        uint32_t uiUncompressedSizesA[4];
        uint64_t uiParentAndBlack;
        TextureRequest* pLeft;
        TextureRequest* pRight;
        TextureRequest** ppRoot;
        TextureRequest* pNext;
        TextureRequest* pAuxBatchLink;
        BSResource::RHandleType<TextureEntry, BSResource::EntryDB<BSTextureDB::DBTraits> > Handle;
        NiPointer<NiTexture> spTexture;
        BSFixedString Name;
    };

    TextureRequest::~TextureRequest() {
    }
}
}   // namespace ns_BSTextureStreamer_TextureRequest_dtor

// @f4 0x141cb4540
namespace ns_BSBTreeFile_PGFSEDL_BalancedInsert_BSTextureStreamer {
// src: PC_PDB_2019 0x141cb4540
// Template shapes from verified donors 141b780c0 (PGFSEDL/PageBasics) and
// 141ceae10 (PageBasics helpers); body reconstructed from the 0x141cb4540 listing.

namespace BSResource {
struct FileID {
private:
    unsigned uiFile;
    unsigned uiExt;

public:
    unsigned long long QFileAndExt() const
    {
        return (static_cast<unsigned long long>(uiExt) << 32) | uiFile;
    }
    const FileID& operator=(const FileID& arOther)
    {
        SetFileAndExt(arOther.QFileAndExt());
        return *this;
    }

protected:
    void SetFileAndExt(unsigned long long value)
    {
        uiFile = static_cast<unsigned>(value);
        uiExt = static_cast<unsigned>(value >> 32);
    }
};
struct ID : FileID {
private:
    unsigned uiDir;

public:
    const ID& operator=(const ID& arOther)
    {
        uiDir = arOther.uiDir;
        SetFileAndExt(arOther.QFileAndExt());
        return *this;
    }
};
} // namespace BSResource

namespace BSGraphics {
struct TextureHeader {
    union {
        unsigned long long ui64;
        struct {
            unsigned short uiHeight;
            unsigned short uiWidth;
            unsigned char uiMipCount;
            unsigned char uiFormat;
            unsigned char uiFlags;
            unsigned char uiTilemode;
        };
    };
};
} // namespace BSGraphics

namespace BSTextureStreamer {

struct ChunkDesc {
    unsigned long long uiDataFileOffset;
    unsigned int uiSize;
    unsigned int uiUncompressedSize;
    unsigned short usMipFirst;
    unsigned short usMipLast;
    unsigned int uiPadding;
};

struct TextureDescHeader {
    BSResource::ID ID;
    unsigned char ucDataFileIndex;
    unsigned char ucChunkCount;
    unsigned short usChunkOffset;
};

template<class T>
struct NativeDesc : public TextureDescHeader {
    NativeDesc(const NativeDesc& arOther);
    const BSResource::ID& QKey() const { return ID; }

    T Info;
    ChunkDesc ChunkA[4];
    BSFixedString StreamName;
};

} // namespace BSTextureStreamer

namespace BSBTreeFile {
template<class Key, int PageSize>
struct PageBasics {
    struct InteriorNode {
        enum { keyCapacity = (PageSize - sizeof(unsigned) - sizeof(uint64_t)) / (sizeof(Key) + sizeof(uint64_t)) };
        Key KeyA[keyCapacity];
        uint64_t uiPageIndexA[keyCapacity + 1];
    };

    static unsigned* QFlagsAddr(void* apPage)
    {
        return static_cast<unsigned*>(apPage) + PageSize / sizeof(unsigned) - 1;
    }

    static const unsigned* QFlagsAddr(const void* apPage)
    {
        return static_cast<const unsigned*>(apPage) + PageSize / sizeof(unsigned) - 1;
    }
};

template<class Entry, class Key, int PageSize>
struct PGFSEDL : PageBasics<Key, PageSize> {
    enum {
        eMaxEntries = ((PageSize - sizeof(unsigned)) / sizeof(Entry)) & ~1u
    };

    struct LeafNode {
        Entry EntryA[eMaxEntries];
    };

    static unsigned QActiveCount(const LeafNode* apNode)
    {
        return *PageBasics<Key, PageSize>::QFlagsAddr(apNode) & 0x7fffffffu;
    }

    static void SetActiveCount(LeafNode* apNode, unsigned auiCount)
    {
        *PageBasics<Key, PageSize>::QFlagsAddr(apNode) = auiCount | 0x80000000u;
    }

private:
    static void MoveToNode(LeafNode* __restrict apDest, unsigned auiDestPos,
                           LeafNode* __restrict apSrc, unsigned auiSourcePos, unsigned auiCount);

public:
    static void MoveRight(LeafNode* apNode, unsigned auiStart, unsigned auiDest, unsigned auiCount)
    {
        const unsigned uiDelta = auiDest - auiStart;
        if (uiDelta && auiCount) {
            unsigned uiBytes = auiCount * static_cast<unsigned>(sizeof(Entry));
            memmove_s(&apNode->EntryA[auiDest], uiBytes, &apNode->EntryA[auiStart], uiBytes);
        }
    }

    static void MoveLeft(LeafNode* apNode, unsigned auiDest, unsigned auiStart, unsigned auiCount)
    {
        const unsigned uiDelta = auiStart - auiDest;
        if (uiDelta && auiCount) {
            unsigned uiBytes = auiCount * static_cast<unsigned>(sizeof(Entry));
            memmove_s(&apNode->EntryA[auiDest], uiBytes, &apNode->EntryA[auiStart], uiBytes);
        }
    }

    static void ShiftRight(LeafNode* apNode, unsigned auiStart, unsigned auiEnd)
    {
        const unsigned uiCount = auiEnd - auiStart;
        if (uiCount) {
            unsigned uiBytes = uiCount * static_cast<unsigned>(sizeof(Entry));
            memmove_s(apNode->EntryA + auiStart + 1, uiBytes, apNode->EntryA + auiStart, uiBytes);
        }
    }

    static bool BalancedInsert(LeafNode* __restrict apLeaf1, LeafNode* __restrict apLeaf2, LeafNode* __restrict apLeaf3, const Entry& arEntry, unsigned auiPos, typename PageBasics<Key, PageSize>::InteriorNode* __restrict apInteriorNode, unsigned auiInteriorPos, unsigned& arFlag);
};

typedef BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> TextureEntry;
typedef PGFSEDL<TextureEntry, BSResource::ID, 4096> TexturePolicy;

// src: PC_PDB_2019, PGFSEDL sibling 0x141c88ce0; destination first.
// @f4-second-body 0x141cb8040
template<> void TexturePolicy::MoveToNode(LeafNode* __restrict apDest, unsigned auiDestPos,
                                          LeafNode* __restrict apSrc, unsigned auiSourcePos, unsigned auiCount)
{
    if (auiCount) {
        unsigned uiBytes = auiCount * static_cast<unsigned>(sizeof(TextureEntry));
        memcpy_s(&apDest->EntryA[auiDestPos], uiBytes, &apSrc->EntryA[auiSourcePos], uiBytes);
    }
}

template<> bool TexturePolicy::BalancedInsert(LeafNode* __restrict apLeaf1, LeafNode* __restrict apLeaf2, LeafNode* __restrict apLeaf3, const TextureEntry& arEntry, unsigned auiPos, InteriorNode* __restrict apInteriorNode, unsigned auiInteriorPos, unsigned& arFlag)
{
    const unsigned uiLeftCount = apLeaf1 ? QActiveCount(apLeaf1) : eMaxEntries;
    const unsigned uiRightCount = apLeaf2 ? QActiveCount(apLeaf2) : eMaxEntries;
    bool bResult = false;

    if (uiRightCount < eMaxEntries)
    {
        const unsigned uiNewCount = (uiRightCount + eMaxEntries) / 2;
        const unsigned uiMove = eMaxEntries - uiNewCount;
        MoveRight(apLeaf2, 0, uiMove, uiRightCount);
        if (auiPos <= uiNewCount)
        {
            MoveToNode(apLeaf2, 0, apLeaf3, uiNewCount, uiMove);
            ShiftRight(apLeaf3, auiPos, uiNewCount);
            new (&apLeaf3->EntryA[auiPos]) TextureEntry(arEntry);
        }
        else
        {
            const unsigned uiRightPos = auiPos - uiNewCount;
            MoveToNode(apLeaf2, 0, apLeaf3, uiNewCount + 1, uiRightPos - 1);
            new (&apLeaf2->EntryA[uiRightPos - 1]) TextureEntry(arEntry);
            MoveToNode(apLeaf2, uiRightPos, apLeaf3, auiPos, eMaxEntries - auiPos);
        }
        SetActiveCount(apLeaf3, uiNewCount + 1);
        SetActiveCount(apLeaf2, uiMove + uiRightCount);
        apInteriorNode->KeyA[auiInteriorPos] = apLeaf3->EntryA[uiNewCount].QKey();
        arFlag = 2;
        bResult = true;
    }
    else if (uiLeftCount < uiRightCount)
    {
        const unsigned uiNewCount = (uiLeftCount + eMaxEntries) / 2;
        const unsigned uiMove = eMaxEntries - uiNewCount;
        if (uiMove <= auiPos)
        {
            MoveToNode(apLeaf1, uiLeftCount, apLeaf3, 0, uiMove);
            const unsigned uiLeftKeep = auiPos - uiMove;
            MoveLeft(apLeaf3, 0, uiMove, uiLeftKeep);
            new (apLeaf3->EntryA + auiPos - uiMove) TextureEntry(arEntry);
            MoveLeft(apLeaf3, uiLeftKeep + 1, auiPos, eMaxEntries - auiPos);
        }
        else
        {
            MoveToNode(apLeaf1, uiLeftCount, apLeaf3, 0, auiPos);
            unsigned uiInsertPos = uiLeftCount + auiPos;
            unsigned uiRem = uiMove - auiPos;
            new (&apLeaf1->EntryA[uiInsertPos]) TextureEntry(arEntry);
            ++uiInsertPos;
            --uiRem;
            MoveToNode(apLeaf1, uiInsertPos, apLeaf3, auiPos, uiRem);
            MoveLeft(apLeaf3, 0, uiRem + auiPos, uiNewCount + 1);
        }
        SetActiveCount(apLeaf3, uiNewCount + 1);
        SetActiveCount(apLeaf1, uiLeftCount + uiMove);
        apInteriorNode->KeyA[auiInteriorPos - 1] = apLeaf1->EntryA[uiLeftCount + uiMove - 1].QKey();
        arFlag = 1;
        bResult = true;
    }
    else
    {
        arFlag = 0;
    }
    return bResult;
}
} // namespace BSBTreeFile
}   // namespace ns_BSBTreeFile_PGFSEDL_BalancedInsert_BSTextureStreamer

// @f4 0x141cb7410
namespace ns_BSTextureStreamer_Manager_HandleUpgradeLoadRequest {
namespace BSResource { class Stream; }
struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class Policy> class BSTSmartPointer { public: T* ptr; };
class BSResourceNiBinaryStream {
    void* streamState[5];
public:
    BSResourceNiBinaryStream(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>&, bool, bool);
    virtual ~BSResourceNiBinaryStream();
};
struct Texture {
    char objectState[24];
    unsigned flags;
    char textureState[20];
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> resourceStream;
    void* rendererTexture;
};
struct Renderer;
extern Renderer BSGraphics_gRenderer;
void BSGraphics_Renderer_LoadUpgradeTextureDataFromStream(Renderer*, void*, BSResourceNiBinaryStream*);

namespace BSTextureStreamer {
struct TextureRequest {
    char descriptor[128];
    unsigned uncompressedSizes[4];
    unsigned long long parentAndBlack;
    TextureRequest* left;
    TextureRequest* right;
    TextureRequest** root;
    TextureRequest* next;
    TextureRequest* batchLink;
    void* handle;
    Texture* texture;
    const char* name;
    unsigned* userTag;
    void* inputBuffer;
    unsigned minLOD, priority, requestID, totalLoadSize;
};
struct TextureModifyBatch { void* owner; TextureRequest* head; TextureRequest** tail; };
struct LocalHeap { void* Allocate(unsigned); };
struct Manager {
    char threadState[128];
    char requestQueue[623744 - 128];
    char escalateQueue[626048 - 623744];
    void* threadStream;
    void* threadBuffer;
    TextureRequest* root;
    TextureRequest* lowest;
    void ReleaseRequest(TextureRequest*&);
    void StartStreamingChunks(TextureRequest*);
    void Unlink(TextureRequest*);
    void HandleUpgradeLoadRequest(TextureModifyBatch&, LocalHeap&, TextureRequest*);
};
}
using namespace BSTextureStreamer;
TextureRequest* BSTIntrusiveRBTree_Iterate_BSTextureStreamer_TextureRequest(TextureRequest*);
void BSTIntrusiveRBTree_Remove_BSTextureStreamer_TextureRequest(TextureRequest*);

inline void Manager::Unlink(TextureRequest* request) {
    if (request == lowest)
        lowest = BSTIntrusiveRBTree_Iterate_BSTextureStreamer_TextureRequest(request);
    BSTIntrusiveRBTree_Remove_BSTextureStreamer_TextureRequest(request);
}

// src: PC_PDB_2019 0x141cb7410
void Manager::HandleUpgradeLoadRequest(TextureModifyBatch& queue, LocalHeap& heap, TextureRequest* pending) {
    TextureRequest* request = pending;
    Texture* texture = request->texture;
    if (texture->resourceStream.ptr) {
        BSResourceNiBinaryStream stream(pending->texture->resourceStream, true, false);
        BSGraphics_Renderer_LoadUpgradeTextureDataFromStream(&BSGraphics_gRenderer, texture->rendererTexture, &stream);
        Unlink(request);
        texture->flags &= ~16u;
        ReleaseRequest(pending);
    } else {
        request->inputBuffer = heap.Allocate(request->totalLoadSize);
        if (request->inputBuffer) {
            StartStreamingChunks(request);
            Unlink(request);
            *queue.tail = request;
            queue.tail = &request->next;
            *queue.tail = 0;
        }
    }
}
}   // namespace ns_BSTextureStreamer_Manager_HandleUpgradeLoadRequest

// @f4 0x141cb79b0
namespace ns_BSBTreeFile_PGFSEDL_InsertSplit_BSTextureStreamer {
namespace BSResource {
struct FileID {
    uint32_t uiFile, uiExt;
    uint64_t GetFileID() const { return (uint64_t(uiExt) << 32) | uiFile; }
    void SetFileID(uint64_t value) { uiFile = uint32_t(value); uiExt = uint32_t(value >> 32); }
};
struct ID : FileID {
    uint32_t uiDir;
    void Set(const ID& id) { uiDir = id.uiDir; SetFileID(id.GetFileID()); }
};
}

namespace BSGraphics { struct TextureHeader { uint16_t height, width; uint8_t mipCount, format, flags, tileMode; }; }
namespace BSTextureStreamer {
struct TextureDescHeader { BSResource::ID id; uint32_t flags; };
struct ChunkDesc { uint64_t offset; uint32_t packedSize, unpackedSize; uint16_t startMip, endMip; uint32_t alignment; };
template<class H> struct NativeDesc : TextureDescHeader {
    H Info;
    ChunkDesc ChunkA[4];
    BSFixedString StreamName;
    NativeDesc(const NativeDesc&);
};
}

namespace BSBTreeFile {
template<class Entry, class Key, unsigned PageBytes>
struct PGFSEDL {
    enum { Half = (PageBytes - sizeof(uint32_t)) / sizeof(Entry) / 2 };
    struct LeafNode {
        Entry EntryA[2 * Half];
        void SetCount(unsigned count) {
            reinterpret_cast<uint32_t*>(this)[PageBytes / sizeof(uint32_t) - 1] = 0x80000000u | count;
        }
    };
    static void CopyEntries(Entry* dest, const Entry* src, unsigned count) {
        if (count) {
            unsigned bytes = count * unsigned(sizeof(Entry));
            memcpy_s(dest, bytes, src, bytes);
        }
    }
    static void ShiftEntries(Entry* first, unsigned count) {
        if (count) {
            unsigned bytes = count * unsigned(sizeof(Entry));
            memmove_s(first + 1, bytes, first, bytes);
        }
    }
    static void InsertSplit(LeafNode* __restrict dest, LeafNode* __restrict src, const Entry& entry, unsigned pos, Key& split);
};

typedef BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> TextureDesc;
// src: PC_PDB_2019 0x141cb79b0
template<>
void PGFSEDL<TextureDesc, BSResource::ID, 4096>::InsertSplit(LeafNode* __restrict dest, LeafNode* __restrict src, const TextureDesc& entry, unsigned pos, BSResource::ID& split)
{
    if (pos < Half) {
        CopyEntries(dest->EntryA, src->EntryA + Half, Half);
        const unsigned count = Half - pos;
        if (count) {
            size_t bytes = count * unsigned(sizeof(TextureDesc));
            TextureDesc* first = src->EntryA + pos;
            memmove_s(first + 1, bytes, first, bytes);
        }
        new (src->EntryA + pos) TextureDesc(entry);
        src->SetCount(Half + 1);
        dest->SetCount(Half);
        split.Set(src->EntryA[Half].id);
    } else {
        pos -= Half;
        CopyEntries(dest->EntryA, src->EntryA + Half, pos);
        new (dest->EntryA + pos) TextureDesc(entry);
        const unsigned count = Half - pos;
        if (count) {
            size_t bytes = count * unsigned(sizeof(TextureDesc));
            const TextureDesc* first = src->EntryA + (pos + Half);
            memcpy_s(dest->EntryA + (pos + 1), bytes, first, bytes);
        }
        src->SetCount(Half);
        dest->SetCount(Half + 1);
        split.Set(src->EntryA[Half - 1].id);
    }
}
}
}   // namespace ns_BSBTreeFile_PGFSEDL_InsertSplit_BSTextureStreamer

// @f4 0x141cb7c50
namespace ns_BSTextureStreamer_Manager_LoadChunks_BSTextureStreamer {
class BSEventFlag;
class NiTexture;
namespace BSSystemFileStreamer
{
BSEventFlag *GetThreadEventFlag();
}
namespace BSGraphics
{
struct TextureHeader;
}
extern __declspec(thread) unsigned etMemContextS_2;

namespace BSResource
{
struct FileID
{
    unsigned uiFile;
    unsigned uiExt;
};
struct ID : FileID
{
    unsigned uiDir;
};

enum ErrorCode
{
    kNone,
    kNotFound,
    kInvalidPath,
    kFileError
};

class StreamBase
{
  public:
    virtual ~StreamBase();
    unsigned uiTotalSize;
    unsigned uiFlags;

    __forceinline unsigned changeRef(int amount)
    {
        unsigned prev, next, value = uiFlags;
        do
        {
            prev = value;
            next = prev + amount;
            value = _InterlockedCompareExchange(reinterpret_cast<long *>(&uiFlags), next, prev);
        } while (value != prev);
        return next >> 12;
    }
};
class Stream : public StreamBase
{
};

struct StreamPtr
{
    Stream *pPtr;
    StreamPtr() : pPtr(0)
    {
    }
    ~StreamPtr()
    {
        Stream *ptr = pPtr;
        if (ptr && !ptr->changeRef(-4096))
            delete ptr;
    }
    __forceinline StreamPtr &operator=(const StreamPtr &rhs)
    {
        Stream *old = pPtr;
        if (rhs.pPtr != pPtr)
        {
            pPtr = rhs.pPtr;
            if (pPtr)
                pPtr->changeRef(4096);
            if (old && !old->changeRef(-4096))
                delete old;
        }
        return *this;
    }
    __forceinline StreamPtr &operator=(Stream *other)
    {
        Stream *previous = pPtr;
        if (other != previous)
        {
            if (other)
                other->changeRef(4096);
            pPtr = other;
            if (previous && !previous->changeRef(-4096))
                delete previous;
        }
        return *this;
    }
};
}

namespace BSTextureIndex
{
template <class Pager, class Header> struct Index
{
    uint64_t NameTable[4];
    BSTArray<BSResource::StreamPtr, BSTArrayHeapAllocator> DataFileA;
    __forceinline bool GetDataFile(unsigned index, BSResource::StreamPtr &out) const
    {
        bool found = index < DataFileA.size;
        if (found)
            out = static_cast<BSResource::StreamPtr *>(DataFileA.data)[index];
        return found;
    }
};
}

namespace BSBTreeFile
{
class MemoryPager
{
    unsigned uiPageSize;
};
}

namespace BSTextureStreamer
{
class Pager : public BSBTreeFile::MemoryPager
{
};

struct Context
{
    unsigned previous;
    Context() : previous(etMemContextS_2)
    {
        etMemContextS_2 = 42;
    }
    ~Context()
    {
        etMemContextS_2 = previous;
    }
};
struct ReadGuard
{
    BSReadWriteLock *lock;
    ReadGuard(BSReadWriteLock *p) : lock(p)
    {
        lock->LockForRead();
    }
    ~ReadGuard()
    {
        if (lock)
            lock->UnlockRead();
    }
};
struct ChunkDesc;
struct PreloadState;
struct TextureDescHeader
{
    BSResource::ID ID;
    unsigned char ucDataFileIndex, ucChunkCount;
    unsigned short usChunkOffset;
};
template <class T> struct NativeDesc : TextureDescHeader
{
    const ChunkDesc *GetChunks() const
    {
        return reinterpret_cast<const ChunkDesc *>(reinterpret_cast<const char *>(this) + usChunkOffset);
    }
};
struct ReadState
{
    void *pBuffers[2];
    BSResource::StreamPtr spStream;
    char *pCurrentOut;
    uint64_t uiPos;
    volatile unsigned uiTags[2];
    unsigned uiTagVals[2], uiBufferSize, uiRemainFetch, uiRemainIn, uiUncompSize;
    unsigned uiWhichFetch, uiWhichWait, uiToFetch, uiChunkRemain, uiChunkToFetch, uiFetchingChunk, uiPriority;
};

class StreamDetailI
{
  public:
    virtual ~StreamDetailI();
    virtual void SetAllocators(void *(*)(void *, unsigned, unsigned), void (*)(void *, void *));
    virtual void SetTotalOut(unsigned);
    virtual void SetAvailableOut(unsigned);
    virtual void SetAvailableOut(void *, unsigned);
    virtual bool InputAvailable();
    virtual bool OutputAvailable();
    virtual bool InitStream();
    virtual void Uninitialize();
    bool isSoftware;
    StreamDetailI() : isSoftware(true)
    {
    }
};
class zlibStreamDetail : public StreamDetailI
{
    uint64_t zlibStream[11];
};
struct Stream
{
    StreamDetailI *pStreamDetail;
    const ChunkDesc *pChunkA;
    const unsigned *puiUncompressedSizesA;
    PreloadState *pPreload;
    ReadState *pRead;
    BSEventFlag *pEventFlag;
    void *pShadowBuffer;
    struct ShadowState
    {
        unsigned uiShadowBufferSize, uiShadowAvail;
    } shadow;
    struct ChunkState
    {
        unsigned uiChunkCount, uiCurrentChunk;
    } chunks;
    unsigned uiCurrentMip, uiFirstAvailChunk, uiLastAvailChunk;

    Stream(BSEventFlag *flag)
        : pStreamDetail(0), pChunkA(0), puiUncompressedSizesA(0), pPreload(0), pRead(0), pEventFlag(flag),
          pShadowBuffer(0)
    {
        // Q14: The shadow and chunk counters each start as a single zeroed pair.
        const uint64_t empty = 0;
        memcpy(&shadow, &empty, sizeof(shadow));
        memcpy(&chunks, &empty, sizeof(chunks));
        uiCurrentMip = 0;
        uiFirstAvailChunk = 0;
        uiLastAvailChunk = 0;
    }
};

struct TextureLoader
{
    struct Methods
    {
        void *preceding[28];
        bool (*ReadTexture)(TextureLoader *, NiTexture *, Stream &);
        void *upgrade;
        bool (*ReadArraySlice)(TextureLoader *, NiTexture *, Stream &, unsigned);
    } *methods;
};
extern TextureLoader *IRendererResourceManager_pInstance;

class Manager
{
    char threadAndQueues[626096];
    BSReadWriteLock StreamArrayLock;
    Pager Pg;
    BSTextureIndex::Index<Pager, BSGraphics::TextureHeader> Tr;

  public:
    static void *zscrapAllocate(void *, unsigned, unsigned);
    static void zscrapDeallocate(void *, void *);
    BSResource::ErrorCode LoadChunks(NiTexture *, const NativeDesc<BSGraphics::TextureHeader> &,
                                     const unsigned *, unsigned, unsigned, unsigned, unsigned, bool,
                                     unsigned);
};

// src: PC_PDB_2019 0x141cb7c50
BSResource::ErrorCode Manager::LoadChunks(NiTexture *apTexure,
                                          const NativeDesc<BSGraphics::TextureHeader> &arDesc,
                                          const unsigned *apuiUncompressedSizesA, unsigned auiChunkCount,
                                          unsigned auiDataFileIndex, unsigned auiFirstChunk,
                                          unsigned auiLastChunk, bool abArray, unsigned auiSlice)
{
    BSResource::ErrorCode result;
    if (auiChunkCount)
    {
        BSResource::StreamPtr file;
        ReadGuard guard(&StreamArrayLock);
        if (Tr.GetDataFile(auiDataFileIndex, file))
        {
            ReadState rdst;
            Stream stream(BSSystemFileStreamer::GetThreadEventFlag());
            const unsigned bufferSize = 65536;
            MemoryManager::AutoScrapBuffer buffer(4 * bufferSize + sizeof(zlibStreamDetail), 8);
            char *data = static_cast<char *>(buffer.pPtr);
            StreamDetailI *detail = new (data + 4 * bufferSize) zlibStreamDetail;
            stream.pStreamDetail = detail;
            stream.pStreamDetail->SetAllocators(zscrapAllocate, zscrapDeallocate);
            if (stream.pStreamDetail->InitStream())
            {
                stream.pStreamDetail->SetTotalOut(0);
                stream.pChunkA = arDesc.GetChunks();
                stream.puiUncompressedSizesA = apuiUncompressedSizesA;
                stream.pPreload = 0;
                stream.pRead = &rdst;
                stream.pShadowBuffer = static_cast<char *>(buffer.pPtr) + 2 * bufferSize;
                stream.shadow.uiShadowBufferSize = 2 * bufferSize;
                stream.shadow.uiShadowAvail = 0;
                stream.chunks.uiChunkCount = auiChunkCount;
                stream.uiFirstAvailChunk = auiFirstChunk;
                stream.uiLastAvailChunk = auiLastChunk;
                rdst.pBuffers[0] = buffer.pPtr;
                rdst.pBuffers[1] = static_cast<char *>(buffer.pPtr) + bufferSize;
                rdst.spStream = file.pPtr;
                rdst.uiBufferSize = bufferSize;
                rdst.uiPriority = 0;
                Context context;
                TextureLoader *loader = IRendererResourceManager_pInstance;
                bool success = abArray ? loader->methods->ReadArraySlice(loader, apTexure, stream, auiSlice)
                                       : loader->methods->ReadTexture(loader, apTexure, stream);
                result = success ? BSResource::kNone : BSResource::kFileError;
                stream.pStreamDetail->Uninitialize();
            }
            else
            {
                result = BSResource::kFileError;
            }
            detail->~StreamDetailI();
        }
        else
        {
            result = BSResource::kNotFound;
        }
    }
    else
    {
        result = BSResource::kNone;
    }
    return result;
}
}
}   // namespace ns_BSTextureStreamer_Manager_LoadChunks_BSTextureStreamer

// @f4 0x141cb99e0
namespace ns_BSTextureStreamer_Manager_RequestPrefetch_BSTextureStreamer {
// src: PDB 1.10.155 (the read-lock policy: its two static members)
template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

// src: PC_PDB_2019 (BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>; the policy's Acquire and
// Release go through the stream's own reference count)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr) { apPtr->IncRef(); }
    static void Release(T* apPtr)
    {
        if (apPtr->DecRef() == 0)
            delete apPtr;
    }
};

template <class T, template <class> class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pOld = pPtr;
        if (arOther.pPtr != pOld)
        {
            pPtr = arOther.pPtr;
            if (pPtr)
                RefManager<T>::Acquire(pPtr);
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager<T>::Release(pPtr);
    }

    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSResource
{
    enum ErrorCode
    {
        RE_NONE = 0,
        RE_UNSUPPORTED = 8  // src: reasoned name (the code PrefetchAt returns for a stream flagged in bit 0)
    };

    // src: PDB 1.10.155 (BSResource::ID: file, extension and directory hashes)
    struct ID
    {
        unsigned int uiFile;
        unsigned int uiExt;
        unsigned int uiDir;
    };

    struct Info;

    // src: reasoned names (the stream keeps its reference count in the upper 20 bits of its flags word, as in the
    // verified IncRef of 0x141b93840)
    class StreamBase
    {
    public:
        virtual ~StreamBase();
        virtual ErrorCode DoOpen() = 0;
        virtual void DoClose() = 0;
        virtual unsigned __int64 DoGetKey() const;
        virtual ErrorCode DoGetInfo(Info& arInfo);

        void IncRef()
        {
            unsigned int uiExpected = uiFlags;
            unsigned int uiOld;
            do
            {
                uiOld = uiExpected;
                uiExpected = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiOld + 0x1000, uiOld);
            } while (uiExpected != uiOld);
        }

        unsigned int DecRef()
        {
            unsigned int uiExpected = uiFlags;
            unsigned int uiOld;
            unsigned int uiNew;
            do
            {
                uiOld = uiExpected;
                uiNew = uiOld - 0x1000;
                uiExpected = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiNew, uiOld);
            } while (uiExpected != uiOld);
            return uiNew & 0xFFFFF000;
        }

        unsigned int uiTotalSize;
        unsigned int uiFlags;
    };

    class Stream : public StreamBase
    {
    public:
        virtual void DoClone(BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arspClone) const;
        virtual ErrorCode DoRead(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& aruiRead) const;
        virtual ErrorCode DoReadAt(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64& aruiRead) const;
        virtual ErrorCode DoWrite(const void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& aruiWritten) const;
        virtual ErrorCode DoSeek(__int64 aiOffset, int aeWhence, unsigned __int64& aruiPos) const;
        virtual ErrorCode DoSetEndOfStream();
        virtual ErrorCode DoPrefetchAt(unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned int auiPriority) const;

        ErrorCode PrefetchAt(unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned int auiPriority) const
        {
            if (uiFlags & 1)
                return RE_UNSUPPORTED;
            return DoPrefetchAt(auiBytes, auiPos, auiPriority);
        }
    };
}

namespace BSGraphics
{
    // src: reasoned layout (8 bytes: NativeDesc<TextureHeader> puts ChunkA at +0x18; its members are not used here)
    struct TextureHeader
    {
        unsigned __int64 uiData;
    };
}

namespace BSTextureStreamer
{
    // src: PC_PDB_2019 (TextureDescHeader, the base of NativeDesc); PDB 1.10.155 (its member names)
    struct TextureDescHeader
    {
        BSResource::ID ID;
        unsigned char ucDataFileIndex;
        unsigned char ucChunkCount;
        unsigned short usChunkOffset;
    };

    // src: PC_PDB_2019 (ChunkDesc, 24 bytes: ChunkA is ChunkDesc[4], 96 bytes); PDB 1.10.155 (its member names)
    struct ChunkDesc
    {
        unsigned __int64 uiDataFileOffset;
        unsigned int uiSize;
        unsigned int uiUncompressedSize;
        unsigned short usMipFirst;
        unsigned short usMipLast;
        unsigned int uiPadding;
    };

    // src: PC_PDB_2019 (NativeDesc<TextureHeader>: Info +0x10, ChunkA +0x18, StreamName +0x78)
    template <class T>
    struct NativeDesc : public TextureDescHeader
    {
        T Info;
        ChunkDesc ChunkA[4];
        BSFixedString StreamName;
    };

    // src: PC_PDB_2019 (Manager::Pg at +0x98db8, 8 bytes before Tr; members not used here)
    struct Pager
    {
        void* pUnknown;
    };
}

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>: the kit's allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

namespace BSTextureIndex
{
    // src: reasoned layout (only the data-file array at +0x20 is used here)
    template <class TPager, class THeader>
    class Index
    {
    public:
        char pad00[0x20];
        BSTArray<BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> > DataFileA;
    };
}

namespace BSTextureStreamer
{
    // src: PC_PDB_2019 (BSTextureStreamer::Manager: StreamArrayLock +0x98db0, Pg +0x98db8, Tr +0x98dc0; the bases and the
    // request queues before them are left as one gap)
    class Manager
    {
    public:
        bool RequestPrefetch(const NativeDesc<BSGraphics::TextureHeader>& arDesc, unsigned int auiMinLOD, unsigned int auiPriority);

        char pad00[0x98db0];
        BSReadWriteLock StreamArrayLock;
        Pager Pg;
        BSTextureIndex::Index<Pager, BSGraphics::TextureHeader> Tr;
    };
}

// src: PC_PDB_2019 0x141cb99e0
bool BSTextureStreamer::Manager::RequestPrefetch(const NativeDesc<BSGraphics::TextureHeader>& arDesc, unsigned int auiMinLOD, unsigned int auiPriority)
{
    unsigned __int64 uiOffset = 0;
    unsigned int uiSize = 0;
    unsigned int uiChunk = 0;
    const unsigned int uiChunkCount = arDesc.ucChunkCount;
    while (arDesc.ChunkA[uiChunk].usMipLast < auiMinLOD && uiChunk < uiChunkCount)
        ++uiChunk;
    if (uiChunk < uiChunkCount)
    {
        uiOffset = arDesc.ChunkA[uiChunk].uiDataFileOffset;
        uiSize = arDesc.ChunkA[uiChunk].uiSize;
        for (++uiChunk; uiChunk < uiChunkCount; ++uiChunk)
            uiSize += arDesc.ChunkA[uiChunk].uiSize;
    }

    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLock(StreamArrayLock);
    // Q14: one bool tested twice (copy, then call): the game materializes the index test once (setb) and branches on it;
    // a single if block folds the bool and leaves 5 rows, and an inline out-parameter lookup helper 1 (the sum's lea order)
    bool bValid = arDesc.ucDataFileIndex < Tr.DataFileA.QSize();
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
    if (bValid)
        spStream = Tr.DataFileA[arDesc.ucDataFileIndex];
    if (bValid)
        spStream->PrefetchAt(uiSize, uiOffset, auiPriority);
    return true;
}
}   // namespace ns_BSTextureStreamer_Manager_RequestPrefetch_BSTextureStreamer

// @f4 0x141cb9b80
namespace ns_BSTextureStreamer_Manager_RequestPrefetch_BSResource_ID_u_int_u_int {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    const char* pString;
};

namespace BSResource
{
    struct FileID
    {
        uint32_t uiFile;  // 0x0
        uint32_t uiExt;   // 0x4
    };

    struct ID : FileID
    {
        uint32_t uiDir;   // 0x8
    };
}

namespace BSGraphics
{
    struct TextureHeader
    {
        TextureHeader() : uiData(0) {}
        uint64_t uiData;  // 0x0
    };
}

namespace BSTextureStreamer
{
    struct TextureDescHeader
    {
        TextureDescHeader() { memset(this, 0, sizeof(*this)); }
        ~TextureDescHeader() {}

        uint32_t uiField0;      // 0x0
        uint32_t uiField4;      // 0x4
        uint32_t uiField8;      // 0x8
        uint8_t ucFlags;        // 0xc
        uint8_t ucChunkCount;   // 0xd
        uint16_t usChunkOffset; // 0xe
    };

    struct ChunkDesc
    {
        ChunkDesc() : uiOffset(0), uiPacked(0), uiUnpacked(0), usMipFirst(0), usMipLast(0) {}
        ~ChunkDesc() {}

        uint64_t uiOffset;    // 0x0
        uint32_t uiPacked;    // 0x8
        uint32_t uiUnpacked;  // 0xc
        uint16_t usMipFirst;  // 0x10
        uint16_t usMipLast;   // 0x12
    };

    template <class T>
    struct NativeDesc : TextureDescHeader
    {
        NativeDesc() { usChunkOffset = offsetof(NativeDesc, Chunks); }

        T Header;                 // 0x10
        ChunkDesc Chunks[4];      // 0x18
        BSFixedString StreamName; // 0x78
    };

    class Manager
    {
    public:
        bool GetDesc(const BSResource::ID& arID, NativeDesc<BSGraphics::TextureHeader>& arDesc);
        bool RequestPrefetch(const NativeDesc<BSGraphics::TextureHeader>& arDesc, unsigned int auiMinLOD, unsigned int auiPriority);
        bool RequestPrefetch(const BSResource::ID& arID, unsigned int auiMinLOD, unsigned int auiPriority);
    };

    // src: PC_PDB_2019 0x141cb9b80
    bool Manager::RequestPrefetch(const BSResource::ID& arID, unsigned int auiMinLOD, unsigned int auiPriority)
    {
        NativeDesc<BSGraphics::TextureHeader> desc;
        bool bResult = GetDesc(arID, desc);
        if (bResult)
            bResult = RequestPrefetch(desc, auiMinLOD, auiPriority);
        return bResult;
    }
}
}   // namespace ns_BSTextureStreamer_Manager_RequestPrefetch_BSResource_ID_u_int_u_int

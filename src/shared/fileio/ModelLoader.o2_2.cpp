// Functions of shared/fileio/ModelLoader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <Windows.h>
#include <stdint.h>

// @f4 0x1400e3270
namespace ns_QueuedAnimationObject_ctor {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x58];
	void** pVtable60;
	char pad68[0x70];
	unsigned __int64 ud8;
};

extern void* QueuedAnimationObject_vftable[];
extern void* QueuedAnimationObject_vftable_2[];
void QueuedModel_ctor(Object*, unsigned int);

Object* QueuedAnimationObject_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	QueuedModel_ctor(apThis, (unsigned int)auiArg2);
	apThis->ud8 = auiArg1;
	apThis->pVtable = QueuedAnimationObject_vftable;
	apThis->pVtable60 = QueuedAnimationObject_vftable_2;
	return apThis;
}
}   // namespace ns_QueuedAnimationObject_ctor

// @f4 0x1400e32c0
namespace ns_QueuedAnimationObject_GetDescription {
class QueuedAnimationResource {
public:
    virtual void UnusedSlot0();
    virtual void UnusedSlot1();
    virtual void UnusedSlot2();
    virtual void UnusedSlot3();
    virtual void UnusedSlot4();
    virtual void UnusedSlot5();
    virtual void UnusedSlot6();
    virtual const char* Name() const;
};

struct QueuedAnimationObject {
    char reserved[0xD8];
    QueuedAnimationResource* resource;
};

extern const char string_34[];
int BSsprintf_char_u_int64_char(char* buffer, size_t capacity, const char* format, ...);

bool QueuedAnimationObject_GetDescription(QueuedAnimationObject* animation, char* buffer, unsigned int capacity) {
    const char* name = animation->resource->Name();
    BSsprintf_char_u_int64_char(buffer, capacity, string_34, name);
    return true;
}
}   // namespace ns_QueuedAnimationObject_GetDescription

// @f4 0x1400e3310
namespace ns_QueuedAnimationObject_QueueModels {
extern __declspec(thread) uint32_t ModelLoader_uiTextureLoadLevel;

struct Query
{
    char pad[0x30];
    void* handler;
};

struct Source
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual Query* GetQuery();    // 0x48
};

struct Params
{
    uint32_t zeroLo;
    uint32_t zeroHi;
    uint8_t f0 : 1;
    uint8_t f1 : 1;
    uint8_t f2 : 1;
    uint8_t f3 : 1;
    uint8_t f4 : 1;
    uint8_t f5 : 1;
};

struct Queued
{
    char pad[0xc0];
    uint32_t count;
    char padc4[0xc];
    uint32_t last;
    char padd4[4];
    Source* source;

    void QueuedAnimationObject_QueueModels();
};

void TESModel_QueueChildData(Source* source, Queued* self, uint32_t tls);
void TESModelDB_TESQueuedHandles_AddRequest_TESModel_BSModelDB_DBTraits_ArgsType(Queued* self, Source* source, Params* params);

void Queued::QueuedAnimationObject_QueueModels()
{
    TESModel_QueueChildData(source, this, ModelLoader_uiTextureLoadLevel);
    Params params;
    params.zeroLo = params.zeroHi = 0;
    params.f0 = 1;
    params.f1 = 0;
    params.f2 = 1;
    params.f3 = 1;
    params.f4 = 0;
    params.f5 = 1;
    Query* query = source->GetQuery();
    if (query && query->handler)
        params.f5 = 0;
    uint32_t saved = count;
    TESModelDB_TESQueuedHandles_AddRequest_TESModel_BSModelDB_DBTraits_ArgsType(this, source, &params);
    if (saved < count)
        last = saved;
}
}   // namespace ns_QueuedAnimationObject_QueueModels

// @f4 0x1400e33c0
namespace ns_QueuedAnimationObject_DoOnCollectionFinished {
extern void* pIOManager_2;
extern void IOManager_AddPostProcessTask(void* manager, void* task);
// src: RTTI for QueuedAnimationObject, reasoned dispatch of a task without a dependency.
void DispatchUnlinkedAnimationTask(void* task)
{
    const uint8_t* data = static_cast<const uint8_t*>(task);
    if (!*reinterpret_cast<void* const*>(data + 0x48) &&
        *reinterpret_cast<const uint32_t*>(data + 0x34) != 6) {
        IOManager_AddPostProcessTask(pIOManager_2, task);
    }
}
}   // namespace ns_QueuedAnimationObject_DoOnCollectionFinished

// @f4 0x1400e33f0
namespace ns_QueuedAnimationObject_DoAttach {
extern void* TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueAttachAnimationObject(void*, void*);

void QueuedAnimationObject_DoAttach(void* apArg1)
{
    TaskQueueInterface_QueueAttachAnimationObject(TaskQueueInterface_pInstance, apArg1);
}
}   // namespace ns_QueuedAnimationObject_DoAttach

// @f4 0x1400e3410
namespace ns_BackgroundProcessThread_ctor {
// src: PC_PDB_2019 0x1400e3410
// BackgroundProcessThread::BackgroundProcessThread

extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* lpEventAttributes,
                                                              int bManualReset,
                                                              int bInitialState,
                                                              const char* lpName);
extern __declspec(thread) volatile int etMemContextS_2;

class BSTaskThread
{
public:
    BSTaskThread();
    virtual void MovementAgentNullTracker_ctor();
};

namespace IOManager
{
    class ProcessQueue
    {
    public:
        ProcessQueue();

        unsigned char m_pad[0x1280];
    };
}

class BackgroundProcessThread : public BSTaskThread
{
public:
    BackgroundProcessThread();
    virtual void BSTArray_IMovementHandlerAgent_BSTArrayHeapAllocator_ctor();

    unsigned char m_pad08[0xF8];      // +0x0008
    IOManager::ProcessQueue m_kQueue; // +0x0100
    void* m_hEvent;                   // +0x1380
    unsigned int m_uiState;           // +0x1388
};

BackgroundProcessThread::BackgroundProcessThread()
    : BSTaskThread()
    , m_kQueue()
{
    m_hEvent = CreateEventA(0, 0, 1, 0);
    m_uiState = 0;

    etMemContextS_2 = etMemContextS_2;
}
}   // namespace ns_BackgroundProcessThread_ctor

// @f4 0x1400e3490
namespace ns_BackgroundProcessThread_dtor {
extern void* BackgroundProcessThread_vftable;
extern "C" __declspec(thread) volatile int etMemContextS_2;
extern "C" void (*imp_CloseHandle)(void*);

extern "C" void BSTaskThread_SignalTask();
extern "C" void BSTaskThread_dtor(void* p);
extern "C" void BSThread_Close(void* p);
extern "C" void IOManager_ProcessQueue_dtor(void* queue);

class BackgroundProcessThread
{
public:
    virtual ~BackgroundProcessThread();

private:
    uint8_t pad08[0x88];
    bool field90;
    uint8_t pad91[0x36f];
    void* field400;
    uint8_t pad408[0xf78];
    void* field1380;
};

// src: PC_PDB_2019 0x1400e3490
BackgroundProcessThread::~BackgroundProcessThread()
{
    *(void**)this = &BackgroundProcessThread_vftable;
    field90 = true;
    BSTaskThread_SignalTask();
    BSThread_Close(this);
    etMemContextS_2 = etMemContextS_2;
    imp_CloseHandle(field1380);
    IOManager_ProcessQueue_dtor((uint8_t*)this + 0x100);
    BSTaskThread_dtor(this);
}
}   // namespace ns_BackgroundProcessThread_dtor

// @f4 0x1400e3710
namespace ns_BackgroundProcessThread_Pause {
struct Widget
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    int unk40;
};

extern int (*imp_GetCurrentThreadId)();
extern void (*imp_WaitForSingleObjectEx)(void* target, int index, int value);

void BSTaskThread_SignalTask(void* self);

void BackgroundProcessThread_Pause(Widget* self)
{
    int saved = self->unk40;
    if (saved != imp_GetCurrentThreadId())
    {
        BSTaskThread_SignalTask(self);
        imp_WaitForSingleObjectEx(*(void**)((char*)self + 0x1380), -1, 0);
    }
}
}   // namespace ns_BackgroundProcessThread_Pause

// @f4 0x1400e3760
namespace ns_BackgroundProcessThread_Resume {
extern "C" {
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
__declspec(dllimport) int __stdcall SetEvent(void* eventHandle);
void BSTaskThread_SignalTask(void* object);
}

// src: reasoned name from the owning thread check and event signal.
void SignalEventFromOtherThread(void* object)
{
    const unsigned char* bytes = static_cast<const unsigned char*>(object);
    const uint32_t owningThread = *reinterpret_cast<const uint32_t*>(bytes + 0x40);
    if (owningThread != GetCurrentThreadId()) {
        BSTaskThread_SignalTask(object);
        SetEvent(*reinterpret_cast<void* const*>(bytes + 0x1380));
    }
}
}   // namespace ns_BackgroundProcessThread_Resume

// @f4 0x1400e37a0
namespace ns_BackgroundProcessThread_AddTask {
// BackgroundProcessThread_AddTask: runs IOManager_ProcessQueue_Push on its part at +0x100, then BSTaskThread_SignalTask on itself.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void IOManager_ProcessQueue_Push();
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    Inner part;  // 100

    void BSTaskThread_SignalTask();
    void BackgroundProcessThread_AddTask();
};

void Object::BackgroundProcessThread_AddTask()
{
    part.IOManager_ProcessQueue_Push();
    BSTaskThread_SignalTask();
}
}   // namespace ns_BackgroundProcessThread_AddTask

// @f4 0x1400e3810
namespace ns_BackgroundProcessThread_TestPause {
// src: reasoned — polls the object's wait handle without blocking.
bool TryWaitForObjectHandle(const void* object)
{
    HANDLE handle = *reinterpret_cast<HANDLE const*>(static_cast<const uint8_t*>(object) + 0x1380);
    return WaitForSingleObject(handle, 0) == WAIT_OBJECT_0;
}
}   // namespace ns_BackgroundProcessThread_TestPause

// @f4 0x1400e3a00
namespace ns_ModelLoader_dtor {
class ModelLoader;
class NiBinaryStream;
namespace BSModelDB { void OutputCache(NiBinaryStream *, unsigned int); }
void ModelLoader_dtor(uint8_t *self);
class ModelLoader {
public:
    void Shutdown();
};

extern uint64_t BSTSingletonSDMBase_pinstanceS_14;
extern int uiLoaderShutdown;
extern __declspec(thread) uint32_t etMemContextS_2;

void BSTScatterTableBase_dtor_ModelLoader(uint8_t *);

void IOManager_ProcessQueue_dtor(uint8_t *);

void ModelLoader_dtor(uint8_t *self)
{
    struct { uint32_t v; } w_v1;
    uint64_t *v2;

    w_v1.v = etMemContextS_2;
    etMemContextS_2 = 0x56;
    BSModelDB::OutputCache((NiBinaryStream *)((uint8_t *)0x0), 2);
    if (uiLoaderShutdown == 0) {
        ((ModelLoader *)(self))->Shutdown();
    }
    v2 = *(uint64_t **)(self + 0x1300);
    if (v2 != (uint64_t *)0x0) {
        (*(void (**)(uint64_t *, uint64_t))*v2)(v2,1);
    }
    etMemContextS_2 = w_v1.v;
    IOManager_ProcessQueue_dtor((uint8_t *)(self + 0x80));
    BSTScatterTableBase_dtor_ModelLoader ((uint8_t *)(self + 0x40));
    BSTScatterTableBase_dtor_ModelLoader ((uint8_t *)(self + 0x10));
    BSTSingletonSDMBase_pinstanceS_14 = 0;
    return;
}
}   // namespace ns_ModelLoader_dtor

// @f4 0x1400e3ab0
namespace ns_ModelLoader_BoundObjectInfo_ctor {
// The object reached through the extra field.
struct Sub
{
    unsigned char pad10[0x10];
    uint32_t flags;           // 0x10
    unsigned char pad14[6];
    uint8_t type;             // 0x1a
};

// The second input.
struct B
{
    unsigned char padE0[0xe0];
    Sub* extra;               // 0xe0
};

// The first input.
struct A;

// The result.
struct Result
{
    void* field0;             // 0x00
    int32_t field8;           // 0x08
};

static __forceinline bool TestFlag(Sub* sub)
{
    uint8_t bit = (uint8_t)(sub->flags >> 6);
    return (bit & 1) != 0;
}

extern "C" void* GetModelForBoundObject(A* a, B* b, uint8_t c);
extern "C" bool TESObjectREFR_GetVisibleDistant(B* b);
extern "C" bool TESObjectREFR_IsMarker(B* b);
extern "C" int32_t TES_GetLODMult(A* a);

// Classifies the inputs and stores the result.
extern "C" Result* ModelLoader_BoundObjectInfo_ctor(Result* out, A* a, B* b, uint8_t c)
{
    out->field0 = GetModelForBoundObject(a, b, c);

    if (b != 0 &&
        (TESObjectREFR_GetVisibleDistant(b) || TESObjectREFR_IsMarker(b) ||
         (b->extra != 0 && b->extra->type == 0x1b && TestFlag(b->extra))))
    {
        out->field8 = 6;
    }
    else
    {
        out->field8 = TES_GetLODMult(a);
    }

    return out;
}
}   // namespace ns_ModelLoader_BoundObjectInfo_ctor

// @f4 0x1400e3b60
namespace ns_ModelLoader_OutputModelMapContents {
void BSModelDB_OutputCache(void*, int, int);

void ModelLoader_OutputModelMapContents(void* apArg1, void* apArg2, int apArg3)
{
    BSModelDB_OutputCache(apArg2, apArg3, apArg3);
}
}   // namespace ns_ModelLoader_OutputModelMapContents

// @f4 0x1400e9100
namespace ns_BSResource_REntryCache_TryRelease_ModelLoader_2 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

template <class T>
class BSTAtomicValue
{
public:
    T CAS(T aNewValue, T aCompareValue)
    {
        return _InterlockedCompareExchange((long*)&Value, aNewValue, aCompareValue);
    }
    void AtomicSet(T aValue) { _InterlockedExchange((long*)&Value, aValue); }

    T Value;
};

class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}
    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

extern unsigned char BSResource_REntryCache_deadbeef_9[4];

namespace BGSCombinedCellGeometryDB
{
    namespace ModelDB
    {
        struct DBTraits;
        struct StorageType;
    }
}

namespace BSResource
{
    enum ResourceState
    {
        RS_NON_EXISTENT = 0,
        RS_SEARCHING = 0x10000000,
        RS_LOADING = 0x20000000,
        RS_AVAILABLE = 0x30000000,
        RS_RELEASING = 0x40000000,
        RS_FAILED = 0x50000000,
        RS_NOT_SEEN = 0x60000000,
        RS_DESTROYING = 0x70000000,
        RS_MASK = 0x70000000
    };

    enum EntryCacheTryReleaseResult
    {
        ECTRR_SUCCESS = 0,
        ECTRR_NO_LOCK = 1,
        ECTRR_NO_RELEASE = 2,
        ECTRR_NOT_FOUND = 3
    };

    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    struct EntryBase
    {
        unsigned int CASCtrl(unsigned int auiNewValue, unsigned int auiCompareValue)
        {
            return Ctrl.CAS(auiNewValue, auiCompareValue);
        }
        const ID& QNameID() const { return NameID; }

        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;
        uint8_t unknown010[0x8];
    };

    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        const T& QData() const { return Data; }

        Entry* pNext;
        T Data;
        unsigned int UserFlags;
    };

    struct DAP;

    template <class Traits>
    class EntryDB;

    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class Args, class Policy, unsigned int Count>
    struct EntryCacheTraits;

    template <class Traits>
    class REntryCache;

    typedef Entry<BGSCombinedCellGeometryDB::ModelDB::StorageType*,
                  EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs>
        ModelEntry;

    typedef EntryCacheTraits<BGSCombinedCellGeometryDB::ModelDB::StorageType*,
                             EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs,
                             DAP, 64>
        ModelCacheTraits;

    template <>
    class REntryCache<ModelCacheTraits>
    {
    public:
        static const unsigned int WRITE_MARK = 0x80000000;

        template <class IsReleasable>
        EntryCacheTryReleaseResult BSResource_REntryCache_TryRelease_ModelLoader(ModelEntry* apEntry, IsReleasable& arIsReleasable, bool abWaitLock);

    private:
        static ModelEntry* QTombstone()
        {
            return reinterpret_cast<ModelEntry*>(BSResource_REntryCache_deadbeef_9);
        }
        void ReleaseWriteCtrl()
        {
            _mm_mfence();
            Ctrl.AtomicSet(0);
        }

        BSTAtomicValue<volatile unsigned int> Ctrl;
        ModelEntry** ppTable;
        unsigned int TableSize;
        unsigned int TombstoneCount;
        unsigned int Active;
        unsigned int MaxActive;
        unsigned int Misses;
        uint8_t unknown024[0x5C];
    };

    typedef REntryCache<ModelCacheTraits> ModelCache;

    typedef bool ModelIsReleasable(const ID& arID, BGSCombinedCellGeometryDB::ModelDB::StorageType* const& arData);
}

namespace BSResource
{
    template <>
    EntryCacheTryReleaseResult ModelCache::BSResource_REntryCache_TryRelease_ModelLoader<ModelIsReleasable>(ModelEntry* apEntry,
                                                                              ModelIsReleasable& arIsReleasable,
                                                                              bool abWaitLock)
    {
        EntryCacheTryReleaseResult result = ECTRR_NO_LOCK;
        BSSafeSleep sleeper;
        bool retry = abWaitLock;
        do
        {
            if (Ctrl.CAS(WRITE_MARK, 0) == 0)
            {
                _mm_mfence();
                result = ECTRR_NO_RELEASE;
                if (arIsReleasable(apEntry->QNameID(), apEntry->QData()) && apEntry->CASCtrl(RS_DESTROYING, RS_RELEASING) == RS_RELEASING)
                {
                    unsigned int count = TableSize;
                    unsigned int mask = TableSize - 1;
                    unsigned int index = apEntry->QNameID().uiFile & mask;
                    result = ECTRR_NOT_FOUND;
                    do
                    {
                        ModelEntry* pEntry = ppTable[index];
                        if (pEntry == apEntry)
                        {
                            ppTable[index] = QTombstone();
                            ++TombstoneCount;
                            --Active;
                            result = ECTRR_SUCCESS;
                            break;
                        }
                        if (!pEntry)
                            count = 1;
                        else
                            index = (index * 5 + 1) & mask;
                    } while (--count != 0);
                }
                ReleaseWriteCtrl();
                retry = false;
            }
            else if (retry)
            {
                sleeper.Sleep();
            }
        } while (retry);
        return result;
    }
}
}   // namespace ns_BSResource_REntryCache_TryRelease_ModelLoader_2

// @f4 0x1400e9220
namespace ns_BSResource_REntryCache_TryRelease_ModelLoader_3 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

template <class T>
class BSTAtomicValue
{
public:
    T CAS(T aNewValue, T aCompareValue)
    {
        return _InterlockedCompareExchange((long*)&Value, aNewValue, aCompareValue);
    }
    void AtomicSet(T aValue) { _InterlockedExchange((long*)&Value, aValue); }

    T Value;
};

class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}
    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

extern unsigned char BSResource_REntryCache_deadbeef_8[4];

namespace BSFaceGenDB
{
    namespace FG
    {
        struct CoordData;
    }
}

namespace BSResource
{
    enum ResourceState
    {
        RS_NON_EXISTENT = 0,
        RS_SEARCHING = 0x10000000,
        RS_LOADING = 0x20000000,
        RS_AVAILABLE = 0x30000000,
        RS_RELEASING = 0x40000000,
        RS_FAILED = 0x50000000,
        RS_NOT_SEEN = 0x60000000,
        RS_DESTROYING = 0x70000000,
        RS_MASK = 0x70000000
    };

    enum EntryCacheTryReleaseResult
    {
        ECTRR_SUCCESS = 0,
        ECTRR_NO_LOCK = 1,
        ECTRR_NO_RELEASE = 2,
        ECTRR_NOT_FOUND = 3
    };

    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    struct EntryBase
    {
        unsigned int CASCtrl(unsigned int auiNewValue, unsigned int auiCompareValue)
        {
            return Ctrl.CAS(auiNewValue, auiCompareValue);
        }
        const ID& QNameID() const { return NameID; }

        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;
        uint8_t unknown010[0x8];
    };

    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        const T& QData() const { return Data; }

        Entry* pNext;
        T Data;
        unsigned int UserFlags;
    };

    struct DAP;

    template <class Traits>
    class EntryDB;

    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class Args, class Policy, unsigned int Count>
    struct EntryCacheTraits;

    template <class Traits>
    class REntryCache;

    typedef Entry<BSFaceGenDB::FG::CoordData*, void> CoordDataEntry;

    typedef EntryCacheTraits<BSFaceGenDB::FG::CoordData*, void, DAP, 64> CoordDataCacheTraits;

    typedef bool CoordDataIsReleasable(const ID& arID, BSFaceGenDB::FG::CoordData* const& arData);

    template <>
    class REntryCache<CoordDataCacheTraits>
    {
    public:
        static const unsigned int WRITE_MARK = 0x80000000;

        EntryCacheTryReleaseResult TryRelease(CoordDataEntry* apEntry, CoordDataIsReleasable& arIsReleasable, bool abWaitLock);

    private:
        static CoordDataEntry* QTombstone()
        {
            return reinterpret_cast<CoordDataEntry*>(BSResource_REntryCache_deadbeef_8);
        }
        void ReleaseWriteCtrl()
        {
            _mm_mfence();
            Ctrl.AtomicSet(0);
        }

        BSTAtomicValue<volatile unsigned int> Ctrl;
        CoordDataEntry** ppTable;
        unsigned int TableSize;
        unsigned int TombstoneCount;
        unsigned int Active;
        unsigned int MaxActive;
        unsigned int Misses;
        uint8_t unknown024[0x5C];
    };

    typedef REntryCache<CoordDataCacheTraits> CoordDataCache;
}

using namespace BSResource;

EntryCacheTryReleaseResult CoordDataCache::TryRelease(CoordDataEntry* apEntry,
                                                         CoordDataIsReleasable& arIsReleasable,
                                                         bool abWaitLock)
{
    EntryCacheTryReleaseResult result = ECTRR_NO_LOCK;
    BSSafeSleep sleeper;
    bool retry = abWaitLock;
    do
    {
        if (Ctrl.CAS(WRITE_MARK, 0) == 0)
        {
            _mm_mfence();
            result = ECTRR_NO_RELEASE;
            if (arIsReleasable(apEntry->QNameID(), apEntry->QData()) && apEntry->CASCtrl(RS_DESTROYING, RS_RELEASING) == RS_RELEASING)
            {
                unsigned int count = TableSize;
                unsigned int mask = TableSize - 1;
                unsigned int index = apEntry->QNameID().uiFile & mask;
                result = ECTRR_NOT_FOUND;
                do
                {
                    CoordDataEntry* pEntry = ppTable[index];
                    if (pEntry == apEntry)
                    {
                        ppTable[index] = QTombstone();
                        ++TombstoneCount;
                        --Active;
                        result = ECTRR_SUCCESS;
                        break;
                    }
                    if (!pEntry)
                        count = 1;
                    else
                        index = (index * 5 + 1) & mask;
                } while (--count != 0);
            }
            ReleaseWriteCtrl();
            retry = false;
        }
        else if (retry)
        {
            sleeper.Sleep();
        }
    } while (retry);
    return result;
}
}   // namespace ns_BSResource_REntryCache_TryRelease_ModelLoader_3

// @f4 0x1400e9340
namespace ns_BSResource_REntryCache_TryRelease_ModelLoader_4 {
// src: PC_PDB_2019 0x1400e9340 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and enumerator names, layouts)

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (member, CAS, AtomicSet)
template <class T>
class BSTAtomicValue
{
public:
    T CAS(T aNewValue, T aCompareValue)
    {
        return _InterlockedCompareExchange((long*)&Value, aNewValue, aCompareValue);
    }
    void AtomicSet(T aValue) { _InterlockedExchange((long*)&Value, aValue); }

    T Value;
};

// src: PDB 1.10.155 (member, the constructor, Sleep)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}
    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

extern unsigned char BSResource_REntryCache_deadbeef_7[4];

namespace BSFaceGenDB
{
    namespace TRI { class TriData; struct DBTraits; }
}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy>
class BSTSmartPointer { T* pointer; };
typedef BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount> TriDataPtr;

namespace BSResource
{
    // src: PDB 1.10.155 (enumerators)
    enum ResourceState
    {
        RS_NON_EXISTENT = 0,
        RS_SEARCHING = 0x10000000,
        RS_LOADING = 0x20000000,
        RS_AVAILABLE = 0x30000000,
        RS_RELEASING = 0x40000000,
        RS_FAILED = 0x50000000,
        RS_NOT_SEEN = 0x60000000,
        RS_DESTROYING = 0x70000000,
        RS_MASK = 0x70000000
    };

    // src: PDB 1.10.155 (enumerators)
    enum EntryCacheTryReleaseResult
    {
        ECTRR_SUCCESS = 0,
        ECTRR_NO_LOCK = 1,
        ECTRR_NO_RELEASE = 2,
        ECTRR_NOT_FOUND = 3
    };

    // src: PDB 1.10.155 (members)
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    // src: PDB 1.10.155 (member)
    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    // src: PDB 1.10.155 (members, CASCtrl, QNameID)
    struct EntryBase
    {
        unsigned int CASCtrl(unsigned int auiNewValue, unsigned int auiCompareValue)
        {
            return Ctrl.CAS(auiNewValue, auiCompareValue);
        }
        const ID& QNameID() const { return NameID; }

        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;  // 0C
        uint8_t unknown010[0x8];
    };

    // src: PDB 1.10.155 (members, QData)
    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        const T& QData() const { return Data; }

        Entry* pNext;  // 18
        T Data;        // 20
        unsigned int UserFlags;
    };

    struct DAP;

    template <class Traits>
    class EntryDB;

    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class Args, class Policy, unsigned int Count>
    struct EntryCacheTraits;

    template <class Traits>
    class REntryCache;

    typedef Entry<TriDataPtr,
                  EntryDBTraits<BSFaceGenDB::TRI::DBTraits, EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs>
        TriDataEntry;

    typedef EntryCacheTraits<TriDataPtr,
                             EntryDBTraits<BSFaceGenDB::TRI::DBTraits, EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs,
                             DAP, 64>
        TriDataCacheTraits;

    // src: PDB 1.10.155 (WRITE_MARK, members, QTombstone, ReleaseWriteCtrl, TryRelease)
    template <>
    class REntryCache<TriDataCacheTraits>
    {
    public:
        static const unsigned int WRITE_MARK = 0x80000000;

        template <class IsReleasable>
        EntryCacheTryReleaseResult TryRelease(TriDataEntry* apEntry, IsReleasable& arIsReleasable, bool abWaitLock);

    private:
        static TriDataEntry* QTombstone()
        {
            // The function-local static deadbeef (four bytes, DE AD BE EF), read through its placeholder because the
            // checker cannot bind it. src: PDB 1.10.155 (the static's name)
            return reinterpret_cast<TriDataEntry*>(BSResource_REntryCache_deadbeef_7);
        }
        void ReleaseWriteCtrl()
        {
            _mm_mfence();
            Ctrl.AtomicSet(0);
        }

        BSTAtomicValue<volatile unsigned int> Ctrl;
        TriDataEntry** ppTable;
        unsigned int TableSize;
        unsigned int TombstoneCount;
        unsigned int Active;
        unsigned int MaxActive;
        unsigned int Misses;
        uint8_t unknown024[0x5C];
    };

    typedef REntryCache<TriDataCacheTraits> TriDataCache;

    typedef bool TriDataIsReleasable(const ID& arID, TriDataPtr const& arData);
}

namespace BSResource
{
    // src: PC_PDB_2019 0x1400e9340
    template <>
    EntryCacheTryReleaseResult TriDataCache::TryRelease<TriDataIsReleasable>(TriDataEntry* apEntry,
                                                                                TriDataIsReleasable& arIsReleasable,
                                                                                bool abWaitLock)
    {
        EntryCacheTryReleaseResult result = ECTRR_NO_LOCK;
        BSSafeSleep sleeper;
        bool retry = abWaitLock;
        do
        {
            if (Ctrl.CAS(WRITE_MARK, 0) == 0)
            {
                _mm_mfence();
                result = ECTRR_NO_RELEASE;
                if (arIsReleasable(apEntry->QNameID(), apEntry->QData()) && apEntry->CASCtrl(RS_DESTROYING, RS_RELEASING) == RS_RELEASING)
                {
                unsigned int count = TableSize;
                unsigned int mask = TableSize - 1;
                unsigned int index = apEntry->QNameID().uiFile & mask;
                result = ECTRR_NOT_FOUND;
                do
                {
                    TriDataEntry* pEntry = ppTable[index];
                    if (pEntry == apEntry)
                    {
                        ppTable[index] = QTombstone();
                        ++TombstoneCount;
                        --Active;
                        result = ECTRR_SUCCESS;
                        break;
                    }
                    if (!pEntry)
                        count = 1;
                    else
                        index = (index * 5 + 1) & mask;
                } while (--count != 0);
                }
                ReleaseWriteCtrl();
                retry = false;
            }
            else if (retry)
            {
                sleeper.Sleep();
            }
        } while (retry);
        return result;
    }
}
}   // namespace ns_BSResource_REntryCache_TryRelease_ModelLoader_4

// @f4 0x1400e9460
namespace ns_BSResource_REntryCache_TryRelease_ModelLoader_5 {
// src: PC_PDB_2019 0x1400e9460 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and enumerator names, layouts)

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (member, CAS, AtomicSet)
template <class T>
class BSTAtomicValue
{
public:
    T CAS(T aNewValue, T aCompareValue)
    {
        return _InterlockedCompareExchange((long*)&Value, aNewValue, aCompareValue);
    }
    void AtomicSet(T aValue) { _InterlockedExchange((long*)&Value, aValue); }

    T Value;
};

// src: PDB 1.10.155 (member, the constructor, Sleep)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}
    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

extern unsigned char BSResource_REntryCache_deadbeef_6[4];

class NiNode;
template <class T> class NiPointer { T* m_pObject; };

namespace BSModelDB
{
    struct DBTraits;
}

namespace BSResource
{
    // src: PDB 1.10.155 (enumerators)
    enum ResourceState
    {
        RS_NON_EXISTENT = 0,
        RS_SEARCHING = 0x10000000,
        RS_LOADING = 0x20000000,
        RS_AVAILABLE = 0x30000000,
        RS_RELEASING = 0x40000000,
        RS_FAILED = 0x50000000,
        RS_NOT_SEEN = 0x60000000,
        RS_DESTROYING = 0x70000000,
        RS_MASK = 0x70000000
    };

    // src: PDB 1.10.155 (enumerators)
    enum EntryCacheTryReleaseResult
    {
        ECTRR_SUCCESS = 0,
        ECTRR_NO_LOCK = 1,
        ECTRR_NO_RELEASE = 2,
        ECTRR_NOT_FOUND = 3
    };

    // src: PDB 1.10.155 (members)
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    // src: PDB 1.10.155 (member)
    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    // src: PDB 1.10.155 (members, CASCtrl, QNameID)
    struct EntryBase
    {
        unsigned int CASCtrl(unsigned int auiNewValue, unsigned int auiCompareValue)
        {
            return Ctrl.CAS(auiNewValue, auiCompareValue);
        }
        const ID& QNameID() const { return NameID; }

        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;  // 0C
        uint8_t unknown010[0x8];
    };

    // src: PDB 1.10.155 (members, QData)
    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        const T& QData() const { return Data; }

        Entry* pNext;  // 18
        T Data;        // 20
        unsigned int UserFlags;
    };

    struct DAP;

    template <class Traits>
    class EntryDB;

    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class Args, class Policy, unsigned int Count>
    struct EntryCacheTraits;

    template <class Traits>
    class REntryCache;

    typedef Entry<NiPointer<NiNode>,
                  EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs>
        ModelEntry;

    typedef EntryCacheTraits<NiPointer<NiNode>,
                             EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs,
                             DAP, 64>
        ModelCacheTraits;

    // src: PDB 1.10.155 (WRITE_MARK, members, QTombstone, ReleaseWriteCtrl, TryRelease)
    template <>
    class REntryCache<ModelCacheTraits>
    {
    public:
        static const unsigned int WRITE_MARK = 0x80000000;

        template <class IsReleasable>
        EntryCacheTryReleaseResult TryRelease(ModelEntry* apEntry, IsReleasable& arIsReleasable, bool abWaitLock);

    private:
        static ModelEntry* QTombstone()
        {
            // The function-local static deadbeef (four bytes, DE AD BE EF), read through its placeholder because the
            // checker cannot bind it. src: PDB 1.10.155 (the static's name)
            return reinterpret_cast<ModelEntry*>(BSResource_REntryCache_deadbeef_6);
        }
        void ReleaseWriteCtrl()
        {
            _mm_mfence();
            Ctrl.AtomicSet(0);
        }

        BSTAtomicValue<volatile unsigned int> Ctrl;
        ModelEntry** ppTable;
        unsigned int TableSize;
        unsigned int TombstoneCount;
        unsigned int Active;
        unsigned int MaxActive;
        unsigned int Misses;
        uint8_t unknown024[0x5C];
    };

    typedef REntryCache<ModelCacheTraits> ModelCache;

    typedef bool ModelIsReleasable(const ID& arID, NiPointer<NiNode> const& arData);
}

namespace BSResource
{
    // src: PC_PDB_2019 0x1400e9460
    template <>
    EntryCacheTryReleaseResult ModelCache::TryRelease<ModelIsReleasable>(ModelEntry* apEntry,
                                                                                ModelIsReleasable& arIsReleasable,
                                                                                bool abWaitLock)
    {
        EntryCacheTryReleaseResult result = ECTRR_NO_LOCK;
        BSSafeSleep sleeper;
        bool retry = abWaitLock;
        do
        {
            if (Ctrl.CAS(WRITE_MARK, 0) == 0)
            {
                _mm_mfence();
                result = ECTRR_NO_RELEASE;
                if (arIsReleasable(apEntry->QNameID(), apEntry->QData()) && apEntry->CASCtrl(RS_DESTROYING, RS_RELEASING) == RS_RELEASING)
                {
                unsigned int count = TableSize;
                unsigned int mask = TableSize - 1;
                unsigned int index = apEntry->QNameID().uiFile & mask;
                result = ECTRR_NOT_FOUND;
                do
                {
                    ModelEntry* pEntry = ppTable[index];
                    if (pEntry == apEntry)
                    {
                        ppTable[index] = QTombstone();
                        ++TombstoneCount;
                        --Active;
                        result = ECTRR_SUCCESS;
                        break;
                    }
                    if (!pEntry)
                        count = 1;
                    else
                        index = (index * 5 + 1) & mask;
                } while (--count != 0);
                }
                ReleaseWriteCtrl();
                retry = false;
            }
            else if (retry)
            {
                sleeper.Sleep();
            }
        } while (retry);
        return result;
    }
}
}   // namespace ns_BSResource_REntryCache_TryRelease_ModelLoader_5

// @f4 0x1400e9700
namespace ns_BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_ctor

// @f4 0x1400e9740
namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_ctor

// @f4 0x1400e9a50
namespace ns_BSFaceGenDB_TRI_DBTraits_ArgsType_ctor_void {
// BSFaceGenDB::TRI::DBTraits::ArgsType::ArgsType — src: PC_PDB_2019 0x1400e9a50
struct ArgsType {
    void* WrinkleMapPath;
    unsigned int uiBaseVertexCount;
    bool bHair;
    bool bOverrideBaseVertexCount;
    bool bHasWrinkleData;
};

void BSFixedString_ctor_void(ArgsType* object);

ArgsType* BSFaceGenDB_TRI_DBTraits_ArgsType_ctor_void(ArgsType* object) {
    BSFixedString_ctor_void(object);
    object->uiBaseVertexCount = 0;
    object->bHair = false;
    object->bOverrideBaseVertexCount = false;
    ArgsType* result = object;
    result->bHasWrinkleData = false;
    return result;
}
}   // namespace ns_BSFaceGenDB_TRI_DBTraits_ArgsType_ctor_void

// @f4 0x1400e9a80
namespace ns_AttachDistant3DTask_ctor {
uint64_t IOTask_ctor(uint64_t, uint32_t, uint8_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

extern unsigned char AttachDistant3DTask_vftable[];

uint64_t AttachDistant3DTask_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    IOTask_ctor(arg1, 0, 1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = arg2;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(AttachDistant3DTask_vftable);
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = arg3;
    if (arg3 == 0) {
        return arg1;
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg3)->value);
    return arg1;
}
}   // namespace ns_AttachDistant3DTask_ctor

// @f4 0x1400e9ad0
namespace ns_BSEventFlag_ctor {
// src: reasoned — owns a named Windows event handle.
class WindowsEvent {
public:
    WindowsEvent(bool manualReset, bool initialState, const char* name);
    HANDLE handle;
};
WindowsEvent::WindowsEvent(bool manualReset, bool initialState, const char* name)
    : handle(CreateEventA(0, manualReset, initialState, name))
{}
}   // namespace ns_BSEventFlag_ctor

// @f4 0x1400e9b10
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_ModelLoader {
struct Member10
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned char u8;
	char pad09[0x7];
	Member10 k10;
};
void BSFixedString_ctor_void(void* apThis);

Object* BSResource_EntryDBTraits_CArgs_ctor_ModelLoader(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 1;
	BSFixedString_ctor_void(&apThis->k10);
	return apThis;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_ModelLoader

// @f4 0x1400e9b40
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_ModelLoader_2 {
extern void BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_ctor_void(void* object);
extern void BSFixedString_ctor_void(void* lock);
// src: reasoned — initializes the object base and its embedded lock.
void* InitializeObjectAndEmbeddedLock(void* object)
{
    BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_ctor_void(object);
    BSFixedString_ctor_void(static_cast<uint8_t*>(object) + 0x18);
    return object;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_ModelLoader_2

// @f4 0x1400e9b60
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_ModelLoader_3 {
extern "C" void BSFixedString_ctor_void(void* string);

struct Self
{
    uint8_t m_kString0[8]; // 0x00
    uint8_t m_b08;         // 0x08
    uint8_t m_b09;         // 0x09
    uint8_t m_b0a;         // 0x0a
    uint8_t m_b0b;         // 0x0b
    uint8_t m_b0c;         // 0x0c
    uint8_t m_b0d;         // 0x0d
    uint8_t m_b0e;         // 0x0e
    uint8_t m_auGap0f[1];
    uint8_t m_kString10[8];
};

Self* BSResource_EntryDBTraits_CArgs_ctor_ModelLoader_2(Self* self)
{
    BSFixedString_ctor_void(self);
    self->m_b08 = 0;
    self->m_b09 = 0;
    self->m_b0a = 0;
    self->m_b0b = 0;
    self->m_b0c = 0;
    self->m_b0d = 0;
    self->m_b0e = 0;
    BSFixedString_ctor_void(self->m_kString10);
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_ModelLoader_3

// @f4 0x1400e9d50
namespace ns_BSTextureDB_QueuedHandlesWithCallback_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x58];
	void** pVtable60;
	char pad68[0x68];
	unsigned __int64 ud0;
	unsigned __int64 ud8;
};
extern void* BSTextureDB_QueuedHandlesWithCallback_vftable[];
void BSTextureDB_QueuedHandles_ctor(Object* apThis);
extern void* BSTextureDB_QueuedHandlesWithCallback_vftable_2[];

Object* BSTextureDB_QueuedHandlesWithCallback_ctor(Object* apThis)
{
	BSTextureDB_QueuedHandles_ctor(apThis);
	apThis->pVtable = BSTextureDB_QueuedHandlesWithCallback_vftable;
	apThis->pVtable60 = BSTextureDB_QueuedHandlesWithCallback_vftable_2;
	apThis->ud0 = 0;
	apThis->ud8 = 0;
	return apThis;
}
}   // namespace ns_BSTextureDB_QueuedHandlesWithCallback_ctor

// @f4 0x1400e9d90
namespace ns_QueuedHead_ctor {
// A 32-bit object handle, copied when passed by value.
struct QueuedHead_Handle
{
    QueuedHead_Handle(const QueuedHead_Handle& other) : value(other.value) {}
    uint32_t value;
};

class QueuedHead;

// The QueuedReference-style base constructor (out of line).
void BSFaceGenPendingHeadData_ctor(QueuedHead* head, int unused, QueuedHead_Handle handle, bool a, bool b, bool c, uint32_t d, void* e);

// The intermediate base, holding the fields this class clears.
class QueuedHeadBase
{
public:
    QueuedHeadBase() {}
    virtual ~QueuedHeadBase() {}

    uint8_t  unk08[0x80];
    uint8_t  unk88; // 0x88
    uint8_t  unk89; // 0x89
};

// src: RTTI
class QueuedHead : public QueuedHeadBase
{
public:
    QueuedHead() { unk88 = 0; unk89 = 0; }
    virtual ~QueuedHead() {}

    QueuedHead* QueuedHead_ctor(const QueuedHead_Handle& handle, bool a, bool b, bool c, uint32_t d, void* e);
};

// Constructor: the base, then this class's vtable and the cleared word.
QueuedHead* QueuedHead::QueuedHead_ctor(const QueuedHead_Handle& handle, bool a, bool b, bool c, uint32_t d, void* e)
{
    BSFaceGenPendingHeadData_ctor(this, 0, handle, a, b, c, d, e);
    this->QueuedHead::QueuedHead();
    return this;
}
}   // namespace ns_QueuedHead_ctor

// @f4 0x1400e9fd0
namespace ns_Scaleform_System_ctor_Scaleform_MemoryHeap_HeapDesc_Scaleform_SysAllocBase {
void Scaleform_System_Init_Scaleform_MemoryHeap_HeapDesc_Scaleform_SysAllocBase(unsigned __int64, unsigned __int64);

unsigned __int64 Scaleform_System_ctor(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Scaleform_System_Init_Scaleform_MemoryHeap_HeapDesc_Scaleform_SysAllocBase(auiArg1, auiArg2);
	return auiArg0;
}
}   // namespace ns_Scaleform_System_ctor_Scaleform_MemoryHeap_HeapDesc_Scaleform_SysAllocBase

// @f4 0x1400e9ff0
namespace ns_Scaleform_System_ctor_Scaleform_SysAllocBase {
extern "C" void Scaleform_System_Init_Scaleform_MemoryHeap_HeapDesc_Scaleform_SysAllocBase(void* parameters);

// src: reasoned name
void* ConfigureMemoryDefaults(void* self)
{
    uint64_t parameters[8];
    memset(parameters, 0, sizeof(uint32_t));
    parameters[1] = 0x10;
    parameters[2] = 0x4000;
    parameters[3] = 0x4000;
    parameters[4] = 0x40000;
    parameters[5] = 0;
    parameters[6] = 1;
    parameters[7] = 0;
    Scaleform_System_Init_Scaleform_MemoryHeap_HeapDesc_Scaleform_SysAllocBase(parameters);
    return self;
}
}   // namespace ns_Scaleform_System_ctor_Scaleform_SysAllocBase

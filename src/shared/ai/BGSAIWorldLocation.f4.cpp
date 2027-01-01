// Functions of shared/ai/BGSAIWorldLocation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPointer.h"
#include "shared/BSAnimationDBData.h"
#include "enums/BSResource_EntryDBBaseUtil_LoadFromQueueAction.h"

// @f4 0x140003b90  bsresource/bsresourcestreamer.h:380
namespace ns_BSResource_Streamer_ConsumeToSchedule_BSStaticTriShapeDB {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t Ctrl;
};

struct StreamRequest {
    uint8_t pad00[0x18];
    StreamRequest* pRight; // here a list link: next dead
    uint8_t pad20[0x10];
    StreamRequest** ppTableSlot;
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern BSResource::StreamRequest* BSTLocklessQueue_PtrMultiProdCons_StreamRequest_32768_Next(void* queue);
extern void BSResource_Streamer_ScheduleRequest_BSStaticTriShapeDB(void* streamer, BSResource::StreamRequest* req);

namespace BSResource {

struct Streamer {
    StreamRequest* pTableA[0x8000];
    uint8_t pad40000[0x100000];
    uint8_t kQueue[0x100400];
    LightLock SchedProtect;
    uint8_t pad240404[0x94];
    StreamRequest* pTombstone;
    uint32_t TableActive;

    bool ConsumeToSchedule(StreamRequest** appDeadHead);
};

// Drains pending stream requests from the lockless queue and schedules active entries.
// src: PC_PDB_2019 0x140003b90
bool Streamer::ConsumeToSchedule(StreamRequest** appDeadHead) {
    AutoLightLock guard(SchedProtect);
    bool bScheduled = false;

    for (StreamRequest* preq = BSTLocklessQueue_PtrMultiProdCons_StreamRequest_32768_Next(kQueue); preq != 0; preq = BSTLocklessQueue_PtrMultiProdCons_StreamRequest_32768_Next(kQueue)) {
        _mm_mfence();
        Entry* pEntry = preq->pEntry;
        if (pEntry) {
            uint32_t state = pEntry->Ctrl & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000 && state != 0x50000000) {
                BSResource_Streamer_ScheduleRequest_BSStaticTriShapeDB(this, preq);
                uint32_t idx = (uint32_t)(((uintptr_t)preq->pEntry >> 4) & 0x7FFF);
                uint32_t slot = 0x8000;
                uint32_t probes = 0x8000;
                do {
                    if (probes == 0) {
                        break;
                    }
                    StreamRequest* cur = pTableA[idx];
                    if (!cur || cur == pTombstone) {
                        slot = idx;
                    }
                    idx = (idx * 5 + 1) & 0x7FFF;
                    --probes;
                } while (slot == 0x8000);
                bScheduled = true;
                StreamRequest** ppSlot = &pTableA[slot];
                preq->ppTableSlot = ppSlot;
                *ppSlot = preq;
                ++TableActive;
                continue;
            }
        }
        preq->pRight = *appDeadHead;
        *appDeadHead = preq;
    }

    return bScheduled;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_ConsumeToSchedule_BSStaticTriShapeDB

// @f4 0x140003d00  bsresource/bsresourcestreamer.h:380
namespace ns_BSResource_Streamer_ConsumeToSchedule_BSAnimationDBData {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t Ctrl;
};

struct StreamRequest {
    uint8_t pad00[0x18];
    StreamRequest* pRight; // here a list link: next dead
    uint8_t pad20[0x10];
    StreamRequest** ppTableSlot;
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern BSResource::StreamRequest* BSTLocklessQueue_PtrMultiProdCons_StreamRequest_2048_Next(void* queue);
extern void BSResource_Streamer_ScheduleRequest_BSAnimationDBData(void* streamer, BSResource::StreamRequest* req);

namespace BSResource {

struct Streamer {
    StreamRequest* pTableA[0x800];
    uint8_t padTable[0x10000];
    uint8_t kQueue[0xe400];
    LightLock SchedProtect;
    uint8_t padLock[0x94];
    StreamRequest* pTombstone;
    uint32_t TableActive;

    bool ConsumeToSchedule(StreamRequest** appDeadHead);
};

// Drains pending stream requests from the lockless queue and schedules active entries.
// src: PC_PDB_2019 0x140003d00
bool Streamer::ConsumeToSchedule(StreamRequest** appDeadHead) {
    AutoLightLock guard(SchedProtect);
    bool bScheduled = false;

    for (StreamRequest* preq = BSTLocklessQueue_PtrMultiProdCons_StreamRequest_2048_Next(kQueue); preq != 0; preq = BSTLocklessQueue_PtrMultiProdCons_StreamRequest_2048_Next(kQueue)) {
        _mm_mfence();
        Entry* pEntry = preq->pEntry;
        if (pEntry) {
            uint32_t state = pEntry->Ctrl & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000 && state != 0x50000000) {
                BSResource_Streamer_ScheduleRequest_BSAnimationDBData(this, preq);
                uint32_t idx = (uint32_t)(((uintptr_t)preq->pEntry >> 4) & 0x7ff);
                uint32_t slot = 0x800;
                uint32_t probes = 0x800;
                do {
                    if (probes == 0) {
                        break;
                    }
                    StreamRequest* cur = pTableA[idx];
                    if (!cur || cur == pTombstone) {
                        slot = idx;
                    }
                    idx = (idx * 5 + 1) & 0x7ff;
                    --probes;
                } while (slot == 0x800);
                bScheduled = true;
                StreamRequest** ppSlot = &pTableA[slot];
                preq->ppTableSlot = ppSlot;
                *ppSlot = preq;
                ++TableActive;
                continue;
            }
        }
        preq->pRight = *appDeadHead;
        *appDeadHead = preq;
    }

    return bScheduled;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_ConsumeToSchedule_BSAnimationDBData

// @f4 0x140004150  bsresource/BSResourceEntryDB.h:754
namespace ns_BSResource_EntryDBBase_ForceLoadEntry_BSStaticTriShapeDB {
class BSFixedString;
extern void BSFixedString_ctor(BSFixedString *string);
class BSFixedString {
public:
  BSFixedString() { BSFixedString_ctor(this); }
  ~BSFixedString();
  const char *pData;
};
struct CachedRecordInfo {
  uint64_t  UserArgs_VertexDesc;
  uint32_t UserArgs_Offset;
  uint32_t UserArgs_VertexCount;
  uint32_t UserArgs_IndexCount;
  uint8_t UserArgs_bCreateSRV;
  BSFixedString NameText;
};
extern void *BSResource_Streamer_PopMatchingEntry_BSStaticTriShapeDB(void *collection, const void *key,
                           CachedRecordInfo *record);
extern void BSResource_EntryDBBase_LoadEntryFromQueue_BSStaticTriShapeDB(void *owner, const void *key,
                           const CachedRecordInfo *record, uint32_t flags);

// src: reasoned transfer of a cached record including its fixed-string name.
void TransferCachedRecord(void *owner, const void *apEntry) {
  CachedRecordInfo cargs;
  if (BSResource_Streamer_PopMatchingEntry_BSStaticTriShapeDB(static_cast<uint8_t *>(owner) + 0x100, apEntry, &cargs))
    BSResource_EntryDBBase_LoadEntryFromQueue_BSStaticTriShapeDB(owner, apEntry, &cargs, 0);
}
}   // namespace ns_BSResource_EntryDBBase_ForceLoadEntry_BSStaticTriShapeDB

// @f4 0x140004930  bsresource/BSResourceEntryDB.h:653
namespace ns_BSResource_EntryDBBase_LoadEntryFromQueue_BSStaticTriShapeDB {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* pData;
};


struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* apPtr) {
        if (apPtr->DecRef() == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() {
        if (pPtr) {
            RefManager::Release(pPtr);
        }
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

namespace BSResource {

class StreamBase {
public:
    virtual ~StreamBase();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual bool DoGetName(BSFixedString& arOut) const;

    uint32_t DecRef() {
        uint32_t cur = uiFlags;
        uint32_t prev;
        uint32_t next;
        do {
            prev = cur;
            next = cur - 0x1000;
            cur = static_cast<uint32_t>(_InterlockedCompareExchange(
                &uiFlags,
                static_cast<long>(next),
                static_cast<long>(prev)));
        } while (cur != prev);
        return next & 0xFFFFF000U;
    }

    uint32_t uiTotalSize;
    volatile long uiFlags;
};

class Stream : public StreamBase {};

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct EntryBase {
    ID NameID;
    volatile uint32_t Ctrl;
    BSTSmartPointer<Stream> pStream;
};

template <class DataT, class CArgsT>
class Entry : public EntryBase {
public:
    Entry* pNext;
    DataT Data;
    uint32_t UserFlags;
};

template <class EntryT>
struct EntryQueue {
    void Push(EntryT* apEntry);

    uint32_t Lock;
    EntryT* pHead;
    EntryT** ppTail;
};

template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;

    void Push(EntryT* apEntry) {
        uint64_t s = static_cast<uint64_t>(uiStep + (BUCKETS - 1U));
        Buckets[s % BUCKETS].Push(apEntry);
    }
};

struct EntryDBBaseUtil {
    enum LoadFromQueueAction : int32_t {
        kNone = 0,
        kRequeue = 1,
        kLoad = 2
    };

    LoadFromQueueAction LoadEntryFromQueueAction(
        const char* apName,
        EntryBase* apEntry,
        BSTSmartPointer<Stream>& aspStream,
        bool abAllowCancel);
    static LoadFromQueueAction PostLoadEntryFromQueueAction(EntryBase* apEntry);

    void* pRootLocation;
    uint32_t ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
};

template <class Traits>
class EntryDB;

template <class UTraits, class DB>
struct EntryDBTraits {
    typedef UTraits UDBTraits;
    typedef typename UTraits::DataType DataType;

    struct CArgs {
        typename UTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
};

}  // namespace BSResource

namespace BSStaticTriShapeDB {
struct CpuBuffer;
struct DBTraits {
    typedef CpuBuffer* DataType;
    struct ArgsType {
        uint64_t VertexDesc;
        uint32_t Offset;
        uint32_t VertexCount;
        uint32_t IndexCount;
        bool bCreateSRV;
    };
    static void Create(
        BSTSmartPointer<BSResource::Stream>& aspStream,
        const char* apName,
        const ArgsType& arArgs,
        DataType& arData);
};
}  // namespace BSStaticTriShapeDB

namespace BSResource {
template <class Traits>
struct EntryDBBase : public EntryDBBaseUtil, public Traits::UDBTraits {
    typedef Entry<typename Traits::DataType, typename Traits::CArgs> EntryType;

    __declspec(align(128)) uint64_t ECache[16];
    uint64_t EStreamer[295072];
    EntryBucketQueue<EntryType, 512> ReleaseQueue;

private:
    bool LoadEntryFromQueue(EntryType* apEntry, const typename Traits::CArgs& arArgs, bool abSkipIfBusy);
};
}  // namespace BSResource

// src: PC_PDB_2019 0x140004930
template <>
bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits, BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> > >::LoadEntryFromQueue(
    EntryType* apEntry,
    const BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits, BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs& arArgs,
    bool abSkipIfBusy) {
    BSTSmartPointer<Stream> pcurr;
    const char* pName = arArgs.NameText.QString();
    bool bLoaded = false;
    LoadFromQueueAction eaction = LoadEntryFromQueueAction(pName, apEntry, pcurr, abSkipIfBusy);
    if (eaction == ::BSResource::EntryDBBaseUtil_LoadFromQueueAction::LFQA_RELEASE) {
        ReleaseQueue.Push(apEntry);
    } else if (eaction == kLoad) {
        BSFixedString streamName;
        if (!pName && pcurr->DoGetName(streamName)) {
            pName = streamName.QString();
        }
        BSStaticTriShapeDB::DBTraits::Create(pcurr, pName, arArgs.UserArgs, apEntry->Data);
        if (PostLoadEntryFromQueueAction(apEntry) == ::BSResource::EntryDBBaseUtil_LoadFromQueueAction::LFQA_RELEASE) {
            ReleaseQueue.Push(apEntry);
        }
        bLoaded = true;
    }
    return bLoaded;
}
}   // namespace ns_BSResource_EntryDBBase_LoadEntryFromQueue_BSStaticTriShapeDB

// @f4 0x140004ab0  bsresource/BSResourceEntryDB.h:653
namespace ns_BSResource_EntryDBBase_LoadEntryFromQueue_BShkbHkxDB {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* pData;
};


struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* apPtr) {
        if (apPtr->DecRef() == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() {
        if (pPtr) {
            RefManager::Release(pPtr);
        }
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

namespace BSResource {

class StreamBase {
public:
    virtual ~StreamBase();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual bool DoGetName(BSFixedString& arOut) const;

    uint32_t DecRef() {
        uint32_t cur = uiFlags;
        uint32_t prev;
        uint32_t next;
        do {
            prev = cur;
            next = cur - 0x1000;
            cur = static_cast<uint32_t>(_InterlockedCompareExchange(
                &uiFlags,
                static_cast<long>(next),
                static_cast<long>(prev)));
        } while (cur != prev);
        return next & 0xFFFFF000U;
    }

    uint32_t uiTotalSize;
    volatile long uiFlags;
};

class Stream : public StreamBase {};

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct EntryBase {
    ID NameID;
    volatile uint32_t Ctrl;
    BSTSmartPointer<Stream> pStream;
};

template <class DataT, class CArgsT>
class Entry : public EntryBase {
public:
    Entry* pNext;
    DataT Data;
    uint32_t UserFlags;
};

template <class EntryT>
struct EntryQueue {
    void Push(EntryT* apEntry);

    uint32_t Lock;
    EntryT* pHead;
    EntryT** ppTail;
};

template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;

    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};

struct EntryDBBaseUtil {
    enum LoadFromQueueAction : int32_t {
        kNone = 0,
        kRequeue = 1,
        kLoad = 2
    };

    LoadFromQueueAction LoadEntryFromQueueAction(
        const char* apName,
        EntryBase* apEntry,
        BSTSmartPointer<Stream>& aspStream,
        bool abAllowCancel);
    static LoadFromQueueAction PostLoadEntryFromQueueAction(EntryBase* apEntry);

    void* pRootLocation;
    uint32_t ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
};

template <class Traits>
class EntryDB;

template <class UTraits, class DB>
struct EntryDBTraits {
    typedef UTraits UDBTraits;
    typedef typename UTraits::DataType DataType;

    struct CArgs {
        typename UTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
};

}  // namespace BSResource


namespace BShkbHkxDB {
struct DBTraits {
    typedef BSAnimationDBData* DataType;
    class ArgsType {
    public:
        bool* pLoadedToken;
        BSFixedString DBDataType;
    };
    static void Create(
        BSTSmartPointer<BSResource::Stream>& aspStream,
        const char* apName,
        const ArgsType& arArgs,
        DataType& arData,
        uint32_t& arUserFlags);
};
}  // namespace BShkbHkxDB

namespace BSResource {
template <class Traits>
struct EntryDBBase : public EntryDBBaseUtil, public Traits::UDBTraits {
    typedef Entry<typename Traits::DataType, typename Traits::CArgs> EntryType;

    __declspec(align(128)) uint64_t ECache[16];
    uint64_t EStreamer[17568];
    EntryBucketQueue<EntryType, 32> ReleaseQueue;

private:
    bool LoadEntryFromQueue(EntryType* apEntry, const typename Traits::CArgs& arArgs, bool abSkipIfBusy);
};
}  // namespace BSResource

// src: PC_PDB_2019 0x140004ab0
template <>
bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> > >::LoadEntryFromQueue(
    EntryType* apEntry,
    const BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs& arArgs,
    bool abSkipIfBusy) {
    BSTSmartPointer<Stream> pcurr;
    const char* pName = arArgs.NameText.QString();
    bool bLoaded = false;
    LoadFromQueueAction eaction = LoadEntryFromQueueAction(pName, apEntry, pcurr, abSkipIfBusy);
    if (eaction == ::BSResource::EntryDBBaseUtil_LoadFromQueueAction::LFQA_RELEASE) {
        ReleaseQueue.Push(apEntry);
    } else if (eaction == kLoad) {
        BSFixedString streamName;
        if (!pName && pcurr->DoGetName(streamName)) {
            pName = streamName.QString();
        }
        BShkbHkxDB::DBTraits::Create(pcurr, pName, arArgs.UserArgs, apEntry->Data, apEntry->UserFlags);
        if (PostLoadEntryFromQueueAction(apEntry) == ::BSResource::EntryDBBaseUtil_LoadFromQueueAction::LFQA_RELEASE) {
            ReleaseQueue.Push(apEntry);
        }
        bLoaded = true;
    }
    return bLoaded;
}
}   // namespace ns_BSResource_EntryDBBase_LoadEntryFromQueue_BShkbHkxDB

// @f4 0x140006150  bsresource/bsresourcestreamer.h:289
namespace ns_BSResource_Streamer_ReleaseRequest_BSAnimationDBData {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BShkbHkxDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
template <class HandleT, uint32_t M>
struct StreamerTraits {
    struct StreamRequest {
        uint8_t unk00[0x18];
        StreamRequest* pRight;
        uint8_t unk20[0x18];
        HandleT pEntry;
    };
};
typedef Entry<BSAnimationDBData*, EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BShkbHkxDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BShkbHkxDB::DBTraits> {
public:
    uint8_t unk00[0x22700];
    EntryBucketQueue<TargetEntry, 32> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x4200];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<BShkbHkxDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}

template <class HandleT, uint32_t M>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, M>::StreamRequest ReqT;
    struct RequestArgs {
        uint64_t unk00;
        BSFixedString kUserStr;
        BSFixedString NameText;
    };
    uint8_t unk00[0x4000];
    ReqT aRequests[M];
    uint8_t unkGap1[0x4200];
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kFreeQueue;
    RequestArgs aArgs[M];

    __forceinline void ReleaseRequestImpl(ReqT* apReq) {
        BSResource::TargetHandle hTmp;
        hTmp.pEntry = apReq->pEntry.pEntry;
        apReq->pEntry.pEntry = 0;
        uint32_t uiIdx = static_cast<uint32_t>(apReq - aRequests);
        aArgs[uiIdx].~RequestArgs();
        kFreeQueue.Add(apReq);
    }

    void ReleaseRequest(ReqT* apReq);
};
}

// src: PC_PDB_2019 0x140006150
template <>
void BSResource::Streamer<BSResource::TargetHandle, 1024>::ReleaseRequest(
    BSResource::StreamerTraits<BSResource::TargetHandle, 1024>::StreamRequest* apReq)
{
    ReleaseRequestImpl(apReq);
}
}   // namespace ns_BSResource_Streamer_ReleaseRequest_BSAnimationDBData

// @f4 0x140006210  bsresource/bsresourcestreamer.h:298
namespace ns_BSResource_Streamer_ReleaseRequestList_BSStaticTriShapeDB {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BSStaticTriShapeDB { struct DBTraits {}; struct CpuBuffer; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
template <class HandleT, uint32_t M>
struct StreamerTraits {
    struct StreamRequest {
        uint8_t unk00[0x18];
        StreamRequest* pRight; // here a list link: next
        uint8_t unk20[0x18];
        HandleT pEntry;
    };
};
typedef Entry<BSStaticTriShapeDB::CpuBuffer*, EntryDBTraits<BSStaticTriShapeDB::DBTraits, EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSStaticTriShapeDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BSStaticTriShapeDB::DBTraits> {
public:
    uint8_t unk00[0x240700];
    EntryBucketQueue<TargetEntry, 512> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x40200];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}

template <class HandleT, uint32_t M>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, M>::StreamRequest ReqT;
    struct RequestArgs {
        uint64_t UserArgs[3];
        BSFixedString NameText;
    };
    uint8_t unk00[0x40000];
    ReqT aRequests[M];
    uint8_t unkGap1[0x40200];
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kFreeQueue;
    RequestArgs aArgs[M];

    __forceinline void ReleaseRequestImpl(ReqT* apReq) {
        BSResource::TargetHandle hTmp;
        hTmp.pEntry = apReq->pEntry.pEntry;
        apReq->pEntry.pEntry = 0;
        uint32_t uiIdx = static_cast<uint32_t>(apReq - aRequests);
        aArgs[uiIdx].~RequestArgs();
        kFreeQueue.Add(apReq);
    }

    void ReleaseRequestList(ReqT*& apHead);
};
}

// src: PC_PDB_2019 0x140006210
template <>
void BSResource::Streamer<BSResource::TargetHandle, 16384>::ReleaseRequestList(
    BSResource::StreamerTraits<BSResource::TargetHandle, 16384>::StreamRequest*& apHead)
{
    typedef BSResource::StreamerTraits<BSResource::TargetHandle, 16384>::StreamRequest ReqT;
    ReqT* pCur = apHead;
    while (pCur) {
        ReqT* pNext = pCur->pRight;
        ReleaseRequestImpl(pCur);
        pCur = pNext;
    }
    apHead = 0;
}
}   // namespace ns_BSResource_Streamer_ReleaseRequestList_BSStaticTriShapeDB

// @f4 0x140006310  bsresource/bsresourcestreamer.h:298
namespace ns_BSResource_Streamer_ReleaseRequestList_BSAnimationDBData {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BShkbHkxDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
template <class HandleT, uint32_t M>
struct StreamerTraits {
    struct StreamRequest {
        uint8_t unk00[0x18];
        StreamRequest* pRight; // here a list link: next
        uint8_t unk20[0x18];
        HandleT pEntry;
    };
};
typedef Entry<BSAnimationDBData*, EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BShkbHkxDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BShkbHkxDB::DBTraits> {
public:
    uint8_t unk00[0x22700];
    EntryBucketQueue<TargetEntry, 32> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x4200];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<BShkbHkxDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}

template <class HandleT, uint32_t M>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, M>::StreamRequest ReqT;
    struct RequestArgs {
        uint64_t unk00;
        BSFixedString kUserStr;
        BSFixedString NameText;
    };
    uint8_t unk00[0x4000];
    ReqT aRequests[M];
    uint8_t unkGap1[0x4200];
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kFreeQueue;
    RequestArgs aArgs[M];

    __forceinline void ReleaseRequestImpl(ReqT* apReq) {
        BSResource::TargetHandle hTmp;
        hTmp.pEntry = apReq->pEntry.pEntry;
        apReq->pEntry.pEntry = 0;
        uint32_t uiIdx = static_cast<uint32_t>(apReq - aRequests);
        aArgs[uiIdx].~RequestArgs();
        kFreeQueue.Add(apReq);
    }

    void ReleaseRequestList(ReqT*& apHead);
};
}

// src: PC_PDB_2019 0x140006310
template <>
void BSResource::Streamer<BSResource::TargetHandle, 1024>::ReleaseRequestList(
    BSResource::StreamerTraits<BSResource::TargetHandle, 1024>::StreamRequest*& apHead)
{
    typedef BSResource::StreamerTraits<BSResource::TargetHandle, 1024>::StreamRequest ReqT;
    ReqT* pCur = apHead;
    while (pCur) {
        ReqT* pNext = pCur->pRight;
        ReleaseRequestImpl(pCur);
        pCur = pNext;
    }
    apHead = 0;
}
}   // namespace ns_BSResource_Streamer_ReleaseRequestList_BSAnimationDBData

// Functions of shared/misc/LipSynchAnim in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPointer.h"
#include "types/LipSynchAnim.h"
#include "types/BSIOStreamTraits.h"
#include "enums/BSResource_EntryDBBaseUtil_LoadFromQueueAction.h"
#include "enums/BSResource_EntryDBBaseUtil_TryFailAction.h"

// @f4 0x1401d6300  shared/misc/LipSynchAnim.cpp:1360
namespace ns_LipSynchAnim_SaveToFile_BSOStream {

struct BSOStream {
    uint8_t unk00[8];
    BSIOStreamTraits spStream;
};

struct AutoScrapBuffer {
    char* pPtr;
};

void MemoryManager_AutoScrapBuffer_ctor_uint64(AutoScrapBuffer* buffer, uint64_t size, uint64_t alignment);
void MemoryManager_AutoScrapBuffer_dtor(AutoScrapBuffer* buffer);

struct MemoryManager_AutoScrapBuffer {
    AutoScrapBuffer buffer;

    explicit MemoryManager_AutoScrapBuffer(uint64_t size, uint64_t alignment)
    {
        MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, size, alignment);
    }

    ~MemoryManager_AutoScrapBuffer()
    {
        MemoryManager_AutoScrapBuffer_dtor(&buffer);
    }
};

struct Header {
    uint32_t iVersion;
    uint32_t iSize;
    uint32_t iFlags;
};

struct LipSynchAnim {
    uint32_t iNumFrames;
    bool SaveToFile(BSOStream* stream, bool compress, uint32_t extra, bool adjust) const;
};

bool LipSynchAnim_Gather(const LipSynchAnim* anim, char* buffer, uint32_t size, bool compress);
bool LipSynchAnim_Compress(const LipSynchAnim* anim, char* buffer, uint32_t& compressedSize);
uint32_t BSIOStreamTraits_Write(BSIOStreamTraits* stream, const void* data, uint32_t size);

bool LipSynchAnim::SaveToFile(BSOStream* stream, bool abCompress,
                   uint32_t auiNumTargets, bool abFacegenDefault) const
{
    bool bok = false;
    if (stream != 0)
    {
        uint32_t scale = auiNumTargets;
        if (abFacegenDefault)
            scale += 0x11;
        uint32_t factor = iNumFrames;
        uint32_t total = 0;
        Header LHead;
        (&LHead.iVersion)[0] = 1;
        uint32_t bufferSize = factor * scale * 4 + 13;
        uint32_t flags = abCompress != 0;
        uint32_t compressedSize = bufferSize;
        LHead.iSize = bufferSize;
        if (abFacegenDefault)
            flags |= 4;
        flags |= 8;
        LHead.iFlags = flags;
        uint32_t writtenSize = bufferSize;

        MemoryManager_AutoScrapBuffer scrapBuffer(bufferSize, 8);
        char* pbuffer = scrapBuffer.buffer.pPtr;
        memset(pbuffer, 0, bufferSize);

        if (LipSynchAnim_Gather(this, pbuffer, bufferSize, abCompress))
        {
            if (abCompress)
            {
                if (!LipSynchAnim_Compress(this, pbuffer, compressedSize))
                {
                    LHead.iFlags &= ~1u;
                    writtenSize = LHead.iSize;
                }
                else
                {
                    writtenSize = compressedSize;
                    char* pEnd = pbuffer + compressedSize;
                    for (uint32_t nIndex = 0; pbuffer + nIndex < pEnd; )
                    {
                        if (pbuffer[nIndex] != 0)
                        {
                            ++total;
                            ++nIndex;
                        }
                        else
                        {
                            ++nIndex;
                            total += static_cast<uint16_t>(*(const uint16_t*)(pbuffer + nIndex));
                            nIndex += 2;
                        }
                    }
                    LHead.iSize = total + 16;
                }
            }

            BSIOStreamTraits_Write(&stream->spStream, &LHead, 12);
            bok = BSIOStreamTraits_Write(&stream->spStream, pbuffer, writtenSize) == writtenSize;
        }
    }
    return bok;
}
}   // namespace ns_LipSynchAnim_SaveToFile_BSOStream

// @f4 0x1401d6af0  shared/misc/LipSynchAnim.cpp:1916
namespace ns_LipSynchAnimDB_InitSDM {
// LipSynchAnimDB::InitSDM, ported from the InitSDM twins 0x1427b6750 and 0x1407cbd30 (registers two extensions)

extern __declspec(thread) uint32_t etMemContextS;

struct Scope {
    Scope(uint32_t a_type) : saved(etMemContextS) { etMemContextS = a_type; }
    ~Scope() { etMemContextS = saved; }
    uint32_t saved;
};

struct EntryDB {
    void* vtbl;
    uint8_t pad8[0xf8];
    void* root;
};

extern EntryDB* BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;
extern uint32_t LipSynchAnimDB_LipID_at_4;
extern uint32_t LipSynchAnimDB_LipVoiceID_uiExt;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_LipSynchAnimDB[];
EntryDB* BSResource_EntryDB_LipSynchAnimDB_DBTraits_ctor(void*);
void BSResource_GetLocationRoot(void** out, bool flag);
void BSResource_RegisterDBForExtension(uint32_t id, EntryDB* db);

static inline void Help_1()
{
    if (!BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB)
        BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB = BSResource_EntryDB_LipSynchAnimDB_DBTraits_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_LipSynchAnimDB);
}

void LipSynchAnimDB_InitSDM()
{
    Scope scope(0x56);
    void* proot = 0;
    Help_1();
    BSResource_GetLocationRoot(&proot, false);
    BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB->root = proot;
    BSResource_RegisterDBForExtension(LipSynchAnimDB_LipID_at_4, BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB);
    BSResource_RegisterDBForExtension(LipSynchAnimDB_LipVoiceID_uiExt, BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB);
}
}   // namespace ns_LipSynchAnimDB_InitSDM

// @f4 0x1401d7010  shared/misc/LipSynchAnim.cpp:1998
namespace ns_LipSynchAnimDB_Demand_ID {
// LipSynchAnimDB::Demand
// src: PC_PDB_2019 0x1401d7010


class LipSynchAnim;

template <class T, class HandlePolicy>
class BSTSmartPointer {
public:
    T* ptr;
    ~BSTSmartPointer() {
        HandlePolicy::ReleaseReader(ptr);
    }
};

namespace BSResource {

enum ErrorCode {
    kNone = 0,
    kNotExist = 1
};

struct FileID {
    uint32_t file;
    uint32_t ext;
    FileID(uint32_t aFile, uint32_t aExt);
};

struct ID : public FileID {
    uint32_t uiDir;
    ID(uint32_t aFile, uint32_t aExt, uint32_t aDir)
        : FileID(aFile, aExt), uiDir(aDir) {}
};

namespace SDirectory2 {
class Cursor;
struct ReaderHandlePolicy {
    static void ReleaseReader(Cursor* apCursor);
};
BSTSmartPointer<Cursor, ReaderHandlePolicy> GetReader();
bool Exists(Cursor& arCursor, const ID& arID);
} // namespace SDirectory2

template <class EntryT>
struct CursorInitializer {
    BSTSmartPointer<SDirectory2::Cursor, SDirectory2::ReaderHandlePolicy>& reader;
    explicit CursorInitializer(BSTSmartPointer<SDirectory2::Cursor, SDirectory2::ReaderHandlePolicy>& arReader)
        : reader(arReader) {}
};

template <class DataT, class CArgsT>
class Entry;

template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    RHandleType& operator=(EntryT* apEntry);
};

template <class TraitsT>
class EntryDB;

template <class DBTraitsT, class EntryDBT>
struct EntryDBTraits {
    struct CArgs {};
};

} // namespace BSResource

namespace LipSynchAnimDB {

struct DBTraits {
    struct ArgsType {};
};

typedef BSResource::EntryDB<DBTraits> EntryDBType;
typedef BSResource::EntryDBTraits<DBTraits, EntryDBType> TraitsType;
typedef BSResource::Entry<LipSynchAnim*, TraitsType::CArgs> EntryType;
typedef BSResource::RHandleType<EntryType, EntryDBType> HandleType;

} // namespace LipSynchAnimDB

extern "C" {
extern uint8_t bEnableLipLookup_uValue_str;
extern uint32_t LipSynchAnimDB_LipID_at_4;
extern uint32_t LipSynchAnimDB_LipVoiceID_uiExt;
extern LipSynchAnimDB::EntryDBType* BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;

LipSynchAnimDB::EntryType* BSResource_REntryCache_AcquireIfExist_LipSynchAnim(void* apCache, const BSResource::ID& arID);
void BSResource_SDirectory2_HandlePolicy_ReleaseReader(BSResource::SDirectory2::Cursor* apCursor);
bool LipSynchAnimDB_WavEquivExists(const BSResource::ID& arID);

// Cache primitives for the out-of-line REntryCache::Acquire template instantiation.
void EntryCache_Lock(void* apCache);
void EntryCache_Unlock(void* apCache);
LipSynchAnimDB::EntryType* EntryCache_FindBucket(void* apCache, const BSResource::ID& arID, uint32_t aBucket);
LipSynchAnimDB::EntryType* EntryCache_Allocate(void* apCache, const BSResource::ID& arID);
bool EntryCache_TryEvict(void* apCache, uint32_t aBucket);
void EntryCache_InitFromCursor(LipSynchAnimDB::EntryType* apEntry, BSResource::SDirectory2::Cursor* apCursor);
void EntryCache_Insert(void* apCache, LipSynchAnimDB::EntryType* apEntry, uint32_t aBucket);
void EntryCache_AddRef(LipSynchAnimDB::EntryType* apEntry);
void EntryCache_Rehash(void* apCache, uint32_t aNewSize);

// REntryCache::Acquire<CursorInitializer<Entry>> is a header-defined template whose
// out-of-line body lets the compiler prove arInit does not escape into the returned Entry*.
LipSynchAnimDB::EntryType* BSResource_REntryCache_Acquire_lambda_a586cead(
    void* apCache,
    const BSResource::ID& arID,
    const BSResource::CursorInitializer<LipSynchAnimDB::EntryType>& arInit)
{
    BSResource::SDirectory2::Cursor* pCursor = arInit.reader.ptr;
    uint32_t hash = arID.file ^ arID.ext ^ arID.uiDir;
    uint32_t bucket = hash & 0x3Fu;
    EntryCache_Lock(apCache);
    LipSynchAnimDB::EntryType* pEntry = EntryCache_FindBucket(apCache, arID, bucket);
    if (pEntry) {
        EntryCache_AddRef(pEntry);
        EntryCache_Unlock(apCache);
        return pEntry;
    }
    for (uint32_t probe = 0; probe < 64; ++probe) {
        uint32_t idx = (bucket + probe) & 0x3Fu;
        pEntry = EntryCache_FindBucket(apCache, arID, idx);
        if (pEntry) {
            EntryCache_AddRef(pEntry);
            EntryCache_Unlock(apCache);
            return pEntry;
        }
        if (EntryCache_TryEvict(apCache, idx)) {
            pEntry = EntryCache_Allocate(apCache, arID);
            if (pEntry) {
                EntryCache_InitFromCursor(pEntry, pCursor);
                EntryCache_Insert(apCache, pEntry, idx);
                EntryCache_AddRef(pEntry);
                EntryCache_Unlock(apCache);
                return pEntry;
            }
        }
    }
    EntryCache_Rehash(apCache, 128);
    pEntry = EntryCache_Allocate(apCache, arID);
    if (pEntry) {
        EntryCache_InitFromCursor(pEntry, pCursor);
        EntryCache_Insert(apCache, pEntry, bucket);
        EntryCache_AddRef(pEntry);
    }
    EntryCache_Unlock(apCache);
    return pEntry;
}
}

inline void BSResource::SDirectory2::ReaderHandlePolicy::ReleaseReader(Cursor* apCursor) {
    BSResource_SDirectory2_HandlePolicy_ReleaseReader(apCursor);
}

namespace BSResource {

template <class TraitsT>
class EntryDBBase {
protected:
    ErrorCode DemandEntry(
        const char* apName,
        LipSynchAnimDB::EntryType* apEntry,
        LipSynchAnimDB::HandleType& arHandle,
        const LipSynchAnimDB::DBTraits::ArgsType& arArgs,
        bool abAsync);

public:
    uint8_t basePad[0x80];
    uint8_t cache[0x80];

    LipSynchAnimDB::EntryType* AcquireEntry(const ID& arID) {
        LipSynchAnimDB::EntryType* pEntry = BSResource_REntryCache_AcquireIfExist_LipSynchAnim(cache, arID);
        if (!pEntry) {
            BSTSmartPointer<SDirectory2::Cursor, SDirectory2::ReaderHandlePolicy> reader = SDirectory2::GetReader();
            if (SDirectory2::Exists(*reader.ptr, arID)) {
                pEntry = BSResource_REntryCache_Acquire_lambda_a586cead(cache, arID, CursorInitializer<LipSynchAnimDB::EntryType>(reader));
            }
        }
        return pEntry;
    }

    ErrorCode Demand(const ID& arID, LipSynchAnimDB::HandleType& arHandle) {
        ErrorCode err = kNotExist;
        LipSynchAnimDB::EntryType* pEntry = AcquireEntry(arID);
        if (pEntry) {
            if (arHandle.pEntry == pEntry) {
                arHandle = 0;
            }
            LipSynchAnimDB::DBTraits::ArgsType args;
            err = DemandEntry(0, pEntry, arHandle, args, false);
        }
        return err;
    }
};

struct IEntryDB {
    uint8_t pad00[0x100];
};

template <>
class EntryDB<LipSynchAnimDB::DBTraits> : public IEntryDB, public EntryDBBase<LipSynchAnimDB::TraitsType> {
};

} // namespace BSResource

namespace LipSynchAnimDB {

// src: PC_PDB_2019 0x1401d7010
BSResource::ErrorCode Demand(const BSResource::ID& arID, HandleType& arHandle) {
    BSResource::ErrorCode err = BSResource::kNotExist;
    if (bEnableLipLookup_uValue_str) {
        BSResource::ID id(arID.file, LipSynchAnimDB_LipID_at_4, arID.uiDir);
        err = BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB->Demand(id, arHandle);
    }
    bool blookForFuz = (err == BSResource::kNotExist) ? !LipSynchAnimDB_WavEquivExists(arID) : false;
    if (blookForFuz) {
        BSResource::ID id(arID.file, LipSynchAnimDB_LipVoiceID_uiExt, arID.uiDir);
        return BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB->Demand(id, arHandle);
    }
    return err;
}

} // namespace LipSynchAnimDB
}   // namespace ns_LipSynchAnimDB_Demand_ID

// @f4 0x1401d7270  shared/misc/LipSynchAnim.cpp:2048
namespace ns_LipSynchAnimDB_LipAudioInterface_Request {
class LipSynchAnim;

namespace BSExternalAudioIO {

struct BSIntrusiveRefCounted {
    uint32_t uiRefCount;

    uint32_t IncRef() {
        return static_cast<uint32_t>(_InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)));
    }
};

struct ExternalLoad : public BSIntrusiveRefCounted {
    uint32_t uiBufferSize;
    uint32_t uiSourceSize;
    uint32_t uiStreamOffset;
    void* pBuffer;
};

class ExternalIOInterface {
public:
    virtual ~ExternalIOInterface();
    virtual int Request(const void* arNameID, ExternalLoad*& apPayload) const = 0;
};

} // namespace BSExternalAudioIO

class LipSynchAnim {
public:
    uint32_t uiNumFrames;
    uint32_t uiSampleRate;
    uint32_t uiDataSize;
    uint32_t uiFlags;
    void* pPhonemeData;
    void* pIntensityData;
    void* pLipData;
    bool bIsDataReady;
    BSExternalAudioIO::ExternalLoad externalLoad;
};

namespace LipSynchAnimDB {

struct DBTraits {
    struct ArgsType {
        uint64_t uiUserArgs;
    };
    struct UDBTraits {
        void* pTraitsData[32];
    };
};

} // namespace LipSynchAnimDB

class LipSynchAnimObjQueueBase {
public:
    void* pQueueStorage[896];
};

namespace BSResource {

enum ErrorCode {
    kNone = 0,
};

struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID : public FileID {
    uint32_t uiDir;
};

struct EntryBase {
    ID nameID;
    volatile uint32_t uiFlags;  // state bits 28-30, changed by the loader threads
    uint64_t stateData[2];

    bool IsLoaded() const {
        uint32_t state = uiFlags & 0x70000000u;
        return state == 0x30000000u || state == 0x40000000u;
    }
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);

    void* pRootLocation;
    uint32_t ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
};

template <class T, class ArgsT>
class Entry : public EntryBase {
public:
    T data;
};

template <class TraitsT>
class EntryDB;

template <class TraitsT, class DBT>
struct EntryDBTraits {
    struct CArgs {
        typename TraitsT::ArgsType UserArgs;
        BSFixedString NameText;
    };
    typedef typename TraitsT::UDBTraits UDBTraits;
};

template <class EntryT>
class EntryQueue {
public:
    uint32_t uiLock;
    EntryT* pHead;
    EntryT** ppTail;

    void Push(EntryT* apEntry);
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

template <class EntryT, class DBT>
class RHandleType;

typedef Entry<
    LipSynchAnim*,
    EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs
> TargetEntry;

typedef RHandleType<TargetEntry, EntryDB<LipSynchAnimDB::DBTraits> > TargetHandle;

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };
};

template <class HandleT, uint32_t N>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, N>::StreamRequest ReqT;
    typedef EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs ArgsT;

    ReqT* pTableA[N * 2];
    LipSynchAnimObjQueueBase Queue;
    ArgsT CArgsA[N];
    uint32_t uiSchedProtect;
    uint32_t uiSchedFlags[15];
    ReqT RescheduleSearchRequest;
    volatile uint32_t uiIDGen;
    uint32_t uiReserved;
    ReqT* pRoot;
    ReqT* pLowest;
    ReqT* pTombstone;
    uint32_t uiTableActive;
    void* pStreamerTail[7];
};

template <class TraitsT, class EntryT>
struct REntryCache {
    uint32_t uiCacheSize;
    void* pCacheTable;
    uint64_t uiMask;
    uint32_t uiCount;
    uint32_t uiEntryCount;
    void* pCacheAux[12];
};

struct IEntryDB {
    virtual ~IEntryDB();
    void* pInterfaceState[3];
};

template <class Traits, class EntryT>
struct EntryDBBase : public IEntryDB, public EntryDBBaseUtil, public Traits::UDBTraits {
    void* pBaseReserved[14];
    REntryCache<Traits, EntryT> Cache;
    Streamer<TargetHandle, 64> Stream;
    EntryBucketQueue<EntryT, 2> ReleaseQueue;
};

template <>
class EntryDB<LipSynchAnimDB::DBTraits>
    : public EntryDBBase<
          EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >,
          TargetEntry> {
};

} // namespace BSResource

extern "C" BSResource::EntryDB<LipSynchAnimDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;

namespace BSResource {

template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;

    RHandleType() : pEntry(nullptr) {}
    ~RHandleType() {
        if (pEntry) {
            DBT* db = BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;
            if (EntryDBBaseUtil::ReleaseEntryAction(pEntry)) {
                db->ReleaseQueue.Push(pEntry);
            }
        }
    }

    operator bool() const { return pEntry != nullptr; }
    EntryT* operator->() const { return pEntry; }
};

} // namespace BSResource

namespace LipSynchAnimDB {

BSResource::ErrorCode Request(const BSResource::ID& arNameID, BSResource::TargetHandle& arHandle);

class LipAudioInterface : public BSExternalAudioIO::ExternalIOInterface {
public:
    virtual ~LipAudioInterface();
    virtual BSResource::ErrorCode Request(const BSResource::ID& arNameID, BSExternalAudioIO::ExternalLoad*& apPayload) const;
};

} // namespace LipSynchAnimDB

// src: PC_PDB_2019 0x1401d7270
BSResource::ErrorCode LipSynchAnimDB::LipAudioInterface::Request(
    const BSResource::ID& arNameID,
    BSExternalAudioIO::ExternalLoad*& apPayload) const
{
    BSResource::TargetHandle hlipAnim;
    BSResource::ErrorCode result = LipSynchAnimDB::Request(arNameID, hlipAnim);
    if (result == BSResource::kNone && hlipAnim && hlipAnim->IsLoaded()) {
        BSResource::TargetEntry* pEntry = hlipAnim.pEntry;
        if (pEntry->data) {
            pEntry->data->externalLoad.IncRef();
            apPayload = &pEntry->data->externalLoad;
        }
    }
    return result;
}
}   // namespace ns_LipSynchAnimDB_LipAudioInterface_Request

// @f4 0x1401d9d10  bsresource/bsresourcestreamer.h:380
namespace ns_BSResource_Streamer_ConsumeToSchedule_LipSynchAnim {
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

extern BSResource::StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next_LipSynchAnim(void* queue);
extern void BSResource_Streamer_ScheduleRequest_LipSynchAnim(void* streamer, BSResource::StreamRequest* req);

namespace BSResource {

struct Streamer {
    StreamRequest* pTableA[0x80];
    uint8_t padTable[0x1000];
    uint8_t kQueue[0x1000];
    LightLock SchedProtect;
    uint8_t padLock[0x94];
    StreamRequest* pTombstone;
    uint32_t TableActive;

    bool ConsumeToSchedule(StreamRequest** appDeadHead);
};

// Drains pending stream requests from the lockless queue and schedules active entries.
// src: PC_PDB_2019 0x1401d9d10
bool Streamer::ConsumeToSchedule(StreamRequest** appDeadHead) {
    AutoLightLock guard(SchedProtect);
    bool bScheduled = false;

    for (StreamRequest* preq = BSTLocklessQueue_PtrMultiProdCons_Next_LipSynchAnim(kQueue); preq != 0; preq = BSTLocklessQueue_PtrMultiProdCons_Next_LipSynchAnim(kQueue)) {
        _mm_mfence();
        Entry* pEntry = preq->pEntry;
        if (pEntry) {
            uint32_t state = pEntry->Ctrl & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000 && state != 0x50000000) {
                BSResource_Streamer_ScheduleRequest_LipSynchAnim(this, preq);
                uint32_t idx = (uint32_t)(((uintptr_t)preq->pEntry >> 4) & 0x7f);
                uint32_t slot = 0x80;
                uint32_t probes = 0x80;
                do {
                    if (probes == 0) {
                        break;
                    }
                    StreamRequest* cur = pTableA[idx];
                    if (!cur || cur == pTombstone) {
                        slot = idx;
                    }
                    idx = (idx * 5 + 1) & 0x7f;
                    --probes;
                } while (slot == 0x80);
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
}   // namespace ns_BSResource_Streamer_ConsumeToSchedule_LipSynchAnim

// @f4 0x1401da1e0  bsresource/BSResourceEntryDB.h:976
namespace ns_BSResource_EntryDBBase_EmptyLoadQueue_LipSynchAnimDB {
// src: PDB 1.10.155

class BSFixedString {
public:
    const char* data;
    BSFixedString();
    ~BSFixedString();
};

struct LipSynchAnimDB {
    struct DBTraits {};
};

namespace BSResource {
struct EntryBase {};

template <class DBTraitsT>
class EntryDB {};

template <class DBTraitsT, class EntryDBT>
struct EntryDBTraits {
    struct CArgs {
        uint64_t unk00;
        BSFixedString NameText;
    };
};

template <class DataT, class ArgsT>
class Entry : public EntryBase {};

template <class EntryT, class EntryDBT>
class RHandleType {};

template <class HandleT, unsigned int N>
class Streamer {
public:
    typedef Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> EntryT;
    typedef EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits>>::CArgs ArgsT;
    EntryT* PopBestRequest(ArgsT& args);
};

template <class EntryT>
class EntryQueue {
public:
    uint8_t unk00[0x18];
    void Push(EntryT* pEntry);
};

class EntryDBBaseUtil {
public:
    enum TryFailAction {
        kAction0 = 0
    };
    static TryFailAction TryFailEntryAction(EntryBase* pEntry);
};

template <class TraitsT>
class EntryDBBase {
public:
    typedef Entry<LipSynchAnim*, typename TraitsT::CArgs> EntryT;
    uint8_t unk00[0x100];
    Streamer<RHandleType<EntryT, EntryDB<LipSynchAnimDB::DBTraits>>, 64> streamer;
    uint8_t unk101[0x2600 - 0x101];
    struct Queues {
        EntryQueue<EntryT> Buckets[2];
        volatile uint32_t uiStep;
        __forceinline EntryQueue<EntryT>& Next() { uint32_t s = uiStep + 1U; return Buckets[static_cast<size_t>(s) & 1U]; }
    } queues;

    void EmptyLoadQueue();
};
}

template <>
void BSResource::EntryDBBase<BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>>::EmptyLoadQueue() {
    typedef EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits>>::CArgs ArgsT;
    ArgsT cargs;
    while (EntryT* pentry = streamer.PopBestRequest(cargs)) {
        if (EntryDBBaseUtil::TryFailEntryAction(pentry) == ::BSResource::EntryDBBaseUtil_TryFailAction::TFA_RELEASE) {
            queues.Next().Push(pentry);
        }
    }
}
}   // namespace ns_BSResource_EntryDBBase_EmptyLoadQueue_LipSynchAnimDB

// @f4 0x1401da780  bsresource/BSResourceEntryDB.h:653
namespace ns_BSResource_EntryDBBase_LoadEntryFromQueue_LipSynchAnimDB {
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

class BSIStream {
public:
    BSIStream(const BSTSmartPointer<BSResource::Stream>& aspStream, bool abFlag);
    virtual ~BSIStream();
    uint64_t streamData[3];
};

class LipSynchAnim {
public:
    static LipSynchAnim* LoadFromStream(BSIStream& arStream);
};

namespace LipSynchAnimDB {
struct DBTraits {
    typedef LipSynchAnim* DataType;
    struct ArgsType {
    };
    static void Create(
        BSTSmartPointer<BSResource::Stream>& aspStream,
        const char*,
        const ArgsType&,
        DataType& arData) {
        BSIStream kStream(aspStream, true);
        arData = LipSynchAnim::LoadFromStream(kStream);
    }
};
}  // namespace LipSynchAnimDB

namespace BSResource {
template <class Traits>
struct EntryDBBase : public EntryDBBaseUtil, public Traits::UDBTraits {
    typedef Entry<typename Traits::DataType, typename Traits::CArgs> EntryType;

    __declspec(align(128)) uint64_t ECache[16];
    uint64_t EStreamer[1184];
    EntryBucketQueue<EntryType, 2> ReleaseQueue;

private:
    bool LoadEntryFromQueue(EntryType* apEntry, const typename Traits::CArgs& arArgs, bool abSkipIfBusy);
};
}  // namespace BSResource

// src: PC_PDB_2019 0x1401da780
template <>
bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits> > >::LoadEntryFromQueue(
    EntryType* apEntry,
    const BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs& arArgs,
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
        LipSynchAnimDB::DBTraits::Create(pcurr, pName, arArgs.UserArgs, apEntry->Data);
        if (PostLoadEntryFromQueueAction(apEntry) == ::BSResource::EntryDBBaseUtil_LoadFromQueueAction::LFQA_RELEASE) {
            ReleaseQueue.Push(apEntry);
        }
        bLoaded = true;
    }
    return bLoaded;
}
}   // namespace ns_BSResource_EntryDBBase_LoadEntryFromQueue_LipSynchAnimDB

// @f4 0x1401daaa0  bsresource/bsresourcestreamer.h:598
namespace ns_BSResource_Streamer_PopBestRequest_LipSynchAnim {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t Ctrl;
};

struct StreamRequest {
    uint64_t KeyHigh;
    uint64_t pad08;
    StreamRequest* pLeft;
    StreamRequest* pRight;
    uint64_t pad20;
    uintptr_t ParentAndBlack;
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

struct BSFixedString {
    const char* pData;
    BSFixedString& operator=(const BSFixedString& rhs);
};

struct CArgs {
    uint64_t pad0;
    BSFixedString NameText;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule_LipSynchAnim(void* streamer, BSResource::StreamRequest** appDeadHead);
extern BSResource::StreamRequest* BSResource_Streamer_PruneHeadProcessed_LipSynchAnim(void* streamer, BSResource::StreamRequest** appDeadHead);
extern void* BSFixedString_operator_assign(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove_LipSynchAnim(BSResource::StreamRequest* pReq);
extern void BSResource_Streamer_ReleaseRequestList_LipSynchAnim(void* streamer, BSResource::StreamRequest*& arpDeadHead);

inline BSResource::BSFixedString& BSResource::BSFixedString::operator=(const BSResource::BSFixedString& rhs) {
    BSFixedString_operator_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x400];
    StreamRequest aRequests[1];
    uint8_t padMid[0x1bc0];
    CArgs CArgsA[64];
    LightLock SchedProtect;
    uint8_t padLock[0x8c];
    StreamRequest* pLowest;
    StreamRequest* volatile pTombstone;
    uint32_t TableActive;

    Entry* PopBestRequest(CArgs* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x1401daaa0
Entry* Streamer::PopBestRequest(CArgs* arArgsResult) {
    Entry* pentry = 0;
    StreamRequest* pdead = 0;

    BSResource_Streamer_ConsumeToSchedule_LipSynchAnim(this, &pdead);
    do {
        {
            AutoLightLock guard(SchedProtect);
            StreamRequest* preq = BSResource_Streamer_PruneHeadProcessed_LipSynchAnim(this, &pdead);
            if (preq) {
                pentry = preq->pEntry;
                arArgsResult->NameText = CArgsA[(uint32_t)(preq - aRequests)].NameText;
                preq->pEntry = 0;
                if (preq == pLowest) {
                    StreamRequest* right = preq->pRight;
                    StreamRequest* cur = preq;
                    StreamRequest* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest* parent = (StreamRequest*)(cur->ParentAndBlack & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest*)(parent->ParentAndBlack & ~uintptr_t(1));
                            }
                        }
                    }
                    pLowest = next;
                }
                BSTIntrusiveRBTree_Remove_LipSynchAnim(preq);
                StreamRequest** ppSlot = preq->ppTableSlot;
                *ppSlot = pTombstone;
                StreamRequest* oldHead = pdead;
                preq->ppTableSlot = 0;
                --TableActive;
                pdead = preq;
                preq->pRight = oldHead;
            }
        }
    } while (!pentry && BSResource_Streamer_ConsumeToSchedule_LipSynchAnim(this, &pdead));

    BSResource_Streamer_ReleaseRequestList_LipSynchAnim(this, pdead);
    return pentry;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopBestRequest_LipSynchAnim

// @f4 0x1401dad30  bsresource/bsresourcestreamer.h:626
namespace ns_BSResource_Streamer_PopRequestIfSameOrBetter_LipSynchAnim {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t Ctrl;
};

struct StreamRequest {
    uint64_t KeyHigh;
    uint64_t pad08;
    StreamRequest* pLeft;
    StreamRequest* pRight;
    uint64_t pad20;
    uintptr_t ParentAndBlack;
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

struct BSFixedString {
    const char* pData;
    BSFixedString& operator=(const BSFixedString& rhs);
};

struct CArgs {
    uint64_t pad0;
    BSFixedString NameText;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule_LipSynchAnim(void* streamer, BSResource::StreamRequest** appDeadHead);
extern BSResource::StreamRequest* BSResource_Streamer_PruneHeadProcessed_LipSynchAnim(void* streamer, BSResource::StreamRequest** appDeadHead);
extern void* BSFixedString_operator_assign(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove_LipSynchAnim(BSResource::StreamRequest* pReq);
extern void BSResource_Streamer_ReleaseRequestList_LipSynchAnim(void* streamer, BSResource::StreamRequest*& arpDeadHead);

inline BSResource::BSFixedString& BSResource::BSFixedString::operator=(const BSResource::BSFixedString& rhs) {
    BSFixedString_operator_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x400];
    StreamRequest aRequests[1];
    uint8_t padMid[0x1bc0];
    CArgs CArgsA[64];
    LightLock SchedProtect;
    uint8_t padLock[0x8c];
    StreamRequest* pLowest;
    StreamRequest* volatile pTombstone;
    uint32_t TableActive;

    Entry* PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs* apArgs);
};

// Pops the highest-priority stream request if its priority is at least as urgent as auiPriority.
// src: PC_PDB_2019 0x1401dad30
Entry* Streamer::PopRequestIfSameOrBetter(uint32_t aPriority, CArgs* arArgsResult) {
    Entry* pentry = 0;
    StreamRequest* pdead = 0;

    BSResource_Streamer_ConsumeToSchedule_LipSynchAnim(this, &pdead);
    do {
        {
            AutoLightLock guard(SchedProtect);
            StreamRequest* preq = BSResource_Streamer_PruneHeadProcessed_LipSynchAnim(this, &pdead);
            if (preq && (uint32_t)(preq->KeyHigh >> 32) <= aPriority) {
                pentry = preq->pEntry;
                arArgsResult->NameText = CArgsA[(uint32_t)(preq - aRequests)].NameText;
                preq->pEntry = 0;
                if (preq == pLowest) {
                    StreamRequest* right = preq->pRight;
                    StreamRequest* cur = preq;
                    StreamRequest* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest* parent = (StreamRequest*)(cur->ParentAndBlack & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest*)(parent->ParentAndBlack & ~uintptr_t(1));
                            }
                        }
                    }
                    pLowest = next;
                }
                BSTIntrusiveRBTree_Remove_LipSynchAnim(preq);
                StreamRequest** ppSlot = preq->ppTableSlot;
                *ppSlot = pTombstone;
                StreamRequest* oldHead = pdead;
                preq->ppTableSlot = 0;
                --TableActive;
                pdead = preq;
                preq->pRight = oldHead;
            }
        }
    } while (!pentry && BSResource_Streamer_ConsumeToSchedule_LipSynchAnim(this, &pdead));

    BSResource_Streamer_ReleaseRequestList_LipSynchAnim(this, pdead);
    return pentry;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopRequestIfSameOrBetter_LipSynchAnim

// @f4 0x1401db230  bsresource/BSResourceEntryDB.h:549
namespace ns_BSResource_EntryDBBase_QueueToStreamer_LipSynchAnimDB {
// A string whose storage is shared and lifetime-managed by the BSFixedString routines.
class BSFixedString
{
public:
    BSFixedString(const char* text);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// The lip-synch database passes no per-request user arguments: this tag type is empty.
struct ArgsType
{
};

// What a streamer request carries for an entry: the user arguments and the name to look it up by.
struct BSResource_EntryDBTraits_CArgs
{
    ArgsType UserArgs;
    BSFixedString NameText;

    BSResource_EntryDBTraits_CArgs(const ArgsType& userArgs, const BSFixedString& nameText)
        : UserArgs(userArgs), NameText(nameText)
    {
    }
};

// A resource name: file, extension and directory hashes.
struct ID
{
    uint32_t uiFile;  // src: PDB 1.10.155 (BSResource::FileID)
    uint32_t uiExt;   // src: PDB 1.10.155 (BSResource::FileID)
    uint32_t uiDir;   // src: PDB 1.10.155 (BSResource::ID)
};

// The control word states of an entry live in bits 28 to 30 of Ctrl.
const uint32_t kEntryCtrlStateMask = 0x70000000;
const uint32_t kEntryCtrlStreaming = 0x30000000;

// A lip-synch animation database entry.
struct BSResource_Entry
{
    ID NameID;  // src: PDB 1.10.155 (BSResource::EntryBase)
    uint32_t Ctrl;        // src: PDB 1.10.155 (BSTAtomicValue<unsigned int>::Value)
    void* pStream;        // src: PDB 1.10.155 (BSResource::EntryBase)
    BSResource_Entry* pNext;
    void* Data;
    uint32_t UserFlags;
};

// The streamer that owns the queued entries, at 0x100 in the database base.
struct AnimStreamer
{
    void* state[7];
};

// The lip-synch animation database base.
struct BSResource_EntryDBBase
{
    char cache[0x100];          // REntryCache plus the shared base state
    AnimStreamer EStreamer;     // src: PDB 1.10.155
};

bool BSResource_Streamer_Request_LipSynchAnim(AnimStreamer* streamer, BSResource_Entry* entry, unsigned int priority, const BSResource_EntryDBTraits_CArgs& args);
bool BSResource_EntryDBBase_PopIfSameOrBetter_LipSynchAnimDB(BSResource_EntryDBBase* self, unsigned int priority, bool sameOrBetter);
void BSResource_EntryDBBase_LoadEntryFromQueue_LipSynchAnimDB(BSResource_EntryDBBase* self, BSResource_Entry* entry, const BSResource_EntryDBTraits_CArgs& args, bool fromQueue);

int BSResource_EntryDBBase_QueueToStreamer_LipSynchAnimDB(BSResource_EntryDBBase* self, const char* apNameText, BSResource_Entry* apEntry, unsigned int aPriority,
                  const ArgsType& arUserArgs)
{
    BSResource_EntryDBTraits_CArgs cargs(arUserArgs, BSFixedString(apNameText));

    unsigned int popPriority = aPriority ? aPriority - 1 : 0;
    int eresult = 6;
    if (!BSResource_Streamer_Request_LipSynchAnim(&self->EStreamer, apEntry, aPriority, cargs))
    {
        do
        {
            if (!BSResource_EntryDBBase_PopIfSameOrBetter_LipSynchAnimDB(self, popPriority, true))
            {
                BSResource_EntryDBBase_LoadEntryFromQueue_LipSynchAnimDB(self, apEntry, cargs, false);
                eresult = (apEntry->Ctrl & kEntryCtrlStateMask) != kEntryCtrlStreaming;
                break;
            }
        } while (!BSResource_Streamer_Request_LipSynchAnim(&self->EStreamer, apEntry, aPriority, cargs));
    }
    return eresult;
}
}   // namespace ns_BSResource_EntryDBBase_QueueToStreamer_LipSynchAnimDB

// @f4 0x1401db330  bsresource/bsresourcestreamer.h:289
namespace ns_BSResource_Streamer_ReleaseRequest_LipSynchAnim {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace LipSynchAnimDB { struct DBTraits {}; }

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
typedef Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<LipSynchAnimDB::DBTraits> > TargetHandle;
template <>
class EntryDB<LipSynchAnimDB::DBTraits> {
public:
    uint8_t unk00[0x2700];
    EntryBucketQueue<TargetEntry, 2> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x600];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<LipSynchAnimDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;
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
        uint64_t UserArgs;
        BSFixedString NameText;
    };
    uint8_t unk00[0x400];
    ReqT aRequests[M];
    uint8_t unkGap1[0x600];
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

// src: PC_PDB_2019 0x1401db330
template <>
void BSResource::Streamer<BSResource::TargetHandle, 64>::ReleaseRequest(
    BSResource::StreamerTraits<BSResource::TargetHandle, 64>::StreamRequest* apReq)
{
    ReleaseRequestImpl(apReq);
}
}   // namespace ns_BSResource_Streamer_ReleaseRequest_LipSynchAnim

// @f4 0x1401db3e0  bsresource/bsresourcestreamer.h:298
namespace ns_BSResource_Streamer_ReleaseRequestList_LipSynchAnim {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace LipSynchAnimDB { struct DBTraits {}; }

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
typedef Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<LipSynchAnimDB::DBTraits> > TargetHandle;
template <>
class EntryDB<LipSynchAnimDB::DBTraits> {
public:
    uint8_t unk00[0x2700];
    EntryBucketQueue<TargetEntry, 2> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x600];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<LipSynchAnimDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;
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
        uint64_t UserArgs;
        BSFixedString NameText;
    };
    uint8_t unk00[0x400];
    ReqT aRequests[M];
    uint8_t unkGap1[0x600];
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

// src: PC_PDB_2019 0x1401db3e0
template <>
void BSResource::Streamer<BSResource::TargetHandle, 64>::ReleaseRequestList(
    BSResource::StreamerTraits<BSResource::TargetHandle, 64>::StreamRequest*& apHead)
{
    typedef BSResource::StreamerTraits<BSResource::TargetHandle, 64>::StreamRequest ReqT;
    ReqT* pCur = apHead;
    while (pCur) {
        ReqT* pNext = pCur->pRight;
        ReleaseRequestImpl(pCur);
        pCur = pNext;
    }
    apHead = 0;
}
}   // namespace ns_BSResource_Streamer_ReleaseRequestList_LipSynchAnim

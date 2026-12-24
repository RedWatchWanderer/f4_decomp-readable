// Functions of bsanimation/BShkbHkxDB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "Setting.h"

// @f4 0x1414aa3b0
namespace ns_BSResource_EntryDB_BShkbHkxDB_DBTraits_dtor {
// Vtable of the BShkbHkxDB entry database.  src: RTTI (class key)
extern "C" char BSResource_EntryDB_BShkbHkxDB_DBTraits_vftable[];

// Global database lock word.  src: reasoned name
extern "C" uint64_t BSTSingletonSDMBase_pinstanceS;

// Base constructor of the database body.  src: reasoned name
void BSResource_EntryDBBase_EmptyLoadQueue_BShkbHkxDB(void* body);

// Destroys one bucket of the fixed entry table.  src: reasoned name
void BSResource_EntryBucketQueue_Process_lambda_f56b1bd9(void* bucket, void** context);

// Destroys the resource collection at +0x80.  src: reasoned name
void BSResource_REntryCache_Clear_TESDataHandler(void* collection);

// Releases the handle stored at +0x88.  src: reasoned name
void BSResource_DAP_Deallocate(void* handle);

// Base class of the database; its destructor is the remaining teardown.  src: reasoned name
class _BSResource_IEntryDB_dtor {
public:
    ~_BSResource_IEntryDB_dtor() throw();
};

// Fixed string member.  src: reasoned name
class BSFixedString {
public:
    ~BSFixedString() throw();

    void* data;
};

// One entry of the fixed chunk table: two fixed strings and a link.  src: reasoned name
struct ChunkEntry {
    BSFixedString name;     // +0
    BSFixedString path;     // +8
    void* link;             // +0x10
};

// Database object torn down here.  src: reasoned name
class HkxDatabase : public _BSResource_IEntryDB_dtor {
public:
    ~HkxDatabase();

    void** vtable;          // +0
    char pad008[0xf8];
    char body[1];           // +0x100
};

// Destroys the BShkbHkxDB entry database.  src: reasoned name
HkxDatabase::~HkxDatabase()
{
    char* data = (char*)this + 0x100;
    vtable = (void**)BSResource_EntryDB_BShkbHkxDB_DBTraits_vftable;
    BSResource_EntryDBBase_EmptyLoadQueue_BShkbHkxDB(data);

    void* context = data;
    uint64_t buckets = 0x20;
    do {
        BSResource_EntryBucketQueue_Process_lambda_f56b1bd9(data + 0x22600, &context);
    } while (--buckets);

    BSTSingletonSDMBase_pinstanceS = buckets;

    ChunkEntry* entry = (ChunkEntry*)(data + 0x22508);
    int32_t remaining = 0x3ff;
    do {
        --entry;
        entry->~ChunkEntry();
    } while (--remaining >= 0);

    BSResource_REntryCache_Clear_TESDataHandler(data + 0x80);
    BSResource_DAP_Deallocate(*(void**)(data + 0x88));
}
}   // namespace ns_BSResource_EntryDB_BShkbHkxDB_DBTraits_dtor

// @f4 0x1414ab500
namespace ns_BSQueuedResourceCollection_BSResource_EntryDB_BShkbHkxDB_DBTraits_2_Add {
class BSFixedString
{
public:
    BSFixedString(BSFixedString&& amOther);
    ~BSFixedString();

    struct BSStringPoolEntry* pData;
};

class BSAnimationDBData;

namespace BShkbHkxDB
{
    struct DBTraits;
}

namespace BSResource
{
    // Common base of the entries a resource database hands out. // src: PC_PDB_2019
    struct EntryBase
    {
    };

    // Helpers shared by every resource database. // src: PC_PDB_2019
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    // Per-database traits; CArgs carries the request arguments into the entry. // src: PC_PDB_2019
    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    // One loaded resource of type T. // src: PC_PDB_2019
    template <class T, class T_CArgs>
    class Entry : public EntryBase
    {
    };

    // A locked queue of entries. // src: PC_PDB_2019
    template <class T_Entry>
    class EntryQueue
    {
    public:
        void Push(T_Entry* apEntry);

        // Field names reasoned: a lock word, then the head and the tail link of the list.
        uint32_t uiLock;
        T_Entry* pHead;
        T_Entry** ppTail;
    };

    // N rotating queues; an entry pushed with offset k lands k buckets after the current one.
    // src: PC_PDB_2019 (EntryBucketQueue<T,N>::Push)
    template <class T_Entry, uint32_t N>
    class EntryBucketQueue
    {
    public:
        void Push(T_Entry* apEntry, uint32_t auiOffset)
        {
            uint32_t uiBucket = auiOffset;
            uiBucket += uiCurrentBucket;
            Buckets[uiBucket % N].Push(apEntry);
        }

        EntryQueue<T_Entry> Buckets[N];
        volatile uint32_t uiCurrentBucket;
    };

    template <class T_DBTraits>
    class EntryDB;

    template <class T_Entry, class T_EntryDB>
    class RHandleType;

    typedef Entry<BSAnimationDBData*, EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits> >::CArgs> HkxEntry;

    // State shared by the databases of one entry type. // src: PC_PDB_2019
    template <class T_Traits>
    struct EntryDBBase : public EntryDBBaseUtil
    {
        // An entry whose last handle went away waits a full turn of the release queue.
        void Release(HkxEntry* apEntry)
        {
            if (ReleaseEntryAction(apEntry))
            {
                ReleaseQueue.Push(apEntry, 31);
            }
        }

        uint8_t pad0[0x22600];
        EntryBucketQueue<HkxEntry, 32> ReleaseQueue;
    };

    // src: RTTI (the first base of EntryDB)
    class IEntryDB
    {
    public:
        uint8_t pad0[0x100];
    };

    // A resource database. // src: PC_PDB_2019
    template <class T_DBTraits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<T_DBTraits, EntryDB<T_DBTraits> > >
    {
    public:
        typedef RHandleType<HkxEntry, EntryDB> HandleType;

        static EntryDB* QInstance();
    };
}

// BSResource::EntryDB<BShkbHkxDB::DBTraits>::pinstanceS
extern BSResource::EntryDB<BShkbHkxDB::DBTraits>* BSTSingletonSDMBase_pinstanceS;

namespace BSResource
{
    template <class T_DBTraits>
    EntryDB<T_DBTraits>* EntryDB<T_DBTraits>::QInstance()
    {
        return BSTSingletonSDMBase_pinstanceS;
    }

    // Handle that keeps an entry of a resource database alive. // src: PC_PDB_2019
    template <class T_Entry, class T_EntryDB>
    class RHandleType
    {
    public:
        RHandleType(RHandleType&& amOther) : pEntry(amOther.pEntry) { amOther.pEntry = 0; }
        ~RHandleType()
        {
            Release(pEntry);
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
}

// The small-buffer allocator: a 31-bit capacity, a flag for the in-place buffer, then the buffer.  src: PC_PDB_2019 (names)
class BSTSmallArrayHeapAllocatorCore {
public:
    void* QBuffer() { if (uiUsingInternalBuffer) return &pBuffer; return pBuffer; }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    void* pBuffer;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

    union {
        BSTSmallArrayHeapAllocatorCore Core;
        char cStorage[N + sizeof(uint64_t)];
    } ExtendedBuffer;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(T&& amItem);
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::QBuffer())[auiIndex]; }
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: RTTI (QueuedFile, IEntryDB::PostFlushNotify bases)
class BSQueuedResourceCollectionBase
{
public:
    uint8_t pad0[0x78];
    uint32_t uiBusyCount;   // name reasoned
    uint8_t pad7C[0xC];
};

// src: PC_PDB_2019 (layout: HandlesA 0x88, BusyList 0xC8)
template <class T_EntryDB, unsigned int N>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase
{
public:
    typedef typename T_EntryDB::HandleType HandleType;

    struct HandleEntry
    {
        HandleEntry(HandleType&& amHandle, BSFixedString&& amName)
            : Handle(static_cast<HandleType&&>(amHandle)), Name(static_cast<BSFixedString&&>(amName)), uiNextBusy((unsigned int)-1)
        {
        }

        HandleType Handle;
        BSFixedString Name;
        unsigned int uiNextBusy;
    };

    void Add(HandleType&& amHandle, bool abBusy, BSFixedString&& amName);

    BSTSmallArray<HandleEntry, N> HandlesA;
    unsigned int BusyList;
};

// src: PC_PDB_2019 0x1414ab500
template <class T_EntryDB, unsigned int N>
void BSQueuedResourceCollection<T_EntryDB, N>::Add(HandleType&& amHandle, bool abBusy, BSFixedString&& amName)
{
    if (amHandle.pEntry)
    {
        unsigned int uiIndex = HandlesA.Add(HandleEntry(static_cast<HandleType&&>(amHandle), static_cast<BSFixedString&&>(amName)));
        if (abBusy)
        {
            ++uiBusyCount;
            HandlesA[uiIndex].uiNextBusy = BusyList;
            BusyList = uiIndex;
        }
    }
}

typedef BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>, 2> HkxCollection;
template void HkxCollection::Add(HkxCollection::HandleType&&, bool, BSFixedString&&);
}   // namespace ns_BSQueuedResourceCollection_BSResource_EntryDB_BShkbHkxDB_DBTraits_2_Add

// @f4 0x1414ac3b0
namespace ns_BSResource_EntryDBBase_EmptyLoadQueue_BShkbHkxDB {
class BSFixedString
{
public:
  BSFixedString();
  BSFixedString(const BSFixedString& arRHS);
  ~BSFixedString();
  void* data;
};

class BSAnimationDBData;

namespace BShkbHkxDB {
  struct DBTraits {};
}

extern "C" BSFixedString hkxDBDataName_BShkbHkxDB;

namespace BSResource {
  struct EntryBase;

  template <class D> class EntryDB;

  template <class D, class DB> struct EntryDBTraits;

  template <class T, class A> class Entry {
  public:
    typedef A ArgsType;
  };

  class EntryDBBaseUtil {
  public:
    enum TryFailAction { TFA_NONE, TFA_REQUEUE };
    static TryFailAction TryFailEntryAction(EntryBase* apEntry);
  };

  template <class T> class EntryQueue {
  public:
    void* pHead;
    void* pTail;
    uint32_t uiCount;
    void Push(T* apEntry);
  };

  template <class T, uint32_t N> class EntryBucketQueue {
  public:
    EntryQueue<T> Buckets[N];
    uint32_t uiStep;

    // Puts the entry in the bucket before the current step.
    void Push(T* apEntry) {
      const uint32_t& ruiPrev = uiStep + (N - 1);
      Buckets[ruiPrev & (N - 1)].Push(apEntry);
    }
  };

  template <class T, class DB> class RHandleType {
  public:
    typedef T EntryType;
    T* pEntry;
  };

  template <class H, int N> class Streamer {
  public:
    uint8_t unk000[0x22500];
    typename H::EntryType* PopBestRequest(typename H::EntryType::ArgsType& arArgs);
  };

  template <class Traits> class EntryDBBase;

  template <> struct EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits> > {
    struct CArgs {
      CArgs() : pUnk00(0), strUnk08(hkxDBDataName_BShkbHkxDB), strUnk10() {}
      void* pUnk00;
      BSFixedString strUnk08;
      BSFixedString strUnk10;
    };
  };
}

typedef BSResource::EntryDB<BShkbHkxDB::DBTraits> ThisDB;
typedef BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, ThisDB> ThisTraits;
typedef BSResource::Entry<BSAnimationDBData*, ThisTraits::CArgs> ThisEntry;

namespace BSResource {
  template <> class EntryDBBase<ThisTraits> : public EntryDBBaseUtil, public BShkbHkxDB::DBTraits {
  public:
    uint8_t unk1;
    uint8_t unk2;
    uint8_t unk3;
    uint32_t unk4;
    uint64_t unk8;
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
    uint64_t unk78;
    uint8_t ECache[0x80];
    Streamer<RHandleType<ThisEntry, ThisDB>, 1024> EStreamer;
    EntryBucketQueue<ThisEntry, 32> ReleaseQueue;

  protected:
    void EmptyLoadQueue();
  };
}

// src: PC_PDB_2019 0x1414ac3b0
void BSResource::EntryDBBase<ThisTraits>::EmptyLoadQueue() {
  ThisTraits::CArgs cargs;
  ThisEntry* pEntry;
  while ((pEntry = EStreamer.PopBestRequest(cargs)) != 0) {
    if (TryFailEntryAction((EntryBase*)pEntry) == TFA_REQUEUE)
      ReleaseQueue.Push(pEntry);
  }
}
}   // namespace ns_BSResource_EntryDBBase_EmptyLoadQueue_BShkbHkxDB

// @f4 0x1414ac9b0
namespace ns_BSResource_Streamer_PopBestRequest_BShkbHkxDB {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest* pLeft;
    StreamRequest* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest** ppSlot;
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
    uint64_t f0;
    BSFixedString str1;
    BSFixedString str2;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule_BGSAIWorldLocation_2(void* streamer, BSResource::StreamRequest** appDeadHead);
extern BSResource::StreamRequest* BSResource_Streamer_PruneHeadProcessed_BShkbHkxDB(void* streamer, BSResource::StreamRequest** appDeadHead);
extern void* BSFixedString_operator_assign_BSFixedString(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove_BGSAIWorldLocation_2(BSResource::StreamRequest* pReq);
extern void BSResource_Streamer_ReleaseRequestList_BGSAIWorldLocation_2(void* streamer, BSResource::StreamRequest*& arpDeadHead);

inline BSResource::BSFixedString& BSResource::BSFixedString::operator=(const BSResource::BSFixedString& rhs) {
    BSFixedString_operator_assign_BSFixedString(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x4000];
    StreamRequest aRequests[1];
    uint8_t padMid[0x183c0];
    CArgs aArgs[1024];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopBestRequest(CArgs* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x1414ac9b0
Entry* Streamer::PopBestRequest(CArgs* apArgs) {
    Entry* pResult = 0;
    StreamRequest* pDeadHead = 0;

    BSResource_Streamer_ConsumeToSchedule_BGSAIWorldLocation_2(this, &pDeadHead);
    do {
        {
            AutoLightLock guard(kLock);
            StreamRequest* pReq = BSResource_Streamer_PruneHeadProcessed_BShkbHkxDB(this, &pDeadHead);
            if (pReq) {
                pResult = pReq->pEntry;
                *apArgs = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest* right = pReq->pRight;
                    StreamRequest* cur = pReq;
                    StreamRequest* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest* parent = (StreamRequest*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove_BGSAIWorldLocation_2(pReq);
                StreamRequest** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule_BGSAIWorldLocation_2(this, &pDeadHead));

    BSResource_Streamer_ReleaseRequestList_BGSAIWorldLocation_2(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopBestRequest_BShkbHkxDB

// @f4 0x1414acb90
namespace ns_BSResource_EntryDBBase_PopIfSameOrBetter_BShkbHkxDB {
class BSFixedString
{
public:
    BSFixedString() { BSFixedString_ctor_void(); }
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void BSFixedString_ctor_void();

    void* data;
};

extern BSFixedString hkxDBDataName_BShkbHkxDB;

struct QueryCursor
{
    void* position;        // 00
    BSFixedString filter;  // 08
    BSFixedString name;    // 10

    QueryCursor() : position(0), filter(hkxDBDataName_BShkbHkxDB) {}
};

struct QueryEntry;

struct QueryTable
{
    QueryEntry* BSResource_Streamer_PopRequestIfSameOrBetter_BShkbHkxDB(uint32_t id, QueryCursor* cursor);
};

struct QueryOwner
{
    uint8_t unk000[0x100];
    QueryTable table;  // 100

    bool BSResource_EntryDBBase_LoadEntryFromQueue_BGSAIWorldLocation_2(QueryEntry* entry, QueryCursor* cursor, bool flag);
    bool BSResource_EntryDBBase_PopIfSameOrBetter_BShkbHkxDB(uint32_t id, bool flag);
};

bool QueryOwner::BSResource_EntryDBBase_PopIfSameOrBetter_BShkbHkxDB(uint32_t id, bool flag)
{
    QueryCursor cursor;
    QueryEntry* entry = table.BSResource_Streamer_PopRequestIfSameOrBetter_BShkbHkxDB(id, &cursor);
    bool found = entry != 0;
    if (found && !BSResource_EntryDBBase_LoadEntryFromQueue_BGSAIWorldLocation_2(entry, &cursor, flag)) {
        entry = table.BSResource_Streamer_PopRequestIfSameOrBetter_BShkbHkxDB(id, &cursor);
        while (entry) {
            if (BSResource_EntryDBBase_LoadEntryFromQueue_BGSAIWorldLocation_2(entry, &cursor, flag))
                break;
            entry = table.BSResource_Streamer_PopRequestIfSameOrBetter_BShkbHkxDB(id, &cursor);
        }
    }
    return found;
}
}   // namespace ns_BSResource_EntryDBBase_PopIfSameOrBetter_BShkbHkxDB

// @f4 0x1414acca0
namespace ns_BSResource_Streamer_PopRequestIfSameOrBetter_BShkbHkxDB {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest* pLeft;
    StreamRequest* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest** ppSlot;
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
    uint64_t f0;
    BSFixedString str1;
    BSFixedString str2;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule_BGSAIWorldLocation_2(void* streamer, BSResource::StreamRequest** appDeadHead);
extern BSResource::StreamRequest* BSResource_Streamer_PruneHeadProcessed_BShkbHkxDB(void* streamer, BSResource::StreamRequest** appDeadHead);
extern void* BSFixedString_operator_assign_BSFixedString(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove_BGSAIWorldLocation_2(BSResource::StreamRequest* pReq);
extern void BSResource_Streamer_ReleaseRequestList_BGSAIWorldLocation_2(void* streamer, BSResource::StreamRequest*& arpDeadHead);

inline BSResource::BSFixedString& BSResource::BSFixedString::operator=(const BSResource::BSFixedString& rhs) {
    BSFixedString_operator_assign_BSFixedString(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x4000];
    StreamRequest aRequests[1];
    uint8_t padMid[0x183c0];
    CArgs aArgs[1024];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs* apArgs);
};

// Pops the highest-priority stream request if its priority is at least as urgent as auiPriority.
// src: PC_PDB_2019 0x1414acca0
Entry* Streamer::PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs* apArgs) {
    Entry* pResult = 0;
    StreamRequest* pDeadHead = 0;

    BSResource_Streamer_ConsumeToSchedule_BGSAIWorldLocation_2(this, &pDeadHead);
    do {
        {
            AutoLightLock guard(kLock);
            StreamRequest* pReq = BSResource_Streamer_PruneHeadProcessed_BShkbHkxDB(this, &pDeadHead);
            if (pReq && (uint32_t)(pReq->uiKey >> 32) <= auiPriority) {
                pResult = pReq->pEntry;
                *apArgs = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest* right = pReq->pRight;
                    StreamRequest* cur = pReq;
                    StreamRequest* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest* parent = (StreamRequest*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove_BGSAIWorldLocation_2(pReq);
                StreamRequest** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule_BGSAIWorldLocation_2(this, &pDeadHead));

    BSResource_Streamer_ReleaseRequestList_BGSAIWorldLocation_2(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopRequestIfSameOrBetter_BShkbHkxDB

// @f4 0x1414ad1e0
namespace ns_BSResource_EntryDBBase_QueueToStreamer_BShkbHkxDB {
// src: PC_PDB_2019 0x1414ad1e0

class BSFixedString {
public:
    BSFixedString(char const* text);
    BSFixedString(BSFixedString const& other);
    ~BSFixedString();

    void* value;
};

extern "C" bool BSResource_Streamer_Request_BShkbHkxDB(void* self, void* entry, unsigned int priority, void const* args);
extern "C" bool BSResource_EntryDBBase_PopIfSameOrBetter_BShkbHkxDB(void* self, unsigned int priority, bool exact);
extern "C" bool BSResource_EntryDBBase_LoadEntryFromQueue_BGSAIWorldLocation_2(void* self, void* entry, void* args, bool flag);

namespace BShkbHkxDB {

struct DBTraits {
    struct ArgsType {
        bool* pLoadedToken;
        BSFixedString DBDataType;
    };
};

} // namespace BShkbHkxDB

namespace BSResource {

enum ErrorCode : int {
    kNone = 0,
    kLoad = 1,
    kStreamed = 6,
};

struct Entry {
    unsigned char gap[0xc];
    unsigned int flags;
};

struct Streamer {};

struct CArgs {
    bool* pLoadedToken;
    BSFixedString DBDataType;
    BSFixedString Name;

    CArgs(BShkbHkxDB::DBTraits::ArgsType const& args, BSFixedString const& name)
        : pLoadedToken(args.pLoadedToken), DBDataType(args.DBDataType), Name(name) {}
};

struct EntryDBBase {
    unsigned char gap[0x100];
    Streamer EStreamer;

    ErrorCode QueueToStreamer(char const* apNameText, Entry* apEntry, unsigned int aPriority,
                              BShkbHkxDB::DBTraits::ArgsType const& arUserArgs);
};

ErrorCode EntryDBBase::QueueToStreamer(char const* apNameText, Entry* apEntry, unsigned int aPriority,
                                       BShkbHkxDB::DBTraits::ArgsType const& arUserArgs)
{
    Streamer& streamer = EStreamer;
    CArgs cargs(arUserArgs, BSFixedString(apNameText));
    const unsigned int lowerPriority = aPriority ? aPriority - 1 : 0;
    ErrorCode result = kStreamed;

    if (!BSResource_Streamer_Request_BShkbHkxDB(&streamer, apEntry, aPriority, &cargs)) {
        for (;;) {
            if (!BSResource_EntryDBBase_PopIfSameOrBetter_BShkbHkxDB(this, lowerPriority, true)) {
                BSResource_EntryDBBase_LoadEntryFromQueue_BGSAIWorldLocation_2(this, apEntry, &cargs, false);
                result = (apEntry->flags & 0x70000000) != 0x30000000 ? kLoad : kNone;
                break;
            }
            if (!BSResource_Streamer_Request_BShkbHkxDB(&streamer, apEntry, aPriority, &cargs))
                continue;
            break;
        }
    }
    return result;
}

} // namespace BSResource
}   // namespace ns_BSResource_EntryDBBase_QueueToStreamer_BShkbHkxDB

// @f4 0x1414ad9e0
namespace ns_BSResource_Streamer_Request_BShkbHkxDB {
namespace BSStringPool { class Entry; }

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& arOther);
    BSStringPool::Entry* pData;
};

class BSAnimationDBData;

namespace BShkbHkxDB {
    struct DBTraits {
        // src: PC_PDB_2019 (BShkbHkxDB::DBTraits::ArgsType, 16 bytes)
        class ArgsType {
        public:
            bool* pLoadedToken;
            BSFixedString DBDataType;
        };
    };
}

class FileStream {
public:
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual unsigned long long GetSize();     // guess
};

namespace BSResource {
    template<class Traits> class EntryDB;
    template<class Value, class Args> class Entry;

    template<class Traits, class DB> struct EntryDBTraits {
        struct CArgs {
            CArgs() {}
            CArgs(const CArgs& arOther) : Args(arOther.Args), Name(arOther.Name) {}

            typename Traits::ArgsType Args;
            BSFixedString Name;
        };
    };

    typedef EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits> > HkxTraits;

    template<class Value>
    class Entry<Value, HkxTraits::CArgs> {
    public:
        Value pValue;                      // meaning unknown
        unsigned long long uiUnknown08;    // meaning unknown
        FileStream* pStream;
    };

    template<class EntryType, class DB> class RHandleType {};
}

namespace BSResource {
    template<class Handle, unsigned int N> struct StreamerTraits {
        struct __declspec(align(64)) StreamRequest {
            long long iUnknown00;             // meaning unknown
            long long iUnknown08;             // meaning unknown
            unsigned long long uiUnknown10;   // meaning unknown
            unsigned long long uiUnknown18;   // meaning unknown
            unsigned long long uiUnknown20;   // meaning unknown
            unsigned long long uiUnknown28;   // meaning unknown
            unsigned long long uiUnknown30;   // meaning unknown
            void* pEntry;
        };
    };

    template<class Handle, unsigned int N> class Streamer;
}

namespace BSTLocklessQueue {
    template<class T, unsigned int N, unsigned int M> class PtrMultiProdCons {
    public:
        T* apTable[N];
        __declspec(align(128)) unsigned int uiUnknown0;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown1;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown2;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown3;   // meaning unknown

        T* Next();
        void Add(T* apItem);
    };

    template<class Ptr, class T, unsigned int N, unsigned int M> class ObjQueueBase {
    public:
        T aEntries[N];
        Ptr kFree;
        Ptr kUsed;
    };

    template<class T, unsigned int N, unsigned int M>
    class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, 2 * N, M>, T, N, M> {};
}

namespace BSResource {
    typedef RHandleType<Entry<BSAnimationDBData*, HkxTraits::CArgs>, EntryDB<BShkbHkxDB::DBTraits> > HkxHandle;

    template<>
    class __declspec(align(128)) Streamer<HkxHandle, 1024> {
    public:
        typedef StreamerTraits<HkxHandle, 1024>::StreamRequest StreamRequest;
        typedef HkxTraits::CArgs CArgs;

        bool Request(Entry<BSAnimationDBData*, CArgs>* apEntry, unsigned int aPriority, const CArgs& arArgs);

        StreamRequest* pTableA[2048];
        BSTLocklessQueue::ObjMultiProdCons<StreamRequest, 1024, 0> Queue;
        CArgs CArgsA[1024];
        unsigned int SchedProtect;
        StreamRequest RescheduleSearchRequest;
        long IDGen;
    };
}

// src: PC_PDB_2019 0x1414ad9e0
bool BSResource::Streamer<BSResource::HkxHandle, 1024>::Request(Entry<BSAnimationDBData*, CArgs>* apEntry, unsigned int aPriority, const CArgs& arArgs)
{
    StreamRequest* pRequest = Queue.kUsed.Next();
    bool bResult = false;
    if (pRequest) {
        new (&CArgsA[static_cast<unsigned int>(pRequest - Queue.aEntries)]) CArgs(arArgs);

        unsigned int uiID = _InterlockedIncrement(&IDGen);
        unsigned long long uiSize = apEntry->pStream ? apEntry->pStream->GetSize() : 0;

        pRequest->pEntry = apEntry;
        pRequest->uiUnknown30 = 0;
        pRequest->iUnknown00 = (static_cast<unsigned long long>(aPriority) << 32) | (uiSize >> 32);
        pRequest->iUnknown08 = (uiSize << 32) | uiID;
        Queue.kFree.Add(pRequest);
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_BSResource_Streamer_Request_BShkbHkxDB

// @f4 0x142adfa90
namespace ns_init_sHkxDBNameContextPrefixS {
// src: PC_PDB_2019 0x142adfa90: sHkxDBNameContextPrefixS. One definition, two functions: its dynamic initializer 0x142adfa90 and its atexit
// destructor 0x142bfbf70.
SettingT<INISettingCollection> sHkxDBNameContextPrefixS("sHkxDBNameContextPrefix:Animation", "meshes\\");
}   // namespace ns_init_sHkxDBNameContextPrefixS

// @f4 0x142bfbf70
namespace ns_atexit_sHkxDBNameContextPrefixS {
// src: PC_PDB_2019 0x142adfa90: sHkxDBNameContextPrefixS. One definition, two functions: its dynamic initializer 0x142adfa90 and its atexit
// destructor 0x142bfbf70.
SettingT<INISettingCollection> sHkxDBNameContextPrefixS("sHkxDBNameContextPrefix:Animation", "meshes\\");
}   // namespace ns_atexit_sHkxDBNameContextPrefixS

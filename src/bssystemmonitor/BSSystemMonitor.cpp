// Functions of bssystemmonitor/BSSystemMonitor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <algorithm>
#include <string.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "BSTArray.h"
#include "BSFixedString.h"

// @f4 0x142924b50
namespace ns_IntersectScreenBounds {
struct Bounds {
    int min[4];
};

Bounds* IntersectScreenBounds(Bounds* result, const Bounds* left, const Bounds* right)
{
    const int* a3 = right->min + 3;
    const int* a2 = right->min + 2;
    int first = right->min[0];
    const int* a0 = right->min;
    const int* b0 = left->min;
    const int* a1 = right->min + 1;
    const int* b1 = left->min + 1;
    const int* b2 = left->min + 2;
    const int* b3 = left->min + 3;

    if (*b0 >= first)
        a0 = b0;
    result->min[0] = *a0;

    first = *a1;
    if (*b1 >= first)
        a1 = b1;
    result->min[1] = *a1;

    first = *a2;
    if (*b2 <= first)
        a2 = b2;
    result->min[2] = *a2;

    first = *a3;
    if (*b3 <= first)
        a3 = b3;
    result->min[3] = *a3;

    return result;
}
}   // namespace ns_IntersectScreenBounds

// @f4 0x142924bd0
namespace ns_UnionScreenBounds {
// src: modding community (NiRect<int>)
struct NiRectI
{
    NiRectI(int32_t l, int32_t r, int32_t t, int32_t b) : left(l), right(r), top(t), bottom(b) {}

    int32_t left;
    int32_t right;
    int32_t top;
    int32_t bottom;
};

template <class T> inline const T& Min(const T& x, const T& y) { return x <= y ? x : y; }
template <class T> inline const T& Max(const T& x, const T& y) { return x >= y ? x : y; }

// The bounding rectangle of the two rectangles.
NiRectI UnionScreenBounds(const NiRectI& a, const NiRectI& b)
{
    return NiRectI(Min(a.left, b.left), Min(a.right, b.right), Max(a.top, b.top), Max(a.bottom, b.bottom));
}
}   // namespace ns_UnionScreenBounds

// @f4 0x142924da0
namespace ns_SetBitRange {
// Sets the bits [start, end) of a bit array.
void SetBitRange_2(uint32_t* bits, int32_t start, int32_t end) {
    uint32_t* word = bits + (start >> 5);
    int32_t remaining = end - start;
    uint32_t offset = start & 0x1f;
    uint32_t mask = ~((1u << offset) - 1);
    if (mask != 0xffffffff && ((start ^ end) & ~0x1f) != 0) {
        *word |= mask;
        remaining -= 32 - offset;
        ++word;
        mask = 0xffffffff;
    }
    uint32_t words = remaining >> 5;
    memset(word, 0xff, words * 4);
    if (remaining & 0x1f) {
        word[words] |= ((1u << (end & 0x1f)) - 1) & mask;
    }
}
}   // namespace ns_SetBitRange

// @f4 0x142927030
namespace ns_BSSystemMonitor_ProcessSocketBuffer {
class BSSystemMonitorMessage
{
public:
    enum TYPE
    {
        TYPE_None = 0
    };
    unsigned int uiEndianFlag;
    unsigned int uiMsgSize;
    TYPE eType;
};

class BSSystemMonitor
{
    unsigned __int64 ProcessSocketBuffer(const unsigned char* apSocketBufferC, unsigned __int64 auiSocketBufferSize);
    void ProcessClientMessage(const BSSystemMonitorMessage& arMsgC);
};

// src: PC_PDB_2019 0x142927030
unsigned __int64 BSSystemMonitor::ProcessSocketBuffer(const unsigned char* apSocketBufferC, unsigned __int64 auiSocketBufferSize)
{
    unsigned __int64 uiOriginalSize = auiSocketBufferSize;
    bool bMore = auiSocketBufferSize >= sizeof(BSSystemMonitorMessage);
    while (bMore)
    {
        const BSSystemMonitorMessage* pMessage = reinterpret_cast<const BSSystemMonitorMessage*>(apSocketBufferC);
        bMore = auiSocketBufferSize >= pMessage->uiMsgSize;
        if (bMore)
        {
            ProcessClientMessage(*pMessage);
            apSocketBufferC += pMessage->uiMsgSize;
            auiSocketBufferSize -= pMessage->uiMsgSize;
            bMore = auiSocketBufferSize >= sizeof(BSSystemMonitorMessage);
        }
    }
    return uiOriginalSize - auiSocketBufferSize;
}
}   // namespace ns_BSSystemMonitor_ProcessSocketBuffer

// @f4 0x142927840
namespace ns_BSSystemMonitor_DoMemOpsThreadProc {
extern "C" {
__declspec(dllimport) unsigned long __stdcall
WaitForSingleObjectEx(void *, unsigned long, int);
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
__declspec(dllimport) int __stdcall SetEvent(void *);
__declspec(dllimport) void __stdcall Sleep(unsigned long);
}
struct MemoryOperation {
  unsigned type;
  char payload[0x204];
  unsigned __int64 address, size;
  unsigned flags, status;
  MemoryOperation() : type(0), address(0), size(0), flags(0), status(2) {}
};
struct PacketHeader {
  unsigned version, size, kind, count;
  PacketHeader(unsigned bytes) {
    size = bytes;
    count = 0;
    kind = 31;
    version = 1;
  }
};
struct MemoryOperationPacket : PacketHeader {
  MemoryOperation records[256];
  MemoryOperationPacket() : PacketHeader(sizeof(*this)) {}
};
struct ScratchBuffer {
  void *data;
};
extern void MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(ScratchBuffer *, size_t, size_t);
extern void MemoryManager_AutoScrapBuffer_dtor(ScratchBuffer *);
struct RecordQueue {
  MemoryOperation *entries[2048];
  char cursors[0x200];
  MemoryOperation *BSTLocklessQueue_PtrMultiProdCons_Next_BSSystemMonitor();
  void BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemMonitorMessageMemOps_MemOp(MemoryOperation *);
};
struct PacketWriter {
  virtual void send(unsigned &written, const void *data, unsigned size);
  char streamState[0x10];
};
struct SpinWait {
  unsigned count;
  SpinWait() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else
      Sleep(1);
  }
};
inline void lockPacketWriter(BSSpinLock &lock) {
  unsigned thread = GetCurrentThreadId();
  long *count = (long*)&lock.lockCount;
  if (lock.owningThread == thread) {
    _InterlockedIncrement(count);
  } else {
    SpinWait wait;
    while (_InterlockedCompareExchange(count, 1, 0) != 0)
      wait.wait();
    lock.owningThread = thread;
    _mm_mfence();
  }
}
inline void unlockPacketWriter(BSSpinLock &lock) {
  long depth = lock.lockCount;
  long *count = (long*)&lock.lockCount;
  if (depth - 1 == 0) {
    lock.owningThread = 0;
    _mm_mfence();
    _InterlockedCompareExchange(count, 0, depth);
  } else {
    _InterlockedDecrement(count);
  }
}
struct BSSystemMonitor {
  void *thread;
  void *available, *returned;
  char workerState[0x58];
  PacketWriter writer;
  BSSpinLock writerLock;
  char control[0x50];
  volatile bool running;
  char eventState[0x1f];
  MemoryOperation pool[1024];
  RecordQueue pending, recycled;
  bool timedWait;
};
// src: BSSystemMonitor::MemOpsThread calls this routine on its monitor.
void BSSystemMonitor_DoMemOpsThreadProc(BSSystemMonitor *worker) {
  ScratchBuffer storage;
  MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(&storage, sizeof(MemoryOperationPacket), 8);
  MemoryOperationPacket *packet = new (storage.data) MemoryOperationPacket;
  while (worker->running) {
    WaitForSingleObjectEx(worker->available, worker->timedWait ? 1000 : ~0ul,
                          false);
    while (MemoryOperation *record = worker->pending.BSTLocklessQueue_PtrMultiProdCons_Next_BSSystemMonitor()) {
      packet->records[packet->count] = *record;
      ++packet->count;
      worker->recycled.BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemMonitorMessageMemOps_MemOp(record);
      SetEvent(worker->returned);
      if (packet->count == 256) {
        unsigned written;
        lockPacketWriter(worker->writerLock);
        worker->writer.send(written, packet, packet->size);
        unlockPacketWriter(worker->writerLock);
        new (packet) MemoryOperationPacket;
      }
    }
    if (packet->count) {
      unsigned written;
      lockPacketWriter(worker->writerLock);
      worker->writer.send(written, packet, packet->size);
      unlockPacketWriter(worker->writerLock);
      new (packet) MemoryOperationPacket;
    }
  }
  MemoryManager_AutoScrapBuffer_dtor(&storage);
}
}   // namespace ns_BSSystemMonitor_DoMemOpsThreadProc

// @f4 0x142927c10
namespace ns_BSSystemMonitor_SocketThread_ThreadProc {
struct Object {
    char pad00[0x50];
    void* worker;  // 50
};
void ScrapHeap_SetMaxMemory(uint32_t size);
void BSSystemMonitor_DoSocketThreadProc(void* worker);

// Reserves 1 MB through ScrapHeap_SetMaxMemory, then runs BSSystemMonitor_DoSocketThreadProc on the worker at +0x50; answers 0.
uint32_t BSSystemMonitor_SocketThread_ThreadProc(Object* object)
{
    ScrapHeap_SetMaxMemory(0x100000);
    BSSystemMonitor_DoSocketThreadProc(object->worker);
    return 0;
}
}   // namespace ns_BSSystemMonitor_SocketThread_ThreadProc

// @f4 0x142927c40
namespace ns_BSSystemMonitor_MemOpsThread_ThreadProc {
void ScrapHeap_SetMaxMemory(uint32_t size);
void BSSystemMonitor_DoMemOpsThreadProc(void* arg);

// src: RTTI (BSSystemMonitor::MemOpsThread)
namespace BSSystemMonitor {
class MemOpsThread
{
public:
    virtual void v0();
    virtual int ThreadProc();

    char pad08[0x50 - 0x8];
    void* data;
};

int MemOpsThread::ThreadProc()
{
    ScrapHeap_SetMaxMemory(0x100000);
    BSSystemMonitor_DoMemOpsThreadProc(data);
    return 0;
}
}
}   // namespace ns_BSSystemMonitor_MemOpsThread_ThreadProc

// @f4 0x142927ce0
namespace ns_lambda_1e10ab1c_operator_call {
class DispatchInterface_f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t lambda_1e10ab1c_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_f*>(arg2)->Invoke();
    if (!(callResult1 == 0)) {
        const uint16_t value3 = *reinterpret_cast<const uint16_t*>(callResult1 + 0x164);
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
        *reinterpret_cast<uint64_t*>(value4 + 0x110) = (*reinterpret_cast<const uint64_t*>(value4 + 0x110) + static_cast<uint64_t>(static_cast<uint32_t>(value3)));
        const uint32_t value6 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x160);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
        *reinterpret_cast<uint64_t*>(value7 + 0x118) = (*reinterpret_cast<const uint64_t*>(value7 + 0x118) + static_cast<uint64_t>(value6));
        const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1);
        *reinterpret_cast<uint32_t*>(value9 + 0x120) = (*reinterpret_cast<const uint32_t*>(value9 + 0x120) + 1);
        return 0;
    }
    return 0;
}
}   // namespace ns_lambda_1e10ab1c_operator_call

// @f4 0x142927d40
namespace ns_lambda_ca053472_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_23;

void BSResource_Streamer_RescheduleEntry_TES_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_ca053472_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_TES_2((char*)BSTSingletonSDMBase_pinstanceS_23 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_ca053472_operator_call

// @f4 0x142927dc0
namespace ns_lambda_5dfa2f82_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_5dfa2f82_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_5dfa2f82_operator_call

// @f4 0x142927e50
namespace ns_lambda_38293202_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool lambda_38293202_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, handle);
    return true;
}
}   // namespace ns_lambda_38293202_operator_call

// @f4 0x142927e70
namespace ns_lambda_38293202_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_38293202_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, apArg);
	return true;
}
}   // namespace ns_lambda_38293202_helper_func_cdecl

// @f4 0x142927ec0
namespace ns_lambda_87249459_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_87249459_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_87249459_operator_call

// @f4 0x142927f10
namespace ns_lambda_87249459_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_87249459_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_87249459_helper_func_cdecl

// @f4 0x142927f90
namespace ns_lambda_363cf12c_operator_call {
void BSResource_RHandleType_operator_assign_BGSGrassManager_2(void* apA, void* apB);
void SendModelInfoFunctor_operator_call(void* apA, void* apB, void* apC);

void lambda_363cf12c_operator_call(void** apThis, void* apA, void* apB)
{
	BSResource_RHandleType_operator_assign_BGSGrassManager_2(apThis[1], apB);
	SendModelInfoFunctor_operator_call(apThis[0], apA, apThis[1]);
}
}   // namespace ns_lambda_363cf12c_operator_call

// @f4 0x142927fd0
namespace ns_BSResource_EntryDBBase_CachedForEach_SendModelInfoFunctor {
// src: PC_PDB_2019 0x142927fd0
//
// Release an entry from inside a read-locked visit: build a {entry, out} query, run it
// under the holder's read lock so the database resolves the entry, then if one came back
// and the release action accepts it, push it onto the tail of the release queue. Buckets
// are 24 bytes each and the live count follows the 512-bucket array, so the bucket is
// chosen from the count and releases cycle through the ring.

struct Entry;
struct Query;

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry *apEntry);
extern "C" void BSResource_EntryQueue_Push_BGSDeferredPathHelper(void *apBucket, Entry *apEntry);
extern "C" void BSResource_REntryCache_ForEach_lambda_363cf12c(void *apLock, Query *apQuery);

extern "C" void *BSTSingletonSDMBase_pinstanceS_4;

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[512];        // +0x0000
    unsigned int m_uiCount;             // +0x3000
};

struct EntryDBBase
{
    char             m_pad00[0x88700];
    EntryBucketQueue ReleaseQueue;      // +0x88700
};

struct Query
{
    Entry  *m_pEntry;                   // +0x00
    Entry **m_ppOut;                    // +0x08
};

struct Lock
{
    char m_pad[0x80];
};

struct HolderB
{
    char  m_pad00[0x80];
    Lock  m_lock;                       // +0x80

    void Release(Entry *apEntry);
};

void HolderB::Release(Entry *apEntry)
{
    Entry *found = 0;

    Query query;
    query.m_pEntry = apEntry;
    query.m_ppOut  = &found;

    BSResource_REntryCache_ForEach_lambda_363cf12c(&m_lock, &query);

    if (found)
    {
        Entry *entry = found;
        EntryDBBase *db = (EntryDBBase *)BSTSingletonSDMBase_pinstanceS_4;

        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
        {
            EntryBucketQueue &queue = db->ReleaseQueue;

            unsigned int a[1];
            a[0] = queue.m_uiCount + 511;

            Bucket *bucket = &queue.m_Buckets[a[0] & 511];
            BSResource_EntryQueue_Push_BGSDeferredPathHelper(bucket, entry);
        }
    }
}
}   // namespace ns_BSResource_EntryDBBase_CachedForEach_SendModelInfoFunctor

// @f4 0x142928090
namespace ns_Find_BSSystemMonitor {
struct BSTEventSinkBSSysMonFrameCaptured;  // BSTEventSink<BSSysMonFrameCaptured>

// BSTArray<BSTEventSink<BSSysMonFrameCaptured>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSysMonFrameCapturedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSSysMonFrameCaptured>*, BSTEventSink<BSSysMonFrameCaptured>*>: tells whether two items are the same.
struct BSTEventSinkBSSysMonFrameCapturedEqualFunctor {
    bool operator()(const BSTEventSinkBSSysMonFrameCaptured* a, const BSTEventSinkBSSysMonFrameCaptured* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find(BSTEventSinkBSSysMonFrameCapturedPtrArray& array, BSTEventSinkBSSysMonFrameCaptured*& key, uint32_t start, BSTEventSinkBSSysMonFrameCapturedEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSSysMonFrameCaptured**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSSystemMonitor

// @f4 0x1429280e0
namespace ns_Find_BSSystemMonitor_2 {
struct BSTEventSinkBSSysMonFrameCaptured;  // BSTEventSink<BSSysMonFrameCaptured>

// BSTArray<BSTEventSink<BSSysMonFrameCaptured>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSysMonFrameCapturedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSTEventSinkBSSysMonFrameCapturedPtrArray& array, BSTEventSinkBSSysMonFrameCaptured*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSSysMonFrameCaptured**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSSystemMonitor_2

// @f4 0x142928130
namespace ns_BSResource_REntryCache_ForEach_lambda_363cf12c {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

// BSResource::REntryCache<...>::ForEach calls the stateful-object visitor with the cache and the functor.
extern "C" void BSResource_REntryCache_ForEachImpl_lambda_363cf12c(void* apCache, const void* apFunctor);

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

template <class T>
class BSTAtomicValue {
public:
    union {
        T Value;
        long lValue;
    };

    __forceinline uint32_t CompareExchange(T aExpected, T aDesired)
    {
        return static_cast<uint32_t>(_InterlockedCompareExchange(
            &lValue,
            static_cast<long>(aDesired),
            static_cast<long>(aExpected)));
    }

    __forceinline uint32_t Decrement()
    {
        return static_cast<uint32_t>(_InterlockedDecrement(&lValue));
    }
};

class NiNode;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

namespace BSModelDB {
struct DBTraits {};
}

namespace BSResource {

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct DAP {};

template <class TTraits>
class EntryDB {};

template <class TTraits, class TDB>
struct EntryDBTraits {
    struct CArgs {};
};

template <class TType, class TCArgs>
class Entry;

template <class TType, class TCArgs, class TAlloc, uint32_t N>
struct EntryCacheTraits {
    typedef Entry<TType, TCArgs> TEntry;
};

template <class TTraits>
class REntryCache {
public:
    typedef typename TTraits::TEntry TEntry;

    BSTAtomicValue<volatile uint32_t> Ctrl;
    TEntry** ppTable;
    uint32_t TableSize;
    uint32_t TombstoneCount;
    uint32_t Active;
    uint32_t MaxActive;
    uint32_t Misses;

    template <class TFunctor>
    void ForEach(const TFunctor& arFunctor);
};

typedef EntryCacheTraits<
    NiPointer<NiNode>,
    EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs,
    DAP,
    64> NodeCacheTraits;

// The visitor's argument: the functor the caller passed.
struct Functor;

// src: PC_PDB_2019 0x142928130
template <>
template <>
void REntryCache<NodeCacheTraits>::ForEach<Functor>(const Functor& arFunctor)
{
    SpinBackoff spinCount;
    uint32_t expected = Ctrl.Value & 0x7fffffffU;
    uint32_t prev = Ctrl.CompareExchange(expected, expected + 1);
    while (prev != expected) {
        if (static_cast<int32_t>(prev) < 0) {
            spinCount.Wait();
            expected = Ctrl.Value;
        } else {
            expected = prev;
        }
        expected &= 0x7fffffffU;
        prev = Ctrl.CompareExchange(expected, expected + 1);
    }
    BSResource_REntryCache_ForEachImpl_lambda_363cf12c(this, &arFunctor);
    Ctrl.Decrement();
}

} // namespace BSResource
}   // namespace ns_BSResource_REntryCache_ForEach_lambda_363cf12c

// @f4 0x1429281e0
namespace ns_BSResource_REntryCache_ForEachImpl_lambda_363cf12c {
// An object whose flags word holds a reference count in the low bits and a state in bits 28-30.
struct StatefulObject {
    uint8_t unknown00[0xc];
    volatile long flags;
};

struct StatefulObjectArray {
    uint64_t unknown00;
    StatefulObject** data;
    uint32_t size;
};

struct VisitContext {
    void* target;
    void* extra;
};

inline long AtomicCompareExchange(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange(&object->flags, flags + 1, flags);
        if (previous == flags)
            acquired = object;
        flags = previous;
        state = previous & 0x70000000;
        if (acquired)
            break;
    }
    return acquired;
}

void BSResource_RHandleType_operator_assign_BGSGrassManager_2(void* extra, StatefulObject* object);
uint32_t SendModelInfoFunctor_operator_call(void* target, StatefulObject* object, void* extra);
extern StatefulObject BSResource_REntryCache_deadbeef_6;

// src: reasoned name (acquires a reference on each loaded element via its state/refcount word, then hands it to the visitor pair until one returns non-1)
void VisitAcquiredStatefulObjects(StatefulObjectArray* objects, VisitContext* context)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < objects->size; ++i) {
        if (result != 1)
            break;
        StatefulObject* object = objects->data[i];
        if (object && object != &BSResource_REntryCache_deadbeef_6 && TryAcquire(object)) {
            StatefulObject* current = objects->data[i];
            BSResource_RHandleType_operator_assign_BGSGrassManager_2(context->extra, current);
            result = SendModelInfoFunctor_operator_call(context->target, current, context->extra);
        }
    }
}
}   // namespace ns_BSResource_REntryCache_ForEachImpl_lambda_363cf12c

// @f4 0x1429282d0
namespace ns_IsInArray_BSSystemMonitor {
struct BSTEventSinkBSSysMonFrameCaptured;  // BSTEventSink<BSSysMonFrameCaptured>

// BSTArray<BSTEventSink<BSSysMonFrameCaptured>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSysMonFrameCapturedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSSysMonFrameCaptured>*, BSTEventSink<BSSysMonFrameCaptured>*>: tells whether two items are the same.
struct BSTEventSinkBSSysMonFrameCapturedEqualFunctor {
    bool operator()(const BSTEventSinkBSSysMonFrameCaptured* a, const BSTEventSinkBSSysMonFrameCaptured* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSSysMonFrameCapturedPtrArray& array, BSTEventSinkBSSysMonFrameCaptured*& key, BSTEventSinkBSSysMonFrameCapturedEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSSysMonFrameCaptured**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSSystemMonitor

// @f4 0x142928330
namespace ns_IsInArray_BSSystemMonitor_2 {
// Array of object pointers.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void** items() { return (void**)data; }

    uint32_t Find(void* const& item)
    {
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < size && index == 0xffffffff; ++i)
        {
            if (items()[i] == item)
                index = i;
        }
        return index;
    }

    bool IsInArray_BSSystemMonitor(void* const& item);
};

// True when the pointer is in the array.
bool PointerArray::IsInArray_BSSystemMonitor(void* const& item)
{
    return Find(item) != 0xffffffff;
}
}   // namespace ns_IsInArray_BSSystemMonitor_2

// @f4 0x142928390
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_1e10ab1c {
namespace BSVisit {
    enum BSVisitControl {
        BSVisitControl_Continue = 0,
        BSVisitControl_Stop = 1
    };
}

struct Block64 {
    uint64_t f00, f08, f10, f18, f20, f28, f30, f38;
};

struct BSSystemMonitor {
    Block64 b00, b40, b80, bc0;
    uint64_t f100, f108;
    uint64_t uiTriangles;
    uint64_t uiVertices;
    uint32_t uiGeometries;
};

struct BSTriShapeData {
    Block64 b00, b40, b80, bc0, b100;
    uint64_t f140, f148, f150, f158;
    uint32_t uiNumVertices;
    uint16_t usNumTriangles;
};

class NiNode;

class BSGeometry {
public:
    virtual void VFunc00();
    virtual void VFunc08();
    virtual void VFunc10();
    virtual void VFunc18();
    virtual void VFunc20();
    virtual void VFunc28();
    virtual void VFunc30();
    virtual void VFunc38();
    virtual void VFunc40();
    virtual void VFunc48();
    virtual BSTriShapeData* IsTriShape();
};

class NiAVObject {
public:
    virtual void VFunc00();
    virtual void VFunc08();
    virtual void VFunc10();
    virtual void VFunc18();
    virtual NiNode* IsNode();
    virtual void VFunc28();
    virtual void VFunc30();
    virtual void VFunc38();
    virtual BSGeometry* IsGeometry();
};

class NiNode : public NiAVObject {
public:
    Block64 b08, b48, b88, bc8;
    uint64_t f108, f110, f118, f120;
    NiAVObject** ppChildren;
    uint16_t usCapacity;
    uint16_t usCount;

    uint16_t GetArrayCount() const { return usCount; }
    NiAVObject* GetAt(uint32_t auiIndex) const { return ppChildren[auiIndex]; }
};

struct GeometryStatsVisitor {
    BSSystemMonitor* pMonitor;

    BSVisit::BSVisitControl operator()(BSGeometry* apGeom) const {
        if (BSTriShapeData* pTri = apGeom->IsTriShape()) {
            pMonitor->uiTriangles += pTri->usNumTriangles;
            pMonitor->uiVertices += pTri->uiNumVertices;
            ++pMonitor->uiGeometries;
        }
        return BSVisit::BSVisitControl_Continue;
    }
};

BSVisit::BSVisitControl BSVisit_TraverseScenegraphGeometries_lambda_1e10ab1c(NiAVObject* apAVObject, const GeometryStatsVisitor& visitor)
{
    BSVisit::BSVisitControl result = BSVisit::BSVisitControl_Continue;
    if (apAVObject) {
        if (BSGeometry* pGeom = apAVObject->IsGeometry()) {
            result = visitor(pGeom);
        } else if (NiNode* pNode = apAVObject->IsNode()) {
            uint32_t uiCount = pNode->GetArrayCount();
            for (uint32_t i = 0; i < uiCount; ++i) {
                if (result == BSVisit::BSVisitControl_Stop) {
                    break;
                }
                result = BSVisit_TraverseScenegraphGeometries_lambda_1e10ab1c(pNode->GetAt(i), visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_1e10ab1c

// @f4 0x142928470
namespace ns_BSTArray_BSTEventSink_BSSysMonFrameCaptured_BSTArrayHeapAllocator_ctor {
struct HeapArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

HeapArray* BSTArray_BSTEventSink_BSSysMonFrameCaptured_BSTArrayHeapAllocator_ctor(HeapArray* array)
{
    BSTArrayHeapAllocator_ctor(&array->allocator);
    BSTArrayBase_ctor(&array->base);
    return array;
}
}   // namespace ns_BSTArray_BSTEventSink_BSSysMonFrameCaptured_BSTArrayHeapAllocator_ctor

// @f4 0x1429284b0
namespace ns_BSTEventSource_BSSysMonFrameCaptured_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists1429284B0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1429284B0();
};

// Starts unlocked with empty lists.
LockedLists1429284B0::LockedLists1429284B0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSSysMonFrameCaptured_ctor

// @f4 0x142928550
namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BSSystemMonitor {
void BSTLocklessQueue_ObjQueueBase_ctor_BSSystemMonitor(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_BSSystemMonitor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_BSSystemMonitor(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BSSystemMonitor

// @f4 0x142928570
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSSystemMonitor {
namespace BSCoreUtils {
struct StackTrace {
    unsigned count;
    void* frames[64];
    StackTrace() : count(0) {}
};
}
enum MEM_CONTEXT : int;
class BSSystemMonitorMessageMemOps {
public:
    class MemOp {
        enum TYPE : int;
        BSCoreUtils::StackTrace StackTrace;
        unsigned __int64 uiAddress, uiSize;
        TYPE eType;
        MEM_CONTEXT eContext;
    public:
        MemOp() : uiAddress(0), uiSize(0), eType(TYPE(0)), eContext(MEM_CONTEXT(2)) {}
    };
};

extern void BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemMonitorMessageMemOps_MemOp(void* self, void* apElement);

namespace BSTLocklessQueue {
template<class T, int Capacity, int Mode>
class PtrMultiProdCons {
    __declspec(align(64)) T* QueueA[Capacity];
    volatile unsigned uiQueueStart;
    char startIsolation[124];
    volatile unsigned uiQueueFetched;
    char fetchedIsolation[124];
    volatile unsigned uiQueueEnd;
    char endIsolation[124];
    volatile unsigned uiQueueAlloced;
    char allocationIsolation[124];

public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
};
template<class Queue, class T, int Count, int Mode> class ObjQueueBase {
    T ObjectA[Count];
    __declspec(align(128)) Queue Queued;
    Queue Free;
    ObjQueueBase();
};
typedef PtrMultiProdCons<BSSystemMonitorMessageMemOps::MemOp, 2048, 0> PointerQueue;

// src: PC_PDB_2019 0x142928570
template <> ObjQueueBase<PointerQueue, BSSystemMonitorMessageMemOps::MemOp, 1024, 0>::ObjQueueBase() {
    for (unsigned i = 0; i < 1024; ++i)
        BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemMonitorMessageMemOps_MemOp(&Free, &ObjectA[i]);
}
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSSystemMonitor

// @f4 0x142928750
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BSSystemMonitor {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x4000];
    uint32_t count4000;
    char unknown4004[0x7c];
    uint32_t count4080;
    char unknown4084[0x7c];
    uint32_t count4100;
    char unknown4104[0x7c];
    uint32_t count4180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_BSSystemMonitor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_BSSystemMonitor()
{
    memset(data, 0, sizeof(data));
    count4000 = 0;
    count4100 = 0;
    count4080 = 0;
    count4180 = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BSSystemMonitor

// @f4 0x142928880
namespace ns_BSSystemMonitorMessageModelInfoSendPacket_ctor {
class BSSystemMonitorMessage
{
public:
    BSSystemMonitorMessage(unsigned int auiType, unsigned int auiSize) { Size = auiSize; Type = auiType; Version = 1; }
    unsigned int Version;
    unsigned int Size;
    unsigned int Type;
};

class BSSystemMonitorMessageModelInfoSendPacket : public BSSystemMonitorMessage
{
public:
    struct ModelInfo
    {
        ModelInfo() : uiC(0), uiD(0), uiE(0), uiF(0) { memset(Name, 0, sizeof(Name)); }
        char Name[0x100];
        struct A { A() : a(0) {} unsigned __int64 a; } uiA;
        struct B { B() : b(0) {} unsigned int b; } uiB;
        unsigned __int64 uiC;
        unsigned __int64 uiD;
        unsigned __int64 uiE;
        unsigned int uiF;
    };

    BSSystemMonitorMessageModelInfoSendPacket();

    unsigned int NumInfo;
    ModelInfo InfoA[64];
};

// src: PC_PDB_2019 0x142928880
BSSystemMonitorMessageModelInfoSendPacket::BSSystemMonitorMessageModelInfoSendPacket()
    : BSSystemMonitorMessage(0x27, sizeof(BSSystemMonitorMessageModelInfoSendPacket)), NumInfo(0)
{
}
}   // namespace ns_BSSystemMonitorMessageModelInfoSendPacket_ctor

// @f4 0x142928910
namespace ns_BSSystemMonitorMessageScreenshotData_ctor {
struct Message {
    uint32_t kind;     // 00
    uint32_t flags;    // 04
    uint32_t code;     // 08
    char pad0c[4];
    void* sender;      // 10
    size_t size;       // 18
    char data[0x1000]; // 20
};

// Builds a kind-1 message (flags 0x1020, code 0x2a) from the sender and up to 4 KB of data.
Message* BSSystemMonitorMessageScreenshotData_ctor(Message* message, void* sender, const void* data, size_t size)
{
    message->sender = sender;
    message->flags = 0x1020;
    message->code = 0x2A;
    message->kind = 1;
    message->size = size;
    memcpy_s(message->data, 0x1000, data, size);
    return message;
}
}   // namespace ns_BSSystemMonitorMessageScreenshotData_ctor

// @f4 0x1429289b0
namespace ns_BSSystemMonitorMessageTextureInfoSendPacket_ctor {
// src: PC_PDB_2019 0x1429289b0 (declaration types; members are read and written at byte offsets)
// BSSystemMonitorMessageTextureInfoSendPacket::BSSystemMonitorMessageTextureInfoSendPacket(void) (symbols file)

// BSSystemMonitorMessage: version, packet size and message type.
struct BSSystemMonitorMessage1429289b0
{
    uint32_t version;
    uint32_t size;
    uint32_t type;

    BSSystemMonitorMessage1429289b0(uint32_t a_size, uint32_t a_type) : size(a_size), type(a_type)
    {
        version = 1;
    }
};

template<class T>
struct Zeroed
{
    T value;

    Zeroed() : value(0) {}
};

// src: RTTI
class BSSystemMonitorMessageTextureInfoSendPacket : public BSSystemMonitorMessage1429289b0
{
public:
    // src: RTTI
    struct TextureInfo
    {
        char name[0x100];           // 0x000
        char format[8];             // 0x100
        uint64_t unk108;            // 0x108
        Zeroed<uint32_t> unk110;   // 0x110
        uint64_t unk118;            // 0x118
        uint64_t unk120;            // 0x120
        uint32_t unk128;            // 0x128
        uint32_t unk12C;            // 0x12C
        uint32_t unk130;            // 0x130
        uint32_t unk134;            // 0x134
        uint16_t unk138;            // 0x138
        uint64_t unk140;            // 0x140

        TextureInfo() :
            unk108(0), unk118(0), unk120(0),
            unk128(0), unk12C(0), unk130(0), unk134(0), unk138(0), unk140(0)
        {
            memset(format, 0, sizeof(format));
            memset(name, 0, sizeof(name));
        }
    };

    BSSystemMonitorMessageTextureInfoSendPacket();

    uint32_t count;                 // 0x0C
    TextureInfo textures[64];       // 0x10
};

BSSystemMonitorMessageTextureInfoSendPacket::BSSystemMonitorMessageTextureInfoSendPacket() :
    BSSystemMonitorMessage1429289b0((uint32_t)sizeof(BSSystemMonitorMessageTextureInfoSendPacket), 0x23),
    count(0)
{
}
}   // namespace ns_BSSystemMonitorMessageTextureInfoSendPacket_ctor

// @f4 0x142928a50
namespace ns_BSSystemMonitorMessageMemOps_MemOp_ctor {
namespace BSCoreUtils {

// Captured return addresses: the frame count is followed by the frame array.  src: PC_PDB_2019 layout (520 bytes)
struct StackTrace {
    StackTrace() { uiFrameCount = 0; }

    uint32_t uiFrameCount;
    uint32_t uiPadding;
    void* apFrames[64];
};

} // namespace BSCoreUtils

// Execution context recorded with a memory operation.  src: PC_PDB_2019
enum MEM_CONTEXT : int {
    MEM_CONTEXT_None = 0
};

extern "C" {

// Frame count used when capturing a stack trace.  src: data reference in the original
extern uint32_t BSCoreUtils_StackTrace_uiFramesS;

__declspec(dllimport) unsigned short RtlCaptureStackBackTrace(
    unsigned long FramesToSkip,
    unsigned long FramesToCapture,
    void** BackTrace,
    unsigned long* BackTraceHash);

} // extern "C"

namespace BSSystemMonitorMessageMemOps {

// One recorded memory operation.  src: PC_PDB_2019 layout (544 bytes)
class MemOp {
public:
    enum TYPE : int {
        TYPE_None = 0
    };

    MemOp(TYPE aeType, unsigned __int64 auiAddress, unsigned __int64 auiSize, MEM_CONTEXT aeContext);

    BSCoreUtils::StackTrace StackTrace;
    unsigned __int64 uiAddress;
    unsigned __int64 uiSize;
    TYPE eType;
    MEM_CONTEXT eContext;
};

} // namespace BSSystemMonitorMessageMemOps

// src: PC_PDB_2019 0x142928a50
BSSystemMonitorMessageMemOps::MemOp::MemOp(
    TYPE aeType,
    unsigned __int64 auiAddress,
    unsigned __int64 auiSize,
    MEM_CONTEXT aeContext)
{
    uiAddress = auiAddress;
    uiSize = auiSize;
    eType = aeType;
    eContext = aeContext;
    StackTrace.uiFrameCount = RtlCaptureStackBackTrace(4, BSCoreUtils_StackTrace_uiFramesS, StackTrace.apFrames, 0);
}
}   // namespace ns_BSSystemMonitorMessageMemOps_MemOp_ctor

// @f4 0x142928ae0
namespace ns_BSSystemMonitor_MemOpsThread_ctor {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void BSThread_ctor(ConstructedObject* object);

extern const char BSSystemMonitor_MemOpsThread_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* BSSystemMonitor_MemOpsThread_ctor(ConstructedObject* object)
{
    BSThread_ctor(object);
    object->vtable = &BSSystemMonitor_MemOpsThread_vftable;
    return object;
}
}   // namespace ns_BSSystemMonitor_MemOpsThread_ctor

// @f4 0x142928b10
namespace ns_BSSystemMonitorMessageModelInfoSendPacket_ModelInfo_ctor {
struct Object {
    char data[0x100];  // 000
    void* a;           // 100
    uint32_t b;        // 108
    char pad10c[4];
    void* c;           // 110
    void* d;           // 118
    void* e;           // 120
    uint32_t f;        // 128
};

// Constructs the object: clears the fields after the 256-byte block, then the block.
Object* BSSystemMonitorMessageModelInfoSendPacket_ModelInfo_ctor(Object* object)
{
    object->a = 0;
    object->b = 0;
    object->c = 0;
    object->d = 0;
    object->e = 0;
    object->f = 0;
    memset(object->data, 0, sizeof(object->data));
    return object;
}
}   // namespace ns_BSSystemMonitorMessageModelInfoSendPacket_ModelInfo_ctor

// @f4 0x142928b70
namespace ns_BSSystemMonitor_SocketThread_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const BSSystemMonitor_SocketThread_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* BSSystemMonitor_SocketThread_ctor();
};
// Base class constructor.
void BSThread_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::BSSystemMonitor_SocketThread_ctor()
{
    BSThread_ctor(this);
    vftable = BSSystemMonitor_SocketThread_vftable;
    return this;
}
}   // namespace ns_BSSystemMonitor_SocketThread_ctor

// @f4 0x142928bb0
namespace ns_BSSystemMonitorMessageTextureInfoSendPacket_TextureInfo_ctor {
struct ShaderGroup {
    __forceinline ShaderGroup()
        : unk108(0), unk110(0), unk118(0), unk120(0), unk128(0), unk130(0), unk138(0), unk140(0) {}

    uint64_t unk108;
    uint32_t unk110;
    uint32_t pad114;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint16_t unk138;
    uint8_t pad13a[6];
    uint64_t unk140;
};

struct ShaderState {
    __forceinline ShaderState() {
        unk100 = 0;
        memset(buffer, 0, sizeof(buffer));
    }

    ShaderState* BSSystemMonitorMessageTextureInfoSendPacket_TextureInfo_ctor();

    uint8_t buffer[0x100];
    uint64_t unk100;
    ShaderGroup group;
};

// Constructs the state in place.
ShaderState* ShaderState::BSSystemMonitorMessageTextureInfoSendPacket_TextureInfo_ctor() {
    this->ShaderState::ShaderState();
    return this;
}
}   // namespace ns_BSSystemMonitorMessageTextureInfoSendPacket_TextureInfo_ctor

// @f4 0x142928c30
namespace ns_BSTArray_BSTEventSink_BSSysMonFrameCaptured_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkBSSysMonFrameCaptured;  // BSTEventSink<BSSysMonFrameCaptured>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSSysMonFrameCaptured>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSysMonFrameCapturedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_BSSysMonFrameCaptured_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSSysMonFrameCapturedPtrArray::BSTArray_BSTEventSink_BSSysMonFrameCaptured_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_BSSysMonFrameCaptured_BSTArrayHeapAllocator_dtor

// @f4 0x142928c90
namespace ns_BSTEventSource_BSSysMonFrameCaptured_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSSysMonFrameCaptured_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSSysMonFrameCaptured_dtor

// @f4 0x142928d90
namespace ns_BSSystemMonitorMessageModelInfoSendPacket_ModelInfo_operator_assign {
// BSSystemMonitorMessageModelInfoSendPacket_ModelInfo_operator_assign: copies a fixed-size named record into another instance and returns the destination.
// The 256-byte name buffer is copied with strcpy_s; the remaining scalar fields are copied by value.

struct NamedRecord {
    char name[0x100];
    uint32_t idLow;
    uint32_t idHigh;
    int32_t tag;
    uint64_t a;
    uint64_t b;
    int32_t c;
    int32_t d;
    int32_t e;
};

NamedRecord* BSSystemMonitorMessageModelInfoSendPacket_ModelInfo_operator_assign(NamedRecord* dst, const NamedRecord* src) {
    strcpy_s(dst->name, sizeof(dst->name), src->name);
    dst->tag = src->tag;
    uint64_t id = ((uint64_t)src->idHigh << 32) | src->idLow;
    dst->idLow = (uint32_t)id;
    dst->idHigh = (uint32_t)(id >> 32);
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    dst->d = src->d;
    dst->e = src->e;
    return dst;
}
}   // namespace ns_BSSystemMonitorMessageModelInfoSendPacket_ModelInfo_operator_assign

// @f4 0x142928e30
namespace ns_BSSystemMonitorMessageTextureInfoSendPacket_TextureInfo_operator_assign {
namespace BSResource
{
    // Hashed file name and extension of a resource path.
    struct FileID
    {
        unsigned int file;
        unsigned int ext;
    };

    // FileID plus the hashed directory. Member names follow the modding community's headers.
    struct ID : FileID
    {
        // The game copies an ID the same way wherever it assigns one: the directory hash first, then file and
        // extension together as one 64-bit value.
        ID& operator=(const ID& aOther)
        {
            dir = aOther.dir;
            // Q14: the 64-bit round trip is written out because the game's code packs and unpacks the two
            // hashes like this; a plain member-wise copy compiles to two 32-bit moves instead.
            unsigned __int64 fileAndExt = (static_cast<unsigned __int64>(aOther.ext) << 32) | aOther.file;
            file = static_cast<unsigned int>(fileAndExt);
            ext = static_cast<unsigned int>(fileAndExt >> 32);
            return *this;
        }

        unsigned int dir;
    };
}

class BSSystemMonitorMessageTextureInfoSendPacket
{
public:
    struct TextureInfo
    {
        const TextureInfo& operator=(const TextureInfo& arOther);

        char Name[256];
        char Format[8];
        BSResource::ID ResourceId;
        __int64 MemorySize;
        __int64 TotalSize;
        unsigned int Height;
        unsigned int Width;
        unsigned int ArrayCount;
        unsigned int MipCount;
        unsigned short MinLOD;
        __int64 RefCount;
    };
};

// src: PC_PDB_2019 0x142928e30
const BSSystemMonitorMessageTextureInfoSendPacket::TextureInfo& BSSystemMonitorMessageTextureInfoSendPacket::TextureInfo::operator=(const TextureInfo& arOther)
{
    strcpy_s(Name, arOther.Name);
    strcpy_s(Format, arOther.Format);
    ResourceId = arOther.ResourceId;
    MemorySize = arOther.MemorySize;
    TotalSize = arOther.TotalSize;
    Height = arOther.Height;
    Width = arOther.Width;
    ArrayCount = arOther.ArrayCount;
    MipCount = arOther.MipCount;
    MinLOD = arOther.MinLOD;
    RefCount = arOther.RefCount;
    return *this;
}
}   // namespace ns_BSSystemMonitorMessageTextureInfoSendPacket_TextureInfo_operator_assign

// @f4 0x142928f60
namespace ns_SendModelInfoFunctor_operator_call {
// src: PC_PDB_2019 0x142928f60

extern "C" const char* BSFixedString_QString(const BSFixedString* pName);
extern "C" void BSSystemMonitor_SendClientMessage(void* pMonitor, void* pPacket);
extern "C" void BSVisit_TraverseScenegraphGeometries_lambda_1e10ab1c(void* pNode, void* pFunctor);
extern "C" void memset_2(void* pDest, int iValue, unsigned int uiSize);

struct BSResourceID
{
    unsigned int uiFile;   // 0x00
    unsigned int uiExt;    // 0x04
    unsigned int uiDir;    // 0x08
};

struct NiTransform
{
    float m_fRotate[9];      // 0x00
    float m_fTranslate[3];   // 0x24
    float m_fScale;          // 0x30
};

class NiNode
{
public:
    virtual void Unk00();       // 0x00
    virtual void DeleteThis();  // 0x08

    long m_uiRefCount;          // 0x08
    char m_pad0C[4];            // 0x0C
    BSFixedString m_kName;      // 0x10
    char m_pad18[0x24];         // 0x18
    NiTransform m_kLocal;       // 0x3C
};

struct BSModelDBEntry
{
    char m_pad00[0x20];         // 0x00
    NiNode* m_pObject;          // 0x20
};

struct BSModelDBHandle
{
    BSModelDBEntry* pEntry;     // 0x00
};

// src: PDB 1.10.155
struct BSSystemMonitorModelInfo
{
    char Name[0x100];                   // 0x000
    BSResourceID ResourceId;            // 0x100
    unsigned __int64 VertexCount;       // 0x110
    unsigned __int64 TriangleCount;     // 0x118
    unsigned int GeometryCount;         // 0x120
    float Scale;                        // 0x124
    unsigned int RefCount;              // 0x128
};

// src: PDB 1.10.155
struct BSSystemMonitorModelInfoSendPacket
{
    void* pUnk00;                               // 0x00
    unsigned int unk08;                         // 0x08
    unsigned int NumInfo;                       // 0x0C
    BSSystemMonitorModelInfo Info[64];          // 0x10
};

struct ModelInfoFunctor
{
    BSSystemMonitorModelInfo* pInfo;    // 0x00
};

struct SendModelInfoFunctor
{
    void* Monitor;                                  // 0x00
    BSSystemMonitorModelInfoSendPacket* PacketMessage;   // 0x08

    int operator()(const BSResourceID& arId, const BSModelDBHandle& aHandle);
};

int SendModelInfoFunctor::operator()(const BSResourceID& arId, const BSModelDBHandle& aHandle)
{
    NiNode* model = aHandle.pEntry->m_pObject;
    if ( model )
        _InterlockedIncrement(&model->m_uiRefCount);

    BSSystemMonitorModelInfo info;
    info.ResourceId.uiFile = 0;
    info.ResourceId.uiExt = 0;
    info.ResourceId.uiDir = 0;
    info.VertexCount = 0;
    info.TriangleCount = 0;
    info.GeometryCount = 0;
    info.Scale = 0.0f;
    info.RefCount = 0;
    memset_2(info.Name, 0, sizeof(info.Name));

    strcpy_s(info.Name, sizeof(info.Name), BSFixedString_QString(&model->m_kName));

    // the model resource id travels as one 64-bit file id plus its directory
    info.ResourceId.uiDir = arId.uiDir;
    unsigned __int64 fileId = (static_cast<unsigned __int64>(arId.uiExt) << 32) | arId.uiFile;
    info.ResourceId.uiFile = static_cast<unsigned int>(fileId);
    info.ResourceId.uiExt = static_cast<unsigned int>(fileId >> 32);
    info.Scale = model->m_kLocal.m_fScale;
    info.RefCount = model->m_uiRefCount;

    ModelInfoFunctor acc;
    acc.pInfo = &info;
    BSVisit_TraverseScenegraphGeometries_lambda_1e10ab1c(model, &acc);

    BSSystemMonitorModelInfoSendPacket* packet = this->PacketMessage;
    BSSystemMonitorModelInfo* pInfo = &packet->Info[packet->NumInfo];
    strcpy_s(pInfo->Name, sizeof(pInfo->Name), info.Name);
    pInfo->ResourceId.uiDir = info.ResourceId.uiDir;
    unsigned __int64 recordId = (static_cast<unsigned __int64>(info.ResourceId.uiExt) << 32) | info.ResourceId.uiFile;
    pInfo->ResourceId.uiFile = static_cast<unsigned int>(recordId);
    pInfo->ResourceId.uiExt = static_cast<unsigned int>(recordId >> 32);
    pInfo->VertexCount = info.VertexCount;
    pInfo->TriangleCount = info.TriangleCount;
    pInfo->GeometryCount = info.GeometryCount;
    pInfo->Scale = info.Scale;
    pInfo->RefCount = info.RefCount;
    ++packet->NumInfo;

    if ( this->PacketMessage->NumInfo == 64 )
    {
        BSSystemMonitor_SendClientMessage(this->Monitor, this->PacketMessage);
        this->PacketMessage->NumInfo = 0;
    }

    if ( _InterlockedDecrement(&model->m_uiRefCount) == 0 )
        model->DeleteThis();

    return 1;
}
}   // namespace ns_SendModelInfoFunctor_operator_call

// @f4 0x142c0bc50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSSystemMonitor {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSSystemMonitor()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSSystemMonitor

// @f4 0x142c0bc60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSSystemMonitor_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSSystemMonitor_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSSystemMonitor_2

// @f4 0x142c0bc70
namespace ns_atexit_DefaultVersionStringC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DefaultVersionStringC;
void BSFixedString_dtor(void *object);

void atexit_DefaultVersionStringC() { BSFixedString_dtor(&DefaultVersionStringC); }
}   // namespace ns_atexit_DefaultVersionStringC

// @f4 0x142c0bc80
namespace ns_atexit_FrameCapturedEventSource {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FrameCapturedEventSource;
void BSTEventSource_BSSysMonFrameCaptured_dtor(void *object);

void atexit_FrameCapturedEventSource() { BSTEventSource_BSSysMonFrameCaptured_dtor(&FrameCapturedEventSource); }
}   // namespace ns_atexit_FrameCapturedEventSource

// @f4 0x142c0bc90
namespace ns_atexit_MemOpsThreadNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MemOpsThreadNameC;
void BSFixedString_dtor(void *object);

void atexit_MemOpsThreadNameC() { BSFixedString_dtor(&MemOpsThreadNameC); }
}   // namespace ns_atexit_MemOpsThreadNameC

// @f4 0x142c0bca0
namespace ns_atexit_SocketThreadNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SocketThreadNameC;
void BSFixedString_dtor(void *object);

void atexit_SocketThreadNameC() { BSFixedString_dtor(&SocketThreadNameC); }
}   // namespace ns_atexit_SocketThreadNameC

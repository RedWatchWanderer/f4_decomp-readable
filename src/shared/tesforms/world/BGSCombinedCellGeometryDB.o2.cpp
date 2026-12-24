// Functions of shared/tesforms/world/BGSCombinedCellGeometryDB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <cstring>
#include <Windows.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140363010
namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BGSCombinedCellGeometryDB_3 {
void BSTLocklessQueue_ObjQueueBase_ctor_BGSCombinedCellGeometryDB_3(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_BGSCombinedCellGeometryDB_3(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_BGSCombinedCellGeometryDB_3(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BGSCombinedCellGeometryDB_3

// @f4 0x140363030
namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BGSCombinedCellGeometryDB_4 {
void BSTLocklessQueue_ObjQueueBase_ctor_BGSCombinedCellGeometryDB_4(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_BGSCombinedCellGeometryDB_4(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_BGSCombinedCellGeometryDB_4(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BGSCombinedCellGeometryDB_4

// @f4 0x140363050
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BGSCombinedCellGeometryDB {
namespace BGSCombinedCellGeometryDB {
class LoadTask;
struct CDXInfoKey {
    uint64_t uiKeyA;
    uint64_t uiKeyB;
};
class PreloadTask {
public:
    struct PreloadRequest {
        PreloadRequest() {
            CellKey.uiKeyA = 0;
            CellKey.uiKeyB = 0;
            spLoadTask = 0;
        }
        CDXInfoKey CellKey;
        LoadTask* spLoadTask;
    };
};
}  // namespace BGSCombinedCellGeometryDB
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x140363050
template <>
ObjQueueBase<
    PtrMultiProdCons<BGSCombinedCellGeometryDB::PreloadTask::PreloadRequest, 2048, 0>,
    BGSCombinedCellGeometryDB::PreloadTask::PreloadRequest,
    1024,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 1024; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BGSCombinedCellGeometryDB

// @f4 0x140363210
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BGSCombinedCellGeometryDB_2 {
class NiNode;
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};
namespace BGSCombinedCellGeometryDB {
class LoadTask;
namespace ModelDB {
struct DBTraits {
    struct StorageType {
        NiPointer<NiNode> spNode;
        NiPointer<LoadTask> spOwner;
    };
};
}  // namespace ModelDB
}  // namespace BGSCombinedCellGeometryDB
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x140363210
template <>
ObjQueueBase<
    PtrMultiProdCons<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, 16384, 0>,
    BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,
    8192,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 8192; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BGSCombinedCellGeometryDB_2

// @f4 0x1403633d0
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BGSCombinedCellGeometryDB_3 {
struct StreamRequest {
    uint64_t keyHigh, keyLow;
    StreamRequest* left;
    StreamRequest* right;
    StreamRequest** root;
    uintptr_t parentAndBlack;
    StreamRequest** tableSlot;
    void* entry;

    StreamRequest() : keyHigh(~uint64_t(0)), keyLow(~uint64_t(0)), left(0), right(0),
                      root(0), parentAndBlack(0), tableSlot(0), entry(0) {}
};

// Each cursor occupies a separate 128-byte region.
struct PointerQueue {
    __declspec(align(64)) StreamRequest* slots[4];
    char slotIsolation[96];
    volatile unsigned start;
    char startIsolation[124];
    volatile unsigned fetched;
    char fetchedIsolation[124];
    volatile unsigned end;
    char endIsolation[124];
    volatile unsigned allocated;
    char allocatedIsolation[124];

    PointerQueue& reset() {
        memset(slots, 0, sizeof(slots));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
        return *this;
    }
};
extern void BSTLocklessQueue_PtrMultiProdCons_Add_BGSCombinedCellGeometryDB(PointerQueue*, StreamRequest*);

struct StreamRequestPool {
    StreamRequest items[2];
    PointerQueue queued, free;
    StreamRequestPool();
};

// src: reasoned from the resource streamer and its free request queue.
StreamRequestPool::StreamRequestPool() {
    queued.reset();
    free.reset();
    for (unsigned i = 0; i < 2; ++i)
        BSTLocklessQueue_PtrMultiProdCons_Add_BGSCombinedCellGeometryDB(&free, &items[i]);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BGSCombinedCellGeometryDB_3

// @f4 0x1403635f0
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BGSCombinedCellGeometryDB_4 {
struct _1403635f0_Entry {
    int64_t f00;
    int64_t f08;
    uint64_t f10[6];
    _1403635f0_Entry() : f00(-1), f08(-1) {
        f10[0] = 0;
        f10[1] = 0;
        f10[2] = 0;
        f10[3] = 0;
        f10[4] = 0;
        f10[5] = 0;
    }
};

struct _1403635f0_Ring {
    void* buf[8192];
    volatile long f10000;
    uint8_t pad0[0x7c];
    volatile long f10080;
    uint8_t pad1[0x7c];
    volatile long f10100;
    uint8_t pad2[0x7c];
    volatile long f10180;
    uint8_t pad3[0x7c];

    _1403635f0_Ring() {
        memset(buf, 0, sizeof(buf));
        f10000 = 0;
        f10100 = 0;
        f10080 = 0;
        f10180 = 0;
    }
};

extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_ModelLoader(_1403635f0_Ring* r, _1403635f0_Entry* e);

struct LockFreeEntryMap {
    _1403635f0_Entry entries[4096];
    _1403635f0_Ring ring1;
    _1403635f0_Ring ring2;

    LockFreeEntryMap();
};

// Initializes the lock-free entry map and enqueues all 4096 free entries.
// src: reasoned name
LockFreeEntryMap::LockFreeEntryMap() {
    for (int i = 0; i < 4096; ++i) {
        BSTLocklessQueue_PtrMultiProdCons_Add_ModelLoader(&ring2, &entries[i]);
    }
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BGSCombinedCellGeometryDB_4

// @f4 0x1403637e0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BGSCombinedCellGeometryDB {
// src: REASONED clears the ring storage and resets its indices.
uint32_t* ClearRingStorage4000And4Indices(uint32_t* fields) {
    memset(fields, 0, 0x4000);
    fields[4096] = 0;
    fields[4160] = 0;
    fields[4128] = 0;
    fields[4192] = 0;
    return fields;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BGSCombinedCellGeometryDB

// @f4 0x140363820
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BGSCombinedCellGeometryDB_2 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x20000];
    uint32_t count20000;
    char unknown20004[0x7c];
    uint32_t count20080;
    char unknown20084[0x7c];
    uint32_t count20100;
    char unknown20104[0x7c];
    uint32_t count20180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_BGSCombinedCellGeometryDB();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_BGSCombinedCellGeometryDB()
{
    memset(data, 0, sizeof(data));
    count20000 = 0;
    count20100 = 0;
    count20080 = 0;
    count20180 = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BGSCombinedCellGeometryDB_2

// @f4 0x140363890
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BGSCombinedCellGeometryDB_3 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x10000];
    uint32_t count10000;
    char unknown10004[0x7c];
    uint32_t count10080;
    char unknown10084[0x7c];
    uint32_t count10100;
    char unknown10104[0x7c];
    uint32_t count10180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_BGSCombinedCellGeometryDB_2();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_BGSCombinedCellGeometryDB_2()
{
    memset(data, 0, sizeof(data));
    count10000 = 0;
    count10100 = 0;
    count10080 = 0;
    count10180 = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BGSCombinedCellGeometryDB_3

// @f4 0x1403638d0
namespace ns_BSResource_REntryCache_ctor_BGSCombinedCellGeometryDB {
void* BSResource_DAP_Allocate(uint64_t size);

// src: reasoned name
struct CounterInit {
    volatile uint32_t value;
    CounterInit(uint32_t v) : value(v) {}
};
// A counter shared between threads.  src: reasoned name
struct Counter {
    volatile uint32_t value;
    Counter(const CounterInit& init) : value(init.value) {}
};
// A table of 0x40 eight-byte slots.  src: reasoned name
struct SlotTable {
    Counter counter;
    void** slots;
    uint32_t capacity;
    uint32_t unknown014;
    uint32_t count;
    uint32_t growBy;
    uint32_t unknown020;

    SlotTable();
};

SlotTable::SlotTable()
    : counter(CounterInit(0))
{
    slots = (void**)BSResource_DAP_Allocate(0x200);
    capacity = 0x40;
    unknown014 = 0;
    count = 0;
    growBy = 0x10;
    unknown020 = 0;
    memset(slots, 0, 0x200);
}
}   // namespace ns_BSResource_REntryCache_ctor_BGSCombinedCellGeometryDB

// @f4 0x140363930
namespace ns_BSResource_REntryCache_ctor_BGSCombinedCellGeometryDB_2 {
void* BSResource_DAP_Allocate(uint32_t size);

// A 32-bit value shared between threads; assignment hands back the stored value.
struct AtomicValue {
    volatile uint32_t value;

    AtomicValue(uint32_t initial) : value(initial) {}
    uint32_t operator=(const AtomicValue& other)
    {
        value = other.value;
        return value;
    }
};

struct BucketTable {
    AtomicValue lock;
    void** buckets;
    uint32_t bucketCount;
    uint32_t count;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;

    BucketTable* BSResource_REntryCache_ctor_BGSCombinedCellGeometryDB();
};

// Sets up an empty table of 64 cleared buckets.
BucketTable* BucketTable::BSResource_REntryCache_ctor_BGSCombinedCellGeometryDB()
{
    lock = AtomicValue(0);
    buckets = static_cast<void**>(BSResource_DAP_Allocate(0x200));
    bucketCount = 0x40;
    count = 0;
    unk18 = 0;
    unk1C = 0x10;
    unk20 = 0;
    memset(buckets, 0, 0x200);
    return this;
}
}   // namespace ns_BSResource_REntryCache_ctor_BGSCombinedCellGeometryDB_2

// @f4 0x140363a10
namespace ns_BSResource_Streamer_ctor_BGSCombinedCellGeometryDB {
class BSFixedString {public:const char* pData;BSFixedString();};
class BGSCombinedCellGeometryDB {public:class Data;struct DBTraits {struct ArgsType {};};};
template<class T>struct BSTAtomicValue {T Value;BSTAtomicValue(T value):Value(value){}operator T()const{return Value;}};
struct BSNonReentrantSpinLock {unsigned int value;BSNonReentrantSpinLock():value(0){}};
namespace BSTLocklessQueue {
template<class T,unsigned int N,unsigned int Flag>class __declspec(align(128)) PtrMultiProdCons {
 T* QueueA[N];
 // bscore/bstlocklessqueue.h:191 PC_PDB_2019 measured volatile queue counter.
 __declspec(align(128)) volatile unsigned int uiQueueStart;
 // bscore/bstlocklessqueue.h:191 PC_PDB_2019 measured volatile queue counter.
 __declspec(align(128)) volatile unsigned int uiQueueFetched;
 // bscore/bstlocklessqueue.h:191 PC_PDB_2019 measured volatile queue counter.
 __declspec(align(128)) volatile unsigned int uiQueueEnd;
 // bscore/bstlocklessqueue.h:191 PC_PDB_2019 measured volatile queue counter.
 __declspec(align(128)) volatile unsigned int uiQueueAlloced;
};
template<class Queue,class T,unsigned int N,unsigned int Flag>class ObjQueueBase {T ObjectA[N];Queue Queued,Free;ObjQueueBase();template<class,unsigned int,unsigned int>friend class ObjMultiProdCons;};
template<class T,unsigned int N,unsigned int Flag>class ObjMultiProdCons:public ObjQueueBase<PtrMultiProdCons<T,N*2,Flag>,T,N,Flag> {};
}
namespace BSResource {
class Location;
struct EntryDBBaseUtil {Location* pRootLocation;unsigned int ResourcePriorityBase;bool bAllowDeadLoadSkipping;EntryDBBaseUtil():pRootLocation(0),ResourcePriorityBase(8),bAllowDeadLoadSkipping(false){}};
template<class T>class EntryDB;
template<class T,class DB>struct EntryDBTraits {struct CArgs {typename T::ArgsType UserArgs;BSFixedString NameText;CArgs():UserArgs(),NameText(){}};};
template<class T,class Args>class Entry;
template<class E,class DB>class RHandleType;
struct DAP {static void* Allocate(unsigned int);};
template<class T,class Args,class Alloc,unsigned int Count>struct EntryCacheTraits {typedef Entry<T,Args> EntryType;};
template<class Traits>class __declspec(align(128)) REntryCache {
public:
 // bsresource/bsresourceentrycache.h:64 PC_PDB_2019 measured Ctrl type.
 BSTAtomicValue<volatile unsigned int> Ctrl;typename Traits::EntryType** ppTable;unsigned int TableSize,TombstoneCount,Active,MaxActive,Misses;
 REntryCache():Ctrl(0){ppTable=static_cast<typename Traits::EntryType**>(DAP::Allocate(64*sizeof(void*)));TableSize=64;TombstoneCount=0;Active=0;MaxActive=16;Misses=0;std::memset(ppTable,0,64*sizeof(void*));}
};
template<class Handle,unsigned int N>struct StreamerTraits;
template<class T,class Args,class DB,unsigned int N>struct StreamerTraits<RHandleType<Entry<T,Args>,DB>,N> {
 struct StreamRequest {unsigned __int64 KeyHigh,KeyLow;StreamRequest* pLeft;StreamRequest* pRight;StreamRequest** ppRoot;unsigned __int64 ParentAndBlack;StreamRequest** ppTableSlot;Entry<T,Args>* pEntry;StreamRequest():KeyHigh(~0ull),KeyLow(~0ull),pLeft(0),pRight(0),ppRoot(0),ParentAndBlack(0),ppTableSlot(0),pEntry(0){}};
};
template<class Handle,unsigned int N>class Streamer;
template<class T,class Args,class DB,unsigned int N>class __declspec(align(128)) Streamer<RHandleType<Entry<T,Args>,DB>,N> {
 typedef typename StreamerTraits<RHandleType<Entry<T,Args>,DB>,N>::StreamRequest Request;
 Request* pTableA[N*2];
 BSTLocklessQueue::ObjMultiProdCons<Request,N,0> Queue;
 Args CArgsA[N];
 __declspec(align(128)) BSNonReentrantSpinLock SchedProtect;
 __declspec(align(64)) Request RescheduleSearchRequest;
 __declspec(align(128)) BSTAtomicValue<unsigned int> IDGen;
 Request* pRoot;Request* pLowest;Request* pTombstone;unsigned int TableActive;
public:Streamer();
};
extern unsigned char BSResource_Streamer_deadbeef_3;
// src: PC_PDB_2019 0x140363a10
template<>
Streamer<RHandleType<Entry<BGSCombinedCellGeometryDB::Data*,EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,EntryDB<BGSCombinedCellGeometryDB::DBTraits>>::CArgs>,EntryDB<BGSCombinedCellGeometryDB::DBTraits>>,2>::Streamer():IDGen(0),pRoot(0),pLowest(0),pTombstone(reinterpret_cast<Request*>(&BSResource_Streamer_deadbeef_3)),TableActive(0) {
 RescheduleSearchRequest.KeyHigh=0;
 RescheduleSearchRequest.KeyLow=0;
 std::memset(pTableA,0,sizeof(pTableA));
}
static_assert(sizeof(Streamer<RHandleType<Entry<BGSCombinedCellGeometryDB::Data*,EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,EntryDB<BGSCombinedCellGeometryDB::DBTraits>>::CArgs>,EntryDB<BGSCombinedCellGeometryDB::DBTraits>>,2>)==1920,"Combined streamer layout");
}
}   // namespace ns_BSResource_Streamer_ctor_BGSCombinedCellGeometryDB

// @f4 0x140363c00
namespace ns_BSSemaphore_ctor_int_int {
// Reference: saved FNV semaphore creation wrapper; target IAT identifies CreateSemaphoreA.
struct Semaphore {HANDLE handle;Semaphore* BSSemaphore_ctor_int_int(long,long);};
Semaphore* Semaphore::BSSemaphore_ctor_int_int(long initialCount,long maximumCount){handle=CreateSemaphoreA(0,initialCount,maximumCount,0);return this;}
}   // namespace ns_BSSemaphore_ctor_int_int

// @f4 0x140363c20
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_void_BGSCombinedCellGeometryDB {
extern void BSFixedString_ctor_void(void *);

uint8_t * BSResource_EntryDBTraits_CArgs_ctor_void_BGSCombinedCellGeometryDB(uint8_t *argument1)
{
  memset(argument1, 0, sizeof(uint8_t));
  BSFixedString_ctor_void(argument1 + 8);
  return argument1;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_void_BGSCombinedCellGeometryDB

// @f4 0x140363c40
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSCombinedCellGeometryDB {
uint64_t BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_ctor_BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType(uint64_t, uint64_t);
uint64_t BSFixedString_ctor_BSFixedString(uint64_t, uint64_t);

uint64_t BSResource_EntryDBTraits_CArgs_ctor_BGSCombinedCellGeometryDB(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_ctor_BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType(arg1, arg3);
    BSFixedString_ctor_BSFixedString(arg1 + 0x18, arg2);
    return arg1;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSCombinedCellGeometryDB

// @f4 0x140363c80
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSCombinedCellGeometryDB_2 {
uint64_t BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_ctor_BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType();
uint64_t BSFixedString_ctor_BSFixedString(uint64_t, uint64_t);

uint64_t BSResource_EntryDBTraits_CArgs_ctor_BGSCombinedCellGeometryDB_2(uint64_t arg1, uint64_t arg2)
{
    BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_ctor_BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType();
    BSFixedString_ctor_BSFixedString(arg1 + 0x18, arg2 + 0x18);
    return arg1;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSCombinedCellGeometryDB_2

// @f4 0x140363cb0
namespace ns_BGSCombinedCellGeometryDB_CDX_ctor {
// Not a PairOfUInt32: the PDB (PC_PDB_2019) shows BGSCombinedCellGeometryDB::CDX here. A plain pair until the real type is written.
struct PairOfUInt32 {
    uint32_t first;
    uint32_t second;
};

// src: RTTI — the vftables stamped into the object identify the CDX view of
// BGSCombinedCellGeometryDB, built over a BSTEventSink<ClearRegistryEvent>.
extern "C" char BSTEventSink_BSResource_Archive2_ClearRegistryEvent_vftable[];
extern "C" char BGSCombinedCellGeometryDB_CDX_vftable[];
extern "C" void* BSTSingletonSDMBase_pinstanceS_62;
extern "C" void* BSReadWriteLock_ctor(void* self);
extern "C" void BSBTreeFile_MemoryPager_ctor(void* self, uint32_t count, uint32_t itemSize);
extern "C" uint8_t BSBTreeFile_MemoryPager_AcquireRoot(void* data, void** out, void* field28, uint32_t* flag);

typedef void* volatile observed_ptr;

struct CombinedCellGeometryView {
    void* vtable;           // 0x00
    uint32_t unk08;         // 0x08
    uint32_t unk0c;         // 0x0c
    uint32_t unk10;         // 0x10
    uint32_t unk14;         // 0x14
    void* volatile field18; // 0x18
    void* volatile field20; // 0x20
    void* field28;          // 0x28
    PairOfUInt32 lock30;      // 0x30
};

void* ConstructCombinedCellGeometryView(CombinedCellGeometryView* self)
{
    self->vtable = &BSTEventSink_BSResource_Archive2_ClearRegistryEvent_vftable;

    void* base = &self->unk08;
    BSTSingletonSDMBase_pinstanceS_62 = base ? (char*)base - 8 : 0;

    self->vtable = &BGSCombinedCellGeometryDB_CDX_vftable;
    void* made = BSReadWriteLock_ctor(&self->unk0c);
    void* store = &self->unk14;
    void* observed = *(observed_ptr*)made;
    (void)observed;
    BSBTreeFile_MemoryPager_ctor(store, 1, 0x1000);

    self->field18 = store;
    self->field20 = 0;
    self->lock30.first = 0;
    self->lock30.second = 0;
    void* out;
    uint32_t flag;
    out = 0;
    self->field28 = 0;
    flag = 0;
    uint8_t added = BSBTreeFile_MemoryPager_AcquireRoot(self->field18, &out, &self->field28, &flag);

    self->field20 = out;
    if (flag)
        ((uint32_t*)out)[0x3ff] = 0x80000000u;
    self->lock30.second += added;
    return self;
}
}   // namespace ns_BGSCombinedCellGeometryDB_CDX_ctor

// @f4 0x140363db0
namespace ns_BGSCombinedCellGeometryDB_CDXInfoKey_ctor_BGSCombinedCellGeometryDB_CDXInfoKey_BSResource_ID {
extern int BGSCombinedCellGeometryDB_CDXInfoKey_ExtToType(uint32_t value);

struct PackedPair16 {
    uint64_t lo;
    uint64_t hi;
};

struct PackedSrc12 {
    uint32_t lo;
    uint32_t mid;
    uint32_t hi;
};

PackedPair16 *BGSCombinedCellGeometryDB_CDXInfoKey_ctor_BGSCombinedCellGeometryDB_CDXInfoKey_BSResource_ID(PackedPair16 *out, const uint64_t *flags, const PackedSrc12 *src)
{
    out->lo = (uint64_t)(int64_t)BGSCombinedCellGeometryDB_CDXInfoKey_ExtToType(src->mid) | (*flags & 0xffffffffffffff80ULL);
    out->hi = (uint64_t)src->lo | ((uint64_t)src->hi << 32);
    return out;
}
}   // namespace ns_BGSCombinedCellGeometryDB_CDXInfoKey_ctor_BGSCombinedCellGeometryDB_CDXInfoKey_BSResource_ID

// @f4 0x140363e40
namespace ns_BGSCombinedCellGeometryDB_CDXInfoKey_ctor_TESObjectCELL {
extern "C" uint32_t TESObjectCELL_GetDataX(void* self);
extern "C" uint32_t TESObjectCELL_GetDataY(void* self);

struct Cls {
    uint64_t value;
    uint64_t unk08;
};

struct Arg {
    uint8_t unk00[0x14];
    uint32_t unk14;
    uint8_t unk18[0x28];
    uint8_t flags40;
    uint8_t unk41[0x87];
    void* unk_c8;
};

extern "C" Cls* BGSCombinedCellGeometryDB_CDXInfoKey_ctor_TESObjectCELL(Cls* self, Arg* arg)
{
    self->unk08 = 0;
    if (arg->flags40 & 1) {
        uint64_t v = static_cast<uint64_t>(arg->unk14) << 32;
        v |= 0x80ULL;
        self->value = v;
        return self;
    }
    void* p = arg->unk_c8;
    if (p != nullptr) {
        uint32_t ebx = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x14);
        uint32_t a = TESObjectCELL_GetDataX(arg);
        uint64_t rdi = (static_cast<uint64_t>(ebx) << 12) | (a & 0xfffU);
        rdi <<= 12;
        uint32_t b = TESObjectCELL_GetDataY(arg);
        uint64_t r = (rdi) | (b & 0xfffU);
        self->value = r << 8;
        return self;
    }
    self->value = 0;
    return self;
}
}   // namespace ns_BGSCombinedCellGeometryDB_CDXInfoKey_ctor_TESObjectCELL

// @f4 0x140363fb0
namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_BGSCombinedCellGeometryDB {
struct Object
{
    uint64_t unknown000;
    uint8_t unknown008[0x8];
    uint32_t unknown010;
};

void BSFixedString_ctor_BSFixedString_2(uint8_t* destination, uint8_t* source);

Object* BSQueuedResourceCollection_HandleEntry_ctor_BGSCombinedCellGeometryDB(Object* destination, Object* source)
{
    destination->unknown000 = source->unknown000;
    source->unknown000 = 0;
    BSFixedString_ctor_BSFixedString_2(destination->unknown008, source->unknown008);
    destination->unknown010 = source->unknown010;
    source->unknown010 = 0xffffffff;
    return destination;
}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_BGSCombinedCellGeometryDB

// @f4 0x140367060
namespace ns_BSResource_REntryCache_AcquireIfAvailOrBusyImpl_BGSCombinedCellGeometryDB {
struct _140367060_Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    bool operator==(const _140367060_Key& o) const {
        uint64_t x = ((uint64_t)b << 32) | a;
        uint64_t y = ((uint64_t)o.b << 32) | o.a;
        return (y == x) & (o.c == c);
    }
};

extern "C" {
extern uint8_t BSResource_REntryCache_deadbeef_10[];
_140367060_Key** BSResource_REntryCache_Search_BGSCombinedCellGeometryDB(void* self, const _140367060_Key* key, void* sentinel);
uint32_t BSResource_Entry_ReplicateIfAvailableOrBusy_BGSCombinedCellGeometryDB(void* node);
}

// Looks up a 12-byte key in a tree against a sentinel and dispatches an action on exact match.
// src: reasoned name
uint32_t LookupAndApply(void* self, const _140367060_Key* key) {
    _140367060_Key** p = BSResource_REntryCache_Search_BGSCombinedCellGeometryDB(self, key, BSResource_REntryCache_deadbeef_10);
    if (p && *p && *p != (_140367060_Key*)BSResource_REntryCache_deadbeef_10) {
        if (*key == **p) {
            return BSResource_Entry_ReplicateIfAvailableOrBusy_BGSCombinedCellGeometryDB(*p);
        }
    }
    return 0;
}
}   // namespace ns_BSResource_REntryCache_AcquireIfAvailOrBusyImpl_BGSCombinedCellGeometryDB

// @f4 0x1403670e0
namespace ns_BSResource_REntryCache_AcquireIfExist_BGSCombinedCellGeometryDB {
struct _1403670e0_VolInt {
    volatile long v;
    _1403670e0_VolInt() {}
    explicit _1403670e0_VolInt(long x) : v(x) {}
};

static __forceinline long _1403670e0_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1403670e0_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfExistImpl_BGSCombinedCellGeometryDB(_1403670e0_Lock* self, void* arg);
}


struct _1403670e0_Lock {
    _1403670e0_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1403670e0_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _1403670e0_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock(void* arg);
};


void _1403670e0_Lock::WithReadLock(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfExistImpl_BGSCombinedCellGeometryDB(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExist_BGSCombinedCellGeometryDB

// @f4 0x140367190
namespace ns_BSResource_REntryCache_AcquireIfExist_BGSCombinedCellGeometryDB_2 {
struct _140367190_VolInt {
    volatile long v;
    _140367190_VolInt() {}
    explicit _140367190_VolInt(long x) : v(x) {}
};

static __forceinline long _140367190_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _140367190_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfExistImpl_BGSCombinedCellGeometryDB_2(_140367190_Lock* self, void* arg);
}


struct _140367190_Lock {
    _140367190_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _140367190_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _140367190_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock(void* arg);
};


void _140367190_Lock::WithReadLock(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfExistImpl_BGSCombinedCellGeometryDB_2(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExist_BGSCombinedCellGeometryDB_2

// @f4 0x140367240
namespace ns_BSResource_REntryCache_AcquireIfExistImpl_BGSCombinedCellGeometryDB {
struct Key
{
    uint32_t lo;    // 00
    uint32_t hi;    // 04
    uint32_t extra; // 08

    uint64_t Wide() const { return ((uint64_t)hi << 32) | lo; }
    bool operator==(const Key& a_rhs) const { return (Wide() == a_rhs.Wide()) & (extra == a_rhs.extra); }
};

struct Entry
{
    Key key;                // 00
    volatile long refCount; // 0C
};

extern Entry BSResource_REntryCache_deadbeef_10;

Entry** BSResource_REntryCache_Search_BGSCombinedCellGeometryDB(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl_BGSCombinedCellGeometryDB(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search_BGSCombinedCellGeometryDB(a_map, a_key, &BSResource_REntryCache_deadbeef_10);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &BSResource_REntryCache_deadbeef_10 && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExistImpl_BGSCombinedCellGeometryDB

// @f4 0x1403672c0
namespace ns_BSResource_REntryCache_AcquireIfExistImpl_BGSCombinedCellGeometryDB_2 {
struct Key
{
    uint32_t lo;    // 00
    uint32_t hi;    // 04
    uint32_t extra; // 08

    uint64_t Wide() const { return ((uint64_t)hi << 32) | lo; }
    bool operator==(const Key& a_rhs) const { return (Wide() == a_rhs.Wide()) & (extra == a_rhs.extra); }
};

struct Entry
{
    Key key;                // 00
    volatile long refCount; // 0C
};

extern Entry BSResource_REntryCache_deadbeef_9;

Entry** BSResource_REntryCache_Search_BGSCombinedCellGeometryDB_2(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl_BGSCombinedCellGeometryDB_2(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search_BGSCombinedCellGeometryDB_2(a_map, a_key, &BSResource_REntryCache_deadbeef_9);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &BSResource_REntryCache_deadbeef_9 && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExistImpl_BGSCombinedCellGeometryDB_2

// @f4 0x140367340
namespace ns_BSResource_REntryCache_AcquireReadCtrl_BGSCombinedCellGeometryDB {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void BSResource_REntryCache_AcquireReadCtrl_BGSCombinedCellGeometryDB(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	long iExpected = apCtrl->iValue & 0x7fffffff;
	long iOld;
	while ((iOld = apCtrl->CompareExchange(iExpected, iExpected + 1)) != iExpected)
	{
		if (iOld < 0)
		{
			arSleep.Wait();
			iExpected = apCtrl->iValue;
		}
		else
			iExpected = iOld;
		iExpected &= 0x7fffffff;
	}
}
}   // namespace ns_BSResource_REntryCache_AcquireReadCtrl_BGSCombinedCellGeometryDB

// @f4 0x1403673d0
namespace ns_BSResource_REntryCache_AcquireReadCtrl_BGSCombinedCellGeometryDB_2 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void BSResource_REntryCache_AcquireReadCtrl_BGSCombinedCellGeometryDB_2(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	long iExpected = apCtrl->iValue & 0x7fffffff;
	long iOld;
	while ((iOld = apCtrl->CompareExchange(iExpected, iExpected + 1)) != iExpected)
	{
		if (iOld < 0)
		{
			arSleep.Wait();
			iExpected = apCtrl->iValue;
		}
		else
			iExpected = iOld;
		iExpected &= 0x7fffffff;
	}
}
}   // namespace ns_BSResource_REntryCache_AcquireReadCtrl_BGSCombinedCellGeometryDB_2

// @f4 0x140367460
namespace ns_BGSCombinedCellGeometryDB_Unpacker_AcquireUpdate {
typedef struct _CRITICAL_SECTION_X { void* opaque[5]; } CRITICAL_SECTION_X;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_X*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_X*);
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void*);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void*, long, long*);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void*, unsigned long, int);

struct CritSecGuard
{
    CRITICAL_SECTION_X* cs;
    CritSecGuard(CRITICAL_SECTION_X* c) : cs(c) { EnterCriticalSection(cs); }
    ~CritSecGuard() { if (cs) LeaveCriticalSection(cs); }
};

namespace BGSCombinedCellGeometryDB {
class Unpacker
{
public:
    void AcquireUpdate();

    unsigned char pad0[0x60580];
    void* hSemaphore;
    unsigned char pad1[0x60590 - 0x60588];
    void* hWaitEvent;
    void* hResetEvent;
    CRITICAL_SECTION_X lock;
    void* pad2;
    volatile long count;
    volatile bool flag;  // cross-thread "update pending" flag, cleared by the worker in ReleaseUpdate (0x14036e840)
};

// src: PC_PDB_2019 0x140367460
void Unpacker::AcquireUpdate()
{
    {
        CritSecGuard guard(&lock);
        if (!flag)
        {
            ResetEvent(hResetEvent);
            flag = true;
            ReleaseSemaphore(hSemaphore, 1, 0);
        }
    }
    _InterlockedIncrement(&count);
    WaitForSingleObjectEx(hWaitEvent, 0xFFFFFFFF, 0);
}
}
}   // namespace ns_BGSCombinedCellGeometryDB_Unpacker_AcquireUpdate

// @f4 0x1403674f0
namespace ns_BSResource_REntryCache_AcquireWriteCtrl_BGSCombinedCellGeometryDB {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void BSResource_REntryCache_AcquireWriteCtrl_BGSCombinedCellGeometryDB(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleep.Wait();
	_mm_mfence();
}
}   // namespace ns_BSResource_REntryCache_AcquireWriteCtrl_BGSCombinedCellGeometryDB

// @f4 0x140367570
namespace ns_BSResource_REntryCache_AcquireWriteCtrl_BGSCombinedCellGeometryDB_2 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void BSResource_REntryCache_AcquireWriteCtrl_BGSCombinedCellGeometryDB_2(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleep.Wait();
	_mm_mfence();
}
}   // namespace ns_BSResource_REntryCache_AcquireWriteCtrl_BGSCombinedCellGeometryDB_2

// @f4 0x1403676f0
namespace ns_BSTArray_Add_BGSCombinedCellGeometryDB {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The allocator of a BSTSmallArray with room for 48 bytes in place: the top bit of the capacity word says the items
// are in the local buffer.  src: RTTI (BSTSmallArrayHeapAllocator)
struct Unknown_Allocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint64_t localData[6];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

struct Unknown_Field {
    void* unk00;
};

void BSFixedString_ctor_BSFixedString_2(Unknown_Field* field, Unknown_Field* other) throw();

// An item of the array; moving it leaves the source empty.
struct Unknown_Item {
    Unknown_Item(Unknown_Item&& other)
    {
        unk00 = other.unk00;
        other.unk00 = nullptr;
        BSFixedString_ctor_BSFixedString_2(&unk08, &other.unk08);
        unk10 = other.unk10;
        other.unk10 = 0xffffffff;
    }

    void* unk00;
    Unknown_Field unk08;
    uint32_t unk10;
};

// A BSTSmallArray of 24-byte items.
class Unknown {
public:
    Unknown_Item* Data()
    {
        void* items;
        if (allocator.capacity & 0x80000000) {
            items = &allocator.heapData;
        } else {
            items = allocator.heapData;
        }
        return static_cast<Unknown_Item*>(items);
    }

    uint32_t BSTArray_Add_BGSCombinedCellGeometryDB(Unknown_Item& item);

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// Adds an item at the end, moving it in; returns its index.
uint32_t Unknown::BSTArray_Add_BGSCombinedCellGeometryDB(Unknown_Item& item)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, 24);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (Data() + index) Unknown_Item(static_cast<Unknown_Item&&>(item));
    return index;
}
}   // namespace ns_BSTArray_Add_BGSCombinedCellGeometryDB

// @f4 0x1403677a0
namespace ns_BSTObjectArena_Add_BGSCombinedCellGeometryDB_2 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_Reserve_BGSCombinedCellGeometryDB(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add_BGSCombinedCellGeometryDB_2(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_Reserve_BGSCombinedCellGeometryDB(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_BGSCombinedCellGeometryDB_2

// @f4 0x1403677d0
namespace ns_BSTObjectArena_Add_BGSCombinedCellGeometryDB_3 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_Reserve_BGSCombinedCellGeometryDB_2(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add_BGSCombinedCellGeometryDB_3(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_Reserve_BGSCombinedCellGeometryDB_2(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_BGSCombinedCellGeometryDB_3

// @f4 0x140367800
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSCombinedCellGeometryDB_PreloadTask_PreloadRequest {
struct LockFreeQueue {
    void* items[0x800];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_BGSCombinedCellGeometryDB_PreloadTask_PreloadRequest(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_Add_BGSCombinedCellGeometryDB_PreloadTask_PreloadRequest(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7ff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7ff] = item;
    long tail = writeTail;
    if (items[tail & 0x7ff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7ff]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSCombinedCellGeometryDB_PreloadTask_PreloadRequest

// @f4 0x1403678d0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSCombinedCellGeometryDB_ModelDB_DBTraits_StorageType {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueEntry;

struct QueueCursor
{
    __declspec(align(128)) volatile long position;
};

struct WorkQueue
{
    enum { capacity = 0x4000, indexMask = capacity - 1 };

    QueueEntry* entries[capacity];
    QueueCursor reservedRead;
    QueueCursor committedRead;
    QueueCursor committedWrite;
    QueueCursor reservedWrite;
};

void BSTLocklessQueue_PtrMultiProdCons_Add_BGSCombinedCellGeometryDB_ModelDB_DBTraits_StorageType(WorkQueue* queue, QueueEntry* entry)
{
    long write = queue->reservedWrite.position;
    for (;;)
    {
        const long nextWrite = static_cast<long>(static_cast<uint32_t>(write) + 1);
        if (((queue->committedRead.position ^ nextWrite) & WorkQueue::indexMask) == 0)
            Sleep(0);
        else if (_InterlockedCompareExchange(&queue->reservedWrite.position, nextWrite, write) == write)
            break;
        write = queue->reservedWrite.position;
    }

    queue->entries[write & WorkQueue::indexMask] = entry;
    long committed = queue->committedWrite.position;
    while (queue->entries[committed & WorkQueue::indexMask] &&
           queue->committedWrite.position != queue->reservedWrite.position &&
           _InterlockedCompareExchange(&queue->committedWrite.position,
               static_cast<long>(static_cast<uint32_t>(committed) + 1), committed) == committed)
    {
        committed = queue->committedWrite.position;
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSCombinedCellGeometryDB_ModelDB_DBTraits_StorageType

// @f4 0x1403679a0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSCombinedCellGeometryDB {
struct LockFreeQueue {
    void* items[0x4];
    uint64_t gap0_00;
    uint64_t gap0_01;
    uint64_t gap0_02;
    uint64_t gap0_03;
    uint64_t gap0_04;
    uint64_t gap0_05;
    uint64_t gap0_06;
    uint64_t gap0_07;
    uint64_t gap0_08;
    uint64_t gap0_09;
    uint64_t gap0_10;
    uint64_t gap0_11;
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_BGSCombinedCellGeometryDB(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_Add_BGSCombinedCellGeometryDB(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x3) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x3] = item;
    long tail = writeTail;
    if (items[tail & 0x3]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x3]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSCombinedCellGeometryDB

// @f4 0x140367a70
namespace ns_BGSCombinedCellGeometryDB_PreloadTask_AddRequest {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class IOManager {
public:
	void ForceSignal();
};

extern IOManager* pIOManager_2;

struct SpinWait {
	SpinWait() : uiCount(0) {}
	void Wait()
	{
		if (uiCount < 10000) {
			++uiCount;
			Sleep(0);
		} else {
			Sleep(1);
		}
	}
	unsigned int uiCount;
};

namespace BGSCombinedCellGeometryDB {

class CDXInfoKey {
public:
	unsigned __int64 HighBits;
	unsigned __int64 LowBits;
};

class LoadTask {
public:
	virtual void DeleteThis(unsigned int auiFlags);
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	uint64_t unk20;
	uint64_t unk28;
	volatile long lRefCount;
};

class PreloadTask {
public:
	struct PreloadRequest {
		CDXInfoKey Key;
		LoadTask* pTask;
	};

	class RequestQueue {
	public:
		virtual void Unk00();
		virtual void Unk08();
		virtual bool TryPush(PreloadRequest* apRequest);
	};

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
	uint64_t unk78;
	RequestQueue Queue;

	void AddRequest(const CDXInfoKey& aCellKey, LoadTask* apLoadTask);
};

// src: PC_PDB_2019 0x140367a70
void PreloadTask::AddRequest(const CDXInfoKey& aCellKey, LoadTask* apLoadTask)
{
	LoadTask* pPending = apLoadTask;
	SpinWait kWait;

	for (;;) {
		PreloadRequest kRequest;
		kRequest.pTask = pPending;
		kRequest.Key = aCellKey;

		if (pPending)
			_InterlockedIncrement(&pPending->lRefCount);

		bool bFailed = !Queue.TryPush(&kRequest);

		LoadTask* pReleased = kRequest.pTask;
		if (pReleased) {
			long lRemaining = _InterlockedDecrement(&pReleased->lRefCount);
			if (lRemaining == 0)
				pReleased->DeleteThis(1);
		}

		pIOManager_2->ForceSignal();

		if (!bFailed)
			return;

		kWait.Wait();
	}
}

}
}   // namespace ns_BGSCombinedCellGeometryDB_PreloadTask_AddRequest

// @f4 0x140367b30
namespace ns_BGSCombinedCellGeometryDB_Unpacker_AddTask {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* a_handle, unsigned long a_milliseconds);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* a_semaphore, long a_releaseCount, long* a_previousCount);

// BGSCombinedCellGeometryDB_Unpacker_AddTask: blocking push. Waits on the free-slot semaphore until the queue accepts
// a_item, then signals the item semaphore once.

struct PreloadRequest
{
    void* unk00;
};

class RequestQueue
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual bool TryPush(const PreloadRequest& a_item);
};

struct RequestQueueOwner
{
    void BGSCombinedCellGeometryDB_Unpacker_AddTask(const PreloadRequest& a_item);

    unsigned char pad00000[0x80];
    RequestQueue queue;
    unsigned char pad00088[0x604f8];
    void* itemSemaphore;
    void* freeSemaphore;
};

void RequestQueueOwner::BGSCombinedCellGeometryDB_Unpacker_AddTask(const PreloadRequest& a_item)
{
    do {
        WaitForSingleObject(freeSemaphore, 0xffffffff);
    } while (!queue.TryPush(a_item));
    ReleaseSemaphore(itemSemaphore, 1, 0);
}
}   // namespace ns_BGSCombinedCellGeometryDB_Unpacker_AddTask

// @f4 0x140367c20
namespace ns_BSTArray_AddUninitialized_BGSCombinedCellGeometryDB {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_BGSCombinedCellGeometryDB();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_BGSCombinedCellGeometryDB()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x30> > functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSCombinedCellGeometryDB

// @f4 0x140367c60
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSCombinedCellGeometryDB {
// Copies the indexed 8-byte slot of the source table and the entry after it into the destination pair.
void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSCombinedCellGeometryDB(void* dest, void* src, uint32_t index)
{
    memcpy_s(dest, 8, (char*)src + (uint64_t)index * 8, 8);
    uint64_t value = *(uint64_t*)((char*)src + 0x30 + (uint64_t)(index + 1) * 8);
    *(uint64_t*)((char*)dest + 8) = value;
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSCombinedCellGeometryDB

// @f4 0x140367ce0
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSCombinedCellGeometryDB {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// BSTScatterTableEntry<uint, NiPointer<NiNode>>: one slot of the hash table.
struct UintNiPointerNiNodeEntry {
    uint32_t key;
    void* value;
    UintNiPointerNiNodeEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, NiPointer<NiNode>>>
struct UintNiPointerNiNodeEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BGSCombinedCellGeometryDB(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintNiPointerNiNodeEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BGSCombinedCellGeometryDB(uint32_t count)
{
    return GetMemoryManager().Allocate(count * sizeof(UintNiPointerNiNodeEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSCombinedCellGeometryDB

// @f4 0x140367d30
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSCombinedCellGeometryDB_2 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// BSTScatterTableEntry<BSGeometry*, NiPointer<BSFadeNode>>: one slot of the hash table.
struct BSGeometryNiPointerBSFadeNodeEntry {
    void* key;
    void* value;
    BSGeometryNiPointerBSFadeNodeEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSGeometry*, NiPointer<BSFadeNode>>>
struct BSGeometryNiPointerBSFadeNodeEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BGSCombinedCellGeometryDB_2(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSGeometryNiPointerBSFadeNodeEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BGSCombinedCellGeometryDB_2(uint32_t count)
{
    return GetMemoryManager().Allocate(count * sizeof(BSGeometryNiPointerBSFadeNodeEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSCombinedCellGeometryDB_2

// @f4 0x140367d80
namespace ns_BSBTreeFile_PGFSEDL_BalancedInsert_BGSCombinedCellGeometryDB {
struct LeafEntry {
    unsigned __int64 first;
    unsigned __int64 second;
    LeafEntry(const LeafEntry& other) : first(other.first), second(other.second) {}
};

struct TreeLeaf {
    enum { capacity = 254 };
    LeafEntry entries[capacity];
    unsigned char pageMetadata[28];
    unsigned countAndType;

    unsigned count() const { return countAndType & 0x7fffffff; }
    void setCount(unsigned size) { countAndType = 0x80000000u | size; }

    void copy(unsigned dest, const TreeLeaf& source, unsigned first, unsigned count) {
        if (count != 0) {
            unsigned bytes = count * static_cast<unsigned>(sizeof(LeafEntry));
            memcpy_s(entries + dest, bytes, source.entries + first, bytes);
        }
    }

    void openSlot(unsigned index, unsigned count) {
        if (count) {
            unsigned bytes = count * static_cast<unsigned>(sizeof(LeafEntry));
            memmove_s(entries + index + 1, bytes, entries + index, bytes);
        }
    }

    void move(unsigned dest, unsigned first, unsigned count) {
        if (first != dest && count) {
            unsigned bytes = count * static_cast<unsigned>(sizeof(LeafEntry));
            memmove_s(entries + dest, bytes, entries + first, bytes);
        }
    }
};

struct LeafSplit {
    unsigned middle;
    unsigned transfer;
};

struct InteriorPage {
    LeafEntry keys[170];
};

enum RebalancedSide { Neither, MovedLeft, MovedRight };

bool BSBTreeFile_PGFSEDL_BalancedInsert(TreeLeaf* left, TreeLeaf* right, TreeLeaf* leaf, const LeafEntry& entry,
                   unsigned index, InteriorPage* parent, unsigned child, RebalancedSide& changed)
{
    const unsigned capacity = TreeLeaf::capacity;
    enum { leftSibling, rightSibling };
    unsigned sizes[2];
    const unsigned leftSize = left ? left->count() : capacity;
    sizes[leftSibling] = leftSize;
    sizes[rightSibling] = right ? right->count() : capacity;

    bool success;
    if (sizes[rightSibling] < capacity) {
        LeafSplit split;
        split.middle = (sizes[rightSibling] + capacity) / 2;
        split.transfer = capacity - split.middle;
        right->move(split.transfer, 0, sizes[rightSibling]);
        if (index <= split.middle) {
            right->copy(0, *leaf, split.middle, split.transfer);
            leaf->openSlot(index, split.middle - index);
            new (leaf->entries + index) LeafEntry(entry);
        } else {
            unsigned suffixStart = index - split.middle;
            unsigned rightIndex = suffixStart - 1;
            right->copy(0, *leaf, split.middle + 1, rightIndex);
            new (right->entries + rightIndex) LeafEntry(entry);
            right->copy(suffixStart, *leaf, index, capacity - index);
        }
        unsigned siblingSize = sizes[rightSibling] + split.transfer;
        leaf->setCount(split.middle + 1);
        right->setCount(siblingSize);
        parent->keys[child] = leaf->entries[split.middle];
        changed = MovedRight;
        success = true;
    } else if (sizes[leftSibling] < sizes[rightSibling]) {
        LeafSplit split;
        split.middle = (sizes[leftSibling] + capacity) / 2;
        split.transfer = capacity - split.middle;
        if (split.transfer <= index) {
            left->copy(sizes[leftSibling], *leaf, 0, split.transfer);
            unsigned dest = index - split.transfer;
            leaf->move(0, split.transfer, dest);
            new (leaf->entries + index - split.transfer) LeafEntry(entry);
            leaf->move(dest + 1, index, capacity - index);
        } else {
            left->copy(sizes[leftSibling], *leaf, 0, index);
            unsigned remaining = split.transfer - index;
            unsigned dest = sizes[leftSibling] + index;
            new (left->entries + dest) LeafEntry(entry);
            --remaining;
            left->copy(dest + 1, *leaf, index, remaining);
            leaf->move(0, remaining + index, split.middle + 1);
        }
        unsigned siblingSize = sizes[leftSibling] + split.transfer;
        leaf->setCount(split.middle + 1);
        left->setCount(siblingSize);
        parent->keys[child - 1] = left->entries[siblingSize - 1];
        changed = MovedLeft;
        success = true;
    } else {
        success = false;
        changed = Neither;
    }
    return success;
}
}   // namespace ns_BSBTreeFile_PGFSEDL_BalancedInsert_BGSCombinedCellGeometryDB

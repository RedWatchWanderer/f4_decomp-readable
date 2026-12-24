// Functions of bsmenu/BSScaleformFileOpener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include <atomic>
#include <new>
#include "Setting.h"
#include <string.h>
#include <stddef.h>
#include <cstring>
#include <stdarg.h>
#include "BSTArray.h"

// @f4 0x142114650
namespace ns_BSScaleformFileOpener_ctor {
extern "C" void* Scaleform_RefCountImplCore_vftable;
extern "C" void* BSScaleformFileOpener_vftable;
extern "C" uint32_t GFx_Compile_with_SF_BUILD_DEBUG;

struct Cls {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" Cls* BSScaleformFileOpener_ctor(Cls* self)
{
    void* vt1 = &Scaleform_RefCountImplCore_vftable;
    void* vt2 = &BSScaleformFileOpener_vftable;
    self->unk10 = 0xc;
    self->vtable = vt1;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk08 = 1;
    GFx_Compile_with_SF_BUILD_DEBUG = 0;
    self->vtable = vt2;
    return self;
}
}   // namespace ns_BSScaleformFileOpener_ctor

// @f4 0x142114690
namespace ns_BSScaleformFileOpener_dtor {
struct DispatchObject { const void* dispatch; };
extern const char Scaleform_GFx_State_vftable[];
void Scaleform_RefCountImplCore_dtor(DispatchObject* self);

void BSScaleformFileOpener_dtor(DispatchObject* self)
{
    self->dispatch = Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(self);
}
}   // namespace ns_BSScaleformFileOpener_dtor

// @f4 0x1421146b0
namespace ns_BSScaleformFileOpener_OpenFile {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3(void*, int, int, int);
};

extern __declspec(thread) int etMemContextS_2;

void BSScaleformFileOpener_OpenFile(Object* apArg1, void* apArg2, int apArg3, int apArg4)
{
    int value = etMemContextS_2;
    etMemContextS_2 = 0x43;
    apArg1->vf3(apArg2, 0, apArg3, apArg4);
    etMemContextS_2 = value;
}
}   // namespace ns_BSScaleformFileOpener_OpenFile

// @f4 0x142114710
namespace ns_BSScaleformFileOpener_GetFileModifyTime {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int BSScaleformFileOpener_GetFileModifyTime();
};

int BGSActionData::BSScaleformFileOpener_GetFileModifyTime() {
    return 0;
}
}   // namespace ns_BSScaleformFileOpener_GetFileModifyTime

// @f4 0x142114aa0
namespace ns_BSScaleformFileOpener_InitSDM {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

namespace BSResource
{
    class Location;
    class IEntryDB
    {
    public:
        virtual void v0();
    };

    void GetLocationRoot(Location*& arpRoot, bool abCreate) throw();
    void RegisterDBForExtension(unsigned int auiExt, IEntryDB* apDB) throw();

    template <class Traits>
    class EntryDB : public IEntryDB
    {
    public:
        EntryDB() throw();
        char pad[0xf8];
        Location* pRoot;            // 0x100
    };
}

namespace ScaleformFile { struct DBTraits; }

extern BSResource::EntryDB<ScaleformFile::DBTraits>* BSTSingletonSDMBase_pinstanceS_357;   // EntryDB<DBTraits>::pinstance
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_223[0x108];                                    // cBuffer
extern unsigned int SWFExt_uiExt;
extern unsigned int GFXExt_uiExt;

class BSScaleformFileOpener
{
public:
    static void InitSDM();
};

// src: PC_PDB_2019 0x142114aa0
void BSScaleformFileOpener::InitSDM()
{
    ScopedMemoryContext memoryContext(0x44);
    BSResource::Location* proot = 0;
    BSResource::GetLocationRoot(proot, false);
    if (!BSTSingletonSDMBase_pinstanceS_357)
        BSTSingletonSDMBase_pinstanceS_357 = new (BSTSingletonSDMOpStaticBuffer_cBuffer_223) BSResource::EntryDB<ScaleformFile::DBTraits>();
    BSTSingletonSDMBase_pinstanceS_357->pRoot = proot;
    BSResource::RegisterDBForExtension(SWFExt_uiExt, BSTSingletonSDMBase_pinstanceS_357);
    BSResource::RegisterDBForExtension(GFXExt_uiExt, BSTSingletonSDMBase_pinstanceS_357);
}
}   // namespace ns_BSScaleformFileOpener_InitSDM

// @f4 0x142114b50
namespace ns_BSScaleformFileOpener_FlushReleases {
extern __declspec(thread) int etMemContextS_2;
extern void* BSTSingletonSDMBase_pinstanceS_357;
void BSResource_EntryDB_ScaleformFile_DBTraits_FlushReleases(void*, int);

void BSScaleformFileOpener_FlushReleases(unsigned char apArg1)
{
    int value = etMemContextS_2;
    etMemContextS_2 = 0x43;
    BSResource_EntryDB_ScaleformFile_DBTraits_FlushReleases(BSTSingletonSDMBase_pinstanceS_357, apArg1);
    etMemContextS_2 = value;
}
}   // namespace ns_BSScaleformFileOpener_FlushReleases

// @f4 0x142114ba0
namespace ns_BSScaleformFileOpener_KillSDM {
// Extension ids registered for the Scaleform file database.
extern uint32_t GFXExt_uiExt;
extern uint32_t SWFExt_uiExt;
// The Scaleform file database instance.
extern uint8_t* BSTSingletonSDMBase_pinstanceS_357;

struct IEntryDB;

bool BSResource_UnregisterDBExtension(uint32_t extensionId, IEntryDB*& removedDatabase);
void BSResource_EntryBucketQueue_Process_lambda_01da9c02(void* bucketQueue, uint8_t** releaseContext);

struct AllocationContextScope
{
    uint32_t previous;
    void Enter(uint32_t context)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = context;
    }
    void Leave() { etMemContextS_2 = previous; }
};

// Unregisters the Scaleform file database and flushes its pending entry queue.
void BSScaleformFileOpener_KillSDM()
{
    IEntryDB* removedDatabase;
    BSResource_UnregisterDBExtension(GFXExt_uiExt, removedDatabase);
    BSResource_UnregisterDBExtension(SWFExt_uiExt, removedDatabase);

    AllocationContextScope scope;
    scope.Enter(0x43);
    uint8_t* database = BSTSingletonSDMBase_pinstanceS_357 + 0x100;
    void* bucketQueue = database + 0x880;
    for (size_t pass = 2; pass != 0; --pass)
        BSResource_EntryBucketQueue_Process_lambda_01da9c02(bucketQueue, &database);
    scope.Leave();
}
}   // namespace ns_BSScaleformFileOpener_KillSDM

// @f4 0x142114c40
namespace ns_BSScaleformFileOpener_ExistsIn {
extern uint64_t BSTSingletonSDMBase_pinstanceS_357;
extern void BSResource_IEntryDB_ExistsIn(uint64_t, uint64_t);
extern uint64_t BSResource_ID_ctor_char(uint64_t, uint64_t);

void BSScaleformFileOpener_ExistsIn(uint64_t argument1)
{
  uint64_t value1;
  uint64_t value2;
  uint8_t buffer18 [16];

  value1 = BSTSingletonSDMBase_pinstanceS_357;
  value2 = BSResource_ID_ctor_char((uint64_t)(buffer18), (uint64_t)(argument1));
  BSResource_IEntryDB_ExistsIn((uint64_t)(value1), (uint64_t)(value2));
  return;
}
}   // namespace ns_BSScaleformFileOpener_ExistsIn

// @f4 0x142114cc0
namespace ns_BSResource_REntryCache_Acquire_BSScaleformFileOpener {
namespace BSResource {

struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID_142114cc0 : public FileID {
    uint32_t uiDir;
};

struct Entry {
    ID_142114cc0 id;
    volatile long refCount;
    uint64_t pad10;
    void* pData18;
    void* pData20;
    uint32_t uiFlags28;
    uint32_t pad2c;
};

struct VolInt {
    volatile long v;
    explicit VolInt(long x) : v(x) {}
};

} // namespace BSResource

extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

extern uint32_t BSResource_REntryCache_deadbeef_16;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

extern BSResource::Entry* BSResource_REntryCache_Create_BSScaleformFileOpener(void* self, const BSResource::ID_142114cc0& arID);
extern void BSResource_REntryCache_RemoveTombstones_BSScaleformFileOpener(void* self);
extern BSResource::Entry** BSResource_REntryCache_Search_BSScaleformFileOpener(void* self, const BSResource::ID_142114cc0& arID, void* sentinel);
extern void* MemoryManager_Allocate(void* memMgr, uint64_t size, uint32_t align, bool aligned);
extern void MemoryManager_UpdateInitState(void* memMgr, uint32_t* fence);
extern void BSResource_EntryBase_ctor_BSResource_ID(void* entry, const BSResource::ID_142114cc0& arID);
extern void* BSResource_DAP_Allocate(uint32_t size);
extern void BSResource_DAP_Deallocate(void* ptr);

namespace BSResource {

struct REntryCache {
    volatile long lock;
    uint32_t pad04;
    Entry** pTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiGrowThreshold;
    uint32_t uiTotalAllocated;

    void LockRead(uint32_t& spins) {
        int32_t cur = lock & 0x7FFFFFFF;
        VolInt expected(cur);
        VolInt desired(cur + 1);
        long prev = _InterlockedCompareExchange(&lock, desired.v, expected.v);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            VolInt exp2(cur);
            VolInt des2(cur + 1);
            prev = _InterlockedCompareExchange(&lock, des2.v, exp2.v);
        }
    }

    bool UpgradeToWrite(uint32_t& spins) {
        VolInt desired((long)0x80000000);
        VolInt expected(1);
        bool ok = (_InterlockedCompareExchange(&lock, desired.v, expected.v) == 1);
        if (!ok) {
            _InterlockedDecrement(&lock);
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } else {
            _mm_mfence();
        }
        return ok;
    }

    void UnlockWrite() {
        VolInt zero(0);
        _mm_mfence();
        _InterlockedExchange(&lock, zero.v);
    }

    static void InsertIntoTable(Entry** table, uint32_t cap, Entry* entry) {
        uint32_t mask = cap - 1;
        uint32_t idx = entry->id.uiFile & mask;
        uint32_t probes = mask;
        do {
            if (!table[idx]) {
                table[idx] = entry;
                probes = 1;
            } else {
                idx = (idx * 5 + 1) & mask;
            }
        } while (--probes != 0);
    }

    Entry* Acquire(const ID_142114cc0& arID, void (&arFunctor)(const Entry&));
};

// Acquires or creates a cached resource entry by ID, growing or purging tombstones as needed.
// src: PC_PDB_2019 0x142114cc0
Entry* REntryCache::Acquire(const ID_142114cc0& arID, void (&arFunctor)(const Entry&)) {
    Entry* pEntry = 0;
    struct { uint32_t n; } uiSpins = { 0 };

    do {
        LockRead(uiSpins.n);
        Entry** ppSlot = BSResource_REntryCache_Search_BSScaleformFileOpener(this, arID, &BSResource_REntryCache_deadbeef_16);
        if (ppSlot) {
            Entry* pFound = *ppSlot;
            uint32_t bTombstone = (pFound == (Entry*)&BSResource_REntryCache_deadbeef_16);
            if (!bTombstone && pFound) {
                _InterlockedIncrement(&pFound->refCount);
                pEntry = pFound;
                _mm_mfence();
                _InterlockedDecrement(&lock);
                continue;
            }
            if (uiCount + 1 < uiGrowThreshold) {
                if (UpgradeToWrite(uiSpins.n)) {
                    pEntry = BSResource_REntryCache_Create_BSScaleformFileOpener(this, arID);
                    arFunctor(*pEntry);
                    if (uiCapacity > 0x20 && uiTombstones > (uiCapacity >> 1)) {
                        BSResource_REntryCache_RemoveTombstones_BSScaleformFileOpener(this);
                        InsertIntoTable(pTable, uiCapacity, pEntry);
                        ++uiCount;
                        ++uiTotalAllocated;
                    } else {
                        *ppSlot = pEntry;
                        uiTombstones -= bTombstone;
                        ++uiCount;
                        ++uiTotalAllocated;
                    }
                    UnlockWrite();
                }
                continue;
            }
        }

        if (UpgradeToWrite(uiSpins.n)) {
            uint32_t oldCap = uiCapacity;
            uint32_t newCap = oldCap + oldCap;
            Entry** newTable = (Entry**)BSResource_DAP_Allocate(newCap * 8);
            memset(newTable, 0, (size_t)newCap * 8);
            for (uint32_t i = 0; i < uiCapacity; ++i) {
                Entry* e = pTable[i];
                if (e && e != (Entry*)&BSResource_REntryCache_deadbeef_16) {
                    InsertIntoTable(newTable, newCap, e);
                }
            }
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            Entry* e = (Entry*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Entry), 0, false);
            if (e) {
                BSResource_EntryBase_ctor_BSResource_ID(e, arID);
                e->pData18 = 0;
                e->pData20 = 0;
                e->uiFlags28 = 0;
                pEntry = e;
            } else {
                pEntry = 0;
            }
            arFunctor(*pEntry);
            InsertIntoTable(newTable, newCap, pEntry);
            BSResource_DAP_Deallocate(pTable);
            uiCapacity = newCap;
            pTable = newTable;
            uiTombstones = 0;
            uint32_t newThresh = (newCap * 2) / 3;
            if (newThresh < 16) {
                newThresh = 16;
            }
            ++uiCount;
            ++uiTotalAllocated;
            uiGrowThreshold = newThresh;
            UnlockWrite();
        }
    } while (!pEntry);

    return pEntry;
}

} // namespace BSResource
}   // namespace ns_BSResource_REntryCache_Acquire_BSScaleformFileOpener

// @f4 0x142115050
namespace ns_BSResource_REntryCache_Acquire_BSResource_ID_lambda_7706abfa {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apInitState);

public:
    void* Allocate(size_t auiSize, uint32_t auiAlign, bool abAligned);

    static __forceinline MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager&>(MemoryManager_Instance_cbuffer);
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

    __forceinline uint32_t Increment()
    {
        return static_cast<uint32_t>(_InterlockedIncrement(&lValue));
    }

    __forceinline uint32_t Decrement()
    {
        return static_cast<uint32_t>(_InterlockedDecrement(&lValue));
    }

    __forceinline uint32_t DecrementRelease()
    {
        _mm_mfence();
        return static_cast<uint32_t>(_InterlockedDecrement(&lValue));
    }

    __forceinline uint32_t ExchangeRelease(T aDesired)
    {
        _mm_mfence();
        return static_cast<uint32_t>(_InterlockedExchange(&lValue, static_cast<long>(aDesired)));
    }
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    __forceinline NiPointer() : m_pObject(0) {}
};

namespace ScaleformFile { struct FileData; struct DBTraits {}; }


namespace anon {
class CacheWrapper;
}

namespace BSResource {

class Stream;

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct DAP {
    static void* Allocate(uint32_t auiBytes);
    static void Deallocate(void* apPtr);
};

namespace SDirectory2 {
class Cursor;
bool Retrieve(Cursor& arCursor, BSTSmartPointer<Stream>& aspStream);
}

template <class TTraits>
class EntryDB {};

template <class TTraits, class TDB>
struct EntryDBTraits {
    struct CArgs {};
};

struct EntryBase {
    ID NameID;
    BSTAtomicValue<volatile uint32_t> Ctrl;
    BSTSmartPointer<Stream> pStream;
};

} // namespace BSResource

extern "C" void* BSResource_EntryBase_ctor_BSResource_ID(BSResource::EntryBase* apThis, const BSResource::ID& arID);

namespace BSResource {

template <class TType, class TCArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    TType Data;
    uint32_t UserFlags;

    __forceinline static Entry* AllocEntry(const ID& arID)
    {
        Entry* p = static_cast<Entry*>(MemoryManager::Instance().Allocate(sizeof(Entry), 0, false));
        if (p) {
            BSResource_EntryBase_ctor_BSResource_ID(p, arID);
            p->pNext = 0;
            p->Data = 0;
            p->UserFlags = 0;
            return p;
        }
        return 0;
    }
};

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

private:
    friend class anon::CacheWrapper;
    TEntry** Search(const ID& arID, const TEntry* const apSentinel) const;
    void RemoveTombstones();

public:
    TEntry* Create(const ID& arID);
};

} // namespace BSResource

typedef BSResource::EntryCacheTraits<
    ScaleformFile::FileData*,
    BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs,
    BSResource::DAP,
    64> CacheTraits;

extern "C" CacheTraits::TEntry BSResource_REntryCache_deadbeef_16;

namespace anon {

struct RetrieveLambda {
    BSResource::SDirectory2::Cursor** ppCursor;

    __forceinline void operator()(CacheTraits::TEntry* apEntry) const
    {
        BSResource::SDirectory2::Retrieve(**ppCursor, apEntry->pStream);
    }
};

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

static __forceinline void InsertFresh(CacheTraits::TEntry** appTable, uint32_t auiTableSize, CacheTraits::TEntry* apEntry)
{
    uint32_t mask = auiTableSize - 1;
    uint32_t idx = mask;
    idx &= (&apEntry->NameID.uiFile)[0];
    uint32_t rem = mask;
    do {
        if (appTable[idx] == 0) {
            appTable[idx] = apEntry;
            rem = 1;
        } else {
            idx = (idx * 5 + 1) & mask;
        }
    } while (--rem != 0);
}

class CacheWrapper : public BSResource::REntryCache<CacheTraits> {
public:
    __forceinline bool CompareUpgrade()
    {
        return Ctrl.CompareExchange(1, 0x80000000U) == 1;
    }

    TEntry* AcquireImpl(const BSResource::ID& arID, const RetrieveLambda& arFunctor);
};

// src: PC_PDB_2019 0x142115050
CacheWrapper::TEntry* CacheWrapper::AcquireImpl(
    const BSResource::ID& arID,
    const RetrieveLambda& arFunctor)
{
    TEntry* pResult = 0;
    SpinBackoff spinCount;
    do {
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

        TEntry** ppSlot = Search(arID, &BSResource_REntryCache_deadbeef_16);
        if (ppSlot) {
            TEntry* pFound = *ppSlot;
            uint32_t isTombstone = (pFound == &BSResource_REntryCache_deadbeef_16);
            if (!isTombstone && pFound) {
                pFound->Ctrl.Increment();
                pResult = pFound;
                Ctrl.DecrementRelease();
                continue;
            }
            if (Active + 1 < MaxActive) {
                bool bUpgraded = CompareUpgrade();
                if (!bUpgraded) {
                    Ctrl.Decrement();
                    spinCount.Wait();
                } else {
                    _mm_mfence();
                    pResult = Create(arID);
                    arFunctor(pResult);
                    if (TableSize > 0x20 && TombstoneCount > (TableSize >> 1)) {
                        RemoveTombstones();
                        InsertFresh(ppTable, TableSize, pResult);
                        ++Active;
                        ++Misses;
                    } else {
                        *ppSlot = pResult;
                        TombstoneCount -= isTombstone;
                        ++Active;
                        ++Misses;
                    }
                    Ctrl.ExchangeRelease(0);
                }
                continue;
            }
        }

        bool bUpgraded = CompareUpgrade();
        if (!bUpgraded) {
            Ctrl.Decrement();
            spinCount.Wait();
        } else {
            _mm_mfence();
            uint32_t newSize = TableSize << 1;
            TEntry** ppNewTable = static_cast<TEntry**>(BSResource::DAP::Allocate(newSize * 8));
            memset(ppNewTable, 0, static_cast<size_t>(newSize) * 8);
            for (uint32_t i = 0; i < TableSize; ++i) {
                TEntry* pOld = ppTable[i];
                if (pOld && pOld != &BSResource_REntryCache_deadbeef_16) {
                    InsertFresh(ppNewTable, newSize, pOld);
                }
            }
            pResult = TEntry::AllocEntry(arID);
            arFunctor(pResult);
            InsertFresh(ppNewTable, newSize, pResult);
            BSResource::DAP::Deallocate(ppTable);
            TableSize = newSize;
            ppTable = ppNewTable;
            TombstoneCount = 0;
            uint32_t newMax = (newSize * 2) / 3;
            if (newMax < 16) {
                newMax = 16;
            }
            ++Active;
            ++Misses;
            MaxActive = newMax;
            Ctrl.ExchangeRelease(0);
        }
    } while (!pResult);

    return pResult;
}

} // namespace anon
}   // namespace ns_BSResource_REntryCache_Acquire_BSResource_ID_lambda_7706abfa

// @f4 0x142115410
namespace ns_BSTIntrusiveRBTree_Iterate_BSScaleformFileOpener {
namespace ScaleformFile { struct FileData {}; struct DBTraits {}; }
namespace BSResource {
template<class T> class EntryDB {};
template<class T, class D> struct EntryDBTraits { struct CArgs {}; };
template<class T, class Args> class Entry {};
template<class T1, class T2> class RHandleType {};
template<class H, unsigned int N> struct StreamerTraits {
  struct StreamRequest {
    void* m_pad00;
    void* m_pad08;
    StreamRequest* m_left;    // 0x10
    StreamRequest* m_right;   // 0x18
    void* m_pad20;
    StreamRequest* m_parent;  // 0x28 (color bit in low bit)
  };
  struct StreamRequestKey {};
  struct RBTNodeAccess {};
};
}

template<class K, class V, class A> class BSTIntrusiveRBTree {
  struct LeftRight {};
  template<class Op> static K* Iterate(K* apNode);
public:
  struct Force { static K* (*get())(K*) { return &BSTIntrusiveRBTree::Iterate<LeftRight>; } };
};

// src: PC_PDB_2019 0x142115410
template<class K, class V, class A>
template<class Op>
K* BSTIntrusiveRBTree<K, V, A>::Iterate(K* apNode)
{
    K* succ = 0;
    if (apNode)
    {
        K* right = apNode->m_right;
        if (right)
        {
            succ = right;
            K* n = right->m_left;
            while (n)
            {
                succ = n;
                n = n->m_left;
            }
        }
        else
        {
            K* p = (K*)((uintptr_t)apNode->m_parent & ~(uintptr_t)1);
            while (p && !succ)
            {
                if (p->m_left == apNode)
                    succ = p;
                else
                {
                    apNode = p;
                    p = (K*)((uintptr_t)p->m_parent & ~(uintptr_t)1);
                }
            }
        }
    }
    return succ;
}

typedef BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData*, BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>, BSResource::EntryDB<ScaleformFile::DBTraits> >, 2> ST;
typedef BSTIntrusiveRBTree<ST::StreamRequest, ST::StreamRequestKey, ST::RBTNodeAccess> TREE;

ST::StreamRequest* (*forceIter)(ST::StreamRequest*) = &TREE::Force::get();
}   // namespace ns_BSTIntrusiveRBTree_Iterate_BSScaleformFileOpener

// @f4 0x142115480
namespace ns_BSResource_EntryBucketQueue_Process_lambda_01da9c02 {
// addr: 0x140d54b60
// src: PC_PDB_2019 0x140d54b60
// src: public symbol name, PC_PDB_2019 0x140d54b60

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 (BSNonReentrantSpinLock)
class BSNonReentrantSpinLock_140d54b60
{
public:
    void Lock()
    {
        unsigned int uiSpinCount = 0;
        while (_InterlockedCompareExchange(&iLock, 1, 0) != 0)
        {
            if (uiSpinCount < 10000)
            {
                ++uiSpinCount;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&iLock, 0);
    }

    volatile long iLock;
};

// BSResource::Entry
struct Entry_140d54b60
{
    uint8_t pad00[0x18];
    Entry_140d54b60* pNext;
};

// BSResource::EntryDBBase
class EntryDBBase_140d54b60
{
public:
    // ReleaseEntry
    void BSResource_EntryDBBase_ReleaseEntry_BSScaleformFileOpener(Entry_140d54b60* apEntry, uint32_t auiBucket);
};

// lambda capturing the database
struct Functor
{
    EntryDBBase_140d54b60* pDB;

    void operator()(Entry_140d54b60* apEntry, uint32_t auiBucket) const
    {
        pDB->BSResource_EntryDBBase_ReleaseEntry_BSScaleformFileOpener(apEntry, auiBucket);
    }
};

// BSResource::EntryQueue
struct EntryQueue_140d54b60
{
    BSNonReentrantSpinLock_140d54b60 kLock;
    Entry_140d54b60* pHead;
    Entry_140d54b60** ppTail;

    bool Pop(Entry_140d54b60*& arpEntry)
    {
        kLock.Lock();
        bool bResult;
        Entry_140d54b60* pEntry = pHead;
        if (pEntry)
        {
            arpEntry = pEntry;
            pHead = pEntry->pNext;
            pEntry->pNext = 0;
            bResult = true;
            if (!pHead)
                ppTail = &pHead;
        }
        else
            bResult = false;
        kLock.Unlock();
        return bResult;
    }
};

// BSResource::EntryBucketQueue
class EntryBucketQueue_140d54b60
{
public:
    void BSResource_EntryBucketQueue_Process_lambda_01da9c02(const Functor& aFunctor);

    EntryQueue_140d54b60 kQueues[2];
    volatile long uiCurrent;
};

void EntryBucketQueue_140d54b60::BSResource_EntryBucketQueue_Process_lambda_01da9c02(const Functor& aFunctor)
{
    uint32_t uiBucket;
    do
    {
        uiBucket = uiCurrent;
    } while ((uint32_t)_InterlockedCompareExchange(&uiCurrent, (uiBucket - 1) & 1, uiBucket) != uiBucket);

    EntryQueue_140d54b60& kQueue = kQueues[uiBucket];
    Entry_140d54b60* pEntry = 0;
    while (kQueue.Pop(pEntry))
        aFunctor(pEntry, uiBucket);
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_01da9c02

// @f4 0x142115570
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSScaleformFileOpener {
class RBNodeLocal;

extern "C" {
void __fastcall BSTIntrusiveRBTree_Rotate_BSScaleformFileOpener(RBNodeLocal** ppRoot, RBNodeLocal* pNode);
void __fastcall BSTIntrusiveRBTree_Rotate_BSScaleformFileOpener_2(RBNodeLocal** ppRoot, RBNodeLocal* pNode);
}

class RBNodeLocal {
public:
    uint8_t pad00[0x10];
    RBNodeLocal* pLeftChild;
    RBNodeLocal* pRightChild;
    uint64_t pad20;
    uint64_t uiParentPtrAndBlackBit;

    __forceinline bool IsBlack() const { return (uiParentPtrAndBlackBit & 1ULL) != 0; }
    __forceinline bool IsRed() const { return !(uiParentPtrAndBlackBit & 1ULL); }
    __forceinline void SetBlack() { uiParentPtrAndBlackBit |= 1ULL; }
    __forceinline void SetRed() { uiParentPtrAndBlackBit &= ~1ULL; }
    __forceinline void SetBlack(bool abBlack) {
        uiParentPtrAndBlackBit = abBlack ? (uiParentPtrAndBlackBit | 1ULL) : (uiParentPtrAndBlackBit & ~1ULL);
    }
    __forceinline RBNodeLocal* GetParent() const {
        return reinterpret_cast<RBNodeLocal*>(uiParentPtrAndBlackBit & ~1ULL);
    }
    __forceinline void SetParent(RBNodeLocal* apParent) {
        uiParentPtrAndBlackBit &= 1ULL;
        uiParentPtrAndBlackBit |= reinterpret_cast<uint64_t>(apParent);
    }
};

struct DirLR {
    static __forceinline RBNodeLocal*& Left(RBNodeLocal* n) { return n->pLeftChild; }
    static __forceinline RBNodeLocal*& Right(RBNodeLocal* n) { return n->pRightChild; }
};

struct DirRL {
    static __forceinline RBNodeLocal*& Left(RBNodeLocal* n) { return n->pRightChild; }
    static __forceinline RBNodeLocal*& Right(RBNodeLocal* n) { return n->pLeftChild; }
};

template <typename Dir>
static __forceinline void RotateInline(RBNodeLocal*& arpTreeRoot, RBNodeLocal* apNode) {
    RBNodeLocal* pPivot = Dir::Right(apNode);
    RBNodeLocal* pParent = apNode->GetParent();
    RBNodeLocal* pSub = Dir::Left(pPivot);
    Dir::Left(pPivot) = apNode;
    apNode->SetParent(pPivot);
    Dir::Right(apNode) = pSub;
    if (pSub) {
        pSub->SetParent(apNode);
    }
    if (!pParent) {
        arpTreeRoot = pPivot;
    } else if (Dir::Left(pParent) == apNode) {
        Dir::Left(pParent) = pPivot;
    } else {
        Dir::Right(pParent) = pPivot;
    }
    pPivot->SetParent(pParent);
}

// src: PC_PDB_2019 0x142115570
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSScaleformFileOpener(RBNodeLocal*& arpTreeRoot, RBNodeLocal*& arpChild, RBNodeLocal*& arpParent) {
    RBNodeLocal* pSibling = DirLR::Right(arpParent);
    if (pSibling->IsRed()) {
        pSibling->SetBlack();
        arpParent->SetRed();
        RotateInline<DirLR>(arpTreeRoot, arpParent);
        pSibling = DirLR::Right(arpParent);
    }
    RBNodeLocal* pNear = DirLR::Left(pSibling);
    RBNodeLocal* pFar = DirLR::Right(pSibling);
    bool bDone = false;
    if ((!pNear || pNear->IsBlack()) && (!pFar || pFar->IsBlack())) {
        pSibling->SetRed();
        arpChild = arpParent;
        arpParent = arpParent->GetParent();
    } else {
        if (!pFar || pFar->IsBlack()) {
            pNear->SetBlack();
            pSibling->SetBlack(false);
            BSTIntrusiveRBTree_Rotate_BSScaleformFileOpener_2(&arpTreeRoot, pSibling);
            pSibling = DirLR::Right(arpParent);
        }
        pSibling->SetBlack(arpParent->IsBlack());
        arpParent->SetBlack();
        if (DirLR::Right(pSibling)) {
            DirLR::Right(pSibling)->SetBlack();
        }
        BSTIntrusiveRBTree_Rotate_BSScaleformFileOpener(&arpTreeRoot, arpParent);
        bDone = true;
    }
    return bDone;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSScaleformFileOpener

// @f4 0x1421156b0
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSScaleformFileOpener_2 {
class RBNodeLocal;

extern "C" {
void __fastcall BSTIntrusiveRBTree_Rotate_BSScaleformFileOpener_2(RBNodeLocal** ppRoot, RBNodeLocal* pNode);
void __fastcall BSTIntrusiveRBTree_Rotate_BSScaleformFileOpener(RBNodeLocal** ppRoot, RBNodeLocal* pNode);
}

class RBNodeLocal {
public:
    uint8_t pad00[0x10];
    RBNodeLocal* pLeftChild;
    RBNodeLocal* pRightChild;
    uint64_t pad20;
    uint64_t uiParentPtrAndBlackBit;

    __forceinline bool IsBlack() const { return (uiParentPtrAndBlackBit & 1ULL) != 0; }
    __forceinline bool IsRed() const { return !(uiParentPtrAndBlackBit & 1ULL); }
    __forceinline void SetBlack() { uiParentPtrAndBlackBit |= 1ULL; }
    __forceinline void SetRed() { uiParentPtrAndBlackBit &= ~1ULL; }
    __forceinline void SetBlack(bool abBlack) {
        uiParentPtrAndBlackBit = abBlack ? (uiParentPtrAndBlackBit | 1ULL) : (uiParentPtrAndBlackBit & ~1ULL);
    }
    __forceinline RBNodeLocal* GetParent() const {
        return reinterpret_cast<RBNodeLocal*>(uiParentPtrAndBlackBit & ~1ULL);
    }
    __forceinline void SetParent(RBNodeLocal* apParent) {
        uiParentPtrAndBlackBit &= 1ULL;
        uiParentPtrAndBlackBit |= reinterpret_cast<uint64_t>(apParent);
    }
};

struct DirLR {
    static __forceinline RBNodeLocal*& Left(RBNodeLocal* n) { return n->pLeftChild; }
    static __forceinline RBNodeLocal*& Right(RBNodeLocal* n) { return n->pRightChild; }
};

struct DirRL {
    static __forceinline RBNodeLocal*& Left(RBNodeLocal* n) { return n->pRightChild; }
    static __forceinline RBNodeLocal*& Right(RBNodeLocal* n) { return n->pLeftChild; }
};

template <typename Dir>
static __forceinline void RotateInline(RBNodeLocal*& arpTreeRoot, RBNodeLocal* apNode) {
    RBNodeLocal* pPivot = Dir::Right(apNode);
    RBNodeLocal* pParent = apNode->GetParent();
    RBNodeLocal* pSub = Dir::Left(pPivot);
    Dir::Left(pPivot) = apNode;
    apNode->SetParent(pPivot);
    Dir::Right(apNode) = pSub;
    if (pSub) {
        pSub->SetParent(apNode);
    }
    if (!pParent) {
        arpTreeRoot = pPivot;
    } else if (Dir::Left(pParent) == apNode) {
        Dir::Left(pParent) = pPivot;
    } else {
        Dir::Right(pParent) = pPivot;
    }
    pPivot->SetParent(pParent);
}

// src: PC_PDB_2019 0x1421156b0
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSScaleformFileOpener_2(RBNodeLocal*& arpTreeRoot, RBNodeLocal*& arpChild, RBNodeLocal*& arpParent) {
    RBNodeLocal* pSibling = DirRL::Right(arpParent);
    if (pSibling->IsRed()) {
        pSibling->SetBlack();
        arpParent->SetRed();
        RotateInline<DirRL>(arpTreeRoot, arpParent);
        pSibling = DirRL::Right(arpParent);
    }
    RBNodeLocal* pNear = DirRL::Left(pSibling);
    RBNodeLocal* pFar = DirRL::Right(pSibling);
    bool bDone = false;
    if ((!pNear || pNear->IsBlack()) && (!pFar || pFar->IsBlack())) {
        pSibling->SetRed();
        arpChild = arpParent;
        arpParent = arpParent->GetParent();
    } else {
        if (!pFar || pFar->IsBlack()) {
            pNear->SetBlack();
            pSibling->SetBlack(false);
            BSTIntrusiveRBTree_Rotate_BSScaleformFileOpener(&arpTreeRoot, pSibling);
            pSibling = DirRL::Right(arpParent);
        }
        pSibling->SetBlack(arpParent->IsBlack());
        arpParent->SetBlack();
        if (DirRL::Right(pSibling)) {
            DirRL::Right(pSibling)->SetBlack();
        }
        BSTIntrusiveRBTree_Rotate_BSScaleformFileOpener_2(&arpTreeRoot, arpParent);
        bDone = true;
    }
    return bDone;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSScaleformFileOpener_2

// @f4 0x1421157f0
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSScaleformFileOpener {
// src: PC_PDB_2019 0x1421157f0

struct RBNode {
    uint8_t unk00[0x10];
    RBNode* left;
    RBNode* right;
    uint8_t unk20[8];
    union {
        uint64_t parentAndColor;
        uint8_t colorBit : 1;
    };

    inline RBNode* parent() const {
        return (RBNode*)(parentAndColor & ~1ULL);
    }
    inline void setParent(RBNode* p) {
        parentAndColor = (parentAndColor & 1ULL) | (uint64_t)p;
    }
    inline bool isBlack() const {
        return colorBit;
    }
    inline bool isRed() const {
        return ((~(uint8_t)parentAndColor) & 1) != 0;
    }
    inline void setBlack() {
        parentAndColor |= 1ULL;
    }
    inline void setRed() {
        parentAndColor &= ~1ULL;
    }
};

bool target(RBNode** root, RBNode** curPtr, RBNode** parentPtr, RBNode* gp) {
    RBNode* uncle = gp->right;
    if (uncle && uncle->isRed()) {
        (*parentPtr)->setBlack();
        uncle->setBlack();
        RBNode* ggp = gp->parent();
        *parentPtr = ggp;
        if (!ggp) {
            return true;
        }
        *curPtr = gp;
        gp->setRed();
        return (*parentPtr)->isBlack();
    }

    RBNode* p = *parentPtr;
    RBNode* r = p->right;
    if (*curPtr == r) {
        RBNode* rl = r->left;
        RBNode* pParent = p->parent();
        r->left = p;
        p->setParent(r);
        p->right = rl;
        if (rl) {
            rl->setParent(p);
        }
        if (!pParent) {
            *root = r;
        } else if (pParent->left == p) {
            pParent->left = r;
        } else {
            pParent->right = r;
        }
        r->setParent(pParent);
        RBNode* oldCur = *curPtr;
        RBNode* oldPar = *parentPtr;
        *parentPtr = oldCur;
        *curPtr = oldPar;
    }

    (*parentPtr)->setBlack();
    uint64_t rawGgp = gp->parentAndColor & ~1ULL;
    gp->parentAndColor = rawGgp;
    RBNode* gpLeft = gp->left;
    RBNode* gpLeftRight = gpLeft->right;
    gpLeft->right = gp;
    gp->setParent(gpLeft);
    RBNode* ggp = (RBNode*)(rawGgp & ~1ULL);
    gp->left = gpLeftRight;
    if (gpLeftRight) {
        gpLeftRight->setParent(gp);
    }
    if (!ggp) {
        *root = gpLeft;
    } else if (ggp->right == gp) {
        ggp->right = gpLeft;
    } else {
        ggp->left = gpLeft;
    }
    gpLeft->setParent(ggp);
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSScaleformFileOpener

// @f4 0x142115940
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSScaleformFileOpener_2 {
// src: PC_PDB_2019 0x142115940

struct RBNode {
    uint8_t unk00[0x10];
    RBNode* left;
    RBNode* right;
    uint8_t unk20[8];
    union {
        uint64_t parentAndColor;
        uint8_t colorBit : 1;
    };

    inline RBNode* parent() const {
        return (RBNode*)(parentAndColor & ~1ULL);
    }
    inline void setParent(RBNode* p) {
        parentAndColor = (parentAndColor & 1ULL) | (uint64_t)p;
    }
    inline bool isBlack() const {
        return colorBit;
    }
    inline bool isRed() const {
        return ((~(uint8_t)parentAndColor) & 1) != 0;
    }
    inline void setBlack() {
        parentAndColor |= 1ULL;
    }
    inline void setRed() {
        parentAndColor &= ~1ULL;
    }
};

bool target(RBNode** root, RBNode** curPtr, RBNode** parentPtr, RBNode* gp) {
    RBNode* uncle = gp->left;
    if (uncle && uncle->isRed()) {
        (*parentPtr)->setBlack();
        uncle->setBlack();
        RBNode* ggp = gp->parent();
        *parentPtr = ggp;
        if (!ggp) {
            return true;
        }
        *curPtr = gp;
        gp->setRed();
        return (*parentPtr)->isBlack();
    }

    RBNode* p = *parentPtr;
    RBNode* l = p->left;
    if (*curPtr == l) {
        RBNode* lr = l->right;
        RBNode* pParent = p->parent();
        l->right = p;
        p->setParent(l);
        p->left = lr;
        if (lr) {
            lr->setParent(p);
        }
        if (!pParent) {
            *root = l;
        } else if (pParent->right == p) {
            pParent->right = l;
        } else {
            pParent->left = l;
        }
        l->setParent(pParent);
        RBNode* oldCur = *curPtr;
        RBNode* oldPar = *parentPtr;
        *parentPtr = oldCur;
        *curPtr = oldPar;
    }

    (*parentPtr)->setBlack();
    uint64_t rawGgp = gp->parentAndColor & ~1ULL;
    gp->parentAndColor = rawGgp;
    RBNode* gpRight = gp->right;
    RBNode* gpRightLeft = gpRight->left;
    gpRight->left = gp;
    gp->setParent(gpRight);
    RBNode* ggp = (RBNode*)(rawGgp & ~1ULL);
    gp->right = gpRightLeft;
    if (gpRightLeft) {
        gpRightLeft->setParent(gp);
    }
    if (!ggp) {
        *root = gpRight;
    } else if (ggp->left == gp) {
        ggp->left = gpRight;
    } else {
        ggp->right = gpRight;
    }
    gpRight->setParent(ggp);
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSScaleformFileOpener_2

// @f4 0x142115a90
namespace ns_BSTIntrusiveRBTree_Rotate_BSScaleformFileOpener {
// src: PC_PDB_2019 0x142115a90
// Right rotation of a red-black tree about a_node: the parent pointer shares its word with the colour bit (bit 0).
struct TreeNode
{
	void* unk00;
	void* unk08;
	TreeNode* right;
	TreeNode* left;
	void* unk20;
	uintptr_t parentAndColor;

	TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~static_cast<uintptr_t>(1)); }
	void SetParent(TreeNode* a_parent)
	{
		parentAndColor &= 1;
		parentAndColor |= reinterpret_cast<uintptr_t>(a_parent);
	}
};

struct Tree
{
	TreeNode* root;

	void BSTIntrusiveRBTree_Rotate_BSScaleformFileOpener(TreeNode* a_node);
};

void Tree::BSTIntrusiveRBTree_Rotate_BSScaleformFileOpener(TreeNode* a_node)
{
	TreeNode* pivot = a_node->left;
	TreeNode* parent = a_node->GetParent();
	TreeNode* inner = pivot->right;
	pivot->right = a_node;
	a_node->SetParent(pivot);
	a_node->left = inner;
	if (inner)
		inner->SetParent(a_node);
	if (!parent)
		root = pivot;
	else if (parent->right == a_node)
		parent->right = pivot;
	else
		parent->left = pivot;
	pivot->SetParent(parent);
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_BSScaleformFileOpener

// @f4 0x142115b00
namespace ns_BSTIntrusiveRBTree_Rotate_BSScaleformFileOpener_2 {
struct StreamRequestNode
{
    int unk00;                    // 0x00
    int unk04;                    // 0x04
    int unk08;                    // 0x08
    int unk0c;                    // 0x0c
    StreamRequestNode* m_right;   // 0x10
    StreamRequestNode* m_left;    // 0x18
    int unk20;                    // 0x20
    int unk24;                    // 0x24
    StreamRequestNode* m_parent;  // 0x28
};

// src: PC_PDB_2019 0x142115b00 (BSTIntrusiveRBTree Rotate RightLeft)
void BSTIntrusiveRBTree_Rotate_BSScaleformFileOpener_2(StreamRequestNode** arpTreeRoot, StreamRequestNode* apNode)
{
    StreamRequestNode* pRight = apNode->m_right;
    StreamRequestNode* pParent = (StreamRequestNode*)((unsigned __int64)apNode->m_parent & ~(unsigned __int64)1);
    StreamRequestNode* pLeft = pRight->m_left;

    pRight->m_left = apNode;
    apNode->m_parent = (StreamRequestNode*)(((unsigned __int64)apNode->m_parent & 1) | (unsigned __int64)pRight);
    apNode->m_right = pLeft;

    if (pLeft)
    {
        pLeft->m_parent = (StreamRequestNode*)(((unsigned __int64)pLeft->m_parent & 1) | (unsigned __int64)apNode);
    }

    if (pParent == 0)
    {
        *arpTreeRoot = pRight;
    }
    else if (pParent->m_left == apNode)
    {
        pParent->m_left = pRight;
    }
    else
    {
        pParent->m_right = pRight;
    }

    pRight->m_parent = (StreamRequestNode*)(((unsigned __int64)pRight->m_parent & 1) | (unsigned __int64)pParent);
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_BSScaleformFileOpener_2

// @f4 0x142115ca0
namespace ns_BSTObjectArena_ctor_BSScaleformFileOpener {
extern void BSTObjectArenaScrapAllocBase_ctor(void);

int64_t BSTObjectArena_ctor_BSScaleformFileOpener(int64_t argument1)
{
  BSTObjectArenaScrapAllocBase_ctor();
  *(uint64_t *)(argument1 + 0x18) = 0;
  *(uint64_t *)(argument1 + 0x20) = 0;
  *(uint64_t *)(argument1 + 8) = 0;
  *(uint64_t **)(argument1 + 0x10) = (uint64_t *)(argument1 + 8);
  *(uint64_t *)(argument1 + 0x28) = 0;
  *(uint64_t *)(argument1 + 0x30) = 0;
  *(uint32_t *)(argument1 + 0x38) = 0;
  return argument1;
}
}   // namespace ns_BSTObjectArena_ctor_BSScaleformFileOpener

// @f4 0x142115d50
namespace ns_BSResource_Entry_ctor_BSScaleformFileOpener {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    void* m20; // +0x20
    int m28; // +0x28
};

void BSResource_EntryBase_ctor_BSResource_ID(void*);

void* BSResource_Entry_ctor_BSScaleformFileOpener(Object* apArg1)
{
    BSResource_EntryBase_ctor_BSResource_ID(apArg1);
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    return apArg1;
}
}   // namespace ns_BSResource_Entry_ctor_BSScaleformFileOpener

// @f4 0x142115db0
namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_ctor {
extern const void* const BSResource_EntryDB_ScaleformFile_DBTraits_vftable[];

struct FileEntryDB
{
    const void* const* vtable;
    uint8_t unk08[0xf8];
    uint64_t unk100;
    uint8_t unk108[0x8f8];
    uint64_t unkA00;
};

extern FileEntryDB* BSTSingletonSDMBase_pinstanceS_357;

void BSResource_IEntryDB_ctor(FileEntryDB* object);
void BSResource_EntryDBBase_ctor_BSScaleformFileOpener(void* object);

FileEntryDB* BSResource_EntryDB_ScaleformFile_DBTraits_ctor(FileEntryDB* object)
{
    BSResource_IEntryDB_ctor(object);
    BSResource_EntryDBBase_ctor_BSScaleformFileOpener(&object->unk100);
    uint64_t* tail = &object->unkA00;
    BSTSingletonSDMBase_pinstanceS_357 = tail ? (FileEntryDB*)((uint8_t*)tail - 0xa00) : 0;
    object->vtable = BSResource_EntryDB_ScaleformFile_DBTraits_vftable;
    return object;
}
}   // namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_ctor

// @f4 0x142115e20
namespace ns_BSResource_EntryDBBase_ctor_BSScaleformFileOpener {
class ScaleformFile {public:struct FileData;struct DBTraits {};};
template<class T> struct BSTAtomicValue {T Value; BSTAtomicValue(T value):Value(value) {} operator T()const{return Value;} };
struct BSNonReentrantSpinLock {unsigned int value;BSNonReentrantSpinLock():value(0){}};
namespace BSResource {
class Location;
struct EntryDBBaseUtil {Location* pRootLocation;unsigned int ResourcePriorityBase;bool bAllowDeadLoadSkipping;EntryDBBaseUtil():pRootLocation(0),ResourcePriorityBase(8),bAllowDeadLoadSkipping(false){}};
template<class T> class EntryDB;
template<class T,class DB> struct EntryDBTraits {struct CArgs;};
template<class T,class Args> class Entry;
template<class E,class DB> class RHandleType;
struct DAP {static void* Allocate(unsigned int);};
template<class T,class Args,class Alloc,unsigned int Count> struct EntryCacheTraits {typedef Entry<T,Args> EntryType;};
template<class Traits> class __declspec(align(128)) REntryCache {
public:
// bsresource/bsresourceentrycache.h:64 PC_PDB_2019 measured Ctrl type
 BSTAtomicValue<volatile unsigned int> Ctrl;typename Traits::EntryType** ppTable;unsigned int TableSize,TombstoneCount,Active,MaxActive,Misses;
 REntryCache():Ctrl(0) { ppTable=static_cast<typename Traits::EntryType**>(DAP::Allocate(64*sizeof(void*)));TableSize=64;TombstoneCount=0;Active=0;MaxActive=16;Misses=0;std::memset(ppTable,0,64*sizeof(void*));}
};
template<class Handle,unsigned int N> class __declspec(align(128)) Streamer {unsigned char storage[1920];public:Streamer();};
template<class E> struct EntryQueue {BSNonReentrantSpinLock Lock;E* pHead;E** ppTail;EntryQueue():pHead(0),ppTail(&pHead){}};
template<class E,unsigned int N> struct EntryBucketQueue {EntryQueue<E> Buckets[N];/* bsresource/bsresourceentryqueue.h:228 PC_PDB_2019 */ volatile unsigned int uiStep;EntryBucketQueue() {uiStep=0;} ~EntryBucketQueue();};
template<class Traits> struct EntryDBBase;
template<class T,class DB> struct __declspec(align(128)) EntryDBBase<EntryDBTraits<T,DB>>:EntryDBBaseUtil,T {
 typedef typename EntryDBTraits<T,DB>::CArgs Args;
 REntryCache<EntryCacheTraits<ScaleformFile::FileData*,Args,DAP,64>> ECache;
 Streamer<RHandleType<Entry<ScaleformFile::FileData*,Args>,DB>,2> EStreamer;
 EntryBucketQueue<Entry<ScaleformFile::FileData*,Args>,2> ReleaseQueue;
 EntryDBBase();
};
// src: PC_PDB_2019 0x142115e20
template<> EntryDBBase<EntryDBTraits<ScaleformFile::DBTraits,EntryDB<ScaleformFile::DBTraits>>>::EntryDBBase() {}
}

}   // namespace ns_BSResource_EntryDBBase_ctor_BSScaleformFileOpener

// @f4 0x142115f00
namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BSScaleformFileOpener {
void BSTLocklessQueue_ObjQueueBase_ctor_BSScaleformFileOpener(void*);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_BSScaleformFileOpener(void* apArg1)
{
    BSTLocklessQueue_ObjQueueBase_ctor_BSScaleformFileOpener(apArg1);
    return apArg1;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BSScaleformFileOpener

// @f4 0x142115f20
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSScaleformFileOpener {
namespace ScaleformFile {
struct FileData;
struct DBTraits;
}  // namespace ScaleformFile
namespace BSResource {
template <class Traits>
class EntryDB;
template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs;
};
template <class Data, class Args>
class Entry;
template <class E, class DB>
class RHandleType;
template <class Handle, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        StreamRequest() {
            KeyHigh = ~0ULL;
            KeyLow = ~0ULL;
            pLeft = 0;
            pRight = 0;
            ppRoot = 0;
            ParentAndBlack = 0;
            ppTableSlot = 0;
            pEntry = 0;
        }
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
}  // namespace BSResource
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

// src: PC_PDB_2019 0x142115f20
template <>
ObjQueueBase<
    PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData*, BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>, BSResource::EntryDB<ScaleformFile::DBTraits> >, 2>::StreamRequest, 4, 0>,
    BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData*, BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>, BSResource::EntryDB<ScaleformFile::DBTraits> >, 2>::StreamRequest,
    2,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 2; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSScaleformFileOpener

// @f4 0x142116170
namespace ns_BSResource_REntryCache_ctor_BSScaleformFileOpener {
namespace ScaleformFile
{
    struct FileData;
    struct DBTraits;
}

namespace BSResource
{
    struct DAP
    {
        static void* Allocate(unsigned int aSize);
    };

    template <class T>
    class EntryDB
    {
    };

    template <class T, class U>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class TData, class TArgs, class TAlloc, unsigned int N>
    struct EntryCacheTraits
    {
    };

    struct CacheLock
    {
        volatile uint32_t lockWord;
        uint32_t operator=(const CacheLock& other)
        {
            lockWord = other.lockWord;
            return lockWord;
        }
    };

    template <class TTraits>
    class REntryCache
    {
    public:
        CacheLock m_lock;
        uint32_t m_pad04;
        void* m_entries;
        uint32_t m_capacity;
        uint32_t m_used;
        uint32_t m_freeCount;
        uint32_t m_bucketCount;
        uint32_t m_bucketMask;

        REntryCache();
    };

    // src: PC_PDB_2019 0x142116170
    template <>
    REntryCache<EntryCacheTraits<ScaleformFile::FileData*, EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits> >::CArgs, DAP, 64> >::REntryCache()
    {
        CacheLock zero = { 0 };
        m_lock = zero;
        void* entries = DAP::Allocate(0x200);
        m_capacity = 0x40;
        m_used = 0;
        m_freeCount = 0;
        m_entries = entries;
        m_bucketCount = 0x10;
        m_bucketMask = 0;
        memset(entries, 0, 0x200);
    }
}
}   // namespace ns_BSResource_REntryCache_ctor_BSScaleformFileOpener

// @f4 0x142116320
namespace ns_ScaleformFile_DBTraits_ArgsType_ctor_char {
void BSFixedString_ctor_char(void*);

void* ScaleformFile_DBTraits_ArgsType_ctor_char(void* apArg1)
{
    BSFixedString_ctor_char(apArg1);
    return apArg1;
}
}   // namespace ns_ScaleformFile_DBTraits_ArgsType_ctor_char

// @f4 0x142116340
namespace ns_ScaleformFile_DBTraits_ArgsType_ctor_void {
void BSFixedString_ctor_void(void*);

void* ScaleformFile_DBTraits_ArgsType_ctor_void(void* apArg1)
{
    BSFixedString_ctor_void(apArg1);
    return apArg1;
}
}   // namespace ns_ScaleformFile_DBTraits_ArgsType_ctor_void

// @f4 0x142116360
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BSScaleformFileOpener {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSFixedString_ctor_void(void*);

void* BSResource_EntryDBTraits_CArgs_ctor_BSScaleformFileOpener(Object* apArg1)
{
    BSFixedString_ctor_void(apArg1);
    BSFixedString_ctor_void(&apArg1->m8);
    return apArg1;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BSScaleformFileOpener

// @f4 0x1421163a0
namespace ns_ScaleformFile_FileData_ctor {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

void BSFixedString_ctor_BSFixedString(void*, void*, void*);

Object* ScaleformFile_FileData_ctor(Object* apArg1, int apArg2, void* apArg3)
{
    apArg1->m0 = apArg2;
    BSFixedString_ctor_BSFixedString(&apArg1->m8, apArg3, apArg3);
    return apArg1;
}
}   // namespace ns_ScaleformFile_FileData_ctor

// @f4 0x1421164e0
namespace ns_ScaleformFile_MemoryFile_ctor {
extern "C" {
char* BSFixedString_QString(void* str);
void Scaleform_MemoryFile_ctor_char_u_char_int(void* self, const char* name, const unsigned char* data, int size);
extern char ScaleformFile_MemoryFile_vftable;
}

struct EntryInfo
{
    int count;
    int reserved;
    char name[8];
    unsigned char data[1];
};

struct HandleNode
{
    char pad[0x20];
    EntryInfo* info;
};

struct Handle
{
    HandleNode* node;
};

struct MemoryFile
{
    void* vptr;
    char base[0x28];
    HandleNode* handle;
};

MemoryFile* ScaleformFile_MemoryFile_ctor(MemoryFile* self, Handle* arHandle)
{
    HandleNode* node = arHandle->node;
    EntryInfo* info = node->info;
    const unsigned char* data;
    if (info->count != 0)
        data = (const unsigned char*)info + 0x10;
    else
        data = 0;
    char* name = BSFixedString_QString(info->name);
    Scaleform_MemoryFile_ctor_char_u_char_int(self, name, data, node->info->count);
    self->vptr = &ScaleformFile_MemoryFile_vftable;
    HandleNode* moved = arHandle->node;
    arHandle->node = 0;
    self->handle = moved;
    return self;
}
}   // namespace ns_ScaleformFile_MemoryFile_ctor

// @f4 0x1421165d0
namespace ns_BSTObjectArena_dtor_BSScaleformFileOpener {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* alloc, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Page {
    uint64_t items[128];
    Page* next;
};

struct Arena {
    void* alloc;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~Arena();
};

// Drains remaining uint64 items and releases active and free-list pages.
// src: PC_PDB_2019 0x1421165d0
Arena::~Arena() {
    while (count != 0) {
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[128]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BSScaleformFileOpener

// @f4 0x142116740
namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0xf8];
    unsigned char m100;
};

struct Object2
{
    uint8_t pad0[0x880];
    unsigned char m880;
};

struct Object3
{
    uint8_t pad0[0x80];
    unsigned char m80;
    uint8_t pad81[0x7];
    void* m88;
    uint8_t pad90[0x690];
    unsigned char m720;
};

struct Object4
{
    void* m0;
    void* m8;
};

extern __int64 BSTSingletonSDMBase_pinstanceS_357;
extern unsigned char BSResource_EntryDB_ScaleformFile_DBTraits_vftable[];
void BSFixedString_dtor(void*);
void BSResource_IEntryDB_dtor(Object*);
void BSResource_DAP_Deallocate(void*);
void BSResource_EntryBucketQueue_Process_lambda_01da9c02(void*, void*);
void BSResource_REntryCache_Clear_BSScaleformFileOpener(void*);
void BSResource_EntryDBBase_EmptyLoadQueue_BSScaleformFileOpener(void*);

void BSResource_EntryDB_ScaleformFile_DBTraits_dtor(Object* apArg1)
{
    apArg1->m0 = BSResource_EntryDB_ScaleformFile_DBTraits_vftable;
    BSResource_EntryDBBase_EmptyLoadQueue_BSScaleformFileOpener(&apArg1->m100);
    Object3* sub2 = (Object3*)&apArg1->m100;
    __int64 cur;
    {
        void* tmp;
        tmp = sub2;
        cur = 2;
        do
        {
            Object2* sub = (Object2*)sub2;
            BSResource_EntryBucketQueue_Process_lambda_01da9c02(&sub->m880, &tmp);
            cur = cur - 1;
        } while ((cur) != 0);
    }
    BSTSingletonSDMBase_pinstanceS_357 = cur;
    Object4* cur2 = (Object4*)&sub2->m720;
    int cur3 = 1;
    do
    {
        --cur2;
        BSFixedString_dtor(&cur2->m8);
        BSFixedString_dtor(cur2);
        cur3 = cur3 - 1;
    } while ((cur3) >= 0);
    BSResource_REntryCache_Clear_BSScaleformFileOpener(&sub2->m80);
    BSResource_DAP_Deallocate(sub2->m88);
    BSResource_IEntryDB_dtor(apArg1);
}
}   // namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_dtor

// @f4 0x142116800
namespace ns_BSResource_EntryDBBase_dtor_BSScaleformFileOpener {
struct StringPair;

struct FixedStringHandle;
void BSFixedString_dtor(StringPair*);
void BSResource_REntryCache_Clear_BSScaleformFileOpener(void* obj);
void BSResource_DAP_Deallocate(void* ptr);

struct Object {
    uint8_t unk000[0x80];
    uint8_t unk080[0x08];
    void* unk088;
    uint8_t unk090[0x690];
    uint8_t unk720[0x10];
};

void BSResource_EntryDBBase_dtor_BSScaleformFileOpener(Object* self)
{
    char* cursor = (char*)self + 0x720;
    int i = 1;
    do {
        cursor -= 0x10;
        BSFixedString_dtor((StringPair*)((FixedStringHandle*)(cursor + 8)));
        BSFixedString_dtor((StringPair*)((FixedStringHandle*)cursor));
        --i;
    } while (i >= 0);
    BSResource_REntryCache_Clear_BSScaleformFileOpener((char*)self + 0x80);
    BSResource_DAP_Deallocate(self->unk088);
}
}   // namespace ns_BSResource_EntryDBBase_dtor_BSScaleformFileOpener

// @f4 0x142116890
namespace ns_BSResource_REntryCache_dtor_BSScaleformFileOpener {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void BSResource_DAP_Deallocate(void*);
void BSResource_REntryCache_Clear_BSScaleformFileOpener(void*);

void BSResource_REntryCache_dtor_BSScaleformFileOpener(Object* apArg1)
{
    BSResource_REntryCache_Clear_BSScaleformFileOpener(apArg1);
    BSResource_DAP_Deallocate(apArg1->m8);
}
}   // namespace ns_BSResource_REntryCache_dtor_BSScaleformFileOpener

// @f4 0x1421168b0
namespace ns_BSResource_RHandleType_dtor_BSScaleformFileOpener {
struct EntryNode {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_BSScaleformFileOpener(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_BSScaleformFileOpener(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[2];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (2U - 1U);
        Buckets[s & (2U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr {
    uint64_t aHeader[304];
    BucketQueue ReleaseQueue;
};

extern "C" EntryDBMgr* BSTSingletonSDMBase_pinstanceS_357;

struct RHandle {
    EntryNode* pEntry;
    ~RHandle();
};

// src: PC_PDB_2019 0x1421168b0
RHandle::~RHandle() {
    EntryNode* entry = pEntry;
    if (entry) {
        EntryDBMgr* db = BSTSingletonSDMBase_pinstanceS_357;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
            db->ReleaseQueue.Push(entry);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_dtor_BSScaleformFileOpener

// @f4 0x142116920
namespace ns_BSResource_Streamer_dtor_BSScaleformFileOpener {
struct StringPair;
void BSFixedString_dtor(StringPair* str);

struct LargeObject {
    uint64_t unk000[196];
};

void BSResource_Streamer_dtor_BSScaleformFileOpener(LargeObject* self)
{
    char* cursor = (char*)self + 0x620;
    int i = 1;
    do {
        cursor -= 0x10;
        BSFixedString_dtor((StringPair*)(cursor + 8));
        BSFixedString_dtor((StringPair*)cursor);
        --i;
    } while (i >= 0);
}
}   // namespace ns_BSResource_Streamer_dtor_BSScaleformFileOpener

// @f4 0x142116980
namespace ns_BSResource_EntryDBTraits_CArgs_dtor_BSScaleformFileOpener {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSFixedString_dtor(void*);

void BSResource_EntryDBTraits_CArgs_dtor_BSScaleformFileOpener(Object* apArg1)
{
    BSFixedString_dtor(&apArg1->m8);
    BSFixedString_dtor(apArg1);
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_dtor_BSScaleformFileOpener

// @f4 0x1421169e0
namespace ns_Scaleform_MemoryFile_dtor {
struct RefCountedBlock
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Owner
{
    uint8_t unk00[0x10];
    uint64_t block;
};

struct Object
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern Object* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountImplCore_dtor(Owner* owner);

void Scaleform_MemoryFile_dtor(Owner* owner)
{
    RefCountedBlock* block = (RefCountedBlock*)(owner->block & 0xfffffffffffffffcu);
    if (_InterlockedDecrement((long*)&block->unk08) == 0)
        Scaleform_Memory_pGlobalHeap->unk60(block);
    Scaleform_RefCountImplCore_dtor(owner);
}
}   // namespace ns_Scaleform_MemoryFile_dtor

// @f4 0x142116a20
namespace ns_ScaleformFile_MemoryFile_dtor {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12(__int64);
};

extern unsigned char ScaleformFile_MemoryFile_vftable[];
extern unsigned char Scaleform_Memory_pGlobalHeap[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_357[];
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(__int64);
void Scaleform_RefCountImplCore_dtor(__int64);
void BSResource_EntryQueue_Push_BSScaleformFileOpener(__int64, __int64);

void ScaleformFile_MemoryFile_dtor(__int64 a0)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    unsigned char v1013;
    unsigned int v1022;
    __int64 v1023;
    unsigned int v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1043;
    __int64 v1045;
    __int64 v1046;

    __int64 v1061;
    __int64 t4;
    __int64 t5;
    __int64 t8;
    __int64 t10;
    v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 48));
    v1005 = (__int64)((__int64)ScaleformFile_MemoryFile_vftable);
    v1006 = (__int64)((__int64)(a0));
    *(__int64*)((char*)((__int64)(a0))) = (__int64)(v1005);
    if (v1004 != (__int64)0) {
        v1007 = (__int64)(v1004);
        v1008 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_357));
        v1013 = (unsigned char)BSResource_EntryDBBaseUtil_ReleaseEntryAction((__int64)(v1007));
        if (v1013 != (unsigned char)0) {
            v1022 = (unsigned int)(*(int*)((char*)(v1008) + 2480));
            v1023 = (__int64)(v1004);
            v1024 = (unsigned int)(v1022 + (unsigned int)1);
            v1025 = (unsigned int)(v1024 & (unsigned int)1);
            t4 = (__int64)(v1025 << (int)1);
            v1026 = (__int64)(v1025 + t4);
            v1027 = (__int64)(v1026 + (__int64)304);
            t5 = (__int64)(v1027 << (int)3);
            v1028 = (__int64)(v1008 + t5);
            BSResource_EntryQueue_Push_BSScaleformFileOpener((__int64)(v1028), (__int64)(v1023));
        }
    }
    v1043 = (__int64)(*(__int64*)((char*)(v1006) + 16));
    v1045 = (__int64)(v1043 & (__int64)(-4));
    t8 = (__int64)((__int64)&*(int*)((char*)(v1045) + 8));
    t10 = (int)_InterlockedDecrement((long*)(t8));
    if (t10 == (int)0) {
        v1046 = (__int64)((__int64)(*(__int64*)Scaleform_Memory_pGlobalHeap));
        __assume(v1046 != 0);
        ((vc0*)(v1046))->s12((__int64)(v1045));
    }
    v1061 = (__int64)(v1006);
    Scaleform_RefCountImplCore_dtor((__int64)(v1061));
    return;
}
}   // namespace ns_ScaleformFile_MemoryFile_dtor

// @f4 0x142116ac0
namespace ns_ScaleformFile_FileData_operator_new {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);

void ScaleformFile_FileData_operator_new(int64_t argument1,uint32_t argument2)
{
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
  }
  MemoryManager_Allocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(argument1 + (uint64_t)argument2), (uint64_t)(0), (uint64_t)(0));
  return;
}
}   // namespace ns_ScaleformFile_FileData_operator_new

// @f4 0x142116b10
namespace ns_BSResource_RHandleType_operator_assign_BSScaleformFileOpener {
// src: PC_PDB_2019 0x142116b10

namespace ScaleformFile { struct FileData; struct DBTraits {}; }

namespace BSResource {

struct EntryBase {
    uint32_t uiNameFile;
    uint32_t uiNameExt;
    uint32_t uiNameDir;
    uint32_t uiCtrl;
    void* pStream;
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template <class T, class CArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    T Data;
    uint32_t UserFlags;
};

template <class EntryT>
class EntryQueue {
public:
    void Push(EntryT* apEntry);
    EntryT* pHead;
    EntryT** ppTail;
    uint64_t uiLock;
};

template <class EntryT, uint32_t N>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[N];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (N - 1U);
        Buckets[s & (N - 1U)].Push(apEntry);
    }
};

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

struct StreamerSlot16 {
    uint64_t aWords[2];
};

class IEntryDB {
public:
    virtual ~IEntryDB();
    StreamerSlot16 aNotifyState[15];
    uint64_t uiNotifyTail;
};

template <class Traits>
class EntryDB : public IEntryDB {
public:
    typedef Entry<ScaleformFile::FileData*, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[136];
    EntryBucketQueue<EntryType, 2> ReleaseQueue;
};

template <class EntryT, class DB>
class RHandleType {
public:
    mutable EntryT* pEntry;
    RHandleType& operator=(EntryT* apRhs);
    RHandleType& operator=(const RHandleType& arRhs);
};

} // namespace BSResource

extern "C" BSResource::EntryDB<ScaleformFile::DBTraits>* BSTSingletonSDMBase_pinstanceS_357;

namespace BSResource {

template <>
RHandleType<
    Entry<ScaleformFile::FileData*, EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits> >::CArgs>,
    EntryDB<ScaleformFile::DBTraits>
>& RHandleType<
    Entry<ScaleformFile::FileData*, EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits> >::CArgs>,
    EntryDB<ScaleformFile::DBTraits>
>::operator=(Entry<ScaleformFile::FileData*, EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits> >::CArgs>* apRhs) {
    typedef Entry<ScaleformFile::FileData*, EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits> >::CArgs> EntryT;
    EntryT* old = pEntry;
    if (apRhs != old) {
        pEntry = apRhs;
        if (old) {
            EntryDB<ScaleformFile::DBTraits>* db = BSTSingletonSDMBase_pinstanceS_357;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace ns_BSResource_RHandleType_operator_assign_BSScaleformFileOpener

// @f4 0x142116b90
namespace ns_ScaleformFile_DBTraits_ArgsType_operator_assign {
void BSFixedString_operator_assign_BSFixedString(void*);

void* ScaleformFile_DBTraits_ArgsType_operator_assign(void* apArg1)
{
    BSFixedString_operator_assign_BSFixedString(apArg1);
    return apArg1;
}
}   // namespace ns_ScaleformFile_DBTraits_ArgsType_operator_assign

// @f4 0x142116bb0
namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_BSScaleformFileOpener {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSFixedString_operator_assign_BSFixedString(void*, void*);

void* BSResource_EntryDBTraits_CArgs_operator_assign_BSScaleformFileOpener(Object2* apArg1, Object* apArg2)
{
    BSFixedString_operator_assign_BSFixedString(apArg1, apArg2);
    BSFixedString_operator_assign_BSFixedString(&apArg1->m8, &apArg2->m8);
    return apArg1;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_BSScaleformFileOpener

// @f4 0x142116d50
namespace ns_BSResource_Entry_scalar_deleting_dtor_BSScaleformFileOpener {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSResource_EntryBase_dtor(void*, int);

void* BSResource_Entry_scalar_deleting_dtor_BSScaleformFileOpener(void* apArg1, int apArg2)
{
    BSResource_EntryBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSResource_Entry_scalar_deleting_dtor_BSScaleformFileOpener

// @f4 0x142116db0
namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSResource_EntryDB_ScaleformFile_DBTraits_dtor(void*, int);

void* BSResource_EntryDB_ScaleformFile_DBTraits_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSResource_EntryDB_ScaleformFile_DBTraits_dtor(apArg1, apArg2);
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
}   // namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_scalar_deleting_dtor

// @f4 0x142116e10
namespace ns_Scaleform_RefCountBase_Scaleform_File_2_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_Scaleform_File_2_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_Scaleform_File_2_scalar_deleting_dtor

// @f4 0x142116e50
namespace ns_BSScaleformFileOpener_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_State_vftable[];
void Scaleform_RefCountImplCore_dtor(Object*, int);

void* BSScaleformFileOpener_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_BSScaleformFileOpener_scalar_deleting_dtor

// @f4 0x142116ea0
namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BSScaleformFileOpener {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// src: symbol map (??1BSFixedString@@QEAA@XZ)
class BSFixedString
{
public:
    ~BSFixedString() throw();
    const char* data;
};

class CArgs
{
public:
    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    void* BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BSScaleformFileOpener(uint32_t flags);

    BSFixedString UserArgs;   // 0x00
    BSFixedString NameText;   // 0x08
};

void* CArgs::BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BSScaleformFileOpener(uint32_t flags)
{
    this->CArgs::~CArgs();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BSScaleformFileOpener

// @f4 0x142116f10
namespace ns_Scaleform_File_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_File_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_File_scalar_deleting_dtor

// @f4 0x142116f50
namespace ns_ScaleformFile_FileData_scalar_deleting_dtor {
// The owner whose second word is initialized by the reset call.
struct OwnerBlock
{
    uint64_t tag;    // 0x00
    uint64_t body;   // 0x08
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSFixedString_dtor(void*);
void MemoryManager_UpdateInitState(void*, int*);
void MemoryManager_Deallocate(void*, void*, bool);

// Resets the block and, when asked to, runs the release pass.
void* ScaleformFile_FileData_scalar_deleting_dtor(OwnerBlock* owner, int flags)
{
    BSFixedString_dtor(&owner->body);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, owner, 0);
    }
    return owner;
}
}   // namespace ns_ScaleformFile_FileData_scalar_deleting_dtor

// @f4 0x142116fb0
namespace ns_Scaleform_GFx_FileOpener_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_State_vftable[];
void Scaleform_RefCountImplCore_dtor(Object*, int);

void* Scaleform_GFx_FileOpener_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_FileOpener_scalar_deleting_dtor

// @f4 0x1421180c0
namespace ns_Scaleform_MemoryFile_Flush {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_MemoryFile_Flush()
{
    return true;
}
}   // namespace ns_Scaleform_MemoryFile_Flush

// @f4 0x1421180d0
namespace ns_BSResource_EntryDBBase_FlushReleaseQueue_BSScaleformFileOpener {
struct Object;

struct Object
{
    uint8_t pad0[0x880];
    unsigned char m880; // +0x880
};

void BSResource_EntryBucketQueue_Process_lambda_01da9c02(void*, void*);

void BSResource_EntryDBBase_FlushReleaseQueue_BSScaleformFileOpener(Object* apArg1)
{
    void* tmp;
    tmp = apArg1;
    BSResource_EntryBucketQueue_Process_lambda_01da9c02(&apArg1->m880, &tmp);
}
}   // namespace ns_BSResource_EntryDBBase_FlushReleaseQueue_BSScaleformFileOpener

// @f4 0x1421180f0
namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_FlushReleases_bool {
void BSResource_EntryBucketQueue_Process_lambda_01da9c02(void* target, void** source);

void BSResource_EntryDB_ScaleformFile_DBTraits_FlushReleases(char* base, bool twice)
{
    if (twice)
    {
        char* target = base + 0x100;
        void* source = target;
        for (int i = 0; i < 2; ++i)
            BSResource_EntryBucketQueue_Process_lambda_01da9c02(target + 0x880, &source);
    }
    else
    {
        base += 0x100;
        void* source = base;
        BSResource_EntryBucketQueue_Process_lambda_01da9c02(base + 0x880, &source);
    }
}
}   // namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_FlushReleases_bool

// @f4 0x142118170
namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_FlushReleases_void {
namespace BSResource
{
namespace ScaleformFile
{
struct DBTraits;
}

struct ReleaseRef
{
    void* pObject;                          // +0x00
};

void BSResource_EntryBucketQueue_Process_lambda_01da9c02(void* pObject, ReleaseRef* pRef);

template <class Traits>
class EntryDB
{
public:
    virtual void FlushReleases();

    unsigned char m_pad_0008[0xf8];         // +0x000
    void* m_releaseList;                    // +0x100
    unsigned char m_pad_0108[0x878];        // +0x108
    void* m_db;                             // +0x980
};

// src: PC_PDB_2019 0x142118170
template <class Traits>
void EntryDB<Traits>::FlushReleases()
{
    ReleaseRef ref;
    ref.pObject = &m_releaseList;
    BSResource_EntryBucketQueue_Process_lambda_01da9c02(static_cast<char*>(ref.pObject) + 0x880, &ref);
}

template class EntryDB<ScaleformFile::DBTraits>;
}
}   // namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_FlushReleases_void

// @f4 0x1421181b0
namespace ns_BSResource_EntryDBBase_GetEntry_BSScaleformFileOpener {
typedef uint64_t vfunc_t(...);

void BSResource_SDirectory2_HandlePolicy_ReleaseReader(uint8_t *);
uint8_t * BSResource_SDirectory2_GetReader(uint8_t *);
bool BSResource_SDirectory2_Exists(uint8_t *, uint8_t *);
uint8_t * BSResource_REntryCache_Acquire_BSScaleformFileOpener(uint8_t *, uint8_t *, vfunc_t *);
uint64_t BSResource_REntryCache_Acquire_BSResource_ID_lambda_7706abfa(uint8_t *, uint8_t *, uint8_t * * *);
uint8_t * BSResource_REntryCache_AcquireIfExist_BSScaleformFileOpener(uint8_t *, uint8_t *);
void BSResource_REntryCache_NoOpFunctor_BSScaleformFileOpener(uint8_t *);

bool BSResource_EntryDBBase_GetEntry_BSScaleformFileOpener(uint8_t *self,uint8_t *a1, uint8_t **a2,bool a3)
{
    bool v1;
    uint8_t *v2;
    uint8_t *home_18;
    uint8_t **s18 [2];

    if (a3) {
        v2 = BSResource_REntryCache_Acquire_BSScaleformFileOpener ((uint8_t *)(self + 0x80),a1,(vfunc_t (__cdecl *))(BSResource_REntryCache_NoOpFunctor_BSScaleformFileOpener));
    }
    else {
        v2 = BSResource_REntryCache_AcquireIfExist_BSScaleformFileOpener((uint8_t *)(self + 0x80),a1);
        if (v2 == (uint8_t *)0x0) {
            BSResource_SDirectory2_GetReader((uint8_t *)&home_18);
            v1 = BSResource_SDirectory2_Exists(home_18,a1);
            if (v1) {
                s18[0] = &home_18;
                v2 = (uint8_t *)BSResource_REntryCache_Acquire_BSResource_ID_lambda_7706abfa((uint8_t *)(self + 0x80),a1,s18);
            }
            BSResource_SDirectory2_HandlePolicy_ReleaseReader((uint8_t *)home_18);
        }
    }
    *a2 = v2;
    return v2 != (uint8_t *)0x0;
}
}   // namespace ns_BSResource_EntryDBBase_GetEntry_BSScaleformFileOpener

// @f4 0x142118260
namespace ns_Scaleform_MemoryFile_GetErrorCode {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_MemoryFile_GetErrorCode();
};

int BGSActionData::Scaleform_MemoryFile_GetErrorCode() {
    return 0;
}
}   // namespace ns_Scaleform_MemoryFile_GetErrorCode

// @f4 0x142118270
namespace ns_Scaleform_MemoryFile_GetFilePath {
namespace Scaleform
{
class MemoryHeap;

// Header of the character data a string points at.
struct StringData
{
    int RefCount;   // 0x00
    int Size;       // 0x04
    int Length;     // 0x08
    char Data[1];   // 0x0c
};

// Reference-counted string: the two low bits of the pointer carry its flags.
class String
{
public:
    const char* ToCStr() const
    {
        return &((StringData*)(m_ptr & ~(size_t)3))->Data[0];
    }

    size_t m_ptr;   // 0x00
};

// Base of every file object.
class File
{
public:
    virtual ~File();

    MemoryHeap* pHeap;   // 0x08
};

// File held entirely in memory.
class MemoryFile : public File
{
public:
    virtual const char* GetFilePath();

    String FilePath;                // 0x10
    const unsigned char* FileData;  // 0x18
    int FileSize;                   // 0x20
    int FileIndex;                  // 0x24
    bool Valid;                     // 0x28
};
}

// src: PC_PDB_2019 0x142118270
const char* Scaleform::MemoryFile::GetFilePath()
{
    return FilePath.ToCStr();
}
}   // namespace ns_Scaleform_MemoryFile_GetFilePath

// @f4 0x142118280
namespace ns_Scaleform_MemoryFile_GetLength {
// src: PC_PDB_2019 0x142118280
namespace Scaleform {
class MemoryFile {
public:
    virtual int GetLength();
};
}

int Scaleform::MemoryFile::GetLength()
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x20);
}
}   // namespace ns_Scaleform_MemoryFile_GetLength

// @f4 0x142118290
namespace ns_BSTIntrusiveRBTree_GetSuccessor_BSScaleformFileOpener {
void BSTIntrusiveRBTree_Iterate_BSScaleformFileOpener();

void BSTIntrusiveRBTree_GetSuccessor_BSScaleformFileOpener(void)
{
    BSTIntrusiveRBTree_Iterate_BSScaleformFileOpener();
    return;
}
}   // namespace ns_BSTIntrusiveRBTree_GetSuccessor_BSScaleformFileOpener

// @f4 0x1421182a0
namespace ns_BSTSingletonSDM_InitSDM_BSScaleformFileOpener {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_223[];
extern void* BSTSingletonSDMBase_pinstanceS_357;
void* BSResource_EntryDB_ScaleformFile_DBTraits_ctor(void*);

void BSTSingletonSDM_InitSDM_BSScaleformFileOpener()
{
    if (BSTSingletonSDMBase_pinstanceS_357 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_357 = BSResource_EntryDB_ScaleformFile_DBTraits_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_223);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSScaleformFileOpener

// @f4 0x1421182d0
namespace ns_BSTSingletonSDMBase_InitSDM_BSScaleformFileOpener {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_223[];
extern void* BSTSingletonSDMBase_pinstanceS_357;
void* BSResource_EntryDB_ScaleformFile_DBTraits_ctor(void*);

void BSTSingletonSDMBase_InitSDM_BSScaleformFileOpener()
{
    if (BSTSingletonSDMBase_pinstanceS_357 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_357 = BSResource_EntryDB_ScaleformFile_DBTraits_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_223);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSScaleformFileOpener

// @f4 0x142118300
namespace ns_BSTIntrusiveRBTree_Insert_BSScaleformFileOpener {
namespace ScaleformFile { struct FileData; struct DBTraits {}; }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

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

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            ScaleformFile::FileData*,
            BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>,
        BSResource::EntryDB<ScaleformFile::DBTraits> >,
    2> Traits;

extern "C" const Traits::StreamRequest BSResource_StreamerTraits_MaxKeyValue_16;

template <>
inline Traits::StreamRequestKey Traits::RBTNodeAccess::GetKey(const Traits::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_16);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x142118300
template <>
void BSTIntrusiveRBTree<
    Traits::StreamRequest,
    Traits::StreamRequestKey,
    Traits::RBTNodeAccess>::Insert(
    Traits::StreamRequest*& arpTreeRoot,
    Traits::StreamRequest* apInsertNode,
    Traits::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits::StreamRequest* pparent;
    Traits::StreamRequest* pcurrent = arpTreeRoot;
    const Traits::StreamRequestKey& insertKey = Traits::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits::StreamRequestKey& curKey = Traits::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Traits::StreamRequest* cur = apInsertNode;
        Traits::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits::StreamRequest* grandParent = Traits::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Insert_BSScaleformFileOpener

// @f4 0x142118510
namespace ns_ScaleformFile_DBTraits_IsReleasable {
// Constant affirmative answer for the interior-cell world location query.
bool ScaleformFile_DBTraits_IsReleasable()
{
    return true;
}
}   // namespace ns_ScaleformFile_DBTraits_IsReleasable

// @f4 0x142118520
namespace ns_Scaleform_MemoryFile_IsValid {
struct Obj
{
    char pad[40];
    unsigned char f;
    unsigned char Scaleform_MemoryFile_IsValid();
};

unsigned char Obj::Scaleform_MemoryFile_IsValid()
{
    return f;
}
}   // namespace ns_Scaleform_MemoryFile_IsValid

// @f4 0x142118530
namespace ns_Scaleform_MemoryFile_IsWritable {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_MemoryFile_IsWritable()
{
    return false;
}
}   // namespace ns_Scaleform_MemoryFile_IsWritable

// @f4 0x142118540
namespace ns_Scaleform_MemoryFile_LGetLength {
struct Obj
{
    char pad[32];
    int f;
};

__int64 Scaleform_MemoryFile_LGetLength(Obj* p)
{
    return p->f;
}
}   // namespace ns_Scaleform_MemoryFile_LGetLength

// @f4 0x142118550
namespace ns_Scaleform_MemoryFile_LSeek {
typedef uint64_t (*Callback0R)(void);

int64_t Scaleform_MemoryFile_LSeek(int64_t *argument1)
{
  int value1;

  value1 = (int32_t)(((Callback0R)(*(uint64_t *)(*argument1 + 0x70)))());
  return (int64_t)value1;
}
}   // namespace ns_Scaleform_MemoryFile_LSeek

// @f4 0x142118570
namespace ns_Scaleform_MemoryFile_LTell {
struct Obj
{
    char pad[36];
    int f;
    __int64 Scaleform_MemoryFile_LTell();
};

__int64 Obj::Scaleform_MemoryFile_LTell()
{
    return f;
}
}   // namespace ns_Scaleform_MemoryFile_LTell

// @f4 0x142118720
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BSScaleformFileOpener {
// src: PC_PDB_2019 0x142118720 (BSTLocklessQueue::PtrMultiProdCons<StreamRequest,4,0>::Next, BSMenu/BSScaleformFileOpener.cpp):
// takes the next pointer off a fixed ring shared by several producers and consumers, then moves the release index past
// every slot consumers have already emptied.

namespace ScaleformFile
{
	struct FileData;
	struct DBTraits;
}

namespace BSResource
{
	template <class Traits>
	class EntryDB;

	template <class Traits, class DB>
	struct EntryDBTraits
	{
		struct CArgs;
	};

	template <class T, class Args>
	class Entry;

	template <class E, class DB>
	class RHandleType;

	template <class Handle, int N>
	class StreamerTraits
	{
	public:
		struct StreamRequest;
	};
}

namespace BSTLocklessQueue
{
	// src: PC_PDB_2019 (BSTLocklessQueue::PtrMultiProdCons<T, SIZE, ...>): ring of SIZE pointers; each index has its own
	// cache line
	template <class T, int SIZE, int FLAGS>
	class PtrMultiProdCons
	{
	public:
		T* Next();

		T* Buffer[SIZE];                                       // 00
		__declspec(align(128)) volatile long iConsumeIndex;    // 80
		__declspec(align(128)) volatile long iReleaseIndex;    // 100
		__declspec(align(128)) volatile long iProduceIndex;    // 180
	};

	template <class T, int SIZE, int FLAGS>
	T* PtrMultiProdCons<T, SIZE, FLAGS>::Next()
	{
		long index = iConsumeIndex;
		while (index != iProduceIndex)
		{
			if (_InterlockedCompareExchange(&iConsumeIndex, index + 1, index) == index)
			{
				T* pItem = Buffer[index & (SIZE - 1)];
				Buffer[index & (SIZE - 1)] = 0;

				for (long release = iReleaseIndex; Buffer[iReleaseIndex & (SIZE - 1)] == 0; release = iReleaseIndex)
				{
					if (iReleaseIndex == iConsumeIndex)
						break;
					if (_InterlockedCompareExchange(&iReleaseIndex, release + 1, release) != release)
						break;
				}
				return pItem;
			}
			index = iConsumeIndex;
		}
		return 0;
	}
}

typedef BSResource::EntryDB<ScaleformFile::DBTraits> ScaleformFileDB;
typedef BSResource::Entry<ScaleformFile::FileData*, BSResource::EntryDBTraits<ScaleformFile::DBTraits, ScaleformFileDB>::CArgs> ScaleformFileEntry;
typedef BSResource::StreamerTraits<BSResource::RHandleType<ScaleformFileEntry, ScaleformFileDB>, 2>::StreamRequest ScaleformFileStreamRequest;

template ScaleformFileStreamRequest* BSTLocklessQueue::PtrMultiProdCons<ScaleformFileStreamRequest, 4, 0>::Next();
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BSScaleformFileOpener

// @f4 0x1421187d0
namespace ns_BSResource_REntryCache_NoOpFunctor_BSScaleformFileOpener {
// Empty stub: returns immediately without touching any state.
void BSResource_REntryCache_NoOpFunctor_BSScaleformFileOpener() {
}
}   // namespace ns_BSResource_REntryCache_NoOpFunctor_BSScaleformFileOpener

// @f4 0x1421187e0
namespace ns_BSTObjectArena_PageEnd_BSScaleformFileOpener {
struct Object;

struct Object
{
    uint8_t pad0[0x400];
    unsigned char m400; // +0x400
};


void* BSTObjectArena_PageEnd_BSScaleformFileOpener(Object* apArg1)
{
    return &apArg1->m400;
}
}   // namespace ns_BSTObjectArena_PageEnd_BSScaleformFileOpener

// @f4 0x1421187f0
namespace ns_BSTObjectArena_PageEndT_BSScaleformFileOpener {
struct Object;

struct Object
{
    uint8_t pad0[0x400];
    unsigned char m400; // +0x400
};


void* BSTObjectArena_PageEndT_BSScaleformFileOpener(Object* apArg1)
{
    return &apArg1->m400;
}
}   // namespace ns_BSTObjectArena_PageEndT_BSScaleformFileOpener

// @f4 0x142118800
namespace ns_BSResource_EntryQueue_Pop_BSScaleformFileOpener {
// BSResource::EntryQueue<BSResource::Entry<ScaleformFile::FileData*, ...::CArgs> >::Pop
// src: PC_PDB_2019 0x142118800
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

namespace BSResource {

struct Entry_142118800
{
    char pad[0x18];
    Entry_142118800* pNext;
};

struct EntryQueue_142118800
{
    volatile long lLock;
    int pad04;
    Entry_142118800* pHead;
    Entry_142118800** ppTail;

    bool BSResource_EntryQueue_Pop_BSScaleformFileOpener(Entry_142118800*& apEntry);
};

bool EntryQueue_142118800::BSResource_EntryQueue_Pop_BSScaleformFileOpener(Entry_142118800*& apEntry)
{
    unsigned int spins = 0;
    while (_InterlockedCompareExchange(&lLock, 1, 0) != 0)
    {
        if (spins < 10000)
        {
            ++spins;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool bResult;
    Entry_142118800* pEntry = pHead;
    if (pEntry)
    {
        apEntry = pEntry;
        pHead = pEntry->pNext;
        pEntry->pNext = 0;
        bResult = true;
        if (!pHead)
            ppTail = &pHead;
    }
    else
    {
        bResult = false;
    }
    _mm_mfence();
    _InterlockedExchange(&lLock, 0);
    return bResult;
}

}
}   // namespace ns_BSResource_EntryQueue_Pop_BSScaleformFileOpener

// @f4 0x142118d30
namespace ns_BSResource_Streamer_PruneHeadProcessed_BSScaleformFileOpener {
// src: PC_PDB_2019 0x142118d30

namespace ScaleformFile {
struct FileData {};
struct DBTraits {};
}

namespace BSResource {
template <class T> class EntryDB {};
template <class T, class U> class Entry {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class DB> class RHandleType {};

template <class Handle, int N>
struct StreamerTraits {
    struct HandleObj {
        uint8_t unk00[0xc];
        uint32_t flags;
    };
    struct StreamRequest {
        uint8_t unk00[0x10];
        StreamRequest* left;
        StreamRequest* right;
        uint8_t unk20[8];
        uint64_t parentAndColor;
        StreamRequest** prevPtr;
        HandleObj* handle;

        inline StreamRequest* parent() const {
            return (StreamRequest*)(parentAndColor & ~1ULL);
        }
    };
    struct StreamRequestKey {};
    struct RBTNodeAccess {};
};
}

template <class T, class K, class A>
class BSTIntrusiveRBTree {
public:
    static void Remove(T* node);
};

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<ScaleformFile::FileData*, BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>,
        BSResource::EntryDB<ScaleformFile::DBTraits> >,
    2> TraitsType;

typedef TraitsType::StreamRequest Req;
typedef BSTIntrusiveRBTree<Req, TraitsType::StreamRequestKey, TraitsType::RBTNodeAccess> TreeType;

struct StreamerObj {
    uint8_t unk00[0x710];
    Req* head;
    Req* freeList;
    uint32_t count;
};

Req* target(StreamerObj* self, Req** outList) {
    Req* cur = self->head;
    while (cur) {
        TraitsType::HandleObj* h = cur->handle;
        if (h) {
            uint32_t st = h->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u) {
                break;
            }
        }
        Req* c = cur;
        Req* next = 0;
        if (cur->right) {
            next = cur->right;
            while (next->left) {
                next = next->left;
            }
        } else {
            Req* p = c->parent();
            while (p && !next) {
                if (p->left == c) {
                    next = p;
                } else {
                    c = p;
                    p = p->parent();
                }
            }
        }
        if (cur == self->head) {
            self->head = next;
        }
        TreeType::Remove(cur);
        *cur->prevPtr = self->freeList;
        cur->prevPtr = 0;
        --self->count;
        cur->right = *outList;
        *outList = cur;
        cur = next;
    }
    return cur;
}
}   // namespace ns_BSResource_Streamer_PruneHeadProcessed_BSScaleformFileOpener

// @f4 0x142118e80
namespace ns_BSResource_EntryQueue_Push_BSScaleformFileOpener {
// BSResource::EntryQueue<BSResource::Entry<ScaleformFile::FileData*, ...::CArgs> >::Push
// src: PC_PDB_2019 0x142118e80
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

namespace BSResource {

struct BSSpinLock
{
    volatile long lLock;
};

struct Entry_142118e80
{
    char pad[0x18];
    Entry_142118e80* pNext;
};

struct EntryQueue_142118e80
{
    volatile long lLock;
    int pad04;
    Entry_142118e80* pHead;
    Entry_142118e80** ppTail;

    void BSResource_EntryQueue_Push_BSScaleformFileOpener(Entry_142118e80* apEntry);
};

void EntryQueue_142118e80::BSResource_EntryQueue_Push_BSScaleformFileOpener(Entry_142118e80* apEntry)
{
    if (apEntry)
    {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&lLock, 1, 0) != 0)
        {
            if (spins < 10000)
            {
                ++spins;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
        *ppTail = apEntry;
        ppTail = &apEntry->pNext;
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
}

}
}   // namespace ns_BSResource_EntryQueue_Push_BSScaleformFileOpener

// @f4 0x142118f70
namespace ns_ScaleformFile_FileData_QEmptyFileData {
extern int BSFixedString_QEmptyString_local_static_guard;
extern int ScaleformFile_FileData_QEmptyFileData_instance;
extern int ScaleformFile_FileData_QEmptyFileData_local_static_guard;
extern unsigned char string_2[];
extern unsigned char BSFixedString_QEmptyString_empty[];
extern unsigned char instance_TextName_pData[];
void BSFixedString_ctor_char(void*, void*);
void BSFixedString_ctor_BSFixedString(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();
void atexit_ScaleformFile_FileData_QEmptyFileData_instance();

void* ScaleformFile_FileData_QEmptyFileData()
{
    if ((ScaleformFile_FileData_QEmptyFileData_local_static_guard & 1) == 0)
    {
        ScaleformFile_FileData_QEmptyFileData_local_static_guard = ScaleformFile_FileData_QEmptyFileData_local_static_guard | 1;
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
            BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, string_2);
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        }
        ScaleformFile_FileData_QEmptyFileData_instance = 0;
        BSFixedString_ctor_BSFixedString(instance_TextName_pData, BSFixedString_QEmptyString_empty);
        atexit_atonexit(atexit_ScaleformFile_FileData_QEmptyFileData_instance);
    }
    return &ScaleformFile_FileData_QEmptyFileData_instance;
}
}   // namespace ns_ScaleformFile_FileData_QEmptyFileData

// @f4 0x1421191c0
namespace ns_Scaleform_MemoryFile_Read {
struct Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    char* data;
    uint32_t capacity;
    uint32_t position;
};

int Scaleform_MemoryFile_Read(Object* self, void* src, int count)
{
    int position = self->position;
    int capacity = self->capacity;
    int available = capacity - position;

    if (position + count > capacity)
        count = available;

    if (count > 0) {
        memcpy(src, self->data + position, count);
        self->position += count;
    }

    return count;
}
}   // namespace ns_Scaleform_MemoryFile_Read

// @f4 0x142119210
namespace ns_BSResource_EntryDBBase_Release_BSScaleformFileOpener {
struct EntryNode {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_BSScaleformFileOpener(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_BSScaleformFileOpener(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[2];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + 1U;
        Buckets[s & 1U].Push(apEntry);
    }
};

struct EntryDBBase {
    uint64_t aHeader[272];
    BucketQueue Queue;

    void Release(EntryNode* apEntry);
};

// src: PC_PDB_2019 0x142119210
void EntryDBBase::Release(EntryNode* apEntry) {
    if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
        Queue.Push(apEntry);
    }
}
}   // namespace ns_BSResource_EntryDBBase_Release_BSScaleformFileOpener

// @f4 0x142119260
namespace ns_BSResource_RHandleType_Release_BSScaleformFileOpener {
struct EntryNode {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_BSScaleformFileOpener(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_BSScaleformFileOpener(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[2];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (2U - 1U);
        Buckets[s & (2U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr {
    uint64_t aHeader[304];
    BucketQueue ReleaseQueue;
};

extern "C" EntryDBMgr* BSTSingletonSDMBase_pinstanceS_357;

// src: PC_PDB_2019 0x142119260
void ReleaseHandle(EntryNode* apEntry) {
    if (apEntry) {
        EntryDBMgr* db = BSTSingletonSDMBase_pinstanceS_357;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            db->ReleaseQueue.Push(apEntry);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_Release_BSScaleformFileOpener

// @f4 0x1421192b0
namespace ns_BSResource_EntryDBBase_ReleaseEntry_BSScaleformFileOpener {
extern "C" {
extern char BSResource_REntryCache_deadbeef_16;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
bool __fastcall ScaleformFile_DBTraits_IsReleasable(void* entry, void* data);
void* __fastcall ScaleformFile_FileData_QEmptyFileData();
void __fastcall BSFixedString_dtor(void* str);
void __fastcall BSResource_EntryBase_dtor(void* entry);
void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void __fastcall MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);
void __fastcall BSResource_EntryQueue_Push_BSScaleformFileOpener(void* queue, void* entry);
}

namespace BSResource {

struct VolInt {
    volatile long v;
    explicit VolInt(long x) : v(x) {}
};

struct Entry {
    uint32_t uiHash;
    uint32_t pad04[2];
    VolInt uiState;
    uint8_t pad10[0x10];
    void* pData;
};

struct Queue {
    uint8_t pad00[0x18];
};

struct EntryDBBase {
    uint8_t pad00[0x80];
    VolInt kLock;
    uint32_t pad84;
    Entry** ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint8_t pad9c[0x7e4];
    Queue aQueues[0x2];

    void ReleaseEntry(Entry* apEntry, uint32_t auiSlot);
};

// Releases a resource cache entry or defers it to a release queue if locked.
// src: PC_PDB_2019 0x1421192b0
void EntryDBBase::ReleaseEntry(Entry* apEntry, uint32_t auiSlot) {
    VolInt desired((long)0x80000000);
    VolInt expected(0);
    uint32_t res = 1;
    if (_InterlockedCompareExchange(&kLock.v, desired.v, expected.v) == 0) {
        _mm_mfence();
        res = 2;
        if (ScaleformFile_DBTraits_IsReleasable(apEntry, &apEntry->pData)) {
            VolInt des2((long)0x70000000);
            VolInt exp2((long)0x40000000);
            if (_InterlockedCompareExchange(&apEntry->uiState.v, des2.v, exp2.v) == 0x40000000) {
                uint32_t cap = uiCapacity;
                uint32_t mask = cap - 1;
                uint32_t idx = apEntry->uiHash & mask;
                Entry** table = ppTable;
                res = 3;
                uint32_t rem = cap;
                do {
                    Entry* cur = table[idx];
                    if (cur == apEntry) {
                        table[idx] = reinterpret_cast<Entry*>(&BSResource_REntryCache_deadbeef_16);
                        ++uiTombstones;
                        --uiCount;
                        res = 0;
                        break;
                    }
                    if (cur == 0) {
                        rem = 1;
                    } else {
                        idx = (idx * 5 + 1) & mask;
                    }
                } while (--rem != 0);
            }
        }
        _mm_mfence();
        VolInt zero(0);
        _InterlockedExchange(&kLock.v, zero.v);
    }

    if (res == 0 || res == 3) {
        void* pData = apEntry->pData;
        apEntry->pData = 0;
        if (pData != ScaleformFile_FileData_QEmptyFileData()) {
            if (pData) {
                BSFixedString_dtor(static_cast<uint8_t*>(pData) + 8);
            }
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pData, false);
        }
        BSResource_EntryBase_dtor(apEntry);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apEntry, false);
    } else {
        BSResource_EntryQueue_Push_BSScaleformFileOpener(&aQueues[(auiSlot - 1) & 0x1], apEntry);
    }
}

} // namespace BSResource
}   // namespace ns_BSResource_EntryDBBase_ReleaseEntry_BSScaleformFileOpener

// @f4 0x142119650
namespace ns_BSTIntrusiveRBTree_Remove_BSScaleformFileOpener {
struct _142119650_Node;
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSScaleformFileOpener(_142119650_Node** root, _142119650_Node** fixNode, _142119650_Node** fixParent);
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSScaleformFileOpener_2(_142119650_Node** root, _142119650_Node** fixNode, _142119650_Node** fixParent);

struct _142119650_Node {
    uint8_t pad_0[0x10];
    _142119650_Node* left;
    _142119650_Node* right;
    _142119650_Node** root;
    uintptr_t parentColor;
};

// Unlinks and rebalances a red-black tree node.
// src: PC_PDB_2019 0x142119650
void UnlinkRBNode(_142119650_Node* z) {
    bool isBlack = (z->parentColor & 1) != 0;
    _142119650_Node** rootPtr = z->root;
    _142119650_Node* leftNode = z->left;
    _142119650_Node* y = z;
    _142119650_Node* fixNode;
    _142119650_Node* fixParent;
    _142119650_Node* fn;
    _142119650_Node* fp;
    _142119650_Node* nRight;

    if (!leftNode) {
        fn = z->right;
        fixNode = fn;
    } else {
        nRight = z->right;
        if (!nRight) {
            fn = leftNode;
            fixNode = fn;
        } else {
            y = nRight;
            while (y->left) {
                y = y->left;
            }
            fn = y->right;
            fixNode = fn;
        }
    }

    if (y == z) {
        fp = (_142119650_Node*)(z->parentColor & ~(uintptr_t)1);
        fixParent = fp;
        if (fn) {
            fn->parentColor &= 1;
            fn->parentColor |= (uintptr_t)fp;
        }
        if (fp) {
            if (z == fp->left) {
                fp->left = fn;
            } else {
                fp->right = fn;
            }
        } else {
            *rootPtr = fn;
        }
    } else {
        leftNode->parentColor &= 1;
        leftNode->parentColor |= (uintptr_t)y;
        y->left = leftNode;
        if (nRight == y) {
            fp = y;
            fixParent = fp;
        } else {
            fp = (_142119650_Node*)(y->parentColor & ~(uintptr_t)1);
            fixParent = fp;
            if (fn) {
                fn->parentColor &= 1;
                fn->parentColor |= (uintptr_t)fp;
            }
            fp->left = fn;
            y->right = nRight;
            nRight->parentColor &= 1;
            nRight->parentColor |= (uintptr_t)y;
        }
        _142119650_Node* zParent = (_142119650_Node*)(z->parentColor & ~(uintptr_t)1);
        if (zParent) {
            if (z == zParent->left) {
                zParent->left = y;
            } else {
                zParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->parentColor &= 1;
        y->parentColor |= (uintptr_t)zParent;
        bool yBlack = (y->parentColor & 1) != 0;
        if (isBlack) y->parentColor |= 1;
        else y->parentColor &= ~(uintptr_t)1;
        isBlack = yBlack;
    }

    if (isBlack) {
        bool stop = false;
        while (!stop) {
            if (fn == *rootPtr) break;
            if (fn && (fn->parentColor & 1) == 0) break;
            if ((fn == fp->left)
                ? BSTIntrusiveRBTree_RebalanceAfterRemove_BSScaleformFileOpener(rootPtr, &fixNode, &fixParent)
                : BSTIntrusiveRBTree_RebalanceAfterRemove_BSScaleformFileOpener_2(rootPtr, &fixNode, &fixParent)) {
                fn = fixNode;
                break;
            }
            fn = fixNode;
            fp = fixParent;
        }
        if (fn) {
            fn->parentColor |= 1;
        }
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Remove_BSScaleformFileOpener

// @f4 0x1421197f0
namespace ns_BSTObjectArena_RemoveHeadPage_BSScaleformFileOpener {
struct Entry
{
    uint8_t unknown000[0x400];
    Entry* parent;
};

struct List
{
    uint8_t unknown000[0x8];
    Entry* head;
    Entry** headLink;
    Entry* tail;
    Entry* unknown020;
    Entry* unknown028;
    Entry* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(List* list, Entry* entry);

void BSTObjectArena_RemoveHeadPage_BSScaleformFileOpener(List* list, bool removeNow)
{
    Entry** headLink = &list->head;
    Entry* head = *headLink;
    Entry* parent = head->parent;
    if (head == list->tail)
    {
        list->headLink = headLink;
        list->unknown028 = NULL;
        list->unknown030 = NULL;
        list->tail = NULL;
    }
    else
    {
        list->unknown030 = parent;
    }
    if (removeNow)
    {
        BSTObjectArenaScrapAlloc_Deallocate(list, head);
        *headLink = parent;
    }
    else
    {
        Entry* stored = list->unknown020;
        head->parent = stored;
        Entry* previousHead = *headLink;
        *headLink = parent;
        list->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSScaleformFileOpener

// @f4 0x142119870
namespace ns_BSResource_REntryCache_RemoveTombstones_BSScaleformFileOpener {
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* q);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* q, size_t size);
extern "C" void BSTObjectArena_dtor_BSScaleformFileOpener(void* q);
extern "C" uint8_t BSResource_REntryCache_deadbeef_16_address;

struct _142119870_Entry {
    uint32_t hash;
};

struct BSTScatterTable {
    uint64_t f00;
    _142119870_Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct _142119870_Page {
    _142119870_Entry* items[128];
    _142119870_Page* next;
};

struct _142119870_Iter {
    _142119870_Entry** cur;
    _142119870_Page* page;

    _142119870_Iter(_142119870_Entry** c, _142119870_Page* p) : cur(c), page(p) {}
    bool operator!=(const _142119870_Iter& o) const { return cur != o.cur; }
    void operator++() {
        ++cur;
        if (cur >= page->items + 128) {
            page = page->next;
            if (page) {
                cur = page->items;
            }
        }
    }
};

struct _142119870_Alloc {
    uint64_t unk00;
    _142119870_Alloc() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct _142119870_ChunkQueue {
    _142119870_Alloc alloc;
    _142119870_Page* head;
    _142119870_Page** tailNext;
    _142119870_Page* tail;
    _142119870_Page* freeList;
    _142119870_Entry** tailEnd;
    _142119870_Entry** headPtr;
    uint32_t count;

    _142119870_ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~_142119870_ChunkQueue() {
        BSTObjectArena_dtor_BSScaleformFileOpener(this);
    }

    _142119870_Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            _142119870_Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (_142119870_Page*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(_142119870_Page));
            }
            if (page) {
                page->next = NULL;
                *tailNext = page;
                tailNext = &page->next;
                tail = page;
            } else {
                tail = NULL;
            }
            if (!headPtr) {
                headPtr = (_142119870_Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    _142119870_Entry** EndPtr() const {
        _142119870_Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _142119870_Iter Begin() const {
        return (headPtr == tailEnd)
            ? _142119870_Iter(EndPtr(), NULL)
            : _142119870_Iter(head ? headPtr : NULL, head);
    }

    _142119870_Iter End() const {
        return _142119870_Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: PC_PDB_2019 0x142119870
void BSTScatterTable::RehashClearTombstones() {
    if (count != 0) {
        _142119870_ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            _142119870_Entry* const* slot = &buckets[i];
            _142119870_Entry* e = *slot;
            if (e && e != (_142119870_Entry*)&BSResource_REntryCache_deadbeef_16_address) {
                _142119870_Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        _142119870_Iter it = queue.Begin();
        _142119870_Iter end = queue.End();
        while (it != end) {
            _142119870_Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            _142119870_Entry** b = buckets;
            uint32_t idx = e->hash & mask;
            uint32_t probes = mask;
            do {
                if (!b[idx]) {
                    b[idx] = e;
                    probes = 1;
                } else {
                    idx = (idx * 5 + 1) & mask;
                }
            } while (--probes != 0);
            ++it;
        }
    } else {
        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;
    }
}
}   // namespace ns_BSResource_REntryCache_RemoveTombstones_BSScaleformFileOpener

// @f4 0x142119af0
namespace ns_BSResource_Streamer_Reschedule_BSScaleformFileOpener {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace CombinedCellGeometryStreaming {

enum { RequestCapacity = 2, TableCapacity = 2 * RequestCapacity };

struct ResourceEntry {
    unsigned file, extension, directory;
    volatile unsigned control;
    bool queued() const {
        unsigned state = control & 0x70000000;
        return state != 0x30000000 && state != 0x40000000 && state != 0x50000000;
    }
};

struct StreamRequest {
    uint64_t keyHigh, keyLow;
    unsigned priority() const { return unsigned(keyHigh >> 32); }
    void setPriority(unsigned value) {
        keyHigh = (keyHigh & 0xffffffffULL) | (uint64_t(value) << 32);
    }

    StreamRequest *left, *right, **root;
    uintptr_t parentAndBlack;
    StreamRequest** slot;
    ResourceEntry* entry;

    StreamRequest* parent() const {
        return reinterpret_cast<StreamRequest*>(parentAndBlack & ~uintptr_t(1));
    }
    StreamRequest* successor() {
        StreamRequest* child = this;
        StreamRequest* result = 0;
        if (right) {
            result = right;
            while (result->left) {
                result = result->left;
            }
        } else {
            for (StreamRequest* up = parent(); up && !result;) {
                if (up->left == child) {
                    result = up;
                } else {
                    child = up;
                    up = up->parent();
                }
            }
        }
        return result;
    }
    bool active() const { return entry && entry->queued(); }
};

struct RequestList {
    StreamRequest* head;
    RequestList() : head(0) {}
    void push(StreamRequest* r) {
        StreamRequest* previous = head;
        head = r;
        r->right = previous;
    }
};

struct SpinWait {
    unsigned count;
    SpinWait() : count(0) {}
    void wait() {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock {
    long value;
    void acquire() {
        SpinWait spin;
        while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
            spin.wait();
        }
        _mm_mfence();
    }
    void release() {
        _mm_mfence();
        _InterlockedExchange(&value, 0);
    }
};

struct QueueGuard {
    BSNonReentrantSpinLock* lock;
    QueueGuard(BSNonReentrantSpinLock& mutex) : lock(&mutex) { lock->acquire(); }
    void release() {
        if (lock) {
            lock->release();
        }
    }
};

struct IncomingQueue {
    StreamRequest* entries[TableCapacity];
    __declspec(align(128)) volatile unsigned start;
    __declspec(align(128)) volatile unsigned fetched;
    __declspec(align(128)) volatile unsigned end;
    __declspec(align(128)) volatile unsigned allocated;
};

struct StreamRequestKey {
    const StreamRequest* req;
    StreamRequestKey(const StreamRequest* p) : req(p) {}
    bool operator<(const StreamRequestKey& other) const {
        return (req->keyHigh < other.req->keyHigh) |
               ((req->keyHigh == other.req->keyHigh) & (req->keyLow < other.req->keyLow));
    }
};
struct Streamer;
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_16;
extern StreamRequest* BSTIntrusiveRBTree_Search_BSScaleformFileOpener(StreamRequest*, const StreamRequestKey&);
extern void BSTIntrusiveRBTree_Remove_BSScaleformFileOpener(StreamRequest*);
extern void BSTIntrusiveRBTree_Insert_BSScaleformFileOpener(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next_BSScaleformFileOpener(IncomingQueue*);
extern void BSResource_Streamer_ReleaseRequestList_BSScaleformFileOpener(Streamer*, StreamRequest**);

struct Streamer {
    StreamRequest* slots[TableCapacity];
    __declspec(align(128)) StreamRequest requestPool[RequestCapacity];
    IncomingQueue incoming, freeRequests;
    unsigned char arguments[RequestCapacity][16];
    __declspec(align(128)) BSNonReentrantSpinLock lock;
    __declspec(align(64)) StreamRequest searchRequest;
    unsigned idGen;
    StreamRequest *root, *first, *removed;
    unsigned count;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_16);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(first)) {
            first = item;
        }
        StreamRequest* result;
        BSTIntrusiveRBTree_Insert_BSScaleformFileOpener(&root, item, &result);
    }
    void retire(StreamRequest* item, RequestList& discard) {
        StreamRequest* const& tombstone = removed;
        StreamRequest** slot = item->slot;
        *slot = tombstone;
        StreamRequest* previous = discard.head;
        item->slot = 0;
        --count;
        discard.head = item;
        item->right = previous;
    }
    unsigned findFreeSlot(unsigned probe) const {
        unsigned slot = TableCapacity;
        unsigned remaining = TableCapacity;
        while (slot == TableCapacity) {
            if (!remaining) {
                break;
            }
            if (!slots[probe] || slots[probe] == removed) {
                slot = probe;
            }
            --remaining;
            probe = (5 * probe + 1) & (TableCapacity - 1);
        }
        return slot;
    }
    void indexRequest(StreamRequest* item) {
        unsigned slot =
            findFreeSlot((reinterpret_cast<uintptr_t>(item->entry) >> 4) & (TableCapacity - 1));
        item->slot = &slots[slot];
        *item->slot = item;
        ++count;
    }
};

// src: RTTI and modding community. The BGSCombinedCellGeometryDB entry database forwards its load-priority
// merge to this streamer.
void BSResource_Streamer_Reschedule_BSScaleformFileOpener(Streamer* queue, unsigned fromPriority, unsigned toPriority) {
    RequestList discard;
    {
        QueueGuard guard(queue->lock);
        queue->searchRequest.setPriority(toPriority + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = BSTIntrusiveRBTree_Search_BSScaleformFileOpener(queue->root, &queue->searchRequest);
        while (item && item->priority() <= fromPriority) {
            StreamRequest* next = item->successor();
            if (item == queue->first) {
                queue->first = next;
            }
            BSTIntrusiveRBTree_Remove_BSScaleformFileOpener(item);
            if (item->active()) {
                item->setPriority(toPriority);
                item->right = pending;
                pending = item;
            } else {
                queue->retire(item, discard);
            }
            item = next;
        }
        StreamRequest* node = pending;
        while (node) {
            StreamRequest* next = node->right;
            queue->insert(node);
            node = next;
        }
        while (StreamRequest* entry = BSTLocklessQueue_PtrMultiProdCons_Next_BSScaleformFileOpener(&queue->incoming)) {
            _mm_mfence();
            if (entry->active()) {
                unsigned priority = entry->priority();
                if (priority > toPriority && priority <= fromPriority) {
                    entry->setPriority(toPriority);
                }
                queue->insert(entry);
                queue->indexRequest(entry);
            } else {
                discard.push(entry);
            }
        }
        guard.release();
    }
    BSResource_Streamer_ReleaseRequestList_BSScaleformFileOpener(queue, &discard.head);
}

} // namespace CombinedCellGeometryStreaming
}   // namespace ns_BSResource_Streamer_Reschedule_BSScaleformFileOpener

// @f4 0x142119ed0
namespace ns_BSTObjectArena_Reserve_BSScaleformFileOpener {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x10];
    Object6* m10; // +0x10
    Object2* m18; // +0x18
    Object3* m20; // +0x20
    Object7* m28; // +0x28
    void* m30; // +0x30
    int m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x400];
    unsigned char m400; // +0x400
};

struct Object3
{
    uint8_t pad0[0x400];
    void* m400; // +0x400
};

struct Object4
{
    uint8_t pad0[0x400];
    unsigned char m400; // +0x400
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
{
    void* m0; // +0x0
};

struct Object7
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void* BSTObjectArenaScrapAlloc_Allocate(Object*, int, void*);

void* BSTObjectArena_Reserve_BSScaleformFileOpener(Object* apArg1)
{
    void* value;
    void* result;
    Object5* sub;
    void* value6;
    Object7* value8;
    if (apArg1->m18 != 0)
    {
        if ((void*)apArg1->m28 != (void*)&apArg1->m18->m400)
        {
            goto L_72;
        }
    }
    Object4* value3;
    void* value4;
    if (apArg1->m20 != 0)
    {
        value = apArg1->m20;
        apArg1->m20 = (Object3*)apArg1->m20->m400;
        value3 = (Object4*)value;
        value4 = apArg1->m20->m400;
    }
    else
    {
        result = BSTObjectArenaScrapAlloc_Allocate(apArg1, 0x408, apArg1->m20);
        value3 = (Object4*)result;
        value4 = result;
    }
    if (value3 != 0)
    {
        sub = (Object5*)&value3->m400;
        sub->m0 = 0;
        value6 = apArg1->m10;
        apArg1->m10->m0 = value3;
        apArg1->m10 = (Object6*)sub;
    }
    apArg1->m18 = (Object2*)value3;
    apArg1->m28 = (Object7*)value3;
    if (apArg1->m30 == 0)
    {
        apArg1->m30 = value3;
    }
    L_72: ;
    value8 = apArg1->m28;
    ++apArg1->m38;
    apArg1->m28 = (Object7*)&value8->m8;
    return value8;
}
}   // namespace ns_BSTObjectArena_Reserve_BSScaleformFileOpener

// @f4 0x142119f60
namespace ns_BSResource_Streamer_ScheduleRequest_BSScaleformFileOpener {
// addr: 0x1400f31f0
// src: PC_PDB_2019 0x1400f31f0
// src: public symbol name, PC_PDB_2019 0x1400f31f0

struct StreamRequest
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
};

// request used as the key when a null request is compared
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_16;

// key wrapper built from a request pointer
struct StreamRequestKey
{
    StreamRequest* pReq;

    StreamRequestKey(StreamRequest* apReq) : pReq(apReq) {}

    bool operator<(const StreamRequestKey& arRHS) const
    {
        return ((pReq->uiKeyLow < arRHS.pReq->uiKeyLow) & (pReq->uiKeyHigh == arRHS.pReq->uiKeyHigh)) | (pReq->uiKeyHigh < arRHS.pReq->uiKeyHigh);
    }
};

// BSTIntrusiveRBTree::Insert
void BSTIntrusiveRBTree_Insert_BSScaleformFileOpener(StreamRequest*& aprRoot, StreamRequest* apNode, StreamRequest*& aprCurr);

// resource streamer with 1024 request slots
struct Streamer
{
    uint8_t pad00000[0x708];
    StreamRequest* pRoot;
    StreamRequest* pFirst;

    static const StreamRequestKey& GetKey(StreamRequest* apReq)
    {
        const StreamRequestKey& kKey = apReq ? StreamRequestKey(apReq) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_16);
        const StreamRequestKey* pKey = &kKey;
        return *pKey;
    }

    // ScheduleRequest
    void BSResource_Streamer_ScheduleRequest_BSScaleformFileOpener(StreamRequest* apReq);
};

void Streamer::BSResource_Streamer_ScheduleRequest_BSScaleformFileOpener(StreamRequest* apReq)
{
    StreamRequest* pcurr;
    if (GetKey(apReq) < GetKey(pFirst))
        pFirst = apReq;
    BSTIntrusiveRBTree_Insert_BSScaleformFileOpener(pRoot, apReq, pcurr);
}
}   // namespace ns_BSResource_Streamer_ScheduleRequest_BSScaleformFileOpener

// @f4 0x142119ff0
namespace ns_BSResource_Streamer_ScheduleRequestList_BSScaleformFileOpener {
struct TreeNode {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode* next;
};

struct NodePtr {
    TreeNode* p;
    NodePtr(TreeNode* x) : p(x) {}
    NodePtr(const NodePtr& o) : p(o.p) {}
};

extern TreeNode BSResource_StreamerTraits_MaxKeyValue_16;
extern "C" void BSTIntrusiveRBTree_Insert_BSScaleformFileOpener(void* tree, TreeNode* node, TreeNode** outInserted);

struct Owner {
    uint8_t headerBlock[0x708];
    void* treeRoot;
    TreeNode* minNode;
};

static inline bool KeyLess(const TreeNode* a, const TreeNode* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x708)
void SpliceListToTree(Owner* owner, TreeNode** listHead) {
    TreeNode* node = *listHead;
    while (node != 0) {
        TreeNode* next = node->next;
        NodePtr curMin = owner->minNode ? NodePtr(owner->minNode) : NodePtr(&BSResource_StreamerTraits_MaxKeyValue_16);
        if (KeyLess(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode* inserted;
        BSTIntrusiveRBTree_Insert_BSScaleformFileOpener(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *listHead = 0;
}
}   // namespace ns_BSResource_Streamer_ScheduleRequestList_BSScaleformFileOpener

// @f4 0x14211a0b0
namespace ns_BSTIntrusiveRBTree_Search_BSScaleformFileOpener {
struct TreeKey {
    uint64_t high;
    uint64_t low;
};

inline bool operator<(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowLess = x.low < y.low;
    bool highLess = x.high < y.high;
    return sameHigh & lowLess | highLess;
}

inline bool operator>(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowMore = x.low > y.low;
    bool highMore = x.high > y.high;
    return sameHigh & lowMore | highMore;
}

struct TreeNode {
    TreeKey key;      // +0x00
    TreeNode* left;   // +0x10
    TreeNode* right;  // +0x18
};

extern TreeKey BSResource_StreamerTraits_MaxKeyValue_16;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* BSTIntrusiveRBTree_Search_LipSynchAnim(TreeNode* node, const TreeKey* const& keyRef)
{
    TreeNode* result = 0;
    KeyRef best(&BSResource_StreamerTraits_MaxKeyValue_16);
    while (node) {
        const TreeKey& key = *keyRef;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = node ? KeyRef(&node->key) : KeyRef(&BSResource_StreamerTraits_MaxKeyValue_16);
        if (!(*ref.key < key) && *ref.key < *best.key) {
            result = node;
            best = ref;
        }
        if (key < *ref.key)
            node = node->left;
        else if (key > *ref.key)
            node = node->right;
    }
    return result;
}
}   // namespace ns_BSTIntrusiveRBTree_Search_BSScaleformFileOpener

// @f4 0x14211a1e0
namespace ns_BSResource_REntryCache_Search_BSScaleformFileOpener {
namespace BSResource {

struct ID {
    uint32_t file;
    uint32_t ext;
    uint32_t dir;

    uint64_t FileID() const {
        return (static_cast<uint64_t>(ext) << 32) | file;
    }

    bool operator==(const ID& rhs) const {
        return (FileID() == rhs.FileID()) & (dir == rhs.dir);
    }
};

struct CacheEntry {
    ID id;
};

struct EntryCache {
    uint64_t reserved00;
    CacheEntry** entries;
    uint32_t capacity;

    CacheEntry** BSResource_REntryCache_Search_BSScaleformFileOpener(const ID& arID, const CacheEntry* const apTombstone) const;
};

CacheEntry** EntryCache::BSResource_REntryCache_Search_BSScaleformFileOpener(const ID& arID, const CacheEntry* const apTombstone) const
{
    CacheEntry** result = 0;
    uint32_t remaining = capacity;
    uint32_t mask = remaining - 1;
    uint32_t index = arID.file & mask;
    do {
        CacheEntry** slot = &entries[index];
        CacheEntry* entry = *slot;
        if (!entry) {
            if (!result) {
                result = slot;
            }
            remaining = 1;
        } else if (entry == apTombstone) {
            if (!result) {
                result = slot;
            }
            index = (index * 5 + 1) & mask;
        } else if (entry->id == arID) {
            result = slot;
            remaining = 1;
        } else {
            index = (index * 5 + 1) & mask;
        }
    } while (--remaining != 0);
    return result;
}

}
}   // namespace ns_BSResource_REntryCache_Search_BSScaleformFileOpener

// @f4 0x14211a2a0
namespace ns_Scaleform_MemoryFile_Seek {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct MemoryFile
{
    uint8_t unknown000[0x20];
    int currentPosition;
    int seekPosition;
};

int Scaleform_MemoryFile_Seek(MemoryFile* object, int offset, int origin)
{
    switch (origin)
    {
    case 0:
        object->seekPosition = offset;
        return offset;
    case 1:
        object->seekPosition += offset;
        break;
    case 2:
        object->seekPosition = object->currentPosition - offset;
        return object->seekPosition;
    }
    return object->seekPosition;
}
}   // namespace ns_Scaleform_MemoryFile_Seek

// @f4 0x14211a2d0
namespace ns_Scaleform_File_SeekToBegin {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(int, int);
};


void Scaleform_File_SeekToBegin(Object* apArg1)
{
    apArg1->vf14(0, 0);
}
}   // namespace ns_Scaleform_File_SeekToBegin

// @f4 0x14211a2e0
namespace ns_BSResource_StreamerTraits_RBTNodeAccess_SetBlack {
struct FlagHolder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t uiFlags;   // 28
};

// Sets or clears bit 0 of the 64-bit flags at +0x28
void BSResource_StreamerTraits_RBTNodeAccess_SetBlack(FlagHolder* apObj, bool abSet) {
    if (abSet)
        apObj->uiFlags |= 1;
    else
        apObj->uiFlags &= ~static_cast<uint64_t>(1);
}
}   // namespace ns_BSResource_StreamerTraits_RBTNodeAccess_SetBlack

// @f4 0x14211a2f0
namespace ns_BSResource_StreamerTraits_RBTNodeAccess_SetLeftChild {
struct Obj
{
    char pad[16];
    __int64 f;
};

void BSResource_StreamerTraits_RBTNodeAccess_SetLeftChild(Obj* p, __int64 v)
{
    p->f = v;
}
}   // namespace ns_BSResource_StreamerTraits_RBTNodeAccess_SetLeftChild

// @f4 0x14211a300
namespace ns_BSTIntrusiveRBTree_LeftRight_SetOtherSide_BSScaleformFileOpener {
// Object that keeps a reference-counted pointer at 0x18; the leading fields are not known yet.
class RefPtrHandle {
public:
    void BSTIntrusiveRBTree_LeftRight_SetOtherSide_BSScaleformFileOpener(void* object);

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Stores the object pointer without taking a reference.
void RefPtrHandle::BSTIntrusiveRBTree_LeftRight_SetOtherSide_BSScaleformFileOpener(void* object) {
    unk18 = object;
}
}   // namespace ns_BSTIntrusiveRBTree_LeftRight_SetOtherSide_BSScaleformFileOpener

// @f4 0x14211a310
namespace ns_BSTIntrusiveRBTree_RightLeft_SetOtherSide_BSScaleformFileOpener {
// src: PC_PDB_2019 0x14211a310
// RightLeft helper: relink the parent's "other" side to the given child.
struct StreamRequest
{
    void* pLeft;   // 0x00
    void* pRight;  // 0x08
    void* pOther;  // 0x10
};

void BSTIntrusiveRBTree_RightLeft_SetOtherSide_BSScaleformFileOpener(StreamRequest* apParent, StreamRequest* apChild)
{
    apParent->pOther = apChild;
}
}   // namespace ns_BSTIntrusiveRBTree_RightLeft_SetOtherSide_BSScaleformFileOpener

// @f4 0x14211a320
namespace ns_BSResource_StreamerTraits_RBTNodeAccess_SetParent_BSScaleformFileOpener {
// src: PC_PDB_2019 0x14211a320
struct StreamRequest {
    uintptr_t unk00;
    uintptr_t unk08;
    uintptr_t unk10;
    uintptr_t unk18;
    uintptr_t unk20;
    uintptr_t parentAndFlag; // +0x28
};

void BSResource_StreamerTraits_RBTNodeAccess_SetParent_BSScaleformFileOpener(StreamRequest* apReq, StreamRequest* apParent)
{
    apReq->parentAndFlag &= 1;
    apReq->parentAndFlag |= reinterpret_cast<uintptr_t>(apParent);
}
}   // namespace ns_BSResource_StreamerTraits_RBTNodeAccess_SetParent_BSScaleformFileOpener

// @f4 0x14211a330
namespace ns_BSResource_StreamerTraits_StreamRequest_SetPriority_BSScaleformFileOpener {
// src: PC_PDB_2019 0x14211a330
//
// StreamRequest::SetPriority: the priority fills the high half of the request's
// 64-bit id/priority word, and the low half is set to all ones.

namespace ScaleformFile
{
struct FileData;
struct DBTraits;
}

namespace BSResource
{
template <class Traits>
class EntryDB
{
};

template <class Traits, class TDB>
struct EntryDBTraits
{
	struct CArgs
	{
	};
};

template <class T, class Args, class TDB>
class Entry
{
};

template <class T, int N>
class RHandleType
{
};

template <class T, int N>
class StreamerTraits
{
public:
	class StreamRequest
	{
	public:
		void SetPriority(unsigned int aPriority);

		unsigned __int64 m_priority;   // +0
	};
};
}

void BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData*, BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs, BSResource::EntryDB<ScaleformFile::DBTraits> >, 2>, 2>::StreamRequest::SetPriority(unsigned int aPriority)
{
	m_priority = (m_priority & 0xFFFFFFFFull) | ((unsigned __int64)aPriority << 32);
}
}   // namespace ns_BSResource_StreamerTraits_StreamRequest_SetPriority_BSScaleformFileOpener

// @f4 0x14211a350
namespace ns_BSResource_StreamerTraits_RBTNodeAccess_SetRed_BSScaleformFileOpener {
// src: REASONED 0x14211a350
//
// Sets or clears bit 0 of the 64-bit word at +0x28 according to the argument.
// Nothing in the executable names the class or the flag, so both are named for
// what the code does.

class FlagWord
{
public:
	void SetFlag(bool a_bValue);

private:
	unsigned char      m_reserved[0x28];
	unsigned long long m_flags;        // +0x28
};

void FlagWord::SetFlag(bool a_bValue)
{
	if (a_bValue)
		m_flags &= ~1ull;
	else
		m_flags |= 1ull;
}
}   // namespace ns_BSResource_StreamerTraits_RBTNodeAccess_SetRed_BSScaleformFileOpener

// @f4 0x14211a360
namespace ns_BSResource_StreamerTraits_RBTNodeAccess_SetRightChild_BSScaleformFileOpener {
// Object that keeps a reference-counted pointer at 0x18; the leading fields are not known yet.
class RefPtrHandle {
public:
    void BSResource_StreamerTraits_RBTNodeAccess_SetRightChild_BSScaleformFileOpener(void* object);

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Stores the object pointer without taking a reference.
void RefPtrHandle::BSResource_StreamerTraits_RBTNodeAccess_SetRightChild_BSScaleformFileOpener(void* object) {
    unk18 = object;
}
}   // namespace ns_BSResource_StreamerTraits_RBTNodeAccess_SetRightChild_BSScaleformFileOpener

// @f4 0x14211a370
namespace ns_BSResource_EntryDBBase_SetRootLocation {
struct Obj
{
    __int64 f;
    void BSResource_EntryDBBase_SetRootLocation(__int64 v);
};

void Obj::BSResource_EntryDBBase_SetRootLocation(__int64 v)
{
    f = v;
}
}   // namespace ns_BSResource_EntryDBBase_SetRootLocation

// @f4 0x14211a380
namespace ns_BSResource_StreamerTraits_RBTNodeAccess_SetRootPtr_BSScaleformFileOpener {
struct Obj
{
    char pad[32];
    __int64 f;
};

void BSResource_StreamerTraits_RBTNodeAccess_SetRootPtr_BSScaleformFileOpener(Obj* p, __int64 v)
{
    p->f = v;
}
}   // namespace ns_BSResource_StreamerTraits_RBTNodeAccess_SetRootPtr_BSScaleformFileOpener

// @f4 0x14211a390
namespace ns_BSTIntrusiveRBTree_LeftRight_SetThisSide_BSScaleformFileOpener {
struct Obj
{
    char pad[16];
    __int64 f;
};

void BSTIntrusiveRBTree_LeftRight_SetThisSide_BSScaleformFileOpener(Obj* p, __int64 v)
{
    p->f = v;
}
}   // namespace ns_BSTIntrusiveRBTree_LeftRight_SetThisSide_BSScaleformFileOpener

// @f4 0x14211a3a0
namespace ns_BSTIntrusiveRBTree_RightLeft_SetThisSide_BSScaleformFileOpener {
// Object that keeps a reference-counted pointer at 0x18; the leading fields are not known yet.
class RefPtrHandle {
public:
    void BSTIntrusiveRBTree_RightLeft_SetThisSide_BSScaleformFileOpener(void* object);

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Stores the object pointer without taking a reference.
void RefPtrHandle::BSTIntrusiveRBTree_RightLeft_SetThisSide_BSScaleformFileOpener(void* object) {
    unk18 = object;
}
}   // namespace ns_BSTIntrusiveRBTree_RightLeft_SetThisSide_BSScaleformFileOpener

// @f4 0x14211a3b0
namespace ns_Scaleform_MemoryFile_SkipBytes {
struct BufferState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t capacity;
    uint32_t size;
};

uint32_t Scaleform_MemoryFile_SkipBytes(BufferState* state, uint32_t count)
{
    uint32_t size = state->size;
    uint32_t capacity = state->capacity;

    if ((int)(size + count) > (int)capacity)
        count = capacity - size;

    state->size = size + count;
    return count;
}
}   // namespace ns_Scaleform_MemoryFile_SkipBytes

// @f4 0x14211a3e0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Sync_BSScaleformFileOpener {
// Empty stub: returns immediately without touching any state.
void BSTLocklessQueue_PtrMultiProdCons_Sync_BSScaleformFileOpener() {
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Sync_BSScaleformFileOpener

// @f4 0x14211a3f0
namespace ns_BSResource_Streamer_TableInsert_BSScaleformFileOpener {
struct StreamEntry
{
    uint8_t unknown000[0x30];
    StreamEntry** slot;
    uint64_t unknown038;
};

struct StreamSlotArray
{
    StreamEntry* slots[4];
    uint8_t unknown020[0x6f8];
    StreamEntry* sentinel;
    uint32_t count;
};

void BSResource_Streamer_TableInsert_BSScaleformFileOpener(StreamSlotArray* object, StreamEntry* entry)
{
    uint32_t chosen = 4;
    uint32_t index = (uint32_t)(entry->unknown038 >> 4) & 3;
    uint32_t remaining = 4;
    while (chosen == 4 && remaining != 0)
    {
        StreamEntry* current = object->slots[index];
        if (current == NULL || current == object->sentinel)
            chosen = index;
        index = (index + 1) & 3;
        --remaining;
    }
    StreamEntry** slot = &object->slots[chosen];
    entry->slot = slot;
    *slot = entry;
    ++object->count;
}
}   // namespace ns_BSResource_Streamer_TableInsert_BSScaleformFileOpener

// @f4 0x14211a450
namespace ns_BSResource_Streamer_TableRemove_BSScaleformFileOpener {
void BSResource_Streamer_TableRemove_BSScaleformFileOpener(int64_t argument1,int64_t argument2)
{
  **(uint64_t **)(argument2 + 0x30) = *(uint64_t *)(argument1 + 0x718);
  *(uint64_t *)(argument2 + 0x30) = 0;
  *(int *)(argument1 + 0x720) = *(int *)(argument1 + 0x720) + -1;
  return;
}
}   // namespace ns_BSResource_Streamer_TableRemove_BSScaleformFileOpener

// @f4 0x14211a470
namespace ns_Scaleform_MemoryFile_Tell {
// src: PC_PDB_2019 0x14211a470
namespace Scaleform {
class MemoryFile {
public:
    virtual int Tell();
};
}

int Scaleform::MemoryFile::Tell()
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x24);
}
}   // namespace ns_Scaleform_MemoryFile_Tell

// @f4 0x14211a480
namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_BSScaleformFileOpener {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

union LockVal {
    volatile long raw;
};

bool BSResource_REntryCache_TryAcquireWriteOrResetCtrl_BSScaleformFileOpener(LockVal* lockVal, uint32_t* spinCount) {
    LockVal desired;
    desired.raw = static_cast<long>(0x80000000u);
    LockVal expected;
    expected.raw = 1;
    bool ok = (_InterlockedCompareExchange(&lockVal->raw, desired.raw, expected.raw) == 1);
    if (!ok) {
        _InterlockedDecrement(&lockVal->raw);
        if (*spinCount < 10000) {
            ++(*spinCount);
            Sleep(0);
        } else {
            Sleep(1);
        }
    } else {
        _mm_mfence();
    }
    return ok;
}
}   // namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_BSScaleformFileOpener

// @f4 0x14211a540
namespace ns_BSResource_Streamer_UnscheduleRequest_BSScaleformFileOpener {
struct Object;

struct Object
{
    uint8_t pad0[0x710];
    void* m710; // +0x710
};

void* BSTIntrusiveRBTree_Iterate_BSScaleformFileOpener(void*, void*);
void BSTIntrusiveRBTree_Remove_BSScaleformFileOpener(void*);

void BSResource_Streamer_UnscheduleRequest_BSScaleformFileOpener(Object* apArg1, void* apArg2)
{
    if (apArg2 == apArg1->m710)
    {
        apArg1->m710 = BSTIntrusiveRBTree_Iterate_BSScaleformFileOpener(apArg2, apArg2);
    }
    BSTIntrusiveRBTree_Remove_BSScaleformFileOpener(apArg2);
}
}   // namespace ns_BSResource_Streamer_UnscheduleRequest_BSScaleformFileOpener

// @f4 0x14211a5b0
namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_UserFlush {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int BSResource_EntryDB_ScaleformFile_DBTraits_UserFlush();
};

int BGSActionData::BSResource_EntryDB_ScaleformFile_DBTraits_UserFlush() {
    return 0;
}
}   // namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_UserFlush

// @f4 0x14211a5c0
namespace ns_Scaleform_MemoryFile_Write {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_MemoryFile_Write();
};

int BGSActionData::Scaleform_MemoryFile_Write() {
    return 0;
}
}   // namespace ns_Scaleform_MemoryFile_Write

// @f4 0x142b15b50
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSScaleformFileOpener {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSScaleformFileOpener();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSScaleformFileOpener()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSScaleformFileOpener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSScaleformFileOpener

// @f4 0x142b15b60
namespace ns_init_ScaleformFile_GFXExt {
extern unsigned char GFXExt[];
void BSResource_ID_ctor_char(void*, const char*);

void init_ScaleformFile_GFXExt()
{
    BSResource_ID_ctor_char(GFXExt, ".gfx");
}
}   // namespace ns_init_ScaleformFile_GFXExt

// @f4 0x142b15b80
namespace ns_init_ScaleformFile_SWFExt {
struct FixedString;
extern FixedString SWFExt;

FixedString* BSResource_ID_ctor_char(FixedString* string, const char* text);

void init_ScaleformFile_SWFExt()
{
    BSResource_ID_ctor_char(&SWFExt, ".swf");
}
}   // namespace ns_init_ScaleformFile_SWFExt

// @f4 0x142c01560
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSScaleformFileOpener {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSScaleformFileOpener()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSScaleformFileOpener

// @f4 0x142c01570
namespace ns_atexit_ScaleformFile_FileData_QEmptyFileData_instance {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char instance_TextName_pData;
void BSFixedString_dtor(void *object);

void atexit_ScaleformFile_FileData_QEmptyFileData_instance() { BSFixedString_dtor(&instance_TextName_pData); }
}   // namespace ns_atexit_ScaleformFile_FileData_QEmptyFileData_instance

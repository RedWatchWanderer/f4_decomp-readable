// Functions of game/ai/AttractionObjectLOS in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <windows.h>

// @f4 0x140834e20
namespace ns_lambda_3917b636_operator_call_AttractionObjectLOS {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_4;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_operator_call_AttractionObjectLOS(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_AttractionObjectLOS

// @f4 0x140834e70
namespace ns_lambda_4b841932_operator_call_AttractionObjectLOS {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_AttractionObjectLOS(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_AttractionObjectLOS

// @f4 0x140834ec0
namespace ns_AttractionObjectLOSManager_ctor {
class AttractionObjectLOSManager;
extern AttractionObjectLOSManager* BSTSingletonSDMBase_pinstanceS_110;
extern unsigned char BSTScatterTableKernel_deadbeef_171;
struct AttractionCacheEntry;
struct AttractionCacheMap
{
    unsigned char mapTraits[8];
    unsigned char tableTraits[4];
    unsigned int uiSize, uiFree, uiLastFree;
    void* pTerminator;
    unsigned char allocator[8];
    AttractionCacheEntry* pTable;
    AttractionCacheMap() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(&BSTScatterTableKernel_deadbeef_171), pTable(0) {}
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
struct ConstructedHeapAllocator : BSTArrayHeapAllocator { ConstructedHeapAllocator() { BSTArrayHeapAllocator_ctor(this); } };
struct ConstructedArrayBase : BSTArrayBase { ConstructedArrayBase() { BSTArrayBase_ctor(this); } };
struct AttractionCacheArray : ConstructedHeapAllocator, ConstructedArrayBase {};
struct ConstructedSpinLock : BSSpinLock { ConstructedSpinLock() { owningThread=0;lockCount=0; } };
struct AttractionSingleton
{
    unsigned char storage;
    AttractionSingleton() { BSTSingletonSDMBase_pinstanceS_110 = reinterpret_cast<AttractionObjectLOSManager*>(this); }
};
class AttractionObjectLOSManager : public AttractionSingleton
{
    AttractionCacheMap CachedAttractionObjectLOSMap;
    AttractionCacheArray QueuedCachedAttractionObjectLOSArray;
    ConstructedSpinLock AttractionObjectLOSQueueLock;
public:
    AttractionObjectLOSManager();
    void Clear();
};
// src: PC_PDB_2019 0x140834ec0
AttractionObjectLOSManager::AttractionObjectLOSManager() : AttractionObjectLOSQueueLock(ConstructedSpinLock()) { Clear(); }
}   // namespace ns_AttractionObjectLOSManager_ctor

// @f4 0x140834f30
namespace ns_AttractionObjectLOSManager_dtor {
struct Object;

struct Member10_Object
{
	char data[0x28];
};

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	Member38_Object k38;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_110;
void AttractionObjectLOSManager_Clear();
unsigned __int64 BSTArray_dtor_AttractionObjectLOS(void*);
unsigned __int64 BSTScatterTableBase_dtor_AttractionObjectLOS(void*);

void AttractionObjectLOSManager_dtor(Object* apThis)
{
	AttractionObjectLOSManager_Clear();
	unsigned __int64 r1 = BSTArray_dtor_AttractionObjectLOS(&apThis->k38);
	unsigned __int64 v0 = r1;
	unsigned __int64 r2 = BSTScatterTableBase_dtor_AttractionObjectLOS(&apThis->k10);
	unsigned __int64 v1 = r2;
	BSTSingletonSDMBase_pinstanceS_110 = 0;
}
}   // namespace ns_AttractionObjectLOSManager_dtor

// @f4 0x140834f70
namespace ns_AttractionObjectLOSManager_Clear {
extern "C" {
    extern uint32_t AttractMapLock;
    extern uint32_t AttractMapLock_uiLockCount;
}

struct RefObject
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    long refCount;
};

struct TargetEntry
{
    uint64_t unk00;
    RefObject* ref;
    uint64_t handle;
};

// src: PC_PDB_2019 0x140834f70
class AttractionObjectLOSManager
{
public:
    void Clear();

    uint8_t unk00[0x14];
    uint32_t count;
    uint32_t count18;
    uint32_t count1c;
    uint8_t unk20[0x10];
    TargetEntry* entries;
    BSTArrayHeapAllocator items;
    uint32_t itemCount;
    uint32_t unk4c;
    BSSpinLock lock;
};

extern "C" void BSTScatterTableKernel_NoOpFunctor_u_int64_NiPointer_AttractionObjectLOSUtils_CacheEntry(TargetEntry* entry, RefObject** ref);

static inline void ReleaseRef(RefObject* ref)
{
    if (ref) {
        uint32_t newRefCount = (uint32_t)_InterlockedDecrement(&ref->refCount);
        if (newRefCount == 0)
            ref->unk08();
    }
}

void AttractionObjectLOSManager::Clear()
{
    this->lock.Lock();

    RefObject** items = static_cast<RefObject**>(this->items.data);
    if (items)
    {
        uint32_t count = this->itemCount;
        if (count)
        {
            for (uint64_t index = count; index != 0; --index)
            {
                ReleaseRef(*items);
                ++items;
            }
        }
        this->items.Deallocate();
        this->itemCount = 0;
    }
    this->lock.Unlock();

    uint32_t threadId = GetCurrentThreadId();
    if (AttractMapLock == threadId)
    {
        _InterlockedIncrement((long*)&AttractMapLock_uiLockCount);
    }
    else
    {
        uint32_t spinCount = 0;
        while (_InterlockedCompareExchange((long*)&AttractMapLock_uiLockCount, 1, 0) != 0)
        {
            if (spinCount < 10000)
            {
                ++spinCount;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        AttractMapLock = threadId;
        _mm_mfence();
    }

    TargetEntry* entry = this->entries;
    if (entry)
    {
        uint32_t count = this->count;
        while (count)
        {
            --count;
            if (entry->handle)
            {
                BSTScatterTableKernel_NoOpFunctor_u_int64_NiPointer_AttractionObjectLOSUtils_CacheEntry(entry, &entry->ref);
                RefObject* ref = entry->ref;
                entry->handle = 0;
                ReleaseRef(ref);
            }
            ++entry;
        }
    }
    else
    {
        this->count = 0;
    }
    this->count18 = this->count;
    this->count1c = this->count;

    uint32_t lockCount = AttractMapLock_uiLockCount;
    uint32_t remaining = lockCount - 1;
    if (remaining == 0)
    {
        AttractMapLock = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&AttractMapLock_uiLockCount, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&AttractMapLock_uiLockCount);
    }
}
}   // namespace ns_AttractionObjectLOSManager_Clear

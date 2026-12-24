// Functions of bsanimation/BSUniqueBehaviorServer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <atomic>
#include <cstdint>
#include <intrin.h>
#include <string.h>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x141717820
namespace ns_UniqueBehaviorServer_InitSDM {
// The engine's thread-local guard word used during initialisation.
extern "C" __declspec(thread) uint32_t etMemContextS_2;

// Runs the guarded initialisation step.  src: reasoned name
extern "C" void BSTSingletonSDMBase_InitSDM_BSUniqueBehaviorServer_2();

// Builds the shared object.  src: reasoned name
extern "C" void* CleanupQueue_ctor_BSUniqueBehaviorServer(void* descriptor);

// The lazily created shared object.
// src: shared symbol map
extern "C" void* BSTSingletonSDMBase_pinstanceS_333;

// The descriptor handed to the builder.
// src: shared symbol map
extern "C" char BSTSingletonSDMOpStaticBuffer_cBuffer_209[];

// Creates the shared object once, under the thread-local guard.
// src: reasoned name
void SharedObject_EnsureCreated()
{
    struct TlsState { uint32_t saved; };
    TlsState state;
    state.saved = etMemContextS_2;
    etMemContextS_2 = 0x73;

    BSTSingletonSDMBase_InitSDM_BSUniqueBehaviorServer_2();

    if (BSTSingletonSDMBase_pinstanceS_333 == NULL)
        BSTSingletonSDMBase_pinstanceS_333 = CleanupQueue_ctor_BSUniqueBehaviorServer(BSTSingletonSDMOpStaticBuffer_cBuffer_209);

    etMemContextS_2 = state.saved;
}
}   // namespace ns_UniqueBehaviorServer_InitSDM

// @f4 0x141717930
namespace ns_UniqueBehaviorServer_GetUniqueBehaviors {
// Hands the argument to the manager in BSTSingletonSDMBase_pinstanceS_332 (UniqueBehaviorServerHelper_GetUniqueBehaviors), when it exists, inside the thread's memory
// context 0x73, restoring the previous context afterwards. Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }

    uint32_t saved;
};

struct Manager;
extern Manager* BSTSingletonSDMBase_pinstanceS_332;
void UniqueBehaviorServerHelper_GetUniqueBehaviors(Manager* manager, void* argument) throw();

void Submit(void* argument)
{
    MemoryContextScope scope(0x73);
    if (BSTSingletonSDMBase_pinstanceS_332)
        UniqueBehaviorServerHelper_GetUniqueBehaviors(BSTSingletonSDMBase_pinstanceS_332, argument);
}
}   // namespace ns_UniqueBehaviorServer_GetUniqueBehaviors

// @f4 0x141717990
namespace ns_UniqueBehaviorServer_ReturnBehaviors {
// Hands the argument to the manager in BSTSingletonSDMBase_pinstanceS_332 (UniqueBehaviorServerHelper_ReturnBehaviors), when it exists, inside the thread's memory
// context 0x73, restoring the previous context afterwards. Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }

    uint32_t saved;
};

struct Manager;
extern Manager* BSTSingletonSDMBase_pinstanceS_332;
void UniqueBehaviorServerHelper_ReturnBehaviors(Manager* manager, void* argument) throw();

void Submit(void* argument)
{
    MemoryContextScope scope(0x73);
    if (BSTSingletonSDMBase_pinstanceS_332)
        UniqueBehaviorServerHelper_ReturnBehaviors(BSTSingletonSDMBase_pinstanceS_332, argument);
}
}   // namespace ns_UniqueBehaviorServer_ReturnBehaviors

// @f4 0x141717a00
namespace ns_lambda_e8565f38_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e8565f38_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_e8565f38_operator_call

// @f4 0x141717a90
namespace ns_lambda_8a847760_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_8a847760_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_8a847760_operator_call

// @f4 0x141717ae0
namespace ns_lambda_8a847760_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8a847760_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_8a847760_helper_func_cdecl

// @f4 0x141717b40
namespace ns_BSScrapArray_LoadedBehavior_ctor {
void BSTArray_LoadedBehavior_BSScrapArrayAllocator_ctor(void* apThis);

void* BSScrapArray_LoadedBehavior_ctor(void* apThis)
{
	BSTArray_LoadedBehavior_BSScrapArrayAllocator_ctor(apThis);
	return apThis;
}
}   // namespace ns_BSScrapArray_LoadedBehavior_ctor

// @f4 0x141717b60
namespace ns_BSTArray_LoadedBehavior_BSScrapArrayAllocator_ctor {
class ScrapHeap; // src: PDB 1.10.155

// BSTSmallArrayHeapAllocatorCore::<unnamed_type_Buffer>  // src: PDB 1.10.155
union SmallArrayBuffer
{
    unsigned char internal[8];
    void* pExternal;
};

// BSTSmallArrayHeapAllocatorCore  // src: PDB 1.10.155
struct SmallArrayCore
{
    uint32_t uiAllocSize : 31;          // src: PDB 1.10.155
    uint32_t uiUsingInternalBuffer : 1; // src: PDB 1.10.155
    SmallArrayBuffer Buffer;
};

// BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8>>  // src: PDB 1.10.155
struct SmallLoadedBehaviorArray
{
    SmallArrayCore core; // 0x00
    BSTArrayBase base;   // 0x10
};

// LoadedBehavior  // src: PDB 1.10.155
struct LoadedBehavior
{
    void* spLoadedBehavior; // BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount>
};

// BSScrapArrayAllocator  // src: PDB 1.10.155
struct BSScrapArrayAllocator
{
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArray<LoadedBehavior, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapLoadedBehaviorArray
{
    BSScrapArrayAllocator allocator; // 0x00
    BSTArrayBase base;               // 0x18
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const void* __vftable;
    BSScrapArrayAllocator* pAllocator;
};

extern "C" {
// BSTArrayBase::IAllocatorFunctor vftable  // src: PDB 1.10.155
extern const unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vftable  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// BSTArrayBase::BSTArrayBase  // src: PDB 1.10.155
void BSTArrayBase_ctor(BSTArrayBase* apBase);
// BSTArrayBase::InitialReserve  // src: PDB 1.10.155
void BSTArrayBase_InitialReserve(BSTArrayBase* apBase, ScrapAllocatorFunctor* arFunctor, uint32_t auiReserveSize, uint32_t auiElemSize);
// BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* apBase, ScrapAllocatorFunctor* arFunctor, uint32_t auiCapacity, uint32_t auiElemSize);
// LoadedBehavior::LoadedBehavior  // src: PDB 1.10.155
void LoadedBehavior_ctor_LoadedBehavior(LoadedBehavior* apDest, const LoadedBehavior* apSource);
}

// BSTArray<LoadedBehavior,BSScrapArrayAllocator>::BSTArray<...> copy constructor  // src: PDB 1.10.155
ScrapLoadedBehaviorArray* BSTArray_LoadedBehavior_BSScrapArrayAllocator_ctor(ScrapLoadedBehaviorArray* this_, const SmallLoadedBehaviorArray* aCopy)
{
    const LoadedBehavior* pEnd = nullptr;

    this_->allocator.pScrapHeap = nullptr;
    this_->allocator.pBuffer = nullptr;
    this_->allocator.uiAllocSize = 0;
    BSTArrayBase_ctor(&this_->base);

    uint32_t iSize = aCopy->base.size;

    ScrapAllocatorFunctor arFunctor;
    arFunctor.__vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    arFunctor.pAllocator = &this_->allocator;
    BSTArrayBase_InitialReserve(&this_->base, &arFunctor, iSize, 8);

    uint32_t count = aCopy->base.size;
    const LoadedBehavior* p_Buffer;
    if (count == 0)
        p_Buffer = nullptr;
    else
        p_Buffer = aCopy->core.uiUsingInternalBuffer
            ? reinterpret_cast<const LoadedBehavior*>(aCopy->core.Buffer.internal)
            : reinterpret_cast<const LoadedBehavior*>(aCopy->core.Buffer.pExternal);

    std::atomic_signal_fence(std::memory_order_seq_cst);

    if (count != 0)
    {
        const LoadedBehavior* pExternal;
        if (aCopy->core.uiUsingInternalBuffer)
            pExternal = reinterpret_cast<const LoadedBehavior*>(aCopy->core.Buffer.internal);
        else
            pExternal = reinterpret_cast<const LoadedBehavior*>(aCopy->core.Buffer.pExternal);
        pEnd = pExternal + count;
    }

    const void* baseVftable = BSTArrayBase_IAllocatorFunctor_vftable;
    for (; p_Buffer != pEnd; ++p_Buffer)
    {
        uint32_t uiAllocSize = this_->allocator.uiAllocSize;
        arFunctor.__vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        arFunctor.pAllocator = &this_->allocator;
        uint32_t index = BSTArrayBase_AddUninitialized(&this_->base, &arFunctor, uiAllocSize, 8);
        arFunctor.__vftable = baseVftable;
        if (index != 0xFFFFFFFFu)
        {
            LoadedBehavior* dest = reinterpret_cast<LoadedBehavior*>(this_->allocator.pBuffer) + index;
            if (dest != nullptr)
                LoadedBehavior_ctor_LoadedBehavior(dest, p_Buffer);
        }
    }
    return this_;
}
}   // namespace ns_BSTArray_LoadedBehavior_BSScrapArrayAllocator_ctor

// @f4 0x141717c70
namespace ns_BSTArray_Add_hkRefPtr_hkbBehaviorGraph {
struct RefObj {
    void** m_o0;
    long m_o8;
};

struct SmallArray {
    uint32_t m_o0;
    uint32_t m_o4;
    uint64_t m_o8;
    uint32_t m_o10;
};

struct Functor {
    void* m_o0;
    SmallArray* m_o8;
};

extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
extern uint32_t __fastcall BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void __fastcall BSTArray_ConstructItems_u_int_u_int_hkRefPtr_hkbBehaviorGraph(void* a1, uint32_t a2, uint32_t a3, RefObj** a4);

uint32_t __fastcall BSTArray_Add_hkRefPtr_hkbBehaviorGraph(SmallArray* a1, RefObj** a2) {
    Functor functor;
    functor.m_o0 = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
    functor.m_o8 = a1;
    uint32_t idx = BSTArrayBase_AddUninitialized(&a1->m_o10, &functor, a1->m_o0 & 0x7FFFFFFFu, 8);
    if (idx != 0xFFFFFFFF) {
        RefObj* p = *a2;
        if (p && *reinterpret_cast<uint16_t*>(reinterpret_cast<char*>(p) + 0xA) != 0) {
            long oldVal;
            long newVal;
            do {
                oldVal = p->m_o8;
                newVal = oldVal ^ ((oldVal + 1) ^ oldVal) & 0xFFFF;
            } while (_InterlockedCompareExchange(&p->m_o8, newVal, oldVal) != oldVal);
        }
        RefObj* tmp = *a2;
        BSTArray_ConstructItems_u_int_u_int_hkRefPtr_hkbBehaviorGraph(a1, idx, 1, &tmp);
    }
    RefObj* p = *a2;
    if (p && *reinterpret_cast<uint16_t*>(reinterpret_cast<char*>(p) + 0xA) != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = p->m_o8;
            newVal = oldVal ^ ((oldVal - 1) ^ oldVal) & 0xFFFF;
        } while (_InterlockedCompareExchange(&p->m_o8, newVal, oldVal) != oldVal);
        if (static_cast<uint16_t>(newVal) == 0) {
            reinterpret_cast<void(__fastcall*)(RefObj*)>(p->m_o0[3])(p);
        }
    }
    *a2 = nullptr;
    return idx;
}
}   // namespace ns_BSTArray_Add_hkRefPtr_hkbBehaviorGraph

// @f4 0x141717d60
namespace ns_IDDQueueCollection_AddToQueue_BSUniqueBehaviorServer {
class Object;
struct Arg2;

class Object
{

public:
	virtual unsigned char V0();
};

struct Member80_Arg2
{
	char data[0x8];
};

struct Arg2
{
	char pad00[0x80];
	Member80_Arg2 k80;
};

extern __declspec(thread) unsigned int etMemContextS_2;
void QueueWithOverflow_Push_BSUniqueBehaviorServer(void*, unsigned __int64);
void CleanupQueue_CleanupNow_BSUniqueBehaviorServer(Arg2*, unsigned __int64);

void IDDQueueCollection_AddToQueue_BSUniqueBehaviorServer(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2)
{
	unsigned char r0 = apThis->V0();
	if ((unsigned char)r0)
	{
	unsigned int v0 = etMemContextS_2;
	etMemContextS_2 = 0x7a;
	QueueWithOverflow_Push_BSUniqueBehaviorServer(&apArg2->k80, auiArg1);
	etMemContextS_2 = v0;
	return;
	}
	CleanupQueue_CleanupNow_BSUniqueBehaviorServer(apArg2, auiArg1);
}
}   // namespace ns_IDDQueueCollection_AddToQueue_BSUniqueBehaviorServer

// @f4 0x141717df0
namespace ns_BSCRC32_CRC_hkbBehaviorGraph_hkbBehaviorGraph_u_int {
extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_hkbBehaviorGraph_hkbBehaviorGraph_u_int: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_hkbBehaviorGraph_hkbBehaviorGraph_u_int(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_hkbBehaviorGraph_hkbBehaviorGraph_u_int

// @f4 0x141717e10
namespace ns_BSCRC32_CRC_hkbBehaviorGraph_hkbBehaviorGraph_u_int_BSIntToType_8 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_hkbBehaviorGraph_hkbBehaviorGraph_u_int_BSIntToType_8(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&handle, *key, flags);
    return handle.value;
}
}   // namespace ns_BSCRC32_CRC_hkbBehaviorGraph_hkbBehaviorGraph_u_int_BSIntToType_8

// @f4 0x141717e30
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSUniqueBehaviorServer {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSUniqueBehaviorServer

// @f4 0x141717f00
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSUniqueBehaviorServer_2 {
struct Bucket
{
    void* key;
    void* value;
    Bucket* next;
};

struct PointerTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Bucket* chainEnd;

    bool BSTScatterTableKernel_ConditionalRemoveAt_BSUniqueBehaviorServer_2(Bucket* buckets, uint32_t hash, void* const& key);
};

bool PointerTable::BSTScatterTableKernel_ConditionalRemoveAt_BSUniqueBehaviorServer_2(Bucket* buckets, uint32_t hash, void* const& key)
{
    bool removed = false;
    if (buckets)
    {
        Bucket* current = buckets + (size_t(capacity - 1) & hash);
        if (current->next)
        {
            void* lookupKey = key;
            Bucket* previous = 0;
            do
            {
                if (current->key == lookupKey)
                {
                    Bucket* end = chainEnd;
                    Bucket* next = current->next;
                    removed = true;
                    if (next == end)
                    {
                        if (previous)
                            previous->next = end;
                        current->next = 0;
                    }
                    else
                    {
                        current->next = 0;
                        memcpy_s(current, sizeof(Bucket), next, sizeof(Bucket));
                        next->next = 0;
                    }
                    ++freeCount;
                }
                else
                {
                    previous = current;
                    current = current->next;
                }
            } while (!removed && current != chainEnd);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSUniqueBehaviorServer_2

// @f4 0x14171b010
namespace ns_CleanupQueue_ProcessNextItem_BSUniqueBehaviorServer {
// Always false (a trivial override).
bool CleanupQueue_ProcessNextItem_BSUniqueBehaviorServer()
{
    return false;
}
}   // namespace ns_CleanupQueue_ProcessNextItem_BSUniqueBehaviorServer

// @f4 0x14171b020
namespace ns_DoNothingProcessPolicy_BehaviorGraphQueuePolicy_ProcessNow {
void BSTSmartPointer_operator_assign_BShkbAnimationGraph_2(void*);

int DoNothingProcessPolicy_BehaviorGraphQueuePolicy_ProcessNow(void*, void*, void* object)
{
    BSTSmartPointer_operator_assign_BShkbAnimationGraph_2(object);
    return 0;
}
}   // namespace ns_DoNothingProcessPolicy_BehaviorGraphQueuePolicy_ProcessNow

// @f4 0x14171b050
namespace ns_CleanupQueue_PumpQueue_BSUniqueBehaviorServer {
extern __declspec(thread) int etMemContextS_2;
unsigned char CleanupQueue_CleanNextItem_BSUniqueBehaviorServer(void*);
bool CleanupQueue_PumpQueue_BSUniqueBehaviorServer(void* object)
{
    int saved = etMemContextS_2;
    etMemContextS_2 = 0x7a;
    unsigned char value = CleanupQueue_CleanNextItem_BSUniqueBehaviorServer(object);
    etMemContextS_2 = saved;
    return value != 0;
}
}   // namespace ns_CleanupQueue_PumpQueue_BSUniqueBehaviorServer

// @f4 0x14171b0c0
namespace ns_QueueWithOverflow_Push_BSUniqueBehaviorServer {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next_BSUniqueBehaviorServer(void* self);
extern "C" void* BSTSmartPointer_operator_assign_BShkbAnimationGraph_2(void* self, const void* other);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BSUniqueBehaviorServer(void* self, void* item);
extern "C" void BSTObjectArena_Add_BSUniqueBehaviorServer(void* self, void* item);
extern "C" void BSSpinLock_Lock(void* self, int a);

struct Cls {
    uint8_t unk00[0x200];
    uint8_t unk200[0x600];
    uint8_t unk800[0x600];
    uint8_t unk_e00[8];
    uint8_t unk_e08[8];
};

struct RefCounted {
    uint32_t unk00;
    volatile long refCount;
};

extern "C" void QueueWithOverflow_Push_BSUniqueBehaviorServer(Cls* self, void* value)
{
    void* item = BSTLocklessQueue_PtrMultiProdCons_Next_BSUniqueBehaviorServer(self->unk800);
    if (item != nullptr) {
        BSTSmartPointer_operator_assign_BShkbAnimationGraph_2(item, value);
        BSTLocklessQueue_PtrMultiProdCons_Add_BSUniqueBehaviorServer(self->unk200, item);
        return;
    }
    RefCounted* rc = reinterpret_cast<RefCounted*>(self->unk_e00);
    BSSpinLock_Lock(rc, 0);
    BSTObjectArena_Add_BSUniqueBehaviorServer(self->unk_e08, value);
    if (rc != nullptr) {
        long old = rc->refCount;
        long val = old - 1;
        if (val == 0) {
            rc->unk00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&rc->refCount, 0, old);
        } else {
            _InterlockedDecrement(&rc->refCount);
        }
    }
}
}   // namespace ns_QueueWithOverflow_Push_BSUniqueBehaviorServer

// @f4 0x14171b2e0
namespace ns_CleanupQueue_QueueSize_BSUniqueBehaviorServer {
// Returns the fixed value 0x40; what the value means is not known yet.
int CleanupQueue_QueueSize_BSUniqueBehaviorServer()
{
    return 0x40;
}
}   // namespace ns_CleanupQueue_QueueSize_BSUniqueBehaviorServer

// @f4 0x14171b2f0
namespace ns_DoNothingProcessPolicy_BehaviorGraphQueuePolicy_QueueSize {
int DoNothingProcessPolicy_BehaviorGraphQueuePolicy_QueueSize()
{
    return 0;
}
}   // namespace ns_DoNothingProcessPolicy_BehaviorGraphQueuePolicy_QueueSize

// @f4 0x14171b300
namespace ns_BSTScatterTableBase_Rehash_BSUniqueBehaviorServer {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer_3(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BSUniqueBehaviorServer(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer_3(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSUniqueBehaviorServer

// @f4 0x14171b410
namespace ns_BSTScatterTableBase_Rehash_BSUniqueBehaviorServer_2 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BSUniqueBehaviorServer_2(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer_4(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSUniqueBehaviorServer_2

// @f4 0x14171b520
namespace ns_BSTHashMapBase_Remove_BSUniqueBehaviorServer {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BSUniqueBehaviorServer(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BSUniqueBehaviorServer(UnkOwner* owner, uint64_t* key)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BSUniqueBehaviorServer(table, table->unk20, hash, key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BSUniqueBehaviorServer

// @f4 0x14171b570
namespace ns_BSTHashMapBase_Remove_BSUniqueBehaviorServer_2 {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BSUniqueBehaviorServer_2(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BSUniqueBehaviorServer_2(UnkOwner* owner, uint64_t* key)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BSUniqueBehaviorServer_2(table, table->unk20, hash, key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BSUniqueBehaviorServer_2

// @f4 0x14171b5c0
namespace ns_BSTScatterTableKernel_Remove_BSUniqueBehaviorServer {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BSUniqueBehaviorServer(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BSUniqueBehaviorServer(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BSUniqueBehaviorServer(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BSUniqueBehaviorServer

// @f4 0x14171b5e0
namespace ns_BSTScatterTableKernel_Remove_BSUniqueBehaviorServer_2 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BSUniqueBehaviorServer_2(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BSUniqueBehaviorServer_2(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BSUniqueBehaviorServer_2(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BSUniqueBehaviorServer_2

// @f4 0x14171b600
namespace ns_BSTObjectArena_RemoveHeadPage_BSUniqueBehaviorServer {
struct QueuePage2048 {
    void* entries[256];
    QueuePage2048* next;
};

struct PagedPointerQueue2048 {
    QueuePage2048* first;
    QueuePage2048** tailLink;
    QueuePage2048* last;
    QueuePage2048* recycled;
    void** writeCursor;
    QueuePage2048* readPage;
};

void BSTObjectArenaHeapAlloc_Deallocate(PagedPointerQueue2048* queue, QueuePage2048* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048(PagedPointerQueue2048* queue, bool releaseMemory)
{
    QueuePage2048* page = queue->first;
    QueuePage2048* next = page->next;
    if (page == queue->last) {
        queue->tailLink = &queue->first;
        queue->writeCursor = nullptr;
        queue->readPage = nullptr;
        queue->last = nullptr;
    } else {
        queue->readPage = next;
    }

    if (releaseMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(queue, page);
        queue->first = next;
    } else {
        page->next = queue->recycled;
        QueuePage2048* recycledPage = queue->first;
        queue->first = next;
        queue->recycled = recycledPage;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSUniqueBehaviorServer

// @f4 0x14171b680
namespace ns_BSTScatterTableBase_RemoveImpl_BSUniqueBehaviorServer {
struct HashMap
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BSUniqueBehaviorServer(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BSUniqueBehaviorServer(HashMap* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BSUniqueBehaviorServer(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BSUniqueBehaviorServer

// @f4 0x14171b6d0
namespace ns_BSTScatterTableBase_RemoveImpl_BSUniqueBehaviorServer_2 {
struct KeyEntry;

// The key comparison handed to the removal helper; it holds no state.
struct KeyCompare
{
};

// A hash table keyed by pointers.
struct PointerTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    KeyEntry* sentinel;
    uint64_t unk18;
    KeyEntry* entries;

    bool BSTScatterTableBase_RemoveImpl_BSUniqueBehaviorServer_2(void* const& key);
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t data, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BSUniqueBehaviorServer_2(PointerTable* table, KeyEntry* entries, uint32_t hash, void* const& key, KeyCompare* compare);

// Removes the entry for key; returns whether one was found.
bool PointerTable::BSTScatterTableBase_RemoveImpl_BSUniqueBehaviorServer_2(void* const& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, reinterpret_cast<uint64_t>(key), 0);
    KeyCompare compare;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSUniqueBehaviorServer_2(this, entries, hash, key, &compare);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BSUniqueBehaviorServer_2

// @f4 0x14171b720
namespace ns_BSTObjectArena_Reserve_BSUniqueBehaviorServer {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x800];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_BSUniqueBehaviorServer(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x800) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0x808);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_BSUniqueBehaviorServer

// @f4 0x14171bcc0
namespace ns_BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer_3 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSUniqueBehaviorServer(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer_3(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSUniqueBehaviorServer(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer_3

// @f4 0x14171be10
namespace ns_BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer_4 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSUniqueBehaviorServer_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSUniqueBehaviorServer_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer_4

// @f4 0x14171bf60
namespace ns_BSTScatterTableBase_SetAtImpl_hkbBehaviorGraph_hkbBehaviorGraph {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSUniqueBehaviorServer(HashMap* map);

void BSTScatterTableBase_SetAtImpl_hkbBehaviorGraph_hkbBehaviorGraph(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BSUniqueBehaviorServer(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_hkbBehaviorGraph_hkbBehaviorGraph

// @f4 0x14171bff0
namespace ns_BSTScatterTableBase_SetAtImpl_BSUniqueBehaviorServer_3 {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer_2(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSUniqueBehaviorServer_2(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSUniqueBehaviorServer_3(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BSUniqueBehaviorServer_2(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSUniqueBehaviorServer_3

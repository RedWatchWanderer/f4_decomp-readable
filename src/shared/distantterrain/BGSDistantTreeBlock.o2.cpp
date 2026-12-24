// Functions of shared/distantterrain/BGSDistantTreeBlock in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <Windows.h>

// @f4 0x1407b4020
namespace ns_BSResource_RHandleType_operator_assign_BGSDistantTreeBlock {
// src: PC_PDB_2019 0x1407b4020

class BGSDistantTreeBlock;
namespace BGSBttDB { struct DBTraits {}; }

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
    typedef Entry<BGSDistantTreeBlock*, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[8800];
    EntryBucketQueue<EntryType, 128> ReleaseQueue;
};

template <class EntryT, class DB>
class RHandleType {
public:
    mutable EntryT* pEntry;
    RHandleType& operator=(EntryT* apRhs);
    RHandleType& operator=(const RHandleType& arRhs);
};

} // namespace BSResource

extern "C" BSResource::EntryDB<BGSBttDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_95;

namespace BSResource {

template <>
RHandleType<
    Entry<BGSDistantTreeBlock*, EntryDBTraits<BGSBttDB::DBTraits, EntryDB<BGSBttDB::DBTraits> >::CArgs>,
    EntryDB<BGSBttDB::DBTraits>
>& RHandleType<
    Entry<BGSDistantTreeBlock*, EntryDBTraits<BGSBttDB::DBTraits, EntryDB<BGSBttDB::DBTraits> >::CArgs>,
    EntryDB<BGSBttDB::DBTraits>
>::operator=(Entry<BGSDistantTreeBlock*, EntryDBTraits<BGSBttDB::DBTraits, EntryDB<BGSBttDB::DBTraits> >::CArgs>* apRhs) {
    typedef Entry<BGSDistantTreeBlock*, EntryDBTraits<BGSBttDB::DBTraits, EntryDB<BGSBttDB::DBTraits> >::CArgs> EntryT;
    EntryT* old = pEntry;
    if (apRhs != old) {
        pEntry = apRhs;
        if (old) {
            EntryDB<BGSBttDB::DBTraits>* db = BSTSingletonSDMBase_pinstanceS_95;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace ns_BSResource_RHandleType_operator_assign_BGSDistantTreeBlock

// @f4 0x1407b40a0
namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_BGSDistantTreeBlock {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	Member10_Arg1 k10;
};

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	Member10_Object k10;
};

void BSFixedString_operator_assign_BSFixedString(void*, void*);

Object* BSResource_EntryDBTraits_CArgs_operator_assign_BGSDistantTreeBlock(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	BSFixedString_operator_assign_BSFixedString(&apThis->k10, &apArg1->k10);
	return apThis;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_BGSDistantTreeBlock

// @f4 0x1407b42a0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSDistantTreeBlock {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSDistantTreeBlock(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSDistantTreeBlock

// @f4 0x1407b42f0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSDistantTreeBlock_2 {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSDistantTreeBlock_2(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSDistantTreeBlock_2

// @f4 0x1407b4340
namespace ns_BSResource_EntryDB_BGSBttDB_DBTraits_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSResource_EntryDB_BGSBttDB_DBTraits_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSResource_EntryDB_BGSBttDB_DBTraits_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSResource_EntryDB_BGSBttDB_DBTraits_dtor(apArg1, apArg2);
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
}   // namespace ns_BSResource_EntryDB_BGSBttDB_DBTraits_scalar_deleting_dtor

// @f4 0x1407b43a0
namespace ns_BGSDistantTreeBlock_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
    uint8_t pad14[0xc];
    unsigned char m20; // +0x20
    uint8_t pad21[0x2f];
    unsigned char m50; // +0x50
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTScatterTableBase_dtor_BGSDistantTreeBlock(void*);
void* BSTScatterTableBase_dtor_BGSDistantTreeBlock_2(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void* BGSDistantTreeBlock_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_BGSDistantTreeBlock_2(&apArg1->m50, apArg2);
    BSTScatterTableBase_dtor_BGSDistantTreeBlock(&apArg1->m20);
    if (apArg1->m0 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(apArg1);
        apArg1->m10 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m10);
    BSTArrayHeapAllocator_dtor(apArg1);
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
}   // namespace ns_BGSDistantTreeBlock_scalar_deleting_dtor

// @f4 0x1407b4430
namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BGSDistantTreeBlock {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*);

void* BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BGSDistantTreeBlock(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 0x10);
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
}   // namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BGSDistantTreeBlock

// @f4 0x1407b4490
namespace ns_BGSDistantTreeBlock_TreeGroup_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*, int);
void* BSTArrayHeapAllocator_dtor(void*);

Object* BGSDistantTreeBlock_TreeGroup_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m8, apArg2);
        apArg1->m18 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m18);
    BSTArrayHeapAllocator_dtor(&apArg1->m8);
    if (apArg1->m0 != 0)
    {
        Object2* value4 = apArg1->m0;
        long count0 = _InterlockedDecrement((long*)&apArg1->m0->m8);
        if (count0 == 0)
        {
            value4->vf1();
        }
    }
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
}   // namespace ns_BGSDistantTreeBlock_TreeGroup_scalar_deleting_dtor

// @f4 0x1407b4530
namespace ns_BGSDistantTreeBlock_TreeType_scalar_deleting_dtor {
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

typedef void (*FUN_VTABLE_DTOR)(void*);

struct RefCounted {
    void** vtable;
    volatile long refCount;
};

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RefCounted* ptr20;
};

extern "C" Object* BGSDistantTreeBlock_TreeType_scalar_deleting_dtor(Object* self, uint32_t flags)
{
    RefCounted* obj = self->ptr20;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            FUN_VTABLE_DTOR dtor =
                reinterpret_cast<FUN_VTABLE_DTOR>(obj->vtable[1]);
            dtor(obj);
        }
    }
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BGSDistantTreeBlock_TreeType_scalar_deleting_dtor

// @f4 0x1407b45d0
namespace ns_BSResource_Streamer_AcquireEntry_BGSDistantTreeBlock {
// src: reasoned name. Takes a node out of a fixed pool: copies the node's parallel info record (id, value, name) to
// the caller, clears the node's link and returns the node that followed it.

void BSFixedString_operator_assign_BSFixedString(BSFixedString* string, const BSFixedString* other);   // BSFixedString assignment

struct PoolInfo
{
    uint64_t id;          // 00
    uint32_t value;       // 08
    BSFixedString name;   // 10
};

struct PoolNode
{
    char unk00[0x38];
    PoolNode* next;       // 38
};

struct NodePool
{
    PoolNode* Take(PoolNode* node, PoolInfo& out);

    char unk00000[0x4000];
    PoolNode nodes[0x610];        // 04000
    PoolInfo infos[0x610];        // 1c400
};

PoolNode* NodePool::Take(PoolNode* node, PoolInfo& out)
{
    PoolNode* next = node->next;
    uint32_t index = (uint32_t)(node - nodes);
    PoolInfo& info = infos[index];
    out.id = info.id;
    out.value = info.value;
    BSFixedString_operator_assign_BSFixedString(&out.name, &info.name);
    node->next = 0;
    return next;
}
}   // namespace ns_BSResource_Streamer_AcquireEntry_BGSDistantTreeBlock

// @f4 0x1407b4640
namespace ns_BSResource_REntryCache_AcquireIfExist_BGSDistantTreeBlock {
struct _1407b4640_VolInt {
    volatile long v;
    _1407b4640_VolInt() {}
    explicit _1407b4640_VolInt(long x) : v(x) {}
};

static __forceinline long _1407b4640_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1407b4640_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfExistImpl_BGSDistantTreeBlock(_1407b4640_Lock* self, void* arg);
}


struct _1407b4640_Lock {
    _1407b4640_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1407b4640_Cas(&lock.v, cur + 1, cur);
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
            prev = _1407b4640_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock(void* arg);
};


void _1407b4640_Lock::WithReadLock(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfExistImpl_BGSDistantTreeBlock(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExist_BGSDistantTreeBlock

// @f4 0x1407b46f0
namespace ns_BSResource_REntryCache_AcquireIfExistImpl_BGSDistantTreeBlock {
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

extern Entry BSResource_REntryCache_deadbeef_13;

Entry** BSResource_REntryCache_Search_BGSDistantTreeBlock(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl_BGSDistantTreeBlock(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search_BGSDistantTreeBlock(a_map, a_key, &BSResource_REntryCache_deadbeef_13);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &BSResource_REntryCache_deadbeef_13 && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExistImpl_BGSDistantTreeBlock

// @f4 0x1407b4770
namespace ns_BSResource_REntryCache_AcquireReadCtrl_BGSDistantTreeBlock {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Atomic compare-exchange on a 32-bit value of any type; returns the previous value.
inline uint32_t AtomicCompareExchange(volatile uint32_t* target, volatile uint32_t value, volatile uint32_t comparand)
{
    return _InterlockedCompareExchange((long*)target, value, comparand);
}

// Takes a shared (read) hold on a reader-writer lock word: the high bit marks a writer, the low bits count readers.
// While a writer holds it, yields with Sleep(0) for the first 10000 tries and Sleep(1) after that.
void BSResource_REntryCache_AcquireReadCtrl_BGSDistantTreeBlock(volatile uint32_t* lockWord, uint32_t* spinCount)
{
    uint32_t expected = *lockWord & 0x7fffffff;
    uint32_t previous;
    while ((previous = AtomicCompareExchange(lockWord, expected + 1, expected)) != expected)
    {
        if (previous & 0x80000000)
        {
            if (*spinCount < 10000)
            {
                ++*spinCount;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
            expected = *lockWord & 0x7fffffff;
        }
        else
        {
            expected = previous & 0x7fffffff;
        }
    }
}
}   // namespace ns_BSResource_REntryCache_AcquireReadCtrl_BGSDistantTreeBlock

// @f4 0x1407b4800
namespace ns_BSResource_REntryCache_AcquireWriteCtrl_BGSDistantTreeBlock {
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

void BSResource_REntryCache_AcquireWriteCtrl_BGSDistantTreeBlock(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleep.Wait();
	_mm_mfence();
}
}   // namespace ns_BSResource_REntryCache_AcquireWriteCtrl_BGSDistantTreeBlock

// @f4 0x1407b4880
namespace ns_BSTArray_BGSDistantTreeBlock_TreeGroup_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BGSDistantTreeBlock_TreeGroup_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BGSDistantTreeBlock_TreeGroup_BSTArrayHeapAllocator_Add

// @f4 0x1407b48e0
namespace ns_BSTArray_BGSDistantTreeBlock_InstanceData_BSTArrayHeapAllocator_Add {
// BGSDistantTreeBlock::InstanceData
struct BGSDistantTreeBlock_InstanceData {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
};

// BSTArray<BGSDistantTreeBlock::InstanceData, BSTArrayHeapAllocator>
struct BGSDistantTreeBlock_InstanceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BGSDistantTreeBlock_InstanceData& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BGSDistantTreeBlock_InstanceDataArray::Add(const BGSDistantTreeBlock_InstanceData& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSDistantTreeBlock_InstanceData));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSDistantTreeBlock_InstanceData*>(data)[index]) BGSDistantTreeBlock_InstanceData(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BGSDistantTreeBlock_InstanceData_BSTArrayHeapAllocator_Add

// @f4 0x1407b4960
namespace ns_BSTArray_BGSDistantTreeBlock_TreeType_BSTArrayHeapAllocator_Add {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_20;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	char pad1c[0x4];
	Type3_20* p20;
};

struct Elem2_0
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	char pad1c[0x4];
	Type3_20* p20;
};

struct Type3_20
{
	char pad00[0x8];
	volatile long u8;
};

unsigned int BSTArray_BGSDistantTreeBlock_TreeType_BSTArrayHeapAllocator_Add(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x28);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->u0 = apArg1->u0;
	v2->u4 = apArg1->u4;
	v2->u8 = apArg1->u8;
	v2->uc = apArg1->uc;
	v2->u10 = apArg1->u10;
	v2->u14 = apArg1->u14;
	v2->u18 = apArg1->u18;
	v2->p20 = apArg1->p20;
	Type3_20* v3 = (Type3_20*)apArg1->p20;
	if (v3)
	{
	_InterlockedIncrement(&v3->u8);
	}
	v2->p20 = v3;
	}
	}
	return v1;
}
}   // namespace ns_BSTArray_BGSDistantTreeBlock_TreeType_BSTArrayHeapAllocator_Add

// @f4 0x1407b4a10
namespace ns_BSTObjectArena_Add_BGSDistantTreeBlock {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_Reserve_BGSDistantTreeBlock(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add_BGSDistantTreeBlock(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_Reserve_BGSDistantTreeBlock(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_BGSDistantTreeBlock

// @f4 0x1407b4a40
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSDistantTreeBlock {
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

    void BSTLocklessQueue_PtrMultiProdCons_Add_BGSDistantTreeBlock(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_Add_BGSDistantTreeBlock(void* item) {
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
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSDistantTreeBlock

// @f4 0x1407b4b50
namespace ns_BSTArray_AddUninitialized_BGSDistantTreeBlock {
struct BGSDistantTreeBlock_TreeGroup;  // BGSDistantTreeBlock::TreeGroup

// BSTArray<BGSDistantTreeBlock::TreeGroup*, BSTArrayHeapAllocator>
struct BGSDistantTreeBlock_TreeGroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSDistantTreeBlock_TreeGroupPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSDistantTreeBlock_TreeGroup*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSDistantTreeBlock

// @f4 0x1407b4b90
namespace ns_BSTArray_AddUninitialized_BGSDistantTreeBlock_2 {
struct BGSDistantTreeBlock_InstanceData;  // BGSDistantTreeBlock::InstanceData

// BSTArray<BGSDistantTreeBlock::InstanceData, BSTArrayHeapAllocator>
struct BGSDistantTreeBlock_InstanceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSDistantTreeBlock_InstanceDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSDistantTreeBlock::InstanceData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSDistantTreeBlock_2

// @f4 0x1407b4bd0
namespace ns_BSTArray_AddUninitialized_BGSDistantTreeBlock_3 {
struct BGSDistantTreeBlock_TreeType;  // BGSDistantTreeBlock::TreeType

// BSTArray<BGSDistantTreeBlock::TreeType, BSTArrayHeapAllocator>
struct BGSDistantTreeBlock_TreeTypeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSDistantTreeBlock_TreeTypeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(BGSDistantTreeBlock::TreeType) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSDistantTreeBlock_3

// @f4 0x1407b4c20
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSDistantTreeBlock {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSDistantTreeBlock(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSDistantTreeBlock

// @f4 0x1407b4c70
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSDistantTreeBlock_2 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSDistantTreeBlock_2(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSDistantTreeBlock_2

// @f4 0x1407b4cc0
namespace ns_BSTObjectArena_Begin_BGSDistantTreeBlock {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x400;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin_BGSDistantTreeBlock(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_BGSDistantTreeBlock

// @f4 0x1407b4d30
namespace ns_BSResource_EntryDBBase_CallFactoryCreate_BGSDistantTreeBlock {
// The record whose member at +0x20 is handed on.
struct Recordb4d30
{
	void* unk00;     // 00
	void* unk08;     // 08
	void* unk10;     // 10
	void* unk18;     // 18
	void* m_member;  // 20
};

// The first argument: a handle passed by value, with a destructor; this callback does not use it.
struct Contextb4d30
{
	void* m_value;  // 00

	~Contextb4d30() {}
};

void BGSBttDB_DBTraits_Create(void* a_first, void* a_second, void* a_third, void** a_member);

// A callback: drops its first argument, hands the next three on with the address of the record's member at +0x20.
void BSResource_EntryDBBase_CallFactoryCreate_BGSDistantTreeBlock(Contextb4d30 a_context, void* a_first, void* a_second, void* a_third, Recordb4d30* a_record)
{
	BGSBttDB_DBTraits_Create(a_first, a_second, a_third, &a_record->m_member);
}
}   // namespace ns_BSResource_EntryDBBase_CallFactoryCreate_BGSDistantTreeBlock

// @f4 0x1407b4d70
namespace ns_BSResource_EntryDBBase_CancelEntry_BGSDistantTreeBlock {
struct EntryNode {
    uint64_t fields[4];
};

extern "C" int32_t BSResource_EntryDBBaseUtil_TryFailEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_TES_2(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_TES_2(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBBase {
    uint64_t aHeader[17600];
    BucketQueue CancelQueue;

    void CancelEntry(EntryNode* apEntry);
};

// src: PC_PDB_2019 0x1407b4d70
void EntryDBBase::CancelEntry(EntryNode* apEntry) {
    if (BSResource_EntryDBBaseUtil_TryFailEntryAction(apEntry) == 1) {
        CancelQueue.Push(apEntry);
    }
}
}   // namespace ns_BSResource_EntryDBBase_CancelEntry_BGSDistantTreeBlock

// @f4 0x1407b4dc0
namespace ns_BSResource_EntryDB_BGSBttDB_DBTraits_CancelLoads {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void BSResource_EntryDBBase_EmptyLoadQueue_BGSDistantTreeBlock(void*);

void BSResource_EntryDB_BGSBttDB_DBTraits_CancelLoads(Object* apArg1)
{
    BSResource_EntryDBBase_EmptyLoadQueue_BGSDistantTreeBlock(&apArg1->m100);
}
}   // namespace ns_BSResource_EntryDB_BGSBttDB_DBTraits_CancelLoads

// @f4 0x1407b4dd0
namespace ns_BSTArray_BGSDistantTreeBlock_TreeGroup_BSTArrayHeapAllocator_Clear {
struct BGSDistantTreeBlock_TreeGroup;  // BGSDistantTreeBlock::TreeGroup

// BSTArray<BGSDistantTreeBlock::TreeGroup*, BSTArrayHeapAllocator>
struct BGSDistantTreeBlock_TreeGroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSDistantTreeBlock_TreeGroupPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSDistantTreeBlock_TreeGroup_BSTArrayHeapAllocator_Clear

// @f4 0x1407b4e00
namespace ns_BSTArray_BGSDistantTreeBlock_InstanceData_BSTArrayHeapAllocator_Clear {
struct BGSDistantTreeBlock_InstanceData;  // BGSDistantTreeBlock::InstanceData

// BSTArray<BGSDistantTreeBlock::InstanceData, BSTArrayHeapAllocator>
struct BGSDistantTreeBlock_InstanceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSDistantTreeBlock_InstanceDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSDistantTreeBlock_InstanceData_BSTArrayHeapAllocator_Clear

// @f4 0x1407b4e30
namespace ns_BSTArray_BGSDistantTreeBlock_TreeType_BSTArrayHeapAllocator_Clear {
// The engine's reference-counted base: a vtable, then the count (layout inferred from how this function uses it).
class NiRefObject {
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void DecRefCount()
	{
		uint32_t uiNewRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
		if (uiNewRefCount == 0) {
			DeleteThis();
		}
	}

	uint32_t m_uiRefCount;
};

// A smart pointer that drops its reference when it goes away (layout inferred from how this function uses it).
template <class T>
class NiPointer {
public:
	~NiPointer()
	{
		if (m_pObject) {
			m_pObject->DecRefCount();
		}
	}

	T* m_pObject;
};

class BGSDistantTreeBlock {
public:
	// One kind of distant tree: 40 bytes, a reference-counted object in its last 8 (size and member inferred from this function).
	// The first 32 bytes are not used by this function and their fields are not known yet.
	struct TreeType {
		uint8_t header[0x20];
		NiPointer<NiRefObject> spObject;
	};
};

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x1407b4e30
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	void Clear(bool abFreeMemory);

	// Runs the destructor of aiCount elements, starting at aiStartIndex.
	void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
	{
		T* item = static_cast<T*>(this->data) + aiStartIndex;
		for (uint32_t i = 0; i < aiCount; ++i, ++item) {
			item->~T();
		}
	}
};

// Destroys every element, frees the block when asked, and empties the array.
// src: PC_PDB_2019 0x1407b4e30
template <>
void BSTArray<BGSDistantTreeBlock::TreeType, BSTArrayHeapAllocator>::Clear(bool abFreeMemory)
{
	if (data) {
		DestructItems(0, size);
		if (abFreeMemory) {
			Deallocate();
		}
		size = 0;
	}
}
}   // namespace ns_BSTArray_BGSDistantTreeBlock_TreeType_BSTArrayHeapAllocator_Clear

// @f4 0x1407b4ed0
namespace ns_BSTObjectArena_Clear_BGSDistantTreeBlock {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear_BGSDistantTreeBlock(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BGSDistantTreeBlock

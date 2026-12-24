// Functions of bsshader/visibility/BSVisDB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <Windows.h>

// @f4 0x1427b80e0
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BSVisDB {
void BSFixedString_ctor_BSFixedString(void*);

void* BSResource_EntryDBTraits_CArgs_ctor_BSVisDB(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSFixedString_ctor_BSFixedString(ptr);
    return apArg1;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BSVisDB

// @f4 0x1427b8100
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BSVisDB_2 {
void BSFixedString_ctor_BSFixedString(void*, void*);

void* BSResource_EntryDBTraits_CArgs_ctor_BSVisDB_2(void* apArg1, void* apArg2)
{
    void* ptr1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    void* ptr2 = reinterpret_cast<uint8_t*>(apArg2) + 8;
    BSFixedString_ctor_BSFixedString(ptr1, ptr2);
    return apArg1;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BSVisDB_2

// @f4 0x1427b8120
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_void_BSVisDB {
void BSFixedString_ctor_void(void*);

void* BSResource_EntryDBTraits_CArgs_ctor_void_BSVisDB(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSFixedString_ctor_void(ptr);
    return apArg1;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_void_BSVisDB

// @f4 0x1427b81b0
namespace ns_BSTObjectArena_dtor_BSVisDB {
struct QueueBlock {
    void* items[128];
    QueueBlock* next; // +0x400
};

struct BlockQueue;
void BSTObjectArenaScrapAlloc_Deallocate(BlockQueue* queue, QueueBlock* block);
void BSTObjectArenaScrapAllocBase_dtor(BlockQueue* queue);

struct BlockQueue {
    void ReleaseBlock(QueueBlock* block)
    {
        QueueBlock* next = block->next;
        if (block == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, block);
        head = next;
    }

    void ReleaseHead()
    {
        QueueBlock* next = head->next;
        if (head == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, head);
        head = next;
    }

    void* allocator;        // +0x00
    QueueBlock* head;       // +0x08
    QueueBlock** tailLink;  // +0x10
    QueueBlock* tail;       // +0x18
    QueueBlock* freeBlocks; // +0x20
    void* readBlock;        // +0x28
    char* cursor;           // +0x30
    uint32_t count;         // +0x38
};

void BSTObjectArena_dtor_BSVisDB(BlockQueue* queue)
{
    while (queue->count) {
        QueueBlock* block = queue->head;
        queue->cursor += 8;
        if (queue->cursor >= (char*)&block->next)
            queue->ReleaseBlock(block);
        --queue->count;
    }
    while (queue->head)
        queue->ReleaseHead();
    queue->tail = 0;
    queue->readBlock = 0;
    queue->cursor = 0;
    queue->tailLink = &queue->head;
    while (queue->freeBlocks) {
        QueueBlock* next = queue->freeBlocks->next;
        BSTObjectArenaScrapAlloc_Deallocate(queue, queue->freeBlocks);
        queue->freeBlocks = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(queue);
}
}   // namespace ns_BSTObjectArena_dtor_BSVisDB

// @f4 0x1427b8310
namespace ns_BSResource_EntryDB_BSPrecomputedVisibility_BSVisDB_DBTraits_dtor {
struct Object;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0xf8];
    unsigned char m100;
};

struct Object3
{
    uint8_t pad0[0x80];
    unsigned char m80;
    uint8_t pad81[0x7];
    void* m88;
    uint8_t pad90[0x2478];
    unsigned char m2508;
    uint8_t pad2509[0xf7];
    unsigned char m2600;
};

struct Object4
{
    void* m0;
    void* m8;
};

extern __int64 BSTSingletonSDMBase_pinstanceS_64;
extern unsigned char BSResource_EntryDB_BSPrecomputedVisibility_BSVisDB_DBTraits_vftable[];
void BSFixedString_dtor(void*);
void BSResource_IEntryDB_dtor(Object*);
void BSResource_DAP_Deallocate(void*);
void BSResource_EntryBucketQueue_Process_lambda_30730e65(void*, void*);
void BSResource_REntryCache_Clear_BSVisDB(void*);
void BSResource_EntryDBBase_EmptyLoadQueue_BSVisDB(void*);

void BSResource_EntryDB_BSPrecomputedVisibility_BSVisDB_DBTraits_dtor(Object* apArg1)
{
    apArg1->m0 = BSResource_EntryDB_BSPrecomputedVisibility_BSVisDB_DBTraits_vftable;
    Object3* sub2 = (Object3*)&apArg1->m100;
    BSResource_EntryDBBase_EmptyLoadQueue_BSVisDB(sub2);
    __int64 cur;
    {
        void* tmp;
        tmp = sub2;
        cur = 0x20;
        do
        {
            BSResource_EntryBucketQueue_Process_lambda_30730e65(&sub2->m2600, &tmp);
            cur = cur - 1;
        } while ((cur) != 0);
    }
    BSTSingletonSDMBase_pinstanceS_64 = cur;
    int cur3 = 0x3f;
    Object4* cur2 = (Object4*)&sub2->m2508;
    do
    {
        --cur2;
        BSFixedString_dtor(cur2);
        cur3 = cur3 - 1;
    } while ((cur3) >= 0);
    BSResource_REntryCache_Clear_BSVisDB(&sub2->m80);
    BSResource_DAP_Deallocate(sub2->m88);
    BSResource_IEntryDB_dtor(apArg1);
}
}   // namespace ns_BSResource_EntryDB_BSPrecomputedVisibility_BSVisDB_DBTraits_dtor

// @f4 0x1427b83d0
namespace ns_BSResource_EntryDBBase_dtor_BSVisDB {
struct Entry {
    char data[0x10];
};
struct Object {
    char pad00[0x80];
    char member[8];                 // 80
    void* child;                    // 88
    char pad90[0x2078];
    Entry entries[64];    // 2108
};
void BSFixedString_dtor(void* member);
void BSResource_REntryCache_Clear_BSVisDB(void* member);
void BSResource_DAP_Deallocate(void* child);

// Releases the 64 entries at +0x2108 (last first), then the member at +0x80 and the child at +0x88.
void BSResource_EntryDBBase_dtor_BSVisDB(Object* object)
{
    int count = 63;
    Entry* entry = object->entries + 64;
    do {
        --entry;
        BSFixedString_dtor(entry);
    } while (--count >= 0);
    BSResource_REntryCache_Clear_BSVisDB(object->member);
    BSResource_DAP_Deallocate(object->child);
}
}   // namespace ns_BSResource_EntryDBBase_dtor_BSVisDB

// @f4 0x1427b8460
namespace ns_BSResource_REntryCache_dtor_BSVisDB {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void BSResource_REntryCache_Clear_BSVisDB(NiAVObject* object);
void BSResource_DAP_Deallocate(void* unk8);

void BSResource_REntryCache_dtor_BSVisDB(NiAVObject* object)
{
    BSResource_REntryCache_Clear_BSVisDB(object);
    BSResource_DAP_Deallocate(object->unk8);
}
}   // namespace ns_BSResource_REntryCache_dtor_BSVisDB

// @f4 0x1427b8480
namespace ns_BSResource_Streamer_dtor_BSVisDB {
struct Entry {
    char data[0x10];
};
struct Object {
    char pad00[0x2008];
    Entry entries[64];  // 2008
};
void BSFixedString_dtor(void* member);

// Releases the 64 entries at +0x2008, last first.
void BSResource_Streamer_dtor_BSVisDB(Object* object)
{
    int count = 63;
    Entry* entry = object->entries + 64;
    do {
        --entry;
        BSFixedString_dtor(entry);
    } while (--count >= 0);
}
}   // namespace ns_BSResource_Streamer_dtor_BSVisDB

// @f4 0x1427b84d0
namespace ns_BSTSmartPointer_operator_assign_BSPrecomputedVisibility_CellVisibilityData {
struct ShaderResource
{
    volatile long references;
};

struct ResourcePointer
{
    ShaderResource* resource;

    ResourcePointer& BSTSmartPointer_operator_assign_BSPrecomputedVisibility_CellVisibilityData(ShaderResource* replacement);
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSPrecomputedVisibility_CellVisibilityData_dtor(ShaderResource* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, uint32_t options);

ResourcePointer& ResourcePointer::BSTSmartPointer_operator_assign_BSPrecomputedVisibility_CellVisibilityData(ShaderResource* replacement)
{
    ShaderResource* previous = resource;
    if (replacement != previous)
    {
        if (replacement)
        {
            _InterlockedIncrement(&replacement->references);
        }
        resource = replacement;

        if (previous && !_InterlockedDecrement(&previous->references))
        {
            BSPrecomputedVisibility_CellVisibilityData_dtor(previous);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, previous, 0);
        }
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSPrecomputedVisibility_CellVisibilityData

// @f4 0x1427b8540
namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_BSVisDB {
void BSFixedString_operator_assign_BSFixedString(void*, void*);

void* BSResource_EntryDBTraits_CArgs_operator_assign_BSVisDB(void* apArg1, void* apArg2)
{
    void* ptr1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    void* ptr2 = reinterpret_cast<uint8_t*>(apArg2) + 8;
    BSFixedString_operator_assign_BSFixedString(ptr1, ptr2);
    return apArg1;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_BSVisDB

// @f4 0x1427b86c0
namespace ns_BSResource_EntryDB_scalar_deleting_dtor_BSVisDB {
// The engine heap manager (an incomplete type: only its address is taken).
struct HeapManager;

extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void MemoryManager_Deallocate(HeapManager* manager, void* block, bool aligned);

struct PooledObject
{
    uint64_t unk00;

    void BSResource_EntryDB_BSPrecomputedVisibility_BSVisDB_DBTraits_dtor();
    PooledObject* BSResource_EntryDB_scalar_deleting_dtor_BSVisDB(uint32_t flags);
};

// Deleting destructor: runs the destructor, then frees the block to the engine heap when flags has 0x1 set.
PooledObject* PooledObject::BSResource_EntryDB_scalar_deleting_dtor_BSVisDB(uint32_t flags)
{
    BSResource_EntryDB_BSPrecomputedVisibility_BSVisDB_DBTraits_dtor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSResource_EntryDB_scalar_deleting_dtor_BSVisDB

// @f4 0x1427b8720
namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BSVisDB {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BSVisDB(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BSVisDB

// @f4 0x1427b8790
namespace ns_BSResource_Streamer_AcquireEntry_BSVisDB {
struct Node
{
    uint8_t unknown000[0x38];
    void* target;
};

struct Entry
{
    uint8_t unknown000[0x10];
};

struct Storage
{
    uint8_t unknown000[0x2008];
    Entry entries[1];
};

struct Heap
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

extern "C" void* BSFixedString_operator_assign_BSFixedString(void* destination, void* source, Heap* heap);

void* BSResource_Streamer_AcquireEntry_BSVisDB(uint8_t* begin, uint8_t* node, Heap* heap)
{
    void* target = ((Node*)node)->target;
    BSFixedString_operator_assign_BSFixedString(&heap->unknown008, &((Storage*)begin)->entries[(uint32_t)((node - begin - 0x400) >> 6)], heap);
    ((Node*)node)->target = nullptr;
    return target;
}
}   // namespace ns_BSResource_Streamer_AcquireEntry_BSVisDB

// @f4 0x1427b87e0
namespace ns_BSResource_REntryCache_AcquireIfExist_BSVisDB {
struct _1427b87e0_VolInt {
    volatile long v;
    _1427b87e0_VolInt() {}
    explicit _1427b87e0_VolInt(long x) : v(x) {}
};

static __forceinline long _1427b87e0_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1427b87e0_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfExistImpl_BSVisDB(_1427b87e0_Lock* self, void* arg);
}


struct _1427b87e0_Lock {
    _1427b87e0_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1427b87e0_Cas(&lock.v, cur + 1, cur);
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
            prev = _1427b87e0_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock(void* arg);
};


void _1427b87e0_Lock::WithReadLock(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfExistImpl_BSVisDB(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExist_BSVisDB

// @f4 0x1427b8890
namespace ns_BSResource_REntryCache_AcquireIfExistImpl_BSVisDB {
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

extern Entry BSResource_REntryCache_deadbeef_2;

Entry** BSResource_REntryCache_Search_BSVisDB(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl_BSVisDB(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search_BSVisDB(a_map, a_key, &BSResource_REntryCache_deadbeef_2);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &BSResource_REntryCache_deadbeef_2 && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExistImpl_BSVisDB

// @f4 0x1427b8910
namespace ns_BSResource_REntryCache_AcquireReadCtrl_BSVisDB {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

static inline long CompareExchange(volatile long* addr, volatile long& exchange, volatile long& comparand)
{
    return _InterlockedCompareExchange(addr, exchange, comparand);
}

void BSResource_REntryCache_AcquireReadCtrl_BSVisDB(volatile long* lock, uint32_t* spin)
{
    long cur = *lock;
    cur &= 0x7fffffff;
    for (;;)
    {
        long comparand = cur;
        long exchange = cur + 1;
        long prev = CompareExchange(lock, exchange, comparand);
        if (prev == cur)
        {
            break;
        }
        if (prev < 0)
        {
            uint32_t n = *spin;
            if (n < 10000)
            {
                *spin = n + 1;
                Sleep(0);
                cur = *lock;
            }
            else
            {
                Sleep(1);
                cur = *lock;
            }
        }
        else
        {
            cur = prev;
        }
        cur &= 0x7fffffff;
    }
}
}   // namespace ns_BSResource_REntryCache_AcquireReadCtrl_BSVisDB

// @f4 0x1427b89a0
namespace ns_BSResource_REntryCache_AcquireWriteCtrl_BSVisDB {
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

void BSResource_REntryCache_AcquireWriteCtrl_BSVisDB(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleep.Wait();
	_mm_mfence();
}
}   // namespace ns_BSResource_REntryCache_AcquireWriteCtrl_BSVisDB

// @f4 0x1427b8a20
namespace ns_BSTObjectArena_Add_BSVisDB {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_Reserve_BSVisDB(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add_BSVisDB(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_Reserve_BSVisDB(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_BSVisDB

// @f4 0x1427b8a50
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSVisDB {
struct LockFreeQueue {
    void* items[0x80];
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

    void BSTLocklessQueue_PtrMultiProdCons_Add_BSVisDB(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_Add_BSVisDB(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7f] = item;
    long tail = writeTail;
    if (items[tail & 0x7f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7f]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSVisDB

// @f4 0x1427b8b60
namespace ns_BSTObjectArena_Begin_BSVisDB {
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
Cursor* BSTObjectArena_Begin_BSVisDB(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_BSVisDB

// @f4 0x1427b8bd0
namespace ns_BSResource_EntryDBBase_CallFactoryCreate_BSVisDB {
// The record whose member at +0x20 is handed on.
struct Recordb8bd0
{
	void* unk00;     // 00
	void* unk08;     // 08
	void* unk10;     // 10
	void* unk18;     // 18
	void* m_member;  // 20
};

// The first argument: a handle passed by value, with a destructor; this callback does not use it.
struct Contextb8bd0
{
	void* m_value;  // 00

	~Contextb8bd0() {}
};

void BSPrecomputedVisibility_BSVisDB_DBTraits_Create(void* a_first, void* a_second, void* a_third, void** a_member);

// A callback: drops its first argument, hands the next three on with the address of the record's member at +0x20.
void BSResource_EntryDBBase_CallFactoryCreate_BSVisDB(Contextb8bd0 a_context, void* a_first, void* a_second, void* a_third, Recordb8bd0* a_record)
{
	BSPrecomputedVisibility_BSVisDB_DBTraits_Create(a_first, a_second, a_third, &a_record->m_member);
}
}   // namespace ns_BSResource_EntryDBBase_CallFactoryCreate_BSVisDB

// @f4 0x1427b8c10
namespace ns_BSResource_EntryDBBase_CancelEntry_BSVisDB {
struct EntryNode {
    uint64_t fields[4];
};

extern "C" int32_t BSResource_EntryDBBaseUtil_TryFailEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_BGSAIWorldLocation_4(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_BGSAIWorldLocation_4(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBBase {
    uint64_t aHeader[1216];
    BucketQueue CancelQueue;

    void CancelEntry(EntryNode* apEntry);
};

// src: PC_PDB_2019 0x1427b8c10
void EntryDBBase::CancelEntry(EntryNode* apEntry) {
    if (BSResource_EntryDBBaseUtil_TryFailEntryAction(apEntry) == 1) {
        CancelQueue.Push(apEntry);
    }
}
}   // namespace ns_BSResource_EntryDBBase_CancelEntry_BSVisDB

// @f4 0x1427b8c60
namespace ns_BSResource_EntryDB_BSPrecomputedVisibility_BSVisDB_DBTraits_CancelLoads {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void BSResource_EntryDBBase_EmptyLoadQueue_BSVisDB(void*);

void BSResource_EntryDB_BSPrecomputedVisibility_BSVisDB_DBTraits_CancelLoads(Object* apArg1)
{
    BSResource_EntryDBBase_EmptyLoadQueue_BSVisDB(&apArg1->m100);
}
}   // namespace ns_BSResource_EntryDB_BSPrecomputedVisibility_BSVisDB_DBTraits_CancelLoads

// @f4 0x1427b8c70
namespace ns_BSTObjectArena_Clear_BSVisDB {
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
void BSTObjectArena_Clear_BSVisDB(ObjectArena* arena, bool release)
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
}   // namespace ns_BSTObjectArena_Clear_BSVisDB

// @f4 0x1427b8dc0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BSVisDB {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_Clear_BSVisDB(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BSVisDB

// @f4 0x1427b8e00
namespace ns_BSResource_REntryCache_Clear_BSVisDB {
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

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&iValue, aiValue);
	}
};

struct Cache
{
	Ctrl kCtrl;
	void** ppEntries;
	unsigned int uiCount;
	unsigned int uiA;
	unsigned int uiB;

	void AcquireWriteCtrl(BSSafeSleep& arSleep)
	{
		while (kCtrl.CompareExchange(0, 0x80000000) != 0)
			arSleep.Wait();
		_mm_mfence();
	}

	void ReleaseWriteCtrl()
	{
		_mm_mfence();
		kCtrl.Exchange(0);
	}
};

void BSResource_REntryCache_Clear_BSVisDB(Cache* apThis)
{
	BSSafeSleep kSleep;
	kSleep.uiCount = 0;
	apThis->AcquireWriteCtrl(kSleep);
	for (unsigned int i = 0; i < apThis->uiCount; ++i)
		apThis->ppEntries[i] = 0;
	apThis->uiA = 0;
	apThis->uiB = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace ns_BSResource_REntryCache_Clear_BSVisDB

// @f4 0x1427b8ec0
namespace ns_BSTObjectArena_ClearFront_BSVisDB {
// BSTObjectArena_ClearFront_BSVisDB: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[128];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront_BSVisDB(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront_BSVisDB(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 128)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSVisDB

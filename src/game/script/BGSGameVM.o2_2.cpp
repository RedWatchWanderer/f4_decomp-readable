// Functions of game/script/BGSGameVM in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include <new>
#include <windows.h>
#include <cstdlib>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x141383040
namespace ns_BSTCommonMessageQueue_Pop {
struct LockedCaller;
typedef bool (*Fn_141383040)(LockedCaller* self, void* arg);
struct LockedCaller { Fn_141383040* vtable; volatile long lock; bool CallLocked(void* arg); };
bool LockedCaller::CallLocked(void* arg) { for (;;) { bool got = _InterlockedCompareExchange(&lock, 1, 0) == 0; if (got) break; } _mm_mfence(); bool r = vtable[6](this, arg); _mm_mfence(); _InterlockedCompareExchange(&lock, 0, 1); return r; }
}   // namespace ns_BSTCommonMessageQueue_Pop

// @f4 0x141383090
namespace ns_BSTCommonMessageQueue_Push {
// BSTCommonMessageQueue<T>::Push(const T&): locks, forwards to the virtual
// PushInternal (slot 5) and unlocks.
class Queue
{
public:
	virtual void v00();
	virtual bool Push(const void* item);
	virtual void v10();
	virtual void v18();
	virtual void v20();
	virtual bool PushInternal(const void* item);
	bool BSTCommonMessageQueue_Push(const void* item);

	long lock;		// 0x08
};

bool Queue::BSTCommonMessageQueue_Push(const void* item)
{
	bool acquired;
	do {
		acquired = _InterlockedCompareExchange(&lock, 1, 0) == 0;
	} while (!acquired);
	_mm_mfence();
	bool result = PushInternal(item);
	_mm_mfence();
	_InterlockedCompareExchange(&lock, 0, 1);
	return result;
}
}   // namespace ns_BSTCommonMessageQueue_Push

// @f4 0x1413831f0
namespace ns_BSTSingletonImplicit_ScriptFoundCallback_QInstance {
extern const unsigned int BSTScatterTableKernel_deadbeef_107;
extern long BSTSingletonImplicit_ScriptFoundCallback_QInstance_initBarrier;
extern unsigned int BSTSingletonImplicit_ScriptFoundCallback_QInstance_local_static_guard;
extern const void* ScriptFoundCallback_vftable;
void atexit_BSTSingletonImplicit_instance_BGSGameVM();

class ScriptMap
{
public:
    ScriptMap()
        : m_size(0), m_freeCount(0), m_growThreshold(0), m_chainEnd(&BSTScatterTableKernel_deadbeef_107), m_table(0)
    {
    }

    ~ScriptMap();

    void* m_pAllocator;             // 0x00
    unsigned int m_pad08;           // 0x08
    unsigned int m_size;            // 0x0C
    unsigned int m_freeCount;       // 0x10
    unsigned int m_growThreshold;   // 0x14
    const void* m_chainEnd;         // 0x18
    void* m_pad20;                  // 0x20
    void* m_table;                  // 0x28
};

namespace
{
    struct CallbackLock : BSSpinLock
    {
        CallbackLock()
        {
            owningThread = 0;
            lockCount = 0;
        }
    };

    class ScriptFoundCallback
    {
    public:
        ScriptFoundCallback()
            : m_vftable(&ScriptFoundCallback_vftable), m_lock(CallbackLock())
        {
        }

    private:
        const void* m_vftable;      // 0x00
        CallbackLock m_lock;        // 0x08
        ScriptMap m_scripts;        // 0x10
    };
}

extern ScriptFoundCallback BSTSingletonImplicit_ScriptFoundCallback_QInstance_instance;

// src: PC_PDB_2019 0x1413831f0
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance()
    {
        long& initBarrier = BSTSingletonImplicit_ScriptFoundCallback_QInstance_initBarrier;

        long state = initBarrier;
        if (state != 2)
        {
            state = _InterlockedCompareExchange(&initBarrier, 1, 0);
            if (state == 1)
            {
                unsigned int spin = 0;
                for (;;)
                {
                    if (spin < 10000)
                    {
                        ++spin;
                        Sleep(0);
                    }
                    else
                        Sleep(1);
                    const long newState = initBarrier;
                    state = newState;
                    if (newState != 1)
                        break;
                }
            }
        }

        if ((BSTSingletonImplicit_ScriptFoundCallback_QInstance_local_static_guard & 1) == 0)
        {
            BSTSingletonImplicit_ScriptFoundCallback_QInstance_local_static_guard |= 1;
            new (&BSTSingletonImplicit_ScriptFoundCallback_QInstance_instance) T();
            atexit(atexit_BSTSingletonImplicit_instance_BGSGameVM);
        }

        if (state == 0)
        {
            _mm_mfence();
            initBarrier = 2;
        }
        return BSTSingletonImplicit_ScriptFoundCallback_QInstance_instance;
    }
};

template class BSTSingletonImplicit<ScriptFoundCallback>;
}   // namespace ns_BSTSingletonImplicit_ScriptFoundCallback_QInstance

// @f4 0x1413836c0
namespace ns_BSTScatterTableBase_Rehash_BGSGameVM {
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
void BSTScatterTableKernel_SetAt_BGSGameVM_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BGSGameVM(ScatterTable* table)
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
			BSTScatterTableKernel_SetAt_BGSGameVM_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSGameVM

// @f4 0x1413837f0
namespace ns_BSTHashMapBase_Remove_BGSGameVM {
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
void BSTScatterTableKernel_ConditionalRemoveAt_BGSGameVM(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BGSGameVM(UnkOwner* owner, uint64_t* key)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BGSGameVM(table, table->unk20, hash, key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSGameVM

// @f4 0x141383840
namespace ns_BSTScatterTableKernel_Remove_BGSGameVM {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSGameVM(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSGameVM(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameVM(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSGameVM

// @f4 0x141383860
namespace ns_BSTArray_RemoveFast_BGSGameVM {
void BSTArray_RemoveFast_BGSGameVM(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_BGSGameVM

// @f4 0x1413838c0
namespace ns_BSTObjectArena_RemoveHeadPage_BGSGameVM {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_BGSGameVM(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BGSGameVM

// @f4 0x141383940
namespace ns_BSTObjectArena_RemoveHeadPage_BGSGameVM_2 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* queue, void* page);

struct Page {
    uint8_t items[0x1010];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint8_t* headPtr;
    uint8_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage(ChunkQueue* queue, bool freePages) {
    Page* cur = queue->head;
    Page* next = cur->next;
    if (cur == queue->tail) {
        queue->tailNext = &queue->head;
        queue->headPtr = 0;
        queue->curItem = 0;
        queue->tail = 0;
    } else {
        queue->curItem = next->items;
    }
    if (freePages) {
        BSTObjectArenaScrapAlloc_Deallocate(queue, cur);
    } else {
        cur->next = queue->freeList;
        queue->freeList = queue->head;
    }
    queue->head = next;
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BGSGameVM_2

// @f4 0x1413839c0
namespace ns_BSTScatterTableBase_RemoveImpl_BGSGameVM {
struct HashMap
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameVM(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BGSGameVM(HashMap* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameVM(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSGameVM

// @f4 0x141383a10
namespace ns_BSTObjectArena_Reserve_BGSGameVM {
// A block of 32 eight-byte slots followed by the link to the next block.
struct SlotBlock
{
    uint64_t slots[32];
    SlotBlock* next;  // 0x100
};

// Grows in fixed blocks; freed blocks are kept on a list for reuse.
struct SlotAllocator
{
    uint8_t unk00[0x10];
    SlotBlock** tailLink;    // 0x10
    SlotBlock* current;      // 0x18
    SlotBlock* freeBlocks;   // 0x20
    uint64_t* cursor;        // 0x28
    SlotBlock* firstBlock;   // 0x30
    uint32_t count;          // 0x38

    uint64_t* BSTObjectArena_Reserve_BGSGameVM();
};

SlotBlock* BSTObjectArenaScrapAlloc_Allocate(SlotAllocator* allocator, size_t size);

// Hands out the next slot, starting a new (reused or freshly allocated) block when the current one is full.
uint64_t* SlotAllocator::BSTObjectArena_Reserve_BGSGameVM()
{
    if (!current || cursor == current->slots + 32)
    {
        SlotBlock* block = freeBlocks;
        if (block)
            freeBlocks = block->next;
        else
            block = BSTObjectArenaScrapAlloc_Allocate(this, sizeof(SlotBlock));
        if (block)
        {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }
        current = block;
        cursor = block->slots;
        if (!firstBlock)
            firstBlock = block;
    }
    uint64_t* slot = cursor;
    ++count;
    cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_BGSGameVM

// @f4 0x141383ab0
namespace ns_BSTScatterTableKernel_SetAt_BGSGameVM_2 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSGameVM(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSGameVM_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSGameVM(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameVM_2

// @f4 0x141383c00
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BSScript_ErrorLogger {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSGameVM(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSGameVM(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_BSScript_ErrorLogger(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSGameVM(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BGSGameVM(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BSScript_ErrorLogger

// @f4 0x141383cc0
namespace ns_BaseCallbackAdapter_StartMultiDispatch {
struct SpinLockGuard {
    explicit SpinLockGuard(BSSpinLock* spinLock) : target(spinLock) { target->Lock(); }
    ~SpinLockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};


void BaseCallbackAdapter_StartMultiDispatch(int64_t argument1)
{
  uint32_t *value1;

  value1 = (uint32_t *)(argument1 + 0x10);
  SpinLockGuard guard((BSSpinLock *)(value1));
  *(int *)(argument1 + 0x18) = *(int *)(argument1 + 0x18) + 1;

  return;
}
}   // namespace ns_BaseCallbackAdapter_StartMultiDispatch

// @f4 0x141383e10
namespace ns_ScriptFoundCallback_SwapScriptSet {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Data
{
    uint32_t pad00;
    uint32_t a;                 // 0x04
    uint32_t b;                 // 0x08
    uint32_t c;                 // 0x0c
    uint64_t d;                 // 0x10
    uint64_t pad18;
    uint64_t e;                 // 0x20
};

struct Other
{
    uint64_t pad00;
    Data data;        // 0x08
};

template <class T>
static inline void Swap(T& x, T& y)
{
    T tmp = y;
    y = x;
    x = tmp;
}

struct Owner
{
    uint64_t pad00;
    BSSpinLock lock;            // 0x08
    char pad10[0x18 - 0x10];
    Data data;        // 0x18

    void ScriptFoundCallback_SwapScriptSet(Other* other);
};

void Owner::ScriptFoundCallback_SwapScriptSet(Other* other)
{
    BSAutoLock guard(&lock);
    Data* o = other ? &other->data : 0;
    Swap(data.a, o->a);
    Swap(data.b, o->b);
    Swap(data.c, o->c);
    Swap(data.d, o->d);
    Swap(data.e, o->e);
}
}   // namespace ns_ScriptFoundCallback_SwapScriptSet

// @f4 0x141383ef0
namespace ns_BSTCommonMessageQueue_TryPop {
namespace GameScript {
class DelayFunctor;
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T>
class BSTMessageQueue {
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& aMessage) = 0;
    virtual bool TryPush(const T& aMessage) = 0;
    virtual bool Pop(T& aMessage) = 0;
    virtual bool TryPop(T& aMessage) = 0;
};

template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T> {
public:
    virtual bool Push(const T& aMessage);
    virtual bool TryPush(const T& aMessage);
    virtual bool Pop(T& aMessage);
    virtual bool TryPop(T& aMessage);
    virtual bool DoTryPush(const T& aMessage) = 0;
    virtual bool DoTryPop(T& aMessage) = 0;

    uint32_t uiLock;
};

// src: PC_PDB_2019 0x141383ef0
template <class T>
bool BSTCommonMessageQueue<T>::TryPop(T& aMessage)
{
    bool result = false;
    bool acquired = _InterlockedCompareExchange((long*)&uiLock, 1, 0) == 0;
    if (acquired) {
        _mm_mfence();
        result = DoTryPop(aMessage);
        _mm_mfence();
        _InterlockedCompareExchange((long*)&uiLock, 0, 1);
    }
    return result;
}

template bool BSTCommonMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> >::TryPop(
    BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>& aMessage);
}   // namespace ns_BSTCommonMessageQueue_TryPop

// @f4 0x141383f50
namespace ns_BSTCommonMessageQueue_TryPush {
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* pPtr;
};

namespace GameScript {
class DelayFunctor;
}

template <class T>
class BSTMessageQueue {
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& aMessage) = 0;
    virtual bool TryPush(const T& aMessage) = 0;
    virtual bool Pop(T& aMessage) = 0;
    virtual bool TryPop(T& aMessage) = 0;
};

template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T> {
public:
    virtual bool TryPush(const T& aMessage);

protected:
    virtual bool PushImpl(const T& aMessage);

private:
    bool TryLock() {
        const bool acquired = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiLock), 1, 0) == 0;
        if (acquired) {
            _mm_mfence();
        }
        return acquired;
    }

    void Unlock() {
        _mm_mfence();
        _InterlockedCompareExchange(reinterpret_cast<long*>(&uiLock), 0, 1);
    }

    unsigned int uiLock;
};

typedef BSTSmartPointer<GameScript::DelayFunctor> DelayFunctorPtr;

// src: PC_PDB_2019 0x141383f50
template <>
bool BSTCommonMessageQueue<DelayFunctorPtr>::TryPush(const DelayFunctorPtr& aMessage) {
    bool pushed = false;
    if (TryLock()) {
        pushed = PushImpl(aMessage);
        Unlock();
    }
    return pushed;
}
}   // namespace ns_BSTCommonMessageQueue_TryPush

// @f4 0x141383fc0
namespace ns_GameScript_ObjectBindPolicy_WriteExtraInfo {
// Does nothing (an empty override or callback).
void GameScript_ObjectBindPolicy_WriteExtraInfo()
{
}
}   // namespace ns_GameScript_ObjectBindPolicy_WriteExtraInfo

// @f4 0x141383fd0
namespace ns_std_Func_impl_Copy_BGSGameVM {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_121;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_6d02d13e57cb3dd99fefd56472403b09>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_6d02d13e_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_121;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameVM

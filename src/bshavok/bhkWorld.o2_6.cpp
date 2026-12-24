// Functions of bshavok/bhkWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <windows.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141d7c210
namespace ns_BSTScatterTableBase_Rehash_bhkWorld {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_bhkWorld
{
    unsigned __int64 key;
    Entry_BSTScatterTableBase_Rehash_bhkWorld* next;
};

struct Table_BSTScatterTableBase_Rehash_bhkWorld
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_bhkWorld* entries;
};

void BSTScatterTableKernel_SetAt_bhkWorld(Table_BSTScatterTableBase_Rehash_bhkWorld* table, Entry_BSTScatterTableBase_Rehash_bhkWorld* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_bhkWorld* source);

void BSTScatterTableBase_Rehash_bhkWorld(Table_BSTScatterTableBase_Rehash_bhkWorld* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_bhkWorld* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_bhkWorld* entries = (Entry_BSTScatterTableBase_Rehash_bhkWorld*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_bhkWorld), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_bhkWorld* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_bhkWorld(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_bhkWorld

// @f4 0x141d7c320
namespace ns_BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_Remove {
void BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace ns_BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_Remove

// @f4 0x141d7c380
namespace ns_BSTScatterTableKernel_SetAt_bhkWorld {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_bhkWorld(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_bhkWorld

// @f4 0x141d7c520
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_hknpBSWorld_hknpBSWorld {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table as far as this function needs it: the key and the next entry of the chain.
struct ScatterEntry
{
	unsigned __int64 m_key;           // 00
	ScatterEntry* m_next;   // 08
};

// A scatter (open hash) table keyed by an eight-byte value, its entries at +0x20.
struct ScatterTable
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry* m_entries;     // 20

	// Places the key in the entries: 0 when the table is full (the table is grown and the call repeated), 1 when
	// inserted, otherwise already present. The value and the flag are not read by this table kind.
	int BSTScatterTableKernel_SetAtIfNotPresent_bhkWorld(ScatterEntry* a_entries, unsigned int a_hash, const unsigned __int64& a_key,
		void* a_value, bool* a_inserted);
	void BSTScatterTableBase_Rehash_bhkWorld();  // grows the table

	bool BSTScatterTableBase_SetAtIfNotPresentImpl_hknpBSWorld_hknpBSWorld(const unsigned __int64& a_key, void* a_value);
};

// The key's CRC-32 hash.
inline unsigned int HashKey(const unsigned __int64& a_key)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, a_key, 0);
	return hash;
}

// Inserts the key with its value, growing the table while it is full; true when the key was new.
bool ScatterTable::BSTScatterTableBase_SetAtIfNotPresentImpl_hknpBSWorld_hknpBSWorld(const unsigned __int64& a_key, void* a_value)
{
	unsigned int hash = HashKey(a_key);
	bool inserted;
	int result;
	while ((result = BSTScatterTableKernel_SetAtIfNotPresent_bhkWorld(m_entries, hash, a_key, a_value, &inserted)) == 0)
		BSTScatterTableBase_Rehash_bhkWorld();
	return result == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_hknpBSWorld_hknpBSWorld

// @f4 0x141d7c620
namespace ns_BSTArray_SetSize_bhkWorld {
class Owner {
public:
    ~Owner();
    uint8_t body[0xa8];
};

struct OwnerArray_BSTArray_SetSize_bhkWorld {
    BSTArrayHeapAllocator allocator;    // +0x00 data, +0x08 capacity
    BSTArrayBase count;                 // +0x10
};

bool BSTArrayHeapAllocator_Allocate(OwnerArray_BSTArray_SetSize_bhkWorld* array, uint32_t newSize, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(OwnerArray_BSTArray_SetSize_bhkWorld* array, uint32_t newSize, uint32_t oldSize, uint32_t front, uint32_t shift, uint32_t itemSize);
void BSTArray_ConstructDefaultItems_bhkWorld(OwnerArray_BSTArray_SetSize_bhkWorld* array, uint32_t first, uint32_t count);
void BSTArray_DestructItems_bhkWorld_4(OwnerArray_BSTArray_SetSize_bhkWorld* array, uint32_t first, uint32_t count);

bool BSTArray_SetSize_bhkWorld(OwnerArray_BSTArray_SetSize_bhkWorld* array, uint32_t newSize)
{
    bool ok = true;
    if (newSize == 0) {
        Owner* e = static_cast<Owner*>(array->allocator.data);
        if (e) {
            uint32_t count = array->count.size;
            if (count) {
                size_t n = count;
                do {
                    e->~Owner();
                    ++e;
                    --n;
                } while (n);
            }
            array->count.size = 0;
        }
    } else {
        uint32_t size = array->count.size;
        if (newSize == size) {
            ok = true;
        } else {
            uint32_t capacity = array->allocator.capacity;
            if (newSize > capacity) {
                if (capacity == 0)
                    ok = BSTArrayHeapAllocator_Allocate(array, newSize, 0xa8);
                else
                    ok = BSTArrayHeapAllocator_Reallocate(array, newSize, size, 0, 0, 0xa8);
                if (ok)
                    BSTArray_ConstructDefaultItems_bhkWorld(array, array->count.size, newSize - array->count.size);
            } else if (newSize < size) {
                BSTArray_DestructItems_bhkWorld_4(array, newSize, size - newSize);
            } else {
                BSTArray_ConstructDefaultItems_bhkWorld(array, array->count.size, newSize - array->count.size);
            }
        }
    }
    if (ok)
        array->count.size = newSize;
    return ok;
}
}   // namespace ns_BSTArray_SetSize_bhkWorld

// @f4 0x141d7c710
namespace ns_BSTArray_SetSize_bhkWorld_2 {
struct Array {
    void* data; unsigned int capacity; char pad[4]; unsigned int size;
    bool BSTArrayHeapAllocator_Allocate(unsigned int count, unsigned int itemSize);
    bool BSTArrayHeapAllocator_Reallocate(unsigned int count, unsigned int oldSize, unsigned int a, unsigned int b, unsigned int itemSize);
    void BSTArray_ConstructDefaultItems_bhkWorld_2(unsigned int start, unsigned int count);
    void BSTArray_DestructItems_bhkWorld_5(unsigned int start, unsigned int count);
    bool BSTArray_SetSize_bhkWorld_2(unsigned int newSize);
};
bool Array::BSTArray_SetSize_bhkWorld_2(unsigned int newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (data) {
            BSTArray_DestructItems_bhkWorld_5(newSize, size);
            size = newSize;
        }
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) ok = BSTArrayHeapAllocator_Allocate(newSize, 0x18);
        else ok = BSTArrayHeapAllocator_Reallocate(newSize, size, 0, 0, 0x18);
        if (!ok) goto done;
        BSTArray_ConstructDefaultItems_bhkWorld_2(size, newSize - size);
    } else if (newSize < size) {
        BSTArray_DestructItems_bhkWorld_5(newSize, size - newSize);
    } else {
        BSTArray_ConstructDefaultItems_bhkWorld_2(size, newSize - size);
    }
    size = newSize;
done:
    return ok;
}
}   // namespace ns_BSTArray_SetSize_bhkWorld_2

// @f4 0x141d7c7d0
namespace ns_BSTArray_SetSize_bhkWorld_3 {
extern "C" {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool BSScrapArrayAllocator_Allocate(void* alloc, uint32_t count, uint32_t itemSize);
bool BSScrapArrayAllocator_Reallocate(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool BSTSmallArrayHeapAllocatorCore_Allocate(void* alloc, uint32_t count, uint32_t itemSize, uint32_t localSize);
bool BSTSmallArrayHeapAllocatorCore_Reallocate(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* alloc);
void BSTArrayBase_dtor(void* base);
void operator_delete_array(void* ptr);
}

extern "C" void BSTArray_DestructItems_bhkWorld_6(void* arr, uint32_t startIndex, uint32_t count);

class HeapAlloc : public BSTArrayHeapAllocator {
public:
    void* GetData() { return data; }
    uint32_t GetCapacity() const { return capacity; }
    bool Allocate(uint32_t count, uint32_t itemSize) {
        return BSTArrayHeapAllocator_Allocate(this, count, itemSize);
    }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) {
        return BSTArrayHeapAllocator_Reallocate(this, minCount, frontCount, shiftCount, backCount, itemSize);
    }
};


struct hkRefObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void removeReferenceLockUnchecked();
    union {
        struct {
            uint16_t memSizeAndFlags;
            uint16_t refCount;
        };
        long memSizeAndRefCount;
    };
    void removeReference() {
        if (refCount != 0) {
            long cur, next;
            do {
                cur = memSizeAndRefCount;
                next = (cur & ~0xffff) | ((cur - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, next, cur) != cur);
            if ((next & 0xffff) == 0) {
                removeReferenceLockUnchecked();
            }
        }
    }
};

struct Elem {
    hkRefObj* ptr;
    Elem() : ptr(0) {}
    ~Elem() {
        if (ptr) {
            ptr->removeReference();
        }
        ptr = 0;
    }
};

class BSTArraySetSize : public HeapAlloc, public BSTArrayBase {
public:

    void ConstructDefaultItemsInline(uint32_t startIndex, uint32_t count) {
        Elem* p = static_cast<Elem*>(GetData()) + startIndex;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) Elem();
            ++p;
        }
    }
    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 0x141d7c7d0
bool BSTArraySetSize::SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (GetData()) {
            Elem* p = static_cast<Elem*>(GetData());
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                p->~Elem();
                ++p;
            }
            size = 0;
        }
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > GetCapacity()) {
        if (GetCapacity() == 0) {
            ok = Allocate(newSize, sizeof(Elem));
        } else {
            ok = Reallocate(newSize, size, 0, 0, sizeof(Elem));
        }
        if (ok) {
            ConstructDefaultItemsInline(size, newSize - size);
        }
    } else if (newSize < size) {
        BSTArray_DestructItems_bhkWorld_6(this, newSize, size - newSize);
    } else {
        ConstructDefaultItemsInline(size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_SetSize_bhkWorld_3

// @f4 0x141d7c960
namespace ns_bhkTaskSchedule_SetupThreads {
struct SemaphoreData
{
    uint8_t unknown000[0x24];
    uint32_t count;
    uint32_t releaseCount;
};

extern HANDLE bhkTaskSchedule_TasksAvailSema;

void bhkTaskSchedule_SetupThreads(SemaphoreData* object, uint32_t value)
{
    object->count = value;
    if (value == 0)
        return;
    while (WaitForSingleObject(bhkTaskSchedule_TasksAvailSema, 0) != 0x102)
        ;
    ReleaseSemaphore(bhkTaskSchedule_TasksAvailSema, object->releaseCount, NULL);
}
}   // namespace ns_bhkTaskSchedule_SetupThreads

// @f4 0x141d7c9c0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_TryAdd {
// src: PC_PDB_2019 0x141d7c9c0
namespace hkBlockStreamBase { struct Block { char data[0x1000]; }; }

namespace BSTLocklessQueue {

template <class T, unsigned int N, unsigned int F> class PtrMultiProdCons
{
public:
    T* m_apData[N];                    // +0x0000
    char pad8000[0x80];
    volatile long m_uiHead;            // +0x8000 + 0x80
    char pad04[0x7c];
    volatile long m_uiCommit;          // +0x8100
    char pad84[0x7c];
    volatile long m_uiTail;            // +0x8180
    char pad184[0x7c];
    bool TryAdd(T* apElement);
};

template <>
bool PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0>::TryAdd(hkBlockStreamBase::Block* apElement)
{
    unsigned int uiTail = m_uiTail;
    unsigned int uiNext = uiTail + 1;
    while (((m_uiHead ^ uiNext) & 0xfff) != 0)
    {
        if ((unsigned int)_InterlockedCompareExchange(&m_uiTail, uiNext, uiTail) == uiTail)
        {
            m_apData[uiTail & 0xfff] = apElement;
            unsigned int uiCommit = m_uiCommit;
            while (m_apData[uiCommit & 0xfff])
            {
                if (m_uiCommit == m_uiTail)
                    break;
                if ((unsigned int)_InterlockedCompareExchange(&m_uiCommit, uiCommit + 1, uiCommit) != uiCommit)
                    break;
                uiCommit = m_uiCommit;
            }
            return true;
        }
        uiTail = m_uiTail;
        uiNext = uiTail + 1;
    }
    return false;
}

}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_TryAdd

// @f4 0x141d7ca70
namespace ns_bhkMultithreadedSystem_WaitJobsComplete {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);

struct Thread {
    char unk00[0x38];
    void* handle;  // 38
};

// src: Windows import (WaitForSingleObjectEx); waits forever on the handle, not alertable. Name unknown.
unsigned long bhkMultithreadedSystem_WaitJobsComplete(const Thread* thread)
{
    return WaitForSingleObjectEx(thread->handle, 0xffffffff, 0);
}
}   // namespace ns_bhkMultithreadedSystem_WaitJobsComplete

// @f4 0x141d7ca90
namespace ns_hkArrayBase_hknpCharacterProxy_ObjectInteraction_clearAndDeallocate {
struct Element { unsigned int values[12]; };
struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hknpCharacterProxy_ObjectInteraction_clearAndDeallocate(Allocator& allocator);
};

// src: New Vegas Havok array release reference.
void Array::hkArrayBase_hknpCharacterProxy_ObjectInteraction_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hknpCharacterProxy_ObjectInteraction_clearAndDeallocate

// @f4 0x141d7cae0
namespace ns_hkArrayBase_hclFullClothJob_clearAndDeallocate {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hclFullClothJob_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hclFullClothJob_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclFullClothJob_clearAndDeallocate

// @f4 0x141d7cb40
namespace ns_hkSignal1_hknpBodyQualityId_fire {
struct Arg { uint8_t v; };

struct SignalSlot {
    union {
        uintptr_t next;
        uint8_t flags;
    };

    virtual ~SignalSlot() {}
    virtual void pad1() = 0;
    virtual void Call(Arg arg) = 0;
};

struct Signal {
    uintptr_t slots;

    void Fire(Arg arg);
};

// Fires a Havok signal, invoking active slots and unlinking/deleting marked ones.
// src: PC_PDB_2019 0x141d7cb40
void Signal::Fire(Arg arg) {
    slots &= ~2ull;
    slots |= 1ull;
    uintptr_t* prev = &slots;
    SignalSlot* cur = reinterpret_cast<SignalSlot*>(slots & ~3ull);
    while (cur) {
        SignalSlot* next = reinterpret_cast<SignalSlot*>(cur->next & ~3ull);
        if (cur->flags & 3) {
            delete cur;
            *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
        } else {
            cur->Call(arg);
            if (cur->flags & 3) {
                delete cur;
                *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
            } else {
                prev = &cur->next;
            }
        }
        cur = next;
    }
    slots &= ~3ull;
}
}   // namespace ns_hkSignal1_hknpBodyQualityId_fire

// @f4 0x141d7cc00
namespace ns_hkArrayBase_hclFullClothJob_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hclFullClothJob_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hclFullClothJob_reserve

// @f4 0x142af73f0
namespace ns_init_bhkTaskSchedule_TaskArrayLock {
extern unsigned char bhkTaskSchedule_TaskArrayLock[];
extern unsigned char atexit_bhkTaskSchedule_TaskArrayLock[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_atonexit(void (*)());

void init_bhkTaskSchedule_TaskArrayLock()
{
    InitializeCriticalSection(&bhkTaskSchedule_TaskArrayLock);
    atexit_atonexit((void (*)())&atexit_bhkTaskSchedule_TaskArrayLock);
}
}   // namespace ns_init_bhkTaskSchedule_TaskArrayLock

// @f4 0x142af7420
namespace ns_init_bhkTaskSchedule_TasksAvailSema {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.


int atexit_atonexit(void* destructor);

extern unsigned char atexit_bhkTaskSchedule_TasksAvailSema[];
extern HANDLE bhkTaskSchedule_TasksAvailSema;

void init_bhkTaskSchedule_TasksAvailSema()
{
    bhkTaskSchedule_TasksAvailSema = CreateSemaphoreA(NULL, 0, 0x40000000, NULL);
    atexit_atonexit(atexit_bhkTaskSchedule_TasksAvailSema);
}
}   // namespace ns_init_bhkTaskSchedule_TasksAvailSema

// @f4 0x142af7450
namespace ns_init_bhkWorld_WindActionPoolA {
extern unsigned char bhkWorld_WindActionPoolA[];
extern unsigned char bhkWorld_WindActionPoolA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_bhkWorld_WindActionPoolA();

void init_bhkWorld_WindActionPoolA()
{
    BSTArrayHeapAllocator_ctor(bhkWorld_WindActionPoolA);
    BSTArrayBase_ctor(bhkWorld_WindActionPoolA_iSize);
    atexit_atonexit(atexit_bhkWorld_WindActionPoolA);
}
}   // namespace ns_init_bhkWorld_WindActionPoolA

// @f4 0x142af7480
namespace ns_init_bhkWorld_bFindContactPointsOnAddS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bhkWorld_bFindContactPointsOnAddS;   // INISetting "bFindContactPointsOnAdd:HAVOK"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bhkWorld_bFindContactPointsOnAddS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bFindContactPointsOnAdd:HAVOK": registers it with the INISettingCollection.
// src: STRING "bFindContactPointsOnAdd:HAVOK" (the key of the setting at bhkWorld_bFindContactPointsOnAddS)
void InitINISetting_bFindContactPointsOnAdd_HAVOK()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bhkWorld_bFindContactPointsOnAddS);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bhkWorld_bFindContactPointsOnAddS);
}
}   // namespace ns_init_bhkWorld_bFindContactPointsOnAddS

// @f4 0x142af74e0
namespace ns_init_bhkWorld_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration bhkWorld_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the bhkWorld type by name.  src: STRING "bhkWorld"
void init_bhkWorld_ms_RTTI()
{
    NiRTTI_ctor(&bhkWorld_ms_RTTI, "bhkWorld", &NiObject_ms_RTTI);
}
}   // namespace ns_init_bhkWorld_ms_RTTI

// @f4 0x142af7500
namespace ns_init_BSClothJobs_ClothJobA {
void atexit_BSClothJobs_ClothJobA();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSClothJobs_ClothJobA()
{
    atexit_atonexit(atexit_BSClothJobs_ClothJobA);
}
}   // namespace ns_init_BSClothJobs_ClothJobA

// @f4 0x142af7510
namespace ns_init_DeferredPhysicsWorld_CommandA {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
int atexit_atonexit(void (*function)());
void atexit_DeferredPhysicsWorld_CommandA();

extern BSTArrayHeapAllocator DeferredPhysicsWorld_CommandA;
extern BSTArrayBase DeferredPhysicsWorld_CommandA_iSize;

// Constructs the global array at startup and registers its destructor.
void init_DeferredPhysicsWorld_CommandA()
{
    BSTArrayHeapAllocator_ctor(&DeferredPhysicsWorld_CommandA);
    BSTArrayBase_ctor(&DeferredPhysicsWorld_CommandA_iSize);
    atexit_atonexit(atexit_DeferredPhysicsWorld_CommandA);
}
}   // namespace ns_init_DeferredPhysicsWorld_CommandA

// @f4 0x142af7540
namespace ns_init_TheadLocalColObjDeferredReleaseA {
extern unsigned char TheadLocalColObjDeferredReleaseA_2[];
extern unsigned char TheadLocalColObjDeferredReleaseA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_TheadLocalColObjDeferredReleaseA();

void init_TheadLocalColObjDeferredReleaseA()
{
    BSTArrayHeapAllocator_ctor(TheadLocalColObjDeferredReleaseA_2);
    BSTArrayBase_ctor(TheadLocalColObjDeferredReleaseA_iSize);
    atexit_atonexit(atexit_TheadLocalColObjDeferredReleaseA);
}
}   // namespace ns_init_TheadLocalColObjDeferredReleaseA

// @f4 0x142af7570
namespace ns_init_DeferredPhysicsWorld_ThreadRegisterationLock {
extern uint32_t DeferredPhysicsWorld_ThreadRegisterationLock_uiLockCount;

void init_DeferredPhysicsWorld_ThreadRegisterationLock()
{
    DeferredPhysicsWorld_ThreadRegisterationLock_uiLockCount = 0;
}
}   // namespace ns_init_DeferredPhysicsWorld_ThreadRegisterationLock

// @f4 0x142af7580
namespace ns_init_bDebugMultithreaded {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bDebugMultithreaded_2;   // INISetting "bDebugMultithreaded:HAVOK"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bDebugMultithreaded();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDebugMultithreaded:HAVOK": registers it with the INISettingCollection.
// src: STRING "bDebugMultithreaded:HAVOK" (the key of the setting at bDebugMultithreaded_2)
void InitINISetting_bDebugMultithreaded_HAVOK()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bDebugMultithreaded_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bDebugMultithreaded);
}
}   // namespace ns_init_bDebugMultithreaded

// @f4 0x142af75e0
namespace ns_init_bEnableContactCaching {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bEnableContactCaching_2;   // INISetting "bEnableContactCaching:HAVOK"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bEnableContactCaching();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bEnableContactCaching:HAVOK": registers it with the INISettingCollection.
// src: STRING "bEnableContactCaching:HAVOK" (the key of the setting at bEnableContactCaching_2)
void InitINISetting_bEnableContactCaching_HAVOK()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bEnableContactCaching_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bEnableContactCaching);
}
}   // namespace ns_init_bEnableContactCaching

// @f4 0x142af7640
namespace ns_init_bEnableThreadSafetyChecks {
extern unsigned tls_index;                        // _tls_index
extern unsigned __int64 SettingT_INISettingCollection_pCollection;                // game-settings collection pointer
extern unsigned char bEnableThreadSafetyChecks_2[];                 // bEnableThreadSafetyChecks setting
extern "C" __declspec(thread) int etMemContextS_2;      // dynamic-initialization guard

void SettingT_INISettingCollection_InitCollection();                    // initialize the game-settings collection
__int64 atexit_atonexit(__int64);          // register an atexit callback
void atexit_bEnableThreadSafetyChecks();                    // atexit destructor for the setting

typedef void (*AddSettingFn)(void* collection, void* setting);

// Registers the thread-safety-checks setting with the game-settings collection. // src: PDB 1.10.155
__int64 init_bEnableThreadSafetyChecks()
{
    int savedGuard = etMemContextS_2;
    etMemContextS_2 = 99;

    SettingT_INISettingCollection_InitCollection();

    void* collection = (void*)SettingT_INISettingCollection_pCollection;
    AddSettingFn* vtable = *(AddSettingFn**)collection;
    vtable[1](collection, bEnableThreadSafetyChecks_2);

    etMemContextS_2 = savedGuard;

    return atexit_atonexit((__int64)atexit_bEnableThreadSafetyChecks);
}
}   // namespace ns_init_bEnableThreadSafetyChecks

// @f4 0x142af76a0
namespace ns_init_bUseWorldLockS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bUseWorldLockS;   // INISetting "bUseWorldLock:HAVOK"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bUseWorldLockS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseWorldLock:HAVOK": registers it with the INISettingCollection.
// src: STRING "bUseWorldLock:HAVOK" (the key of the setting at bUseWorldLockS)
void InitINISetting_bUseWorldLock_HAVOK()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bUseWorldLockS);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bUseWorldLockS);
}
}   // namespace ns_init_bUseWorldLockS

// @f4 0x142af7700
namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkWorld {
extern float fHk2BSScaleSC_bhkWorld;
extern float fBS2HkScaleSC_bhkWorld;

void init_bhkConvert_fBS2HkScaleSC_bhkWorld()
{
    fBS2HkScaleSC_bhkWorld = 1.0f / fHk2BSScaleSC_bhkWorld;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkWorld

// @f4 0x142af7870
namespace ns_init_spBodyQualityLibrary {
void atexit_spBodyQualityLibrary();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_spBodyQualityLibrary()
{
    atexit_atonexit(atexit_spBodyQualityLibrary);
}
}   // namespace ns_init_spBodyQualityLibrary

// @f4 0x142af7880
namespace ns_init_BSClothJobs_uNumSimSettleSteps {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSClothJobs_uNumSimSettleSteps;   // INISetting "uNumSimSettleSteps:Cloth"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSClothJobs_uNumSimSettleSteps();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uNumSimSettleSteps:Cloth": registers it with the INISettingCollection.
// src: STRING "uNumSimSettleSteps:Cloth" (the key of the setting at BSClothJobs_uNumSimSettleSteps)
void InitINISetting_uNumSimSettleSteps_Cloth()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSClothJobs_uNumSimSettleSteps);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_BSClothJobs_uNumSimSettleSteps);
}
}   // namespace ns_init_BSClothJobs_uNumSimSettleSteps

// @f4 0x142af78e0
namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkWorld {
extern float fBS2HkScaleSC_bhkWorld;
extern float vBS2HkScaleSC_bhkWorld;
extern float vBS2HkScaleSC_m128_f32_1_bhkWorld;
extern float vBS2HkScaleSC_m128_f32_2_bhkWorld;

void init_bhkConvert_vBS2HkScaleSC_bhkWorld()
{
	vBS2HkScaleSC_bhkWorld = fBS2HkScaleSC_bhkWorld;
	vBS2HkScaleSC_m128_f32_1_bhkWorld = fBS2HkScaleSC_bhkWorld;
	vBS2HkScaleSC_m128_f32_2_bhkWorld = fBS2HkScaleSC_bhkWorld;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkWorld

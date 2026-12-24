// Functions of bscore/MemoryManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <stdlib.h>
#include <cctype>
#include <ctype.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141b0f230
namespace ns_MemoryManager_Reallocate_void_u_int64_u_int_bool {
class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);
    size_t Size(const void* memory) const;

protected:
    void* Reallocate(void* memory, size_t size, uint32_t alignment, bool aligned);
};

// src: PC_PDB_2019 0x141b0f230
void* MemoryManager::Reallocate(void* memory, size_t size, uint32_t alignment, bool aligned)
{
    void* newMemory = 0;
    if (size) {
        newMemory = Allocate(size, alignment, aligned);
        if (memory) {
            if (newMemory) {
                size_t oldSize = Size(memory);
                memcpy_s(newMemory, size, memory, oldSize < size ? oldSize : size);
            }
            Deallocate(memory, aligned);
        }
    }
    return newMemory;
}
}   // namespace ns_MemoryManager_Reallocate_void_u_int64_u_int_bool

// @f4 0x141b0f2e0
namespace ns_MemoryManager_Deallocate_void_bool {
// src: PC_PDB_2019 0x141b0f2e0
// MemoryManager layout from the PC development-build symbols (fields used here).
class MemoryManager {
    bool bInitialized;                    // 0x000
    unsigned char pad01[0x27];            // 0x001
    void* pAllowOtherContextAllocs;       // 0x028
    unsigned char pad30[0x400];           // 0x030
    void* pSmallBlockAllocator;           // 0x430
    void* pCompactingStore;               // 0x438

protected:
    void Deallocate(void* apMem, bool abAlignmentRequired);
};

struct AllocRange {
    uint64_t unk00;
    uint64_t unk08;
    uintptr_t low;
    uintptr_t unk18;
    uintptr_t high;
};

struct HeapInterface {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void release(void** out) = 0;
};

extern "C" {
extern uint64_t pZeroAddress_2;
extern void (*imp_free)(void* ptr);
extern void (*imp_aligned_free)(void* ptr);
void CompactingStore_Store_DeallocatePinned(AllocRange* allocator, uint32_t first, uint32_t second, void* ptr);
bool BSSmallBlockAllocator_QBlockInStore(void* sub);
HeapInterface* MemoryManager_GetHeapForPointer(MemoryManager* manager, void* ptr);
}

static inline void releasePointer(void* ptr, bool aligned)
{
    if (aligned)
        imp_aligned_free(ptr);
    else
        imp_free(ptr);
}

void MemoryManager::Deallocate(void* apMem, bool abAlignmentRequired)
{
    if (apMem == 0)
        return;

    if (bInitialized == 0) {
        releasePointer(apMem, abAlignmentRequired);
        return;
    }

    AllocRange* allocator = (AllocRange*)pCompactingStore;
    if (allocator != 0 && (uintptr_t)apMem >= allocator->low && (uintptr_t)apMem <= allocator->high) {
        CompactingStore_Store_DeallocatePinned(allocator, 0, 0, apMem);
        return;
    }

    if (pAllowOtherContextAllocs == 0) {
        releasePointer(apMem, abAlignmentRequired);
        return;
    }

    if (pSmallBlockAllocator != 0) {
        if (BSSmallBlockAllocator_QBlockInStore(pSmallBlockAllocator)) {
            ((HeapInterface*)pSmallBlockAllocator)->release(&apMem);
            return;
        }
    }

    HeapInterface* other = MemoryManager_GetHeapForPointer(this, apMem);
    if (other != 0) {
        other->release(&apMem);
        return;
    }

    bool bZero = (uintptr_t)apMem == (pZeroAddress_2 ^ 0x10);
    bZero |= (uintptr_t)apMem == pZeroAddress_2;
    if (bZero)
        return;

    releasePointer(apMem, abAlignmentRequired);
}
}   // namespace ns_MemoryManager_Deallocate_void_bool

// @f4 0x141b0f450
namespace ns_MemoryManager_UpdateInitState {
extern __declspec(thread) uint32_t uiisInitingThread;
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

void MemoryManager_ctor(void* object);

// One-time initialization guarded by state (0 = not started, 1 = running, 2 = done).
void MemoryManager_UpdateInitState(void* object, volatile long* state)
{
    if (uiisInitingThread == 0)
    {
        if (_InterlockedCompareExchange(state, 1, 0) == 0)
        {
            uiisInitingThread = 1;
            if (object)
                MemoryManager_ctor(object);
            _mm_mfence();
            *state = 2;
        }
        else
        {
            uint32_t spin = 0;
            while (*state == 1)
            {
                if (spin < 10000)
                {
                    ++spin;
                    Sleep(0);
                }
                else
                    Sleep(1);
            }
        }
    }
}
}   // namespace ns_MemoryManager_UpdateInitState

// @f4 0x141b0f500
namespace ns_IMemoryManagerFile_dtor {
// The destructor of IMemoryManagerFile: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class IMemoryManagerFile {
public:
    virtual ~IMemoryManagerFile();
};

IMemoryManagerFile::~IMemoryManagerFile()
{
}
}   // namespace ns_IMemoryManagerFile_dtor

// @f4 0x141b0f520
namespace ns_IMemoryManagerFileFactory_dtor {
struct Object;

struct Object
{
	void** pVtable;
};

extern unsigned __int64 BSTSingletonExplicit_IMemoryManagerFileFactory_QinstancePtr_pInstanceS;
extern void* IMemoryManagerFileFactory_vftable[];

void IMemoryManagerFileFactory_dtor(Object* apThis)
{
	apThis->pVtable = IMemoryManagerFileFactory_vftable;
	BSTSingletonExplicit_IMemoryManagerFileFactory_QinstancePtr_pInstanceS = 0;
}
}   // namespace ns_IMemoryManagerFileFactory_dtor

// @f4 0x141b0f540
namespace ns_SetupZeroReturns {
extern char zeroReturns;
extern void* pZeroAddress_2;

// src: reasoned; points the global at its default block. Name unknown.
void SetupZeroReturns()
{
    pZeroAddress_2 = &zeroReturns;
}
}   // namespace ns_SetupZeroReturns

// @f4 0x141b0f560
namespace ns_AllocZero {
extern uint64_t pZeroAddress_2;

// Toggle bit 4 of the flags; returns the old flags.
uint64_t AllocZero()
{
    uint64_t flags = pZeroAddress_2;
    pZeroAddress_2 ^= 0x10;
    return flags;
}
}   // namespace ns_AllocZero

// @f4 0x141b0f580
namespace ns_IsZeroAlloc {
extern void* pZeroAddress_2;

// src: reasoned; 1 when the pointer is the global block or its bit-4 twin. Name unknown.
int IsZeroAlloc(void* block)
{
    return (block == (void*)((unsigned long long)pZeroAddress_2 ^ 0x10)) | (block == pZeroAddress_2);
}
}   // namespace ns_IsZeroAlloc

// @f4 0x141b0f5b0
namespace ns_BSAtomicCompareExchange_MemoryManager_ThreadScrapHeap_MemoryManager {
// Atomically replaces the value when it equals the expected one; returns the previous value.
int64_t BSAtomicCompareExchange_MemoryManager_ThreadScrapHeap_MemoryManager(volatile int64_t* value, int64_t expected, int64_t replacement)
{
    return _InterlockedCompareExchange64(value, replacement, expected);
}
}   // namespace ns_BSAtomicCompareExchange_MemoryManager_ThreadScrapHeap_MemoryManager

// @f4 0x141b0f5c0
namespace ns_BSAtomicCompareExchange_MemoryManager_ThreadScrapHeap_MemoryManager_2 {
// Atomically replaces the value when it equals the expected one; returns the previous value.
int64_t BSAtomicCompareExchange_MemoryManager_ThreadScrapHeap_MemoryManager_2(volatile int64_t* value, int64_t expected, int64_t replacement)
{
    return _InterlockedCompareExchange64(value, replacement, expected);
}
}   // namespace ns_BSAtomicCompareExchange_MemoryManager_ThreadScrapHeap_MemoryManager_2

// @f4 0x141b0f5d0
namespace ns_BSTArray_ConstructItems_u_int_u_int_BSTEventSink_MemoryManagement_PMPEvent {
// Fills count consecutive pointer slots of an array's heap block, starting at index, with a copy of *value.

void BSTArray_ConstructItems_u_int_u_int_BSTEventSink_MemoryManagement_PMPEvent(BSTArrayHeapAllocator* block, uint32_t index, uint32_t count, void* const* value)
{
    void** slot = static_cast<void**>(block->data) + index;
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            new (slot) void*(*value);
            ++slot;
        } while (--remaining != 0);
    }
}
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_BSTEventSink_MemoryManagement_PMPEvent

// @f4 0x141b0f600
namespace ns_Find_MemoryManager {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_MemoryManager(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_MemoryManager

// @f4 0x141b0f650
namespace ns_Find_MemoryManager_2 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_MemoryManager_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_MemoryManager_2

// @f4 0x141b0f6a0
namespace ns_IsInArray_MemoryManager {
struct BSTEventSinkMemoryManagement_PMPEvent;  // BSTEventSink<MemoryManagement::PMPEvent>

// BSTArray<BSTEventSink<MemoryManagement::PMPEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMemoryManagement_PMPEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MemoryManagement::PMPEvent>*, BSTEventSink<MemoryManagement::PMPEvent>*>: tells whether two items are the same.
struct BSTEventSinkMemoryManagement_PMPEventEqualFunctor {
    bool operator()(const BSTEventSinkMemoryManagement_PMPEvent* a, const BSTEventSinkMemoryManagement_PMPEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkMemoryManagement_PMPEventPtrArray& array, BSTEventSinkMemoryManagement_PMPEvent*& key, BSTEventSinkMemoryManagement_PMPEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMemoryManagement_PMPEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_MemoryManager

// @f4 0x141b0f700
namespace ns_IsInArray_MemoryManager_2 {
struct HeapPointerStorage
{
    void** entries;
    uint32_t capacity;
};

struct PointerArray
{
    HeapPointerStorage storage;
    uint32_t count;

    bool IsInArray_MemoryManager(void* const& value) const;
};

bool PointerArray::IsInArray_MemoryManager(void* const& value) const
{
    int32_t foundIndex = -1;
    uint32_t index = 0;
    if (count)
    {
        size_t byteOffset = 0;
        do
        {
            if (foundIndex != -1)
                break;
            const uint8_t* data = reinterpret_cast<const uint8_t*>(storage.entries);
            if (*reinterpret_cast<void* const*>(data + byteOffset) == value)
                foundIndex = index;
            ++index;
            byteOffset += sizeof(void*);
        } while (index < count);
    }
    return foundIndex != -1;
}
}   // namespace ns_IsInArray_MemoryManager_2

// @f4 0x141b0f760
namespace ns_BSTArray_ctor_MemoryManager {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_MemoryManager: construct the array allocator and base, then return it.
void* BSTArray_ctor_MemoryManager(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_MemoryManager

// @f4 0x141b0f7a0
namespace ns_BSTEventSource_MemoryManagement_PMPEvent_ctor {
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
struct LockedLists141B0F7A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141B0F7A0();
};

// Starts unlocked with empty lists.
LockedLists141B0F7A0::LockedLists141B0F7A0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_MemoryManagement_PMPEvent_ctor

// @f4 0x141b0f820
namespace ns_MemoryManagement_PMPEvent_ctor {
struct Self {
    int value;
};

// src: reasoned - stores a dword and returns the object
Self* MemoryManagement_PMPEvent_ctor(Self* self, int value)
{
    self->value = value;
    return self;
}
}   // namespace ns_MemoryManagement_PMPEvent_ctor

// @f4 0x141b0f830
namespace ns_MemoryManagement_PMPEventSource_ctor {
// MemoryManagement_PMPEventSource_ctor: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array {
    Array()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Array();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct Lock {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object {
    Object* MemoryManagement_PMPEventSource_ctor();

    Lock  lock;    // 00
    Array first;   // 08
    Array second;  // 20
    Array third;   // 38
    bool            flag;    // 50
};

Object* Object::MemoryManagement_PMPEventSource_ctor()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array::Array();
    second.Array::Array();
    third.Array::Array();
    flag = false;
    return this;
}
}   // namespace ns_MemoryManagement_PMPEventSource_ctor

// @f4 0x141b0f8a0
namespace ns_MemoryManager_ThreadScrapHeap_ctor {
extern "C" uint32_t ScrapHeap_QMaxMemory();
extern "C" void ScrapHeap_ctor(void* self, uint32_t id, uint32_t flags);
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

struct Cls {
    uint8_t unk00[0x90];
    uint64_t unk90;
    uint32_t unk98;
};

extern "C" Cls* MemoryManager_ThreadScrapHeap_ctor(Cls* self)
{
    uint32_t id = ScrapHeap_QMaxMemory();
    ScrapHeap_ctor(self, id, 0x20000);
    self->unk90 = 0;
    self->unk98 = GetCurrentThreadId();
    return self;
}
}   // namespace ns_MemoryManager_ThreadScrapHeap_ctor

// @f4 0x141b0f8e0
namespace ns_BSTArray_dtor_MemoryManager {
struct BSTEventSinkMemoryManagement_PMPEvent;  // BSTEventSink<MemoryManagement::PMPEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<MemoryManagement::PMPEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMemoryManagement_PMPEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_MemoryManager();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkMemoryManagement_PMPEventPtrArray::BSTArray_dtor_MemoryManager()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_MemoryManager

// @f4 0x141b0f940
namespace ns_BSTEventSource_MemoryManagement_PMPEvent_dtor {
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
void BSTEventSource_MemoryManagement_PMPEvent_dtor(Object* object) {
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
}   // namespace ns_BSTEventSource_MemoryManagement_PMPEvent_dtor

// @f4 0x141b0fa50
namespace ns_BSTArray_Add_BSTEventSink_MemoryManagement_PMPEvent {
struct BSTEventSinkMemoryManagement_PMPEvent;  // BSTEventSink<MemoryManagement::PMPEvent>

// BSTArray<BSTEventSink<MemoryManagement::PMPEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMemoryManagement_PMPEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkMemoryManagement_PMPEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkMemoryManagement_PMPEventPtrArray::Add(BSTEventSinkMemoryManagement_PMPEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkMemoryManagement_PMPEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkMemoryManagement_PMPEvent**>(data)[index]) BSTEventSinkMemoryManagement_PMPEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_MemoryManagement_PMPEvent

// @f4 0x141b0fab0
namespace ns_BSTArray_AddUninitialized_MemoryManager {
struct BSTEventSinkMemoryManagement_PMPEvent;  // BSTEventSink<MemoryManagement::PMPEvent>

// BSTArray<BSTEventSink<MemoryManagement::PMPEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMemoryManagement_PMPEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkMemoryManagement_PMPEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkMemoryManagement_PMPEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_MemoryManager

// @f4 0x141b0fb00
namespace ns_BSTArray_Clear_MemoryManager {
struct BSTEventSinkMemoryManagement_PMPEvent;  // BSTEventSink<MemoryManagement::PMPEvent>

// BSTArray<BSTEventSink<MemoryManagement::PMPEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMemoryManagement_PMPEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkMemoryManagement_PMPEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_MemoryManager

// @f4 0x141b0fb30
namespace ns_IMemoryStore_DeallocateAlign {
class Allocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05(void** pointer);
};

// src: reasoned; frees *pointer through the allocator (slot 5) and clears it. Name unknown.
void IMemoryStore_DeallocateAlign(Allocator* allocator, void* unused1, void* unused2, void** pointer)
{
    allocator->Slot05(pointer);
    *pointer = 0;
}
}   // namespace ns_IMemoryStore_DeallocateAlign

// @f4 0x141b0fb60
namespace ns_BSTArray_MoveItems_MemoryManager {
struct BSTEventSinkMemoryManagement_PMPEvent;  // BSTEventSink<MemoryManagement::PMPEvent>

// BSTArray<BSTEventSink<MemoryManagement::PMPEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMemoryManagement_PMPEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkMemoryManagement_PMPEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkMemoryManagement_PMPEvent*));
}
}   // namespace ns_BSTArray_MoveItems_MemoryManager

// @f4 0x141b0fb90
namespace ns_BSTEventSource_MemoryManagement_PMPEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_MemoryManagement_PMPEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_MemoryManagement_PMPEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_MemoryManagement_PMPEvent_Notify

// @f4 0x141b0ff10
namespace ns_BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance {
// src: PC_PDB_2019 0x141b0ff10

extern uint32_t BSTSingletonImplicit_initBarrier_47;
extern uint32_t BSTSingletonImplicit_local_static_guard_54;
void atexit_BSTSingletonImplicit_instance_MemoryManager();

namespace MemoryManagement {
class PMPEventSource {
public:
    union { volatile uint32_t m_src[2]; volatile uint64_t m_srcQ; };
    BSTArrayHeapAllocator m_allocator1;
    BSTArrayBase m_array1;
    BSTArrayHeapAllocator m_allocator2;
    BSTArrayBase m_array2;
    BSTArrayHeapAllocator m_allocator3;
    BSTArrayBase m_array3;
    uint32_t m_pad;
    uint8_t m_bRegistered;
};
}

using MemoryManagement::PMPEventSource;

extern PMPEventSource BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance_instance_src;

void BSTArrayHeapAllocator_ctor(void* array);
void BSTArrayBase_ctor(void* array);


template <class T> class BSTSingletonImplicit;

template <>
class BSTSingletonImplicit<PMPEventSource>
{
public:
    static PMPEventSource& QInstance();
};

PMPEventSource& BSTSingletonImplicit<PMPEventSource>::QInstance()
{
    uint32_t state = BSTSingletonImplicit_initBarrier_47;
    if (state != 2)
    {
        state = (uint32_t)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_initBarrier_47, 1, 0);
        if (state == 1)
        {
            uint32_t spinCount = 0;
            for (;;)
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
                uint32_t observed = BSTSingletonImplicit_initBarrier_47;
                state = observed;
                if (observed != 1)
                    break;
            }
        }
    }

    if ((BSTSingletonImplicit_local_static_guard_54 & 1) == 0)
    {
        uint32_t flags = BSTSingletonImplicit_local_static_guard_54 | 1;
        BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance_instance_src.m_src[0] = 0;
        void* alloc1 = &BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance_instance_src.m_allocator1;
        BSTSingletonImplicit_local_static_guard_54 = flags;
        BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance_instance_src.m_src[1] = 0;
        uint64_t source = BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance_instance_src.m_srcQ;
        (void)source;
        BSTArrayHeapAllocator_ctor(&BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance_instance_src.m_allocator1);
        BSTArrayBase_ctor(&BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance_instance_src.m_array1);
        BSTArrayHeapAllocator_ctor(&BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance_instance_src.m_allocator2);
        BSTArrayBase_ctor(&BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance_instance_src.m_array2);
        BSTArrayHeapAllocator_ctor(&BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance_instance_src.m_allocator3);
        BSTArrayBase_ctor(&BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance_instance_src.m_array3);
        BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance_instance_src.m_bRegistered = 0;
        atexit(atexit_BSTSingletonImplicit_instance_MemoryManager);
    }

    PMPEventSource& result = BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance_instance_src;
    if (state == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_47 = 2;
    }
    return result;
}
}   // namespace ns_BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance

// @f4 0x141b10040
namespace ns_BSTEventSource_MemoryManagement_PMPEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_MemoryManagement_PMPEvent_RegisterSink(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_MemoryManagement_PMPEvent_RegisterSink

// @f4 0x141b101f0
namespace ns_BSTArray_RemoveFast_MemoryManager {
void BSTArray_RemoveFast_MemoryManager(void* storage, uint32_t first, uint32_t count)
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
}   // namespace ns_BSTArray_RemoveFast_MemoryManager

// @f4 0x141b10260
namespace ns_BSTEventSource_MemoryManagement_PMPEvent_UnregisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_RemoveFast_MemoryManager(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_MemoryManagement_PMPEvent_UnregisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_MemoryManager(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_MemoryManagement_PMPEvent_UnregisterSink

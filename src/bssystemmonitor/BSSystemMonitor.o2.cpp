// Functions of bssystemmonitor/BSSystemMonitor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <Windows.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <windows.h>
#include <string.h>
#include <stdint.h>

// @f4 0x142929100
namespace ns_BSSystemMonitor_MemOpsThread_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSThread_dtor(void*, int);

void* BSSystemMonitor_MemOpsThread_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSThread_dtor(apArg1, apArg2);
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
}   // namespace ns_BSSystemMonitor_MemOpsThread_scalar_deleting_dtor

// @f4 0x142929160
namespace ns_BSSystemMonitor_SocketThread_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSThread_dtor(void*, int);

void* BSSystemMonitor_SocketThread_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSThread_dtor(apArg1, apArg2);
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
}   // namespace ns_BSSystemMonitor_SocketThread_scalar_deleting_dtor

// @f4 0x1429291c0
namespace ns_BSTArray_BSTEventSink_BSSysMonFrameCaptured_BSTArrayHeapAllocator_Add {
struct BSTEventSinkBSSysMonFrameCaptured;  // BSTEventSink<BSSysMonFrameCaptured>

// BSTArray<BSTEventSink<BSSysMonFrameCaptured>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSysMonFrameCapturedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkBSSysMonFrameCaptured* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSSysMonFrameCapturedPtrArray::Add(BSTEventSinkBSSysMonFrameCaptured* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSSysMonFrameCaptured*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSSysMonFrameCaptured**>(data)[index]) BSTEventSinkBSSysMonFrameCaptured*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_BSSysMonFrameCaptured_BSTArrayHeapAllocator_Add

// @f4 0x142929220
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemMonitorMessageMemOps_MemOp {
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

    void BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemMonitorMessageMemOps_MemOp(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemMonitorMessageMemOps_MemOp(void* item) {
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
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemMonitorMessageMemOps_MemOp

// @f4 0x1429292f0
namespace ns_BSSystemMonitorMessageModelInfoSendPacket_AddInfo {
extern "C" void BSSystemMonitorMessageModelInfoSendPacket_ModelInfo_operator_assign(void* item);

// One record of the list, 0x130 bytes.
// src: reasoned name
struct Record {
    char data[0x130];
};

// A counted list: the count sits before the inline record storage.
// src: reasoned name
struct RecordList {
    char pad0[0xc];
    uint32_t count;   // +0x0c
    Record records[1]; // +0x10
};

// Constructs a default record at the end of the list and counts it.
// src: reasoned name
void AppendRecord(RecordList* self)
{
    BSSystemMonitorMessageModelInfoSendPacket_ModelInfo_operator_assign(&self->records[self->count]);
    ++self->count;
}
}   // namespace ns_BSSystemMonitorMessageModelInfoSendPacket_AddInfo

// @f4 0x142929320
namespace ns_BSSystemMonitorMessageTextureInfoSendPacket_AddInfo {
// A record stored in the table below: a 256-character name, an 8-character extension and the
// per-record data that follows them.
struct TableEntry {
    char name[0x100];
    char extension[8];
    uint32_t field108;
    uint32_t field10c;
    uint32_t field110;
    uint32_t unk114;
    uint64_t field118;
    uint64_t field120;
    uint32_t field128;
    uint32_t field12c;
    uint32_t field130;
    uint32_t field134;
    uint16_t field138;
    uint16_t unk13a;
    uint32_t unk13c;
    uint64_t field140;
};

// Copies one record over another.  Defined elsewhere.
void BSSystemMonitorMessageTextureInfoSendPacket_TextureInfo_operator_assign(TableEntry* dest, const TableEntry* source);

// A table whose records live directly behind a small header.
struct EntryTable {
    void* vtable;
    uint32_t unk08;
    uint32_t count;
    TableEntry entries[1];
};

// Appends a copy of the given record to the table and returns nothing.
void BSSystemMonitorMessageTextureInfoSendPacket_AddInfo(EntryTable* table, const TableEntry* entry)
{
    TableEntry* slot = &table->entries[table->count];
    BSSystemMonitorMessageTextureInfoSendPacket_TextureInfo_operator_assign(slot, entry);
    table->count++;
}
}   // namespace ns_BSSystemMonitorMessageTextureInfoSendPacket_AddInfo

// @f4 0x142929350
namespace ns_BSSystemMonitorMessageMemOps_AddMemOp {
// src: reasoned from the target's 0x220-byte element stride and 16-byte alignment
struct __declspec(align(16)) Record {
    __m128 fields[0x220 / sizeof(__m128)];
};

struct RecordArray {
    uint32_t reserved[3];
    uint32_t size;
    Record records[1];
};

// src: reasoned name - appends a record to the array and advances the count
void AppendRecord(RecordArray* array, const Record& value)
{
    array->records[array->size] = value;
    ++array->size;
}
}   // namespace ns_BSSystemMonitorMessageMemOps_AddMemOp

// @f4 0x142929400
namespace ns_BSTArray_AddUninitialized_BSSystemMonitor {
struct BSTEventSinkBSSysMonFrameCaptured;  // BSTEventSink<BSSysMonFrameCaptured>

// BSTArray<BSTEventSink<BSSysMonFrameCaptured>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSysMonFrameCapturedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSSysMonFrameCapturedPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSSysMonFrameCaptured*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSSystemMonitor

// @f4 0x142929450
namespace ns_BSCaptureStackBackTrace {
extern uint32_t BSCoreUtils_StackTrace_uiFramesS;
struct Trace {
    uint32_t count;     // 00
    char pad04[4];
    void* frames[1];    // 08
};

// Captures the call stack (up to the limit at 0x143845970 frames, skipping skip) into the trace.
void BSCaptureStackBackTrace(Trace* trace, uint32_t skip)
{
    trace->count = RtlCaptureStackBackTrace(skip, BSCoreUtils_StackTrace_uiFramesS, trace->frames, 0);
}
}   // namespace ns_BSCaptureStackBackTrace

// @f4 0x142929480
namespace ns_BSTArray_BSTEventSink_BSSysMonFrameCaptured_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkBSSysMonFrameCaptured;  // BSTEventSink<BSSysMonFrameCaptured>

// BSTArray<BSTEventSink<BSSysMonFrameCaptured>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSysMonFrameCapturedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSSysMonFrameCapturedPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_BSSysMonFrameCaptured_BSTArrayHeapAllocator_Clear

// @f4 0x1429294b0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BSSystemMonitor {
// BSTLocklessQueue_PtrMultiProdCons_Clear_BSSystemMonitor: clears the object's 0x4000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_BSSystemMonitor();

    uint64_t       table[0x800];  // 0
    Bucket buckets[4];    // 4000
};

void Object::BSTLocklessQueue_PtrMultiProdCons_Clear_BSSystemMonitor()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BSSystemMonitor

// @f4 0x1429295b0
namespace ns_BSTArray_MoveItems_BSSystemMonitor {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_MoveItems_BSSystemMonitor(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace ns_BSTArray_MoveItems_BSSystemMonitor

// @f4 0x1429295e0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BSSystemMonitor {
struct RingQueueCursor {
    __declspec(align(128)) volatile long sequence;
};

struct PointerRingQueue {
    static const uint32_t capacity = 2048;
    void* slots[capacity];
    RingQueueCursor readClaimed;
    RingQueueCursor readCompleted;
    RingQueueCursor writeCompleted;
};

// src: reasoned name from claiming a readable ring slot and advancing the completed reads.
void* PopPointerRingQueue(PointerRingQueue* queue)
{
    const uint32_t slotMask = PointerRingQueue::capacity - 1;
    long claimed = queue->readClaimed.sequence;
    while (claimed != queue->writeCompleted.sequence) {
        const long next = static_cast<long>(static_cast<uint32_t>(claimed) + 1);
        if (_InterlockedCompareExchange(&queue->readClaimed.sequence, next, claimed) == claimed) {
            const uint32_t index = static_cast<uint32_t>(claimed) & slotMask;
            void*& slot = queue->slots[index];
            void* item = slot;
            slot = nullptr;

            long completed = queue->readCompleted.sequence;
            while (!queue->slots[static_cast<uint32_t>(queue->readCompleted.sequence) & slotMask]) {
                if (queue->readCompleted.sequence == queue->readClaimed.sequence) {
                    break;
                }
                const long nextCompleted = static_cast<long>(static_cast<uint32_t>(completed) + 1);
                if (_InterlockedCompareExchange(&queue->readCompleted.sequence, nextCompleted, completed) != completed) {
                    break;
                }
                completed = queue->readCompleted.sequence;
            }
            return item;
        }
        claimed = queue->readClaimed.sequence;
    }

    return nullptr;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BSSystemMonitor

// @f4 0x1429296a0
namespace ns_BSTEventSource_BSSysMonFrameCaptured_Notify {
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

    void BSTEventSource_BSSysMonFrameCaptured_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSSysMonFrameCaptured_Notify(const UnknownEvent* event)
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
}   // namespace ns_BSTEventSource_BSSysMonFrameCaptured_Notify

// @f4 0x142929a30
namespace ns_BSTEventSource_BSSysMonFrameCaptured_RegisterSink {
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
void BSTEventSource_BSSysMonFrameCaptured_RegisterSink(RegistrationLists* lists, void* item)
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
}   // namespace ns_BSTEventSource_BSSysMonFrameCaptured_RegisterSink

// @f4 0x142929be0
namespace ns_BSTArray_RemoveFast_BSSystemMonitor {
void BSTArray_RemoveFast_BSSystemMonitor(void* storage, uint32_t first, uint32_t count)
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
}   // namespace ns_BSTArray_RemoveFast_BSSystemMonitor

// @f4 0x142929c60
namespace ns_BSTEventSource_BSSysMonFrameCaptured_UnregisterSink {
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

void BSTArray_RemoveFast_BSSystemMonitor(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_BSSysMonFrameCaptured_UnregisterSink(EventSinkLists* source, void* sink)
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
            BSTArray_RemoveFast_BSSystemMonitor(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSSysMonFrameCaptured_UnregisterSink

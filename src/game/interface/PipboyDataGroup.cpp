// Functions of game/interface/PipboyDataGroup in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <windows.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"

// @f4 0x140c05010
namespace ns_PipboyDataGroup_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// Sends events of one type to the sinks registered for them.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class Event>
class BSTEventSource {
public:
    BSTEventSource() : notifying(false) {}

    BSReadWriteLock lock;
    BSTArray sinks;
    BSTArray pendingRegisters;
    BSTArray pendingUnregisters;
    bool notifying;
};

// The Windows critical section, as the Windows SDK defines it.  src: public documentation
struct _RTL_CRITICAL_SECTION {
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    uint64_t SpinCount;
};
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION* section);

// A critical section owned by an object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSCriticalSection {
    BSCriticalSection() { InitializeCriticalSection(&section); }

    CRITICAL_SECTION section;
};

class PipboyThrottleManager;
class PipboyValue;
// A change to a Pipboy value.  src: modding community (Buffout 4 PDB, name)
struct PipboyValueChangedEvent;

// A group of Pipboy values that sends their changes together.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class PipboyDataGroup : public BSTEventSource<PipboyValueChangedEvent> {
public:
    PipboyDataGroup(PipboyThrottleManager& throttleManager, PipboyValue& value);
    virtual ~PipboyDataGroup();

    BSCriticalSection section;
    PipboyThrottleManager* throttleManager;
    PipboyValue* value;
};

// src: modding community (Buffout 4 PDB)
PipboyDataGroup::PipboyDataGroup(PipboyThrottleManager& throttleManager, PipboyValue& value)
    : throttleManager(&throttleManager), value(&value)
{
}
}   // namespace ns_PipboyDataGroup_ctor

// @f4 0x140c050c0
namespace ns_PipboyDataGroup_Clear {
extern void* imp_LeaveCriticalSection;
extern void* imp_EnterCriticalSection;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboyDataGroup_Clear(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    (*reinterpret_cast<void (***)(char*)>(arg0))[3](arg0);
    reinterpret_cast<void (*)(char*)>(imp_EnterCriticalSection)((arg0 + 0x60));
    char* value4 = *reinterpret_cast<char**>(arg0);
    (*reinterpret_cast<void (***)(char*)>(arg0))[2](arg0);
    reinterpret_cast<void (*)(char*)>(imp_LeaveCriticalSection)((arg0 + 0x60));
}
}   // namespace ns_PipboyDataGroup_Clear

// @f4 0x140c05110
namespace ns_PipboyDataGroup_LockDataGroup {
struct Object;

struct Object
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);

void PipboyDataGroup_LockDataGroup(Object* apArg1)
{
    EnterCriticalSection(&apArg1->m60);
}
}   // namespace ns_PipboyDataGroup_LockDataGroup

// @f4 0x140c05130
namespace ns_PipboyDataGroup_UnlockDataGroup {
struct Object;

struct Object
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
};

extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

void PipboyDataGroup_UnlockDataGroup(Object* apArg1)
{
    LeaveCriticalSection(&apArg1->m60);
}
}   // namespace ns_PipboyDataGroup_UnlockDataGroup

// @f4 0x140c05150
namespace ns_PipboyDataGroup_DispatchChanges {
// src: reasoned name
struct Settings {
    char unknown000[0xc];
    bool enabled;
};

struct Part {
    char unknown000[1];
};

struct Tag {};

struct Object {
    void* unknown000;
    Part part;
    char unknown009[0x87];
    Settings* settings;

    void PipboyDataGroup_DispatchChanges();
};

void BSTEventSource_PipboyValueChangedEvent_Notify(Part* part, const Tag* tag);

// Updates the part when enabled.
void Object::PipboyDataGroup_DispatchChanges()
{
    if (settings->enabled)
        BSTEventSource_PipboyValueChangedEvent_Notify(&part, &Tag());
}
}   // namespace ns_PipboyDataGroup_DispatchChanges

// @f4 0x140c051b0
namespace ns_Find_PipboyValueChangedEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_PipboyValueChangedEvent_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PipboyValueChangedEvent_ArrayEqualFunctor

// @f4 0x140c05200
namespace ns_Find_BSTEventSink_PipboyValueChangedEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_PipboyValueChangedEvent(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_PipboyValueChangedEvent

// @f4 0x140c05250
namespace ns_IsInArray_PipboyValueChangedEvent_ArrayEqualFunctor {
struct BSTEventSinkPipboyValueChangedEvent;  // BSTEventSink<PipboyValueChangedEvent>

// BSTArray<BSTEventSink<PipboyValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPipboyValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PipboyValueChangedEvent>*, BSTEventSink<PipboyValueChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkPipboyValueChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkPipboyValueChangedEvent* a, const BSTEventSinkPipboyValueChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPipboyValueChangedEventPtrArray& array, BSTEventSinkPipboyValueChangedEvent*& key, BSTEventSinkPipboyValueChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkPipboyValueChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PipboyValueChangedEvent_ArrayEqualFunctor

// @f4 0x140c052b0
namespace ns_IsInArray_BSTEventSink_PipboyValueChangedEvent {
struct BSTEventSinkPipboyValueChangedEvent;  // BSTEventSink<PipboyValueChangedEvent>

// BSTArray<BSTEventSink<PipboyValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPipboyValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPipboyValueChangedEventPtrArray& array, BSTEventSinkPipboyValueChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPipboyValueChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_PipboyValueChangedEvent

// @f4 0x140c05310
namespace ns_BSTArray_BSTEventSink_PipboyValueChangedEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_PipboyValueChangedEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_PipboyValueChangedEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140c05350
namespace ns_BSTEventSource_PipboyValueChangedEvent_ctor {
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
struct LockedLists140C05350 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140C05350();
};

// Starts unlocked with empty lists.
LockedLists140C05350::LockedLists140C05350() : flag(false)
{
}
}   // namespace ns_BSTEventSource_PipboyValueChangedEvent_ctor

// @f4 0x140c053c0
namespace ns_BSTArray_BSTEventSink_PipboyValueChangedEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkPipboyValueChangedEvent;  // BSTEventSink<PipboyValueChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PipboyValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPipboyValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_PipboyValueChangedEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPipboyValueChangedEventPtrArray::BSTArray_BSTEventSink_PipboyValueChangedEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_PipboyValueChangedEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140c05420
namespace ns_BSTEventSource_PipboyValueChangedEvent_dtor {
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
void BSTEventSource_PipboyValueChangedEvent_dtor(Object* object) {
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
}   // namespace ns_BSTEventSource_PipboyValueChangedEvent_dtor

// @f4 0x140c054c0
namespace ns_PipboyDataGroup_dtor {
uint64_t BSTEventSource_PipboyValueChangedEvent_dtor(uint64_t);

extern unsigned char PipboyDataGroup_vftable[];

uint64_t PipboyDataGroup_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x60) - 0x60) = reinterpret_cast<uintptr_t>(PipboyDataGroup_vftable);
    DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>((arg1 + 0x60)));
    return BSTEventSource_PipboyValueChangedEvent_dtor(arg1 + 0x8);
}
}   // namespace ns_PipboyDataGroup_dtor

// @f4 0x140c05540
namespace ns_PipboyDataGroup_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x57];
    unsigned char m60; // +0x60
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char PipboyDataGroup_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern "C" __declspec(dllimport) void* __stdcall DeleteCriticalSection(void*);
void* BSTEventSource_PipboyValueChangedEvent_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* PipboyDataGroup_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = PipboyDataGroup_vftable;
    DeleteCriticalSection(&apArg1->m60);
    BSTEventSource_PipboyValueChangedEvent_dtor(&apArg1->m8);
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
}   // namespace ns_PipboyDataGroup_scalar_deleting_dtor

// @f4 0x140c055b0
namespace ns_BSTArray_BSTEventSink_PipboyValueChangedEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_PipboyValueChangedEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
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
}   // namespace ns_BSTArray_BSTEventSink_PipboyValueChangedEvent_BSTArrayHeapAllocator_Add

// @f4 0x140c05610
namespace ns_BSTArray_AddUninitialized_PipboyValueChangedEvent {
struct BSTEventSinkPipboyValueChangedEvent;  // BSTEventSink<PipboyValueChangedEvent>

// BSTArray<BSTEventSink<PipboyValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPipboyValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPipboyValueChangedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPipboyValueChangedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_PipboyValueChangedEvent

// @f4 0x140c05650
namespace ns_BSTArray_Clear_PipboyValueChangedEvent {
struct BSTEventSinkPipboyValueChangedEvent;  // BSTEventSink<PipboyValueChangedEvent>

// BSTArray<BSTEventSink<PipboyValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPipboyValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPipboyValueChangedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PipboyValueChangedEvent

// @f4 0x140c05690
namespace ns_BSTArray_MoveItems_PipboyValueChangedEvent {
struct BSTEventSinkPipboyValueChangedEvent;  // BSTEventSink<PipboyValueChangedEvent>

// BSTArray<BSTEventSink<PipboyValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPipboyValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPipboyValueChangedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkPipboyValueChangedEvent*));
}
}   // namespace ns_BSTArray_MoveItems_PipboyValueChangedEvent

// @f4 0x140c056c0
namespace ns_BSTEventSource_PipboyValueChangedEvent_Notify {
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

    void BSTEventSource_PipboyValueChangedEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_PipboyValueChangedEvent_Notify(const UnknownEvent* event)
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
}   // namespace ns_BSTEventSource_PipboyValueChangedEvent_Notify

// @f4 0x140c059c0
namespace ns_BSTArray_RemoveFast_PipboyValueChangedEvent {
void BSTArray_RemoveFast_PipboyValueChangedEvent(void* storage, uint32_t first, uint32_t count)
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
}   // namespace ns_BSTArray_RemoveFast_PipboyValueChangedEvent

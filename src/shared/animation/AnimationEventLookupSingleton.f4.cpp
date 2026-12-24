// Functions of shared/animation/AnimationEventLookupSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"

// @f4 0x14002cec0
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ctor_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// src: f4decomp_symbols.json (BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve)
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(const BSFixedString* item) : item(item) {}
    const BSFixedString& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    const BSFixedString* item;
};

// A BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8> >.  src: PC_PDB_2019 0x14002cec0
class Unknown_Array {
public:
    BSFixedString* GetData()
    {
        BSFixedString* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<BSFixedString*>(&local);
        } else {
            pData = static_cast<BSFixedString*>(heap);
        }
        return pData;
    }
    const BSFixedString* GetData() const
    {
        const BSFixedString* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<const BSFixedString*>(&local);
        } else {
            pData = static_cast<const BSFixedString*>(heap);
        }
        return pData;
    }

    Unknown_Iterator begin() const
    {
        const BSFixedString* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = GetData();
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end() const
    {
        const BSFixedString* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = GetData() + base.size;
        }
        return Unknown_Iterator(last);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(BSFixedString));
    }

    void Add(const BSFixedString& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(BSFixedString));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (GetData() + index) BSFixedString(item);
        }
    }

    // The copy constructor.  src: PC_PDB_2019 0x14002cec0
    Unknown_Array* BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ctor_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8(const Unknown_Array& aCopy);

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        uint8_t local[8];
    };
    BSTArrayBase base;
};

Unknown_Array* Unknown_Array::BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ctor_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8(const Unknown_Array& aCopy)
{
    allocator.capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    for (Unknown_Iterator it = aCopy.begin(), last = aCopy.end(); it != last; ++it) {
        Add(*it);
    }
    return this;
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ctor_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8

// @f4 0x14002d460
namespace ns_BSTGlobalEvent_EventSource_AnimationDataCleanupEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct AnimationDataCleanupEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>* BSTSingletonSDMBase_pinstanceS_11;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<AnimationDataCleanupEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<AnimationDataCleanupEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_11 = static_cast<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_AnimationDataCleanupEvent_ctor

// @f4 0x14002e3f0
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_Add {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

// The allocator of a BSTSmallArray with 8 bytes of local storage: the top bit of the capacity says the items sit in
// the local storage.  src: RTTI (BSTSmallArrayHeapAllocator<8>)
struct Unknown_Allocator {
    uint32_t capacity;
    union {
        void* data;
        const char* local;
    };
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

// A BSTSmallArray<BSFixedString, 1>.
struct Unknown_Array {
    BSFixedString* Data()
    {
        BSFixedString* items;
        if (allocator.capacity & 0x80000000) {
            items = reinterpret_cast<BSFixedString*>(&allocator.local);
        } else {
            items = static_cast<BSFixedString*>(allocator.data);
        }
        return items;
    }

    uint32_t BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_Add(const BSFixedString& string);

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// Appends a copy of string; returns its index, or -1 when there is no room.
uint32_t Unknown_Array::BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_Add(const BSFixedString& string)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, sizeof(BSFixedString));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        new (&Data()[index]) BSFixedString(string);
    }
    return index;
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_Add

// @f4 0x14002e8e0
namespace ns_BSTArray_ImportantEventData_BSTArrayHeapAllocator_DestructItems {
class BSFixedString;
extern void BSFixedString_dtor(BSFixedString*);
extern void BSTArrayBase_dtor(BSTArrayBase*);
class BSTSmallArrayHeapAllocatorCore;
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore* self);

class BSFixedString {
    const char* data;
public:
    ~BSFixedString() { BSFixedString_dtor(this); }
};
class BSTSmallArrayHeapAllocatorCore {
protected:
    unsigned capacity;
};
template<class T, unsigned Count>
class BSTSmallArray : public BSTSmallArrayHeapAllocatorCore {
    union {
        T* heap;
        unsigned char local[sizeof(T) * Count];
    };
    BSTArrayBase elements;
    T* GetData() { return capacity >> 31 ? reinterpret_cast<T*>(local) : heap; }
public:
    ~BSTSmallArray() {
        if (GetData()) {
            unsigned size = elements.size;
            T* item = GetData();
            if (size) {
                size_t remaining = size;
                do {
                    item->~T();
                    ++item;
                } while (--remaining);
            }
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            elements.size = 0;
        }
        BSTArrayBase_dtor(&elements);
    }
};
struct ImportantEventData {
    BSFixedString EventName;
    BSTSmallArray<BSFixedString, 1> ClipGeneratorNameA;
    bool bMotionDriven;
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x14002e8e0
void BSTArray<ImportantEventData, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    ImportantEventData* item = static_cast<ImportantEventData*>(data) + aiStartIndex;
    if (aiCount) {
        size_t remaining = aiCount;
        do {
            item->~ImportantEventData();
            ++item;
        } while (--remaining);
    }
}
}   // namespace ns_BSTArray_ImportantEventData_BSTArrayHeapAllocator_DestructItems

// Functions of game/interface/hud/HUDActiveEffectsModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount.h"
#include <string.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140a0a2c0
namespace ns_HUDActiveEffectsModel_UpdateHUDModel {
struct PlayerActiveEffectData
{
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spEffect;
    int eEffectID;
    int eColor;
};
struct EffectArray;
struct EffectIterator
{
    PlayerActiveEffectData* current;
    EffectIterator(EffectArray& entries, size_t index);
    explicit EffectIterator(PlayerActiveEffectData* p) : current(p) {}
    EffectIterator(const EffectIterator& other) : current(other.current) {}
    ~EffectIterator() {}
    EffectIterator& operator=(const EffectIterator& other)
    {
        if (this != &other)
            current = other.current;
        return *this;
    }
    bool operator!=(const EffectIterator& other) const { return current != other.current; }
};
struct EffectArray
{
    unsigned storageFlags;
    union {
        PlayerActiveEffectData local[64];
        PlayerActiveEffectData* remote;
    };
    unsigned size;
    unsigned count() const { return size; }
    bool empty() const { return count() == 0; }
    EffectIterator begin() { return EffectIterator(empty() ? 0 : data()); }
    EffectIterator end() { return EffectIterator(*this, count()); }
    __forceinline PlayerActiveEffectData* data() { return storageFlags & 0x80000000u ? local : remote; }
};
inline EffectIterator::EffectIterator(EffectArray& entries, size_t index)
{
    current = entries.empty() ? 0 : entries.data() + index;
}
struct EffectsSummary
{
    unsigned long long masks[4];
    EffectsSummary() { memset(masks, 0, sizeof(masks)); }
};
struct PublishedEffects
{
    EffectsSummary value;
    bool present;
    __forceinline void operator=(const EffectsSummary& summary)
    {
        if (present)
        {
            if (&value != &summary)
                memcpy_s(&value, sizeof(summary), &summary, sizeof(summary));
        }
        else
        {
            memcpy_s(&value, sizeof(summary), &summary, sizeof(summary));
            present = true;
        }
    }
    __forceinline bool operator==(const EffectsSummary& other) const
    {
        return present && memcmp(&value, &other, sizeof(value)) == 0;
    }
};
extern void BSTValueEventSource_PlayerActiveEffectIconsEvent_BroadcastEvent(void* self);
struct EffectIconSource
{
    void* vtable;
    PublishedEffects snapshot;
    BSSpinLock DataLock;
    __forceinline void SetValue(const EffectsSummary& summary)
    {
        BSAutoLock<BSSpinLock> publish(DataLock);
        const bool changed = !(snapshot == summary);
        // Q14: The change test uses the low byte of the comparison result.
        if (changed & changed)
        {
            snapshot = summary;
            BSTValueEventSource_PlayerActiveEffectIconsEvent_BroadcastEvent(this);
        }
    }
};
struct HUDActiveEffectsModel
{
    void* changedEventSink;
    void* endLoadEventSink;
    EffectArray PlayerActiveEffectsA;
    BSSpinLock PlayerActiveEffectsLock;
    EffectIconSource CurrentActiveEffectIcons;
};
struct EffectsVisitor
{
    EffectsSummary* result;
    HUDActiveEffectsModel** model;
    HUDActiveEffectsModel* owner;
};
extern unsigned lambda_f09adf5e_operator_call(const EffectsVisitor* visitor, PlayerActiveEffectData* effect, bool* erase);
extern void BSTArray_RemoveFast_HUDActiveEffectsModel(EffectArray* self, unsigned aiIndex, unsigned aiHowMany);
void HUDActiveEffectsModel_UpdateHUDModel(HUDActiveEffectsModel* model)
{
    BSAutoLock<BSSpinLock> update(model->PlayerActiveEffectsLock);
    EffectsSummary summary;
    HUDActiveEffectsModel* owner = model;
    EffectsVisitor visit = {&summary, &owner, model};
    EffectIterator iter = model->PlayerActiveEffectsA.begin();
    unsigned action = 1;
    while (iter != model->PlayerActiveEffectsA.end() && action == 1)
    {
        bool erase = false;
        action = lambda_f09adf5e_operator_call(&visit, iter.current, &erase);
        if (erase)
        {
            unsigned position = static_cast<unsigned>(iter.current - model->PlayerActiveEffectsA.data());
            BSTArray_RemoveFast_HUDActiveEffectsModel(&model->PlayerActiveEffectsA, position, 1);
            iter = EffectIterator(model->PlayerActiveEffectsA, position);
        }
        else
        {
            ++iter.current;
        }
    }
    model->CurrentActiveEffectIcons.SetValue(summary);
}
}   // namespace ns_HUDActiveEffectsModel_UpdateHUDModel

// @f4 0x140a0a8a0
namespace ns_HUDActiveEffectsModel_RemoveActiveEffect {
// src: PC_PDB_2019 (class name)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& arEvent, BSTEventSource<Event>* apSource) = 0;
};

// src: RTTI
struct PlayerActiveEffectChanged {
    struct Event;
};

// src: RTTI
struct EndLoadGameEvent;

namespace nsUIDebug {
    // src: RTTI
    class UIDebugLogger_NoOp {
    };
}

// src: PC_PDB_2019 (class name)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    const void* QBuffer() const { return (capacity & 0x80000000) ? localBuffer : heapBuffer; }

    uint32_t capacity;   // bit 31: the local buffer is in use
    union {
        void* heapBuffer;
        char localBuffer[N];
    };
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->QBuffer())[index]; }

    void RemoveFast(uint32_t index, uint32_t count);
};

// src: PC_PDB_2019 (struct name)
template <class T, class U>
struct ArrayEqualFunctor {
    bool operator()(const T& a, const U& b) const { return a == b; }
};

// Returns the index of the first element at or after aiStartIndex that the functor matches with arValue, or
// 0xFFFFFFFF.  src: PC_PDB_2019 0x140a0b360
template <class T, class Functor, class Allocator, class Value>
uint32_t Find(const BSTArray<T, Allocator>& arArray, const Value& arValue, uint32_t aiStartIndex, const Functor& arFunctor)
{
    uint32_t result = 0xFFFFFFFF;
    for (uint32_t i = aiStartIndex; i < arArray.size && result == 0xFFFFFFFF; ++i) {
        if (arFunctor(arArray[i], arValue)) {
            result = i;
        }
    }
    return result;
}

// src: PC_PDB_2019 (struct name)
struct PlayerActiveEffectData {
    bool operator==(const PlayerActiveEffectData& other) const { return effect == other.effect; }

    void* effect;
    uint64_t unk08;
};

// src: RTTI
class HUDActiveEffectsModel : public BSTEventSink<PlayerActiveEffectChanged::Event>,
                              public BSTEventSink<EndLoadGameEvent>,
                              public nsUIDebug::UIDebugLogger_NoOp {
public:
    void RemoveActiveEffect(const PlayerActiveEffectData& arEffectData);

    BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<0x400> > ActiveEffects;
    BSSpinLock ActiveEffectsLock;
};

// Removes an effect from the HUD's list of active effects.
// src: PC_PDB_2019 0x140a0a8a0
void HUDActiveEffectsModel::RemoveActiveEffect(const PlayerActiveEffectData& arEffectData)
{
    BSAutoLock<BSSpinLock> locker(ActiveEffectsLock);
    uint32_t index = Find(ActiveEffects, arEffectData, 0, ArrayEqualFunctor<PlayerActiveEffectData, PlayerActiveEffectData>());
    if (index != 0xFFFFFFFF) {
        ActiveEffects.RemoveFast(index, 1);
    }
}
}   // namespace ns_HUDActiveEffectsModel_RemoveActiveEffect

// @f4 0x140a0ac00
namespace ns_lambda_7136aa7d_operator_call {
class RefCountedBase
{
public:
	virtual void DeletingDestructor(uint32_t a_flags);  // 00

	void IncRef() { _InterlockedIncrement(&refCount); }
	void DecRef()
	{
		if (_InterlockedDecrement(&refCount) == 0)
			DeletingDestructor(1);
	}

	long refCount;  // 08
};

struct ValueBase
{
	uint8_t  unk00[0x70];
	uint32_t flags;  // 70
	uint8_t  unk74[0x54];
	float    value;  // C8
};

struct ValueHolder
{
	int32_t EffectItem_GetDuration();

	uint8_t    unk00[0x10];
	ValueBase* base;  // 10
};

class Entity : public RefCountedBase
{
public:
	uint8_t      unk10[0x40];
	ValueHolder* holder;  // 50
};

template <class T>
class BSTSmartPointer
{
public:
	BSTSmartPointer(const BSTSmartPointer& a_rhs) : ptr(a_rhs.ptr)
	{
		if (ptr)
			ptr->IncRef();
	}
	~BSTSmartPointer()
	{
		if (ptr)
			ptr->DecRef();
	}

	T* ptr;
};

struct EntityRecord
{
	explicit EntityRecord(const BSTSmartPointer<Entity>& a_entity) : entity(a_entity) {}

	uint32_t nsPipboyStatsData_GetEffectIconID();
	bool nsPipboyStatsData_ShouldStoreEffectData_PipboyStatsData(uint32_t a_value);
	bool nsPipboyStatsData_ShouldDisplayEffect(float a_value);

	BSTSmartPointer<Entity> entity;  // 00
	uint32_t                first;   // 08
	uint32_t                second;  // 0C
};

uint32_t nsHUDActiveEffects_CalculateIconColor(const BSTSmartPointer<Entity>& a_entity);

struct RecordSink
{
	void HUDActiveEffectsModel_AddActiveEffect(EntityRecord& a_record);
};

struct RecordVisitor
{
	uint32_t lambda_7136aa7d_operator_call(const BSTSmartPointer<Entity>& a_entity);

	RecordSink* sink;  // 00
};

uint32_t RecordVisitor::lambda_7136aa7d_operator_call(const BSTSmartPointer<Entity>& a_entity)
{
	EntityRecord record(a_entity);
	record.first = record.nsPipboyStatsData_GetEffectIconID();
	record.second = nsHUDActiveEffects_CalculateIconColor(a_entity);
	if (record.nsPipboyStatsData_ShouldStoreEffectData_PipboyStatsData(record.first)) {
		float total = 0.0f;
		if (record.entity.ptr && record.entity.ptr->holder) {
			ValueHolder* holder = record.entity.ptr->holder;
			float base = (holder->base->flags & 0x600) == 0 ? holder->base->value : 0.0f;
			total = static_cast<float>(holder->EffectItem_GetDuration()) + base;
		}
		if (record.nsPipboyStatsData_ShouldDisplayEffect(total))
			sink->HUDActiveEffectsModel_AddActiveEffect(record);
	}
	return 1;
}
}   // namespace ns_lambda_7136aa7d_operator_call

// @f4 0x140a0b090
namespace ns_BSTArray_ConditionalRemove_lambda_f09adf5e_bool {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

// A heap allocator with a local buffer of N bytes, used until the array outgrows it.  src: PC_PDB_2019 (size N + 8)
template <int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return uiLocal ? static_cast<void*>(cLocalBuffer) : pHeapBuffer; }

    unsigned int uiAllocSize : 31;
    unsigned int uiLocal : 1;
    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    void Remove(unsigned int auiIndex, unsigned int auiCount);
    void RemoveFast(unsigned int auiIndex, unsigned int auiCount);

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const unsigned int uiIndex = static_cast<unsigned int>(aIter.pEntry - static_cast<T*>(this->QBuffer()));
        Remove(uiIndex, 1);
        return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const unsigned int uiIndex = static_cast<unsigned int>(aIter.pEntry - static_cast<T*>(this->QBuffer()));
        RemoveFast(uiIndex, 1);
        return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*it, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    it = RemoveFast(it);
                else
                    it = RemoveAt(it);
            }
            else
            {
                ++it;
            }
        }
    }
};

// src: PC_PDB_2019 (PlayerActiveEffectData, 0x10 bytes; its fields are not used here)
struct PlayerActiveEffectData
{
    void* pData[2];
};

// The lambda HUDActiveEffectsModel.cpp hands to ConditionalRemove (the map names its type
// lambda_f09adf5ee9c8e1133c65616dc07da57a; its operator() has no decorated name there, so it is declared under its
// address).
struct lambda_f09adf5ee9c8e1133c65616dc07da57a
{
    BSContainer::ForEachResult lambda_f09adf5e_operator_call(PlayerActiveEffectData& arData, bool& arbShouldDelete);
    BSContainer::ForEachResult operator()(PlayerActiveEffectData& arData, bool& arbShouldDelete)
    {
        return lambda_f09adf5e_operator_call(arData, arbShouldDelete);
    }
};

// src: PC_PDB_2019 0x140a0b090
template void BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024> >::ConditionalRemove<lambda_f09adf5ee9c8e1133c65616dc07da57a>(
    lambda_f09adf5ee9c8e1133c65616dc07da57a& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_f09adf5e_bool

// @f4 0x140a0ba50
namespace ns_BSTGlobalEvent_EventSource_EndLoadGameEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct EndLoadGameEvent;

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

extern BSTGlobalEvent::EventSource<EndLoadGameEvent>* BSTSingletonSDMBase_pinstanceS_133;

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
    class EventSource<EndLoadGameEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<EndLoadGameEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_133 = static_cast<BSTGlobalEvent::EventSource<EndLoadGameEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<EndLoadGameEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_EndLoadGameEvent_ctor

// @f4 0x140a0cb60
namespace ns_BSTValueEventSource_PlayerActiveEffectIconsEvent_ProcessEvent {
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

// Event payload copy with a presence flag.
struct OptionalEvent
{
    uint64_t storage[4];
    bool hasValue;

    OptionalEvent() throw() : hasValue(false) {}
    OptionalEvent(const OptionalEvent& o) throw()
    {
        hasValue = false;
        memcpy_s(storage, sizeof(storage), o.storage, sizeof(storage));
        hasValue = true;
    }
};

class EventSink
{
public:
    virtual void Dummy0();
    virtual void Receive(const OptionalEvent& ev, void* source);
};

// src: RTTI (BSTValueEventSource<PlayerActiveEffectIconsEvent>, virtual slot 1)
class ValueEventSource
{
public:
    virtual void Dummy0();
    virtual int BSTValueEventSource_PlayerActiveEffectIconsEvent_ProcessEvent(EventSink** sink);

    OptionalEvent value;
    BSSpinLock lock;
};

int ValueEventSource::BSTValueEventSource_PlayerActiveEffectIconsEvent_ProcessEvent(EventSink** sinkPtr)
{
    BSAutoLock guard(&lock);
    EventSink* sink = *sinkPtr;
    sink->Receive(value.hasValue ? OptionalEvent(value) : OptionalEvent(), 0);
    return 0;
}
}   // namespace ns_BSTValueEventSource_PlayerActiveEffectIconsEvent_ProcessEvent

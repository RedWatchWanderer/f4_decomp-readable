// Functions of game/interface/hud/HUDActiveEffectsDisplay in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x140a074f0
namespace ns_BSGFxDisplayObject_AddChild_HUDActiveEffectsDisplay {
// Creates a shader-effect child for a display object and appends it to the given array of children.

// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// An array of T whose block comes from Allocator.
template <class T, class Allocator>
class BSTArray
{
public:
    template <class Arg>
    uint32_t Emplace(Arg&& arg)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(allocator.data) + index) T(std::forward<Arg>(arg));
        }
        return index;
    }

    T& back() { return static_cast<T*>(allocator.data)[base.size - 1]; }

    Allocator allocator;
    BSTArrayBase base;
};

class BSGFxShaderFXTarget;

class BSGFxDisplayObject
{
public:
    struct DisplayObjectInit;

    template <class Container, class Init>
    BSGFxShaderFXTarget& AddChild(Container& children, const Init& init);
};

// A display object that drives a shader effect.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget
{
public:
    // src: PC_PDB_2019 0x1420f1ad0
    BSGFxShaderFXTarget(BSGFxDisplayObject& parent, const BSGFxDisplayObject::DisplayObjectInit& init);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
};

// src: PC_PDB_2019 0x140a074f0
template <class Container, class Init>
BSGFxShaderFXTarget& BSGFxDisplayObject::AddChild(Container& children, const Init& init)
{
    children.Emplace(new (MemoryManager::Instance().Allocate(sizeof(BSGFxShaderFXTarget), 0, false)) BSGFxShaderFXTarget(*this, init));
    return *children.back();
}

template BSGFxShaderFXTarget& BSGFxDisplayObject::AddChild(BSTArray<std::unique_ptr<BSGFxShaderFXTarget>, BSTArrayHeapAllocator>& children, const BSGFxDisplayObject::DisplayObjectInit& init);
}   // namespace ns_BSGFxDisplayObject_AddChild_HUDActiveEffectsDisplay

// @f4 0x140a07e50
namespace ns_BSTGlobalEvent_EventSource_PlayerActiveEffectIconsEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct PlayerActiveEffectIconsEvent;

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

extern BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>* BSTSingletonSDMBase_pinstanceS_132;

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
    class EventSource<PlayerActiveEffectIconsEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<PlayerActiveEffectIconsEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_132 = static_cast<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_PlayerActiveEffectIconsEvent_ctor

// @f4 0x140a07f00
namespace ns_BSTGlobalEvent_EventSource_ctor_HUDActiveEffectsDisplay {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct PlayerActiveEffectIconsEvent;
template <class T> class BSTValueRequestEvent;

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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> >* BSTSingletonSDMBase_pinstanceS_131;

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
    class EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_131 = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_HUDActiveEffectsDisplay

// @f4 0x140a08460
namespace ns_BSTValueEventSink_PlayerActiveEffectIconsEvent_dtor {
// src: RTTI
struct PlayerActiveEffectIconsEvent
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// src: RTTI
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, void* source) = 0;
};

// src: RTTI
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event>
{
public:
    virtual ~BSTValueEventSink();
    virtual int ProcessEvent(const Event& event, void* source);

    struct OptionalValue
    {
        ~OptionalValue()
        {
            if (hasValue)
                hasValue = false;
        }

        Event value;
        bool hasValue;
    };

    OptionalValue value;
};

struct ValueEventSourceStandIn
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t sinks;
};

extern ValueEventSourceStandIn* BSTSingletonSDMBase_pinstanceS_132;
void BSTEventSource_PlayerActiveEffectIconsEvent_UnregisterSink(void* sinks, void* sink);

// src: RTTI (vtable of BSTValueEventSink<PlayerActiveEffectIconsEvent>)
template <>
BSTValueEventSink<PlayerActiveEffectIconsEvent>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_132)
        BSTEventSource_PlayerActiveEffectIconsEvent_UnregisterSink(&BSTSingletonSDMBase_pinstanceS_132->sinks, this);
}
}   // namespace ns_BSTValueEventSink_PlayerActiveEffectIconsEvent_dtor

// @f4 0x140a08580
namespace ns_HUDActiveEffectsDisplay_dtor {
class BSFixedStringCS {
public:
    ~BSFixedStringCS();

    const char* data;
};

class BSGFxShaderFXTarget {
public:
    virtual ~BSGFxShaderFXTarget();

    uint8_t pad08[0xA8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    ~BSTArray();

    Allocator allocator;
    BSTArrayBase base;
};

struct PlayerActiveEffectIconsEvent;

template <class EventT>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};

template <class EventT>
class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<EventT>* apSink);
};

struct GlobalPlayerActiveEffectIconsEventSource {
    uint8_t pad00[0x10];
    BSTEventSource<PlayerActiveEffectIconsEvent> source;
};

extern GlobalPlayerActiveEffectIconsEventSource* BSTSingletonSDMBase_pinstanceS_132;

template <class EventT>
class BSTValueEventSink : public BSTEventSink<EventT> {
public:
    virtual ~BSTValueEventSink() {
        if (BSTSingletonSDMBase_pinstanceS_132) {
            BSTSingletonSDMBase_pinstanceS_132->source.UnregisterSink(this);
        }
        if (bValid) {
            bValid = false;
        }
    }

    uint8_t pad08[0x20];
    bool bValid;
    uint8_t pad29[0x17];
};

class HUDComponentBase {
public:
    virtual ~HUDComponentBase();

    uint8_t pad08[0xF0];
};

class __declspec(novtable) HUDActiveEffectsDisplay : public HUDComponentBase {
public:
    virtual ~HUDActiveEffectsDisplay();

    BSTValueEventSink<PlayerActiveEffectIconsEvent> CurrentActiveEffectIcons;
    BSGFxShaderFXTarget ClipHolderInternal_mc;
    BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> >, BSTArrayHeapAllocator> ActiveEffectClipsA;
    const BSFixedStringCS ClipFlashClass;
    const unsigned int MaxNumClips;
    const float ClipHeight;
    const float ClipSpacer;
    bool bInPowerArmorMode;
};

// src: PC_PDB_2019 0x140a08580
HUDActiveEffectsDisplay::~HUDActiveEffectsDisplay() {}
}   // namespace ns_HUDActiveEffectsDisplay_dtor

// @f4 0x140a086d0
namespace ns_BSTOptional_PlayerActiveEffectIcons_operator_assign {
// src: PC_PDB_2019 0x140a086d0

struct PlayerActiveEffectIcons {
    PlayerActiveEffectIcons(const PlayerActiveEffectIcons& arOther);
    PlayerActiveEffectIcons& operator=(const PlayerActiveEffectIcons& arOther);

    uint8_t unk00[0x20];
};

template <class T>
class BSTOptional {
public:
    BSTOptional& operator=(const BSTOptional& arRHS);

    union {
        uint8_t acStorage[sizeof(T)];
        uint64_t uiAlign;
    };
    bool bHasValue;

    T& Value() { return *reinterpret_cast<T*>(acStorage); }
    const T& Value() const { return *reinterpret_cast<const T*>(acStorage); }
};

// Copies the optional value: assigns over a present value, constructs into an empty one, or clears.
template <>
BSTOptional<PlayerActiveEffectIcons>& BSTOptional<PlayerActiveEffectIcons>::operator=(const BSTOptional& arRHS)
{
    if (&arRHS != this) {
        if (arRHS.bHasValue) {
            if (bHasValue) {
                Value() = arRHS.Value();
            } else {
                ::new (acStorage) PlayerActiveEffectIcons(arRHS.Value());
                bHasValue = true;
            }
        } else if (bHasValue) {
            bHasValue = false;
        }
    }
    return *this;
}
}   // namespace ns_BSTOptional_PlayerActiveEffectIcons_operator_assign

// @f4 0x140a08da0
namespace ns_BSTValueEventSink_PlayerActiveEffectIconsEvent_CopyEventData {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

struct PlayerActiveEffectIcons {
    PlayerActiveEffectIcons(const PlayerActiveEffectIcons& a_other);

    uint64_t pEffectIconA[4];
};

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.Value());
            hasValue = true;
        }
    }
    ~BSTOptional() { Reset(); }
    const T& Value() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }
    T& Value() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    void Reset()
    {
        if (hasValue) {
            Value().~T();
            hasValue = false;
        }
    }

    union {
        double alignment;
        char bytes[32];
    } AlignedBuffer;     // +0x00
    bool hasValue;       // +0x20
};

template <class T>
class BSTValueEvent {
public:
    BSTOptional<T> OptionalValue;
};

struct PlayerActiveEffectIconsEvent : public BSTValueEvent<PlayerActiveEffectIcons> {};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<PlayerActiveEffectIcons> OptionalValue;     // +0x00
        bool EventReceived;     // +0x28
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x38
};

// src: PC_PDB_2019 0x140a08da0
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<PlayerActiveEffectIconsEvent>::BSTEventValueData
BSTValueEventSink<PlayerActiveEffectIconsEvent>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTEventValueData result(EventDataStruct);
    if (IsActionSet(eActionFlag, kClearEventReceived)) {
        EventDataStruct.EventReceived = false;
    }
    if (IsActionSet(eActionFlag, kClearValue)) {
        EventDataStruct.OptionalValue.Reset();
    }
    return result;
}
}   // namespace ns_BSTValueEventSink_PlayerActiveEffectIconsEvent_CopyEventData

// @f4 0x140a09490
namespace ns_BSTValueEventSink_PlayerActiveEffectIconsEvent_OnEventReceived {
struct PlayerActiveEffectIcons {
    PlayerActiveEffectIcons(const PlayerActiveEffectIcons& rhs);
    PlayerActiveEffectIcons& operator=(const PlayerActiveEffectIcons& rhs);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};
template <class T>
class BSTOptional {
public:
    BSTOptional& operator=(const BSTOptional& rhs) {
        if (&rhs != this) {
            if (rhs.bHasValue) {
                if (bHasValue) {
                    value = rhs.value;
                } else {
                    ::new (&value) T(rhs.value);
                    bHasValue = true;
                }
            } else if (bHasValue) {
                bHasValue = false;
            }
        }
        return *this;
    }
    T value;          // 00
    bool bHasValue;   // 20
};
struct PlayerActiveEffectIconsEvent {};
template <class Evt>
class BSTValueEventSink {
public:
    virtual ~BSTValueEventSink();
private:
    void OnEventReceived(const BSTOptional<PlayerActiveEffectIcons>& arRHS);
public:
    BSTOptional<PlayerActiveEffectIcons> optValue;   // 08
    bool bChanged;                                   // 30
    uint8_t unk31;
    uint16_t unk32;
    uint32_t unk34;
    BSSpinLock kLock;                                // 38
};

// src: PC_PDB_2019 0x140a09490
template <>
void BSTValueEventSink<PlayerActiveEffectIconsEvent>::OnEventReceived(const BSTOptional<PlayerActiveEffectIcons>& arRHS) {
    BSAutoLock<BSSpinLock> kLocker(kLock);
    optValue = arRHS;
    bChanged = true;
}
}   // namespace ns_BSTValueEventSink_PlayerActiveEffectIconsEvent_OnEventReceived

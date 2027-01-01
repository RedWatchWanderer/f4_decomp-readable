// Functions of game/interface/hud/HUDPlayerHealthMeter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <new>
#include "BSTArray.h"
#include "BSTEventSink.h"
#include "shared/BSTValueRequestEvent.h"
#include "types/CurrentRadsPercentOfLethal.h"

// @f4 0x140a81ac0  game/interface/hud/HUDPlayerHealthMeter.cpp:75
namespace ns_HUDPlayerHealthMeter_UpdateRadsBar {
template <class T>
class BSTOptional
{
public:
	BSTOptional() : hasValue(false) {}
	BSTOptional(const BSTOptional& arOptional) : hasValue(false)
	{
		if (arOptional.hasValue)
		{
			new (&AlignedBuffer) T(arOptional.AlignedBuffer);
			hasValue = true;
		}
	}
	~BSTOptional() { Reset(); }
	BSTOptional& operator=(const BSTOptional& arOptional)
	{
		hasValue = false;
		if (arOptional.hasValue)
		{
			new (&AlignedBuffer) T(arOptional.AlignedBuffer);
			hasValue = true;
		}
		return *this;
	}

	void Reset()
	{
		if (hasValue)
		{
			hasValue = false;
		}
	}

	bool HasValue() const { return hasValue; }
	const T& Value() const { return AlignedBuffer; }

	T AlignedBuffer;
	bool hasValue;
};


// A value event as the sink hands it out: the latest value (if any) and whether it changed since the last read.
template <class T>
struct BSTValueEvent
{
	BSTValueEvent() : EventReceived(false) {}

	BSTOptional<float> OptionalValue;
	bool EventReceived;
};

template <class T>
class BSTValueEventSink
{
public:
	virtual ~BSTValueEventSink();

	// Takes the pending event, leaving the sink clean.
	void ConsumeEvent(BSTValueEvent<T>& arEvent)
	{
		BSAutoLock<BSSpinLock> lock(DataLock);
		arEvent.OptionalValue = OptionalValue;
		arEvent.EventReceived = EventDataStruct_EventReceived;
		EventDataStruct_EventReceived = false;
		OptionalValue.Reset();
	}

	BSTOptional<float> OptionalValue;
	bool EventDataStruct_EventReceived;
	BSSpinLock DataLock;
};

class BSGFxObject
{
public:
	void SetMemberFloat(const char* apName, float afValue);

	unsigned char pad00[0x38];
};

class BSTEventSinkBase
{
public:
	virtual ~BSTEventSinkBase();
};

class BSGFxShaderFXTarget : public BSTEventSinkBase, public BSGFxObject
{
};

class HUDPlayerHealthMeter
{
public:
	void UpdateRadsBar();

	unsigned char pad00[0x408];
	BSGFxShaderFXTarget RadsBar_mc;
	unsigned char pad448[0x4d0 - 0x448];
	BSTValueEventSink<CurrentRadsPercentOfLethal> RadsPercentOfLethal;
};

// src: PC_PDB_2019 0x140a81ac0
void HUDPlayerHealthMeter::UpdateRadsBar()
{
	BSTValueEvent<CurrentRadsPercentOfLethal> radsEvent;
	RadsPercentOfLethal.ConsumeEvent(radsEvent);
	if (radsEvent.EventReceived)
	{
		if (radsEvent.OptionalValue.HasValue())
		{
			RadsBar_mc.SetMemberFloat("Percent", radsEvent.OptionalValue.Value());
		}
		else
		{
			RadsBar_mc.SetMemberFloat("Percent", 0.0f);
		}
	}
}
}   // namespace ns_HUDPlayerHealthMeter_UpdateRadsBar

// @f4 0x140a825a0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_CurrentRadsPercentOfLethal_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct CurrentRadsPercentOfLethal;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal;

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
    class EventSource<CurrentRadsPercentOfLethal> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<CurrentRadsPercentOfLethal> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal = static_cast<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_CurrentRadsPercentOfLethal_ctor

// @f4 0x140a82650  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ctor_CurrentRadsPercentOfLethal {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct CurrentRadsPercentOfLethal;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal;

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
    class EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_CurrentRadsPercentOfLethal

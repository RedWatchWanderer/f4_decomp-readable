// Functions of game/misc/calendar in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140d1e3b0
namespace ns_Calendar_ComputeDaysbetween {
struct TESGlobal
{
	char reserved[0x30];
	float fValue;
};

struct Calendar
{
	char reserved[8];
	TESGlobal* pGameYear;
	TESGlobal* pGameMonth;
	TESGlobal* pGameDay;
	TESGlobal* pGameHour;
	TESGlobal* pGameDaysPassed;
	TESGlobal* pTimeScale;
	unsigned int iMidnightsPassed;
	float fRawDaysPassed;

	int ComputeDaysbetween(int aiday, int aimonth, int aiyear) const; // src: PC_PDB_2019 0x140d1e3b0
};

extern "C" unsigned short Date_GetDaysInMonth(int month); // Date::GetDaysBeforeMonth

int Calendar::ComputeDaysbetween(int aiday, int aimonth, int aiyear) const
{
	if (aiday == 0 && aimonth == 0 && aiyear == 0)
		return 0;

	float fValue = pGameDay->fValue;
	float monthValue = pGameMonth->fValue;
	float yearValue = pGameYear->fValue;
	unsigned short daysInMonth = Date_GetDaysInMonth((char)aimonth);

	if (aiyear == 0)
		aiyear = (int)yearValue;
	if (aimonth == 0)
		aimonth = (int)monthValue;
	if (aiday == 0)
		aiday = (int)fValue;

	int currentYear = (int)yearValue;

	int result;
	if (aiyear == currentYear)
	{
		int targetMonth = (int)monthValue;
		if (aimonth == targetMonth)
		{
			result = (int)fValue - aiday;
		}
		else
		{
			int nextMonth = aimonth + 1;
			result = (int)daysInMonth - aiday;
			while (nextMonth != targetMonth)
			{
				if (nextMonth > 12)
					nextMonth = 1;
				result += Date_GetDaysInMonth((char)nextMonth++);
			}
			if ((__int64)(result) & 1) { result += (int)fValue; } else { result += (int)fValue; }
		}
	}
	else
	{
		int targetMonth = (int)monthValue;
		int dayValue = (int)fValue;
		result = (int)daysInMonth - aiday;
		int nextMonth = aimonth + 1;
		do
		{
			while (nextMonth != targetMonth)
			{
				if (nextMonth > 12)
				{
					++aiyear;
					nextMonth = 1;
				}
				result += Date_GetDaysInMonth((char)nextMonth++);
			}
			++aiyear;
			result += dayValue;
		} while (aiyear != currentYear);
	}
	return result;
}
}   // namespace ns_Calendar_ComputeDaysbetween

// @f4 0x140d1e560
namespace ns_Calendar_GetOrdinalSuffix {
extern "C" void* sFirstOrdSuffix_uValue_str;
extern "C" void* sSecondOrdSuffix_uValue_str;
extern "C" void* sThirdOrdSuffix_uValue_str;
extern "C" void* sDefaultOrdSuffix_uValue_str;

// Maps the value's tens/units digits to a table.
extern "C" void* Calendar_GetOrdinalSuffix(void* unused, int8_t value)
{
    switch (value % 10)
    {
    case 1:
        return (value % 100 == 11) ? sDefaultOrdSuffix_uValue_str : sFirstOrdSuffix_uValue_str;
    case 2:
        return (value % 100 == 12) ? sDefaultOrdSuffix_uValue_str : sSecondOrdSuffix_uValue_str;
    case 3:
        return (value % 100 == 13) ? sDefaultOrdSuffix_uValue_str : sThirdOrdSuffix_uValue_str;
    default:
        return sDefaultOrdSuffix_uValue_str;
    }
}
}   // namespace ns_Calendar_GetOrdinalSuffix

// @f4 0x140d1e620
namespace ns_DaysPassed_QEventSource {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140d1e620 {
public:
    BSTEventSource_140d1e620() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t S2_calendar;
extern BSTEventSource_140d1e620 evtSource_calendar;
void atexit_DaysPassed_anonymous_namespace_QEventSource_evtSource();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_140d1e620* GetEventSource()
{
    if (!(S2_calendar & 1)) {
        S2_calendar |= 1;
        evtSource_calendar.BSTEventSource_140d1e620::BSTEventSource_140d1e620();
        atexit_atonexit(atexit_DaysPassed_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_calendar;
}
}   // namespace ns_DaysPassed_QEventSource

// @f4 0x140d1e6c0
namespace ns_DaysPassed_NotifyOfDaysPassed {
void* DaysPassed_QEventSource();
void BSTEventSource_DaysPassed_Event_Notify(void* apThis, int* apValue);

void DaysPassed_NotifyOfDaysPassed(int aiValue)
{
	int iValue = aiValue;
	BSTEventSource_DaysPassed_Event_Notify(DaysPassed_QEventSource(), &iValue);
}
}   // namespace ns_DaysPassed_NotifyOfDaysPassed

// @f4 0x140d1e6f0
namespace ns_HourPassed_QEventSource {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140d1e6f0 {
public:
    BSTEventSource_140d1e6f0() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t S3_calendar;
extern BSTEventSource_140d1e6f0 evtSource_calendar_2;
void atexit_HourPassed_anonymous_namespace_QEventSource_evtSource();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_140d1e6f0* GetEventSource()
{
    if (!(S3_calendar & 1)) {
        S3_calendar |= 1;
        evtSource_calendar_2.BSTEventSource_140d1e6f0::BSTEventSource_140d1e6f0();
        atexit_atonexit(atexit_HourPassed_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_calendar_2;
}
}   // namespace ns_HourPassed_QEventSource

// @f4 0x140d1e790
namespace ns_HourPassed_NotifyOfHourPassed {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* HourPassed_QEventSource();
void BSTEventSource_HourPassed_Event_Notify(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void HourPassed_NotifyOfHourPassed()
{
    Scratch scratch;
    BSTEventSource_HourPassed_Event_Notify(HourPassed_QEventSource(), &scratch);
}
}   // namespace ns_HourPassed_NotifyOfHourPassed

// @f4 0x140d1e860
namespace ns_BSTArray_ConstructItems_u_int_u_int_BSTEventSink_DaysPassed_Event {
// Fills count consecutive pointer slots of an array's heap block, starting at index, with a copy of *value.

void BSTArray_ConstructItems_u_int_u_int_BSTEventSink_DaysPassed_Event(BSTArrayHeapAllocator* block, uint32_t index, uint32_t count, void* const* value)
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
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_BSTEventSink_DaysPassed_Event

// @f4 0x140d1e890
namespace ns_BSTArray_ConstructItems_u_int_u_int_BSTEventSink_HourPassed_Event {
// Fills count consecutive pointer slots of an array's heap block, starting at index, with a copy of *value.

void BSTArray_ConstructItems_u_int_u_int_BSTEventSink_HourPassed_Event(BSTArrayHeapAllocator* block, uint32_t index, uint32_t count, void* const* value)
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
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_BSTEventSink_HourPassed_Event

// @f4 0x140d1e8c0
namespace ns_Find_calendar {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_calendar(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_calendar

// @f4 0x140d1e910
namespace ns_Find_calendar_2 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_calendar_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_calendar_2

// @f4 0x140d1e960
namespace ns_Find_calendar_3 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_calendar_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_calendar_3

// @f4 0x140d1e9b0
namespace ns_Find_calendar_4 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_calendar_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_calendar_4

// @f4 0x140d1ea00
namespace ns_IsInArray_calendar {
struct BSTEventSinkDaysPassed_Event;  // BSTEventSink<DaysPassed::Event>

// BSTArray<BSTEventSink<DaysPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDaysPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<DaysPassed::Event>*, BSTEventSink<DaysPassed::Event>*>: tells whether two items are the same.
struct BSTEventSinkDaysPassed_EventEqualFunctor {
    bool operator()(const BSTEventSinkDaysPassed_Event* a, const BSTEventSinkDaysPassed_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkDaysPassed_EventPtrArray& array, BSTEventSinkDaysPassed_Event*& key, BSTEventSinkDaysPassed_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkDaysPassed_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_calendar

// @f4 0x140d1ea60
namespace ns_IsInArray_calendar_2 {
struct BSTEventSinkDaysPassed_Event;  // BSTEventSink<DaysPassed::Event>

// BSTArray<BSTEventSink<DaysPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDaysPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkDaysPassed_EventPtrArray& array, BSTEventSinkDaysPassed_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkDaysPassed_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_calendar_2

// @f4 0x140d1eac0
namespace ns_IsInArray_calendar_3 {
struct BSTEventSinkHourPassed_Event;  // BSTEventSink<HourPassed::Event>

// BSTArray<BSTEventSink<HourPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHourPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<HourPassed::Event>*, BSTEventSink<HourPassed::Event>*>: tells whether two items are the same.
struct BSTEventSinkHourPassed_EventEqualFunctor {
    bool operator()(const BSTEventSinkHourPassed_Event* a, const BSTEventSinkHourPassed_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkHourPassed_EventPtrArray& array, BSTEventSinkHourPassed_Event*& key, BSTEventSinkHourPassed_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkHourPassed_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_calendar_3

// @f4 0x140d1eb20
namespace ns_IsInArray_calendar_4 {
struct BSTEventSinkHourPassed_Event;  // BSTEventSink<HourPassed::Event>

// BSTArray<BSTEventSink<HourPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHourPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkHourPassed_EventPtrArray& array, BSTEventSinkHourPassed_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkHourPassed_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_calendar_4

// @f4 0x140d1eb80
namespace ns_BSTArray_BSTEventSink_DaysPassed_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_DaysPassed_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_DaysPassed_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140d1eba0
namespace ns_BSTArray_BSTEventSink_HourPassed_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_HourPassed_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_HourPassed_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140d1ec00
namespace ns_BSTEventSource_DaysPassed_Event_ctor {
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
struct LockedLists140D1EC00 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D1EC00();
};

// Starts unlocked with empty lists.
LockedLists140D1EC00::LockedLists140D1EC00() : flag(false)
{
}
}   // namespace ns_BSTEventSource_DaysPassed_Event_ctor

// @f4 0x140d1ec70
namespace ns_BSTEventSource_HourPassed_Event_ctor {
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
struct LockedLists140D1EC70 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D1EC70();
};

// Starts unlocked with empty lists.
LockedLists140D1EC70::LockedLists140D1EC70() : flag(false)
{
}
}   // namespace ns_BSTEventSource_HourPassed_Event_ctor

// @f4 0x140d1ed30
namespace ns_BSTArray_BSTEventSink_DaysPassed_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkDaysPassed_Event;  // BSTEventSink<DaysPassed::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<DaysPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDaysPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_DaysPassed_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkDaysPassed_EventPtrArray::BSTArray_BSTEventSink_DaysPassed_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_DaysPassed_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140d1ed70
namespace ns_BSTArray_BSTEventSink_HourPassed_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkHourPassed_Event;  // BSTEventSink<HourPassed::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HourPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHourPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_HourPassed_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHourPassed_EventPtrArray::BSTArray_BSTEventSink_HourPassed_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_HourPassed_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140d1edf0
namespace ns_BSTEventSource_DaysPassed_Event_dtor {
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
void BSTEventSource_DaysPassed_Event_dtor(Object* object) {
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
}   // namespace ns_BSTEventSource_DaysPassed_Event_dtor

// @f4 0x140d1ee90
namespace ns_BSTEventSource_HourPassed_Event_dtor {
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
void BSTEventSource_HourPassed_Event_dtor(Object* object) {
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
}   // namespace ns_BSTEventSource_HourPassed_Event_dtor

// @f4 0x140d1f000
namespace ns_BSTArray_BSTEventSink_DaysPassed_Event_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_DaysPassed_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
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
}   // namespace ns_BSTArray_BSTEventSink_DaysPassed_Event_BSTArrayHeapAllocator_Add

// @f4 0x140d1f060
namespace ns_BSTArray_BSTEventSink_HourPassed_Event_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_HourPassed_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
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
}   // namespace ns_BSTArray_BSTEventSink_HourPassed_Event_BSTArrayHeapAllocator_Add

// @f4 0x140d1f0c0
namespace ns_BSTArray_AddUninitialized_calendar {
struct BSTEventSinkDaysPassed_Event;  // BSTEventSink<DaysPassed::Event>

// BSTArray<BSTEventSink<DaysPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDaysPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkDaysPassed_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkDaysPassed_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_calendar

// @f4 0x140d1f100
namespace ns_BSTArray_AddUninitialized_calendar_2 {
struct BSTEventSinkHourPassed_Event;  // BSTEventSink<HourPassed::Event>

// BSTArray<BSTEventSink<HourPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHourPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHourPassed_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHourPassed_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_calendar_2

// @f4 0x140d1f140
namespace ns_BSTArray_BSTEventSink_DaysPassed_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkDaysPassed_Event;  // BSTEventSink<DaysPassed::Event>

// BSTArray<BSTEventSink<DaysPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDaysPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkDaysPassed_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_DaysPassed_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140d1f170
namespace ns_BSTArray_BSTEventSink_HourPassed_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkHourPassed_Event;  // BSTEventSink<HourPassed::Event>

// BSTArray<BSTEventSink<HourPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHourPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHourPassed_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_HourPassed_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140d1f1a0
namespace ns_BSTArray_DestructItems_calendar {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_calendar()
{
}
}   // namespace ns_BSTArray_DestructItems_calendar

// @f4 0x140d1f1b0
namespace ns_BSTArray_DestructItems_calendar_2 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_calendar_2()
{
}
}   // namespace ns_BSTArray_DestructItems_calendar_2

// @f4 0x140d1f1c0
namespace ns_BSTArray_BSTEventSink_DaysPassed_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkDaysPassed_Event;  // BSTEventSink<DaysPassed::Event>

// BSTArray<BSTEventSink<DaysPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDaysPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkDaysPassed_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkDaysPassed_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_DaysPassed_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x140d1f1f0
namespace ns_BSTArray_BSTEventSink_HourPassed_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkHourPassed_Event;  // BSTEventSink<HourPassed::Event>

// BSTArray<BSTEventSink<HourPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHourPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHourPassed_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkHourPassed_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_HourPassed_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x140d1f220
namespace ns_BSTEventSource_DaysPassed_Event_Notify {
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

    void BSTEventSource_DaysPassed_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_DaysPassed_Event_Notify(const UnknownEvent* event)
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
}   // namespace ns_BSTEventSource_DaysPassed_Event_Notify

// @f4 0x140d1f520
namespace ns_BSTEventSource_HourPassed_Event_Notify {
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

    void BSTEventSource_HourPassed_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_HourPassed_Event_Notify(const UnknownEvent* event)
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
}   // namespace ns_BSTEventSource_HourPassed_Event_Notify

// @f4 0x140d1f820
namespace ns_BSTEventSource_DaysPassed_Event_RegisterSink {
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

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_DaysPassed_Event_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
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
        if (list->Find(sink) == 0xFFFFFFFF)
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
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_DaysPassed_Event_RegisterSink

// @f4 0x140d1f9d0
namespace ns_BSTEventSource_HourPassed_Event_RegisterSink {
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

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_HourPassed_Event_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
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
        if (list->Find(sink) == 0xFFFFFFFF)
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
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_HourPassed_Event_RegisterSink

// @f4 0x140d1fb80
namespace ns_BSTArray_BSTEventSink_DaysPassed_Event_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_DaysPassed_Event_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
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
}   // namespace ns_BSTArray_BSTEventSink_DaysPassed_Event_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140d1fbe0
namespace ns_BSTArray_BSTEventSink_HourPassed_Event_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_HourPassed_Event_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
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
}   // namespace ns_BSTArray_BSTEventSink_HourPassed_Event_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140d1fc40
namespace ns_BSTEventSource_DaysPassed_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_DaysPassed_Event_BSTArrayHeapAllocator_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_BSTEventSink_DaysPassed_Event_BSTArrayHeapAllocator_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_DaysPassed_Event_UnregisterSink

// @f4 0x140d1fde0
namespace ns_BSTEventSource_HourPassed_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_HourPassed_Event_BSTArrayHeapAllocator_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_BSTEventSink_HourPassed_Event_BSTArrayHeapAllocator_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_HourPassed_Event_UnregisterSink

// @f4 0x142a9e990
namespace ns_init_DaySubTag {
class BSFixedString;

extern BSFixedString DaySubTag;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_DaySubTag();

// src: The initializer's string literal supplies the name.
void InitializeDayFixedString()
{
    BSFixedString_ctor_char(&DaySubTag, "Day");
    atexit_atonexit(atexit_DaySubTag);
}
}   // namespace ns_init_DaySubTag

// @f4 0x142a9e9c0
namespace ns_init_Hour12SubTag {
class BSFixedString;

extern BSFixedString Hour12SubTag;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_Hour12SubTag();

// src: The initializer's string literal supplies the name.
void InitializeHour12FixedString()
{
    BSFixedString_ctor_char(&Hour12SubTag, "Hour12");
    atexit_atonexit(atexit_Hour12SubTag);
}
}   // namespace ns_init_Hour12SubTag

// @f4 0x142a9e9f0
namespace ns_init_HourSubTag {
class BSFixedString;

extern BSFixedString HourSubTag;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_HourSubTag();

// src: The initializer's string literal supplies the name.
void InitializeHourFixedString()
{
    BSFixedString_ctor_char(&HourSubTag, "Hour");
    atexit_atonexit(atexit_HourSubTag);
}
}   // namespace ns_init_HourSubTag

// @f4 0x142a9ea20
namespace ns_init_MeridiemSubTag {
class BSFixedString;

extern BSFixedString MeridiemSubTag;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_MeridiemSubTag();

// src: The initializer's string literal supplies the name.
void InitializeMeridiemFixedString()
{
    BSFixedString_ctor_char(&MeridiemSubTag, "Meridiem");
    atexit_atonexit(atexit_MeridiemSubTag);
}
}   // namespace ns_init_MeridiemSubTag

// @f4 0x142a9ea50
namespace ns_init_MinutesSubTag {
class BSFixedString;

extern BSFixedString MinutesSubTag;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_MinutesSubTag();

// src: The initializer's string literal supplies the name.
void InitializeMinutesFixedString()
{
    BSFixedString_ctor_char(&MinutesSubTag, "Minutes");
    atexit_atonexit(atexit_MinutesSubTag);
}
}   // namespace ns_init_MinutesSubTag

// @f4 0x142a9ea80
namespace ns_init_MonthSubTag {
class BSFixedString;

extern BSFixedString MonthSubTag;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_MonthSubTag();

// src: The initializer's string literal supplies the name.
void InitializeMonthFixedString()
{
    BSFixedString_ctor_char(&MonthSubTag, "Month");
    atexit_atonexit(atexit_MonthSubTag);
}
}   // namespace ns_init_MonthSubTag

// @f4 0x142a9eab0
namespace ns_init_MonthWordSubTag {
class BSFixedString;

extern BSFixedString MonthWordSubTag;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_MonthWordSubTag();

// src: The initializer's string literal supplies the name.
void InitializeMonthWordFixedString()
{
    BSFixedString_ctor_char(&MonthWordSubTag, "MonthWord");
    atexit_atonexit(atexit_MonthWordSubTag);
}
}   // namespace ns_init_MonthWordSubTag

// @f4 0x142a9eae0
namespace ns_init_TimeSpanSubTag {
class BSFixedString;

extern BSFixedString TimeSpanSubTag;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_TimeSpanSubTag();

// src: The initializer's string literal supplies the name.
void InitializeTimeSpanFixedString()
{
    BSFixedString_ctor_char(&TimeSpanSubTag, "TimeSpan");
    atexit_atonexit(atexit_TimeSpanSubTag);
}
}   // namespace ns_init_TimeSpanSubTag

// @f4 0x142a9eb10
namespace ns_init_TimerSubTag {
class BSFixedString;

extern BSFixedString TimerSubTag;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_TimerSubTag();

// src: The initializer's string literal supplies the name.
void InitializeTimerFixedString()
{
    BSFixedString_ctor_char(&TimerSubTag, "Timer");
    atexit_atonexit(atexit_TimerSubTag);
}
}   // namespace ns_init_TimerSubTag

// @f4 0x142a9eb40
namespace ns_init_WeekdaySubTag {
class BSFixedString;

extern BSFixedString WeekdaySubTag;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_WeekdaySubTag();

// src: The initializer's string literal supplies the name.
void InitializeWeekdayFixedString()
{
    BSFixedString_ctor_char(&WeekdaySubTag, "Weekday");
    atexit_atonexit(atexit_WeekdaySubTag);
}
}   // namespace ns_init_WeekdaySubTag

// @f4 0x142a9eb70
namespace ns_init_YearSubTag {
class BSFixedString;

extern BSFixedString YearSubTag;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_YearSubTag();

// src: The initializer's string literal supplies the name.
void InitializeYearFixedString()
{
    BSFixedString_ctor_char(&YearSubTag, "Year");
    atexit_atonexit(atexit_YearSubTag);
}
}   // namespace ns_init_YearSubTag

// @f4 0x142bd9180
namespace ns_atexit_DaySubTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DaySubTag;
void BSFixedString_dtor(void *object);

void atexit_DaySubTag() { BSFixedString_dtor(&DaySubTag); }
}   // namespace ns_atexit_DaySubTag

// @f4 0x142bd9190
namespace ns_atexit_Hour12SubTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Hour12SubTag;
void BSFixedString_dtor(void *object);

void atexit_Hour12SubTag() { BSFixedString_dtor(&Hour12SubTag); }
}   // namespace ns_atexit_Hour12SubTag

// @f4 0x142bd91a0
namespace ns_atexit_HourSubTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HourSubTag;
void BSFixedString_dtor(void *object);

void atexit_HourSubTag() { BSFixedString_dtor(&HourSubTag); }
}   // namespace ns_atexit_HourSubTag

// @f4 0x142bd91b0
namespace ns_atexit_MeridiemSubTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MeridiemSubTag;
void BSFixedString_dtor(void *object);

void atexit_MeridiemSubTag() { BSFixedString_dtor(&MeridiemSubTag); }
}   // namespace ns_atexit_MeridiemSubTag

// @f4 0x142bd91c0
namespace ns_atexit_MinutesSubTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MinutesSubTag;
void BSFixedString_dtor(void *object);

void atexit_MinutesSubTag() { BSFixedString_dtor(&MinutesSubTag); }
}   // namespace ns_atexit_MinutesSubTag

// @f4 0x142bd91d0
namespace ns_atexit_MonthSubTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MonthSubTag;
void BSFixedString_dtor(void *object);

void atexit_MonthSubTag() { BSFixedString_dtor(&MonthSubTag); }
}   // namespace ns_atexit_MonthSubTag

// @f4 0x142bd91e0
namespace ns_atexit_MonthWordSubTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MonthWordSubTag;
void BSFixedString_dtor(void *object);

void atexit_MonthWordSubTag() { BSFixedString_dtor(&MonthWordSubTag); }
}   // namespace ns_atexit_MonthWordSubTag

// @f4 0x142bd91f0
namespace ns_atexit_TimeSpanSubTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TimeSpanSubTag;
void BSFixedString_dtor(void *object);

void atexit_TimeSpanSubTag() { BSFixedString_dtor(&TimeSpanSubTag); }
}   // namespace ns_atexit_TimeSpanSubTag

// @f4 0x142bd9200
namespace ns_atexit_TimerSubTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TimerSubTag;
void BSFixedString_dtor(void *object);

void atexit_TimerSubTag() { BSFixedString_dtor(&TimerSubTag); }
}   // namespace ns_atexit_TimerSubTag

// @f4 0x142bd9210
namespace ns_atexit_WeekdaySubTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WeekdaySubTag;
void BSFixedString_dtor(void *object);

void atexit_WeekdaySubTag() { BSFixedString_dtor(&WeekdaySubTag); }
}   // namespace ns_atexit_WeekdaySubTag

// @f4 0x142bd9220
namespace ns_atexit_YearSubTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char YearSubTag;
void BSFixedString_dtor(void *object);

void atexit_YearSubTag() { BSFixedString_dtor(&YearSubTag); }
}   // namespace ns_atexit_YearSubTag

// @f4 0x142bd9230
namespace ns_atexit_DaysPassed_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_calendar(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_calendar;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_calendar;
extern ElementArray evtSource_pSinksA_pBuffer_calendar;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_calendar(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_DaysPassed_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_calendar);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_calendar);
    DestroyArray(&evtSource_pSinksA_pBuffer_calendar);
}
}   // namespace ns_atexit_DaysPassed_anonymous_namespace_QEventSource_evtSource

// @f4 0x142bd9320
namespace ns_atexit_HourPassed_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_calendar_2(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_calendar_2;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_calendar_2;
extern ElementArray evtSource_pSinksA_pBuffer_calendar_2;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_calendar_2(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_HourPassed_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_calendar_2);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_calendar_2);
    DestroyArray(&evtSource_pSinksA_pBuffer_calendar_2);
}
}   // namespace ns_atexit_HourPassed_anonymous_namespace_QEventSource_evtSource

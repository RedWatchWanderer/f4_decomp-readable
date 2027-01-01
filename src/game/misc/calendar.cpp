// Functions of game/misc/calendar in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <math.h>
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/BSTArrayIterator.h"
#include "shared/EventSourceSpinLock.h"
#include "shared/Scratch.h"
#include "types/Calendar.h"
#include "enums/CALENDAR_MONTH.h"

template <class L, class R> struct ArrayEqualFunctor;
template <class T0> class BSTEventSink;
namespace DaysPassed { struct Event; }
namespace HourPassed { struct Event; }

// @f4 0x140d1d6c0  game/misc/Calendar.cpp:35
namespace ns_DaysPassed_RegisterSink {
struct Object;
struct Owner;
Owner* DaysPassed_QEventSource(Object* object);
void BSTEventSource_DaysPassed_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void DaysPassed_RegisterSink(Object* apSink)
{
    BSTEventSource_DaysPassed_Event_RegisterSink(DaysPassed_QEventSource(apSink), apSink);
}
}   // namespace ns_DaysPassed_RegisterSink

// @f4 0x140d1d6f0  game/misc/Calendar.cpp:40
namespace ns_DaysPassed_UnregisterSink {
struct Object;
struct Owner;
Owner* DaysPassed_QEventSource(Object* object);
void BSTEventSource_DaysPassed_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void DaysPassed_UnregisterSink(Object* apSink)
{
    BSTEventSource_DaysPassed_Event_UnregisterSink(DaysPassed_QEventSource(apSink), apSink);
}
}   // namespace ns_DaysPassed_UnregisterSink

// @f4 0x140d1d720  game/misc/Calendar.cpp:61
namespace ns_HourPassed_RegisterSink {
struct Object;
struct Owner;
Owner* HourPassed_QEventSource(Object* object);
void BSTEventSource_HourPassed_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void HourPassed_RegisterSink(Object* apSink)
{
    BSTEventSource_HourPassed_Event_RegisterSink(HourPassed_QEventSource(apSink), apSink);
}
}   // namespace ns_HourPassed_RegisterSink

// @f4 0x140d1d750  game/misc/Calendar.cpp:66
namespace ns_HourPassed_UnregisterSink {
struct Object;
struct Owner;
Owner* HourPassed_QEventSource(Object* object);
void BSTEventSource_HourPassed_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void HourPassed_UnregisterSink(Object* apSink)
{
    BSTEventSource_HourPassed_Event_UnregisterSink(HourPassed_QEventSource(apSink), apSink);
}
}   // namespace ns_HourPassed_UnregisterSink

// @f4 0x140d1d780  game/misc/Calendar.cpp:78
namespace ns_Calendar_ctor {
class Calendar;
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;

class TESForm {
public:
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

class TESGlobal : public TESForm {
public:
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t cFormEditorID_pString;
    uint64_t unk28;
    float value;
};

class Calendar {
public:
    Calendar();

    uint64_t singletonBase;
    TESGlobal* pGameYear;
    TESGlobal* pGameMonth;
    TESGlobal* pGameDay;
    TESGlobal* pGameHour;
    TESGlobal* pGameDaysPassed;
    TESGlobal* pTimeScale;
    uint32_t iMidnightsPassed;
    float fRawDaysPassed;
};

// src: PC_PDB_2019 0x140d1d780
Calendar::Calendar() {
    BSTSingletonSDMBase_pinstanceS_Calendar = this;
    pGameYear = static_cast<TESGlobal*>(TESForm::GetFormByNumericID(0x35));
    pGameMonth = static_cast<TESGlobal*>(TESForm::GetFormByNumericID(0x36));
    pGameDay = static_cast<TESGlobal*>(TESForm::GetFormByNumericID(0x37));
    pGameHour = static_cast<TESGlobal*>(TESForm::GetFormByNumericID(0x38));
    pGameDaysPassed = static_cast<TESGlobal*>(TESForm::GetFormByNumericID(0x39));
    pTimeScale = static_cast<TESGlobal*>(TESForm::GetFormByNumericID(0x3a));
    pGameDaysPassed->value += pGameHour->value * (1.0f / 24.0f);
    iMidnightsPassed = 0;
    fRawDaysPassed = 0.0f;
}
}   // namespace ns_Calendar_ctor

// @f4 0x140d1d820  game/misc/Calendar.cpp:99
namespace ns_Calendar_dtor {
extern char* BSTSingletonSDMBase_pinstanceS_Calendar;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void Calendar_dtor(Calendar* self)
{
    self->pGameYear = nullptr;
    self->pGameMonth = nullptr;
    self->pGameDay = nullptr;
    self->pGameHour = nullptr;
    self->pGameDaysPassed = nullptr;
    self->pTimeScale = nullptr;
    BSTSingletonSDMBase_pinstanceS_Calendar = 0;
}
}   // namespace ns_Calendar_dtor

// @f4 0x140d1d9f0  game/misc/Calendar.cpp:233
// Data record holding a float value at offset 0x30.
struct ValueRecord {
    uint8_t pad[0x30];
    float fValue;
};

// Wrapper holding an optional record pointer at offset 8.
struct ValueRecordHolder {
    void* vtbl;
    ValueRecord* pGameYear;
};

// Returns the record's value truncated to an integer, or 77 when there is no record.
int64_t Calendar_GetYear(ValueRecordHolder* holder)
{
    ValueRecord* record = holder->pGameYear;
    if (record)
        return (int64_t)record->fValue;
    return 77;
}

// @f4 0x140d1da10  game/misc/Calendar.cpp:240
// Calendar_GetSeason: 132 bytes, no callees.  Q9: provenance unknown, kept by address.
struct D1DA10Value {
    int64_t unk00;
    int64_t SourceFiles;
    int64_t unk10;
    int64_t unk18;
    int64_t cFormEditorID_pString;
    int64_t unk28;
    float fValue;
};

struct D1DA10Owner {
    int64_t unk00;
    int64_t pGameYear;
    D1DA10Value* pGameMonth;
};

int Calendar_GetSeason(D1DA10Owner* self)
{
    D1DA10Value* p = self->pGameMonth;
    int eretval = 0;
    int selector;
    if (p)
        selector = static_cast<uint16_t>(static_cast<int64_t>(p->fValue));
    else
        selector = 8;

    switch (selector) {
    case 1:
    case 2:
    case 12:
        eretval = 3;
        break;
    case 6:
    case 7:
    case 8:
        eretval = 1;
        break;
    case 9:
    case 10:
    case 11:
        eretval = 2;
        break;
    }
    return eretval;
}

// @f4 0x140d1daa0  game/misc/Calendar.cpp:275
struct Calendar_GetMonth_Data
{
    uint8_t unk00[0x30];
    float   fValue; // 0x30
};

// Reasoned: the data's value (0x10) as a 16-bit count, or 8 without data.
struct Calendar_GetMonth_Owner
{
    uint32_t Calendar_GetMonth() const;

    uint8_t             unk00[0x10];
    Calendar_GetMonth_Data* data; // 0x10
};

uint32_t Calendar_GetMonth_Owner::Calendar_GetMonth() const
{
    if (data)
        return (uint16_t)data->fValue;
    return MONTH_AUGUST;
}

// @f4 0x140d1dac0  game/misc/Calendar.cpp:282
extern "C" {
    extern float real_41880000;
}

struct Calendar_GetDay_Struct {
    uint8_t unk00[0x18];
    void* pGameDay;
};

struct TargetStruct {
    uint8_t unk00[0x30];
    float val;
};

extern "C" int32_t Calendar_GetDay(Calendar_GetDay_Struct* self) {
    void* p = self->pGameDay;

    if (p != nullptr) {
        TargetStruct* target = (TargetStruct*)p;
        return (int32_t)target->val;
    }

    return (int32_t)real_41880000;
}

// @f4 0x140d1dae0  game/misc/Calendar.cpp:289
namespace ns_Calendar_GetHour {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x30.  src: reasoned name
struct TESGlobal {
    char unknown000[0x30];
    float fValue;
};

// An object with an optional part at +0x20.  src: reasoned name
struct Calendar {
    char unknown000[0x20];
    TESGlobal* pGameHour;

    float Calendar_GetHour() const;
};

// The part's value, or the default when there is no part.
float Calendar::Calendar_GetHour() const
{
    return pGameHour ? pGameHour->fValue : 12.0f;
}
}   // namespace ns_Calendar_GetHour

// @f4 0x140d1db00  game/misc/Calendar.cpp:297
namespace ns_Calendar_GetDaysPassed {
extern float real_3f800000; // the default

struct TESGlobal
{
    uint8_t unk00[0x30];
    float   fValue; // 0x30
};

// Reasoned: the data's value (0x28) as an integer, or the default.
struct Calendar
{
    int64_t Calendar_GetDaysPassed() const;

    uint8_t             unk00[0x28];
    TESGlobal* pGameDaysPassed; // 0x28
};

int64_t Calendar::Calendar_GetDaysPassed() const
{
    if (pGameDaysPassed)
        return (int64_t)pGameDaysPassed->fValue;
    return (int64_t)real_3f800000;
}
}   // namespace ns_Calendar_GetDaysPassed

// @f4 0x140d1db20  game/misc/Calendar.cpp:305
namespace ns_Calendar_GetDaysPassedExact {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x30.  src: reasoned name
struct TESGlobal {
    char unknown000[0x30];
    float fValue;
};

// An object with an optional part at +0x28.  src: reasoned name
struct Calendar {
    char unknown000[0x28];
    TESGlobal* pGameDaysPassed;

    float Calendar_GetDaysPassedExact() const;
};

// The part's value, or the default when there is no part.
float Calendar::Calendar_GetDaysPassedExact() const
{
    return pGameDaysPassed ? pGameDaysPassed->fValue : 1.0f;
}
}   // namespace ns_Calendar_GetDaysPassedExact

// @f4 0x140d1dba0  game/misc/Calendar.cpp:322
namespace ns_Calendar_GetHoursPassedExact {
extern float real_3f800000;

struct TESGlobal
{
    char pad[0x30];
    float fValue;
};

struct Calendar
{
    char pad[0x28];
    TESGlobal* pGameDaysPassed;
    float GetHoursPassedExact();
};

// Returns the optional child's value scaled by the global factor, with a unit fallback.
float Calendar::GetHoursPassedExact()
{
    if (pGameDaysPassed) {
        __m128 value = _mm_load_ss(&pGameDaysPassed->fValue);
        __m128 scale = _mm_set_ss(24.0f);
        return _mm_cvtss_f32(_mm_mul_ss(value, scale));
    }
    __m128 fallback = _mm_load_ss(&real_3f800000);
    __m128 scale = _mm_set_ss(24.0f);
    return _mm_cvtss_f32(_mm_mul_ss(fallback, scale));
}
}   // namespace ns_Calendar_GetHoursPassedExact

// @f4 0x140d1dbd0  game/misc/Calendar.cpp:329
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int iMidnightsPassed;
};
int Calendar_GetMidnightsPassed(const UnknownRecord* record)
{
    return record->iMidnightsPassed;
}

// @f4 0x140d1dbe0  game/misc/Calendar.cpp:337
namespace ns_Calendar_GetDayOfTheWeek {

struct TESGlobal
{
    uint8_t unknown000[0x30];
    float fValue;
};

struct Calendar
{
    uint8_t unknown000[0x28];
    TESGlobal* pGameDaysPassed;
    uint32_t GetDayOfTheWeek() const;
};

uint32_t Calendar::GetDayOfTheWeek() const
{
    float value;
    TESGlobal* data = pGameDaysPassed;
    if (data != NULL)
        value = data->fValue;
    else
        value = 1.0f;
    int64_t index = static_cast<int64_t>(value);
    return static_cast<uint32_t>(index) % 7;
}
}   // namespace ns_Calendar_GetDayOfTheWeek

// @f4 0x140d1dc30  game/misc/Calendar.cpp:343
namespace ns_Calendar_GetDayOfWeekString {
struct TESGlobal
{
    uint8_t unknown000[0x30];
    float fValue;
};

struct Calendar
{
    uint8_t unknown000[0x28];
    TESGlobal* pGameDaysPassed;
    const char* GetDayOfWeekString();
};

struct DayEntry
{
    uint8_t unknown000[8];
    const char* name;
};

extern DayEntry* pGSDay[];

const char* Calendar::GetDayOfWeekString()
{
    TESGlobal* holder = pGameDaysPassed;
    float value;
    if (holder != 0)
        value = holder->fValue;
    else
        value = 1.0f;

    int64_t raw = (int64_t)value;
    int day = (int)((uint32_t)raw % 7);

    if (day == -1 || day >= 7)
        return "Bad Day";

    return pGSDay[day]->name;
}
}   // namespace ns_Calendar_GetDayOfWeekString

// @f4 0x140d1dc90  game/misc/Calendar.cpp:111
namespace ns_Calendar_GetTimeScale {
struct TESGlobal
{
    uint8_t unk00[0x30];
    float fValue; // 0x30
};

struct Calendar
{
    float Calendar_GetTimeScale() const;

    uint8_t unk00[0x30];
    TESGlobal* pTimeScale; // 0x30
};

// Returns the inner object's value.
float Calendar::Calendar_GetTimeScale() const
{
    return pTimeScale->fValue;
}
}   // namespace ns_Calendar_GetTimeScale

// @f4 0x140d1deb0  game/misc/Calendar.cpp:498
struct TuningValue {
    char pad00[0x30];
    float value;            // +0x30
};
struct TuningTable {
    void* f00;
    TuningValue* first;         // +0x08
    TuningValue* second;        // +0x10
    TuningValue* third;         // +0x18
    void* f20;
    TuningValue* offset;        // +0x28
};

extern unsigned char real_3f800000_global[]; // float default for TuningTable::offset
extern unsigned char real_41880000_global[]; // float default for TuningTable::third
extern unsigned char BSTSingletonSDMBase_pinstanceS_Calendar_global[]; // TuningTable*
__int64 Date_ctor_ushort(int* out, int a, int b, int c);
void Date_dtor(int* obj);
void Date_operator_assign(__int64 target, __int64 value);
void Date_operator_add_assign(__int64 target, int value);

void Calendar_GetDateFromDaysPassed(__int64 target, float value)
{
    TuningTable* settings = *(TuningTable**)BSTSingletonSDMBase_pinstanceS_Calendar_global;
    TuningValue* s = settings->first;
    unsigned int first = s ? (unsigned int)(__int64)s->value : 77;     // Q14: float goes through __int64 as in the original
    s = settings->second;
    unsigned int second = s ? (unsigned short)(__int64)s->value : 8;
    s = settings->third;
    float third = s ? s->value : *(float*)real_41880000_global;
    {   // Q14: address-taken local lives in a block that ends before the final call
        int obj;
        Date_operator_assign(target, Date_ctor_ushort(&obj, (signed char)(int)third, (unsigned short)second, (unsigned short)first));
        Date_dtor(&obj);
    }
    s = (*(TuningTable**)BSTSingletonSDMBase_pinstanceS_Calendar_global)->offset;
    float offset = s ? s->value : *(float*)real_3f800000_global;
    Date_operator_add_assign(target, (int)(value - offset));
}

// @f4 0x140d1df80  game/misc/Calendar.cpp:514
float Calendar_GetHourFromDaysPassed(float afDaysPassed)
{
    return fmodf(afDaysPassed, 1.0f) * 24.0f;
}

// @f4 0x140d1dfb0  game/misc/Calendar.cpp:522

extern "C" float real_3f800000;

float Calendar::GetMinutesFromDaysPassed(float afDaysPassed)
{
    float a = fmodf(afDaysPassed, 1.0f);
    float fhour = a * 24.0f;
    float c = fmodf(fhour, 1.0f);
    return c * 60.0f;
}


// @f4 0x140d1e3b0  game/misc/Calendar.cpp:354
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

	float fDay = pGameDay->fValue;
	float fMonth = pGameMonth->fValue;
	float fYear = pGameYear->fValue;
	unsigned short sDaysInMonth = Date_GetDaysInMonth((char)aimonth);

	if (aiyear == 0)
		aiyear = (int)fYear;
	if (aimonth == 0)
		aimonth = (int)fMonth;
	if (aiday == 0)
		aiday = (int)fDay;

	int currentYear = (int)fYear;

	int idays;
	if (aiyear == currentYear)
	{
		int targetMonth = (int)fMonth;
		if (aimonth == targetMonth)
		{
			idays = (int)fDay - aiday;
		}
		else
		{
			int nextMonth = aimonth + 1;
			idays = (int)sDaysInMonth - aiday;
			while (nextMonth != targetMonth)
			{
				if (nextMonth > 12)
					nextMonth = 1;
				idays += Date_GetDaysInMonth((char)nextMonth++);
			}
			if ((__int64)(idays) & 1) { idays += (int)fDay; } else { idays += (int)fDay; }
		}
	}
	else
	{
		int targetMonth = (int)fMonth;
		int dayValue = (int)fDay;
		idays = (int)sDaysInMonth - aiday;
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
				idays += Date_GetDaysInMonth((char)nextMonth++);
			}
			++aiyear;
			idays += dayValue;
		} while (aiyear != currentYear);
	}
	return idays;
}
}   // namespace ns_Calendar_ComputeDaysbetween

// @f4 0x140d1e560  game/misc/Calendar.cpp:141
extern "C" void* sFirstOrdSuffix_uValue_str;
extern "C" void* sSecondOrdSuffix_uValue_str;
extern "C" void* sThirdOrdSuffix_uValue_str;
extern "C" void* sDefaultOrdSuffix_uValue_str;

// Maps the value's tens/units digits to a table.
extern "C" void* Calendar_GetOrdinalSuffix(void* unused, int8_t acNum)
{
    switch (acNum % 10)
    {
    case 1:
        return (acNum % 100 == 11) ? sDefaultOrdSuffix_uValue_str : sFirstOrdSuffix_uValue_str;
    case 2:
        return (acNum % 100 == 12) ? sDefaultOrdSuffix_uValue_str : sSecondOrdSuffix_uValue_str;
    case 3:
        return (acNum % 100 == 13) ? sDefaultOrdSuffix_uValue_str : sThirdOrdSuffix_uValue_str;
    default:
        return sDefaultOrdSuffix_uValue_str;
    }
}

// @f4 0x140d1e620  game/misc/Calendar.cpp:28
namespace ns_DaysPassed_QEventSource {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class LocalBSTEventSource {
public:
    LocalBSTEventSource() : cNotifying(false) {}
    EventSourceSpinLock mLock;
    EventSinkArray pSinksA;
    EventSinkArray pPendingRegistersA;
    EventSinkArray pPendingUnregistersA;
    bool cNotifying;
};

extern uint32_t S2_calendar;
extern LocalBSTEventSource evtSource_calendar;
void atexit_DaysPassed_anonymous_namespace_QEventSource_evtSource();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
LocalBSTEventSource* GetEventSource()
{
    if (!(S2_calendar & 1)) {
        S2_calendar |= 1;
        evtSource_calendar.LocalBSTEventSource::LocalBSTEventSource();
        atexit_atonexit(atexit_DaysPassed_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_calendar;
}
}   // namespace ns_DaysPassed_QEventSource

// @f4 0x140d1e6c0  game/misc/Calendar.cpp:45
namespace ns_DaysPassed_NotifyOfDaysPassed {
void* DaysPassed_QEventSource();
void BSTEventSource_DaysPassed_Event_Notify(void* apThis, int* apValue);

void DaysPassed_NotifyOfDaysPassed(int aiDaysPassed)
{
	int iValue = aiDaysPassed;
	BSTEventSource_DaysPassed_Event_Notify(DaysPassed_QEventSource(), &iValue);
}
}   // namespace ns_DaysPassed_NotifyOfDaysPassed

// @f4 0x140d1e6f0  game/misc/Calendar.cpp:54
namespace ns_HourPassed_QEventSource {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class LocalBSTEventSource {
public:
    LocalBSTEventSource() : cNotifying(false) {}
    EventSourceSpinLock mLock;
    EventSinkArray pSinksA;
    EventSinkArray pPendingRegistersA;
    EventSinkArray pPendingUnregistersA;
    bool cNotifying;
};

extern uint32_t S3_calendar;
extern LocalBSTEventSource evtSource_calendar_2;
void atexit_HourPassed_anonymous_namespace_QEventSource_evtSource();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
LocalBSTEventSource* GetEventSource()
{
    if (!(S3_calendar & 1)) {
        S3_calendar |= 1;
        evtSource_calendar_2.LocalBSTEventSource::LocalBSTEventSource();
        atexit_atonexit(atexit_HourPassed_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_calendar_2;
}
}   // namespace ns_HourPassed_QEventSource

// @f4 0x140d1e790  game/misc/Calendar.cpp:71
namespace ns_HourPassed_NotifyOfHourPassed {
struct Manager;

Manager* HourPassed_QEventSource();
void BSTEventSource_HourPassed_Event_Notify(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void HourPassed_NotifyOfHourPassed()
{
    Scratch scratch;
    BSTEventSource_HourPassed_Event_Notify(HourPassed_QEventSource(), &scratch);
}
}   // namespace ns_HourPassed_NotifyOfHourPassed

// @f4 0x140d1e860  bscore/BSTArray.inl:1352
// Fills count consecutive pointer slots of an array's heap block, starting at index, with a copy of *value.

void BSTArray_ConstructItems_DaysPassed(BSTArrayHeapAllocator* block, uint32_t aiStartIndex, uint32_t aiCount, void* const* value)
{
    void** ploc = static_cast<void**>(block->data) + aiStartIndex;
    if (aiCount != 0)
    {
        uint64_t remaining = aiCount;
        do
        {
            new (ploc) void*(*value);
            ++ploc;
        } while (--remaining != 0);
    }
}

// @f4 0x140d1e890  bscore/BSTArray.inl:1352
// Fills count consecutive pointer slots of an array's heap block, starting at index, with a copy of *value.

void BSTArray_ConstructItems_HourPassed(BSTArrayHeapAllocator* block, uint32_t aiStartIndex, uint32_t aiCount, void* const* value)
{
    void** ploc = static_cast<void**>(block->data) + aiStartIndex;
    if (aiCount != 0)
    {
        uint64_t remaining = aiCount;
        do
        {
            new (ploc) void*(*value);
            ++ploc;
        } while (--remaining != 0);
    }
}

// @f4 0x140d1e8c0  bscore/bstarrayalg.h:197
namespace ns_Find_DaysPassed_Event_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_DaysPassed_Event_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSTEventSink<DaysPassed::Event>*,BSTEventSink<DaysPassed::Event>*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_DaysPassed_Event_ArrayEqualFunctor

// @f4 0x140d1e910  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_DaysPassed_Event {
struct BSTArray_BSTEventSink_DaysPassed_Event__ptr {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BSTEventSink_DaysPassed_Event(BSTArray_BSTEventSink_DaysPassed_Event__ptr* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_DaysPassed_Event

// @f4 0x140d1e960  bscore/bstarrayalg.h:197
namespace ns_Find_HourPassed_Event_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_HourPassed_Event_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSTEventSink<HourPassed::Event>*,BSTEventSink<HourPassed::Event>*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_HourPassed_Event_ArrayEqualFunctor

// @f4 0x140d1e9b0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_HourPassed_Event {
struct BSTArray_BSTEventSink_HourPassed_Event__ptr {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BSTEventSink_HourPassed_Event(BSTArray_BSTEventSink_HourPassed_Event__ptr* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_HourPassed_Event

// @f4 0x140d1ea00  bscore/bstarrayalg.h:305
namespace ns_IsInArray_DaysPassed_Event_ArrayEqualFunctor {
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
bool IsInArray(BSTEventSinkDaysPassed_EventPtrArray& arArray, BSTEventSinkDaysPassed_Event*& arValue, BSTEventSinkDaysPassed_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkDaysPassed_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_DaysPassed_Event_ArrayEqualFunctor

// @f4 0x140d1ea60  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_DaysPassed_Event {
struct BSTEventSinkDaysPassed_Event;  // BSTEventSink<DaysPassed::Event>

// BSTArray<BSTEventSink<DaysPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDaysPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkDaysPassed_EventPtrArray& arArray, BSTEventSinkDaysPassed_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkDaysPassed_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_DaysPassed_Event

// @f4 0x140d1eac0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_HourPassed_Event_ArrayEqualFunctor {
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
bool IsInArray(BSTEventSinkHourPassed_EventPtrArray& arArray, BSTEventSinkHourPassed_Event*& arValue, BSTEventSinkHourPassed_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkHourPassed_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_HourPassed_Event_ArrayEqualFunctor

// @f4 0x140d1eb20  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_HourPassed_Event {
struct BSTEventSinkHourPassed_Event;  // BSTEventSink<HourPassed::Event>

// BSTArray<BSTEventSink<HourPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHourPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkHourPassed_EventPtrArray& arArray, BSTEventSinkHourPassed_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkHourPassed_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_HourPassed_Event

// @f4 0x140d1eb80  bscore/BSTArray.inl:43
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

// @f4 0x140d1eba0  bscore/BSTArray.inl:43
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

// @f4 0x140d1ec00  bscore/bstevent.h:126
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
struct BSTEventSource_DaysPassed_Event {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_DaysPassed_Event();
};

// Starts unlocked with empty lists.
BSTEventSource_DaysPassed_Event::BSTEventSource_DaysPassed_Event() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_DaysPassed_Event_ctor

// @f4 0x140d1ec70  bscore/bstevent.h:126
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
struct BSTEventSource_HourPassed_Event {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_HourPassed_Event();
};

// Starts unlocked with empty lists.
BSTEventSource_HourPassed_Event::BSTEventSource_HourPassed_Event() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_HourPassed_Event_ctor

// @f4 0x140d1ed30  bscore/BSTArray.inl:155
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

// @f4 0x140d1ed70  bscore/BSTArray.inl:155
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

struct BSTEventSource_DaysPassed_Event {
    void* vtable;
    ArrayStorage pSinksA;
    ArrayStorage pPendingRegistersA;
    ArrayStorage pPendingUnregistersA;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_DaysPassed_Event_dtor(BSTEventSource_DaysPassed_Event* object) {
    {
        ArrayStorage& array = object->pPendingUnregistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pPendingRegistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pSinksA;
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

struct BSTEventSource_HourPassed_Event {
    void* vtable;
    ArrayStorage pSinksA;
    ArrayStorage pPendingRegistersA;
    ArrayStorage pPendingUnregistersA;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_HourPassed_Event_dtor(BSTEventSource_HourPassed_Event* object) {
    {
        ArrayStorage& array = object->pPendingUnregistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pPendingRegistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pSinksA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_HourPassed_Event_dtor

// @f4 0x140d1f000  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_DaysPassed_Event_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_DaysPassed_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[iindex];
        if (slot) {
            *slot = aValue;
        }
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_DaysPassed_Event_BSTArrayHeapAllocator_Add

// @f4 0x140d1f060  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_HourPassed_Event_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_HourPassed_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[iindex];
        if (slot) {
            *slot = aValue;
        }
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_HourPassed_Event_BSTArrayHeapAllocator_Add

// @f4 0x140d1f0c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_DaysPassed {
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
}   // namespace ns_BSTArray_AddUninitialized_DaysPassed

// @f4 0x140d1f100  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_HourPassed {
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
}   // namespace ns_BSTArray_AddUninitialized_HourPassed

// @f4 0x140d1f140  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_DaysPassed_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkDaysPassed_Event;  // BSTEventSink<DaysPassed::Event>

// BSTArray<BSTEventSink<DaysPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDaysPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkDaysPassed_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_DaysPassed_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140d1f170  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_HourPassed_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkHourPassed_Event;  // BSTEventSink<HourPassed::Event>

// BSTArray<BSTEventSink<HourPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHourPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHourPassed_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_HourPassed_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140d1f1a0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_DaysPassed {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_DaysPassed()
{
}
}   // namespace ns_BSTArray_DestructItems_DaysPassed

// @f4 0x140d1f1b0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_HourPassed {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_HourPassed()
{
}
}   // namespace ns_BSTArray_DestructItems_HourPassed

// @f4 0x140d1f1c0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_DaysPassed_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkDaysPassed_Event;  // BSTEventSink<DaysPassed::Event>

// BSTArray<BSTEventSink<DaysPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDaysPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkDaysPassed_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkDaysPassed_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_DaysPassed_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x140d1f1f0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_HourPassed_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkHourPassed_Event;  // BSTEventSink<HourPassed::Event>

// BSTArray<BSTEventSink<HourPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHourPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHourPassed_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkHourPassed_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_HourPassed_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x140d1f220  bscore/bstevent.h:207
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

namespace DaysPassed {
class Event;
}
class BSTEventSource_DaysPassed_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const DaysPassed::Event* event, BSTEventSource_DaysPassed_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_DaysPassed_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_DaysPassed_Event_Notify(const DaysPassed::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_DaysPassed_Event::BSTEventSource_DaysPassed_Event_Notify(const DaysPassed::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_DaysPassed_Event_Notify

// @f4 0x140d1f520  bscore/bstevent.h:207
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

namespace HourPassed {
class Event;
}
class BSTEventSource_HourPassed_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const HourPassed::Event* event, BSTEventSource_HourPassed_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_HourPassed_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_HourPassed_Event_Notify(const HourPassed::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_HourPassed_Event::BSTEventSource_HourPassed_Event_Notify(const HourPassed::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_HourPassed_Event_Notify

// @f4 0x140d1f820  bscore/bstevent.h:131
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
struct BSTEventSource_DaysPassed_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_DaysPassed_Event_RegisterSink(BSTEventSource_DaysPassed_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_DaysPassed_Event_RegisterSink

// @f4 0x140d1f9d0  bscore/bstevent.h:131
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
struct BSTEventSource_HourPassed_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_HourPassed_Event_RegisterSink(BSTEventSource_HourPassed_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_HourPassed_Event_RegisterSink

// @f4 0x140d1fb80  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BSTEventSink_DaysPassed_Event_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_DaysPassed_Event_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_BSTEventSink_DaysPassed_Event_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140d1fbe0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BSTEventSink_HourPassed_Event_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_HourPassed_Event_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_BSTEventSink_HourPassed_Event_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140d1fc40  bscore/bstevent.h:166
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
    BSSpinLock              mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t                 cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_BSTEventSink_DaysPassed_Event_BSTArrayHeapAllocator_RemoveFast(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_DaysPassed_Event_UnregisterSink

// @f4 0x140d1fde0  bscore/bstevent.h:166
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
    BSSpinLock              mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t                 cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_BSTEventSink_HourPassed_Event_BSTArrayHeapAllocator_RemoveFast(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_HourPassed_Event_UnregisterSink

// @f4 0x142a9e990  game/misc/Calendar.cpp:425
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

// @f4 0x142a9e9c0  game/misc/Calendar.cpp:430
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

// @f4 0x142a9e9f0  game/misc/Calendar.cpp:429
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

// @f4 0x142a9ea20  game/misc/Calendar.cpp:431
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

// @f4 0x142a9ea50  game/misc/Calendar.cpp:432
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

// @f4 0x142a9ea80  game/misc/Calendar.cpp:426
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

// @f4 0x142a9eab0  game/misc/Calendar.cpp:427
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

// @f4 0x142a9eae0  game/misc/Calendar.cpp:433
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

// @f4 0x142a9eb10  game/misc/Calendar.cpp:434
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

// @f4 0x142a9eb40  game/misc/Calendar.cpp:424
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

// @f4 0x142a9eb70  game/misc/Calendar.cpp:428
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
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MinutesSubTag;
void BSFixedString_dtor(void *object);

void atexit_MinutesSubTag() { BSFixedString_dtor(&MinutesSubTag); }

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

void BSTArray_DestructItems_DaysPassed(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_calendar;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_calendar;
extern ElementArray evtSource_pSinksA_pBuffer_calendar;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_DaysPassed(&array->allocator, 0, array->base.size);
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

void BSTArray_DestructItems_HourPassed(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_calendar_2;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_calendar_2;
extern ElementArray evtSource_pSinksA_pBuffer_calendar_2;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_HourPassed(&array->allocator, 0, array->base.size);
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

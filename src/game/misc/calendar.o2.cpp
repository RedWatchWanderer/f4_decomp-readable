// Functions of game/misc/calendar in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x140d1d6c0
namespace ns_DaysPassed_RegisterSink {
struct Object;
struct Owner;
Owner* DaysPassed_QEventSource(Object* object);
void BSTEventSource_DaysPassed_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void DaysPassed_RegisterSink(Object* object)
{
    BSTEventSource_DaysPassed_Event_RegisterSink(DaysPassed_QEventSource(object), object);
}
}   // namespace ns_DaysPassed_RegisterSink

// @f4 0x140d1d6f0
namespace ns_DaysPassed_UnregisterSink {
struct Object;
struct Owner;
Owner* DaysPassed_QEventSource(Object* object);
void BSTEventSource_DaysPassed_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void DaysPassed_UnregisterSink(Object* object)
{
    BSTEventSource_DaysPassed_Event_UnregisterSink(DaysPassed_QEventSource(object), object);
}
}   // namespace ns_DaysPassed_UnregisterSink

// @f4 0x140d1d720
namespace ns_HourPassed_RegisterSink {
struct Object;
struct Owner;
Owner* HourPassed_QEventSource(Object* object);
void BSTEventSource_HourPassed_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void HourPassed_RegisterSink(Object* object)
{
    BSTEventSource_HourPassed_Event_RegisterSink(HourPassed_QEventSource(object), object);
}
}   // namespace ns_HourPassed_RegisterSink

// @f4 0x140d1d750
namespace ns_HourPassed_UnregisterSink {
struct Object;
struct Owner;
Owner* HourPassed_QEventSource(Object* object);
void BSTEventSource_HourPassed_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void HourPassed_UnregisterSink(Object* object)
{
    BSTEventSource_HourPassed_Event_UnregisterSink(HourPassed_QEventSource(object), object);
}
}   // namespace ns_HourPassed_UnregisterSink

// @f4 0x140d1d780
namespace ns_Calendar_ctor {
class Calendar;
extern Calendar* BSTSingletonSDMBase_pinstanceS_34;

class TESForm {
public:
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

class TESGlobal : public TESForm {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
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
    BSTSingletonSDMBase_pinstanceS_34 = this;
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

// @f4 0x140d1d820
namespace ns_Calendar_dtor {
extern char* BSTSingletonSDMBase_pinstanceS_34;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void Calendar_dtor(char* arg0)
{
    *reinterpret_cast<char**>((arg0 + 0x8)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x10)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x18)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x20)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x28)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x30)) = 0;
    BSTSingletonSDMBase_pinstanceS_34 = 0;
}
}   // namespace ns_Calendar_dtor

// @f4 0x140d1d9f0
namespace ns_Calendar_GetYear {
// Data record holding a float value at offset 0x30.
struct ValueRecord {
    uint8_t pad[0x30];
    float value;
};

// Wrapper holding an optional record pointer at offset 8.
struct ValueRecordHolder {
    void* vtbl;
    ValueRecord* record;
};

// Returns the record's value truncated to an integer, or 77 when there is no record.
int64_t Calendar_GetYear(ValueRecordHolder* holder)
{
    ValueRecord* record = holder->record;
    if (record)
        return (int64_t)record->value;
    return 77;
}
}   // namespace ns_Calendar_GetYear

// @f4 0x140d1da10
namespace ns_Calendar_GetSeason {
// Calendar_GetSeason: 132 bytes, no callees.  Q9: provenance unknown, kept by address.
struct D1DA10Value {
    int64_t unk00;
    int64_t unk08;
    int64_t unk10;
    int64_t unk18;
    int64_t unk20;
    int64_t unk28;
    float field;
};

struct D1DA10Owner {
    int64_t unk00;
    int64_t unk08;
    D1DA10Value* ptr;
};

int Calendar_GetSeason(D1DA10Owner* self)
{
    D1DA10Value* p = self->ptr;
    int result = 0;
    int selector;
    if (p)
        selector = static_cast<uint16_t>(static_cast<int64_t>(p->field));
    else
        selector = 8;

    switch (selector) {
    case 1:
    case 2:
    case 12:
        result = 3;
        break;
    case 6:
    case 7:
    case 8:
        result = 1;
        break;
    case 9:
    case 10:
    case 11:
        result = 2;
        break;
    }
    return result;
}
}   // namespace ns_Calendar_GetSeason

// @f4 0x140d1daa0
namespace ns_Calendar_GetMonth {
struct Calendar_GetMonth_Data
{
    uint8_t unk00[0x30];
    float   value; // 0x30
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
        return (uint16_t)data->value;
    return 8;
}
}   // namespace ns_Calendar_GetMonth

// @f4 0x140d1dac0
namespace ns_Calendar_GetDay {
extern "C" {
    extern float real_41880000;
}

struct Calendar_GetDay_Struct {
    uint8_t unk00[0x18];
    void* unk18;
};

struct TargetStruct {
    uint8_t unk00[0x30];
    float val;
};

extern "C" int32_t Calendar_GetDay(Calendar_GetDay_Struct* self) {
    void* p = self->unk18;

    if (p != nullptr) {
        TargetStruct* target = (TargetStruct*)p;
        return (int32_t)target->val;
    }

    return (int32_t)real_41880000;
}
}   // namespace ns_Calendar_GetDay

// @f4 0x140d1dae0
namespace ns_Calendar_GetHour {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x30.  src: reasoned name
struct Part {
    char unknown000[0x30];
    float value;
};

// An object with an optional part at +0x20.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Part* part;

    float Calendar_GetHour() const;
};

// The part's value, or the default when there is no part.
float Owner::Calendar_GetHour() const
{
    return part ? part->value : 12.0f;
}
}   // namespace ns_Calendar_GetHour

// @f4 0x140d1db00
namespace ns_Calendar_GetDaysPassed {
extern float real_3f800000; // the default

struct Calendar_GetDaysPassed_Data
{
    uint8_t unk00[0x30];
    float   value; // 0x30
};

// Reasoned: the data's value (0x28) as an integer, or the default.
struct Calendar_GetDaysPassed_Owner
{
    int64_t Calendar_GetDaysPassed() const;

    uint8_t             unk00[0x28];
    Calendar_GetDaysPassed_Data* data; // 0x28
};

int64_t Calendar_GetDaysPassed_Owner::Calendar_GetDaysPassed() const
{
    if (data)
        return (int64_t)data->value;
    return (int64_t)real_3f800000;
}
}   // namespace ns_Calendar_GetDaysPassed

// @f4 0x140d1db20
namespace ns_Calendar_GetDaysPassedExact {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x30.  src: reasoned name
struct Part {
    char unknown000[0x30];
    float value;
};

// An object with an optional part at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x28];
    Part* part;

    float Calendar_GetDaysPassedExact() const;
};

// The part's value, or the default when there is no part.
float Owner::Calendar_GetDaysPassedExact() const
{
    return part ? part->value : 1.0f;
}
}   // namespace ns_Calendar_GetDaysPassedExact

// @f4 0x140d1dba0
namespace ns_Calendar_GetHoursPassedExact {
extern float real_41c00000;
extern float real_3f800000;

struct Inner
{
    char pad[0x30];
    float value;
};

struct Owner
{
    char pad[0x28];
    Inner* inner;
};

// Returns the optional child's value scaled by the global factor, with a unit fallback.
float Calendar_GetHoursPassedExact(Owner* self)
{
    if (self->inner) {
        __m128 value = _mm_load_ss(&self->inner->value);
        __m128 scale = _mm_load_ss(&real_41c00000);
        return _mm_cvtss_f32(_mm_mul_ss(value, scale));
    }
    __m128 fallback = _mm_load_ss(&real_3f800000);
    __m128 scale = _mm_load_ss(&real_41c00000);
    return _mm_cvtss_f32(_mm_mul_ss(fallback, scale));
}
}   // namespace ns_Calendar_GetHoursPassedExact

// @f4 0x140d1dbd0
namespace ns_Calendar_GetMidnightsPassed {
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
    int unk38;
};
int Calendar_GetMidnightsPassed(const UnknownRecord* record)
{
    return record->unk38;
}
}   // namespace ns_Calendar_GetMidnightsPassed

// @f4 0x140d1dbe0
namespace ns_Calendar_GetDayOfTheWeek {
extern float real_3f800000;

struct Value
{
    uint8_t unknown000[0x30];
    float field030;
};

struct Object
{
    uint8_t unknown000[0x28];
    Value* value;
};

uint32_t Calendar_GetDayOfTheWeek(const Object* object)
{
    float value;
    Value* data = object->value;
    if (data != NULL)
        value = data->field030;
    else
        value = real_3f800000;
    int64_t index = static_cast<int64_t>(value);
    return static_cast<uint32_t>(index) % 7;
}
}   // namespace ns_Calendar_GetDayOfTheWeek

// @f4 0x140d1dc30
namespace ns_Calendar_GetDayOfWeekString {
struct DayHolder
{
    uint8_t unknown000[0x30];
    float value;
};

struct Object
{
    uint8_t unknown000[0x28];
    DayHolder* holder;
};

struct DayEntry
{
    uint8_t unknown000[8];
    const char* name;
};

extern float real_3f800000;
extern DayEntry* pGSDay[];

const char* Calendar_GetDayOfWeekString(Object* object)
{
    DayHolder* holder = object->holder;
    float value;
    if (holder != 0)
        value = holder->value;
    else
        value = real_3f800000;

    int64_t raw = (int64_t)value;
    int day = (int)((uint32_t)raw % 7);

    if (day == -1 || day >= 7)
        return "Bad Day";

    return pGSDay[day]->name;
}
}   // namespace ns_Calendar_GetDayOfWeekString

// @f4 0x140d1dc90
namespace ns_Calendar_GetTimeScale {
struct Inner
{
    uint8_t unk00[0x30];
    float value; // 0x30
};

struct Object
{
    float Calendar_GetTimeScale() const;

    uint8_t unk00[0x30];
    Inner* inner; // 0x30
};

// Returns the inner object's value.
float Object::Calendar_GetTimeScale() const
{
    return inner->value;
}
}   // namespace ns_Calendar_GetTimeScale

// @f4 0x140d1deb0
namespace ns_Calendar_GetDateFromDaysPassed {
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
extern unsigned char BSTSingletonSDMBase_pinstanceS_34_global[]; // TuningTable*
__int64 Date_ctor_u_short_u_short_u_short(int* out, int a, int b, int c);
void Date_dtor(int* obj);
void Date_operator_assign(__int64 target, __int64 value);
void Date_operator_add_assign(__int64 target, int value);

void Calendar_GetDateFromDaysPassed(__int64 target, float value)
{
    TuningTable* settings = *(TuningTable**)BSTSingletonSDMBase_pinstanceS_34_global;
    TuningValue* s = settings->first;
    unsigned int first = s ? (unsigned int)(__int64)s->value : 77;     // Q14: float goes through __int64 as in the original
    s = settings->second;
    unsigned int second = s ? (unsigned short)(__int64)s->value : 8;
    s = settings->third;
    float third = s ? s->value : *(float*)real_41880000_global;
    {   // Q14: address-taken local lives in a block that ends before the final call
        int obj;
        Date_operator_assign(target, Date_ctor_u_short_u_short_u_short(&obj, (signed char)(int)third, (unsigned short)second, (unsigned short)first));
        Date_dtor(&obj);
    }
    s = (*(TuningTable**)BSTSingletonSDMBase_pinstanceS_34_global)->offset;
    float offset = s ? s->value : *(float*)real_3f800000_global;
    Date_operator_add_assign(target, (int)(value - offset));
}
}   // namespace ns_Calendar_GetDateFromDaysPassed

// @f4 0x140d1df80
namespace ns_Calendar_GetHourFromDaysPassed {
float Calendar_GetHourFromDaysPassed(float value)
{
    return fmodf(value, 1.0f) * 24.0f;
}
}   // namespace ns_Calendar_GetHourFromDaysPassed

// @f4 0x140d1dfb0
namespace ns_Calendar_GetMinutesFromDaysPassed {
extern "C" float real_3f800000;
extern "C" float real_41c00000;
extern "C" float real_42700000;

float Calendar_GetMinutesFromDaysPassed(float x)
{
    float a = fmodf(x, real_3f800000);
    float b = a * real_41c00000;
    float c = fmodf(b, real_3f800000);
    return c * real_42700000;
}
}   // namespace ns_Calendar_GetMinutesFromDaysPassed

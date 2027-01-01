// Functions of shared/misc/Date in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "enums/CALENDAR_MONTH.h"
#include "enums/HOLIDAY.h"
#include "layout/Date.h"

// @f4 0x1401ce2e0  shared/misc/Date.cpp:47
namespace ns_Date_ctor {
// Value-initializes a two-halfword struct and returns this.
// src: reasoned
struct Date {
    uint16_t sDate;
    uint16_t sYear;
    Date();
};

Date::Date() : sDate(0), sYear(0) {}
}   // namespace ns_Date_ctor

// @f4 0x1401ce2f0  shared/misc/Date.cpp:57
// src: reasoned (a pair of 16-bit values)
struct WordPair
{
    WordPair(uint16_t asDate, uint16_t asYear);

    uint16_t sDate;  // 0x00
    uint16_t sYear; // 0x02
};

// Constructor.
WordPair::WordPair(uint16_t asDate, uint16_t asYear) : sDate(asDate), sYear(asYear)
{
}

// @f4 0x1401ce310  shared/misc/Date.cpp:68
namespace ns_Date_ctor_ushort_2 {
extern const uint16_t Date_DaysInMonth[];
extern const uint16_t Date_DaysBeforeMonth[];

class Date
{
public:
    Date(uint16_t asDay, uint16_t asMonth, uint16_t asYear);

    uint16_t sDate;
    uint16_t sYear;
};

// src: PC_PDB_2019 0x1401ce310
Date::Date(uint16_t asDay, uint16_t asMonth, uint16_t asYear)
{
    int iDay = asDay - 1;
    if (asMonth > 12)
        asMonth = 12;
    else if (asMonth < 1)
        asMonth = 1;
    int iLast = Date_DaysInMonth[asMonth] - 1;
    sDate = (uint16_t)((iDay < iLast ? iDay : iLast) + Date_DaysBeforeMonth[asMonth]);
    sYear = asYear;
}
}   // namespace ns_Date_ctor_ushort_2

// @f4 0x1401ce380  shared/misc/Date.cpp:77
namespace ns_Date_ctor_2 {
struct Arg1;
struct Date;

struct Arg1
{
	unsigned short sDate;
	unsigned short sYear;
};

struct Date
{
	unsigned short sDate;
	unsigned short sYear;
};

Date* Date_ctor_2(Date* apThis, Arg1* aDate)
{
	apThis->sDate = (unsigned short)aDate->sDate;
	apThis->sYear = (unsigned short)aDate->sYear;
	return apThis;
}
}   // namespace ns_Date_ctor_2

// @f4 0x1401ce3a0  shared/misc/Date.cpp:85
// Does nothing (an empty override or callback).
void Date_dtor()
{
}

// @f4 0x1401ce3b0  shared/misc/Date.cpp:93
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint16_t sDate;
};

// Reads the value through argument 1.
uint16_t Date_GetDate(Owner* p) { return p->sDate; }

// @f4 0x1401ce3c0  shared/misc/Date.cpp:101
struct UnkObject {
    uint16_t sDate;
    uint16_t sYear;
};

unsigned int Date_GetYear(UnkObject* self) {
    return self->sYear;
}

// @f4 0x1401ce3d0  shared/misc/Date.cpp:111
namespace ns_Date_GetFullDate {
struct Date;
struct Arg1;

struct Date
{
	unsigned short sDate;
};

struct Arg1
{
	unsigned __int64 u0;
};

unsigned __int64 Date_CalculateFullDate(unsigned int);

Arg1* Date_GetFullDate(Date* apThis, Arg1* apArg1)
{
	unsigned __int64 r0 = Date_CalculateFullDate(apThis->sDate);
	apArg1->u0 = r0;
	return apArg1;
}
}   // namespace ns_Date_GetFullDate

// @f4 0x1401ce400  shared/misc/Date.cpp:119
namespace ns_Date_GetFullDateYear {
extern "C" uint64_t Date_CalculateFullDate(uint16_t value);

struct FullDateYear {
    uint32_t month;
    uint16_t sDay;
    uint16_t sYear;
};

extern "C" FullDateYear* Date_GetFullDateYear(layout::Date* self, FullDateYear* out)
{
    uint64_t result = Date_CalculateFullDate(self->sDate);
    out->month = static_cast<uint32_t>(result);
    out->sDay = static_cast<uint16_t>(result >> 32);
    out->sYear = self->sYear;
    return out;
}
}   // namespace ns_Date_GetFullDateYear

// @f4 0x1401ce440  shared/misc/Date.cpp:134
struct Date;

struct Date
{
	unsigned short sDate;
    unsigned __int64 GetDay();
};

unsigned __int64 Date_CalculateFullDate(unsigned int);

unsigned __int64 Date::GetDay()
{
	unsigned __int64 r0 = Date_CalculateFullDate(sDate);
	return r0 >> 0x20;
}

// @f4 0x1401ce460  shared/misc/Date.cpp:142
namespace ns_Date_GetMonth {
struct IndexLocation
{
    unsigned int month;
    unsigned short sDay;
};

extern IndexLocation Date_CalculateFullDate(unsigned short value);

IndexLocation Date_GetMonth(const layout::Date* value)
{
    return Date_CalculateFullDate(value->sDate);
}
}   // namespace ns_Date_GetMonth

// @f4 0x1401ce470  shared/misc/Date.cpp:151
// Reasoned: the day of the week of the stored day count.
struct Date_GetDayOfTheWeek_Date
{
    uint16_t Date_GetDayOfTheWeek() const;
    uint16_t sDate;
};

uint16_t Date_GetDayOfTheWeek_Date::Date_GetDayOfTheWeek() const
{
    return (uint16_t)(sDate % 7);
}

// @f4 0x1401ce4a0  shared/misc/Date.cpp:159
namespace ns_Date_IsHoliday {
enum CALENDAR_MONTH { MONTH_NONE=0 };
enum HOLIDAY { HOLIDAY_NONE=-1,HOLIDAY_NEW_LIFE_FESTIVAL=0,HOLIDAY_COUNT=15 };
struct FullDate { CALENDAR_MONTH month;unsigned short sDay; };
extern FullDate Date_Holidays[15];
class Date {
public:
 unsigned short sDate,sYear;
 static FullDate CalculateFullDate(unsigned short);
 static FullDate GetHolidayDate(HOLIDAY holiday) {
  FullDate date;
  date.month=MONTH_NONE;date.sDay=0;
  if(holiday<HOLIDAY_COUNT) { date.month=Date_Holidays[holiday].month;date.sDay=Date_Holidays[holiday].sDay; }
  return date;
 }
 HOLIDAY IsHoliday() const;
};
// src: PC_PDB_2019 0x1401ce4a0
HOLIDAY Date::IsHoliday() const
{
 FullDate fulldateTemp=CalculateFullDate(sDate);
 for(unsigned short i=0;i<HOLIDAY_COUNT;++i) {
  FullDate holidayDate=GetHolidayDate(static_cast<HOLIDAY>(i));
  if(fulldateTemp.month==holidayDate.month && fulldateTemp.sDay==holidayDate.sDay) return static_cast<HOLIDAY>(i);
 }
 return HOLIDAY_NONE;
}
}   // namespace ns_Date_IsHoliday

// @f4 0x1401ce610  shared/misc/Date.cpp:222
namespace ns_Date_operator_assign {
struct Arg1;
struct Date;

struct Arg1
{
	unsigned short sDate;
	unsigned short sYear;
};

struct Date
{
	unsigned short sDate;
	unsigned short sYear;
};

Date* Date_operator_assign(Date* apThis, Arg1* aDate)
{
	apThis->sDate = (unsigned short)aDate->sDate;
	apThis->sYear = (unsigned short)aDate->sYear;
	return apThis;
}
}   // namespace ns_Date_operator_assign

// @f4 0x1401ce630  shared/misc/Date.cpp:234
namespace ns_Date_operator_add_assign {
extern uint16_t Date_sDaysInYear;

struct Date
{
    uint16_t sDate;
    uint16_t sYear;
};

Date* Date_operator_add_assign(Date* time, uint16_t asDays)
{
    time->sDate = (uint16_t)(time->sDate + asDays);
    uint16_t limit = Date_sDaysInYear;
    while (time->sDate > limit)
    {
        time->sDate = (uint16_t)(time->sDate - limit);
        time->sYear = (uint16_t)(time->sYear + 1);
        limit = Date_sDaysInYear;
    }
    return time;
}
}   // namespace ns_Date_operator_add_assign

// @f4 0x1401ce680  shared/misc/Date.cpp:251
namespace ns_Date_operator_sub_assign {
extern "C" uint16_t Date_sDaysInYear;

struct Date_operator_sub_assign_Struct {
    uint16_t unk00;
    uint16_t unk02;
};

extern "C" Date_operator_sub_assign_Struct* Date_operator_sub_assign(Date_operator_sub_assign_Struct* self, uint16_t asDays)
{
    uint16_t value = self->unk00;
    uint16_t diff = static_cast<uint16_t>(value - asDays);
    if (static_cast<int16_t>(diff) < 0) {
        do {
            uint16_t count = self->unk02;
            if (count == 0) {
                break;
            }
            diff = static_cast<uint16_t>(diff + Date_sDaysInYear);
            --count;
            self->unk02 = count;
        } while (static_cast<int16_t>(diff) < 0);
    }
    self->unk00 = static_cast<uint16_t>(value - diff);
    return self;
}
}   // namespace ns_Date_operator_sub_assign

// @f4 0x1401ce6c0  shared/misc/Date.cpp:269
namespace ns_Date_operator_eq {
struct Date
{
    uint16_t sDate;
    uint16_t sYear;
};

extern "C" bool Date_operator_eq(Date* self, Date* aDate)
{
    if (self->sDate == aDate->sDate)
    {
        if (self->sYear == aDate->sYear)
        {
            return true;
        }
    }

    return false;
}
}   // namespace ns_Date_operator_eq

// @f4 0x1401ce6e0  shared/misc/Date.cpp:281
extern "C" bool Date_operator_ne(layout::Date* self, layout::Date* aDate)
{
    if (self->sDate == aDate->sDate && self->sYear == aDate->sYear)
    {
        return false;
    }

    return true;
}

// @f4 0x1401ce700  shared/misc/Date.cpp:293
// Reasoned: a (minor, major) 16-bit version; compares by major (0x02) then minor (0x00).
struct Date_operator_lt_Version
{
    bool Date_operator_lt(const Date_operator_lt_Version& aDate) const;

    uint16_t sDate; // 0x00
    uint16_t sYear; // 0x02
};

bool Date_operator_lt_Version::Date_operator_lt(const Date_operator_lt_Version& aDate) const
{
    if (sYear < aDate.sYear)
        return true;
    if (sYear > aDate.sYear)
        return false;
    return sDate < aDate.sDate ? true : false;
}

// @f4 0x1401ce730  shared/misc/Date.cpp:309
// Reasoned: a (minor, major) 16-bit version; compares by major (0x02) then minor (0x00).
struct Date_operator_le_Version
{
    bool Date_operator_le(const Date_operator_le_Version& aDate) const;

    uint16_t sDate; // 0x00
    uint16_t sYear; // 0x02
};

bool Date_operator_le_Version::Date_operator_le(const Date_operator_le_Version& aDate) const
{
    if (sYear < aDate.sYear)
        return true;
    if (sYear > aDate.sYear)
        return false;
    return sDate <= aDate.sDate ? true : false;
}

// @f4 0x1401ce760  shared/misc/Date.cpp:325
// Reasoned: a (minor, major) 16-bit version; compares by major (0x02) then minor (0x00).
struct Date_operator_gt_Version
{
    bool Date_operator_gt(const Date_operator_gt_Version& aDate) const;

    uint16_t sDate; // 0x00
    uint16_t sYear; // 0x02
};

bool Date_operator_gt_Version::Date_operator_gt(const Date_operator_gt_Version& aDate) const
{
    if (sYear < aDate.sYear)
        return false;
    if (sYear > aDate.sYear)
        return true;
    return sDate > aDate.sDate ? true : false;
}

// @f4 0x1401ce790  shared/misc/Date.cpp:341
namespace ns_Date_operator_ge {
struct Date
{
    uint16_t sDate;
    uint16_t sYear;
};

extern "C" bool Date_operator_ge(Date* self, Date* aDate)
{
    if (self->sYear < aDate->sYear)
    {
        return false;
    }

    if (self->sYear > aDate->sYear)
    {
        return true;
    }

    if (self->sDate >= aDate->sDate)
    {
        return true;
    }

    return false;
}
}   // namespace ns_Date_operator_ge

// @f4 0x1401ce7c0  shared/misc/Date.cpp:358
namespace ns_Date_GetDaysInMonth {
extern const uint16_t Date_DaysInMonth[13];

// The table value for 1..12; any other index gets entry 0.
uint16_t Date_GetDaysInMonth(int aIndex)
{
    if (aIndex < MONTH_JANUARY || aIndex > MONTH_DECEMBER)
        return Date_DaysInMonth[0];
    return Date_DaysInMonth[aIndex];
}
}   // namespace ns_Date_GetDaysInMonth

// @f4 0x1401ce7f0  shared/misc/Date.cpp:373
extern uint16_t Date_DaysBeforeMonth[13];

// Reasoned: the value for 1..12, else the default (entry 0).
uint16_t Date_GetDaysBeforeMonth(int32_t aIndex)
{
    if ((uint32_t)(aIndex - 1) <= 11)
        return Date_DaysBeforeMonth[aIndex];
    return Date_DaysBeforeMonth[0];
}

// @f4 0x1401ce820  shared/misc/Date.cpp:388
namespace ns_Date_GetHolidayDate {
struct FullDate {
  uint32_t month;
  uint16_t sDay;
};
extern const FullDate Date_Holidays[];

// src: reasoned lookup of the compact state for one of fifteen indexed types.
FullDate GetIndexedSmallState(int32_t aIndex) {
  FullDate retVal;
  retVal.month = 0;
  retVal.sDay = 0;
  if (aIndex < HOLIDAY_COUNT) {
    retVal.month = Date_Holidays[aIndex].month;
    retVal.sDay = Date_Holidays[aIndex].sDay;
  }
  return retVal;
}
}   // namespace ns_Date_GetHolidayDate

// @f4 0x1401ce860  shared/misc/Date.cpp:407
namespace ns_Date_GetDaysInYear {
extern uint16_t Date_sDaysInYear;

uint32_t Date_GetDaysInYear()
{
    return Date_sDaysInYear;
}
}   // namespace ns_Date_GetDaysInYear

// @f4 0x1401ce870  shared/misc/Date.cpp:418
namespace ns_Date_CalculateDate_ushort {
extern const uint16_t Date_DaysInMonth[];
extern const uint16_t Date_DaysBeforeMonth[];

// Day of the year (0-based) for a day and month, clamping both.
uint32_t Date_CalculateDate_ushort(uint16_t aDay, uint16_t aMonth) {
    int32_t adjustedDay = aDay - 1;
    uint16_t clamped = aMonth;
    if (clamped > 12) {
        clamped = 12;
    } else if (clamped < 1) {
        clamped = 1;
    }
    int32_t lastDay = Date_DaysInMonth[clamped] - 1;
    return (adjustedDay < lastDay ? adjustedDay : lastDay) + Date_DaysBeforeMonth[clamped];
}
}   // namespace ns_Date_CalculateDate_ushort

// @f4 0x1401ce8c0  shared/misc/Date.cpp:434
namespace ns_Date_CalculateDate_FullDate {
struct CategoryTables
{
    uint8_t unknown000[0x36d9a00];
    uint16_t maxCounts[16];
    uint16_t startIndices[16];
};

extern CategoryTables lambda_1472f570_operator_call_helper;

int Date_CalculateDate_FullDate(uint64_t aFullDate)
{
    int position = (int)(uint16_t)(aFullDate >> 32) - 1;
    uint16_t category = (uint16_t)aFullDate;
    if (category > 12)
        category = 12;
    else if (category < 1)
        category = 1;
    int count = lambda_1472f570_operator_call_helper.maxCounts[category];
    int start = lambda_1472f570_operator_call_helper.startIndices[category];
    --count;
    return ((position < count) ? position : count) + start;
}
}   // namespace ns_Date_CalculateDate_FullDate

// @f4 0x1401ce920  shared/misc/Date.cpp:443
namespace ns_Date_CalculateFullDate {
// Field names: src: PDB 1.10.155 (name)
struct FullDate
{
    uint32_t month;
    uint16_t sDay;
};

extern uint16_t Date_DaysBeforeMonth[];
extern uint16_t Date_sDaysInYear;

class Date
{
public:
    static FullDate CalculateFullDate(uint16_t dayOfYear);
};

// src: PC_PDB_2019 0x1401ce920
FullDate Date::CalculateFullDate(uint16_t aDate)
{
    uint32_t adjustedMonth = 1;
    uint16_t adjustedDate = Date_sDaysInYear - 1;
    if (aDate < adjustedDate)
        adjustedDate = aDate;

    for (; adjustedMonth < 13; ++adjustedMonth) {
        if (adjustedDate < Date_DaysBeforeMonth[adjustedMonth + 1])
            break;
    }

    FullDate fulldateReturn;
    fulldateReturn.month = adjustedMonth;
    fulldateReturn.sDay = adjustedDate - Date_DaysBeforeMonth[adjustedMonth];
    return fulldateReturn;
}
}   // namespace ns_Date_CalculateFullDate

// @f4 0x1401ce9d0  bscore/bscoremath.inl:47
// src: PDB 1.10.155 name BSClamp; description (ours): — clamps a stored unsigned word to an inclusive interval.
void BSClamp_unsigned_short(uint16_t *aVal, uint16_t aMin, uint16_t aMax) {
  if (*aVal > aMax) {
    *aVal = aMax;
  } else if (*aVal < aMin) {
    *aVal = aMin;
  }
}

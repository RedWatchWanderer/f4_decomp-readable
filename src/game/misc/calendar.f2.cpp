// Functions of game/misc/calendar in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <math.h>
#include "TESForm.h"
#include "Setting.h"
#include <emmintrin.h>
#include "types/Calendar.h"
#include "enums/TIMESPAN.h"

// @f4 0x140d1d850  game/misc/Calendar.cpp:178
class BSTEventSource;
class LocalBSTEventSource;
BSTEventSource * GetEventSource();
LocalBSTEventSource * LocalGetEventSource();

uint16_t Date_GetDaysInMonth(int);

void BSTEventSource_DaysPassed_Event_Notify(uint8_t *, uint8_t *);
void BSTEventSource_HourPassed_Event_Notify(uint8_t *, uint8_t *);

// src: PC_PDB_2019 0x140d1d850
void Calendar::Update(float afSeconds)
{
    uint8_t *self = (uint8_t *)this;
    float v1;
    uint16_t sDaysInMonth;
    uint8_t *this_00;
    uint8_t *this_01;
    float fHour;
    float fDay;
    float fMonth;
    uint32_t home_10;

    fHour = afSeconds * *(float *)(*(int64_t *)(self + 0x30) + 0x30) * 0.00027777778f + *(float *)(*(int64_t *)(self + 0x20) + 0x30);
    if (fHour > 24.0f) {
        fDay = *(float *)(*(int64_t *)(self + 0x18) + 0x30);
        fMonth = *(float *)(*(int64_t *)(self + 0x10) + 0x30);
        v1 = *(float *)(*(int64_t *)(self + 8) + 0x30);
        sDaysInMonth = Date_GetDaysInMonth((int)(char)(int)fMonth);
        do {
            fHour = fHour + -24.0f;
            fDay = fDay + 1.0f;
        } while (24.0f < fHour);
        if (fDay > (float)sDaysInMonth) {
            fMonth = fMonth + 1.0f;
            fDay = fDay - (float)sDaysInMonth;
            if (fMonth >= 13.0f) {
                fMonth = fMonth + -12.0f;
                *(float *)(*(int64_t *)(self + 8) + 0x30) = v1 + 1.0f;
            }
            *(float *)(*(int64_t *)(self + 0x10) + 0x30) = fMonth;
        }
        home_10 = 1;
        *(float *)(*(int64_t *)(self + 0x18) + 0x30) = fDay;
        *(int *)(self + 0x38) = *(int *)(self + 0x38) + 1;
        this_00 = ((uint8_t *)(GetEventSource()));
        BSTEventSource_DaysPassed_Event_Notify(this_00,(uint8_t *)&home_10);
        *(float *)(self + 0x3c) = *(float *)(self + 0x3c) + 1.0f;
    }
    *(float *)(*(int64_t *)(self + 0x28) + 0x30) = fHour * 0.041666668f + *(float *)(self + 0x3c);
    *(float *)(*(int64_t *)(self + 0x20) + 0x30) = fHour;
    this_01 = ((uint8_t *)(LocalGetEventSource()));
    BSTEventSource_HourPassed_Event_Notify(this_01,(uint8_t *)&home_10);
    return;
}

// @f4 0x140d1db40  game/misc/Calendar.cpp:313
namespace ns_Calendar_GetHoursPassed {
// src: PC_PDB_2019 0x140d1db40
struct TESGlobal { char pad[0x30]; float fValue; };
class Calendar {
    char pad[0x28];
    TESGlobal* pGameDaysPassed;
public:
    unsigned int GetHoursPassed() const;
};
unsigned int Calendar::GetHoursPassed() const
{
    float fdays = pGameDaysPassed ? pGameDaysPassed->fValue : 1.0f;
    return (unsigned int)floorf(fdays * 24.0f);
}
}   // namespace ns_Calendar_GetHoursPassed

// @f4 0x140d1dca0  game/misc/Calendar.cpp:122
namespace ns_Calendar_GetTimeDateString {
struct BSStringT {
    char* pString;             // +0x00
    uint16_t sLen;             // +0x08
    uint16_t sMaxLen;          // +0x0a
};

class TESGlobal : public TESForm {
public:
    BSStringT cFormEditorID;        // +0x20
    float fValue;               // +0x30
};

class Calendar {
public:
    uint8_t unk00;                // +0x0 (BSTSingletonSDM base state)
    TESGlobal* pGameYear;         // +0x8
    TESGlobal* pGameMonth;        // +0x10
    TESGlobal* pGameDay;          // +0x18
    TESGlobal* pGameHour;         // +0x20
    TESGlobal* pGameDaysPassed;   // +0x28
    TESGlobal* pTimeScale;        // +0x30
    uint32_t iMidnightsPassed;    // +0x38
    float fRawDaysPassed;         // +0x3c

    float GetHour() const { return pGameHour ? pGameHour->fValue : 12.0f; }
    float GetDay() const { return pGameDay ? pGameDay->fValue : 17.0f; }
    unsigned int GetYear() const { return pGameYear ? (unsigned int)pGameYear->fValue : 77; }
    void GetTimeDateString(char* apDest, unsigned int auiMax, bool) const;
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

extern SettingT<GameSettingCollection> sTimeAM;
extern SettingT<GameSettingCollection> sTimePM;

// src: PC_PDB_2019 0x140d1dca0
void Calendar::GetTimeDateString(char* apDest, unsigned int auiMax, bool) const
{
    float fhour = GetHour();
    unsigned char ucHour = (unsigned char)floorf(fhour);
    unsigned char ucMinutes = (unsigned char)floorf((fhour - ucHour) * 60.0f);
    char cDay = (char)GetDay();
    unsigned char ucHour12 = ucHour % 12;
    if (!ucHour12)
        ucHour12 = 12;
    const char* pSuffix = fhour < 12.0f ? sTimeAM.uValue.str : sTimePM.uValue.str;
    FormatTextBuffer(apDest, auiMax, "%d.%02d.2%u    %u:%02u%s", (char)pGameMonth->fValue, cDay, GetYear(),
        ucHour12, ucMinutes, pSuffix);
}
}   // namespace ns_Calendar_GetTimeDateString

// @f4 0x140d1de20  game/misc/Calendar.cpp:457
namespace ns_Calendar_CheckTimeSpan {
struct LocalSetting
{
    char pad00[8];
    float value;            // 0x08
};

struct Range
{
    void* name;                     // 0x00
    LocalSetting* start;       // 0x08
    LocalSetting* end;         // 0x10
};

extern Range pGSTimeSpan[7];
extern LocalSetting* pGSTimeSpan_0_pStart;
extern LocalSetting* pGSTimeSpan_2_pEnd;

bool Calendar_CheckTimeSpan(int aeSpan, float afHour)
{
    if (aeSpan >= TIMESPAN_SUNRISE)
    {
        float fstart = 0.0f;
        float fend = 0.0f;
        if (aeSpan < TIMESPAN_COUNT)
        {
            fstart = pGSTimeSpan[aeSpan].start->value;
            fend = pGSTimeSpan[aeSpan].end->value;
        }
        else if (aeSpan == TIMESPAN_DAY_ANY)
        {
            fstart = pGSTimeSpan_0_pStart->value;
            fend = pGSTimeSpan_2_pEnd->value;
        }
        else if (aeSpan == TIMESPAN_NIGHT_ANY)
        {
            fstart = pGSTimeSpan_2_pEnd->value;
            fend = pGSTimeSpan_0_pStart->value;
        }
        if (fend > fstart)
        {
            if (afHour >= fstart && !(afHour >= fend))
                return true;
            return false;
        }
        if (afHour >= fstart || afHour < fend)
            return true;
        return false;
    }
    return false;
}
}   // namespace ns_Calendar_CheckTimeSpan

// @f4 0x140d1dff0  game/misc/Calendar.cpp:532
namespace ns_Calendar_GetTimeDateStringForValue {
class BSString;
struct BSFixedString {
  const char *pData;
};
struct PackedDate {
  unsigned value;
};
struct SettingString {
  void *methods;
  const char *value;
};
struct DayPart {
  SettingString *label;
  void *startHour;
  void *endHour;
};
extern int FormatBSString(BSString *, const char *, ...);
extern void BSStringT_char_1_DynamicMemoryManagementPol_Set(BSString *, const char *, unsigned);
extern void Date_ctor(PackedDate *);
extern void Date_dtor(PackedDate *);
extern void Calendar_GetDateFromDaysPassed(PackedDate *, float);
extern unsigned short Date_GetDay(PackedDate *);
extern int Date_GetMonth(PackedDate *);
extern unsigned short Date_GetYear(PackedDate *);
extern unsigned short Date_GetDayOfTheWeek(PackedDate *);
extern int FindTimeSpanForHour(float);
extern const char *sTimeAM_uValue_str, *sTimePM_uValue_str, *sTimeHours_uValue_str,
    *sTimeMinutes_uValue_str;
extern SettingString *pGSDay[7];
extern SettingString *pGSMonth[13];
extern DayPart pGSTimeSpan[7];
extern const char *DaySubTag;
extern const char *MonthSubTag;
extern const char *YearSubTag;
extern const char *WeekdaySubTag;
extern const char *MonthWordSubTag;
extern const char *HourSubTag;
extern const char *Hour12SubTag;
extern const char *MinutesSubTag;
extern const char *MeridiemSubTag;
extern const char *TimeSpanSubTag;
extern const char *TimerSubTag;

// Formats a calendar value or elapsed duration for the requested display token.
void Calendar_GetTimeDateStringForValue(const BSFixedString &token, float afValue, BSString *arOutText) {
  if (token.pData == DaySubTag) {
    PackedDate date;
    Date_ctor(&date);
    Calendar_GetDateFromDaysPassed(&date, afValue);
    FormatBSString(arOutText, "%u", unsigned(Date_GetDay(&date)));
    Date_dtor(&date);
  } else if (token.pData == MonthSubTag) {
    PackedDate date;
    Date_ctor(&date);
    Calendar_GetDateFromDaysPassed(&date, afValue);
    FormatBSString(arOutText, "%i", Date_GetMonth(&date));
    Date_dtor(&date);
  } else if (token.pData == YearSubTag) {
    PackedDate date;
    Date_ctor(&date);
    Calendar_GetDateFromDaysPassed(&date, afValue);
    FormatBSString(arOutText, "%u", unsigned(Date_GetYear(&date)));
    Date_dtor(&date);
  } else if (token.pData == WeekdaySubTag) {
    PackedDate date;
    Date_ctor(&date);
    Calendar_GetDateFromDaysPassed(&date, afValue);
    unsigned short sweekday = Date_GetDayOfTheWeek(&date);
    if (sweekday < 7)
      BSStringT_char_1_DynamicMemoryManagementPol_Set(arOutText, pGSDay[sweekday]->value, 0);
    Date_dtor(&date);
  } else if (token.pData == MonthWordSubTag) {
    PackedDate date;
    Date_ctor(&date);
    Calendar_GetDateFromDaysPassed(&date, afValue);
    unsigned short month = static_cast<unsigned short>(Date_GetMonth(&date));
    if (month >= 1 && month <= 12)
      BSStringT_char_1_DynamicMemoryManagementPol_Set(arOutText, pGSMonth[month]->value, 0);
    Date_dtor(&date);
  } else if (token.pData == HourSubTag) {
    int hour = static_cast<int>(fmodf(afValue, 1.f) * 24.f);
    FormatBSString(arOutText, "%i", hour);
  } else if (token.pData == Hour12SubTag) {
    int hour = static_cast<int>(fmodf(afValue, 1.f) * 24.f);
    if (hour > 12)
      hour -= 12;
    if (hour == 0)
      hour = 12;
    FormatBSString(arOutText, "%i", hour);
  } else if (token.pData == MinutesSubTag) {
    float hours = fmodf(afValue, 1.f) * 24.f;
    FormatBSString(arOutText, "%02i", static_cast<int>(fmodf(hours, 1.f) * 60.f));
  } else if (token.pData == MeridiemSubTag) {
    int hour = static_cast<int>(fmodf(afValue, 1.f) * 24.f);
    if (hour < 12)
      BSStringT_char_1_DynamicMemoryManagementPol_Set(arOutText, sTimeAM_uValue_str, 0);
    else
      BSStringT_char_1_DynamicMemoryManagementPol_Set(arOutText, sTimePM_uValue_str, 0);
  } else if (token.pData == TimeSpanSubTag) {
    int period = FindTimeSpanForHour(fmodf(afValue, 1.f) * 24.f);
    if (period != -1)
      BSStringT_char_1_DynamicMemoryManagementPol_Set(arOutText, pGSTimeSpan[period].label->value, 0);
  } else if (token.pData == TimerSubTag) {
    if (afValue <= 0.f)
      FormatBSString(arOutText, "0 %s", sTimeMinutes_uValue_str);
    else if (afValue >= 1.f)
      FormatBSString(arOutText, "%.1f %s", double(afValue), sTimeHours_uValue_str);
    else
      FormatBSString(arOutText, "%.0f %s", double(afValue * 60.f), sTimeMinutes_uValue_str);
  }
}
}   // namespace ns_Calendar_GetTimeDateStringForValue

// @f4 0x140d1e520  game/misc/Calendar.cpp:226
struct Src {
    char pad[0x30];
    float fValue;
};

struct Obj {
    char pad[0x28];
    Src* pGameDaysPassed;
    char pad2[0xc];
    float fRawDaysPassed;
    void Calendar_SetRawDaysPassed();
};

void Obj::Calendar_SetRawDaysPassed()
{
    fRawDaysPassed = floorf(pGameDaysPassed->fValue);
}

// @f4 0x140d1e7c0  game/misc/Calendar.cpp:440
extern __int64 pGSTimeSpan_0_pStart;
extern unsigned char pGSTimeSpan_0_pEnd[];
extern __int64 pGSTimeSpan_2_pEnd;

int FindTimeSpanForHour(float afHour, __int64 unused, int value)
{
    __int64 ptr;
    __int64 ptr2;
    unsigned int result;
    unsigned int i;
    __int64 cursor;
    float f;
    float f2;
    ptr = pGSTimeSpan_2_pEnd;
    ptr2 = pGSTimeSpan_0_pStart;
    result = value | (unsigned int)-1;
    i = 0;
    cursor = (__int64)pGSTimeSpan_0_pEnd;
    again:
    if (result == -1) {
        if ((int)i >= 0) {
            f = (float)0;
            f2 = (float)0;
            if ((int)i < 7) {
                f = *(float*)((char*)*(__int64*)(cursor - 8) + 8);
                f2 = *(float*)((char*)*(__int64*)cursor + 8);
                goto done;
            }
            if (i == 8) {
                f = *(float*)(ptr2 + 8);
                f2 = *(float*)(ptr + 8);
                goto done;
            }
            if (i != 9) goto done2;
            f = *(float*)(ptr + 8);
            f2 = *(float*)(ptr2 + 8);
            done:
            if (!(f2 <= f)) {
                if (afHour < f) goto done4;
                if (afHour < f2) goto done3;
                goto done4;
            }
            done2:
            if (!(afHour >= f)) {
                if (afHour >= f2) goto done4;
            }
            done3:
            result = i;
        }
        done4:
        ++i;
        cursor += 24;
        if ((int)i < 7) goto again;
    }
    return result;
}

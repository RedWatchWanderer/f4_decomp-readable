// Functions of shared/ai/PackageSchedule in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>
#include "types/PACK_SCHED_DATA.h"
#include "types/PackageSchedule.h"

// @f4 0x140728e90  shared/ai/PackageSchedule.cpp:94
namespace ns_PackageSchedule_ctor {
struct PackageSchedule
{
	unsigned int u0;
	unsigned char PSData_cMin;
	char pad05[0x3];
	unsigned int PSData_iDuration;
};


PackageSchedule* PackageSchedule_ctor(PackageSchedule* apThis)
{
	apThis->u0 = 0xff00ff00;
	apThis->PSData_cMin = 0xff;
	apThis->PSData_iDuration = 0;
	return apThis;
}
}   // namespace ns_PackageSchedule_ctor

// @f4 0x140728eb0  shared/ai/PackageSchedule.cpp:107
namespace ns_PackageSchedule_ctor_PACK_SCHED_DATA {
struct PACK_SCHED_DATA;
struct PackageSchedule;

struct PACK_SCHED_DATA
{
	unsigned char eMonth;
	unsigned char eDayOfWeek;
	unsigned char cDate;
	unsigned char cHour;
	unsigned char cMin;
	char pad05[0x3];
	unsigned int iDuration;
};

struct PackageSchedule
{
	unsigned char PSData_eMonth;
	unsigned char PSData_eDayOfWeek;
	unsigned char PSData_cDate;
	unsigned char PSData_cHour;
	unsigned char PSData_cMin;
	char pad05[0x3];
	unsigned int PSData_iDuration;
};

PackageSchedule* PackageSchedule_ctor_PACK_SCHED_DATA(PackageSchedule* apThis, PACK_SCHED_DATA* apPSData)
{
	apThis->PSData_eMonth = (unsigned char)apPSData->eMonth;
	apThis->PSData_eDayOfWeek = (unsigned char)apPSData->eDayOfWeek;
	apThis->PSData_cDate = (unsigned char)apPSData->cDate;
	apThis->PSData_cHour = (unsigned char)apPSData->cHour;
	apThis->PSData_cMin = (unsigned char)apPSData->cMin;
	apThis->PSData_iDuration = apPSData->iDuration;
	return apThis;
}
}   // namespace ns_PackageSchedule_ctor_PACK_SCHED_DATA

// @f4 0x140728ef0  shared/ai/PackageSchedule.cpp:119
// Does nothing (an empty override or callback).
void PackageSchedule_dtor()
{
}

// @f4 0x140728f00  shared/ai/PackageSchedule.cpp:201

struct PackageSchedule_GetPackageStartTime_Struct {
    uint8_t unk00[0x03];
    int8_t PSData_cHour;
    int8_t PSData_cMin;
};

float PackageSchedule_GetPackageStartTime(PackageSchedule_GetPackageStartTime_Struct* self)
{
    float a = (float)self->PSData_cMin * 0.016666668f;
    float b = (float)self->PSData_cHour;
    return a + b;
}

// @f4 0x140728f30  shared/ai/PackageSchedule.cpp:126
void PackageSchedule_Copy(PackageSchedule* self, PackageSchedule* apCopy)
{
    if (!(apCopy == 0)) {
        const uint8_t dayOfWeek = apCopy->PSData.eDayOfWeek;
        self->PSData.eDayOfWeek = static_cast<uint8_t>(static_cast<uint32_t>(dayOfWeek));
        const uint8_t month = apCopy->PSData.eMonth;
        self->PSData.eMonth = static_cast<uint8_t>(static_cast<uint32_t>(month));
        const uint8_t date = apCopy->PSData.cDate;
        self->PSData.cDate = static_cast<uint8_t>(static_cast<uint32_t>(date));
        const uint8_t hour = apCopy->PSData.cHour;
        self->PSData.cHour = static_cast<uint8_t>(static_cast<uint32_t>(hour));
        const uint8_t value9 = apCopy->PSData.cMin;
        self->PSData.cMin = static_cast<uint8_t>(static_cast<uint32_t>(value9));
        const uint32_t duration = apCopy->PSData.iDuration;
        self->PSData.iDuration = duration;
    }
}

// @f4 0x140728f70  shared/ai/PackageSchedule.cpp:143
struct Entry
{
    uint8_t PSData_eMonth;
    uint8_t PSData_eDayOfWeek;
    uint8_t PSData_cDate;
    uint8_t PSData_cHour;
    uint8_t PSData_cMin;
    uint8_t unknown005[3];
    uint32_t PSData_iDuration;
};

uint8_t PackageSchedule_Compare(Entry* first, Entry* apCompare)
{
    if (apCompare == nullptr)
        return 1;
    if (first->PSData_eDayOfWeek != apCompare->PSData_eDayOfWeek)
        return 1;
    if (first->PSData_eMonth != apCompare->PSData_eMonth)
        return 1;
    if (first->PSData_cDate != apCompare->PSData_cDate)
        return 1;
    if (first->PSData_cHour != apCompare->PSData_cHour)
        return 1;
    if (first->PSData_cMin != apCompare->PSData_cMin)
        return 1;
    return first->PSData_iDuration != apCompare->PSData_iDuration;
}

// @f4 0x140728fc0  shared/ai/PackageSchedule.cpp:181
extern unsigned char DayOfWeekNames[];

uint64_t PackageSchedule_GetDayOfWeekName(PackageSchedule* self)
{
    const uint8_t dayOfWeek = self->PSData.eDayOfWeek;
    if (!(static_cast<uint8_t>(static_cast<uint32_t>(dayOfWeek)) > 10)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<uintptr_t>(DayOfWeekNames) + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(static_cast<uint8_t>(static_cast<uint32_t>(dayOfWeek))))) * 8));
        return value2;
    }
    return reinterpret_cast<uintptr_t>("Any");
}

// @f4 0x140728ff0  shared/ai/PackageSchedule.cpp:192
extern unsigned char MonthNames[];

uint64_t PackageSchedule_GetMonthName(PackageSchedule* self)
{
    const uint8_t month = self->PSData.eMonth;
    if (!(static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint64_t>(static_cast<uint32_t>(month)) - 0x1)) > 15)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<uintptr_t>(MonthNames) + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(static_cast<uint8_t>(static_cast<uint32_t>(month))))) * 8));
        return value2;
    }
    return reinterpret_cast<uintptr_t>("Any");
}

// @f4 0x140729020  shared/ai/PackageSchedule.h:134
struct UnkObject {
    uint32_t unk00;
    uint8_t PSData_cMin;
};

unsigned int PackageSchedule_QStartMins(UnkObject* self) {
    return self->PSData_cMin;
}

// @f4 0x140729030  shared/ai/PackageSchedule.h:146
// Stores a 32-bit value at offset 8 of the object.
// src: reasoned name from the stored field offset
void PackageSchedule_SetDuration(PackageSchedule* object, int aiDur)
{
    object->PSData.iDuration = aiDur;
}

// @f4 0x140729040  shared/ai/PackageSchedule.h:123
// Stores a byte at offset 2 of the object.
// src: reasoned name from the stored field offset
void PackageSchedule_SetStartDate(PackageSchedule* object, unsigned char acDate)
{
    object->PSData.cDate = acDate;
}

// @f4 0x140729050  shared/ai/PackageSchedule.h:116
// Stores a byte at offset 1 of the object.
// src: reasoned name from the stored field offset
void PackageSchedule_SetStartDayOfWeek(PackageSchedule* object, unsigned char aeWeekday)
{
    object->PSData.eDayOfWeek = aeWeekday;
}

// @f4 0x140729060  shared/ai/PackageSchedule.h:130
// Stores a byte at offset 3 of the object.
// src: reasoned name from the stored field offset
void PackageSchedule_SetStartHour(PackageSchedule* object, unsigned char acHour)
{
    object->PSData.cHour = acHour;
}

// @f4 0x140729070  shared/ai/PackageSchedule.h:137
// Stores a byte at offset 4 of the object.
// src: reasoned name from the stored field offset
void PackageSchedule_SetStartMins(PackageSchedule* object, unsigned char acMin)
{
    object->PSData.cMin = acMin;
}

// @f4 0x140729080  shared/ai/PackageSchedule.h:109
// Stand-in for the owner class until include/ defines it.
struct Owner {
    bool PSData_eMonth;
};

// Stores the incoming flag into the object's leading byte.
void PackageSchedule_SetStartMonth(Owner* self, bool aeMonth)
{
    self->PSData_eMonth = aeMonth;
}

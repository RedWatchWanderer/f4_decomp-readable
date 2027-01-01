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
	unsigned char u0;
	unsigned char u1;
	unsigned char u2;
	unsigned char u3;
	unsigned char u4;
	char pad05[0x3];
	unsigned int u8;
};

struct PackageSchedule
{
	unsigned char u0;
	unsigned char u1;
	unsigned char u2;
	unsigned char u3;
	unsigned char u4;
	char pad05[0x3];
	unsigned int u8;
};

PackageSchedule* PackageSchedule_ctor_PACK_SCHED_DATA(PackageSchedule* apThis, PACK_SCHED_DATA* apPSData)
{
	apThis->u0 = (unsigned char)apPSData->u0;
	apThis->u1 = (unsigned char)apPSData->u1;
	apThis->u2 = (unsigned char)apPSData->u2;
	apThis->u3 = (unsigned char)apPSData->u3;
	apThis->u4 = (unsigned char)apPSData->u4;
	apThis->u8 = apPSData->u8;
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
    int8_t unk03;
    int8_t unk04;
};

float PackageSchedule_GetPackageStartTime(PackageSchedule_GetPackageStartTime_Struct* self)
{
    float a = (float)self->unk04 * 0.016666668f;
    float b = (float)self->unk03;
    return a + b;
}

// @f4 0x140728f30  shared/ai/PackageSchedule.cpp:126
void PackageSchedule_Copy(PackageSchedule* self, PackageSchedule* apCopy)
{
    if (!(apCopy == 0)) {
        const uint8_t value1 = apCopy->PSData.eDayOfWeek;
        self->PSData.eDayOfWeek = static_cast<uint8_t>(static_cast<uint32_t>(value1));
        const uint8_t value3 = apCopy->PSData.eMonth;
        self->PSData.eMonth = static_cast<uint8_t>(static_cast<uint32_t>(value3));
        const uint8_t value5 = apCopy->PSData.cDate;
        self->PSData.cDate = static_cast<uint8_t>(static_cast<uint32_t>(value5));
        const uint8_t value7 = apCopy->PSData.cHour;
        self->PSData.cHour = static_cast<uint8_t>(static_cast<uint32_t>(value7));
        const uint8_t value9 = apCopy->PSData.cMin;
        self->PSData.cMin = static_cast<uint8_t>(static_cast<uint32_t>(value9));
        const uint32_t value11 = apCopy->PSData.iDuration;
        self->PSData.iDuration = value11;
    }
}

// @f4 0x140728f70  shared/ai/PackageSchedule.cpp:143
struct Entry
{
    uint8_t unknown000;
    uint8_t unknown001;
    uint8_t unknown002;
    uint8_t unknown003;
    uint8_t unknown004;
    uint8_t unknown005[3];
    uint32_t unknown008;
};

uint8_t PackageSchedule_Compare(Entry* first, Entry* apCompare)
{
    if (apCompare == nullptr)
        return 1;
    if (first->unknown001 != apCompare->unknown001)
        return 1;
    if (first->unknown000 != apCompare->unknown000)
        return 1;
    if (first->unknown002 != apCompare->unknown002)
        return 1;
    if (first->unknown003 != apCompare->unknown003)
        return 1;
    if (first->unknown004 != apCompare->unknown004)
        return 1;
    return first->unknown008 != apCompare->unknown008;
}

// @f4 0x140728fc0  shared/ai/PackageSchedule.cpp:181
extern unsigned char DayOfWeekNames[];

uint64_t PackageSchedule_GetDayOfWeekName(PackageSchedule* self)
{
    const uint8_t value1 = self->PSData.eDayOfWeek;
    if (!(static_cast<uint8_t>(static_cast<uint32_t>(value1)) > 10)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<uintptr_t>(DayOfWeekNames) + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(static_cast<uint8_t>(static_cast<uint32_t>(value1))))) * 8));
        return value2;
    }
    return reinterpret_cast<uintptr_t>("Any");
}

// @f4 0x140728ff0  shared/ai/PackageSchedule.cpp:192
extern unsigned char MonthNames[];

uint64_t PackageSchedule_GetMonthName(PackageSchedule* self)
{
    const uint8_t value1 = self->PSData.eMonth;
    if (!(static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint64_t>(static_cast<uint32_t>(value1)) - 0x1)) > 15)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<uintptr_t>(MonthNames) + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(static_cast<uint8_t>(static_cast<uint32_t>(value1))))) * 8));
        return value2;
    }
    return reinterpret_cast<uintptr_t>("Any");
}

// @f4 0x140729020  shared/ai/PackageSchedule.h:134
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

unsigned int PackageSchedule_QStartMins(UnkObject* self) {
    return self->unk04;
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
    bool flag;
};

// Stores the incoming flag into the object's leading byte.
void PackageSchedule_SetStartMonth(Owner* self, bool aeMonth)
{
    self->flag = aeMonth;
}

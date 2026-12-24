// Functions of shared/ai/PackageSchedule in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140728e90
namespace ns_PackageSchedule_ctor_void {
struct Object
{
	unsigned int u0;
	unsigned char u4;
	char pad05[0x3];
	unsigned int u8;
};


Object* PackageSchedule_ctor_void(Object* apThis)
{
	apThis->u0 = 0xff00ff00;
	apThis->u4 = 0xff;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace ns_PackageSchedule_ctor_void

// @f4 0x140728eb0
namespace ns_PackageSchedule_ctor_PACK_SCHED_DATA {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned char u0;
	unsigned char u1;
	unsigned char u2;
	unsigned char u3;
	unsigned char u4;
	char pad05[0x3];
	unsigned int u8;
};

struct Object
{
	unsigned char u0;
	unsigned char u1;
	unsigned char u2;
	unsigned char u3;
	unsigned char u4;
	char pad05[0x3];
	unsigned int u8;
};

Object* PackageSchedule_ctor_PACK_SCHED_DATA(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = (unsigned char)apArg1->u0;
	apThis->u1 = (unsigned char)apArg1->u1;
	apThis->u2 = (unsigned char)apArg1->u2;
	apThis->u3 = (unsigned char)apArg1->u3;
	apThis->u4 = (unsigned char)apArg1->u4;
	apThis->u8 = apArg1->u8;
	return apThis;
}
}   // namespace ns_PackageSchedule_ctor_PACK_SCHED_DATA

// @f4 0x140728ef0
namespace ns_PackageSchedule_dtor {
// Does nothing (an empty override or callback).
void PackageSchedule_dtor()
{
}
}   // namespace ns_PackageSchedule_dtor

// @f4 0x140728f00
namespace ns_PackageSchedule_GetPackageStartTime {
extern "C" float real_3c888889;

struct PackageSchedule_GetPackageStartTime_Struct {
    uint8_t unk00[0x03];
    int8_t unk03;
    int8_t unk04;
};

float PackageSchedule_GetPackageStartTime(PackageSchedule_GetPackageStartTime_Struct* self)
{
    float a = (float)self->unk04 * real_3c888889;
    float b = (float)self->unk03;
    return a + b;
}
}   // namespace ns_PackageSchedule_GetPackageStartTime

// @f4 0x140728f30
namespace ns_PackageSchedule_Copy {
void PackageSchedule_Copy(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x1);
        *reinterpret_cast<uint8_t*>(arg1 + 0x1) = static_cast<uint8_t>(static_cast<uint32_t>(value1));
        const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arg2);
        *reinterpret_cast<uint8_t*>(arg1) = static_cast<uint8_t>(static_cast<uint32_t>(value3));
        const uint8_t value5 = *reinterpret_cast<const uint8_t*>(arg2 + 0x2);
        *reinterpret_cast<uint8_t*>(arg1 + 0x2) = static_cast<uint8_t>(static_cast<uint32_t>(value5));
        const uint8_t value7 = *reinterpret_cast<const uint8_t*>(arg2 + 0x3);
        *reinterpret_cast<uint8_t*>(arg1 + 0x3) = static_cast<uint8_t>(static_cast<uint32_t>(value7));
        const uint8_t value9 = *reinterpret_cast<const uint8_t*>(arg2 + 0x4);
        *reinterpret_cast<uint8_t*>(arg1 + 0x4) = static_cast<uint8_t>(static_cast<uint32_t>(value9));
        const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
        *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value11;
    }
}
}   // namespace ns_PackageSchedule_Copy

// @f4 0x140728f70
namespace ns_PackageSchedule_Compare {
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

uint8_t PackageSchedule_Compare(Entry* first, Entry* second)
{
    if (second == nullptr)
        return 1;
    if (first->unknown001 != second->unknown001)
        return 1;
    if (first->unknown000 != second->unknown000)
        return 1;
    if (first->unknown002 != second->unknown002)
        return 1;
    if (first->unknown003 != second->unknown003)
        return 1;
    if (first->unknown004 != second->unknown004)
        return 1;
    return first->unknown008 != second->unknown008;
}
}   // namespace ns_PackageSchedule_Compare

// @f4 0x140728fc0
namespace ns_PackageSchedule_GetDayOfWeekName {
extern unsigned char string_475[];
extern unsigned char DayOfWeekNames[];

uint64_t PackageSchedule_GetDayOfWeekName(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1);
    if (!(static_cast<uint8_t>(static_cast<uint32_t>(value1)) > 10)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<uintptr_t>(DayOfWeekNames) + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(static_cast<uint8_t>(static_cast<uint32_t>(value1))))) * 8));
        return value2;
    }
    return reinterpret_cast<uintptr_t>(string_475);
}
}   // namespace ns_PackageSchedule_GetDayOfWeekName

// @f4 0x140728ff0
namespace ns_PackageSchedule_GetMonthName {
extern unsigned char string_475[];
extern unsigned char MonthNames_2[];

uint64_t PackageSchedule_GetMonthName(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1);
    if (!(static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint64_t>(static_cast<uint32_t>(value1)) - 0x1)) > 15)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<uintptr_t>(MonthNames_2) + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(static_cast<uint8_t>(static_cast<uint32_t>(value1))))) * 8));
        return value2;
    }
    return reinterpret_cast<uintptr_t>(string_475);
}
}   // namespace ns_PackageSchedule_GetMonthName

// @f4 0x140729020
namespace ns_PackageSchedule_QStartMins {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

unsigned int PackageSchedule_QStartMins(UnkObject* self) {
    return self->unk04;
}
}   // namespace ns_PackageSchedule_QStartMins

// @f4 0x140729030
namespace ns_PackageSchedule_SetDuration {
// Stores a 32-bit value at offset 8 of the object.
// src: reasoned name from the stored field offset
void PackageSchedule_SetDuration(int* object, int value)
{
    object[2] = value;
}
}   // namespace ns_PackageSchedule_SetDuration

// @f4 0x140729040
namespace ns_PackageSchedule_SetStartDate {
// Stores a byte at offset 2 of the object.
// src: reasoned name from the stored field offset
void PackageSchedule_SetStartDate(unsigned char* object, unsigned char value)
{
    object[2] = value;
}
}   // namespace ns_PackageSchedule_SetStartDate

// @f4 0x140729050
namespace ns_PackageSchedule_SetStartDayOfWeek {
// Stores a byte at offset 1 of the object.
// src: reasoned name from the stored field offset
void PackageSchedule_SetStartDayOfWeek(unsigned char* object, unsigned char value)
{
    object[1] = value;
}
}   // namespace ns_PackageSchedule_SetStartDayOfWeek

// @f4 0x140729060
namespace ns_PackageSchedule_SetStartHour {
// Stores a byte at offset 3 of the object.
// src: reasoned name from the stored field offset
void PackageSchedule_SetStartHour(unsigned char* object, unsigned char value)
{
    object[3] = value;
}
}   // namespace ns_PackageSchedule_SetStartHour

// @f4 0x140729070
namespace ns_PackageSchedule_SetStartMins {
// Stores a byte at offset 4 of the object.
// src: reasoned name from the stored field offset
void PackageSchedule_SetStartMins(unsigned char* object, unsigned char value)
{
    object[4] = value;
}
}   // namespace ns_PackageSchedule_SetStartMins

// @f4 0x140729080
namespace ns_PackageSchedule_SetStartMonth {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    bool flag;
};

// Stores the incoming flag into the object's leading byte.
void PackageSchedule_SetStartMonth(Owner* self, bool value)
{
    self->flag = value;
}
}   // namespace ns_PackageSchedule_SetStartMonth

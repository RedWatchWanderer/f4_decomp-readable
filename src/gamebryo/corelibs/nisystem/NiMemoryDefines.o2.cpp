// Functions of gamebryo/corelibs/nisystem/NiMemoryDefines in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <string>
#include <process.h>
#include <wchar.h>
#include <stdint.h>

// @f4 0x141b38b90
namespace ns_std_Tree_clear_void {
extern "C" void std_Tree_Erase(void* self, void* node);

struct List {
    void* head;
    uint64_t count;
};

extern "C" void std_Tree_clear_void(List* self)
{
    void* node = self->head;
    std_Tree_Erase(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(node) + 8));
    void* head = self->head;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(head) + 8) = head;
    head = self->head;
    *reinterpret_cast<void**>(head) = head;
    head = self->head;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(head) + 0x10) = head;
    self->count = 0;
}
}   // namespace ns_std_Tree_clear_void

// @f4 0x141b397c0
namespace ns_ProcessPadWriteQueue {
struct PadWriteRequest
{
    int deviceId;
    void* data;
    uint16_t size;
    void (*onComplete)(int result, unsigned int size, int deviceId);
    PadWriteRequest* next;
};

extern bool initPadLibrary_data_2;
extern HANDLE initPadLibrary_data_3;
extern HANDLE hObject_2;
extern CRITICAL_SECTION libpadSendOutputReportAsync_data;
extern PadWriteRequest* libpadSendOutputReportAsync_data_2;
extern PadWriteRequest* libpadSendOutputReportAsync_data_3;
extern void (*std_Alloc_destroy_Fn_data)(void*);

extern "C" void InitLibpad();
int libpadSendOutputReport(int deviceId, void* data, uint16_t size);
void PadQueueFreeAll();

// src: reasoned - services queued controller writes after initializing libpad
void ProcessPadWriteQueue()
{
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_TIME_CRITICAL);
    InitLibpad();
    while (initPadLibrary_data_2)
    {
        WaitForSingleObject(hObject_2, INFINITE);
        if (!initPadLibrary_data_2)
            break;

        EnterCriticalSection(&libpadSendOutputReportAsync_data);
        PadWriteRequest* request = 0;
        PadWriteRequest* head = libpadSendOutputReportAsync_data_2;
        if (head)
        {
            libpadSendOutputReportAsync_data_2 = head->next;
            head->next = 0;
            request = head;
        }
        LeaveCriticalSection(&libpadSendOutputReportAsync_data);
        if (!request)
            continue;

        if (request->data)
        {
            int result = libpadSendOutputReport(request->deviceId, request->data, request->size);
            if (request->onComplete)
                request->onComplete(result, request->size, request->deviceId);
            void* data = request->data;
            if (std_Alloc_destroy_Fn_data)
                std_Alloc_destroy_Fn_data(data);
            else
                free(data);
        }

        request->deviceId = -1;
        request->data = 0;
        request->size = 0;
        request->next = 0;
        request->onComplete = 0;

        EnterCriticalSection(&libpadSendOutputReportAsync_data);
        request->next = 0;
        PadWriteRequest* last = libpadSendOutputReportAsync_data_3;
        if (!last)
            libpadSendOutputReportAsync_data_3 = request;
        else
        {
            while (last->next)
                last = last->next;
            last->next = request;
        }
        LeaveCriticalSection(&libpadSendOutputReportAsync_data);
    }

    PadQueueFreeAll();
    TerminateThread(initPadLibrary_data_3, 0);
    _endthread();
}
}   // namespace ns_ProcessPadWriteQueue

// @f4 0x141b39ad0
namespace ns_std_char_traits_wchar_t_copy {
extern "C" void* __cdecl memcpy(void* destination, const void* source, unsigned long long size);

// src: reasoned; copies count wide characters (char_traits<wchar_t>::copy), returning the destination. Name unknown.
wchar_t* std_char_traits_wchar_t_copy(wchar_t* destination, const wchar_t* source, unsigned long long count)
{
    if (count) {
        memcpy(destination, source, count * 2);
    }
    return destination;
}
}   // namespace ns_std_char_traits_wchar_t_copy

// @f4 0x141b39af0
namespace ns_StartAddress_helper_5 {
struct ServiceRecord {
    void* state[2];
    unsigned __int64 identifier;
    void* internal;
    unsigned short group, kind;
    unsigned code;
    unsigned char status, mode, options, priority, format, version, channel, flags;
    char firstName[129], secondName[129], thirdName[129];
};

extern int libpadDeviceLock();
extern ServiceRecord* StartAddress_helper(void* pool, unsigned char kind);
extern void libpadDeviceUnlock();

ServiceRecord* StartAddress_helper_5(const ServiceRecord* source, void* pool, unsigned char kind)
{
    if (libpadDeviceLock())
        return 0;
    ServiceRecord* copy = StartAddress_helper(pool, kind);
    if (copy) {
        copy->identifier = source->identifier;
        copy->group = source->group;
        copy->kind = source->kind;
        copy->code = source->code;
        copy->status = source->status;
        copy->flags = source->flags;
        copy->mode = source->mode;
        copy->options = source->options;
        copy->priority = source->priority;
        copy->format = source->format;
        copy->version = source->version;
        copy->channel = source->channel;
        memcpy(copy->firstName, source->firstName, sizeof(copy->firstName));
        memcpy(copy->secondName, source->secondName, sizeof(copy->secondName));
        memcpy(copy->thirdName, source->thirdName, sizeof(copy->thirdName));
    }
    libpadDeviceUnlock();
    return copy;
}
}   // namespace ns_StartAddress_helper_5

// @f4 0x141b39d60
namespace ns_StartAddress_helper_6 {
struct NamedSlot
{
	uint8_t  used;     // 00
	uint8_t  data[7];  // 01
	wchar_t* name;     // 08
};

typedef void* (*AllocFunc)(size_t a_size);

extern NamedSlot StartAddress_data_4[4];
extern AllocFunc libpadDisconnect_data_3;

NamedSlot* StartAddress_helper_6(const wchar_t* a_name, const uint8_t* a_data, uint8_t a_count)
{
	for (int32_t i = 0; i < 4; ++i) {
		NamedSlot* slot = &StartAddress_data_4[i];
		if (!slot->name) {
			size_t length = wcslen(a_name) + 1;
			size_t size = length * sizeof(wchar_t);
			slot->name = static_cast<wchar_t*>(libpadDisconnect_data_3 ? libpadDisconnect_data_3(size) : malloc(size));
			if (slot->name) {
				memset(slot->name, 0, size);
				wcsncpy_s(slot->name, length, a_name, _TRUNCATE);
			}
			slot->used = 1;
			for (int64_t j = 0; j < a_count; ++j)
				slot->data[j] = a_data[j];
			return slot;
		}
	}
	return 0;
}
}   // namespace ns_StartAddress_helper_6

// @f4 0x141b39ee0
namespace ns_StartAddress_helper_7 {
// One of four named buffer slots this cleanup walks (16 bytes each).
struct NamedBufferSlot {
    union {
        struct {
            bool bInUse;
            char szName[7];
        };
        uint64_t uiHeader;
    };
    void* pBuffer;
};

struct SlotRecord {
    char pad00[0x2f];
    unsigned char ucPending;   // 0x2f
};

SlotRecord* StartAddress_helper_10(const char* apName, char acKind);
int libpadDeviceLock();
void libpadDeviceUnlock();

extern NamedBufferSlot StartAddress_data_4[4];
extern void (*std_Alloc_destroy_Fn_data)(void* apBuffer);   // optional custom free

// src: StartAddress_helper_7 (name unknown)
void StartAddress_helper_7()
{
    for (int i = 0; i < 4; ++i) {
        NamedBufferSlot* pSlot = &StartAddress_data_4[i];
        if (pSlot->pBuffer && !pSlot->bInUse) {
            SlotRecord* pRecord = StartAddress_helper_10(pSlot->szName, 6);
            if (pRecord) {
                const int iStatus = libpadDeviceLock();
                if (iStatus == 0) {
                    pRecord->ucPending = (unsigned char)iStatus;
                    libpadDeviceUnlock();
                }
            }
            if (std_Alloc_destroy_Fn_data)
                std_Alloc_destroy_Fn_data(pSlot->pBuffer);
            else
                free(pSlot->pBuffer);
            memset(pSlot, 0, sizeof(*pSlot));
        }
    }
}
}   // namespace ns_StartAddress_helper_7

// @f4 0x141b39f70
namespace ns_StartAddress_helper_8 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

extern void (*std_Alloc_destroy_Fn_data)(void*);

struct Resource
{
    void* buffer;               // 0x00
    char pad08[8];
    void* handle;               // 0x10
    char pad18[0x10];
    uint8_t shared;             // 0x28
    char pad29[0x1e8 - 0x29];
};

int libpadDeviceLock(Resource* r);
void libpadDeviceUnlock();

void StartAddress_helper_8(Resource* r)
{
    if (libpadDeviceLock(r) == 0)
    {
        if (r)
        {
            if (!r->shared)
                CloseHandle(r->handle);
            if (std_Alloc_destroy_Fn_data)
                std_Alloc_destroy_Fn_data(r->buffer);
            else
                free(r->buffer);
            memset(r, 0, sizeof(*r));
        }
        libpadDeviceUnlock();
    }
}
}   // namespace ns_StartAddress_helper_8

// @f4 0x141b39fd0
namespace ns_libpadDeviceLock_caller {
uint64_t libpadDeviceLock();
uint64_t libpadDeviceUnlock();
uint64_t libpadDeleteDevice(uint32_t);
uint64_t StartAddress_helper_3(uint64_t);

uint64_t libpadDeviceLock_caller(uint64_t arg1)
{
    const uint64_t callResult1 = libpadDeviceLock();
    if (static_cast<uint32_t>(callResult1) != 0) {
        return callResult1;
    }
    if (arg1 == 0) {
        return libpadDeviceUnlock();
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg1 + 0x28);
    if (value2 == static_cast<uint8_t>(callResult1)) {
        return libpadDeviceUnlock();
    }
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    libpadDeleteDevice(value3);
    StartAddress_helper_3(arg1);
    return libpadDeviceUnlock();
}
}   // namespace ns_libpadDeviceLock_caller

// @f4 0x141b3c020
namespace ns_StartAddress_helper_13 {
// src: reasoned; four 8-byte state records with a busy flag first
struct Record {
    bool busy;
    char rest[7];
};

extern Record StartAddress_data_5[4];

// src: reasoned; true when none of the four records is busy. Name unknown.
bool StartAddress_helper_13()
{
    for (int i = 0; i < 4; ++i) {
        if (StartAddress_data_5[i].busy) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_StartAddress_helper_13

// @f4 0x141b3c050
namespace ns_HasEntryWithIds {
// A 0x48-byte record keyed by three 16-bit ids.
struct Entry
{
    uint16_t id0;  // 0x00
    uint8_t  unk02[0x12];
    uint16_t id2;  // 0x14
    uint8_t  unk16[0x22];
    uint16_t id1;  // 0x38
    uint8_t  unk3A[0xe];
};

// True when one of the entries has all three ids.
bool HasEntryWithIds(const Entry* entries, uint16_t count, uint16_t id0, uint16_t id1, uint16_t id2)
{
    for (int i = 0; i < count; ++i)
    {
        if (entries[i].id0 == id0 && entries[i].id1 == id1 && entries[i].id2 == id2)
        {
            return true;
        }
    }
    return false;
}
}   // namespace ns_HasEntryWithIds

// @f4 0x141b3c090
namespace ns_unknown_libname_1 {
class NiObject {
public:
    bool unknown_libname_1();

    void* vtable;
};

bool NiObject::unknown_libname_1()
{
    return vtable != 0;
}
}   // namespace ns_unknown_libname_1

// @f4 0x141b3c0a0
namespace ns_std_char_traits_wchar_t_length {
uint64_t std_char_traits_wchar_t_length(const uint16_t* text)
{
    if (*text == 0)
        return 0;
    uint64_t index = -1;
    do
    {
        ++index;
    } while (text[index] != 0);
    return index;
}
}   // namespace ns_std_char_traits_wchar_t_length

// @f4 0x141b3c0c0
namespace ns_std_Tree_lower_bound_basic_string_wchar_t_char_traits_wchar_t_myallocator_wchar_t {
void* std_Tree_Lbound_basic_string_wchar_t_char_traits_wchar_t_myallocator_wchar_t(void* object, void* key);

// src: reasoned; stores std_Tree_Lbound_basic_string_wchar_t_char_traits_wchar_t_myallocator_wchar_t's result in *result and returns result. Name unknown.
void** std_Tree_lower_bound_basic_string_wchar_t_char_traits_wchar_t_myallocator_wchar_t(void* object, void** result, void* key)
{
    *result = std_Tree_Lbound_basic_string_wchar_t_char_traits_wchar_t_myallocator_wchar_t(object, key);
    return result;
}
}   // namespace ns_std_Tree_lower_bound_basic_string_wchar_t_char_traits_wchar_t_myallocator_wchar_t

// @f4 0x141b3c1c0
namespace ns_SleepWithTimerPeriod {
extern "C" __declspec(dllimport) unsigned int __stdcall timeBeginPeriod(unsigned int period);
extern "C" __declspec(dllimport) unsigned int __stdcall timeEndPeriod(unsigned int period);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern unsigned int uPeriod;

// src: Windows import (timeBeginPeriod, Sleep, timeEndPeriod); sleeps with the global timer resolution. Name unknown.
unsigned int SleepWithTimerPeriod(unsigned long milliseconds)
{
    timeBeginPeriod(uPeriod);
    Sleep(milliseconds);
    return timeEndPeriod(uPeriod);
}
}   // namespace ns_SleepWithTimerPeriod

// @f4 0x141b3c1f0
namespace ns_StartAddress_helper_14 {
typedef unsigned char Byte;
typedef unsigned short Word;

struct RecordReader {
    unsigned char streamState[0x24];
    int version;
};

struct DecodedRecord {
    unsigned recordHeader[2];
    Byte group, index;
    unsigned flags;
    Byte parameters[6];
    Word firstValue;
    Byte mode;
    Word values[6];
    Byte reserved, rangeA, rangeB;
    Word limits[4];
};

extern Word get2BytesLe(const Byte* source);
extern int libpadGetbitLe(const Byte* source, int firstBit, int width, bool signExtend);

void StartAddress_helper_14(RecordReader* reader, const Byte* source, unsigned, bool longHeader,
                   DecodedRecord* record) {
    const Byte* fields = longHeader ? source + 3 : source + 1;
    switch (fields[4] & 15u) {
    case 0: record->flags |= 0x10; break;
    case 1: record->flags |= 0x30; break;
    case 2: record->flags |= 0x20; break;
    case 3: record->flags |= 0x60; break;
    case 4: record->flags |= 0x40; break;
    case 5: record->flags = 0xc0; break;
    case 6: record->flags = 0x80; break;
    case 7: record->flags = 0x90; break;
    }
    if (fields[4] & 0x10) record->flags |= 0x8000;
    if (fields[4] & 0x20) record->flags |= 0x4000;
    if (fields[4] & 0x40) record->flags |= 0x2000;
    if (fields[4] & 0x80) record->flags |= 0x1000;
    if (fields[5] & 0x01) record->flags |= 0x400;
    if (fields[5] & 0x02) record->flags |= 0x800;
    if (fields[5] & 0x04) record->flags |= 0x100;
    if (fields[5] & 0x08) record->flags |= 0x200;
    if (fields[5] & 0x10) record->flags |= 0x1;
    if (fields[5] & 0x20) record->flags |= 0x8;
    if (fields[5] & 0x40) record->flags |= 0x2;
    if (fields[5] & 0x80) record->flags |= 0x4;
    if (reader->version > 17) {
        if (fields[6] & 2) record->flags |= 0x100000;
        if (fields[6] & 1) record->flags |= 0x10000;
    } else {
        if (fields[6] & 1) record->flags |= 0x100000;
        if (fields[6] & 2) record->flags |= 0x10000;
    }
    record->parameters[0] = fields[0];
    record->parameters[1] = fields[1];
    record->parameters[2] = fields[2];
    record->parameters[3] = fields[3];
    record->parameters[4] = fields[7];
    record->parameters[5] = fields[8];
    record->group = fields[6] >> 2;
    record->index = fields[29] & 127;
    record->firstValue = get2BytesLe(fields + 9);
    record->values[0] = get2BytesLe(fields + 12);
    record->values[1] = get2BytesLe(fields + 14);
    record->values[2] = get2BytesLe(fields + 16);
    record->values[3] = get2BytesLe(fields + 18);
    record->values[4] = get2BytesLe(fields + 20);
    record->values[5] = get2BytesLe(fields + 22);
    record->mode = fields[11];
    int offset = 33;
    if (fields[32] == 2) offset = 42;
    else if (fields[32] == 3) offset = 51;
    record->reserved = 0;
    record->rangeA = fields[offset + 1];
    record->rangeB = fields[offset + 5];
    record->limits[0] = static_cast<Word>(libpadGetbitLe(fields + (offset + 2), 0, 12, false));
    record->limits[1] = static_cast<Word>(libpadGetbitLe(fields + (offset + 3), 4, 12, false));
    record->limits[2] = static_cast<Word>(libpadGetbitLe(fields + (offset + 6), 0, 12, false));
    record->limits[3] = static_cast<Word>(libpadGetbitLe(fields + (offset + 7), 4, 12, false));
}
}   // namespace ns_StartAddress_helper_14

// @f4 0x141b3c4b0
namespace ns_PadQueuePop {
// src: reasoned name (sibling of the BSDirectAtCapturePoseModifier family);
// pops the head of a critical-section protected free list.
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

extern "C" char libpadSendOutputReportAsync_data[];

struct ListNode
{
    uint8_t m_auPad[0x20];
    ListNode* m_pNext;
};

struct ListHead
{
    ListNode* m_pHead;
};

ListNode* PadQueuePop(ListHead* list)
{
    EnterCriticalSection(libpadSendOutputReportAsync_data);
    ListNode* node = list->m_pHead;
    ListNode* result = 0;
    if (node)
    {
        result = node;
        list->m_pHead = node->m_pNext;
        node->m_pNext = 0;
    }
    LeaveCriticalSection(libpadSendOutputReportAsync_data);
    return result;
}
}   // namespace ns_PadQueuePop

// @f4 0x141b3c510
namespace ns_PadQueuePushBack {
extern CRITICAL_SECTION libpadSendOutputReportAsync_data;

struct QueueNode {
    uint8_t unk00[0x20];
    QueueNode* next;
};

struct Queue {
    QueueNode* head;
};

void PadQueuePushBack(Queue* queue, QueueNode** nodeSlot)
{
    EnterCriticalSection(&libpadSendOutputReportAsync_data);
    (*nodeSlot)->next = 0;

    QueueNode* cursor = queue->head;
    if (cursor == 0)
        queue->head = *nodeSlot;
    else
    {
        while (cursor->next != 0)
            cursor = cursor->next;
        cursor->next = *nodeSlot;
    }

    LeaveCriticalSection(&libpadSendOutputReportAsync_data);
}
}   // namespace ns_PadQueuePushBack

// @f4 0x141b3c590
namespace ns_registerFreeFunction {
extern "C" __declspec(dllimport) void __cdecl free(void* memory);

extern void (*std_Alloc_destroy_Fn_data)(void* memory);

// src: CRT import (free); installs the free hook, or the CRT free when none is given. Name unknown.
void registerFreeFunction(void (*hook)(void* memory))
{
    std_Alloc_destroy_Fn_data = hook ? hook : free;
}
}   // namespace ns_registerFreeFunction

// @f4 0x141b3c5b0
namespace ns_registerMallocFunction {
extern "C" __declspec(dllimport) void* __cdecl malloc(unsigned long long size);

extern void* (*libpadDisconnect_data_3)(unsigned long long size);

// src: CRT import (malloc); installs the allocation hook, or the CRT malloc when none is given. Name unknown.
void registerMallocFunction(void* (*hook)(unsigned long long size))
{
    libpadDisconnect_data_3 = hook ? hook : malloc;
}
}   // namespace ns_registerMallocFunction

// @f4 0x141b3c5d0
namespace ns_StartAddress_helper_15 {
struct Object;
struct Arg1;

struct Object
{
	unsigned short u0;
	unsigned short u2;
	unsigned short u4;
	unsigned short u6;
	unsigned short u8;
	unsigned short ua;
	unsigned short uc;
	unsigned short ue;
	unsigned short u10;
	unsigned short u12;
	unsigned short u14;
	unsigned short u16;
	unsigned short u18;
	unsigned short u1a;
	unsigned short u1c;
	unsigned short u1e;
	unsigned short u20;
	unsigned short u22;
};

struct Member1_Arg1
{
	char data[0x2];
};

struct Member3_Arg1
{
	char data[0x2];
};

struct Member5_Arg1
{
	char data[0x2];
};

struct Member7_Arg1
{
	char data[0x2];
};

struct Member9_Arg1
{
	char data[0x2];
};

struct Memberb_Arg1
{
	char data[0x2];
};

struct Memberd_Arg1
{
	char data[0x2];
};

struct Memberf_Arg1
{
	char data[0x2];
};

struct Member11_Arg1
{
	char data[0x2];
};

struct Member13_Arg1
{
	char data[0x2];
};

struct Member15_Arg1
{
	char data[0x2];
};

struct Member17_Arg1
{
	char data[0x2];
};

struct Member19_Arg1
{
	char data[0x2];
};

struct Member1b_Arg1
{
	char data[0x2];
};

struct Member1d_Arg1
{
	char data[0x2];
};

struct Member1f_Arg1
{
	char data[0x2];
};

struct Member21_Arg1
{
	char data[0x2];
};

struct Member23_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x1];
	Member1_Arg1 k1;
	Member3_Arg1 k3;
	Member5_Arg1 k5;
	Member7_Arg1 k7;
	Member9_Arg1 k9;
	Memberb_Arg1 kb;
	Memberd_Arg1 kd;
	Memberf_Arg1 kf;
	Member11_Arg1 k11;
	Member13_Arg1 k13;
	Member15_Arg1 k15;
	Member17_Arg1 k17;
	Member19_Arg1 k19;
	Member1b_Arg1 k1b;
	Member1d_Arg1 k1d;
	Member1f_Arg1 k1f;
	Member21_Arg1 k21;
	Member23_Arg1 k23;
};

unsigned short get2BytesLe(void*);

void StartAddress_helper_15(Object* apThis, Arg1* apArg1, unsigned char auiArg2)
{
	if ((unsigned char)auiArg2)
	{
	unsigned short r0 = get2BytesLe(&apArg1->k1);
	apThis->u0 = (unsigned short)r0;
	unsigned short r1 = get2BytesLe(&apArg1->k3);
	apThis->u2 = (unsigned short)r1;
	unsigned short r2 = get2BytesLe(&apArg1->k5);
	apThis->u4 = (unsigned short)r2;
	unsigned short r3 = get2BytesLe(&apArg1->k7);
	apThis->u6 = (unsigned short)r3;
	unsigned short r4 = get2BytesLe(&apArg1->k9);
	apThis->ua = (unsigned short)r4;
	unsigned short r5 = get2BytesLe(&apArg1->kb);
	apThis->ue = (unsigned short)r5;
	unsigned short r6 = get2BytesLe(&apArg1->kd);
	apThis->u8 = (unsigned short)r6;
	unsigned short r7 = get2BytesLe(&apArg1->kf);
	apThis->uc = (unsigned short)r7;
	}
	else
	{
	unsigned short r8 = get2BytesLe(&apArg1->k1);
	apThis->u0 = (unsigned short)r8;
	unsigned short r9 = get2BytesLe(&apArg1->k3);
	apThis->u2 = (unsigned short)r9;
	unsigned short r10 = get2BytesLe(&apArg1->k5);
	apThis->u4 = (unsigned short)r10;
	unsigned short r11 = get2BytesLe(&apArg1->k7);
	apThis->u6 = (unsigned short)r11;
	unsigned short r12 = get2BytesLe(&apArg1->k9);
	apThis->u8 = (unsigned short)r12;
	unsigned short r13 = get2BytesLe(&apArg1->kb);
	apThis->ua = (unsigned short)r13;
	unsigned short r14 = get2BytesLe(&apArg1->kd);
	apThis->uc = (unsigned short)r14;
	unsigned short r15 = get2BytesLe(&apArg1->kf);
	apThis->ue = (unsigned short)r15;
	}
	unsigned short r16 = get2BytesLe(&apArg1->k11);
	apThis->u10 = (unsigned short)r16;
	unsigned short r17 = get2BytesLe(&apArg1->k13);
	apThis->u12 = (unsigned short)r17;
	unsigned short r18 = get2BytesLe(&apArg1->k15);
	apThis->u14 = (unsigned short)r18;
	unsigned short r19 = get2BytesLe(&apArg1->k17);
	apThis->u16 = (unsigned short)r19;
	unsigned short r20 = get2BytesLe(&apArg1->k19);
	apThis->u18 = (unsigned short)r20;
	unsigned short r21 = get2BytesLe(&apArg1->k1b);
	apThis->u1a = (unsigned short)r21;
	unsigned short r22 = get2BytesLe(&apArg1->k1d);
	apThis->u1c = (unsigned short)r22;
	unsigned short r23 = get2BytesLe(&apArg1->k1f);
	apThis->u1e = (unsigned short)r23;
	unsigned short r24 = get2BytesLe(&apArg1->k21);
	apThis->u20 = (unsigned short)r24;
	unsigned short r25 = get2BytesLe(&apArg1->k23);
	apThis->u22 = (unsigned short)r25;
}
}   // namespace ns_StartAddress_helper_15

// @f4 0x141b3c760
namespace ns_StartAddress_helper_16 {
struct Arg1;
struct Object;

struct Member21_Arg1
{
	char data[0x2];
};

struct Member23_Arg1
{
	char data[0x2];
};

struct Member25_Arg1
{
	char data[0x4];
};

struct Member29_Arg1
{
	char data[0x2];
};

struct Member2b_Arg1
{
	char data[0x2];
};

struct Member2d_Arg1
{
	char data[0x8];
};

#pragma pack(push, 1)
struct Arg1
{
	char pad00[0x1];
	unsigned __int64 u1;
	unsigned __int64 u9;
	unsigned __int64 u11;
	unsigned __int64 u19;
	Member21_Arg1 k21;
	Member23_Arg1 k23;
	Member25_Arg1 k25;
	Member29_Arg1 k29;
	Member2b_Arg1 k2b;
	Member2d_Arg1 k2d;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct Object
{
	char pad00[0x1b4];
	unsigned __int64 u1b4;
	unsigned __int64 u1bc;
	unsigned __int64 u1c4;
	unsigned __int64 u1cc;
	unsigned short u1d4;
	unsigned short u1d6;
	unsigned int u1d8;
	unsigned short u1dc;
	unsigned short u1de;
	unsigned int u1e0;
};
#pragma pack(pop)

unsigned short get2BytesLe(void*);
unsigned int get4BytesLe(void*);

void StartAddress_helper_16(Object* apThis, Arg1* apArg1)
{
	apThis->u1b4 = apArg1->u1;
	apThis->u1bc = apArg1->u9;
	apThis->u1c4 = apArg1->u11;
	apThis->u1cc = apArg1->u19;
	unsigned __int64 v0 = apArg1->u19;
	unsigned short r0 = get2BytesLe(&apArg1->k21);
	apThis->u1d4 = (unsigned short)r0;
	unsigned __int64 v1 = r0;
	unsigned short r1 = get2BytesLe(&apArg1->k23);
	apThis->u1d6 = (unsigned short)r1;
	unsigned __int64 v2 = r1;
	unsigned int r2 = get4BytesLe(&apArg1->k25);
	apThis->u1d8 = (unsigned int)r2;
	unsigned __int64 v3 = r2;
	unsigned short r3 = get2BytesLe(&apArg1->k29);
	apThis->u1dc = (unsigned short)r3;
	unsigned __int64 v4 = r3;
	unsigned short r4 = get2BytesLe(&apArg1->k2b);
	apThis->u1de = (unsigned short)r4;
	unsigned __int64 v5 = r4;
	unsigned int r5 = get4BytesLe(&apArg1->k2d);
	unsigned __int64 v6 = r5;
	apThis->u1e0 = (unsigned int)v6;
}
}   // namespace ns_StartAddress_helper_16

// @f4 0x141b3c810
namespace ns_libpadDeviceLock_caller_2 {
uint32_t libpadDeviceLock();
void libpadDeviceUnlock();
void StartAddress_helper_16(void*, void*);

void libpadDeviceLock_caller_2(void* object, void* object2)
{
    if (libpadDeviceLock() == 0) {
        StartAddress_helper_16(object, object2);
        libpadDeviceUnlock();
    }
}
}   // namespace ns_libpadDeviceLock_caller_2

// @f4 0x141b3c850
namespace ns_setTimerResolution {
extern unsigned int uPeriod;

// src: reasoned; replaces the global setting with the value unless it is zero. Name unknown.
void setTimerResolution(unsigned int value)
{
    uPeriod = value ? value : uPeriod;
}
}   // namespace ns_setTimerResolution

// @f4 0x141b3c870
namespace ns_std_basic_string_size {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* std_basic_string_size(UnkObject* self) {
    return self->unk10;
}
}   // namespace ns_std_basic_string_size

// @f4 0x141b3cce0
namespace ns_StartAddress_helper_18 {
typedef __int64 (*Callback)(__int64, int, int, int, int, int, __int64);
typedef __int64 (*Callback2)(__int64, int, __int64);
typedef void (*Callback3)(__int64);
extern unsigned char StartAddress_helper_9[];
extern __int64 imp_CreateFileW;
extern __int64 imp_CloseHandle;
extern __int64 imp_beginthread;
extern unsigned char StartAddress_data;
extern unsigned char libpadDisconnect_data_2[];
extern unsigned char StartAddress_data_4[];
void libpadDeleteDevice(int);
void StartAddress_helper_8(__int64);
__int64 StartAddress_helper_11(__int64, unsigned char);
__int64 StartAddress_helper_17(__int64, __int64, __int64);

void StartAddress_helper_18(__int64 obj, unsigned char unused)
{
    __int64 ptr;
    __int64 value;
    __int64 value2;
    __int64 value3;
    __int64 ptr2;
    __int64 ptr3;
    __int64 value4;
    __int64 cursor;
    ptr = StartAddress_helper_11(obj + 41, 6);
    if (ptr != 0) {
        value = *(__int64*)((char*)ptr + 8);
        value2 = ((Callback)imp_CreateFileW)(value, (int)(unsigned int)-1073741824, (int)((unsigned int)0 + 3), 0, 3, 0, 0);
        value3 = value2;
        if (value2 != -1) {
            ptr2 = StartAddress_helper_17(obj, value, value2);
            ptr3 = ptr2;
            if (ptr2 == 0) goto done;
            if (StartAddress_data != 0) {
                value4 = ((Callback2)imp_beginthread)((__int64)StartAddress_helper_9, 0, ptr2);
                *(__int64*)((char*)ptr3 + 0x18) = value4;
                if (value4 != -1) {
                    cursor = (__int64)libpadDisconnect_data_2;
                    again:
                    if (*(__int64*)cursor != 0) {
                        cursor += 8;
                        if (cursor < (__int64)StartAddress_data_4) goto again;
                        return;
                    }
                    *(__int64*)cursor = value4;
                    return;
                }
            }
            ((Callback3)imp_CloseHandle)(value3);
            return;
        }
    }
    if (*(unsigned char*)((char*)obj + 0x28) != 0) {
        libpadDeleteDevice((unsigned int)*(int*)((char*)obj + 8));
    }
    StartAddress_helper_8(obj);
    done:
    return;
}
}   // namespace ns_StartAddress_helper_18

// @f4 0x141b3ce10
namespace ns_PadQueueFreeAll {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* cs);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);
extern "C" __declspec(dllimport) void __cdecl free(void* block);

extern "C" void* libpadSendOutputReportAsync_data_2;
extern "C" void* std_Alloc_destroy_Fn_data;
extern "C" void* hObject_2;
extern "C" uint8_t libpadSendOutputReportAsync_data;

struct Node {
    uint8_t unk00[8];
    void* unk08;
    uint8_t unk10[0x10];
    Node* unk20;
};

extern "C" void PadQueueFreeAll()
{
    for (;;) {
        EnterCriticalSection(&libpadSendOutputReportAsync_data);
        Node* node = static_cast<Node*>(libpadSendOutputReportAsync_data_2);
        Node* rbx = nullptr;
        if (node != nullptr) {
            rbx = node;
            libpadSendOutputReportAsync_data_2 = node->unk20;
            node->unk20 = nullptr;
        }
        LeaveCriticalSection(&libpadSendOutputReportAsync_data);
        if (rbx == nullptr) {
            break;
        }
        void* p = rbx->unk08;
        if (p != nullptr) {
            if (std_Alloc_destroy_Fn_data != nullptr) {
                reinterpret_cast<void(*)(void*)>(std_Alloc_destroy_Fn_data)(p);
            } else {
                free(p);
            }
        }
    }
    CloseHandle(hObject_2);
    DeleteCriticalSection(&libpadSendOutputReportAsync_data);
}
}   // namespace ns_PadQueueFreeAll

// @f4 0x141b3ceb0
namespace ns_libpadGetSystemTime_caller {
extern "C" __declspec(dllimport) int __stdcall GetExitCodeThread(void* hThread, unsigned long* lpExitCode);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) int __stdcall TerminateThread(void* hThread, unsigned long dwExitCode);

uint64_t libpadGetSystemTime();

struct ThreadHandle
{
    void* hThread;

    int libpadGetSystemTime_caller();
};

// Waits up to five seconds for the thread to exit, then terminates it.
int ThreadHandle::libpadGetSystemTime_caller()
{
    unsigned long exitCode = 0x103;
    if (!hThread)
        return 0x80010037;
    uint64_t start = libpadGetSystemTime();
    uint64_t now;
    do
    {
        GetExitCodeThread(hThread, &exitCode);
        Sleep(100);
        now = libpadGetSystemTime();
    } while (exitCode == 0x103 && now - start < 5000000);
    if (exitCode == 0x103)
        TerminateThread(hThread, 0);
    hThread = 0;
    return 0;
}
}   // namespace ns_libpadGetSystemTime_caller

// @f4 0x141b3cf80
namespace ns_wmemcpy {
extern "C" void* __cdecl memcpy(void* destination, const void* source, unsigned long long size);

// src: reasoned; copies count wide characters without a zero check, returning the destination. Name unknown.
wchar_t* wmemcpy(wchar_t* destination, const wchar_t* source, unsigned long long count)
{
    memcpy(destination, source, count * 2);
    return destination;
}
}   // namespace ns_wmemcpy

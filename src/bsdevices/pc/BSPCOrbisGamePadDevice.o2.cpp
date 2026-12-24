// Functions of bsdevices/pc/BSPCOrbisGamePadDevice in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <string>

// @f4 0x141b384c0
namespace ns_libpadSendOutputReportAsync {
struct _RTL_CRITICAL_SECTION;
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;
typedef void* HANDLE;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* apSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* apSection);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(HANDLE ahSemaphore, long aiReleaseCount, long* apPreviousCount);


extern CRITICAL_SECTION libpadSendOutputReportAsync_data; // guards both lists
extern HANDLE hObject_2;
extern void* (*libpadDisconnect_data_3)(size_t size);
extern void (*std_Alloc_destroy_Fn_data)(void* memory);

// A message waiting for the worker thread; free nodes are recycled through a separate list.
struct QueuedMessage
{
    uint32_t id;         // 00
    void* data;          // 08
    uint16_t length;     // 10
    void* callback;      // 18
    QueuedMessage* next; // 20
};

extern QueuedMessage* libpadSendOutputReportAsync_data_2; // pending messages, oldest first
extern QueuedMessage* libpadSendOutputReportAsync_data_3; // free nodes

// Copies the message into a new block and appends it to the pending list, then wakes the worker.
uint32_t libpadSendOutputReportAsync(uint32_t id, const void* data, uint16_t length, void* callback)
{
    uint16_t storedLength = length;
    uint32_t storedId = id;
    size_t allocationSize = storedLength;
    void* storedCallback = callback;
    const void* storedData = data;

    void* memory = libpadDisconnect_data_3 != 0 ? libpadDisconnect_data_3(allocationSize) : malloc(allocationSize);
    if (memory == 0)
        return 0x80010004;

    memcpy(memory, storedData, allocationSize);

    EnterCriticalSection(&libpadSendOutputReportAsync_data);
    QueuedMessage* node = 0;
    QueuedMessage* freeHead = libpadSendOutputReportAsync_data_3;
    if (freeHead != 0) {
        node = freeHead;
        libpadSendOutputReportAsync_data_3 = freeHead->next;
        freeHead->next = 0;
    }
    LeaveCriticalSection(&libpadSendOutputReportAsync_data);

    if (node == 0) {
        if (std_Alloc_destroy_Fn_data != 0)
            std_Alloc_destroy_Fn_data(memory);
        else
            free(memory);
        return 0x80010004;
    }

    node->id = storedId;
    node->data = memory;
    node->length = storedLength;
    node->next = 0;
    node->callback = storedCallback;

    EnterCriticalSection(&libpadSendOutputReportAsync_data);
    node->next = 0;
    if (libpadSendOutputReportAsync_data_2 == 0) {
        libpadSendOutputReportAsync_data_2 = node;
    } else {
        QueuedMessage* tail = libpadSendOutputReportAsync_data_2;
        while (tail->next != 0)
            tail = tail->next;
        tail->next = node;
    }
    LeaveCriticalSection(&libpadSendOutputReportAsync_data);

    ReleaseSemaphore(hObject_2, 1, 0);
    return 0;
}
}   // namespace ns_libpadSendOutputReportAsync

// @f4 0x141b38620
namespace ns_termPadLibrary {
// src: PDB 1.10.155 (_termPadLibrary)

extern uint8_t initPadLibrary_data;
extern uint8_t StartAddress_data;
extern uint8_t StartAddress_data_2;
extern uint8_t initPadLibrary_data_2;
extern HANDLE hThread_2;
extern HANDLE initPadLibrary_data_3;
extern HANDLE libpadDisconnect_data_2[];
extern HANDLE StartAddress_data_4[];
extern HANDLE hObject_2;
extern uint64_t std_Alloc_destroy_Fn_data;
extern uint64_t libpadDisconnect_data_3;

uint64_t libpadGetSystemTime();
void libpadTerminateAllDevice();
void libpadTerminateUtility();

bool TerminatePadLibrary()
{
    if (initPadLibrary_data == 1)
    {
        libpadTerminateAllDevice();
        StartAddress_data_2 = 0;
        DWORD exitCode = 0x103;
        if (hThread_2 != 0)
        {
            uint64_t start = libpadGetSystemTime();
            uint64_t now;
            do {
                GetExitCodeThread(hThread_2, &exitCode);
                Sleep(100);
                now = libpadGetSystemTime();
            } while (exitCode == 0x103 && now - start < 5000000);
            if (exitCode == 0x103)
                TerminateThread(hThread_2, 0);
            hThread_2 = 0;
        }
        StartAddress_data = 0;

        HANDLE* thread = libpadDisconnect_data_2;
        HANDLE* end = StartAddress_data_4;
        do
        {
            exitCode = 0x103;
            if (*thread != 0)
            {
                uint64_t start = libpadGetSystemTime();
                uint64_t now;
                do {
                    GetExitCodeThread(*thread, &exitCode);
                    Sleep(100);
                    now = libpadGetSystemTime();
                } while (exitCode == 0x103 && now - start < 5000000);
                if (exitCode == 0x103)
                    TerminateThread(*thread, 0);
                *thread = 0;
            }
            ++thread;
        } while ((int64_t)thread < (int64_t)end);

        initPadLibrary_data_2 = 0;
        ReleaseSemaphore(hObject_2, 1, 0);

        exitCode = 0x103;
        if (initPadLibrary_data_3 != 0)
        {
            uint64_t start = libpadGetSystemTime();
            uint64_t now;
            do {
                GetExitCodeThread(initPadLibrary_data_3, &exitCode);
                Sleep(100);
                now = libpadGetSystemTime();
            } while (exitCode == 0x103 && now - start < 5000000);
            if (exitCode == 0x103)
                TerminateThread(initPadLibrary_data_3, 0);
            initPadLibrary_data_3 = 0;
        }
        libpadTerminateUtility();
        initPadLibrary_data = 0;
    }
    libpadDisconnect_data_3 = 0;
    std_Alloc_destroy_Fn_data = 0;
    return true;
}
}   // namespace ns_termPadLibrary

// @f4 0x141b38a20
namespace ns_std_basic_string_assign_wchar_t_u_int64 {
struct WString;
extern WString* std_basic_string_assign(WString* self, const WString* rhs, size_t off, size_t count);
extern void std_basic_string_Copy(WString* self, size_t newCapacity, size_t oldSize);

struct WString {
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    } u;
    size_t size;
    size_t reserved;

    wchar_t* data() { return reserved >= 8 ? u.ptr : u.buf; }
    __forceinline void eos(size_t n)
    {
        size = n;
        data()[n] = 0;
    }
    static __forceinline void copy(wchar_t* dest, const wchar_t* src, size_t n)
    {
        if (n)
            memcpy(dest, src, n * sizeof(wchar_t));
    }
    __forceinline bool grow(size_t n)
    {
        if (n > 0x7ffffffffffffffeULL)
            std::_Xlength_error("string too long");
        if (reserved < n) {
            std_basic_string_Copy(this, n, size);
        } else if (n == 0) {
            eos(0);
        }
        return 0 < n;
    }
    WString& assign(const wchar_t* str, size_t count);
};

// src: reasoned name (basic_string<wchar_t>::assign)
WString& WString::assign(const wchar_t* str, size_t count)
{
    if (str && str >= data() && data() + size > str) {
        return *std_basic_string_assign(this, this, str - data(), count);
    }
    if (grow(count)) {
        copy(data(), str, count);
        eos(count);
    }
    return *this;
}
}   // namespace ns_std_basic_string_assign_wchar_t_u_int64

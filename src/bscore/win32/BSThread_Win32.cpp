// Functions of bscore/win32/BSThread_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141b15970
namespace ns_SetThreadName {
// Does nothing (an empty override or callback).
void SetThreadName_u_long_char()
{
}
}   // namespace ns_SetThreadName

// @f4 0x141b15980
namespace ns_BSThread_ctor {
extern "C" void* BSThread_vftable;
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void* section);

struct BSThread {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint8_t unk48;
};

extern "C" BSThread* BSThread_ctor(BSThread* self)
{
    self->vtable = &BSThread_vftable;
    InitializeCriticalSection(&self->unk08);
    self->unk30 = 0;
    self->unk38 = 0;
    self->unk40 = 0;
    self->unk48 = 0;
    return self;
}
}   // namespace ns_BSThread_ctor

// @f4 0x141b159c0
namespace ns_BSThread_dtor {
extern "C" void* BSThread_vftable;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* cs);

struct BSThread {
    void* vtable;
    uint8_t unk08[0x28];
    void* handle;
    uint8_t unk38[0x10];
    uint8_t flag48;
};

extern "C" void BSThread_dtor(BSThread* self)
{
    self->vtable = &BSThread_vftable;
    if (self->handle != nullptr) {
        self->flag48 = 0;
        EnterCriticalSection(&self->unk08);
        CloseHandle(self->handle);
        self->handle = nullptr;
        LeaveCriticalSection(&self->unk08);
    }
    DeleteCriticalSection(&self->unk08);
}
}   // namespace ns_BSThread_dtor

// @f4 0x141b15a30
namespace ns_BSThread_Initialize {
extern "C" __declspec(dllimport) void* __stdcall GetCurrentThread(void);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) void* __stdcall CreateThread(void* attrs, unsigned long long stackSize, unsigned long (__stdcall* start)(void*), void* param, unsigned long flags, unsigned long* threadId);
extern "C" __declspec(dllimport) int __stdcall SetThreadPriority(void* thread, int priority);
extern "C" __declspec(dllimport) unsigned long __stdcall ResumeThread(void* thread);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* apSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* apSection);

extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

unsigned long __stdcall cThreadProc(void* param);

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

struct BSCriticalSection
{
    char data[0x28];
};

class BSThread
{
public:
    enum StackSize { STACK_DEFAULT = 0 };

    virtual ~BSThread();

    // src: PC_PDB_2019 0x141b15a30
    bool Initialize(StackSize aeStackSize, const char* apName);

    BSCriticalSection CriticalSection;    // 0x08
    void* m_ThreadHandle;                           // 0x30
    void* m_ParentHandle;                           // 0x38
    unsigned int m_ThreadID;                        // 0x40
    unsigned int m_ParentID;                        // 0x44
    volatile bool bThreadIsActive;                  // 0x48
};

bool BSThread::Initialize(StackSize aeStackSize, const char* apName)
{
    ScopedMemoryContext context(0);
    bool result = m_ThreadHandle == 0;
    if (result)
    {
        m_ParentHandle = GetCurrentThread();
        m_ParentID = GetCurrentThreadId();
        m_ThreadHandle = CreateThread(0, aeStackSize, cThreadProc, this, 4, (unsigned long*)&m_ThreadID);
        EnterCriticalSection(&CriticalSection);
        if (m_ThreadHandle)
            SetThreadPriority(m_ThreadHandle, -1);
        bThreadIsActive = true;
        ResumeThread(m_ThreadHandle);
        LeaveCriticalSection(&CriticalSection);
    }
    return result;
}
}   // namespace ns_BSThread_Initialize

// @f4 0x141b15b20
namespace ns_BSThread_Close {
// A critical section, as the Windows API lays it out.  src: Win32
struct CriticalSection {
    void* debugInfo;               // 0x00
    long lockCount;                // 0x08
    long recursionCount;           // 0x0c
    void* owningThread;            // 0x10
    void* lockSemaphore;           // 0x18
    unsigned long long spinCount;  // 0x20
};

// Takes the critical section.  src: Win32
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection* section);

// Releases the critical section.  src: Win32
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection* section);

// Closes the handle.  src: Win32
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

// The object that owns a lock and a handle.  src: reasoned name
struct LockedHandle {
    uint8_t pad00[0x08];       // 0x00
    CriticalSection section;   // 0x08
    void* handle;              // 0x30
    uint8_t pad38[0x10];       // 0x38
    uint8_t field48;           // 0x48
};

// Closes the handle under the lock when one is open.
// src: reasoned name
void LockedHandle_Close(LockedHandle* self)
{
    if (self->handle != NULL) {
        self->field48 = 0;

        EnterCriticalSection(&self->section);
        CloseHandle(self->handle);
        self->handle = NULL;
        LeaveCriticalSection(&self->section);
    }
}
}   // namespace ns_BSThread_Close

// @f4 0x141b15b70
namespace ns_BSThread_Exit {
extern "C" __declspec(dllimport) __declspec(noreturn) void __stdcall ExitThread(unsigned long exitCode);

// src: Windows import (ExitThread); ends the calling thread with the code. Name unknown.
void BSThread_Exit(void* unused, unsigned long exitCode)
{
    ExitThread(exitCode);
}
}   // namespace ns_BSThread_Exit

// @f4 0x141b15b90
namespace ns_BSThread_SetThreadProcessor {
// Does nothing (an empty override or callback).
void BSThread_SetThreadProcessor()
{
}
}   // namespace ns_BSThread_SetThreadProcessor

// @f4 0x141b15ba0
namespace ns_BSThread_SetThreadPriority {
extern "C" __declspec(dllimport) int __stdcall SetThreadPriority(void* thread, int priority);

// src: reasoned layout: the thread handle at +0x30
struct Thread {
    char unk00[0x30];
    void* handle;  // 30
};

// src: Windows import (SetThreadPriority); sets the thread priority when the thread exists. Name unknown.
void BSThread_SetThreadPriority(const Thread* thread, int priority)
{
    void* handle = thread->handle;
    if (handle) {
        SetThreadPriority(handle, priority);
    }
}
}   // namespace ns_BSThread_SetThreadPriority

// @f4 0x141b15bc0
namespace ns_BSThread_SetName {
// Does nothing (an empty override or callback).
void BSThread_SetName()
{
}
}   // namespace ns_BSThread_SetName

// @f4 0x141b15bd0
namespace ns_cThreadProc {
void BSThread_CallThreadProc();

void cThreadProc(void)
{
    BSThread_CallThreadProc();
    return;
}
}   // namespace ns_cThreadProc

// @f4 0x141b15be0
namespace ns_BSThread_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x27];
    void* m30; // +0x30
    uint8_t pad38[0x10];
    unsigned char m48; // +0x48
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSThread_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
extern "C" __declspec(dllimport) void* __stdcall DeleteCriticalSection(void*);
extern "C" __declspec(dllimport) void* __stdcall EnterCriticalSection(void*);
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
extern "C" __declspec(dllimport) void* __stdcall LeaveCriticalSection(void*);

Object* BSThread_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = BSThread_vftable;
    if (apArg1->m30 != 0)
    {
        apArg1->m48 = 0;
        EnterCriticalSection(&apArg1->m8);
        CloseHandle(apArg1->m30);
        apArg1->m30 = 0;
        LeaveCriticalSection(&apArg1->m8);
    }
    DeleteCriticalSection(&apArg1->m8);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSThread_scalar_deleting_dtor

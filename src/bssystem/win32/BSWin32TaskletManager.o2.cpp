// Functions of bssystem/win32/BSWin32TaskletManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include <emmintrin.h>

// @f4 0x141b6c090
namespace ns_BSWin32TaskletManager_CloseTaskGroupData {
extern "C" {
    __declspec(dllimport) void EnterCriticalSection(void* cs);
    __declspec(dllimport) void LeaveCriticalSection(void* cs);
}

// The Win32 critical section embedded in a tasklet.
struct Win32CriticalSection {
    void* DebugInfo;
    int32_t LockCount;
    int32_t RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    uintptr_t SpinCount;
};

// src: RTTI (BSWin32TaskletManager, virtual slot 7)
struct BSWin32TaskletManager {
    void* vtablePtr;                    // 0x00
    uint64_t taskletData;               // 0x08
    uint64_t managerState;              // 0x10
    Win32CriticalSection lock;          // 0x18
    bool pendingFlag;                   // 0x40
    bool activeFlag;                    // 0x41

    bool CloseTaskGroupData(BSWin32TaskletManager* tasklet);
};

bool BSWin32TaskletManager::CloseTaskGroupData(BSWin32TaskletManager* tasklet)
{
    EnterCriticalSection(&tasklet->lock);
    bool consumed;
    if (tasklet->pendingFlag) {
        tasklet->activeFlag = false;
        consumed = true;
    } else {
        consumed = false;
    }
    LeaveCriticalSection(&tasklet->lock);
    return consumed;
}
}   // namespace ns_BSWin32TaskletManager_CloseTaskGroupData

// @f4 0x141b6c0e0
namespace ns_BSWin32TaskletManager_DestroyTaskGroupData {
class BGSProcedureRange
{
public:
    virtual ~BGSProcedureRange();
};

class BGSProcedureRangeCreator
{
public:
    void BSWin32TaskletManager_DestroyTaskGroupData(BGSProcedureRange* procedure);
};

void BGSProcedureRangeCreator::BSWin32TaskletManager_DestroyTaskGroupData(BGSProcedureRange* procedure)
{
    delete procedure;
}
}   // namespace ns_BSWin32TaskletManager_DestroyTaskGroupData

// @f4 0x141b6c100
namespace ns_BSWin32TaskletManager_QueueTaskData {
// src: FNV BSConsoleFileCache priority-bucket insertion; target uses semaphore without extra counter increment.
struct Inner{unsigned field0;unsigned field4;unsigned field8;unsigned fieldc;unsigned field10;unsigned field14;unsigned field18;unsigned field1c;unsigned field20;unsigned field24;unsigned field28;unsigned field2c;unsigned field30;unsigned field34;unsigned field38;unsigned field3c;unsigned field40;unsigned priority;};
struct Item{void* field0;unsigned char state;Inner* inner;void* field18;Item* next;};
struct Queue{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;CRITICAL_SECTION lock;Item* heads[64];Item** tails[64];HANDLE semaphore;bool BSWin32TaskletManager_QueueTaskData(Item*);};
bool Queue::BSWin32TaskletManager_QueueTaskData(Item* item){Inner* initial=item->inner;bool result;if(initial){EnterCriticalSection(&lock);Inner* inner=item->inner;unsigned index=inner->priority;if(index>=64)index=63;if(!heads[index])tails[index]=&heads[index];*tails[index]=item;tails[index]=&item->next;item->next=0;item->state=0;LeaveCriticalSection(&lock);ReleaseSemaphore(semaphore,1,0);result=true;}else result=false;return result;}
}   // namespace ns_BSWin32TaskletManager_QueueTaskData

// @f4 0x141b6c1d0
namespace ns_BSWin32TaskletManager_ProcessQueue {
class BSWin32TaskletData;
struct BSTaskletGroupData;

class BSWin32TaskletManager
{
public:
    uint8_t unk00[0x78];
    uint8_t bTerminated;
    uint8_t unk79[7];
    uint8_t QueueLock[0x28];
    BSWin32TaskletData* pQueueHead[0x40];
    uint8_t unk2a8[0x200];
    void* StartSemaphore;

    void ProcessQueue();

private:
    bool QueueTaskData(BSWin32TaskletData& taskData);
};

struct BSTaskletGroupData
{
    uint8_t unk00[0x10];
    void* semaphore;
    uint8_t lock[0x28];
    uint8_t unk40;
    uint8_t flag41;
    uint8_t flag42;
    uint8_t unk43[0x5];
    uint32_t limit48;
    uint32_t count4c;
};

class BSWin32TaskletData
{
public:
    virtual void unk00();
    virtual bool unk08();
    virtual void unk10();
    virtual void unk18();

    uint8_t m08;
    uint8_t pad09[7];
    BSTaskletGroupData* m10;
    uint8_t m18;
    uint8_t pad19[3];
    int32_t m1c;
    BSWin32TaskletData* m20;
};

// src: PC_PDB_2019 0x141b6c1d0
void BSWin32TaskletManager::ProcessQueue()
{
    if (bTerminated)
        return;

    uint8_t zero = 0;
    BSTaskletGroupData* nullGroup = 0;

    while (true)
    {
        BSTaskletGroupData* group = nullGroup;

        WaitForSingleObject(StartSemaphore, INFINITE);

        uint8_t proceed = (bTerminated == 0);
        if (proceed)
        {
            EnterCriticalSection((CRITICAL_SECTION*)&QueueLock);

            uint32_t index = static_cast<uint32_t>(zero);
            BSWin32TaskletData** slot = pQueueHead;
            BSWin32TaskletData* node;
            for (; index < 0x40; ++index, ++slot)
            {
                node = *slot;
                if (node)
                {
                    *slot = node->m20;
                    group = node->m10;
                    break;
                }
            }

            LeaveCriticalSection((CRITICAL_SECTION*)&QueueLock);

            if (node && group && proceed)
            {
                if (group->flag42 == zero)
                {
                    if (node->m18 == zero || node->unk08())
                    {
                        node->m18 = zero;
                        node->unk10();
                    }
                }

                if (node->m08 == zero || group->flag42 != zero)
                {
                    node->unk18();
                    node->m10 = 0;
                    _mm_mfence();
                    _InterlockedExchange((long*)&node->m1c, (long)zero);
                    EnterCriticalSection((CRITICAL_SECTION*)&group->lock);
                    ++group->count4c;
                    uint32_t count = group->count4c;
                    bool signal = (group->flag41 == zero && count == group->limit48);
                    LeaveCriticalSection((CRITICAL_SECTION*)&group->lock);
                    if (signal)
                        ReleaseSemaphore(group->semaphore, 1, 0);
                }
                else
                {
                    QueueTaskData(*node);
                }
            }
        }

        Sleep(1);
        if (bTerminated == zero)
            continue;
        break;
    }
}
}   // namespace ns_BSWin32TaskletManager_ProcessQueue

// @f4 0x141b6c350
namespace ns_BSWin32TaskletManager_ResumeTaskletThreads {
extern "C" __declspec(dllimport) unsigned long __stdcall ResumeThread(void* thread);

struct Manager {
    char unk00[0x2c];
    unsigned int count;   // 2c
    void* threads[1];     // 30
};

// src: Windows import (ResumeThread); resumes every worker thread. Name unknown.
void BSWin32TaskletManager_ResumeTaskletThreads(Manager* manager)
{
    for (unsigned int i = 0; i < manager->count; ++i) {
        ResumeThread(manager->threads[i]);
    }
}
}   // namespace ns_BSWin32TaskletManager_ResumeTaskletThreads

// @f4 0x141b6c390
namespace ns_BSWin32TaskletManager_ThreadInitProc {
extern "C" __declspec(dllimport) unsigned long __stdcall ResumeThread(void*);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void*, unsigned long);
extern "C" __declspec(dllimport) __declspec(noreturn) void __stdcall ExitThread(unsigned long);

struct ThreadStarter {
    char pad0[0x10];
    void* startEvent;           // 0x10
    volatile long pending;      // 0x18
    char pad1[0x2c - 0x1c];
    uint32_t count;             // 0x2c
    void* threads[1];           // 0x30
};

void BSWin32TaskletManager_ThreadInitProc(ThreadStarter* self)
{
    if (WaitForSingleObject(self->startEvent, 0xffffffff) == 0)
        _InterlockedDecrement(&self->pending);
    for (uint32_t i = 0; i < self->count; ++i)
        ResumeThread(self->threads[i]);
    ExitThread(0);
}
}   // namespace ns_BSWin32TaskletManager_ThreadInitProc

// @f4 0x141b6c3f0
namespace ns_BSWin32TaskletManager_ThreadProc {
extern "C" __declspec(dllimport) __declspec(noreturn) void __stdcall ExitThread(unsigned long exitCode);

void BSTaskletManager_OnStartup(void* worker);
void BSWin32TaskletManager_ProcessQueue(void* worker);
void BSTaskletManager_OnExit(void* worker);

// src: Windows import (ExitThread); the worker thread body: start, run, finish, then exit with 0. Name unknown.
void BSWin32TaskletManager_ThreadProc(void* worker)
{
    BSTaskletManager_OnStartup(worker);
    BSWin32TaskletManager_ProcessQueue(worker);
    BSTaskletManager_OnExit(worker);
    ExitThread(0);
}
}   // namespace ns_BSWin32TaskletManager_ThreadProc

// @f4 0x141b6c420
namespace ns_BSCountedSemaphore_ctor {
extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(void* lpSemaphoreAttributes, long lInitialCount,
                                                                long lMaximumCount, const char* lpName);

class BSSemaphoreBase
{
public:
    explicit BSSemaphoreBase(void* pHandle) : m_pHandle(pHandle)
    {
    }

    void* m_pHandle;                                        // +0x00
};

class BSCountedSemaphore : public BSSemaphoreBase
{
public:
    BSCountedSemaphore(int aiCount, int aiMaxCount);

    volatile int iCount;                                    // +0x08
    int iMaxCount;                                          // +0x0C
};

// src: PC_PDB_2019 0x141b6c420
BSCountedSemaphore::BSCountedSemaphore(int aiCount, int aiMaxCount)
    : BSSemaphoreBase(CreateSemaphoreA(0, aiCount, aiMaxCount, 0))
    , iCount(aiCount)
    , iMaxCount(aiMaxCount)
{
}
}   // namespace ns_BSCountedSemaphore_ctor

// @f4 0x141b6c460
namespace ns_BSTaskletManager_ctor {
extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(void*, long, long, const char*);

class BSTaskletManager {
public:
    void* vtable;
    bool bAvailable;
    bool bSignaled;
    uint8_t pada[0x6];
    void* InstanceSema;
    int32_t unk_18;
    int32_t unk_1c;
};

extern unsigned char BSTaskletManager_vftable[];

BSTaskletManager* BSTaskletManager_ctor(BSTaskletManager* apThis)
{
    apThis->vtable = BSTaskletManager_vftable;
    apThis->bAvailable = false;
    apThis->bSignaled = false;
    void* sema = CreateSemaphoreA(nullptr, 0, 1, nullptr);
    apThis->unk_1c = 1;
    apThis->InstanceSema = sema;
    (&apThis->unk_18)[0] = 0;
    return apThis;
}
}   // namespace ns_BSTaskletManager_ctor

// @f4 0x141b6c4c0
namespace ns_BSTaskletManager_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSTaskletManager;

void BSTaskletManager_dtor(BSTaskletManager* object);  // BSTaskletManager's destructor

// src: RTTI (slot 0 of BSTaskletManager's vtable, .?AVBSTaskletManager@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTaskletManager* object, unsigned int flags)
{
    BSTaskletManager_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTaskletManager_scalar_deleting_dtor

// @f4 0x141b6c520
namespace ns_BSWin32TaskletManager_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x78];
    unsigned char m80; // +0x80
    uint8_t pad81[0x427];
    void* m4a8; // +0x4a8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSWin32TaskletManager_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
extern "C" __declspec(dllimport) void* __stdcall DeleteCriticalSection(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTaskletManager_dtor(void*);

void* BSWin32TaskletManager_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = BSWin32TaskletManager_vftable;
    CloseHandle(apArg1->m4a8);
    DeleteCriticalSection(&apArg1->m80);
    BSTaskletManager_dtor(apArg1);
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
}   // namespace ns_BSWin32TaskletManager_scalar_deleting_dtor

// @f4 0x141b6c5d0
namespace ns_BSWin32TaskletGroupData_SignalTaskCompletion {
// src: FNV BSConsoleFileCache CompleteTask; target semaphore signaling after lock release.
struct Completion{void* field0;void* field8;HANDLE semaphore;CRITICAL_SECTION lock;unsigned char field40;bool pending;unsigned short field42;unsigned field44;unsigned count,completed;void BSWin32TaskletGroupData_SignalTaskCompletion();};
void Completion::BSWin32TaskletGroupData_SignalTaskCompletion(){EnterCriticalSection(&lock);++completed;bool done=!pending && completed==count;LeaveCriticalSection(&lock);if(done)ReleaseSemaphore(semaphore,1,0);}
}   // namespace ns_BSWin32TaskletGroupData_SignalTaskCompletion

// @f4 0x141b6c640
namespace ns_BSCountedSemaphore_Wait {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);

struct Semaphore {
    void* handle;             // 00
    volatile long count;      // 08
};

// src: Windows import (WaitForSingleObject, INFINITE); takes one unit of the semaphore and counts it. Name unknown.
void BSCountedSemaphore_Wait(Semaphore* semaphore)
{
    if (WaitForSingleObject(semaphore->handle, 0xffffffff) == 0) {
        _InterlockedDecrement(&semaphore->count);
    }
}
}   // namespace ns_BSCountedSemaphore_Wait

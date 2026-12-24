// Functions of bssystem/BSTaskJobber in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include <memory>

// @f4 0x141b61050
namespace ns_BSTaskJobber_Flush {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SpinWait {
    unsigned int uiCount;
    SpinWait() : uiCount(0) {}
    void Wait() {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class BSNonReentrantSpinLock {
public:
    volatile long lLock;
    void Lock();
    void Acquire() {
        SpinWait kSpin;
        while (_InterlockedCompareExchange(&lLock, 1, 0) != 0)
            kSpin.Wait();
        _mm_mfence();
    }
    bool TryLock() {
        bool bLocked = _InterlockedCompareExchange(&lLock, 1, 0) == 0;
        if (bLocked)
            _mm_mfence();
        return bLocked;
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

struct BSNonReentrantAutoLock {
    BSNonReentrantSpinLock *pLock;
    BSNonReentrantAutoLock(BSNonReentrantSpinLock &arLock) : pLock(&arLock) { pLock->Acquire(); }
    ~BSNonReentrantAutoLock() {
        if (pLock)
            pLock->Unlock();
    }
};

namespace BSJobs {
class JobList {
public:
    void Submit(JobList *apWaitForJobList, bool abSingleThreaded);
};
}

class BSTaskJobber {
public:
    class Task {
    public:
        virtual ~Task();
        Task *pNext;
    };

    void *pVTable;
    BSJobs::JobList *pJobListA[2];
    Task **pJobListAddingHeads;
    Task ***ppJobListAddingTails;
    Task *pYieldingTaskHead;
    Task **ppYieldingTaskTail;
    unsigned int uiMaxJobs;
    unsigned int uiWhichJoblistAdding;
    unsigned int uiAddedCount[2];
    BSNonReentrantSpinLock kListProtect;
    BSNonReentrantSpinLock kAddProtect;
    bool bSharedSlots;

    void Flush();

private:
    bool GetJobListAvailable();
    bool AddTaskJob(Task *apTask);
    void SubmitJobList() {
        if (uiAddedCount[uiWhichJoblistAdding]) {
            pJobListA[uiWhichJoblistAdding]->Submit(0, false);
            uiWhichJoblistAdding ^= 1;
            uiAddedCount[uiWhichJoblistAdding] = 0;
        }
    }
};

// src: PC_PDB_2019 0x141b61050
void BSTaskJobber::Flush()
{
    if (!kAddProtect.TryLock())
        return;
    if (GetJobListAvailable()) {
        kListProtect.Lock();
        Task *pTask = pYieldingTaskHead;
        Task **ppOldTail = ppYieldingTaskTail;
        ppYieldingTaskTail = &pYieldingTaskHead;
        pYieldingTaskHead = 0;
        kListProtect.Unlock();
        if (pTask) {
            Task *pNext = pTask->pNext;
            bool bAdded;
            for (;;) {
                bAdded = AddTaskJob(pTask);
                if (!bAdded) {
                    SubmitJobList();
                    if (!GetJobListAvailable())
                        break;
                    bAdded = AddTaskJob(pTask);
                }
                if (bAdded != true)
                    break;
                if (!pNext)
                    break;
                pTask = pNext;
                pNext = pNext->pNext;
            }
            if (!bAdded) {
                BSNonReentrantAutoLock kLock(kListProtect);
                *ppYieldingTaskTail = pTask;
                ppYieldingTaskTail = ppOldTail;
            }
            SubmitJobList();
        }
    }
    kAddProtect.Unlock();
}
}   // namespace ns_BSTaskJobber_Flush

// @f4 0x141b611e0
namespace ns_BSTaskJobber_Reset {
bool BSJobs_JobList_IsSubmitted(void* object);
void BSJobs_JobList_Wait(void* object);

struct State
{
    uint64_t unk00;
    void* unk08;
    void* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t* unk30;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t lock2;
    uint32_t lock1;
};

static inline void Lock(uint32_t* lock, uint32_t one, uint32_t zero)
{
    uint32_t spin = zero;
    while (_InterlockedCompareExchange((long*)lock, (long)one, (long)zero) != (long)zero) {
        if (spin < 10000) {
            ++spin;
            Sleep(0);
        } else {
            Sleep(one);
        }
    }
    _mm_mfence();
}

static inline void Unlock(uint32_t* lock, uint32_t zero)
{
    if (lock != 0) {
        _mm_mfence();
        _InterlockedExchange((long*)lock, (long)zero);
    }
}

void BSTaskJobber_Reset(State* self)
{
    uint32_t* firstLock = &self->lock1;
    Lock(firstLock, 1, 0);

    if (BSJobs_JobList_IsSubmitted(self->unk08))
        BSJobs_JobList_Wait(self->unk08);

    if (BSJobs_JobList_IsSubmitted(self->unk10))
        BSJobs_JobList_Wait(self->unk10);

    self->unk3c = 0;
    self->unk40 = 0;
    self->unk44 = 0;

    uint32_t* secondLock = &self->lock2;
    Lock(secondLock, 1, 0);

    self->unk30 = &self->unk28;
    self->unk28 = 0;

    Unlock(secondLock, 0);
    Unlock(firstLock, 0);
}
}   // namespace ns_BSTaskJobber_Reset

// @f4 0x141b612f0
namespace ns_BSTaskJobber_JobFn {
struct Node {
    void* vtable;
    Node* next;
};

extern "C" void BSTaskJobber_JobFn(Node* self)
{
    Node* node = self;
    do {
        Node* next = node->next;
        void** vtable = reinterpret_cast<void**>(node->vtable);
        node->next = nullptr;
        reinterpret_cast<void(*)(Node*)>(vtable[1])(node);
        node = next;
    } while (node != nullptr);
}
}   // namespace ns_BSTaskJobber_JobFn

// @f4 0x141b61340
namespace ns_lambda_224d95ed_operator_call {
namespace BSJobs {
class JobList {
public:
    void Submit(JobList* apDependentList, bool abWait);
};
}

class BSTaskJobber {
public:
    class Task;

    uint8_t pad00[0x08];
    BSJobs::JobList* jobLists[2];
    uint8_t pad18[0x24];
    uint32_t activeListIndex;
    uint32_t listCounts[2];

private:
    bool AddTaskJob(Task* apTask);
    bool GetJobListAvailable();

    friend bool lambda_224d95ed_operator_call(const struct TaskJobberLambda* self, Task* apTask);
};

struct TaskJobberLambda {
    BSTaskJobber* jobber;
};

// src: PC_PDB_2019 0x141b61340
bool lambda_224d95ed_operator_call(const TaskJobberLambda* self, BSTaskJobber::Task* apTask) {
    bool added = self->jobber->AddTaskJob(apTask);
    if (!added) {
        BSTaskJobber* jobber = self->jobber;
        uint32_t idx = jobber->activeListIndex;
        if (jobber->listCounts[idx] != 0) {
            jobber->jobLists[idx]->Submit(0, false);
            jobber->activeListIndex ^= 1;
            jobber->listCounts[jobber->activeListIndex] = 0;
        }
        if (self->jobber->GetJobListAvailable()) {
            return self->jobber->AddTaskJob(apTask);
        }
    }
    return added;
}
}   // namespace ns_lambda_224d95ed_operator_call

// @f4 0x141b613e0
namespace ns_BSTaskJobber_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTaskJobber_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

Object* BSTaskJobber_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    void* value = apArg1->m18;
    apArg1->m0 = BSTaskJobber_vftable;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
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
}   // namespace ns_BSTaskJobber_scalar_deleting_dtor

// @f4 0x141b61480
namespace ns_BSTaskJobber_Task_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVTask@BSTaskJobber@@)
class BSTaskJobber {
public:
    class Task {
    public:
        virtual ~Task() {}
    };
};

// src: RTTI (slot 0 of BSTaskJobber::Task's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTaskJobber::Task* object, unsigned int flags)
{
    object->BSTaskJobber::Task::~Task();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTaskJobber_Task_scalar_deleting_dtor

// @f4 0x141b614d0
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSTaskJobber_AddTaskJob {
#define _VARIADIC_MAX 10

// src: PC_PDB_2019 0x141b614d0
//
// BSTaskJobber::AddTaskJob queues a task on the current job list and threads it into the
// shared add-list; once the list has reached its job limit the task joins the hash bucket
// chain of the shared list instead, and the jobber refuses the task when it does not share
// its slots.

namespace BSJobs
{
class JobList;
}

void BSJobs_JobList_AddJob(BSJobs::JobList* apList, void (*apCallback)(void*), void* apData, const char* apName);

struct BSNonReentrantSpinLock
{
	volatile long iLock;
};

class BSTaskJobber
{
public:
	class Task
	{
	public:
		virtual void Unk00();

		Task* pNext;          // 0x08
		BSTaskJobber* pOwner; // 0x10
	};

	virtual void Unk01();

private:
	BSJobs::JobList* pJobListA[2];       // 0x08
	Task** pJobListAddingHeads;          // 0x18
	Task*** ppJobListAddingTails;        // 0x20
	Task* pYieldingTaskHead;             // 0x28
	Task** ppYieldingTaskTail;           // 0x30
	unsigned int uiMaxJobs;              // 0x38
	unsigned int uiWhichJoblistAdding;   // 0x3c
	unsigned int uiAddedCount[2];        // 0x40
	BSNonReentrantSpinLock kListProtect; // 0x48
	BSNonReentrantSpinLock kAddProtect;  // 0x4c
	bool bSharedSlots;                   // 0x50

	static void JobFn(void* apData);

	bool AddTaskJob(Task* apTask);
};

bool BSTaskJobber::AddTaskJob(Task* apTask)
{
	unsigned int uiJobList = uiWhichJoblistAdding;
	unsigned int uiAdded = uiAddedCount[uiJobList];
	if (uiAdded < uiMaxJobs)
	{
		BSJobs_JobList_AddJob(pJobListA[uiJobList], JobFn, apTask, 0);
		uiAddedCount[uiWhichJoblistAdding] = uiAdded + 1;
		apTask->pOwner = this;
		apTask->pNext = 0;
		if (bSharedSlots)
		{
			pJobListAddingHeads[uiAdded] = apTask;
			ppJobListAddingTails[uiAdded] = &apTask->pNext;
		}
		return true;
	}

	if (bSharedSlots)
	{
		unsigned int uiBucket = (uiMaxJobs - 1) & uiAdded;
		Task** ppTail = ppJobListAddingTails[uiBucket];
		*ppTail = apTask;
		ppJobListAddingTails[uiBucket] = &apTask->pNext;
		uiAddedCount[uiWhichJoblistAdding] = uiAdded + 1;
		apTask->pNext = 0;
		apTask->pOwner = this;
		return true;
	}
	return false;
}
}   // namespace ns_BSTaskJobber_AddTaskJob
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x141b615c0
namespace ns_BSTaskJobber_GetJobListAvailable {
extern "C" bool BSJobs_JobList_IsSubmitted(void* ptr);
extern "C" bool BSJobs_JobList_TryWait(void* ptr);

struct Cls {
    void* pad0;
    void* slots[2];
    uint8_t unk18[0x24];
    uint32_t unk3c;
    uint32_t unk40[2];
};

extern "C" bool BSTaskJobber_GetJobListAvailable(Cls* self)
{
    uint32_t edi = self->unk3c;
    Cls* rbx = self;
    void** rsi = &self->pad0 + edi;
    if (BSJobs_JobList_IsSubmitted(self->slots[edi])) {
        if (!BSJobs_JobList_TryWait(rsi[1])) {
            edi ^= 1;
            if (BSJobs_JobList_IsSubmitted(rbx->slots[edi])) {
                if (!BSJobs_JobList_TryWait(rbx->slots[edi])) {
                    return false;
                }
            }
            rbx->unk40[edi] = 0;
            rbx->unk3c = edi;
        }
    }
    return true;
}
}   // namespace ns_BSTaskJobber_GetJobListAvailable

// @f4 0x141b61690
namespace ns_BSTaskJobber_SubmitCurrentJobListAndSwap {
uint64_t BSJobs_JobList_Submit(uint64_t, uint32_t, uint32_t);

void BSTaskJobber_SubmitCurrentJobListAndSwap(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x3c);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + (static_cast<uint64_t>(value1) * 4) + 0x40);
    if (value2 == 0) {
        return;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + (static_cast<uint64_t>(value1) * 8) + 0x8);
    BSJobs_JobList_Submit(value3, 0, 0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x3c) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x3c) ^ 1);
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg1 + 0x3c);
    *reinterpret_cast<uint32_t*>(arg1 + (static_cast<uint64_t>(value6) * 4) + 0x40) = 0;
    return;
}
}   // namespace ns_BSTaskJobber_SubmitCurrentJobListAndSwap

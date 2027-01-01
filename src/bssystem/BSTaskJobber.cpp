// Functions of bssystem/BSTaskJobber in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include <windows.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include <memory>
#include "shared/ListNode.h"
#include "BSNonReentrantSpinLock.h"

// @f4 0x141b60b10  bssystem/BSTaskJobber.cpp:26
namespace ns_BSTaskJobber_Task_ctor {
// Reference: saved FNV four-word reset constructor; target named vtable and16-byte zeroed payload independently verified.
// src: original RTTI ??_7Task@BSTaskJobber@@6B@. Explicit ABI storage view.
extern const unsigned char BSTaskJobber_Task_vftable[];
struct Fields {void* pNext;void* pOwner;};
namespace BSTaskJobber {
struct Task {const void* vtable;Fields fields;Task* BSTaskJobber_Task_ctor();};
Task* Task::BSTaskJobber_Task_ctor(){vtable=BSTaskJobber_Task_vftable;memset(&fields,0,sizeof(fields));return this;}
}
}   // namespace ns_BSTaskJobber_Task_ctor

// @f4 0x141b60b30  bssystem/BSTaskJobber.cpp:30
namespace ns_BSTaskJobber_Task_dtor {
// The destructor of BSTaskJobber::Task: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace BSTaskJobber {
// src: RTTI
class Task {
public:
    virtual ~Task();
};
}

BSTaskJobber::Task::~Task()
{
}
}   // namespace ns_BSTaskJobber_Task_dtor

// @f4 0x141b60b50  bssystem/BSTaskJobber.cpp:34
namespace ns_BSTaskJobber_Task_TaskYield {
void* BSTaskJobber_YieldTask(void* owner, void* task);

struct Task {
    void* unk00;   // 00
    void* pNext;   // 08
    void* pOwner;   // 10
    void TaskYield();
};

// src: reasoned; BSTaskJobber_YieldTask on the task owner with the task. Name unknown.
void Task::TaskYield()
{
    BSTaskJobber_YieldTask(pOwner, this);
}
}   // namespace ns_BSTaskJobber_Task_TaskYield

// @f4 0x141b60b70  bssystem/BSTaskJobber.cpp:55
namespace ns_BSTaskJobber_ctor {
// src: PC_PDB_2019 0x141b60b70

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t auiSize, unsigned auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned* apInitFence);
};

namespace BSJobs {
    class JobList;
}

class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock() : uiLock(0) {}
    uint64_t uiLock;
};

class BSTaskJobber {
public:
    struct Task;

    BSTaskJobber(bool abSharedSlots, unsigned int auiMaxJobs);
    virtual ~BSTaskJobber();

    BSJobs::JobList* pJobListA[2];
    Task** pJobListAddingHeads;
    Task*** ppJobListAddingTails;
    Task* pYieldingTaskHead;
    Task** ppYieldingTaskTail;
    unsigned int uiMaxJobs;
    unsigned int uiWhichJoblistAdding;
    unsigned int uiAddedCount[2];
    BSNonReentrantSpinLock kListProtect;
    bool bSharedSlots;
};

BSTaskJobber::BSTaskJobber(bool abSharedSlots, unsigned int auiMaxJobs)
    : pJobListAddingHeads(0)
    , ppJobListAddingTails(0)
    , pYieldingTaskHead(0)
    , ppYieldingTaskTail(&pYieldingTaskHead)
    , uiMaxJobs(auiMaxJobs)
    , uiWhichJoblistAdding(0)
    , kListProtect()
    , bSharedSlots(abSharedSlots)
{
    pJobListA[1] = 0;
    pJobListA[0] = 0;
    uiAddedCount[0] = 0;
    uiAddedCount[1] = 0;

    if (abSharedSlots) {
        size_t uitotalsize = static_cast<size_t>(auiMaxJobs) * 16;
        void* pMem = MemoryManager::GetSingleton()->Allocate(uitotalsize, 0, false);
        pJobListAddingHeads = static_cast<Task**>(pMem);
        ppJobListAddingTails = reinterpret_cast<Task***>(static_cast<Task**>(pMem) + uiMaxJobs);
        memset(pMem, 0, uitotalsize);
    }
}
}   // namespace ns_BSTaskJobber_ctor

// @f4 0x141b60c30  bssystem/BSTaskJobber.cpp:70
extern "C" void* BSTaskJobber_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void BSTaskJobber_dtor(void* self)
{
    void* ptr = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x18);
    *reinterpret_cast<void**>(self) = &BSTaskJobber_vftable;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
}

// @f4 0x141b60de0  bssystem/BSTaskJobber.cpp:130
namespace ns_BSTaskJobber_Shutdown {
extern "C" void BSTaskJobber_Reset(void* self);
extern "C" void BSJobs_JobList_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct BSTaskJobber {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void BSTaskJobber_Shutdown(BSTaskJobber* self)
{
    BSTaskJobber_Reset(self);

    void* p1 = self->unk08;
    if (p1 != nullptr) {
        BSJobs_JobList_dtor(p1);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p1, false);
    }

    void* p2 = self->unk10;
    if (p2 != nullptr) {
        BSJobs_JobList_dtor(p2);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p2, false);
    }
}
}   // namespace ns_BSTaskJobber_Shutdown

// @f4 0x141b60e90  bssystem/BSTaskJobber.cpp:240
namespace ns_BSTaskJobber_AttachTask {
// The intrusive list node.  src: reasoned name
struct Task {
    void* m_pField0;    // +0x00
    void* m_pField8;    // +0x08
    void* m_pField10;   // +0x10
};

// The lock owner.  src: reasoned name
struct BSTaskJobber {
    uint8_t m_pad000[0x30];
    Task* ppYieldingTaskTail;    // +0x30
    uint8_t m_pad038[0x10];
    volatile long kListProtect; // +0x48
    bool AttachTask(Task* node);
};

// Pushes the node under the spin lock.  src: reasoned name
bool BSTaskJobber::AttachTask(Task* apTask)
{
    bool acquired = _InterlockedCompareExchange(&kListProtect, 1, 0) == 0;
    if (acquired) {
        _mm_mfence();

        apTask->m_pField10 = this;
        apTask->m_pField8 = 0;

        Task* pOld = ppYieldingTaskTail;
        pOld->m_pField0 = apTask;
        ppYieldingTaskTail = (Task*)((char*)apTask + 8);

        _mm_mfence();
        _InterlockedExchange(&kListProtect, 0);
    }

    return acquired;
}
}   // namespace ns_BSTaskJobber_AttachTask

// @f4 0x141b60ee0  bssystem/BSTaskJobber.cpp:253
namespace ns_BSTaskJobber_ForceProcess {
struct BSNonReentrantSpinLock
{
    volatile long uiLock;
    bool TryLock() { bool ok = _InterlockedCompareExchange(&uiLock, 1, 0) == 0; if (ok) _mm_mfence(); return ok; }
    void Unlock() { _mm_mfence(); _InterlockedExchange(&uiLock, 0); }
};

struct BSPrecisionTimer { static long long GetTimer(); };
extern const float BSPrecisionTimer_fFrequencyMS;

class BSTaskJobber
{
public:
    struct Task { virtual ~Task(); virtual void Process(); Task* pNext; };
    void Flush();
    void ForceProcess(float afUpdateBudgetMS);

    virtual ~BSTaskJobber();
    char pad08[0x20];
    Task* pYieldingTaskHead;                // 0x28
    Task** ppYieldingTaskTail;              // 0x30
    char pad38[0x10];
    BSNonReentrantSpinLock kListProtect;    // 0x48
};

// src: PC_PDB_2019 0x141b60ee0
void BSTaskJobber::ForceProcess(float afUpdateBudgetMS)
{
    long long start = BSPrecisionTimer::GetTimer();
    long long budget = (long long)(BSPrecisionTimer_fFrequencyMS * afUpdateBudgetMS);
    do {
        Flush();
        if (kListProtect.TryLock()) {
            Task* t = pYieldingTaskHead;
            if (t) {
                pYieldingTaskHead = t->pNext;
                if (!pYieldingTaskHead)
                    ppYieldingTaskTail = &pYieldingTaskHead;
                t->pNext = 0;
                kListProtect.Unlock();
                t->Process();
            } else {
                kListProtect.Unlock();
                return;
            }
        }
    } while (BSPrecisionTimer::GetTimer() - start <= budget);
}
}   // namespace ns_BSTaskJobber_ForceProcess

// @f4 0x141b60fb0  bssystem/BSTaskJobber.cpp:282
namespace ns_BSTaskJobber_YieldTask {

struct BSTaskJobber {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    ListNode** tail;
    uint64_t unk38;
    uint64_t unk40;
    BSSpinLock lock;
    void YieldTask(ListNode* node, void* data);
};

void BSTaskJobber::YieldTask(ListNode* apTask, void* data)
{
    uint32_t spinCount = 0;
    while (_InterlockedCompareExchange((long*)&lock.owningThread, 1, 0) != 0) {
        if (spinCount < 10000) {
            ++spinCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();

    apTask->next = 0;
    ListNode** tailSlot = tail;
    *tailSlot = apTask;
    tail = &apTask->next;

    if (&lock != 0) {
        _mm_mfence();
        _InterlockedExchange((long*)&lock.owningThread, 0);
    }
}
}   // namespace ns_BSTaskJobber_YieldTask

// @f4 0x141b61050  bssystem/BSTaskJobber.cpp:291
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
    volatile long uiLock;
    void Lock();
    void Acquire() {
        SpinWait kSpin;
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0)
            kSpin.Wait();
        _mm_mfence();
    }
    bool TryLock() {
        bool bLocked = _InterlockedCompareExchange(&uiLock, 1, 0) == 0;
        if (bLocked)
            _mm_mfence();
        return bLocked;
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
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
        Task *ptask = pYieldingTaskHead;
        Task **ppoldTail = ppYieldingTaskTail;
        ppYieldingTaskTail = &pYieldingTaskHead;
        pYieldingTaskHead = 0;
        kListProtect.Unlock();
        if (ptask) {
            Task *pnext = ptask->pNext;
            bool bAdded;
            for (;;) {
                bAdded = AddTaskJob(ptask);
                if (!bAdded) {
                    SubmitJobList();
                    if (!GetJobListAvailable())
                        break;
                    bAdded = AddTaskJob(ptask);
                }
                if (bAdded != true)
                    break;
                if (!pnext)
                    break;
                ptask = pnext;
                pnext = pnext->pNext;
            }
            if (!bAdded) {
                BSNonReentrantAutoLock kLock(kListProtect);
                *ppYieldingTaskTail = ptask;
                ppYieldingTaskTail = ppoldTail;
            }
            SubmitJobList();
        }
    }
    kAddProtect.Unlock();
}
}   // namespace ns_BSTaskJobber_Flush

// @f4 0x141b611e0  bssystem/BSTaskJobber.cpp:106
namespace ns_BSTaskJobber_Reset {
bool BSJobs_JobList_IsSubmitted(void* object);
void BSJobs_JobList_Wait(void* object);

struct BSTaskJobber
{
    uint64_t unk00;
    void* unk08;
    void* unk10;
    uint64_t pJobListAddingHeads;
    uint64_t ppJobListAddingTails;
    uint64_t pYieldingTaskHead;
    uint64_t* ppYieldingTaskTail;
    uint32_t uiMaxJobs;
    uint32_t uiWhichJoblistAdding;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t kListProtect;
    uint32_t kAddProtect;
    void Reset();
};

static inline void Lock(uint32_t* lock, uint32_t one, uint32_t zero)
{
    uint32_t spin = zero;
    while (_InterlockedCompareExchange(lock, (long)one, (long)zero) != (long)zero) {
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
        _InterlockedExchange(lock, (long)zero);
    }
}

void BSTaskJobber::Reset()
{
    uint32_t* firstLock = &kAddProtect;
    Lock(firstLock, 1, 0);

    if (BSJobs_JobList_IsSubmitted(unk08))
        BSJobs_JobList_Wait(unk08);

    if (BSJobs_JobList_IsSubmitted(unk10))
        BSJobs_JobList_Wait(unk10);

    uiWhichJoblistAdding = 0;
    unk40 = 0;
    unk44 = 0;

    uint32_t* secondLock = &kListProtect;
    Lock(secondLock, 1, 0);

    ppYieldingTaskTail = &pYieldingTaskHead;
    pYieldingTaskHead = 0;

    Unlock(secondLock, 0);
    Unlock(firstLock, 0);
}
}   // namespace ns_BSTaskJobber_Reset

// @f4 0x141b612f0  bssystem/BSTaskJobber.cpp:351
struct Node {
    void* vtable;
    Node* next;
};

extern "C" void BSTaskJobber_JobFn(Node* apData)
{
    Node* ptask = apData;
    do {
        Node* pnext = ptask->next;
        void** vtable = reinterpret_cast<void**>(ptask->vtable);
        ptask->next = nullptr;
        reinterpret_cast<void(*)(Node*)>(vtable[1])(ptask);
        ptask = pnext;
    } while (ptask != nullptr);
}

// @f4 0x141b61340  bssystem/BSTaskJobber.cpp:309
namespace ns_BSTaskJobber_lambda_224d95ed_operator_call {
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
    BSJobs::JobList* pJobListA[2];
    uint8_t pad18[0x24];
    uint32_t uiWhichJoblistAdding;
    uint32_t uiAddedCount[2];

private:
    bool AddTaskJob(Task* apTask);
    bool GetJobListAvailable();

    friend bool BSTaskJobber_lambda_224d95ed_operator_call(const struct TaskJobberLambda* self, Task* apTask);
};

struct TaskJobberLambda {
    BSTaskJobber* __this;
};

// src: PC_PDB_2019 0x141b61340
bool BSTaskJobber_lambda_224d95ed_operator_call(const TaskJobberLambda* self, BSTaskJobber::Task* apTask) {
    bool bresult = self->__this->AddTaskJob(apTask);
    if (!bresult) {
        BSTaskJobber* jobber = self->__this;
        uint32_t idx = jobber->uiWhichJoblistAdding;
        if (jobber->uiAddedCount[idx] != 0) {
            jobber->pJobListA[idx]->Submit(0, false);
            jobber->uiWhichJoblistAdding ^= 1;
            jobber->uiAddedCount[jobber->uiWhichJoblistAdding] = 0;
        }
        if (self->__this->GetJobListAvailable()) {
            return self->__this->AddTaskJob(apTask);
        }
    }
    return bresult;
}
}   // namespace ns_BSTaskJobber_lambda_224d95ed_operator_call

// @f4 0x141b613e0
namespace ns_BSTaskJobber_scalar_deleting_dtor {
struct BSTaskJobber;

struct BSTaskJobber
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* pJobListAddingHeads; // +0x18
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTaskJobber_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

BSTaskJobber* BSTaskJobber_scalar_deleting_dtor(BSTaskJobber* apArg1, int apArg2)
{
    void* value = apArg1->pJobListAddingHeads;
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

// @f4 0x141b614d0  bssystem/BSTaskJobber.cpp:178
#pragma push_macro("_VARIADIC_MAX")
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
	unsigned int uicount = uiAddedCount[uiJobList];
	if (uicount < uiMaxJobs)
	{
		BSJobs_JobList_AddJob(pJobListA[uiJobList], JobFn, apTask, 0);
		uiAddedCount[uiWhichJoblistAdding] = uicount + 1;
		apTask->pOwner = this;
		apTask->pNext = 0;
		if (bSharedSlots)
		{
			pJobListAddingHeads[uicount] = apTask;
			ppJobListAddingTails[uicount] = &apTask->pNext;
		}
		return true;
	}

	if (bSharedSlots)
	{
		unsigned int uipos = (uiMaxJobs - 1) & uicount;
		Task** ppTail = ppJobListAddingTails[uipos];
		*ppTail = apTask;
		ppJobListAddingTails[uipos] = &apTask->pNext;
		uiAddedCount[uiWhichJoblistAdding] = uicount + 1;
		apTask->pNext = 0;
		apTask->pOwner = this;
		return true;
	}
	return false;
}
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x141b615c0  bssystem/BSTaskJobber.cpp:145
namespace ns_BSTaskJobber_GetJobListAvailable {
extern "C" bool BSJobs_JobList_IsSubmitted(void* ptr);
extern "C" bool BSJobs_JobList_TryWait(void* ptr);

struct BSTaskJobber {
    void* pad0;
    void* pJobListA[2];
    uint8_t unk18[0x24];
    uint32_t uiWhichJoblistAdding;
    uint32_t uiAddedCount[2];
};

extern "C" bool BSTaskJobber_GetJobListAvailable(BSTaskJobber* self)
{
    uint32_t uiwhich = self->uiWhichJoblistAdding;
    BSTaskJobber* rbx = self;
    void** rsi = &self->pad0 + uiwhich;
    if (BSJobs_JobList_IsSubmitted(self->pJobListA[uiwhich])) {
        if (!BSJobs_JobList_TryWait(rsi[1])) {
            uiwhich ^= 1;
            if (BSJobs_JobList_IsSubmitted(rbx->pJobListA[uiwhich])) {
                if (!BSJobs_JobList_TryWait(rbx->pJobListA[uiwhich])) {
                    return false;
                }
            }
            rbx->uiAddedCount[uiwhich] = 0;
            rbx->uiWhichJoblistAdding = uiwhich;
        }
    }
    return true;
}
}   // namespace ns_BSTaskJobber_GetJobListAvailable

// @f4 0x141b61690  bssystem/BSTaskJobber.cpp:164
namespace ns_BSTaskJobber_SubmitCurrentJobListAndSwap {
struct BSTaskJobber { char pad00[0x3c]; unsigned int uiWhichJoblistAdding; };   // the members used here

uint64_t BSJobs_JobList_Submit(uint64_t, uint32_t, uint32_t);

void BSTaskJobber_SubmitCurrentJobListAndSwap(BSTaskJobber* self)
{
    const uint32_t oldWhichJoblistAdding = self->uiWhichJoblistAdding;
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(reinterpret_cast<uint64_t>(self) + (static_cast<uint64_t>(oldWhichJoblistAdding) * 4) + 0x40);
    if (value2 == 0) {
        return;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<uint64_t>(self) + (static_cast<uint64_t>(oldWhichJoblistAdding) * 8) + 0x8);
    BSJobs_JobList_Submit(value3, 0, 0);
    self->uiWhichJoblistAdding = (self->uiWhichJoblistAdding ^ 1);
    const uint32_t whichJoblistAdding = self->uiWhichJoblistAdding;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint64_t>(self) + (static_cast<uint64_t>(whichJoblistAdding) * 4) + 0x40) = 0;
    return;
}
}   // namespace ns_BSTaskJobber_SubmitCurrentJobListAndSwap

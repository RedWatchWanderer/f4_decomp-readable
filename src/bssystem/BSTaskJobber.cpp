// Functions of bssystem/BSTaskJobber in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include <windows.h>

// @f4 0x141b60b10
namespace ns_BSTaskJobber_Task_ctor {
// Reference: saved FNV four-word reset constructor; target named vtable and16-byte zeroed payload independently verified.
// src: original RTTI ??_7Task@BSTaskJobber@@6B@. Explicit ABI storage view.
extern const unsigned char BSTaskJobber_Task_vftable[];
struct Fields {void* first;void* second;};
namespace BSTaskJobber {
struct Task {const void* vtable;Fields fields;Task* BSTaskJobber_Task_ctor();};
Task* Task::BSTaskJobber_Task_ctor(){vtable=BSTaskJobber_Task_vftable;memset(&fields,0,sizeof(fields));return this;}
}
}   // namespace ns_BSTaskJobber_Task_ctor

// @f4 0x141b60b30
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

// @f4 0x141b60b50
namespace ns_BSTaskJobber_Task_TaskYield {
void* BSTaskJobber_YieldTask(void* owner, void* task);

struct Task {
    void* unk00;   // 00
    void* unk08;   // 08
    void* owner;   // 10
};

// src: reasoned; BSTaskJobber_YieldTask on the task owner with the task. Name unknown.
void* BSTaskJobber_Task_TaskYield(Task* task)
{
    return BSTaskJobber_YieldTask(task->owner, task);
}
}   // namespace ns_BSTaskJobber_Task_TaskYield

// @f4 0x141b60b70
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
        size_t uiSize = static_cast<size_t>(auiMaxJobs) * 16;
        void* pMem = MemoryManager::GetSingleton()->Allocate(uiSize, 0, false);
        pJobListAddingHeads = static_cast<Task**>(pMem);
        ppJobListAddingTails = reinterpret_cast<Task***>(static_cast<Task**>(pMem) + uiMaxJobs);
        memset(pMem, 0, uiSize);
    }
}
}   // namespace ns_BSTaskJobber_ctor

// @f4 0x141b60c30
namespace ns_BSTaskJobber_dtor {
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
}   // namespace ns_BSTaskJobber_dtor

// @f4 0x141b60de0
namespace ns_BSTaskJobber_Shutdown {
extern "C" void BSTaskJobber_Reset(void* self);
extern "C" void BSJobs_JobList_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void BSTaskJobber_Shutdown(Cls* self)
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

// @f4 0x141b60e90
namespace ns_BSTaskJobber_AttachTask {
// The intrusive list node.  src: reasoned name
struct ListNode {
    void* m_pField0;    // +0x00
    void* m_pField8;    // +0x08
    void* m_pField10;   // +0x10
};

// The lock owner.  src: reasoned name
struct LockOwner {
    uint8_t m_pad000[0x30];
    ListNode* m_pField30;    // +0x30
    uint8_t m_pad038[0x10];
    volatile long m_lLock48; // +0x48
};

// Pushes the node under the spin lock.  src: reasoned name
bool BSTaskJobber_AttachTask(LockOwner* self, ListNode* node)
{
    bool acquired = _InterlockedCompareExchange(&self->m_lLock48, 1, 0) == 0;
    if (acquired) {
        _mm_mfence();

        node->m_pField10 = self;
        node->m_pField8 = 0;

        ListNode* pOld = self->m_pField30;
        pOld->m_pField0 = node;
        self->m_pField30 = (ListNode*)((char*)node + 8);

        _mm_mfence();
        _InterlockedExchange(&self->m_lLock48, 0);
    }

    return acquired;
}
}   // namespace ns_BSTaskJobber_AttachTask

// @f4 0x141b60ee0
namespace ns_BSTaskJobber_ForceProcess {
struct BSNonReentrantSpinLock
{
    volatile long lLock;
    bool TryLock() { bool ok = _InterlockedCompareExchange(&lLock, 1, 0) == 0; if (ok) _mm_mfence(); return ok; }
    void Unlock() { _mm_mfence(); _InterlockedExchange(&lLock, 0); }
};

struct BSPrecisionTimer { static long long GetTimer(); };
extern const float BSPrecisionTimer_fFrequencyMS;

class BSTaskJobber
{
public:
    struct Task { virtual ~Task(); virtual void Run(); Task* pNext; };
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
                t->Run();
            } else {
                kListProtect.Unlock();
                return;
            }
        }
    } while (BSPrecisionTimer::GetTimer() - start <= budget);
}
}   // namespace ns_BSTaskJobber_ForceProcess

// @f4 0x141b60fb0
namespace ns_BSTaskJobber_YieldTask {
struct ListNode {
    void* data;
    ListNode* next;
};

struct ListOwner {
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
};

void BSTaskJobber_YieldTask(ListOwner* owner, ListNode* node, void* data)
{
    uint32_t spinCount = 0;
    while (_InterlockedCompareExchange((long*)&owner->lock.owningThread, 1, 0) != 0) {
        if (spinCount < 10000) {
            ++spinCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();

    node->next = 0;
    ListNode** tailSlot = owner->tail;
    *tailSlot = node;
    owner->tail = &node->next;

    if (&owner->lock != 0) {
        _mm_mfence();
        _InterlockedExchange((long*)&owner->lock.owningThread, 0);
    }
}
}   // namespace ns_BSTaskJobber_YieldTask

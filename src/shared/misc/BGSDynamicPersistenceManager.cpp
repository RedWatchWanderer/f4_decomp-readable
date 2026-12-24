// Functions of shared/misc/BGSDynamicPersistenceManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <stddef.h>
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <emmintrin.h>
#include <string.h>

// @f4 0x14018b5e0
namespace ns_BGSDynamicPersistenceManager_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSDynamicPersistenceManager_lambda_3917b636_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSDynamicPersistenceManager_lambda_3917b636_operator_call

// @f4 0x14018b630
namespace ns_BGSDynamicPersistenceManager_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSDynamicPersistenceManager_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSDynamicPersistenceManager_lambda_4b841932_operator_call

// @f4 0x14018b680
namespace ns_QueuedPromoteReferencesTask_dtor {
void BSTArrayBase_dtor(BSTArrayBase*) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();

struct StoredArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
    ~StoredArray() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            entries.size = 0;
        }
        BSTArrayBase_dtor(&entries);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

class QueuedTaskBase_IOTask_dtor
{
public:
    virtual ~QueuedTaskBase_IOTask_dtor() throw();
    char pad[0x38];
};

// src: RTTI (vtable ??_7QueuedPromoteReferencesTask@@6B@)
class QueuedPromoteReferencesTask : public QueuedTaskBase_IOTask_dtor
{
public:
    virtual ~QueuedPromoteReferencesTask();

    StoredArray first;    // 0x40
    StoredArray second;   // 0x58
};

QueuedPromoteReferencesTask::~QueuedPromoteReferencesTask()
{
}
}   // namespace ns_QueuedPromoteReferencesTask_dtor

// @f4 0x14018b710
namespace ns_QueuedPromoteReferencesTask_Run {
extern uint8_t BSResource_IEntryDB_bPrimaryLoadingThreadActive;
extern void* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;

struct Owner {
    uint8_t unk00[0x40];
    uint8_t unk40[0x18];
    uint8_t unk58[0x18];
    void* unk70;
};

bool BSResource_IEntryDB_QIsPrimaryLoadingThread();
void BGSDynamicPersistenceManager_PromoteReferences(void* context, void* a, void* b, void* c);

void QueuedPromoteReferencesTask_Run(Owner* owner)
{
    uint8_t saved = 1;
    if (BSResource_IEntryDB_QIsPrimaryLoadingThread())
    {
        saved = BSResource_IEntryDB_bPrimaryLoadingThreadActive;
        BSResource_IEntryDB_bPrimaryLoadingThreadActive = 0;
    }

    BGSDynamicPersistenceManager_PromoteReferences(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager, &owner->unk40, owner->unk70, &owner->unk58);

    bool stillSet = BSResource_IEntryDB_QIsPrimaryLoadingThread();
    uint8_t current = BSResource_IEntryDB_bPrimaryLoadingThreadActive;
    BSResource_IEntryDB_bPrimaryLoadingThreadActive = stillSet ? saved : current;
}
}   // namespace ns_QueuedPromoteReferencesTask_Run

// @f4 0x14018b780
namespace ns_QueuedPromoteReferencesTask_AddReference {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void BSTArray_UnloadedRefData_BSTArrayHeapAllocator_Add(void*);

void QueuedPromoteReferencesTask_AddReference(Object* apArg1)
{
    BSTArray_UnloadedRefData_BSTArrayHeapAllocator_Add(&apArg1->m40);
}
}   // namespace ns_QueuedPromoteReferencesTask_AddReference

// @f4 0x14018b790
namespace ns_QueuedPromoteReferencesTask_QueueMe {
extern void* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;
void BGSDynamicPersistenceManager_QueueTask(void*, void*);

void QueuedPromoteReferencesTask_QueueMe(void* apArg1)
{
    BGSDynamicPersistenceManager_QueueTask(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager, apArg1);
}
}   // namespace ns_QueuedPromoteReferencesTask_QueueMe

// @f4 0x14018b7b0
namespace ns_QueuedPromoteReferencesTask_Finish {
extern void* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;
void BGSDynamicPersistenceManager_RemoveTask(void*, void*);

void QueuedPromoteReferencesTask_Finish(void* apArg1)
{
    BGSDynamicPersistenceManager_RemoveTask(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager, apArg1);
}
}   // namespace ns_QueuedPromoteReferencesTask_Finish

// @f4 0x14018b7d0
namespace ns_QueuedPromoteReferencesTask_Cancel {
// Cancels the task: unless the state is 5, the object at BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager drops it (BGSDynamicPersistenceManager_RemoveTask).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

class QueuedPromoteReferencesTask;

// The object at BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager (its type is not named by an allowed source)
class Unknown
{
public:
    void BGSDynamicPersistenceManager_RemoveTask(QueuedPromoteReferencesTask* task);
};

extern Unknown* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;

// src: RTTI (IOTask)
class IOTask
{
public:
    virtual ~IOTask();
};

// src: RTTI (QueuedPromoteReferencesTask; IOTask first)
class QueuedPromoteReferencesTask : public IOTask
{
public:
    void Cancel(int32_t state, void* data);   // IOTask slot 04 of the symbol map's QueuedPromoteReferencesTask vtable
};

void QueuedPromoteReferencesTask::Cancel(int32_t state, void*)
{
    if (state != 5)
        BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager->BGSDynamicPersistenceManager_RemoveTask(this);
}
}   // namespace ns_QueuedPromoteReferencesTask_Cancel

// @f4 0x14018b7f0
namespace ns_QueuedPromoteReferencesTask_GenerateKey {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern "C" long volatile IOTask_iStaticCounter;
extern "C" long volatile IOTask_iStaticOffset;

enum BS_TASK_STATE : int;

class IOTask {
public:
    virtual void GenerateKey();

protected:
    union {
        uint64_t iKey;
        struct {
            uint16_t sequence;
            uint16_t serialLow;
            uint16_t serialHigh;
            uint8_t type;
            uint8_t priority;
        } keyFields;
    };
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};

class CellLoaderTask : public IOTask {
public:
    void GenerateKey() override;
};

// src: PC_PDB_2019 0x14018b7f0
void CellLoaderTask::GenerateKey()
{
    const unsigned int sequence = _InterlockedIncrement(&IOTask_iStaticCounter);
    const unsigned char priority = keyFields.priority;
    const unsigned int serial = _InterlockedIncrement(&IOTask_iStaticOffset);
    iKey = (int64_t(serial) << 16) + (uint64_t(priority) << 56) + static_cast<unsigned short>(sequence);
}
}   // namespace ns_QueuedPromoteReferencesTask_GenerateKey

// @f4 0x14018b830
namespace ns_BGSDynamicPersistenceManager_ctor {
// The two dwords at +0x18, also read as one qword.  src: reasoned name
union Pair
{
    struct { volatile uint32_t a; volatile uint32_t b; };
    volatile uint64_t q;
};

// The constructed array holder.  src: reasoned name
struct Object
{
    BSTArrayHeapAllocator alloc;   // +0x00
    BSTArrayBase         base;     // +0x10
    uint32_t             pad14;    // +0x14
    Pair                 pair18;   // +0x18
    uint32_t             field20;  // +0x20
};

// Initialises an array allocator.  src: BSTArray
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* alloc);
// Initialises an array size.  src: BSTArray
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);
// The last constructed holder.  src: reasoned name
extern "C" Object* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;

// Constructs the holder and its array.  src: reasoned name
Object* BGSDynamicPersistenceManager_ctor(Object* self)
{
    BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager = self;
    BSTArrayHeapAllocator_ctor(&self->alloc);
    BSTArrayBase_ctor(&self->base);
    self->pair18.a = 0;
    self->pair18.b = 0;
    uint64_t v = self->pair18.q;
    (void)v;
    self->field20 = 0;
    return self;
}
}   // namespace ns_BGSDynamicPersistenceManager_ctor

// @f4 0x14018b870
namespace ns_BGSDynamicPersistenceManager_dtor {
extern void* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;
void BSTArray_dtor_QueuedPromoteReferencesTask();

void BGSDynamicPersistenceManager_dtor()
{
    BSTArray_dtor_QueuedPromoteReferencesTask();
    BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager = 0;
}
}   // namespace ns_BGSDynamicPersistenceManager_dtor

// @f4 0x14018b890
namespace ns_BGSDynamicPersistenceManager_Create {
// The thread's memory-context id (the .tls slot the heap routes allocations through).
extern __declspec(thread) unsigned int etMemContextS;

// The manager's instance pointer (set by the singleton base) and the manager pointer.
extern void* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;
extern void* pDynamicPersistenceManager;

class BGSDynamicPersistenceManager;

// The engine heap.
class MemoryManager {
public:
    void* Allocate(unsigned __int64 size, unsigned int alignment, bool aligned);
protected:
    static void UpdateInitState(char* heap, unsigned int* state);
    friend class BGSDynamicPersistenceManager;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

// The array constructors are not in the shared headers yet; call them by placeholder.
extern void BSTArrayHeapAllocator_ctor(void* allocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
extern void BSTArrayBase_ctor(void* base);       // BSTArrayBase::BSTArrayBase

// The manager's task queue: BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>.
// Stand-in: the shared headers do not carry the full BSTArray template yet.
struct TaskQueueArray {
    BSTArrayHeapAllocator TaskHeapAllocator;   // the block and its capacity
    BSTArrayBase TaskCount;                     // the element count
};

class BGSDynamicPersistenceManager {
public:
    static void Create();

private:
    TaskQueueArray TaskArray;     // the queued promotion tasks
    union {
        BSSpinLock TaskArrayLock;                    // guards TaskArray
        volatile unsigned __int64 TaskArrayLockPair; // the lock's two words, read as one
    };
    volatile int iPauseCount;     // pauses promotion while non-zero
};

// The saved memory-context id for the duration of a guarded allocation.
struct SavedMemoryContext {
    unsigned int id;
};

// src: PC_PDB_2019 0x14018b890
void BGSDynamicPersistenceManager::Create()
{
    SavedMemoryContext saved;
    saved.id = etMemContextS;
    etMemContextS = 0x56;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BGSDynamicPersistenceManager* mgr = (BGSDynamicPersistenceManager*)MemoryManager_Instance_cbuffer.Allocate(sizeof(BGSDynamicPersistenceManager), 0, false);
    if (mgr)
    {
        BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager = mgr;
        BSTArrayHeapAllocator_ctor(&mgr->TaskArray);
        BSTArrayBase_ctor(&mgr->TaskArray.TaskCount);
        mgr->TaskArrayLock.owningThread = 0;
        mgr->TaskArrayLock.lockCount = 0;
        mgr->TaskArrayLockPair;
        mgr->iPauseCount = 0;
        pDynamicPersistenceManager = mgr;
    }
    else
    {
        pDynamicPersistenceManager = mgr;
    }
    etMemContextS = saved.id;
}
}   // namespace ns_BGSDynamicPersistenceManager_Create

// @f4 0x14018b960
namespace ns_BGSDynamicPersistenceManager_Destroy {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;
extern void* pDynamicPersistenceManager;

void BSTArray_dtor_QueuedPromoteReferencesTask(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BGSDynamicPersistenceManager_Destroy()
{
    void* value = pDynamicPersistenceManager;
    if (value != 0) {
        BSTArray_dtor_QueuedPromoteReferencesTask(value);
        BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager = 0;
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
    }
    pDynamicPersistenceManager = 0;
}
}   // namespace ns_BGSDynamicPersistenceManager_Destroy

// @f4 0x14018c460
namespace ns_BGSDynamicPersistenceManager_QueueTask {
class IOTask {
public:
    uint8_t unk00[0x30];
    volatile long refCount;   // +0x30
};

class QueuedPromoteReferencesTask : public IOTask {};

struct Item {
    explicit Item(QueuedPromoteReferencesTask* apTask) : object(apTask)
    {
        if (apTask) {
            _InterlockedIncrement(&apTask->refCount);
        }
    }
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    QueuedPromoteReferencesTask* object;
};

class BGSDynamicPersistenceManager {
public:
    void QueueTask(QueuedPromoteReferencesTask* apTask);


    BSTArrayHeapAllocator allocator;   // +0x00
    BSTArrayBase count;                // +0x10
    uint32_t pad14;
    BSSpinLock lock;                   // +0x18
    volatile uint32_t suspended;       // +0x20
};

class IOManager {
public:
    bool AddTask(IOTask* a_task);
};

extern IOManager* pIOManager_2;

// src: PC_PDB_2019 0x14018c460
// Keeps a new reference to the task in the queue (under its lock), then hands it to the IO manager unless suspended.
void BGSDynamicPersistenceManager::QueueTask(QueuedPromoteReferencesTask* apTask)
{
    lock.Lock();
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    const uint32_t index = count.AddUninitialized(functor, allocator.capacity, 8);
    if (index != 0xffffffff) {
        new (static_cast<Item*>(allocator.data) + index) Item(apTask);
    }
    lock.Unlock();
    if (!suspended) {
        pIOManager_2->AddTask(apTask);
    }
}
}   // namespace ns_BGSDynamicPersistenceManager_QueueTask

// @f4 0x14018c510
namespace ns_BGSDynamicPersistenceManager_RemoveTask {
// BGSDynamicPersistenceManager_RemoveTask: under the array's spin lock, removes the first element equal to the given
// pointer.

void BSSpinLock_Lock(BSSpinLock* a_lock, const char* a_unk) throw();

struct ScopedSpinLock
{
    explicit ScopedSpinLock(BSSpinLock* a_lock) throw() : lock(a_lock)
    {
        BSSpinLock_Lock(lock, 0);
    }

    ~ScopedSpinLock() throw()
    {
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct LockedPointerArray
{
    void BGSDynamicPersistenceManager_RemoveTask(void* a_item);
    void BSTArray_RemoveFast_QueuedPromoteReferencesTask(uint32_t a_index, uint32_t a_count) throw();

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    uint32_t pad14;
    BSSpinLock lock;
};

void LockedPointerArray::BGSDynamicPersistenceManager_RemoveTask(void* a_item)
{
    ScopedSpinLock guard(&lock);
    int found = -1;
    for (uint32_t i = 0; i < base.size && found == -1; ++i) {
        if (static_cast<void**>(allocator.data)[i] == a_item) {
            found = i;
        }
    }
    if (found != -1) {
        BSTArray_RemoveFast_QueuedPromoteReferencesTask(found, 1);
    }
}
}   // namespace ns_BGSDynamicPersistenceManager_RemoveTask

// @f4 0x14018c890
namespace ns_BGSDynamicPersistenceManager_Resume {
// Reasoned: drops a reference (count at 0x20) and destroys the object with the last one.
struct BGSDynamicPersistenceManager_Resume_Object
{
    void BGSDynamicPersistenceManager_QueuePausedTasks(); // destroys
    void BGSDynamicPersistenceManager_Resume();

    uint8_t       unk00[0x20];
    volatile long refCount; // 0x20
};

void BGSDynamicPersistenceManager_Resume_Object::BGSDynamicPersistenceManager_Resume()
{
    if (_InterlockedDecrement(&refCount) == 0)
        BGSDynamicPersistenceManager_QueuePausedTasks();
}
}   // namespace ns_BGSDynamicPersistenceManager_Resume

// @f4 0x14018c8b0
namespace ns_BGSDynamicPersistenceManager_QueuePausedTasks {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class IOTask
{
public:
    virtual void DeleteThis(uint32_t aFlags);
};

class QueuedPromoteReferencesTask : public IOTask
{
public:
    virtual void DeleteThis(uint32_t aFlags);
    char pad08[0x28];
    volatile long refCount;         // 0x30
    uint32_t state;                 // 0x34
};

class IOManager
{
public:
    bool AddTask(IOTask* apTask);
};

extern IOManager* pIOManager_2;

struct LocalTaskArray
{
    QueuedPromoteReferencesTask** data;     // 0x00
    uint32_t pad08[2];
    uint32_t size;                          // 0x10
};

class BGSDynamicPersistenceManager
{
public:
    void QueuePausedTasks();

    LocalTaskArray TaskArray;          // 0x00
    BSSpinLock TaskArrayLock;               // 0x18
    volatile int iPauseCount;               // 0x20
};

// src: PC_PDB_2019 0x14018c8b0
void BGSDynamicPersistenceManager::QueuePausedTasks()
{
    TaskArrayLock.Lock(0);
    for (uint32_t i = 0; i < TaskArray.size; ++i)
    {
        QueuedPromoteReferencesTask* task = TaskArray.data[i];
        if (task)
            _InterlockedIncrement(&task->refCount);
        if (task->state == 0)
            pIOManager_2->AddTask(task);
        if (AtomicDecrement(&task->refCount) == 0)
            task->DeleteThis(1);
    }
    TaskArrayLock.Unlock();
}
}   // namespace ns_BGSDynamicPersistenceManager_QueuePausedTasks

// @f4 0x14018c970
namespace ns_BGSDynamicPersistenceManager_RunQueuedTasks {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct ScrapPtrArray : BSScrapArrayAllocator {
    BSTArrayBase base;
};

struct Item {
    virtual void Release0(int deleteSelf);
    virtual void Release1();
    virtual void Start();
    virtual void Finish();
    char pad[0x28];
    volatile long refCount;
    uint32_t state;
};

struct Owner {
    char pad[0x18];
    BSSpinLock lock;
    volatile long refCount;
};

void BGSDynamicPersistenceManager_Pause(Owner*) throw();
void BGSDynamicPersistenceManager_QueuePausedTasks(Owner*) throw();
void BSTArray_ctor_NiPointer_QueuedPromoteReferencesTask_BSScrapArrayAllocator(ScrapPtrArray*, Owner*) throw();
void BSTArrayBase_dtor(BSTArrayBase*) throw();

void BGSDynamicPersistenceManager_RunQueuedTasks(Owner* self)
{
    BGSDynamicPersistenceManager_Pause(self);
    self->lock.Lock(0);
    ScrapPtrArray items;
    BSTArray_ctor_NiPointer_QueuedPromoteReferencesTask_BSScrapArrayAllocator(&items, self);
    self->lock.Unlock();

    for (uint32_t i = 0; i < items.base.size; ++i) {
        Item** data = (Item**)items.data;
        Item* item = data[i];
        if (item->state != 6) {
            item->Start();
            data[i]->Finish();
        }
    }
    if (AtomicDecrement(&self->refCount) == 0)
        BGSDynamicPersistenceManager_QueuePausedTasks(self);

    if (items.data) {
        Item** p = (Item**)items.data;
        uint32_t count = items.base.size;
        if (count) {
        for (uint64_t n = count; n; --n, ++p) {
            Item* item = *p;
            if (item && AtomicDecrement(&item->refCount) == 0)
                item->Release0(1);
        }
        }
        items.Deallocate();
        items.base.size = 0;
    }
    BSTArrayBase_dtor(&items.base);
}
}   // namespace ns_BGSDynamicPersistenceManager_RunQueuedTasks

// @f4 0x14018ca80
namespace ns_BGSDynamicPersistenceManager_RefPromoteAutoLock_ctor {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern BSSpinLock PromoteLock;

struct GlobalLock
{
    GlobalLock();
};

// Locks the global spin lock PromoteLock for this scope (re-entrant for the owning thread).
GlobalLock::GlobalLock()
{
    uint32_t thread = GetCurrentThreadId();
    if (PromoteLock.owningThread == thread)
    {
        _InterlockedIncrement((long*)&PromoteLock.lockCount);
    }
    else
    {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange((long*)&PromoteLock.lockCount, 1, 0) != 0)
        {
            if (spins < 10000)
            {
                ++spins;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        PromoteLock.owningThread = thread;
        _mm_mfence();
    }
}
}   // namespace ns_BGSDynamicPersistenceManager_RefPromoteAutoLock_ctor

// @f4 0x14018cb20
namespace ns_BGSDynamicPersistenceManager_RefPromoteAutoLock_dtor {
extern int PromoteLock;
extern int PromoteLock_uiLockCount;

void BGSDynamicPersistenceManager_RefPromoteAutoLock_dtor()
{
    int current = PromoteLock_uiLockCount;
    int decremented = current - 1;

    if (decremented == 0) {
        PromoteLock = decremented;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&PromoteLock_uiLockCount, decremented, current);
    } else {
        _InterlockedDecrement((long*)&PromoteLock_uiLockCount);
    }
}
}   // namespace ns_BGSDynamicPersistenceManager_RefPromoteAutoLock_dtor

// @f4 0x14018cb50
namespace ns_BGSDynamicPersistenceManager_lambda_8f7f5810_ctor {
void* BGSDynamicPersistenceManager_lambda_8f7f5810_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace ns_BGSDynamicPersistenceManager_lambda_8f7f5810_ctor

// @f4 0x14018cb60
namespace ns_BGSDynamicPersistenceManager_lambda_8f7f5810_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSDynamicPersistenceManager_lambda_8f7f5810_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_BGSDynamicPersistenceManager_lambda_8f7f5810_operator_call

// @f4 0x14018cb90
namespace ns_BGSDynamicPersistenceManager_lambda_415ce868_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSDynamicPersistenceManager_lambda_415ce868_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_BGSDynamicPersistenceManager_lambda_415ce868_operator_call

// @f4 0x14018cea0
namespace ns_BGSDynamicPersistenceManager_lambda_bc1ff12e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSDynamicPersistenceManager_lambda_bc1ff12e_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSDynamicPersistenceManager_lambda_bc1ff12e_operator_call

// @f4 0x14018cf20
namespace ns_BGSDynamicPersistenceManager_lambda_f8b0ce1b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSDynamicPersistenceManager_lambda_f8b0ce1b_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSDynamicPersistenceManager_lambda_f8b0ce1b_operator_call

// @f4 0x14018cfb0
namespace ns_BGSDynamicPersistenceManager_lambda_030f33e1_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSDynamicPersistenceManager_lambda_030f33e1_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSDynamicPersistenceManager_lambda_030f33e1_operator_call

// @f4 0x14018d000
namespace ns_BGSDynamicPersistenceManager_lambda_030f33e1_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSDynamicPersistenceManager_lambda_030f33e1_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSDynamicPersistenceManager_lambda_030f33e1_helper_func_cdecl

// @f4 0x14018d080
namespace ns_BGSDynamicPersistenceManager_lambda_b2c00633_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSDynamicPersistenceManager_lambda_b2c00633_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BGSDynamicPersistenceManager_lambda_b2c00633_operator_call

// @f4 0x14018d0a0
namespace ns_BGSDynamicPersistenceManager_lambda_b2c00633_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSDynamicPersistenceManager_lambda_b2c00633_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_BGSDynamicPersistenceManager_lambda_b2c00633_helper_func_cdecl

// @f4 0x14018d150
namespace ns_BGSDynamicPersistenceManager_lambda_94d1aa38_operator_call {
class TESForm;
class FormEntryArray;

struct FormEntry {
    TESForm* form;
};

struct FormTypeCollector {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace ns_BGSDynamicPersistenceManager_lambda_94d1aa38_operator_call

// @f4 0x14018d190
namespace ns_BGSDynamicPersistenceManager_lambda_74b23085_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSDynamicPersistenceManager_lambda_74b23085_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_BGSDynamicPersistenceManager_lambda_74b23085_operator_call

// @f4 0x14018d1d0
namespace ns_BGSDynamicPersistenceManager_lambda_9bd1df53_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSDynamicPersistenceManager_lambda_9bd1df53_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_BGSDynamicPersistenceManager_lambda_9bd1df53_operator_call

// @f4 0x14018d200
namespace ns_BSScrapArray_NiPointer_QueuedPromoteReferencesTask_ctor_BSTArray {
void BSTArray_ctor_NiPointer_QueuedPromoteReferencesTask_BSScrapArrayAllocator(void* apThis);

void* BSScrapArray_NiPointer_QueuedPromoteReferencesTask_ctor_BSTArray(void* apThis)
{
	BSTArray_ctor_NiPointer_QueuedPromoteReferencesTask_BSScrapArrayAllocator(apThis);
	return apThis;
}
}   // namespace ns_BSScrapArray_NiPointer_QueuedPromoteReferencesTask_ctor_BSTArray

// @f4 0x14018d220
namespace ns_BSTArray_ctor_NiPointer_QueuedPromoteReferencesTask_BSScrapArrayAllocator {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A queued task that promotes references; reference-counted, its count at 0x30.  src: PC_PDB_2019 (class name)
class QueuedPromoteReferencesTask {
public:
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t refCount;
};

// A NiPointer<QueuedPromoteReferencesTask>.  src: PC_PDB_2019 (class name)
class Unknown_Ptr {
public:
    Unknown_Ptr(const Unknown_Ptr& other) : object(other.object)
    {
        QueuedPromoteReferencesTask* held = other.object;
        if (held) {
            held->IncRef();
        }
        object = held;
    }

    QueuedPromoteReferencesTask* object;
};

// A BSTArray of task pointers on the heap allocator.
class Unknown_Source : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const Unknown_Ptr* begin() const
    {
        const Unknown_Ptr* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<const Unknown_Ptr*>(data);
        }
        return first;
    }
    const Unknown_Ptr* end() const
    {
        const Unknown_Ptr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Unknown_Ptr*>(data) + size;
        }
        return last;
    }
};

// A BSTArray of task pointers on the scrap heap.
class Unknown : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // Builds the array as a copy of a heap array.  src: PC_PDB_2019 0x14018d220 (copy constructor)
    Unknown* BSTArray_ctor_NiPointer_QueuedPromoteReferencesTask_BSScrapArrayAllocator(const Unknown_Source& aCopy);

    void Add(const Unknown_Ptr& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(Unknown_Ptr));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Unknown_Ptr*>(pBuffer) + index) Unknown_Ptr(item);
        }
    }
};

Unknown* Unknown::BSTArray_ctor_NiPointer_QueuedPromoteReferencesTask_BSScrapArrayAllocator(const Unknown_Source& aCopy)
{
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    BSTArrayBase_ctor(this);
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = this;
    BSTArrayBase_InitialReserve(this, functor, aCopy.size, sizeof(Unknown_Ptr));
    const Unknown_Ptr* item = aCopy.begin();
    const Unknown_Ptr* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace ns_BSTArray_ctor_NiPointer_QueuedPromoteReferencesTask_BSScrapArrayAllocator

// @f4 0x14018d320
namespace ns_BSTArray_Add_QueuedPromoteReferencesTask {
// A reference-counted object the array keeps pointers to.
struct ReferencedObject {
    void* dispatch;
    uint64_t unk08[5];
    long referenceCount;
};

// The array's element: keeps its object alive for as long as it is stored.
struct LocalObjectPointer {
    ReferencedObject* object;

    explicit LocalObjectPointer(ReferencedObject* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->referenceCount);
    }
};

// A BSTArray of ObjectPointer on the heap allocator.
struct ObjectPointerArray : BSTArrayHeapAllocator {
    BSTArrayBase base;
};

// Appends an object pointer, growing the block when needed; returns its index, or -1.
uint32_t BSTArray_Add_QueuedPromoteReferencesTask(ObjectPointerArray* array, ReferencedObject* object)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    uint32_t index = array->base.AddUninitialized(allocator, array->capacity, sizeof(LocalObjectPointer));
    if (index != uint32_t(-1))
        new (static_cast<LocalObjectPointer*>(array->data) + index) LocalObjectPointer(object);
    return index;
}
}   // namespace ns_BSTArray_Add_QueuedPromoteReferencesTask

// @f4 0x14018d390
namespace ns_BSTArray_Add_QueuedDemote {
struct QueuedDemote
{
    uint32_t handle;
    uint8_t pad4[0x4];
    void* form;
};

struct TESForm
{
    volatile uint32_t value;
};

class DemoteArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

uint32_t BSTArray_Add_QueuedDemote(DemoteArray* array, TESForm* aP0, void* aP1)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t result = array->AddUninitialized(functor, array->capacity, 0x10);
    if (result != 0xFFFFFFFF)
    {
        void* dst = (uint8_t*)array->data + (((uint64_t)result) << 4);
        uint32_t field = aP0->value;
        if (dst != 0)
        {
            QueuedDemote* item = (QueuedDemote*)dst;
            (&item->handle)[0] = field;
            (&item->form)[0] = aP1;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_Add_QueuedDemote

// @f4 0x14018d400
namespace ns_BSTBTreePolicy_ClearEachImpl_uint_BSTScrapSet {
struct TreeNode;

struct ListNode
{
	uint8_t unk00[0x20];
	ListNode* next;
};

struct NodeContainer
{
	void* vtable;
	int32_t count;
	TreeNode* root;
	ListNode* pending;
};

void BSTBTreePolicy_ClearNode_uint_BSTScrapSet(NodeContainer* container, TreeNode** root, void* context, bool releaseNodes);
void BSTObjectArenaScrapAlloc_Deallocate(NodeContainer* container, ListNode* node);

// Clears the tree, optionally releases the pending node list, then resets the count.
void BSTBTreePolicy_ClearEachImpl_uint_BSTScrapSet(NodeContainer* container, void* context, bool releaseNodes)
{
	BSTBTreePolicy_ClearNode_uint_BSTScrapSet(container, &container->root, context, releaseNodes);
	if (releaseNodes)
	{
		ListNode* node = container->pending;
		while (node)
		{
			ListNode* current = node;
			node = node->next;
			BSTObjectArenaScrapAlloc_Deallocate(container, current);
		}
	}
	container->count = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_uint_BSTScrapSet

// @f4 0x14018d460
namespace ns_BSTBTreePolicy_ClearNode_uint_BSTScrapSet {
struct Node;

struct Pool {
  unsigned int field_0x00;
  unsigned int field_0x04;
  unsigned int field_0x08;
  unsigned int used_bytes_0x0c;
  unsigned __int64 field_0x10;
  Node* free_head_0x18;
};

struct Node {
  unsigned __int64 field_0x00;
  unsigned __int64 field_0x08;
  unsigned __int64 field_0x10;
  unsigned __int64 field_0x18;
  Node* children_0x20[9];
  unsigned int count_0x68;
};

void BSTObjectArenaScrapAlloc_Deallocate(Pool* pool, Node* node);

// Releases the node held in *slot together with its children.
int BSTBTreePolicy_ClearNode_uint_BSTScrapSet(Pool* pool, Node** slot, void* context, bool release) {
  Node* node = *slot;
  if (node != nullptr) {
    unsigned int count = node->count_0x68;
    if (count != 0) {
      Node** cursor = node->children_0x20;
      do {
        BSTBTreePolicy_ClearNode_uint_BSTScrapSet(pool, cursor, context, release);
        ++cursor;
      } while (--count != 0);
      BSTBTreePolicy_ClearNode_uint_BSTScrapSet(pool, cursor, context, release);
    }
    if (release) {
      BSTObjectArenaScrapAlloc_Deallocate(pool, node);
      pool->used_bytes_0x0c -= 8;
      *slot = nullptr;
      return 0;
    }
    node->children_0x20[0] = pool->free_head_0x18;
    node->count_0x68 = 0;
    pool->free_head_0x18 = node;
    *slot = nullptr;
    return 0;
  }
  *slot = nullptr;
  return 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_uint_BSTScrapSet

// @f4 0x14018d6b0
namespace ns_Find_NiPointer_QueuedPromoteReferencesTask_BSTArray {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_QueuedPromoteReferencesTask(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_NiPointer_QueuedPromoteReferencesTask_BSTArray

// @f4 0x14018d700
namespace ns_BSTBTreePolicy_InsertEntry_PreviousValueInvokedDetect_EntryAccum {
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet {
  struct Entry {
    Key key;
    Entry() {}
    Entry(const Entry &other) : key(other.key) {}
  };
};
template <class Key, class Value, class Entry, class Allocator,
          unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<unsigned int, unsigned int,
                       BSTScrapSet<unsigned int>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    UInt32ScrapTree;

template <>
class BSTBTreePolicy<unsigned int, unsigned int,
                     BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc,
                     128, false> {
  typedef unsigned int Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 4, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
    void BSTBTreePolicy_ShiftRight_BSTScrapSet_Entry(unsigned, unsigned);
    void BSTBTreePolicy_MoveToNode_BSTScrapSet_Entry(unsigned, Node *, unsigned, unsigned);
  };
  struct EntryAccum {
    Entry entry;
    Node *right;
    void AdoptNodeEntry(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *NewNode();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PDB, BSTBTreePolicy::InsertEntry for the unsigned int scrap set.
template <>
bool UInt32ScrapTree::InsertEntry(
    Node *node, unsigned &split, EntryAccum &result, const Key &key,
    const Key &value, PreviousValueInvokedDetect<NoOpFunctor> &existing,
    bool unique) {
  const unsigned size = node->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    const unsigned mid = (lo + hi) >> 1;
    if (key <= node->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && node->keys[hi].key == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  EntryAccum incoming;
  incoming.right = 0;
  Node *child = node->children[hi];
  if (child) {
    bool ok = InsertEntry(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.entry.key = key;
    split = 1;
  }
  if (size < Capacity) {
    node->BSTBTreePolicy_ShiftRight_BSTScrapSet_Entry(hi, size);
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  Node *right = NewNode();
  if (hi < Half) {
    result.AdoptNodeEntry(node, Half - 1);
    const unsigned moveCount = Half - 1 - hi;
    if (moveCount) {
      size_t bytes = moveCount * sizeof(Entry);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = moveCount * sizeof(Node *);
      memmove_s(node->children + 2 + hi, bytes, node->children + 1 + hi, bytes);
    }
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, Half * sizeof(Entry), node->keys + Half,
             Half * sizeof(Entry));
    memcpy_s(right->children + 1, Half * sizeof(Node *),
             node->children + Half + 1, Half * sizeof(Node *));
  } else {
    unsigned dest = 0;
    const unsigned shift = hi - Half;
    if (shift) {
      result.AdoptNodeEntry(node, Half);
      const unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode_BSTScrapSet_Entry(0, node, Half + 1, prefix);
      new (right->keys + prefix) Entry(incoming.entry);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.entry.key = incoming.entry.key;
      result.right = incoming.right;
    }
    if (dest < Half)
      right->BSTBTreePolicy_MoveToNode_BSTScrapSet_Entry(dest, node, Half + dest, Half - dest);
  }
  node->size = Half;
  right->size = Half;
  right->children[0] = result.right;
  result.right = right;
  return true;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_PreviousValueInvokedDetect_EntryAccum

// @f4 0x14018d9e0
namespace ns_BSTBTreePolicy_InsertEntry_uint_BSTScrapSet {
struct BSTObjectArenaScrapAlloc {
    void* arena;
};
template <class Key> class BSTScrapSet {
public:
    struct Entry { Key key; Entry() {} Entry(const Entry& rhs) : key(rhs.key) {} };
};

extern bool BSTBTreePolicy_InsertEntry_PreviousValueInvokedDetect_EntryAccum(void *self, void *apNode, unsigned &aruiHeightModified,
    void *arAccum, unsigned const &arKey, unsigned const &arValue,
    void *arPreviousValue, bool abRequireUnique);
extern void *BSTObjectArenaScrapAlloc_Allocate(BSTObjectArenaScrapAlloc const *self, unsigned auiSize);

template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<unsigned, unsigned, BSTScrapSet<unsigned>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false> UIntTree;
template <>
class BSTBTreePolicy<unsigned, unsigned, BSTScrapSet<unsigned>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> : public BSTObjectArenaScrapAlloc {
    typedef BSTScrapSet<unsigned>::Entry Entry;
    struct Node {
        Entry keys[8];
        Node *children[9];
        unsigned size;
    };
    struct EntryAccum { Entry entry; Node *right; EntryAccum() : right(0) {} };
    struct NoOpFunctor {};
    template <class Visitor> struct PreviousValueInvokedDetect {
        Visitor &visitor;
        unsigned countAdded;
        PreviousValueInvokedDetect(Visitor& previous) : visitor(previous), countAdded(1) {}
    };
    unsigned uiActiveEntry, uiAllocatedSize;
    Node *pRoot, *pAvailNodes;
    template <class Visitor>
    bool InsertEntry(Node *&arpNode, const unsigned &arKey, const unsigned &arValue,
                     Visitor &arPreviousValue, bool abRequireUnique);
};

template <>
// src: PC_PDB_2019 0x14018d9e0
bool UIntTree::InsertEntry(Node *&arpNode, const unsigned &arKey, const unsigned &arValue,
                          NoOpFunctor &arPreviousValue, bool abRequireUnique)
{
    Node *oldRoot = arpNode;
    EntryAccum accum;
    unsigned uiheightModified = 0;
    PreviousValueInvokedDetect<NoOpFunctor> pvhid(arPreviousValue);
    bool inserted = BSTBTreePolicy_InsertEntry_PreviousValueInvokedDetect_EntryAccum(this, oldRoot, uiheightModified, &accum,
                                  arKey, arValue, &pvhid, abRequireUnique);
    if (uiheightModified) {
        Node *root = pAvailNodes;
        if (root) {
            pAvailNodes = root->children[0];
        } else {
            root = static_cast<Node*>(BSTObjectArenaScrapAlloc_Allocate(this, 128));
            uiAllocatedSize += 8;
        }
        root->size = 1;
        root->children[0] = oldRoot;
        root->keys[0] = accum.entry;
        root->children[1] = accum.right;
        arpNode = root;
    }
    uiActiveEntry += pvhid.countAdded;
    return inserted;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_uint_BSTScrapSet

// @f4 0x14018dac0
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_uint_BSTScrapSet {
extern "C" void *BSTObjectArenaScrapAlloc_Allocate(void *pool, unsigned int size);
extern "C" void BSTBTreePolicy_InsertEntry_uint_BSTScrapSet(void *pool, void *slot, unsigned long long a3,
                              unsigned long long a4, unsigned long long a5, bool a6);

// Pool node handed out by the allocator; links via the next pointer.
struct PoolNode {
    char pad_a[0x20];
    PoolNode *next;
    char pad_b[0x40];
    unsigned int state;
};

// Owner holding the active slot and the free list head.
struct SlotPool {
    char pad_a[0xc];
    unsigned int node_count;
    PoolNode *slot;
    PoolNode *free_list;
};

// Acquires the pool slot from the free list or a fresh allocation,
// then forwards the arguments to the per-type handler.
// src: reasoned name
void AcquireSlotAndDispatch(SlotPool *pool, unsigned long long a2,
                             unsigned long long a3, unsigned long long a4, bool a5) {
    if (pool->slot == 0) {
        PoolNode *node = pool->free_list;
        if (node != 0) {
            pool->free_list = node->next;
        } else {
            node = (PoolNode *)BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->node_count += 0x8;
        }
        node->state = 0;
        pool->slot = node;
        node->next = 0;
    }
    BSTBTreePolicy_InsertEntry_uint_BSTScrapSet(pool, (void *)&pool->slot, a2, a3, a4, a5);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_uint_BSTScrapSet

// @f4 0x14018db60
namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_uint_NoOpFunctor {
void BSTBTreePolicy_InsertEntryAtRoot_uint_BSTScrapSet(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void BSTBTreePolicy_SetAtIfNotPresentImpl_uint_NoOpFunctor(void* first, void* second, void* third, void* fourth)
{
    BSTBTreePolicy_InsertEntryAtRoot_uint_BSTScrapSet(first, second, third, fourth, 1);
}
}   // namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_uint_NoOpFunctor

// @f4 0x14018db90
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_NiPointer_QueuedPromoteReferencesTask_ctor_uint {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_NiPointer_QueuedPromoteReferencesTask_ctor_uint(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace ns_BSScrapArray_NiPointer_QueuedPromoteReferencesTask_ctor_uint
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14018dc00
namespace ns_BSTArray_QueuedDemote_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_QueuedDemote_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_QueuedDemote_BSTArrayHeapAllocator_ctor

// @f4 0x14018dc20
namespace ns_BSTArray_ctor_NiPointer_QueuedPromoteReferencesTask_BSScrapArrayAllocator_uint {
class BSScrapArrayAllocator;

template <typename T>
struct BSTArrayAllocatorFunctor {
    virtual void unk00();

    void* owner;               // 0x08
};

void BSTArrayBase_ctor(void* array);
void BSTArrayBase_InitialReserve(void* array, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>* functor,
                   unsigned int count, unsigned int elementSize);

struct ScrapArrayOwner {
    void* field00;             // 0x00
    void* field08;             // 0x08
    unsigned int field10;      // 0x10
    char unk14[4];
    char array[0x08];          // 0x18

    ScrapArrayOwner* BSTArray_ctor_NiPointer_QueuedPromoteReferencesTask_uint(unsigned int count);
};

ScrapArrayOwner* ScrapArrayOwner::BSTArray_ctor_NiPointer_QueuedPromoteReferencesTask_uint(unsigned int count)
{
    this->field00 = 0;
    this->field08 = 0;
    this->field10 = 0;
    BSTArrayBase_ctor(&this->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor;
    functor.owner = this;
    BSTArrayBase_InitialReserve(&this->array, &functor, count, 8);
    return this;
}
}   // namespace ns_BSTArray_ctor_NiPointer_QueuedPromoteReferencesTask_BSScrapArrayAllocator_uint

// @f4 0x14018dc90
namespace ns_BSTArray_ctor_BGSDynamicPersistenceManager {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_NiPointer(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BGSDynamicPersistenceManager

// @f4 0x14018dce0
namespace ns_BSTBTree_ctor_BGSDynamicPersistenceManager {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTBTree_ctor_BGSDynamicPersistenceManager(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace ns_BSTBTree_ctor_BGSDynamicPersistenceManager

// @f4 0x14018dd30
namespace ns_BSTBTreePolicy_ctor_BGSDynamicPersistenceManager {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTBTreePolicy_ctor_BGSDynamicPersistenceManager(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace ns_BSTBTreePolicy_ctor_BGSDynamicPersistenceManager

// @f4 0x14018dd80
namespace ns_BSTHashMapBase_ctor_BGSDynamicPersistenceManager {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTHashMapBase_ctor_BGSDynamicPersistenceManager(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace ns_BSTHashMapBase_ctor_BGSDynamicPersistenceManager

// @f4 0x14018ddd0
namespace ns_BSTObjectArena_UnloadedRefData_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_UnloadedRefData_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_UnloadedRefData_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x14018de10
namespace ns_BSTScrapSet_unsigned_int_ctor_BGSDynamicPersistenceManager {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTScrapSet_unsigned_int_ctor_BGSDynamicPersistenceManager(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace ns_BSTScrapSet_unsigned_int_ctor_BGSDynamicPersistenceManager

// @f4 0x14018df60
namespace ns_BSTArray_QueuedDemote_BSTArrayHeapAllocator_dtor {
struct Anonymous_namespace_QueuedDemote;  // `anonymous_namespace'::QueuedDemote
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<`anonymous_namespace'::QueuedDemote, BSTArrayHeapAllocator>
struct Anonymous_namespace_QueuedDemoteArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_QueuedDemote_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Anonymous_namespace_QueuedDemoteArray::BSTArray_QueuedDemote_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_QueuedDemote_BSTArrayHeapAllocator_dtor

// @f4 0x14018dfa0
namespace ns_BSTArray_UnloadedRefData_BSTArrayHeapAllocator_dtor {
struct UnloadedRefData;  // UnloadedRefData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<UnloadedRefData, BSTArrayHeapAllocator>
struct UnloadedRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_UnloadedRefData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void UnloadedRefDataArray::BSTArray_UnloadedRefData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_UnloadedRefData_BSTArrayHeapAllocator_dtor

// @f4 0x14018dfe0
namespace ns_BSTArray_dtor_NiPointer_QueuedPromoteReferencesTask_BSScrapArrayAllocator {
// A reference-counted object that deletes itself on the last release.  src: PC_PDB_2019 (class name)
class QueuedPromoteReferencesTask
{
public:
    virtual ~QueuedPromoteReferencesTask();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* held = object;
        if (held) {
            uint32_t newRefCount = _InterlockedDecrement(&held->refCount);
            if (newRefCount == 0) {
                delete held;
            }
        }
    }

    T* object;
};

// The block of a BSTArray taken from a thread's scrap heap.  src: PC_PDB_2019 (class name)
class BSScrapArrayAllocator
{
public:
    void Deallocate();

    uint64_t unk00;
    void* data;
    uint32_t capacity;
};

void BSTArrayBase_dtor(BSTArrayBase* base);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x14018dfe0
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    BSTArrayBase_dtor(this);
}

template BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSScrapArrayAllocator>::~BSTArray();
}   // namespace ns_BSTArray_dtor_NiPointer_QueuedPromoteReferencesTask_BSScrapArrayAllocator

// @f4 0x14018e050
namespace ns_BSTArray_dtor_NiPointer {
// A reference-counted object that deletes itself on the last release.  src: PC_PDB_2019 (class name)
class QueuedPromoteReferencesTask
{
public:
    virtual ~QueuedPromoteReferencesTask();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* held = object;
        if (held) {
            uint32_t newRefCount = _InterlockedDecrement(&held->refCount);
            if (newRefCount == 0) {
                delete held;
            }
        }
    }

    T* object;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x14018e050
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

template BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace ns_BSTArray_dtor_NiPointer

// @f4 0x14018e110
namespace ns_BSTBTreePolicy_dtor_uint_BSTScrapSet {
struct BTree;

struct BTreePage
{
    uint32_t keys[8];
    union
    {
        BTreePage* children[9];
        BTreePage* nextFree;
    };
    uint32_t keyCount;
};

struct PageReleasePolicy {};

void BSTBTreePolicy_ClearNode_uint_BSTScrapSet(BTree* tree, BTreePage** child, const PageReleasePolicy* policy, bool freeStorage);
void BSTObjectArenaScrapAlloc_Deallocate(BTree* tree, BTreePage* page);
void BSTObjectArenaScrapAllocBase_dtor(BTree* tree);

struct BTree
{
    void* allocator;
    uint32_t size;
    uint32_t activeSlots;
    BTreePage* root;
    BTreePage* freePages;

    void BSTBTreePolicy_dtor_uint_BSTScrapSet();
};

void BTree::BSTBTreePolicy_dtor_uint_BSTScrapSet()
{
    BTreePage* page = root;
    if (page)
    {
        PageReleasePolicy policy;
        uint32_t remaining = page->keyCount;
        if (remaining)
        {
            BTreePage** child = page->children;
            do
            {
                BSTBTreePolicy_ClearNode_uint_BSTScrapSet(this, child, &policy, true);
                ++child;
            } while (--remaining);
            BSTBTreePolicy_ClearNode_uint_BSTScrapSet(this, child, &policy, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, page);
        activeSlots -= 8;
    }
    root = 0;
    BTreePage* const& head = freePages;
    BTreePage* freePage = head;
    if (freePage)
    {
        do
        {
            BTreePage* pageToFree = freePage;
            freePage = freePage->nextFree;
            BSTObjectArenaScrapAlloc_Deallocate(this, pageToFree);
        } while (freePage);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTBTreePolicy_dtor_uint_BSTScrapSet

// @f4 0x14018e1e0
namespace ns_BSTObjectArena_UnloadedRefData_BSTObjectArenaScrapAlloc_32_dtor {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_UnloadedRefData_BSTObjectArenaScrapAlloc_32_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_UnloadedRefData_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x14018e500
namespace ns_NiPointer_QueuedPromoteReferencesTask_scalar_deleting_dtor {
// NiPointer_QueuedPromoteReferencesTask_scalar_deleting_dtor: deleting destructor of a holder that keeps one reference to a counted object.
// Drops the reference, deleting the object with the last one, then returns the holder to its
// pool when bit 0 of a_flags asks for it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

class CountedObject
{
public:
    virtual ~CountedObject();

    unsigned char pad08[0x28];
    volatile long refCount;
};

struct CountedHolder
{
    CountedHolder* NiPointer_QueuedPromoteReferencesTask_scalar_deleting_dtor(unsigned int a_flags);

    CountedObject* object;
};

CountedHolder* CountedHolder::NiPointer_QueuedPromoteReferencesTask_scalar_deleting_dtor(unsigned int a_flags)
{
    CountedObject* counted = object;
    if (counted && _InterlockedDecrement(&counted->refCount) == 0) {
        delete counted;
    }
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_NiPointer_QueuedPromoteReferencesTask_scalar_deleting_dtor

// @f4 0x14018e570
namespace ns_BGSDynamicPersistenceManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;
void BSTArray_dtor_QueuedPromoteReferencesTask(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSDynamicPersistenceManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTArray_dtor_QueuedPromoteReferencesTask(apArg1, apArg2);
    BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager = 0;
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
}   // namespace ns_BGSDynamicPersistenceManager_scalar_deleting_dtor

// @f4 0x14018e5d0
namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_BGSDynamicPersistenceManager {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_dtor_BGSDynamicPersistenceManager(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_BGSDynamicPersistenceManager

// @f4 0x14018e620
namespace ns_QueuedPromoteReferencesTask_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void QueuedPromoteReferencesTask_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* QueuedPromoteReferencesTask_scalar_deleting_dtor(void* object, uint32_t flags)
{
    QueuedPromoteReferencesTask_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_QueuedPromoteReferencesTask_scalar_deleting_dtor

// @f4 0x14018e690
namespace ns_BSTArray_UnloadedRefData_BSTArrayHeapAllocator_Add {
// UnloadedRefData
struct UnloadedRefData {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};

// BSTArray<UnloadedRefData, BSTArrayHeapAllocator>
struct UnloadedRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const UnloadedRefData& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t UnloadedRefDataArray::Add(const UnloadedRefData& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(UnloadedRefData));
    if (index != (uint32_t)-1) {
        new (&static_cast<UnloadedRefData*>(data)[index]) UnloadedRefData(item);
    }
    return index;
}
}   // namespace ns_BSTArray_UnloadedRefData_BSTArrayHeapAllocator_Add

// @f4 0x14018e710
namespace ns_BSTArray_NiPointer_QueuedPromoteReferencesTask_BSScrapArrayAllocator_Add {
// A reference-counted object; the count sits at +0x30.  src: reasoned name
struct ReferenceObject
{
    uintptr_t unknown0;
    uintptr_t unknown8;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    long referenceCount;
};

// A pointer that keeps its object alive.  src: reasoned name (copy increments the count)
struct ObjectPointer
{
    ReferenceObject* object;

    ObjectPointer(const ObjectPointer& source) : object(source.object)
    {
        Attach(source.object);
    }

    void Attach(ReferenceObject* value)
    {
        if (value)
            _InterlockedIncrement(&value->referenceCount);
        object = value;
    }
};

// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    ObjectPointer* entries;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<ObjectPointer, BSScrapArrayAllocator>
struct ObjectArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends a copy of value, sharing its object, and hands back its index or -1.
uint32_t BSTArray_NiPointer_QueuedPromoteReferencesTask_BSScrapArrayAllocator_Add(ObjectArray* array, const ObjectPointer& value)
{
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(ObjectPointer));
    if (index != uint32_t(-1))
        ::new (array->entries + index) ObjectPointer(value);
    return index;
}
}   // namespace ns_BSTArray_NiPointer_QueuedPromoteReferencesTask_BSScrapArrayAllocator_Add

// @f4 0x14018e780
namespace ns_BSTArray_NiPointer_QueuedPromoteReferencesTask_BSTArrayHeapAllocator_Add {

struct QueuedPromoteReferencesTask;

struct NiPointerQueuedPromoteReferencesTask
{
    QueuedPromoteReferencesTask* m_pObject;
};

struct QueuedPromoteReferencesTask
{
    char pad00[0x30];
    unsigned int m_refCount;
};

unsigned int BSTArrayBase_AddUninitialized(void*, void*, unsigned int, unsigned int);

template <class T, class Allocator>
class BSTArrayAdd
{
public:
    unsigned int Add(const T& aValue);
    Allocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 0x14018e780
unsigned int BSTArrayAdd<NiPointerQueuedPromoteReferencesTask, BSTArrayHeapAllocator>::Add(const NiPointerQueuedPromoteReferencesTask& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    unsigned int index = BSTArrayBase_AddUninitialized(&base, &functor, allocator.capacity, sizeof(NiPointerQueuedPromoteReferencesTask));
    if (index != 0xFFFFFFFF) {
        NiPointerQueuedPromoteReferencesTask* slot = (NiPointerQueuedPromoteReferencesTask*)allocator.data + index;
        if (slot) {
            QueuedPromoteReferencesTask* object = aValue.m_pObject;
            slot->m_pObject = object;
            object = aValue.m_pObject;
            if (object) {
                _InterlockedIncrement((long*)&object->m_refCount);
            }
            slot->m_pObject = object;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_QueuedPromoteReferencesTask_BSTArrayHeapAllocator_Add

// @f4 0x14018e7f0
namespace ns_BSTObjectArena_UnloadedRefData_BSTObjectArenaScrapAlloc_32_Add {
struct TargetObject
{
    uint8_t unknown000[0x38];
    uint32_t unknown038;
};

struct SourceObject
{
    void* unknown000;
};

struct DestinationObject
{
    void* unknown000;
};

DestinationObject* BSTObjectArena_UnloadedRefData_BSTObjectArenaScrapAlloc_32_Reserve(TargetObject* object, SourceObject* source);

uint32_t BSTObjectArena_UnloadedRefData_BSTObjectArenaScrapAlloc_32_Add(TargetObject* object, SourceObject* source)
{
    DestinationObject* result = BSTObjectArena_UnloadedRefData_BSTObjectArenaScrapAlloc_32_Reserve(object, source);
    if (result != NULL)
        result->unknown000 = source->unknown000;
    return object->unknown038 - 1;
}
}   // namespace ns_BSTObjectArena_UnloadedRefData_BSTObjectArenaScrapAlloc_32_Add

// @f4 0x14018e830
namespace ns_BSTArray_QueuedDemote_BSTArrayHeapAllocator_AddUninitialized {
struct Anonymous_namespace_QueuedDemote;  // `anonymous_namespace'::QueuedDemote

// BSTArray<`anonymous_namespace'::QueuedDemote, BSTArrayHeapAllocator>
struct Anonymous_namespace_QueuedDemoteArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_QueuedDemoteArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(`anonymous_namespace'::QueuedDemote) */);
}
}   // namespace ns_BSTArray_QueuedDemote_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14018e870
namespace ns_BSTArray_UnloadedRefData_BSTArrayHeapAllocator_AddUninitialized {
struct UnloadedRefData;  // UnloadedRefData

// BSTArray<UnloadedRefData, BSTArrayHeapAllocator>
struct UnloadedRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t UnloadedRefDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(UnloadedRefData) */);
}
}   // namespace ns_BSTArray_UnloadedRefData_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14018e8b0
namespace ns_BSTArray_AddUninitialized_NiPointer_QueuedPromoteReferencesTask_BSScrapArrayAllocator {
struct NiPointerQueuedPromoteReferencesTask;  // NiPointer<QueuedPromoteReferencesTask>
class ScrapHeap;

// BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSScrapArrayAllocator>
struct NiPointerQueuedPromoteReferencesTaskArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerQueuedPromoteReferencesTaskArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<QueuedPromoteReferencesTask>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_NiPointer_QueuedPromoteReferencesTask_BSScrapArrayAllocator

// @f4 0x14018e8f0
namespace ns_BSTArray_AddUninitialized_NiPointer_QueuedPromoteReferencesTask {
struct NiPointerQueuedPromoteReferencesTask;  // NiPointer<QueuedPromoteReferencesTask>

// BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>
struct NiPointerQueuedPromoteReferencesTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerQueuedPromoteReferencesTaskArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<QueuedPromoteReferencesTask>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_NiPointer_QueuedPromoteReferencesTask

// @f4 0x14018e930
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSTScrapSet_Entry {
extern void (*imp_memcpy_s)(void*, size_t, const void*, size_t);

struct Stream {
    uint64_t unk00;
    uint64_t unk08;
};

struct Buf {
    uint32_t vals[8];
    uint64_t ptrs[1];
};

// src: reasoned name (copy 4-byte value and update stream pointer)
void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSTScrapSet_Entry(Stream* dst, Buf* buf, uint32_t idx) {
    imp_memcpy_s(dst, 4, &buf->vals[idx], 4);
    dst->unk08 = buf->ptrs[idx + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSTScrapSet_Entry

// @f4 0x14018e980
namespace ns_BSTObjectArena_UnloadedRefData_BSTObjectArenaScrapAlloc_32_Begin {
// A two-pointer value: the position a chunk cursor reports and the queue it
// belongs to.
struct QueuePosition {
    void* first;
    void* second;

    QueuePosition() {}
    QueuePosition(const QueuePosition& other)
    {
        first = other.first;
        second = other.second;
    }
};

// Queue storage: the element marker, the block pointer, its block links and
// the position inside the current block.
struct ChunkedQueueState {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
};

// The two markers are equal, so the walk stays on the current block: report
// the block's position, or the link stored at the end of the block when the
// position has reached it.
static QueuePosition AtBlockEnd(ChunkedQueueState* cursor)
{
    QueuePosition position;
    void* value = cursor->unk28;

    if (cursor->unk18) {
        char* blockEnd = (char*)cursor->unk18 + 0x100;
        if (value >= (void*)blockEnd) {
            void* link = *(void**)blockEnd;
            if (link)
                value = link;
        }
    }
    position.first = value;
    position.second = 0;
    return position;
}

// The two markers differ, so the walk reports the element marker together
// with the pointer the cursor holds at 0x08; a null element yields a null
// position.
static QueuePosition AtElement(ChunkedQueueState* cursor)
{
    QueuePosition position;
    void* element = cursor->unk08;

    position.second = element;
    position.first = element ? cursor->unk30 : 0;
    return position;
}

// Writes the position the walk reached into out and returns out.
QueuePosition* BSTObjectArena_UnloadedRefData_BSTObjectArenaScrapAlloc_32_Begin(ChunkedQueueState* cursor, QueuePosition* out)
{
    *out = (cursor->unk30 == cursor->unk28) ? AtBlockEnd(cursor) : AtElement(cursor);
    return out;
}
}   // namespace ns_BSTObjectArena_UnloadedRefData_BSTObjectArenaScrapAlloc_32_Begin

// @f4 0x14018e9f0
namespace ns_BSTArray_QueuedDemote_BSTArrayHeapAllocator_Clear {
struct Anonymous_namespace_QueuedDemote;  // `anonymous_namespace'::QueuedDemote

// BSTArray<`anonymous_namespace'::QueuedDemote, BSTArrayHeapAllocator>
struct Anonymous_namespace_QueuedDemoteArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Anonymous_namespace_QueuedDemoteArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_QueuedDemote_BSTArrayHeapAllocator_Clear

// @f4 0x14018ea20
namespace ns_BSTArray_UnloadedRefData_BSTArrayHeapAllocator_Clear {
struct UnloadedRefData;  // UnloadedRefData

// BSTArray<UnloadedRefData, BSTArrayHeapAllocator>
struct UnloadedRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void UnloadedRefDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_UnloadedRefData_BSTArrayHeapAllocator_Clear

// @f4 0x14018ea50
namespace ns_BSTArray_Clear_NiPointer_QueuedPromoteReferencesTask_BSScrapArrayAllocator {
// A reference-counted object that deletes itself on the last release.  src: PC_PDB_2019 (class name)
class QueuedPromoteReferencesTask
{
public:
    virtual ~QueuedPromoteReferencesTask();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* held = object;
        if (held) {
            uint32_t newRefCount = _InterlockedDecrement(&held->refCount);
            if (newRefCount == 0) {
                delete held;
            }
        }
    }

    T* object;
};

// The block of a BSTArray taken from a thread's scrap heap.  src: PC_PDB_2019 (class name)
class BSScrapArrayAllocator
{
public:
    void Deallocate();

    uint64_t unk00;
    void* data;
    uint32_t capacity;
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

// Destroys every element, optionally frees the block, and empties the array.
// src: PC_PDB_2019 0x14018ea50
template <class T, class Allocator>
void BSTArray<T, Allocator>::Clear(bool freeMemory)
{
    T* items = static_cast<T*>(this->data);
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
        if (freeMemory) {
            this->Deallocate();
        }
        size = 0;
    }
}

template void BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSScrapArrayAllocator>::Clear(bool);
}   // namespace ns_BSTArray_Clear_NiPointer_QueuedPromoteReferencesTask_BSScrapArrayAllocator

// @f4 0x14018ead0
namespace ns_BSTArray_Clear_NiPointer {
// A reference-counted object that deletes itself on the last release.  src: PC_PDB_2019 (class name)
class QueuedPromoteReferencesTask
{
public:
    virtual ~QueuedPromoteReferencesTask();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* held = object;
        if (held) {
            uint32_t newRefCount = _InterlockedDecrement(&held->refCount);
            if (newRefCount == 0) {
                delete held;
            }
        }
    }

    T* object;
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

// Destroys every element, optionally frees the block, and empties the array.
// src: PC_PDB_2019 0x14018ead0
template <class T, class Allocator>
void BSTArray<T, Allocator>::Clear(bool freeMemory)
{
    T* items = static_cast<T*>(this->data);
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
        if (freeMemory) {
            this->Deallocate();
        }
        size = 0;
    }
}

template void BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>::Clear(bool);
}   // namespace ns_BSTArray_Clear_NiPointer

// @f4 0x14018eb50
namespace ns_BSTObjectArena_UnloadedRefData_BSTObjectArenaScrapAlloc_32_Clear {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_UnloadedRefData_BSTObjectArenaScrapAlloc_32_Clear(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace ns_BSTObjectArena_UnloadedRefData_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x14018eca0
namespace ns_BSTObjectArena_UnloadedRefData_BSTObjectArenaScrapAlloc_32_ClearFront {
// BSTObjectArena_UnloadedRefData_BSTObjectArenaScrapAlloc_32_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_UnloadedRefData_BSTObjectArenaScrapAlloc_32_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_UnloadedRefData_BSTObjectArenaScrapAlloc_32_ClearFront(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_UnloadedRefData_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x14018ed30
namespace ns_BSTBTreePolicy_ClearImpl_uint_BSTScrapSet {
extern void BSTBTreePolicy_ClearNode_uint_BSTScrapSet(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl_uint_BSTScrapSet(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_uint_BSTScrapSet(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x20);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_uint_BSTScrapSet

// @f4 0x14018ed90
namespace ns_BSTBTreePolicy_DeleteNode_uint_BSTScrapSet {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* self);

struct Node {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct List {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    Node* head;
};

extern "C" void BSTBTreePolicy_DeleteNode_uint_BSTScrapSet(List* self, Node* node, uint8_t flag)
{
    if (flag) {
        BSTObjectArenaScrapAlloc_Deallocate(self);
        self->unk0c += 0xFFFFFFF8;
        return;
    }
    Node* head = self->head;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(node) + 0x68) = 0;
    *reinterpret_cast<Node**>(reinterpret_cast<uint8_t*>(node) + 0x20) = head;
    self->head = node;
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_uint_BSTScrapSet

// @f4 0x14018edd0
namespace ns_BSTArray_QueuedDemote_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_QueuedDemote_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_QueuedDemote_BSTArrayHeapAllocator_DestructItems

// @f4 0x14018ede0
namespace ns_BSTArray_UnloadedRefData_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_UnloadedRefData_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_UnloadedRefData_BSTArrayHeapAllocator_DestructItems

// @f4 0x14018edf0
namespace ns_BSTArray_DestructItems_NiPointer_QueuedPromoteReferencesTask_BSScrapArrayAllocator {
struct RefCountedObject
{
    virtual void unk00(int flags) = 0;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long refCount;
};

struct RefArray
{
    uint64_t unk00;
    RefCountedObject** items;
};

void BSTArray_DestructItems_NiPointer_QueuedPromoteReferencesTask_BSScrapArrayAllocator(RefArray* array, uint32_t startIndex, uint32_t count)
{
    RefCountedObject** slot = &array->items[startIndex];
    for (uint32_t i = 0; i < count; ++i)
    {
        RefCountedObject* object = *slot;
        if (object != 0 && _InterlockedDecrement(&object->refCount) == 0)
            object->unk00(1);
        ++slot;
    }
}
}   // namespace ns_BSTArray_DestructItems_NiPointer_QueuedPromoteReferencesTask_BSScrapArrayAllocator

// @f4 0x14018ee40
namespace ns_BSTArray_DestructItems_NiPointer_QueuedPromoteReferencesTask {
// Releases a_count ref-counted pointers of an array, starting at index a_start (deleting each that drops to zero).

class RefCounted30
{
public:
	virtual void DeleteThis(uint32_t a_flags);

	uint64_t unk08;              // 08
	uint64_t unk10;              // 10
	uint64_t unk18;              // 18
	uint64_t unk20;              // 20
	uint64_t unk28;              // 28
	long refCount;               // 30
};

struct PointerArray
{
	void BSTArray_DestructItems_NiPointer(uint32_t a_start, uint32_t a_count);

	RefCounted30** data;  // 00
};

void PointerArray::BSTArray_DestructItems_NiPointer(uint32_t a_start, uint32_t a_count)
{
	RefCounted30** entry = data + a_start;
	for (uint32_t i = 0; i < a_count; ++i) {
		RefCounted30* object = entry[i];
		if (object && _InterlockedDecrement(&object->refCount) == 0)
			object->DeleteThis(1);
	}
}
}   // namespace ns_BSTArray_DestructItems_NiPointer_QueuedPromoteReferencesTask

// @f4 0x14018ef30
namespace ns_BSTArray_InitialReserve_QueuedPromoteReferencesTask {
struct DispatchView { const void* dispatch; void* receiver; };
extern const char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve_QueuedPromoteReferencesTask(void* self, uint32_t index)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, index, 8);
}
}   // namespace ns_BSTArray_InitialReserve_QueuedPromoteReferencesTask

// @f4 0x14018ef70
namespace ns_BSTArray_QueuedDemote_BSTArrayHeapAllocator_MoveItems {
struct Anonymous_namespace_QueuedDemote;  // `anonymous_namespace'::QueuedDemote

// BSTArray<`anonymous_namespace'::QueuedDemote, BSTArrayHeapAllocator>
struct Anonymous_namespace_QueuedDemoteArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Anonymous_namespace_QueuedDemoteArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(`anonymous_namespace'::QueuedDemote) */);
}
}   // namespace ns_BSTArray_QueuedDemote_BSTArrayHeapAllocator_MoveItems

// @f4 0x14018efa0
namespace ns_BSTArray_MoveItems_QueuedPromoteReferencesTask {
struct NiPointerQueuedPromoteReferencesTask;  // NiPointer<QueuedPromoteReferencesTask>

// BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>
struct NiPointerQueuedPromoteReferencesTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerQueuedPromoteReferencesTaskArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<QueuedPromoteReferencesTask>) */);
}
}   // namespace ns_BSTArray_MoveItems_QueuedPromoteReferencesTask

// @f4 0x14018efd0
namespace ns_BSTBTreePolicy_MoveToNode_BSTScrapSet_Entry {
// Parallel record table: 32-bit words from the start, 64-bit entries from offset 0x28.
struct ParallelTable
{
    uint32_t words[1];
    uint8_t unk_04[0x24];
    uint64_t entries[1];
};

// Copies a run of words and a run of 64-bit entries between two tables.
void BSTBTreePolicy_MoveToNode_BSTScrapSet_Entry(ParallelTable* dest, uint32_t destIndex, ParallelTable* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0)
    {
        memcpy_s(&dest->words[destIndex], count * sizeof(uint32_t), &source->words[sourceIndex], count * sizeof(uint32_t));
        memcpy_s(&dest->entries[destIndex], count * sizeof(uint64_t), &source->entries[sourceIndex], count * sizeof(uint64_t));
    }
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_BSTScrapSet_Entry

// @f4 0x14018f060
namespace ns_BSTBTreePolicy_NewNode_uint_BSTScrapSet {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_uint_BSTScrapSet(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x20);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 8;
    }
    *reinterpret_cast<void**>(node + 0x20) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace ns_BSTBTreePolicy_NewNode_uint_BSTScrapSet

// @f4 0x14018f170
namespace ns_BSTArray_QueuedDemote_BSTArrayHeapAllocator_Remove {
struct ArrayEntry;

struct EntryArray
{
    ArrayEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

void BSTArrayBase_MoveItems(uint32_t* count, ArrayEntry* entries, uint32_t destination,
                  uint32_t source, uint32_t tailCount, uint32_t elementSize);

void BSTArray_QueuedDemote_BSTArrayHeapAllocator_Remove(EntryArray* array, uint32_t index, uint32_t removeCount)
{
    uint32_t& count = array->count;
    if (removeCount == count)
    {
        if (array->entries)
            count = 0;
        return;
    }

    BSTArrayBase_MoveItems(&count, array->entries, index, index + removeCount,
                  count - index - removeCount, 0x10);
    count -= removeCount;
}
}   // namespace ns_BSTArray_QueuedDemote_BSTArrayHeapAllocator_Remove

// @f4 0x14018f1d0
namespace ns_BSTArray_RemoveFast_QueuedPromoteReferencesTask {
extern "C" long _InterlockedDecrement(long volatile* value);

class IOTask {
public:
    virtual ~IOTask();

    long DecRefCount() {
        return _InterlockedDecrement(&iRefCount);
    }

private:
    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile long iRefCount;
    unsigned eState;
    const bool bPausable;
    IOTask();
};

template <class T> class NiPointer {
public:
    ~NiPointer() {
        T* task = ptr;
        if (task) {
            const unsigned newRefCount = task->DecRefCount();
            if (newRefCount == 0)
                delete task;
        }
    }

private:
    T* ptr;
};

class QueuedPromoteReferencesTask : public IOTask {};
template <class T, class Allocator> class BSTArray;
template <> class BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x14018f1d0
void BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>::RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef NiPointer<QueuedPromoteReferencesTask> Item;
    const unsigned remaining = size - aiIndex - aiHowMany;
    const unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    Item* item = static_cast<Item*>(data) + aiIndex;
    for (unsigned int i = 0; i < aiHowMany; ++i)
        item[i].~Item();
    MoveItems(data, aiIndex, size - moved, moved, sizeof(Item));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_QueuedPromoteReferencesTask

// @f4 0x14018f280
namespace ns_BSTObjectArena_RemoveHeadPage_UnloadedRefData {
struct QueuePage {
    void* entries[32];
    QueuePage* next;
};

struct PagedQueue {
    void* allocator;
    QueuePage* first;
    QueuePage** appendLink;
    QueuePage* last;
    QueuePage* freePages;
    void* readCursor;
    QueuePage* readPage;

    void BSTObjectArena_RemoveHeadPage_UnloadedRefData(bool releasePage);
};

void BSTObjectArenaScrapAlloc_Deallocate(PagedQueue*, QueuePage*);

void PagedQueue::BSTObjectArena_RemoveHeadPage_UnloadedRefData(bool releasePage)
{
    QueuePage*& head = first;
    QueuePage* page = head;
    QueuePage* next = page->next;
    if (page == last) {
        appendLink = &head;
        readCursor = 0;
        readPage = 0;
        last = 0;
    } else {
        readPage = next;
    }

    if (releasePage) {
        BSTObjectArenaScrapAlloc_Deallocate(this, page);
        head = next;
    } else {
        page->next = freePages;
        QueuePage* recycled = head;
        head = next;
        freePages = recycled;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_UnloadedRefData

// @f4 0x14018f300
namespace ns_BSTObjectArena_UnloadedRefData_BSTObjectArenaScrapAlloc_32_Reserve {
struct PoolBlock
{
    void* items[32];
    PoolBlock* next;
};

struct BlockPool
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock** tailLink;
    PoolBlock* current;
    PoolBlock* freeList;
    void** cursor;
    PoolBlock* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_UnloadedRefData_BSTObjectArenaScrapAlloc_32_Reserve(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_UnloadedRefData_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x14018f3b0
namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_uint_BSTScrapSet {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    void* m10; // +0x10
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0x40];
    int m68; // +0x68
};

struct Object4
{
    int m0; // +0x0
    uint8_t pad4[0x1c];
    void* m20; // +0x20
    void* m28; // +0x28
    uint8_t pad30[0x38];
    int m68; // +0x68
};

struct StackObj40
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct StackObj50
{
    void* m0; // +0x0
    int m8; // +0x8
};

unsigned char BSTBTreePolicy_InsertEntry_PreviousValueInvokedDetect_EntryAccum(void*, void*, void*, void*, void*, void*, void*, unsigned char);
void* BSTObjectArenaScrapAlloc_Allocate(void*, int);

int BSTBTreePolicy_SetAtIfNotPresentImpl_uint_BSTScrapSet(Object* arKey, void* arValue, void* apArg1)
{
    char tmp;
    StackObj50 tmp2;
    StackObj40 tmp3;
    int tmp4;
    if (arKey->m10 == 0)
    {
        Object3* value4;
        if (arKey->m18 != 0)
        {
            void* value = arKey->m18;
            arKey->m18 = (Object2*)arKey->m18->m20;
            value4 = (Object3*)value;
        }
        else
        {
            void* result = BSTObjectArenaScrapAlloc_Allocate(arKey, 0x80);
            arKey->mc += 8;
            value4 = (Object3*)result;
        }
        value4->m68 = 0;
        arKey->m10 = value4;
        value4->m20 = 0;
    }
    void* value5 = arKey->m10;
    tmp2.m0 = &tmp;
    tmp3.m8 = 0;
    tmp4 = 0;
    tmp2.m8 = 1;
    unsigned char result2 = BSTBTreePolicy_InsertEntry_PreviousValueInvokedDetect_EntryAccum(arKey, value5, &tmp4, &tmp3, arValue, apArg1, &tmp2, 1);
    if (tmp4 != 0)
    {
        Object4* value9;
        if (arKey->m18 != 0)
        {
            void* value7 = arKey->m18;
            arKey->m18 = (Object2*)arKey->m18->m20;
            value9 = (Object4*)value7;
        }
        else
        {
            void* result3 = BSTObjectArenaScrapAlloc_Allocate(arKey, 0x80);
            arKey->mc += 8;
            value9 = (Object4*)result3;
        }
        value9->m68 = 1;
        value9->m20 = value5;
        value9->m0 = tmp3.m0;
        value9->m28 = tmp3.m8;
        arKey->m10 = value9;
    }
    arKey->m8 += tmp2.m8;
    return result2;
}
}   // namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_uint_BSTScrapSet

// @f4 0x14018f550
namespace ns_BSTBTreePolicy_ShiftRight_BSTScrapSet_Entry {
struct Object
{
    uint32_t unknown000[10];
    uint64_t unknown028[2];
};

extern void (*imp_memmove_s)(void*, uint64_t, const void*, uint64_t);

void BSTBTreePolicy_ShiftRight_BSTScrapSet_Entry(Object* object, uint32_t first, uint32_t last)
{
    uint32_t count = last - first;
    if (count == 0)
        return;
    uint64_t bytes = (uint64_t)count * 4;
    imp_memmove_s(object->unknown000 + first + 1, bytes, object->unknown000 + first, bytes);
    uint64_t otherBytes = (uint64_t)count * 8;
    imp_memmove_s(object->unknown028 + first + 1, otherBytes, object->unknown028 + first, otherBytes);
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_BSTScrapSet_Entry

// @f4 0x14018f620
namespace ns_BSTObjectArena_UnloadedRefData_BSTObjectArenaScrapAlloc_32_begin {
struct Entry;

struct Block
{
    Entry* slots[32];   // 0x000
    Entry* next;        // 0x100
};

struct Iterator
{
    Iterator(Entry* a_entry, void* a_owner) : entry(a_entry), owner(a_owner) {}

    Entry* entry;       // 00
    void* owner;        // 08
};

struct Container
{
    uint64_t unk00;     // 00
    void* owner;        // 08
    uint64_t unk10;     // 10
    Block* block;       // 18
    uint64_t unk20;     // 20
    Entry* end;         // 28
    Entry* cur;         // 30

    Entry* GetEndEntry() const
    {
        Entry* entry = end;
        Block* b = block;
        if (b && entry >= (Entry*)&b->next && b->next)
            entry = b->next;
        return entry;
    }

    Iterator BSTObjectArena_UnloadedRefData_BSTObjectArenaScrapAlloc_32_begin();
};

Iterator Container::BSTObjectArena_UnloadedRefData_BSTObjectArenaScrapAlloc_32_begin()
{
    return cur == end ? Iterator(GetEndEntry(), 0) : Iterator(owner ? cur : 0, owner);
}
}   // namespace ns_BSTObjectArena_UnloadedRefData_BSTObjectArenaScrapAlloc_32_begin

// @f4 0x1429ae0e0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDynamicPersistenceManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDynamicPersistenceManager();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDynamicPersistenceManager() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDynamicPersistenceManager);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDynamicPersistenceManager

// @f4 0x1429ae110
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSDynamicPersistenceManager {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSDynamicPersistenceManager(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSDynamicPersistenceManager

// @f4 0x1429ae120
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDynamicPersistenceManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDynamicPersistenceManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDynamicPersistenceManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDynamicPersistenceManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDynamicPersistenceManager

// @f4 0x1429ae130
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDynamicPersistenceManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDynamicPersistenceManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDynamicPersistenceManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDynamicPersistenceManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDynamicPersistenceManager

// @f4 0x1429ae140
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDynamicPersistenceManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDynamicPersistenceManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDynamicPersistenceManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDynamicPersistenceManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDynamicPersistenceManager

// @f4 0x1429ae150
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSDynamicPersistenceManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSDynamicPersistenceManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSDynamicPersistenceManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSDynamicPersistenceManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSDynamicPersistenceManager

// @f4 0x1429ae160
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDynamicPersistenceManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDynamicPersistenceManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDynamicPersistenceManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDynamicPersistenceManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDynamicPersistenceManager

// @f4 0x1429ae170
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDynamicPersistenceManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDynamicPersistenceManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDynamicPersistenceManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDynamicPersistenceManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDynamicPersistenceManager

// @f4 0x1429ae180
namespace ns_init_DEG_15_BGSDynamicPersistenceManager {
extern float DEG_1_BGSDynamicPersistenceManager;
extern float DEG_15_BGSDynamicPersistenceManager;

// Derives one global setting from another at startup.
void init_DEG_15_BGSDynamicPersistenceManager()
{
    DEG_15_BGSDynamicPersistenceManager = DEG_1_BGSDynamicPersistenceManager * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSDynamicPersistenceManager

// @f4 0x1429ae1a0
namespace ns_init_DEG_1_BGSDynamicPersistenceManager {
extern float DEG_TO_RAD_BGSDynamicPersistenceManager;
extern float DEG_1_BGSDynamicPersistenceManager;

void init_DEG_1_BGSDynamicPersistenceManager()
{
    DEG_1_BGSDynamicPersistenceManager = DEG_TO_RAD_BGSDynamicPersistenceManager;
}
}   // namespace ns_init_DEG_1_BGSDynamicPersistenceManager

// @f4 0x1429ae1c0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSDynamicPersistenceManager {
struct Object;

void SubgraphIdentifier_ctor_uint64(Object* object, bool flag); // constructor

extern Object EmptyIdentifierSC_BGSDynamicPersistenceManager;

// Static initialiser: constructs the object with the flag cleared.
void init_SubgraphDataUtils_EmptyIdentifierSC_BGSDynamicPersistenceManager()
{
    SubgraphIdentifier_ctor_uint64(&EmptyIdentifierSC_BGSDynamicPersistenceManager, false);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSDynamicPersistenceManager

// @f4 0x1429ae1d0
namespace ns_init_PromoteLock {
extern uint32_t PromoteLock_uiLockCount;

void init_PromoteLock()
{
    PromoteLock_uiLockCount = 0;
}
}   // namespace ns_init_PromoteLock

// @f4 0x1429ae1e0
namespace ns_init_QueuedActorDemoteA {
extern unsigned char QueuedActorDemoteA[];
extern unsigned char QueuedActorDemoteA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_QueuedActorDemoteA();

void init_QueuedActorDemoteA()
{
    BSTArrayHeapAllocator_ctor(QueuedActorDemoteA);
    BSTArrayBase_ctor(QueuedActorDemoteA_iSize);
    atexit_atonexit(atexit_QueuedActorDemoteA);
}
}   // namespace ns_init_QueuedActorDemoteA

// @f4 0x1429ae210
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSDynamicPersistenceManager {
extern float fHk2BSScaleSC_BGSDynamicPersistenceManager;
extern float fBS2HkScaleSC_BGSDynamicPersistenceManager;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSDynamicPersistenceManager()
{
    fBS2HkScaleSC_BGSDynamicPersistenceManager = 1.0f / fHk2BSScaleSC_BGSDynamicPersistenceManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSDynamicPersistenceManager

// @f4 0x1429ae230
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSDynamicPersistenceManager {
extern float DEG_15_BGSDynamicPersistenceManager;
extern float fMaxAngleToConsiderForwardC_BGSDynamicPersistenceManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSDynamicPersistenceManager()
{
    fMaxAngleToConsiderForwardC_BGSDynamicPersistenceManager = DEG_15_BGSDynamicPersistenceManager;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSDynamicPersistenceManager

// @f4 0x1429ae250
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSDynamicPersistenceManager {
extern float DEG_15_BGSDynamicPersistenceManager;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSDynamicPersistenceManager;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSDynamicPersistenceManager()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSDynamicPersistenceManager = DEG_15_BGSDynamicPersistenceManager;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSDynamicPersistenceManager

// @f4 0x1429ae270
namespace ns_init_Movement_Constants_fSmallAngleS_BGSDynamicPersistenceManager {
extern float DEG_1_BGSDynamicPersistenceManager;
extern float fSmallAngleS_BGSDynamicPersistenceManager;

void init_Movement_Constants_fSmallAngleS_BGSDynamicPersistenceManager()
{
    fSmallAngleS_BGSDynamicPersistenceManager = DEG_1_BGSDynamicPersistenceManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSDynamicPersistenceManager

// @f4 0x1429ae290
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSDynamicPersistenceManager {
extern float DEG_1_BGSDynamicPersistenceManager;
extern float fSmallAngleSpeedS_BGSDynamicPersistenceManager;

void init_Movement_Constants_fSmallAngleSpeedS_BGSDynamicPersistenceManager()
{
    fSmallAngleSpeedS_BGSDynamicPersistenceManager = DEG_1_BGSDynamicPersistenceManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSDynamicPersistenceManager

// @f4 0x1429ae2b0
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSDynamicPersistenceManager {
extern "C" float fBS2HkScaleSC_BGSDynamicPersistenceManager;
extern "C" float vBS2HkScaleSC_BGSDynamicPersistenceManager;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSDynamicPersistenceManager;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSDynamicPersistenceManager;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSDynamicPersistenceManager()
{
    float v = fBS2HkScaleSC_BGSDynamicPersistenceManager;
    vBS2HkScaleSC_BGSDynamicPersistenceManager = v;
    vBS2HkScaleSC_m128_f32_1_BGSDynamicPersistenceManager = v;
    vBS2HkScaleSC_m128_f32_2_BGSDynamicPersistenceManager = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSDynamicPersistenceManager

// @f4 0x1429ae2e0
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSDynamicPersistenceManager {
extern "C" float fHk2BSScaleSC_BGSDynamicPersistenceManager;
extern "C" float vHk2BSScaleSC_BGSDynamicPersistenceManager;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSDynamicPersistenceManager;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSDynamicPersistenceManager;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSDynamicPersistenceManager()
{
    float v = fHk2BSScaleSC_BGSDynamicPersistenceManager;
    vHk2BSScaleSC_BGSDynamicPersistenceManager = v;
    vHk2BSScaleSC_m128_f32_1_BGSDynamicPersistenceManager = v;
    vHk2BSScaleSC_m128_f32_2_BGSDynamicPersistenceManager = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSDynamicPersistenceManager

// @f4 0x142b58df0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDynamicPersistenceManager {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDynamicPersistenceManager

// @f4 0x142b58e50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDynamicPersistenceManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDynamicPersistenceManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDynamicPersistenceManager

// @f4 0x142b58e60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDynamicPersistenceManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDynamicPersistenceManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDynamicPersistenceManager

// @f4 0x142b58e70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDynamicPersistenceManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDynamicPersistenceManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDynamicPersistenceManager

// @f4 0x142b58e80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSDynamicPersistenceManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSDynamicPersistenceManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSDynamicPersistenceManager

// @f4 0x142b58e90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDynamicPersistenceManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDynamicPersistenceManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDynamicPersistenceManager

// @f4 0x142b58ea0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDynamicPersistenceManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDynamicPersistenceManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDynamicPersistenceManager

// @f4 0x142b58eb0
namespace ns_atexit_QueuedActorDemoteA {
extern int QueuedActorDemoteA_iSize;
extern void* QueuedActorDemoteA;
void BSTArray_QueuedDemote_BSTArrayHeapAllocator_DestructItems(void*, int, int);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void atexit_QueuedActorDemoteA()
{
    if (QueuedActorDemoteA != 0)
    {
        BSTArray_QueuedDemote_BSTArrayHeapAllocator_DestructItems(&QueuedActorDemoteA, 0, QueuedActorDemoteA_iSize);
        BSTArrayHeapAllocator_Deallocate(&QueuedActorDemoteA);
        QueuedActorDemoteA_iSize = 0;
    }
    BSTArrayBase_dtor(&QueuedActorDemoteA_iSize);
    BSTArrayHeapAllocator_dtor(&QueuedActorDemoteA);
}
}   // namespace ns_atexit_QueuedActorDemoteA

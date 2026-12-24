// Functions of shared/fileio/ModelLoader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <string.h>
#include <intrin.h>
#include "BSSimpleList.h"
#include <new>

// @f4 0x1400e41f0
namespace ns_ModelLoader_CancelReference {
extern "C" {
void* TESObjectREFR_GetHandle(void* source, uint64_t* result);
void ModelLoader_CancelReferenceHelper(void* self, void* source, void* item, uint32_t flags);
}

// src: reasoned name
void ProcessFirstItem(void* self, void* source)
{
    if (source) {
        if (*reinterpret_cast<const uint32_t*>(
                static_cast<const uint8_t*>(source) + 0x28) > 0u) {
            uint64_t result;
            void* item = TESObjectREFR_GetHandle(source, &result);
            ModelLoader_CancelReferenceHelper(self, source, item, 0);
        }
    }
}
}   // namespace ns_ModelLoader_CancelReference

// @f4 0x1400e4680
namespace ns_ModelLoader_IsReferenceQueued {
struct Record
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30, field38, field40, field48, field50, field58, field60, field68, field70, field78, field80, field88, field90, field98, fielda0, fielda8, fieldb0, fieldb8, fieldc0, fieldc8, fieldd0, fieldd8, fielde0, fielde8, fieldf0, fieldf8, field100;
    unsigned short field108;
    unsigned char state;
};

// src: reasoned - tests whether the record's state byte equals one.
bool IsStateByteOne(const void*, const Record* record)
{
    return record->state == 1;
}
}   // namespace ns_ModelLoader_IsReferenceQueued

// @f4 0x1400e46a0
namespace ns_ModelLoader_UpdateQueuedReferencePriorities {
// addr: 0x1400e46a0
// src: public symbols PC_PDB_2019 0x1400e46a0 ModelLoader::UpdateQueuedReferencePriorities

class TESObjectCELL;

class BSReadWriteLock
{
public:
    unsigned int m_owningThread;   // 0x00
    unsigned int m_count;          // 0x04
};

extern "C" void BSReadWriteLock_LockForRead(BSReadWriteLock* a1);
extern "C" void BSReadWriteLock_UnlockRead(BSReadWriteLock* a1);

class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock& arLock) : m_lock(&arLock) { BSReadWriteLock_LockForRead(m_lock); }
    ~BSAutoReadLock() { if (m_lock) BSReadWriteLock_UnlockRead(m_lock); }
    BSReadWriteLock* m_lock;
};

struct PriorityUpdater
{
    PriorityUpdater(TESObjectCELL* apCell) : apCriticalCell(apCell) {}
    TESObjectCELL* apCriticalCell;   // 0x00
};

struct ScatterTable
{
    char m_data[0x28];
};

extern "C" void BSTScatterTableBase_ForEachImpl_PriorityUpdater(ScatterTable* a1, PriorityUpdater* a2);

struct ReferenceMap
{
    char pad000[8];
    ScatterTable m_table;   // 0x08
    void ForEach(PriorityUpdater& arFunctor) { BSTScatterTableBase_ForEachImpl_PriorityUpdater(&m_table, &arFunctor); }
};

class ModelLoader_1400e46a0
{
public:
    char pad000[8];
    ReferenceMap QueuedReferences;    // 0x08
    char pad038[0x30];
    BSReadWriteLock LockReferences;   // 0x68

    void ModelLoader_UpdateQueuedReferencePriorities(TESObjectCELL* apCriticalCell);
};

void ModelLoader_1400e46a0::ModelLoader_UpdateQueuedReferencePriorities(TESObjectCELL* apCriticalCell)
{
    BSAutoReadLock locker(LockReferences);
    PriorityUpdater updater(apCriticalCell);
    QueuedReferences.ForEach(updater);
}
}   // namespace ns_ModelLoader_UpdateQueuedReferencePriorities

// @f4 0x1400e4700
namespace ns_ModelLoader_PauseBackgroundProcessing {
extern "C" {
__declspec(dllimport) unsigned long GetCurrentThreadId();
__declspec(dllimport) unsigned long WaitForSingleObjectEx(
    void* handle, unsigned long milliseconds, int alertable);
void BSTaskThread_SignalTask(void* worker);
}

// src: reasoned name
void SignalAndWaitForWorker(void* self)
{
    unsigned char* worker =
        *reinterpret_cast<unsigned char**>(static_cast<unsigned char*>(self) + 0x1300);
    const uint32_t workerThreadId = *reinterpret_cast<uint32_t*>(worker + 0x40);

    if (workerThreadId != GetCurrentThreadId()) {
        BSTaskThread_SignalTask(worker);
        WaitForSingleObjectEx(*reinterpret_cast<void**>(worker + 0x1380), 0xFFFFFFFFUL, 0);
    }
}
}   // namespace ns_ModelLoader_PauseBackgroundProcessing

// @f4 0x1400e4750
namespace ns_ModelLoader_ResumeBackgroundProcessing {
uint64_t BSTaskThread_SignalTask(uint64_t);

uint32_t ModelLoader_ResumeBackgroundProcessing(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1300);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x40);
    const uint32_t callResult1 = static_cast<uint32_t>(GetCurrentThreadId());
    if (value2 == callResult1) {
        return callResult1;
    }
    BSTaskThread_SignalTask(value1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value1 + 0x1380);
    const uint32_t callResult3 = static_cast<uint32_t>(SetEvent(reinterpret_cast<void*>(value5)));
    return callResult3;
}
}   // namespace ns_ModelLoader_ResumeBackgroundProcessing

// @f4 0x1400e47b0
namespace ns_ModelLoader_UpdateAttachDistant3DQueue {
struct ModelLoader;
struct Object2;

struct ModelLoader
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
};

void IOManager_ProcessQueue_Pop(void*, void*);

bool ModelLoader_UpdateAttachDistant3DQueue(ModelLoader* apThis)
{
    void* dummy;
    void** taskSlot = &dummy + 1;
    *taskSlot = 0;
    IOManager_ProcessQueue_Pop(&apThis->m80, taskSlot);
    if (*taskSlot != 0)
    {
        void* value2 = *taskSlot;
        Object2* cur = (Object2*)value2;
        do
        {
            cur->vf6();
            IOManager_ProcessQueue_Pop(&apThis->m80, taskSlot);
            cur = (Object2*)*taskSlot;
        } while (cur != 0);
    }
    return true;
}
}   // namespace ns_ModelLoader_UpdateAttachDistant3DQueue

// @f4 0x1400e4b20
namespace ns_ModelLoader_SetTextureLoadLevel {
extern __declspec(thread) uint32_t ModelLoader_uiTextureLoadLevel;
// src: reasoned — replaces a thread-local state value and returns its previous
// value.
uint32_t ExchangeThreadStateValue(void *context, uint32_t value) {
  (void)context;
  uint32_t previous = ModelLoader_uiTextureLoadLevel;
  ModelLoader_uiTextureLoadLevel = value;
  return previous;
}
}   // namespace ns_ModelLoader_SetTextureLoadLevel

// @f4 0x1400e4b50
namespace ns_ModelLoader_DisplayBackgroundLoadDebugText {
// Does nothing (an empty override or callback).
void ModelLoader_DisplayBackgroundLoadDebugText()
{
}
}   // namespace ns_ModelLoader_DisplayBackgroundLoadDebugText

// @f4 0x1400e4b60
namespace ns_ModelLoader_DisplayDebugLoadingText {
// Spin lock: owning thread id, then the recursion count.
struct SpinLock
{
    void BSReadWriteLock_LockForRead();  // lock
    void BSReadWriteLock_UnlockRead();  // unlock

    uint32_t      owningThread;  // 00
    volatile long lockCount;     // 04
};

// Holds a SpinLock for the lifetime of the scope.
struct SpinLockGuard
{
    explicit SpinLockGuard(SpinLock* held) : lock(held) { lock->BSReadWriteLock_LockForRead(); }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    SpinLock* lock;
};

// Task counters read for the loading progress line.
struct TaskCounters
{
    uint8_t  unk0000[0x135c];
    volatile uint32_t unk135c;  // 135C: tasks in post processing
    uint8_t  unk1360[0x28];
    volatile uint32_t unk1388;  // 1388
    uint8_t  unk138c[0xa4];
    volatile uint32_t unk1430;  // 1430: tasks queued
};

// The main window (only its handle is used here).
struct MainWindow
{
    void* unk00[6];
    void* handle;  // 30
};

struct ReferenceLoader
{
    void ModelLoader_DisplayDebugLoadingText();

    uint8_t       unk00[0x14];
    uint32_t      unk14;    // 14: references queued
    uint32_t      unk18;    // 18: references finished
    uint8_t       unk1c[0x4c];
    SpinLock      lock;     // 68
    uint8_t       unk70[0x1290];
    TaskCounters* unk1300;  // 1300: background processing counters
};

extern bool            BSGraphics_gRenderer_Data_bAppFullScreen;  // set while the progress title must be left alone
extern TaskCounters*   pIOManager_2;
extern bool            bjustDisplayedDebugText;  // the window title currently shows loading progress
extern MainWindow*     appMain_2;
extern const char*     pAppClassName;  // the application's normal window title ("Fallout4")
__declspec(dllimport) int imp_SetWindowTextA(void* window, const char* text);  // sets a window's title text

int BSsprintf_char_u_int64_char(char* buffer, size_t bufferSize, const char* format, ...);  // formats into buffer

// Shows how much loading work is outstanding in the main window's title, and restores the normal
// title once everything is done.
void ReferenceLoader::ModelLoader_DisplayDebugLoadingText()
{
    if (BSGraphics_gRenderer_Data_bAppFullScreen) {
        return;
    }

    uint32_t references;
    {
        SpinLockGuard guard(&lock);
        references = unk14 - unk18;
    }

    TaskCounters* counters = unk1300;
    uint32_t background = counters->unk1388 + counters->unk135c;
    uint32_t tasks = pIOManager_2->unk1430;
    uint32_t postProcessing = pIOManager_2->unk135c;
    if (tasks == 0 && background == 0 && references == 0 && postProcessing == 0) {
        if (bjustDisplayedDebugText) {
            bjustDisplayedDebugText = false;
            imp_SetWindowTextA(appMain_2->handle, pAppClassName);
        }
    } else {
        char title[260];
        BSsprintf_char_u_int64_char(title, sizeof(title),
                      "Loading %u references( %u background processing ) and %u tasks( %u post processing )",
                      references, background, tasks, postProcessing);
        bjustDisplayedDebugText = true;
    }
}
}   // namespace ns_ModelLoader_DisplayDebugLoadingText

// @f4 0x1400e4c70
namespace ns_ModelLoader_Shutdown {
// Win32 imports.  src: reasoned name
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);

// The per-thread save worker.  src: reasoned name
struct SaveWorker {
    char pad00[0x40];
    uint32_t threadId;         // +0x40
    char pad44[0x90 - 0x44];
    uint8_t active;            // +0x90
    char pad91[0x1380 - 0x91];
    void* wakeEvent;           // +0x1380
};

// The engine-wide save state.  src: reasoned name
struct SaveState {
    char pad00[0x13e8];
    uint64_t field13e8;        // +0x13e8
    uint64_t field13f0;        // +0x13f0
    uint64_t field13f8;        // +0x13f8
    uint64_t field1400;        // +0x1400
    uint64_t field1408;        // +0x1408
    uint64_t field1410;        // +0x1410
    uint64_t field1418;        // +0x1418
};

// The save context that owns the worker.  src: reasoned name
struct SaveContext {
    char pad00[0x1300];
    SaveWorker* worker;        // +0x1300
};

// src: reasoned name
extern "C" SaveState* pIOManager_2;
extern "C" uint32_t uiLoaderShutdown;

extern "C" void ModelLoader_CancelAllFiles(SaveContext* self);
extern "C" void BSThread_Close(SaveWorker* worker);
extern "C" void BSTaskThread_SignalTask(SaveWorker* worker);
extern "C" void IOManager_UnregisterAllResourceDB(SaveState* state);

// Wakes the save worker and clears the pending save state.
void ModelLoader_Shutdown(SaveContext* self)
{
    ModelLoader_CancelAllFiles(self);

    self->worker->active = 1;
    SaveWorker* worker = self->worker;
    uint32_t threadId = worker->threadId;
    if (threadId != GetCurrentThreadId()) {
        BSTaskThread_SignalTask(worker);
        SetEvent(worker->wakeEvent);
    }

    BSThread_Close(self->worker);

    if (pIOManager_2 != NULL) {
        IOManager_UnregisterAllResourceDB(pIOManager_2);
        pIOManager_2->field13f0 = 0;
        pIOManager_2->field13f8 = 0;
        pIOManager_2->field1400 = 0;
        pIOManager_2->field1408 = 0;
        pIOManager_2->field13e8 = 0;
        pIOManager_2->field1410 = 0;
        pIOManager_2->field1418 = 0;
    }

    uiLoaderShutdown = 1;
}
}   // namespace ns_ModelLoader_Shutdown

// @f4 0x1400e4d60
namespace ns_ModelLoader_RemoveReferenceFromMap {
struct ModelLoader;
struct Object2;

struct ModelLoader
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x1f];
    void* m30; // +0x30
    uint8_t pad38[0x30];
    unsigned char m68; // +0x68
};

struct Object2
{
    int m0; // +0x0
};

extern __declspec(thread) unsigned char ModelLoader_bRemoveReferencesFromMap;
void BSTScatterTableKernel_ConditionalRemoveAt_ModelLoader_2(void*, void*, int, void*, void*);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(void*, int, int);
void BSReadWriteLock_LockForWrite(void*);
void BSReadWriteLock_UnlockWrite(void*);

void ModelLoader_RemoveReferenceFromMap(ModelLoader* apThis, Object2* ahRef)
{
    int tmp;
    char tmp2;
    if (ModelLoader_bRemoveReferencesFromMap != 0)
    {
        BSReadWriteLock_LockForWrite(&apThis->m68);
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&tmp, ahRef->m0, 0);
        BSTScatterTableKernel_ConditionalRemoveAt_ModelLoader_2(&apThis->m10, apThis->m30, tmp, ahRef, &tmp2);
        if (&apThis->m68 != 0)
        {
            BSReadWriteLock_UnlockWrite(&apThis->m68);
        }
    }
}
}   // namespace ns_ModelLoader_RemoveReferenceFromMap

// @f4 0x1400e4e00
namespace ns_ModelLoader_IsProcessing {
struct BSReadWriteLock;
void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);   // BSReadWriteLock::LockRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);   // BSReadWriteLock::UnlockRead

// src: modding community (BSReadWriteLock: owning thread id, then the lock count)
struct BSReadWriteLock {
    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// src: reasoned name. Holds a read lock for its scope.
struct BSAutoReadLock {
    BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    BSReadWriteLock* lock;
};

// The two queue counters this check reads; the queue type is not identified.
struct WorkQueueCounters {
    int32_t GetQueuedTotal() const { return queuedCount + pendingCount; }

    char unknown[0x135c];
    volatile int32_t pendingCount;    // 135c
    char unknown2[0x1388 - 0x1360];
    volatile int32_t queuedCount;     // 1388
    char unknown3[0x1430 - 0x138c];
    volatile int32_t activeCount;      // 1430
};

extern WorkQueueCounters* pIOManager_2;

struct WorkOwner {
    bool HasPendingWork();

    char unknown[0x14];
    uint32_t added;                    // 14
    uint32_t finished;                 // 18
    char unknown2[0x68 - 0x1c];
    BSReadWriteLock lock;              // 68
    char unknown3[0x1300 - 0x70];
    WorkQueueCounters* queue;          // 1300
};

// src: reasoned name. True while the owner, its queue or the global queue still has work outstanding.
bool WorkOwner::HasPendingWork()
{
    uint32_t outstanding;
    {
        BSAutoReadLock guard(&lock);
        outstanding = added - finished;
    }
    if (outstanding != 0 || queue->GetQueuedTotal() != 0 || pIOManager_2->activeCount != 0 || pIOManager_2->pendingCount != 0)
        return true;
    return false;
}
}   // namespace ns_ModelLoader_IsProcessing

// @f4 0x1400e4ea0
namespace ns_ModelLoader_GetQueuedReferenceCount {
struct ReadWriteLock;
void BSReadWriteLock_LockForRead(ReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);

struct ReadWriteLock
{
    uint32_t owner;
    uint32_t state;
};

struct ReadLockScope
{
    ReadWriteLock* lock;

    void Enter(ReadWriteLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

struct SlotTable
{
    void* vtable;
    void* slots;
    uint32_t capacity;
    uint32_t slotCount;
    uint32_t freeCount;
    uint32_t firstFree;
    unsigned char tableState[0x48];
    ReadWriteLock lock;

    uint32_t ModelLoader_GetQueuedReferenceCount();
};

uint32_t SlotTable::ModelLoader_GetQueuedReferenceCount()
{
    ReadLockScope scope;
    scope.Enter(&lock);
    uint32_t usedCount = slotCount - freeCount;
    scope.Leave();
    return usedCount;
}
}   // namespace ns_ModelLoader_GetQueuedReferenceCount

// @f4 0x1400e4ef0
namespace ns_ModelLoader_GetDelayedQueuedReferenceCount {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct Owner
{
    char pad00[0x44];
    int32_t total;                      // 0x44
    int32_t used;                       // 0x48
    char pad4c[0x68 - 0x4c];
    BSReadWriteLock lock;     // 0x68

    int ModelLoader_GetDelayedQueuedReferenceCount();
};

int Owner::ModelLoader_GetDelayedQueuedReferenceCount()
{
    BSAutoWriteLock guard(&lock);
    return total - used;
}
}   // namespace ns_ModelLoader_GetDelayedQueuedReferenceCount

// @f4 0x1400e4f60
namespace ns_ModelLoader_BuildNIFFileList {
int FileFinder_BuildFileList(const char* path, const char* name, int flag, int zero);

int ModelLoader_BuildNIFFileList(void* unused, const char* name)
{
    char path[260];
    strcpy_s(path, "Data\\Meshes\\");
    strcat_s(path, name);
    char* slash = strrchr(path, '\\');
    if (!slash)
        return 0;
    strcpy_s(slash, path + sizeof(path) - slash, "\\*.NIF");
    return FileFinder_BuildFileList(path, name, 1, 0);
}
}   // namespace ns_ModelLoader_BuildNIFFileList

// @f4 0x1400ed020
namespace ns_BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_Add {
struct RefCounted {
    uint8_t unk00[0x28];
    long refCount28;
};

struct RefCounted2 {
    uint8_t unk00[0x30];
    long refCount30;
};

struct Source {
    uint32_t value;
    uint32_t pad04;
    RefCounted* first;
    RefCounted2* second;
};

struct Dest {
    uint32_t value;
    uint32_t pad04;
    RefCounted* first;
    RefCounted2* second;
};

struct Container {
    uint8_t unk00[0x38];
    uint32_t count;
};

Dest* BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_Reserve(Container* container);

uint32_t BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_Add(Container* container, Source* source)
{
    Dest* dest = BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_Reserve(container);
    if (dest) {
        dest->value = source->value;
        dest->first = source->first;
        RefCounted* first = source->first;
        if (first)
            _InterlockedIncrement(&first->refCount28);
        dest->first = first;
        dest->second = source->second;
        RefCounted2* second = source->second;
        if (second)
            _InterlockedIncrement(&second->refCount30);
        dest->second = second;
    }
    return container->count - 1;
}
}   // namespace ns_BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_Add

// @f4 0x1400ed090
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_ModelLoader {
struct StreamRequest;

// BSTLocklessQueue::PtrMultiProdCons<StreamRequest, 8192, 0> (PC_PDB_2019): a ring of 8192 pointers with
// cache-line separated cursors.
class StreamRequestQueue {
public:
    enum {
        kSize = 8192,
        kMask = kSize - 1,
    };

    // BSTLocklessQueue::PtrMultiProdCons<...StreamRequest, 8192, 0>::Add (PC_PDB_2019)
    void BSTLocklessQueue_PtrMultiProdCons_Add_ModelLoader(StreamRequest* apElement);

    StreamRequest* QueueA[kSize];
    volatile long uiQueueStart;
    uint8_t pad10004[0x80 - 4];
    volatile long uiQueueFetched;
    uint8_t pad10084[0x80 - 4];
    volatile long uiQueueEnd;
    uint8_t pad10104[0x80 - 4];
    volatile long uiQueueAlloced;
    uint8_t pad10184[0x80 - 4];
};

void StreamRequestQueue::BSTLocklessQueue_PtrMultiProdCons_Add_ModelLoader(StreamRequest* apElement)
{
    // Reserve a slot; wait while the ring is full.
    unsigned int alloced = uiQueueAlloced;
    for (;;) {
        unsigned int next = alloced + 1;
        if (((uiQueueFetched ^ next) & kMask) == 0) {
            Sleep(0);
            alloced = uiQueueAlloced;
            continue;
        }
        if (static_cast<unsigned int>(_InterlockedCompareExchange(&uiQueueAlloced, next, alloced)) == alloced) {
            break;
        }
        alloced = uiQueueAlloced;
    }
    QueueA[alloced & kMask] = apElement;

    // Publish every filled slot from the current end on.
    unsigned int end = uiQueueEnd;
    while (QueueA[end & kMask]) {
        if (static_cast<unsigned int>(uiQueueEnd) == static_cast<unsigned int>(uiQueueAlloced)) {
            break;
        }
        if (static_cast<unsigned int>(_InterlockedCompareExchange(&uiQueueEnd, end + 1, end)) != end) {
            break;
        }
        end = uiQueueEnd;
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_ModelLoader

// @f4 0x1400ed160
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_ModelLoader_2 {
// src: PC_PDB_2019 0x1400ed160 (BSTLocklessQueue::PtrMultiProdCons<StreamRequest,1024,0>::Add, Shared/FileIO/ModelLoader.cpp):
// reserves a slot on a fixed ring shared by several producers and consumers (sleeping while the ring is full), stores
// the element, then moves the end index past every slot that has been filled.

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

template <class T, class RefCount>
class BSTSmartPointer;
class BSTSmartPointerIntrusiveRefCount;

namespace BSFaceGenDB
{
	namespace TRI
	{
		class TriData;
		struct DBTraits;
	}
}

namespace BSResource
{
	template <class Traits>
	class EntryDB;

	template <class Traits, class DB>
	struct EntryDBTraits
	{
		struct CArgs;
	};

	template <class T, class Args>
	class Entry;

	template <class E, class DB>
	class RHandleType;

	template <class Handle, int N>
	class StreamerTraits
	{
	public:
		struct StreamRequest;
	};
}

namespace BSTLocklessQueue
{
	// src: PC_PDB_2019 (BSTLocklessQueue::PtrMultiProdCons<T, SIZE, ...>): ring of SIZE pointers; each index has its own
	// cache line
	template <class T, int SIZE, int FLAGS>
	class PtrMultiProdCons
	{
	public:
		void Add(T* apElement);

		T* QueueA[SIZE];                                        // 0000
		__declspec(align(128)) volatile long uiQueueStart;      // 2000
		__declspec(align(128)) volatile long uiQueueFetched;    // 2080
		__declspec(align(128)) volatile long uiQueueEnd;        // 2100
		__declspec(align(128)) volatile long uiQueueAlloced;    // 2180
	};

	template <class T, int SIZE, int FLAGS>
	void PtrMultiProdCons<T, SIZE, FLAGS>::Add(T* apElement)
	{
		long alloced = uiQueueAlloced;
		for (;;)
		{
			if ((((alloced + 1) ^ uiQueueFetched) & (SIZE - 1)) == 0)
			{
				Sleep(0);
				alloced = uiQueueAlloced;
			}
			else if (_InterlockedCompareExchange(&uiQueueAlloced, alloced + 1, alloced) == alloced)
			{
				break;
			}
			else
			{
				alloced = uiQueueAlloced;
			}
		}
		QueueA[alloced & (SIZE - 1)] = apElement;

		for (long end = uiQueueEnd; QueueA[end & (SIZE - 1)] != 0; end = uiQueueEnd)
		{
			if (uiQueueEnd == uiQueueAlloced)
				break;
			if (_InterlockedCompareExchange(&uiQueueEnd, end + 1, end) != end)
				break;
		}
	}
}

typedef BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> TriDB;
typedef BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>,
	BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits, TriDB>::CArgs> TriEntry;
typedef BSResource::StreamerTraits<BSResource::RHandleType<TriEntry, TriDB>, 512>::StreamRequest TriStreamRequest;

template void BSTLocklessQueue::PtrMultiProdCons<TriStreamRequest, 1024, 0>::Add(TriStreamRequest* apElement);
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_ModelLoader_2

// @f4 0x1400ed230
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_ModelLoader_3 {
extern "C" void (__stdcall* imp_Sleep)(unsigned long dwMilliseconds);   // __imp_Sleep

template <class T> class NiPointer { public: T* m_pObject; };
class NiTexture;
namespace BSTextureDB { struct DBTraits {}; }
namespace BSResource {
template <class T> class EntryDB {};
template <class T, class DB> struct EntryDBTraits { struct CArgs {}; };
template <class T, class Traits> class Entry {};
template <class E, class DB> class RHandleType {};
template <class H, int N> struct StreamerTraits { struct StreamRequest {}; };
}
typedef BSResource::EntryDB<BSTextureDB::DBTraits> TexDB;
typedef BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, TexDB>::CArgs>, TexDB>, 1024>::StreamRequest TexRequest;
namespace BSTLocklessQueue {
template <class T, unsigned N, int I>
class PtrMultiProdCons {
public:
    enum { kMask = N - 1 };
    void Add(T* apElement);
    T* pData[N];                   // 0000
    uint64_t unk4000;
    uint64_t unk4008;
    uint64_t unk4010;
    uint64_t unk4018;
    uint64_t unk4020;
    uint64_t unk4028;
    uint64_t unk4030;
    uint64_t unk4038;
    uint64_t unk4040;
    uint64_t unk4048;
    uint64_t unk4050;
    uint64_t unk4058;
    uint64_t unk4060;
    uint64_t unk4068;
    uint64_t unk4070;
    uint64_t unk4078;
    volatile long uiReadIndex;     // 4080
    uint32_t unk4084;
    uint64_t unk4088;
    uint64_t unk4090;
    uint64_t unk4098;
    uint64_t unk40a0;
    uint64_t unk40a8;
    uint64_t unk40b0;
    uint64_t unk40b8;
    uint64_t unk40c0;
    uint64_t unk40c8;
    uint64_t unk40d0;
    uint64_t unk40d8;
    uint64_t unk40e0;
    uint64_t unk40e8;
    uint64_t unk40f0;
    uint64_t unk40f8;
    volatile long uiCommitIndex;   // 4100
    uint32_t unk4104;
    uint64_t unk4108;
    uint64_t unk4110;
    uint64_t unk4118;
    uint64_t unk4120;
    uint64_t unk4128;
    uint64_t unk4130;
    uint64_t unk4138;
    uint64_t unk4140;
    uint64_t unk4148;
    uint64_t unk4150;
    uint64_t unk4158;
    uint64_t unk4160;
    uint64_t unk4168;
    uint64_t unk4170;
    uint64_t unk4178;
    volatile long uiWriteIndex;    // 4180
    uint32_t unk4184;
    uint64_t unk4188;
    uint64_t unk4190;
    uint64_t unk4198;
    uint64_t unk41a0;
    uint64_t unk41a8;
    uint64_t unk41b0;
    uint64_t unk41b8;
    uint64_t unk41c0;
    uint64_t unk41c8;
    uint64_t unk41d0;
    uint64_t unk41d8;
    uint64_t unk41e0;
    uint64_t unk41e8;
    uint64_t unk41f0;
    uint64_t unk41f8;
};
}

// src: PC_PDB_2019 0x1400ed230
template <>
void BSTLocklessQueue::PtrMultiProdCons<TexRequest, 2048, 0>::Add(TexRequest* apElement) {
    unsigned long uiCur = uiWriteIndex;
    for (;;) {
        unsigned long uiNext = uiCur + 1;
        if (((uiReadIndex ^ uiNext) & kMask) == 0) {
            imp_Sleep(0);
            uiCur = uiWriteIndex;
            continue;
        }
        if (static_cast<unsigned long>(_InterlockedCompareExchange(&uiWriteIndex, uiNext, uiCur)) == uiCur)
            break;
        uiCur = uiWriteIndex;
    }
    pData[uiCur & kMask] = apElement;
    unsigned long uiCommit = uiCommitIndex;
    while (pData[uiCommit & kMask]) {
        if (uiCommitIndex == uiWriteIndex)
            break;
        if (static_cast<unsigned long>(_InterlockedCompareExchange(&uiCommitIndex, uiCommit + 1, uiCommit)) != uiCommit)
            break;
        uiCommit = uiCommitIndex;
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_ModelLoader_3

// @f4 0x1400ed300
namespace ns_ModelLoader_AddBackgroundProcessTask {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1300];
    Object2* m1300; // +0x1300
};

struct Object2
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void BSTaskThread_SignalTask(void*);
void IOManager_ProcessQueue_Push(void*);

void ModelLoader_AddBackgroundProcessTask(Object* apArg1)
{
    void* value = apArg1->m1300;
    IOManager_ProcessQueue_Push(&apArg1->m1300->m100);
    BSTaskThread_SignalTask(value);
}
}   // namespace ns_ModelLoader_AddBackgroundProcessTask

// @f4 0x1400ed330
namespace ns_BSSimpleList_char_AddHead {
// src: PC_PDB_2019 (MemoryManager, reduced)
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer);
    }

    static char MemoryManager_Instance_cbuffer;            // the singleton's storage (cbuffer)
    static unsigned int MemoryManager_Instance_uiinitFence;    // its init fence (uiinitFence)

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

typedef BSSimpleList<const char*> StringList;

// A list node built by new BSSimpleList<const char*>(item): the shared template has no constructor yet.
struct StringListNode : StringList
{
    StringListNode(const char* const& arItem)
    {
        m_item = arItem;
        m_pkNext = 0;
    }
};

// src: PC_PDB_2019 0x1400ed330: BSSimpleList<const char*>::AddHead(const char* const& item,
// BSSimpleList<const char*>* (*)(const char*, void*), void* apArg) (Shared/FileIO/ModelLoader.cpp), a member of the
// shared template written free. A non-empty head moves into a new second node (made by the callback when one is
// given), then the item becomes the head.
void BSSimpleList_char_AddHead(StringList* apList, const char* const& arItem, StringList* (*apCreateFn)(const char*, void*), void* apArg)
{
    if (!arItem)
        return;

    if (!apList->m_item) {
        apList->m_item = arItem;
    } else {
        StringList* pNode = apCreateFn ? apCreateFn(apList->m_item, apArg)
                                       : new (MemoryManager::GetSingleton().Allocate(sizeof(StringList), 0, false)) StringListNode(apList->m_item);
        pNode->m_pkNext = apList->m_pkNext;
        apList->m_pkNext = pNode;
        apList->m_item = arItem;
    }
}
}   // namespace ns_BSSimpleList_char_AddHead

// @f4 0x1400ed3e0
namespace ns_Scaleform_SysAllocMalloc_Alloc {
// src: PC_PDB_2019 0x1400ed3e0

namespace Scaleform
{
    class SysAllocMalloc;
}

// The process-wide memory manager. It keeps its state in a static buffer and a
// one-time initialisation fence, and records each request's size and alignment
// in a single byte each.
class MemoryManager
{
    friend class Scaleform::SysAllocMalloc;
protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
public:
    void* Allocate(unsigned __int64 size, unsigned int align, bool irremovable);
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

namespace Scaleform
{
    class SysAllocMalloc
    {
    public:
        virtual void* Alloc(unsigned __int64 size, unsigned __int64 align);
    };

    void* SysAllocMalloc::Alloc(unsigned __int64 size, unsigned __int64 align)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate((unsigned char)size, (unsigned char)align, true);
    }
}
}   // namespace ns_Scaleform_SysAllocMalloc_Alloc

// @f4 0x1400ed430
namespace ns_BSTScatterTableHeapAllocator_Allocate_ModelLoader {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiPointer<QueuedReference>>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiPointer<QueuedReference>>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_ModelLoader(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntryAllocator::BSTScatterTableHeapAllocator_Allocate_ModelLoader(uint32_t count)
{
    return GetMemoryManager().Allocate(count * sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_ModelLoader

// @f4 0x1400ed510
namespace ns_BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_Begin_void {
struct Page
{
    unsigned char data[0xc00];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0xc00 && page->next)
            where = page->next->data;
        return where;
    }

    Position* BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_Begin(Position* result) const;

    uint8_t unknown000[0x8];
    void* owner;
    uint8_t unknown010[0x8];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position* PagedBuffer::BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_Begin(Position* result) const
{
    *result = current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
    return result;
}
}   // namespace ns_BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_Begin_void

// @f4 0x1400ed580
namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_Begin_void {
struct Page
{
    unsigned char data[0x30];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x30 && page->next)
            where = page->next->data;
        return where;
    }

    Position* BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_Begin(Position* result) const;

    uint8_t unknown000[0x8];
    void* owner;
    uint8_t unknown010[0x8];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position* PagedBuffer::BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_Begin(Position* result) const
{
    *result = current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
    return result;
}
}   // namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_Begin_void

// @f4 0x1400ed670
namespace ns_BSResource_EntryDBBase_CallFactoryCreate_ModelLoader {
// A pointer wrapper passed by value.  src: reasoned name
struct TargetRef {
    void* m_pTarget;   // +0x00
};

// Applies the operation to the shifted target.  src: traced callee
extern "C" void BSTextureDB_DBTraits_Create(void* pTarget, void* pArg, void* pValue,
                              void* pExtra);

// Forwards the operation to the target at offset 0x20 of the last argument.
// src: reasoned name
void BSResource_EntryDBBase_CallFactoryCreate_ModelLoader(void* unused, void* pTarget, void* pArg, void* pValue,
                   TargetRef ref)
{
    (void)unused;

    BSTextureDB_DBTraits_Create(pTarget, pArg, pValue, (char*)ref.m_pTarget + 0x20);
}
}   // namespace ns_BSResource_EntryDBBase_CallFactoryCreate_ModelLoader

// @f4 0x1400ed6a0
namespace ns_BSResource_EntryDBBase_CallFactoryCreate_ModelLoader_2 {
// The target reference passed by value.  src: reasoned name
struct TargetRef
{
    void* m_pTarget;
};

// Applies the operation to the target.  src: reasoned name
extern "C" void BGSCombinedCellGeometryDB_ModelDB_DBTraits_Create(void* a1, void* a2, void* a3, void* a4);

// Forwards the operation to the target sub-object.
// src: reasoned name
void BSResource_EntryDBBase_CallFactoryCreate_ModelLoader_2(void* a1, void* a2, void* a3, void* a4, TargetRef ref)
{
    BGSCombinedCellGeometryDB_ModelDB_DBTraits_Create(a2, a3, a4, (char*)ref.m_pTarget + 0x20);
}
}   // namespace ns_BSResource_EntryDBBase_CallFactoryCreate_ModelLoader_2

// @f4 0x1400ed6d0
namespace ns_BSResource_EntryDBBase_CallFactoryCreate_ModelLoader_3 {
// The target reference passed by value.  src: reasoned name
struct TargetRef
{
    void* m_pTarget;
};

// Applies the operation to the target.  src: reasoned name
extern "C" void BSFaceGenDB_TRI_DBTraits_Create(void* a1, void* a2, void* a3, void* a4);

// Forwards the operation to the target sub-object.
// src: reasoned name
void BSResource_EntryDBBase_CallFactoryCreate_ModelLoader_3(void* a1, void* a2, void* a3, void* a4, TargetRef ref)
{
    BSFaceGenDB_TRI_DBTraits_Create(a2, a3, a4, (char*)ref.m_pTarget + 0x20);
}
}   // namespace ns_BSResource_EntryDBBase_CallFactoryCreate_ModelLoader_3

// @f4 0x1400ed700
namespace ns_BSPrecisionTimer_Check {
struct TimeBudget {
    int64_t startedAt;
    int64_t duration;
};
extern int64_t BSPrecisionTimer_GetTimer();
// src: reasoned — tests the signed elapsed time against a stored duration.
bool HasExceededTimeBudget(const TimeBudget* budget)
{
    return BSPrecisionTimer_GetTimer() - budget->startedAt > budget->duration;
}
}   // namespace ns_BSPrecisionTimer_Check

// @f4 0x1400ed810
namespace ns_BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_Clear {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct RefObjA {
    virtual void Destroy(uint32_t flags);
    uint8_t pad08[0x28];
    volatile long refCount;

    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&refCount);
        if (r == 0) {
            Destroy(1);
        }
        return r;
    }
};

struct RefSubB {
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRef() {
        long prev = _InterlockedExchangeAdd(&refCount, -1);
        if (((prev - 1) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

struct RefObjB {
    uint8_t pad00[0x20];
    RefSubB sub;

    void DecRef() {
        sub.DecRef();
    }
};

struct Item {
    uint64_t f00;
    RefObjB* pB;
    RefObjA* pA;

    ~Item() {
        if (pA) {
            pA->DecRef();
        }
        if (pB) {
            pB->DecRef();
        }
    }
};

struct Page {
    Item items[128];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = 0;
            curItem = 0;
            tailNext = &head;
            tail = 0;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Releases queued reference-counted entries and optionally frees active and free-list pages.
// src: PC_PDB_2019 0x1400ed810
void ChunkQueue::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[128]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != 0) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = 0;
    headPtr = 0;
    curItem = 0;
    tailNext = &head;
    if (freePages) {
        while (freeList != 0) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_Clear

// @f4 0x1400ed9a0
namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_Clear {
class BSFixedString_dtor_
{
public:
    ~BSFixedString_dtor_();
    const char* data;
};

struct Block
{
    BSFixedString_dtor_* Items() { return (BSFixedString_dtor_*)items; }

    uint64_t items[6];              // 0x00
    Block* next;          // 0x30
};

struct StringQueue
{
    void* unk00;                                // 0x00
    Block* head;                      // 0x08
    Block** tailLink;                 // 0x10
    Block* tail;                      // 0x18
    Block* freeList;                  // 0x20
    BSFixedString_dtor_* writePtr;      // 0x28
    BSFixedString_dtor_* readPtr;       // 0x30
    uint32_t count;                             // 0x38

    void BSTObjectArenaScrapAlloc_Deallocate(Block* block);

    void PopBlock(bool freeBlock)
    {
        Block* next = head->next;
        if (head == tail)
        {
            writePtr = 0;
            readPtr = 0;
            tailLink = &head;
            tail = 0;
        }
        else
            readPtr = next->Items();
        if (freeBlock)
            BSTObjectArenaScrapAlloc_Deallocate(head);
        else
        {
            head->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_Clear(bool freeBlocks);
};

void StringQueue::BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_Clear(bool freeBlocks)
{
    while (count)
    {
        readPtr->~BSFixedString_dtor_();
        Block* block = head;
        ++readPtr;
        if (readPtr >= (BSFixedString_dtor_*)&block->next)
            PopBlock(freeBlocks);
        --count;
    }
    while (head)
        PopBlock(freeBlocks);
    tail = 0;
    writePtr = 0;
    readPtr = 0;
    tailLink = &head;
    if (freeBlocks)
    {
        while (freeList)
        {
            Block* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_Clear

// @f4 0x1400edb70
namespace ns_BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_ClearFront {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x8];
    Object6* m8; // +0x8
    uint8_t pad10[0x20];
    Object2* m30; // +0x30
    int m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x8];
    Object4* m8; // +0x8
    Object3* m10; // +0x10
};

struct Object3
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object6
{
    uint8_t pad0[0xc00];
    unsigned char mc00; // +0xc00
};


void BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_RemoveHeadPage(Object*, int);

void BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_ClearFront(Object* abFreeMemory, unsigned char apArg1)
{
    Object2* value4 = abFreeMemory->m30;
    if (abFreeMemory->m30->m10 != 0)
    {
        void* value = abFreeMemory->m30;
        Object3* value2 = abFreeMemory->m30->m10;
        long count0 = _InterlockedDecrement((long*)&abFreeMemory->m30->m10->m30);
        if (count0 == 0)
        {
            value2->vf0(-1 + 2);
        }
        value4 = (Object2*)value;
    }
    int value8 = -1;
    if (value4->m8 != 0)
    {
        Object5* sub = (Object5*)&value4->m8->m20;
        long result2 = _InterlockedDecrement((long*)&sub->m8);
        if (((result2) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value8 = result2;
    }
    Object6* value9 = abFreeMemory->m8;
    (*(__int64*)&abFreeMemory->m30) += 0x18;
    if ((void*)abFreeMemory->m30 >= (void*)&value9->mc00)
    {
        BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_RemoveHeadPage(abFreeMemory, apArg1);
    }
    --abFreeMemory->m38;
}
}   // namespace ns_BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_ClearFront

// @f4 0x1400edc10
namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_ClearFront {
// BSFixedString_dtor is a one-instruction thunk to BSStringPool_Entry_Release in the executable.
extern "C" void BSFixedString_dtor(void* item);
extern "C" void BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_RemoveHeadPage(void* self, bool flag);

// A fixed-size window of eight-byte entries with a move-on helper.
struct Owner {
    uint64_t unk00;   // 0x00
    uint8_t* data;    // 0x08
    uint64_t unk10;   // 0x10
    uint64_t unk18;   // 0x18
    uint64_t unk20;   // 0x20
    uint64_t unk28;   // 0x28
    uint8_t* cursor;  // 0x30
    uint32_t count;   // 0x38
};

void BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_ClearFront(Owner* self, bool flag)
{
    BSFixedString_dtor(self->cursor);
    self->cursor += 8;
    if (self->cursor >= self->data + 0x30)
        BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_RemoveHeadPage(self, flag);
    --self->count;
}
}   // namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_ClearFront

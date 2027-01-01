// Functions of bspathfinding/BSPathManager in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <windows.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include <new>
#include "shared/BlockPool.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/NodeQueue.h"
#include "shared/PoolBlock.h"
#include "shared/QueueNode.h"
#include "shared/RefCounted.h"
#include "shared/ScatterEntry.h"
#include "shared/TableEntry.h"
#include "shared/ScatterTable.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "types/PathingTaskData.h"
#include "shared/BSEventFlag.h"
#include "types/PathManagerMessage.h"
#include "layout/NiPointer_NiAVObject.h"
#include "BSTArray.inl"
#include "BSTSmartPointer.h"
#include "BSTScatterTable.h"
#include "BSTHashMap.h"

class BSPathingRequest;

// @f4 0x1424a6aa0  bspathfinding/BSPathManager.cpp:900
namespace ns_PathManagerMessage_ctor {
struct PathManagerMessage;

struct PathManagerMessage
{
    PathingTaskData* spTaskData; // +0x0
    int msgType; // +0x8
};



extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* PathingTaskData_dtor(void*);

void* PathManagerMessage_ctor(PathManagerMessage* apArg1)
{
    apArg1->spTaskData = 0;
    (&apArg1->msgType)[0] = -1;
    void* value5 = apArg1->spTaskData;
    if (apArg1->spTaskData != 0)
    {
        PathingTaskData* value = apArg1->spTaskData;
        apArg1->spTaskData = 0;
        if (_InterlockedDecrement((long*)&value->uiRefCount) == 0)
        {
            PathingTaskData_dtor(value);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        }
        value5 = value;
    }
    return apArg1;
}
}   // namespace ns_PathManagerMessage_ctor

// @f4 0x1424a6b70  bspathfinding/BSPathManager.cpp:925
namespace ns_PathManagerMessage_operator_assign {
void BSTSmartPointer_operator_assign_PathingTaskData_BSTSmartPointerIntrusiveRefCount_BSPathManager(void*, void*);

void* PathManagerMessage_operator_assign(PathManagerMessage* apArg1, PathManagerMessage* aMsg)
{
    BSTSmartPointer_operator_assign_PathingTaskData_BSTSmartPointerIntrusiveRefCount_BSPathManager(apArg1, aMsg);
    int32_t value = aMsg->msgType;
    apArg1->msgType = value;
    return apArg1;
}
}   // namespace ns_PathManagerMessage_operator_assign

// @f4 0x1424a6cd0  bspathfinding/BSPathManager.cpp:949
namespace ns_PathManagerImpl_dtor {

struct Message {
    void* unk00;
    uint8_t unk08[8];
};

struct TaskQueue {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern uint8_t BSTMessageQueue_NiPointer_NiAVObject_vftable[];

struct BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256 {
    void* vtable;
    uint8_t unk008[0x2c78];
    void* pLLQueue;
    uint8_t unk2c88[0x78];

    void Destroy()
    {
        pLLQueue = 0;
        vtable = BSTMessageQueue_NiPointer_NiAVObject_vftable;
    }
};

struct PathManagerImpl {
    void* vtable;
    uint8_t unk08[0x58];
    HANDLE Server_HaveWork;
    HANDLE Server_WorkComplete;
    uint8_t unk70[0x10];
    TaskQueue TaskletsCompleteQueue;
    uint8_t unk98[0x68];
    BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256 PathsToDraw;
    BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256 PathsToRemove;
    uint8_t unk5b00[0x10];
    ScatterTable unk5b10;
};

extern uint8_t PathManagerServer_vftable[];

void BSTSmartPointerIntrusiveRefCount_PathingTaskData_Release(void*);

extern "C" {
void BSTScatterTableBase_dtor_PathingTaskData(void* table);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
void BSThread_dtor(PathManagerImpl* object);
}

// src: PC_PDB_2019 0x1424a6cd0
void PathManagerImpl_dtor(PathManagerImpl* object)
{
    BSTScatterTableBase_dtor_PathingTaskData(&object->unk5b10);

    object->PathsToRemove.Destroy();
    object->PathsToDraw.Destroy();

    TaskQueue* queue = &object->TaskletsCompleteQueue;

    Message* message = (Message*)queue->allocator.data;
    if (message != 0) {
        uint32_t count = queue->base.size;
        for (uint32_t i = 0; i != count; ++i) {
            BSTSmartPointerIntrusiveRefCount_PathingTaskData_Release(message->unk00);
            ++message;
        }
        queue->allocator.Deallocate();
        queue->base.size = 0;
    }
    BSTArrayBase_dtor(&queue->base);
    BSTArrayHeapAllocator_dtor(&queue->allocator);

    object->vtable = PathManagerServer_vftable;
    CloseHandle(object->Server_WorkComplete);
    CloseHandle(object->Server_HaveWork);
    BSThread_dtor(object);
}
}   // namespace ns_PathManagerImpl_dtor

// @f4 0x1424a6db0  bspathfinding/BSPathManager.cpp:954
namespace ns_PathManagerImpl_Initialize {
// The dedicated pathing-server thread.  src: reasoned name
struct PathManagerImpl {
    char pad00[0x68];
    void* Server_WorkComplete;   // +0x68
    char pad70[0x04];
    uint8_t Server_bOpen;      // +0x74
    char pad75[0x23];
    void* pending98;      // +0x98
    char padA0[0x08];
    uint32_t iCurrentTaskCount;     // +0xa8
    uint8_t bCancelPaths;      // +0xac
    char padAD[0x0b];
    uint32_t uiRequestPauseCount;     // +0xb8
    bool Initialize();
};

void BSThread_Initialize(PathManagerImpl* self, int stackSize, const char* name);
void BSThread_SetThreadPriority(PathManagerImpl* self, int priority);

extern "C" __declspec(dllimport) int __stdcall ResetEvent(void* handle);

// Starts the pathing server thread and resets its work state.  src: PDB 1.10.155 (name)
bool PathManagerImpl::Initialize()
{
    BSThread_Initialize(this, 0x10000, "Pathing Server");
    BSThread_SetThreadPriority(this, -1);

    if (!Server_bOpen) {
        ResetEvent(Server_WorkComplete);
        Server_bOpen = 1;
    }

    pending98 = 0;
    iCurrentTaskCount = 0;
    bCancelPaths = 0;
    uiRequestPauseCount = 0;
    return true;
}
}   // namespace ns_PathManagerImpl_Initialize

// @f4 0x1424a6e20  bspathfinding/BSPathManager.cpp:974
namespace ns_PathManagerImpl_Release {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObjectEx(void* handle, uint32_t milliseconds, int alertable);

struct PathManagerImpl {
    uint8_t unk00[0x60];
    void* Server_HaveWork;
    void* Server_WorkComplete;
    uint8_t unk70[4];
    uint8_t Server_bOpen;
    uint8_t Server_bShutdown;
};

extern "C" uint32_t PathManagerImpl_Release(PathManagerImpl* self)
{
    self->Server_bOpen = 0;
    SetEvent(self->Server_HaveWork);
    self->Server_bShutdown = 1;
    SetEvent(self->Server_HaveWork);
    return WaitForSingleObjectEx(self->Server_WorkComplete, 0xFFFFFFFFU, 0);
}
}   // namespace ns_PathManagerImpl_Release

// @f4 0x1424a6e70  bspathfinding/BSPathManager.cpp:1510
// src: PDB 1.10.155 name PathManagerImpl::SendMessageTo.
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
void BSTArray_PathManagerMessage_BSTArrayHeapAllocator_Add(void* sub, void* arg);
}

struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(l, 0); }
    ~AutoLock() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct LockedUpdater {
    uint8_t pad00[0x78];
    BSSpinLock TaskletsCompleteQueueLock;
    uint8_t TaskletsCompleteQueue_pBuffer[8];

    void SendMessageTo(void* arg);
};

// Acquires member spin-lock and updates subobject via BSTArray_PathManagerMessage_BSTArrayHeapAllocator_Add.
void LockedUpdater::SendMessageTo(void* arg) {
    AutoLock guard(&TaskletsCompleteQueueLock);
    BSTArray_PathManagerMessage_BSTArrayHeapAllocator_Add(TaskletsCompleteQueue_pBuffer, arg);
}

// @f4 0x1424ab070  bscore/BSTScatterTable.h:1666
class BSPathingRequest;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPathingRequest*, BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSPathingRequest*, BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x1424ab0f0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_PathManagerMessage_BSTArrayHeapAllocator_DestructItems {
void BSTSmartPointerIntrusiveRefCount_PathingTaskData_Release(void* object);

struct PathManagerMessage
{
    void* spTaskData;
    void* unk08;
};

struct BSTArray_PathManagerMessage
{
    PathManagerMessage* pBuffer;
};

void BSTArray_PathManagerMessage_BSTArrayHeapAllocator_DestructItems(BSTArray_PathManagerMessage* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    PathManagerMessage* ploc = &owner->pBuffer[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        BSTSmartPointerIntrusiveRefCount_PathingTaskData_Release(ploc->spTaskData);
        ++ploc;
    }
}
}   // namespace ns_BSTArray_PathManagerMessage_BSTArrayHeapAllocator_DestructItems

// @f4 0x1424ab1c0  bscore/BSTScatterTable.h:301
class BSPathingRequest;
template const BSTDefaultScatterTable<BSPathingRequest*, BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>>::TableEntry* BSTDefaultScatterTable<BSPathingRequest*, BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>>::TableKernel::GetAt(const BSTDefaultScatterTable<BSPathingRequest*, BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>>::TableEntry*, unsigned int, BSPathingRequest* const&) const;

// @f4 0x1424ab220  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_PathingTaskData {
struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint64_t m_next;
    HashEntry* pTerminator;
    uint64_t field_18;
    HashEntry* pTable;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_operator_assign_PathingTaskData_BSTSmartPointerIntrusiveRefCount_BSPathManager(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_PathingTaskData(BSTScatterTableBase* table, uint64_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry* found = 0;
    if (table->pTable) {
        HashEntry* entry = &table->pTable[hash & (table->uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->pTerminator);
        }
    }

    bool result = found != 0;
    if (result)
        BSTSmartPointer_operator_assign_PathingTaskData_BSTSmartPointerIntrusiveRefCount_BSPathManager(aValue, &found->value);
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_PathingTaskData

// @f4 0x1424ab2e0  bscore/BSTScatterTable.h:236
class BSPathingRequest;
template BSTDefaultScatterTable<BSPathingRequest*, BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>>::TableEntry* BSTDefaultScatterTable<BSPathingRequest*, BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>>::TableKernel::GetNewEntry(BSTDefaultScatterTable<BSPathingRequest*, BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>>::TableEntry*);

// @f4 0x1424ab340  bspathfinding/BSPathManager.cpp:283
// 198 B: spin-locked pop of a refcounted linked-list head with deferred release,
// guarded unlock (mfence + xchg 0), returning whether a head existed.
struct Node {
    volatile long uiRefCount;
    unsigned char pad[0x1C];
    Node* pNext;
};

struct S {
    unsigned char pad[0x50];
    Node* pHead;
    void* ppTail;
    unsigned char pad60[0x10];
    volatile long QueueProtect;
};

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

extern void BSTSmartPointer_operator_assign_PathingTaskData_BSTSmartPointerIntrusiveRefCount_BSPathManager_2(void* a, Node* b);

// src: reasoned name (spin-locked head pop with deferred release)
bool PathManagerServer_GetNextTask(S* self, void* arspTask)
{
    unsigned spins = 0;
    if (_InterlockedCompareExchange(&self->QueueProtect, 1, 0) != 0) {
        do {
            if (spins < 10000u) {
                spins++;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } while (_InterlockedCompareExchange(&self->QueueProtect, 1, 0) != 0);
    }
    _mm_mfence();
    Node* head = self->pHead;
    bool bresult = head != 0;
    BSTSmartPointer_operator_assign_PathingTaskData_BSTSmartPointerIntrusiveRefCount_BSPathManager_2(arspTask, head);
    if (bresult) {
        _InterlockedDecrement(&head->uiRefCount);
        Node* next = head->pNext;
        if (next != 0)
            self->pHead = next;
        else {
            self->pHead = 0;
            self->ppTail = &self->pHead;
        }
    }
    if (&self->QueueProtect != 0) {
        _mm_mfence();
        _InterlockedExchange(&self->QueueProtect, 0);
    }
    return bresult;
}

// @f4 0x1424ab460  bscore/BSTScatterTable.h:1634
class BSPathingRequest;
template unsigned int BSTScatterTableDefaultHashPolicy<BSPathingRequest*>::Hash(BSPathingRequest* const&) const;

// @f4 0x1424ab4f0  bscore/BSTArray.inl:1478
// src: PDB 1.10.155 name BSTArray::MoveItems; description (ours): chooses inline or heap data using the storage flag, then moves the requested elements.
void BSTArray_BSActorPathingMessage_BSTSmallArrayHeapAllocator_MoveItems(uint8_t* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x20)->MoveItems(items, aiDestIndex, aiSrcIndex, aiCount, 0x18);
}

// @f4 0x1424ab530  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_512_0_Next {
struct BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_512_0 {
    void* QueueA[0x200];
    volatile long uiQueueStart;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long uiQueueFetched;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long uiQueueEnd;

    void* BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_512_0_Next();
};

// Pops the next item from a lock-free ring buffer and advances the read tail.
// src: reasoned name
void* BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_512_0::BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_512_0_Next() {
    for (;;) {
        unsigned int i = uiQueueStart;
        if (i == uiQueueEnd) {
            return nullptr;
        }
        if (_InterlockedCompareExchange(&uiQueueStart, i + 1, i) == i) {
            void* pelement = QueueA[i & 0x1ff];
            QueueA[i & 0x1ff] = nullptr;
            unsigned int j = uiQueueFetched;
            if (!QueueA[uiQueueFetched & 0x1ff]) {
                do {
                    if (uiQueueFetched == uiQueueStart) {
                        break;
                    }
                    if (_InterlockedCompareExchange(&uiQueueFetched, j + 1, j) != j) {
                        break;
                    }
                    j = uiQueueFetched;
                } while (!QueueA[uiQueueFetched & 0x1ff]);
            }
            return pelement;
        }
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_512_0_Next

// @f4 0x1424ab5f0  bscore/BSTScatterTable.h:148
class BSPathingRequest;
template void BSTDefaultScatterTable<BSPathingRequest*, BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>>::TableKernel::NoOpFunctor(BSPathingRequest* const&, const BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>&);

// @f4 0x1424ab600  bspathfinding/BSPathManager.cpp:346
namespace ns_PathManagerServer_OpenAttach {
struct PathManagerServer { char pad00[0x68]; BSEventFlag WorkComplete; char pad70[0x4]; bool bOpen; };   // the members used here

void PathManagerServer_OpenAttach(PathManagerServer* object) {
  PathManagerServer* bytes = object;
  if (bytes->bOpen == 0) {
    HANDLE event = *reinterpret_cast<HANDLE *>(&bytes->WorkComplete);
    ResetEvent(event);
    bytes->bOpen = true;
  }
}
}   // namespace ns_PathManagerServer_OpenAttach

// @f4 0x1424ab650  bssystem/BSTMessageQueue.h:298
namespace ns_BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_Pop {
void BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_TryPop();

void BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_Pop(void)
{
    BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_TryPop();
    return;
}
}   // namespace ns_BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_Pop

// @f4 0x1424ab660  bspathfinding/BSPathManager.cpp:322
namespace ns_PathManagerServer_ProcessTask {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 (BSNonReentrantSpinLock: one lock word; spins with Sleep(0), then Sleep(1) after 10000 tries)
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        unsigned int uiSpinCount = 0;
        while (_InterlockedCompareExchange(&iLock, 1, 0) != 0)
        {
            if (uiSpinCount < 10000)
            {
                ++uiSpinCount;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&iLock, 0);
    }

    volatile long iLock;
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    void IncRef() { _InterlockedIncrement(&iRefCount); }

    volatile long iRefCount;   // 00
};

// src: PC_PDB_2019 (PathingTaskData, reduced to the members used here)
class PathingTaskData : public BSIntrusiveRefCounted
{
public:
    void Process();

    char unk04[0x1c];
    PathingTaskData* pNextTask;   // 20: link in the server's task queue
    char unk28[0x43];
    bool bRequeue;                // 6b: the task wants to run again
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }

    T* pPtr;   // 00
};

namespace {

// src: PC_PDB_2019 (PathManagerServer, BSPathManager.cpp; reduced to the task queue)
class PathManagerServer
{
public:
    void ProcessTask(const BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>& aspTask);

    void* unk00[11];
    PathingTaskData** ppTaskQueueTail;   // 58
    void* unk60[2];
    BSNonReentrantSpinLock kTaskQueueLock;   // 70
};

// src: PC_PDB_2019 0x1424ab660
// Runs a task; a task that asks to run again is appended to the queue, which keeps a reference to it.
void PathManagerServer::ProcessTask(const BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>& aspTask)
{
    aspTask->Process();
    if (aspTask->bRequeue) {
        BSNonReentrantSpinLock* pLock = &kTaskQueueLock;
        pLock->Lock();
        aspTask->IncRef();
        aspTask->pNextTask = 0;
        aspTask->bRequeue = false;
        *ppTaskQueueTail = aspTask.get();
        ppTaskQueueTail = &aspTask->pNextTask;
        if (pLock)
            pLock->Unlock();
    }
}

}   // namespace
}   // namespace ns_PathManagerServer_ProcessTask

// @f4 0x1424ab740  bssystem/BSTMessageQueue.h:270
namespace ns_BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_Push {
void BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_TryPush();

void BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_Push(void)
{
    BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_TryPush();
    return;
}
}   // namespace ns_BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_Push

// @f4 0x1424ab750  bscore/BSTArray.inl:367
namespace ns_BSTArray_BSPathingNode_BSScrapArrayAllocator_QAllocSize {
struct BSTArray_BSPathingNode_BSScrapArrayAllocator
{
    uint8_t unk00[0x10];
    uint32_t uiAllocSize; // 0x10
};

// Returns the 32-bit field at offset 0x10.
uint32_t BSTArray_BSPathingNode_BSScrapArrayAllocator_QAllocSize(const BSTArray_BSPathingNode_BSScrapArrayAllocator* object)
{
    return object->uiAllocSize;
}
}   // namespace ns_BSTArray_BSPathingNode_BSScrapArrayAllocator_QAllocSize

// @f4 0x1424ab760  bspathfinding/BSPathManager.cpp:229
struct UnkObject {
    uint64_t unk00;
    uint64_t spRequest;
    uint64_t spSolution;
    uint64_t pPathBuilder;
    uint64_t pNext;
    uint64_t RayCastLock;
    uint64_t RayCastRequests_pBuffer;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t RayCastPaths_pBuffer;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t spMessageQueue;
    uint32_t unk68;
    uint8_t bAttachFailed;
};

unsigned int PathingTaskData_QAttachFailed(UnkObject* self) {
    return self->bAttachFailed;
}

// @f4 0x1424ab770  bscore/bsthashmap.h:216
class BSPathingRequest;
template bool BSTHashMap<BSPathingRequest*, BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>>::MapBase::QContainsKey(BSPathingRequest* const&) const;

// @f4 0x1424ab780  bscore/BSTScatterTable.h:360
class BSPathingRequest;
template bool BSTDefaultScatterTable<BSPathingRequest*, BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>>::TableKernel::QContainsKey(const BSTDefaultScatterTable<BSPathingRequest*, BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>>::TableEntry*, unsigned int, BSPathingRequest* const&) const;

// @f4 0x1424ab7f0  bscore/BSTScatterTable.h:1138
class BSPathingRequest;
template bool BSTDefaultScatterTable<BSPathingRequest*, BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>>::TableBase::QContainsKeyImpl(BSPathingRequest* const&) const;

// @f4 0x1424aba10  bscore/BSTScatterTable.h:916
class BSPathingRequest;
template void BSTDefaultScatterTable<BSPathingRequest*, BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>>::TableBase::Rehash();

// @f4 0x1424abb20  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_PathingTaskData_Release {
class MemoryManager;

struct PathingTaskData {
    volatile long uiRefCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void PathingTaskData_dtor(PathingTaskData* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage(PathingTaskData* apPtr)
{
    if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0) {
        PathingTaskData_dtor(apPtr);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_PathingTaskData_Release

// @f4 0x1424abb70  bscore/BSTArray.inl:1040
// BSTSmallArrayHeapAllocatorCore::<unnamed_type_Buffer>  // src: PDB 1.10.155
union SmallArrayBuffer {
    unsigned char InternalA[8];
    void* pExternal;
};

// BSTSmallArrayHeapAllocatorCore  // src: PDB 1.10.155
struct SmallArrayCore {
    uint32_t uiUsingInternalBuffer;
    SmallArrayBuffer Buffer;
};

// BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<24>>  // src: PDB 1.10.155
struct BSTArray_BSActorPathingMessage {
    SmallArrayCore Core;
    char pad[0x10];
    BSTArrayBase Base;
};

extern "C" {
// BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<24>>::DestructItems  // src: PDB 1.10.155
void BSTArray_DestructItems_BSActorPathingMessage(BSTArray_BSActorPathingMessage* pThis, uint32_t aiIndex, uint32_t aiHowMany);
}

// BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<24>>::Remove  // src: PDB 1.10.155
void BSTArray_BSActorPathingMessage_BSTSmallArrayHeapAllocator_24_Remove(BSTArray_BSActorPathingMessage* pThis, uint32_t aiIndex, uint32_t aiHowMany) {
    uint32_t iSize = pThis->Base.size;
    if (aiHowMany == iSize) {
        void* pBuffer;
        if (pThis->Core.uiUsingInternalBuffer & 0x80000000)
            pBuffer = (void*)&pThis->Core.Buffer;
        else
            pBuffer = pThis->Core.Buffer.pExternal;

        if (pBuffer != nullptr) {
            BSTArray_DestructItems_BSActorPathingMessage(pThis, 0, iSize);
            pThis->Base.size = 0;
        }
    } else {
        BSTArray_DestructItems_BSActorPathingMessage(pThis, aiIndex, aiHowMany);
        uint32_t count = pThis->Base.size - aiIndex - aiHowMany;
        unsigned __int64 pExternal;
        if (pThis->Core.uiUsingInternalBuffer & 0x80000000)
            pExternal = reinterpret_cast<unsigned __int64>(&pThis->Core.Buffer);
        else
            pExternal = reinterpret_cast<unsigned __int64>(pThis->Core.Buffer.pExternal);

        pThis->Base.MoveItems(reinterpret_cast<void*>(pExternal), aiIndex, aiIndex + aiHowMany, count, 0x18u);
        pThis->Base.size -= aiHowMany;
    }
}

// @f4 0x1424abc20  bscore/bsthashmap.h:238
class BSPathingRequest;
template bool BSTHashMap<BSPathingRequest*, BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>>::MapBase::Remove(BSPathingRequest* const&);

// @f4 0x1424abc70  bscore/BSTScatterTable.h:691
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_PathingTaskData(void* self, void* a, void* b, void* c, void* scratch);
class BSPathingRequest;
template bool BSTDefaultScatterTable<BSPathingRequest*, BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>>::TableKernel::Remove(BSTDefaultScatterTable<BSPathingRequest*, BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>>::TableEntry*, unsigned int, BSPathingRequest* const&);

// @f4 0x1424abc90  bscore/BSTObjectArena.h:105
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_PathingTaskData(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->pCurrAddPos = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}

// @f4 0x1424abd10  bscore/BSTScatterTable.h:1159
class BSPathingRequest;
template bool BSTDefaultScatterTable<BSPathingRequest*, BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>>::TableBase::RemoveImpl(BSPathingRequest* const&);

// @f4 0x1424abd60  bscore/BSTObjectArena.h:72
void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_Reserve_PathingTaskData(BlockPool* pool)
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

// @f4 0x1424abdf0  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSPathingNode_BSScrapArrayAllocator_SetAllocSize {
struct BSPathingNode {
    uint64_t f[9];   // size 0x48
};
}   // namespace ns_BSTArray_BSPathingNode_BSScrapArrayAllocator_SetAllocSize
template bool BSTArray<ns_BSTArray_BSPathingNode_BSScrapArrayAllocator_SetAllocSize::BSPathingNode, BSScrapArrayAllocator>::SetAllocSize(unsigned int);

// @f4 0x1424abe40  bscore/BSTScatterTable.h:370
class BSPathingRequest;
template bool BSTDefaultScatterTable<BSPathingRequest*, BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>>::TableKernel::SetAt(BSTDefaultScatterTable<BSPathingRequest*, BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>>::TableEntry*, unsigned int, BSTDefaultScatterTable<BSPathingRequest*, BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>>::TableEntry*);

// @f4 0x1424abf90  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableBase_Rehash_PathingTaskData(HashMap* map);
class BSPathingRequest;
template bool BSTDefaultScatterTable<BSPathingRequest*, BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>>::TableBase::SetAtImpl(BSPathingRequest* const&, const BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>&);

// @f4 0x1424ac020  bspathfinding/BSPathManager.cpp:232
// A reference-counted object released with a one-shot flag.  src: reasoned name
struct IPathBuilder {
    virtual ~IPathBuilder();
};

// The owner of one such object.  src: reasoned name
struct RefOwner {
    char pad00[0x18];
    IPathBuilder* pPathBuilder;  // +0x18
};

// Replaces the owner's object, releasing the old one.  src: reasoned name
void PathingTaskData_SetPathBuilder(RefOwner* self, IPathBuilder* apPathBuilder)
{
    IPathBuilder* old = self->pPathBuilder;
    if (old != NULL)
        delete old;

    self->pPathBuilder = apPathBuilder;
}

// @f4 0x1424ac080  bspathfinding/BSPathManager.h:176
struct BSPathManager;

struct BSPathManager
{
	char pad00[0x8];
	unsigned __int64 UpdateTimer_iStartTime;
	unsigned __int64 UpdateTimer_iTargetTime;
    void SetUpdateTime(float afTime);
};

extern float BSPrecisionTimer_fFrequencyMS;
unsigned __int64 BSPrecisionTimer_GetTimer();

void BSPathManager::SetUpdateTime(float afTime)
{
	unsigned __int64 timer = BSPrecisionTimer_GetTimer();
	unsigned __int64 v0 = timer;
	UpdateTimer_iStartTime = v0;
	unsigned __int64 v1 = (__int64)(BSPrecisionTimer_fFrequencyMS * afTime);
	float v2 = BSPrecisionTimer_fFrequencyMS * afTime;
	UpdateTimer_iTargetTime = v1;
}

// @f4 0x1424ac100  bspathfinding/BSPathManager.cpp:440
struct Task
{
    uint8_t unknown000[0x60];
    void* HaveWork;
    void* WorkComplete;
    uint8_t unknown070[5];
    uint8_t bShutdown;
};

void PathManagerServer_Shutdown(Task* task)
{
    task->bShutdown = 1;
    SetEvent(task->HaveWork);
    WaitForSingleObjectEx(task->WorkComplete, (uint32_t)-1, FALSE);
}

// @f4 0x1424ac420  bssystem/BSTMessageQueue.h:279
namespace ns_BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_TryPop {
struct BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256;
struct Object2;
struct Object3;
struct NiPointer_NiAVObject;
struct NiRefObject;
struct NiAVObject;

struct BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256
{
    uint8_t pad0[0x2c80];
    Object2* pLLQueue;
};

struct Object2
{
    uint8_t pad0[0x800];
    unsigned char m800;
    uint8_t pad801[0x11ff];
    unsigned char m1a00;
};

struct Object3
{
    NiAVObject* m_pObject;
};

struct NiPointer_NiAVObject
{
    NiRefObject* m_pObject;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount;
};

struct NiAVObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount;
};

void BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_512_0_Add(void*, NiPointer_NiAVObject*);
NiPointer_NiAVObject* BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_512_0_Next(void*, void*);

bool BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_TryPop(BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256* apArg1, Object3* aMessage)
{
    NiPointer_NiAVObject* pmessage;
    if (apArg1->pLLQueue != 0)
    {
        pmessage = BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_512_0_Next((uint8_t*)apArg1->pLLQueue + 0x800, aMessage);
    }
    else
    {
        pmessage = 0;
    }
    bool bresult = pmessage != 0;
    if (bresult)
    {
        NiAVObject* oldValue = aMessage->m_pObject;
        NiRefObject* newValue = pmessage->m_pObject;
        int refCount = -1;
        if (oldValue != (NiAVObject*)newValue)
        {
            if (newValue != 0)
            {
                _InterlockedIncrement((long*)&newValue->m_uiRefCount);
            }
            aMessage->m_pObject = (NiAVObject *)(newValue);
            if (oldValue != 0)
            {
                int result = _InterlockedExchangeAdd((long*)&oldValue->m_uiRefCount, refCount);
                if (result - 1 == 0)
                {
                    oldValue->DeleteThis();
                }
            }
        }
        if (pmessage->m_pObject != 0)
        {
            NiRefObject* value9 = pmessage->m_pObject;
            long count0 = _InterlockedDecrement((long*)&pmessage->m_pObject->m_uiRefCount);
            if (count0 == 0)
            {
                value9->DeleteThis();
            }
        }
        BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_512_0_Add((uint8_t*)apArg1->pLLQueue + 0x1a00, pmessage);
    }
    return bresult;
}
}   // namespace ns_BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_TryPop

// @f4 0x1424ac4e0  bssystem/BSTMessageQueue.h:253
namespace ns_BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_TryPush {
extern "C" layout::NiPointer_NiAVObject* BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_512_0_Next(void* self);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_512_0_Add(void* self, void* ptr);

struct BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256 {
    uint8_t unk00[0x2c80];
    void* pLLQueue;
};

extern "C" bool BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_TryPush(BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256* self, layout::NiPointer_NiAVObject* aMessage)
{
    layout::NiPointer_NiAVObject* rax = BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_512_0_Next(reinterpret_cast<uint8_t*>(self->pLLQueue) + 0x1a00);
    layout::NiPointer_NiAVObject* rdx = rax;
    bool bresult = (rax != nullptr);
    if (bresult) {
        if (rax != nullptr) {
            void* val = aMessage->m_pObject;
            rdx->m_pObject = reinterpret_cast<NiAVObject*>(val);
            void* val2 = aMessage->m_pObject;
            if (val2 != nullptr) {
                _InterlockedIncrement(&reinterpret_cast<RefCounted*>(val2)->refCount);
            }
            rdx->m_pObject = reinterpret_cast<NiAVObject*>(val2);
        } else {
            rdx = nullptr;
        }
        BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_512_0_Add(reinterpret_cast<uint8_t*>(self->pLLQueue) + 0x800, rdx);
    }
    return bresult;
}
}   // namespace ns_BSTCommonStaticMessageQueue_NiPointer_NiAVObject_256_TryPush

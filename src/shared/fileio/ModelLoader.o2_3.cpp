// Functions of shared/fileio/ModelLoader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1400f0110
namespace ns_BSResource_Streamer_PopMatchingEntry_ModelLoader_2 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest** ppSlot;
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct CArgs {
    uint64_t data[2];
};

} // namespace BSResource

extern "C" {
void __fastcall BSResource_Streamer_ConsumeToSchedule_ModelLoader_2(void* streamer, BSResource::StreamRequest** appDeadHead);
BSResource::StreamRequest* __fastcall BSResource_Streamer_TableFind_ModelLoader_2(void* streamer, const BSResource::Entry* entry);
BSResource::Entry* __fastcall BSResource_Streamer_AcquireEntry_ModelLoader_2(void* streamer, BSResource::StreamRequest* req, BSResource::CArgs* dst);
BSResource::StreamRequest* __fastcall BSTIntrusiveRBTree_Iterate_ModelLoader_2(BSResource::StreamRequest* node);
void __fastcall BSTIntrusiveRBTree_Remove_ModelLoader_2(BSResource::StreamRequest* node);
void __fastcall BSResource_Streamer_ReleaseRequestList_ModelLoader_2(void* streamer, BSResource::StreamRequest*& arpDeadHead);
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x11400];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopMatchingEntry(const Entry* apEntry, CArgs& arArgs);
};

// Pops a matching stream request for the given entry from the streamer queue.
// src: PC_PDB_2019 0x1400f0110
Entry* Streamer::PopMatchingEntry(const Entry* apEntry, CArgs& arArgs) {
    Entry* pResult = 0;
    StreamRequest* pDeadHead = 0;
    BSResource_Streamer_ConsumeToSchedule_ModelLoader_2(this, &pDeadHead);
    {
        AutoLightLock guard(kLock);
        StreamRequest* pReq = BSResource_Streamer_TableFind_ModelLoader_2(this, apEntry);
        if (pReq) {
            pResult = BSResource_Streamer_AcquireEntry_ModelLoader_2(this, pReq, &arArgs);
            if (pReq == pBestNode) {
                pBestNode = BSTIntrusiveRBTree_Iterate_ModelLoader_2(pReq);
            }
            BSTIntrusiveRBTree_Remove_ModelLoader_2(pReq);
            StreamRequest** ppSlot = pReq->ppSlot;
            *ppSlot = pSentinel;
            StreamRequest* pOld = pDeadHead;
            pReq->ppSlot = 0;
            --uiActiveCount;
            pDeadHead = pReq;
            pReq->pNextDead = pOld;
        }
    }
    BSResource_Streamer_ReleaseRequestList_ModelLoader_2(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopMatchingEntry_ModelLoader_2

// @f4 0x1400f0230
namespace ns_BSResource_Streamer_PopMatchingEntry_ModelLoader_3 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest** ppSlot;
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct CArgs {
    uint64_t data[2];
};

} // namespace BSResource

extern "C" {
void __fastcall BSResource_Streamer_ConsumeToSchedule_ModelLoader_3(void* streamer, BSResource::StreamRequest** appDeadHead);
BSResource::StreamRequest* __fastcall BSResource_Streamer_TableFind_ModelLoader_3(void* streamer, const BSResource::Entry* entry);
BSResource::Entry* __fastcall BSResource_Streamer_AcquireEntry_ModelLoader_3(void* streamer, BSResource::StreamRequest* req, BSResource::CArgs* dst);
BSResource::StreamRequest* __fastcall BSTIntrusiveRBTree_Iterate_ModelLoader_3(BSResource::StreamRequest* node);
void __fastcall BSTIntrusiveRBTree_Remove_ModelLoader_3(BSResource::StreamRequest* node);
void __fastcall BSResource_Streamer_ReleaseRequestList_ModelLoader_3(void* streamer, BSResource::StreamRequest*& arpDeadHead);
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x22400];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopMatchingEntry(const Entry* apEntry, CArgs& arArgs);
};

// Pops a matching stream request for the given entry from the streamer queue.
// src: PC_PDB_2019 0x1400f0230
Entry* Streamer::PopMatchingEntry(const Entry* apEntry, CArgs& arArgs) {
    Entry* pResult = 0;
    StreamRequest* pDeadHead = 0;
    BSResource_Streamer_ConsumeToSchedule_ModelLoader_3(this, &pDeadHead);
    {
        AutoLightLock guard(kLock);
        StreamRequest* pReq = BSResource_Streamer_TableFind_ModelLoader_3(this, apEntry);
        if (pReq) {
            pResult = BSResource_Streamer_AcquireEntry_ModelLoader_3(this, pReq, &arArgs);
            if (pReq == pBestNode) {
                pBestNode = BSTIntrusiveRBTree_Iterate_ModelLoader_3(pReq);
            }
            BSTIntrusiveRBTree_Remove_ModelLoader_3(pReq);
            StreamRequest** ppSlot = pReq->ppSlot;
            *ppSlot = pSentinel;
            StreamRequest* pOld = pDeadHead;
            pReq->ppSlot = 0;
            --uiActiveCount;
            pDeadHead = pReq;
            pReq->pNextDead = pOld;
        }
    }
    BSResource_Streamer_ReleaseRequestList_ModelLoader_3(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopMatchingEntry_ModelLoader_3

// @f4 0x1400f0350
namespace ns_AttachDistant3DTask_PostProcess {
class DispatchInterface_83 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t TESObjectREFR_Get3D_void(uint64_t);
uint64_t TESObjectREFR_Set3DSimple(uint64_t, uint64_t, uint8_t);
uint64_t TES_AttachModel(uint64_t, uint64_t, uint64_t, uint32_t, uint8_t, uint64_t);
uint64_t TESObjectREFR_SetHasTemp3D(uint64_t, uint8_t);

extern uint64_t tes_2;

void AttachDistant3DTask_PostProcess(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    if (!(value1 == 0)) {
        const uint64_t callResult1 = TESObjectREFR_Get3D_void(value1);
        if (!(callResult1 != 0)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
            TESObjectREFR_Set3DSimple(value4, value3, 1);
            const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
            const uint64_t value7 = tes_2;
            const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value6 + 0xb8);
            TES_AttachModel(value7, value6, value8, 0, 0, 0);
            const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
            TESObjectREFR_SetHasTemp3D(value10, 1);
            return;
        }
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
        if (!(value3 == 0)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x48) = 0;
            const uint32_t atomicValue5 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value3 + 0x8)->fetch_sub(1) - 1);
            if (!(atomicValue5 != 0)) {
                const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value3);
                reinterpret_cast<DispatchInterface_83*>(value3)->Invoke();
                return;
            }
            return;
        }
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
    if (!(value2 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x48) = 0;
        const uint32_t atomicValue4 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue4 != 0)) {
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value2);
            reinterpret_cast<DispatchInterface_83*>(value2)->Invoke();
            return;
        }
        return;
    }
    return;
}
}   // namespace ns_AttachDistant3DTask_PostProcess

// @f4 0x1400f0440
namespace ns_BSResource_EntryQueue_Push_ModelLoader {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode* head;         // +0x08
    LinkNode** tail;        // +0x10 slot the next node is linked into
};

void BSResource_EntryQueue_Push_ModelLoader(LinkQueue* queue, LinkNode* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace ns_BSResource_EntryQueue_Push_ModelLoader

// @f4 0x1400f04e0
namespace ns_BSResource_EntryQueue_Push_ModelLoader_2 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueItem
{
    void* payload[3];
    QueueItem* next;
};

struct WorkQueue
{
    volatile long lockWord;
    QueueItem* head;
    QueueItem** tailLink;

    void Lock()
    {
        uint32_t attempts = 0;
        while (_InterlockedCompareExchange(&lockWord, 1, 0) != 0)
        {
            if (attempts < 10000)
            {
                ++attempts;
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
        _InterlockedExchange(&lockWord, 0);
    }
};

void BSResource_EntryQueue_Push_ModelLoader_2(WorkQueue* queue, QueueItem* item)
{
    if (item)
    {
        queue->Lock();
        *queue->tailLink = item;
        queue->tailLink = &item->next;
        queue->Unlock();
    }
}
}   // namespace ns_BSResource_EntryQueue_Push_ModelLoader_2

// @f4 0x1400f0580
namespace ns_BSResource_EntryQueue_Push_ModelLoader_3 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode* head;         // +0x08
    LinkNode** tail;        // +0x10 slot the next node is linked into
};

void BSResource_EntryQueue_Push_ModelLoader_3(LinkQueue* queue, LinkNode* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace ns_BSResource_EntryQueue_Push_ModelLoader_3

// @f4 0x1400f0620
namespace ns_BSResource_EntryQueue_Push_ModelLoader_4 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode* head;         // +0x08
    LinkNode** tail;        // +0x10 slot the next node is linked into
};

void BSResource_EntryQueue_Push_ModelLoader_4(LinkQueue* queue, LinkNode* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace ns_BSResource_EntryQueue_Push_ModelLoader_4

// @f4 0x1400f06c0
namespace ns_BSResource_EntryQueue_Push_ModelLoader_5 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode* head;         // +0x08
    LinkNode** tail;        // +0x10 slot the next node is linked into
};

void BSResource_EntryQueue_Push_ModelLoader_5(LinkQueue* queue, LinkNode* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace ns_BSResource_EntryQueue_Push_ModelLoader_5

// @f4 0x1400f08f0
namespace ns_BSTSingletonImplicit_MemoryLevelManager_QInstance {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSTSingletonImplicit_MemoryLevelManager_QInstance: returns a static object that is built on first use; a state word makes the first use thread-safe
// (0 not started, 1 being built, 2 done): the first caller marks it busy, the others wait until it is done.

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

class StaticObject;

void MemoryLevelManager_ctor(StaticObject* object);   // the object's constructor

extern uint32_t BSTSingletonImplicit_MemoryLevelManager_QInstance_initBarrier;       // the state of the first use
extern uint32_t BSTSingletonImplicit_MemoryLevelManager_QInstance_local_static_guard;       // guard bit of the object
extern StaticObject BSTSingletonImplicit_MemoryLevelManager_QInstance_instance;   // the object
void atexit_BSTSingletonImplicit_instance_ModelLoader();                // the object's destructor, run at exit
int atexit_atonexit(void (*function)());          // atexit

StaticObject* BSTSingletonImplicit_MemoryLevelManager_QInstance()
{
    uint32_t state = BSTSingletonImplicit_MemoryLevelManager_QInstance_initBarrier;
    if (state != 2)
    {
        state = _InterlockedCompareExchange(reinterpret_cast<long*>(&BSTSingletonImplicit_MemoryLevelManager_QInstance_initBarrier), 1, 0);
        if (state == 1)
        {
            uint32_t spinCount = 0;
            do
            {
                uint32_t milliseconds;
                if (spinCount < 10000)
                {
                    ++spinCount;
                    milliseconds = 0;
                }
                else
                {
                    milliseconds = 1;
                }
                Sleep(milliseconds);
                state = BSTSingletonImplicit_MemoryLevelManager_QInstance_initBarrier;
            } while (state == 1);
        }
    }
    if ((BSTSingletonImplicit_MemoryLevelManager_QInstance_local_static_guard & 1) == 0)
    {
        BSTSingletonImplicit_MemoryLevelManager_QInstance_local_static_guard |= 1;
        MemoryLevelManager_ctor(&BSTSingletonImplicit_MemoryLevelManager_QInstance_instance);
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_ModelLoader);
    }
    if (state == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_MemoryLevelManager_QInstance_initBarrier = 2;
    }
    return &BSTSingletonImplicit_MemoryLevelManager_QInstance_instance;
}
}   // namespace ns_BSTSingletonImplicit_MemoryLevelManager_QInstance

// @f4 0x1400f40b0
namespace ns_Scaleform_SysAllocBase_initHeapEngine {
namespace Scaleform {
class SysAllocBase
{
public:
    virtual ~SysAllocBase();
    virtual bool initHeapEngine(const void* heapDesc);
    virtual bool shutdownHeapEngine();
};

// src: PC_PDB_2019 0x1400f40b0
bool SysAllocBase::initHeapEngine(const void* heapDesc)
{
    return false;
}
}
}   // namespace ns_Scaleform_SysAllocBase_initHeapEngine

// @f4 0x1400f40c0
namespace ns_ourMemalign {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Allocate(void*, void*, int, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void ourMemalign_u_int_u_int64(int apArg1, void* apArg2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Allocate(MemoryManager_Instance_cbuffer, apArg2, apArg1, 1);
}
}   // namespace ns_ourMemalign

// @f4 0x1400f4110
namespace ns_ourMemalignFree {
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

void ourMemalignFree(void* object)
{
    if (object == nullptr)
        return;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, true);
}
}   // namespace ns_ourMemalignFree

// @f4 0x1400f4160
namespace ns_Scaleform_SysAllocBase_SingletonSupport_shutdownHeapEngine {
struct FunctionTable
{
    void (*callback)(void* holder, uint64_t arg);
};

struct CallbackTarget
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t flag;
};

struct CallbackHolder
{
    FunctionTable* table;
    CallbackTarget* target;
};

bool Scaleform_SysAlloc_shutdownHeapEngine();

bool Scaleform_SysAllocBase_SingletonSupport_shutdownHeapEngine(CallbackHolder* holder)
{
    bool result = Scaleform_SysAlloc_shutdownHeapEngine();
    CallbackTarget* target = holder->target;
    if (target != nullptr)
    {
        target->flag = 0;
        FunctionTable* table = holder->table;
        table->callback(holder, 0);
        holder->target = nullptr;
    }
    return result;
}
}   // namespace ns_Scaleform_SysAllocBase_SingletonSupport_shutdownHeapEngine

// @f4 0x1400f41b0
namespace ns_Scaleform_SysAllocBase_shutdownHeapEngine {
namespace Scaleform {
class SysAllocBase
{
public:
    virtual ~SysAllocBase();
    virtual bool initHeapEngine(const void* heapDesc);
    virtual bool shutdownHeapEngine();
};

// src: PC_PDB_2019 0x1400f41b0
bool SysAllocBase::shutdownHeapEngine()
{
    return true;
}
}
}   // namespace ns_Scaleform_SysAllocBase_shutdownHeapEngine

// @f4 0x1400f41c0
namespace ns_strrchr {
extern void (*imp_strrchr)(void);

void strrchr_char_int(void)
{
    imp_strrchr();
    return;
}
}   // namespace ns_strrchr

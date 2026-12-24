// Functions of shared/fileio/TES in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <stdlib.h>
#include "BSTArray.h"

// @f4 0x14010b240
namespace ns_IOManager_PauseIfNotInIOManagerThread {
uint64_t IOManager_Pause(uint64_t);

uint8_t IOManager_PauseIfNotInIOManagerThread(uint64_t arg1)
{
    const uint32_t callResult1 = static_cast<uint32_t>(GetCurrentThreadId());
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x1420);
    if (!(callResult1 == value2)) {
        IOManager_Pause(arg1);
        return 1;
    }
    return 0;
}
}   // namespace ns_IOManager_PauseIfNotInIOManagerThread

// @f4 0x14010b270
namespace ns_BSResource_Streamer_PopMatchingEntry_TES {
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

struct BSFixedString {
    const char* pData;
    BSFixedString& operator=(const BSFixedString& rhs);
};

struct CArgs {
    uint8_t bFlag;
    BSFixedString str;
};

} // namespace BSResource

extern "C" {
void __fastcall BSResource_Streamer_ConsumeToSchedule_TES(void* streamer, BSResource::StreamRequest** appDeadHead);
BSResource::StreamRequest* __fastcall BSResource_Streamer_TableFind_TES(void* streamer, const BSResource::Entry* entry);
void* __fastcall BSFixedString_operator_assign_BSFixedString(void* dst, const void* src);
BSResource::StreamRequest* __fastcall BSTIntrusiveRBTree_Iterate_TES(BSResource::StreamRequest* node);
void __fastcall BSTIntrusiveRBTree_Remove_TES(BSResource::StreamRequest* node);
void __fastcall BSResource_Streamer_ReleaseRequestList_TES(void* streamer, BSResource::StreamRequest*& arpDeadHead);
}

inline BSResource::BSFixedString& BSResource::BSFixedString::operator=(const BSResource::BSFixedString& rhs) {
    BSFixedString_operator_assign_BSFixedString(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x20000];
    StreamRequest aRequests[1];
    uint8_t padMid[0xc03c0];
    CArgs aArgs[8192];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopMatchingEntry(const Entry* apEntry, CArgs& arArgs);
};

// Pops a matching stream request for the given entry from the streamer queue.
// src: PC_PDB_2019 0x14010b270
Entry* Streamer::PopMatchingEntry(const Entry* apEntry, CArgs& arArgs) {
    Entry* pResult = 0;
    StreamRequest* pDeadHead = 0;
    BSResource_Streamer_ConsumeToSchedule_TES(this, &pDeadHead);
    {
        AutoLightLock guard(kLock);
        StreamRequest* pReq = BSResource_Streamer_TableFind_TES(this, apEntry);
        if (pReq) {
            pResult = pReq->pEntry;
            arArgs = aArgs[static_cast<uint32_t>(pReq - aRequests)];
            pReq->pEntry = 0;
            if (pReq == pBestNode) {
                pBestNode = BSTIntrusiveRBTree_Iterate_TES(pReq);
            }
            BSTIntrusiveRBTree_Remove_TES(pReq);
            StreamRequest** ppSlot = pReq->ppSlot;
            *ppSlot = pSentinel;
            StreamRequest* pOld = pDeadHead;
            pReq->ppSlot = 0;
            --uiActiveCount;
            pDeadHead = pReq;
            pReq->pNextDead = pOld;
        }
    }
    BSResource_Streamer_ReleaseRequestList_TES(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopMatchingEntry_TES

// @f4 0x14010b3c0
namespace ns_AddCellGrassTask_PostProcess {
// Does nothing (an empty override or callback).
void AddCellGrassTask_PostProcess()
{
}
}   // namespace ns_AddCellGrassTask_PostProcess

// @f4 0x14010b3d0
namespace ns_BSResource_EntryQueue_Push_TES {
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

void BSResource_EntryQueue_Push_TES(LinkQueue* queue, LinkNode* node)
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
}   // namespace ns_BSResource_EntryQueue_Push_TES

// @f4 0x14010b470
namespace ns_BSResource_EntryQueue_Push_TES_2 {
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

void BSResource_EntryQueue_Push_TES_2(LinkQueue* queue, LinkNode* node)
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
}   // namespace ns_BSResource_EntryQueue_Push_TES_2

// @f4 0x14010b510
namespace ns_BSResource_EntryQueue_Push_TES_3 {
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

void BSResource_EntryQueue_Push_TES_3(LinkQueue* queue, LinkNode* node)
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
}   // namespace ns_BSResource_EntryQueue_Push_TES_3

// @f4 0x14010b680
namespace ns_SettingT_INIPrefSettingCollection_QCollection {
extern void* SettingT_INIPrefSettingCollection_pCollection;
void SettingT_INIPrefSettingCollection_InitCollection();

void* SettingT_INIPrefSettingCollection_QCollection()
{
    SettingT_INIPrefSettingCollection_InitCollection();
    return SettingT_INIPrefSettingCollection_pCollection;
}
}   // namespace ns_SettingT_INIPrefSettingCollection_QCollection

// @f4 0x14010b740
namespace ns_BSTSingletonImplicit_QInstance_TES {
// src: PC_PDB_2019 0x14010b740

extern uint32_t BSTSingletonImplicit_initBarrier_4;
extern uint32_t BSTSingletonImplicit_local_static_guard_5;
void atexit_BSTSingletonImplicit_instance_TES();

namespace CellAttachDetachEventSource {
struct CellAttachDetachEventSourceSingleton {
    union { volatile uint32_t m_src[2]; volatile uint64_t m_srcQ; };
    BSTArrayHeapAllocator m_allocator1;
    BSTArrayBase m_array1;
    BSTArrayHeapAllocator m_allocator2;
    BSTArrayBase m_array2;
    BSTArrayHeapAllocator m_allocator3;
    BSTArrayBase m_array3;
    uint32_t m_pad;
    uint8_t m_bRegistered;
};
}

using CellAttachDetachEventSource::CellAttachDetachEventSourceSingleton;

extern CellAttachDetachEventSourceSingleton BSTSingletonImplicit_instance_4_src;

void BSTArrayHeapAllocator_ctor(void* array);
void BSTArrayBase_ctor(void* array);


template <class T> class BSTSingletonImplicit;

template <>
class BSTSingletonImplicit<CellAttachDetachEventSourceSingleton>
{
public:
    static CellAttachDetachEventSourceSingleton& QInstance();
};

CellAttachDetachEventSourceSingleton& BSTSingletonImplicit<CellAttachDetachEventSourceSingleton>::QInstance()
{
    uint32_t state = BSTSingletonImplicit_initBarrier_4;
    if (state != 2)
    {
        state = (uint32_t)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_initBarrier_4, 1, 0);
        if (state == 1)
        {
            uint32_t spinCount = 0;
            for (;;)
            {
                if (spinCount < 10000)
                {
                    ++spinCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uint32_t observed = BSTSingletonImplicit_initBarrier_4;
                state = observed;
                if (observed != 1)
                    break;
            }
        }
    }

    if ((BSTSingletonImplicit_local_static_guard_5 & 1) == 0)
    {
        uint32_t flags = BSTSingletonImplicit_local_static_guard_5 | 1;
        BSTSingletonImplicit_instance_4_src.m_src[0] = 0;
        void* alloc1 = &BSTSingletonImplicit_instance_4_src.m_allocator1;
        BSTSingletonImplicit_local_static_guard_5 = flags;
        BSTSingletonImplicit_instance_4_src.m_src[1] = 0;
        uint64_t source = BSTSingletonImplicit_instance_4_src.m_srcQ;
        (void)source;
        BSTArrayHeapAllocator_ctor(&BSTSingletonImplicit_instance_4_src.m_allocator1);
        BSTArrayBase_ctor(&BSTSingletonImplicit_instance_4_src.m_array1);
        BSTArrayHeapAllocator_ctor(&BSTSingletonImplicit_instance_4_src.m_allocator2);
        BSTArrayBase_ctor(&BSTSingletonImplicit_instance_4_src.m_array2);
        BSTArrayHeapAllocator_ctor(&BSTSingletonImplicit_instance_4_src.m_allocator3);
        BSTArrayBase_ctor(&BSTSingletonImplicit_instance_4_src.m_array3);
        BSTSingletonImplicit_instance_4_src.m_bRegistered = 0;
        atexit(atexit_BSTSingletonImplicit_instance_TES);
    }

    CellAttachDetachEventSourceSingleton& result = BSTSingletonImplicit_instance_4_src;
    if (state == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_4 = 2;
    }
    return result;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_TES

// @f4 0x14010bd70
namespace ns_BSSystemUtility_QUserDisengaged {
struct Object;

struct Object
{
	char pad00[0xe4];
	unsigned char ue4;
};

unsigned char BSSystemUtility_GetUserSignedIn();

unsigned char BSSystemUtility_QUserDisengaged(Object* apThis)
{
	if (apThis->ue4)
	{
	unsigned char r0 = BSSystemUtility_GetUserSignedIn();
	unsigned __int64 v0 = r0;
	if (!(unsigned char)v0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_BSSystemUtility_QUserDisengaged

// @f4 0x14010bdf0
namespace ns_BSTEventSource_CellAttachDetachEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_CellAttachDetachEvent_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_CellAttachDetachEvent_RegisterSink

// @f4 0x14010bfa0
namespace ns_BSTEventSource_LoadingStatusChanged_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_LoadingStatusChanged_Event_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_LoadingStatusChanged_Event_RegisterSink

// Functions of game/ai/ProcessLists in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>
#include <string.h>
#include "BSSpinLock.h"
#include <new>

// @f4 0x140f04900
namespace ns_ProcessLists_QueueLowMovementMessage {
extern "C" uint32_t* Actor_GetActorHandle(void* arg, uint32_t* out);
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next_ProcessLists(void* queue);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5(void* arg1, void* arg2);
extern "C" void** Actor_QMovementControllerNPC(void* arg);
extern "C" void MovementControllerNPC_ProcessMessages(void* arg);

extern "C" char MovementMessageQueue_Free_QueueA_0;
extern "C" char MovementMessageQueue_Queued_QueueA_0;

// ProcessLists_QueueLowMovementMessage: 117 bytes.
extern "C" void ProcessLists_QueueLowMovementMessage(void* arg1, void* arg2)
{
    (void)arg1;
    uint32_t value;
    uint32_t* pValue = Actor_GetActorHandle(arg2, &value);
    void* ptr = BSTLocklessQueue_PtrMultiProdCons_Next_ProcessLists(&MovementMessageQueue_Free_QueueA_0);
    if (ptr != nullptr) {
        *(uint32_t*)ptr = *pValue;
        BSTLocklessQueue_PtrMultiProdCons_Add_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5(&MovementMessageQueue_Queued_QueueA_0, ptr);
        return;
    }

    void** obj = Actor_QMovementControllerNPC(arg2);
    if (*obj != nullptr) {
        MovementControllerNPC_ProcessMessages(*Actor_QMovementControllerNPC(arg2));
    }
}
}   // namespace ns_ProcessLists_QueueLowMovementMessage

// @f4 0x140f049a0
namespace ns_ProcessLists_UpdateNonHighActors {
// src: PC_PDB_2019 0x140f049a0
// ProcessLists::UpdateNonHighActors (Game/ai/ProcessLists.cpp)

extern "C" __declspec(dllimport) int __stdcall SetEvent(void* hEvent);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	uint32_t GetSize() const { return size; }
};

class Actor;
// BSPointerHandle<Actor> (the handle value)
typedef uint32_t ActorHandle;

class Calendar;
// Calendar::GetHour (not bound by name)
float Calendar_GetHour(Calendar* apCalendar);
// Calendar::pinstanceS
extern Calendar* BSTSingletonSDMBase_pinstanceS_34;

// Counter decremented and event signalled after the list updates (runtime-initialized)
extern long LowListIndex_Active;
extern void* LowListIndex_EndEvent;

class LowListIndex
{
public:
	LowListIndex(float afUnknown, float afHour, bool abSleeping, float afSecondsPassed, unsigned int auiCount);
	static void Reset();

	unsigned int uiIndex;
};

class ProcessLists
{
public:
	enum LevelFlags
	{
		LOW = 1,
		MIDDLE_LOW = 2,
		MIDDLE_HIGH = 4,
	};

	void UpdateNonHighActors(float afSecondsPassed, bool abSleeping, LevelFlags aeFlags);
	void UpdateMiddleHighList(bool abForce);
	void UpdateMiddleLowList(bool abForce);
	void LowMovementMessages();

protected:
	void DoUpdateLowList(bool abForce);

public:
	void* pSinkVtbl00;
	void* pSingleton08;
	void* pMovementSyncSema10;
	float fCrimeUpdateTimer;
	float fRemoveExcessDeadTimer;
	int iNumberHighActors;
	int iNumberFullyEnabledHighActors;
	int iCrimeNumber;
	unsigned int hStatdetect;
	bool bRunDetection;
	bool bShowDetectionStats;
	bool bProcessHigh;
	bool bProcessLow;
	bool bProcessMHigh;
	bool bProcessMLow;
	bool bProcessSche;
	bool bShowSubtitle;
	bool bUpdatingLowList;
	float fSecondsPassedNoProcess;
	BSTArray<ActorHandle, BSTArrayHeapAllocator> HighActorHandleArray;
	BSTArray<ActorHandle, BSTArrayHeapAllocator> LowActorHandleArray;
};

void ProcessLists::UpdateNonHighActors(float afSecondsPassed, bool abSleeping, LevelFlags aeFlags)
{
	LowListIndex::Reset();
	// 20.0f
	LowListIndex Indexer(20.0f, Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_34), abSleeping, afSecondsPassed, LowActorHandleArray.GetSize());
	if (aeFlags & MIDDLE_HIGH)
		UpdateMiddleHighList(false);
	if (aeFlags & MIDDLE_LOW)
		UpdateMiddleLowList(false);
	if (aeFlags & LOW)
		DoUpdateLowList(false);
	_InterlockedDecrement(&LowListIndex_Active);
	SetEvent(LowListIndex_EndEvent);
	if (aeFlags & LOW)
		LowMovementMessages();
}
}   // namespace ns_ProcessLists_UpdateNonHighActors

// @f4 0x140f04a80
namespace ns_ProcessLists_UpdateLowList {
uint64_t ProcessLists_UpdateMiddleLowList(uint64_t, uint32_t);
uint64_t ProcessLists_DoUpdateLowList(uint64_t, uint32_t);

extern volatile long LowListIndex_Active;
extern uint64_t LowListIndex_StartEvent;
extern uint64_t LowListIndex_EndEvent;

void ProcessLists_UpdateLowList(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x214);
    if (value1 == 0) {
        return;
    }
    _InterlockedIncrement(&LowListIndex_Active);
    const uint64_t value3 = LowListIndex_StartEvent;
    static_cast<uint32_t>(WaitForSingleObjectEx(reinterpret_cast<void*>(value3), static_cast<DWORD>((static_cast<uint32_t>(arg2) | 0xffffffffu)), static_cast<BOOL>(0)));
    ProcessLists_UpdateMiddleLowList(arg1, 0);
    ProcessLists_DoUpdateLowList(arg1, 0);
    _InterlockedDecrement(&LowListIndex_Active);
    const uint64_t value8 = LowListIndex_EndEvent;
    static_cast<uint32_t>(SetEvent(reinterpret_cast<void*>(value8)));
    return;
}
}   // namespace ns_ProcessLists_UpdateLowList

// @f4 0x140f04af0
namespace ns_ProcessLists_UpdateLowListHelp {
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObjectEx(void* handle, uint32_t milliseconds, int alertable);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);
extern "C" void ProcessLists_DoUpdateLowList(void* self, uint32_t flags);
extern "C" void* LowListIndex_StartEvent;
extern "C" void* LowListIndex_EndEvent;
extern "C" volatile long LowListIndex_Active;

struct Cls {
    uint8_t unk00[0x214];
    uint8_t flag214;
};

extern "C" void ProcessLists_UpdateLowListHelp(Cls* self)
{
    if (self->flag214 == 0) {
        return;
    }
    _InterlockedIncrement(&LowListIndex_Active);
    WaitForSingleObjectEx(LowListIndex_StartEvent, 0xFFFFFFFFU, 0);
    ProcessLists_DoUpdateLowList(self, 0);
    _InterlockedDecrement(&LowListIndex_Active);
    SetEvent(LowListIndex_EndEvent);
}
}   // namespace ns_ProcessLists_UpdateLowListHelp

// @f4 0x140f18070
namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_ProcessLists {
void BSTLocklessQueue_ObjQueueBase_ctor_ProcessLists(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_ProcessLists(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_ProcessLists(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_ProcessLists

// @f4 0x140f18260
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_ProcessLists {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x4000];
    uint32_t count4000;
    char unknown4004[0x7c];
    uint32_t count4080;
    char unknown4084[0x7c];
    uint32_t count4100;
    char unknown4104[0x7c];
    uint32_t count4180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_ProcessLists();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_ProcessLists()
{
    memset(data, 0, sizeof(data));
    count4000 = 0;
    count4100 = 0;
    count4080 = 0;
    count4180 = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_ProcessLists

// @f4 0x140f182b0
namespace ns_ChangeProcessLevelFunctor_ctor {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	char pad14[0x4];
	Member18_Object k18;
	unsigned char u20;
	unsigned char u21;
	unsigned char u22;
};

void BSTArrayBase_ctor(void*);

Object* ChangeProcessLevelFunctor_ctor(Object* apThis, unsigned char auiArg1, unsigned char auiArg2)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	BSTArrayBase_ctor(&apThis->k18);
	apThis->u21 = (unsigned char)((unsigned char)auiArg2);
	apThis->u20 = 0;
	apThis->u22 = (unsigned char)((unsigned char)auiArg1);
	return apThis;
}
}   // namespace ns_ChangeProcessLevelFunctor_ctor

// @f4 0x140f18400
namespace ns_LowListIndex_ctor_float_float_bool_float_u_int {
// BSPrecisionTimer::fFrequencyMS  // src: PDB 1.10.155
extern float BSPrecisionTimer_fFrequencyMS;

// LowListIndex static state  // src: PDB 1.10.155
extern float LowListIndex_Hour;         // Hour
extern float LowListIndex_Delta;         // Delta
extern unsigned char LowListIndex_bSleeping; // bSleeping
extern unsigned char LowListIndex_bTimeout; // bTimeout
extern long LowListIndex_Active;          // Active
extern unsigned __int64 LowListIndex_Timer; // Timer.iStartTime
extern unsigned __int64 LowListIndex_Timer_iTargetTime; // Timer.iTargetTime
extern unsigned LowListIndex_Timer_uiUpdateCount;      // Timer.uiUpdateCount
extern unsigned char LowListIndex_Timer_bStopped; // Timer.bStopped
extern unsigned LowListIndex_Wrapper;      // Wrapper.Index.Value
extern unsigned LowListIndex_Wrapper_Start;      // Wrapper.Start
extern unsigned LowListIndex_Wrapper_Count;      // Wrapper.Count
extern unsigned __int64 LowListIndex_StartEvent; // StartEvent.hEvent

// BSPrecisionTimer::GetTimer  // src: PDB 1.10.155
unsigned __int64 BSPrecisionTimer_GetTimer(void);

extern "C" __declspec(dllimport) int __stdcall SetEvent(void* hEvent);

// LowListIndex::LowListIndex  // src: PDB 1.10.155
char* LowListIndex_ctor_float_float_bool_float_u_int(char* thisPtr, float aTimeout, float aHour, bool aSleeping, float aDelta, unsigned int aCount)
{
    LowListIndex_Timer_uiUpdateCount = 0;
    LowListIndex_Timer_bStopped = 0;
    LowListIndex_Timer = BSPrecisionTimer_GetTimer();
    LowListIndex_Timer_iTargetTime = (__int64)(float)(BSPrecisionTimer_fFrequencyMS * aTimeout);
    _InterlockedIncrement(&LowListIndex_Active);

    unsigned int start = LowListIndex_Wrapper_Start;
    LowListIndex_Hour = aHour;
    LowListIndex_Delta = aDelta;
    if (LowListIndex_Wrapper_Start >= aCount)
        start = 0;
    LowListIndex_Wrapper_Count = aCount;
    LowListIndex_Wrapper = 0;
    LowListIndex_bSleeping = aSleeping;
    LowListIndex_bTimeout = 0;
    LowListIndex_Wrapper_Start = start;
    SetEvent((void*)LowListIndex_StartEvent);
    return thisPtr;
}
}   // namespace ns_LowListIndex_ctor_float_float_bool_float_u_int

// @f4 0x140f184d0
namespace ns_LowListIndex_ctor_void {
extern long LowListIndex_Active;
extern HANDLE LowListIndex_StartEvent;

void* LowListIndex_ctor_void(void* object)
{
    InterlockedIncrement(&LowListIndex_Active);
    WaitForSingleObjectEx(LowListIndex_StartEvent, 0xffffffff, FALSE);
    return object;
}
}   // namespace ns_LowListIndex_ctor_void

// @f4 0x140f18640
namespace ns_BSScrapArray_BSTTuple_Actor_float_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSTTuple_Actor_float_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSTTuple_Actor_float_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSTTuple_Actor_float_dtor

// @f4 0x140f18670
namespace ns_BSScrapArray_BSTTuple_Actor_bhkNPCollisionObject_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSTTuple_Actor_bhkNPCollisionObject_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSTTuple_Actor_bhkNPCollisionObject_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSTTuple_Actor_bhkNPCollisionObject_dtor

// @f4 0x140f186a0
namespace ns_BSSimpleList_Actor_dtor {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_Actor_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_Actor_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_Actor_dtor

// @f4 0x140f18740
namespace ns_BSSimpleList_MuzzleFlash_dtor {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_MuzzleFlash_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_MuzzleFlash_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_MuzzleFlash_dtor

// @f4 0x140f187e0
namespace ns_BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_dtor {
// Memory manager state used by the block deallocator.
extern unsigned char MemoryManager_Instance_cbuffer[];  // MemoryManager singleton storage
extern unsigned int MemoryManager_Instance_uiinitFence;     // allocator initialization fence

void MemoryManager_UpdateInitState(void* apManager, unsigned int* apInitFence);
void MemoryManager_Deallocate(void* apManager, void* apBlock, bool abFree);

// BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> stored in each node.  // src: PDB 1.10.155
struct BSSimpleListItem  // src: PDB 1.10.155
{
    unsigned int iBits;
};

// Singly linked list node holding one pointer handle.  // src: PDB 1.10.155
struct BSSimpleList  // src: PDB 1.10.155
{
    BSSimpleListItem m_item;
    BSSimpleList* m_pkNext;
};

// Destroys the chain hanging off the head node and clears the head's item.
void BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_dtor(BSSimpleList* apList)
{
    while (apList->m_pkNext)
    {
        BSSimpleList* pNext = apList->m_pkNext->m_pkNext;
        apList->m_pkNext->m_pkNext = nullptr;

        BSSimpleList* pNode = apList->m_pkNext;
        if (pNode)
        {
            BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_dtor(pNode);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pNode, false);
        }

        apList->m_pkNext = pNext;
    }

    apList->m_item.iBits = 0;
}
}   // namespace ns_BSSimpleList_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_dtor

// @f4 0x140f18880
namespace ns_BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_dtor

// @f4 0x140f188b0
namespace ns_BSTArray_BSTTuple_Actor_bhkNPCollisionObject_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSTTuple_Actor_bhkNPCollisionObject_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSTTuple_Actor_bhkNPCollisionObject_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSTTuple_Actor_bhkNPCollisionObject_BSScrapArrayAllocator_dtor

// @f4 0x140f188e0
namespace ns_BSTArray_ProcessListJobs_ActorProcessData_BSTArrayHeapAllocator_dtor {
// src: modding community (handle reference count: low 10 bits count references)
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long refCount; // 0x08
};

struct Reference
{
    uint8_t           unk00[0x20];
    BSHandleRefObject handleRef; // 0x20
};

struct Item
{
    Reference* reference; // 0x00
    uint64_t             unk08;
};

void BSTArrayBase_dtor(BSTArrayBase* base);               // destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator); // destructor

struct Array : BSTArrayHeapAllocator, BSTArrayBase
{
    void BSTArray_ProcessListJobs_ActorProcessData_BSTArrayHeapAllocator_dtor();
};

// Destructor: releases every item's reference and frees the storage.
void Array::BSTArray_ProcessListJobs_ActorProcessData_BSTArrayHeapAllocator_dtor()
{
    if (data)
    {
        Item* item = static_cast<Item*>(data);
        uint32_t count = size;
        if (count)
        {
            uint64_t remaining = count;
            do
            {
                if (item->reference)
                {
                    BSHandleRefObject* counted = &item->reference->handleRef;
                    if (((_InterlockedExchangeAdd(&counted->refCount, -1) - 1) & 0x3FF) == 0)
                    {
                        counted->DeleteThis();
                    }
                }
                ++item;
            } while (--remaining);
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_ProcessListJobs_ActorProcessData_BSTArrayHeapAllocator_dtor

// @f4 0x140f18960
namespace ns_BSTArray_ProcessListJobs_MFJobData_BSTArrayHeapAllocator_dtor {
struct ProcessListJobs_MFJobData;  // ProcessListJobs::MFJobData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<ProcessListJobs::MFJobData, BSTArrayHeapAllocator>
struct ProcessListJobs_MFJobDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_ProcessListJobs_MFJobData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void ProcessListJobs_MFJobDataArray::BSTArray_ProcessListJobs_MFJobData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_ProcessListJobs_MFJobData_BSTArrayHeapAllocator_dtor

// @f4 0x140f189a0
namespace ns_BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_dtor {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArray_DestructItems_ProcessLists_2(Array* apThis, uint32_t auiStart, uint32_t auiCount);
void BSTArrayBase_dtor(BSTArrayBase* apThis);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);

void BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_dtor(Array* apThis)
{
	if (apThis->kAlloc.data)
	{
		BSTArray_DestructItems_ProcessLists_2(apThis, 0, apThis->kBase.size);
		apThis->kAlloc.Deallocate();
		apThis->kBase.size = 0;
	}
	BSTArrayBase_dtor(&apThis->kBase);
	BSTArrayHeapAllocator_dtor(&apThis->kAlloc);
}
}   // namespace ns_BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_dtor

// @f4 0x140f189e0
namespace ns_BSTArray_dtor_ProcessLists {
struct Counted
{
    virtual ~Counted();

    volatile long refCount; // 0x08
};

void BSTArrayBase_dtor(BSTArrayBase* base);               // destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator); // destructor

// An array of counted pointers.
struct Array : BSTArrayHeapAllocator, BSTArrayBase
{
    void BSTArray_dtor_ProcessLists();
};

// Destructor: releases every element and frees the storage.
void Array::BSTArray_dtor_ProcessLists()
{
    if (data)
    {
        Counted** element = static_cast<Counted**>(data);
        uint32_t count = size;
        if (count)
        {
            uint64_t remaining = count;
            do
            {
            Counted* object = *element;
            if (object && _InterlockedDecrement(&object->refCount) == 0)
            {
                delete object;
            }
                ++element;
            } while (--remaining);
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_ProcessLists

// @f4 0x140f18ae0
namespace ns_BSTObjectArena_dtor_ProcessLists {
typedef uint32_t ArenaSlot;

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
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
void BSTObjectArena_dtor_ProcessLists(ObjectArena* arena)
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
}   // namespace ns_BSTObjectArena_dtor_ProcessLists

// @f4 0x140f18c70
namespace ns_ChangeProcessLevelFunctor_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void ChangeProcessLevelFunctor_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::ChangeProcessLevelFunctor_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_ChangeProcessLevelFunctor_dtor

// @f4 0x140f18cf0
namespace ns_PackageLocationsAwaitingPaths_dtor {
struct StringEntry {
    volatile long refCount;
};

struct RefCounted {
    virtual void DeleteThis(uint32_t flags);

    volatile long refCount;
};

struct Holder {
    void* unk00;
    RefCounted* object;
    StringEntry* entry;
};

void BSActorPathingMessageQueue_scalar_deleting_dtor(StringEntry* entry, uint32_t flags);

// Drops the holder's references to its string entry and its object.
void PackageLocationsAwaitingPaths_dtor(Holder* holder)
{
    StringEntry* entry = holder->entry;
    if (entry && _InterlockedDecrement(&entry->refCount) == 0)
        BSActorPathingMessageQueue_scalar_deleting_dtor(entry, 1);
    RefCounted* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        object->DeleteThis(1);
}
}   // namespace ns_PackageLocationsAwaitingPaths_dtor

// @f4 0x140f18d80
namespace ns_BSAutoLock_BSSpinLock_BSAutoLockDefaultPolicy_operator_assign {
// Holds a locked BSSpinLock pointer; assigning a different lock locks the new one and releases the old one.
struct LockRef
{
    LockRef* BSAutoLock_BSSpinLock_BSAutoLockDefaultPolicy_operator_assign(BSSpinLock* newLock);

    BSSpinLock* lock;
};

LockRef* LockRef::BSAutoLock_BSSpinLock_BSAutoLockDefaultPolicy_operator_assign(BSSpinLock* newLock)
{
    if (newLock != lock)
    {
        newLock->Lock();
        if (lock)
            lock->Unlock();
        lock = newLock;
    }
    return this;
}
}   // namespace ns_BSAutoLock_BSSpinLock_BSAutoLockDefaultPolicy_operator_assign

// @f4 0x142aad120
namespace ns_init_LowListIndex_EndEvent {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

int atexit_atonexit(void* destructor);

extern unsigned char atexit_LowListIndex_EndEvent[];
extern void* LowListIndex_EndEvent;

void init_LowListIndex_EndEvent()
{
    HANDLE event = CreateEventA(NULL, FALSE, FALSE, NULL);
    LowListIndex_EndEvent = event;
    atexit_atonexit(atexit_LowListIndex_EndEvent);
}
}   // namespace ns_init_LowListIndex_EndEvent

// @f4 0x142aad1f0
namespace ns_init_LowListIndex_StartEvent {
extern void* LowListIndex_StartEvent;
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(int, int, int, int);
void atexit_atonexit(void (*)());
void atexit_LowListIndex_StartEvent();

void init_LowListIndex_StartEvent()
{
    LowListIndex_StartEvent = CreateEventA(0, 0 + 1, 0, 0);
    atexit_atonexit(atexit_LowListIndex_StartEvent);
}
}   // namespace ns_init_LowListIndex_StartEvent

// @f4 0x142aad220
namespace ns_init_ProcessListJobs_ActorProcessDataA {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char ProcessListJobs_ActorProcessDataA[];
extern unsigned char ProcessListJobs_ActorProcessDataA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_ProcessListJobs_ActorProcessDataA();

void init_ProcessListJobs_ActorProcessDataA()
{
    BSTArrayHeapAllocator_ctor(ProcessListJobs_ActorProcessDataA);
    BSTArrayBase_ctor(ProcessListJobs_ActorProcessDataA_iSize);
    {
        StackObj20 tmp;
        tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        tmp.m8 = ProcessListJobs_ActorProcessDataA;
        BSTArrayBase_InitialReserve(ProcessListJobs_ActorProcessDataA_iSize, &tmp, 0x10 + 0x30, 0x10);
    }
    atexit_atonexit(atexit_ProcessListJobs_ActorProcessDataA);
}
}   // namespace ns_init_ProcessListJobs_ActorProcessDataA

// @f4 0x142aad280
namespace ns_init_ActorRelativeToPlayer_ActorsA {
struct init_ActorRelativeToPlayer_ActorsA_Entry
{
    uint32_t value;
    uint32_t unk04;
};

extern init_ActorRelativeToPlayer_ActorsA_Entry ActorRelativeToPlayer_ActorsA[128];

// Static initialiser: clears the 128 entries.
void init_ActorRelativeToPlayer_ActorsA()
{
    init_ActorRelativeToPlayer_ActorsA_Entry* entry = ActorRelativeToPlayer_ActorsA;
    for (int32_t i = 0x7f; i >= 0; --i)
    {
        entry->value = 0;
        ++entry;
    }
}
}   // namespace ns_init_ActorRelativeToPlayer_ActorsA

// @f4 0x142aad2a0
namespace ns_init_BSAttachTechniques_AttachTechniqueM_ProcessLists {
void atexit_atonexit(void (*)());
void atexit_BSAttachTechniques_AttachTechniqueM_ProcessLists();

void init_BSAttachTechniques_AttachTechniqueM_ProcessLists()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_ProcessLists);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_ProcessLists

// @f4 0x142aad2b0
namespace ns_init_DEG_15_ProcessLists {
extern float DEG_1_ProcessLists;
extern float real_41700000;
extern float DEG_15_ProcessLists;

void init_DEG_15_ProcessLists()
{
	DEG_15_ProcessLists = real_41700000 * DEG_1_ProcessLists;
}
}   // namespace ns_init_DEG_15_ProcessLists

// @f4 0x142aad2d0
namespace ns_init_DEG_1_ProcessLists {
extern float DEG_TO_RAD_ProcessLists;
extern float DEG_1_ProcessLists;

void init_DEG_1_ProcessLists()
{
    DEG_1_ProcessLists = DEG_TO_RAD_ProcessLists;
}
}   // namespace ns_init_DEG_1_ProcessLists

// @f4 0x142aad2f0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ProcessLists {
extern unsigned char EmptyIdentifierSC_ProcessLists[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ProcessLists()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_ProcessLists, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ProcessLists

// @f4 0x142aad300
namespace ns_init_ProcessListJobs_MFJobDataA {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char ProcessListJobs_MFJobDataA[];
extern unsigned char ProcessListJobs_MFJobDataA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_ProcessListJobs_MFJobDataA();

void init_ProcessListJobs_MFJobDataA()
{
    BSTArrayHeapAllocator_ctor(ProcessListJobs_MFJobDataA);
    BSTArrayBase_ctor(ProcessListJobs_MFJobDataA_iSize);
    {
        StackObj20 tmp;
        tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        tmp.m8 = ProcessListJobs_MFJobDataA;
        BSTArrayBase_InitialReserve(ProcessListJobs_MFJobDataA_iSize, &tmp, 0x10 + 0x10, 0x10);
    }
    atexit_atonexit(atexit_ProcessListJobs_MFJobDataA);
}
}   // namespace ns_init_ProcessListJobs_MFJobDataA

// @f4 0x142aad360
namespace ns_init_MovementMessageQueue {
extern unsigned char MovementMessageQueue[];
void BSTLocklessQueue_ObjQueueBase_ctor_ProcessLists(void*);

void init_MovementMessageQueue()
{
    BSTLocklessQueue_ObjQueueBase_ctor_ProcessLists(MovementMessageQueue);
}
}   // namespace ns_init_MovementMessageQueue

// @f4 0x142aad370
namespace ns_init_PackageLocationsAwaitingPathsA {
extern unsigned char PackageLocationsAwaitingPathsA[];
extern unsigned char PackageLocationsAwaitingPathsA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_PackageLocationsAwaitingPathsA();

void init_PackageLocationsAwaitingPathsA()
{
    BSTArrayHeapAllocator_ctor(PackageLocationsAwaitingPathsA);
    BSTArrayBase_ctor(PackageLocationsAwaitingPathsA_iSize);
    atexit_atonexit(atexit_PackageLocationsAwaitingPathsA);
}
}   // namespace ns_init_PackageLocationsAwaitingPathsA

// @f4 0x142aad3a0
namespace ns_init_ProcessArraysLock {
extern int ProcessArraysLock_uiLockCount;

void init_ProcessArraysLock()
{
    ProcessArraysLock_uiLockCount = 0;
}
}   // namespace ns_init_ProcessArraysLock

// @f4 0x142aad3b0
namespace ns_init_ProcessListJobs_RagdollVelUpdateDataA {
class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

extern BSTArrayHeapAllocator_ctor_ ProcessListJobs_RagdollVelUpdateDataA;
extern BSTArrayBase_ctor_ ProcessListJobs_RagdollVelUpdateDataA_iSize;

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);
void atexit_ProcessListJobs_RagdollVelUpdateDataA();
void atexit_atonexit(void (*function)());

struct Array
{
    void Reserve(uint32_t count, uint32_t itemSize)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&ProcessListJobs_RagdollVelUpdateDataA);
        BSTArrayBase_InitialReserve(&ProcessListJobs_RagdollVelUpdateDataA_iSize, functor, count, itemSize);
    }
};

void init_ProcessListJobs_RagdollVelUpdateDataA()
{
    new (&ProcessListJobs_RagdollVelUpdateDataA) BSTArrayHeapAllocator_ctor_();
    new (&ProcessListJobs_RagdollVelUpdateDataA_iSize) BSTArrayBase_ctor_();
    ((Array*)&ProcessListJobs_RagdollVelUpdateDataA)->Reserve(0x40, 8);
    atexit_atonexit(atexit_ProcessListJobs_RagdollVelUpdateDataA);
}
}   // namespace ns_init_ProcessListJobs_RagdollVelUpdateDataA

// @f4 0x142aad410
namespace ns_init_TempChangeListLock {
extern int TempChangeListLock_uiLockCount;

void init_TempChangeListLock()
{
    TempChangeListLock_uiLockCount = 0;
}
}   // namespace ns_init_TempChangeListLock

// @f4 0x142aad720
namespace ns_init_bTaskletActorSceneGraphUpdates {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bTaskletActorSceneGraphUpdates_2;   // INISetting "bTaskletActorSceneGraphUpdates:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bTaskletActorSceneGraphUpdates();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bTaskletActorSceneGraphUpdates:General": registers it with the INISettingCollection.
// src: STRING "bTaskletActorSceneGraphUpdates:General" (the key of the setting at bTaskletActorSceneGraphUpdates_2)
void InitINISetting_bTaskletActorSceneGraphUpdates_General()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bTaskletActorSceneGraphUpdates_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bTaskletActorSceneGraphUpdates);
}
}   // namespace ns_init_bTaskletActorSceneGraphUpdates

// @f4 0x142aad780
namespace ns_init_bhkConvert_fBS2HkScaleSC_ProcessLists {
extern float fHk2BSScaleSC_ProcessLists;
extern float fBS2HkScaleSC_ProcessLists;

float init_bhkConvert_fBS2HkScaleSC_ProcessLists()
{
    fBS2HkScaleSC_ProcessLists = 1.0f / fHk2BSScaleSC_ProcessLists;
    return 1.0f / fHk2BSScaleSC_ProcessLists;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ProcessLists

// @f4 0x142aad880
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ProcessLists {
extern float DEG_15_ProcessLists;
extern float fMaxAngleToConsiderForwardC_ProcessLists;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ProcessLists()
{
    fMaxAngleToConsiderForwardC_ProcessLists = DEG_15_ProcessLists;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ProcessLists

// @f4 0x142aad8a0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ProcessLists {
extern float DEG_15_ProcessLists;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_ProcessLists;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ProcessLists()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_ProcessLists = DEG_15_ProcessLists;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ProcessLists

// @f4 0x142aada80
namespace ns_init_Movement_Constants_fSmallAngleS_ProcessLists {
extern float DEG_1_ProcessLists;
extern float fSmallAngleS_ProcessLists;

void init_Movement_Constants_fSmallAngleS_ProcessLists()
{
    fSmallAngleS_ProcessLists = DEG_1_ProcessLists;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ProcessLists

// @f4 0x142aadaa0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ProcessLists {
extern float DEG_1_ProcessLists;
extern float fSmallAngleSpeedS_ProcessLists;

void init_Movement_Constants_fSmallAngleSpeedS_ProcessLists()
{
    fSmallAngleSpeedS_ProcessLists = DEG_1_ProcessLists;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ProcessLists

// @f4 0x142aadb20
namespace ns_init_processListMovementInterfaceSingleton {
extern unsigned char processListMovementInterfaceSingleton[];
extern void* BSTSingletonExplicit_IMovementFormIDManager_QinstancePtr_pInstanceS;
void atexit_atonexit(void (*)());
void atexit_processListMovementInterfaceSingleton();

void init_processListMovementInterfaceSingleton()
{
    BSTSingletonExplicit_IMovementFormIDManager_QinstancePtr_pInstanceS = processListMovementInterfaceSingleton;
    atexit_atonexit(atexit_processListMovementInterfaceSingleton);
}
}   // namespace ns_init_processListMovementInterfaceSingleton

// @f4 0x142aadb40
namespace ns_init_uMaxAnimatedClothCount {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting uMaxAnimatedClothCount;   // INISetting "uMaxClothCount:Cloth"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_uMaxAnimatedClothCount();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uMaxClothCount:Cloth": registers it with the INISettingCollection.
// src: STRING "uMaxClothCount:Cloth" (the key of the setting at uMaxAnimatedClothCount)
void InitINISetting_uMaxClothCount_Cloth()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&uMaxAnimatedClothCount);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_uMaxAnimatedClothCount);
}
}   // namespace ns_init_uMaxAnimatedClothCount

// @f4 0x142aadba0
namespace ns_init_uMaxSimulatedClothCount {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting uMaxSimulatedClothCount;   // INISetting "uMaxClothCount:Cloth"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_uMaxSimulatedClothCount();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uMaxClothCount:Cloth": registers it with the INISettingCollection.
// src: STRING "uMaxClothCount:Cloth" (the key of the setting at uMaxSimulatedClothCount)
void init_uMaxSimulatedClothCount()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&uMaxSimulatedClothCount);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_uMaxSimulatedClothCount);
}
}   // namespace ns_init_uMaxSimulatedClothCount

// @f4 0x142aadc00
namespace ns_init_bhkConvert_vBS2HkScaleSC_ProcessLists {
extern float fBS2HkScaleSC_ProcessLists;
extern float vBS2HkScaleSC_ProcessLists;
extern float vBS2HkScaleSC_m128_f32_1_ProcessLists;
extern float vBS2HkScaleSC_m128_f32_2_ProcessLists;

void init_bhkConvert_vBS2HkScaleSC_ProcessLists()
{
	vBS2HkScaleSC_ProcessLists = fBS2HkScaleSC_ProcessLists;
	vBS2HkScaleSC_m128_f32_1_ProcessLists = fBS2HkScaleSC_ProcessLists;
	vBS2HkScaleSC_m128_f32_2_ProcessLists = fBS2HkScaleSC_ProcessLists;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ProcessLists

// @f4 0x142aadc30
namespace ns_init_bhkConvert_vHk2BSScaleSC_ProcessLists {
extern float fHk2BSScaleSC_ProcessLists;
extern float vHk2BSScaleSC_ProcessLists;
extern float vHk2BSScaleSC_m128_f32_1_ProcessLists;
extern float vHk2BSScaleSC_m128_f32_2_ProcessLists;

void init_bhkConvert_vHk2BSScaleSC_ProcessLists()
{
	vHk2BSScaleSC_ProcessLists = fHk2BSScaleSC_ProcessLists;
	vHk2BSScaleSC_m128_f32_1_ProcessLists = fHk2BSScaleSC_ProcessLists;
	vHk2BSScaleSC_m128_f32_2_ProcessLists = fHk2BSScaleSC_ProcessLists;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ProcessLists

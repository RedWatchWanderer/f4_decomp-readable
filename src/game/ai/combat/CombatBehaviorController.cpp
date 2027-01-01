// Functions of game/ai/combat/CombatBehaviorController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include "NiRefObject.h"
#include "BSTArray_inst.h"
#include <atomic>
#include "BSFixedString.h"
#include <string.h>
#include <intrin.h>
#include "BSScrapArray.h"
#include "shared/ArrayCount.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/DatabaseHandles.h"
#include "shared/EntryManager.h"
#include "shared/HandleOwner.h"
#include "shared/HashMap.h"
#include "shared/HashMapEntry.h"
#include "shared/InitObject.h"
#include "shared/InitializedOwner.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/PointerEntry.h"
#include "shared/RemovedEntry.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "types/CombatBehaviorThread.h"
#include "types/CombatController.h"
#include "types/ScrapHeap.h"
#include "types/BGSSaveLoadFormHeader.h"
#include "TESForm.h"
#include "types/CombatBehaviorTreeNode.h"
#include "enums/BSContainer.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"

// @f4 0x1410bf510  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorController_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorController_lambda_3917b636_operator_call(lambda_3917b636* apValue, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, aHandle->pEntry, apValue->aeNewPriority);
	return false;
}
}   // namespace ns_CombatBehaviorController_lambda_3917b636_operator_call

// @f4 0x1410bf560  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorController_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t Ctrl;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatBehaviorController_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->Ctrl & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->Ctrl;
    }
    return true;
}
}   // namespace ns_CombatBehaviorController_lambda_4b841932_operator_call

// @f4 0x1410bf5b0  game/ai/combat/CombatBehaviorController.cpp:26
namespace ns_CombatBehaviorController_ctor {
extern unsigned char BSTScatterTableKernel_deadbeef_CombatBehaviorResource;     // scatter-table end sentinel (deadbeef)

// Stand-ins for the out-of-line constructors (BSTArrayHeapAllocator_ctor, BSTArrayBase_ctor).
struct Alloc_BSTArrayHeapAllocator_ctor : BSTArrayHeapAllocator
{
    Alloc_BSTArrayHeapAllocator_ctor();
};

struct ArrayBase_BSTArrayBase_ctor : BSTArrayBase
{
    ArrayBase_BSTArrayBase_ctor();
    bool InitialReserve(IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
};

bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

inline bool ArrayBase_BSTArrayBase_ctor::InitialReserve(IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize)
{
    return BSTArrayBase_InitialReserve(this, allocator, capacity, itemSize);
}


template <>
class BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> : public Alloc_BSTArrayHeapAllocator_ctor, public ArrayBase_BSTArrayBase_ctor
{
public:
    BSTArray()
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        InitialReserve(functor, 0x20, 8);
    }
};

struct ScatterTable
{
    ScatterTable() : uiCount(0), uiMask(0), uiFreeIdx(0), pSentinel(&BSTScatterTableKernel_deadbeef_CombatBehaviorResource), pEntries(0) {}

    uint32_t pad00[2];
    uint32_t uiFree;        // 0x08
    uint32_t uiCount;       // 0x0c
    uint32_t uiMask;        // 0x10
    uint32_t uiFreeIdx;     // 0x14
    unsigned char* pSentinel;   // 0x18
    void* pAllocator;       // 0x20
    void* pEntries;         // 0x28
};

class CombatBehaviorController
{
public:
    CombatBehaviorController(CombatController* apCombatController);

    ScatterTable ResourceMap;
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> ThreadArray;
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
    uint32_t uiNextThreadID;
};

// src: PC_PDB_2019 0x1410bf5b0
CombatBehaviorController::CombatBehaviorController(CombatController* apCombatController)
    : pDefaultThread(0), pCombatController(apCombatController), uiNextThreadID(0)
{
}
}   // namespace ns_CombatBehaviorController_ctor

// @f4 0x1410bf690  game/ai/combat/CombatBehaviorController.cpp:31
namespace ns_CombatBehaviorController_dtor {
// Destructor of a combat-area record (class name unknown): clears it (CombatBehaviorController_Abort), then destroys its two
// BSTArrays and the member at +8.

void BSTArrayBase_dtor(BSTArrayBase* base) throw();                 // ~BSTArrayBase
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();   // ~BSTArrayHeapAllocator

// A BSTArray<T, BSTArrayHeapAllocator> as its destructor sees it.  src: reasoned name (layout from BSTArray.h)
struct HeapArray
{
    ~HeapArray() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

struct Member;
void BSTScatterTableBase_dtor_CombatBehaviorResource(Member* member) throw();

struct Member
{
    ~Member() { BSTScatterTableBase_dtor_CombatBehaviorResource(this); }

    char unk00[0x28];
};

struct Record
{
    ~Record();
    void CombatBehaviorController_Abort() throw();   // clear

    void* unk00;                 // 00
    Member member;      // 08
    HeapArray first;    // 30
    HeapArray second;   // 48
};

Record::~Record()
{
    CombatBehaviorController_Abort();
}
}   // namespace ns_CombatBehaviorController_dtor

// @f4 0x1410bf710  game/ai/combat/CombatBehaviorController.cpp:38
namespace ns_CombatBehaviorController_Start {
class CombatBehaviorTreeNode;
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);

static inline void* HeapAlloc(uint64_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct ChildNode;
struct CombatBehaviorController {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t ResourceMap_pTerminator;
    uint64_t unk20;
    uint64_t ResourceMap_pTable;
    PointerArray ThreadArray;
    uint64_t CurrentThreadStack_pBuffer;
    uint64_t unk50;
    uint64_t unk58;
    ChildNode* pDefaultThread;
    void Start(void* arg);
};

void CombatBehaviorController_Abort(CombatBehaviorController* self);
ChildNode* CombatBehaviorThread_ctor(ChildNode* mem, CombatBehaviorController* owner, uint32_t flag);
void CombatBehaviorThread_Descend_CombatBehaviorTreeNode(ChildNode* node, void* arg);

void CombatBehaviorController::Start(void* apNode)
{
    CombatBehaviorController_Abort(this);
    ChildNode* node = (ChildNode*)HeapAlloc(0x198);
    if (node)
        node = CombatBehaviorThread_ctor(node, this, 0);
    pDefaultThread = node;
    CombatBehaviorThread_Descend_CombatBehaviorTreeNode(node, apNode);
    PointerArray* arr = &ThreadArray;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(arr);
    uint32_t index = arr->AddUninitialized(functor, arr->capacity, 8);
    if (index != 0xffffffff) {
        ChildNode** slot = (ChildNode**)arr->data + index;
        if (slot)
            *slot = pDefaultThread;
    }
}
}   // namespace ns_CombatBehaviorController_Start

// @f4 0x1410bf7e0  game/ai/combat/CombatBehaviorController.cpp:48
namespace ns_CombatBehaviorController_Update {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A heap-allocated array of pointers.
template <class T>
class PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t push_back(const T& value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }

    T pop_back()
    {
        uint32_t index = size - 1;
        T value = static_cast<T*>(data)[index];
        size = index;
        return value;
    }

    uint32_t find(T value) const
    {
        uint32_t found = 0xFFFFFFFF;
        uint32_t count = size;
        for (int32_t i = 0; static_cast<uint32_t>(i) < count && found == 0xFFFFFFFF; ++i) {
            if (static_cast<T*>(data)[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void remove(T value)
    {
        {
            uint32_t index = find(value);
            if (index != 0xFFFFFFFF) {
                if (size == 1) {
                    if (data) {
                        size = 0;
                    }
                } else {
                    MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
                    --size;
                }
            }
        }
    }

};

class CombatBehaviorTreeNode;
struct CombatBehaviorThread {
    bool CombatBehaviorThread_StartUpdate();
    bool CombatBehaviorThread_Update();

    uint64_t Stack_pBuffer;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t StackFrameArray_ExtendedBuffer_Core_Buffer;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t ContextPtr_pThread;
    uint64_t unk130;
    CombatBehaviorTreeNode* pCurrentNode;
    CombatBehaviorTreeNode* pPreviousNode;
};

// The task currently run by this thread.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

struct CombatBehaviorController {
    void CombatBehaviorController_Update();
    void CombatBehaviorController_Start(void* data);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t ResourceMap_pTerminator;
    uint64_t unk20;
    uint64_t ResourceMap_pTable;
    PointerArray<CombatBehaviorThread*> ThreadArray;
    PointerArray<CombatBehaviorThread*> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
};

void CombatBehaviorController::CombatBehaviorController_Update()
{
    for (int32_t i = ThreadArray.size - 1; i >= 0; --i) {
        CombatBehaviorThread** items = static_cast<CombatBehaviorThread**>(ThreadArray.data);
        CurrentThreadStack.push_back(items[i]);
    }
    while (CurrentThreadStack.size) {
        CombatBehaviorThread* task = CurrentThreadStack.pop_back();
        if (task->CombatBehaviorThread_StartUpdate()) {
            CombatBehaviorThread* saved = CombatBehaviorController_pCurrentThread;
            CombatBehaviorController_pCurrentThread = task;
            while (!task->CombatBehaviorThread_Update()) {
            }
            if (!task->pCurrentNode) {
                ThreadArray.remove(task);
            }
            CombatBehaviorController_pCurrentThread = saved;
        }
    }
    if (pDefaultThread && !pDefaultThread->pCurrentNode && pDefaultThread->pPreviousNode) {
        CombatBehaviorController_Start(pDefaultThread->pPreviousNode);
    }
}
}   // namespace ns_CombatBehaviorController_Update

// @f4 0x1410bf9c0  game/ai/combat/CombatBehaviorController.cpp:70
namespace ns_CombatBehaviorController_UpdateThread {
class CombatBehaviorController;
struct CombatBehaviorThread;

class CombatBehaviorTreeNode;
struct CombatBehaviorThread
{
    uint8_t pad0[0x138];
    CombatBehaviorTreeNode* pCurrentNode; // +0x138
};

extern __declspec(thread) void* CombatBehaviorController_pCurrentThread;
void CombatBehaviorController_RemoveThread(void*, void*);
unsigned char CombatBehaviorThread_StartUpdate(void*, void*);
unsigned char CombatBehaviorThread_Update(void*);

void CombatBehaviorController_UpdateThread(CombatBehaviorController* apArg1, CombatBehaviorThread* apThread)
{
    if ((CombatBehaviorThread_StartUpdate(apThread, apThread)) != 0)
    {
        void* value = CombatBehaviorController_pCurrentThread;
        CombatBehaviorController_pCurrentThread = apThread;
        do
        {
        } while (CombatBehaviorThread_Update(apThread) == 0);
        if (apThread->pCurrentNode == 0)
        {
            CombatBehaviorController_RemoveThread(apArg1, apThread);
        }
        CombatBehaviorController_pCurrentThread = value;
    }
}
}   // namespace ns_CombatBehaviorController_UpdateThread

// @f4 0x1410bfa50  game/ai/combat/CombatBehaviorController.cpp:90
namespace ns_CombatBehaviorController_Abort {
class CombatBehaviorController;
class MemoryManager;
class CombatBehaviorController {
public:
    void Abort();
    void RemoveThread(CombatBehaviorThread *);
};
class MemoryManager {
    friend class CombatBehaviorController;
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint64_t CombatBehaviorController_pCurrentThread;

uint32_t BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_Add(uint8_t *, uint8_t * *);
void CombatBehaviorThread_dtor(uint8_t *);

// src: PC_PDB_2019 0x1410bfa50
void CombatBehaviorController::Abort()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v1;
    uint64_t v2;
    bool v3;

    if (*(int64_t *)(self + 0x60) != 0) {
        if (*(int64_t *)(*(int64_t *)(self + 0x60) + 0x138) != 0) {
            BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_Add((uint8_t *)(self + 0x48),(uint8_t **)(self + 0x60));
            ((CombatBehaviorThread *)(*(uint8_t **)(self + 0x60)))->Abort();
            while (*(int *)(self + 0x58) != 0) {
                v1 = *(uint8_t **)(*(int64_t *)(self + 0x48) + (uint64_t)(*(int *)(self + 0x58) - 1U) * 8);
                *(uint32_t *)(self + 0x58) = *(int *)(self + 0x58) - 1U;
                v3 = ((CombatBehaviorThread *)(v1))->StartUpdate();
                if (v3) {
                    v2 = CombatBehaviorController_pCurrentThread;
                    CombatBehaviorController_pCurrentThread = (uint64_t)(v1);
                    do {
                        v3 = ((CombatBehaviorThread *)(v1))->Update();
                    } while (!v3);
                    if (*(int64_t *)(v1 + 0x138) == 0) {
                        ((CombatBehaviorController *)(self))->RemoveThread((CombatBehaviorThread *)(v1));
                    }
                    CombatBehaviorController_pCurrentThread = v2;
                }
            }
        }
        v1 = *(uint8_t **)(self + 0x60);
        if (v1 != (uint8_t *)0x0) {
            CombatBehaviorThread_dtor(v1);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(v1), false);
        }
        *(uint64_t *)(self + 0x60) = 0;
    }
    return;
}
}   // namespace ns_CombatBehaviorController_Abort

// @f4 0x1410bfbb0  game/ai/combat/CombatBehaviorController.cpp:116
namespace ns_CombatBehaviorController_AbortThreads {
class BSScrapArrayAllocator {
public:
    void Deallocate() throw();
    ScrapHeap* heap;
    void** data;
    uint32_t capacity;
};

struct ScrapPtrArray : BSScrapArrayAllocator {
    BSTArrayBase entries;
};

struct Item {
    char pad[1];
};

struct CombatBehaviorController {
    char pad00[0x60];
    CombatBehaviorThread* pDefaultThread;               // 0x60

    void CombatBehaviorController_AbortThreads(void* key);
};

void BSTArrayBase_ctor(BSTArrayBase*) throw();
void BSTArrayBase_dtor(BSTArrayBase*) throw();
void CombatBehaviorController_FindThreads(CombatBehaviorController* owner, void* source, void* key, ScrapPtrArray* out) throw();
void CombatBehaviorThread_Abort(void* item) throw();

void CombatBehaviorController::CombatBehaviorController_AbortThreads(void* apNode)
{
    if (pDefaultThread)
    {
        ScrapPtrArray threadArray;
        threadArray.heap = 0;
        threadArray.data = 0;
        threadArray.capacity = 0;
        BSTArrayBase_ctor(&threadArray.entries);
        CombatBehaviorController_FindThreads(this, pDefaultThread, apNode, &threadArray);
        for (uint32_t i = 0; i < threadArray.entries.size; ++i)
            CombatBehaviorThread_Abort(threadArray.data[i]);
        if (threadArray.data)
        {
            threadArray.Deallocate();
            threadArray.entries.size = 0;
        }
        BSTArrayBase_dtor(&threadArray.entries);
    }
}
}   // namespace ns_CombatBehaviorController_AbortThreads

// @f4 0x1410bfc60  game/ai/combat/CombatBehaviorController.cpp:152
namespace ns_CombatBehaviorController_AddThread {
class CombatBehaviorResource;
class CombatController;
class CombatBehaviorThread;

// src: PC_PDB_2019 0x1410bfc60
struct BSTDefaultScatterTable;

// src: PC_PDB_2019 class name and size, reasoned field names for the scatter table.
template <class Key, class Value, class Traits>
class BSTHashMap {
    struct Entry;

    void* allocatorContext;
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    const Entry* sentinel;
    void* allocationContext;
    Entry* entries;
};

// src: PC_PDB_2019 0x1410bfc60
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // src: reasoned name, constructs one element in a reserved slot.
    void ConstructItem(uint32_t index, const T& value)
    {
        new (static_cast<T*>(data) + index) T(value);
    }
};

// src: PC_PDB_2019 0x1410bfc60
class CombatBehaviorController {
public:
    void AddThread(CombatBehaviorThread* apThread);
    void QueueThread(CombatBehaviorThread* apThread);

private:
    BSTHashMap<BSFixedString, CombatBehaviorResource*, BSTDefaultScatterTable> ResourceMap;
    BSTArray<CombatBehaviorThread*> ThreadArray;
    BSTArray<CombatBehaviorThread*> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
    uint32_t uiNextThreadID;
};

// src: reasoned name for the thread-local pointer to the currently executing behavior thread.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 0x1410bfc60
void CombatBehaviorController::AddThread(CombatBehaviorThread* apThread)
{
    CombatBehaviorThread* const& currentThread = CombatBehaviorController_pCurrentThread;
    uint32_t currentIndex = UINT32_MAX;
    if (CombatBehaviorController_pCurrentThread) {
        for (uint32_t i = 0; i < ThreadArray.size && currentIndex == UINT32_MAX; ++i) {
            if (static_cast<CombatBehaviorThread**>(ThreadArray.data)[i] == currentThread) {
                currentIndex = i;
            }
        }
    }

    const uint32_t lastIndex = ThreadArray.size - 1;
    // Q14: Read the capacity and buffer before calculating the insertion index.
    BSTArray<CombatBehaviorThread*>& threads = ThreadArray;
    const uint32_t capacity = threads.capacity;
    void* const items = ThreadArray.data;
    const uint32_t insertAfter = currentIndex < lastIndex ? currentIndex : lastIndex;
    const size_t index = insertAfter + 1;
    const BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&threads);
    if (threads.InsertUninitialized(allocator, items, capacity, static_cast<uint32_t>(index), sizeof(apThread))) {
        threads.ConstructItem(static_cast<uint32_t>(index), apThread);
    }

    if (CombatBehaviorController_pCurrentThread) {
        QueueThread(apThread);
    }
}
}   // namespace ns_CombatBehaviorController_AddThread

// @f4 0x1410bff20  game/ai/combat/CombatBehaviorController.cpp:188
namespace ns_CombatBehaviorController_QueueThread {
class CombatBehaviorThread;
extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern __declspec(thread) void* CombatBehaviorController_pCurrentThread;

struct ThreadStack {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct CombatBehaviorController {
    char pad0[0x48];
    ThreadStack currentThreadStack;
    void QueueThread(CombatBehaviorThread* thread);
};

void BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_Remove(ThreadStack* stack, uint32_t index, uint32_t count);
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);

void CombatBehaviorController::QueueThread(CombatBehaviorThread* apThread)
{
    if (CombatBehaviorController_pCurrentThread != 0) {
        ThreadStack* stack = &currentThreadStack;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < stack->base.size && index == 0xffffffff; ++i) {
            if (*(void**)((uint8_t*)stack->allocator.data + (size_t)i * 8) == apThread)
                index = i;
        }
        if (index != 0xffffffff) {
            BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_Remove(stack, index, 1);
        }
        uint32_t capacity = stack->allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&stack->allocator);
        uint32_t result = BSTArrayBase_AddUninitialized(&stack->base, functor, capacity, 8);
        if (result != 0xffffffff) {
            void** slot = (void**)((uint8_t*)stack->allocator.data + (size_t)result * 8);
            if (slot)
                *slot = apThread;
        }
    }
}
}   // namespace ns_CombatBehaviorController_QueueThread

// @f4 0x1410c0000  game/ai/combat/CombatBehaviorController.cpp:204
namespace ns_CombatBehaviorController_RemoveThread {
struct CombatBehaviorController {
    uint8_t unk00[0x30];
    uint64_t* ThreadArray_pBuffer;
    uint32_t ThreadArray_iAllocSize;
    uint32_t unk3C;
    BSTArrayBase base;
    void RemoveThread(uint64_t val);
};

void CombatBehaviorController::RemoveThread(uint64_t apThread) {
    uint32_t size = base.size;
    int32_t idx = -1;
    for (uint32_t i = 0; i < size && idx == -1; ++i) {
        if (ThreadArray_pBuffer[i] == apThread) {
            idx = (int32_t)i;
        }
    }
    if (idx != -1) {
        if (size == 1) {
            if (ThreadArray_pBuffer) {
                base.size = 0;
            }
        } else {
            base.MoveItems(ThreadArray_pBuffer, (uint32_t)idx, (uint32_t)(idx + 1), size - (uint32_t)idx - 1, sizeof(uint64_t));
            base.size--;
        }
    }
}
}   // namespace ns_CombatBehaviorController_RemoveThread

// @f4 0x1410c0090  game/ai/combat/CombatBehaviorController.cpp:214
namespace ns_CombatBehaviorController_GetThread {

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const { return static_cast<T*>(data); }
    T& operator[](unsigned int index) const { return begin()[index]; }
};

class CombatBehaviorController {
public:
    unsigned __int64 unk00, unk08, unk10, ResourceMap_pTerminator, unk20, ResourceMap_pTable;
    BSTArray<CombatBehaviorThread*> ThreadArray;
    BSTArray<CombatBehaviorThread*> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
    unsigned int uiNextThreadID;
    CombatBehaviorThread* GetThread(unsigned int auiThreadID) const;
};

// src: PC_PDB_2019 0x1410c0090
CombatBehaviorThread* CombatBehaviorController::GetThread(unsigned int auiThreadID) const {
    CombatBehaviorThread* found = 0;
    for (unsigned int index = 0; index < ThreadArray.size; ++index) {
        if (ThreadArray[index]->uiThreadID == auiThreadID) {
            found = ThreadArray[index];
            break;
        }
    }
    return found;
}
}   // namespace ns_CombatBehaviorController_GetThread

// @f4 0x1410c0210  game/ai/combat/CombatBehaviorController.cpp:247
namespace ns_CombatBehaviorController_GetResourcePriority {
// src: PC_PDB_2019 0x1410c0210
// Game/AI/Combat/CombatBehaviorController.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

class BSFixedString
{
public:
    bool operator==(const BSFixedString& kOther) const { return pData == kOther.pData; }

    void* pData;  // BSStringPool::Entry*
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return uiHash;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* QBuffer() const { return (T*)this->data; }
    T& operator[](unsigned int uiIndex) const { return QBuffer()[uiIndex]; }
    unsigned int QSize() const { return this->size; }
    bool QEmpty() const { return this->size == 0; }
    T& GetLast() const { return (*this)[this->size - 1]; }
};

class CombatBehaviorController;

class CombatBehaviorResource : public NiRefObject
{
public:
    CombatBehaviorController* pController;
    BSFixedString ResourceID;
    CombatBehaviorThread* pOwner;
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> InterruptedThreadStack;
    BSTArray<BSTTuple<unsigned int, CombatBehaviorThread*>, BSTArrayHeapAllocator> ThreadArray;
};

class CombatBehaviorController
{
public:
    unsigned int GetResourcePriority(const BSFixedString& arResourceID) const;

    BSTHashMap<BSFixedString, CombatBehaviorResource*, BSTDefaultScatterTable> ResourceMap;
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> ThreadArray;
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
    unsigned int uiNextThreadID;
};

unsigned int CombatBehaviorController::GetResourcePriority(const BSFixedString& arResourceID) const
{
    unsigned int uiPriority = 0;
    CombatBehaviorResource* presource;
    if (ResourceMap.GetValue(arResourceID, presource) && !presource->ThreadArray.QEmpty())
        uiPriority = presource->ThreadArray.GetLast().first;
    return uiPriority;
}
}   // namespace ns_CombatBehaviorController_GetResourcePriority

// @f4 0x1410c02c0  game/ai/combat/CombatBehaviorController.cpp:255
namespace ns_CombatBehaviorController_AddResource {
// Hashes the key.  src: traced callee
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* puiHash, uint64_t uKey, uint32_t uiSeed);
// Finds the key and stores the value, inserting a node when missing.
// src: traced callee
extern "C" bool BSTScatterTableKernel_SetAt_BSFixedString_CombatBehaviorResource_NoOpPreviousValueFunctor(void* pMap, void* pBuckets, uint32_t uiHash,
                              uint64_t* pKey, void** ppValue, bool* pbInserted);
// Grows the table.  src: traced callee
extern "C" void BSTScatterTableBase_Rehash_CombatBehaviorResource(void* pMap);

// The key/value entry the map stores.  src: reasoned name
struct CombatBehaviorResource {
    uint8_t m_pad00[0x18];
    uint64_t ResourceID;   // +0x18
};

// The hash table embedded at +0x08.  src: reasoned name
struct Map {
    uint8_t m_pad00[0x20];
    void* pTable;   // +0x20
};

// The owner of the table.  src: reasoned name
struct CombatBehaviorController {
    uint8_t m_pad00[0x08];
    Map m_kMap8;   // +0x08
    void AddResource(CombatBehaviorResource* pEntry);
};

// Registers the entry in the table, growing it until the insert succeeds.
// src: reasoned name
void CombatBehaviorController::AddResource(CombatBehaviorResource* apResource)
{
    Map* pMap = (Map*)((char*)this + 8);
    bool bInserted;
    uint64_t* pKey = &apResource->ResourceID;
    uint32_t uiHash;
    BSCRC32_GenerateCRC_uint64(&uiHash, *pKey, 0);
    uint32_t uiH = uiHash;

    while (!BSTScatterTableKernel_SetAt_BSFixedString_CombatBehaviorResource_NoOpPreviousValueFunctor(pMap, pMap->pTable, uiH, pKey, (void**)&apResource, &bInserted))
        BSTScatterTableBase_Rehash_CombatBehaviorResource(pMap);
}
}   // namespace ns_CombatBehaviorController_AddResource

// @f4 0x1410c0360  game/ai/combat/CombatBehaviorController.cpp:262
namespace ns_CombatBehaviorController_RemoveResource {
struct CombatBehaviorResource { char unk00[0x18]; uint64_t ResourceID; };
struct CombatBehaviorController {
    char unk00[8];
    struct Buckets { char unk00[0x20]; void* table; } buckets;
    bool RemoveResource(CombatBehaviorResource* key);
};
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_CombatBehaviorResource(void* self, void* table, uint32_t tag, void* key, void* context);
}
bool CombatBehaviorController::RemoveResource(CombatBehaviorResource* key) {
    char ctx; uint32_t tag;
    CombatBehaviorController::Buckets* buckets = &this->buckets;
    BSCRC32_GenerateCRC_uint64(&tag, key->ResourceID, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_CombatBehaviorResource(buckets, buckets->table, tag, &key->ResourceID, &ctx);
}
}   // namespace ns_CombatBehaviorController_RemoveResource

// @f4 0x1410c03c0  game/ai/combat/CombatBehaviorController.cpp:270
namespace ns_CombatBehaviorController_SaveGame {
const char* BSFixedString_QString(const BSFixedString* key);

class BGSSaveFormBuffer;
class CombatBehaviorThread;
class CombatBehaviorResource;

// src: PDB 1.10.155
class BGSSaveGameBuffer
{
public:
    void SaveVariableSizedValue(uint32_t value);
    void SaveString(const char* string, uint32_t flags);

    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = iBufferPosition + sizeof(T);
        if (size > iBufferSize)
            ExpandBuffer(size);
        *reinterpret_cast<T*>(pBuffer + iBufferPosition) = value;
        iBufferPosition = size;
    }

    template <class T>
    void WriteValueFenced(T value)
    {
        std::atomic_signal_fence(std::memory_order_seq_cst);
        const uint32_t size = iBufferPosition + sizeof(T);
        if (size > iBufferSize)
            ExpandBuffer(size);
        *reinterpret_cast<T*>(pBuffer + iBufferPosition) = value;
        iBufferPosition = size;
    }

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i)
        {
            if (sizeof(T) > 16)
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            else
                WriteValueFenced(value);
        }
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    void* __vftable;         // 00
    char* pBuffer;           // 08
    uint32_t iBufferSize;    // 10
    uint32_t iBufferPosition;// 14
};

// src: PDB 1.10.155
#pragma pack(push, 1)
#pragma pack(pop)

// src: PC_PDB_2019 0x1410c03c0
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    BGSSaveLoadFormHeader Header; // 18
    TESForm* pForm;                  // 28
};

// src: PDB 1.10.155
class CombatBehaviorThread
{
public:
    static void Save(BGSSaveFormBuffer* apSaveGameBuffer, CombatBehaviorThread* pThread);

    uint8_t pad00[0x154];
    uint32_t uiThreadID;          // 154
};

// src: PDB 1.10.155
class CombatBehaviorResource
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: reasoned (one slot of the controller's resource map)
struct BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr
{
    BSFixedString Key;                       // 00
    CombatBehaviorResource* Value;           // 08
    BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* pNext;                 // 10
};

// src: PDB 1.10.155
struct BSTHashMap
{
    uint8_t pad00[8];                        // 00
    uint8_t gap08;                           // 08
    uint8_t pad09[3];                        // 09
    uint32_t uiSize;                         // 0c
    uint32_t uiFree;                         // 10
    uint32_t uiLastFree;                     // 14
    BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* pTerminator;           // 18
    uint8_t pad20[8];                        // 20
    BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* pTable;                // 28
};

// src: reasoned (a reading position over the map's slot array)
struct ScatterCursor
{
    BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* entry; // 00
    BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* stop;  // 08

    ScatterCursor() : entry(nullptr), stop(nullptr) {}

    void seek()
    {
        while (keepSeeking(entry, stop))
            ++entry;
    }

private:
    static bool keepSeeking(BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* current, BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* stop)
    {
        return current < stop && current->pNext == nullptr;
    }
};

static ScatterCursor tableBegin(const BSTHashMap* table)
{
    BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* entries = table->pTable;
    ScatterCursor it;
    if (entries != nullptr)
    {
        it.entry = entries;
        it.stop = &entries[table->uiSize];
        it.seek();
    }
    return it;
}

static ScatterCursor tableEnd(const BSTHashMap* table)
{
    BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* entries = table->pTable;
    ScatterCursor it;
    if (entries != nullptr)
    {
        it.entry = &entries[table->uiSize];
        it.stop = it.entry;
    }
    return it;
}

// src: PC_PDB_2019 0x1410c03c0
class CombatBehaviorController
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    BSTHashMap ResourceMap;                                   // 00
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> ThreadArray;         // 30
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> CurrentThreadStack;// 48
    CombatBehaviorThread* pDefaultThread;                             // 60
    CombatController* pCombatController;                                          // 68
    uint32_t uiNextThreadID;                                          // 70
};

// src: PC_PDB_2019 0x1410c03c0
void CombatBehaviorController::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    uint32_t uithreadID;
    apSaveGameBuffer->WriteValue(uiNextThreadID);

    bool bhasDefaultThread = pDefaultThread != nullptr;
    apSaveGameBuffer->Write(bhasDefaultThread);

    if (pDefaultThread != nullptr)
        CombatBehaviorThread::Save(apSaveGameBuffer, pDefaultThread);

    const BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator>* pArray = &ThreadArray;
    uint32_t saveGameArrayCount = pArray ? ThreadArray.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(saveGameArrayCount);

    for (uint32_t i = 0; i < saveGameArrayCount; ++i)
    {
        uithreadID = static_cast<CombatBehaviorThread**>(ThreadArray.data)[i]->uiThreadID;
        apSaveGameBuffer->Write(uithreadID);
    }

    apSaveGameBuffer->SaveVariableSizedValue(ResourceMap.uiSize - ResourceMap.uiFree);

    ScatterCursor current = tableBegin(&ResourceMap);
    ScatterCursor last = tableEnd(&ResourceMap);

    for (;;)
    {
        if (current.entry == last.entry)
            break;
        apSaveGameBuffer->SaveString(BSFixedString_QString(&current.entry->Key), 0);
        current.entry->Value->SaveGame(apSaveGameBuffer);
        do
        {
            ++current.entry;
        } while (current.entry < current.stop && current.entry->pNext == nullptr);
    }
}
}   // namespace ns_CombatBehaviorController_SaveGame

// @f4 0x1410c0a50  game/ai/combat/CombatBehaviorController.cpp:137
namespace ns_CombatBehaviorController_FindThreads {
// src: PC_PDB_2019 0x1410c0a50


// The storage of a small array: the elements live in the inline buffer until they outgrow it.
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    uint32_t capacity;                      // 0x00 bit 31: the elements are in the inline buffer
    uint32_t pad;                           // 0x04
};

template <uint32_t Size>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    enum
    {
        InlineFlag = 0x80000000u
    };

    void* GetData()
    {
        return (capacity & InlineFlag) ? m_storage.buffer : m_storage.data;
    }

private:
    union Storage
    {
        void*   data;                       // 0x08 the heap block
        uint8_t buffer[Size];               // 0x08 the inline elements
    } m_storage;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T operator[](uint32_t index)
    {
        return *(static_cast<T*>(static_cast<Allocator*>(this)->GetData()) + index);
    }
};

template <class T, int Count>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * Count> >
{
};

// The allocator of a scratch array: the block comes from the thread's scratch heap.
class BSScrapArrayAllocator
{
public:
    uint32_t GetCapacity() const { return m_capacity; }
    void* GetData() const { return m_data; }

private:
    ScrapHeap*    m_heap;                        // 0x00
    void*    m_data;                        // 0x08
    uint32_t m_capacity;                    // 0x10
    uint32_t pad;                           // 0x14
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    uint32_t Add(T aValue)
    {
        BSScrapArrayAllocator* allocator = this;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(allocator);
        uint32_t index = this->AddUninitialized(functor, allocator->GetCapacity(), static_cast<uint32_t>(sizeof(T)));

        if (index != 0xFFFFFFFFu)
        {
            T* pItem = static_cast<T*>(allocator->GetData()) + index;
            if (pItem)
                *pItem = aValue;
        }

        return index;
    }
};

// One thread of a behavior tree: the nodes it executes and the threads it drives.
class CombatBehaviorThread
{
public:
    bool ContainsNode(CombatBehaviorTreeNode const* apNode) const;

    uint32_t GetChildCount() { return ChildThreadArray.size; }
    CombatBehaviorThread* GetChild(uint32_t index) { return ChildThreadArray[index]; }

private:
    uint8_t m_reserved[0x168];
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;     // 0x168
};

class CombatBehaviorController
{
protected:
    void FindThreads(CombatBehaviorThread* apThread, CombatBehaviorTreeNode const* apNode,
                     BSScrapArray<CombatBehaviorThread*>& arThreadArray) const;
};

void CombatBehaviorController::FindThreads(CombatBehaviorThread* apThread, CombatBehaviorTreeNode const* apNode,
                                           BSScrapArray<CombatBehaviorThread*>& arThreadArray) const
{
    if (apThread->ContainsNode(apNode))
    {
        arThreadArray.Add(apThread);
        return;
    }

    for (uint32_t i = 0; i < apThread->GetChildCount(); ++i)
        FindThreads(apThread->GetChild(i), apNode, arThreadArray);
}
}   // namespace ns_CombatBehaviorController_FindThreads

// @f4 0x1410c0b30  game/ai/combat/CombatBehaviorController.cpp:381
namespace ns_CombatBehaviorController_GetCurrentCombatState {
class CombatState;
// src: reasoned name
struct Leaf {
    char unknown000[0x48];
    void* value;
};

// src: reasoned name
struct Branch {
    char unknown000[0x68];
    Leaf* leaf;
};

// The per-thread context.  src: reasoned name
struct ThreadContext {
    char unknown000[0x158];
    Branch* branch;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;

// The current thread's leaf value.
void* CombatBehaviorController_GetCurrentCombatState()
{
    return CombatBehaviorController_pCurrentThread->branch->leaf->value;
}
}   // namespace ns_CombatBehaviorController_GetCurrentCombatState

// @f4 0x1410c0b70  game/ai/combat/CombatBehaviorController.cpp:388
namespace ns_CombatBehaviorController_GetCurrentCombatInventory {
class CombatInventory;
// src: reasoned name
struct Leaf {
    char unknown000[0x50];
    void* value;
};

// src: reasoned name
struct Branch {
    char unknown000[0x68];
    Leaf* leaf;
};

// The per-thread context.  src: reasoned name
struct ThreadContext {
    char unknown000[0x158];
    Branch* branch;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;

// The current thread's leaf value.
void* CombatBehaviorController_GetCurrentCombatInventory()
{
    return CombatBehaviorController_pCurrentThread->branch->leaf->value;
}
}   // namespace ns_CombatBehaviorController_GetCurrentCombatInventory

// @f4 0x1410c0bb0  game/ai/combat/CombatBehaviorController.cpp:395
namespace ns_CombatBehaviorController_GetCurrentCombatGroup {
class CombatGroup;
// src: reasoned name
struct Leaf {
    char unknown000[0x40];
    void* value;
};

// src: reasoned name
struct Branch {
    char unknown000[0x68];
    Leaf* leaf;
};

// The per-thread context.  src: reasoned name
struct ThreadContext {
    char unknown000[0x158];
    Branch* branch;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;

// The current thread's leaf value.
void* CombatBehaviorController_GetCurrentCombatGroup()
{
    return CombatBehaviorController_pCurrentThread->branch->leaf->value;
}
}   // namespace ns_CombatBehaviorController_GetCurrentCombatGroup

// @f4 0x1410c0bf0  game/ai/combat/CombatBehaviorController.cpp:402
namespace ns_CombatBehaviorController_GetCurrentCombatStyle {
class TESCombatStyle;
// src: reasoned name
struct Leaf {
    char unknown000[0x80];
    void* value;
};

// src: reasoned name
struct Branch {
    char unknown000[0x68];
    Leaf* leaf;
};

// The per-thread context.  src: reasoned name
struct ThreadContext {
    char unknown000[0x158];
    Branch* branch;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;

// The current thread's leaf value.
void* CombatBehaviorController_GetCurrentCombatStyle()
{
    return CombatBehaviorController_pCurrentThread->branch->leaf->value;
}
}   // namespace ns_CombatBehaviorController_GetCurrentCombatStyle

// @f4 0x1410c0c30  game/ai/combat/CombatBehaviorController.cpp:409
namespace ns_CombatBehaviorController_GetCurrentCombatController {
extern __declspec(thread) uint64_t CombatBehaviorController_pCurrentThread;

uint64_t CombatBehaviorController_GetCurrentCombatController()
{
    const uint64_t value241 = CombatBehaviorController_pCurrentThread;
    const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value241 + 0x158);
    const uint64_t value351 = *reinterpret_cast<const uint64_t*>(value281 + 0x68);
    return value351;
}
}   // namespace ns_CombatBehaviorController_GetCurrentCombatController

// @f4 0x1410c0c60  game/ai/combat/CombatBehaviorController.cpp:416
namespace ns_CombatBehaviorController_GetCurrentCombatBlackboard {
class CombatBlackboard;
// src: reasoned name
struct Leaf {
    char unknown000[0x58];
    void* value;
};

// src: reasoned name
struct Branch {
    char unknown000[0x68];
    Leaf* leaf;
};

// The per-thread context.  src: reasoned name
struct ThreadContext {
    char unknown000[0x158];
    Branch* branch;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;

// The current thread's leaf value.
void* CombatBehaviorController_GetCurrentCombatBlackboard()
{
    return CombatBehaviorController_pCurrentThread->branch->leaf->value;
}
}   // namespace ns_CombatBehaviorController_GetCurrentCombatBlackboard

// @f4 0x1410c0d60  game/ai/combat/CombatBehaviorController.cpp:431
struct UnkStruct {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
    uint64_t unk_field_59;
    uint64_t unk_field_60;
    uint64_t unk_field_61;
    uint64_t unk_field_62;
    uint64_t unk_field_63;
    uint64_t unk_field_64;
    uint64_t unk_field_65;
    uint64_t unk_field_66;
    uint64_t unk_field_67;
    uint64_t unk_field_68;
    uint64_t unk_field_69;
    uint64_t unk_field_70;
    uint64_t unk_field_71;
    uint64_t unk_field_72;
    uint64_t unk_field_73;
    uint64_t unk_field_74;
    uint64_t unk_field_75;
    uint64_t unk_field_76;
    uint64_t unk_field_77;
    uint64_t unk_field_78;
    uint64_t unk_field_79;
    uint64_t unk_field_80;
    uint64_t unk_field_81;
    uint64_t unk_field_82;
    uint64_t unk_field_83;
    uint64_t unk_field_84;
    uint64_t unk_field_85;
    uint64_t unk_field_86;
    uint64_t unk_field_87;
    uint64_t unk_field_88;
    uint64_t unk_field_89;
    uint64_t unk_field_90;
    uint64_t unk_field_91;
    uint64_t unk_field_92;
    uint64_t unk_field_93;
    uint64_t unk_field_94;
    uint64_t unk_field_95;
    uint64_t unk_field_96;
    uint64_t unk300;
};

extern "C" UnkStruct* CombatBehaviorController_GetCurrentAttacker();

extern "C" uint64_t CombatBehaviorController_GetCurrentAttackerProcess()
{
    UnkStruct* ptr = CombatBehaviorController_GetCurrentAttacker();
    return ptr->unk300;
}

// @f4 0x1410c0d90  game/ai/combat/CombatBehaviorController.cpp:286
namespace ns_CombatBehaviorController_lambda_48cbd7fd_operator_call {
extern "C" void* BSFixedString_QString(void* value);
extern "C" void BGSSaveGameBuffer_SaveString(void* owner, void* value, uint32_t flags);
extern "C" void CombatBehaviorResource_SaveGame(void* owner, void* value);

// A small holder whose first field points at a pointer slot.
// src: reasoned name
struct Holder {
    void** apSaveGameBuffer;  // +0x00
};

// Publishes the converted value to two owners and reports success.
// src: reasoned name
int PublishValue(Holder* self, void* resourceID, Holder* presource)
{
    void* converted = BSFixedString_QString(resourceID);
    BGSSaveGameBuffer_SaveString(*self->apSaveGameBuffer, converted, 0);
    CombatBehaviorResource_SaveGame(presource->apSaveGameBuffer, *self->apSaveGameBuffer);
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorController_lambda_48cbd7fd_operator_call

// @f4 0x1410c0de0  game/ai/combat/CombatBehaviorController.cpp:293
namespace ns_BuildThreadMap {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
class BSTScatterTableScrapAllocator {
public:
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1410c1650
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(typename Kernel::Key key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class CombatBehaviorThread;

template <class T, uint32_t InlineCount>
class BSTSmallArrayHeapAllocator {
public:
    const T* GetData() const
    {
        return (capacity & 0x80000000u) ? reinterpret_cast<const T*>(inlineBuffer) : data;
    }

    uint32_t capacity;
    uint32_t pad04;
    union {
        T* data;
        uint8_t inlineBuffer[sizeof(T) * InlineCount];
    };
};

template <class T, uint32_t InlineCount>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, InlineCount>, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return this->GetData()[index]; }
};

class CombatBehaviorThread {
public:
    uint64_t unk000[42];
    uint32_t Flags_Flags;
    uint32_t uiThreadID;
    CombatBehaviorThread* pController;
    CombatBehaviorThread* pParentThread;
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;
};

template <class K, class V>
class BSTScrapHashMap : public BSTHashMap<K, V, BSTDefaultScatterTable> {
public:
    void SetAt(K key, const V& value) { this->table.SetAt(key, value); }
};

// src: PC_PDB_2019 0x1410c0de0
void BuildThreadMap(BSTScrapHashMap<unsigned int, CombatBehaviorThread*>& arMap, CombatBehaviorThread* apThread)
{
    arMap.SetAt(apThread->uiThreadID, apThread);
    for (uint32_t i = 0; i < apThread->ChildThreadArray.size; ++i)
        BuildThreadMap(arMap, apThread->ChildThreadArray[i]);
}
}   // namespace ns_BuildThreadMap

// @f4 0x1410c0ed0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorController_lambda_59d9ef57_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool CombatBehaviorController_lambda_59d9ef57_operator_call(HandleOwner* owner, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
    void* entry = aHandle->pEntry;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_CombatBehaviorController_lambda_59d9ef57_operator_call

// @f4 0x1410c0f50  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorController_lambda_ae229ba8_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_BSAnimationDBData* appObject)
{
	if (appObject->pEntry)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, appObject->pEntry, *apValue);
	return false;
}

// @f4 0x1410c0fe0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorController_lambda_9e108224_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatBehaviorController_lambda_9e108224_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorController_lambda_9e108224_operator_call

// @f4 0x1410c1000  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorController_lambda_9e108224_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatBehaviorController_lambda_9e108224_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorController_lambda_9e108224_helper_func_cdecl

// @f4 0x1410c1050  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorController_lambda_716294d8_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t Ctrl;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatBehaviorController_lambda_716294d8_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->Ctrl & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->Ctrl;
    }
    return true;
}
}   // namespace ns_CombatBehaviorController_lambda_716294d8_operator_call

// @f4 0x1410c10a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorController_lambda_716294d8_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorController_lambda_716294d8_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatBehaviorController_lambda_716294d8_helper_func_cdecl

// @f4 0x1410c1100  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_CombatBehaviorThread_BSTArrayHeapAllocator {
// A BSTArray of pointers: the heap block, its capacity and the element count.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

bool BSTArrayBase_SetAllocSize(uint32_t* count, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>* allocator,
                  uint32_t capacity, uint32_t requested, uint32_t elementSize);

// Grows the array so that additionalCount more pointers fit, if they do not already.
void AllocateSufficient_CombatBehaviorThread_BSTArrayHeapAllocator(PointerArray* arArray, uint32_t auiNumToAdd)
{
    uint32_t requested = arArray->size + auiNumToAdd;
    if (requested > arArray->capacity)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(arArray);
        BSTArrayBase_SetAllocSize(&arArray->size, &allocator, arArray->capacity, requested, sizeof(void*));
    }
}
}   // namespace ns_AllocateSufficient_CombatBehaviorThread_BSTArrayHeapAllocator

// @f4 0x1410c1140  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_CombatBehaviorResource {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/dtor names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }
    const char* pData;
};

struct BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr
{
    BSFixedString Key;
    uint64_t Value;
    BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* pNext;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* sentinel;
};

// src: reasoned name (BSTScatterTable remove keyed by BSFixedString: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove(ScatterTable* table, BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* apTable, uint32_t auiHashValue, const BSFixedString* arKey)
{
    bool bresult = false;
    if (apTable) {
        BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* pentry = &apTable[auiHashValue & (table->capacity - 1)];
        if (pentry->pNext) {
            BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* previous = 0;
            do {
                if (pentry->Key == *arKey) {
                    bresult = true;
                    BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* pfree = pentry->pNext;
                    if (pfree == table->sentinel) {
                        if (previous)
                            previous->pNext = table->sentinel;
                        pentry->pNext = 0;
                        pentry->Key.~BSFixedString();
                    } else {
                        pentry->pNext = 0;
                        pentry->Key.~BSFixedString();
                        memcpy_s(pentry, sizeof(*pentry), pfree, sizeof(*pentry));
                        pfree->pNext = 0;
                    }
                    ++table->free;
                } else {
                    previous = pentry;
                    pentry = pentry->pNext;
                }
            } while (!bresult && pentry != table->sentinel);
        }
    }
    return bresult;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_CombatBehaviorResource

// @f4 0x1410c12a0  bscore/bstarrayalg.h:197
namespace ns_Find_CombatBehaviorThread_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_CombatBehaviorThread_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_CombatBehaviorThread_ArrayEqualFunctor

// @f4 0x1410c12f0  bscore/bstarrayalg.h:220
namespace ns_Find_CombatBehaviorThread_BSTArrayHeapAllocator_CombatBehaviorThread {
struct BSTArray_CombatBehaviorThread_ptr {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_CombatBehaviorThread_BSTArrayHeapAllocator_CombatBehaviorThread(BSTArray_CombatBehaviorThread_ptr* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_CombatBehaviorThread_BSTArrayHeapAllocator_CombatBehaviorThread

// @f4 0x1410c1350  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_CombatBehaviorResource {
extern "C" void BGSSaveGameBuffer_SaveString(void* object, void* value, int32_t arg);
extern "C" void CombatBehaviorResource_SaveGame(void* object, void* context);
extern "C" void* BSFixedString_QString(void* element);

// One entry of a reference array.  src: reasoned name
struct BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr
{
    void* Key;     // 0x00
    void* Value;       // 0x08
    void* pNext;     // 0x10
};

// The array of references walked by the routine.  src: reasoned name
struct BSTScatterTableBase
{
    uint8_t m_auGap00[4];
    uint32_t uiSize;          // 0x04
    uint8_t m_auGap08[0x18];
    BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* pTable;     // 0x20
};

// The end of the array, or NULL when it has no storage.  src: reasoned name
inline BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* GetRefEnd(BSTScatterTableBase* self)
{
    BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* data = self->pTable;
    return data ? data + self->uiSize : NULL;
}

// An entry whose target is still unset is not a live entry.  src: reasoned name
inline bool IsUnset(BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* element, BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* end)
{
    return element < end && element->pNext == NULL;
}

// src: reasoned name — applies the context to every live entry of the array.
void BSTScatterTableBase_ForEachImpl_CombatBehaviorResource(BSTScatterTableBase* self, void*** aFunctor)
{
    BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* element = NULL;
    BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* end = NULL;
    if (self->pTable)
    {
        element = self->pTable;
        end = self->pTable + self->uiSize;
        while (IsUnset(element, end))
            ++element;
    }

    BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* stop = GetRefEnd(self);
    while (element != stop)
    {
        BGSSaveGameBuffer_SaveString(**aFunctor, BSFixedString_QString(element), 0);
        CombatBehaviorResource_SaveGame(element->Value, **aFunctor);

        do
        {
            ++element;
        } while (element < end && element->pNext == NULL);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_CombatBehaviorResource

// @f4 0x1410c1410  bscore/BSTScatterTable.h:342
struct ScatterLookupEntry {
    uintptr_t Key;
    void* Value;
    ScatterLookupEntry* pNext;
};

struct ScatterLookupTable {
    uint32_t unknown00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterLookupEntry* pTerminator;
};

// src: reasoned name from the masked hash lookup and collision chain.
bool FindScatterValue(const ScatterLookupTable* table, const ScatterLookupEntry* entries,
                      uint32_t hash, const uintptr_t& key, void*& value)
{
    const ScatterLookupEntry* match = nullptr;
    if (entries) {
        const ScatterLookupEntry* entry = &entries[hash & (table->uiSize - 1)];
        if (entry && entry->pNext) {
            const uintptr_t searchKey = key;
            do {
                if (entry->Key == searchKey) {
                    match = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != table->pTerminator);
        }
    }

    const bool found = match != nullptr;
    if (found) {
        value = match->Value;
    }
    return found;
}

// @f4 0x1410c1480  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_CombatBehaviorController_2 {
struct BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr
{
	uint32_t Key;
	void* Value;
	BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* pNext;
};

struct BSTScatterTableKernel
{
	uint32_t unk00;
	uint32_t uiSize;
	uint64_t unk08;
	BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* pTerminator;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_CombatBehaviorController(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* found = NULL;
	if (apTable)
	{
		BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* entry = &apTable[auiHashValue & (table->uiSize - 1)];
		if (entry && entry->pNext)
		{
			do
			{
				if (entry->Key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->pNext;
			} while (entry && entry != table->pTerminator);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->Value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_CombatBehaviorController_2

// @f4 0x1410c14f0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_CombatBehaviorThread {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);
struct BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr {
    uint64_t key;
    uint64_t Value;
    BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* pNext;
};
struct BSTScatterTableBase {
    uint32_t u0;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint64_t pTerminator;
    void* pThreadScrapHeap;
    BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* pTable;
};
typedef void (*DestroyFn)(void*, void*);
void BSTScatterTableBase_KillTable_CombatBehaviorThread(BSTScatterTableBase* m, DestroyFn aFunctor, bool abFreeMemory) {
    BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* pentry = m->pTable;
    if (pentry) {
        uint32_t uisize = m->uiSize;
        while (uisize) {
            --uisize;
            if (pentry->pNext) {
                aFunctor(&pentry->key, &pentry->Value);
                pentry->pNext = 0;
            }
            ++pentry;
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(m->pThreadScrapHeap, m->pTable);
            m->uiSize = 0;
            m->pTable = 0;
        }
    } else {
        m->uiSize = 0;
    }
    m->uiFree = m->uiSize;
    m->uiLastFree = m->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_CombatBehaviorThread

// @f4 0x1410c1590  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_CombatBehaviorResource {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    void* field_18;
    Slot* pTable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_CombatBehaviorResource(BSTScatterTableBase* container, void (*aFunctor)(Slot*, void**), bool abFreeMemory)
{
    Slot* pentry = container->pTable;
    if (pentry) {
        uint32_t uisize = container->uiSize;
        if (uisize != 0) {
            do {
                --uisize;
                if (pentry->field_10) {
                    aFunctor(pentry, &pentry->field_08);
                    pentry->field_10 = 0;
                    BSFixedString_dtor(pentry);
                }
                ++pentry;
            } while (uisize != 0);
        }
        if (abFreeMemory) {
            void* memory = container->pTable;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->uiSize = 0;
            container->pTable = 0;
        }
    } else {
        container->uiSize = 0;
    }
    container->uiFree = container->uiSize;
    container->uiLastFree = container->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_CombatBehaviorResource

// @f4 0x1410c1650  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_CombatBehaviorController {
struct BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr
{
    uint32_t Key;
    uintptr_t Value;
    BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* pTerminator;
};

extern BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* BSTScatterTableKernel_GetNewEntry_CombatBehaviorThread(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* entry, BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* next, const uint32_t* key, const uintptr_t* value)
{
    entry->Key = *key;
    entry->Value = *value;
    entry->pNext = next;
}

inline BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* Find(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* start, const uint32_t* key)
{
    BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* entry = start;
    do {
        if (entry->Key == *key) {
            return entry;
        }
        entry = entry->pNext;
    } while (entry != table->pTerminator);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_CombatBehaviorController(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            Fill(phead, table->pTerminator, aKey, aValue);
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* found = Find(table, phead, aKey);
            if (found) {
                found->Value = *aValue;
                inserted = true;
            } else {
                BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* pentry = BSTScatterTableKernel_GetNewEntry_CombatBehaviorThread(table, entries);
                if (pentry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, phead->Key, 0);
                    BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
                    if (phead == pcoll) {
                        Fill(pentry, phead->pNext, aKey, aValue);
                        phead->pNext = pentry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                        pcoll->pNext = pentry;
                        Fill(phead, table->pTerminator, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_CombatBehaviorController

// @f4 0x1410c17c0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_CombatBehaviorResource_NoOpPreviousValueFunctor {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* pData;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr
{
	BSFixedString Key;           // 00
	void* Value;                 // 08
	BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* pNext;     // 10

	BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr(const BSFixedString& a_key, void* const& a_value, BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* a_next) :
		Key(a_key), Value(a_value), pNext(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_CombatBehaviorResource(BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* a_entry, BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* m_eolPtr;   // 10

	BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* BSTScatterTableKernel_GetNewEntry_CombatBehaviorResource(BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* Find(BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* a_start, const BSFixedString& a_key) const
	{
		BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* iter = a_start;
		do {
			if (iter->Key.pData == a_key.pData) {
				return iter;
			}
			iter = iter->pNext;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSFixedString_CombatBehaviorResource_NoOpPreviousValueFunctor(BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_BSFixedString_CombatBehaviorResource_NoOpPreviousValueFunctor(BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->pNext) {
			new (entry) BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* found = Find(entry, aKey);
			if (found) {
				found->Value = aValue;
				inserted = true;
			} else {
				BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* freeEntry = BSTScatterTableKernel_GetNewEntry_CombatBehaviorResource(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->Key.pData, 0);
					BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_CombatBehaviorResource(freeEntry, entry->pNext, aKey, aValue);
						entry->pNext = freeEntry;
					} else {
						BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* prev = home;
						while (prev->pNext != entry) {
							prev = prev->pNext;
						}
						memcpy_s(freeEntry, sizeof(BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr), entry, sizeof(BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr));
						prev->pNext = freeEntry;
						BSTScatterTableKernel_ConstructEntry_CombatBehaviorResource(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_CombatBehaviorResource_NoOpPreviousValueFunctor

// @f4 0x1410c1930  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_CombatBehaviorThread_CombatBehaviorController {
struct Key {
    uint32_t value;
};

struct BSTScatterTableBase {
    char field_00[0x20];
    void* pTable;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorController(BSTScatterTableBase* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_CombatBehaviorThread(BSTScatterTableBase* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_CombatBehaviorThread_CombatBehaviorController(BSTScatterTableBase* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorController(object, object->pTable, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_CombatBehaviorThread(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_CombatBehaviorThread_CombatBehaviorController

// @f4 0x1410c19c0  bscore/BSTScatterTable.h:1058
void BSTScatterTableBase_Rehash_CombatBehaviorResource(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSFixedString_CombatBehaviorResource_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSFixedString_CombatBehaviorResource_BSTScatterTableKernel(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_CombatBehaviorResource_NoOpPreviousValueFunctor(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_CombatBehaviorResource(table);
    }
}

// @f4 0x1410c1a50  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_CombatBehaviorThread_ctor {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_CombatBehaviorThread_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_CombatBehaviorThread_ctor

// @f4 0x1410c1a80  bscore/BSTArray.inl:43
namespace ns_BSTArray_CombatBehaviorThread_BSScrapArrayAllocator_ctor {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSTArray_CombatBehaviorThread_BSScrapArrayAllocator_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSTArray_CombatBehaviorThread_BSScrapArrayAllocator_ctor

// @f4 0x1410c1ab0  bscore/BSTArray.inl:56
namespace ns_BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_ctor_uint {
// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_ctor_uint(PointerEntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_ctor_uint

// @f4 0x1410c1b30  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_unsigned_int_CombatBehaviorThread_ctor {
// Not a PairOfUInt32: the PDB (PC_PDB_2019) shows BSTDefaultScrapScatterTable<unsigned int, CombatBehaviorThread*> here. A plain pair until the real type is written.
struct PairOfUInt32 {
    uint32_t uiSize;
    uint32_t uiFree;
};

// Vtable and engine-owned global state, referenced by their addresses.
extern char BSTScatterTableKernel_deadbeef_CombatBehaviorThread[];
extern int  MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

extern void  MemoryManager_UpdateInitState(void* a, void* b);
extern void* MemoryManager_GetThreadScrapHeap(void* a);

struct BSTDefaultScrapScatterTable {
    uint32_t unk00;
    PairOfUInt32 lock;
    uint32_t uiLastFree;
    void* pTerminator;
    void* data;
    uint64_t pTable;
};

// Builds a state object from the engine's shared resource table.
BSTDefaultScrapScatterTable* BSTDefaultScrapScatterTable_unsigned_int_CombatBehaviorThread_ctor(BSTDefaultScrapScatterTable* p) {
    p->pTerminator = BSTScatterTableKernel_deadbeef_CombatBehaviorThread;
    p->lock.uiSize = 0;
    p->lock.uiFree = 0;
    p->uiLastFree = 0;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void** dataSlot = &p->data;
    uint64_t* zeroSlot = &p->pTable;
    *dataSlot = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *zeroSlot = 0;
    return p;
}
}   // namespace ns_BSTDefaultScrapScatterTable_unsigned_int_CombatBehaviorThread_ctor

// @f4 0x1410c1bb0  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_CombatBehaviorThread {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_CombatBehaviorThread;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_CombatBehaviorThread(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_CombatBehaviorThread;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_CombatBehaviorThread

// @f4 0x1410c1c50  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_CombatBehaviorThread {
extern const char BSTScatterTableKernel_deadbeef_CombatBehaviorThread[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t pThreadScrapHeap;
    uint64_t pTable;
};

struct BSTScatterTableBase {
    int field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const void* pTerminator;
    Handle handle;
};

BSTScatterTableBase* BSTScatterTableBase_ctor_CombatBehaviorThread(BSTScatterTableBase* entry)
{
    entry->pTerminator = BSTScatterTableKernel_deadbeef_CombatBehaviorThread;
    entry->uiSize = 0;
    entry->uiFree = 0;
    entry->uiLastFree = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_CombatBehaviorThread

// @f4 0x1410c1ce0  bscore/BSTScatterTable.h:1611
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_CombatBehaviorResource(void* apArg1, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}

// @f4 0x1410c1d30  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_CombatBehaviorResource {
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr {
    const char* name;
    uint64_t Value;
    uint64_t pNext;

    BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* BSTScatterTableEntry_ctor_CombatBehaviorResource(uint64_t a, const void* s, const uint64_t& v);
};

BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr::BSTScatterTableEntry_ctor_CombatBehaviorResource(uint64_t apNext, const void* aKey, const uint64_t& aValue) {
    BSFixedString_ctor_2(&name, aKey);
    Value = aValue;
    pNext = apNext;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_CombatBehaviorResource

// @f4 0x1410c1dc0  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_CombatBehaviorThread {
struct BSTScatterTableScrapAllocator { ScrapHeap* pThreadScrapHeap; };   // the members used here

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_CombatBehaviorThread(BSTScatterTableScrapAllocator* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    apArg1->pThreadScrapHeap = reinterpret_cast<ScrapHeap*>(result);
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_CombatBehaviorThread

// @f4 0x1410c1e00  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_unsigned_int_CombatBehaviorThread_ctor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_CombatBehaviorThread;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_unsigned_int_CombatBehaviorThread_ctor(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_CombatBehaviorThread;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_unsigned_int_CombatBehaviorThread_ctor

// @f4 0x1410c1e70
namespace ns_BSScrapArray_CombatBehaviorThread_dtor {
struct BSScrapArray_CombatBehaviorThread_ptr {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_CombatBehaviorThread_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSScrapArray_CombatBehaviorThread_ptr* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSScrapArray_CombatBehaviorThread_ptr::BSScrapArray_CombatBehaviorThread_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_CombatBehaviorThread_dtor

// @f4 0x1410c1ea0  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatBehaviorThread_BSScrapArrayAllocator_dtor {
struct BSTArray_CombatBehaviorThread_ptr_BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_CombatBehaviorThread_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSTArray_CombatBehaviorThread_ptr_BSScrapArrayAllocator* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray_CombatBehaviorThread_ptr_BSScrapArrayAllocator::BSTArray_CombatBehaviorThread_BSScrapArrayAllocator_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_CombatBehaviorThread_BSScrapArrayAllocator_dtor

// @f4 0x1410c1ed0  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_dtor {
struct CombatBehaviorThread;  // CombatBehaviorThread
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator>
struct CombatBehaviorThreadPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatBehaviorThreadPtrArray::BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_dtor

// @f4 0x1410c1f70  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_CombatBehaviorThread {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    void* pThreadScrapHeap;
    Entry* pTable;
};

void BSTScatterTableKernel_NoOpFunctor_CombatBehaviorThread(void* entry, void* field);
void ScrapHeap_Deallocate(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void BSTScatterTableBase_dtor_CombatBehaviorThread(BSTScatterTableBase* table)
{
    Entry* entry = table->pTable;
    if (entry) {
        uint32_t remaining = table->uiSize;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_CombatBehaviorThread(entry, &entry->field_08);
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(table->pThreadScrapHeap, table->pTable);
        table->uiSize = 0;
        table->uiFree = 0;
        table->pTable = 0;
        table->uiLastFree = 0;
        return;
    }
    table->uiSize = 0;
    table->uiFree = 0;
    table->uiLastFree = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_CombatBehaviorThread

// @f4 0x1410c2010  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_CombatBehaviorResource {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct BSTScatterTableBase
{
    uint32_t unknown000;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint8_t unknown010[0x10];
    TableEntry* pTable;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_CombatBehaviorResource(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_CombatBehaviorResource(BSTScatterTableBase* table)
{
    TableEntry* entry = table->pTable;
    if (entry != NULL)
    {
        uint32_t remaining = table->uiSize;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_CombatBehaviorResource(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->pTable);
        table->uiSize = 0;
        table->uiFree = 0;
        table->pTable = NULL;
        table->uiLastFree = 0;
    }
    else
    {
        table->uiSize = 0;
        table->uiFree = 0;
        table->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_CombatBehaviorResource

// @f4 0x1410c2170  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* m_pObject;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_CombatBehaviorResource_operator_assign(RefCell42a* self, RefCounted42a* apObject)
{
    RefCounted42a* ptmp = self->m_pObject;

    if (ptmp != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->m_pObject = apObject;
        if (ptmp != NULL) {
            if (_InterlockedDecrement(&ptmp->m_uiRefCount) == 0) {
                ptmp->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}

// @f4 0x1410c2250
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CombatBehaviorThread {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_CombatBehaviorThread(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CombatBehaviorThread

// @f4 0x1410c22a0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_CombatBehaviorResource(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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

// @f4 0x1410c2310  bscore/BSTArray.inl:584
namespace ns_BSTArray_CombatBehaviorThread_BSScrapArrayAllocator_Add {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_CombatBehaviorThread_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& aValue)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t iindex = array->AddUninitialized(allocator, available, sizeof(aValue));
    if (iindex != uint32_t(-1))
    {
        new (array->elements + iindex) void*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_CombatBehaviorThread_BSScrapArrayAllocator_Add

// @f4 0x1410c2370  bscore/BSTArray.inl:584
namespace ns_BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_Add {
struct CombatBehaviorThread;  // CombatBehaviorThread

// BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator>
struct CombatBehaviorThreadPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(CombatBehaviorThread* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t CombatBehaviorThreadPtrArray::Add(CombatBehaviorThread* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(CombatBehaviorThread*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<CombatBehaviorThread**>(data)[iindex]) CombatBehaviorThread*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_Add

// @f4 0x1410c23d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_CombatBehaviorThread_BSScrapArrayAllocator_AddUninitialized {
struct CombatBehaviorThread;  // CombatBehaviorThread
class ScrapHeap;

// BSTArray<CombatBehaviorThread*, BSScrapArrayAllocator>
struct CombatBehaviorThreadPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatBehaviorThreadPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CombatBehaviorThread*));
}
}   // namespace ns_BSTArray_CombatBehaviorThread_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1410c2410  bscore/BSTArray.inl:731
namespace ns_BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_AddUninitialized {
struct CombatBehaviorThread;  // CombatBehaviorThread

// BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator>
struct CombatBehaviorThreadPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatBehaviorThreadPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CombatBehaviorThread*));
}
}   // namespace ns_BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1410c2450  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_CombatBehaviorResource {
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_CombatBehaviorResource(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_CombatBehaviorResource

// @f4 0x1410c2500  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatBehaviorThread_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_CombatBehaviorThread_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_CombatBehaviorThread_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_CombatBehaviorThread_BSScrapArrayAllocator_Clear

// @f4 0x1410c2530  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_Clear {
struct CombatBehaviorThread;  // CombatBehaviorThread

// BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator>
struct CombatBehaviorThreadPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatBehaviorThreadPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_Clear

// @f4 0x1410c2590  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_CombatBehaviorResource {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);


struct BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr {
    BSFixedString str;
    uint64_t Value;
    uint64_t pNext;
};

extern "C" void BSTScatterTableKernel_ConstructEntry_CombatBehaviorResource(BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* apEntry, uint64_t apNext, const void* aKey, const uint64_t* aValue)
{
    if (apEntry == nullptr) {
        return;
    }
    BSFixedString_ctor_2(&apEntry->str, aKey);
    uint64_t v = *aValue;
    apEntry->pNext = apNext;
    apEntry->Value = v;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_CombatBehaviorResource

// @f4 0x1410c25e0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_CombatBehaviorResource {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_CombatBehaviorResource(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_CombatBehaviorResource

// @f4 0x1410c26e0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_CombatBehaviorController_3 {
struct BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr {
    uint32_t Key;
    uint32_t pad04;
    uint64_t Value;
    BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* pNext;
};

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* pTerminator;

    BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* BSTScatterTableKernel_GetAt_CombatBehaviorController_2(BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_CombatBehaviorController_2(BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* presult = 0;
    if (apTable) {
        BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->pNext) {
            uint32_t k = aKey;
            do {
                if (pentry->Key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_CombatBehaviorController_3

// @f4 0x1410c2740  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_CombatBehaviorController_4 {
struct BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr
{
    void* Key;
    void* Value;
    BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* pNext;
};

struct EntryTable
{
    uint32_t state;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* sentinel;

    BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* BSTScatterTableKernel_GetAt_CombatBehaviorResource(BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* entries, uint32_t hash, void* const& key);
};

BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* EntryTable::BSTScatterTableKernel_GetAt_CombatBehaviorResource(BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* apTable, uint32_t aHashValue, void* const& aKey)
{
    BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* presult = 0;
    if (apTable)
    {
        BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* pentry = apTable + (size_t(capacity - 1) & aHashValue);
        if (pentry && pentry->pNext)
        {
            do
            {
                if (pentry->Key == aKey)
                {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != sentinel);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_CombatBehaviorController_4

// @f4 0x1410c27a0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_CombatBehaviorThread {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    HashMapEntry* pTerminator;
    uint64_t pThreadScrapHeap;
    HashMapEntry* pTable;
};

bool BSTScatterTableBase_GetAtImpl_CombatBehaviorThread(const BSTScatterTableBase* a_map, const uint32_t& aKey, void*& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);

    const HashMapEntry* found = 0;
    if (a_map->pTable) {
        const HashMapEntry* entry = &a_map->pTable[hash & (a_map->uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->pTerminator);
        }
    }

    bool result = found != 0;
    if (result) {
        aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_CombatBehaviorThread

// @f4 0x1410c2830  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_CombatBehaviorResource {
struct Key;
struct Value;

struct BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr
{
    const Key* key;
    Value* value;
    BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* pNext;
};

struct EntryTable
{
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* chainEnd;
    void* allocator;
    BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* entries;

    void Find(BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr*& found, BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* buckets, uint32_t hash, const Key* const& key) const
    {
        found = 0;
        if (buckets)
        {
            BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* entry = buckets + (size_t(capacity - 1) & size_t(hash));
            if (entry && entry->pNext)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != chainEnd);
            }
        }
    }
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const Key* key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_CombatBehaviorResource(const EntryTable* table, const Key* const& aKey, Value*& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
    BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* entry;
    table->Find(entry, table->entries, hash, aKey);
    bool found = entry != 0;
    if (found)
        aValue = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_CombatBehaviorResource

// @f4 0x1410c28e0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_CombatBehaviorThread {
// BSTScatterTableEntry<uint, CombatBehaviorThread*>: one slot of the hash table.
struct BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* pNext;
};

// BSTScatterTableKernel for keys uint and values CombatBehaviorThread*: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* GetNewEntry(BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* apTable)
{
    BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_CombatBehaviorThread

// @f4 0x1410c2940  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_CombatBehaviorResource {
struct ScatterTable
{
    uint32_t entryCount;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;

    ScatterEntry* BSTScatterTableKernel_GetNewEntry_CombatBehaviorResource(ScatterEntry* entries);
};

ScatterEntry* ScatterTable::BSTScatterTableKernel_GetNewEntry_CombatBehaviorResource(ScatterEntry* apTable)
{
    ScatterEntry* presult = 0;
    if (freeCount)
    {
        const uint32_t mask = capacity - 1;
        do
        {
            freeHint = (freeHint - 1) & mask;
            ScatterEntry* pentry = &apTable[freeHint];
            if (!pentry->next)
            {
                presult = pentry;
            }
        }
        while (!presult);
        --freeCount;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_CombatBehaviorResource

// @f4 0x1410c2a60  bscore/BSTArray.inl:1486
namespace ns_BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_InitialReserve {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_InitialReserve

// @f4 0x1410c2ae0  bscore/BSTArray.inl:745
namespace ns_BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_Insert {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_Insert(ItemArray* array, uint32_t aiIndex, void* const* aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool bres = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, aiIndex, sizeof(void*));
    if (bres) {
        void** element = static_cast<void**>(array->allocator.data) + aiIndex;
        if (element != nullptr) {
            *element = *aValue;
        }
    }
    return bres;
}
}   // namespace ns_BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_Insert

// @f4 0x1410c2b50  bscore/BSTArray.inl:1024
namespace ns_BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_InsertUninitialized {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_InsertUninitialized(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 8);
}
}   // namespace ns_BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_InsertUninitialized

// @f4 0x1410c2b90  bscore/BSTArray.inl:1478
namespace ns_BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_MoveItems {
struct CombatBehaviorThread;  // CombatBehaviorThread

// BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator>
struct CombatBehaviorThreadPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void CombatBehaviorThreadPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(CombatBehaviorThread*));
}
}   // namespace ns_BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_MoveItems

// @f4 0x1410c2bc0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_CombatBehaviorThread {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_CombatBehaviorThread()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_CombatBehaviorThread

// @f4 0x1410c2bd0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_CombatBehaviorResource()
{
}

// @f4 0x1410c2be0  bscore/BSTArray.inl:367
struct UnknownRecord
{
    int unk00;
    int unk04;
    int iAllocSize;
};
int BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_QAllocSize(const UnknownRecord* record)
{
    return record->iAllocSize;
}

// @f4 0x1410c2bf0  game/ai/combat/CombatBehaviorThread.h:110
namespace ns_CombatBehaviorThread_QChildThread {
struct CombatBehaviorThread {
    uint8_t pad0[0x168];
    uint32_t flags;
    uint32_t pad2;
    void* ChildThreadArray_ExtendedBuffer_Core_Buffer;
    void* QChildThread(uint32_t index);
};

void* CombatBehaviorThread::QChildThread(uint32_t auiIndex)
{
    void** base;
    if (flags & 0x80000000) {
        base = &ChildThreadArray_ExtendedBuffer_Core_Buffer;
    } else {
        base = (void**)ChildThreadArray_ExtendedBuffer_Core_Buffer;
    }
    return base[auiIndex];
}
}   // namespace ns_CombatBehaviorThread_QChildThread

// @f4 0x1410c2c20  game/ai/combat/CombatBehaviorThread.h:109
namespace ns_CombatBehaviorThread_QChildThreadCount {
struct CombatBehaviorThread {
    long long Stack_pBuffer;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long ContextPtr_pThread;
    long long unk130;
    long long pCurrentNode;
    long long pPreviousNode;
    long long unk148;
    long long unk150;
    long long pController;
    long long pParentThread;
    long long unk168;
    long long unk170;
    long long unk178;
    long long unk180;
    long long unk188;
    unsigned int ChildThreadArray_iSize;
    unsigned int QChildThreadCount();
};

unsigned int CombatBehaviorThread::QChildThreadCount()
{
    return ChildThreadArray_iSize;
}
}   // namespace ns_CombatBehaviorThread_QChildThreadCount

// @f4 0x1410c2c30  game/ai/combat/CombatBehaviorResource.h:55
namespace ns_CombatBehaviorResource_QID {
struct CombatBehaviorResource {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pController;
    void* ResourceID;
    void* QID();
};

void* CombatBehaviorResource::QID() {
    return &ResourceID;
}
}   // namespace ns_CombatBehaviorResource_QID

// @f4 0x1410c2c40  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_unsigned_int_CombatBehaviorThread_QKey(void* value)
{
    return value;
}

// @f4 0x1410c2c50  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_QKey_CombatBehaviorResource(void* value)
{
    return value;
}

// @f4 0x1410c2c60  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_CombatBehaviorThread(void* value)
{
    return value;
}

// @f4 0x1410c2c70  bscore/BSTScatterTable.h:77
namespace ns_BSTScatterTableEntry_QKey_CombatBehaviorResource {
void* BSTScatterTableEntry_QKey_CombatBehaviorResource(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_CombatBehaviorResource

// @f4 0x1410c2c80  game/ai/combat/CombatBehaviorThread.h:61
// CombatBehaviorThread_QPreviousNode: qword getter at far offset 0x140.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long CombatBehaviorThread_QPreviousNode(CombatBehaviorThread* self) { return reinterpret_cast<long long>(self->pPreviousNode); }

// @f4 0x1410c2c90  bscore/bsthashmap.h:309
namespace ns_BSTHashMapBase_QSize_CombatBehaviorResource {
struct BSTHashMapBase {
    char m_pad_0x0[0xc];
    int uiSize;
    int uiFree;
};
int BSTHashMapBase_QSize_CombatBehaviorResource(BSTHashMapBase* self) { return self->uiSize - self->uiFree; }
}   // namespace ns_BSTHashMapBase_QSize_CombatBehaviorResource

// @f4 0x1410c2ca0  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_CombatBehaviorResource {
struct BSTScatterTableBase
{
    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
};
unsigned int BSTScatterTableBase_QSizeImpl_CombatBehaviorResource(const BSTScatterTableBase* record)
{
    return record->uiSize - record->uiFree;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_CombatBehaviorResource

// @f4 0x1410c2cb0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_CombatBehaviorThread {
extern char BSTScatterTableKernel_deadbeef_CombatBehaviorThread;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_CombatBehaviorThread() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_CombatBehaviorThread() const
{
    return &BSTScatterTableKernel_deadbeef_CombatBehaviorThread;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_CombatBehaviorThread

// @f4 0x1410c2cc0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_CombatBehaviorResource {
extern char BSTScatterTableKernel_deadbeef_CombatBehaviorResource;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_CombatBehaviorResource() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_CombatBehaviorResource() const
{
    return &BSTScatterTableKernel_deadbeef_CombatBehaviorResource;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_CombatBehaviorResource

// @f4 0x1410c2cd0  game/ai/combat/CombatBehaviorThread.h:89
struct C {
    long long Stack_pBuffer;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long ContextPtr_pThread;
    long long unk130;
    long long pCurrentNode;
    long long pPreviousNode;
    long long unk148;
    unsigned char pad150;
    unsigned char pad151;
    unsigned char pad152;
    unsigned char pad153;
    unsigned int uiThreadID;
};

unsigned int CombatBehaviorThread_QThreadID(C* self)
{
    return self->uiThreadID;
}

// @f4 0x1410c2ce0  game/ai/combat/CombatBehaviorController.h:68
extern __declspec(thread) uint64_t CombatBehaviorController_pCurrentThread;

bool CombatBehaviorController_QUpdating()
{
    const uint64_t value261 = CombatBehaviorController_pCurrentThread;
    return value261 != static_cast<uint64_t>(0);
}

// @f4 0x1410c2d10  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_CombatBehaviorThread_QValue {
struct UnkObject {
    uint64_t unk00;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_unsigned_int_CombatBehaviorThread_QValue(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_CombatBehaviorThread_QValue

// @f4 0x1410c2d20  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_CombatBehaviorResource {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_QValue_CombatBehaviorResource(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_CombatBehaviorResource

// @f4 0x1410c2d30  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_CombatBehaviorThread {
struct UnkObject {
    uint64_t unk00;
    void* Value;
};

void* BSTScatterTableEntry_QValue_CombatBehaviorThread(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_CombatBehaviorThread

// @f4 0x1410c2d40  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_CombatBehaviorResource {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableEntry_QValue_CombatBehaviorResource(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_CombatBehaviorResource

// @f4 0x1410c2d50  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_CombatBehaviorThread {
struct BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr {
    uint32_t Key;
    uint8_t pad_key[12];
    BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* pNext;
};

extern "C" BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* ScrapHeap_Allocate(void* alloc, size_t size, size_t align);
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" void BSTScatterTableKernel_SetAt_CombatBehaviorController_2(void* table, BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* entries, uint32_t hash, BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* src);
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);

struct BSTScatterTableBase {
    uint32_t f00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    void* pThreadScrapHeap;
    BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* pTable;
    void Rehash();
};

static inline BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* AllocEntries(void* alloc, uint32_t n) {
    return ScrapHeap_Allocate(alloc, sizeof(BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr) * n, 0x10);
}

// Doubles scatter table capacity, clears buckets, and re-inserts active entries.
// src: reasoned name
void BSTScatterTableBase::Rehash()
{
    uint32_t uioldsize = uiSize;
    BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* poldTable = pTable;
    uint32_t uinewsize = uioldsize ? uioldsize * 2 : 8;
    BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* newEntries = AllocEntries(pThreadScrapHeap, uinewsize);
    uiSize = uinewsize;
    uiFree = uinewsize;
    pTable = newEntries;
    uiLastFree = uinewsize;
    if (newEntries != NULL && uinewsize != 0) {
        BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* p = newEntries;
        uint32_t n = uinewsize;
        do {
            p->pNext = NULL;
            ++p;
            --n;
        } while (n != 0);
    }
    if (poldTable != NULL) {
        BSTScatterTableEntry_unsigned_int_CombatBehaviorThread_ptr* pentry = poldTable;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->pNext != NULL) {
                uint32_t h;
                BSCRC32_GenerateCRC_2(&h, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_CombatBehaviorController_2(this, pTable, h, pentry);
            }
            ++pentry;
        }
        ScrapHeap_Deallocate(pThreadScrapHeap, poldTable);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_CombatBehaviorThread

// @f4 0x1410c2e20  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_CombatBehaviorResource {
struct BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr
{
	void* Key;
	void* Value;
	BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* pNext;
};

struct BSTScatterTableBase
{
	uint32_t unk00;
	uint32_t uiSize;
	uint32_t uiFree;
	uint32_t uiLastFree;
	BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* pTerminator;
	void* unk18;
	BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* pTable;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSFixedString_CombatBehaviorResource_BSTScatterTableHeapAllocator(BSTScatterTableBase* table, BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* entries, uint32_t hash, BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_CombatBehaviorResource(BSTScatterTableBase* table)
{
	uint32_t oldCapacity = table->uiSize;
	BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* poldTable = table->pTable;
	uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* entries = static_cast<BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, uinewsize * sizeof(BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr), 0, false));
	table->uiSize = uinewsize;
	table->uiFree = uinewsize;
	table->pTable = entries;
	table->uiLastFree = uinewsize;
	if (entries)
	{
		BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* slot = entries;
		for (uint32_t n = uinewsize; n != 0; --n)
		{
			slot->pNext = NULL;
			++slot;
		}
	}
	if (!poldTable)
		return;
	BSTScatterTableEntry_BSFixedString_CombatBehaviorResource_ptr* pentry = poldTable;
	uint32_t uioldsize = oldCapacity;
	while (uioldsize)
	{
		--uioldsize;
		if (pentry->pNext)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, pentry->Key, 0);
			BSTScatterTableKernel_SetAt_BSFixedString_CombatBehaviorResource_BSTScatterTableHeapAllocator(table, table->pTable, hash, pentry);
		}
		++pentry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_CombatBehaviorResource

// @f4 0x1410c2f30  bscore/BSTArray.inl:1040
namespace ns_BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_Remove {
void BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_Remove(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (aiHowMany == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, aiIndex, aiIndex + aiHowMany,
                                  array->elements.size - aiIndex - aiHowMany, 8);
        array->elements.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_Remove

// @f4 0x1410c2f90  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_CombatBehaviorResource {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_CombatBehaviorResource(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_CombatBehaviorResource(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_CombatBehaviorResource(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_CombatBehaviorResource

// @f4 0x1410c2fe0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_CombatBehaviorResource {
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_ConditionalRemoveAt_CombatBehaviorResource(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_CombatBehaviorResource(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* aKey)
{
    RemovedEntry functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_CombatBehaviorResource(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_CombatBehaviorResource

// @f4 0x1410c3000  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_CombatBehaviorResource {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_CombatBehaviorResource(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_CombatBehaviorResource(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_CombatBehaviorResource(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_CombatBehaviorResource

// @f4 0x1410c3060  bscore/BSTArray.inl:451
namespace ns_BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1410c30c0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_CombatBehaviorController_2 {

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_CombatBehaviorThread(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_CombatBehaviorController_2(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_CombatBehaviorThread(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_CombatBehaviorController_2

// @f4 0x1410c3210  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_CombatBehaviorResource_BSTScatterTableHeapAllocator {
struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_CombatBehaviorResource(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSFixedString_CombatBehaviorResource_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_CombatBehaviorResource(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_CombatBehaviorResource_BSTScatterTableHeapAllocator

// @f4 0x1410c3360  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_CombatBehaviorController(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_CombatBehaviorThread(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_CombatBehaviorThread_CombatBehaviorController_2(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorController(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorThread(map);
    }
}

// @f4 0x1410c33f0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_CombatBehaviorResource_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFixedString_CombatBehaviorResource_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_CombatBehaviorResource(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_CombatBehaviorResource_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_CombatBehaviorResource_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_CombatBehaviorResource(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_CombatBehaviorResource_BSTScatterTableHeapAllocator

// @f4 0x1410c3480  bscore/BSTArray.inl:380
namespace ns_BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t aiNewSize)
{
    bool bres = true;
    if (aiNewSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (aiNewSize == array->base.size) {
        bres = true;
    } else if (aiNewSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            bres = BSTArrayHeapAllocator_Allocate(&array->allocator, aiNewSize, 8);
        } else {
            bres = BSTArrayHeapAllocator_Reallocate(&array->allocator, aiNewSize, array->base.size, 0, 0, 8);
        }
    }
    if (bres) {
        array->base.size = aiNewSize;
    }
    return bres;
}
}   // namespace ns_BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_SetSize

// @f4 0x142abb9b0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorController {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorController();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorController() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorController);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorController

// @f4 0x142abb9e0  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorController {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorController()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorController

// @f4 0x142abb9f0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorController();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorController()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorController);
}

// @f4 0x142abba00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorController {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorController();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorController()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorController);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorController

// @f4 0x142abba10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorController {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorController();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorController()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorController);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorController

// @f4 0x142abba20  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatBehaviorController {
extern float DEG_1_CombatBehaviorController;
extern float DEG_15_CombatBehaviorController;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorController()
{
    DEG_15_CombatBehaviorController = DEG_1_CombatBehaviorController * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehaviorController

// @f4 0x142abba40  bscore/bscoremath.h:44
extern float DEG_TO_RAD_CombatBehaviorController;
extern float DEG_1_CombatBehaviorController;

void init_DEG_1_CombatBehaviorController()
{
    DEG_1_CombatBehaviorController = DEG_TO_RAD_CombatBehaviorController;
}

// @f4 0x142abba60  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatBehaviorController[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorController()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatBehaviorController, 0);
}

// @f4 0x142abba70  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorController {
extern float fHk2BSScaleSC_CombatBehaviorController;
extern float fBS2HkScaleSC_CombatBehaviorController;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorController()
{
    fBS2HkScaleSC_CombatBehaviorController = 1.0f / fHk2BSScaleSC_CombatBehaviorController;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorController

// @f4 0x142abba90  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorController {
extern float DEG_15_CombatBehaviorController;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorController;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorController()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorController = DEG_15_CombatBehaviorController;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorController

// @f4 0x142abbab0  bspathfinding/MovementDefines.h:205
extern float DEG_1_CombatBehaviorController;
extern float fSmallAngleS_CombatBehaviorController;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorController()
{
    fSmallAngleS_CombatBehaviorController = DEG_1_CombatBehaviorController;
}

// @f4 0x142abbad0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorController {
extern float DEG_1_CombatBehaviorController;
extern float fSmallAngleSpeedS_CombatBehaviorController;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorController()
{
    fSmallAngleSpeedS_CombatBehaviorController = DEG_1_CombatBehaviorController;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorController

// @f4 0x142abbaf0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorController {
extern float fBS2HkScaleSC_CombatBehaviorController;
extern float vBS2HkScaleSC_CombatBehaviorController;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorController;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorController;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorController()
{
	vBS2HkScaleSC_CombatBehaviorController = fBS2HkScaleSC_CombatBehaviorController;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorController = fBS2HkScaleSC_CombatBehaviorController;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorController = fBS2HkScaleSC_CombatBehaviorController;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorController

// @f4 0x142abbb20  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorController {
extern float fHk2BSScaleSC_CombatBehaviorController;
extern float vHk2BSScaleSC_CombatBehaviorController;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorController;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorController;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorController()
{
	vHk2BSScaleSC_CombatBehaviorController = fHk2BSScaleSC_CombatBehaviorController;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorController = fHk2BSScaleSC_CombatBehaviorController;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorController = fHk2BSScaleSC_CombatBehaviorController;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorController

// @f4 0x142beb340
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142beb3a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorController {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorController()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorController

// @f4 0x142beb3b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorController {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorController()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorController

// @f4 0x142beb3c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorController {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorController()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorController

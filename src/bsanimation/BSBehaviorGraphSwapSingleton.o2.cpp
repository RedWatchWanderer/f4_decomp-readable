// Functions of bsanimation/BSBehaviorGraphSwapSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include <atomic>

// @f4 0x1416f3220
namespace ns_BSBehaviorGraphSwapSingleton_dtor {
uint64_t IBehaviorGraphSymbolSwapSingleton_dtor(uint64_t);
uint64_t IBehaviorGraphSwapSingleton_dtor(uint64_t);

extern unsigned char BSBehaviorGraphSwapSingleton_vftable[];
extern unsigned char BSBehaviorGraphSwapSingleton_vftable_2[];
extern uint64_t BSTSingletonSDMBase_pinstanceS_100;

uint64_t BSBehaviorGraphSwapSingleton_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 8) - 0x8) = reinterpret_cast<uintptr_t>(BSBehaviorGraphSwapSingleton_vftable);
    *reinterpret_cast<uint64_t*>((arg1 + 8)) = reinterpret_cast<uintptr_t>(BSBehaviorGraphSwapSingleton_vftable_2);
    BSTSingletonSDMBase_pinstanceS_100 = 0;
    IBehaviorGraphSymbolSwapSingleton_dtor((arg1 + 8));
    return IBehaviorGraphSwapSingleton_dtor(arg1);
}
}   // namespace ns_BSBehaviorGraphSwapSingleton_dtor

// @f4 0x1416f32f0
namespace ns_BSBehaviorGraphSwapSingleton_KillSDM {
class DispatchInterface_41 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface_27 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern uint64_t BSTSingletonSDMBase_pinstanceS_100;
extern uint64_t IBehaviorGraphSwapSingleton_pInstance;
extern uint64_t IBehaviorGraphSymbolSwapSingleton_pInstance;
extern uint64_t BSTSingletonSDMBase_pinstanceS_329;

void BSBehaviorGraphSwapSingleton_KillSDM()
{
    const uint64_t value1 = BSTSingletonSDMBase_pinstanceS_100;
    IBehaviorGraphSwapSingleton_pInstance = static_cast<uint64_t>(0);
    IBehaviorGraphSymbolSwapSingleton_pInstance = static_cast<uint64_t>(0);
    if (value1 == 0) {
        const uint64_t value4 = BSTSingletonSDMBase_pinstanceS_329;
        if (value4 == 0) {
            return;
        }
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4);
        const uint64_t callResult1 = reinterpret_cast<DispatchInterface_41*>(value4)->Invoke(0);
        BSTSingletonSDMBase_pinstanceS_329 = static_cast<uint64_t>(0);
        return;
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_27*>(value1)->Invoke(0);
    BSTSingletonSDMBase_pinstanceS_100 = static_cast<uint64_t>(0);
    const uint64_t value7 = BSTSingletonSDMBase_pinstanceS_329;
    if (value7 == 0) {
        return;
    }
    reinterpret_cast<DispatchInterface_41*>(value7)->Invoke(0);
    BSTSingletonSDMBase_pinstanceS_329 = static_cast<uint64_t>(0);
    return;
}
}   // namespace ns_BSBehaviorGraphSwapSingleton_KillSDM

// @f4 0x1416f3d50
namespace ns_BSBehaviorGraphSwapSingleton_ReleaseAllSubGraphs {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

struct Entry
{
    char pad00[0x40];
    uint8_t pending;            // 0x40
    uint8_t started;            // 0x41
    char pad42[0x48 - 0x42];

    bool IsActive() const { return pending > 0 || started; }
};

struct ManagedArray
{
    Entry* entries;   // 0x00
    char pad08[0x10 - 0x08];
    uint32_t count;             // 0x10
    char pad14[0x28 - 0x14];
    BSSpinLock* lock;           // 0x28
};

void DestroyManagedArray(ManagedArray* array);

struct Owner
{
    char pad00[0x3a0];
    ManagedArray* array;        // 0x3a0
};

struct Processor
{
    void BSSubBehaviorGraphSingleton_RemoveSubGraph(Entry* entry) throw();
};
extern Processor* BSTSingletonSDMBase_pinstanceS_328;

struct AutoLock
{
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) throw() : lock(l) { lock->Lock(); }
    ~AutoLock() throw() { if (lock) lock->Unlock(); }
};

uint32_t TryRemoveBehaviorGraphSwap_BShkbAnimationGraph_BShkbAnimationGraphSwapData_u_int(Owner* owner, ManagedArray* array, uint32_t index) throw();

struct Manager
{
    void BSBehaviorGraphSwapSingleton_ReleaseAllSubGraphs(Owner* owner);
};

void Manager::BSBehaviorGraphSwapSingleton_ReleaseAllSubGraphs(Owner* owner)
{
    if (owner->array)
    {
        AutoLock guard(owner->array->lock);
        for (uint32_t i = 0; i < owner->array->count; )
        {
            if (owner->array->entries[i].IsActive())
            {
                for (uint32_t j = 1; j < owner->array->entries[i].pending; ++j)
                    BSTSingletonSDMBase_pinstanceS_328->BSSubBehaviorGraphSingleton_RemoveSubGraph(&owner->array->entries[i]);
                owner->array->entries[i].started = 1;
                if (!(TryRemoveBehaviorGraphSwap_BShkbAnimationGraph_BShkbAnimationGraphSwapData_u_int(owner, owner->array, i) & 2))
                    ++i;
            }
        }
    }
    ManagedArray* array = owner->array;
    if (array)
    {
        DestroyManagedArray(array);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(array, false);
    }
    owner->array = 0;
}
}   // namespace ns_BSBehaviorGraphSwapSingleton_ReleaseAllSubGraphs

// @f4 0x1416f4160
namespace ns_BSBehaviorGraphSwapSingleton_GetSubGraphID {
struct SpinLock
{
    uint32_t owner;
    volatile long depth;
};

void BSSpinLock_Lock(SpinLock* lock, uint32_t spinBudget);

struct SpinLockScope
{
    SpinLock* lock;

    void Enter(SpinLock* target)
    {
        lock = target;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            const long depth = lock->depth;
            if (depth - 1 == 0)
            {
                lock->owner = 0;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->depth, 0, depth);
            }
            else
            {
                _InterlockedDecrement(&lock->depth);
            }
        }
    }
};

struct QueryKey;
struct QueryResult;

struct RegistryEntry
{
    uint64_t payload[9];
};

bool BehaviorGraphSwapDataRootGraphComparisonFunctor(const RegistryEntry* entry, const QueryKey* key);
bool BSBehaviorGraphSwapUtils_ConvertFromSubGraphHandleToID(const RegistryEntry* entry, QueryResult* result);

struct EntryRegistry
{
    RegistryEntry* entries;

    RegistryEntry* At(size_t index)
    {
        RegistryEntry* base = entries;
        return base + index;
    }
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
    void* allocator;
    void* owner;
    SpinLock* lock;
};

struct RegistryOwner
{
    uint8_t ownerState[0x3a0];
    EntryRegistry* registry;
};

struct RegistryQuery
{
    bool BSBehaviorGraphSwapSingleton_GetSubGraphID(const RegistryOwner& owner, const QueryKey* key, QueryResult* result);
};

bool RegistryQuery::BSBehaviorGraphSwapSingleton_GetSubGraphID(const RegistryOwner& owner, const QueryKey* key,
    QueryResult* result)
{
    EntryRegistry* registry = owner.registry;
    bool found = false;
    if (registry)
    {
        SpinLockScope scope;
        scope.Enter(registry->lock);
        const uint32_t count = registry->count;
        uint32_t match = uint32_t(-1);
        for (uint32_t index = 0; index < count && match == uint32_t(-1); ++index)
        {
            if (BehaviorGraphSwapDataRootGraphComparisonFunctor(registry->At(index), key))
            {
                match = index;
            }
        }
        if (match != uint32_t(-1))
        {
            found = BSBehaviorGraphSwapUtils_ConvertFromSubGraphHandleToID(registry->At(match), result);
        }
        scope.Leave();
    }
    return found;
}
}   // namespace ns_BSBehaviorGraphSwapSingleton_GetSubGraphID

// @f4 0x1416f4250
namespace ns_BSBehaviorGraphSwapSingleton_PerformQueuedGlobalTransitionRelink {
struct SwapRelinkData
{
    uint8_t cHeaderData[0x18];      // 0x00
    uint64_t uiTransitionData0;     // 0x18
    uint64_t uiTransitionData1;     // 0x20
    BSSpinLock* pLock;              // 0x28
};

class BShkbAnimationGraph
{
public:
    uint8_t cGraphData[0x3A0];      // 0x000
    SwapRelinkData* pQueuedRelinkData;  // 0x3A0
};

extern "C" void RelinkGlobalTransitions_BSBehaviorGraphSwapSingleton(BShkbAnimationGraph* apGraph, SwapRelinkData* apData, uint64_t* apTransitions);

class BSBehaviorGraphSwapSingleton
{
public:
    bool PerformQueuedGlobalTransitionRelink(BShkbAnimationGraph& arAnimationGraph);
};

// src: PC_PDB_2019 0x1416f4250
bool BSBehaviorGraphSwapSingleton::PerformQueuedGlobalTransitionRelink(BShkbAnimationGraph& arAnimationGraph)
{
    bool bResult = false;
    SwapRelinkData* pData = arAnimationGraph.pQueuedRelinkData;
    if (pData)
    {
        BSAutoLock<BSSpinLock> lock(*pData->pLock);
        RelinkGlobalTransitions_BSBehaviorGraphSwapSingleton(&arAnimationGraph, pData, &pData->uiTransitionData0);
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_BSBehaviorGraphSwapSingleton_PerformQueuedGlobalTransitionRelink

// @f4 0x1416f42f0
namespace ns_BSBehaviorGraphSwapSingleton_GetInternalEventID {
struct A3
{
    uint8_t m_auGap00[0x30];
    void*   m_pField30;
};

struct T
{
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual int  V5(uint32_t a);
};

extern "C" void* BSBehaviorGraphSwapSingleton_GetEventSymbolMapHelper(void* a1, void* a2, void* a3);

int BSBehaviorGraphSwapSingleton_GetInternalEventID(void* a1, void* a2, A3* a3, uint32_t a4)
{
    if (a3->m_pField30)
    {
        T* p = (T*)BSBehaviorGraphSwapSingleton_GetEventSymbolMapHelper(a1, a2, a3);
        if (p)
            return p->V5(a4);
    }
    return a4;
}
}   // namespace ns_BSBehaviorGraphSwapSingleton_GetInternalEventID

// @f4 0x1416f4bc0
namespace ns_BSBehaviorGraphSwapSingleton_GetExternalEventIDImpl {
extern "C" void* BSBehaviorGraphSwapSingleton_GetEventSymbolMapHelper(void* self, uint32_t a2, uint32_t a3, uint32_t a4);

// src: reasoned name
typedef uint32_t (*VFunc)(void* self, uint32_t arg);

// src: reasoned name
uint32_t BSBehaviorGraphSwapSingleton_GetExternalEventIDImpl(void* self, uint32_t a2, uint32_t a3, uint32_t a4)
{
    void* p = BSBehaviorGraphSwapSingleton_GetEventSymbolMapHelper((char*)self - 8, a2, a3, a4);
    if (p)
        return ((VFunc*)*(void***)p)[4](p, a4);

    return a4;
}
}   // namespace ns_BSBehaviorGraphSwapSingleton_GetExternalEventIDImpl

// @f4 0x1416f5420
namespace ns_BehaviorGraphSwapDataIdentifierComparisonFunctor {
class NiObject {
public:
    bool BehaviorGraphSwapDataIdentifierComparisonFunctor_BehaviorGraphSwapData_SubgraphHandle(const NiObject* other);

    void* vtable;
};

bool NiObject::BehaviorGraphSwapDataIdentifierComparisonFunctor_BehaviorGraphSwapData_SubgraphHandle(const NiObject* other)
{
    return vtable == other->vtable;
}
}   // namespace ns_BehaviorGraphSwapDataIdentifierComparisonFunctor

// @f4 0x1416f5430
namespace ns_BehaviorGraphSwapDataRootGraphComparisonFunctor {
// The object being compared.  src: reasoned name
struct Member {
    uint8_t m_auGap[0xc0];
    void* m_pTarget;   // 0xc0
};

// A holder whose second pointer is the object under test.  src: reasoned name
struct Holder {
    void* m_pField0;
    Member* m_pMember;  // 0x08
};

// Reports whether the holder's member exists and targets the given object.
// src: reasoned name
bool IsTarget(const Holder* self, const void* target)
{
    Member* member = self->m_pMember;
    return member != NULL && member->m_pTarget == target;
}
}   // namespace ns_BehaviorGraphSwapDataRootGraphComparisonFunctor

// @f4 0x1416f59b0
namespace ns_RetrieveAndSetupSharedData {
struct Inner
{
    char pad[0x38];
    uint64_t tagged;
};

struct Created
{
    char pad[0xc0];
    Inner* inner;
};

struct Request
{
    char pad[8];
    Created* created;
};

struct Owner
{
    bool RetrieveAndSetupSharedData_BSBehaviorGraphSwapSingleton(int id, Request* request, void* target, void* extra, void* arg);
};

extern void* BSTSingletonSDMBase_pinstanceS_328;

Created* BSSubBehaviorGraphSingleton_GetDataIfLoaded(void* pool, Request* request, void* arg) throw();
void SetupNewSharedData_BShkbAnimationGraph_BehaviorGraphSwapData(Owner* owner, Request* request) throw();
void SetAnimationSkeletons_BSBehaviorGraphSwapSingleton(Owner* owner, Created* created) throw();
void hkbStateMachine_addState(void* target, int id, Inner* inner, uint64_t tag) throw();

bool Owner::RetrieveAndSetupSharedData_BSBehaviorGraphSwapSingleton(int id, Request* request, void* target, void* extra, void* arg)
{
    request->created = BSSubBehaviorGraphSingleton_GetDataIfLoaded(BSTSingletonSDMBase_pinstanceS_328, request, arg);
    if (!request->created)
        return false;
    SetupNewSharedData_BShkbAnimationGraph_BehaviorGraphSwapData(this, request);
    SetAnimationSkeletons_BSBehaviorGraphSwapSingleton(this, request->created);
    Inner* inner = request->created->inner;
    if (inner && target && extra)
        hkbStateMachine_addState(target, id, inner, inner->tagged & ~1ULL);
    return true;
}
}   // namespace ns_RetrieveAndSetupSharedData

// @f4 0x1416fc080
namespace ns_BSTObjectArena_Reserve_BSBehaviorGraphSwapSingleton {
struct Pool;

extern "C" void* BSTObjectArenaHeapAlloc_Allocate(Pool* pool, unsigned int size);

struct Block
{
    unsigned char data[0x800];
    Block* next;
};

struct Pool
{
    unsigned char pad_0[0x8];
    Block** tail;
    Block* current;
    Block* recycled;
    unsigned char* cursor;
    Block* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc(Pool* pool)
{
    Block* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0x800)
    {
        Block* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block*)BSTObjectArenaHeapAlloc_Allocate(pool, 0x808);
        }
        if (fresh != 0)
        {
            Block** link = &fresh->next;
            *link = 0;
            Block** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0x8;
    return result;
}
}   // namespace ns_BSTObjectArena_Reserve_BSBehaviorGraphSwapSingleton

// @f4 0x1416fc110
namespace ns_QueueInternals_ClearItem_Run_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void QueueInternals_ClearItem_Run_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace ns_QueueInternals_ClearItem_Run_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData

// @f4 0x1416fc1e0
namespace ns_hkArrayBase_short_append {
// _append: appends a run of 16-bit elements to a Havok array (the SDK's hkArrayBase::_append): the array grows
// first when the new size passes its capacity (to the larger of the new size and twice the capacity, through
// hkArrayUtil::_reserve, hkArrayUtil_reserve), then the elements are copied in and the size grows. Written after the Havok
// 2014.1.0 SDK headers (hkArray.h/.inl, hkArrayUtil.h/.inl, hkBaseTypes.h), whose HK_FORCE_INLINE is __forceinline
// on this compiler; private stand-ins of those classes until include/ has them. The element type is 16-bit plain
// data; which one cannot be told from this code.

typedef unsigned short hkUint16;   // src: Havok 2014.1.0 SDK, Common/Base/Types/hkBaseTypes.h

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkBaseTypes.h
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    __forceinline hkResult() {}
    __forceinline hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

class hkMemoryAllocator;

// The SDK's type traits, as far as this plain-data element needs them.
namespace hkTrait
{
    struct TypeIsPod {};

    template <typename T>
    struct IsPodType
    {
        typedef TypeIsPod type;
    };
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl
struct hkArrayUtil
{
    template <typename T>
    static __forceinline void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TypeIsPod)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy[i];
        }
    }

    static hkResult hkArrayUtil_reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);   // hkArrayUtil::_reserve
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = int(0x3FFFFFFF),
        DONT_DEALLOCATE_FLAG = int(0x80000000)
    };

    __forceinline int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }

    __forceinline hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::hkArrayUtil_reserve(alloc, this, newSize, sizeof(T));
        }

        return HK_SUCCESS;
    }

    // The SDK's _append.
    void _append(hkMemoryAllocator& alloc, const T* a, int numtoinsert);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_append(hkMemoryAllocator& alloc, const T* a, int numtoinsert)
{
    const int newsize = m_size + numtoinsert;
    if (newsize > getCapacity())
    {
        _reserve(alloc, newsize);
    }
    hkArrayUtil::constructWithArray(m_data + m_size, numtoinsert, a, typename hkTrait::IsPodType<T>::type());
    m_size = newsize;
}

template void hkArrayBase<hkUint16>::_append(hkMemoryAllocator& alloc, const hkUint16* a, int numtoinsert);
}   // namespace ns_hkArrayBase_short_append

// @f4 0x1416fc280
namespace ns_hkArrayBase_hkbBehaviorGraph_StateMachineInfo_clearAndDeallocate {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// src: RTTI (class key)
class hkbBehaviorGraph {
public:
    // class key unknown (no RTTI)
    struct StateMachineInfo {
        uint8_t data[0x30];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its heap block (unless it does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkbBehaviorGraph::StateMachineInfo>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hkbBehaviorGraph::StateMachineInfo)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkbBehaviorGraph_StateMachineInfo_clearAndDeallocate

// @f4 0x1416fc350
namespace ns_hkArrayBase_short_reserve {
// Moves the elements of the container into a new block.  src: reasoned name
extern "C" void hkArrayUtil_reserve(void* container, void* source, void* table, int32_t count,
                              int32_t elementSize);

// The table whose capacity word is at 0x0c.  src: reasoned name
struct Table {
    uint8_t pad000[0x0c];
    uint32_t capacityFlags;  // 0x0c
};

// The container being grown: its element count is the first word.  src: reasoned name
struct Container {
    uint32_t count;  // 0x00
};

// Appends one element, doubling the table capacity when it is too small.  src: reasoned name
Container* hkArrayBase_short_reserve(Table* table, Container* container, void* source, int32_t count)
{
    int32_t capacity = (int32_t)(table->capacityFlags & 0x3fffffff);
    if (capacity < count) {
        int32_t grown = capacity + capacity;
        if (count < grown)
            count = grown;

        hkArrayUtil_reserve(container, source, table, count, 2);
        return container;
    }

    container->count = 0;
    return container;
}
}   // namespace ns_hkArrayBase_short_reserve

// @f4 0x1416fc3a0
namespace ns_hkArrayBase_int_reserveExactly {
uint64_t hkArrayUtil_reserve(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t hkArrayBase_int_reserveExactly(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    if (!(static_cast<int32_t>((value1 & 0x3fffffff)) >= static_cast<int32_t>(static_cast<uint32_t>(arg4)))) {
        hkArrayUtil_reserve(arg2, arg3, arg1, arg4, 4);
        return arg2;
    }
    *reinterpret_cast<uint32_t*>(arg2) = 0;
    return arg2;
}
}   // namespace ns_hkArrayBase_int_reserveExactly

// @f4 0x1416fc440
namespace ns_BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_begin_BSBehaviorGraphSwapSingleton {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_begin_BSBehaviorGraphSwapSingleton(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_begin_BSBehaviorGraphSwapSingleton

// @f4 0x1416fc4e0
namespace ns_hkArray_clearAndDeallocate_BSBehaviorGraphSwapSingleton {
// src: Havok SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;     // hkContainerHeapAllocator::s_alloc

struct Element
{
    char data[0x30];
};

// src: Havok SDK (hkArray layout and flags)
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

void hkArray_clearAndDeallocate_BSBehaviorGraphSwapSingleton(hkArray<Element>* array)
{
    array->clearAndDeallocate();
}
}   // namespace ns_hkArray_clearAndDeallocate_BSBehaviorGraphSwapSingleton

// @f4 0x1416fc620
namespace ns_hkbSymbolIdMap_getExternal {
int hkbSymbolIdMap_getExternal(int64_t argument1,int argument2)
{
  if (argument2 < 0) {
    return argument2;
  }
  return *(int *)(*(int64_t *)(argument1 + 0x10) + (int64_t)argument2 * 4);
}
}   // namespace ns_hkbSymbolIdMap_getExternal

// @f4 0x1416fc640
namespace ns_hkbBehaviorGraph_getExternalEventId {
class Target
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual uint32_t unknown020(uint32_t value);
};

class Object
{
public:
    uint8_t unknown000[0xf0];
    Target* target;
};

uint32_t hkbBehaviorGraph_getExternalEventId(Object* object, uint32_t value)
{
    Target* target = object->target;
    if (target == NULL)
        return value;
    return target->unknown020(value);
}
}   // namespace ns_hkbBehaviorGraph_getExternalEventId

// @f4 0x1416fc660
namespace ns_hkbSymbolIdMap_getInternal {
int64_t hkMapBase_getWithDefault_u_int64_u_int64(void* self, int64_t index, int64_t count);

int hkbSymbolIdMap_getInternal(void* self, int index, int64_t count)
{
    if (index < 0)
        return index;

    return (int)hkMapBase_getWithDefault_u_int64_u_int64((char*)self + 0x20, index, -1);
}
}   // namespace ns_hkbSymbolIdMap_getInternal

// @f4 0x1416fc680
namespace ns_hkbBehaviorGraph_getInternalEventId {
struct Node
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint32_t unknown028();
};

struct Object
{
    uint8_t unknown000[0xf0];
    Node* node;
};

uint32_t hkbBehaviorGraph_getInternalEventId(Object* object, uint32_t value)
{
    Node* node = object->node;
    if (node == NULL)
        return value;
    return node->unknown028();
}
}   // namespace ns_hkbBehaviorGraph_getInternalEventId

// @f4 0x1416fc6a0
namespace ns_hkPointerMap_int_short_hkContainerHeapAllocator_getIterator {
struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[0x4];
    int32_t count;
};

int64_t hkPointerMap_int_short_hkContainerHeapAllocator_getIterator(Container* object)
{
    int64_t count = object->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count >= 0)
    {
        Entry* entry = object->entries;
        do
        {
            if (entry->value != -1)
                break;
            ++i;
            ++index;
            ++entry;
        } while (i <= count);
    }
    return index;
}
}   // namespace ns_hkPointerMap_int_short_hkContainerHeapAllocator_getIterator

// @f4 0x1416fc6d0
namespace ns_hkPointerMap_int_short_hkContainerHeapAllocator_getKey {
uint32_t hkPointerMap_int_short_hkContainerHeapAllocator_getKey(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + ((static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))) + static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2))))) * 8));
    return value2;
}
}   // namespace ns_hkPointerMap_int_short_hkContainerHeapAllocator_getKey

// @f4 0x1416fc6e0
namespace ns_hkPointerMap_int_short_hkContainerHeapAllocator_getNext {
struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[0x4];
    int32_t count;
};

int64_t hkPointerMap_int_short_hkContainerHeapAllocator_getNext(Container* object, int32_t startIndex)
{
    int64_t count = object->count;
    int32_t nextIndex = startIndex + 1;
    int64_t index = nextIndex;
    if (index <= count)
    {
        Entry* entry = object->entries + index;
        do
        {
            if (entry->value != -1)
                break;
            ++index;
            ++nextIndex;
            ++entry;
        } while (index <= count);
    }
    return nextIndex;
}
}   // namespace ns_hkPointerMap_int_short_hkContainerHeapAllocator_getNext

// @f4 0x1416fc720
namespace ns_hkbStateMachine_getNumStates {
struct Obj {
    char m_pad[0xd8];
    int m_value;
};

int hkbStateMachine_getNumStates(Obj* self) { return self->m_value; }
}   // namespace ns_hkbStateMachine_getNumStates

// @f4 0x1416fc730
namespace ns_hkbBehaviorGraph_getRootGenerator {
struct Obj {
    char m_pad_0x0[0xc0];
    void* m_value;
};

void* hkbBehaviorGraph_getRootGenerator(Obj* self) { return self->m_value; }
}   // namespace ns_hkbBehaviorGraph_getRootGenerator

// @f4 0x1416fc740
namespace ns_hkArrayBase_hkbStateMachine_StateInfo_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_hkbStateMachine_StateInfo_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_hkbStateMachine_StateInfo_getSize

// @f4 0x1416fc750
namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_hkbStateMachine_ActiveTransitionInfo_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_getSize

// @f4 0x1416fc760
namespace ns_hkArrayBase_hkbBehaviorGraph_StateMachineInfo_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_hkbBehaviorGraph_StateMachineInfo_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_hkbBehaviorGraph_StateMachineInfo_getSize

// @f4 0x1416fc770
namespace ns_hkbStateMachine_StateInfo_getStateId {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
};
int hkbStateMachine_StateInfo_getStateId(const UnknownRecord* record)
{
    return record->unk68;
}
}   // namespace ns_hkbStateMachine_StateInfo_getStateId

// @f4 0x1416fc780
namespace ns_hkbStateMachine_getStateInfoByIndex {
// Forward declarations for Havok Behavior types (not in shared headers yet) // src: PDB 1.10.155

struct hkbStateMachine__StateInfo; // src: PDB 1.10.155

struct hkArrayPtr_StateInfo // src: PDB 1.10.155
{
    hkbStateMachine__StateInfo **m_data;
};

struct hkbStateMachine // src: PDB 1.10.155
{
    char _pad[0xd0];
    const hkbStateMachine__StateInfo **m_states;
};

/* hkbStateMachine::getStateInfoByIndex // src: PDB 1.10.155 */
const hkbStateMachine__StateInfo *hkbStateMachine_getStateInfoByIndex(hkbStateMachine *pThis, int stateIndex)
{
    return pThis->m_states[stateIndex];
}
}   // namespace ns_hkbStateMachine_getStateInfoByIndex

// @f4 0x1416fc790
namespace ns_hkPointerMap_int_short_hkContainerHeapAllocator_getValue {
// Reads the 16-bit value at offset 8 of entry `index` in the table the object points to.
uint16_t hkPointerMap_int_short_hkContainerHeapAllocator_getValue(uint8_t** owner, int index) {
    return *(uint16_t*)(*owner + (int64_t)index * 16 + 8);
}
}   // namespace ns_hkPointerMap_int_short_hkContainerHeapAllocator_getValue

// @f4 0x1416fc7a0
namespace ns_hkbBehaviorGraph_getVariableIdMap {
struct Obj {
    char m_pad_0x0[0x100];
    void* m_value;
};

void* hkbBehaviorGraph_getVariableIdMap(Obj* self) { return self->m_value; }
}   // namespace ns_hkbBehaviorGraph_getVariableIdMap

// @f4 0x1416fc7b0
namespace ns_hkPointerMap_getWithDefault_int_hkArray_int_hkContainerHeapAllocator {
// hkPointerMap_getWithDefault_int_hkArray_int_hkContainerHeapAllocator: 8 bytes.
// src: disasm analysis - sign-extend and tail call (member function, second param)
struct SomeClass {
    void hkMapBase_getWithDefault_u_int64_u_int64(int64_t);
    void hkPointerMap_getWithDefault_int_hkArray_int_hkContainerHeapAllocator(int32_t val);
};

void SomeClass::hkPointerMap_getWithDefault_int_hkArray_int_hkContainerHeapAllocator(int32_t val)
{
    this->hkMapBase_getWithDefault_u_int64_u_int64(static_cast<int64_t>(val));
}
}   // namespace ns_hkPointerMap_getWithDefault_int_hkArray_int_hkContainerHeapAllocator

// @f4 0x1416fc7c0
namespace ns_hkPointerMap_hkbStateMachine_int_hkContainerHeapAllocator_getWithDefault {
__int64 hkMapBase_getWithDefault_u_int64_u_int64(void* table, unsigned __int64 key, __int64 defaultValue);

// hkPointerMap_hkbStateMachine_int_hkContainerHeapAllocator_getWithDefault: widens the default value to 64 bits and forwards to the lookup.
__int64 hkPointerMap_hkbStateMachine_int_hkContainerHeapAllocator_getWithDefault(void* table, unsigned __int64 key, int defaultValue)
{
    return hkMapBase_getWithDefault_u_int64_u_int64(table, key, defaultValue);
}
}   // namespace ns_hkPointerMap_hkbStateMachine_int_hkContainerHeapAllocator_getWithDefault

// @f4 0x1416fc7d0
namespace ns_hkPointerMap_insert_u_short_hkbStateMachine {
extern char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(unsigned __int64, void*, unsigned int, unsigned __int64);

void hkPointerMap_insert_u_short_hkbStateMachine(unsigned __int64 auiArg0, unsigned short auiArg1, unsigned __int64 auiArg2)
{
	hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(auiArg0, hkContainerHeapAllocator_s_alloc, (unsigned short)auiArg1, auiArg2);
}
}   // namespace ns_hkPointerMap_insert_u_short_hkbStateMachine

// @f4 0x1416fc7f0
namespace ns_hkPointerMap_int_short_hkContainerHeapAllocator_insert {
extern char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(unsigned __int64, void*, unsigned __int64, unsigned __int64);

void hkPointerMap_int_short_hkContainerHeapAllocator_insert(unsigned __int64 auiArg0, unsigned int auiArg1, unsigned short auiArg2)
{
	hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(auiArg0, hkContainerHeapAllocator_s_alloc, (int)((unsigned int)auiArg1), (short)((unsigned short)auiArg2));
}
}   // namespace ns_hkPointerMap_int_short_hkContainerHeapAllocator_insert

// @f4 0x1416fc810
namespace ns_hkPointerMap_insert_int_hkArray_int_hkContainerHeapAllocator {
extern char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(unsigned __int64, void*, unsigned __int64, unsigned __int64);

void hkPointerMap_insert_int_hkArray_int_hkContainerHeapAllocator(unsigned __int64 auiArg0, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(auiArg0, hkContainerHeapAllocator_s_alloc, (int)((unsigned int)auiArg1), auiArg2);
}
}   // namespace ns_hkPointerMap_insert_int_hkArray_int_hkContainerHeapAllocator

// @f4 0x1416fc830
namespace ns_hkPointerMap_hkbStateMachine_int_hkContainerHeapAllocator_insert {
extern char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(unsigned __int64, void*, unsigned __int64, unsigned __int64);

void hkPointerMap_hkbStateMachine_int_hkContainerHeapAllocator_insert(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(auiArg0, hkContainerHeapAllocator_s_alloc, auiArg1, (int)((unsigned int)auiArg2));
}
}   // namespace ns_hkPointerMap_hkbStateMachine_int_hkContainerHeapAllocator_insert

// @f4 0x1416fc850
namespace ns_hkbStateMachine_isInTransition {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    unsigned __int64 unkf0;
    int value;
};
unsigned int hkbStateMachine_isInTransition(const Record* record)
{
    return record->value > 0;
}
}   // namespace ns_hkbStateMachine_isInTransition

// @f4 0x1416fc860
namespace ns_hkPointerMap_int_short_hkContainerHeapAllocator_isValid {
uint64_t hkPointerMap_int_short_hkContainerHeapAllocator_isValid(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint8_t*>(arg2) = static_cast<uint8_t>(static_cast<int32_t>(static_cast<uint32_t>(arg3)) <= static_cast<int32_t>(value1));
    return arg2;
}
}   // namespace ns_hkPointerMap_int_short_hkContainerHeapAllocator_isValid

// @f4 0x1416fc870
namespace ns_hkArray_pushBack_hkbBehaviorGraph_StateMachineInfo {
struct SixQwordEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct SixQwordEntryArray
{
    SixQwordEntry* data;
    int32_t size;
    uint32_t capacityBits;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

void hkArray_pushBack_hkbBehaviorGraph_StateMachineInfo(SixQwordEntryArray* array, const SixQwordEntry* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x30);

    SixQwordEntry* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace ns_hkArray_pushBack_hkbBehaviorGraph_StateMachineInfo

// @f4 0x1416fc8f0
namespace ns_hkArray_int_hkContainerHeapAllocator_reserveExactly {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator Havok containers use)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
    hkResult reserveExactly(int n);
    void setSize(int n);
};

// Grows the block to room for exactly n items.  src: modding community (Buffout 4 PDB)
template <>
hkResult hkArray<int, hkContainerHeapAllocator>::reserveExactly(int n)
{
    if (getCapacity() < n) {
        return hkArrayUtil::hkArrayUtil_reserve(hkContainerHeapAllocator::get(), this, n, sizeof(int));
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkArray_int_hkContainerHeapAllocator_reserveExactly

// @f4 0x1416fc940
namespace ns_hkRefPtr_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_setAndDontIncrementRefCount

// @f4 0x1416fc9b0
namespace ns_hkRefPtr_SubGraphCharacterPropertySymbolMap_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_SubGraphCharacterPropertySymbolMap_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_SubGraphCharacterPropertySymbolMap_setAndDontIncrementRefCount

// @f4 0x1416fca20
namespace ns_hkRefPtr_SubGraphEventSymbolMap_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_SubGraphEventSymbolMap_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_SubGraphEventSymbolMap_setAndDontIncrementRefCount

// @f4 0x1416fca90
namespace ns_hkRefPtr_SubGraphVariableSymbolMap_setAndDontIncrementRefCount {
struct ReferencedObject
{
    virtual void Destroy();
    virtual void GetClass();
    virtual void GetStatistics();
    virtual void DeleteThis();

    union ReferenceState
    {
        long word;
        volatile long atomic;
        struct
        {
            uint16_t references;
            uint16_t allocationSize;
        } counts;
        struct
        {
            unsigned long references : 16;
            unsigned long allocationSize : 16;
        } bits;
    } state;

    void Release()
    {
        if (state.counts.allocationSize)
        {
            long previous;
            uint32_t next;
            do
            {
                previous = state.atomic;
                ReferenceState updated;
                updated.word = previous;
                --updated.bits.references;
                next = updated.word;
            } while (_InterlockedCompareExchange(&state.atomic, next, previous) != previous);

            if (static_cast<uint16_t>(next) == 0)
            {
                DeleteThis();
            }
        }
    }
};

struct ReferencePointer
{
    ReferencedObject* object;

    void hkRefPtr_SubGraphVariableSymbolMap_setAndDontIncrementRefCount(ReferencedObject* replacement);
};

void ReferencePointer::hkRefPtr_SubGraphVariableSymbolMap_setAndDontIncrementRefCount(ReferencedObject* replacement)
{
    ReferencedObject* previous = object;
    if (previous && previous != replacement)
        previous->Release();
    object = replacement;
}
}   // namespace ns_hkRefPtr_SubGraphVariableSymbolMap_setAndDontIncrementRefCount

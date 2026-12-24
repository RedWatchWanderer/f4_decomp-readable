// Functions of bsanimation/AnimationFileManagerSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include "BSSpinLock.h"

// @f4 0x1416a7400
namespace ns_AnimationFileManagerSingleton_DeactivateDynamicClipImpl {
// AnimationFileManagerSingleton_DeactivateDynamicClipImpl - AnimationFileManagerSingleton::DeactivateDynamicClipImpl  // src: PDB 1.10.155

class hkbNode {};

class hkbBehaviorGraph {
public:
    hkbNode* getNodeTemplate(const hkbNode* node) const;
};

class hkbGenerator {
public:
    unsigned char unknownFields[0x80];
    hkbBehaviorGraph* behaviorGraph;
};

class hkbContext {
public:
    hkbGenerator* generator;
    hkbBehaviorGraph* behaviorGraph;
};

class BShkbAnimationGraph {};

namespace BShkbAnimationGraphHelpers {
    BShkbAnimationGraph* GetGraphFromContext(const hkbContext& context);
}

void MarkLoadedIdleForRemoval(BShkbAnimationGraph* graph, hkbNode* node);

extern "C" int LoadedHandleAndBindingA_iSize;

void AnimationFileManagerSingleton_DeactivateDynamicClipImpl(void* self, const hkbContext& context, const hkbNode* node)
{
    if (!LoadedHandleAndBindingA_iSize)
        return;

    BShkbAnimationGraph* graph = BShkbAnimationGraphHelpers::GetGraphFromContext(context);

    hkbBehaviorGraph* behaviorGraph;
    if (context.behaviorGraph)
        behaviorGraph = context.behaviorGraph;
    else
        behaviorGraph = context.generator->behaviorGraph;

    hkbNode* templateNode = behaviorGraph->getNodeTemplate(node);
    MarkLoadedIdleForRemoval(graph, templateNode);
}
}   // namespace ns_AnimationFileManagerSingleton_DeactivateDynamicClipImpl

// @f4 0x1416a7470
namespace ns_AnimationFileManagerSingleton_CheckLoadingClipImpl {
// src: reasoned layout: the 1-byte result the slot returns (a class, so it comes back through the caller's buffer)
struct AnimationFileReady {
    bool ready;

    AnimationFileReady(bool value) : ready(value) {}
};

// src: reasoned layout from this function: a loaded-file record, its load state in bits 28-30 of +0xC
struct AnimationFileRecord {
    uint8_t unk00[0xC];
    uint32_t flags;  // 0C load state in bits 28-30
};

// src: reasoned layout: one 0x28-byte slot of the animation-file table, its record at +8
struct AnimationFileSlot {
    void* unk00;
    AnimationFileRecord* record;  // 08
    void* unk10;
    void* unk18;
    void* unk20;
};

extern AnimationFileSlot* LoadedHandleAndBindingA_2;  // the animation-file table

// src: reasoned layout from this function: the requesting object, a tagged pointer at +0x90 (low bit is a flag)
struct AnimationFileRequester {
    uint8_t unk00[0x90];
    uintptr_t taggedOwner;  // 90
};

void* BShkbAnimationGraphHelpers_GetGraphFromContext(void* name);                          // the lookup key for a file name
unsigned int GetIndexForLoadedAnimGraph_u_int64_char(void* key, uintptr_t owner);  // the file's table index, or ~0 when it has none

// src: RTTI (.?AVAnimationFileManagerSingleton@@); only this slot is used here
class AnimationFileManagerView {
public:
    AnimationFileReady AnimationFileManagerSingleton_CheckLoadingClipImpl(void* name, AnimationFileRequester* requester);
};

// src: RTTI (slot 4 of AnimationFileManagerSingleton's vtable); the function's name is not known. Reports a file as
// ready when it has no table slot, or when its record's load state is 3 or 4.
AnimationFileReady AnimationFileManagerView::AnimationFileManagerSingleton_CheckLoadingClipImpl(void* name, AnimationFileRequester* requester)
{
    uintptr_t owner = requester->taggedOwner & ~(uintptr_t)1;
    unsigned int index = GetIndexForLoadedAnimGraph_u_int64_char(BShkbAnimationGraphHelpers_GetGraphFromContext(name), owner);
    bool ready = true;
    if (index != 0xFFFFFFFF) {
        AnimationFileRecord* record = LoadedHandleAndBindingA_2[index].record;
        uint32_t state;
        ready = record && ((state = record->flags & 0x70000000) == 0x30000000 || state == 0x40000000);
    }
    return AnimationFileReady(ready);
}
}   // namespace ns_AnimationFileManagerSingleton_CheckLoadingClipImpl

// @f4 0x1416a7500
namespace ns_RequestIdleFunctor_ctor {
void BSFixedString_ctor_BSFixedString(void* dest, const void* source); // copies a name string

// src: modding community (NiRefObject: reference count at 0x08)
struct NiRefObject_1416a7500
{
    void*         vtable;
    volatile long refCount; // 0x08
};

// src: reasoned
struct Entry
{
    Entry(const void* a, const void* b, NiRefObject_1416a7500* const* object);

    uint8_t                nameA[8]; // 0x00
    uint8_t                nameB[8]; // 0x08
    NiRefObject_1416a7500* object;   // 0x10
    bool                   done;     // 0x18
};

// Constructor.
Entry::Entry(const void* a, const void* b, NiRefObject_1416a7500* const* o)
{
    BSFixedString_ctor_BSFixedString(nameA, a);
    BSFixedString_ctor_BSFixedString(nameB, b);
    object = *o;
    if (*o)
        _InterlockedIncrement(&(*o)->refCount);
    done = false;
}
}   // namespace ns_RequestIdleFunctor_ctor

// @f4 0x1416a7560
namespace ns_RequestIdleFunctor_operator_call {
uint64_t BSFixedString_QLength(uint64_t);
uint64_t AnimationFileManagerSingleton_RequestIdles(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_89;

uint32_t RequestIdleFunctor_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSFixedString_QLength((arg1 + 8));
    if (static_cast<uint32_t>(callResult1) == 0) {
        return 0;
    }
    const uint64_t callResult2 = BSFixedString_QLength(arg1);
    if (static_cast<uint32_t>(callResult2) == 0) {
        return 0;
    }
    const uint64_t value3 = BSTSingletonSDMBase_pinstanceS_89;
    const uint64_t callResult3 = AnimationFileManagerSingleton_RequestIdles(value3, arg1, arg2, arg1 + 0x8, arg1 + 0x10);
    *reinterpret_cast<uint8_t*>(arg1 + 0x18) = static_cast<uint8_t>(callResult3);
    return 0;
}
}   // namespace ns_RequestIdleFunctor_operator_call

// @f4 0x1416a75d0
namespace ns_MarkLoadedIdleForRemoval {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

struct Entry
{
    char pad00[0x18];
    uint64_t key;       // 0x18
    void* owner;        // 0x20
};

struct ReadWriteLock;

extern Entry* LoadedHandleAndBindingA_2;      // entries
extern uint32_t LoadedHandleAndBindingA_iSize;              // entry count
extern ReadWriteLock LoadedIdleLock_2;

void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();     // lock for write
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock) throw();     // unlock write

bool MarkLoadedIdleForRemoval(void* owner, uint64_t key)
{
    ScopedMemoryContext context(0x73);
    BSReadWriteLock_LockForRead(&LoadedIdleLock_2);
    bool found = false;
    for (uint32_t i = 0; !found && i < LoadedHandleAndBindingA_iSize; ++i)
    {
        Entry& entry = LoadedHandleAndBindingA_2[i];
        if (entry.owner == owner && entry.key == key)
        {
            entry.key = 0xffffffff;
            found = true;
        }
    }
    BSReadWriteLock_UnlockRead(&LoadedIdleLock_2);
    return found;
}
}   // namespace ns_MarkLoadedIdleForRemoval

// @f4 0x1416a7770
namespace ns_lambda_1cc7119b_operator_call {
namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

struct BSTSetKeyValuePolicy {
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    uint32_t operator()(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class Key, class Value, class Policy>
struct BSTScatterTableEntry {
    Key key;
    BSTScatterTableEntry* next;
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
    uint64_t uiPad00;
    Entry* pEntries;
};

template <class Key, class Value, class Policy, class Hash, class Allocator, unsigned int N>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef BSTScatterTableEntry<Key, Value, Policy> entry_type;
    typedef Hash hash_policy;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type Entry;

    bool Contains(const key_type& key) const
    {
        uint32_t hash = typename Traits::hash_policy()(key);
        Entry* entry = allocator.pEntries ? &allocator.pEntries[hash & (uiSize - 1)] : 0;
        if (!entry || !entry->next) {
            return false;
        }
        do {
            if (entry->key == key) {
                return true;
            }
            entry = entry->next;
            if (!entry) {
                return false;
            }
        } while (entry != pTerminator);
        return false;
    }

    __forceinline void Insert(const key_type& key)
    {
        uint32_t hash = typename Traits::hash_policy()(key);
        while (!allocator.pEntries || !SetAt(allocator.pEntries, hash, key)) {
            Rehash();
        }
    }

private:
    static void Construct(Entry* entry, const key_type& key, Entry* next)
    {
        entry->key = key;
        entry->next = next;
    }

    __forceinline bool SetAt(Entry* table, uint32_t hash, const key_type& key)
    {
        const uint32_t mask = uiSize - 1;
        Entry* entry = &table[hash & mask];
        if (!entry->next) {
            Construct(entry, key, pTerminator);
            --uiFree;
            return true;
        }
        Entry* current = entry;
        do {
            if (current->key == key) {
                return true;
            }
            current = current->next;
        } while (current != pTerminator);
        const uint32_t freeCount = uiFree;
        if (!freeCount) {
            return false;
        }
        Entry* freeEntry = 0;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            Entry* candidate = &table[uiLastFree];
            if (!candidate->next) {
                freeEntry = candidate;
            }
        } while (!freeEntry);
        uiFree = freeCount - 1;
        Entry* home = &table[typename Traits::hash_policy()(entry->key) & (uiSize - 1)];
        if (entry == home) {
            Construct(freeEntry, key, entry->next);
            entry->next = freeEntry;
        } else {
            Entry* previous = home;
            while (previous->next != entry) {
                previous = previous->next;
            }
            memcpy_s(freeEntry, sizeof(Entry), entry, sizeof(Entry));
            previous->next = freeEntry;
            entry->next = pTerminator;
            entry->key = key;
        }
        return true;
    }

    void Rehash();

    uint32_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pTerminator;
    typename Traits::allocator_type allocator;
};

typedef BSTScatterTableTraits<uint64_t, uint64_t, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<uint64_t>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint64_t, uint64_t, BSTSetKeyValuePolicy> >, 8>
    GraphSetTraits;

struct GraphSet {
    uint64_t uiPad00;
    BSTScatterTableBase<GraphSetTraits> kTable;
};

struct ResourceEntry {
    char pad00[0xc];
    uint32_t uiCtrl;

    uint32_t GetState() const { return uiCtrl & 0x70000000; }
    bool IsDone() const
    {
        switch (GetState()) {
        case 0x30000000:
        case 0x40000000:
            return true;
        default:
            return false;
        }
    }
};

struct LoadingIdleAnimData {
    const char* kIdle;
    const char* kGraphProject;
    ResourceEntry* pHandle;
    uint64_t pGraph;
    void* pManager;
};

uint32_t InsertHeapArrayValueOfSize28(unsigned char* array, const void* value);


// src: PC_PDB_2019 0x1416a7770

struct GraphBox { volatile uint64_t value; };

static bool IsEntryStateDone(uint32_t uiCtrl)
{
    switch (uiCtrl & 0x70000000) {
    case 0x30000000:
    case 0x40000000:
        return true;
    default:
        return false;
    }
}

struct LoadedIdleCollector {
    BSContainer::ForEachResult lambda_1cc7119b_operator_call(const LoadingIdleAnimData& it, bool& arRemove);

    __forceinline bool QDoneAndMissing(uint32_t uiCtrl, uint64_t uiGraph) const
    {
        return IsEntryStateDone(uiCtrl) && !pGraphs->kTable.Contains(uiGraph);
    }

    GraphSet* pGraphs;
    unsigned char* pIdles;
};

BSContainer::ForEachResult LoadedIdleCollector::lambda_1cc7119b_operator_call(const LoadingIdleAnimData& it, bool& arRemove)
{
    const ResourceEntry* pHandle = it.pHandle;
    uint64_t uianimGraph = it.pGraph;
    GraphBox kBox;
    kBox.value = uianimGraph;
    uint32_t uiState;
    arRemove = pHandle
        && (uiState = pHandle->uiCtrl, uianimGraph = kBox.value, QDoneAndMissing(uiState, uianimGraph));
    if (arRemove) {
        pGraphs->kTable.Insert(uianimGraph);
        InsertHeapArrayValueOfSize28(pIdles, &it);
        arRemove = true;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_lambda_1cc7119b_operator_call

// @f4 0x1416a7c40
namespace ns_PrepareToSendEvents {
struct LinkEntry {
    uint64_t unk00;
    uint64_t owner;
    uint64_t link;
    void* data;
    uint64_t unk20;
};

void AddLoadedIdle_AnimationFileManagerSingleton(uint64_t* owner, uint64_t* link, void* data);

// A forward iterator over an array.
template <class T>
class ArrayIterator {
public:
    explicit ArrayIterator(T* position) : position(position) {}
    bool operator!=(const ArrayIterator& other) const { return position != other.position; }
    ArrayIterator& operator++() { ++position; return *this; }
    T& operator*() const { return *position; }
    T* operator->() const { return position; }

    T* position;
};

struct LinkEntryArray {
    LinkEntry* entries;
    uint64_t unk08;
    uint32_t size;

    ArrayIterator<LinkEntry> begin() { return ArrayIterator<LinkEntry>(!size ? 0 : entries); }
    ArrayIterator<LinkEntry> end() { return ArrayIterator<LinkEntry>(!size ? 0 : entries + size); }
};

// Refreshes every entry's link.
void PrepareToSendEvents(LinkEntryArray* array) {
    for (ArrayIterator<LinkEntry> it = array->begin(), end = array->end(); it != end; ++it) {
        AddLoadedIdle_AnimationFileManagerSingleton(&it->owner, &it->link, it->data);
    }
}
}   // namespace ns_PrepareToSendEvents

// @f4 0x1416a7ca0
namespace ns_SendEventForLoadedIdles {
uint64_t BSAnimationGraphManager_VisitActiveGraph_lambda_24438e4e(uint64_t, uint64_t);

uint32_t SendEventForLoadedIdles_LoadingIdleAnimData(uint64_t arg1)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    uint8_t localState2;
    localState1.value1 = arg1;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    localState2 = 0;
    localState1.value2 = reinterpret_cast<uintptr_t>(&localState2);
    BSAnimationGraphManager_VisitActiveGraph_lambda_24438e4e(value2, reinterpret_cast<uintptr_t>(&localState1));
    const uint8_t value6 = localState2;
    return static_cast<uint32_t>(value6);
}
}   // namespace ns_SendEventForLoadedIdles

// @f4 0x1416a7d00
namespace ns_lambda_24438e4e_operator_call {
uint64_t BShkbAnimationGraph_ReceiveRequestImpl(uint64_t, uint64_t, uint32_t);

uint64_t lambda_24438e4e_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x18);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value3 != value2) {
        return value1;
    }
    const uint64_t callResult1 = BShkbAnimationGraph_ReceiveRequestImpl(value2, value1, 0);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint8_t*>(value5) = static_cast<uint8_t>(callResult1);
    return callResult1;
}
}   // namespace ns_lambda_24438e4e_operator_call

// @f4 0x1416a7df0
namespace ns_AttachBindingAndTemplate {
// src: PC_PDB_2019 (class names)
class hkbNode;
class hkbAnimationBindingWithTriggers : public hkReferencedObject {
};

// src: PC_PDB_2019 (class and member names, bound in the shared symbol map)
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    volatile int iWriterThread;
    volatile int iLock;
};

// An idle animation loaded for the behaviour graphs: its handle, binding and template node.  Reasoned layout.
struct LoadedIdleAnimData {
    void* pHandle;
    unsigned int uiRefCount;
    hkRefPtr<hkbAnimationBindingWithTriggers> spBindingWithTriggers;   // +0x10
    const hkbNode* pTemplate;                                          // +0x18
    unsigned int uiFlags;                                              // +0x20
};

// BSTArray<LoadedIdleAnimData> LoadedHandleAndBindingA
struct LoadedIdleAnimDataArray {
    LoadedIdleAnimData& operator[](unsigned int auiIndex) { return static_cast<LoadedIdleAnimData*>(allocator.data)[auiIndex]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern LoadedIdleAnimDataArray LoadedHandleAndBindingA_2;
extern BSReadWriteLock LoadedIdleLock_2;

// src: PC_PDB_2019 0x1416a7df0
bool AttachBindingAndTemplate(unsigned int auiIndex, const hkRefPtr<hkbAnimationBindingWithTriggers>& arspBindingWithTriggers,
                              const hkbNode& arTemplate)
{
    bool bAttached = false;
    LoadedIdleLock_2.LockForRead();
    if (auiIndex < LoadedHandleAndBindingA_2.base.size) {
        LoadedHandleAndBindingA_2[auiIndex].spBindingWithTriggers = arspBindingWithTriggers;
        LoadedHandleAndBindingA_2[auiIndex].pTemplate = &arTemplate;
        bAttached = true;
    }
    LoadedIdleLock_2.UnlockRead();
    return bAttached;
}
}   // namespace ns_AttachBindingAndTemplate

// @f4 0x1416a9680
namespace ns_Find_AnimationFileManagerSingleton {
uint32_t Find_AnimationFileManagerSingleton(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 16);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint8_t* p = *reinterpret_cast<const uint8_t* const*>(arr + 0) + i * 40ULL;
        if (*reinterpret_cast<const uint64_t*>(p + 32) == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace ns_Find_AnimationFileManagerSingleton

// @f4 0x1416a9a50
namespace ns_BSAnimationGraphManager_VisitActiveGraph_lambda_24438e4e {
extern unsigned tls_index;                     // _tls_index
extern "C" __declspec(thread) int etMemContextS_2;   // thread-local load marker

extern "C" void BSSpinLock_Lock(BSSpinLock* apLock, const void* apName);   // BSSpinLock::Lock  // src: PDB 1.10.155
extern "C" bool BShkbAnimationGraph_ReceiveRequestImpl(void* apGraph, const void* apEvent, void* apUnused); // BShkbAnimationGraph::ReceiveRequestImpl  // src: PDB 1.10.155

struct SendEventData {
    uint8_t pad0[0x18];
    void* spAnimGraph;
};

struct SendEventFunctor {
    SendEventData* arSendEvent;
    bool* bSent;
};

struct GraphArray {
    uint32_t flags;      // 0x00
    uint32_t pad;        // 0x04
    union {
        void** pExternal;   // 0x08
        void* internal[1];  // 0x08
    } buffer;
    uint32_t size;       // 0x10
};

struct BSAnimationGraphManager {       // src: PDB 1.10.155
    uint8_t pad0[0x40];
    GraphArray spGraphA;               // 0x40
    uint8_t pad1[0x70];                // 0x58 .. 0xc8
    BSSpinLock slUpdateLock;           // 0xc8
    BSSpinLock slDependentManagerLock; // 0xd0
    uint32_t uiActiveGraph;            // 0xd8
};

// Saves the thread-local marker on entry.
struct MarkerGuard {
    int saved;
    MarkerGuard() : saved(etMemContextS_2) { etMemContextS_2 = 0x73; }
};

// Holds the manager's update lock.
struct LockHolder {
    BSSpinLock* lock;
    LockHolder(BSAnimationGraphManager* manager) : lock(&manager->slUpdateLock) {}
};

// Visits the active graph under the manager's update lock.
// BSAnimationGraphManager::VisitActiveGraph<SendEventForLoadedIdles lambda>  // src: PDB 1.10.155
void BSAnimationGraphManager_VisitActiveGraph_lambda_24438e4e(BSAnimationGraphManager* apManager, const SendEventFunctor* apFunctor)
{
    MarkerGuard guard;
    LockHolder holder(apManager);
    BSSpinLock_Lock(holder.lock, nullptr);

    uint32_t uiActiveGraph = apManager->uiActiveGraph;
    if (uiActiveGraph < apManager->spGraphA.size)
    {
        void** graphs = (apManager->spGraphA.flags & 0x80000000u)
            ? (void**)((uint8_t*)apManager + 0x48)
            : apManager->spGraphA.buffer.pExternal;
        void* pGraph = apFunctor->arSendEvent->spAnimGraph;
        if (graphs[uiActiveGraph] == pGraph)
            *apFunctor->bSent = BShkbAnimationGraph_ReceiveRequestImpl(pGraph, apFunctor->arSendEvent, nullptr);
    }

    if (holder.lock != nullptr)
    {
        unsigned int uiLockCount = holder.lock->lockCount;
        unsigned int uiDecremented = uiLockCount - 1;
        if (uiDecremented == 0)
        {
            holder.lock->owningThread = uiDecremented;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&holder.lock->lockCount, uiDecremented, uiLockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&holder.lock->lockCount);
        }
    }

    etMemContextS_2 = guard.saved;
}
}   // namespace ns_BSAnimationGraphManager_VisitActiveGraph_lambda_24438e4e

// @f4 0x1416a9b20
namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_ctor {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_ctor

// @f4 0x1416a9b40
namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_ctor

// @f4 0x1416a9d00
namespace ns_LoadedIdleAnimData_ctor {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString&);
    ~BSFixedString();

private:
    const char* data;
};

class BSAnimationDBData;
namespace BShkbHkxDB
{
struct DBTraits;
}

namespace BSResource
{
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };
template <class Data, class Args> class Entry;

template <class EntryType, class DB>
class RHandleType
{
public:
    RHandleType(const RHandleType& source) : entry(source.release()) {}
    ~RHandleType();

private:
    EntryType* release() const
    {
        EntryType* ownedEntry = entry;
        entry = nullptr;
        return ownedEntry;
    }

    mutable EntryType* entry;
};
}

typedef BSResource::EntryDB<BShkbHkxDB::DBTraits> IdleDB;
typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, IdleDB>::CArgs> IdleEntry;
typedef BSResource::RHandleType<IdleEntry, IdleDB> IdleHandle;

class LoadedIdleAnimData
{
public:
    LoadedIdleAnimData(const BSFixedString&, const IdleHandle&, unsigned __int64);
    ~LoadedIdleAnimData();

private:
    BSFixedString animationName;
    IdleHandle resource;
    hkRefPtr<hkReferencedObject> animation;
    unsigned __int64 animationIndex;
    unsigned __int64 animationID;
};

// src: PDB 1.10.155
LoadedIdleAnimData::LoadedIdleAnimData(const BSFixedString& name, const IdleHandle& handle, unsigned __int64 id)
    : animationName(name), resource(handle), animation(), animationIndex(0xffffffffU), animationID(id)
{}
}   // namespace ns_LoadedIdleAnimData_ctor

// @f4 0x1416a9d50
namespace ns_LoadingHandleQueue_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// LoadingHandleQueue_ctor: construct the array allocator and base, then return it.
void* LoadingHandleQueue_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_LoadingHandleQueue_ctor

// @f4 0x1416a9d70
namespace ns_LoadingIdleAnimData_ctor_LoadingIdleAnimData {
struct FixedString
{
    const char* text;

    FixedString();
};

void BSFixedString_ctor_void(FixedString* string);
void BSFixedString_operator_assign_BSFixedString(FixedString* destination, const FixedString* source);

inline FixedString::FixedString()
{
    BSFixedString_ctor_void(this);
}

struct ResourceNames
{
    FixedString name;
    FixedString path;
};

struct OwnedResource;
struct ResourceOwner
{
    OwnedResource* resource;

    ResourceOwner() : resource(0) {}
};

void BSResource_RHandleType_operator_assign_AnimationFileManagerSingleton(ResourceOwner* destination, ResourceOwner* source);

struct SharedResource;
struct SharedResourceDispatch
{
    void (*destroy)(SharedResource* resource, uint32_t flags);
};

struct SharedResource
{
    const SharedResourceDispatch* dispatch;
    volatile long references;
};

struct SharedResourcePtr
{
    SharedResource* resource;

    SharedResourcePtr() : resource(0) {}

    void Assign(SharedResource* replacement)
    {
        SharedResource* previous = resource;
        if (replacement != previous)
        {
            if (replacement)
            {
                _InterlockedIncrement(&replacement->references);
            }
            resource = replacement;
            if (previous && !_InterlockedDecrement(&previous->references))
            {
                previous->dispatch->destroy(previous, 1);
            }
        }
    }
};

struct ResourceBinding
{
    ResourceNames names;
    ResourceOwner owner;
    SharedResourcePtr resource;
    SharedResourcePtr dependency;

    ResourceBinding() {}

    ResourceBinding* LoadingIdleAnimData_ctor_LoadingIdleAnimData(ResourceBinding&& source);
};

ResourceBinding* ResourceBinding::LoadingIdleAnimData_ctor_LoadingIdleAnimData(ResourceBinding&& source)
{
    this->ResourceBinding::ResourceBinding();
    BSFixedString_operator_assign_BSFixedString(&names.name, &source.names.name);
    BSFixedString_operator_assign_BSFixedString(&names.path, &source.names.path);
    BSResource_RHandleType_operator_assign_AnimationFileManagerSingleton(&owner, &source.owner);
    resource.Assign(source.resource.resource);
    dependency.Assign(source.dependency.resource);
    return this;
}
}   // namespace ns_LoadingIdleAnimData_ctor_LoadingIdleAnimData

// @f4 0x1416a9e50
namespace ns_LoadingIdleAnimData_ctor_AnimationFileManagerSingleton {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object5
{
    Object6* m0; // +0x0
};

struct Object6
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void BSFixedString_ctor_BSFixedString(void*, void*);

void* LoadingIdleAnimData_ctor_AnimationFileManagerSingleton(Object* apArg1, void* apArg2, void* apArg3, Object2* apArg4, Object3* apArg5, Object5* apArg6)
{
    BSFixedString_ctor_BSFixedString(apArg1, apArg2);
    BSFixedString_ctor_BSFixedString(&apArg1->m8, apArg3);
    void* value = apArg4->m0;
    apArg4->m0 = 0;
    apArg1->m10 = value;
    apArg1->m18 = apArg5->m0;
    if (apArg5->m0 != 0)
    {
        _InterlockedIncrement((long*)&apArg5->m0->m8);
    }
    apArg1->m20 = apArg6->m0;
    if (apArg6->m0 != 0)
    {
        _InterlockedIncrement((long*)&apArg6->m0->m8);
    }
    return apArg1;
}
}   // namespace ns_LoadingIdleAnimData_ctor_AnimationFileManagerSingleton

// @f4 0x1416a9ed0
namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_dtor {
extern void LoadedIdleAnimData_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                LoadedIdleAnimData_dtor(data);
                data += 0x28;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_dtor

// @f4 0x1416a9f40
namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_dtor {
extern void LoadingIdleAnimData_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                LoadingIdleAnimData_dtor(data);
                data += 0x28;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_dtor

// @f4 0x142bfc4b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationFileManagerSingleton {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationFileManagerSingleton()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationFileManagerSingleton

// @f4 0x142bfc4c0
namespace ns_atexit_LoadedHandleAndBindingA {
extern BSTArrayHeapAllocator LoadedHandleAndBindingA_2;
extern BSTArrayBase LoadedHandleAndBindingA_iSize;
void LoadedIdleAnimData_dtor(void* item);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x145b02f38: its items (LoadedIdleAnimData_dtor), its block, then the base and allocator.
void atexit_LoadedHandleAndBindingA()
{
    char* item = static_cast<char*>(LoadedHandleAndBindingA_2.data);
    if (item) {
        uint32_t count = LoadedHandleAndBindingA_iSize.size;
        if (count) {
            size_t n = count;
            do {
                LoadedIdleAnimData_dtor(item);
                item += 0x28;
            } while (--n);
        }
        LoadedHandleAndBindingA_2.Deallocate();
        LoadedHandleAndBindingA_iSize.size = 0;
    }
    BSTArrayBase_dtor(&LoadedHandleAndBindingA_iSize);
    BSTArrayHeapAllocator_dtor(&LoadedHandleAndBindingA_2);
}
}   // namespace ns_atexit_LoadedHandleAndBindingA

// @f4 0x142bfc530
namespace ns_atexit_LoadingQueue {
extern BSTArrayHeapAllocator LoadingQueue;
extern BSTArrayBase LoadingQueue_LoadingHandleAndBindingQueue_iSize;
void LoadingIdleAnimData_dtor(void* item);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x145b02f58: its items (LoadingIdleAnimData_dtor), its block, then the base and allocator.
void atexit_LoadingQueue()
{
    char* item = static_cast<char*>(LoadingQueue.data);
    if (item) {
        uint32_t count = LoadingQueue_LoadingHandleAndBindingQueue_iSize.size;
        if (count) {
            size_t n = count;
            do {
                LoadingIdleAnimData_dtor(item);
                item += 0x28;
            } while (--n);
        }
        LoadingQueue.Deallocate();
        LoadingQueue_LoadingHandleAndBindingQueue_iSize.size = 0;
    }
    BSTArrayBase_dtor(&LoadingQueue_LoadingHandleAndBindingQueue_iSize);
    BSTArrayHeapAllocator_dtor(&LoadingQueue);
}
}   // namespace ns_atexit_LoadingQueue

// @f4 0x142bfc5a0
namespace ns_atexit_WaitingForEventSendAS {
struct atexit_WaitingForEventSendAS_Element {
    uint8_t data[0x28];
};

void LoadingIdleAnimData_dtor(atexit_WaitingForEventSendAS_Element* element);
void BSTArrayBase_dtor(uint32_t* size);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern BSTArrayHeapAllocator WaitingForEventSendAS;
extern uint32_t WaitingForEventSendAS_iSize;

// Exit-time destructor of a global array: destroys each element, frees the storage and tears the array down.
void atexit_WaitingForEventSendAS()
{
    atexit_WaitingForEventSendAS_Element* element = (atexit_WaitingForEventSendAS_Element*)WaitingForEventSendAS.data;
    if (element) {
        uint32_t count = WaitingForEventSendAS_iSize;
        if (count) {
            uint64_t remaining = count;
            do {
                LoadingIdleAnimData_dtor(element);
                ++element;
                --remaining;
            } while (remaining);
        }
        WaitingForEventSendAS.Deallocate();
        WaitingForEventSendAS_iSize = 0;
    }
    BSTArrayBase_dtor(&WaitingForEventSendAS_iSize);
    BSTArrayHeapAllocator_dtor(&WaitingForEventSendAS);
}
}   // namespace ns_atexit_WaitingForEventSendAS

// @f4 0x142bfc610
namespace ns_atexit_anonymous_namespace_GetHandleAndNameAtIndex_nullHandle {
struct EntryQueue {
    void BSResource_EntryQueue_Push_BGSAIWorldLocation_3(void* apEntry);
};

struct EntryDB {
    uint8_t pad0[0x22a00];
    uint32_t uiQueueIndex;
};

extern EntryDB* BSTSingletonSDMBase_pinstanceS;
extern void* nullHandle_AnimationFileManagerSingleton;

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* apEntry);

void atexit_anonymous_namespace_GetHandleAndNameAtIndex_nullHandle()
{
    void* pEntry = nullHandle_AnimationFileManagerSingleton;
    if (pEntry) {
        EntryDB* pDB = BSTSingletonSDMBase_pinstanceS;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry)) {
            uint32_t uiPrev = pDB->uiQueueIndex + 31;
            uint64_t uiSlot = uiPrev ^ (uiPrev & ~31u);
            ((EntryQueue*)&((void**)pDB)[uiSlot + uiSlot * 2 + 17632])[0].BSResource_EntryQueue_Push_BGSAIWorldLocation_3(pEntry);
        }
    }
}
}   // namespace ns_atexit_anonymous_namespace_GetHandleAndNameAtIndex_nullHandle

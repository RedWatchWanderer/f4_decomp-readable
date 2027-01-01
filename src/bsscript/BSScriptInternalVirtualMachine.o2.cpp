// Functions of bsscript/BSScriptInternalVirtualMachine in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <new>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "shared/BSTArrayIterator.h"
#include "shared/HashMap.h"
#include "shared/RefCounted.h"
#include "shared/RemovedEntry.h"
#include "shared/ScatterEntry.h"
#include "BSScrapArray.h"
#include "shared/BSTMessageQueue.h"
#include "shared/ScatterTableEntry.h"
#include "shared/HashTable.h"
#include "shared/HashEntry.h"
#include "BSNonReentrantSpinLock.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "shared/RefObject.h"
#include "types/BSScript_Internal_IFuncCallQuery.h"
#include "layout/BSTBTreePolicy_Object.h"

// @f4 0x142766f90  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_ScriptNode {

// The counters of a BSTScatterTable (the entries live in the allocator, passed in).
struct ScatterTableHeader
{
    ScatterTableEntry* GetFreeEntry(ScatterTableEntry* entries);

    uint32_t pad00;
    uint32_t uiSize;   // +0x04
    uint32_t uiFree;  // +0x08
    uint32_t uiLastFree;  // +0x0c
};

// src: reasoned name (BSTScatterTable get_free_entry): walks down from the last free slot to the next unused one.
ScatterTableEntry* ScatterTableHeader::GetFreeEntry(ScatterTableEntry* apTable)
{
    ScatterTableEntry* presult = 0;
    if (uiFree)
    {
        uint32_t mask = uiSize - 1;
        do
        {
            uiLastFree = (uiLastFree - 1) & mask;
            ScatterTableEntry* pentry = &apTable[uiLastFree];
            if (!pentry->next)
                presult = pentry;
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_ScriptNode

// @f4 0x142766ff0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_VirtualMachine {
struct BSTScatterTableEntry
{
    char field_0[0x18];
    BSTScatterTableEntry* pNext;
};


// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_VirtualMachine(HashTable* table, BSTScatterTableEntry* apTable)
{
    BSTScatterTableEntry* presult = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            BSTScatterTableEntry* pentry = &apTable[table->freeCursor];
            if (!pentry->pNext)
                presult = pentry;
        } while (!presult);
        table->freeCount = count - 1;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_VirtualMachine

// @f4 0x142767040  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_AttachedScript {
struct BSTScatterTableEntry
{
    char field_0[0x18];
    BSTScatterTableEntry* pNext;
};


// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_AttachedScript(HashTable* table, BSTScatterTableEntry* apTable)
{
    BSTScatterTableEntry* presult = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            BSTScatterTableEntry* pentry = &apTable[table->freeCursor];
            if (!pentry->pNext)
                presult = pentry;
        } while (!presult);
        table->freeCount = count - 1;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_AttachedScript

// @f4 0x142767090  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_Internal_EventRelay {
// BSTScatterTableEntry<unsigned___int64, BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSTScatterTableEntry {
    uint64_t Key;
    void* Value;
    BSTScatterTableEntry* pNext;
};

// BSTScatterTableKernel for keys unsigned___int64 and values BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry* GetNewEntry(BSTScatterTableEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry* apTable)
{
    BSTScatterTableEntry* presult = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_Internal_EventRelay

// @f4 0x1427670f0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_uint64_Object {


HashEntry* BSTScatterTableKernel_GetNewEntry_uint64_Object(HashTable* table, HashEntry* apTable)
{
    const uint32_t freeCount = table->freeCount;
    HashEntry* presult = 0;
    if (freeCount)
    {
        const uint32_t mask = table->capacity - 1;
        size_t cursor = table->freeCursor;
        do
        {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            table->freeCursor = static_cast<uint32_t>(cursor);
            HashEntry* pentry = apTable + index;
            if (!pentry->next)
                presult = pentry;
        } while (!presult);
        table->freeCount = freeCount - 1;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_uint64_Object

// @f4 0x142767150  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_Struct {
// BSTScatterTableEntry<unsigned___int64, BSTSmartPointer<BSScript::Struct,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSTScatterTableEntry {
    uint64_t Key;
    void* Value;
    BSTScatterTableEntry* pNext;
};

// BSTScatterTableKernel for keys unsigned___int64 and values BSTSmartPointer<BSScript::Struct,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry* GetNewEntry(BSTScatterTableEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry* apTable)
{
    BSTScatterTableEntry* presult = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_Struct

// @f4 0x1427671b0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_uint64_BSTScatterTableHeapAllocator {
// BSTScatterTableEntry<unsigned___int64, unsigned___int64>: one slot of the hash table.
struct BSTScatterTableEntry_unsigned___int64_unsigned___int64 {
    uint64_t Key;
    uint64_t Value;
    BSTScatterTableEntry_unsigned___int64_unsigned___int64* pNext;
};

// BSTScatterTableKernel for keys unsigned___int64 and values unsigned___int64: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_unsigned___int64_unsigned___int64* GetNewEntry(BSTScatterTableEntry_unsigned___int64_unsigned___int64* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry_unsigned___int64_unsigned___int64* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry_unsigned___int64_unsigned___int64* apTable)
{
    BSTScatterTableEntry_unsigned___int64_unsigned___int64* presult = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_uint64_BSTScatterTableHeapAllocator

// @f4 0x142767790  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_CodeTasklet {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_CodeTasklet(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_CodeTasklet(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_InitialReserve_CodeTasklet

// @f4 0x142767910  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSScript_StatsEvent {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_MoveItems_BSScript(CharPtrArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(char*));
}
}   // namespace ns_BSTArray_MoveItems_BSScript_StatsEvent

// @f4 0x142767940  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_VirtualMachine {
struct BSScript_Internal_VirtualMachine_QueuedUnbindRefs;  // BSScript::Internal::VirtualMachine::QueuedUnbindRefs

// BSTArray<BSScript::Internal::VirtualMachine::QueuedUnbindRefs, BSTArrayHeapAllocator>
struct BSScript_Internal_VirtualMachine_QueuedUnbindRefsArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSScript_Internal_VirtualMachine_QueuedUnbindRefsArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 16  /* sizeof(BSScript::Internal::VirtualMachine::QueuedUnbindRefs) */);
}
}   // namespace ns_BSTArray_MoveItems_VirtualMachine

// @f4 0x142767970  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_SuspendedStack {
struct BSScript_Internal_SuspendedStack;  // BSScript::Internal::SuspendedStack

// BSTArray<BSScript::Internal::SuspendedStack, BSTArrayHeapAllocator>
struct BSScript_Internal_SuspendedStackArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSScript_Internal_SuspendedStackArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 16  /* sizeof(BSScript::Internal::SuspendedStack) */);
}
}   // namespace ns_BSTArray_MoveItems_SuspendedStack

// @f4 0x1427679a0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_Array {
struct BSTSmartPointerBSScript_ArrayBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSScript::Array,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSScript::Array,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSScript_ArrayBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerBSScript_ArrayBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(BSTSmartPointer<BSScript::Array,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_MoveItems_Array

// @f4 0x1427679d0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_ObjectTypeInfo {
struct BSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_MoveItems_ObjectTypeInfo

// @f4 0x142767a00  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_Struct {
struct BSTSmartPointerBSScript_StructBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSScript::Struct,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSScript::Struct,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSScript_StructBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerBSScript_StructBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(BSTSmartPointer<BSScript::Struct,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_MoveItems_Struct

// @f4 0x142767a30  bscore/bstbtree.h:952
// Copies a run of elements to the destination, then the matching run seven elements further on.
void BSTBTreePolicy_MoveToNode_BSScript(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}

// @f4 0x142767ab0  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_BSScript {
struct Node;

extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_BSScript(layout::BSTBTreePolicy_Object* pool)
{
    uint8_t* presult = reinterpret_cast<uint8_t*>(pool->pAvailNodes);
    if (presult != nullptr) {
        pool->pAvailNodes = reinterpret_cast<Node*>(*reinterpret_cast<void**>(presult + 0x30));
    } else {
        presult = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        pool->uiAllocatedSize += 6;
    }
    *reinterpret_cast<void**>(presult + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(presult + 0x68) = 0;
    return presult;
}
}   // namespace ns_BSTBTreePolicy_NewNode_BSScript

// @f4 0x142767b00  bscore/bstlocklessqueue.h:289
// src: PDB 1.10.155 name BSTLocklessQueue::PtrMultiProdCons::Next.
// Lock-free ring of 256 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing {
    void* QueueA[256];
    volatile long uiQueueStart;
    char pad804[0x7c];
    volatile long uiQueueFetched;
    char pad884[0x7c];
    volatile long uiQueueEnd;
};

// description (ours): (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* BSTLocklessQueue_PtrMultiProdCons_SuspendedStack_256_Next(LockFreePointerRing* ring)
{
    unsigned int i = ring->uiQueueStart;
    for (;;) {
        if (i == ring->uiQueueEnd)
            return 0;
        if (_InterlockedCompareExchange(&ring->uiQueueStart, i + 1, i) == i)
            break;
        i = ring->uiQueueStart;
    }
    void* pelement = ring->QueueA[i & 0xff];
    ring->QueueA[i & 0xff] = 0;
    unsigned int j = ring->uiQueueFetched;
    while (!ring->QueueA[ring->uiQueueFetched & 0xff]) {
        if (ring->uiQueueFetched == ring->uiQueueStart)
            break;
        if (_InterlockedCompareExchange(&ring->uiQueueFetched, j + 1, j) != j)
            break;
        j = ring->uiQueueFetched;
    }
    return pelement;
}

// @f4 0x142767bb0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSScript_Stack_BSTSmartPointerIntrusiveRefCount()
{
}

// @f4 0x142767bc0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSScript_Stack_BSTScatterTableScrapAllocator()
{
}

// @f4 0x142767bd0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSScript_ObjectTypeInfo_BSTSmartPointerIntrusiveRefCount()
{
}

// @f4 0x142767be0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_ScriptNode()
{
}

// @f4 0x142767bf0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSScript_StructTypeInfo_BSTSmartPointerIntrusiveRefCount()
{
}

// @f4 0x142767c00  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TargetList {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TargetList()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TargetList

// @f4 0x142767c10  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_VirtualMachine()
{
}

// @f4 0x142767c20  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_AttachedScript()
{
}

// @f4 0x142767c30  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_Internal_EventRelay()
{
}

// @f4 0x142767c40  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_uint64_Object()
{
}

// @f4 0x142767c50  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_Struct()
{
}

// @f4 0x142767c60  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_uint64_BSTScatterTableHeapAllocator()
{
}

// @f4 0x142767c70  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSScript_StatsEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class BSTEventSource_BSScript_StatsEvent;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, BSTEventSource_BSScript_StatsEvent* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_BSScript_StatsEvent {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_BSScript_StatsEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_BSScript_StatsEvent::BSTEventSource_BSScript_StatsEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_BSScript_StatsEvent_Notify

// @f4 0x142767f90  bssystem/BSTMessageQueue.h:119
struct Queue {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual bool DoTryPop(void* out);
    volatile long uiLock;
    bool BSTCommonMessageQueue_BSScript_Internal_FunctionMessage_Pop(void* aMessage);
};
bool Queue::BSTCommonMessageQueue_BSScript_Internal_FunctionMessage_Pop(void* aMessage) {
    bool acquired;
    do {
        acquired = _InterlockedCompareExchange(&uiLock, 1, 0) == 0;
    } while (!acquired);
    _mm_mfence();
    bool bResult = DoTryPop(aMessage);
    _mm_mfence();
    _InterlockedCompareExchange(&uiLock, 0, 1);
    return bResult;
}

// @f4 0x142767fe0  bssystem/BSTMessageQueue.h:298
void BSTCommonStaticMessageQueue_BSScript_Internal_SuspendedStack_128_TryPop();

void BSTCommonStaticMessageQueue_BSScript_Internal_SuspendedStack_128_Pop(void)
{
    BSTCommonStaticMessageQueue_BSScript_Internal_SuspendedStack_128_TryPop();
    return;
}

// @f4 0x142767ff0  bscore/bstlocklessqueue.h:354
namespace ns_BSTLocklessQueue_ObjQueueBase_Produce_BSScript {
struct Object;

struct Object
{
    uint8_t pad0[0x800];
    unsigned char m800; // +0x800
};

void BSTLocklessQueue_PtrMultiProdCons_Add_BSScript(void*);

void BSTLocklessQueue_ObjQueueBase_Produce_BSScript(Object* apArg1)
{
    BSTLocklessQueue_PtrMultiProdCons_Add_BSScript(&apArg1->m800);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_Produce_BSScript

// @f4 0x142768000  bssystem/BSTMessageQueue.h:97
#pragma push_macro("ENGINE_LOCKS_H")
namespace ns_BSTCommonMessageQueue_BSScript_Internal_FunctionMessage_Push {
// engine-locks.h: the engine's scoped locks, written as the inline helpers the game's compiler expanded.
// Our own code, written to the layouts and names in the 2019 PC development build's symbols.
//
// What each part gives under VC2012 x64 /O2:
//   BSAutoLock<BSSpinLock>              lea rbx,[obj+off]; mov rcx,rbx; xor edx,edx; call 1400244d0 ... test rbx,rbx; je;
//                                       then BSSpinLock::Unlock inline (mov e?x,[rbx+4]; lea e?x,[r?x-1]; ... lock dec)
//   BSAutoReadLock / BSAutoWriteLock    call 141b10930 / 141b109b0 ... test reg,reg; je; call 141b10bf0 / 141b10c00
//   BSAutoLock<BSNonReentrantSpinLock>  CAS 0->1, Sleep(0) for up to 0x2710 tries then Sleep(1), mfence ...
//                                       test reg,reg; je; mfence; xchg [reg],zero
//   LockWord / UnlockWord               the bool try-lock spin (lock cmpxchg; sete cl; test cl,cl; je back), mfence ...
//                                       mfence; xor edx,edx; mov eax,1; lock cmpxchg [l],edx
// The `test reg,reg; je` before every unlock is BSAutoLock's destructor testing its pointer. Keep the guard a local
// object; a hand-written Lock()/Unlock() pair loses that test.
//
// Spelling rules found while proving it:
//   - BSSpinLock comes from the shared BSSpinLock.h (standards Q5); its inline Unlock is the release.
//   - Construct the guard from the lock object (reference): there is no null test before the lock call.
//   - When the lock is the first member (offset 0), read the guarded data through an inline accessor, as the game's
//     code did (map.size(), not map.capacity - map.free): read field by field in the same function, the compiler
//     proves the pointer non-null and drops the destructor's test.
//   - A try-lock must keep its result in a named bool (bool got = CAS == 0; return got;) to keep the game's sete.
//   - BSReadWriteLock is a class; the policies are struct templates over the mutex, and BSAutoLock takes the policy
//     as a template template argument, so BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> mangles as the
//     symbols' ?$BSAutoLock@VBSReadWriteLock@@UBSAutoLockReadLockPolicy@@.
#ifndef ENGINE_LOCKS_H
#define ENGINE_LOCKS_H


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);   // __imp_Sleep 0x142c175b8





typedef BSAutoLock<BSSpinLock> BSSpinLockGuard;
typedef BSAutoLock<BSNonReentrantSpinLock> BSNonReentrantSpinLockGuard;
typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> BSAutoReadLock;
typedef BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> BSAutoWriteLock;

// A plain lock word spun on through a bool try (BSTCommonMessageQueue<T>'s lock at +8). The named bool is what
// keeps the game's `sete cl; test cl,cl`: `return CAS(...) == 0;` folds into a jne and moves the base register.
inline bool TryLockWord(uint32_t& word) {
    bool got = _InterlockedCompareExchange(reinterpret_cast<long*>(&word), 1, 0) == 0;
    return got;
}
inline void LockWord(uint32_t& word) {
    while (!TryLockWord(word)) {
    }
    _mm_mfence();
}
inline void UnlockWord(uint32_t& word) {
    _mm_mfence();
    _InterlockedCompareExchange(reinterpret_cast<long*>(&word), 0, 1);
}

#endif

namespace BSScript { namespace Internal { struct FunctionMessage; } }


template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T> {
public:
    bool Push(const T& message);
    bool TryPush(const T& message);
    bool Pop(T& message);
    bool TryPop(T& message);
    virtual bool DoTryPush(const T& message);
    virtual bool DoTryPop(T& message);

    uint32_t uiLock;
};

template <class T>
bool BSTCommonMessageQueue<T>::Push(const T& aMessage)
{
    LockWord(uiLock);
    bool bResult = DoTryPush(aMessage);
    UnlockWord(uiLock);
    return bResult;
}

// src: PC_PDB_2019 0x142768000
template bool BSTCommonMessageQueue<BSScript::Internal::FunctionMessage>::Push(const BSScript::Internal::FunctionMessage& message);
}   // namespace ns_BSTCommonMessageQueue_BSScript_Internal_FunctionMessage_Push
#pragma pop_macro("ENGINE_LOCKS_H")

// @f4 0x142768050  bssystem/BSTMessageQueue.h:270
namespace ns_BSTCommonStaticMessageQueue_BSScript_Internal_SuspendedStack_128_Push {
void BSTCommonStaticMessageQueue_BSScript_Internal_SuspendedStack_128_TryPush();

void BSTCommonStaticMessageQueue_BSScript_Internal_SuspendedStack_128_Push(void)
{
    BSTCommonStaticMessageQueue_BSScript_Internal_SuspendedStack_128_TryPush();
    return;
}
}   // namespace ns_BSTCommonStaticMessageQueue_BSScript_Internal_SuspendedStack_128_Push

// @f4 0x142768190  bscore/bstbtree.h:347
struct BTreeNode
{
    uint64_t Entries[6];
    BTreeNode* pNodes[7];
    uint32_t uiUsedEntries;
};

struct BTreeSet
{
    uint64_t pScrapHeap;
    uint64_t unk08;
    BTreeNode* pRoot;
};
bool BSTBTreePolicy_QContainsKeyImpl_BSTSmartPointer(BTreeSet* set, const uint64_t& key)
{
    if (set->pRoot)
    {
        bool found = false;
        BTreeNode* node = set->pRoot;
        do
        {
            uint32_t count = node->uiUsedEntries;
            uint32_t lo = 0;
            uint32_t hi = count;
            while (lo < hi)
            {
                uint32_t mid = (lo + hi) >> 1;
                if (key <= node->Entries[mid])
                    hi = mid;
                else
                    lo = mid + 1;
            }
            if (hi < count && node->Entries[hi] == key)
            {
                found = true;
                break;
            }
            node = node->pNodes[hi];
        } while (node);
        return found;
    }
    return false;
}

// @f4 0x142768290  bsscript/BSScriptUtilities.h:221
namespace ns_BSScript_Internal_WritableTypeTable_QEmpty {
struct Array {
    char pad00[0xc];
    uint32_t uiSize;    // 0C
    uint32_t uiFree;  // 10

    uint32_t Count() const { return uiSize - uiFree; }
};
struct WritableTypeTable {
    Array* pObjTypeMap;
    Array* pStructTypeMap;
    bool QEmpty();
};

// True when either array is missing or empty.
bool WritableTypeTable::QEmpty()
{
    Array* first = pObjTypeMap;
    if (!first || !first->Count()) {
        return true;
    }
    Array* second = pStructTypeMap;
    if (!second || !second->Count()) {
        return true;
    }
    return false;
}
}   // namespace ns_BSScript_Internal_WritableTypeTable_QEmpty

// @f4 0x1427682c0  bssystem/bstpointerandflags.h:173
// src: PDB 1.10.155 name BSTPointerAndFlags::QFlag; description (ours): tests an indexed bit in a 64-bit flag word.
bool BSTPointerAndFlags_BSTSmartPointer_Object_QFlag(const unsigned __int64* flags, unsigned int index)
{
    return (*flags & (1ULL << index)) != 0;
}

// @f4 0x1427682d0  bsscript/BSScriptObject.h:175
// src: PDB 1.10.155 name BSScript::Object::QHasPropInitsRemaining; description (ours): tests whether any flag bits above the lowest three are set.
bool BSScript_Object_QHasPropInitsRemaining(const unsigned int* flags)
{
    return (*flags & ~7u) > 0u;
}

// @f4 0x1427682e0  bsscript/BSScriptInternalEventRelay.h:52
// An object with two signed 32-bit values at +0x14 and +0x18.
struct Counter
{
	void* unk00;   // 00
	void* unk08;   // 08
	int unk10;     // 10
	int kEvents_uiSize;   // 14
	int kEvents_uiFree;  // 18

	bool BSScript_Internal_EventRelay_QHasRelays() const;
};

// True when the two values differ (their difference is not zero).
bool Counter::BSScript_Internal_EventRelay_QHasRelays() const
{
	return kEvents_uiSize - kEvents_uiFree != 0;
}

// @f4 0x1427682f0  bsscript/BSScriptObject.h:70
// src: PDB 1.10.155 name BSScript::Object::QInitialized; description (ours): returns bit one of the referenced 32-bit value.
uint32_t BSScript_Object_QInitialized(const uint32_t* value) {
    return (*value >> 1) & 1u;
}

// @f4 0x142768300  bsscript/BSScriptStack.h:324
namespace ns_BSScript_Stack_QIsInitStack {
struct Stack
{
    char pad00[0x84];
    uint32_t eStackType;                 // 0x84

    bool BSScript_Stack_QIsInitStack() const;
};

bool Stack::BSScript_Stack_QIsInitStack() const
{
    return eStackType - 1 <= 1;
}
}   // namespace ns_BSScript_Stack_QIsInitStack

// @f4 0x142768310  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_QKey_Stack(void* object)
{
    return object;
}

// @f4 0x142768320  bscore/BSTScatterTable.h:1615
// Returns the object it is given.
void* BSTScatterTableDefaultKVStorage_QKey_ScriptNode(void* object)
{
    return object;
}

// @f4 0x142768330  bscore/BSTScatterTable.h:1615
// Returns its argument unchanged.
void* BSTScatterTableDefaultKVStorage_QKey_TargetList(void* object)
{
    return object;
}

// @f4 0x142768340  bscore/BSTScatterTable.h:1615
// Returns its argument unchanged.
void* BSTScatterTableDefaultKVStorage_QKey_VirtualMachine(void* object)
{
    return object;
}

// @f4 0x142768350  bscore/BSTScatterTable.h:1615
namespace ns_BSTScatterTableDefaultKVStorage_QKey_AttachedScript {
struct Obj;

Obj* BSTScatterTableDefaultKVStorage_QKey_AttachedScript(Obj* self)
{
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_AttachedScript

// @f4 0x142768360  bscore/BSTScatterTable.h:1615
// Returns the pointer it is given (identity).
void* BSTScatterTableDefaultKVStorage_QKey_uint64_EventRelay(void* object)
{
    return object;
}

// @f4 0x142768370  bscore/BSTScatterTable.h:1615
// Returns its argument unchanged.
void* BSTScatterTableDefaultKVStorage_QKey_uint64_Object(void* object)
{
    return object;
}

// @f4 0x142768380  bscore/BSTScatterTable.h:1615
// Returns the object it is given.
void* BSTScatterTableDefaultKVStorage_QKey_Struct(void* object)
{
    return object;
}

// @f4 0x142768390  bscore/BSTScatterTable.h:1615
// Returns its argument unchanged.
void* BSTScatterTableDefaultKVStorage_unsigned_int64_unsigned_int64_QKey(void* object)
{
    return object;
}

// @f4 0x1427683a0  bscore/BSTScatterTable.h:77
// Returns its argument unchanged.
void* BSTScatterTableEntry_QKey_Stack(void* object)
{
    return object;
}

// @f4 0x1427683b0  bscore/BSTScatterTable.h:77
// Returns its argument unchanged.
void* BSTScatterTableEntry_QKey_ScriptNode(void* object)
{
    return object;
}

// @f4 0x1427683c0  bscore/BSTScatterTable.h:77
// Returns its argument unchanged.
void* BSTScatterTableEntry_QKey_TargetList(void* object)
{
    return object;
}

// @f4 0x1427683d0  bscore/BSTScatterTable.h:77
// BSTScatterTableEntry_QKey_VirtualMachine: hands its argument back unchanged.
void* BSTScatterTableEntry_QKey_VirtualMachine(void* self)
{
    return self;
}

// @f4 0x1427683e0  bscore/BSTScatterTable.h:77
// BSTScatterTableEntry_QKey_AttachedScript: hands its argument back unchanged.
void* BSTScatterTableEntry_QKey_AttachedScript(void* self)
{
    return self;
}

// @f4 0x1427683f0  bscore/BSTScatterTable.h:77
namespace ns_BSTScatterTableEntry_QKey_Internal_EventRelay {
struct Obj;

Obj* BSTScatterTableEntry_QKey_Internal_EventRelay(Obj* self)
{
    return self;
}
}   // namespace ns_BSTScatterTableEntry_QKey_Internal_EventRelay

// @f4 0x142768400  bscore/BSTScatterTable.h:77
// Returns its argument unchanged.
void* BSTScatterTableEntry_QKey_BSScript_Object(void* object)
{
    return object;
}

// @f4 0x142768410  bscore/BSTScatterTable.h:77
// BSTScatterTableEntry_QKey_Struct: hands its argument back unchanged.
void* BSTScatterTableEntry_QKey_Struct(void* self)
{
    return self;
}

// @f4 0x142768420  bscore/BSTScatterTable.h:77
// BSTScatterTableEntry_QKey_uint64_BSTScatterTableDefaultKVStorage: hands its argument back unchanged.
void* BSTScatterTableEntry_QKey_uint64_BSTScatterTableDefaultKVStorage(void* self)
{
    return self;
}

// @f4 0x142768430  bscore/bstscrapset.h:41
// BSTScrapSet_Entry_QKey_BSTSmartPointer: hands its argument back unchanged.
void* BSTScrapSet_Entry_QKey_BSTSmartPointer(void* self)
{
    return self;
}

// @f4 0x142768440  bscore/bstbtree.h:180
namespace ns_BSTBTreePolicy_Node_QLeftEntryNode_BSTSmartPointer {
struct Object
{
    void* BSTBTreePolicy_Node_QLeftEntryNode_BSTSmartPointer(uint32_t index) const;

    uint8_t unk00[0x30];
    void* items[1]; // 0x30
};

// Returns the item at the index.
void* Object::BSTBTreePolicy_Node_QLeftEntryNode_BSTSmartPointer(uint32_t auiEntryIndex) const
{
    return items[auiEntryIndex];
}
}   // namespace ns_BSTBTreePolicy_Node_QLeftEntryNode_BSTSmartPointer

// @f4 0x142768450  bsscript/BSScriptInternalVirtualMachine.h:141
struct LocalS { int value00; };
int BSScript_Internal_AttachedScript_QLoadedFromDisk(LocalS* self) { return self->value00 & 1; }

// @f4 0x142768460  bsscript/BSScriptObject.h:150
bool BSScript_Object_QLockedForRunning(const void* self)
{
    return (*reinterpret_cast<const uint64_t*>(static_cast<const unsigned char*>(self) + 0x18) & 0xfffffffffffffffeULL) != 0;
}

// @f4 0x142768470  bsscript/BSScriptInternalVirtualMachine.cpp:251
namespace ns_BSScript_Internal_PreSaveFunctor_QObjectCount {
struct PreSaveFunctor {
    uint64_t rSaveLoadInterface;
    uint64_t TheVM;
    int uiObjectCount;
    int QObjectCount();
};

int PreSaveFunctor::QObjectCount() {
    return uiObjectCount;
}
}   // namespace ns_BSScript_Internal_PreSaveFunctor_QObjectCount

// @f4 0x142768480  bsscript/BSScriptStack.h:365
namespace ns_BSScript_Stack_QOwningTasklet {
struct Stack {
    char m_pad_0x0[0x88];
    void* pOwningTasklet;
    void* QOwningTasklet();
};

void* Stack::QOwningTasklet() { return pOwningTasklet; }
}   // namespace ns_BSScript_Stack_QOwningTasklet

// @f4 0x142768490  bssystem/bstpointerandflags.h:46
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint64_t BSTPointerAndFlags_QPtr(const uint64_t* fields) {
    return static_cast<uint64_t>(fields[0]) & 0xfffffffffffffffe;
}

// @f4 0x1427684a0  bscore/bstsmallsharedarray.h:228
void* BSTSmallSharedArray_BSScript_Internal_AttachedScript_QPtr_BSScriptInternalVirtualMachine(void* rcx)
{
    if (*(uint32_t*)rcx > 1) {
        return *(void**)((uintptr_t)rcx + 8);
    } else {
        return (void*)((uintptr_t)rcx + 8);
    }
}

// @f4 0x1427684b0  bscore/bstsmallsharedarray.h:235
void* BSTSmallSharedArray_BSScript_Internal_AttachedScript_QPtr_BSScriptInternalVirtualMachine_2(void* rcx)
{
    if (*(uint32_t*)rcx > 1) {
        return *(void**)((uintptr_t)rcx + 8);
    } else {
        return (void*)((uintptr_t)rcx + 8);
    }
}

// @f4 0x1427684c0  bscore/bstbtree.h:184
namespace ns_BSTBTreePolicy_Node_QRightEntryNode_BSTSmartPointer {
struct Object
{
    void* BSTBTreePolicy_Node_QRightEntryNode_BSTSmartPointer(uint32_t index) const;

    uint8_t unk00[0x30];
    void* items[1]; // 0x30
};

// Returns the item at the index.
void* Object::BSTBTreePolicy_Node_QRightEntryNode_BSTSmartPointer(uint32_t auiIndex) const
{
    return items[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_Node_QRightEntryNode_BSTSmartPointer

// @f4 0x1427684d0  bscore/bsthashmap.h:309
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_Stack(const int* bounds)
{
    return bounds[3] - bounds[4];
}

// @f4 0x1427684e0  bscore/bsthashmap.h:309
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_BSFixedString_uint(const int* bounds)
{
    return bounds[3] - bounds[4];
}

// @f4 0x1427684f0  bscore/bsthashmap.h:309
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_BSScript_ObjectTypeInfo(const int* bounds)
{
    return bounds[3] - bounds[4];
}

// @f4 0x142768500  bscore/bsthashmap.h:309
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_BSScript_StructTypeInfo(const int* bounds)
{
    return bounds[3] - bounds[4];
}

// @f4 0x142768510  bscore/bsthashmap.h:309
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_TargetList(const int* bounds)
{
    return bounds[3] - bounds[4];
}

// @f4 0x142768520  bscore/bsthashmap.h:309
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_BSTSmallSharedArray(const int* bounds)
{
    return bounds[3] - bounds[4];
}

// @f4 0x142768530  bscore/bsthashmap.h:309
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_uint64_EventRelay(const int* bounds)
{
    return bounds[3] - bounds[4];
}

// @f4 0x142768540  bscore/BSTObjectArena.h:154
namespace ns_BSTObjectArena_QSize_BSScript {
struct BSTObjectArena {
    uint64_t pScrapHeap;
    uint64_t pHead;
    uint64_t ppTail;
    uint64_t pCurr;
    uint64_t pAvail;
    uint64_t pCurrAddPos;
    uint64_t pCurrHeadPos;
    int Size;
};

int BSTObjectArena_QSize_BSScript(BSTObjectArena* self) {
    return self->Size;
}
}   // namespace ns_BSTObjectArena_QSize_BSScript

// @f4 0x142768550  bscore/bstsmallsharedarray.h:152
namespace ns_BSTSmallSharedArray_BSScript_Internal_AttachedScript_QSize {
// Stand-in for the owner class until include/ defines it.
struct BSTSmallSharedArray_BSScript_Internal_AttachedScript {
    int uiSize;
};

// Returns the object's value field.
int BSTSmallSharedArray_BSScript_Internal_AttachedScript_QSize(BSTSmallSharedArray_BSScript_Internal_AttachedScript* self) { return self->uiSize; }
}   // namespace ns_BSTSmallSharedArray_BSScript_Internal_AttachedScript_QSize

// @f4 0x142768560  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_Stack {
struct BSTScatterTableBase { char pad00[0x4]; unsigned int uiSize; unsigned int uiFree; };   // the members used here

// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t SubtractDwordFieldsAt4And8(const BSTScatterTableBase* fields) {
    return fields->uiSize - fields->uiFree;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_Stack

// @f4 0x142768570  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_BSFixedString_uint {
struct BSTScatterTableBase { char pad00[0x4]; unsigned int uiSize; unsigned int uiFree; };   // the members used here

// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t SubtractDwordFieldsAt4And8(const BSTScatterTableBase* fields) {
    return fields->uiSize - fields->uiFree;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BSFixedString_uint

// @f4 0x142768580  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_BSScript_ObjectTypeInfo {
struct BSTScatterTableBase { char pad00[0x4]; unsigned int uiSize; unsigned int uiFree; };   // the members used here

// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t SubtractDwordFieldsAt4And8(const BSTScatterTableBase* fields) {
    return fields->uiSize - fields->uiFree;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BSScript_ObjectTypeInfo

// @f4 0x142768590  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_BSScript_StructTypeInfo {
struct BSTScatterTableBase { char pad00[0x4]; unsigned int uiSize; unsigned int uiFree; };   // the members used here

// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t SubtractDwordFieldsAt4And8(const BSTScatterTableBase* fields) {
    return fields->uiSize - fields->uiFree;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BSScript_StructTypeInfo

// @f4 0x1427685a0  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_TargetList {
struct BSTScatterTableBase { char pad00[0x4]; unsigned int uiSize; unsigned int uiFree; };   // the members used here

// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t SubtractDwordFieldsAt4And8(const BSTScatterTableBase* fields) {
    return fields->uiSize - fields->uiFree;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_TargetList

// @f4 0x1427685b0  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_BSTSmallSharedArray {
struct BSTScatterTableBase
{
    uint32_t BSTScatterTableBase_QSizeImpl_BSTSmallSharedArray() const;

    uint8_t unk00[0x4];
    uint32_t uiSize; // 0x04
    uint32_t uiFree; // 0x08
};

// The difference of the two counts.
uint32_t BSTScatterTableBase::BSTScatterTableBase_QSizeImpl_BSTSmallSharedArray() const
{
    return uiSize - uiFree;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BSTSmallSharedArray

// @f4 0x1427685c0  bscore/BSTScatterTable.h:1243
// src: PDB 1.10.155 name BSTScatterTableBase::QSizeImpl; description (ours): combines the two unsigned fields with the observed arithmetic operation.
uint32_t BSTScatterTableBase_unsigned_int64_BSTSmartPointer_EventRelay_QSizeImpl(const uint32_t* fields) {
    return fields[1] - fields[2];
}

// @f4 0x1427685d0  bsscript/BSScriptStack.h:361
namespace ns_BSScript_Stack_QStackType {
struct Stack {
    char m_pad_0x0[0x84];
    int eStackType;
    int QStackType();
};

int Stack::QStackType() { return eStackType; }
}   // namespace ns_BSScript_Stack_QStackType

// @f4 0x1427685e0  bsscript/BSScriptStack.h:320
namespace ns_BSScript_Stack_QState {
struct Stack {
    uint64_t unk00;
    uint64_t rkPolicy;
    uint64_t pProfilePolicy;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t pTop;
    int eState;
    int QState();
};

int Stack::QState() {
    return eState;
}
}   // namespace ns_BSScript_Stack_QState

// @f4 0x1427685f0  bsscript/BSScriptInternalVirtualMachine.cpp:255
namespace ns_BSScript_Internal_PreSaveFunctor_QStructCount {
struct PreSaveFunctor
{
    uint64_t rSaveLoadInterface;
    uint64_t TheVM;
    uint32_t uiObjectCount;
    uint32_t uiStructCount;
    uint32_t QStructCount();
};

uint32_t PreSaveFunctor::QStructCount()
{
    return uiStructCount;
}
}   // namespace ns_BSScript_Internal_PreSaveFunctor_QStructCount

// @f4 0x142768600  bsscript/BSScriptInternalVirtualMachine.cpp:612
namespace ns_BSScript_Internal_WriteArrayTableFunctor_QSuccess {
struct WriteArrayTableFunctor {
    uint64_t rStorage;
    uint64_t SaveLoadInterface;
    uint64_t TheVM;
    uint8_t bSuccess;
    unsigned int QSuccess();
};

unsigned int WriteArrayTableFunctor::QSuccess() {
    return bSuccess;
}
}   // namespace ns_BSScript_Internal_WriteArrayTableFunctor_QSuccess

// @f4 0x142768610  bsscript/BSScriptInternalVirtualMachine.cpp:864
namespace ns_BSScript_Internal_WriteArraysFunctor_QSuccess {
struct WriteArraysFunctor {
    uint64_t rkStorage;
    uint64_t kSaveLoadInterface;
    uint64_t kVM;
    uint8_t bSuccess;
    unsigned int QSuccess();
};

unsigned int WriteArraysFunctor::QSuccess() {
    return bSuccess;
}
}   // namespace ns_BSScript_Internal_WriteArraysFunctor_QSuccess

// @f4 0x142768620  bsscript/BSScriptInternalVirtualMachine.cpp:552
namespace ns_BSScript_Internal_WriteDetachedObjectTableFunctor_QSuccess {
struct WriteDetachedObjectTableFunctor {
    uint64_t rkStorage;
    uint64_t kSaveLoadInterface;
    uint64_t kVM;
    uint8_t bSuccess;
    unsigned int QSuccess();
};

unsigned int WriteDetachedObjectTableFunctor::QSuccess() {
    return bSuccess;
}
}   // namespace ns_BSScript_Internal_WriteDetachedObjectTableFunctor_QSuccess

// @f4 0x142768630  bsscript/BSScriptInternalVirtualMachine.cpp:1055
namespace ns_BSScript_Internal_WriteEventRelayFunctor_QSuccess {
struct WriteEventRelayFunctor {
    uint64_t rkStorage;
    uint64_t kHandleReaderWriter;
    uint64_t kSaveLoadInterface;
    uint8_t bSuccess;
    unsigned int QSuccess();
};

unsigned int WriteEventRelayFunctor::QSuccess() {
    return bSuccess;
}
}   // namespace ns_BSScript_Internal_WriteEventRelayFunctor_QSuccess

// @f4 0x142768640  bsscript/BSScriptInternalVirtualMachine.cpp:995
namespace ns_BSScript_Internal_WriteFunctionMsgFunctor_QSuccess {
struct WriteFunctionMsgFunctor {
    uint64_t rkStorage;
    uint64_t kSaveLoadInterface;
    uint8_t bSuccess;
    unsigned int QSuccess();
};

unsigned int WriteFunctionMsgFunctor::QSuccess() {
    return bSuccess;
}
}   // namespace ns_BSScript_Internal_WriteFunctionMsgFunctor_QSuccess

// @f4 0x142768650  bsscript/BSScriptInternalVirtualMachine.cpp:443
namespace ns_BSScript_Internal_WriteObjectTableEntryFunctor_QSuccess {
struct WriteObjectTableEntryFunctor {
    uint64_t rkStorage;
    uint64_t kHandleReaderWriter;
    uint64_t kHandlePolicy;
    uint64_t kSaveLoadInterface;
    uint64_t kVM;
    uint64_t kObjHandle;
    uint8_t bSuccess;
    unsigned int QSuccess();
};

unsigned int WriteObjectTableEntryFunctor::QSuccess() {
    return bSuccess;
}
}   // namespace ns_BSScript_Internal_WriteObjectTableEntryFunctor_QSuccess

// @f4 0x142768660  bsscript/BSScriptInternalVirtualMachine.cpp:514
namespace ns_BSScript_Internal_WriteObjectTableFunctor_QSuccess {
struct WriteObjectTableFunctor {
    uint64_t rkStorage;
    uint64_t kHandleReaderWriter;
    uint64_t kHandlePolicy;
    uint64_t kSaveLoadInterface;
    uint64_t kVM;
    uint8_t bSuccess;
    unsigned int QSuccess();
};

unsigned int WriteObjectTableFunctor::QSuccess() {
    return bSuccess;
}
}   // namespace ns_BSScript_Internal_WriteObjectTableFunctor_QSuccess

// @f4 0x142768670  bsscript/BSScriptInternalVirtualMachine.cpp:829
namespace ns_BSScript_Internal_WriteObjectsFunctor_QSuccess {
struct WriteObjectsFunctor {
    uint64_t rkStorage;
    uint64_t kHandlePolicy;
    uint64_t kVM;
    uint64_t kSaveLoadInterface;
    uint8_t bSuccess;
    unsigned int QSuccess();
};

unsigned int WriteObjectsFunctor::QSuccess() {
    return bSuccess;
}
}   // namespace ns_BSScript_Internal_WriteObjectsFunctor_QSuccess

// @f4 0x142768680  bsscript/BSScriptInternalVirtualMachine.cpp:737
namespace ns_BSScript_Internal_WriteSingleObjectFunctor_QSuccess {
struct WriteSingleObjectFunctor {
    uint64_t rkStorage;
    uint64_t kHandlePolicy;
    uint64_t kSaveLoadInterface;
    uint64_t kVM;
    uint64_t kObjHandle;
    uint8_t bSuccess;
    unsigned int QSuccess();
};

unsigned int WriteSingleObjectFunctor::QSuccess() {
    return bSuccess;
}
}   // namespace ns_BSScript_Internal_WriteSingleObjectFunctor_QSuccess

// @f4 0x142768690  bsscript/BSScriptInternalVirtualMachine.cpp:692
namespace ns_BSScript_Internal_WriteStackTableFunctor_QSuccess {
struct WriteStackTableFunctor {
    uint64_t rkStorage;
    uint64_t kVM;
    uint8_t bSuccess;
    unsigned int QSuccess();
};

unsigned int WriteStackTableFunctor::QSuccess() {
    return bSuccess;
}
}   // namespace ns_BSScript_Internal_WriteStackTableFunctor_QSuccess

// @f4 0x1427686a0  bsscript/BSScriptInternalVirtualMachine.cpp:927
namespace ns_BSScript_Internal_WriteStacksFunctor_QSuccess {
struct WriteStacksFunctor {
    uint64_t rkStorage;
    uint64_t kHandlePolicy;
    uint64_t kSaveLoadInterface;
    uint64_t kVM;
    uint64_t rkStackCallbackSaveInterface;
    uint8_t bSuccess;
    unsigned int QSuccess();
};

unsigned int WriteStacksFunctor::QSuccess() {
    return bSuccess;
}
}   // namespace ns_BSScript_Internal_WriteStacksFunctor_QSuccess

// @f4 0x1427686b0  bsscript/BSScriptInternalVirtualMachine.cpp:1025
namespace ns_BSScript_Internal_WriteSuspendedStackFunctor_QSuccess {
struct WriteSuspendedStackFunctor {
    uint64_t rkStorage;
    uint64_t kSaveLoadInterface;
    uint8_t bSuccess;
    unsigned int QSuccess();
};

unsigned int WriteSuspendedStackFunctor::QSuccess() {
    return bSuccess;
}
}   // namespace ns_BSScript_Internal_WriteSuspendedStackFunctor_QSuccess

// @f4 0x1427686c0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSTSmartPointer_BSScript_Stack {
extern char BSTScatterTableKernel_deadbeef_BSScript_Stack_BSTSmartPointerIntrusiveRefCount;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BSTSmartPointer_BSScript_Stack() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BSTSmartPointer_BSScript_Stack() const
{
    return &BSTScatterTableKernel_deadbeef_BSScript_Stack_BSTSmartPointerIntrusiveRefCount;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSTSmartPointer_BSScript_Stack

// @f4 0x1427686d0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSScript_Stack_BSTScatterTableScrapAllocator {
extern char BSTScatterTableKernel_deadbeef_BSScript_Stack_BSTScatterTableScrapAllocator;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BSScript_Stack_BSTScatterTableScrapAllocator() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BSScript_Stack_BSTScatterTableScrapAllocator() const
{
    return &BSTScatterTableKernel_deadbeef_BSScript_Stack_BSTScatterTableScrapAllocator;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSScript_Stack_BSTScatterTableScrapAllocator

// @f4 0x1427686e0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSTSmartPointer_BSScript_ObjectTypeInfo {
extern char BSTScatterTableKernel_deadbeef_BSScript_ObjectTypeInfo_BSTSmartPointerIntrusiveRefCount;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BSTSmartPointer_BSScript_ObjectTypeInfo() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BSTSmartPointer_BSScript_ObjectTypeInfo() const
{
    return &BSTScatterTableKernel_deadbeef_BSScript_ObjectTypeInfo_BSTSmartPointerIntrusiveRefCount;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSTSmartPointer_BSScript_ObjectTypeInfo

// @f4 0x1427686f0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_ScriptNode {
extern char BSTScatterTableKernel_deadbeef_ScriptNode;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_ScriptNode() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_ScriptNode() const
{
    return &BSTScatterTableKernel_deadbeef_ScriptNode;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_ScriptNode

// @f4 0x142768700  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSTSmartPointer_BSScript_StructTypeInfo {
extern char BSTScatterTableKernel_deadbeef_BSScript_StructTypeInfo_BSTSmartPointerIntrusiveRefCount;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BSTSmartPointer_BSScript_StructTypeInfo() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BSTSmartPointer_BSScript_StructTypeInfo() const
{
    return &BSTScatterTableKernel_deadbeef_BSScript_StructTypeInfo_BSTSmartPointerIntrusiveRefCount;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSTSmartPointer_BSScript_StructTypeInfo

// @f4 0x142768710  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_TargetList {
extern char BSTScatterTableKernel_deadbeef_TargetList;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_TargetList() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_TargetList() const
{
    return &BSTScatterTableKernel_deadbeef_TargetList;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_TargetList

// @f4 0x142768720  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_VirtualMachine {
extern char BSTScatterTableKernel_deadbeef_VirtualMachine;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_VirtualMachine() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_VirtualMachine() const
{
    return &BSTScatterTableKernel_deadbeef_VirtualMachine;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_VirtualMachine

// @f4 0x142768730  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSTSmallSharedArray {
extern char BSTScatterTableKernel_deadbeef_AttachedScript;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BSTSmallSharedArray() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BSTSmallSharedArray() const
{
    return &BSTScatterTableKernel_deadbeef_AttachedScript;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSTSmallSharedArray

// @f4 0x142768740  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_Internal_EventRelay {
extern char BSTScatterTableKernel_deadbeef_Internal_EventRelay;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_Internal_EventRelay() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_Internal_EventRelay() const
{
    return &BSTScatterTableKernel_deadbeef_Internal_EventRelay;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_Internal_EventRelay

// @f4 0x142768750  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_uint64_Object {
extern char BSTScatterTableKernel_deadbeef_uint64_Object;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_uint64_Object() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_uint64_Object() const
{
    return &BSTScatterTableKernel_deadbeef_uint64_Object;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_uint64_Object

// @f4 0x142768760  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_Struct {
extern char BSTScatterTableKernel_deadbeef_Struct;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_Struct() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_Struct() const
{
    return &BSTScatterTableKernel_deadbeef_Struct;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_Struct

// @f4 0x142768770  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_uint64_BSTScatterTableHeapAllocator {
extern char BSTScatterTableKernel_deadbeef_uint64_BSTScatterTableHeapAllocator;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_uint64_BSTScatterTableHeapAllocator() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_uint64_BSTScatterTableHeapAllocator() const
{
    return &BSTScatterTableKernel_deadbeef_uint64_BSTScatterTableHeapAllocator;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_uint64_BSTScatterTableHeapAllocator

// @f4 0x142768780  bsscript/BSScriptArray.h:49
namespace ns_BSScript_Array_QType {
struct Array {
    uint64_t unk00;
    uint8_t unk08;
    void* QType();
};

void* Array::QType() {
    return &unk08;
}
}   // namespace ns_BSScript_Array_QType

// @f4 0x142768790  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_Stack {
struct UnkObject {
    uint64_t unk00;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_QValue_Stack(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_Stack

// @f4 0x1427687a0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_ScriptNode {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_QValue_ScriptNode(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_ScriptNode

// @f4 0x1427687b0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_TargetList {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_QValue_TargetList(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_TargetList

// @f4 0x1427687c0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_VirtualMachine {
struct UnkObject {
    uint64_t Key;
    unsigned char Value[0x10];
};

void* BSTScatterTableDefaultKVStorage_QValue_VirtualMachine(UnkObject* self) {
    return self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_VirtualMachine

// @f4 0x1427687d0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_AttachedScript {
struct UnkObject {
    uint64_t Key;
    unsigned char Value[0x10];
};

void* BSTScatterTableDefaultKVStorage_QValue_AttachedScript(UnkObject* self) {
    return self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_AttachedScript

// @f4 0x1427687e0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_uint64_EventRelay {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_QValue_uint64_EventRelay(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_uint64_EventRelay

// @f4 0x1427687f0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_uint64_Object {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_QValue_uint64_Object(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_uint64_Object

// @f4 0x142768800  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_Struct {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_QValue_Struct(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_Struct

// @f4 0x142768810  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int64_unsigned_int64_QValue {
struct UnkObject {
    uint64_t Key;
    uint64_t Value;
};

void* BSTScatterTableDefaultKVStorage_unsigned_int64_unsigned_int64_QValue(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int64_unsigned_int64_QValue

// @f4 0x142768820  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_Stack {
struct UnkObject {
    uint64_t unk00;
    void* Value;
};

void* BSTScatterTableEntry_QValue_Stack(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_Stack

// @f4 0x142768830  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_ScriptNode {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableEntry_QValue_ScriptNode(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_ScriptNode

// @f4 0x142768840  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_TargetList {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableEntry_QValue_TargetList(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_TargetList

// @f4 0x142768850  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_VirtualMachine {
struct UnkObject {
    uint64_t Key;
    unsigned char Value[0x10];
};

void* BSTScatterTableEntry_QValue_VirtualMachine(UnkObject* self) {
    return self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_VirtualMachine

// @f4 0x142768860  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_AttachedScript {
struct UnkObject {
    uint64_t Key;
    unsigned char Value[0x10];
};

void* BSTScatterTableEntry_QValue_AttachedScript(UnkObject* self) {
    return self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_AttachedScript

// @f4 0x142768870  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_Internal_EventRelay {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableEntry_QValue_Internal_EventRelay(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_Internal_EventRelay

// @f4 0x142768880  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSScript_Object {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableEntry_QValue_BSScript_Object(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSScript_Object

// @f4 0x142768890  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_Struct {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableEntry_QValue_Struct(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_Struct

// @f4 0x1427688a0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_uint64_BSTScatterTableDefaultKVStorage {
struct UnkObject {
    uint64_t Key;
    uint64_t Value;
};

void* BSTScatterTableEntry_QValue_uint64_BSTScatterTableDefaultKVStorage(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_uint64_BSTScatterTableDefaultKVStorage

// @f4 0x1427688b0  bscore/bstscrapset.h:43
void* BSTScrapSet_Entry_QValue_BSTSmartPointer(void* self) {
    return self;
}

// @f4 0x1427688c0  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSScript_LogEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct BSTEventSource_BSScript_LogEvent
{
	BSSpinLock mLock;
	PointerArray pSinksA;
	PointerArray pPendingRegistersA;
	PointerArray pPendingUnregistersA;
	uint8_t cNotifying;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_BSScript_LogEvent_RegisterSink(BSTEventSource_BSScript_LogEvent* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->mLock, 0);
	if (lists->cNotifying > 0)
		lists->pPendingRegistersA.AddUnique(pSink);
	else
		lists->pSinksA.AddUnique(pSink);
	uint32_t index = lists->pPendingUnregistersA.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pPendingUnregistersA.RemoveAt(index);
	lists->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_BSScript_LogEvent_RegisterSink

// @f4 0x142768a70  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSScript_StatsEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct BSTEventSource_BSScript_StatsEvent
{
	BSSpinLock mLock;
	PointerArray pSinksA;
	PointerArray pPendingRegistersA;
	PointerArray pPendingUnregistersA;
	uint8_t cNotifying;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_BSScript_StatsEvent_RegisterSink(BSTEventSource_BSScript_StatsEvent* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->mLock, 0);
	if (lists->cNotifying > 0)
		lists->pPendingRegistersA.AddUnique(pSink);
	else
		lists->pSinksA.AddUnique(pSink);
	uint32_t index = lists->pPendingUnregistersA.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pPendingUnregistersA.RemoveAt(index);
	lists->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_BSScript_StatsEvent_RegisterSink

// @f4 0x142768c20  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSScript_Stack_BSTSmartPointerIntrusiveRefCount {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct BSTScatterTableEntry
{
    unsigned int Key;
    unsigned int pad04;
    void* Value;
    BSTScatterTableEntry* pNext;
};

struct Table_BSTScatterTableBase_Rehash_BSScript_Stack_BSTSmartPointerIntrusiveRefCount
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    BSTScatterTableEntry* entries;
};

void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_3(Table_BSTScatterTableBase_Rehash_BSScript_Stack_BSTSmartPointerIntrusiveRefCount* table, BSTScatterTableEntry* entries, unsigned int hash, BSTScatterTableEntry* source);

void BSTScatterTableBase_Rehash_BSScript_Stack_BSTSmartPointerIntrusiveRefCount(Table_BSTScatterTableBase_Rehash_BSScript_Stack_BSTSmartPointerIntrusiveRefCount* table)
{
    unsigned int uioldsize = table->capacity;
    BSTScatterTableEntry* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTScatterTableEntry* entries = (BSTScatterTableEntry*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(BSTScatterTableEntry), 0, false);
    table->capacity = uinewsize;
    table->freeCount = uinewsize;
    table->entries = entries;
    table->freeIndex = uinewsize;

    if (entries)
    {
        for (unsigned int n = uinewsize; n; --n)
        {
            entries->pNext = 0;
            ++entries;
        }
    }

    if (poldTable)
    {
        BSTScatterTableEntry* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_3(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSScript_Stack_BSTSmartPointerIntrusiveRefCount

// @f4 0x142768d30  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSScript_Stack_BSTScatterTableScrapAllocator {
struct BSTScatterTableEntry {
    uint32_t Key;
    uint8_t pad_key[12];
    BSTScatterTableEntry* pNext;
};

extern "C" BSTScatterTableEntry* ScrapHeap_Allocate(void* alloc, size_t size, size_t align);
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_4(void* table, BSTScatterTableEntry* entries, uint32_t hash, BSTScatterTableEntry* src);
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);

struct BSTScatterTableBase {
    uint32_t f00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    void* pThreadScrapHeap;
    BSTScatterTableEntry* pTable;
    void Rehash();
};

static inline BSTScatterTableEntry* AllocEntries(void* alloc, uint32_t n) {
    return ScrapHeap_Allocate(alloc, sizeof(BSTScatterTableEntry) * n, 0x10);
}

// Doubles scatter table capacity, clears buckets, and re-inserts active entries.
// src: reasoned name
void BSTScatterTableBase::Rehash()
{
    uint32_t uioldsize = uiSize;
    BSTScatterTableEntry* poldTable = pTable;
    uint32_t uinewsize = uioldsize ? uioldsize * 2 : 8;
    BSTScatterTableEntry* newEntries = AllocEntries(pThreadScrapHeap, uinewsize);
    uiSize = uinewsize;
    uiFree = uinewsize;
    pTable = newEntries;
    uiLastFree = uinewsize;
    if (newEntries != NULL && uinewsize != 0) {
        BSTScatterTableEntry* p = newEntries;
        uint32_t n = uinewsize;
        do {
            p->pNext = NULL;
            ++p;
            --n;
        } while (n != 0);
    }
    if (poldTable != NULL) {
        BSTScatterTableEntry* pentry = poldTable;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->pNext != NULL) {
                uint32_t h;
                BSCRC32_GenerateCRC_2(&h, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_4(this, pTable, h, pentry);
            }
            ++pentry;
        }
        ScrapHeap_Deallocate(pThreadScrapHeap, poldTable);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSScript_Stack_BSTScatterTableScrapAllocator

// @f4 0x142768e00  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSScript_ObjectTypeInfo_BSTSmartPointerIntrusiveRefCount {

struct BSTScatterTableEntry
{
	void* Key;
	void* Value;
	BSTScatterTableEntry* pNext;
};

struct BSTScatterTableBase
{
	uint32_t unk00;
	uint32_t uiSize;
	uint32_t uiFree;
	uint32_t uiLastFree;
	BSTScatterTableEntry* pTerminator;
	void* unk18;
	BSTScatterTableEntry* pTable;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine_4(BSTScatterTableBase* table, BSTScatterTableEntry* entries, uint32_t hash, BSTScatterTableEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BSScript_ObjectTypeInfo_BSTSmartPointerIntrusiveRefCount(BSTScatterTableBase* table)
{
	uint32_t oldCapacity = table->uiSize;
	BSTScatterTableEntry* poldTable = table->pTable;
	uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	BSTScatterTableEntry* entries = static_cast<BSTScatterTableEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, uinewsize * sizeof(BSTScatterTableEntry), 0, false));
	table->uiSize = uinewsize;
	table->uiFree = uinewsize;
	table->pTable = entries;
	table->uiLastFree = uinewsize;
	if (entries)
	{
		BSTScatterTableEntry* slot = entries;
		for (uint32_t n = uinewsize; n != 0; --n)
		{
			slot->pNext = NULL;
			++slot;
		}
	}
	if (!poldTable)
		return;
	BSTScatterTableEntry* pentry = poldTable;
	uint32_t uioldsize = oldCapacity;
	while (uioldsize)
	{
		--uioldsize;
		if (pentry->pNext)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, pentry->Key, 0);
			BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine_4(table, table->pTable, hash, pentry);
		}
		++pentry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSScript_ObjectTypeInfo_BSTSmartPointerIntrusiveRefCount

// @f4 0x142768f10  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_ScriptNode {

struct ScatterEntry
{
	void* Key;
	void* Value;
	ScatterEntry* pNext;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t uiSize;
	uint32_t uiFree;
	uint32_t uiLastFree;
	ScatterEntry* pTerminator;
	void* unk18;
	ScatterEntry* pTable;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine_5(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_ScriptNode(ScatterTable* table)
{
	uint32_t oldCapacity = table->uiSize;
	ScatterEntry* poldTable = table->pTable;
	uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, uinewsize * sizeof(ScatterEntry), 0, false));
	table->uiSize = uinewsize;
	table->uiFree = uinewsize;
	table->pTable = entries;
	table->uiLastFree = uinewsize;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = uinewsize; n != 0; --n)
		{
			slot->pNext = NULL;
			++slot;
		}
	}
	if (!poldTable)
		return;
	ScatterEntry* pentry = poldTable;
	uint32_t uioldsize = oldCapacity;
	while (uioldsize)
	{
		--uioldsize;
		if (pentry->pNext)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, pentry->Key, 0);
			BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine_5(table, table->pTable, hash, pentry);
		}
		++pentry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_ScriptNode

// @f4 0x142769020  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_VirtualMachine {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct BSTScatterTableEntry
{
    unsigned __int64 Key;
    void* Value_pArray;
    void* value2;
    BSTScatterTableEntry* pNext;
};

struct Table_BSTScatterTableBase_Rehash_VirtualMachine
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    BSTScatterTableEntry* entries;
};

void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSScript_BSScriptInternalVirtualMachine_2(Table_BSTScatterTableBase_Rehash_VirtualMachine* table, BSTScatterTableEntry* entries, unsigned int hash, BSTScatterTableEntry* source);

void BSTScatterTableBase_Rehash_VirtualMachine(Table_BSTScatterTableBase_Rehash_VirtualMachine* table)
{
    unsigned int uioldsize = table->capacity;
    BSTScatterTableEntry* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTScatterTableEntry* entries = (BSTScatterTableEntry*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(BSTScatterTableEntry), 0, false);
    table->capacity = uinewsize;
    table->freeCount = uinewsize;
    table->entries = entries;
    table->freeIndex = uinewsize;

    if (entries)
    {
        for (unsigned int n = uinewsize; n; --n)
        {
            entries->pNext = 0;
            ++entries;
        }
    }

    if (poldTable)
    {
        BSTScatterTableEntry* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSScript_BSScriptInternalVirtualMachine_2(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_VirtualMachine

// @f4 0x142769130  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_AttachedScript {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct BSTScatterTableEntry
{
    unsigned __int64 Key;
    void* value;
    void* value2;
    BSTScatterTableEntry* pNext;
};

struct Table_BSTScatterTableBase_Rehash_AttachedScript
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    BSTScatterTableEntry* entries;
};

void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptInternalVirtualMachine_3(Table_BSTScatterTableBase_Rehash_AttachedScript* table, BSTScatterTableEntry* entries, unsigned int hash, BSTScatterTableEntry* source);

void BSTScatterTableBase_Rehash_AttachedScript(Table_BSTScatterTableBase_Rehash_AttachedScript* table)
{
    unsigned int uioldsize = table->capacity;
    BSTScatterTableEntry* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTScatterTableEntry* entries = (BSTScatterTableEntry*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(BSTScatterTableEntry), 0, false);
    table->capacity = uinewsize;
    table->freeCount = uinewsize;
    table->entries = entries;
    table->freeIndex = uinewsize;

    if (entries)
    {
        for (unsigned int n = uinewsize; n; --n)
        {
            entries->pNext = 0;
            ++entries;
        }
    }

    if (poldTable)
    {
        BSTScatterTableEntry* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptInternalVirtualMachine_3(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_AttachedScript

// @f4 0x142769240  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_Internal_EventRelay {

struct BSTScatterTableEntry
{
	void* Key;
	void* Value;
	BSTScatterTableEntry* pNext;
};

struct BSTScatterTableBase
{
	uint32_t unk00;
	uint32_t uiSize;
	uint32_t uiFree;
	uint32_t uiLastFree;
	BSTScatterTableEntry* pTerminator;
	void* unk18;
	BSTScatterTableEntry* pTable;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_4(BSTScatterTableBase* table, BSTScatterTableEntry* entries, uint32_t hash, BSTScatterTableEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_Internal_EventRelay(BSTScatterTableBase* table)
{
	uint32_t oldCapacity = table->uiSize;
	BSTScatterTableEntry* poldTable = table->pTable;
	uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	BSTScatterTableEntry* entries = static_cast<BSTScatterTableEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, uinewsize * sizeof(BSTScatterTableEntry), 0, false));
	table->uiSize = uinewsize;
	table->uiFree = uinewsize;
	table->pTable = entries;
	table->uiLastFree = uinewsize;
	if (entries)
	{
		BSTScatterTableEntry* slot = entries;
		for (uint32_t n = uinewsize; n != 0; --n)
		{
			slot->pNext = NULL;
			++slot;
		}
	}
	if (!poldTable)
		return;
	BSTScatterTableEntry* pentry = poldTable;
	uint32_t uioldsize = oldCapacity;
	while (uioldsize)
	{
		--uioldsize;
		if (pentry->pNext)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, pentry->Key, 0);
			BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_4(table, table->pTable, hash, pentry);
		}
		++pentry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_Internal_EventRelay

// @f4 0x142769350  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_uint64_Object {

struct BSTScatterTableEntry
{
	void* Key;
	void* Value;
	BSTScatterTableEntry* pNext;
};

struct BSTScatterTableBase
{
	uint32_t unk00;
	uint32_t uiSize;
	uint32_t uiFree;
	uint32_t uiLastFree;
	BSTScatterTableEntry* pTerminator;
	void* unk18;
	BSTScatterTableEntry* pTable;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_5(BSTScatterTableBase* table, BSTScatterTableEntry* entries, uint32_t hash, BSTScatterTableEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_uint64_Object(BSTScatterTableBase* table)
{
	uint32_t oldCapacity = table->uiSize;
	BSTScatterTableEntry* poldTable = table->pTable;
	uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	BSTScatterTableEntry* entries = static_cast<BSTScatterTableEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, uinewsize * sizeof(BSTScatterTableEntry), 0, false));
	table->uiSize = uinewsize;
	table->uiFree = uinewsize;
	table->pTable = entries;
	table->uiLastFree = uinewsize;
	if (entries)
	{
		BSTScatterTableEntry* slot = entries;
		for (uint32_t n = uinewsize; n != 0; --n)
		{
			slot->pNext = NULL;
			++slot;
		}
	}
	if (!poldTable)
		return;
	BSTScatterTableEntry* pentry = poldTable;
	uint32_t uioldsize = oldCapacity;
	while (uioldsize)
	{
		--uioldsize;
		if (pentry->pNext)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, pentry->Key, 0);
			BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_5(table, table->pTable, hash, pentry);
		}
		++pentry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_uint64_Object

// @f4 0x142769460  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_Struct {

struct BSTScatterTableEntry
{
	void* Key;
	void* Value;
	BSTScatterTableEntry* pNext;
};

struct BSTScatterTableBase
{
	uint32_t unk00;
	uint32_t uiSize;
	uint32_t uiFree;
	uint32_t uiLastFree;
	BSTScatterTableEntry* pTerminator;
	void* unk18;
	BSTScatterTableEntry* pTable;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_6(BSTScatterTableBase* table, BSTScatterTableEntry* entries, uint32_t hash, BSTScatterTableEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_Struct(BSTScatterTableBase* table)
{
	uint32_t oldCapacity = table->uiSize;
	BSTScatterTableEntry* poldTable = table->pTable;
	uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	BSTScatterTableEntry* entries = static_cast<BSTScatterTableEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, uinewsize * sizeof(BSTScatterTableEntry), 0, false));
	table->uiSize = uinewsize;
	table->uiFree = uinewsize;
	table->pTable = entries;
	table->uiLastFree = uinewsize;
	if (entries)
	{
		BSTScatterTableEntry* slot = entries;
		for (uint32_t n = uinewsize; n != 0; --n)
		{
			slot->pNext = NULL;
			++slot;
		}
	}
	if (!poldTable)
		return;
	BSTScatterTableEntry* pentry = poldTable;
	uint32_t uioldsize = oldCapacity;
	while (uioldsize)
	{
		--uioldsize;
		if (pentry->pNext)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, pentry->Key, 0);
			BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_6(table, table->pTable, hash, pentry);
		}
		++pentry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_Struct

// @f4 0x142769570  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_uint64_BSTScatterTableHeapAllocator {

struct BSTScatterTableEntry_unsigned___int64_unsigned___int64
{
	void* Key;
	void* Value;
	BSTScatterTableEntry_unsigned___int64_unsigned___int64* pNext;
};

struct BSTScatterTableBase
{
	uint32_t unk00;
	uint32_t uiSize;
	uint32_t uiFree;
	uint32_t uiLastFree;
	BSTScatterTableEntry_unsigned___int64_unsigned___int64* pTerminator;
	void* unk18;
	BSTScatterTableEntry_unsigned___int64_unsigned___int64* pTable;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine_6(BSTScatterTableBase* table, BSTScatterTableEntry_unsigned___int64_unsigned___int64* entries, uint32_t hash, BSTScatterTableEntry_unsigned___int64_unsigned___int64* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_uint64_BSTScatterTableHeapAllocator(BSTScatterTableBase* table)
{
	uint32_t oldCapacity = table->uiSize;
	BSTScatterTableEntry_unsigned___int64_unsigned___int64* poldTable = table->pTable;
	uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	BSTScatterTableEntry_unsigned___int64_unsigned___int64* entries = static_cast<BSTScatterTableEntry_unsigned___int64_unsigned___int64*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, uinewsize * sizeof(BSTScatterTableEntry_unsigned___int64_unsigned___int64), 0, false));
	table->uiSize = uinewsize;
	table->uiFree = uinewsize;
	table->pTable = entries;
	table->uiLastFree = uinewsize;
	if (entries)
	{
		BSTScatterTableEntry_unsigned___int64_unsigned___int64* slot = entries;
		for (uint32_t n = uinewsize; n != 0; --n)
		{
			slot->pNext = NULL;
			++slot;
		}
	}
	if (!poldTable)
		return;
	BSTScatterTableEntry_unsigned___int64_unsigned___int64* pentry = poldTable;
	uint32_t uioldsize = oldCapacity;
	while (uioldsize)
	{
		--uioldsize;
		if (pentry->pNext)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, pentry->Key, 0);
			BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine_6(table, table->pTable, hash, pentry);
		}
		++pentry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_uint64_BSTScatterTableHeapAllocator

// @f4 0x142769680  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_BSScript_Internal_EventRelay_Release {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Clear the contents, calling `destroy` for each item.
void BSTScatterTableBase_KillTable_TargetList(void* contents, void (*destroy)(void* item), bool release);
// The per-item destroy callback.
void BSTScatterTableKernel_NoOpFunctor_TargetList(void* item);

// A BSIntrusiveRefCounted container.
struct EventRelay {
    long uiRefCount;      // 00
    char pad04[0xc];
    char contents[8];   // 10
};

// Drop a reference to `shared`; the last one clears and frees it.
void BSTSmartPointerIntrusiveRefCount_BSScript_Internal_EventRelay_Release(EventRelay* apPtr)
{
    if (apPtr != NULL && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
    {
        BSTScatterTableBase_KillTable_TargetList(apPtr->contents, BSTScatterTableKernel_NoOpFunctor_TargetList, true);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_BSScript_Internal_EventRelay_Release

// @f4 0x1427696e0  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_BSScript_Internal_ScriptNode_Release {
class MemoryManager;

struct ScriptNode {
    volatile long uiRefCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void BSScript_Internal_ScriptNode_dtor(ScriptNode* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage(ScriptNode* apPtr)
{
    if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0) {
        BSScript_Internal_ScriptNode_dtor(apPtr);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_BSScript_Internal_ScriptNode_Release

// @f4 0x142769730  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_EventRelay {
// Drops one reference to a shared block; the last reference clears the block's contents (destroying each entry with
// BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy) and frees it to the heap.

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void MemoryManager_Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy(void* a_entry);

struct EntryTable
{
	void BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(void (*a_destroy)(void*), bool a_freeMemory);

	uint64_t pContext;  // 00
};

struct TargetList
{
	long uiRefCount;     // 00
	uint32_t unk04;    // 04
	uint64_t unk08;    // 08
	EntryTable table;  // 10
};

void BSTSmartPointerIntrusiveRefCount_Release_BSScript(TargetList* apPtr)
{
	if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0) {
		apPtr->table.BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy, true);
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(apPtr, false);
	}
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_EventRelay

// @f4 0x142769790  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_VirtualMachine {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct ScriptObject
{
    uint32_t BSScript_Object_DecRef();
    void BSScript_Object_dtor();
};

// 16-byte array entry holding a counted reference to a script object.
struct ObjectEntry
{
    ScriptObject* object;
    uint64_t unk08;

    void Release()
    {
        ScriptObject* current = object;
        if (current && current->BSScript_Object_DecRef() == 0)
        {
            current->BSScript_Object_dtor();
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(current, false);
        }
    }
};

struct ObjectEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void BSTArray_DestructItems_VirtualMachine(uint32_t index, uint32_t count);
    void BSTArray_Remove_VirtualMachine(uint32_t index, uint32_t count);
};

// Removes count entries starting at index; removing every entry releases them all in place.
void ObjectEntryArray::BSTArray_Remove_VirtualMachine(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == size)
    {
        ObjectEntry* entries = static_cast<ObjectEntry*>(data);
        if (entries)
        {
            uint32_t entryCount = size;
            for (uint32_t i = 0; i < entryCount; ++i)
            {
                entries->Release();
                ++entries;
            }
            size = 0;
        }
    }
    else
    {
        BSTArray_DestructItems_VirtualMachine(aiIndex, aiHowMany);
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(ObjectEntry));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Remove_VirtualMachine

// @f4 0x142769870  bscore/BSTArray.inl:1040
namespace ns_BSTArray_BSScript_Internal_SuspendedStack_BSTArrayHeapAllocator_Remove {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void BSTArray_DestructItems_BSScript();

void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct BSScript_Stack {
    volatile long uiRefCount;

    ~BSScript_Stack() throw();

    static void operator delete(void* memory) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }
};


struct BSScript_Internal_SuspendedStack {
    BSScript_Stack* pStack;
    RefObject* pFuncCallQuery;

};

class BSTArray_BSScript_Internal_SuspendedStack
{
public:
    BSScript_Internal_SuspendedStack* pBuffer;      // 0x00
    uint32_t iAllocSize;          // 0x08
    uint32_t pad0c;
    BSTArrayBase base;          // 0x10

    void BSTArray_BSScript_Internal_SuspendedStack_BSTArrayHeapAllocator_Remove(uint32_t index, uint32_t count);
};

void BSTArray_BSScript_Internal_SuspendedStack::BSTArray_BSScript_Internal_SuspendedStack_BSTArrayHeapAllocator_Remove(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == base.size)
    {
        if (pBuffer)
        {
            BSScript_Internal_SuspendedStack* it = pBuffer;
            if (base.size)
            {
                uint64_t i = base.size;
                do
                {
                    RefObject* o = it->pFuncCallQuery;
                    if (o && _InterlockedDecrement(&o->refCount) == 0)
                        delete o;
                    BSScript_Stack* d = it->pStack;
                    if (d && _InterlockedDecrement(&d->uiRefCount) == 0)
                        delete d;
                    ++it;
                    --i;
                } while (i != 0);
            }
            base.size = 0;
        }
        return;
    }
    BSTArray_DestructItems_BSScript();
    base.MoveItems(pBuffer, aiIndex, aiIndex + aiHowMany, base.size - aiIndex - aiHowMany, 16);
    base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_BSScript_Internal_SuspendedStack_BSTArrayHeapAllocator_Remove

// @f4 0x142769970  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_Stack {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BSTSmartPointer_BSScript_Stack_BSScriptInternalVirtualMachine_2(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_Stack(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BSTSmartPointer_BSScript_Stack_BSScriptInternalVirtualMachine_2(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_Stack

// @f4 0x1427699c0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_AttachedScript {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* pTable;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmallSharedArray_BSScript_BSScriptInternalVirtualMachine_2(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_AttachedScript(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmallSharedArray_BSScript_BSScriptInternalVirtualMachine_2(table, table->pTable, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_AttachedScript

// @f4 0x142769a10  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BSScript_EventRelay {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* pTable;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_2(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BSScript_EventRelay(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_2(table, table->pTable, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BSScript_EventRelay

// @f4 0x142769a60  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_Stack {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BSTSmartPointer_BSScript_Stack_BSScriptInternalVirtualMachine_2(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_Stack(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BSTSmartPointer_BSScript_Stack_BSScriptInternalVirtualMachine_2(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_Stack

// @f4 0x142769a80  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_AttachedScript {
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmallSharedArray_BSScript_BSScriptInternalVirtualMachine_2(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_AttachedScript(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* aKey)
{
    RemovedEntry functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmallSharedArray_BSScript_BSScriptInternalVirtualMachine_2(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_AttachedScript

// @f4 0x142769aa0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_uint64_EventRelay {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_2(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_uint64_EventRelay(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_2(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_uint64_EventRelay

// @f4 0x142769ac0  bscore/BSTArray.inl:1076
namespace ns_BSTArray_BSScript_Internal_SuspendedStack_BSTArrayHeapAllocator_RemoveAt {
// BSTArrayIterator<BSScript::Internal::SuspendedStack>  // src: PDB 1.10.155
struct BSTArrayIterator_BSScript_Internal_SuspendedStack { void* pCurrent; };

// BSTArray<BSScript::Internal::SuspendedStack,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct BSTArray_BSScript_Internal_SuspendedStack
{
    void* pBuffer;
    unsigned int iAllocSize;
    unsigned int pad;
    BSTArrayBase base;
};

struct ElementIndex
{
    __int64 value;
    ElementIndex(const BSTArrayIterator_BSScript_Internal_SuspendedStack& where, const BSTArray_BSScript_Internal_SuspendedStack* array)
        : value(((char*)where.pCurrent - (char*)array->pBuffer) >> 4) {}
};

// BSTArray<BSScript::Internal::SuspendedStack,BSTArrayHeapAllocator>::Remove  // src: PDB 1.10.155
void BSTArray_BSScript_Internal_SuspendedStack_BSTArrayHeapAllocator_Remove(BSTArray_BSScript_Internal_SuspendedStack* array, unsigned int index, unsigned int count);

// Removes the element at the iterator's position and returns the iterator for that index.  // src: PDB 1.10.155
BSTArrayIterator_BSScript_Internal_SuspendedStack* BSTArray_BSScript_Internal_SuspendedStack_BSTArrayHeapAllocator_RemoveAt(
    BSTArray_BSScript_Internal_SuspendedStack* array,
    BSTArrayIterator_BSScript_Internal_SuspendedStack* result,
    const BSTArrayIterator_BSScript_Internal_SuspendedStack& aWhere)
{
    ElementIndex idx(aWhere, array);
    BSTArray_BSScript_Internal_SuspendedStack_BSTArrayHeapAllocator_Remove(array, (unsigned int)idx.value, 1u);
    if (array->base.size == 0)
        result->pCurrent = nullptr;
    else
        result->pCurrent = (char*)array->pBuffer + 16 * (uint64_t)(uint32_t)idx.value;
    return result;
}
}   // namespace ns_BSTArray_BSScript_Internal_SuspendedStack_BSTArrayHeapAllocator_RemoveAt

// @f4 0x142769b30  bscore/bsthashmap.h:410
namespace ns_BSTHashMapBase_RemoveAt_uint_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine {
void BSTScatterTableBase_RemoveAtImpl_uint_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine(void*, void*);

void* BSTHashMapBase_RemoveAt_uint_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine(void* apArg1, void* apArg2)
{
    BSTScatterTableBase_RemoveAtImpl_uint_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace ns_BSTHashMapBase_RemoveAt_uint_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine

// @f4 0x142769b50  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_uint_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_2 {
// BSTHashMapBase_RemoveAt_uint_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_2: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BSTSmartPointer_BSScript_Stack_BSScriptInternalVirtualMachine(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_uint_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_2(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_uint_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_2(const uint32_t& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BSTSmartPointer_BSScript_Stack_BSScriptInternalVirtualMachine(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_uint_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_2

// @f4 0x142769bb0  bscore/bsthashmap.h:410
void BSTScatterTableBase_RemoveAtImpl_uint64_BSTSmallSharedArray_BSScript_BSScriptInternalVirtualMachine(void*, void*);

void* BSTHashMapBase_RemoveAt_uint64_BSTSmallSharedArray_BSScript_BSScriptInternalVirtualMachine(void* apArg1, void* apArg2)
{
    BSTScatterTableBase_RemoveAtImpl_uint64_BSTSmallSharedArray_BSScript_BSScriptInternalVirtualMachine(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}

// @f4 0x142769bd0  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_uint64_BSTSmallSharedArray_BSScript_BSScriptInternalVirtualMachine_2 {
// BSTHashMapBase_RemoveAt_uint64_BSTSmallSharedArray_BSScript_BSScriptInternalVirtualMachine_2: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmallSharedArray_BSScript_BSScriptInternalVirtualMachine(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_uint64_BSTSmallSharedArray_BSScript_BSScriptInternalVirtualMachine_2(void* const& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_uint64_BSTSmallSharedArray_BSScript_BSScriptInternalVirtualMachine_2(void* const& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmallSharedArray_BSScript_BSScriptInternalVirtualMachine(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_uint64_BSTSmallSharedArray_BSScript_BSScriptInternalVirtualMachine_2

// @f4 0x142769c30  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_EventRelay {
// BSTHashMapBase_RemoveAt_EventRelay: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_EventRelay(void* const& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_EventRelay(void* const& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_EventRelay

// @f4 0x142769c90  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_Stack {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct BSTScatterTableKernel_AlwaysMatchExtractValueFunctor {
    void* pValueStore;
};

void BSTScatterTableKernel_ConditionalRemoveAt_BSTSmartPointer_BSScript_Stack_BSScriptInternalVirtualMachine(Arg* a, Arg* b, Arg* c, Arg* d, BSTScatterTableKernel_AlwaysMatchExtractValueFunctor* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_Stack(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* aValue)
{
    BSTScatterTableKernel_AlwaysMatchExtractValueFunctor functor;
    functor.pValueStore = aValue;
    BSTScatterTableKernel_ConditionalRemoveAt_BSTSmartPointer_BSScript_Stack_BSScriptInternalVirtualMachine(a, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_Stack

// @f4 0x142769cc0  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_AttachedScript {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct BSTScatterTableKernel_AlwaysMatchExtractValueFunctor {
    void* pValueStore;
};

void BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmallSharedArray_BSScript_BSScriptInternalVirtualMachine(Arg* a, Arg* b, Arg* c, Arg* d, BSTScatterTableKernel_AlwaysMatchExtractValueFunctor* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_AttachedScript(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* aValue)
{
    BSTScatterTableKernel_AlwaysMatchExtractValueFunctor functor;
    functor.pValueStore = aValue;
    BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmallSharedArray_BSScript_BSScriptInternalVirtualMachine(a, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_AttachedScript

// @f4 0x142769cf0  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_EventRelay {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct BSTScatterTableKernel_AlwaysMatchExtractValueFunctor {
    void* pValueStore;
};

void BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine(Arg* a, Arg* b, Arg* c, Arg* d, BSTScatterTableKernel_AlwaysMatchExtractValueFunctor* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_EventRelay(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* aValue)
{
    BSTScatterTableKernel_AlwaysMatchExtractValueFunctor functor;
    functor.pValueStore = aValue;
    BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine(a, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_EventRelay

// @f4 0x142769d20  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine {
// BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSScript::Stack>, ...> // src: PDB 1.10.155
struct BSTScatterTableEntry
{
    unsigned int Key;      // +0
    void* Value;           // +8
    BSTScatterTableEntry* pNext;     // +0x10
};

// BSTScatterTableBase for stacks // src: PDB 1.10.155
struct BSTScatterTableBase
{
    unsigned char gap0;
    unsigned int uiSize;               // +4
    unsigned int uiFree;               // +8
    unsigned int uiLastFree;           // +0xC
    BSTScatterTableEntry* pTerminator;           // +0x10
    unsigned char gap18;
    BSTScatterTableEntry* pTable;                // +0x20
};

// Iterator of the same table // src: PDB 1.10.155
struct BSTScatterTableBase_Iterator
{
    BSTScatterTableEntry* pCurr;
    BSTScatterTableEntry* pEnd;
};

static bool IsEmpty(const BSTScatterTableEntry* entry, const BSTScatterTableEntry* end)
{
    return entry < end && entry->pNext == nullptr;
}

extern "C" void BSCRC32_GenerateCRC_2(unsigned int* aiCRC, unsigned int key, int seed);
extern "C" void BSTSmartPointer_operator_assign_BSScript_Stack_BSTSmartPointerIntrusiveRefCount_BSScriptInternalVirtualMachine(void* destination, const void* source);
extern "C" void BSTScatterTableEntry_scalar_deleting_dtor_BSScript_Stack(BSTScatterTableEntry* entry, int flags);

// BSTScatterTableBase<...>::RemoveAtImpl // src: PDB 1.10.155
BSTScatterTableBase_Iterator* BSTScatterTableBase_RemoveAtImpl_uint_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine(BSTScatterTableBase* table, BSTScatterTableBase_Iterator* result, const BSTScatterTableBase_Iterator* aWhere)
{
    BSTScatterTableEntry* pCurr = aWhere->pCurr;
    if (pCurr != nullptr)
    {
        BSTScatterTableEntry* pNext = pCurr->pNext;
        if (pNext != nullptr)
        {
            if (pNext == table->pTerminator)
            {
                unsigned int aiCRC;
                BSCRC32_GenerateCRC_2(&aiCRC, pCurr->Key, 0);
                BSTScatterTableEntry* bucket = &table->pTable[aiCRC & (table->uiSize - 1)];
                if (bucket != pCurr)
                {
                    BSTScatterTableEntry* predecessor = bucket;
                    BSTScatterTableEntry** link = &bucket->pNext;
                    if (predecessor->pNext != pCurr)
                    {
                        do
                        {
                            predecessor = *link;
                            link = &predecessor->pNext;
                        } while (predecessor->pNext != pCurr);
                    }
                    predecessor->pNext = table->pTerminator;
                }
                pNext = pCurr;
                ++pCurr;
            }
            else
            {
                pCurr->Key = pNext->Key;
                BSTSmartPointer_operator_assign_BSScript_Stack_BSTSmartPointerIntrusiveRefCount_BSScriptInternalVirtualMachine(&pCurr->Value, &pNext->Value);
                pCurr->pNext = pNext->pNext;
                if (pNext < pCurr)
                    ++pCurr;
            }
            BSTScatterTableEntry_scalar_deleting_dtor_BSScript_Stack(pNext, 0);
            ++table->uiFree;
        }
        while (IsEmpty(pCurr, aWhere->pEnd))
            ++pCurr;
    }
    BSTScatterTableEntry* pEnd = aWhere->pEnd;
    result->pCurr = pCurr;
    result->pEnd = pEnd;
    return result;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine

// @f4 0x142769e20  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_2 {
// BSTScatterTableBase_RemoveAtImpl_uint_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_2: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BSTSmartPointer_BSScript_Stack_BSScriptInternalVirtualMachine(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_uint_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_2(const uint32_t& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_uint_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_2(const uint32_t& aKey, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BSTSmartPointer_BSScript_Stack_BSScriptInternalVirtualMachine(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_2

// @f4 0x142769e80  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_uint64_BSTSmallSharedArray_BSScript_BSScriptInternalVirtualMachine {
extern "C" {
    void __fastcall BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
    void __fastcall BSTSmallSharedArray_BSScript_Internal_AttachedScript_operator_assign(void* dst, const void* src);
    void __fastcall BSScript_Internal_AttachedScript_scalar_deleting_dtor(void* str, uint32_t flag);
}

struct BSTSmallSharedArray_BSScript_Internal_AttachedScript {
    uint32_t uiSize;
    uint32_t pad04;
    void* ptr;
    __forceinline ~BSTSmallSharedArray_BSScript_Internal_AttachedScript() {
        if (uiSize == 1) {
            BSScript_Internal_AttachedScript_scalar_deleting_dtor(&ptr, 0);
        }
    }
};

struct BSTScatterTableEntry {
    uint64_t Key;
    BSTSmallSharedArray_BSScript_Internal_AttachedScript Value;
    BSTScatterTableEntry* pNext;
    __forceinline ~BSTScatterTableEntry() {}
};

struct BSTScatterTableBase_Iterator {
    BSTScatterTableEntry* pCurr;
    BSTScatterTableEntry* pEnd;
    __forceinline BSTScatterTableBase_Iterator(BSTScatterTableEntry* c, BSTScatterTableEntry* e) : pCurr(c), pEnd(e) {}
};

struct BSTScatterTableBase {
    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t pad0c;
    BSTScatterTableEntry* pTerminator;
    uint64_t pad18;
    BSTScatterTableEntry* pTable;

    // Removes the scatter-table entry at the given iterator, destroys its tagged value, and returns the next valid iterator.
    // src: PC_PDB_2019 0x142769e80
    BSTScatterTableBase_Iterator RemoveAtImpl(const BSTScatterTableBase_Iterator& it);
};

BSTScatterTableBase_Iterator BSTScatterTableBase::RemoveAtImpl(const BSTScatterTableBase_Iterator& aWhere) {
    BSTScatterTableEntry* cur = aWhere.pCurr;
    if (cur) {
        BSTScatterTableEntry* next = cur->pNext;
        if (next) {
            BSTScatterTableEntry* toFree;
            if (next == pTerminator) {
                uint32_t h;
                BSCRC32_GenerateCRC_uint64(&h, cur->Key, 0);
                BSTScatterTableEntry* pprev = &pTable[h & (uiSize - 1)];
                if (pprev != cur) {
                    while (pprev->pNext != cur) {
                        pprev = pprev->pNext;
                    }
                    pprev->pNext = pTerminator;
                }
                toFree = cur;
                ++cur;
            } else {
                cur->Key = next->Key;
                BSTSmallSharedArray_BSScript_Internal_AttachedScript_operator_assign(&cur->Value, &next->Value);
                cur->pNext = next->pNext;
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            toFree->pNext = 0;
            toFree->~BSTScatterTableEntry();
            ++uiFree;
        }
        BSTScatterTableEntry* end = aWhere.pEnd;
        bool go = true;
        while (go) {
            if (cur >= end || cur->pNext) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    return BSTScatterTableBase_Iterator(cur, aWhere.pEnd);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_uint64_BSTSmallSharedArray_BSScript_BSScriptInternalVirtualMachine

// @f4 0x142769f90  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_uint64_BSTSmallSharedArray_BSScript_BSScriptInternalVirtualMachine_2 {
struct InternedName;
struct ResourceValue;
struct NameEntry;

struct RemovedValue
{
    ResourceValue* pValueStore;
};

struct NameMap
{
    uint32_t settings;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    NameEntry* chainEnd;
    void* allocator;
    NameEntry* entries;

    bool BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmallSharedArray_BSScript_BSScriptInternalVirtualMachine(NameEntry* entries, uint32_t hash, const InternedName* const& key, RemovedValue& output);
    bool BSTScatterTableBase_RemoveAtImpl_uint64_BSTSmallSharedArray_BSScript_BSScriptInternalVirtualMachine_2(const InternedName* const& key, ResourceValue* value);
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const InternedName* key, uint32_t seed);

bool NameMap::BSTScatterTableBase_RemoveAtImpl_uint64_BSTSmallSharedArray_BSScript_BSScriptInternalVirtualMachine_2(const InternedName* const& aKey, ResourceValue* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
    RemovedValue output = { value };
    return BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmallSharedArray_BSScript_BSScriptInternalVirtualMachine(entries, hash, aKey, output);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_uint64_BSTSmallSharedArray_BSScript_BSScriptInternalVirtualMachine_2

// @f4 0x142769ff0  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_uint64_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine {
struct Value
{
    uint64_t pPtr;
};

struct BSTScatterTableEntry
{
    uint64_t Key;
    Value value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableBase
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;
    uint64_t field_18;
    BSTScatterTableEntry* pTable;
};

struct BSTScatterTableBase_Iterator
{
    BSTScatterTableEntry* pCurr;
    BSTScatterTableEntry* pEnd;
};

extern void BSTScatterTableEntry_dtor_EventRelay(BSTScatterTableEntry* entry);
extern void BSTSmartPointer_operator_assign_BSScript_EventRelay(Value* destination, Value* source);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

static inline bool IsEmpty(const BSTScatterTableEntry* current, const BSTScatterTableEntry* end)
{
    return current < end && current->pNext == 0;
}

// Removes the entry an iterator refers to and returns an iterator at the next occupied entry.
BSTScatterTableBase_Iterator* BSTScatterTableBase_RemoveAtImpl_uint64_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine(BSTScatterTableBase* table, BSTScatterTableBase_Iterator* result, BSTScatterTableBase_Iterator* aWhere)
{
    BSTScatterTableEntry* entry = aWhere->pCurr;
    if (entry) {
        BSTScatterTableEntry* next = entry->pNext;
        if (next) {
            BSTScatterTableEntry* removed;
            if (next == table->pTerminator) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->Key, 0);
                BSTScatterTableEntry* bucket = &table->pTable[size_t(hash) & (table->uiSize - 1)];
                if (bucket != entry) {
                    BSTScatterTableEntry* previous = bucket;
                    while (previous->pNext != entry)
                        previous = previous->pNext;
                    previous->pNext = table->pTerminator;
                }
                removed = entry;
                ++entry;
            } else {
                entry->Key = next->Key;
                BSTSmartPointer_operator_assign_BSScript_EventRelay(&entry->value, &next->value);
                entry->pNext = next->pNext;
                if (next < entry)
                    ++entry;
                removed = next;
            }
            BSTScatterTableEntry_dtor_EventRelay(removed);
            ++table->uiFree;
        }
        while (IsEmpty(entry, aWhere->pEnd))
            ++entry;
    }
    BSTScatterTableEntry* last = aWhere->pEnd;
    result->pCurr = entry;
    result->pEnd = last;
    return result;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_uint64_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine

// @f4 0x14276a0f0  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_uint64_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_2 {
// BSTScatterTableBase_RemoveAtImpl_uint64_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_2: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_uint64_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_2(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_uint64_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_2(void* const& aKey, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_uint64_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_2

// @f4 0x14276a150  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSScript_StatsEvent {
void BSTArray_RemoveFast_BSScript_StatsEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSScript_StatsEvent

// @f4 0x14276a1b0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_BSScript_Internal_SuspendedStack_BSTArrayIterator {
struct Entry {
    void* pStack;
    void* pFuncCallQuery;
};

struct BSTArrayIterator_BSScript_Internal_SuspendedStack {
    BSTArrayIterator_BSScript_Internal_SuspendedStack(Entry* p) : pCurrent(p) {}
    BSTArrayIterator_BSScript_Internal_SuspendedStack(const BSTArrayIterator_BSScript_Internal_SuspendedStack& other) : pCurrent(other.pCurrent) {}
    ~BSTArrayIterator_BSScript_Internal_SuspendedStack() {}

    Entry* pCurrent;
};

struct EntryArray {
    BSTArrayIterator_BSScript_Internal_SuspendedStack BSTArray_RemoveFast_BSScript_Internal_SuspendedStack_BSTArrayIterator(BSTArrayIterator_BSScript_Internal_SuspendedStack pos);

    uint32_t IndexOf(BSTArrayIterator_BSScript_Internal_SuspendedStack it) { return (uint32_t)(it.pCurrent - Data()); }
    void BSTArray_RemoveFast_BSScript_Internal_SuspendedStack_uint(uint32_t index, uint32_t count);

    Entry* Data() { return static_cast<Entry*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

BSTArrayIterator_BSScript_Internal_SuspendedStack EntryArray::BSTArray_RemoveFast_BSScript_Internal_SuspendedStack_BSTArrayIterator(BSTArrayIterator_BSScript_Internal_SuspendedStack aWhere)
{
    uint32_t index = IndexOf(aWhere);
    BSTArray_RemoveFast_BSScript_Internal_SuspendedStack_uint(index, 1);
    if (base.size == 0) {
        return BSTArrayIterator_BSScript_Internal_SuspendedStack(0);
    }
    return BSTArrayIterator_BSScript_Internal_SuspendedStack(Data() + index);
}
}   // namespace ns_BSTArray_RemoveFast_BSScript_Internal_SuspendedStack_BSTArrayIterator

// @f4 0x14276a220  bscore/BSTArray.inl:1146
extern void BSTArray_DestructItems_BSScript(void* self, uint32_t index, uint32_t count);

void BSTArray_RemoveFast_BSScript_Internal_SuspendedStack_uint(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    uint32_t tail = base->size - index - count;
    uint32_t iitemsToMove = (tail < count) ? tail : count;
    BSTArray_DestructItems_BSScript(self, index, count);
    base->MoveItems(*reinterpret_cast<void**>(raw), index, base->size - iitemsToMove, iitemsToMove, 0x10);
    base->size -= count;
}

// @f4 0x14276a2a0  bscore/BSTArray.inl:1146
extern void BSTArray_DestructItems_Array(void* self, uint32_t index, uint32_t count);

void BSTArray_RemoveFast_Array(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    uint32_t tail = base->size - index - count;
    uint32_t iitemsToMove = (tail < count) ? tail : count;
    BSTArray_DestructItems_Array(self, index, count);
    base->MoveItems(*reinterpret_cast<void**>(raw), index, base->size - iitemsToMove, iitemsToMove, 0x8);
    base->size -= count;
}

// @f4 0x14276a320  bscore/BSTArray.inl:1146
// src: PDB 1.10.155 name BSTArray::RemoveFast.
struct Ref {
    void* vtbl;
    volatile long uiRefCount;
    void Delete(int d) {
        typedef void (__fastcall *Fn)(void*, int);
        (*(Fn**)this)[0](this, d);
    }
};

struct Ptr {
    Ref* pPtr;
    ~Ptr() {
        Ref* r = pPtr;
        if (r && _InterlockedDecrement(&r->uiRefCount) == 0) {
            r->Delete(1);
        }
    }
};

struct Arr {
    Ptr* data;
    uint32_t pad08;
    uint32_t cap;
    uint32_t size;

    void __fastcall RemoveFast(uint32_t idx, uint32_t count);
};

void __fastcall Arr::RemoveFast(uint32_t idx, uint32_t count) {
    uint32_t tail = size - idx - count;
    uint32_t moveCnt = count;
    if (tail < count) {
        moveCnt = tail;
    }
    Ptr* p = &data[idx];
    if (count) {
        uint64_t i = count;
        do {
            p->~Ptr();
            ++p;
            --i;
        } while (i);
    }
    ((BSTArrayBase*)&size)->MoveItems(data, idx, size - moveCnt, moveCnt, 8);
    size -= count;
}

// @f4 0x14276a3e0  bscore/BSTArray.inl:1146
extern void BSTArray_DestructItems_Struct(void* self, uint32_t index, uint32_t count);

void BSTArray_RemoveFast_Struct(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    uint32_t tail = base->size - index - count;
    uint32_t iitemsToMove = (tail < count) ? tail : count;
    BSTArray_DestructItems_Struct(self, index, count);
    base->MoveItems(*reinterpret_cast<void**>(raw), index, base->size - iitemsToMove, iitemsToMove, 0x8);
    base->size -= count;
}

// @f4 0x14276a460  bscore/bstsmallsharedarray.h:417
namespace ns_BSTSmallSharedArray_BSScript_Internal_AttachedScript_RemoveFast {
// MemoryManager singleton state.  // src: PDB 1.10.155
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// MemoryManager::Allocate  // src: PDB 1.10.155
void* MemoryManager_Allocate(void* apBuffer, size_t auiSize, unsigned int auiAlignment, bool abZeroed);
// MemoryManager::Deallocate  // src: PDB 1.10.155
void MemoryManager_Deallocate(void* apBuffer, const void* apBlock, bool abAligned);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* apBuffer, unsigned int* apInitFence);
// BSScript::Internal::AttachedScript::`scalar deleting destructor'  // src: PDB 1.10.155
void BSScript_Internal_AttachedScript_scalar_deleting_dtor(void* apScript, int aFlags);

// BSTSmallSharedArray<BSScript::Internal::AttachedScript>  // src: PDB 1.10.155
struct BSTSmallSharedArray_BSScript_Internal_AttachedScript
{
    unsigned int uiSize;         // +0x00
    void** pExternalStorage;      // +0x08: inline element (uiSize <= 1) or external block
};

// BSTSmallSharedArray<BSScript::Internal::AttachedScript>::RemoveFast  // src: PDB 1.10.155
void BSTSmallSharedArray_BSScript_Internal_AttachedScript_RemoveFast(BSTSmallSharedArray_BSScript_Internal_AttachedScript* this_, unsigned int auiIndex)
{
    unsigned int uiSize = this_->uiSize;
    if (uiSize == 1)
    {
        BSScript_Internal_AttachedScript_scalar_deleting_dtor(&this_->pExternalStorage, 0);
        this_->uiSize = 0;
        return;
    }

    if (uiSize == 2)
    {
        void** pExternal = this_->pExternalStorage;
        long long shift = 8LL * auiIndex;
        BSScript_Internal_AttachedScript_scalar_deleting_dtor(&pExternal[auiIndex], 0);
        memmove_s(&this_->pExternalStorage, 8, (char*)pExternal - shift + 8, 8);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pExternal, false);
        this_->uiSize = 1;
        return;
    }

    void** pExternal = this_->pExternalStorage;
    this_->uiSize = uiSize - 1;
    void** pRemoved = &pExternal[auiIndex];
    BSScript_Internal_AttachedScript_scalar_deleting_dtor(pRemoved, 0);
    memmove_s(pRemoved, 8, &pExternal[this_->uiSize], 8);
    long long byteCount = 8LL * this_->uiSize;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void** pNew = (void**)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, byteCount, 0, false);
    memcpy_s(pNew, (size_t)this_->uiSize * 8, pExternal, (size_t)this_->uiSize * 8);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pExternal, false);
    this_->pExternalStorage = pNew;
}
}   // namespace ns_BSTSmallSharedArray_BSScript_Internal_AttachedScript_RemoveFast

// @f4 0x14276a5e0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_FunctionMessage {
struct Node
{
    uint8_t unknown000[0x300];
    Node* unknown300;
};

struct BSTObjectArena
{
    uint8_t unknown000[0x08];
    Node* pHead;
    Node** ppTail;
    Node* pCurr;
    Node* pAvail;
    void* pCurrAddPos;
    Node* pCurrHeadPos;
};

void BSTObjectArenaScrapAlloc_Deallocate(BSTObjectArena* object, Node* node);

void BSTObjectArena_RemoveHeadPage_FunctionMessage(BSTObjectArena* object, bool abFreeMemory)
{
    Node* node = object->pHead;
    Node* next = node->unknown300;
    if (node == object->pCurr)
    {
        object->ppTail = &object->pHead;
        object->pCurrAddPos = NULL;
        object->pCurrHeadPos = NULL;
        object->pCurr = NULL;
    }
    else
    {
        object->pCurrHeadPos = next;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->pHead = next;
    }
    else
    {
        node->unknown300 = object->pAvail;
        Node* previousHead = object->pHead;
        object->pHead = next;
        object->pAvail = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_FunctionMessage

// @f4 0x14276a660  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_Stack {
struct BSTScatterTableBase
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pTerminator;
    uint64_t unk18;
    void* pTable;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_BSTSmartPointer_BSScript_Stack_BSScriptInternalVirtualMachine_2(BSTScatterTableBase* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_Stack(BSTScatterTableBase* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSTSmartPointer_BSScript_Stack_BSScriptInternalVirtualMachine_2(map, map->pTable, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_Stack

// @f4 0x14276a6b0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_AttachedScript {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmallSharedArray_BSScript_BSScriptInternalVirtualMachine_2(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_AttachedScript(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmallSharedArray_BSScript_BSScriptInternalVirtualMachine_2(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_AttachedScript

// @f4 0x14276a700  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_uint64_EventRelay {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_2(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_uint64_EventRelay(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_2(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_uint64_EventRelay

// @f4 0x14276a750  bscore/BSTArray.inl:1173
namespace ns_BSTArray_RemoveLast_FunctionMessage {
struct BSTArray_BSScript_Internal_FunctionMessage {
    char pad00[0x10];
    uint32_t iSize;  // 10
};
void BSTArray_DestructItems_FunctionMessage(BSTArray_BSScript_Internal_FunctionMessage* object, uint32_t index, uint32_t count);

// Removes the last element.
void BSTArray_RemoveLast_FunctionMessage(BSTArray_BSScript_Internal_FunctionMessage* object)
{
    BSTArray_DestructItems_FunctionMessage(object, object->iSize - 1, 1);
    --object->iSize;
}
}   // namespace ns_BSTArray_RemoveLast_FunctionMessage

// @f4 0x14276a780  bscore/BSTArray.inl:1173
namespace ns_BSTArray_RemoveLast_SuspendedStack {
extern "C" void BSScript_Stack_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool a);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct BSTArray_BSScript_Internal_SuspendedStack {
    uint8_t* pBuffer;
    uint8_t unk08[8];
    uint32_t iSize;
};

struct BSScript_Stack {
    volatile long uiRefCount;
};

struct RefCounted2 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void BSTArray_RemoveLast_SuspendedStack(BSTArray_BSScript_Internal_SuspendedStack* self)
{
    uint32_t idx = self->iSize - 1;
    uint8_t* slot = self->pBuffer + (static_cast<uint64_t>(idx) << 4);
    RefCounted2* rc2 = *reinterpret_cast<RefCounted2**>(slot + 8);
    if (rc2 != nullptr) {
        if (_InterlockedDecrement(&rc2->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc2);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc2, 1);
        }
    }
    BSScript_Stack* rc = *reinterpret_cast<BSScript_Stack**>(slot);
    if (rc != nullptr) {
        if (_InterlockedDecrement(&rc->uiRefCount) == 0) {
            BSScript_Stack_dtor(rc);
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rc, false);
        }
    }
    --self->iSize;
}
}   // namespace ns_BSTArray_RemoveLast_SuspendedStack

// @f4 0x14276a810  bscore/BSTArray.inl:1173
namespace ns_BSTArray_RemoveLast_unique_ptr {
extern "C" void BSScript_Variable_Cleanup(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct BSTArray {
    void** pBuffer;
    uint8_t unk08[8];
    uint32_t iSize;
};

extern "C" void BSTArray_RemoveLast_unique_ptr(BSTArray* self)
{
    uint32_t idx = self->iSize - 1;
    void* ptr = self->pBuffer[idx];
    if (ptr != nullptr) {
        BSScript_Variable_Cleanup(static_cast<uint8_t*>(ptr) + 8);
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
    }
    --self->iSize;
}
}   // namespace ns_BSTArray_RemoveLast_unique_ptr

// @f4 0x14276a8b0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_FunctionMessage {
// One page of a BSTObjectArena holds 32 entries of 24 bytes followed by the
// link to the next page. // src: PDB 1.10.155
struct BSTObjectArena_Page {
	char cBuffer[0x300];
	BSTObjectArena_Page* pNext;
};

// BSTObjectArena<BSScript::Internal::FunctionMessage, BSTObjectArenaScrapAlloc, 32>.
// Offsets from the disassembly; field names from the PDB. // src: PDB 1.10.155
struct BSTObjectArena {
	char base[0x10];               // BSTObjectArenaScrapAlloc base
	BSTObjectArena_Page** ppTail;  // +0x10
	BSTObjectArena_Page* pCurr;    // +0x18
	BSTObjectArena_Page* pAvail;   // +0x20
	char* pCurrAddPos;             // +0x28
	char* pCurrHeadPos;            // +0x30
	unsigned int Size;             // +0x38
};

void* BSTObjectArenaScrapAlloc_Allocate(BSTObjectArena* arena, unsigned int sizeBytes);

// Returns the slot for one more FunctionMessage, moving to a fresh page when
// the current one is used up. // src: PDB 1.10.155 (BSTObjectArena<...>::Reserve)
char* BSTObjectArena_Reserve_FunctionMessage(BSTObjectArena* arena)
{
	BSTObjectArena_Page* pCurr = arena->pCurr;
	if (pCurr == nullptr || arena->pCurrAddPos == reinterpret_cast<char*>(&pCurr->pNext)) {
		BSTObjectArena_Page* pAvail = arena->pAvail;
		if (pAvail != nullptr)
			arena->pAvail = pAvail->pNext;
		else
			pAvail = static_cast<BSTObjectArena_Page*>(BSTObjectArenaScrapAlloc_Allocate(arena, 0x308));
		if (pAvail != nullptr) {
			pAvail->pNext = nullptr;
			*arena->ppTail = pAvail;
			arena->ppTail = &pAvail->pNext;
		}
		bool wasEmpty = arena->pCurrHeadPos == nullptr;
		arena->pCurr = pAvail;
		arena->pCurrAddPos = reinterpret_cast<char*>(pAvail);
		if (wasEmpty)
			arena->pCurrHeadPos = reinterpret_cast<char*>(pAvail);
	}
	char* presult = arena->pCurrAddPos;
	++arena->Size;
	arena->pCurrAddPos = presult + 24;
	return presult;
}
}   // namespace ns_BSTObjectArena_Reserve_FunctionMessage

// @f4 0x14276a940  bscore/BSTScatterTable.h:1030
namespace ns_BSTScatterTableBase_ReserveImpl_ObjectTypeInfo {
// BSTScatterTableBase_ReserveImpl_ObjectTypeInfo: gives an empty scatter table its first entry block: room for the requested count rounded up to a power
// of two (at most 31 doublings), taken from the table's allocator, with every entry marked free. Does nothing for a
// zero count or a table that already has entries. The table is a private stand-in of BSTScatterTable (field names
// after CommonLibF4 BSTHashMap.h) until include/ has the type.

class TableAllocator;

void* ScrapHeap_Allocate(TableAllocator* allocator, uint64_t size, uint32_t alignment);   // allocates a block

class BSTScatterTableBase
{
public:
    struct Entry
    {
        uint64_t Key;
        uint64_t Value;
        Entry* pNext;
    };

    void BSTScatterTableBase_ReserveImpl_ObjectTypeInfo(uint32_t count);

    unsigned char unknown000[4];
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pTerminator;  // ends every chain
    TableAllocator* pThreadScrapHeap;
    Entry* pTable;
};

void BSTScatterTableBase::BSTScatterTableBase_ReserveImpl_ObjectTypeInfo(uint32_t auiSize)
{
    if (auiSize && !pTable && !uiSize)
    {
        uint32_t newCapacity = 1;
        uint32_t doublings = 31;
        while (newCapacity < auiSize && doublings--)
            newCapacity *= 2;
        pTable = static_cast<Entry*>(ScrapHeap_Allocate(pThreadScrapHeap, newCapacity * sizeof(Entry), 0x10));
        if (pTable)
        {
            uiSize = newCapacity;
            uiFree = newCapacity;
            uiLastFree = newCapacity;
            Entry* entry = pTable;
            for (uint32_t left = newCapacity; left; --left)
            {
                entry->pNext = 0;
                ++entry;
            }
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ReserveImpl_ObjectTypeInfo

// @f4 0x14276a9e0  bscore/BSTScatterTable.h:1030
namespace ns_BSTScatterTableBase_ReserveImpl_StructTypeInfo {
struct HashAllocator;

void* ScrapHeap_Allocate(HashAllocator* allocator, size_t size, size_t alignment);

// One hash bucket; an empty bucket has no chain link.
struct BSTScatterTableEntry
{
    uint64_t Key;
    uint64_t Value;
    BSTScatterTableEntry* pNext;  // 0x10
};

// Hash table that allocates its buckets lazily.
struct BSTScatterTableBase
{
    uint32_t pad00;
    uint32_t uiSize;   // 0x04
    uint32_t uiFree;  // 0x08
    uint32_t uiLastFree; // 0x0c
    uint8_t pad10[0x8];
    HashAllocator* pThreadScrapHeap;  // 0x18
    BSTScatterTableEntry* pTable;       // 0x20

    void BSTScatterTableBase_ReserveImpl_StructTypeInfo(uint32_t minimumCount);
};

// Allocates the buckets (a power of two at least minimumCount) if the table has none yet.
void BSTScatterTableBase::BSTScatterTableBase_ReserveImpl_StructTypeInfo(uint32_t auiSize)
{
    if (!auiSize || pTable || uiSize)
        return;

    uint32_t count = 1;
    for (int shifts = 31; count < auiSize && shifts-- != 0;)
        count += count;

    pTable = static_cast<BSTScatterTableEntry*>(ScrapHeap_Allocate(pThreadScrapHeap, count * sizeof(BSTScatterTableEntry), 16));
    if (pTable)
    {
        uiSize = count;
        uiFree = count;
        uiLastFree = count;
        BSTScatterTableEntry* bucket = pTable;
        for (uint32_t i = count; i != 0; --i, ++bucket)
            bucket->pNext = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_ReserveImpl_StructTypeInfo

// @f4 0x14276aa80  bsscript/BSScriptUtilities.h:213
namespace ns_BSScript_Internal_WritableTypeTable_ReserveObjTypes {
char* BSScript_Internal_WritableTypeTable_GetObjMap(void* object);
void BSTScatterTableBase_ReserveImpl_ObjectTypeInfo(void* member, uint32_t value);

// Calls BSTScatterTableBase_ReserveImpl_ObjectTypeInfo on the member at +8 of what BSScript_Internal_WritableTypeTable_GetObjMap returns.
void BSScript_Internal_WritableTypeTable_ReserveObjTypes(void* object, uint32_t auiReserveSize)
{
    BSTScatterTableBase_ReserveImpl_ObjectTypeInfo(BSScript_Internal_WritableTypeTable_GetObjMap(object) + 8, auiReserveSize);
}
}   // namespace ns_BSScript_Internal_WritableTypeTable_ReserveObjTypes

// @f4 0x14276aaa0  bsscript/BSScriptUtilities.h:214
namespace ns_BSScript_Internal_WritableTypeTable_ReserveStructTypes {
char* BSScript_Internal_WritableTypeTable_GetStructMap(void* object);
void BSTScatterTableBase_ReserveImpl_StructTypeInfo(void* member, uint32_t value);

// Calls BSTScatterTableBase_ReserveImpl_StructTypeInfo on the member at +8 of what BSScript_Internal_WritableTypeTable_GetStructMap returns.
void BSScript_Internal_WritableTypeTable_ReserveStructTypes(void* object, uint32_t auiReserveSize)
{
    BSTScatterTableBase_ReserveImpl_StructTypeInfo(BSScript_Internal_WritableTypeTable_GetStructMap(object) + 8, auiReserveSize);
}
}   // namespace ns_BSScript_Internal_WritableTypeTable_ReserveStructTypes

// @f4 0x14276ac20  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_Internal {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_Internal(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_Internal(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_SetAllocSize_Internal

// @f4 0x14276ad20  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_3 {

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScript_Stack_BSTSmartPointerIntrusiveRefCount(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_3(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_BSScript_Stack_BSTSmartPointerIntrusiveRefCount(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_3

// @f4 0x14276ae70  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_4 {

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScript_Stack_BSTScatterTableScrapAllocator(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_4(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_BSScript_Stack_BSTScatterTableScrapAllocator(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_4

// @f4 0x14276afc0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine_4 {
struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScript_ObjectTypeInfo_BSTSmartPointerIntrusiveRefCount(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine_4(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_BSScript_ObjectTypeInfo_BSTSmartPointerIntrusiveRefCount(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine_4

// @f4 0x14276b110  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine_5 {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_ScriptNode(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine_5(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_ScriptNode(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine_5

// @f4 0x14276b260  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSScript_BSScriptInternalVirtualMachine_2 {
struct BSTScatterTableEntry
{
    uint64_t Key;
    uint64_t Value[2];
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline BSTScatterTableEntry* GetFreeEntry(BSTScatterTableKernel* table, BSTScatterTableEntry* entries)
{
    BSTScatterTableEntry* result = 0;
    if (table->uiFree) {
        do {
            table->uiLastFree = (table->uiLastFree - 1) & (table->uiSize - 1);
            BSTScatterTableEntry* entry = &entries[table->uiLastFree];
            if (!entry->pNext) {
                result = entry;
            }
        } while (!result);
        --table->uiFree;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSScript_BSScriptInternalVirtualMachine_2(BSTScatterTableKernel* table, BSTScatterTableEntry* entries, uint32_t auiHashValue, const BSTScatterTableEntry* apEntry)
{
    if (entries) {
    BSTScatterTableEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
    if (!phead->pNext) {
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
        --table->uiFree;
        return true;
    }
    BSTScatterTableEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, phead->Key, 0);
    BSTScatterTableEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
    if (phead == pcoll) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->pNext = phead->pNext;
        phead->pNext = freeEntry;
    } else {
        while (pcoll->pNext != phead) {
            pcoll = pcoll->pNext;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
        pcoll->pNext = freeEntry;
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSScript_BSScriptInternalVirtualMachine_2

// @f4 0x14276b400  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptInternalVirtualMachine_3 {
struct BSTScatterTableEntry
{
    uint64_t Key;
    uint64_t Value[2];
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline BSTScatterTableEntry* GetFreeEntry(BSTScatterTableKernel* table, BSTScatterTableEntry* entries)
{
    BSTScatterTableEntry* result = 0;
    if (table->uiFree) {
        do {
            table->uiLastFree = (table->uiLastFree - 1) & (table->uiSize - 1);
            BSTScatterTableEntry* entry = &entries[table->uiLastFree];
            if (!entry->pNext) {
                result = entry;
            }
        } while (!result);
        --table->uiFree;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptInternalVirtualMachine_3(BSTScatterTableKernel* table, BSTScatterTableEntry* entries, uint32_t auiHashValue, const BSTScatterTableEntry* apEntry)
{
    if (entries) {
    BSTScatterTableEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
    if (!phead->pNext) {
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
        --table->uiFree;
        return true;
    }
    BSTScatterTableEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, phead->Key, 0);
    BSTScatterTableEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
    if (phead == pcoll) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->pNext = phead->pNext;
        phead->pNext = freeEntry;
    } else {
        while (pcoll->pNext != phead) {
            pcoll = pcoll->pNext;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
        pcoll->pNext = freeEntry;
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptInternalVirtualMachine_3

// @f4 0x14276b5a0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_4 {
struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_Internal_EventRelay(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_4(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_Internal_EventRelay(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_4

// @f4 0x14276b6f0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_5 {
struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uint64_Object(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_5(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_uint64_Object(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_5

// @f4 0x14276b840  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_6 {
struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_Struct(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_6(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_Struct(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_6

// @f4 0x14276b990  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine_6 {
struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uint64_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine_6(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_uint64_BSTScatterTableHeapAllocator(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine_6

// @f4 0x14276bae0  bscore/bstbtree.h:259
namespace ns_BSTBTreePolicy_SetAtImpl_BSTSmartPointer_BSScript_Object_BSScriptInternalVirtualMachine_2 {
struct BSTBTreePolicy_Node
{
    void* pChange;
    void* RefCount;
    void* pNative;
    void* pRenderer;
    void* pParent;
    void* PNode_pVoidPrev;
    BSTBTreePolicy_Node* next;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    int uiUsedEntries;
};

struct BSTBTreePolicy;

void* BSTObjectArenaScrapAlloc_Allocate(BSTBTreePolicy* tree, uint32_t size);

struct BSTBTreePolicy
{
    void* pScrapHeap;
    int uiActiveEntry;
    int uiAllocatedSize;
    BSTBTreePolicy_Node* pRoot;
    BSTBTreePolicy_Node* pAvailNodes;

    bool BSTBTreePolicy_SetAtImpl_BSTSmartPointer_BSScript_Object_BSScriptInternalVirtualMachine_2(void* key, void* value);
};

bool BSTBTreePolicy_InsertEntry_BSTSmartPointer_BSScript_Object_BSScriptInternalVirtualMachine_2(BSTBTreePolicy* tree, BSTBTreePolicy_Node** root, void* key, void* value, int* result, bool flag);

// Makes sure the root node exists, then inserts the key and value below it.
bool BSTBTreePolicy::BSTBTreePolicy_SetAtImpl_BSTSmartPointer_BSScript_Object_BSScriptInternalVirtualMachine_2(void* arKey, void* arValue)
{
    if (!pRoot)
    {
        BSTBTreePolicy_Node* node = pAvailNodes;
        if (node)
        {
            pAvailNodes = node->next;
        }
        else
        {
            node = static_cast<BSTBTreePolicy_Node*>(BSTObjectArenaScrapAlloc_Allocate(this, 0x80));
            uiAllocatedSize += 6;
        }
        node->uiUsedEntries = 0;
        pRoot = node;
        node->next = 0;
    }
    int functor;
    return BSTBTreePolicy_InsertEntry_BSTSmartPointer_BSScript_Object_BSScriptInternalVirtualMachine_2(this, &pRoot, arKey, arValue, &functor, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_BSTSmartPointer_BSScript_Object_BSScriptInternalVirtualMachine_2

// @f4 0x14276bb70  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BSScriptInternalVirtualMachine_3 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BSScript_Stack_BSTSmartPointerIntrusiveRefCount(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BSScriptInternalVirtualMachine_3(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_BSScript_Stack_BSTSmartPointerIntrusiveRefCount(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BSScriptInternalVirtualMachine_3

// @f4 0x14276bc00  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_2(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BSScript_Stack_BSTScatterTableScrapAllocator(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BSScriptInternalVirtualMachine_4(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_2(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_BSScript_Stack_BSTScatterTableScrapAllocator(map);
    }
}

// @f4 0x14276bc90  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptInternalVirtualMachine_3 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSScript_ObjectTypeInfo_BSTSmartPointerIntrusiveRefCount(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSScriptInternalVirtualMachine_3(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSScript_ObjectTypeInfo_BSTSmartPointerIntrusiveRefCount(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptInternalVirtualMachine_3

// @f4 0x14276bd20  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptInternalVirtualMachine_4 {
// Computes a 32-bit hash of an eight-byte key into the first argument.
extern "C" void BSCRC32_GenerateCRC_uint64(void* outHash, uint64_t key, uint32_t seed);
// Inserts or finds a key in the table; returns true when the entry is ready.
extern "C" bool BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine_2(void* self, void* table, uint32_t hash, uint64_t* key, void* value, void* out);
// Rebuilds a larger table for the map.
extern "C" void BSTScatterTableBase_Rehash_ScriptNode(void* self);

struct HashMap {
    char pad[0x20];
    void* pTable;
};

// Associates a value with a key, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSScriptInternalVirtualMachine_4(HashMap* self, uint64_t* aKey, void* aValue) {
    uint16_t out;
    uint32_t hashOut;
    BSCRC32_GenerateCRC_uint64(&hashOut, *aKey, 0);
    uint32_t hash = hashOut;
    while (!BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine_2(self, self->pTable, hash, aKey, aValue, &out)) {
        BSTScatterTableBase_Rehash_ScriptNode(self);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptInternalVirtualMachine_4

// @f4 0x14276bdb0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSScript_BSScriptInternalVirtualMachine_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSScript_BSScriptInternalVirtualMachine(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_VirtualMachine(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSScript_BSScriptInternalVirtualMachine_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSScript_BSScriptInternalVirtualMachine(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_VirtualMachine(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSScript_BSScriptInternalVirtualMachine_2

// @f4 0x14276be40  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptInternalVirtualMachine_3 {
struct BSTScatterTableBase
{
    char pad00[0x20];
    void* pTable;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptInternalVirtualMachine(BSTScatterTableBase* table, void* entries, uint32_t hash, const char* const* key, void* value, bool* replaced);
void BSTScatterTableBase_Rehash_AttachedScript(BSTScatterTableBase* table);

// src: reasoned name (hashes the key, then retries the insert, growing the table each time it is full)
void StringKeyScatterTable_Insert(BSTScatterTableBase* table, const char* const* aKey, void* aValue)
{
    bool replaced;
    uint32_t computed;
    BSCRC32_GenerateCRC_uint64(&computed, *aKey, 0);
    uint32_t hash = computed;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptInternalVirtualMachine(table, table->pTable, hash, aKey, aValue, &replaced)) {
        BSTScatterTableBase_Rehash_AttachedScript(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptInternalVirtualMachine_3

// @f4 0x14276bed0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_4 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_Internal_EventRelay(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_4(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_Internal_EventRelay(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_4

// @f4 0x14276bf60  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_5 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_2(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_uint64_Object(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_5(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_2(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_uint64_Object(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_5

// @f4 0x14276bff0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_6 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_3(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_Struct(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_6(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_3(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_Struct(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_6

// @f4 0x14276c080  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint64_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine_3(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_uint64_BSTScatterTableHeapAllocator(HashMap* map);

void BSTScatterTableBase_SetAtImpl_uint64_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine_3(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_uint64_BSTScatterTableHeapAllocator(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint64_BSTScatterTableHeapAllocator

// @f4 0x14276c150  bscore/bstbtree.h:188
namespace ns_BSTBTreePolicy_Node_SetFromAccum_BSTSmartPointer {
struct BSTBTreePolicy_EntryAccum {
    void* Entry;    // 00
    void* pNode;  // 08
};
struct BSTBTreePolicy_Node {
    void* Entries[6];     // 00
    void* pNodes[7];   // 30
};
void BSScript_Object_IncRef(void* ref);

// Stores the source in slot index: a new reference in the first table, its extra in the second (shifted by one).
void BSTBTreePolicy_Node_SetFromAccum_BSTSmartPointer(BSTBTreePolicy_Node* table, uint32_t auiIndex, const BSTBTreePolicy_EntryAccum* arAccum)
{
    void** slot = &table->Entries[auiIndex];
    if (slot) {
        *slot = arAccum->Entry;
        if (arAccum->Entry) {
            BSScript_Object_IncRef(arAccum->Entry);
        }
    }
    table->pNodes[auiIndex + 1] = arAccum->pNode;
}
}   // namespace ns_BSTBTreePolicy_Node_SetFromAccum_BSTSmartPointer

// @f4 0x14276c200  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSScript_Internal_CodeTasklet_BSScrapArrayAllocator_SetSize {
struct BSScript_Internal_CodeTasklet;  // BSScript::Internal::CodeTasklet
class ScrapHeap;

// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSScript::Internal::CodeTasklet*, BSScrapArrayAllocator>
struct BSScript_Internal_CodeTaskletPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSScript_Internal_CodeTaskletPtrArrayScrap::SetSize(uint32_t aiNewSize)
{
    bool bres = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        bres = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            bres = BSScrapArrayAllocator_Allocate(this, aiNewSize, sizeof(BSScript_Internal_CodeTasklet*));
        } else {
            bres = BSScrapArrayAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(BSScript_Internal_CodeTasklet*));
        }
    }
    if (bres) {
        size = aiNewSize;
    }
    return bres;
}
}   // namespace ns_BSTArray_BSScript_Internal_CodeTasklet_BSScrapArrayAllocator_SetSize

// @f4 0x14276c3c0  bscore/BSTScatterTable.h:1617
extern "C" {
    void BSTSmartPointer_operator_assign_BSScript_Array_BSTSmartPointerIntrusiveRefCount_BSScriptInternalVirtualMachine(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint32_t unk_field_8;
    uint32_t unk_field_c;
    uint64_t unk_field_10;
};

struct SourceObject {
    uint64_t unk_field_0;
    uint32_t unk_field_8;
    uint32_t unk_field_c;
    uint64_t unk_field_10;
};

void BSTScatterTableDefaultKVStorage_SetValue_uint64(TargetObject* self, SourceObject* source) {
    TargetObject* target_plus_8 = (TargetObject*)((uint8_t*)self + 8);

    BSTSmartPointer_operator_assign_BSScript_Array_BSTSmartPointerIntrusiveRefCount_BSScriptInternalVirtualMachine(target_plus_8);

    uint32_t val = source->unk_field_8;
    ((uint32_t*)target_plus_8)[2] = val;

}

// @f4 0x14276c4a0  bscore/BSTScatterTable.h:79
namespace ns_BSTScatterTableEntry_SetValue_Internal {
// A reference-counted handle to a shared engine object.  src: RTTI
struct SharedHandle {
    void* pPtr;
};

// Source record: a shared handle followed by a small integral tag.
struct BSScript_Internal_VirtualMachine_LoadedArrayEntry {
    SharedHandle pArray;   // offset 0
    uint32_t uiArraySize;          // offset 8
};

// The owned portion of a destination record.
struct LoadedArrayEntry {
    SharedHandle pArray;   // offset 0
    uint32_t uiArraySize;          // offset 8
};

struct BSTScatterTableEntry;

// Releases the old handle in *target, retains the handle in *source and stores it.
// src: modding community
void BSTSmartPointer_operator_assign_BSScript_Array_BSTSmartPointerIntrusiveRefCount_BSScriptInternalVirtualMachine(SharedHandle* target, BSScript_Internal_VirtualMachine_LoadedArrayEntry* source);

// Destination record: a prefix field followed by the owned payload.
// src: modding community
struct BSTScatterTableEntry {
    void* Key;          // offset 0
    LoadedArrayEntry Value;       // offset 8

    void BSTScatterTableEntry_SetValue_Internal(BSScript_Internal_VirtualMachine_LoadedArrayEntry* source);
};

void BSTScatterTableEntry::BSTScatterTableEntry_SetValue_Internal(BSScript_Internal_VirtualMachine_LoadedArrayEntry* aValue) {
    LoadedArrayEntry* owned = &Value;
    BSTSmartPointer_operator_assign_BSScript_Array_BSTSmartPointerIntrusiveRefCount_BSScriptInternalVirtualMachine(&owned->pArray, aValue);
    owned->uiArraySize = aValue->uiArraySize;
}
}   // namespace ns_BSTScatterTableEntry_SetValue_Internal

// @f4 0x14276c550  bscore/bstbtree.h:883
// Shifts the slots above index up by one in both 64-bit arrays.
void BSTBTreePolicy_ShiftRight_BSScript(uint64_t* items, uint32_t index, uint32_t last)
{
    uint32_t count = last - index;
    if (count == 0)
        return;

    memmove_s(items + index + 1, count * sizeof(uint64_t), items + index, count * sizeof(uint64_t));
    memmove_s(items + index + 8, count * sizeof(uint64_t), items + index + 7, count * sizeof(uint64_t));
}

// @f4 0x14276c5c0  bsscript/BSScriptInternalVirtualMachine.h:687
namespace ns_BSScript_Internal_VirtualMachine_StackExists {
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* apManager, int32_t* apInitState);
void MemoryManager_Deallocate(void* apManager, void* apMemory, bool abAligned);
void BSScript_Stack_dtor(void* apStack);

namespace BSScript {

struct Stack {
    volatile long uiRefCount;
};

struct StackPtr {
    Stack* pPtr;

    void Release() {
        Stack* p = pPtr;
        if (p) {
            if (_InterlockedDecrement(&p->uiRefCount) == 0) {
                BSScript_Stack_dtor(p);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
            }
        }
    }
};

struct IVirtualMachine {
    virtual void Pad00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Pad08();
    virtual void Pad09();
    virtual void Pad0A();
    virtual void Pad0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual bool CalculateFullReloadList(uint32_t auiStackID, StackPtr& arOut);
};

namespace Internal {

class VirtualMachine {
public:
    void* pPad00[3];
    IVirtualMachine kVM;

    bool StackExists(uint32_t auiStackID);
};

// src: PC_PDB_2019 0x14276c5c0
bool VirtualMachine::StackExists(uint32_t auiStackID)
{
    StackPtr ktemp;
    ktemp.pPtr = 0;
    bool bResult = kVM.CalculateFullReloadList(auiStackID, ktemp);
    ktemp.Release();
    return bResult;
}

}
}
}   // namespace ns_BSScript_Internal_VirtualMachine_StackExists

// @f4 0x14276c670  bssystem/BSTMessageQueue.h:160
namespace ns_BSTCommonMessageQueue_BSScript_Internal_FunctionMessage_TryPop {
namespace BSScript
{
    namespace Internal
    {
        struct FunctionMessage;
    }
}


template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T>
{
public:
    virtual bool TryPop(T& aMessage);
protected:
    virtual bool DoTryPush(const T& aMessage) = 0;
    virtual bool DoTryPop(T& aMessage) = 0;

    bool TryLock() { bool bLocked = _InterlockedCompareExchange((long*)&uiLock, 1, 0) == 0; return bLocked; }
    void Unlock() { _InterlockedCompareExchange((long*)&uiLock, 0, 1); }

    unsigned int uiLock;       // 0x08
};

// src: PC_PDB_2019 0x14276c670
template <>
bool BSTCommonMessageQueue<BSScript::Internal::FunctionMessage>::TryPop(BSScript::Internal::FunctionMessage& aMessage)
{
    bool bResult = false;
    if (TryLock())
    {
        _mm_mfence();
        bResult = DoTryPop(aMessage);
        _mm_mfence();
        Unlock();
    }
    return bResult;
}
}   // namespace ns_BSTCommonMessageQueue_BSScript_Internal_FunctionMessage_TryPop

// @f4 0x14276c6d0  bssystem/BSTMessageQueue.h:279
namespace ns_BSTCommonStaticMessageQueue_BSScript_Internal_SuspendedStack_128_TryPop {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_SuspendedStack_256_Next(void* ring);
extern "C" void BSTSmartPointer_operator_assign_BSScript_Stack_BSTSmartPointerIntrusiveRefCount_BSScriptInternalVirtualMachine(void* self, void* ptr);
extern "C" void BSScript_Internal_SuspendedStack_dtor(void* self);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BSScript(void* self, void* ptr);

struct BSTCommonStaticMessageQueue_BSScript_Internal_SuspendedStack_128 {
    uint8_t unk00[0x1c80];
    void* pLLQueue;
};

extern "C" bool BSTCommonStaticMessageQueue_BSScript_Internal_SuspendedStack_128_TryPop(BSTCommonStaticMessageQueue_BSScript_Internal_SuspendedStack_128* self, void* aMessage)
{
    void* ring = self->pLLQueue;
    void* pmessage;
    if (ring != nullptr) {
        pmessage = BSTLocklessQueue_PtrMultiProdCons_SuspendedStack_256_Next(reinterpret_cast<uint8_t*>(ring) + 0x800);
    } else {
        pmessage = nullptr;
    }
    bool bresult = pmessage != nullptr;
    if (bresult) {
        BSTSmartPointer_operator_assign_BSScript_Stack_BSTSmartPointerIntrusiveRefCount_BSScriptInternalVirtualMachine(aMessage, pmessage);
        void* newRef = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(pmessage) + 8);
        void* oldRef = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(aMessage) + 8);
        if (newRef != oldRef) {
            if (newRef != nullptr) {
                RefCounted* nrc = reinterpret_cast<RefCounted*>(newRef);
                _InterlockedIncrement(&nrc->refCount);
            }
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(aMessage) + 8) = newRef;
            if (oldRef != nullptr) {
                RefCounted* rc = reinterpret_cast<RefCounted*>(oldRef);
                long old = _InterlockedExchangeAdd(&rc->refCount, -1);
                long val = old - 1;
                if (val == 0) {
                    delete reinterpret_cast<BSScript::Internal::IFuncCallQuery*>(oldRef);
                }
            }
        }
        BSScript_Internal_SuspendedStack_dtor(pmessage);
        void* ring2 = self->pLLQueue;
        BSTLocklessQueue_PtrMultiProdCons_Add_BSScript(reinterpret_cast<uint8_t*>(ring2) + 0x1200, pmessage);
    }
    return bresult;
}
}   // namespace ns_BSTCommonStaticMessageQueue_BSScript_Internal_SuspendedStack_128_TryPop

// @f4 0x14276c790  bssystem/BSTMessageQueue.h:142
namespace ns_BSTCommonMessageQueue_BSScript_Internal_FunctionMessage_TryPush {
namespace BSScript { namespace Internal { struct FunctionMessage; } }

struct BSTCommonMessageQueue_FunctionMessage_Vtbl;

class BSTCommonMessageQueue_BSScript_Internal_FunctionMessage {
public:
    virtual ~BSTCommonMessageQueue_BSScript_Internal_FunctionMessage();
    virtual void Push(const BSScript::Internal::FunctionMessage& aMessage);
    virtual bool TryPush(const BSScript::Internal::FunctionMessage& aMessage);
    virtual void Pop(BSScript::Internal::FunctionMessage& aMessage);
    virtual bool TryPop(BSScript::Internal::FunctionMessage& aMessage);
    virtual bool DoTryPush(const BSScript::Internal::FunctionMessage& aMessage);

    volatile long uiLock;
};

struct BSTCommonMessageQueue_FunctionMessage_Vtbl {
    void* slots[5];
    bool (*DoTryPush)(BSTCommonMessageQueue_BSScript_Internal_FunctionMessage* self, const BSScript::Internal::FunctionMessage& aMessage);
};

// src: PC_PDB_2019 0x14276c790
bool BSTCommonMessageQueue_BSScript_Internal_FunctionMessage::TryPush(const BSScript::Internal::FunctionMessage& aMessage)
{
    bool bResult = false;
    bool acquired = _InterlockedCompareExchange(&uiLock, 1, 0) == 0;
    if (acquired) {
        _mm_mfence();
        bResult = DoTryPush(aMessage);
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }
    return bResult;
}
}   // namespace ns_BSTCommonMessageQueue_BSScript_Internal_FunctionMessage_TryPush

// @f4 0x14276c7f0  bssystem/BSTMessageQueue.h:253
namespace ns_BSTCommonStaticMessageQueue_BSScript_Internal_SuspendedStack_128_TryPush {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_SuspendedStack_256_Next(void* self);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BSScript(void* self, void* ptr);

struct BSTCommonStaticMessageQueue_BSScript_Internal_SuspendedStack_128 {
    uint8_t unk00[0x1c80];
    void* pLLQueue;
};

struct Stack {
    volatile long uiRefCount;
};

struct IFuncCallQuery {
    uint8_t unk00[8];
    volatile long uiRefCount;
};

struct SuspendedStack {
    Stack* pStack;
    IFuncCallQuery* pFuncCallQuery;
};

extern "C" bool BSTCommonStaticMessageQueue_BSScript_Internal_SuspendedStack_128_TryPush(BSTCommonStaticMessageQueue_BSScript_Internal_SuspendedStack_128* self, SuspendedStack* aMessage)
{
    void* rcx = static_cast<uint8_t*>(self->pLLQueue) + 0x1200;
    void* rax = BSTLocklessQueue_PtrMultiProdCons_SuspendedStack_256_Next(rcx);
    void* rdx = rax;
    bool bresult = (rax != nullptr);
    if (bresult) {
        if (rax != nullptr) {
            Stack* a = aMessage->pStack;
            *reinterpret_cast<Stack**>(rdx) = a;
            Stack* a2 = aMessage->pStack;
            if (a2 != nullptr) {
                _InterlockedIncrement(&a2->uiRefCount);
            }
            IFuncCallQuery* b = aMessage->pFuncCallQuery;
            *reinterpret_cast<IFuncCallQuery**>(reinterpret_cast<uint8_t*>(rdx) + 8) = b;
            IFuncCallQuery* b2 = aMessage->pFuncCallQuery;
            if (b2 != nullptr) {
                _InterlockedIncrement(&b2->uiRefCount);
            }
        } else {
            rdx = nullptr;
        }
        void* rcx2 = static_cast<uint8_t*>(self->pLLQueue) + 0x800;
        BSTLocklessQueue_PtrMultiProdCons_Add_BSScript(rcx2, rdx);
    }
    return bresult;
}
}   // namespace ns_BSTCommonStaticMessageQueue_BSScript_Internal_SuspendedStack_128_TryPush

// @f4 0x14276c890  bscore/bstevent.h:166
namespace ns_BSTEventSource_BSScript_LogEvent_UnregisterSink {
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
struct BSTEventSource_BSScript_LogEvent
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pPendingRegistersA;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

void BSTArray_BSTEventSink_BSScript_LogEvent_BSTArrayHeapAllocator_RemoveFast(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_BSScript_LogEvent_UnregisterSink(BSTEventSource_BSScript_LogEvent* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pPendingUnregistersA;
        if (source->pPendingUnregistersA.Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(pSink);
        if (found != 0xFFFFFFFF)
            BSTArray_BSTEventSink_BSScript_LogEvent_BSTArrayHeapAllocator_RemoveFast(list, found, 1);
    }
    uint32_t index = source->pPendingRegistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingRegistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_BSScript_LogEvent_UnregisterSink

// @f4 0x14276ca30  bscore/bstevent.h:166
namespace ns_BSTEventSource_BSScript_StatsEvent_UnregisterSink {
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
struct BSTEventSource_BSScript_StatsEvent
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pPendingRegistersA;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

void BSTArray_RemoveFast_BSScript_StatsEvent(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_BSScript_StatsEvent_UnregisterSink(BSTEventSource_BSScript_StatsEvent* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pPendingUnregistersA;
        if (source->pPendingUnregistersA.Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(pSink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_BSScript_StatsEvent(list, found, 1);
    }
    uint32_t index = source->pPendingRegistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingRegistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_BSScript_StatsEvent_UnregisterSink

// @f4 0x14276cbd0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_b16391e4 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_b16391e4;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_b16391e4ab5327cbdd6c720c787ed6c8>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_b16391e4_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_b16391e4;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_b16391e4

// @f4 0x14276cc50  VC/Memory:1442
namespace ns_std_unique_ptr_Delete_VirtualMachine {
// A reference slot holding one managed object.  src: reasoned name
struct std_unique_ptr {
    void* _Myptr;   // +0x00
};

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" int MemoryManager_Instance_uiinitFence;

// Destroys the tracked member and returns the object to the engine heap.
// src: reasoned name
extern "C" void BSScript_Variable_Cleanup(void* member);
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Releases the slot's object, taking the heap lock when it is not already held.
// src: reasoned name
void Slot_Release(std_unique_ptr* self)
{
    void* object = self->_Myptr;
    if (!object)
        return;
    BSScript_Variable_Cleanup((char*)object + 8);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(object, false);
}
}   // namespace ns_std_unique_ptr_Delete_VirtualMachine

// @f4 0x14276cca0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_b16391e4 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_b16391e4...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdab16391e4FuncImpl
{
    virtual Lambdab16391e4FuncImpl* _Copy(void* where) = 0;
    virtual Lambdab16391e4FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdab16391e4FuncImpl() {}

    void* _Callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdab16391e4FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_b16391e4

// @f4 0x14276cd00  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_b16391e4 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSScriptInternalVirtualMachine_lambda_b16391e4_operator_call(void*);

void std_Func_impl_Do_call_lambda_b16391e4(Object* apArg1)
{
    BSScriptInternalVirtualMachine_lambda_b16391e4_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_b16391e4

// @f4 0x14276cd10  VC/functional:515
class NiRefObject {
public:
    bool std_Func_class_Empty_BSTSmartPointer();

    void* vtable;
    uint8_t pad8[0x10];
    void* _Impl;
};

bool NiRefObject::std_Func_class_Empty_BSTSmartPointer()
{
    return _Impl == 0;
}

// @f4 0x14276cd20  VC/xrefwrap:326
// Returns the object it is given.
void* std_Callable_base_lambda_b16391e4_0_Get_BSScriptInternalVirtualMachine(void* object)
{
    return object;
}

// @f4 0x14276cd30  VC/xrefwrap:321
void* std_Callable_base_lambda_b16391e4_0_Get_BSScriptInternalVirtualMachine_2(void* self) {
    return self;
}

// @f4 0x14276cd40  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_b16391e4 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_b16391e4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_b16391e4

// @f4 0x14276cd50  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_b16391e4 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_b16391e4;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_b16391e4ab5327cbdd6c720c787ed6c8>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_b16391e4_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_b16391e4;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_b16391e4

// @f4 0x14276cdd0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_b16391e4_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_b16391e4()
{
    return lambda_b16391e4_RTTI_Type_Descriptor;
}

// @f4 0x14276cde0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_b16391e4 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_b16391e4(ScrapAllocator*, size_t aiCount, const void*)
{
    const size_t bytes = aiCount * 24;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_b16391e4

// @f4 0x14276d010  bscore/BSTObjectArena.h:555
// src: PDB 1.10.155 name BSTObjectArena::begin; description (ours): constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BSTObjectArena_FunctionMessage_BSTObjectArenaScrapAlloc_begin(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x300) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x300);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}

// @f4 0x14276d080  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_b16391e4 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_b16391e4(ScrapAllocator*, void* apPointer, unsigned __int64)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_b16391e4

// @f4 0x142b48d80  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptInternalVirtualMachine {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BSScriptInternalVirtualMachine;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptInternalVirtualMachine();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BSScriptInternalVirtualMachine()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BSScriptInternalVirtualMachine, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BSScriptInternalVirtualMachine);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptInternalVirtualMachine

// @f4 0x142b48db0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptInternalVirtualMachine {
extern unsigned char sEmptyStateNameC_BSScriptInternalVirtualMachine[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptInternalVirtualMachine();

void init_BSScript_Constants_sEmptyStateNameC_BSScriptInternalVirtualMachine()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BSScriptInternalVirtualMachine, "");
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BSScriptInternalVirtualMachine);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptInternalVirtualMachine

// @f4 0x142b48de0  bsscript/BSScriptInternalVirtualMachine.cpp:45
class BSFixedString;

extern BSFixedString sOnInitEventNameC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSScript_Internal_sOnInitEventNameC();

// src: The initializer's string literal supplies the name.
void InitializeOnInitFixedString()
{
    BSFixedString_ctor_char(&sOnInitEventNameC, "OnInit");
    atexit_atonexit(atexit_BSScript_Internal_sOnInitEventNameC);
}

// @f4 0x142b48e10  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptInternalVirtualMachine {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BSScriptInternalVirtualMachine;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BSScriptInternalVirtualMachine();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BSScriptInternalVirtualMachine()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BSScriptInternalVirtualMachine, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BSScriptInternalVirtualMachine);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptInternalVirtualMachine

// @f4 0x142b48e40  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptInternalVirtualMachine {
class BSFixedString;

extern BSFixedString sStateVarNameC_BSScriptInternalVirtualMachine;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BSScriptInternalVirtualMachine();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BSScriptInternalVirtualMachine()
{
    BSFixedString_ctor_char(&sStateVarNameC_BSScriptInternalVirtualMachine, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BSScriptInternalVirtualMachine);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptInternalVirtualMachine

// @f4 0x142b48e70  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalVirtualMachine {
extern unsigned char sUngroupedPropertyGroupNameC_BSScriptInternalVirtualMachine[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalVirtualMachine();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalVirtualMachine()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BSScriptInternalVirtualMachine, "");
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalVirtualMachine);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalVirtualMachine

// @f4 0x142c07a40
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptInternalVirtualMachine {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BSScriptInternalVirtualMachine;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptInternalVirtualMachine() { BSFixedString_dtor(&sBaseObjectNameC_BSScriptInternalVirtualMachine); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptInternalVirtualMachine

// @f4 0x142c07a50
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptInternalVirtualMachine {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BSScriptInternalVirtualMachine;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptInternalVirtualMachine() { BSFixedString_dtor(&sEmptyStateNameC_BSScriptInternalVirtualMachine); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptInternalVirtualMachine

// @f4 0x142c07a60
namespace ns_atexit_BSScript_Internal_sOnInitEventNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnInitEventNameC;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Internal_sOnInitEventNameC() { BSFixedString_dtor(&sOnInitEventNameC); }
}   // namespace ns_atexit_BSScript_Internal_sOnInitEventNameC

// @f4 0x142c07a70
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptInternalVirtualMachine {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BSScriptInternalVirtualMachine;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BSScriptInternalVirtualMachine() { BSFixedString_dtor(&sSelfVarNameC_BSScriptInternalVirtualMachine); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptInternalVirtualMachine

// @f4 0x142c07a80
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BSScriptInternalVirtualMachine;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BSScriptInternalVirtualMachine() { BSFixedString_dtor(&sStateVarNameC_BSScriptInternalVirtualMachine); }

// @f4 0x142c07a90
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalVirtualMachine {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BSScriptInternalVirtualMachine;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalVirtualMachine() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BSScriptInternalVirtualMachine); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalVirtualMachine

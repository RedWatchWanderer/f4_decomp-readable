// Functions of shared/fileio/TES in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <intrin.h>
#include <Windows.h>
#include "BSSpinLock.h"

// @f4 0x140109010
namespace ns_BSResource_Streamer_AcquireEntry_BSShaderData {
// A 64-byte node of the pool; nodes are chained through next.
struct PoolNode
{
    uint64_t data00;
    uint64_t data08;
    uint64_t data10;
    uint64_t data18;
    uint64_t data20;
    uint64_t data28;
    uint64_t data30;
    PoolNode* next;
};

void BSFixedString_operator_assign(uint64_t* destination, const uint64_t* source);

// Per-node record kept in a parallel table: a kind byte and a value.
struct PoolRecord
{
    uint8_t kind;
    uint64_t value;

    void Assign(const PoolRecord& other)
    {
        kind = other.kind;
        BSFixedString_operator_assign(&value, &other.value);
    }
};

struct NodePool
{
    uint8_t header[0x20000];
    PoolNode nodes[0x3010];
    PoolRecord records[1];

    PoolNode* BSResource_Streamer_AcquireEntry_BSShaderData(PoolNode* node, PoolRecord* out);
};

// Copies the node's record to out, unlinks the node and returns the node that followed it.
PoolNode* NodePool::BSResource_Streamer_AcquireEntry_BSShaderData(PoolNode* node, PoolRecord* out)
{
    PoolNode* following = node->next;
    out->Assign(records[(uint32_t)(node - nodes)]);
    node->next = 0;
    return following;
}
}   // namespace ns_BSResource_Streamer_AcquireEntry_BSShaderData

// @f4 0x140109070
namespace ns_BSTArray_BSTEventSink_CellAttachDetachEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkCellAttachDetachEvent;  // BSTEventSink<CellAttachDetachEvent>

// BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_CellAttachDetachEvent_BSTArrayHeapAllocator_Add(BSTEventSinkCellAttachDetachEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkCellAttachDetachEventPtrArray::BSTArray_BSTEventSink_CellAttachDetachEvent_BSTArrayHeapAllocator_Add(BSTEventSinkCellAttachDetachEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkCellAttachDetachEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkCellAttachDetachEvent**>(data)[index]) BSTEventSinkCellAttachDetachEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_CellAttachDetachEvent_BSTArrayHeapAllocator_Add

// @f4 0x1401090d0
namespace ns_BSTArray_Add_LoadingStatusChanged {
struct BSTEventSinkLoadingStatusChanged_Event;  // BSTEventSink<LoadingStatusChanged::Event>

// BSTArray<BSTEventSink<LoadingStatusChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLoadingStatusChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_LoadingStatusChanged(BSTEventSinkLoadingStatusChanged_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkLoadingStatusChanged_EventPtrArray::BSTArray_Add_LoadingStatusChanged(BSTEventSinkLoadingStatusChanged_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkLoadingStatusChanged_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkLoadingStatusChanged_Event**>(data)[index]) BSTEventSinkLoadingStatusChanged_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_LoadingStatusChanged

// @f4 0x140109130
namespace ns_BSTArray_TESObjectCELL_BSScrapArrayAllocator_Add {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_TESObjectCELL_BSScrapArrayAllocator_Add(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_TESObjectCELL_BSScrapArrayAllocator_Add

// @f4 0x140109190
namespace ns_BSTArray_TESObjectREFR_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_TESObjectREFR_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_TESObjectREFR_BSTArrayHeapAllocator_Add

// @f4 0x1401091f0
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_Add {
class TESObjectREFR
{
public:
    void IncRefCount()
    {
        _InterlockedIncrement(&m_refCount);
    }

    unsigned char m_pad_0000[0x28];         // +0x00
    long m_refCount;                        // +0x28
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;                           // +0x00
};

class BSScrapArrayAllocator
{
public:
    unsigned __int64 m_owner;               // +0x00
    void* data;                             // +0x08
    unsigned int capacity;                  // +0x10
    unsigned int m_pad_0014;                // +0x14
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(const T& aValue);
};

// src: PC_PDB_2019 0x1401091f0
template <class T, class Allocator>
unsigned int BSTArray<T, Allocator>::Add(const T& aValue)
{
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    unsigned int index = AddUninitialized(functor, capacity, sizeof(T));
    if (index != 0xFFFFFFFF)
    {
        T* pNew = &((T*)data)[index];
        if (pNew)
        {
            pNew->m_pObject = aValue.m_pObject;
            auto pObject = aValue.m_pObject;
            if (pObject)
                pObject->IncRefCount();
            pNew->m_pObject = pObject;
        }
    }
    return index;
}

template class BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>;
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_Add

// @f4 0x140109260
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSShaderData {
struct LockFreeQueue {
    void* items[0x4000];
    volatile long readHead;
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
    volatile long readTail;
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
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_BSShaderData(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_Add_BSShaderData(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x3fff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x3fff] = item;
    long tail = writeTail;
    if (items[tail & 0x3fff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x3fff]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSShaderData

// @f4 0x140109330
namespace ns_BSTArray_AddUninitialized_CellAttachDetachEvent {
struct BSTEventSinkCellAttachDetachEvent;  // BSTEventSink<CellAttachDetachEvent>

// BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkCellAttachDetachEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkCellAttachDetachEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_CellAttachDetachEvent

// @f4 0x140109370
namespace ns_BSTArray_AddUninitialized_LoadingStatusChanged {
struct BSTEventSinkLoadingStatusChanged_Event;  // BSTEventSink<LoadingStatusChanged::Event>

// BSTArray<BSTEventSink<LoadingStatusChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLoadingStatusChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkLoadingStatusChanged_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkLoadingStatusChanged_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_LoadingStatusChanged

// @f4 0x1401093b0
namespace ns_BSTArray_TESObjectCELL_BSScrapArrayAllocator_AddUninitialized {
struct TESObjectCELL;  // TESObjectCELL
class ScrapHeap;

// BSTArray<TESObjectCELL*, BSScrapArrayAllocator>
struct TESObjectCELLPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESObjectCELLPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESObjectCELL*));
}
}   // namespace ns_BSTArray_TESObjectCELL_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1401093f0
namespace ns_BSTArray_TESObjectREFR_BSTArrayHeapAllocator_AddUninitialized {
struct TESObjectREFR;  // TESObjectREFR

// BSTArray<TESObjectREFR*, BSTArrayHeapAllocator>
struct TESObjectREFRPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESObjectREFRPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESObjectREFR*));
}
}   // namespace ns_BSTArray_TESObjectREFR_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140109430
namespace ns_BSTArray_AddUninitialized_TESActorBase {
struct BSTTupleTESActorBaseUshort;  // BSTTuple<TESActorBase*,ushort>

// BSTArray<BSTTuple<TESActorBase*,ushort>, BSTArrayHeapAllocator>
struct BSTTupleTESActorBaseUshortArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleTESActorBaseUshortArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<TESActorBase*,ushort>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_TESActorBase

// @f4 0x140109470
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_AddUninitialized {
struct NiPointerTESObjectREFR;  // NiPointer<TESObjectREFR>
class ScrapHeap;

// BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>
struct NiPointerTESObjectREFRArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerTESObjectREFRArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<TESObjectREFR>) */);
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1401094d0
namespace ns_BSResource_EntryDBBase_CallFactoryCreate_BSMaterialDB {
// The record whose member at +0x20 is handed on.
struct Record094d0
{
	void* unk00;     // 00
	void* unk08;     // 08
	void* unk10;     // 10
	void* unk18;     // 18
	void* m_member;  // 20
};

// The first argument: a handle passed by value, with a destructor; this callback does not use it.
struct Context094d0
{
	void* m_value;  // 00

	~Context094d0() {}
};

void BSMaterialDB_DBTraits_Create(void* a_first, void* a_second, void* a_third, void** a_member);

// A callback: drops its first argument, hands the next three on with the address of the record's member at +0x20.
void BSResource_EntryDBBase_CallFactoryCreate_BSMaterialDB(Context094d0 a_context, void* a_first, void* a_second, void* a_third, Record094d0* a_record)
{
	BSMaterialDB_DBTraits_Create(a_first, a_second, a_third, &a_record->m_member);
}
}   // namespace ns_BSResource_EntryDBBase_CallFactoryCreate_BSMaterialDB

// @f4 0x140109540
namespace ns_BSTArray_BSTEventSink_CellAttachDetachEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkCellAttachDetachEvent;  // BSTEventSink<CellAttachDetachEvent>

// BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkCellAttachDetachEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_CellAttachDetachEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140109570
namespace ns_BSTArray_Clear_LoadingStatusChanged {
struct BSTEventSinkLoadingStatusChanged_Event;  // BSTEventSink<LoadingStatusChanged::Event>

// BSTArray<BSTEventSink<LoadingStatusChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLoadingStatusChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkLoadingStatusChanged_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_LoadingStatusChanged

// @f4 0x1401095a0
namespace ns_BSTArray_BGSDefaultObject_BSTArrayHeapAllocator_Clear {
struct BGSDefaultObject;  // BGSDefaultObject

// BSTArray<BGSDefaultObject*, BSTArrayHeapAllocator>
struct BGSDefaultObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSDefaultObjectPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSDefaultObject_BSTArrayHeapAllocator_Clear

// @f4 0x1401095d0
namespace ns_BSTArray_TESObjectCELL_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_TESObjectCELL_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_TESObjectCELL_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_TESObjectCELL_BSScrapArrayAllocator_Clear

// @f4 0x140109600
namespace ns_BSTArray_TESObjectCELL_BSTArrayHeapAllocator_Clear {
struct TESObjectCELL;  // TESObjectCELL

// BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>
struct TESObjectCELLPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESObjectCELLPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TESObjectCELL_BSTArrayHeapAllocator_Clear

// @f4 0x140109630
namespace ns_BSTArray_TESObjectREFR_BSTArrayHeapAllocator_Clear {
struct TESObjectREFR;  // TESObjectREFR

// BSTArray<TESObjectREFR*, BSTArrayHeapAllocator>
struct TESObjectREFRPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESObjectREFRPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TESObjectREFR_BSTArrayHeapAllocator_Clear

// @f4 0x140109660
namespace ns_BSTArray_Clear_TESActorBase {
struct BSTTupleTESActorBaseUshort;  // BSTTuple<TESActorBase*,ushort>

// BSTArray<BSTTuple<TESActorBase*,ushort>, BSTArrayHeapAllocator>
struct BSTTupleTESActorBaseUshortArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleTESActorBaseUshortArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_TESActorBase

// @f4 0x140109690
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_Clear {
// BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_Clear: empties a scrap array of counted reference pointers: when it has a buffer, destroys each element
// (releasing its reference), gives the buffer back when asked, and sets the size to 0. The references' objects have
// their BSHandleRefObject part (CommonLibF4 BSHandleRefObject.h: the count in the low 10 bits) at +0x20; the array
// follows CommonLibF4 BSTArray.h (BSScrapArrayAllocator by RTTI); private stand-ins until include/ has them.

class FormPart
{
public:
    virtual ~FormPart();

    uint8_t unknown008[0x18];
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;
};

class Reference : public FormPart, public BSHandleRefObject
{
};

class ReferencePointer
{
public:
    ~ReferencePointer()
    {
        if (_ptr)
            _ptr->DecRefCount();
    }

    Reference* _ptr;
};

// src: RTTI (class name); fields after CommonLibF4 BSTArray.h
class BSScrapArrayAllocator
{
public:
    void BSScrapArrayAllocator_Deallocate();   // gives the buffer back to the scrap heap

    uint8_t unknown000[0x8];
    void* _data;
    uint32_t _capacity;
};

struct ReferenceArray
{
    void BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_Clear(bool release);

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void ReferenceArray::BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_Clear(bool release)
{
    if (allocator._data)
    {
        ReferencePointer* elements = static_cast<ReferencePointer*>(allocator._data);
        uint32_t size = base.size;
        for (uint32_t i = 0; i < size; ++i)
            elements[i].~ReferencePointer();
        if (release)
            allocator.BSScrapArrayAllocator_Deallocate();
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_Clear

// @f4 0x140109950
namespace ns_BSResource_REntryCache_Destroy_BGSDistantObjectBlock {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSResource_EntryBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void BSResource_REntryCache_Destroy_BGSDistantObjectBlock(void* unused, void* object)
{
    if (object == nullptr)
        return;

    BSResource_EntryBase_dtor(object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
}   // namespace ns_BSResource_REntryCache_Destroy_BGSDistantObjectBlock

// @f4 0x1401099a0
namespace ns_BSResource_REntryCache_Destroy_BGSDistantTreeBlock {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSResource_EntryBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void BSResource_REntryCache_Destroy_BGSDistantTreeBlock(void* unused, void* object)
{
    if (object == nullptr)
        return;

    BSResource_EntryBase_dtor(object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
}   // namespace ns_BSResource_REntryCache_Destroy_BGSDistantTreeBlock

// @f4 0x1401099f0
namespace ns_BSResource_REntryCache_Destroy_BGSTerrainChunk {
struct Resource;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSResource_EntryBase_dtor(Resource* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void BSResource_REntryCache_Destroy_BGSTerrainChunk(void*, Resource* resource)
{
    if (resource)
    {
        BSResource_EntryBase_dtor(resource);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, false);
    }
}
}   // namespace ns_BSResource_REntryCache_Destroy_BGSTerrainChunk

// @f4 0x140109a50
namespace ns_BSTArray_DestructItems_LoadingStatusChanged {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_LoadingStatusChanged()
{
}
}   // namespace ns_BSTArray_DestructItems_LoadingStatusChanged

// @f4 0x140109a60
namespace ns_BSTArray_BGSDefaultObject_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_BGSDefaultObject_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_BGSDefaultObject_BSTArrayHeapAllocator_DestructItems

// @f4 0x140109a70
namespace ns_BSTArray_TESObjectCELL_BSScrapArrayAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_TESObjectCELL_BSScrapArrayAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_TESObjectCELL_BSScrapArrayAllocator_DestructItems

// @f4 0x140109a80
namespace ns_BSTArray_TESObjectCELL_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_TESObjectCELL_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_TESObjectCELL_BSTArrayHeapAllocator_DestructItems

// @f4 0x140109a90
namespace ns_BSTArray_TESObjectREFR_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_TESObjectREFR_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_TESObjectREFR_BSTArrayHeapAllocator_DestructItems

// @f4 0x140109aa0
namespace ns_BSTArray_DestructItems_TESActorBase {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_TESActorBase()
{
}
}   // namespace ns_BSTArray_DestructItems_TESActorBase

// @f4 0x140109ab0
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_DestructItems {
struct NiRef {
    virtual void Vfn0();
    virtual void Vfn8();
    long refCount;
};
struct Elem {
    uint64_t u00, u08, u10, u18;
    NiRef ref;
};
struct Container {
    uint64_t unk00;
    Elem** items;
    void BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_DestructItems(uint32_t startIdx, uint32_t count);
};

void Container::BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_DestructItems(uint32_t startIdx, uint32_t count) {
    Elem** p = items + startIdx;
    for (uint32_t i = 0; i < count; ++i) {
        Elem* obj = p[i];
        if (obj) {
            NiRef* r = &obj->ref;
            if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3FF) == 0) {
                r->Vfn8();
            }
        }
    }
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_DestructItems

// @f4 0x140109b20
namespace ns_AddCellGrassTask_Finish {
// Does nothing (an empty override or callback).
void AddCellGrassTask_Finish()
{
}
}   // namespace ns_AddCellGrassTask_Finish

// @f4 0x140109b30
namespace ns_FloatToInt {
int FloatToIntTruncate(float value)
{
    return (int)value;
}
}   // namespace ns_FloatToInt

// @f4 0x140109b40
namespace ns_FloatToIntTruncate {
int32_t FloatToIntTruncate(float value)
{
    return (int32_t)value;
}
}   // namespace ns_FloatToIntTruncate

// @f4 0x140109b50
namespace ns_BSResource_EntryDB_BSMaterialDB_DBTraits_Force {
struct BSFixedString { void* p; ~BSFixedString() throw(); };
void BSFixedString_ctor(BSFixedString*) throw();
struct Info { bool flag; BSFixedString name; Info() throw() : flag(false) { BSFixedString_ctor(&name); } };
struct Clip { char pad[0xc]; unsigned int flags; };
struct Graph { void* BSResource_Streamer_PopMatchingEntry_BSShaderData(Clip*, Info*) throw(); };
struct Mgr {
    char pad[0x100]; Graph graph;
    void BSResource_EntryDBBase_LoadEntryFromQueue_BSMaterialDB(Clip*, Info*, void*) throw();
};
struct Caps {
    char pad[0x100]; Mgr mgr;
    int BSResource_EntryDB_BSMaterialDB_DBTraits_Force(Clip* const& clip);
};
int Caps::BSResource_EntryDB_BSMaterialDB_DBTraits_Force(Clip* const& clip) {
    Clip* c = clip;
    int result = 0;
    unsigned int s = c->flags & 0x70000000;
    if (s == 0x10000000 || s == 0x20000000) {
        Mgr* m = &mgr;
        {
            Info info;
            if (m->graph.BSResource_Streamer_PopMatchingEntry_BSShaderData(c, &info)) m->BSResource_EntryDBBase_LoadEntryFromQueue_BSMaterialDB(c, &info, 0);
        }
        s = c->flags & 0x70000000;
        if (s != 0x30000000 && s != 0x40000000) result = 1;
    }
    return result;
}
}   // namespace ns_BSResource_EntryDB_BSMaterialDB_DBTraits_Force

// @f4 0x140109c00
namespace ns_BSResource_EntryDBBase_ForceLoadEntry_BSMaterialDB {
extern "C" {
void BSFixedString_ctor(uint64_t* scope);
void* BSResource_Streamer_PopMatchingEntry_BSShaderData(void* entries, const void* key, bool* found);
void BSResource_EntryDBBase_LoadEntryFromQueue_BSMaterialDB(void* owner, const void* key, bool* found, bool notify);
void BSFixedString_dtor(uint64_t* scope);
}

// src: reasoned name
void RemoveRegisteredEntry(uint8_t* owner, const void* key)
{
    struct {
        bool found;
        uint64_t scope;
    } state;

    state.found = false;
    BSFixedString_ctor(&state.scope);
    if (BSResource_Streamer_PopMatchingEntry_BSShaderData(owner + 0x100, key, &state.found)) {
        BSResource_EntryDBBase_LoadEntryFromQueue_BSMaterialDB(owner, key, &state.found, false);
    }
    BSFixedString_dtor(&state.scope);
}
}   // namespace ns_BSResource_EntryDBBase_ForceLoadEntry_BSMaterialDB

// @f4 0x140109d10
namespace ns_TESObjectCELL_GetChildNode {
extern "C" const uint8_t* TESObjectCELL_Get3D(void* owner);

// src: reasoned name
void* GetEntryAtIndex(void* owner, uint32_t index)
{
    const uint8_t* table = TESObjectCELL_Get3D(owner);
    if (table && index < *reinterpret_cast<const uint16_t*>(table + 0x132))
        return (*reinterpret_cast<void* const* const*>(table + 0x128))[index];

    return nullptr;
}
}   // namespace ns_TESObjectCELL_GetChildNode

// @f4 0x140109f40
namespace ns_BSShaderManager_GetShadowSceneNode {
class ShadowSceneNode;
extern ShadowSceneNode* BSShaderManager_St[];

// src: directional shadow-light caller and the shadow scene node table in BSShaderManager.
ShadowSceneNode* GetShadowSceneNode(int sceneGraphIndex)
{
    return BSShaderManager_St[sceneGraphIndex];
}
}   // namespace ns_BSShaderManager_GetShadowSceneNode

// @f4 0x140109f50
namespace ns_TESObjectCELL_GetShowSky {
// The object the accessor reads from. Only one access is visible, so only two things about
// the layout are claimed: the flag sits at +0x40, and it is the top bit of a 16-bit flag
// unit whose other seven bits are read elsewhere. A byte-wide unit would shift and be done;
// the shift-then-mask form needs the wider unit.
struct FlagWordOwner
{
    char reserved[0x40];
    unsigned short lowBits : 7;
    unsigned short highBit : 1;
};

// Reads bit 7 of the flag unit at +0x40 and returns it as 0 or 1. Nothing here says whether
// the caller treats that 0 or 1 as a flag, so the answer is left at the width it is read at.
unsigned char TESObjectCELL_GetShowSky(FlagWordOwner* owner)
{
    return owner->highBit;
}
}   // namespace ns_TESObjectCELL_GetShowSky

// @f4 0x140109f60
namespace ns_NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_GetSize {
struct WordField {
    void* unk00;      // 0x00
    void* unk08;      // 0x08
    uint16_t unk10;   // 0x10
    uint16_t word12;  // 0x12
};

uint16_t NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_GetSize(WordField* self)
{
    return self->word12;
}
}   // namespace ns_NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_GetSize

// @f4 0x140109f70
namespace ns_TES_GetSky {
struct Obj {
    char m_pad_0x0[0x98];
    void* m_value;
};

void* TES_GetSky(Obj* self) { return self->m_value; }
}   // namespace ns_TES_GetSky

// @f4 0x140109f80
namespace ns_BSTIntrusiveRBTree_GetSuccessor_BSShaderData {
extern "C" void* BSTIntrusiveRBTree_Iterate_BSShaderData(void* self);
// src: PC_PDB_2019 0x140109f80
void* BSTIntrusiveRBTree_GetSuccessor_BSShaderData(void* self) { return BSTIntrusiveRBTree_Iterate_BSShaderData(self); }
}   // namespace ns_BSTIntrusiveRBTree_GetSuccessor_BSShaderData

// @f4 0x140109f90
namespace ns_Sky_GetSun {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* Sky_GetSun(Object* obj)
{
    return obj->field;
}
}   // namespace ns_Sky_GetSun

// @f4 0x140109fa0
namespace ns_Sun_GetSunLight {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
};

void* Sun_GetSunLight(UnkObject* self) {
    return &self->unk38;
}
}   // namespace ns_Sun_GetSunLight

// @f4 0x140109fb0
namespace ns_BGSSaveLoadGame_GetThreadAllowChanges {
enum SaveLoadThreadFlags { kDisallowChanges = 1 };

// This query uses only the low byte of the thread's save/load flags.
extern __declspec(thread) unsigned char BGSSaveLoadGame_iThreadSpecificFlags;

class BGSSaveLoadGame {
public:
    bool GetThreadAllowChanges() const;
};

// src: PC_PDB_2019 0x140109fb0
bool BGSSaveLoadGame::GetThreadAllowChanges() const {
    const bool allowed = (BGSSaveLoadGame_iThreadSpecificFlags & kDisallowChanges) == 0;
    return allowed;
}
}   // namespace ns_BGSSaveLoadGame_GetThreadAllowChanges

// @f4 0x140109fe0
namespace ns_BSShaderManager_GetTimer {
extern "C" float BSShaderManager_St_fTimerValues_0[];

float BSShaderManager_GetTimer(int32_t index)
{
    float val = BSShaderManager_St_fTimerValues_0[index];
    return val;
}
}   // namespace ns_BSShaderManager_GetTimer

// @f4 0x140109ff0
namespace ns_TESObjectCELL_GetTransitionCell {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char TESObjectCELL_GetTransitionCell(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 4);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_TESObjectCELL_GetTransitionCell

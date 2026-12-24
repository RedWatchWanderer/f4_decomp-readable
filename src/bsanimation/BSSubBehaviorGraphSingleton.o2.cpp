// Functions of bsanimation/BSSubBehaviorGraphSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <Windows.h>
#include "BSTArray.h"

// @f4 0x141715020
namespace ns_BSTObjectArena_Add_NiPointer_BSSubBehaviorGraphSingletonData {
struct RefObject {
    char pad[0x30];
    volatile long refCount;
};

struct RefArray {
    char pad[0x30];
    uint32_t count;
};

RefObject** BSTObjectArena_Reserve_BSSubBehaviorGraphSingleton(RefArray* array);

uint32_t BSTObjectArena_Add_NiPointer_BSSubBehaviorGraphSingletonData(RefArray* array, RefObject** source)
{
    RefObject** slot = BSTObjectArena_Reserve_BSSubBehaviorGraphSingleton(array);
    if (slot) {
        *slot = *source;
        RefObject* object = *source;
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        *slot = object;
    }
    return array->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_NiPointer_BSSubBehaviorGraphSingletonData

// @f4 0x141715060
namespace ns_CleanupQueue_Add_NiPointer_BSSubBehaviorGraphSingletonData {
// CleanupQueue_Add_NiPointer_BSSubBehaviorGraphSingletonData: 69 bytes. Saves the thread-local memory context tag, sets it
// to 0x73 for the duration of one call, then restores it.

void QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_Push(void* object, void* argument);
extern __declspec(thread) int etMemContextS_2;

void CleanupQueue_Add_NiPointer_BSSubBehaviorGraphSingletonData(char* object, void* argument)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x73;
    QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_Push(object + 0x80, argument);
    etMemContextS_2 = previous;
}
}   // namespace ns_CleanupQueue_Add_NiPointer_BSSubBehaviorGraphSingletonData

// @f4 0x1417150b0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_NiPointer_BSSubBehaviorGraphSingletonData {
struct LockFreeQueue {
    void* items[0x80];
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

    void BSTLocklessQueue_PtrMultiProdCons_Add_NiPointer_BSSubBehaviorGraphSingletonData(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_Add_NiPointer_BSSubBehaviorGraphSingletonData(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7f] = item;
    long tail = writeTail;
    if (items[tail & 0x7f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7f]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_NiPointer_BSSubBehaviorGraphSingletonData

// @f4 0x141715170
namespace ns_BSTArray_unsigned_char_BSTArrayHeapAllocator_AddUninitialized {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_unsigned_char_BSTArrayHeapAllocator_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_unsigned_char_BSTArrayHeapAllocator_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 1);
}
}   // namespace ns_BSTArray_unsigned_char_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1417151b0
namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_NiPointer_BSSubBehaviorGraphSingletonData {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next_BSSubBehaviorGraphSingleton(void* self);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_NiPointer_BSSubBehaviorGraphSingletonData(void* self, void* item);

struct RefCounted {
    uint8_t unk00[0x30];
    volatile long refCount;
};

struct Cls {
    uint8_t unk00[0x200];
    uint8_t unk200[0x600];
};

extern "C" bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_NiPointer_BSSubBehaviorGraphSingletonData(Cls* self, void** value)
{
    void* item = BSTLocklessQueue_PtrMultiProdCons_Next_BSSubBehaviorGraphSingleton(reinterpret_cast<uint8_t*>(self) + 0x800);
    if (item == nullptr) {
        return false;
    }
    void* old = *reinterpret_cast<void**>(item);
    void* nw = *value;
    if (old != nw) {
        if (nw != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(nw)->refCount);
        }
        *reinterpret_cast<void**>(item) = nw;
        if (old != nullptr) {
            long v = _InterlockedExchangeAdd(&reinterpret_cast<RefCounted*>(old)->refCount, -1) - 1;
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(old);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(old, 1);
            }
        }
    }
    BSTLocklessQueue_PtrMultiProdCons_Add_NiPointer_BSSubBehaviorGraphSingletonData(reinterpret_cast<uint8_t*>(self) + 0x200, item);
    return true;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_NiPointer_BSSubBehaviorGraphSingletonData

// @f4 0x141715250
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSSubBehaviorGraphSingleton {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSSubBehaviorGraphSingleton(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSSubBehaviorGraphSingleton

// @f4 0x1417152a0
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSSubBehaviorGraphSingleton_2 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSSubBehaviorGraphSingleton_2(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSSubBehaviorGraphSingleton_2

// @f4 0x141715370
namespace ns_BSSubBehaviorGraphSingletonData_Cancel {
extern void* pIOManager_2;

void IOManager_CancelTask(void* manager, void* item, void* extra);

struct Object {
    char unk000[0x158];
    void* item;      // 158
    char unk160[0x43];
    bool disabled;   // 1a3
};

// src: reasoned; IOManager_CancelTask on the global manager with the +0x158 item unless disabled. Name unknown.
void BSSubBehaviorGraphSingletonData_Cancel(const Object* object)
{
    if (!object->disabled) {
        IOManager_CancelTask(pIOManager_2, object->item, 0);
    }
}
}   // namespace ns_BSSubBehaviorGraphSingletonData_Cancel

// @f4 0x1417153a0
namespace ns_BSSubBehaviorGraphSingletonData_CancelSingletonDataTask {
extern void* pIOManager_2;
void IOManager_CancelTask(void*, void*, int);

void BSSubBehaviorGraphSingletonData_CancelSingletonDataTask(void* apArg1)
{
    IOManager_CancelTask(pIOManager_2, apArg1, 0);
}
}   // namespace ns_BSSubBehaviorGraphSingletonData_CancelSingletonDataTask

// @f4 0x1417153c0
namespace ns_CleanupQueue_CleanNextItem_BSSubBehaviorGraphSingleton {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

struct Object2
{
    virtual void* unk0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};

struct Holder
{
    Object2* ptr;

    void Release()
    {
        if (ptr != 0)
        {
            long count0 = _InterlockedDecrement((long*)&ptr->m30);
            if (count0 == 0)
                ptr->unk0(1);
        }
    }
};


unsigned char QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_Pop(void*, void*);

int CleanupQueue_CleanNextItem_BSSubBehaviorGraphSingleton(Object* apArg1)
{
    Holder tmp;
    tmp.ptr = 0;
    unsigned char result = QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_Pop(&apArg1->m80, &tmp);
    tmp.Release();
    return result;
}
}   // namespace ns_CleanupQueue_CleanNextItem_BSSubBehaviorGraphSingleton

// @f4 0x1417154a0
namespace ns_BSTObjectArena_Clear_BSSubBehaviorGraphSingleton {
struct RefObj {
    virtual void DeleteObj(int freeMem);
    uint64_t headerFields[5];
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteObj(1);
        }
        return remaining;
    }
};
struct QueueElem {
    RefObj* ptr;
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage {
    QueueElem items[256];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue(PagedQueue* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSSubBehaviorGraphSingleton

// @f4 0x1417155f0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BSSubBehaviorGraphSingleton {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_Clear_BSSubBehaviorGraphSingleton(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BSSubBehaviorGraphSingleton

// @f4 0x141715630
namespace ns_BSTObjectArena_ClearFront_BSSubBehaviorGraphSingleton {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

// One page of the queue: 256 pointers, then the link to the next page.
struct PointerQueuePageEB30
{
	NiPointer<RefObjectCountAt30> m_items[256];  // 000
	PointerQueuePageEB30*  m_next;        // 800
};

struct PointerQueueEB30;

void BSTObjectArena_RemoveHeadPage_BSSubBehaviorGraphSingleton(PointerQueueEB30* a_queue, bool a_arg);

// A queue of reference-counted pointers kept in pages; BSTObjectArena_ClearFront_BSSubBehaviorGraphSingleton drops the front entry.
struct PointerQueueEB30
{
	PointerQueuePageEB30*   m_frontPage;  // 00
	void*                   unk08;        // 08
	void*                   unk10;        // 10
	void*                   unk18;        // 18
	void*                   unk20;        // 20
	NiPointer<RefObjectCountAt30>* m_front;      // 28
	int                     m_count;      // 30

	void BSTObjectArena_ClearFront_BSSubBehaviorGraphSingleton(bool a_arg);
};

void PointerQueueEB30::BSTObjectArena_ClearFront_BSSubBehaviorGraphSingleton(bool a_arg)
{
	m_front->Release();
	++m_front;
	if (m_front >= m_frontPage->m_items + 256) {
		BSTObjectArena_RemoveHeadPage_BSSubBehaviorGraphSingleton(this, a_arg);
	}
	--m_count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSSubBehaviorGraphSingleton

// @f4 0x141715710
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSSubBehaviorGraphSingleton {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSSubBehaviorGraphSingleton(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSSubBehaviorGraphSingleton

// @f4 0x141715750
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSSubBehaviorGraphSingleton_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSSubBehaviorGraphSingleton_2(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSSubBehaviorGraphSingleton_2

// @f4 0x1417157a0
namespace ns_BSTSingletonSDMOpStaticBuffer_BSSubBehaviorGraphSingleton_Destroy {
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

template <class T>
class BSTArray_1417157a0 : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~BSTArray_1417157a0() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Member_BSTScatterTableBase_dtor_BSSubBehaviorGraphSingleton
{
public:
    ~Member_BSTScatterTableBase_dtor_BSSubBehaviorGraphSingleton() throw();
    char pad[0x28];
};

class Holder
{
public:
    void BSTSingletonSDMOpStaticBuffer_BSSubBehaviorGraphSingleton_Destroy();

    char pad00[0x10];
    Member_BSTScatterTableBase_dtor_BSSubBehaviorGraphSingleton member;            // 0x10
    BSTArray_1417157a0<void*> entries;      // 0x38
};

extern Holder* BSTSingletonSDMBase_pinstanceS_328;

void Holder::BSTSingletonSDMOpStaticBuffer_BSSubBehaviorGraphSingleton_Destroy()
{
    this->Holder::~Holder();
    BSTSingletonSDMBase_pinstanceS_328 = 0;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BSSubBehaviorGraphSingleton_Destroy

// @f4 0x141715830
namespace ns_BSTScatterTableKernel_DestructEntry_BSSubBehaviorGraphSingleton {
class BSFixedString;
void BSFixedString_dtor(BSFixedString* str) throw();

class BSFixedString
{
public:
    ~BSFixedString() throw() { BSFixedString_dtor(this); }

    const char* data;  // 00
};

// Reference counts share one word: the low half counts references, the high half must be non-zero to count.
class SharedBlock
{
public:
    virtual void Unk00() = 0;
    virtual void Unk08() = 0;
    virtual void Unk10() = 0;
    virtual void DeleteThis() throw() = 0;

    union {
        long counts;  // 08
        struct {
            uint16_t references;  // 08
            uint16_t holders;     // 0A
        };
    };
};

class SharedRef
{
public:
    ~SharedRef() throw()
    {
        SharedBlock* shared = block;
        if (shared && shared->holders != 0) {
            long old;
            long now;
            do {
                old = shared->counts;
                now = ((old - 1) ^ old) & 0xffff ^ old;
            } while (_InterlockedCompareExchange(&shared->counts, now, old) != old);
            if (static_cast<uint16_t>(now) == 0)
                shared->DeleteThis();
        }
    }

    SharedBlock* block;  // 00
};

class NamedSharedEntry
{
public:
    ~NamedSharedEntry() throw();

    BSFixedString name;          // 00
    SharedRef shared;   // 08
    void* cached;                // 10
};

// src: reasoned name (destructor: clears the cached pointer, releases the shared block, then the name)
NamedSharedEntry::~NamedSharedEntry() throw()
{
    cached = 0;
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_BSSubBehaviorGraphSingleton

// @f4 0x141715890
namespace ns_QueuedSubBehaviorHandles_DoClearHandles {
// Does nothing (an empty override or callback).
void QueuedSubBehaviorHandles_DoClearHandles()
{
}
}   // namespace ns_QueuedSubBehaviorHandles_DoClearHandles

// @f4 0x1417158a0
namespace ns_QueuedSubBehaviorHandles_DoOnCanceled {
// DoOnCanceled: QueuedSubBehaviorHandles, virtual function slot 13: drops the held behaviour
// graph reference.

struct BehaviorGraphRef
{
    virtual void DeleteThis(unsigned int a_flags);

    unsigned char pad08[0x28];
    long refCount;
};

struct QueuedSubBehaviorHandles
{
    void DoOnCanceled();

    unsigned char pad00[0xe0];
    BehaviorGraphRef* graph;
};

void QueuedSubBehaviorHandles::DoOnCanceled()
{
    BehaviorGraphRef* held = graph;
    if (held) {
        graph = 0;
        if (_InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis(1);
        }
    }
}
}   // namespace ns_QueuedSubBehaviorHandles_DoOnCanceled

// @f4 0x1417158d0
namespace ns_BSTHashMapBase_End_BSSubBehaviorGraphSingleton {
void** BSTHashMapBase_End_BSSubBehaviorGraphSingleton(char* apThis, void** apOut)
{
	char* pBase = *reinterpret_cast<char**>(apThis + 0x28);
	if (pBase)
	{
		char* pEnd = pBase + *reinterpret_cast<unsigned int*>(apThis + 0xc) * 24ull;
		apOut[0] = pEnd;
		apOut[1] = pEnd;
		return apOut;
	}
	apOut[0] = 0;
	apOut[1] = 0;
	return apOut;
}
}   // namespace ns_BSTHashMapBase_End_BSSubBehaviorGraphSingleton

// @f4 0x141715900
namespace ns_BSTScatterTableBase_EndImpl_BSSubBehaviorGraphSingleton {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* BSTScatterTableBase_EndImpl_BSSubBehaviorGraphSingleton(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;


        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);

        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace ns_BSTScatterTableBase_EndImpl_BSSubBehaviorGraphSingleton

// @f4 0x141715930
namespace ns_BSSubBehaviorGraphSingletonData_Finish {
class BSSubBehaviorGraphSingletonData;

void BSSubBehaviorGraphSingletonData_Finish(BSSubBehaviorGraphSingletonData*)
{
}
}   // namespace ns_BSSubBehaviorGraphSingletonData_Finish

// @f4 0x141715940
namespace ns_BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask_Finish {
class BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask;

void BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask_Finish(BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask*)
{
}
}   // namespace ns_BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask_Finish

// @f4 0x141715950
namespace ns_BSTLocklessQueue_ObjQueueBase_FreeObject_NiPointer_BSSubBehaviorGraphSingletonData {
struct Object;

struct Object
{
    uint8_t pad0[0x800];
    unsigned char m800; // +0x800
};

void BSTLocklessQueue_PtrMultiProdCons_Add_NiPointer_BSSubBehaviorGraphSingletonData(void*);

void BSTLocklessQueue_ObjQueueBase_FreeObject_NiPointer_BSSubBehaviorGraphSingletonData(Object* apArg1)
{
    BSTLocklessQueue_PtrMultiProdCons_Add_NiPointer_BSSubBehaviorGraphSingletonData(&apArg1->m800);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_FreeObject_NiPointer_BSSubBehaviorGraphSingletonData

// @f4 0x141715960
namespace ns_BSTHashMapBase_GetAt_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingletonData {
struct HashTable;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_BSSubBehaviorGraphSingleton(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, key, 0);
        return BSTScatterTableKernel_GetAt_BSSubBehaviorGraphSingleton(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingletonData(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace ns_BSTHashMapBase_GetAt_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingletonData

// @f4 0x1417159c0
namespace ns_BSTHashMapBase_GetAt_BSSubBehaviorGraphSingleton {
extern "C" void BSFixedString_operator_assign_BSFixedString(void* self, void* ptr);
extern "C" void BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton(void* self, void* ptr);

extern "C" void BSTHashMapBase_GetAt_BSSubBehaviorGraphSingleton(void* self, void** ptrPtr, void* r8, void* r9)
{
    void* ptr = *ptrPtr;
    if (ptr != nullptr) {
        BSFixedString_operator_assign_BSFixedString(r8, ptr);
        BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton(r9, reinterpret_cast<uint8_t*>(*ptrPtr) + 8);
    }
}
}   // namespace ns_BSTHashMapBase_GetAt_BSSubBehaviorGraphSingleton

// @f4 0x141715a00
namespace ns_BSTScatterTableKernel_GetAt_BSSubBehaviorGraphSingleton_2 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSSubBehaviorGraphSingleton_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSSubBehaviorGraphSingleton_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSSubBehaviorGraphSingleton_2

// @f4 0x141715a60
namespace ns_BSTScatterTableBase_GetAtImpl_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingletonData {
// BSTScatterTableBase_GetAtImpl_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingletonData: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BSSubBehaviorGraphSingleton(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingletonData(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingletonData(void* const& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_BSSubBehaviorGraphSingleton(t->entries, hash, a_key, a_value);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingletonData

// @f4 0x141715ac0
namespace ns_BSTScatterTableBase_GetAtImpl_BSSubBehaviorGraphSingleton {
extern "C" void BSFixedString_operator_assign_BSFixedString(void* self, void* ptr);
extern "C" void BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton(void* self, void* ptr);

extern "C" void BSTScatterTableBase_GetAtImpl_BSSubBehaviorGraphSingleton(void* self, void** ptrPtr, void* r8, void* r9)
{
    void* ptr = *ptrPtr;
    if (ptr != nullptr) {
        BSFixedString_operator_assign_BSFixedString(r8, ptr);
        BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton(r9, reinterpret_cast<uint8_t*>(*ptrPtr) + 8);
    }
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSSubBehaviorGraphSingleton

// @f4 0x141715b10
namespace ns_CleanupQueue_GetName_BSSubBehaviorGraphSingleton {
// Returns the string "DeferredDeleter:BSSubBehaviorGraphSingletonData".  src: STRING "DeferredDeleter:BSSubBehaviorGraphSingletonData"
const char* GetDeferredDeleterBSSubBehaviorGraphSingletonDataName()
{
    return "DeferredDeleter:BSSubBehaviorGraphSingletonData";
}
}   // namespace ns_CleanupQueue_GetName_BSSubBehaviorGraphSingleton

// @f4 0x141715b20
namespace ns_BSTScatterTableKernel_GetNewEntry_BSSubBehaviorGraphSingleton {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_BSSubBehaviorGraphSingleton(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_BSSubBehaviorGraphSingleton(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSSubBehaviorGraphSingleton

// @f4 0x141715b80
namespace ns_BSTScatterTableKernel_GetNewEntry_BSSubBehaviorGraphSingleton_2 {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers,BSTSmartPointerHavokRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerHkbAnimationBindingWithTriggersBSTSmartPointerHavokRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerHkbAnimationBindingWithTriggersBSTSmartPointerHavokRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<hkbAnimationBindingWithTriggers,BSTSmartPointerHavokRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerHkbAnimationBindingWithTriggersBSTSmartPointerHavokRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerHkbAnimationBindingWithTriggersBSTSmartPointerHavokRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerHkbAnimationBindingWithTriggersBSTSmartPointerHavokRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerHkbAnimationBindingWithTriggersBSTSmartPointerHavokRefCountEntry* BSFixedStringBSTSmartPointerHkbAnimationBindingWithTriggersBSTSmartPointerHavokRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerHkbAnimationBindingWithTriggersBSTSmartPointerHavokRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerHkbAnimationBindingWithTriggersBSTSmartPointerHavokRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSSubBehaviorGraphSingleton_2

// @f4 0x141715c20
namespace ns_CleanupQueue_HasItems_BSSubBehaviorGraphSingleton {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    bool CleanupQueue_HasItems_BSSubBehaviorGraphSingleton() const;
};

// Whether anything is queued between head and tail, or the buffer is live.
bool Owner::CleanupQueue_HasItems_BSSubBehaviorGraphSingleton() const
{
    int h = head;
    int t = tail;
    int n = ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                       : (h & 0x7f) - (t & 0x7f) + 0x80);
    bool any = n > 0;
    if (!any)
        any = base != 0;
    if (any)
        return true;
    return false;
}
}   // namespace ns_CleanupQueue_HasItems_BSSubBehaviorGraphSingleton

// @f4 0x141715c60
namespace ns_DoNothingProcessPolicy_HasItems {
// Always false (a trivial override).
bool DoNothingProcessPolicy_HasItems()
{
    return false;
}
}   // namespace ns_DoNothingProcessPolicy_HasItems

// @f4 0x141715c70
namespace ns_QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_HasItems {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries128WithPendingAtE38(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    const int count = (to & 127) >= (from & 127) ? ((to & 127) - (from & 127)) : ((to & 127) - (from & 127) + 128);
    bool present = count > 0;
    if (!present) {
        present = fields[910] != 0;
    }
    return present;
}
}   // namespace ns_QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_HasItems

// @f4 0x141715cb0
namespace ns_BSTScatterTableDefaultHashPolicy_SubgraphHandle_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_SubgraphHandle_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&handle, *key, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_SubgraphHandle_Hash

// @f4 0x141715d40
namespace ns_BSTSingletonSDM_InitSDM_BSSubBehaviorGraphSingleton {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_208[];
extern void* BSTSingletonSDMBase_pinstanceS_331;
void* CleanupQueue_ctor_BSSubBehaviorGraphSingleton(void*);

void BSTSingletonSDM_InitSDM_BSSubBehaviorGraphSingleton()
{
    if (BSTSingletonSDMBase_pinstanceS_331 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_331 = CleanupQueue_ctor_BSSubBehaviorGraphSingleton(BSTSingletonSDMOpStaticBuffer_cBuffer_208);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSSubBehaviorGraphSingleton

// @f4 0x141715d70
namespace ns_BSTSingletonSDM_InitSDM_BSSubBehaviorGraphSingleton_2 {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_207[];
extern void* BSTSingletonSDMBase_pinstanceS_328;
void* BSSubBehaviorGraphSingleton_ctor(void*);

void BSTSingletonSDM_InitSDM_BSSubBehaviorGraphSingleton_2()
{
    if (BSTSingletonSDMBase_pinstanceS_328 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_328 = BSSubBehaviorGraphSingleton_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_207);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSSubBehaviorGraphSingleton_2

// @f4 0x141715da0
namespace ns_BSTSingletonSDMBase_InitSDM_BSSubBehaviorGraphSingleton {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_208[];
extern void* BSTSingletonSDMBase_pinstanceS_331;
void* CleanupQueue_ctor_BSSubBehaviorGraphSingleton(void*);

void BSTSingletonSDMBase_InitSDM_BSSubBehaviorGraphSingleton()
{
    if (BSTSingletonSDMBase_pinstanceS_331 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_331 = CleanupQueue_ctor_BSSubBehaviorGraphSingleton(BSTSingletonSDMOpStaticBuffer_cBuffer_208);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSSubBehaviorGraphSingleton

// @f4 0x141715dd0
namespace ns_BSTSingletonSDMBase_InitSDM_BSSubBehaviorGraphSingleton_2 {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_207[];
extern void* BSTSingletonSDMBase_pinstanceS_328;
void* BSSubBehaviorGraphSingleton_ctor(void*);

void BSTSingletonSDMBase_InitSDM_BSSubBehaviorGraphSingleton_2()
{
    if (BSTSingletonSDMBase_pinstanceS_328 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_328 = BSSubBehaviorGraphSingleton_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_207);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSSubBehaviorGraphSingleton_2

// @f4 0x141715e00
namespace ns_BSTArray_unsigned_char_BSTArrayHeapAllocator_InitialReserve {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_unsigned_char_BSTArrayHeapAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_unsigned_char_BSTArrayHeapAllocator_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 1);
}
}   // namespace ns_BSTArray_unsigned_char_BSTArrayHeapAllocator_InitialReserve

// @f4 0x141715e80
namespace ns_CleanupQueue_ItemCount_BSSubBehaviorGraphSingleton {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int CleanupQueue_ItemCount_BSSubBehaviorGraphSingleton() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::CleanupQueue_ItemCount_BSSubBehaviorGraphSingleton() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace ns_CleanupQueue_ItemCount_BSSubBehaviorGraphSingleton

// @f4 0x141715eb0
namespace ns_DoNothingProcessPolicy_ItemCount {
// src: reasoned; a stub that reports no value.
int DoNothingProcessPolicy_ItemCount()
{
    return 0;
}
}   // namespace ns_DoNothingProcessPolicy_ItemCount

// @f4 0x141715ec0
namespace ns_QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_ItemCount {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x600];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_ItemCount() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_ItemCount() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace ns_QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_ItemCount

// @f4 0x141715ef0
namespace ns_BSTSingletonSDM_KillSDM_BSSubBehaviorGraphSingleton {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_331;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM_BSSubBehaviorGraphSingleton() {
    if (BSTSingletonSDMBase_pinstanceS_331) {
        BSTSingletonSDMBase_pinstanceS_331->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_331 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSSubBehaviorGraphSingleton

// @f4 0x141715f80
namespace ns_BSTSingletonSDMBase_KillSDM_BSSubBehaviorGraphSingleton {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_331;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDMBase_KillSDM_BSSubBehaviorGraphSingleton() {
    if (BSTSingletonSDMBase_pinstanceS_331) {
        BSTSingletonSDMBase_pinstanceS_331->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_331 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSSubBehaviorGraphSingleton

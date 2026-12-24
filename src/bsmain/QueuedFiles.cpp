// Functions of bsmain/QueuedFiles in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <atomic>
#include <xmmintrin.h>
#include <DirectXMath.h>
#include <emmintrin.h>

// @f4 0x141ca8080
namespace ns_QueuedFile_AddChild {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50;
};

struct Object2
{
    int m0;
    uint8_t pad4[0x4];
    unsigned int m8;
    uint8_t padc[0x2c];
    unsigned char m38;
};

struct Object3
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int m30;
};

struct Object4
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
Object2* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTArrayBase_ctor(void*);
void BSTArray_NiPointer_QueuedFile_BSTSmallArrayHeapAllocator_40_Add(void*, void*);

void QueuedFile_AddChild(Object* apArg1, Object3* apArg2)
{
    void* tmp;
    if (apArg1->m50 == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        Object2* result2 = (Object2*)(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x40, 0, 0));
        Object2* value5;
        if (result2 != 0)
        {
            result2->m0 = 0;
            (&result2->m8)[0] = 0x80000000;
            BSTArrayBase_ctor(&result2->m38);
            value5 = result2;
        }
        else
        {
            value5 = 0;
        }
        apArg1->m50 = (Object4*)value5;
    }
    tmp = apArg2;
    if (apArg2 != 0)
    {
        _InterlockedIncrement((long*)&apArg2->m30);
        BSTArray_NiPointer_QueuedFile_BSTSmallArrayHeapAllocator_40_Add(&apArg1->m50->m8, &tmp);
        if (_InterlockedDecrement((long*)&apArg2->m30) == 0)
        {
            apArg2->vf0(1);
        }
    }
}
}   // namespace ns_QueuedFile_AddChild

// @f4 0x141ca8140
namespace ns_QueuedFile_BeginQueuing {
// An object with a 32-bit lock word at +0x58.
struct LockWord
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	volatile long m_lock;  // 58

	long QueuedFile_BeginQueuing();
};

// Sets the lock word from 0 to 1 atomically; returns the value it held.
long LockWord::QueuedFile_BeginQueuing()
{
	return _InterlockedCompareExchange(&m_lock, 1, 0);
}
}   // namespace ns_QueuedFile_BeginQueuing

// @f4 0x141ca8160
namespace ns_QueuedFile_NotifyChildFinished {
struct Counter {
    volatile long count;  // 00
};

struct Object {
    char unk00[0x50];
    Counter* counter;  // 50
};

void QueuedFile_CheckFinished(Object* object);

// src: reasoned; counts one more job, then QueuedFile_CheckFinished. Name unknown.
void QueuedFile_NotifyChildFinished(Object* object)
{
    _InterlockedIncrement(&object->counter->count);
    QueuedFile_CheckFinished(object);
}
}   // namespace ns_QueuedFile_NotifyChildFinished

// @f4 0x141ca8180
namespace ns_QueuedFile_GetChildCountFinished {
struct Counter {
    unsigned int count;  // 00
};

struct Object {
    char unk00[0x50];
    Counter* counter;  // 50
};

// src: reasoned; the counter value, or 0 without a counter. Name unknown.
unsigned int QueuedFile_GetChildCountFinished(const Object* object)
{
    Counter* counter = object->counter;
    if (counter) {
        return counter->count;
    }
    return 0;
}
}   // namespace ns_QueuedFile_GetChildCountFinished

// @f4 0x141ca81a0
namespace ns_QueuedFile_DoOnQueueMe {
class AddCellGrassTask;

void QueuedFile_DoOnQueueMe(AddCellGrassTask*)
{
}
}   // namespace ns_QueuedFile_DoOnQueueMe

// @f4 0x141ca81b0
namespace ns_QueuedFile_DoOnChildrenFinished {
class AddCellGrassTask;

void QueuedFile_DoOnChildrenFinished(AddCellGrassTask*)
{
}
}   // namespace ns_QueuedFile_DoOnChildrenFinished

// @f4 0x141ca81c0
namespace ns_QueuedFile_DoOnTaskFinished {
class AddCellGrassTask;

void QueuedFile_DoOnTaskFinished(AddCellGrassTask*)
{
}
}   // namespace ns_QueuedFile_DoOnTaskFinished

// @f4 0x141ca81d0
namespace ns_QueuedNamedFile_dtor {
uint64_t BSFixedString_dtor(uint64_t);
uint64_t QueuedFile_dtor(uint64_t);

extern unsigned char QueuedNamedFile_vftable[];

uint64_t QueuedNamedFile_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x60) - 0x60) = reinterpret_cast<uintptr_t>(QueuedNamedFile_vftable);
    BSFixedString_dtor((arg1 + 0x60));
    return QueuedFile_dtor(arg1);
}
}   // namespace ns_QueuedNamedFile_dtor

// @f4 0x141ca8220
namespace ns_QueuedNamedFile_GetDescription {
// QueuedNamedFile, virtual function slot 1.  src: RTTI
class QueuedNamedFile {
public:
    bool GetName(char* aDest, uint32_t aBufferSize);
};

extern "C" const char* BSFixedString_QString(void* aObj);

bool QueuedNamedFile::GetName(char* aDest, uint32_t aBufferSize)
{
    bool named = true;
    const char* name = BSFixedString_QString((char*)this + 0x60);
    if (!name) {
        name = "Unnamed QueuedNamedFile";
        named = false;
    }
    strncpy_s(aDest, (size_t)aBufferSize + 1, name, aBufferSize);
    return named;
}
}   // namespace ns_QueuedNamedFile_GetDescription

// @f4 0x141ca82d0
namespace ns_BSTArray_NiPointer_QueuedFile_BSTSmallArrayHeapAllocator_40_ctor {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint32_t unk_field_6;
};

TargetObject* BSTArray_NiPointer_QueuedFile_BSTSmallArrayHeapAllocator_40_ctor(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    BSTArrayBase_ctor((uint8_t*)self + 0x30);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_QueuedFile_BSTSmallArrayHeapAllocator_40_ctor

// @f4 0x141ca8300
namespace ns_BSTSmallArray_NiPointer_QueuedFile_5_ctor {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint32_t unk_field_6;
};

TargetObject* BSTSmallArray_NiPointer_QueuedFile_5_ctor(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    BSTArrayBase_ctor((uint8_t*)self + 0x30);
    return self;
}
}   // namespace ns_BSTSmallArray_NiPointer_QueuedFile_5_ctor

// @f4 0x141ca8330
namespace ns_QueuedChildren_ctor {
void BSTArrayBase_ctor(uint32_t* count);

struct InlineArray
{
    uint32_t capacityAndFlags;
    union
    {
        void* allocation;
        uint8_t inlineEntries[40];
    };
    uint32_t count;

    InlineArray() : capacityAndFlags(0x80000000u)
    {
        BSTArrayBase_ctor(&count);
    }
};

struct ArrayOwner
{
    uint32_t state;
    InlineArray array;

    ArrayOwner() : state(0) {}
    ArrayOwner* QueuedChildren_ctor();
};

ArrayOwner* ArrayOwner::QueuedChildren_ctor()
{
    this->ArrayOwner::ArrayOwner();
    return this;
}
}   // namespace ns_QueuedChildren_ctor

// @f4 0x141ca8360
namespace ns_BSTArray_NiPointer_QueuedFile_BSTSmallArrayHeapAllocator_40_dtor {
// src: PC_PDB_2019 0x141ca8360
// BSTArray<NiPointer<QueuedFile>, BSTSmallArrayHeapAllocator<40> >::~BSTArray() (BSMain/QueuedFiles.cpp): releases
// the queued files, frees the storage and the BSTArrayBase part.

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

// src: PC_PDB_2019 (QueuedFile, reduced: reference count at +0x30)
class QueuedFile
{
public:
    virtual ~QueuedFile();

    char unk08[0x30 - 0x08];
    volatile long uiRefCount;   // 30
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object) {
            long count = _InterlockedDecrement(&object->uiRefCount);
            if (count == 0)
                delete object;
        }
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template class BSTArray<NiPointer<QueuedFile>, BSTSmallArrayHeapAllocator<40> >;
}   // namespace ns_BSTArray_NiPointer_QueuedFile_BSTSmallArrayHeapAllocator_40_dtor

// @f4 0x141ca8410
namespace ns_QueuedChildren_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTArray_NiPointer_QueuedFile_BSTSmallArrayHeapAllocator_40_dtor(void*, int);

void* QueuedChildren_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTArray_NiPointer_QueuedFile_BSTSmallArrayHeapAllocator_40_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_QueuedChildren_scalar_deleting_dtor

// @f4 0x141ca8470
namespace ns_QueuedFile_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void QueuedFile_dtor(void*, int);

void* QueuedFile_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    QueuedFile_dtor(apArg1, apArg2);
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
}   // namespace ns_QueuedFile_scalar_deleting_dtor

// @f4 0x141ca84d0
namespace ns_QueuedNamedFile_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t QueuedNamedFile_vftable[];
void BSFixedString_dtor(void* ptr);
void QueuedFile_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* QueuedNamedFile_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = QueuedNamedFile_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 96);
    QueuedFile_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_QueuedNamedFile_scalar_deleting_dtor

// @f4 0x141ca8540
namespace ns_BSTArray_NiPointer_QueuedFile_BSTSmallArrayHeapAllocator_40_Add {
extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_40_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);

struct Functor {
    void* m_o0;
    void* m_o8;
};

uint32_t BSTArray_NiPointer_QueuedFile_BSTSmallArrayHeapAllocator_40_Add(void* pThis, void** a2) {
    Functor functor;
    functor.m_o0 = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_40_vftable;
    functor.m_o8 = pThis;
    uint32_t cap = *(uint32_t*)pThis & 0x7FFFFFFFU;
    uint32_t idx = BSTArrayBase_AddUninitialized((char*)pThis + 0x30, &functor, cap, 8);
    if (idx != 0xFFFFFFFFU) {
        void** arr = (*(uint32_t*)pThis & 0x80000000U) ? (void**)((char*)pThis + 8) : *(void***)((char*)pThis + 8);
        void** slot = &arr[idx];
        if (slot) {
            *slot = *a2;
            void* obj = *a2;
            if (obj) {
                _InterlockedIncrement((long*)((char*)obj + 0x30));
            }
            *slot = obj;
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_NiPointer_QueuedFile_BSTSmallArrayHeapAllocator_40_Add

// @f4 0x141ca85d0
namespace ns_QueuedChildren_Add {
extern "C" void BSTArray_NiPointer_QueuedFile_BSTSmallArrayHeapAllocator_40_Add(void* self);

struct RefCounted {
    virtual void Release(uint32_t flags);
    uint8_t unk08[0x28];
    volatile long refCount;
};

extern "C" void QueuedChildren_Add(void* self, RefCounted** slot)
{
    if (*slot != nullptr) {
        BSTArray_NiPointer_QueuedFile_BSTSmallArrayHeapAllocator_40_Add(reinterpret_cast<uint8_t*>(self) + 8);
    }
    RefCounted* obj = *slot;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            obj->Release(1);
        }
    }
}
}   // namespace ns_QueuedChildren_Add

// @f4 0x141ca8620
namespace ns_BSTArray_AddUninitialized_QueuedFiles {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x28>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_QueuedFiles();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_QueuedFiles()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x28> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_AddUninitialized_QueuedFiles

// @f4 0x141ca8660
namespace ns_BSTArray_NiPointer_QueuedFile_BSTSmallArrayHeapAllocator_40_Clear {
// src: PC_PDB_2019 0x141ca8660
// void BSTArray<NiPointer<QueuedFile>, BSTSmallArrayHeapAllocator<40> >::Clear(bool abFreeMemory)
// (BSMain/QueuedFiles.cpp): releases the queued files and, when asked, frees the storage.

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (QueuedFile, reduced: reference count at +0x30)
class QueuedFile
{
public:
    virtual ~QueuedFile();

    char unk08[0x30 - 0x08];
    volatile long uiRefCount;   // 30
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object) {
            long count = _InterlockedDecrement(&object->uiRefCount);
            if (count == 0)
                delete object;
        }
    }

    T* m_pObject;
};

template void BSTArray<NiPointer<QueuedFile>, BSTSmallArrayHeapAllocator<40> >::Clear(bool abFreeMemory);
}   // namespace ns_BSTArray_NiPointer_QueuedFile_BSTSmallArrayHeapAllocator_40_Clear

// @f4 0x141ca86f0
namespace ns_BSTArray_DestructItems_QueuedFiles {
struct RefCountedObject
{
    virtual void unk00(int flags) = 0;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long refCount;
};

struct RefHandleArray
{
    uint32_t flags;
    RefHandleArray* unk04;
    RefCountedObject** items;
};

void BSTArray_DestructItems_QueuedFiles(RefHandleArray* array, uint32_t startIndex, uint32_t count)
{
    RefHandleArray* storage = (array->flags & 0x80000000) ? (RefHandleArray*)&array->unk04 : array->unk04;
    RefCountedObject** slot = (RefCountedObject**)((char*)storage + 0) + startIndex;
    for (uint32_t i = 0; i < count; ++i)
    {
        RefCountedObject* object = slot[i];
        if (object != 0 && _InterlockedDecrement(&object->refCount) == 0)
            object->unk00(1);
    }
}
}   // namespace ns_BSTArray_DestructItems_QueuedFiles

// @f4 0x141ca87c0
namespace ns_QueuedFile_SetParent {
struct Counted {
    virtual ~Counted();

    uint8_t unk08[0x28];
    volatile long refCount;
};

struct Owner {
    uint8_t unk00[0x48];
    Counted* object;
};

void QueuedFile_AddChild(Counted* object, Owner* owner);

// Replaces the owner's counted object and attaches the new one to the owner.
void QueuedFile_SetParent(Owner* owner, Counted* object)
{
    Counted* old = owner->object;
    if (old != object) {
        if (object)
            _InterlockedIncrement(&object->refCount);
        owner->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    if (owner->object)
        QueuedFile_AddChild(owner->object, owner);
}
}   // namespace ns_QueuedFile_SetParent

// Functions of game/savegame/BGSSaveLoadManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <Windows.h>
#include <intrin.h>
#include <stdarg.h>
#include <stdio.h>
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include "havok_base.h"
#include "NiObject.h"

// @f4 0x140cf9020
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSSaveLoadThread_AsyncRequest {
struct LockFreeQueue {
    void* items[0x10];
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

    void BSTLocklessQueue_PtrMultiProdCons_Add_BGSSaveLoadThread_AsyncRequest(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_Add_BGSSaveLoadThread_AsyncRequest(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0xf) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0xf] = item;
    long tail = writeTail;
    if (items[tail & 0xf]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0xf]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSSaveLoadThread_AsyncRequest

// @f4 0x140cf9100
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSaveLoadManager {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSSaveLoadManager(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSaveLoadManager

// @f4 0x140cf9150
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSaveLoadManager_2 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSSaveLoadManager_2(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSaveLoadManager_2

// @f4 0x140cf91a0
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSaveLoadManager_3 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSSaveLoadManager_3(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSaveLoadManager_3

// @f4 0x140cf9230
namespace ns_BSprintf {
int BSprintf(const char* format, ...)
{
    va_list args;
    va_start(args, format);
    return vprintf(format, args);
}
}   // namespace ns_BSprintf

// @f4 0x140cf92a0
namespace ns_BSTArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator_Clear {
struct BGSSaveLoadFileEntry;  // BGSSaveLoadFileEntry

// BSTArray<BGSSaveLoadFileEntry*, BSTArrayHeapAllocator>
struct BGSSaveLoadFileEntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSSaveLoadFileEntryPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator_Clear

// @f4 0x140cf92d0
namespace ns_BSTArray_NiPointer_bhkCharProxyController_BSScrapArrayAllocator_Clear {
// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// The first base of bhkCharProxyController; it is not identified yet.
class Unknown_Base
{
public:
    virtual ~Unknown_Base();
    uint64_t unk08;
};

// src: PC_PDB_2019 (class name)
class bhkCharProxyController : public Unknown_Base, public NiRefObject
{
};

// The block of a BSTArray taken from a thread's scrap heap.  src: PC_PDB_2019 (class name)
class BSScrapArrayAllocator
{
public:
    void Deallocate();

    uint64_t unk00;
    void* data;
    uint32_t capacity;
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

// Destroys every element, optionally frees the block, and empties the array.
// src: PC_PDB_2019 0x140cf92d0
template <class T, class Allocator>
void BSTArray<T, Allocator>::Clear(bool freeMemory)
{
    T* items = static_cast<T*>(this->data);
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
        if (freeMemory) {
            this->Deallocate();
        }
        size = 0;
    }
}

template void BSTArray<NiPointer<bhkCharProxyController>, BSScrapArrayAllocator>::Clear(bool);
}   // namespace ns_BSTArray_NiPointer_bhkCharProxyController_BSScrapArrayAllocator_Clear

// @f4 0x140cf9350
namespace ns_BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_Clear {
extern "C" void BSScript_MergedBoundScript_dtor(void*);
extern "C" void BSScrapArrayAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
};
struct Arr {
    uint64_t u0;
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_Clear(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSScript_MergedBoundScript_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSScrapArrayAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_Clear

// @f4 0x140cf93e0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BGSSaveLoadManager {
// BSTLocklessQueue_PtrMultiProdCons_Clear_BGSSaveLoadManager: clears the object's 0x80-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_BGSSaveLoadManager();

    uint64_t       table[0x10];  // 0
    Bucket buckets[4];    // 80
};

void Object::BSTLocklessQueue_PtrMultiProdCons_Clear_BGSSaveLoadManager()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BGSSaveLoadManager

// @f4 0x140cf9430
namespace ns_BSTScatterTableKernel_ConstructEntry_BGSSaveLoadManager {
void BSFixedString_ctor_BSFixedString(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableKernel_ConstructEntry_BGSSaveLoadManager(char* arg0, char* arg1, char* arg2, char* arg3)
{
    if (arg0 != 0) {
        uint32_t value1 = *reinterpret_cast<uint32_t*>(arg2);
        *reinterpret_cast<uint32_t*>(arg0) = value1;
        BSFixedString_ctor_BSFixedString((arg0 + 0x8), arg3);
        *reinterpret_cast<char**>((arg0 + 0x10)) = arg1;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BGSSaveLoadManager

// @f4 0x140cf9490
namespace ns_BSTScatterTableKernel_ConstructEntry_BGSSaveLoadManager_2 {
void BSFixedString_ctor_BSFixedString(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableKernel_ConstructEntry_BGSSaveLoadManager_2(char* arg0, char* arg1, char* arg2, char* arg3)
{
    if (arg0 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg2);
        *reinterpret_cast<char**>(arg0) = value1;
        BSFixedString_ctor_BSFixedString((arg0 + 0x8), arg3);
        *reinterpret_cast<char**>((arg0 + 0x10)) = arg1;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BGSSaveLoadManager_2

// @f4 0x140cf9540
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSaveLoadManager {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSSaveLoadManager(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSaveLoadManager

// @f4 0x140cf9580
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSaveLoadManager_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSSaveLoadManager_2(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSaveLoadManager_2

// @f4 0x140cf95c0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSaveLoadManager_3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSSaveLoadManager_3(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSaveLoadManager_3

// @f4 0x140cf9600
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSaveLoadManager_4 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSSaveLoadManager_4(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSaveLoadManager_4

// @f4 0x140cf9640
namespace ns_BSTSingletonSDMOpStaticBuffer_CombatObjectSharedSaveLoadManager_Destroy {
extern uint64_t BSTSingletonSDMBase_pinstanceS_269;
extern __declspec(thread) uint64_t CombatObjectSaveLoadManager_pInstance;
void BSTScatterTableBase_dtor_BGSSaveLoadManager_2(uint64_t);

void BSTSingletonSDMOpStaticBuffer_CombatObjectSharedSaveLoadManager_Destroy(int64_t argument1)

{
  CombatObjectSaveLoadManager_pInstance = 0;
  BSTScatterTableBase_dtor_BGSSaveLoadManager_2((uint64_t)(argument1 + 0x10));
  BSTSingletonSDMBase_pinstanceS_269 = 0;
  return;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_CombatObjectSharedSaveLoadManager_Destroy

// @f4 0x140cf9690
namespace ns_BSTScatterTableKernel_DestructEntry_BGSSaveLoadManager {
extern "C" {
    void BSFixedString_dtor(void* param);
}

struct TargetObject {
    uint64_t unk_field_0x00;
    uint64_t unk_field_0x08;
    uint64_t unk_field_0x10;
};

void BSTScatterTableKernel_DestructEntry_BGSSaveLoadManager(TargetObject* self) {
    self->unk_field_0x10 = 0;
    BSFixedString_dtor((uint8_t*)self + 0x08);
    BSFixedString_dtor(self);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_BGSSaveLoadManager

// @f4 0x140cf9710
namespace ns_BSTArray_DestructItems_BGSSaveLoadManager {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

private:
    volatile long refCount;
};

class NiCollisionObject : public NiObject {};
class bhkNPCollisionObjectBase : public NiCollisionObject {};
class bhkNPCollisionObject : public bhkNPCollisionObjectBase {};
class bhkNPCollisionObjectUnlinked : public bhkNPCollisionObject {};
class bhkCharacterController : public bhkNPCollisionObjectUnlinked {};
class hknpCharacterProxyListener : public hkReferencedObject {};
class bhkCharProxyController : public hknpCharacterProxyListener, public bhkCharacterController {};

template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

private:
    T* object;
};

class ScrapHeap;
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(uint32_t first, uint32_t count);
};

// src: PC_PDB_2019 0x140cf9710
template <class T, class Allocator>
void BSTArray<T, Allocator>::DestructItems(uint32_t first, uint32_t count)
{
    T* item = static_cast<T*>(this->data) + first;
    for (uint32_t i = 0; i < count; ++i, ++item)
        item->~T();
}

template void BSTArray<NiPointer<bhkCharProxyController>, BSScrapArrayAllocator>::DestructItems(uint32_t, uint32_t);
}   // namespace ns_BSTArray_DestructItems_BGSSaveLoadManager

// @f4 0x140cf9760
namespace ns_BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_DestructItems {
// The same machine code as BSTArray<BSScript::Variable,BSScrapArrayAllocator>::DestructItems(uint,uint) (0x14054ea20); the declarations below are named after that copy's types.

// BSScript::Variable (16 bytes)
struct BSScript_Variable {
    // BSScript::Variable::~Variable  // src: modding community (Buffout 4 PDB)
    void BSScript_MergedBoundScript_dtor();

    uint8_t bytes[16];
};
class ScrapHeap;

// BSTArray<BSScript::Variable, BSScrapArrayAllocator>
struct BSScript_VariableArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSScript_VariableArrayScrap::BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_DestructItems(uint32_t start, uint32_t count)
{
    BSScript_Variable* item = &static_cast<BSScript_Variable*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->BSScript_MergedBoundScript_dtor();
        ++item;
    }
}
}   // namespace ns_BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_DestructItems

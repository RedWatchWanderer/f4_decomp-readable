// Functions of bsscript/BSScriptInternalVirtualMachine in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <functional>
#include "BSScrapArray.h"
#include <new>
#include <string.h>
#include <memory>
#include "BSFixedString.h"

// @f4 0x14275a6a0
namespace ns_BSScript_Internal_VirtualMachine_QueuedUnbindRefs_ctor_BSScriptInternalVirtualMachine_2 {
struct Object {
    void* ref;       // 00
    uint32_t value;  // 08
};
void BSScript_Object_IncRef(void* ref);

// Constructs the object from a reference (added through BSScript_Object_IncRef) and a value.
Object* BSScript_Internal_VirtualMachine_QueuedUnbindRefs_ctor_BSScriptInternalVirtualMachine_2(Object* object, void** ref, uint32_t value)
{
    object->ref = *ref;
    if (*ref) {
        BSScript_Object_IncRef(*ref);
    }
    object->value = value;
    return object;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_QueuedUnbindRefs_ctor_BSScriptInternalVirtualMachine_2

// @f4 0x14275a6f0
namespace ns_BSScript_Internal_RawFuncCallQuery_ctor {
extern "C" uint8_t BSScript_Internal_RawFuncCallQuery_vftable[];

void BSFixedString_ctor_BSFixedString(uint64_t destination, uint64_t source);
extern "C" void BSScript_Variable_Assign(uint64_t object, uint64_t value);
extern "C" void BSTArray_BSScript_Variable_BSTArrayHeapAllocator_ctor(uint64_t object, uint64_t value);

struct RefCounted
{
    uint64_t unk00;
    long refCount;
    uint32_t unk0c;
};

struct SubObject
{
    uint64_t unk00;
    uint64_t unk08;
};

struct QueryObject
{
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    RefCounted* source;
    uint64_t unk20;
    SubObject subObject;
    uint64_t unk38;
};

QueryObject* BSScript_Internal_RawFuncCallQuery_ctor(QueryObject* object, uint32_t value,
                                     RefCounted** source, uint64_t name,
                                     uint64_t arg5, uint64_t arg6)
{
    uint32_t* zeroSlot = &object->unk08;
    void** vtableSlot = &object->vtable;
    uint32_t* valueSlot = &object->unk10;
    RefCounted** sourceSlot = &object->source;

    *zeroSlot = 0;
    *vtableSlot = BSScript_Internal_RawFuncCallQuery_vftable;
    *valueSlot = value;
    *sourceSlot = *source;
    RefCounted* ref = *source;
    if (ref != 0)
        _InterlockedIncrement(&ref->refCount);
    BSFixedString_ctor_BSFixedString((uint64_t)&object->unk20, name);
    uint64_t* sub = &object->subObject.unk00;
    *sub = 0;
    *(uint32_t*)sub = 0;
    sub[1] = 0;
    BSScript_Variable_Assign((uint64_t)sub, arg5);
    BSTArray_BSScript_Variable_BSTArrayHeapAllocator_ctor((uint64_t)&object->unk38, arg6);
    return object;
}
}   // namespace ns_BSScript_Internal_RawFuncCallQuery_ctor

// @f4 0x14275a780
namespace ns_BSScript_Internal_ScriptNode_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A string kept once in the engine's string table.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

namespace BSScript {
namespace Internal {
namespace  {
// One script in the tree of loaded scripts.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ScriptNode {
public:
    ScriptNode(BSFixedString& name);

    uint32_t state;
    BSFixedString name;
    BSTArray children;
};

// src: modding community (Buffout 4 PDB)
ScriptNode::ScriptNode(BSFixedString& name) : state(0), name(name)
{
}
}
}
}
}   // namespace ns_BSScript_Internal_ScriptNode_ctor

// @f4 0x14275a9f0
namespace ns_BSScrapArray_BSScript_Internal_CodeTasklet_dtor {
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

    void BSScrapArray_BSScript_Internal_CodeTasklet_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSScript_Internal_CodeTasklet_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSScript_Internal_CodeTasklet_dtor

// @f4 0x14275aa20
namespace ns_BSScrapArray_BSScript_Internal_SuspendedStack_dtor {
void BSTArray_BSScript_Internal_SuspendedStack_BSScrapArrayAllocator_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSScrapArray_BSScript_Internal_SuspendedStack_dtor(void* apArg1)
{
    BSTArray_BSScript_Internal_SuspendedStack_BSScrapArrayAllocator_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace ns_BSScrapArray_BSScript_Internal_SuspendedStack_dtor

// @f4 0x14275aa40
namespace ns_BSTArray_BSTEventSink_BSScript_StatsEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkBSScript_StatsEvent;  // BSTEventSink<BSScript::StatsEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSScript::StatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSScript_StatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_BSScript_StatsEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSScript_StatsEventPtrArray::BSTArray_BSTEventSink_BSScript_StatsEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_BSScript_StatsEvent_BSTArrayHeapAllocator_dtor

// @f4 0x14275aa80
namespace ns_BSTArray_BSScript_Internal_CodeTasklet_BSScrapArrayAllocator_dtor {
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

    void BSTArray_BSScript_Internal_CodeTasklet_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSScript_Internal_CodeTasklet_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSScript_Internal_CodeTasklet_BSScrapArrayAllocator_dtor

// @f4 0x14275aab0
namespace ns_BSTArray_BSScript_Internal_CodeTasklet_BSTArrayHeapAllocator_dtor {
struct BSScript_Internal_CodeTasklet;  // BSScript::Internal::CodeTasklet
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSScript::Internal::CodeTasklet*, BSTArrayHeapAllocator>
struct BSScript_Internal_CodeTaskletPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSScript_Internal_CodeTasklet_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSScript_Internal_CodeTaskletPtrArray::BSTArray_BSScript_Internal_CodeTasklet_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSScript_Internal_CodeTasklet_BSTArrayHeapAllocator_dtor

// @f4 0x14275aaf0
namespace ns_BSTArray_BSScript_Internal_FunctionMessage_BSTArrayHeapAllocator_dtor {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArray_DestructItems_BSScriptInternalVirtualMachine(Array* apThis, uint32_t auiStart, uint32_t auiCount);
void BSTArrayBase_dtor(BSTArrayBase* apThis);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);

void BSTArray_BSScript_Internal_FunctionMessage_BSTArrayHeapAllocator_dtor(Array* apThis)
{
	if (apThis->kAlloc.data)
	{
		BSTArray_DestructItems_BSScriptInternalVirtualMachine(apThis, 0, apThis->kBase.size);
		apThis->kAlloc.Deallocate();
		apThis->kBase.size = 0;
	}
	BSTArrayBase_dtor(&apThis->kBase);
	BSTArrayHeapAllocator_dtor(&apThis->kAlloc);
}
}   // namespace ns_BSTArray_BSScript_Internal_FunctionMessage_BSTArrayHeapAllocator_dtor

// @f4 0x14275ab30
namespace ns_BSTArray_dtor_BSScriptInternalVirtualMachine {
void BSTArray_Clear_BSScriptInternalVirtualMachine(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_BSScriptInternalVirtualMachine(void* apArg1)
{
    BSTArray_Clear_BSScriptInternalVirtualMachine(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_dtor_BSScriptInternalVirtualMachine

// @f4 0x14275ab60
namespace ns_BSTArray_BSScript_Internal_SuspendedStack_BSScrapArrayAllocator_dtor {
void BSTArray_BSScript_Internal_SuspendedStack_BSScrapArrayAllocator_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_BSScript_Internal_SuspendedStack_BSScrapArrayAllocator_dtor(void* apArg1)
{
    BSTArray_BSScript_Internal_SuspendedStack_BSScrapArrayAllocator_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace ns_BSTArray_BSScript_Internal_SuspendedStack_BSScrapArrayAllocator_dtor

// @f4 0x14275ab80
namespace ns_BSTArray_BSScript_Internal_SuspendedStack_BSTArrayHeapAllocator_dtor {
void BSTArray_BSScript_Internal_SuspendedStack_BSTArrayHeapAllocator_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_BSScript_Internal_SuspendedStack_BSTArrayHeapAllocator_dtor(void* apArg1)
{
    BSTArray_BSScript_Internal_SuspendedStack_BSTArrayHeapAllocator_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_BSScript_Internal_SuspendedStack_BSTArrayHeapAllocator_dtor

// @f4 0x14275abb0
namespace ns_BSTArray_dtor_BSScriptInternalVirtualMachine_2 {
void BSTArray_Clear_BSScriptInternalVirtualMachine_2(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_BSScriptInternalVirtualMachine_2(void* apArg1)
{
    BSTArray_Clear_BSScriptInternalVirtualMachine_2(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_dtor_BSScriptInternalVirtualMachine_2

// @f4 0x14275abe0
namespace ns_BSTArray_dtor_BSScriptInternalVirtualMachine_3 {
struct RefCountedResource
{
    virtual ~RefCountedResource() throw();
    volatile long references;
};

struct ResourcePtr
{
    RefCountedResource* resource;

    ~ResourcePtr() throw()
    {
        RefCountedResource* value = resource;
        if (value && !_InterlockedDecrement(&value->references))
        {
            delete value;
        }
    }
};

struct ResourceArrayStorage
{
    ResourcePtr* entries;
    uint32_t capacity;
};

struct ResourceArray
{
    ResourceArrayStorage storage;
    uint32_t count;

    void BSTArray_dtor_BSScriptInternalVirtualMachine_3();
};

void BSTArrayHeapAllocator_Deallocate(ResourceArrayStorage* storage);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(ResourceArrayStorage* storage);

void ResourceArray::BSTArray_dtor_BSScriptInternalVirtualMachine_3()
{
    ResourcePtr* entry = storage.entries;
    if (entry)
    {
        const uint32_t entryCount = count;
        if (entryCount)
        {
            for (size_t remaining = entryCount; remaining != 0; --remaining, ++entry)
            {
                entry->~ResourcePtr();
            }
        }
        BSTArrayHeapAllocator_Deallocate(&storage);
        count = 0;
    }

    BSTArrayBase_dtor(&count);
    BSTArrayHeapAllocator_dtor(&storage);
}
}   // namespace ns_BSTArray_dtor_BSScriptInternalVirtualMachine_3

// @f4 0x14275ac60
namespace ns_BSTArray_dtor_BSScriptInternalVirtualMachine_4 {
void BSTSmartPointerIntrusiveRefCount_BSScript_Internal_ScriptNode_Release(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_dtor_BSScriptInternalVirtualMachine_4(int64_t *argument1)

{
  uint64_t *value1;
  uint64_t value2;

  value1 = (uint64_t *)*argument1;
  if (value1 != (uint64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        BSTSmartPointerIntrusiveRefCount_BSScript_Internal_ScriptNode_Release((uint64_t)(*value1));
        value1 = value1 + 1;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1));
  return;
}
}   // namespace ns_BSTArray_dtor_BSScriptInternalVirtualMachine_4

// @f4 0x14275acd0
namespace ns_BSTArray_dtor_BSScriptInternalVirtualMachine_5 {
void BSTArray_Clear_BSScriptInternalVirtualMachine_5(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_BSScriptInternalVirtualMachine_5(void* apArg1)
{
    BSTArray_Clear_BSScriptInternalVirtualMachine_5(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_dtor_BSScriptInternalVirtualMachine_5

// @f4 0x14275ad00
namespace ns_BSTArray_dtor_BSScriptInternalVirtualMachine_6 {
extern void BSTArray_Clear_BSScriptInternalVirtualMachine_6(void*, bool);
extern void BSTArrayBase_dtor(void*);
extern void BSTArrayHeapAllocator_dtor(void*);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    char pad1[0x10];        // Q4 debt (0x00-0x0f)
    uint64_t f10;           // +0x10 member with placeholder dtor

    void BSTArray_dtor_BSScriptInternalVirtualMachine_6();
};

void Cls::BSTArray_dtor_BSScriptInternalVirtualMachine_6()
{
    BSTArray_Clear_BSScriptInternalVirtualMachine_6(this, true);
    BSTArrayBase_dtor(&f10);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSScriptInternalVirtualMachine_6

// @f4 0x14275ae30
namespace ns_BSTBTree_dtor_BSScriptInternalVirtualMachine {
// One block of the pool's block list: the link to the next block at +0x30.
struct PoolBlock
{
	void*               m_unk00;  // 00
	void*               m_unk08;  // 08
	void*               m_unk10;  // 10
	void*               m_unk18;  // 18
	void*               m_unk20;  // 20
	void*               m_unk28;  // 28
	PoolBlock* m_next;  // 30
};

// The pool's table at +0x10: the head of the block list at its +8.
struct PoolTable
{
	void*                m_unk00;   // 00
	PoolBlock* m_blocks;  // 08
};

// A pool of blocks with an allocator at +0, a count at +8 and its table at +0x10.
struct BlockPool
{
	void*               m_allocator;  // 00
	unsigned int        m_count;      // 08
	PoolTable m_table;      // 10

	void BSTBTreePolicy_ClearNode_BSScriptInternalVirtualMachine(PoolTable* a_table, void* a_result, bool a_flag);
	void BSTObjectArenaScrapAlloc_Deallocate(PoolBlock* a_block);
	void BSTObjectArenaScrapAllocBase_dtor();

	void ClearTable()
	{
		void* result;
		BSTBTreePolicy_ClearNode_BSScriptInternalVirtualMachine(&m_table, &result, true);
	}

	void BSTBTree_dtor_BSScriptInternalVirtualMachine();
};

// Clears the pool: runs BSTBTreePolicy_ClearNode_BSScriptInternalVirtualMachine on the table, frees every block of the list, zeroes the count, then BSTObjectArenaScrapAllocBase_dtor.
void BlockPool::BSTBTree_dtor_BSScriptInternalVirtualMachine()
{
	ClearTable();
	PoolBlock* block = m_table.m_blocks;
	while (block) {
		PoolBlock* current = block;
		block = block->m_next;
		BSTObjectArenaScrapAlloc_Deallocate(current);
	}
	m_count = 0;
	BSTObjectArenaScrapAllocBase_dtor();
}
}   // namespace ns_BSTBTree_dtor_BSScriptInternalVirtualMachine

// @f4 0x14275ae90
namespace ns_BSTBTreePolicy_dtor_BSScriptInternalVirtualMachine {
// One block of the pool's block list: the link to the next block at +0x30.
struct PoolBlock
{
	void*               m_unk00;  // 00
	void*               m_unk08;  // 08
	void*               m_unk10;  // 10
	void*               m_unk18;  // 18
	void*               m_unk20;  // 20
	void*               m_unk28;  // 28
	PoolBlock* m_next;  // 30
};

// The pool's table at +0x10: the head of the block list at its +8.
struct PoolTable
{
	void*                m_unk00;   // 00
	PoolBlock* m_blocks;  // 08
};

// A pool of blocks with an allocator at +0, a count at +8 and its table at +0x10.
struct BlockPool
{
	void*               m_allocator;  // 00
	unsigned int        m_count;      // 08
	PoolTable m_table;      // 10

	void BSTBTreePolicy_ClearNode_BSScriptInternalVirtualMachine(PoolTable* a_table, void* a_result, bool a_flag);
	void BSTObjectArenaScrapAlloc_Deallocate(PoolBlock* a_block);
	void BSTObjectArenaScrapAllocBase_dtor();

	void ClearTable()
	{
		void* result;
		BSTBTreePolicy_ClearNode_BSScriptInternalVirtualMachine(&m_table, &result, true);
	}

	void BSTBTreePolicy_dtor_BSScriptInternalVirtualMachine();
};

// Clears the pool: runs BSTBTreePolicy_ClearNode_BSScriptInternalVirtualMachine on the table, frees every block of the list, zeroes the count, then BSTObjectArenaScrapAllocBase_dtor.
void BlockPool::BSTBTreePolicy_dtor_BSScriptInternalVirtualMachine()
{
	ClearTable();
	PoolBlock* block = m_table.m_blocks;
	while (block) {
		PoolBlock* current = block;
		block = block->m_next;
		BSTObjectArenaScrapAlloc_Deallocate(current);
	}
	m_count = 0;
	BSTObjectArenaScrapAllocBase_dtor();
}
}   // namespace ns_BSTBTreePolicy_dtor_BSScriptInternalVirtualMachine

// @f4 0x14275b0c0
namespace ns_BSTEventSource_BSScript_StatsEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSScript_StatsEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSScript_StatsEvent_dtor

// @f4 0x14275b310
namespace ns_BSTHashMapBase_dtor_BSScriptInternalVirtualMachine {
// One block of the pool's block list: the link to the next block at +0x30.
struct PoolBlock
{
	void*               m_unk00;  // 00
	void*               m_unk08;  // 08
	void*               m_unk10;  // 10
	void*               m_unk18;  // 18
	void*               m_unk20;  // 20
	void*               m_unk28;  // 28
	PoolBlock* m_next;  // 30
};

// The pool's table at +0x10: the head of the block list at its +8.
struct PoolTable
{
	void*                m_unk00;   // 00
	PoolBlock* m_blocks;  // 08
};

// A pool of blocks with an allocator at +0, a count at +8 and its table at +0x10.
struct BlockPool
{
	void*               m_allocator;  // 00
	unsigned int        m_count;      // 08
	PoolTable m_table;      // 10

	void BSTBTreePolicy_ClearNode_BSScriptInternalVirtualMachine(PoolTable* a_table, void* a_result, bool a_flag);
	void BSTObjectArenaScrapAlloc_Deallocate(PoolBlock* a_block);
	void BSTObjectArenaScrapAllocBase_dtor();

	void ClearTable()
	{
		void* result;
		BSTBTreePolicy_ClearNode_BSScriptInternalVirtualMachine(&m_table, &result, true);
	}

	void BSTHashMapBase_dtor_BSScriptInternalVirtualMachine();
};

// Clears the pool: runs BSTBTreePolicy_ClearNode_BSScriptInternalVirtualMachine on the table, frees every block of the list, zeroes the count, then BSTObjectArenaScrapAllocBase_dtor.
void BlockPool::BSTHashMapBase_dtor_BSScriptInternalVirtualMachine()
{
	ClearTable();
	PoolBlock* block = m_table.m_blocks;
	while (block) {
		PoolBlock* current = block;
		block = block->m_next;
		BSTObjectArenaScrapAlloc_Deallocate(current);
	}
	m_count = 0;
	BSTObjectArenaScrapAllocBase_dtor();
}
}   // namespace ns_BSTHashMapBase_dtor_BSScriptInternalVirtualMachine

// @f4 0x14275b4c0
namespace ns_BSTObjectArena_dtor_BSScriptInternalVirtualMachine {
void BSTObjectArenaScrapAllocBase_dtor(void*);
void BSTObjectArena_Clear_BSScriptInternalVirtualMachine(void*, unsigned char);

void BSTObjectArena_dtor_BSScriptInternalVirtualMachine(void* apArg1)
{
    BSTObjectArena_Clear_BSScriptInternalVirtualMachine(apArg1, 1);
    BSTObjectArenaScrapAllocBase_dtor(apArg1);
}
}   // namespace ns_BSTObjectArena_dtor_BSScriptInternalVirtualMachine

// @f4 0x14275b4e0
namespace ns_BSTPointerAndFlags_dtor {
extern "C" int BSScript_Object_DecRef(void* self);
extern "C" void BSScript_Object_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct Cls {
    uint64_t flags;
};

extern "C" void BSTPointerAndFlags_dtor(Cls* self)
{
    self->flags &= 0xFFFFFFFFFFFFFFFEULL;
    void* rbx = reinterpret_cast<void*>(self->flags);
    if (rbx == nullptr) {
        return;
    }
    if (BSScript_Object_DecRef(rbx) != 0) {
        return;
    }
    BSScript_Object_dtor(rbx);
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
}
}   // namespace ns_BSTPointerAndFlags_dtor

// @f4 0x14275b6a0
namespace ns_BSTScatterTableBase_dtor_BSScriptInternalVirtualMachine {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// Returns a block to the global memory pool.
inline void PoolFree(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, block, 0);
}

// One 24-byte slot of the scatter table.
struct ScatterTableSlot {
    uint64_t key;
    uint64_t value;
    ScatterTableSlot* next;
};

void BSTScatterTableKernel_NoOpFunctor_u_int64_u_int64_BSScriptInternalVirtualMachine(ScatterTableSlot* slot, uint64_t* value);

struct ScatterTable {
    void Clear();

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint64_t unk10;
    uint64_t sentinel;
    ScatterTableSlot* entries;
};

// src: reasoned name (destroys every occupied slot, frees the slot block and resets the table)
void ScatterTable::Clear()
{
    if (entries) {
        ScatterTableSlot* slot = entries;
        uint32_t remaining = capacity;
        while (remaining) {
            --remaining;
            if (slot->next) {
                BSTScatterTableKernel_NoOpFunctor_u_int64_u_int64_BSScriptInternalVirtualMachine(slot, &slot->value);
                slot->next = 0;
            }
            ++slot;
        }
        PoolFree(entries);
        capacity = 0;
        free = 0;
        entries = 0;
        lastFree = 0;
    } else {
        capacity = 0;
        free = 0;
        lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSScriptInternalVirtualMachine

// @f4 0x14275b760
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSScriptInternalVirtualMachine {
// Releases a reference-counted object held at offset 8 and frees it when the count reaches zero.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct RefCountedData_14275b760 {
    volatile long refCount;
};

void BSScript_Stack_dtor(RefCountedData_14275b760* data);

struct RefHolder_14275b760 {
    uint64_t unk00;
    RefCountedData_14275b760* data;
};

void BSTScatterTableDefaultKVStorage_dtor_BSScriptInternalVirtualMachine(RefHolder_14275b760* holder)
{
    RefCountedData_14275b760* data = holder->data;
    if (data && _InterlockedDecrement(&data->refCount) == 0) {
        BSScript_Stack_dtor(data);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(data, false);
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSScriptInternalVirtualMachine

// @f4 0x14275b7c0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSScriptInternalVirtualMachine_2 {
struct TriggerEnterEventSink;

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Ref-counted block; the count word sits at +0x0.
struct RefCountedBlock
{
    volatile long value;
};

// Object holding the block pointer at +8.
struct BlockHolder
{
    void* unk00;
    RefCountedBlock* block;
};

void BSScript_Internal_ScriptNode_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,TriggerEnterEventSink*,int);
void BSFixedString_dtor(void* field);

// Drops the held block, then destroys the string field the holder starts with.
void BSTScatterTableDefaultKVStorage_dtor_BSScriptInternalVirtualMachine_2(BlockHolder* holder)
{
    {
        RefCountedBlock* object = holder->block;
        if (object != nullptr && _InterlockedDecrement(&object->value) == 0)
        {
            BSScript_Internal_ScriptNode_dtor(object);

            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState((uint64_t*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

            MemoryManager_Deallocate((uint64_t*)&MemoryManager_Instance_cbuffer, (TriggerEnterEventSink*)object, false);
        }
    }

    BSFixedString_dtor(holder);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSScriptInternalVirtualMachine_2

// @f4 0x14275b830
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSScriptInternalVirtualMachine_3 {
extern "C" void BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(void* self, void* fn, bool flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler();
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
};

struct Cls {
    uint64_t unk00;
    RefCounted* ref;
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor_BSScriptInternalVirtualMachine_3(Cls* self)
{
    RefCounted* rbx = self->ref;
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(reinterpret_cast<uint8_t*>(rbx) + 0x10, reinterpret_cast<void*>(&BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler), true);
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
        }
    }
    BSFixedString_dtor(self);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSScriptInternalVirtualMachine_3

// @f4 0x14275b8a0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSScriptInternalVirtualMachine_4 {
// Releases a reference-counted object held at offset 8 and frees it when the count reaches zero.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct RefCountedData_14275b8a0 {
    volatile long refCount;
};

void BSScript_Array_dtor(RefCountedData_14275b8a0* data);

struct RefHolder_14275b8a0 {
    uint64_t unk00;
    RefCountedData_14275b8a0* data;
};

void BSTScatterTableDefaultKVStorage_dtor_BSScriptInternalVirtualMachine_4(RefHolder_14275b8a0* holder)
{
    RefCountedData_14275b8a0* data = holder->data;
    if (data && _InterlockedDecrement(&data->refCount) == 0) {
        BSScript_Array_dtor(data);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(data, false);
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSScriptInternalVirtualMachine_4

// @f4 0x14275b920
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSScriptInternalVirtualMachine_5 {
extern int MemoryManager_Instance_uiinitFence; extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* state);
void BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine_6(void* p, void (*fn)(), bool flag); void BSTScatterTableKernel_NoOpFunctor_BSScriptInternalVirtualMachine_6();
struct SharedBlock { volatile long refCount; uint32_t pad; uint64_t pad2; char data[1]; };
struct SharedHolder { void* owner; SharedBlock* block; void Release(); };
void SharedHolder::Release() { SharedBlock* b = block; if (b && _InterlockedDecrement(&b->refCount) == 0) { BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine_6(b->data, &BSTScatterTableKernel_NoOpFunctor_BSScriptInternalVirtualMachine_6, true); if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(b, false); } }
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSScriptInternalVirtualMachine_5

// @f4 0x14275b980
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSScriptInternalVirtualMachine_6 {
extern "C" int BSScript_Object_DecRef(void* self);
extern "C" void BSScript_Object_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[8];
    void* unk08;
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor_BSScriptInternalVirtualMachine_5(Cls* self)
{
    void* rbx = self->unk08;
    if (rbx == nullptr) {
        return;
    }
    if (BSScript_Object_DecRef(rbx) != 0) {
        return;
    }
    BSScript_Object_dtor(rbx);
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSScriptInternalVirtualMachine_6

// @f4 0x14275b9e0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSScriptInternalVirtualMachine_7 {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class Shared
{
public:
    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    volatile long refCount;
};

void BSScript_Struct_dtor(Shared* p);

struct Holder
{
    void* pad0;
    Shared* shared;
};

void BSTScatterTableDefaultKVStorage_dtor_BSScriptInternalVirtualMachine_6(Holder* self)
{
    Shared* p = self->shared;
    if (p && _InterlockedDecrement(&p->refCount) == 0) {
        BSScript_Struct_dtor(p);
        delete p;
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSScriptInternalVirtualMachine_7

// @f4 0x14275ba40
namespace ns_BSTScatterTableEntry_dtor_BSScriptInternalVirtualMachine {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    uint8_t unknown000[8];
    RefCounted* object;
    uint64_t unknown010;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

extern "C" long _InterlockedDecrement(long* addend);

void BSScript_Stack_dtor(RefCounted* object);
void MemoryManager_UpdateInitState(unsigned char* manager, int* state);
void MemoryManager_Deallocate(unsigned char* manager, void* object, int flags);

void BSTScatterTableEntry_dtor_BSScriptInternalVirtualMachine(Reference* reference)
{
    RefCounted* object = reference->object;
    reference->unknown010 = 0;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            BSScript_Stack_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
        }
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_BSScriptInternalVirtualMachine

// @f4 0x14275baa0
namespace ns_BSTScatterTableEntry_dtor_BSScriptInternalVirtualMachine_2 {
extern "C" void BSScript_Internal_ScriptNode_dtor(void* object);
extern "C" void MemoryManager_UpdateInitState(void* manager, void* state);
extern "C" void MemoryManager_Deallocate(void* manager, void* object, bool unk);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];

// The engine's fixed string, used as the base class.  src: modding community (BSFixedString)
class BSFixedString
{
public:
    ~BSFixedString();

    void* m_pData;  // 0x00
};

// A reference-counted object.  src: reasoned name
struct RefObject
{
    volatile long m_uRefCount;  // 0x00
};

// The object being destroyed.  src: reasoned name
struct Derived : BSFixedString
{
    RefObject* m_pRef;   // 0x08
    uint64_t m_uField10; // 0x10
};

// src: reasoned name — releases the stored reference and the base string.
void BSTScatterTableEntry_dtor_BSScriptInternalVirtualMachine_2(Derived* self)
{
    RefObject* ref = self->m_pRef;
    self->m_uField10 = 0;

    if (ref)
    {
        if (_InterlockedDecrement(&ref->m_uRefCount) == 0)
        {
            BSScript_Internal_ScriptNode_dtor(ref);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ref, false);
        }
    }

    ((BSFixedString*)self)->~BSFixedString();
}
}   // namespace ns_BSTScatterTableEntry_dtor_BSScriptInternalVirtualMachine_2

// @f4 0x14275bb20
namespace ns_BSTScatterTableEntry_dtor_BSScriptInternalVirtualMachine_3 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed
struct Shared {
    long references;  // 00
};
struct Holder {
    char pad00[8];
    Shared* shared;  // 08
    char pad10[8];
    void* extra;               // 18
};
void BSScript_Array_dtor(Shared* object);

// Clears +0x18 and drops the holder's reference; on the last one destroys the object and frees it on the engine heap.
void BSTScatterTableEntry_dtor_BSScriptInternalVirtualMachine_3(Holder* holder)
{
    Shared* object = holder->shared;
    holder->extra = 0;
    if (object && _InterlockedDecrement(&object->references) == 0) {
        BSScript_Array_dtor(object);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_BSScriptInternalVirtualMachine_3

// @f4 0x14275bba0
namespace ns_BSTScatterTableEntry_dtor_BSScriptInternalVirtualMachine_4 {
// Releases a reference to a shared hash map block and frees it when the last reference goes away.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct SharedMap;

typedef void (*SharedMapVisitor)(void* entry, void* value);

void BSTScatterTableKernel_NoOpFunctor_BSScriptInternalVirtualMachine_6(void* entry, void* value);
void BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine_6(SharedMap* map, SharedMapVisitor visitor, bool freeEntries);

struct SharedMap {
    uint64_t unk00;
};

struct SharedMapBlock {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    SharedMap map;
};

struct SharedMapHandle {
    uint64_t unk00;
    SharedMapBlock* block;
    uint64_t cursor;
};

void BSTScatterTableEntry_dtor_BSScriptInternalVirtualMachine_4(SharedMapHandle* handle)
{
    SharedMapBlock* block = handle->block;
    handle->cursor = 0;
    if (block && _InterlockedDecrement(&block->refCount) == 0) {
        BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine_6(&block->map, BSTScatterTableKernel_NoOpFunctor_BSScriptInternalVirtualMachine_6, true);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(block, false);
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_BSScriptInternalVirtualMachine_4

// @f4 0x14275bc10
namespace ns_BSTScatterTableEntry_dtor_BSScriptInternalVirtualMachine_5 {
extern "C" int BSScript_Object_DecRef(void* self);
extern "C" void BSScript_Object_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void BSTScatterTableEntry_dtor_BSScriptInternalVirtualMachine_5(Cls* self)
{
    void* rbx = self->unk08;
    self->unk10 = nullptr;
    if (rbx != nullptr) {
        if (BSScript_Object_DecRef(rbx) == 0) {
            BSScript_Object_dtor(rbx);
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
        }
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_BSScriptInternalVirtualMachine_5

// @f4 0x14275bc80
namespace ns_BSTScatterTableEntry_dtor_BSScriptInternalVirtualMachine_6 {
struct SharedStorage
{
    long references;
};

struct SharedResource
{
    void* owner;
    SharedStorage* storage;
    void* view;
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSScript_Struct_dtor(SharedStorage* storage);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void BSTScatterTableEntry_dtor_BSScriptInternalVirtualMachine_6(SharedResource* resource)
{
    SharedStorage* storage = resource->storage;
    resource->view = 0;
    if (storage && !_InterlockedDecrement(&storage->references))
    {
        BSScript_Struct_dtor(storage);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_BSScriptInternalVirtualMachine_6

// @f4 0x14275be90
namespace ns_BSTScrapSet_dtor {
// One block of the pool's block list: the link to the next block at +0x30.
struct PoolBlock
{
	void*               m_unk00;  // 00
	void*               m_unk08;  // 08
	void*               m_unk10;  // 10
	void*               m_unk18;  // 18
	void*               m_unk20;  // 20
	void*               m_unk28;  // 28
	PoolBlock* m_next;  // 30
};

// The pool's table at +0x10: the head of the block list at its +8.
struct PoolTable
{
	void*                m_unk00;   // 00
	PoolBlock* m_blocks;  // 08
};

// A pool of blocks with an allocator at +0, a count at +8 and its table at +0x10.
struct BlockPool
{
	void*               m_allocator;  // 00
	unsigned int        m_count;      // 08
	PoolTable m_table;      // 10

	void BSTBTreePolicy_ClearNode_BSScriptInternalVirtualMachine(PoolTable* a_table, void* a_result, bool a_flag);
	void BSTObjectArenaScrapAlloc_Deallocate(PoolBlock* a_block);
	void BSTObjectArenaScrapAllocBase_dtor();

	void ClearTable()
	{
		void* result;
		BSTBTreePolicy_ClearNode_BSScriptInternalVirtualMachine(&m_table, &result, true);
	}

	void BSTScrapSet_dtor();
};

// Clears the pool: runs BSTBTreePolicy_ClearNode_BSScriptInternalVirtualMachine on the table, frees every block of the list, zeroes the count, then BSTObjectArenaScrapAllocBase_dtor.
void BlockPool::BSTScrapSet_dtor()
{
	ClearTable();
	PoolBlock* block = m_table.m_blocks;
	while (block) {
		PoolBlock* current = block;
		block = block->m_next;
		BSTObjectArenaScrapAlloc_Deallocate(current);
	}
	m_count = 0;
	BSTObjectArenaScrapAllocBase_dtor();
}
}   // namespace ns_BSTScrapSet_dtor

// @f4 0x14275bf10
namespace ns_BSTSmartPointer_dtor_BSScriptInternalVirtualMachine {
struct BSTSmartPointer_dtor_BSScriptInternalVirtualMachine_Object {
    volatile long refCount;
    uint8_t reserved[0xc];
    uint8_t member[1];
};

struct BSTSmartPointer_dtor_BSScriptInternalVirtualMachine_Pointer {
    BSTSmartPointer_dtor_BSScriptInternalVirtualMachine_Object* object;
};

void BSTScatterTableKernel_NoOpFunctor_BSScriptInternalVirtualMachine_6();
void BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine_6(void* member, void (*callback)(), bool flag);
void MemoryManager_UpdateInitState(void* pool, void* flag);
void MemoryManager_Deallocate(void* pool, void* block, int alignment);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

// Drops a reference; at zero runs the member cleanup and frees the object through the pool.
void BSTSmartPointer_dtor_BSScriptInternalVirtualMachine(BSTSmartPointer_dtor_BSScriptInternalVirtualMachine_Pointer* pointer)
{
    BSTSmartPointer_dtor_BSScriptInternalVirtualMachine_Object* object = pointer->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine_6(object->member, BSTScatterTableKernel_NoOpFunctor_BSScriptInternalVirtualMachine_6, true);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
}
}   // namespace ns_BSTSmartPointer_dtor_BSScriptInternalVirtualMachine

// @f4 0x14275bf70
namespace ns_BSTSmartPointer_dtor_BSScriptInternalVirtualMachine_2 {
// A reference-counted payload; the count occupies the first word.
struct RefCounted {
    long refCount;
};

// A counted handle holding a pointer to the payload at offset zero.
struct CountedHandle {
    RefCounted* ptr;
};

extern "C" {
void BSScript_Internal_ScriptNode_dtor(void* obj);
void MemoryManager_UpdateInitState(void* registry, int* state);
void MemoryManager_Deallocate(void* registry, void* obj, int flags);
extern int MemoryManager_Instance_uiinitFence;
extern int MemoryManager_Instance_cbuffer;
}

extern "C" void BSTSmartPointer_dtor_BSScriptInternalVirtualMachine_2(CountedHandle* handle)
{
    RefCounted* obj = handle->ptr;
    if (!obj)
        return;
    if (_InterlockedDecrement(&obj->refCount) != 0)
        return;

    BSScript_Internal_ScriptNode_dtor(obj);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, 0);
}
}   // namespace ns_BSTSmartPointer_dtor_BSScriptInternalVirtualMachine_2

// @f4 0x14275bfd0
namespace ns_BSTSmartPointer_dtor_BSScriptInternalVirtualMachine_3 {
struct MemoryManager;

struct RefCounted
{
    long refCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    RefCounted* object;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler_address[];
extern MemoryManager MemoryManager_Instance_cbuffer;

extern "C" long _InterlockedDecrement(long* addend);

void BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(uint8_t* object, unsigned char* info, bool flag);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void BSTSmartPointer_dtor_BSScriptInternalVirtualMachine_3(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;
    BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(&object->unknown010, BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler_address, true);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
}
}   // namespace ns_BSTSmartPointer_dtor_BSScriptInternalVirtualMachine_3

// @f4 0x14275c050
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0333d019_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_0333d019_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_0333d019_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0333d019_dtor

// @f4 0x14275c070
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_03937cd3_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_03937cd3_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_03937cd3_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_03937cd3_dtor

// @f4 0x14275c090
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_09405778_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_09405778_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_09405778_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_09405778_dtor

// @f4 0x14275c0b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_19622272_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_19622272_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_19622272_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_19622272_dtor

// @f4 0x14275c0d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_199e09d3_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_199e09d3_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_199e09d3_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_199e09d3_dtor

// @f4 0x14275c0f0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1bea699f_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_1bea699f_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_1bea699f_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1bea699f_dtor

// @f4 0x14275c110
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_305d2cc5_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_305d2cc5_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_305d2cc5_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_305d2cc5_dtor

// @f4 0x14275c130
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_313bb608_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_313bb608_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_313bb608_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_313bb608_dtor

// @f4 0x14275c150
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3176f3e9_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_3176f3e9_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_3176f3e9_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3176f3e9_dtor

// @f4 0x14275c170
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_37f8c676_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_37f8c676_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_37f8c676_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_37f8c676_dtor

// @f4 0x14275c190
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3a565003_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_3a565003_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_3a565003_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3a565003_dtor

// @f4 0x14275c1b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_42ad8da0_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_42ad8da0_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_42ad8da0_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_42ad8da0_dtor

// @f4 0x14275c1d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_48fecc7c_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_48fecc7c_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_48fecc7c_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_48fecc7c_dtor

// @f4 0x14275c1f0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_523ce1a6_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_523ce1a6_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_523ce1a6_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_523ce1a6_dtor

// @f4 0x14275c210
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5b5da570_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_5b5da570_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_5b5da570_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5b5da570_dtor

// @f4 0x14275c230
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_60beb8b8_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_60beb8b8_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_60beb8b8_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_60beb8b8_dtor

// @f4 0x14275c250
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_616ebea3_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_616ebea3_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_616ebea3_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_616ebea3_dtor

// @f4 0x14275c270
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_65ce5eb2_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_65ce5eb2_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_65ce5eb2_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_65ce5eb2_dtor

// @f4 0x14275c290
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6c614d21_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_6c614d21_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_6c614d21_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6c614d21_dtor

// @f4 0x14275c2b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_94a0b9b0_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_94a0b9b0_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_94a0b9b0_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_94a0b9b0_dtor

// @f4 0x14275c2d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_727d175a_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_727d175a_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_727d175a_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_727d175a_dtor

// @f4 0x14275c2f0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7aa398cd_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_7aa398cd_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_7aa398cd_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7aa398cd_dtor

// @f4 0x14275c310
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7ae6587c_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_7ae6587c_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_7ae6587c_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7ae6587c_dtor

// @f4 0x14275c330
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7d3df9f8_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_7d3df9f8_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_7d3df9f8_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7d3df9f8_dtor

// @f4 0x14275c350
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_82258dc9_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_82258dc9_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_82258dc9_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_82258dc9_dtor

// @f4 0x14275c370
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_86ddea8a_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_86ddea8a_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_86ddea8a_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_86ddea8a_dtor

// @f4 0x14275c390
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_897dc3f8_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_897dc3f8_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_897dc3f8_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_897dc3f8_dtor

// @f4 0x14275c3b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8e322d14_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_8e322d14_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_8e322d14_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8e322d14_dtor

// @f4 0x14275c3d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9455d53f_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_9455d53f_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_9455d53f_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9455d53f_dtor

// @f4 0x14275c3f0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9605dbb6_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_9605dbb6_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_9605dbb6_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9605dbb6_dtor

// @f4 0x14275c410
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9c72b51f_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_9c72b51f_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_9c72b51f_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9c72b51f_dtor

// @f4 0x14275c430
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_be3baeb0_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_be3baeb0_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_be3baeb0_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_be3baeb0_dtor

// @f4 0x14275c450
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c87d990e_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_c87d990e_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_c87d990e_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c87d990e_dtor

// @f4 0x14275c470
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d269bb3c_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_d269bb3c_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_d269bb3c_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d269bb3c_dtor

// @f4 0x14275c490
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d3213256_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_d3213256_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_d3213256_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d3213256_dtor

// @f4 0x14275c4b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ece9c0d9_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_ece9c0d9_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_ece9c0d9_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ece9c0d9_dtor

// @f4 0x14275c4d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f8b52b4d_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_f8b52b4d_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_f8b52b4d_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f8b52b4d_dtor

// @f4 0x14275c4f0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_fb99de77_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_fb99de77_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_fb99de77_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_fb99de77_dtor

// @f4 0x14275c510
namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_BSScriptInternalVirtualMachine {
extern "C" void BSScript_Stack_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool a);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

struct RefCounted2 {
    volatile long refCount;
};

extern "C" void BSTLocklessQueue_ObjQueueBase_dtor_BSScriptInternalVirtualMachine(uint8_t* self)
{
    uint8_t* rdi = self + 0x800;
    int esi = 0x7f;
    do {
        void* rcx = *reinterpret_cast<void**>(rdi - 8);
        rdi -= 0x10;
        if (rcx != nullptr) {
            RefCounted* rc = reinterpret_cast<RefCounted*>(rcx);
            if (_InterlockedDecrement(&rc->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
            }
        }
        void* rbx = *reinterpret_cast<void**>(rdi);
        if (rbx != nullptr) {
            RefCounted2* rc2 = reinterpret_cast<RefCounted2*>(rbx);
            if (_InterlockedDecrement(&rc2->refCount) == 0) {
                BSScript_Stack_dtor(rbx);
                if (MemoryManager_Instance_uiinitFence != 2U) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
            }
        }
        --esi;
    } while (esi >= 0);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_BSScriptInternalVirtualMachine

// @f4 0x14275c5c0
namespace ns_std_unique_ptr_dtor_BSScriptInternalVirtualMachine {
struct Object
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct Reference
{
    Object* object;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSScript_Variable_Cleanup(uint8_t* field);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);

void std_unique_ptr_dtor_BSScriptInternalVirtualMachine(Reference* reference)
{
    Object* object = reference->object;
    if (object == NULL)
        return;
    BSScript_Variable_Cleanup(&object->unknown008);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(object, false);
}
}   // namespace ns_std_unique_ptr_dtor_BSScriptInternalVirtualMachine

// @f4 0x14275c610
namespace ns_BSScript_Internal_AttachedScript_dtor {
extern "C" int BSScript_Object_DecRef(void* self);
extern "C" void BSScript_Object_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct Cls {
    uint64_t flags;
};

extern "C" void BSScript_Internal_AttachedScript_dtor(Cls* self)
{
    self->flags &= 0xFFFFFFFFFFFFFFFEULL;
    void* rbx = reinterpret_cast<void*>(self->flags);
    if (rbx == nullptr) {
        return;
    }
    if (BSScript_Object_DecRef(rbx) != 0) {
        return;
    }
    BSScript_Object_dtor(rbx);
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
}
}   // namespace ns_BSScript_Internal_AttachedScript_dtor

// @f4 0x14275c670
namespace ns_BSScript_Internal_BuildReloadListFunctor_dtor {
struct Object {
    char pad00[0x18];
    char list[0x28];   // 18
    char table[1];     // 40
};
void BSTScatterTableKernel_NoOpFunctor_BSScriptInternalVirtualMachine_4();
void BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine_4(void* table, void (*visitor)(), bool flag);
void BSTBTreePolicy_dtor_BSScriptBoundScript(void* list);

// Visits the table at +0x40 with BSTScatterTableKernel_NoOpFunctor_BSScriptInternalVirtualMachine_4, then runs BSTBTreePolicy_dtor_BSScriptBoundScript on the list at +0x18.
void BSScript_Internal_BuildReloadListFunctor_dtor(Object* object)
{
    BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine_4(object->table, BSTScatterTableKernel_NoOpFunctor_BSScriptInternalVirtualMachine_4, true);
    BSTBTreePolicy_dtor_BSScriptBoundScript(object->list);
}
}   // namespace ns_BSScript_Internal_BuildReloadListFunctor_dtor

// @f4 0x14275c710
namespace ns_BSScript_Internal_DeadlockedStacksCollectionFunctor_dtor {
struct BSScript_Internal_DeadlockedStacksCollectionFunctor_dtor_Other
{
    uint8_t data[8];
};
struct BSScript_Internal_DeadlockedStacksCollectionFunctor_dtor_Part
{
    uint8_t             data[0x18];
    BSScript_Internal_DeadlockedStacksCollectionFunctor_dtor_Other other; // +0x18
};
void BSTArray_BSScript_Internal_SuspendedStack_BSScrapArrayAllocator_Clear(BSScript_Internal_DeadlockedStacksCollectionFunctor_dtor_Part* part, bool flag);
void BSTArrayBase_dtor(BSScript_Internal_DeadlockedStacksCollectionFunctor_dtor_Other* other);

// Reasoned: shuts down the part (0x08) and then the other part (0x20).
struct BSScript_Internal_DeadlockedStacksCollectionFunctor_dtor_Object
{
    void BSScript_Internal_DeadlockedStacksCollectionFunctor_dtor();

    uint64_t            unk00;
    BSScript_Internal_DeadlockedStacksCollectionFunctor_dtor_Part  part;  // 0x08
};

void BSScript_Internal_DeadlockedStacksCollectionFunctor_dtor_Object::BSScript_Internal_DeadlockedStacksCollectionFunctor_dtor()
{
    BSScript_Internal_DeadlockedStacksCollectionFunctor_dtor_Part* p = &part;
    BSTArray_BSScript_Internal_SuspendedStack_BSScrapArrayAllocator_Clear(p, true);
    BSTArrayBase_dtor(&p->other);
}
}   // namespace ns_BSScript_Internal_DeadlockedStacksCollectionFunctor_dtor

// @f4 0x14275c740
namespace ns_BSTScrapSet_Entry_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

int BSScript_Object_DecRef(void* object);
void BSScript_Object_dtor(void* object);

// Releases the held object (BSScript_Object_DecRef); when that was the last reference, destroys it (BSScript_Object_dtor) and frees it on the engine heap.
void BSTScrapSet_Entry_dtor(void** holder)
{
    void* object = *holder;
    if (object && !BSScript_Object_DecRef(object)) {
        BSScript_Object_dtor(object);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
}
}   // namespace ns_BSTScrapSet_Entry_dtor

// @f4 0x14275c7a0
namespace ns_BSTBTreePolicy_EntryAccum_dtor_BSScriptInternalVirtualMachine {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

int BSScript_Object_DecRef(void* object);
void BSScript_Object_dtor(void* object);

// Releases the held object (BSScript_Object_DecRef); when that was the last reference, destroys it (BSScript_Object_dtor) and frees it on the engine heap.
void BSTBTreePolicy_EntryAccum_dtor_BSScriptInternalVirtualMachine(void** holder)
{
    void* object = *holder;
    if (object && !BSScript_Object_DecRef(object)) {
        BSScript_Object_dtor(object);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_dtor_BSScriptInternalVirtualMachine

// @f4 0x14275c820
namespace ns_BSScript_Internal_FunctionMessage_dtor {
struct Object;
class Type1_10;
struct Type2_8;

struct Object
{
	char pad00[0x8];
	Type2_8* p8;
	Type1_10* p10;
};

class Type1_10
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

struct Type2_8
{
	volatile long u0;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void BSScript_Stack_dtor(Type2_8*);
void MemoryManager_UpdateInitState(void*, void*);

void BSScript_Internal_FunctionMessage_dtor(Object* apThis)
{
	Type1_10* v0 = apThis->p10;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V0(1);
	}
	}
	Type2_8* v1 = apThis->p8;
	if (v1)
	{
	if (!_InterlockedDecrement(&v1->u0))
	{
	BSScript_Stack_dtor(v1);
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate(v1, false);
	}
	}
}
}   // namespace ns_BSScript_Internal_FunctionMessage_dtor

// @f4 0x14275ca00
namespace ns_BSScript_Internal_VirtualMachine_LoadedArrayEntry_dtor {
struct SharedResource
{
    long references;
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSScript_Array_dtor(SharedResource* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void BSScript_Internal_VirtualMachine_LoadedArrayEntry_dtor(SharedResource* const* handle)
{
    SharedResource* resource = *handle;
    if (resource && !_InterlockedDecrement(&resource->references))
    {
        BSScript_Array_dtor(resource);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, false);
    }
}
}   // namespace ns_BSScript_Internal_VirtualMachine_LoadedArrayEntry_dtor

// @f4 0x14275ca70
namespace ns_BSScript_Internal_VirtualMachine_QueuedUnbindRefs_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

int BSScript_Object_DecRef(void* object);
void BSScript_Object_dtor(void* object);

// Releases the held object (BSScript_Object_DecRef); when that was the last reference, destroys it (BSScript_Object_dtor) and frees it on the engine heap.
void BSScript_Internal_VirtualMachine_QueuedUnbindRefs_dtor(void** holder)
{
    void* object = *holder;
    if (object && !BSScript_Object_DecRef(object)) {
        BSScript_Object_dtor(object);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
}
}   // namespace ns_BSScript_Internal_VirtualMachine_QueuedUnbindRefs_dtor

// @f4 0x14275cad0
namespace ns_BSScript_Internal_RawFuncCallQuery_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    Object2* m18; // +0x18
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    unsigned char m28; // +0x28
    uint8_t pad29[0xf];
    void* m38; // +0x38
    uint8_t pad40[0x8];
    int m48; // +0x48
};

struct Object2
{
    virtual void vf0(int);
    int m8; // +0x8
};


extern unsigned char BSScript_Internal_IFuncCallQuery_vftable[];
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);
void BSFixedString_dtor(void*);
void BSScript_Variable_Cleanup(void*);

void* BSScript_Internal_RawFuncCallQuery_dtor(Object* apArg1)
{
    void* value8 = apArg1->m38;
    if (apArg1->m38 != 0)
    {
        void* value6 = apArg1->m38;
        if (apArg1->m48 != 0)
        {
            void* value = apArg1->m38;
            int value2 = apArg1->m48;
            void* cur = value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                BSScript_Variable_Cleanup(cur);
                cur = (uint8_t*)cur + 0x10;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&apArg1->m38);
        apArg1->m48 = 0;
        value8 = value6;
    }
    BSTArrayBase_dtor(&apArg1->m48);
    BSTArrayHeapAllocator_dtor(&apArg1->m38);
    BSScript_Variable_Cleanup(&apArg1->m28);
    BSFixedString_dtor(&apArg1->m20);
    Object2* hoist0 = apArg1->m18;
    if (hoist0 != 0)
    {
        Object2* value13 = hoist0;
        if (_InterlockedDecrement((long*)&apArg1->m18->m8) == 0)
        {
            value13->vf0(1);
        }
    }
    apArg1->m0 = BSScript_Internal_IFuncCallQuery_vftable;
    return BSScript_Internal_IFuncCallQuery_vftable;
}
}   // namespace ns_BSScript_Internal_RawFuncCallQuery_dtor

// @f4 0x14275cc00
namespace ns_BSScript_Internal_SuspendedStack_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// Stand-in for the first held object; its destructor is BSScript_Stack_dtor.
class Shared_BSScript_Stack_dtor
{
public:
    ~Shared_BSScript_Stack_dtor();

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    volatile long refCount;   // 0x00
};

class NiObject_14275cc00
{
public:
    virtual ~NiObject_14275cc00();

    volatile long refCount;   // 0x08
};

struct Holder
{
    ~Holder();

    Shared_BSScript_Stack_dtor* shared;   // 0x00
    NiObject_14275cc00* object;     // 0x08
};

// Releases the held NiObject, then the shared object.
Holder::~Holder()
{
    NiObject_14275cc00* niObject = object;
    if (niObject && _InterlockedDecrement(&niObject->refCount) == 0)
        delete niObject;
    Shared_BSScript_Stack_dtor* sharedObject = shared;
    if (sharedObject && _InterlockedDecrement(&sharedObject->refCount) == 0)
        delete sharedObject;
}
}   // namespace ns_BSScript_Internal_SuspendedStack_dtor

// @f4 0x14275cca0
namespace ns_BSScript_Internal_WritableStringTable_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* ScrapHeap_Deallocate(void*, void*);
void* BSTScatterTableBase_dtor_BSScriptStack(void*);

void BSScript_Internal_WritableStringTable_dtor(Object* apArg1)
{
    void* value4 = apArg1->m8;
    if (apArg1->m8 != 0)
    {
        Object2* value = apArg1->m8;
        BSTScatterTableBase_dtor_BSScriptStack(&((Object2*)((uint8_t*)apArg1->m8 - 0x8))->m10);
        ScrapHeap_Deallocate(((Object2*)((uint8_t*)value - 0x8))->m0, (uint8_t*)value - 8);
        value4 = value;
    }
    void* value9 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        void* value5 = apArg1->m0;
        BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(apArg1->m0);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value5, 0);
        value9 = value5;
    }
}
}   // namespace ns_BSScript_Internal_WritableStringTable_dtor

// @f4 0x14275cd20
namespace ns_BSScript_Object_operator_new {
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" int32_t MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_UpdateInitState(void* memoryManager, int32_t* state);

// Allocates the block for one 16-byte slot at the given base size.
// src: reasoned name
void* BSScript_Object_operator_new(uint64_t baseSize, uint32_t index)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return ((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(baseSize + ((uint64_t)index << 4), 0, false);
}
}   // namespace ns_BSScript_Object_operator_new

// @f4 0x14275cd80
namespace ns_BSScript_Struct_operator_new {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)

// Allocates base + count 16-byte entries on the engine heap.
void* BSScript_Struct_operator_new(size_t base, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, base + (static_cast<size_t>(count) << 4), 0, false);
}
}   // namespace ns_BSScript_Struct_operator_new

// @f4 0x14275cdf0
namespace ns_BSTPointerAndFlags_operator_assign {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
};

struct Object
{
	unsigned __int64 u0;
};

void BSTSmartPointer_operator_assign_BSScript_Object(Object*, unsigned __int64);

Object* BSTPointerAndFlags_operator_assign(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apArg1->u0;
	apThis->u0 = apThis->u0 & 0xfffffffffffffffe;
	BSTSmartPointer_operator_assign_BSScript_Object(apThis, v0 & 0xfffffffffffffffe);
	apThis->u0 = v0;
	return apThis;
}
}   // namespace ns_BSTPointerAndFlags_operator_assign

// @f4 0x14275ce30
namespace ns_BSTScatterTableEntry_operator_assign_BSScriptInternalVirtualMachine {
void BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_5(uint32_t*, uint32_t*);

void* BSTScatterTableEntry_operator_assign_BSScriptInternalVirtualMachine(void* apArg1, void* apArg2)
{
    uint32_t value = *(uint32_t*)(apArg2);
    *(uint32_t*)(apArg1) = value;
    BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_5((uint32_t*)((uint8_t*)apArg1 + 8), (uint32_t*)((uint8_t*)apArg2 + 8));
    *(void**)((uint8_t*)apArg1 + 0x10) = *(void**)((uint8_t*)apArg2 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_BSScriptInternalVirtualMachine

// @f4 0x14275ce70
namespace ns_BSTScatterTableEntry_operator_assign_BSScriptInternalVirtualMachine_2 {
struct Arg1;
struct Object;

struct Member8_Arg1
{
	char data[0x10];
};

struct Arg1
{
	unsigned __int64 u0;
	Member8_Arg1 k8;
	unsigned __int64 u18;
};

struct Member8_Object
{
	char data[0x10];
};

struct Object
{
	unsigned __int64 u0;
	Member8_Object k8;
	unsigned __int64 u18;
};

void BSTSmallSharedArray_BSScript_Internal_AttachedScript_operator_assign(void*, void*);

Object* BSTScatterTableEntry_operator_assign_BSScriptInternalVirtualMachine_2(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	BSTSmallSharedArray_BSScript_Internal_AttachedScript_operator_assign(&apThis->k8, &apArg1->k8);
	apThis->u18 = apArg1->u18;
	return apThis;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_BSScriptInternalVirtualMachine_2

// @f4 0x14275ceb0
namespace ns_BSTScatterTableEntry_operator_assign_BSScriptInternalVirtualMachine_3 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_2(uint64_t* destination, uint64_t* source);

Object* BSTScatterTableEntry_operator_assign_BSScriptInternalVirtualMachine_3(Object* object, Object* source)
{
    object->unknown000 = source->unknown000;
    BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_2(&object->unknown008, &source->unknown008);
    object->unknown010 = source->unknown010;
    return object;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_BSScriptInternalVirtualMachine_3

// @f4 0x14275cf90
namespace ns_BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void BSScript_Array_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSScript_Array_dtor(previous);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine

// @f4 0x14275d010
namespace ns_BSTSmartPointer_operator_assign_BSScript_Array {
// Intrusive ref-counted smart pointer assignment (refcount at offset 0); frees the old object when its count reaches zero.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

struct RefCountedObject
{
    volatile long refCount;
};

void BSScript_Array_dtor(RefCountedObject* a_object);

struct RefCountedPtr
{
    RefCountedObject* ptr;
};

RefCountedPtr* BSTSmartPointer_operator_assign_BSScript_Array(RefCountedPtr* a_this, RefCountedObject* a_rhs)
{
    RefCountedObject* old = a_this->ptr;
    if (a_rhs != old) {
        if (a_rhs) {
            _InterlockedIncrement(&a_rhs->refCount);
        }
        a_this->ptr = a_rhs;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            BSScript_Array_dtor(old);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(old, false);
        }
    }
    return a_this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSScript_Array

// @f4 0x14275d080
namespace ns_BSTSmartPointer_operator_assign_BSScript_Internal_CodeTasklet {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** BSTSmartPointer_operator_assign_BSScript_Internal_CodeTasklet(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (apObject != pOld)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSScript_Internal_CodeTasklet

// @f4 0x14275d0e0
namespace ns_BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_2 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_NoOpFunctor_BSScriptInternalVirtualMachine_6;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine_6(void* payload, void* info, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_2(SharedBlock** self, SharedBlock** source)
{
    SharedBlock* block = *source;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine_6(previous->payload, &BSTScatterTableKernel_NoOpFunctor_BSScriptInternalVirtualMachine_6, true);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, previous, 0);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_2

// @f4 0x14275d180
namespace ns_BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_3 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer {
    RefCounted* object;

    SmartPointer* BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_3(const SmartPointer& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer* SmartPointer::BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_3(const SmartPointer& other)
{
    RefCounted* newObject = other.object;
    RefCounted* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_3

// @f4 0x14275d1c0
namespace ns_BSTSmartPointer_operator_assign_BSScript_Internal_IFuncCallQuery {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** BSTSmartPointer_operator_assign_BSScript_Internal_IFuncCallQuery(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (apObject != pOld)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSScript_Internal_IFuncCallQuery

// @f4 0x14275d240
namespace ns_BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_4 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void BSScript_Internal_ScriptNode_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_4(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSScript_Internal_ScriptNode_dtor(previous);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_4

// @f4 0x14275d2c0
namespace ns_BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_5 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void BSScript_Stack_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_5(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSScript_Stack_dtor(previous);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_5

// @f4 0x14275d340
namespace ns_BSTSmartPointer_operator_assign_BSScript_Stack {
// Intrusive ref-counted smart pointer assignment (refcount at offset 0); frees the old object when its count reaches zero.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

struct RefCountedObject
{
    volatile long refCount;
};

void BSScript_Stack_dtor(RefCountedObject* a_object);

struct RefCountedPtr
{
    RefCountedObject* ptr;
};

RefCountedPtr* BSTSmartPointer_operator_assign_BSScript_Stack(RefCountedPtr* a_this, RefCountedObject* a_rhs)
{
    RefCountedObject* old = a_this->ptr;
    if (a_rhs != old) {
        if (a_rhs) {
            _InterlockedIncrement(&a_rhs->refCount);
        }
        a_this->ptr = a_rhs;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            BSScript_Stack_dtor(old);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(old, false);
        }
    }
    return a_this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSScript_Stack

// @f4 0x14275d3b0
namespace ns_BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_6 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void BSScript_Struct_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_6(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSScript_Struct_dtor(previous);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_6

// @f4 0x14275d430
namespace ns_BSTSmartPointer_operator_assign_BSScript_Struct {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class Shared
{
public:
    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    volatile long refCount;
};

void BSScript_Struct_dtor(Shared* p);

struct Holder
{
    Shared* shared;
};

Holder* BSTSmartPointer_operator_assign_BSScript_Struct(Holder* self, Shared* newShared)
{
    Shared* old = self->shared;
    if (newShared != old) {
        if (newShared)
            _InterlockedIncrement(&newShared->refCount);
        self->shared = newShared;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            BSScript_Struct_dtor(old);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, old, false);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSScript_Struct

// @f4 0x14275d4a0
namespace ns_BSTSmartPointer_operator_assign_BSScript_StructTypeInfo {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** BSTSmartPointer_operator_assign_BSScript_StructTypeInfo(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (apObject != pOld)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSScript_StructTypeInfo

// @f4 0x14275d4f0
namespace ns_BSScript_Internal_AttachedScript_operator_assign {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
};

struct Object
{
	unsigned __int64 u0;
};

void BSTSmartPointer_operator_assign_BSScript_Object(Object*, unsigned __int64);

Object* BSScript_Internal_AttachedScript_operator_assign(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apArg1->u0;
	apThis->u0 = apThis->u0 & 0xfffffffffffffffe;
	BSTSmartPointer_operator_assign_BSScript_Object(apThis, v0 & 0xfffffffffffffffe);
	apThis->u0 = v0;
	return apThis;
}
}   // namespace ns_BSScript_Internal_AttachedScript_operator_assign

// @f4 0x14275d530
namespace ns_BSTScrapSet_Entry_operator_assign_BSScriptInternalVirtualMachine {
void BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_4(void* apThis);

void* BSTScrapSet_Entry_operator_assign_BSScriptInternalVirtualMachine(void* apThis)
{
	BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_4(apThis);
	return apThis;
}
}   // namespace ns_BSTScrapSet_Entry_operator_assign_BSScriptInternalVirtualMachine

// @f4 0x14275d550
namespace ns_BSTBTreePolicy_EntryAccum_operator_assign_BSScriptInternalVirtualMachine {
void BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_4(void*);
void* BSTBTreePolicy_EntryAccum_operator_assign_BSScriptInternalVirtualMachine(void* apArg1, void* apArg2)
{
    BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_4(apArg1);
    void* value = *(void**)((uintptr_t)apArg2 + 8);
    *(void**)((uintptr_t)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_operator_assign_BSScriptInternalVirtualMachine

// @f4 0x14275d580
namespace ns_BSScript_Internal_FunctionMessage_operator_assign {
extern "C" void BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_5(void* self, void* other);

struct RefCounted {
    void* vtable;
    volatile long refCount;
};

struct Cls {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    RefCounted* unk10;
};

extern "C" Cls* BSScript_Internal_FunctionMessage_operator_assign(Cls* self, Cls* other)
{
    self->unk00 = other->unk00;
    BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_5(&self->unk08, &other->unk08);
    RefCounted* rax = other->unk10;
    RefCounted* rcx = self->unk10;
    if (rax != rcx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->refCount);
        }
        self->unk10 = rax;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&rcx->refCount) == 0) {
                typedef void(*Fn_14275d580)(RefCounted*, int);
                Fn_14275d580 fn = *reinterpret_cast<Fn_14275d580*>(rcx->vtable);
                fn(rcx, 1);
            }
        }
    }
    return self;
}
}   // namespace ns_BSScript_Internal_FunctionMessage_operator_assign

// @f4 0x14275d640
namespace ns_BSScript_Internal_VirtualMachine_LoadedArrayEntry_operator_assign {
void BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine(void*, void*);

void* BSScript_Internal_VirtualMachine_LoadedArrayEntry_operator_assign(void* apArg1, void* apArg2)
{
    BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine(apArg1, apArg2);
    int32_t value = *(int32_t*)((uint8_t*)apArg2 + 8);
    *(int32_t*)((uint8_t*)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_LoadedArrayEntry_operator_assign

// @f4 0x14275d720
namespace ns_BSScript_Internal_SuspendedStack_operator_assign {
extern "C" void BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_5(void* self);

struct RefCounted {
    void* vtable;
    volatile long refCount;
};

struct Cls {
    uint8_t unk00[8];
    RefCounted* ptr;
};

extern "C" Cls* BSScript_Internal_SuspendedStack_operator_assign(Cls* self, Cls* other)
{
    BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_5(self);
    RefCounted* rax = other->ptr;
    RefCounted* rcx = self->ptr;
    if (rax != rcx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->refCount);
        }
        self->ptr = rax;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&rcx->refCount) == 0) {
                void** vt = static_cast<void**>(rcx->vtable);
                typedef void (*DtorFn)(RefCounted*, int);
                DtorFn fn = reinterpret_cast<DtorFn>(vt[0]);
                fn(rcx, 1);
            }
        }
    }
    return self;
}
}   // namespace ns_BSScript_Internal_SuspendedStack_operator_assign

// @f4 0x14275de00
namespace ns_BSTHashMapBase_CopyKV_operator_call_BSScriptInternalVirtualMachine {
void BSTScatterTableBase_SetAtImpl_BSScriptInternalVirtualMachine_13(void*);

int BSTHashMapBase_CopyKV_operator_call_BSScriptInternalVirtualMachine(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    BSTScatterTableBase_SetAtImpl_BSScriptInternalVirtualMachine_13(v1);
    return 1;
}
}   // namespace ns_BSTHashMapBase_CopyKV_operator_call_BSScriptInternalVirtualMachine

// @f4 0x14275de20
namespace ns_BSTScrapSet_SetForEachConstShimFunctor_lambda_51394d9e_operator_call {
struct Object;
struct Arg1;
struct Type2_0;
struct Type3_0;
class Type4_98;

struct Object
{
	Type2_0* p0;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Type2_0
{
	Type3_0* p0;
};

struct Type3_0
{
	char pad00[0x98];
	Type4_98* p98;
};

class Type4_98
{

public:
	virtual void V0();
	virtual void V1(unsigned __int64);
};

unsigned int BSTScrapSet_SetForEachConstShimFunctor_lambda_51394d9e_operator_call(Object* apThis, Arg1* apArg1)
{
	apThis->p0->p0->p98->V1(apArg1->u0);
	return 1;
}
}   // namespace ns_BSTScrapSet_SetForEachConstShimFunctor_lambda_51394d9e_operator_call

// @f4 0x14275de50
namespace ns_BSTSetBase_SetForEachShimFunctor_operator_call_BSFixedString_BSFixedString {
void BSScript_Internal_BuildReloadListFunctor_ProcessType(void* target);

int32_t BSTSetBase_SetForEachShimFunctor_operator_call_BSFixedString_BSFixedString(void** owner)
{
    BSScript_Internal_BuildReloadListFunctor_ProcessType(*owner);
    return true;
}
}   // namespace ns_BSTSetBase_SetForEachShimFunctor_operator_call_BSFixedString_BSFixedString

// @f4 0x14275de70
namespace ns_std_Func_class_operator_call_BSScript_Object_BSScriptInternalVirtualMachine {
// The callable behind a std::function: slot 2 invokes it with the argument by reference.
struct Callable
{
    virtual void unk00();
    virtual void unk01();
    virtual void Invoke(void*& argument); // slot 2
};

struct Function
{
    void std_Func_class_operator_call_BSScript_Object_BSScriptInternalVirtualMachine(void* argument);

    uint8_t             unk00[0x18];
    Callable* impl; // 0x18
};

// std::function call operator: throws bad_function_call when empty.
void Function::std_Func_class_operator_call_BSScript_Object_BSScriptInternalVirtualMachine(void* argument)
{
    if (!impl)
    {
        std::_Xbad_function_call();
    }
    impl->Invoke(argument);
}
}   // namespace ns_std_Func_class_operator_call_BSScript_Object_BSScriptInternalVirtualMachine

// @f4 0x14275dea0
namespace ns_std_Func_class_operator_call_BSScriptInternalVirtualMachine {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void std_Func_class_operator_call_BSScriptInternalVirtualMachine(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace ns_std_Func_class_operator_call_BSScriptInternalVirtualMachine

// @f4 0x14275dec0
namespace ns_std_default_delete_operator_call_BSScript_Internal_VirtualMachine_PendingLatentReturn {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct Object {
    char pad00[8];
    char member[8];  // 08
};
void BSScript_Variable_Cleanup(void* member);

// Deletes the object: destroys its member at +8 (BSScript_Variable_Cleanup), then frees it on the engine heap.
void std_default_delete_operator_call_BSScript_Internal_VirtualMachine_PendingLatentReturn(void* self, Object* object)
{
    if (object) {
        BSScript_Variable_Cleanup(object->member);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
}
}   // namespace ns_std_default_delete_operator_call_BSScript_Internal_VirtualMachine_PendingLatentReturn

// @f4 0x14275df10
namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_BSScriptInternalVirtualMachine {
void BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_5(void*, void*);

bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_BSScriptInternalVirtualMachine(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_5(*(void**)apArg1, apArg3);
    return true;
}
}   // namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_BSScriptInternalVirtualMachine

// @f4 0x14275df30
namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_u_int64_BSTSmallSharedArray_BSScript_Internal_AttachedScript {
void BSTSmallSharedArray_BSScript_Internal_AttachedScript_operator_assign(void*, void*);

bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_u_int64_BSTSmallSharedArray_BSScript_Internal_AttachedScript(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmallSharedArray_BSScript_Internal_AttachedScript_operator_assign(*(void**)apArg1, apArg3);
    return true;
}
}   // namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_u_int64_BSTSmallSharedArray_BSScript_Internal_AttachedScript

// @f4 0x14275df50
namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_BSScriptInternalVirtualMachine_2 {
void BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_2(void*, void*);

bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_BSScriptInternalVirtualMachine_2(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_2(*(void**)apArg1, apArg3);
    return true;
}
}   // namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_BSScriptInternalVirtualMachine_2

// @f4 0x14275e1b0
namespace ns_BSScript_Internal_BuildReloadListFunctor_operator_call {
void BSScript_Internal_BuildReloadListFunctor_ProcessType();

int BSScript_Internal_BuildReloadListFunctor_operator_call()
{
    BSScript_Internal_BuildReloadListFunctor_ProcessType();
    return 1;
}
}   // namespace ns_BSScript_Internal_BuildReloadListFunctor_operator_call

// @f4 0x14275e1d0
namespace ns_BSScript_Internal_CollectObjectTypesFunctor_operator_call {
uint64_t BSFixedString_operator_assign_BSFixedString(uint64_t, uint64_t, uint64_t, uint32_t);

uint32_t BSScript_Internal_CollectObjectTypesFunctor_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x8);
    BSFixedString_operator_assign_BSFixedString(value3 + (static_cast<uint64_t>(value2) * 8), arg2, value3, value2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x8) + 1);
    return 1;
}
}   // namespace ns_BSScript_Internal_CollectObjectTypesFunctor_operator_call

// @f4 0x14275e200
namespace ns_BSScript_Internal_DeadlockedStacksCollectionFunctor_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* get() const { return pObject; }

    T* pObject;
};

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& arItem);
};

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::Stack: its state at 0x68, its id at 0x80)
    class Stack
    {
    public:
        char cData00[0x68];
        uint32_t uiState;            // 0x68
        char cData6C[0x80 - 0x6c];
        uint32_t uiStackID;          // 0x80
    };

    namespace Internal
    {
        class IFuncCallQuery;

        // src: PC_PDB_2019 (SuspendedStack, 16 bytes)
        struct SuspendedStack
        {
            BSTSmartPointer<Stack> pStack;                    // 0x00
            BSTSmartPointer<IFuncCallQuery> pFuncCallQuery;   // 0x08
        };

        // src: reasoned (a B-tree set of stack IDs: 8 keys and 9 children per node)
        class StackIDSet
        {
        public:
            struct Node
            {
                uint32_t Keys[8];        // 0x00
                Node* Children[9];       // 0x20
                uint32_t uiCount;        // 0x68
            };

            bool Contains(uint32_t auiKey) const
            {
                for (const Node* pNode = pRoot; pNode; )
                {
                    const uint32_t uiCount = pNode->uiCount;
                    uint32_t uiLow = 0;
                    uint32_t uiHigh = uiCount;
                    while (uiLow < uiHigh)
                    {
                        const uint32_t uiMiddle = (uiLow + uiHigh) >> 1;
                        if (auiKey <= pNode->Keys[uiMiddle])
                            uiHigh = uiMiddle;
                        else
                            uiLow = uiMiddle + 1;
                    }
                    if (uiHigh < uiCount && pNode->Keys[uiHigh] == auiKey)
                        return true;
                    pNode = pNode->Children[uiHigh];
                }
                return false;
            }

            char cSetData[0x10];
            Node* pRoot;                 // 0x10
        };
        namespace
        {
            // Collects the suspended stacks that are in the set and still running (and marks them for removal).
            // src: PC_PDB_2019 (anonymous DeadlockedStacksCollectionFunctor)
            class DeadlockedStacksCollectionFunctor
            {
            public:
                BSContainer::ForEachResult operator()(const SuspendedStack& akCurStack, bool& arbRemove);

                const StackIDSet* pWaiting;                                  // 0x00
                BSTArray<SuspendedStack, BSScrapArrayAllocator> Deadlocked;  // 0x08
            };

            // src: PC_PDB_2019 0x14275e200
            BSContainer::ForEachResult DeadlockedStacksCollectionFunctor::operator()(const SuspendedStack& akCurStack, bool& arbRemove)
            {
                const Stack* pStack = akCurStack.pStack.get();
                arbRemove = pStack && pWaiting->Contains(pStack->uiStackID) && pStack->uiState != 0;
                if (arbRemove)
                    Deadlocked.Add(akCurStack);
                return BSContainer::kContinue;
            }
        }
    }
}
}   // namespace ns_BSScript_Internal_DeadlockedStacksCollectionFunctor_operator_call

// @f4 0x14275e2d0
namespace ns_BSScript_Internal_DumpEmptyWaitingCallsFunctor_operator_call_BSScript_Internal_FunctionMessage {
struct LoadedAsset
{
    uint32_t State() const
    {
        return ReadField(0x58);
    }

    uint32_t Id() const
    {
        return ReadField(0x80);
    }

private:
    uint32_t ReadField(size_t offset) const
    {
        const uint8_t* base = reinterpret_cast<const uint8_t*>(this);
        return *reinterpret_cast<const uint32_t*>(base + offset);
    }
};

struct SourceStream;
struct AssetContext;
struct AssetIdTable;

struct AssetEvent
{
    uint32_t kind;
    LoadedAsset* asset;
    SourceStream* stream;
};

struct AssetVisitor
{
    AssetIdTable* visited;
    AssetContext* context;

    int BSScript_Internal_DumpEmptyWaitingCallsFunctor_operator_call_BSScript_Internal_FunctionMessage(const AssetEvent& event);
};

void BSTBTreePolicy_SetAtImpl_u_int_u_int(AssetIdTable* table, const uint32_t& key, const uint32_t& value);
void BSScript_Stack_DumpDebugInfo_BSScriptStack(LoadedAsset* asset, SourceStream* const& stream, AssetContext* context);

int AssetVisitor::BSScript_Internal_DumpEmptyWaitingCallsFunctor_operator_call_BSScript_Internal_FunctionMessage(const AssetEvent& event)
{
    if (event.kind == 1 && event.asset->State() == 0)
    {
        const uint32_t id = event.asset->Id();
        BSTBTreePolicy_SetAtImpl_u_int_u_int(visited, id, id);
        BSScript_Stack_DumpDebugInfo_BSScriptStack(event.asset, event.stream, context);
    }
    return 1;
}
}   // namespace ns_BSScript_Internal_DumpEmptyWaitingCallsFunctor_operator_call_BSScript_Internal_FunctionMessage

// @f4 0x14275e330
namespace ns_BSScript_Internal_DumpEmptyWaitingCallsFunctor_operator_call_BSScript_Internal_SuspendedStack {
uint64_t BSTBTreePolicy_SetAtImpl_u_int_u_int(uint64_t, uint64_t, uint64_t);
uint64_t BSScript_Stack_DumpDebugInfo_BSScriptStack(uint64_t, uint64_t, uint64_t);

uint32_t BSScript_Internal_DumpEmptyWaitingCallsFunctor_operator_call_BSScript_Internal_SuspendedStack(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x58);
    if (value2 != 0) {
        return 1;
    }
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value1 + 0x80);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = value3;
    BSTBTreePolicy_SetAtImpl_u_int_u_int(value4, reinterpret_cast<uintptr_t>(&outputValue1), reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg2);
    BSScript_Stack_DumpDebugInfo_BSScriptStack(value8, arg2 + 0x8, value7);
    return 1;
}
}   // namespace ns_BSScript_Internal_DumpEmptyWaitingCallsFunctor_operator_call_BSScript_Internal_SuspendedStack

// @f4 0x14275e390
namespace ns_BSScript_Internal_DumpRunningStacksFunctor_operator_call {
namespace BSContainer
{
enum ForEachResult
{
	kStop = 0,
	kContinue = 1
};
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer
{
public:
	T* pPtr;
};

namespace BSScript
{
class ErrorLogger;

class Stack
{
public:
	void DumpDebugInfo(ErrorLogger& arLogger) const; // src: PC_PDB_2019
};

// A B-tree of keys: every node holds up to eight sorted keys and one more child than keys.
// src: reasoned (the engine's BSTBTreePolicy, of which only the search is modelled here)
template <class Key>
class BSTBTree
{
public:
	struct Node
	{
		Key keys[8];
		Node* children[9];
		unsigned int uiCount;
	};

	struct NoOpFunctor
	{
		void operator()(const Key&) const {}
	};

	// Walks down from apNode: a binary search for the first key that is not below arKey, then either a hit
	// (the functor gets the stored key) or the child at that position.
	// src: PC_PDB_2019 (BSTBTreePolicy::Search<NoOpFunctor>; its kept copy for unsigned int keys is 0x14022a780)
	template <class Functor>
	static bool Search(const Node* apNode, const Key& arKey, Functor& arFunctor)
	{
		do
		{
			const unsigned int uiCount = apNode->uiCount;
			unsigned int uiLow = 0;
			unsigned int uiHigh = uiCount;
			while (uiLow < uiHigh)
			{
				const unsigned int uiMid = (uiLow + uiHigh) >> 1;
				if (arKey <= apNode->keys[uiMid])
				{
					uiHigh = uiMid;
				}
				else
				{
					uiLow = uiMid + 1;
				}
			}
			if (uiHigh < uiCount && apNode->keys[uiHigh] == arKey)
			{
				arFunctor(apNode->keys[uiHigh]);
				return true;
			}
			apNode = apNode->children[uiHigh];
		} while (apNode);
		return false;
	}

	char pad[0x10];
	Node* m_pRoot;

	// src: reasoned
	bool Contains(const Key& arKey) const
	{
		NoOpFunctor kFunctor;
		if (!m_pRoot)
		{
			return false;
		}
		return Search(m_pRoot, arKey, kFunctor);
	}
};

namespace Internal
{
namespace
{
// Dumps every stack that is not in the set of stacks already dumped.
class DumpRunningStacksFunctor
{
public:
	const BSTBTree<unsigned int>* pDumpedStacks; // src: reasoned
	ErrorLogger* pLogger;                        // src: reasoned

	BSContainer::ForEachResult operator()(
		unsigned int auiStackID,
		const BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>& akStack);
};

// src: PC_PDB_2019 0x14275e390
BSContainer::ForEachResult DumpRunningStacksFunctor::operator()(
	unsigned int auiStackID,
	const BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>& akStack)
{
	if (!pDumpedStacks->Contains(auiStackID))
	{
		akStack.pPtr->DumpDebugInfo(*pLogger);
	}
	return BSContainer::kContinue;
}
}
}
}
}   // namespace ns_BSScript_Internal_DumpRunningStacksFunctor_operator_call

// @f4 0x14275e440
namespace ns_BSScript_Internal_PreSaveFunctor_operator_call_BSScript_Internal_FunctionMessage {
uint64_t BSScript_Internal_IFuncCallQuery_PreSave(uint64_t, uint64_t);

uint32_t BSScript_Internal_PreSaveFunctor_operator_call_BSScript_Internal_FunctionMessage(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    BSScript_Internal_IFuncCallQuery_PreSave(value1, value2);
    return 1;
}
}   // namespace ns_BSScript_Internal_PreSaveFunctor_operator_call_BSScript_Internal_FunctionMessage

// @f4 0x14275e470
namespace ns_BSScript_Internal_PreSaveFunctor_operator_call_BSScript_Internal_SuspendedStack {
struct Source {
    char pad00[8];
    void* target;  // 08
};
void BSScript_Internal_IFuncCallQuery_PreSave(void* target, void* value);

// Runs BSScript_Internal_IFuncCallQuery_PreSave on the source's target at +8 (if any); answers 1.
uint32_t BSScript_Internal_PreSaveFunctor_operator_call_BSScript_Internal_SuspendedStack(void** value, Source* source)
{
    void* target = source->target;
    if (target) {
        BSScript_Internal_IFuncCallQuery_PreSave(target, *value);
    }
    return 1;
}
}   // namespace ns_BSScript_Internal_PreSaveFunctor_operator_call_BSScript_Internal_SuspendedStack

// @f4 0x14275e4a0
namespace ns_BSScript_Internal_PreSaveFunctor_operator_call_BSScriptInternalVirtualMachine {
uint64_t BSScript_Array_PreSave(uint64_t, uint64_t);

uint32_t BSScript_Internal_PreSaveFunctor_operator_call_BSScriptInternalVirtualMachine(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x18) + 1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value2 == 0) {
        return 1;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    BSScript_Array_PreSave(value2, value3);
    return 1;
}
}   // namespace ns_BSScript_Internal_PreSaveFunctor_operator_call_BSScriptInternalVirtualMachine

// @f4 0x14275e4d0
namespace ns_BSScript_Internal_PreSaveFunctor_operator_call_BSScriptInternalVirtualMachine_2 {
uint64_t BSScript_Object_PreSave(uint64_t, uint64_t);

uint32_t BSScript_Internal_PreSaveFunctor_operator_call_BSScriptInternalVirtualMachine_2(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    BSScript_Object_PreSave(value1, value2);
    return 1;
}
}   // namespace ns_BSScript_Internal_PreSaveFunctor_operator_call_BSScriptInternalVirtualMachine_2

// @f4 0x14275e500
namespace ns_BSScript_Internal_PreSaveFunctor_operator_call_BSScriptInternalVirtualMachine_3 {
uint64_t BSScript_Struct_PreSave(uint64_t, uint64_t);

uint32_t BSScript_Internal_PreSaveFunctor_operator_call_BSScriptInternalVirtualMachine_3(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x14) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x14) + 1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value2 == 0) {
        return 1;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    BSScript_Struct_PreSave(value2, value3);
    return 1;
}
}   // namespace ns_BSScript_Internal_PreSaveFunctor_operator_call_BSScriptInternalVirtualMachine_3

// @f4 0x14275e530
namespace ns_BSScript_Internal_PreSaveFunctor_operator_call_BSScript_Internal_AttachedScript {
uint64_t BSScript_Object_PreSave(uint64_t, uint64_t);

uint32_t BSScript_Internal_PreSaveFunctor_operator_call_BSScript_Internal_AttachedScript(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) + 1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    if ((value2 & 0xfffffffffffffffeULL) == 0) {
        return 1;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    BSScript_Object_PreSave((value2 & 0xfffffffffffffffeULL), value3);
    return 1;
}
}   // namespace ns_BSScript_Internal_PreSaveFunctor_operator_call_BSScript_Internal_AttachedScript

// @f4 0x14275e560
namespace ns_BSScript_Internal_PreSaveFunctor_operator_call_BSScriptInternalVirtualMachine_4 {
struct Context {
    void* first;   // 00
    void* second;  // 08
};
void BSScript_Stack_PreSave(void* target, void* first, void* second);

// Runs BSScript_Stack_PreSave on the target the third argument holds (if any); answers 1.
uint32_t BSScript_Internal_PreSaveFunctor_operator_call_BSScriptInternalVirtualMachine_4(Context* context, void* unused, void** target)
{
    void* object = *target;
    if (object) {
        BSScript_Stack_PreSave(object, context->first, context->second);
    }
    return 1;
}
}   // namespace ns_BSScript_Internal_PreSaveFunctor_operator_call_BSScriptInternalVirtualMachine_4

// @f4 0x14275e590
namespace ns_BSScript_Internal_PreSaveFunctor_operator_call_u_int64_BSTSmallSharedArray_BSScript_Internal_AttachedScript {
namespace BSContainer
{
    enum ForEachResult
    {
        kContinue = 1  // src: reasoned name
    };
}

namespace BSScript
{
    class IVMSaveLoadInterface;

    class Object
    {
    public:
        void PreSave(IVMSaveLoadInterface& saveLoad) const;
    };

    namespace Internal
    {
        class AttachedScript
        {
        public:
            const Object* operator->() const
            {
                return reinterpret_cast<const Object*>(taggedObject & ~uintptr_t(1));
            }

            operator bool() const { return operator->() != nullptr; }

        private:
            uintptr_t taggedObject;  // src: reasoned name
        };
    }
}

template <class T>
class BSTSmallSharedArray
{
public:
    unsigned int uiSize;
    union
    {
        T* pExternalStorage;
        T InternalStorage;
    };
};

namespace BSScript
{
    namespace Internal
    {
        namespace
        {
            struct PreSaveFunctor
            {
                IVMSaveLoadInterface* saveLoad;  // src: reasoned name
                void* saveContext;               // src: reasoned name
                unsigned int scriptCount;        // src: reasoned name

                BSContainer::ForEachResult operator()(
                    unsigned __int64, const BSTSmallSharedArray<AttachedScript>& aList);
            };

            // src: PC_PDB_2019 0x14275e590
            BSContainer::ForEachResult PreSaveFunctor::operator()(
                unsigned __int64, const BSTSmallSharedArray<AttachedScript>& aList)
            {
                const AttachedScript* scripts =
                    aList.uiSize > 1 ? aList.pExternalStorage : &aList.InternalStorage;

                for (unsigned int index = 0; index < aList.uiSize; ++index)
                {
                    ++scriptCount;
                    const AttachedScript& script = scripts[index];
                    if (script)
                        script->PreSave(*saveLoad);
                }

                return BSContainer::kContinue;
            }
        }
    }
}
}   // namespace ns_BSScript_Internal_PreSaveFunctor_operator_call_u_int64_BSTSmallSharedArray_BSScript_Internal_AttachedScript

// @f4 0x14275e600
namespace ns_BSScript_Internal_PreSaveFunctor_operator_call_BSScriptInternalVirtualMachine_5 {
uint64_t BSScript_Internal_EventRelay_PreSave(uint64_t, uint64_t);

uint32_t BSScript_Internal_PreSaveFunctor_operator_call_BSScriptInternalVirtualMachine_5(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    BSScript_Internal_EventRelay_PreSave(value1, value2);
    return 1;
}
}   // namespace ns_BSScript_Internal_PreSaveFunctor_operator_call_BSScriptInternalVirtualMachine_5

// @f4 0x14275e630
namespace ns_BSScript_Internal_RemoveAllEventRelaysFunctor_operator_call {
// Step callback: advances the object (BSScript_Internal_EventRelay_RemoveAllRelays with the context's first value) and reports through `done`
// whether it has finished (its two counters at +0x14/+0x18 agree, or there is no object). Always returns 1.
// Real names unknown.

struct Object
{
    char unk00[0x14];
    uint32_t position;   // 14
    uint32_t end;        // 18
};

void BSScript_Internal_EventRelay_RemoveAllRelays(Object* object, void* value);

struct Context
{
    void* value;   // 00
};

int32_t BSScript_Internal_RemoveAllEventRelaysFunctor_operator_call(Context* context, void* unused, Object** object, bool* done)
{
    if (*object) {
        BSScript_Internal_EventRelay_RemoveAllRelays(*object, context->value);
        if (*object && (*object)->position - (*object)->end != 0) {
            *done = false;
            return 1;
        }
    }
    *done = true;
    return 1;
}
}   // namespace ns_BSScript_Internal_RemoveAllEventRelaysFunctor_operator_call

// @f4 0x14275ebd0
namespace ns_BSScript_Internal_WriteDetachedObjectTableFunctor_operator_call {
// src: PDB name in the pack (BSScript/BSScriptInternalVirtualMachine.cpp)

extern __declspec(thread) uint32_t etMemContextS_2;   // the thread's memory context
extern const char string_3247[];                  // format string for the error message

int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiSaved(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiSaved; }

    uint32_t uiSaved;
};

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arString);
    const char* QString() const;

    const char* pData;
};

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0
    };

    enum SeekMode
    {
    };
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSStorage
{
public:
    struct StreamBuffer
    {
        char* pStart;      // 00
        char* pEnd;        // 08
        char* pCurrent;    // 10
    };

    virtual ~BSStorage();
    virtual size_t GetSize() const;
    virtual size_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(size_t auiOffset, BSStorageDefs::SeekMode aeMode) const;
    virtual BSStorageDefs::ErrorCode Read(size_t auiBytes, char* apBuffer) const;
    virtual BSStorageDefs::ErrorCode Write(size_t auiBytes, const char* apBuffer);

    template <class T>
    __forceinline bool SaveData(T aData)
    {
        if (bUseStreamBuffer && pStreamBuffer)
        {
            if (PrepareStreamBuffer(sizeof(T)) != BSStorageDefs::kSuccess)
                return false;
            StreamBuffer* pBuffer = pStreamBuffer;
            *(T*)pBuffer->pCurrent = aData;
            pBuffer->pCurrent += sizeof(T);
            return true;
        }
        return Write(sizeof(T), (const char*)&aData) == BSStorageDefs::kSuccess;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t auiBytes);

public:
    uint32_t uiRefCount;            // 08
    StreamBuffer* pStreamBuffer;    // 10
    bool bUseStreamBuffer;          // 18
};

class BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->iRefCount);
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->iRefCount);
    }
    ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement(&pPtr->iRefCount) == 0)
            delete pPtr;
    }
    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};


namespace BSScript
{
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo();

        long iRefCount;         // 08
        BSFixedString sName;    // 10
    };

    class Object
    {
    public:
        uint32_t uiFlags;                                // 00
        ObjectTypeInfo* GetTypeInfo() const { return spTypeInfo.pPtr; }

        BSTSmartPointer<ObjectTypeInfo> spTypeInfo;      // 08
    };

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual const char* GetErrorMsgAsString() const = 0;
    };

    namespace ErrorLogger
    {
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };
    }

    namespace Internal
    {
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T aMessage) : kMessage(aMessage) {}
            virtual const char* GetErrorMsgAsString() const;

            T kMessage;                       // 08
            mutable BSFixedString sCached;    // 10
        };

        class WritableStringTable
        {
        public:
            bool WriteString(BSStorage& arStorage, const BSFixedString& arString) const;
        };
    }
}

namespace BSScript
{
    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
        virtual void VirtualFunction01();
        virtual void VirtualFunction02();
        virtual void VirtualFunction03();
        virtual void VirtualFunction04();
        virtual void VirtualFunction05();
        virtual void VirtualFunction06();
        virtual void VirtualFunction07();
        virtual uint64_t GetSaveHandleForObject(const Object* apObject) const;
        virtual void VirtualFunction09();
        virtual void VirtualFunction10();
        virtual void VirtualFunction11();
        virtual void VirtualFunction12();
        virtual void VirtualFunction13();
        virtual void VirtualFunction14();
        virtual void VirtualFunction15();
        virtual void VirtualFunction16();
        virtual void VirtualFunction17();
        virtual void VirtualFunction18();
        virtual const Internal::WritableStringTable* GetWritableStringTable() const;
    };

    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        virtual void VirtualFunction01();
        virtual void VirtualFunction02();
        virtual void VirtualFunction03();
        virtual void VirtualFunction04();
        virtual void VirtualFunction05();
        virtual void VirtualFunction06();
        virtual void VirtualFunction07();
        virtual void VirtualFunction08();
        virtual void VirtualFunction09();
        virtual void VirtualFunction10();
        virtual void VirtualFunction11();
        virtual void VirtualFunction12();
        virtual void VirtualFunction13();
        virtual void VirtualFunction14();
        virtual void VirtualFunction15();
        virtual void VirtualFunction16();
        virtual void VirtualFunction17();
        virtual void VirtualFunction18();
        virtual void VirtualFunction19();
        virtual void VirtualFunction20();
        virtual void VirtualFunction21();
        virtual void VirtualFunction22();
        virtual void VirtualFunction23();
        virtual void VirtualFunction24();
        virtual void VirtualFunction25();
        virtual void VirtualFunction26();
        virtual void VirtualFunction27();
        virtual void VirtualFunction28();
        virtual void VirtualFunction29();
        virtual void VirtualFunction30();
        virtual void VirtualFunction31();
        virtual void VirtualFunction32();
        virtual void VirtualFunction33();
        virtual void VirtualFunction34();
        virtual void VirtualFunction35();
        virtual void VirtualFunction36();
        virtual void VirtualFunction37();
        virtual void VirtualFunction38();
        virtual void VirtualFunction39();
        virtual void VirtualFunction40();
        virtual void VirtualFunction41();
        virtual void VirtualFunction42();
        virtual void VirtualFunction43();
        virtual void VirtualFunction44();
        virtual void VirtualFunction45();
        virtual void VirtualFunction46();
        virtual void VirtualFunction47();
        virtual void VirtualFunction48();
        virtual void VirtualFunction49();
        virtual void VirtualFunction50();
        virtual void VirtualFunction51();
        virtual void VirtualFunction52();
        virtual void VirtualFunction53();
        virtual void VirtualFunction54();
        virtual void VirtualFunction55();
        virtual void VirtualFunction56();
        virtual void VirtualFunction57();
        virtual void VirtualFunction58();
        virtual void VirtualFunction59();
        virtual void VirtualFunction60();
        virtual void PostCachedErrorToLogger(const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity) const;
    };

    namespace Internal
    {
        namespace
        {
            class WriteDetachedObjectTableFunctor
            {
            public:
                BSContainer::ForEachResult operator()(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& akObj) throw();

                BSStorage* pStorage;                    // 00
                IVMSaveLoadInterface* pSaveLoad;        // 08
                IVirtualMachine* pVM;                   // 10
                bool bSuccess;                          // 18
            };

            BSContainer::ForEachResult WriteDetachedObjectTableFunctor::operator()(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& akObj) throw()
            {
                BSFixedString sTypeName;
                uint64_t uiHandle = 0;
                if (akObj)
                {
                    uiHandle = pSaveLoad->GetSaveHandleForObject(akObj.pPtr);
                    ObjectTypeInfo* pTypeInfo = akObj->GetTypeInfo();
                    if (pTypeInfo)
                    {
                        BSTSmartPointer<ObjectTypeInfo> spTypeInfo(pTypeInfo);
                        sTypeName = spTypeInfo->sName;
                    }
                }

                bSuccess = bSuccess && pStorage->SaveData(uiHandle);
                bSuccess = bSuccess && pSaveLoad->GetWritableStringTable()->WriteString(*pStorage, sTypeName);
                if (!bSuccess)
                {
                    MemoryContextScope kScope(0x12);
                    char acBuffer[1024];
                    FormatTextBuffer(acBuffer, sizeof(acBuffer), string_3247, sTypeName.QString());
                    const IVirtualMachine* pLogger = pVM;
                    pLogger->PostCachedErrorToLogger(CachedErrorMessageImpl<char*>(acBuffer), ErrorLogger::kError);
                }
                return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
            }
        }
    }
}
}   // namespace ns_BSScript_Internal_WriteDetachedObjectTableFunctor_operator_call

// @f4 0x14275edc0
namespace ns_BSScript_Internal_WriteEventRelayFunctor_operator_call {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
    void* m10; // +0x10
    unsigned char m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual unsigned char vf2(void*, void*);
};

struct Object3
{
    void* m0; // +0x0
};

unsigned char BSScript_Internal_EventRelay_Save(void*, void*, void*);

unsigned int BSScript_Internal_WriteEventRelayFunctor_operator_call(Object* apArg1, void* apArg2, Object3* apArg3)
{
    int value;
    int value2;
    if (apArg1->m18 != 0)
    {
        if ((apArg1->m8->vf2(apArg1->m0, apArg2)) != 0)
        {
            value = 0 + 1;
            goto L_3e;
        }
    }
    value = 0;
    L_3e: ;
    apArg1->m18 = value;
    value2 = 0 + 1;
    if ((uint8_t)value == 0 || (BSScript_Internal_EventRelay_Save(apArg3->m0, apArg1->m0, apArg1->m10)) == 0)
    {
        value2 = 0;
    }
    apArg1->m18 = value2;
    return ((uint8_t)value2 != 0);
}
}   // namespace ns_BSScript_Internal_WriteEventRelayFunctor_operator_call

// @f4 0x14275ee40
namespace ns_BSScript_Internal_WriteFunctionMsgFunctor_operator_call {
struct DataRecord;
struct SaveStream;
struct SaveContext;

bool BSScript_Internal_FunctionMessage_WriteMessage(const DataRecord* record, SaveStream* stream, SaveContext* context);

enum VisitResult
{
    kStop,
    kContinue
};

struct RecordWriter
{
    SaveStream* stream;
    SaveContext* context;
    bool success;

    VisitResult BSScript_Internal_WriteFunctionMsgFunctor_operator_call(const DataRecord* record);
};

VisitResult RecordWriter::BSScript_Internal_WriteFunctionMsgFunctor_operator_call(const DataRecord* record)
{
    success = success && BSScript_Internal_FunctionMessage_WriteMessage(record, stream, context);
    return success ? kContinue : kStop;
}
}   // namespace ns_BSScript_Internal_WriteFunctionMsgFunctor_operator_call

// @f4 0x14275f150
namespace ns_BSScript_Internal_WriteObjectTableFunctor_operator_call {
// The five captured quadwords shared by the visitor and its copy.  src: reasoned name
struct VisitorBase
{
    uint64_t m_auCapture[5];  // 0x00
};

// The visitor the caller passes in.  src: reasoned name
struct Visitor
{
    VisitorBase m_kBase;      // 0x00
    bool m_bResult;           // 0x28
};

// The visitor copy with the run context.  src: reasoned name
struct VisitorCopy
{
    VisitorBase m_kBase;      // 0x00
    void* m_pContext;         // 0x28
    bool m_bState;            // 0x30
};

// The small array of 8-byte elements.  src: reasoned name
struct SmallArray
{
    uint32_t m_uiCount;       // 0x00
    union
    {
        uint64_t m_auInline[1];  // 0x08
        uint64_t* m_pData;       // 0x08
    };
};

// Invokes the visitor for each element.  src: reasoned name
extern "C" int32_t BSScript_Internal_WriteObjectTableEntryFunctor_operator_call(VisitorCopy* pVisitor, const void* pElement);

// Visits each element of the small array.  src: reasoned name
int32_t BSScript_Internal_WriteObjectTableFunctor_operator_call(Visitor* pVisitor, void* pContext, SmallArray* pArray)
{
    VisitorCopy kCopy;
    kCopy.m_kBase = pVisitor->m_kBase;
    kCopy.m_pContext = pContext;
    kCopy.m_bState = true;

    uint64_t* pData = pArray->m_uiCount > 1 ? pArray->m_pData : pArray->m_auInline;
    int32_t iResult = 1;
    uint32_t i = 0;
    if (pArray->m_uiCount != 0)
    {
        do
        {
            if (iResult != 1)
                break;
            iResult = BSScript_Internal_WriteObjectTableEntryFunctor_operator_call(&kCopy, &pData[i]);
            ++i;
        } while (i < pArray->m_uiCount);
    }
    pVisitor->m_bResult = pVisitor->m_bResult && kCopy.m_bState;
    int32_t iReturn = pVisitor->m_bResult != 0;
    return iReturn;
}
}   // namespace ns_BSScript_Internal_WriteObjectTableFunctor_operator_call

// @f4 0x14275f220
namespace ns_BSScript_Internal_WriteObjectsFunctor_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

// src: PC_PDB_2019 (BSTSmallSharedArray<T>: the count, then one element in place or a pointer to the elements)
template <class T>
class BSTSmallSharedArray
{
public:
    const T* QData() const { return uiSize > 1 ? pExternalStorage : reinterpret_cast<const T*>(InternalStorage); }

    // Calls the functor on every element until it asks to stop.
    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& arFunctor) const
    {
        const T* pElements = QData();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (unsigned int i = 0; i < uiSize && eResult == BSContainer::kContinue; ++i)
            eResult = arFunctor(pElements[i]);
        return eResult;
    }

    unsigned int uiSize;                      // 0x00
    union
    {
        T* pExternalStorage;                  // 0x08
        unsigned char InternalStorage[8];
    };
};

class BSStorage;

namespace BSScript
{
    class Object;

    namespace Internal
    {
        class IVMSaveLoadInterface;

        // src: PC_PDB_2019 (AttachedScript: the script object, its low bit a flag)
        class AttachedScript
        {
        public:
            Object* QObject() const { return reinterpret_cast<Object*>(uiBits & ~static_cast<uint64_t>(1)); }

            uint64_t uiBits;
        };

        namespace
        {
            // Writes one script object of a handle (it carries the writer's four context pointers along).
            // src: PC_PDB_2019 (anonymous WriteSingleObjectFunctor)
            class WriteSingleObjectFunctor
            {
            public:
                WriteSingleObjectFunctor(void* apData0, void* apData8, void* apData10, void* apData18, uint64_t akObjHandle)
                    : pData0(apData0), pData8(apData8), pData10(apData10), pData18(apData18), uiHandle(akObjHandle), bSuccess(true)
                {
                }

                BSContainer::ForEachResult operator()(const AttachedScript& arScript)
                {
                    WriteObjectToDisk(arScript.QObject());
                    return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
                }

            private:
                void WriteObjectToDisk(const Object* apObject);

            public:
                void* pData0;      // 0x00
                void* pData8;      // 0x08
                void* pData10;     // 0x10
                void* pData18;     // 0x18
                uint64_t uiHandle; // 0x20
                bool bSuccess;     // 0x28
            };

            // Writes the script objects of every handle.
            // src: PC_PDB_2019 (anonymous WriteObjectsFunctor)
            class WriteObjectsFunctor
            {
            public:
                BSContainer::ForEachResult operator()(uint64_t akObjHandle, const BSTSmallSharedArray<AttachedScript>& akList);

                void* pData0;      // 0x00
                void* pData8;      // 0x08
                void* pData10;     // 0x10
                void* pData18;     // 0x18
                bool bSuccess;     // 0x20
            };

            // src: PC_PDB_2019 0x14275f220
            BSContainer::ForEachResult WriteObjectsFunctor::operator()(uint64_t akObjHandle, const BSTSmallSharedArray<AttachedScript>& akList)
            {
                WriteSingleObjectFunctor kfunctor(pData0, pData8, pData18, pData10, akObjHandle);
                akList.ForEach(kfunctor);
                bSuccess = bSuccess && kfunctor.bSuccess;
                return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
            }
        }
    }
}
}   // namespace ns_BSScript_Internal_WriteObjectsFunctor_operator_call

// @f4 0x14275f2f0
namespace ns_BSScript_Internal_WriteSingleObjectFunctor_operator_call_BSScriptInternalVirtualMachine {
struct Object {
    char pad00[0x28];
    bool found;  // 28
};
void BSScript_Internal_WriteSingleObjectFunctor_WriteObjectToDisk(Object* object, void* value);

// Runs BSScript_Internal_WriteSingleObjectFunctor_WriteObjectToDisk for the value and answers the flag at +0x28.
bool BSScript_Internal_WriteSingleObjectFunctor_operator_call_BSScriptInternalVirtualMachine(Object* object, void** value)
{
    BSScript_Internal_WriteSingleObjectFunctor_WriteObjectToDisk(object, *value);
    return object->found != 0;
}
}   // namespace ns_BSScript_Internal_WriteSingleObjectFunctor_operator_call_BSScriptInternalVirtualMachine

// @f4 0x14275f310
namespace ns_BSScript_Internal_WriteSingleObjectFunctor_operator_call_BSScript_Internal_AttachedScript {
uint64_t BSScript_Internal_WriteSingleObjectFunctor_WriteObjectToDisk(uint64_t, uint64_t);

bool BSScript_Internal_WriteSingleObjectFunctor_operator_call_BSScript_Internal_AttachedScript(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    BSScript_Internal_WriteSingleObjectFunctor_WriteObjectToDisk(arg1, (value1 & 0xfffffffffffffffeULL));
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arg1 + 0x28);
    return value3 != static_cast<uint8_t>(0);
}
}   // namespace ns_BSScript_Internal_WriteSingleObjectFunctor_operator_call_BSScript_Internal_AttachedScript

// @f4 0x14275f7c0
namespace ns_BSScript_Internal_WriteSuspendedStackFunctor_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSStorage;

namespace BSScript
{
    class IVMSaveLoadInterface;

    namespace Internal
    {
        struct SuspendedStack
        {
            bool WriteStack(BSStorage& arStorage, const IVMSaveLoadInterface& arSaveLoad) const;
        };

        namespace
        {
            // src: PC_PDB_2019 (WriteSuspendedStackFunctor, fields reasoned from use)
            class WriteSuspendedStackFunctor
            {
            public:
                BSContainer::ForEachResult operator()(const SuspendedStack& akStack);

                BSStorage* pStorage;                       // 00
                const IVMSaveLoadInterface* pSaveLoad;     // 08
                bool bSuccess;                             // 10
            };

            // src: PC_PDB_2019 0x14275f7c0
            BSContainer::ForEachResult WriteSuspendedStackFunctor::operator()(const SuspendedStack& akStack)
            {
                bSuccess = bSuccess && akStack.WriteStack(*pStorage, *pSaveLoad);
                return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
            }
        }
    }
}
}   // namespace ns_BSScript_Internal_WriteSuspendedStackFunctor_operator_call

// @f4 0x14275f830
namespace ns_BSTCommonLLMessageQueue_scalar_deleting_dtor_BSScriptInternalVirtualMachine {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTCommonLLMessageQueue_BSScript_Internal_FunctionMessage_dtor(void*, int);

void* BSTCommonLLMessageQueue_scalar_deleting_dtor_BSScriptInternalVirtualMachine(void* apArg1, int apArg2)
{
    BSTCommonLLMessageQueue_BSScript_Internal_FunctionMessage_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTCommonLLMessageQueue_scalar_deleting_dtor_BSScriptInternalVirtualMachine

// @f4 0x14275f890
namespace ns_BSTCommonMessageQueue_scalar_deleting_dtor_BSScriptInternalVirtualMachine {
// The event sink's virtual table.
extern const void* const BSTMessageQueue_BSScript_Internal_FunctionMessage_vftable[];

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct TriggerEnterEventSink
{
    const void* const* vtable; // 0x00
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, TriggerEnterEventSink* object, int mode);

void* BSTCommonMessageQueue_scalar_deleting_dtor(TriggerEnterEventSink* sink, uint32_t flags)
{
    sink->vtable = BSTMessageQueue_BSScript_Internal_FunctionMessage_vftable;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, sink, 0);
    }
    return sink;
}
}   // namespace ns_BSTCommonMessageQueue_scalar_deleting_dtor_BSScriptInternalVirtualMachine

// @f4 0x14275f8e0
namespace ns_BSTCommonStaticMessageQueue_scalar_deleting_dtor_BSScriptInternalVirtualMachine {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

namespace BSScript { namespace Internal { struct SuspendedStack { char data[0x38]; }; } }

template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue() throw() {}
    virtual void Unk08();
};

template <class T, uint32_t N>
class BSTCommonStaticMessageQueue : public BSTMessageQueue<T>
{
public:
    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    virtual ~BSTCommonStaticMessageQueue() throw() { used = 0; }
    void* BSTCommonStaticMessageQueue_scalar_deleting_dtor_BSScriptInternalVirtualMachine(uint32_t flags);

    char pad08[0x1c80 - 0x08];
    uint64_t used;      // 0x1c80
};

typedef BSTCommonStaticMessageQueue<BSScript::Internal::SuspendedStack, 128> Queue;

void* Queue::BSTCommonStaticMessageQueue_scalar_deleting_dtor_BSScriptInternalVirtualMachine(uint32_t flags)
{
    this->Queue::~Queue();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSTCommonStaticMessageQueue_scalar_deleting_dtor_BSScriptInternalVirtualMachine

// @f4 0x14275f940
namespace ns_BSTFreeList_BSScript_Internal_FunctionMessage_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BSScript {
    namespace Internal {
        struct FunctionMessage;
    }
}

template <class T> class BSTFreeList;

// src: RTTI (.?AV?$BSTFreeList@UFunctionMessage@Internal@BSScript@@@@)
template <>
class BSTFreeList<BSScript::Internal::FunctionMessage> {
public:
    virtual ~BSTFreeList() {}
};

// src: RTTI (slot 0 of BSTFreeList<BSScript::Internal::FunctionMessage>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTFreeList<BSScript::Internal::FunctionMessage>* object, unsigned int flags)
{
    object->BSTFreeList<BSScript::Internal::FunctionMessage>::~BSTFreeList();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTFreeList_BSScript_Internal_FunctionMessage_scalar_deleting_dtor

// @f4 0x14275f990
namespace ns_BSTMessageQueue_BSScript_Internal_FunctionMessage_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BSScript {
    namespace Internal {
        struct FunctionMessage;
    }
}

template <class T> class BSTMessageQueue;

// src: RTTI (.?AV?$BSTMessageQueue@UFunctionMessage@Internal@BSScript@@@@)
template <>
class BSTMessageQueue<BSScript::Internal::FunctionMessage> {
public:
    virtual ~BSTMessageQueue() {}
};

// src: RTTI (slot 0 of BSTMessageQueue<BSScript::Internal::FunctionMessage>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTMessageQueue<BSScript::Internal::FunctionMessage>* object, unsigned int flags)
{
    object->BSTMessageQueue<BSScript::Internal::FunctionMessage>::~BSTMessageQueue();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTMessageQueue_BSScript_Internal_FunctionMessage_scalar_deleting_dtor

// @f4 0x14275f9e0
namespace ns_BSTMessageQueue_BSScript_Internal_SuspendedStack_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BSScript {
    namespace Internal {
        struct SuspendedStack;
    }
}

template <class T> class BSTMessageQueue;

// src: RTTI (.?AV?$BSTMessageQueue@USuspendedStack@Internal@BSScript@@@@)
template <>
class BSTMessageQueue<BSScript::Internal::SuspendedStack> {
public:
    virtual ~BSTMessageQueue() {}
};

// src: RTTI (slot 0 of BSTMessageQueue<BSScript::Internal::SuspendedStack>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTMessageQueue<BSScript::Internal::SuspendedStack>* object, unsigned int flags)
{
    object->BSTMessageQueue<BSScript::Internal::SuspendedStack>::~BSTMessageQueue();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTMessageQueue_BSScript_Internal_SuspendedStack_scalar_deleting_dtor

// @f4 0x14275fa30
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptInternalVirtualMachine {
class MemoryManager;

struct SharedScriptStorage {
    volatile long referenceCount;
};

struct SharedScriptStorageOwner {
    void* unknown00;
    SharedScriptStorage* storage;
    void* value;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void BSScript_Stack_dtor(SharedScriptStorage* storage);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// src: reasoned name from dropping shared script storage and optionally freeing its owner.
SharedScriptStorageOwner* DestroySharedScriptStorageOwner(SharedScriptStorageOwner* owner, uint32_t flags)
{
    SharedScriptStorage* storage = owner->storage;
    owner->value = nullptr;
    if (storage && _InterlockedDecrement(&storage->referenceCount) == 0) {
        BSScript_Stack_dtor(storage);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
    }
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, owner, false);
    }
    return owner;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptInternalVirtualMachine

// @f4 0x14275fae0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptInternalVirtualMachine_2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableEntry_dtor_BSScriptInternalVirtualMachine_2(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSScriptInternalVirtualMachine_2(void* apArg1, int apArg2)
{
    BSTScatterTableEntry_dtor_BSScriptInternalVirtualMachine_2(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptInternalVirtualMachine_2

// @f4 0x14275fb40
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptInternalVirtualMachine_3 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableDefaultKVStorage_dtor_BSScriptInternalVirtualMachine_3(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSScriptInternalVirtualMachine_3(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSTScatterTableDefaultKVStorage_dtor_BSScriptInternalVirtualMachine_3(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptInternalVirtualMachine_3

// @f4 0x14275fba0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptInternalVirtualMachine_4 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

struct Object2
{
    int m0; // +0x0
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSScript_Array_dtor(void*, int);

Object* BSTScatterTableEntry_scalar_deleting_dtor_BSScriptInternalVirtualMachine_4(Object* apArg1, int apArg2)
{
    Object2* value = apArg1->m8;
    apArg1->m18 = 0;
    if (value != 0)
    {
        if (_InterlockedDecrement((long*)&value->m0) == 0)
        {
            BSScript_Array_dtor(value, apArg2);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        }
    }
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptInternalVirtualMachine_4

// @f4 0x14275fc50
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptInternalVirtualMachine_5 {
// src: PC_PDB_2019 0x14275fc50
// BSScript/BSScriptInternalVirtualMachine.cpp
// BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<BSScript::Internal::AttachedScript>,
//                      BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

namespace BSScript
{
namespace Internal
{
struct AttachedScript
{
    // AttachedScript's `scalar deleting destructor', called with 0 to destroy the element in place.
    void* BSScript_Internal_AttachedScript_scalar_deleting_dtor(unsigned int uiFlags);

    void* pBoundScript;
};
}
}

// A shared array that stores a single element in place.
struct BSTSmallSharedArray_AttachedScript
{
    ~BSTSmallSharedArray_AttachedScript()
    {
        if (uiSize == 1)
            reinterpret_cast<BSScript::Internal::AttachedScript*>(&kData)->BSScript_Internal_AttachedScript_scalar_deleting_dtor(0);
    }

    unsigned int uiSize;
    union
    {
        BSScript::Internal::AttachedScript* pHeap;
        unsigned __int64 auiLocal[(sizeof(BSScript::Internal::AttachedScript) + 7) / 8];
    } kData;
};

struct AttachedScriptEntry
{
    ~AttachedScriptEntry() { pNext = 0; }

    unsigned __int64 kKey;
    BSTSmallSharedArray_AttachedScript kValue;
    AttachedScriptEntry* pNext;
};

void* BSTScatterTableEntry_scalar_deleting_dtor_BSScriptInternalVirtualMachine_5(AttachedScriptEntry* pEntry, unsigned int uiFlags)
{
    pEntry->~AttachedScriptEntry();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pEntry, false);
    return pEntry;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptInternalVirtualMachine_5

// @f4 0x14275fcc0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptInternalVirtualMachine_6 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableEntry_dtor_BSScriptInternalVirtualMachine_4(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSScriptInternalVirtualMachine_6(void* apArg1, int apArg2)
{
    BSTScatterTableEntry_dtor_BSScriptInternalVirtualMachine_4(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptInternalVirtualMachine_6

// @f4 0x14275fd20
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptInternalVirtualMachine_7 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSScript_Object_dtor(void*);
int BSScript_Object_DecRef(void*, int);

Object* BSTScatterTableEntry_scalar_deleting_dtor_BSScriptInternalVirtualMachine_7(Object* apArg1, int apArg2)
{
    void* value = apArg1->m8;
    apArg1->m10 = 0;
    if (value != 0)
    {
        int result = BSScript_Object_DecRef(value, apArg2);
        if (result == 0)
        {
            BSScript_Object_dtor(value);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        }
    }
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptInternalVirtualMachine_7

// @f4 0x14275fdd0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptInternalVirtualMachine_8 {
struct SharedBlock {
    long refCount;
};

struct OwnedBlock {
    void* field_00;
    SharedBlock* block;
    void* field_10;
};

struct HeapManager;

extern int MemoryManager_Instance_uiinitFence;
extern HeapManager MemoryManager_Instance_cbuffer;

void BSScript_Struct_dtor(SharedBlock* block);
void MemoryManager_UpdateInitState(HeapManager* heap, int* initState);
void MemoryManager_Deallocate(HeapManager* heap, void* memory, int alignment);

OwnedBlock* BSTScatterTableEntry_scalar_deleting_dtor_BSScriptInternalVirtualMachine_8(OwnedBlock* object, unsigned int flags)
{
    SharedBlock* block = object->block;
    object->field_10 = 0;
    if (block) {
        if (_InterlockedDecrement(&block->refCount) == 0) {
            BSScript_Struct_dtor(block);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptInternalVirtualMachine_8

// @f4 0x14275fe80
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptInternalVirtualMachine_9 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<unsigned___int64, unsigned___int64>: one slot of the hash table.
struct UInt64UInt64Entry {
    uint64_t key;
    uint64_t value;
    UInt64UInt64Entry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UInt64UInt64Entry* BSTScatterTableEntry_scalar_deleting_dtor_BSScriptInternalVirtualMachine_9(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UInt64UInt64Entry* UInt64UInt64Entry::BSTScatterTableEntry_scalar_deleting_dtor_BSScriptInternalVirtualMachine_9(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptInternalVirtualMachine_9

// @f4 0x14275fed0
namespace ns_BSTSmartPointer_scalar_deleting_dtor_BSScriptInternalVirtualMachine {
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class IntrusiveCountedObject {
public:
    virtual ~IntrusiveCountedObject();

    long refCount;  // 08
};

// src: modding community (BSTSmartPointer with the intrusive reference count: one counted reference)
struct IntrusiveCountedPointer {
    IntrusiveCountedObject* object;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one intrusively counted
// reference, written out). Drops the reference, deleting the object when it was the last, and returns the holder's
// memory to the engine heap when bit 0 of flags is set.
IntrusiveCountedPointer* BSTSmartPointer_scalar_deleting_dtor_BSScriptInternalVirtualMachine(IntrusiveCountedPointer* holder, uint32_t flags)
{
    IntrusiveCountedObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_BSScriptInternalVirtualMachine

// @f4 0x14275ff40
namespace ns_BSTSmartPointer_scalar_deleting_dtor_BSScriptInternalVirtualMachine_2 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct Object {
    void* member;  // 00
};
void BSTSmartPointerIntrusiveRefCount_BSScript_Internal_ScriptNode_Release(void* member);

// Destroys the object (BSTSmartPointerIntrusiveRefCount_BSScript_Internal_ScriptNode_Release on its member), freeing it on the engine heap when flags bit 0 is set.
Object* BSTSmartPointer_scalar_deleting_dtor_BSScriptInternalVirtualMachine_2(Object* object, uint32_t flags)
{
    BSTSmartPointerIntrusiveRefCount_BSScript_Internal_ScriptNode_Release(object->member);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_BSScriptInternalVirtualMachine_2

// @f4 0x14275ffa0
namespace ns_BSTStaticFreeList_scalar_deleting_dtor_BSScriptInternalVirtualMachine {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const BSTFreeList_BSScript_Internal_FunctionMessage_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* BSTStaticFreeList_scalar_deleting_dtor_BSScriptInternalVirtualMachine(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::BSTStaticFreeList_scalar_deleting_dtor_BSScriptInternalVirtualMachine(uint32_t flags)
{
    vftable = BSTFreeList_BSScript_Internal_FunctionMessage_vftable;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTStaticFreeList_scalar_deleting_dtor_BSScriptInternalVirtualMachine

// @f4 0x14275fff0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_0333d019 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_0333d019* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_0333d019* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_0333d019* CachedErrorMessageImpl_0333d019::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine

// @f4 0x142760060
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_2 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_03937cd3 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_03937cd3* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_03937cd3* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_03937cd3* CachedErrorMessageImpl_03937cd3::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_2

// @f4 0x1427600d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_3 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_09405778 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_09405778* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_09405778* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_09405778* CachedErrorMessageImpl_09405778::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_3

// @f4 0x142760140
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_4 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_19622272 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_19622272* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_19622272* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_19622272* CachedErrorMessageImpl_19622272::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_4

// @f4 0x1427601b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_5 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_199e09d3 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_199e09d3* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_199e09d3* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_199e09d3* CachedErrorMessageImpl_199e09d3::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_5

// @f4 0x142760220
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_6 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_1bea699f {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_1bea699f* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_1bea699f* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_1bea699f* CachedErrorMessageImpl_1bea699f::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_6

// @f4 0x142760290
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_7 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_305d2cc5 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_305d2cc5* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_305d2cc5* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_305d2cc5* CachedErrorMessageImpl_305d2cc5::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_7

// @f4 0x142760300
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_8 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_313bb608 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_313bb608* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_313bb608* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_313bb608* CachedErrorMessageImpl_313bb608::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_8

// @f4 0x142760370
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_9 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_3176f3e9 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_3176f3e9* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_3176f3e9* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_3176f3e9* CachedErrorMessageImpl_3176f3e9::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_9

// @f4 0x1427603e0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_10 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_37f8c676 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_37f8c676* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_37f8c676* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_37f8c676* CachedErrorMessageImpl_37f8c676::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_10

// @f4 0x142760450
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_11 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_3a565003 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_3a565003* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_3a565003* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_3a565003* CachedErrorMessageImpl_3a565003::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_11

// @f4 0x1427604c0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_12 {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSFixedString_dtor(void* member);
void BSScript_ICachedErrorMessage_dtor(void* self);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct CachedErrorMessageImpl {
    uint8_t prefix[0x10];
    uint8_t field_0x10;
};

// Destroys the member at offset 0x10, then the object itself, and frees its memory when the low flag bit is set.
void* BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine(CachedErrorMessageImpl* object, uint32_t flags)
{
    BSFixedString_dtor(&object->field_0x10);
    BSScript_ICachedErrorMessage_dtor(object);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_12

// @f4 0x142760530
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_13 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_48fecc7c {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_48fecc7c* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_48fecc7c* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_48fecc7c* CachedErrorMessageImpl_48fecc7c::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_13

// @f4 0x1427605a0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_14 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_523ce1a6 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_523ce1a6* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_523ce1a6* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_523ce1a6* CachedErrorMessageImpl_523ce1a6::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_14

// @f4 0x142760610
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_15 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_5b5da570 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_5b5da570* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_5b5da570* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_5b5da570* CachedErrorMessageImpl_5b5da570::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_15

// @f4 0x142760680
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_16 {
struct MemoryManager;
struct StringEntry;

struct FixedString
{
    StringEntry* entry;
};

struct CachedErrorMessage
{
    void* vtable;
    uint32_t referenceCount;
    FixedString message;

    CachedErrorMessage* BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_2(uint32_t deletionFlags);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSFixedString_dtor(FixedString* string);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

CachedErrorMessage* CachedErrorMessage::BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_2(uint32_t deletionFlags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_16

// @f4 0x1427606f0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_17 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_616ebea3 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_616ebea3* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_616ebea3* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_616ebea3* CachedErrorMessageImpl_616ebea3::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_17

// @f4 0x142760760
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_18 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_65ce5eb2 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_65ce5eb2* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_65ce5eb2* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_65ce5eb2* CachedErrorMessageImpl_65ce5eb2::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_18

// @f4 0x1427607d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_19 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_6c614d21 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_6c614d21* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_6c614d21* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_6c614d21* CachedErrorMessageImpl_6c614d21::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_19

// @f4 0x142760840
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_20 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_727d175a {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_727d175a* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_727d175a* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_727d175a* CachedErrorMessageImpl_727d175a::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_20

// @f4 0x1427608b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_21 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_7aa398cd {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_7aa398cd* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_7aa398cd* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_7aa398cd* CachedErrorMessageImpl_7aa398cd::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_21

// @f4 0x142760920
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_22 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_7ae6587c {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_7ae6587c* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_7ae6587c* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_7ae6587c* CachedErrorMessageImpl_7ae6587c::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_22

// @f4 0x142760990
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_23 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_7d3df9f8 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_7d3df9f8* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_7d3df9f8* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_7d3df9f8* CachedErrorMessageImpl_7d3df9f8::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_23

// @f4 0x142760a00
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_24 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_82258dc9 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_82258dc9* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_82258dc9* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_82258dc9* CachedErrorMessageImpl_82258dc9::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_24

// @f4 0x142760a70
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_25 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_86ddea8a {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_86ddea8a* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_86ddea8a* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_86ddea8a* CachedErrorMessageImpl_86ddea8a::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_25

// @f4 0x142760ae0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_26 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_897dc3f8 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_897dc3f8* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_897dc3f8* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_897dc3f8* CachedErrorMessageImpl_897dc3f8::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_26

// @f4 0x142760b50
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_27 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_8e322d14 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_8e322d14* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_8e322d14* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_8e322d14* CachedErrorMessageImpl_8e322d14::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_27

// @f4 0x142760bc0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_28 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_9455d53f {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_9455d53f* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_9455d53f* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_9455d53f* CachedErrorMessageImpl_9455d53f::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_28

// @f4 0x142760c30
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_29 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_94a0b9b0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_94a0b9b0* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_94a0b9b0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_94a0b9b0* CachedErrorMessageImpl_94a0b9b0::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_29

// @f4 0x142760ca0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_30 {
// Scalar deleting destructor of CachedErrorMessageImpl<lambda>.  // src: PDB 1.10.155
// Layout of the cached error message object.  // src: PDB 1.10.155
struct CachedErrorMessage
{
    const void* vftable;      // +0x00
    const char* Message;      // +0x08
    void* sCachedValue;       // +0x10 - BSFixedString is one pointer wide
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern "C" {
void BSFixedString_dtor(void* self);                        // BSFixedString destructor  // src: PDB 1.10.155
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* self);          // ICachedErrorMessage destructor  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);     // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void MemoryManager_Deallocate(void* buffer, void* p, bool free);  // MemoryManager::Deallocate  // src: PDB 1.10.155
}

CachedErrorMessage* BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_3(CachedErrorMessage* self, int flags)
{
    BSFixedString_dtor(&self->sCachedValue);
    BSScript_ICachedErrorMessage_dtor(self);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_30

// @f4 0x142760d10
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_31 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_9c72b51f {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_9c72b51f* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_9c72b51f* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_9c72b51f* CachedErrorMessageImpl_9c72b51f::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_31

// @f4 0x142760d80
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_32 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_be3baeb0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_be3baeb0* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_be3baeb0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_be3baeb0* CachedErrorMessageImpl_be3baeb0::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_32

// @f4 0x142760df0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_33 {
// Scalar deleting destructor of CachedErrorMessageImpl<lambda_c87d990ee709e3868efa4bc47e3f910c>, reached through
// the vtable. Tears down the member subobject and the base, then, when the low flag bit is set, releases the
// object through the shared heap.

struct CachedErrorMessageImpl {
    unsigned char base_00[0x10];
    unsigned char member_10[1];
};

void BSFixedString_dtor(void* subobject);
void BSScript_ICachedErrorMessage_dtor(void* base);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* block, int zero);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void* BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_4(CachedErrorMessageImpl* self, unsigned int flags) {
    BSFixedString_dtor(&self->member_10);
    BSScript_ICachedErrorMessage_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_33

// @f4 0x142760e60
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_34 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_d269bb3c {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_d269bb3c* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_d269bb3c* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_d269bb3c* CachedErrorMessageImpl_d269bb3c::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_34

// @f4 0x142760ed0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_35 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_d3213256 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_d3213256* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_d3213256* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_d3213256* CachedErrorMessageImpl_d3213256::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_35

// @f4 0x142760f40
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_36 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_ece9c0d9 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_ece9c0d9* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_ece9c0d9* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_ece9c0d9* CachedErrorMessageImpl_ece9c0d9::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_36

// @f4 0x142760fb0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_37 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_f8b52b4d {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_f8b52b4d* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_f8b52b4d* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_f8b52b4d* CachedErrorMessageImpl_f8b52b4d::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_37

// @f4 0x142761020
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_38 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_fb99de77 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_fb99de77* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_fb99de77* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_fb99de77* CachedErrorMessageImpl_fb99de77::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalVirtualMachine_38

// @f4 0x142761090
namespace ns_std_Func_impl_scalar_deleting_dtor_BSScriptInternalVirtualMachine {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_9[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_BSScriptInternalVirtualMachine(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_9;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BSScriptInternalVirtualMachine

// @f4 0x1427610e0
namespace ns_std_unique_ptr_scalar_deleting_dtor_BSScriptInternalVirtualMachine {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSScript_Variable_Cleanup(void*, int);

Object* std_unique_ptr_scalar_deleting_dtor_BSScriptInternalVirtualMachine(Object* apArg1, int apArg2)
{
    void* value5 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        void* value = apArg1->m0;
        BSScript_Variable_Cleanup(&apArg1->m0->m8, apArg2);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        value5 = value;
    }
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
}   // namespace ns_std_unique_ptr_scalar_deleting_dtor_BSScriptInternalVirtualMachine

// @f4 0x142761180
namespace ns_BSScript_Internal_AttachedScript_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void*, int*);
void MemoryManager_Deallocate(void*, void*, bool);
int BSScript_Object_DecRef(void* object);
void BSScript_Object_dtor(void* object);

struct Holder
{
    uint64_t value;
};

Holder* BSScript_Internal_AttachedScript_scalar_deleting_dtor(Holder* holder, int flags)
{
    holder->value &= ~(uint64_t)1;
    void* object = (void*)holder->value;
    int flagBits = flags;
    Holder* self = holder;

    if (object != 0)
    {
        if (BSScript_Object_DecRef(object) == 0)
        {
            BSScript_Object_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }

    if (flagBits & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_BSScript_Internal_AttachedScript_scalar_deleting_dtor

// @f4 0x142761230
namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_BSScriptInternalVirtualMachine {
extern "C" int BSScript_Object_DecRef(void* self);
extern "C" void BSScript_Object_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct Cls {
    void* ptr;
};

extern "C" Cls* BSTScrapSet_Entry_scalar_deleting_dtor_BSScriptInternalVirtualMachine(Cls* self, uint32_t flags)
{
    void* p = self->ptr;
    if (p != nullptr) {
        if (BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_BSScriptInternalVirtualMachine

// @f4 0x1427612e0
namespace ns_BSScript_Internal_EventRelay_scalar_deleting_dtor {
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSTScatterTableKernel_NoOpFunctor_BSScriptInternalVirtualMachine_6(void* member);
void BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine_6(void* members, void (*destroy)(void*), bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

void* BSScript_Internal_EventRelay_scalar_deleting_dtor(ManagedObject* object, uint32_t flags)
{
    BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine_6(object->members, BSTScatterTableKernel_NoOpFunctor_BSScriptInternalVirtualMachine_6, true);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSScript_Internal_EventRelay_scalar_deleting_dtor

// @f4 0x142761350
namespace ns_BSScript_Internal_FunctionMessage_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_Internal_FunctionMessage_dtor(void*, int);

void* BSScript_Internal_FunctionMessage_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_Internal_FunctionMessage_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_Internal_FunctionMessage_scalar_deleting_dtor

// @f4 0x1427613b0
namespace ns_BSScript_Internal_IFuncCallQuery_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSScript_Internal_IFuncCallQuery_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSScript_Internal_IFuncCallQuery_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSScript_Internal_IFuncCallQuery_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSScript_Internal_IFuncCallQuery_scalar_deleting_dtor

// @f4 0x142761400
namespace ns_BSScript_IObjectProcessor_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSScript_IObjectProcessor_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSScript_IObjectProcessor_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSScript_IObjectProcessor_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSScript_IObjectProcessor_scalar_deleting_dtor

// @f4 0x142761450
namespace ns_BSScript_Internal_VirtualMachine_PendingLatentReturn_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_Variable_Cleanup(void*, int);

void* BSScript_Internal_VirtualMachine_PendingLatentReturn_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_Variable_Cleanup((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_BSScript_Internal_VirtualMachine_PendingLatentReturn_scalar_deleting_dtor

// @f4 0x1427614b0
namespace ns_BSScript_Internal_VirtualMachine_QueuedUnbindRefs_scalar_deleting_dtor {
extern "C" int BSScript_Object_DecRef(void* self);
extern "C" void BSScript_Object_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct Cls {
    void* ptr;
};

extern "C" Cls* BSScript_Internal_VirtualMachine_QueuedUnbindRefs_scalar_deleting_dtor(Cls* self, uint32_t flags)
{
    void* p = self->ptr;
    if (p != nullptr) {
        if (BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_QueuedUnbindRefs_scalar_deleting_dtor

// @f4 0x142761560
namespace ns_BSScript_Internal_RawFuncCallQuery_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_Internal_RawFuncCallQuery_dtor(void*, int);

void* BSScript_Internal_RawFuncCallQuery_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_Internal_RawFuncCallQuery_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_Internal_RawFuncCallQuery_scalar_deleting_dtor

// @f4 0x1427615c0
namespace ns_BSScript_Internal_ScriptNode_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_Internal_ScriptNode_dtor(void*, int);

void* BSScript_Internal_ScriptNode_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_Internal_ScriptNode_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_Internal_ScriptNode_scalar_deleting_dtor

// @f4 0x142761620
namespace ns_BSScript_Internal_SuspendedStack_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_Internal_SuspendedStack_dtor(void*, int);

void* BSScript_Internal_SuspendedStack_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_Internal_SuspendedStack_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_Internal_SuspendedStack_scalar_deleting_dtor

// @f4 0x142761680
namespace ns_BSScript_Internal_EventRelay_TargetList_scalar_deleting_dtor {
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler(void* member);
void BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(void* members, void (*destroy)(void*), bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

void* BSScript_Internal_EventRelay_TargetList_scalar_deleting_dtor(ManagedObject* object, uint32_t flags)
{
    BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(object->members, BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler, true);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSScript_Internal_EventRelay_TargetList_scalar_deleting_dtor

// @f4 0x1427616f0
namespace ns_BSScript_Internal_VirtualMachine_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_Internal_VirtualMachine_dtor(void*, int);

void* BSScript_Internal_VirtualMachine_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_Internal_VirtualMachine_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_Internal_VirtualMachine_scalar_deleting_dtor

// @f4 0x142761790
namespace ns_BSTArray_BSTEventSink_BSScript_StatsEvent_BSTArrayHeapAllocator_Add {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> HeapAllocatorFunctor;

// The engine's heap-backed array of pointers.  src: reasoned name
class EntryArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;    // 0x10
};

uint32_t BSTArray_BSTEventSink_BSScript_StatsEvent_BSTArrayHeapAllocator_Add(EntryArray* array, void* const& entry)
{
    const uint32_t available = array->capacity;
    HeapAllocatorFunctor allocator(array);
    uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != UINT32_MAX)
    {
        void** slot = static_cast<void**>(array->data) + index;
        if (slot)
            *slot = entry;
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_BSScript_StatsEvent_BSTArrayHeapAllocator_Add

// @f4 0x1427617f0
namespace ns_BSTArray_BSScript_Internal_CodeTasklet_BSScrapArrayAllocator_Add {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_BSScript_Internal_CodeTasklet_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace ns_BSTArray_BSScript_Internal_CodeTasklet_BSScrapArrayAllocator_Add

// @f4 0x142761850
namespace ns_BSTArray_BSScript_Internal_CodeTasklet_BSTArrayHeapAllocator_Add {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSScript_Internal_CodeTasklet_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_BSScript_Internal_CodeTasklet_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSScript_Internal_CodeTasklet_BSTArrayHeapAllocator_Add

// @f4 0x1427618b0
namespace ns_BSTArray_BSScript_Internal_FunctionMessage_BSTArrayHeapAllocator_Add_BSScriptInternalVirtualMachine {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_8;
struct Type4_10;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	Type3_8* p8;
	Type4_10* p10;
};

struct Elem2_0
{
	unsigned int u0;
	char pad04[0x4];
	Type3_8* p8;
	Type4_10* p10;
};

struct Type3_8
{
	volatile long u0;
};

struct Type4_10
{
	char pad00[0x8];
	volatile long u8;
};

unsigned int BSTArray_BSScript_Internal_FunctionMessage_BSTArrayHeapAllocator_Add_BSScriptInternalVirtualMachine(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x18);
	unsigned int v1 = (unsigned int)r0;
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)(v1)];
	if (v2)
	{
	v2->u0 = apArg1->u0;
	v2->p8 = apArg1->p8;
	Type3_8* v3 = (Type3_8*)apArg1->p8;
	if (v3)
	{
	_InterlockedIncrement(&v3->u0);
	}
	v2->p10 = apArg1->p10;
	Type4_10* v4 = (Type4_10*)apArg1->p10;
	if (v4)
	{
	_InterlockedIncrement(&v4->u8);
	}
	}
	return v1;
}
}   // namespace ns_BSTArray_BSScript_Internal_FunctionMessage_BSTArrayHeapAllocator_Add_BSScriptInternalVirtualMachine

// @f4 0x142761940
namespace ns_BSTArray_BSScript_Internal_FunctionMessage_BSTArrayHeapAllocator_Add_BSScriptInternalVirtualMachine_2 {
struct SharedName {
    volatile long refCount;
};

struct SharedObject {
    uint64_t unk00;
    volatile long refCount;
};

struct NamePointer {
    __forceinline NamePointer(const NamePointer& other) : name(other.name) {
        if (other.name) {
            _InterlockedIncrement(&other.name->refCount);
        }
    }

    SharedName* name;
};

struct ObjectPointer {
    __forceinline ObjectPointer(const ObjectPointer& other) : object(other.object) {
        if (other.object) {
            _InterlockedIncrement(&other.object->refCount);
        }
    }

    SharedObject* object;
};

struct Binding {
    __forceinline Binding(const Binding& other) : id(other.id), name(other.name), object(other.object) {}

    uint32_t id;
    uint32_t pad04;
    NamePointer name;
    ObjectPointer object;
};

struct BindingArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSScript_Internal_FunctionMessage_BSTArrayHeapAllocator_Add_BSScriptInternalVirtualMachine_2(const Binding& value);
};

// Appends value; returns its index (or -1).
uint32_t BindingArray::BSTArray_BSScript_Internal_FunctionMessage_BSTArrayHeapAllocator_Add_BSScriptInternalVirtualMachine_2(const Binding& value) {
    uint32_t cap = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, cap, sizeof(Binding));
    if (index != 0xffffffff) {
        new (&static_cast<Binding*>(data)[index]) Binding(value);
    }
    return index;
}
}   // namespace ns_BSTArray_BSScript_Internal_FunctionMessage_BSTArrayHeapAllocator_Add_BSScriptInternalVirtualMachine_2

// @f4 0x1427619d0
namespace ns_BSTArray_Add_BSScript_Internal_VirtualMachine_QueuedUnbindRefs {
struct Object;
struct Arg1;
struct Elem2_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
};

struct Elem2_0
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
};

void BSScript_Object_IncRef(unsigned __int64);

unsigned int BSTArray_Add_BSScript_Internal_VirtualMachine_QueuedUnbindRefs(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x10);
	Elem2_0* v1 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	unsigned int v2 = (unsigned int)r0;
	if (v1)
	{
	v1->u0 = apArg1->u0;
	unsigned __int64 v3 = apArg1->u0;
	if (v3)
	{
	BSScript_Object_IncRef(v3);
	}
	v1->u8 = apArg1->u8;
	}
	return v2;
}
}   // namespace ns_BSTArray_Add_BSScript_Internal_VirtualMachine_QueuedUnbindRefs

// @f4 0x142761a50
namespace ns_BSTArray_BSScript_Internal_SuspendedStack_BSScrapArrayAllocator_Add {
struct Object;
struct Arg1;
struct Elem2_8;
struct Type3_0;
struct Type4_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Arg1
{
	Type3_0* p0;
	Type4_8* p8;
};

struct Elem2_8
{
	Type3_0* p0;
	Type4_8* p8;
};

struct Type3_0
{
	volatile long u0;
};

struct Type4_8
{
	char pad00[0x8];
	volatile long u8;
};

unsigned int BSTArray_BSScript_Internal_SuspendedStack_BSScrapArrayAllocator_Add(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 0x10);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_8* v2 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->p0 = apArg1->p0;
	Type3_0* v3 = (Type3_0*)apArg1->p0;
	if (v3)
	{
	_InterlockedIncrement(&v3->u0);
	}
	v2->p8 = apArg1->p8;
	Type4_8* v4 = (Type4_8*)apArg1->p8;
	if (v4)
	{
	_InterlockedIncrement(&v4->u8);
	}
	}
	}
	return v1;
}
}   // namespace ns_BSTArray_BSScript_Internal_SuspendedStack_BSScrapArrayAllocator_Add

// @f4 0x142761ae0
namespace ns_BSTArray_BSScript_Internal_SuspendedStack_BSTArrayHeapAllocator_Add_BSScriptInternalVirtualMachine {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_0;
struct Type4_8;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	Type3_0* p0;
	Type4_8* p8;
};

struct Elem2_0
{
	Type3_0* p0;
	Type4_8* p8;
};

struct Type3_0
{
	volatile long u0;
};

struct Type4_8
{
	char pad00[0x8];
	volatile long u8;
};

unsigned int BSTArray_BSScript_Internal_SuspendedStack_BSTArrayHeapAllocator_Add_BSScriptInternalVirtualMachine(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x10);
	Elem2_0* v1 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	unsigned int v2 = (unsigned int)r0;
	if (v1)
	{
	v1->p0 = apArg1->p0;
	Type3_0* v3 = (Type3_0*)apArg1->p0;
	if (v3)
	{
	_InterlockedIncrement(&v3->u0);
	}
	v1->p8 = apArg1->p8;
	Type4_8* v4 = (Type4_8*)apArg1->p8;
	if (v4)
	{
	_InterlockedIncrement(&v4->u8);
	}
	}
	return v2;
}
}   // namespace ns_BSTArray_BSScript_Internal_SuspendedStack_BSTArrayHeapAllocator_Add_BSScriptInternalVirtualMachine

// @f4 0x142761b60
namespace ns_BSTArray_BSScript_Internal_SuspendedStack_BSTArrayHeapAllocator_Add_BSScriptInternalVirtualMachine_2 {
struct RefA
{
    volatile long refCount;     // 0x00
};

struct RefB
{
    char pad00[8];
    volatile long refCount;     // 0x08
};

struct PtrA
{
    PtrA(const PtrA& other) throw() : p(other.p)
    {
        if (other.p)
            _InterlockedIncrement(&other.p->refCount);
    }

    RefA* p;
};

struct PtrB
{
    PtrB(const PtrB& other) throw() : p(other.p)
    {
        if (other.p)
            _InterlockedIncrement(&other.p->refCount);
    }

    RefB* p;
};

struct Elem
{
    PtrA a;       // 0x00
    PtrB b;       // 0x08
};

class ElemArray : public BSTArrayHeapAllocator
{
public:
    uint32_t BSTArray_BSScript_Internal_SuspendedStack_BSTArrayHeapAllocator_Add_BSScriptInternalVirtualMachine_2(const Elem* value);

    BSTArrayBase base;      // 0x10
    Elem* items() { return (Elem*)data; }
};

uint32_t ElemArray::BSTArray_BSScript_Internal_SuspendedStack_BSTArrayHeapAllocator_Add_BSScriptInternalVirtualMachine_2(const Elem* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, capacity, sizeof(Elem));
    if (index != 0xffffffff)
    {
        Elem* item = items() + index;
        new (item) Elem(*value);
    }
    return index;
}
}   // namespace ns_BSTArray_BSScript_Internal_SuspendedStack_BSTArrayHeapAllocator_Add_BSScriptInternalVirtualMachine_2

// @f4 0x142761bf0
namespace ns_BSTArray_Add_BSScriptInternalVirtualMachine {
// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

namespace BSScript {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class Array : public BSIntrusiveRefCounted {
};
}

// The policy of BSTSmartPointer for objects that carry their own count.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
};

// A counted reference.  src: modding community (Buffout 4 PDB)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
        : object(other.object)
    {
        if (other.object) {
            RefManager<T>::Acquire(other.object);
        }
    }

    T* object;
};

typedef BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount> BSScript_ArrayPtr;

// BSTArray<BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSScript_ArrayPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSScript_ArrayPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t BSScript_ArrayPtrArray::Add(const BSScript_ArrayPtr& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSScript_ArrayPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSScript_ArrayPtr*>(data)[index]) BSScript_ArrayPtr(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSScriptInternalVirtualMachine

// @f4 0x142761c60
namespace ns_BSTArray_Add_BSScriptInternalVirtualMachine_2 {
struct Counted {
    uint64_t field_00;
    uint32_t refCount;
};

struct CountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_BSScriptInternalVirtualMachine(CountedArray* array, Counted** value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        Counted** slot = &static_cast<Counted**>(array->allocator.data)[index];
        if (slot) {
            *slot = *value;
            if (*value) {
                _InterlockedIncrement(reinterpret_cast<long*>(&(*value)->refCount));
            }
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSScriptInternalVirtualMachine_2

// @f4 0x142761cd0
namespace ns_BSTArray_Add_BSScriptInternalVirtualMachine_3 {
// An object whose first field is an intrusive reference count.
struct RefCounted {
    volatile long refCount;
};

// A reference-counting pointer to a RefCounted object.
struct SmartPointer {
    SmartPointer(const SmartPointer& other) : ptr(other.ptr)
    {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }

    RefCounted* ptr;
};

// A BSTArray of reference-counting pointers.
struct SmartPointerArray {
    uint32_t Push(const SmartPointer& item);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a copy of item, taking a reference on the object it points to.  src: reasoned name
uint32_t SmartPointerArray::Push(const SmartPointer& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(SmartPointer));
    if (index != 0xFFFFFFFF) {
        new (static_cast<SmartPointer*>(allocator.data) + index) SmartPointer(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSScriptInternalVirtualMachine_3

// @f4 0x142761d40
namespace ns_BSTArray_Add_BSScriptInternalVirtualMachine_4 {
// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

namespace BSScript {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class Struct : public BSIntrusiveRefCounted {
};
}

// The policy of BSTSmartPointer for objects that carry their own count.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
};

// A counted reference.  src: modding community (Buffout 4 PDB)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
        : object(other.object)
    {
        if (other.object) {
            RefManager<T>::Acquire(other.object);
        }
    }

    T* object;
};

typedef BSTSmartPointer<BSScript::Struct, BSTSmartPointerIntrusiveRefCount> BSScript_StructPtr;

// BSTArray<BSTSmartPointer<BSScript::Struct, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSScript_StructPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSScript_StructPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t BSScript_StructPtrArray::Add(const BSScript_StructPtr& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSScript_StructPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSScript_StructPtr*>(data)[index]) BSScript_StructPtr(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSScriptInternalVirtualMachine_4

// @f4 0x142761db0
namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_Add_BSScriptInternalVirtualMachine {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;

extern uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);
extern void BSScript_Variable_Assign(void*, void*);

struct Functor {
    void* vftable;
    void* allocator;
};

struct Elem {
    uint64_t m_o0;
    uint64_t m_o8;
};

struct Obj {
    Elem* m_o0;
    uint32_t m_o8;
    uint32_t m_oc;
    uint8_t m_o10[1];
};

uint32_t BSTArray_BSScript_Variable_BSTArrayHeapAllocator_Add(Obj* self, void* src) {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = self;
    uint32_t idx = BSTArrayBase_AddUninitialized(self->m_o10, &functor, self->m_o8, 0x10);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != 0xFFFFFFFF) {
        Elem* elem = self->m_o0 + idx;
        if (elem) {
            elem->m_o0 = 0;
            *(uint32_t*)&elem->m_o0 = 0;
            elem->m_o8 = 0;
            BSScript_Variable_Assign(elem, src);
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_Add_BSScriptInternalVirtualMachine

// @f4 0x142761e40
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Add_BSScriptInternalVirtualMachine {
void* BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Reserve(void*, void*);

int BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Add_BSScriptInternalVirtualMachine(void* apArg1, void* apArg2)
{
    void* result = BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Reserve(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Add_BSScriptInternalVirtualMachine

// @f4 0x142761e70
namespace ns_BSTObjectArena_Add_BSScript_Internal_FunctionMessage {
extern "C" void* BSTObjectArena_Reserve_BSScriptInternalVirtualMachine(void* self);

struct Cls {
    uint8_t unk00[0x38];
    uint32_t count38;
};

struct RefCounted {
    volatile long refCount;
};

struct RefCounted8 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Src {
    uint32_t v0;
    uint8_t unk_field_1[4];
    RefCounted* ptr08;
    RefCounted8* ptr10;
};

struct Dst {
    uint32_t v0;
    uint8_t unk_field_2[4];
    RefCounted* ptr08;
    RefCounted8* ptr10;
};

extern "C" uint32_t BSTObjectArena_Add_BSScript_Internal_FunctionMessage(Cls* self, Src* src)
{
    Dst* dst = static_cast<Dst*>(BSTObjectArena_Reserve_BSScriptInternalVirtualMachine(self));
    if (dst != nullptr) {
        dst->v0 = src->v0;
        dst->ptr08 = src->ptr08;
        if (src->ptr08 != nullptr) {
            _InterlockedIncrement(&src->ptr08->refCount);
        }
        dst->ptr10 = src->ptr10;
        if (src->ptr10 != nullptr) {
            _InterlockedIncrement(&src->ptr10->refCount);
        }
    }
    return self->count38 - 1;
}
}   // namespace ns_BSTObjectArena_Add_BSScript_Internal_FunctionMessage

// @f4 0x142761ed0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSScript_Internal_SuspendedStack {
struct QueueItem;

struct RingCursor
{
    __declspec(align(128)) volatile long index;
};

struct ConcurrentRing
{
    QueueItem* slots[256];
    uint8_t counterSeparation[128];
    RingCursor consumed;
    RingCursor published;
    RingCursor reserved;
};

extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t milliseconds);

void BSTLocklessQueue_PtrMultiProdCons_Add_BSScript_Internal_SuspendedStack(ConcurrentRing* queue, QueueItem* item)
{
    long position = queue->reserved.index;
    for (;;)
    {
        const long next = position + 1;
        if (((queue->consumed.index ^ next) & 0xff) == 0)
        {
            Sleep(0);
        }
        else if (_InterlockedCompareExchange(&queue->reserved.index, next, position) == position)
        {
            break;
        }
        position = queue->reserved.index;
    }

    position &= 0xff;
    queue->slots[position] = item;
    long published = queue->published.index;
    uint32_t slot = published & 0xff;
    while (queue->slots[slot] && queue->published.index != queue->reserved.index &&
           _InterlockedCompareExchange(&queue->published.index, published + 1, published) == published)
    {
        published = queue->published.index;
        slot = published & 0xff;
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSScript_Internal_SuspendedStack

// @f4 0x142761f90
namespace ns_BSScript_Internal_BuildReloadListFunctor_AddNodeAndChildrenToList {
struct ScriptNode
{
    char pad00[0x10];
    ScriptNode** children;
    char pad18[0x8];
    uint32_t childCount;
};

struct SmartPointer
{
    ScriptNode* pPtr;
};

struct BuildReloadListFunctor;

extern void BSScript_Internal_BuildReloadListFunctor_AddScriptToList(BuildReloadListFunctor* functor, void* script);

struct BuildReloadListFunctor
{
    void AddNodeAndChildrenToList(const SmartPointer& apNode);
};

// src: PC_PDB_2019 0x142761f90
void BuildReloadListFunctor::AddNodeAndChildrenToList(const SmartPointer& apNode)
{
    const SmartPointer* nodePtr = &apNode;
    ScriptNode* node = nodePtr->pPtr;
    if (node != nullptr)
    {
        BSScript_Internal_BuildReloadListFunctor_AddScriptToList(this, reinterpret_cast<uint8_t*>(node) + 8);
        for (uint32_t index = 0; index < nodePtr->pPtr->childCount; ++index)
            AddNodeAndChildrenToList(reinterpret_cast<SmartPointer*>(nodePtr->pPtr->children)[index]);
    }
}
}   // namespace ns_BSScript_Internal_BuildReloadListFunctor_AddNodeAndChildrenToList

// @f4 0x142761ff0
namespace ns_BSScript_Internal_BuildReloadListFunctor_AddScriptToList {
struct BSFixedString;
void BSFixedString_ctor_BSFixedString(BSFixedString* string, const BSFixedString* source) throw();

// A pooled, shared string.  src: modding community
struct BSFixedString {
    BSFixedString(const BSFixedString& other) throw() { BSFixedString_ctor_BSFixedString(this, &other); }

    void* data;
};

// An arena of strings that hands out room for one more.
struct StringArena {
    void* BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Reserve() throw();

    void Add(const BSFixedString& string) { new (BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Reserve()) BSFixedString(string); }
};

// A node of the tree behind the string map.
struct StringTreeNode {
    bool BSTBTreePolicy_Search_BSScriptCompiledScriptLoader(const BSFixedString& key, uint32_t& index) const;
};

// A sorted map from string to string, kept as a tree.
struct StringMap {
    void BSTBTreePolicy_SetAtImpl_BSFixedString_BSFixedString(const BSFixedString& key, const BSFixedString& value);

    bool Contains(const BSFixedString& key) const
    {
        uint32_t index;
        return root && root->BSTBTreePolicy_Search_BSScriptCompiledScriptLoader(key, index);
    }

    uint64_t unk00;
    uint64_t unk08;
    StringTreeNode* root;
};

// Collects script names, each of them once.  The name is the one an earlier attempt reported; it is not verified.
struct BuildReloadListFunctor {
    void BSScript_Internal_BuildReloadListFunctor_AddScriptToList(const BSFixedString& scriptName);

    uint64_t unk00;
    uint64_t unk08;
    StringArena* scriptList;
    StringMap seen;
};

// Adds a script name to the list unless it has been added before.
void BuildReloadListFunctor::BSScript_Internal_BuildReloadListFunctor_AddScriptToList(const BSFixedString& scriptName)
{
    if (!seen.Contains(scriptName)) {
        scriptList->Add(scriptName);
        seen.BSTBTreePolicy_SetAtImpl_BSFixedString_BSFixedString(scriptName, scriptName);
    }
}
}   // namespace ns_BSScript_Internal_BuildReloadListFunctor_AddScriptToList

// @f4 0x142762060
namespace ns_BSTArray_AddUninitialized_BSScriptInternalVirtualMachine {
struct BSTEventSinkBSScript_StatsEvent;  // BSTEventSink<BSScript::StatsEvent>

// BSTArray<BSTEventSink<BSScript::StatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSScript_StatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSScript_StatsEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSScript_StatsEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSScriptInternalVirtualMachine

// @f4 0x1427620a0
namespace ns_BSTArray_AddUninitialized_BSScriptInternalVirtualMachine_2 {
struct BSScript_Internal_CodeTasklet;  // BSScript::Internal::CodeTasklet
class ScrapHeap;

// BSTArray<BSScript::Internal::CodeTasklet*, BSScrapArrayAllocator>
struct BSScript_Internal_CodeTaskletPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScript_Internal_CodeTaskletPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSScript_Internal_CodeTasklet*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSScriptInternalVirtualMachine_2

// @f4 0x1427620e0
namespace ns_BSTArray_AddUninitialized_BSScriptInternalVirtualMachine_3 {
struct BSScript_Internal_CodeTasklet;  // BSScript::Internal::CodeTasklet

// BSTArray<BSScript::Internal::CodeTasklet*, BSTArrayHeapAllocator>
struct BSScript_Internal_CodeTaskletPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScript_Internal_CodeTaskletPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSScript_Internal_CodeTasklet*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSScriptInternalVirtualMachine_3

// @f4 0x142762120
namespace ns_BSTArray_AddUninitialized_BSScriptInternalVirtualMachine_4 {
struct BSScript_Internal_FunctionMessage;  // BSScript::Internal::FunctionMessage

// BSTArray<BSScript::Internal::FunctionMessage, BSTArrayHeapAllocator>
struct BSScript_Internal_FunctionMessageArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScript_Internal_FunctionMessageArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BSScript::Internal::FunctionMessage) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSScriptInternalVirtualMachine_4

// @f4 0x142762160
namespace ns_BSTArray_AddUninitialized_BSScriptInternalVirtualMachine_5 {
struct BSScript_Internal_VirtualMachine_QueuedUnbindRefs;  // BSScript::Internal::VirtualMachine::QueuedUnbindRefs

// BSTArray<BSScript::Internal::VirtualMachine::QueuedUnbindRefs, BSTArrayHeapAllocator>
struct BSScript_Internal_VirtualMachine_QueuedUnbindRefsArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScript_Internal_VirtualMachine_QueuedUnbindRefsArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSScript::Internal::VirtualMachine::QueuedUnbindRefs) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSScriptInternalVirtualMachine_5

// @f4 0x1427621a0
namespace ns_BSTArray_AddUninitialized_BSScriptInternalVirtualMachine_6 {
struct BSScript_Internal_SuspendedStack;  // BSScript::Internal::SuspendedStack
class ScrapHeap;

// BSTArray<BSScript::Internal::SuspendedStack, BSScrapArrayAllocator>
struct BSScript_Internal_SuspendedStackArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScript_Internal_SuspendedStackArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSScript::Internal::SuspendedStack) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSScriptInternalVirtualMachine_6

// @f4 0x1427621e0
namespace ns_BSTArray_AddUninitialized_BSScriptInternalVirtualMachine_7 {
struct BSScript_Internal_SuspendedStack;  // BSScript::Internal::SuspendedStack

// BSTArray<BSScript::Internal::SuspendedStack, BSTArrayHeapAllocator>
struct BSScript_Internal_SuspendedStackArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScript_Internal_SuspendedStackArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSScript::Internal::SuspendedStack) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSScriptInternalVirtualMachine_7

// @f4 0x142762220
namespace ns_BSTArray_AddUninitialized_BSScriptInternalVirtualMachine_8 {
struct BSTSmartPointerBSScript_ArrayBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSScript::Array,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSScript::Array,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSScript_ArrayBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSScript_ArrayBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSScript::Array,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSScriptInternalVirtualMachine_8

// @f4 0x142762260
namespace ns_BSTArray_AddUninitialized_BSScriptInternalVirtualMachine_9 {
struct BSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSScriptInternalVirtualMachine_9

// @f4 0x1427622a0
namespace ns_BSTArray_AddUninitialized_BSScriptInternalVirtualMachine_10 {
struct BSTSmartPointerBSScript_Internal_Anonymous_namespace_ScriptNodeBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSScript::Internal::`anonymous_namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSScript::Internal::`anonymous_namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSScript_Internal_Anonymous_namespace_ScriptNodeBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSScript_Internal_Anonymous_namespace_ScriptNodeBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSScript::Internal::`anonymous_namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSScriptInternalVirtualMachine_10

// @f4 0x1427622e0
namespace ns_BSTArray_AddUninitialized_BSScriptInternalVirtualMachine_11 {
struct BSTSmartPointerBSScript_StructBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSScript::Struct,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSScript::Struct,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSScript_StructBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSScript_StructBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSScript::Struct,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSScriptInternalVirtualMachine_11

// @f4 0x142762320
namespace ns_BSTArray_AddUninitialized_BSScriptInternalVirtualMachine_12 {
struct Std_unique_ptrBSScript_Internal_VirtualMachine_PendingLatentReturn;  // std::unique_ptr<BSScript::Internal::VirtualMachine::PendingLatentReturn>

// BSTArray<std::unique_ptr<BSScript::Internal::VirtualMachine::PendingLatentReturn>, BSTArrayHeapAllocator>
struct Std_unique_ptrBSScript_Internal_VirtualMachine_PendingLatentReturnArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Std_unique_ptrBSScript_Internal_VirtualMachine_PendingLatentReturnArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(std::unique_ptr<BSScript::Internal::VirtualMachine::PendingLatentReturn>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSScriptInternalVirtualMachine_12

// @f4 0x142762360
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSScriptInternalVirtualMachine {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline void HeapFree(void* memory) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(memory, false);
}

struct Block;
int32_t BSScript_Object_DecRef(Block* block);
void BSScript_Object_dtor(Block* block);

struct Slot {
    Block* block;
    void* next;
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSScriptInternalVirtualMachine(Slot* self, void** table, uint32_t index)
{
    Block* block = self->block;
    if (block) {
        if (BSScript_Object_DecRef(block) == 0) {
            BSScript_Object_dtor(block);
            HeapFree(block);
        }
    }
    memcpy_s(self, sizeof(void*), &table[index], sizeof(void*));
    void** second = table + 6;
    self->next = second[index + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSScriptInternalVirtualMachine

// @f4 0x142762410
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSScriptInternalVirtualMachine {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSScriptInternalVirtualMachine(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSScriptInternalVirtualMachine

// @f4 0x142762460
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSScriptInternalVirtualMachine_2 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSScriptInternalVirtualMachine_2(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSScriptInternalVirtualMachine_2

// @f4 0x1427624b0
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSScriptInternalVirtualMachine_3 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSScriptInternalVirtualMachine_3(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSScriptInternalVirtualMachine_3

// @f4 0x142762500
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSScriptInternalVirtualMachine_4 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSScriptInternalVirtualMachine_4(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 32;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSScriptInternalVirtualMachine_4

// @f4 0x142762550
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSScriptInternalVirtualMachine_5 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSScriptInternalVirtualMachine_5(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 32;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSScriptInternalVirtualMachine_5

// @f4 0x1427625a0
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSScriptInternalVirtualMachine_6 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSScriptInternalVirtualMachine_6(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSScriptInternalVirtualMachine_6

// @f4 0x1427625f0
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSScriptInternalVirtualMachine_7 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSScriptInternalVirtualMachine_7(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSScriptInternalVirtualMachine_7

// @f4 0x142762640
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSScriptInternalVirtualMachine_8 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSScriptInternalVirtualMachine_8(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSScriptInternalVirtualMachine_8

// @f4 0x142762690
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSScriptInternalVirtualMachine_9 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSScriptInternalVirtualMachine_9(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSScriptInternalVirtualMachine_9

// @f4 0x1427627c0
namespace ns_BSTObjectArena_Begin_BSScriptInternalVirtualMachine {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary300(const uintptr_t* fields, uint64_t* result) {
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
}   // namespace ns_BSTObjectArena_Begin_BSScriptInternalVirtualMachine

// @f4 0x142762ba0
namespace ns_BSTArray_BSTEventSink_BSScript_StatsEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkBSScript_StatsEvent;  // BSTEventSink<BSScript::StatsEvent>

// BSTArray<BSTEventSink<BSScript::StatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSScript_StatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSScript_StatsEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_BSScript_StatsEvent_BSTArrayHeapAllocator_Clear

// @f4 0x142762bd0
namespace ns_BSTArray_BSScript_Internal_CodeTasklet_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSScript_Internal_CodeTasklet_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSScript_Internal_CodeTasklet_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSScript_Internal_CodeTasklet_BSScrapArrayAllocator_Clear

// @f4 0x142762c00
namespace ns_BSTArray_BSScript_Internal_CodeTasklet_BSTArrayHeapAllocator_Clear {
struct BSScript_Internal_CodeTasklet;  // BSScript::Internal::CodeTasklet

// BSTArray<BSScript::Internal::CodeTasklet*, BSTArrayHeapAllocator>
struct BSScript_Internal_CodeTaskletPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSScript_Internal_CodeTaskletPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSScript_Internal_CodeTasklet_BSTArrayHeapAllocator_Clear

// @f4 0x142762c30
namespace ns_BSTArray_BSScript_Internal_FunctionMessage_BSTArrayHeapAllocator_Clear {
struct ArrayEntry;

struct ArrayStorage {
    ArrayEntry* entries;
    uint32_t capacity;
};

struct EntryArray {
    ArrayStorage storage;
    uint32_t count;
};

void BSTArray_DestructItems_BSScriptInternalVirtualMachine(EntryArray*, uint32_t first, uint32_t count);
void BSTArrayHeapAllocator_Deallocate(ArrayStorage*);

void BSTArray_BSScript_Internal_FunctionMessage_BSTArrayHeapAllocator_Clear(EntryArray* array, bool releaseStorage)
{
    if (array->storage.entries) {
        BSTArray_DestructItems_BSScriptInternalVirtualMachine(array, 0, array->count);
        if (releaseStorage)
            BSTArrayHeapAllocator_Deallocate(&array->storage);
        array->count = 0;
    }
}
}   // namespace ns_BSTArray_BSScript_Internal_FunctionMessage_BSTArrayHeapAllocator_Clear

// @f4 0x142762c70
namespace ns_BSTArray_Clear_BSScriptInternalVirtualMachine {
struct Object;
uint32_t BSScript_Object_DecRef(Object*) throw();
void BSScript_Object_dtor(Object*) throw();

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

struct Entry
{
    Object* object;
    void* extra;
};

struct ObjectArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void BSTArray_Clear_BSScriptInternalVirtualMachine(uint8_t freeBlock);
};

void ObjectArray::BSTArray_Clear_BSScriptInternalVirtualMachine(uint8_t freeBlock)
{
    Entry* data = (Entry*)allocator.data;
    if (data)
    {
        uint32_t count = entries.size;
        if (count)
        {
            Entry* e = data;
            uint64_t i = count;
            do
            {
                Object* o = e->object;
                if (o && BSScript_Object_DecRef(o) == 0)
                {
                    BSScript_Object_dtor(o);
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Instance_cbuffer.Deallocate(o, false);
                }
                ++e;
                --i;
            } while (i != 0);
        }
        if (freeBlock)
            allocator.Deallocate();
        entries.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSScriptInternalVirtualMachine

// @f4 0x142762d30
namespace ns_BSTArray_BSScript_Internal_SuspendedStack_BSScrapArrayAllocator_Clear {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

// Reference-counted payload with a non-virtual destructor and heap delete.
struct SharedData_BSScript_Stack_dtor {
    volatile long refCount;

    ~SharedData_BSScript_Stack_dtor() throw();

    static void operator delete(void* memory) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
    }
};

// Reference-counted object with a virtual destructor.
class RefObject {
public:
    virtual ~RefObject() throw();

    volatile long refCount;
};

struct SuspendedStack {
    SharedData_BSScript_Stack_dtor* stack;
    RefObject* object;
};

struct ScrapArray : BSScrapArrayAllocator {
    uint32_t size;                  // 0x18

    void BSTArray_BSScript_Internal_SuspendedStack_BSScrapArrayAllocator_Clear(bool abFreeMemory);
};

void ScrapArray::BSTArray_BSScript_Internal_SuspendedStack_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (data) {
        SuspendedStack* e = (SuspendedStack*)data;
        if (size) {
            uint64_t i = size;
            do {
                RefObject* o = e->object;
                if (o && _InterlockedDecrement(&o->refCount) == 0)
                    delete o;
                SharedData_BSScript_Stack_dtor* d = e->stack;
                if (d && _InterlockedDecrement(&d->refCount) == 0)
                    delete d;
                ++e;
            } while (--i != 0);
        }
        if (abFreeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSScript_Internal_SuspendedStack_BSScrapArrayAllocator_Clear

// @f4 0x142762e00
namespace ns_BSTArray_BSScript_Internal_SuspendedStack_BSTArrayHeapAllocator_Clear {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    Object4* m0; // +0x0
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void* vf0(int);
    int m8; // +0x8
};

struct Object4
{
    int m0; // +0x0
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayHeapAllocator_Deallocate(Object*);
void* BSScript_Stack_dtor(void*);

// BSTArray<BSScript::Internal::SuspendedStack,BSTArrayHeapAllocator>::Clear in the 2019 PC symbols; placeholder name kept (template: BSTArray<BSScript::Internal::SuspendedStack,BSTArrayHeapAllocator>::Clear)
void BSTArray_BSScript_Internal_SuspendedStack_BSTArrayHeapAllocator_Clear(Object* apArg1, unsigned char apArg2)
{
    Object2* value14 = (Object2*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value12 = (Object2*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = apArg1->m0;
            int value2 = apArg1->m10;
            Object2* cur = (Object2*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            void* value11;
            do
            {
                if (cur->m8 != 0)
                {
                    Object3* value5 = cur->m8;
                    if (_InterlockedDecrement((long*)&cur->m8->m8) == 0)
                    {
                        value5->vf0(1);
                    }
                }
                value11 = cur->m0;
                if (cur->m0 != 0)
                {
                    void* value7 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m0) == 0)
                    {
                        BSScript_Stack_dtor(value7);
                        if (MemoryManager_Instance_uiinitFence != 2)
                        {
                            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value7, 0);
                    }
                    value11 = value7;
                }
                cur = (Object2*)((uint8_t*)cur + 0x10);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value12 = cur;
        }
        if (apArg2 != 0)
        {
            BSTArrayHeapAllocator_Deallocate(apArg1);
        }
        apArg1->m10 = 0;
        value14 = value12;
    }
}
}   // namespace ns_BSTArray_BSScript_Internal_SuspendedStack_BSTArrayHeapAllocator_Clear

// @f4 0x142762ed0
namespace ns_BSTArray_Clear_BSScriptInternalVirtualMachine_2 {
// Finalises one element before it is freed.  src: reasoned name
extern "C" void BSScript_Array_dtor(void* obj);

// Memory-manager precondition hook.  src: reasoned name
extern "C" void MemoryManager_UpdateInitState(void* heap, void* state);

// Memory-manager shutdown state.  src: reasoned name
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// Memory-manager singleton.  src: reasoned name
extern "C" char MemoryManager_Instance_cbuffer[];

// Element holding an atomic reference count at +0.  src: reasoned name
struct RefObj {
    volatile long refcount;
};

// Array of element pointers with a deallocating owner.  src: reasoned name
struct FreeArray : BSTArrayHeapAllocator {
    uint32_t size;      // +0x10
};

// Releases every element and optionally frees the block.  src: reasoned name
void BSTArray_Clear_BSScriptInternalVirtualMachine_2(FreeArray* self, bool freeMemory)
{
    void** data = (void**)self->data;
    if (data) {
        uint32_t count = self->size;
        if (count) {
            uint64_t remaining = count;
            do {
                RefObj* obj = (RefObj*)*data;
                if (obj) {
                    if (_InterlockedDecrement(&obj->refcount) == 0) {
                        BSScript_Array_dtor(obj);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(obj, false);
                    }
                }
                ++data;
            } while (--remaining);
        }
        if (freeMemory)
            self->Deallocate();
        self->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSScriptInternalVirtualMachine_2

// @f4 0x142762f80
namespace ns_BSTArray_Clear_BSScriptInternalVirtualMachine_3 {
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_Clear_BSScriptInternalVirtualMachine_3(RefCountedArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedObject** entry = static_cast<RefCountedObject**>(array->allocator.data);
            do {
                RefCountedObject* object = *entry;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSScriptInternalVirtualMachine_3

// @f4 0x142763000
namespace ns_BSTArray_Clear_BSScriptInternalVirtualMachine_4 {
void BSTSmartPointerIntrusiveRefCount_BSScript_Internal_ScriptNode_Release(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);

void BSTArray_Clear_BSScriptInternalVirtualMachine_4(int64_t *argument1,char argument2)

{

  uint64_t *value1;

  uint64_t value2;

  value1 = (uint64_t *)*argument1;

  if (value1 != (uint64_t *)0x0) {

    if (*(uint32_t *)(argument1 + 2) != 0) {

      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);

      do {

        BSTSmartPointerIntrusiveRefCount_BSScript_Internal_ScriptNode_Release((uint64_t)(*value1));

        value1 = value1 + 1;

        value2 = value2 - 1;

      } while (value2 != 0);

    }

    if (argument2 != '\0') {

      BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));

    }

    *(uint32_t *)(argument1 + 2) = 0;

  }

  return;

}
}   // namespace ns_BSTArray_Clear_BSScriptInternalVirtualMachine_4

// @f4 0x142763070
namespace ns_BSTArray_Clear_BSScriptInternalVirtualMachine_5 {
// The heap instance and its one-time initialisation guard.  src: reasoned names
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// Prepares the heap before its first use.  src: traced callee
extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);

// Destroys the object once its reference count reaches zero.  src: traced callee
extern "C" void BSScript_Struct_dtor(void* object);

// A reference-counted object; the count is the first dword.  src: reasoned name
struct RefObject {
    volatile long refCount;  // 0x00
};

// The array of reference-counted pointers.  src: reasoned name
struct RefArray : BSTArrayHeapAllocator {
    uint32_t count;  // 0x10
};

// Releases every element, optionally frees the block, and resets the count.
// src: reasoned name
void BSTArray_Clear_BSScriptInternalVirtualMachine_5(RefArray* self, bool freeMemory)
{
    RefObject** data = (RefObject**)self->data;
    if (data == NULL)
        return;

    uint32_t count = self->count;
    if (count != 0) {
        uint64_t remaining = count;
        do {
            RefObject* object = *data;
            if (object != NULL &&
                _InterlockedDecrement(&object->refCount) == 0) {
                BSScript_Struct_dtor(object);

                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(object, false);
            }
            ++data;
        } while (--remaining != 0);
    }

    if (freeMemory)
        self->Deallocate();
    self->count = 0;
}
}   // namespace ns_BSTArray_Clear_BSScriptInternalVirtualMachine_5

// @f4 0x142763120
namespace ns_BSTArray_Clear_BSScriptInternalVirtualMachine_6 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// Returns the memory manager, initialising it on first use.
inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct NameHolder;
void BSScript_Variable_Cleanup(NameHolder* holder);

struct NameHolder {
    __forceinline ~NameHolder() {
        BSScript_Variable_Cleanup(this);
    }

    void* data;
};

struct NamedItem {
    uint64_t unk00;
    NameHolder name;
};

struct NamedItemArray {
    void BSTArray_Clear_BSScriptInternalVirtualMachine_6(bool release);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Destroys and frees every item, then empties the array.
void NamedItemArray::BSTArray_Clear_BSScriptInternalVirtualMachine_6(bool release) {
    NamedItem** items = static_cast<NamedItem**>(allocator.data);
    if (items) {
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count; ++i) {
            NamedItem* item = items[i];
            if (item) {
                item->name.~NameHolder();
                GetMemoryManager()->Deallocate(item, false);
            }
        }
        if (release) {
            allocator.Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSScriptInternalVirtualMachine_6

// @f4 0x1427632d0
namespace ns_BSTObjectArena_Clear_BSScriptInternalVirtualMachine {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

// Reference-counted payload with a non-virtual destructor and heap delete.
struct SharedData_BSScript_Stack_dtor {
    volatile long refCount;

    ~SharedData_BSScript_Stack_dtor() throw();

    static void operator delete(void* memory) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
    }
};

// Reference-counted object with a virtual destructor.
class RefObject {
public:
    virtual ~RefObject() throw();

    volatile long refCount;
};

struct DequeEntry {
    uint64_t key;
    SharedData_BSScript_Stack_dtor* data;
    RefObject* object;

    ~DequeEntry() throw() {
        RefObject* o = object;
        if (o && _InterlockedDecrement(&o->refCount) == 0)
            delete o;
        SharedData_BSScript_Stack_dtor* d = data;
        if (d && _InterlockedDecrement(&d->refCount) == 0)
            delete d;
    }
};

struct DequeBlock {
    DequeEntry entries[32];
    DequeBlock* next;
};

// Paged deque of entries (blocks of 32, spare blocks kept for reuse).
struct BlockDeque {
    typedef DequeBlock Block;

    void* allocator;
    Block* firstBlock;          // 0x08
    Block** lastLink;           // 0x10
    Block* lastBlock;           // 0x18
    Block* spareBlocks;         // 0x20
    DequeEntry* back; // 0x28
    DequeEntry* front;// 0x30
    uint32_t count;             // 0x38

    void BSTObjectArenaScrapAlloc_Deallocate(Block* block) throw();
    void BSTObjectArena_Clear_BSScriptInternalVirtualMachine(bool release);
};

void BlockDeque::BSTObjectArena_Clear_BSScriptInternalVirtualMachine(bool release) {
    while (count != 0) {
        front->~DequeEntry();
        Block* first = firstBlock;
        ++front;
        if (front >= first->entries + 32) {
            Block* next = first->next;
            if (first == lastBlock) {
                back = 0;
                front = 0;
                lastLink = &firstBlock;
                lastBlock = 0;
            } else {
                front = next->entries;
            }
            if (release) {
                BSTObjectArenaScrapAlloc_Deallocate(first);
            } else {
                first->next = spareBlocks;
                spareBlocks = firstBlock;
            }
            firstBlock = next;
        }
        --count;
    }

    while (firstBlock != 0) {
        Block* next = firstBlock->next;
        if (firstBlock == lastBlock) {
            back = 0;
            front = 0;
            lastLink = &firstBlock;
            lastBlock = 0;
        } else {
            front = next->entries;
        }
        if (release) {
            BSTObjectArenaScrapAlloc_Deallocate(firstBlock);
        } else {
            firstBlock->next = spareBlocks;
            spareBlocks = firstBlock;
        }
        firstBlock = next;
    }

    lastBlock = 0;
    back = 0;
    front = 0;
    lastLink = &firstBlock;
    if (release) {
        while (spareBlocks != 0) {
            Block* next = spareBlocks->next;
            BSTObjectArenaScrapAlloc_Deallocate(spareBlocks);
            spareBlocks = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSScriptInternalVirtualMachine

// @f4 0x142763480
namespace ns_BSTSmallSharedArray_BSScript_Internal_AttachedScript_Clear {
// src: checked FO4 owned-array teardown reference; target count1 inline storage, low-bit tagging, ownership query/destructor and heap bindings recovered independently.
extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Heap MemoryManager_Instance_cbuffer;
inline void Free(void* p){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(p,false);}struct Item{int BSScript_Object_DecRef();void BSScript_Object_dtor();};struct Storage{uintptr_t* entries;void BSScript_Internal_AttachedScript_scalar_deleting_dtor(unsigned);};struct Object{unsigned count,field4;Storage storage;void BSTSmallSharedArray_BSScript_Internal_AttachedScript_Clear();};
void Object::BSTSmallSharedArray_BSScript_Internal_AttachedScript_Clear(){if(count==1){storage.BSScript_Internal_AttachedScript_scalar_deleting_dtor(0);count=0;}else if(count>1){for(unsigned i=0;i<count;++i){uintptr_t& slot=storage.entries[i];slot&=~(uintptr_t)1;Item* p=(Item*)slot;if(p&&p->BSScript_Object_DecRef()==0){p->BSScript_Object_dtor();Free(p);}}Free(storage.entries);count=0;}else count=0;}
}   // namespace ns_BSTSmallSharedArray_BSScript_Internal_AttachedScript_Clear

// @f4 0x142763570
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BSScriptInternalVirtualMachine {
// BSTLocklessQueue_PtrMultiProdCons_Clear_BSScriptInternalVirtualMachine: clears the object's 2 KB table and empties its four 128-byte buckets (their counts at +0x800,
// +0x880, +0x900 and +0x980).
// src: reasoned (name unknown)

struct Bucket {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_BSScriptInternalVirtualMachine();

    uint64_t         table[0x100];  // 000
    Bucket buckets[4];    // 800
};

void Object::BSTLocklessQueue_PtrMultiProdCons_Clear_BSScriptInternalVirtualMachine()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BSScriptInternalVirtualMachine

// @f4 0x1427635b0
namespace ns_BSTObjectArena_ClearFront_BSScriptInternalVirtualMachine {
// One entry of the ring: 24 bytes, stepped over by this routine.
struct RingEntry {
    uint64_t words[3];
};

// Fixed block of 32 entries, its current cursor and a pending counter.
struct EntryRing {
    uint8_t reserved00[0x08];
    RingEntry* blockBegin;
    uint8_t reserved10[0x20];
    RingEntry* cursor;
    uint32_t pending;
};

void BSScript_Internal_FunctionMessage_dtor(RingEntry* entry);
void BSTObjectArena_RemoveHeadPage_BSScriptInternalVirtualMachine(EntryRing* self, bool flag);

// Consumes the entry at the cursor and advances it, refilling the ring once it runs past the block.
void BSTObjectArena_ClearFront_BSScriptInternalVirtualMachine(EntryRing* self, bool flag)
{
    BSScript_Internal_FunctionMessage_dtor(self->cursor);
    self->cursor++;
    if (self->cursor >= self->blockBegin + 32) {
        BSTObjectArena_RemoveHeadPage_BSScriptInternalVirtualMachine(self, flag);
    }
    self->pending--;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSScriptInternalVirtualMachine

// @f4 0x142763600
namespace ns_BSTBTreePolicy_ClearImpl_BSScriptInternalVirtualMachine {
struct Node {
    char pad[0x30];
    Node* next;
};

struct Table {
    char pad0[8];
    uint32_t count;
    char pad1[4];
    char member[8];
    Node* head;
    void BSTBTreePolicy_ClearNode_BSScriptInternalVirtualMachine(void* member, void* out, bool flag) throw();
    void BSTObjectArenaScrapAlloc_Deallocate(Node* node) throw();
    void BSTBTreePolicy_ClearImpl_BSScriptInternalVirtualMachine(bool flag);
};

void Table::BSTBTreePolicy_ClearImpl_BSScriptInternalVirtualMachine(bool flag) {
    char tmp;
    BSTBTreePolicy_ClearNode_BSScriptInternalVirtualMachine(member, &tmp, flag);
    if (flag) {
        Node* n = head;
        while (n) {
            Node* cur = n;
            n = cur->next;
            BSTObjectArenaScrapAlloc_Deallocate(cur);
        }
    }
    count = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_BSScriptInternalVirtualMachine

// @f4 0x1427636e0
namespace ns_BSScript_Stack_ClearNext {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

// An object holding a reference-counted block at +0xa0.
struct BlockOwner
{
    uint64_t unk00[20];
    RefCountedBlock* block;
};

void BSScript_Stack_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Detaches the held block; the last owner runs its finaliser and hands the
// block to the default allocator.
void BSScript_Stack_ClearNext(BlockOwner* owner)
{
    RefCountedBlock* object = owner->block;
    if (object == nullptr)
        return;

    owner->block = nullptr;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    BSScript_Stack_dtor(object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
}   // namespace ns_BSScript_Stack_ClearNext

// @f4 0x1427637c0
namespace ns_BSTScatterTableKernel_ConstructEntry_BSScriptInternalVirtualMachine {
struct RefCounted
{
    uint8_t unknown000[8];
    long refCount;
};

struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void BSFixedString_ctor_BSFixedString(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void BSTScatterTableKernel_ConstructEntry_BSScriptInternalVirtualMachine(TargetObject* object, void* value, void* context, RefCounted** source)
{
    if (object == NULL)
        return;
    BSFixedString_ctor_BSFixedString(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement(&(*source)->refCount);
    object->unknown010 = value;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSScriptInternalVirtualMachine

// @f4 0x142763810
namespace ns_BSTScatterTableKernel_ConstructEntry_BSScriptInternalVirtualMachine_2 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void BSFixedString_ctor_BSFixedString(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void BSTScatterTableKernel_ConstructEntry_BSScriptInternalVirtualMachine_2(TargetObject* object, void* value, void* context, void** source)
{
    if (object == NULL)
        return;
    BSFixedString_ctor_BSFixedString(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    object->unknown010 = value;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSScriptInternalVirtualMachine_2

// @f4 0x142763890
namespace ns_BSTScatterTableKernel_ConstructEntry_BSScriptInternalVirtualMachine_3 {
struct Object {
    char pad00[0x18];
    void* extra;  // 18
};
void BSTScatterTableDefaultKVStorage_ctor_u_int64_BSTSmallSharedArray_BSScript_Internal_AttachedScript(Object* object, void* first, void* second);

// Constructs the object (when there is one) through BSTScatterTableDefaultKVStorage_ctor_u_int64_BSTSmallSharedArray_BSScript_Internal_AttachedScript, then stores extra at +0x18.
void BSTScatterTableKernel_ConstructEntry_BSScriptInternalVirtualMachine_3(Object* object, void* extra, void* first, void* second)
{
    if (object) {
        BSTScatterTableDefaultKVStorage_ctor_u_int64_BSTSmallSharedArray_BSScript_Internal_AttachedScript(object, first, second);
        object->extra = extra;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSScriptInternalVirtualMachine_3

// @f4 0x142763900
namespace ns_BSTScatterTableKernel_ConstructEntry_BSScriptInternalVirtualMachine_4 {
struct Object {
    void* first;   // 00
    void* second;  // 08
    void* extra;   // 10
};
void BSScript_Object_IncRef(void* second);

// Constructs the object (when there is storage): both pointers (a reference added to the second through BSScript_Object_IncRef) and extra.
void BSTScatterTableKernel_ConstructEntry_BSScriptInternalVirtualMachine_4(Object* object, void* extra, void** first, void** second)
{
    if (object) {
        object->first = *first;
        object->second = *second;
        if (*second) {
            BSScript_Object_IncRef(*second);
        }
        object->extra = extra;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSScriptInternalVirtualMachine_4

// @f4 0x1427639a0
namespace ns_BSTFreeList_BSScript_Internal_FunctionMessage_Deallocate {
// src: reasoned name — intrusive, lock-protected free-list push.

struct ListNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    ListNode* next;   // 0x18
};

struct ListHead {
    void* vtbl;        // 0x00
    BSSpinLock lock;   // 0x08
    ListNode* head;    // 0x10
};

void BSScript_Internal_FunctionMessage_dtor(ListNode* node);

void BSTFreeList_BSScript_Internal_FunctionMessage_Deallocate(ListHead* self, ListNode** slot)
{
    BSScript_Internal_FunctionMessage_dtor(*slot);

    while (_InterlockedCompareExchange((long*)&self->lock, 1, 0) != 0) {
    }
    _mm_mfence();

    (*slot)->next = self->head;
    self->head = *slot;
    *slot = NULL;

    _mm_mfence();
    _InterlockedCompareExchange((long*)&self->lock, 0, 1);
}
}   // namespace ns_BSTFreeList_BSScript_Internal_FunctionMessage_Deallocate

// @f4 0x142763a00
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSScriptInternalVirtualMachine {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSScriptInternalVirtualMachine(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSScriptInternalVirtualMachine

// @f4 0x142763a40
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSScriptInternalVirtualMachine_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSScriptInternalVirtualMachine_2(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSScriptInternalVirtualMachine_2

// @f4 0x142763a80
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSScriptInternalVirtualMachine_3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSScriptInternalVirtualMachine_3(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSScriptInternalVirtualMachine_3

// @f4 0x142763ac0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSScriptInternalVirtualMachine_4 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSScriptInternalVirtualMachine_4(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSScriptInternalVirtualMachine_4

// @f4 0x142763b00
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSScriptInternalVirtualMachine_5 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSScriptInternalVirtualMachine_5(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSScriptInternalVirtualMachine_5

// @f4 0x142763b40
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSScriptInternalVirtualMachine_6 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSScriptInternalVirtualMachine_6(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSScriptInternalVirtualMachine_6

// @f4 0x142763b80
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSScriptInternalVirtualMachine_7 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSScriptInternalVirtualMachine_7(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSScriptInternalVirtualMachine_7

// @f4 0x142763bc0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSScriptInternalVirtualMachine_8 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSScriptInternalVirtualMachine_8(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSScriptInternalVirtualMachine_8

// @f4 0x142763c00
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSScriptInternalVirtualMachine_9 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSScriptInternalVirtualMachine_9(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSScriptInternalVirtualMachine_9

// @f4 0x142763c40
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSScriptInternalVirtualMachine_10 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSScriptInternalVirtualMachine_10(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSScriptInternalVirtualMachine_10

// @f4 0x142763c80
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSScriptInternalVirtualMachine_11 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSScriptInternalVirtualMachine_11(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSScriptInternalVirtualMachine_11

// @f4 0x142763cf0
namespace ns_BSTBTreePolicy_DeleteNode_BSScriptInternalVirtualMachine {
void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode_BSScriptInternalVirtualMachine(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_BSScriptInternalVirtualMachine

// @f4 0x142763d60
namespace ns_BSTScatterTableKernel_DestructEntry_BSScriptInternalVirtualMachine {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};
inline void* operator new(unsigned __int64, void* apWhere) throw()
{
	return apWhere;
}

void BSTScatterTableKernel_DestructEntry_BSScriptInternalVirtualMachine(void** apThis)
{
	apThis[2] = 0;
	RefCounted* pObject = static_cast<RefCounted*>(apThis[1]);
	if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
		pObject->Dtor(1);
	reinterpret_cast<BSFixedString*>(apThis)->~BSFixedString();
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_BSScriptInternalVirtualMachine

// @f4 0x142763db0
namespace ns_BSTScatterTableKernel_DestructEntry_BSScriptInternalVirtualMachine_2 {
struct FixedString
{
    const char* text;
};

struct ReferencedObject
{
    virtual void Destroy(uint32_t deletionFlags);

    volatile long references;
};

struct ResourceBinding
{
    FixedString name;
    ReferencedObject* resource;
    void* binding;
};

void BSFixedString_dtor(FixedString* name);

void BSTScatterTableKernel_DestructEntry_BSScriptInternalVirtualMachine_2(ResourceBinding* entry)
{
    entry->binding = 0;
    ReferencedObject* resource = entry->resource;
    if (resource && !_InterlockedDecrement(&resource->references))
        resource->Destroy(1);
    return BSFixedString_dtor(&entry->name);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_BSScriptInternalVirtualMachine_2

// @f4 0x142763f50
namespace ns_BSTArray_DestructItems_BSScriptInternalVirtualMachine_2 {
class MemoryManager {
public:
    void MemoryManager_UpdateInitState(unsigned*);
    void Deallocate(void*, bool);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;

namespace BSScript {
class Object {
public:
    unsigned BSScript_Object_DecRef();
    void BSScript_Object_dtor();

    ~Object() { BSScript_Object_dtor(); }
    static void operator delete(void* object)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
};
}

template<class T>
class BSTSmartPointer {
    T* ptr;
public:
    ~BSTSmartPointer()
    {
        T* object = ptr;
        if (object && object->BSScript_Object_DecRef() == 0)
            delete object;
    }
};

namespace BSScript { namespace Internal {
class VirtualMachine {
public:
    struct QueuedUnbindRefs {
        BSTSmartPointer<Object> obj;
        unsigned refCount;
    };
};
} }

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x142763f50
void BSTArray<BSScript::Internal::VirtualMachine::QueuedUnbindRefs, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    typedef BSScript::Internal::VirtualMachine::QueuedUnbindRefs QueuedUnbindRefs;
    QueuedUnbindRefs* next = static_cast<QueuedUnbindRefs*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~QueuedUnbindRefs();
}
}   // namespace ns_BSTArray_DestructItems_BSScriptInternalVirtualMachine_2

// @f4 0x142763fe0
namespace ns_BSTArray_DestructItems_BSScriptInternalVirtualMachine_3 {
// A reference-counted object whose count is its first field.  src: reasoned name
struct RefObject {
    volatile long refCount;  // 0x00
};

// A reference-counted payload whose count sits at +0x08.  src: reasoned name
struct Payload {
    uint8_t pad000[0x08];
    volatile long refCount;  // 0x08
};

// One table slot: a payload and a reference-counted object.  src: reasoned name
struct Slot {
    RefObject* object;  // 0x00
    Payload* payload;   // 0x08
};

// The table whose slots start at +0x08.  src: reasoned name
struct SlotTable {
    uint8_t pad000[0x08];
    Slot* slots;  // 0x08
};

extern "C" void BSScript_Stack_dtor(RefObject* object);

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* manager, int* state);

// Releases the payload and the object of each of the count slots from the given index.
// src: reasoned name
void BSTArray_DestructItems_BSScriptInternalVirtualMachine_3(SlotTable* self, uint32_t index, uint32_t count)
{
    Slot* slot = &self->slots[index];
    if (count == 0)
        return;

    uint64_t remaining = count;
    do {
        Payload* payload = slot->payload;
        if (payload != NULL && _InterlockedDecrement(&payload->refCount) == 0) {
            void** vtbl = *(void***)payload;
            ((void (*)(Payload*, uint32_t))vtbl[0])(payload, 1);
        }

        RefObject* object = slot->object;
        if (object != NULL && _InterlockedDecrement(&object->refCount) == 0) {
            BSScript_Stack_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(object, false);
        }

        ++slot;
    } while (--remaining);
}
}   // namespace ns_BSTArray_DestructItems_BSScriptInternalVirtualMachine_3

// @f4 0x142764080
namespace ns_BSTArray_DestructItems_BSScriptInternalVirtualMachine_4 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);

namespace BSScript { class Stack; }
extern void BSScript_Stack_dtor(BSScript::Stack*);

namespace BSScript {
    class Stack {
    public:
        long refCount;

    };
    namespace Internal {
        class IFuncCallQuery {
        public:
            virtual ~IFuncCallQuery();
            long refCount;
        };
        struct SuspendedStack {
            Stack* pStack;
            IFuncCallQuery* pFuncCallQuery;
            ~SuspendedStack() {
                IFuncCallQuery* query = pFuncCallQuery;
                if (query && !_InterlockedDecrement(&query->refCount))
                    delete query;
                Stack* stack = pStack;
                if (stack && !_InterlockedDecrement(&stack->refCount))
                {
                    BSScript_Stack_dtor(stack);
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Instance_cbuffer.Deallocate(stack, false);
                }
            }
        };
    }
}
template<class T, class Allocator> class BSTArray;
template<> class BSTArray<BSScript::Internal::SuspendedStack, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

// src: PC_PDB_2019 0x142764080
void BSTArray<BSScript::Internal::SuspendedStack, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    BSScript::Internal::SuspendedStack* item = static_cast<BSScript::Internal::SuspendedStack*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++item)
        item->~SuspendedStack();
}
}   // namespace ns_BSTArray_DestructItems_BSScriptInternalVirtualMachine_4

// @f4 0x142764120
namespace ns_BSTArray_DestructItems_BSScriptInternalVirtualMachine_5 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// A reference-counted object whose class is not identified yet; the count is its first field.
struct Unknown_Object_142764120 {
    long refCount;
};

void BSScript_Array_dtor(Unknown_Object_142764120* object);

// A buffer of references to Unknown_Object_142764120.
struct Unknown_Buffer_142764120 {
    Unknown_Object_142764120** entries;
};

void BSTArray_DestructItems_BSScriptInternalVirtualMachine_5(Unknown_Buffer_142764120* buffer, uint32_t index, uint32_t count)
{
    Unknown_Object_142764120** entry = buffer->entries + index;
    for (uint32_t i = 0; i < count; ++i, ++entry) {
        Unknown_Object_142764120* object = *entry;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            BSScript_Array_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(object, false);
        }
    }
}
}   // namespace ns_BSTArray_DestructItems_BSScriptInternalVirtualMachine_5

// @f4 0x1427641a0
namespace ns_BSTArray_DestructItems_BSScriptInternalVirtualMachine_6 {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray
{
    NiRefObject** data;  // 00
};

void BSTArray_DestructItems_BSScriptInternalVirtualMachine_6(RefObjectPtrArray* a_array, uint32_t a_start, uint32_t a_count)
{
    NiRefObject** iter = a_array->data + a_start;
    for (uint32_t i = 0; i < a_count; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}
}   // namespace ns_BSTArray_DestructItems_BSScriptInternalVirtualMachine_6

// @f4 0x1427641f0
namespace ns_BSTArray_DestructItems_BSScriptInternalVirtualMachine_7 {
void BSTSmartPointerIntrusiveRefCount_BSScript_Internal_ScriptNode_Release(void* object);

struct PointerArrayOwner
{
    void** items;
};

void BSTArray_DestructItems_BSScriptInternalVirtualMachine_7(PointerArrayOwner* owner, uint32_t index, uint32_t count)
{
    void** item = &owner->items[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        BSTSmartPointerIntrusiveRefCount_BSScript_Internal_ScriptNode_Release(*item);
        ++item;
    }
}
}   // namespace ns_BSTArray_DestructItems_BSScriptInternalVirtualMachine_7

// @f4 0x142764230
namespace ns_BSTArray_DestructItems_BSScriptInternalVirtualMachine_8 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// A reference-counted object whose class is not identified yet; the count is its first field.
struct Unknown_Object_142764230 {
    long refCount;
};

void BSScript_Struct_dtor(Unknown_Object_142764230* object);

// A buffer of references to Unknown_Object_142764230.
struct Unknown_Buffer_142764230 {
    Unknown_Object_142764230** entries;
};

void BSTArray_DestructItems_BSScriptInternalVirtualMachine_8(Unknown_Buffer_142764230* buffer, uint32_t index, uint32_t count)
{
    Unknown_Object_142764230** entry = buffer->entries + index;
    for (uint32_t i = 0; i < count; ++i, ++entry) {
        Unknown_Object_142764230* object = *entry;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            BSScript_Struct_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(object, false);
        }
    }
}
}   // namespace ns_BSTArray_DestructItems_BSScriptInternalVirtualMachine_8

// @f4 0x1427642b0
namespace ns_BSTArray_DestructItems_BSScriptInternalVirtualMachine_9 {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool) throw();

namespace BSScript {
class Variable;
}
extern void BSScript_Variable_Cleanup(BSScript::Variable*) throw();

namespace BSScript {
class Variable {
    size_t type;
    size_t value;
public:
    ~Variable() throw() { BSScript_Variable_Cleanup(this); }
};
namespace Internal {
class VirtualMachine {
public:
    struct PendingLatentReturn {
        unsigned stackID;
        Variable returnValue;

        static void operator delete(void* ptr) throw() {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
        }
    };
};
}
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned, unsigned);
};
typedef std::unique_ptr<BSScript::Internal::VirtualMachine::PendingLatentReturn> ReturnPtr;
template<>
// src: PC_PDB_2019 0x1427642b0
void BSTArray<ReturnPtr,BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    ReturnPtr* next = static_cast<ReturnPtr*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~ReturnPtr();
}
}   // namespace ns_BSTArray_DestructItems_BSScriptInternalVirtualMachine_9

// @f4 0x1427643e0
namespace ns_BSTCommonLLMessageQueue_BSScript_Internal_FunctionMessage_DoTryPop {
namespace BSScript
{
    namespace Internal
    {
        struct FunctionMessage;
        struct IFuncCallQuery;
    }
    struct Stack;
}

struct RefCountedObject
{
    virtual void Destroy(int);
    int refCount;
};

struct BSTSmartPointerStack
{
    BSScript::Stack* ptr;
};

struct BSTSmartPointerFuncQuery
{
    BSScript::Internal::IFuncCallQuery* ptr;
};

namespace BSScript
{
    namespace Internal
    {
        struct FunctionMessage
        {
            int eType;
            uint8_t pad04[4];
            BSTSmartPointerStack pStack;
            BSTSmartPointerFuncQuery pFuncQuery;
        };
    }
}

struct BSTFreeListElemFunctionMessage
{
    BSScript::Internal::FunctionMessage value;
    BSTFreeListElemFunctionMessage* next;
};

struct BSTCommonLLMessageQueueFunctionMessage
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual bool DoTryPop(BSScript::Internal::FunctionMessage& aMessage);
    uint8_t pad08[8];
    void* pFreeList;
    BSTFreeListElemFunctionMessage* pHead;
    BSTFreeListElemFunctionMessage** ppTail;
};

void BSScript_Internal_FunctionMessage_dtor(BSScript::Internal::FunctionMessage* message);
void BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_5(BSTSmartPointerStack* dst, BSTSmartPointerStack* src);

// src: PC_PDB_2019 0x1427643e0
bool BSTCommonLLMessageQueueFunctionMessage::DoTryPop(BSScript::Internal::FunctionMessage& aMessage)
{
    BSTFreeListElemFunctionMessage* elem = this->pHead;
    if (elem != 0)
    {
        int result = 1;
        aMessage.eType = elem->value.eType;
        BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_5((BSTSmartPointerStack*)((uint8_t*)&aMessage + 8), (BSTSmartPointerStack*)((uint8_t*)&elem->value + 8));

        RefCountedObject* newRef = (RefCountedObject*)elem->value.pFuncQuery.ptr;
        RefCountedObject* oldRef = (RefCountedObject*)aMessage.pFuncQuery.ptr;
        if (newRef != oldRef)
        {
            if (newRef != 0)
            {
                _InterlockedIncrement((long*)&newRef->refCount);
            }
            aMessage.pFuncQuery.ptr = (BSScript::Internal::IFuncCallQuery*)newRef;
            if (oldRef != 0)
            {
                if (_InterlockedDecrement((long*)&oldRef->refCount) == 0)
                {
                    oldRef->Destroy(result);
                }
            }
        }

        RefCountedObject* freeList = (RefCountedObject*)this->pFreeList;
        this->pHead = elem->next;
        BSScript_Internal_FunctionMessage_dtor(&elem->value);

        long expected = 0;
        while (_InterlockedCompareExchange((long*)&freeList->refCount, result, expected) != expected)
        {
        }
        _mm_mfence();

        elem->next = *(BSTFreeListElemFunctionMessage**)((uint8_t*)freeList + 0x10);
        *(BSTFreeListElemFunctionMessage**)((uint8_t*)freeList + 0x10) = elem;
        _mm_mfence();

        long zero = 0;
        _InterlockedCompareExchange((long*)&freeList->refCount, zero, result);
        return (result & 0xff) != 0;
    }
    return false;
}
}   // namespace ns_BSTCommonLLMessageQueue_BSScript_Internal_FunctionMessage_DoTryPop

// @f4 0x1427644b0
namespace ns_BSTCommonMessageQueue_BSScript_Internal_FunctionMessage_DoTryPop {
// Always false (a trivial override).
bool BSTCommonMessageQueue_BSScript_Internal_FunctionMessage_DoTryPop()
{
    return false;
}
}   // namespace ns_BSTCommonMessageQueue_BSScript_Internal_FunctionMessage_DoTryPop

// @f4 0x1427644c0
namespace ns_BSTCommonLLMessageQueue_BSScript_Internal_FunctionMessage_DoTryPush {
struct BSTSmartPointerIntrusiveRefCount;

namespace BSScript {
    // src: RTTI (intrusive count at +0x00, no vtable)
    class Stack {
    public:
        long uiRefCount;
    };

    namespace Internal {
        // src: PC_PDB_2019 (class name; intrusive count at +0x08)
        class IFuncCallQuery {
        public:
            virtual ~IFuncCallQuery();

            long uiRefCount;
        };
    }

}

// Intrusive smart pointer.  src: PC_PDB_2019
template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (pPtr) {
            _InterlockedIncrement(&pPtr->uiRefCount);
        }
    }
    ~BSTSmartPointer();

    T* pPtr;
};

namespace BSScript {
    namespace Internal {
        // src: PC_PDB_2019 (class name; members reasoned from the copy)
        struct FunctionMessage {
            unsigned int eType;
            BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> pStack;
            BSTSmartPointer<IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> pFuncQuery;
        };
    }
}

// src: PC_PDB_2019 (class names)
template <class T>
struct BSTFreeListElem {
    T elem;
    BSTFreeListElem* next;
};

template <class T>
class BSTFreeList {
public:
    template <class U>
    bool Allocate(BSTFreeListElem<T>*& arElement, U aValue);
};

// src: PC_PDB_2019
template <class T>
class BSTCommonMessageQueue {
public:
    virtual ~BSTCommonMessageQueue();
    virtual bool Push(const T& aMessage);
    virtual bool TryPush(const T& aMessage);
    virtual bool Pop(T& aMessage);
    virtual bool TryPop(T& aMessage);
    virtual bool DoTryPush(const T& aMessage);
    virtual bool DoTryPop(T& aMessage);

    long lock;
};

// src: PC_PDB_2019
template <class T>
class BSTCommonLLMessageQueue : public BSTCommonMessageQueue<T> {
public:
    virtual bool DoTryPush(const T& aMessage);

    BSTFreeList<T>* pFreeList;
    BSTFreeListElem<T>* pHead;
    BSTFreeListElem<T>** ppTail;
};

typedef BSScript::Internal::FunctionMessage FunctionMessage;

// src: PC_PDB_2019 0x1427644c0
template <>
bool BSTCommonLLMessageQueue<FunctionMessage>::DoTryPush(const FunctionMessage& aMessage)
{
    BSTFreeListElem<FunctionMessage>* element = nullptr;
    bool pushed = false;
    if (pFreeList && pFreeList->Allocate(element, aMessage)) {
        if (!pHead) {
            ppTail = &pHead;
        }
        BSTFreeListElem<FunctionMessage>* added = element;
        *ppTail = added;
        pushed = true;
        BSTFreeListElem<FunctionMessage>** next = &added->next;
        *next = nullptr;
        ppTail = next;
    }
    return pushed;
}
}   // namespace ns_BSTCommonLLMessageQueue_BSScript_Internal_FunctionMessage_DoTryPush

// @f4 0x142764560
namespace ns_BSTCommonMessageQueue_BSScript_Internal_FunctionMessage_DoTryPush {
// Always false (a trivial override).
bool BSTCommonMessageQueue_BSScript_Internal_FunctionMessage_DoTryPush()
{
    return false;
}
}   // namespace ns_BSTCommonMessageQueue_BSScript_Internal_FunctionMessage_DoTryPush

// @f4 0x142764570
namespace ns_BSTFreeListElem_BSScript_Internal_FunctionMessage_Elem {
struct Holder
{
    void* unk00;
};

Holder* BSTFreeListElem_BSScript_Internal_FunctionMessage_Elem(Holder* self)
{
    return self;
}
}   // namespace ns_BSTFreeListElem_BSScript_Internal_FunctionMessage_Elem

// @f4 0x142764580
namespace ns_BSTHashMapBase_End_BSScriptInternalVirtualMachine {
void** BSTHashMapBase_End_BSScriptInternalVirtualMachine(char* apThis, void** apOut)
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
}   // namespace ns_BSTHashMapBase_End_BSScriptInternalVirtualMachine

// @f4 0x1427645b0
namespace ns_BSTHashMapBase_End_BSScriptInternalVirtualMachine_2 {
void** BSTHashMapBase_End_BSScriptInternalVirtualMachine_2(char* apThis, void** apOut)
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
}   // namespace ns_BSTHashMapBase_End_BSScriptInternalVirtualMachine_2

// @f4 0x1427645e0
namespace ns_BSTHashMapBase_End_BSScriptInternalVirtualMachine_3 {
struct Entry {
    char data[0x20];
};
struct Range {
    Entry* first;
    Entry* last;
};
struct Object {
    char pad00[0xc];
    uint32_t count;             // 0C
    char pad10[0x18];
    Entry* entries;   // 28
};

// The empty range at the end of the entries (both null when there are none).
Range* BSTHashMapBase_End_BSScriptInternalVirtualMachine_3(Object* object, Range* range)
{
    Entry* entries = object->entries;
    if (entries) {
        Entry* end = entries + object->count;
        range->first = end;
        range->last = end;
        return range;
    }
    range->first = 0;
    range->last = 0;
    return range;
}
}   // namespace ns_BSTHashMapBase_End_BSScriptInternalVirtualMachine_3

// @f4 0x142764610
namespace ns_BSTObjectArena_End_BSScriptInternalVirtualMachine {
// src: REASONED builds the current iterator state, following the next chunk when needed.
uintptr_t* GetCurrentChunkIteratorAtBoundary300(const uintptr_t* fields, uintptr_t* result) {
    const uintptr_t chunk = fields[3];
    uintptr_t current = fields[5];
    if (chunk && current >= chunk + 0x300) {
        const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x300);
        current = next ? next : current;
    }
    result[0] = current;
    result[1] = 0;
    return result;
}
}   // namespace ns_BSTObjectArena_End_BSScriptInternalVirtualMachine

// @f4 0x142764650
namespace ns_BSTScatterTableBase_EndImpl_BSScriptInternalVirtualMachine {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* BSTScatterTableBase_EndImpl_BSScriptInternalVirtualMachine(TargetObject* this_ptr, void** out_ptr_pair) {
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
}   // namespace ns_BSTScatterTableBase_EndImpl_BSScriptInternalVirtualMachine

// @f4 0x142764680
namespace ns_BSTScatterTableBase_EndImpl_BSScriptInternalVirtualMachine_2 {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* BSTScatterTableBase_EndImpl_BSScriptInternalVirtualMachine_2(TargetObject* this_ptr, void** out_ptr_pair) {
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
}   // namespace ns_BSTScatterTableBase_EndImpl_BSScriptInternalVirtualMachine_2

// @f4 0x1427646b0
namespace ns_BSTScatterTableBase_EndImpl_BSScriptInternalVirtualMachine_3 {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* BSTScatterTableBase_EndImpl_BSScriptInternalVirtualMachine_3(TargetObject* this_ptr, void** out_ptr_pair) {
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
}   // namespace ns_BSTScatterTableBase_EndImpl_BSScriptInternalVirtualMachine_3

// @f4 0x1427646e0
namespace ns_BSTScatterTableBase_EndImpl_BSScriptInternalVirtualMachine_4 {
struct Iter {
    void* cur;
    void* last;
    Iter(void* a, void* b) : cur(a), last(b) {}
    Iter(const Iter& o) : cur(o.cur), last(o.last) {}
};

struct Table {
    uint32_t pad0;
    uint32_t count;
    char pad1[0x18];
    char* entries;

    Iter BSTScatterTableBase_EndImpl_BSScriptInternalVirtualMachine_4();
};

Iter Table::BSTScatterTableBase_EndImpl_BSScriptInternalVirtualMachine_4() {
        if (entries) {
            char* e = entries + ((uint64_t)count << 4);
            return Iter(e, e);
        }
        return Iter(0, 0);
    }
}   // namespace ns_BSTScatterTableBase_EndImpl_BSScriptInternalVirtualMachine_4

// @f4 0x142764710
namespace ns_BSTScatterTableBase_EndImpl_BSScriptInternalVirtualMachine_5 {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* BSTScatterTableBase_EndImpl_BSScriptInternalVirtualMachine_5(TargetObject* this_ptr, void** out_ptr_pair) {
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
}   // namespace ns_BSTScatterTableBase_EndImpl_BSScriptInternalVirtualMachine_5

// @f4 0x142764740
namespace ns_BSTScatterTableBase_EndImpl_BSScriptInternalVirtualMachine_6 {
// One 0x18-byte entry.
struct Entry
{
    uint64_t unk00[3];
};

// An iterator: the current entry and the end.
struct Iterator
{
    Iterator(Entry* entry, Entry* last) : entry(entry), last(last) {}

    Entry* entry; // 0x00
    Entry* last;  // 0x08
};

// src: modding community (BSTScatterTable)
struct ScatterTable
{
    Iterator BSTScatterTableBase_EndImpl_BSScriptInternalVirtualMachine_6();

    uint32_t         unk00;
    uint32_t         capacity; // 0x04
    uint8_t          unk08[0x18];
    Entry* entries;  // 0x20
};

// end(): an iterator past the last entry.
Iterator ScatterTable::BSTScatterTableBase_EndImpl_BSScriptInternalVirtualMachine_6()
{
    if (entries)
    {
        Entry* last = entries + capacity;
        return Iterator(last, last);
    }
    return Iterator(NULL, NULL);
}
}   // namespace ns_BSTScatterTableBase_EndImpl_BSScriptInternalVirtualMachine_6

// @f4 0x142764770
namespace ns_BSTScatterTableBase_EndImpl_BSScriptInternalVirtualMachine_7 {
// A 32-byte element stored in the container's array.
struct RangeEntry {
    uint64_t slots[4];
};

// The two-pointer result written by BSTScatterTableBase_EndImpl_BSScriptInternalVirtualMachine_7.
struct EntryPointerPair {
    RangeEntry* first;
    RangeEntry* second;
};

// The object whose array is inspected.  The element count and the element data
// pointer are at offsets 0x4 and 0x20 respectively.
struct EntryContainer {
    uint32_t reserved0;
    uint32_t count;
    uint8_t reserved1[0x18];
    RangeEntry* data;
};

// BSTScatterTableBase_EndImpl_BSScriptInternalVirtualMachine_7: writes the one-past-the-end pointer of the container's array
// into both slots of the result, or a null pointer when the array is empty.
EntryPointerPair* BSTScatterTableBase_EndImpl_BSScriptInternalVirtualMachine_7(EntryContainer* owner, EntryPointerPair* result) {
    RangeEntry* data = owner->data;
    RangeEntry* end = data ? data + owner->count : nullptr;
    result->first = end;
    result->second = end;
    return result;
}
}   // namespace ns_BSTScatterTableBase_EndImpl_BSScriptInternalVirtualMachine_7

// @f4 0x1427647a0
namespace ns_BSTScatterTableBase_EndImpl_BSScriptInternalVirtualMachine_8 {
struct Entry {
    char data[0x20];
};
struct Range {
    Entry* first;
    Entry* last;
};
struct Object {
    char pad00[4];
    uint32_t count;             // 04
    char pad08[0x18];
    Entry* entries;   // 20
};

// The empty range at the end of the entries (both null when there are none).
Range* BSTScatterTableBase_EndImpl_BSScriptInternalVirtualMachine_8(Object* object, Range* range)
{
    Entry* entries = object->entries;
    if (entries) {
        Entry* end = entries + object->count;
        range->first = end;
        range->last = end;
        return range;
    }
    range->first = 0;
    range->last = 0;
    return range;
}
}   // namespace ns_BSTScatterTableBase_EndImpl_BSScriptInternalVirtualMachine_8

// @f4 0x1427647d0
namespace ns_BSTScatterTableBase_EndImpl_BSScriptInternalVirtualMachine_9 {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* BSTScatterTableBase_EndImpl_BSScriptInternalVirtualMachine_9(TargetObject* this_ptr, void** out_ptr_pair) {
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
}   // namespace ns_BSTScatterTableBase_EndImpl_BSScriptInternalVirtualMachine_9

// @f4 0x142764800
namespace ns_BSTScatterTableBase_EndImpl_BSScriptInternalVirtualMachine_10 {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* BSTScatterTableBase_EndImpl_BSScriptInternalVirtualMachine_10(TargetObject* this_ptr, void** out_ptr_pair) {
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
}   // namespace ns_BSTScatterTableBase_EndImpl_BSScriptInternalVirtualMachine_10

// @f4 0x142764830
namespace ns_BSTHashMapBase_Find {
void BSTScatterTableBase_FindImpl(void*, void*);

void* BSTHashMapBase_Find(void* apArg1, void* apArg2)
{
    BSTScatterTableBase_FindImpl(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace ns_BSTHashMapBase_Find

// @f4 0x142764850
namespace ns_BSTScatterTableBase_FindImpl {
// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t data, uint32_t seed);

// Scatter-table entry: key, 16 bytes of payload, chain link. src: PDB 1.10.155
struct ScatterEntry
{
    uint64_t key;                // +0x00
    char value[0x10];            // +0x08
    ScatterEntry* pNext;         // +0x18, null when the slot is empty
};

struct ScatterIterator
{
    ScatterIterator() : pCurr(nullptr), pEnd(nullptr) {}
    ScatterIterator(ScatterEntry* curr, ScatterEntry* end) : pCurr(curr), pEnd(end) {}
    ScatterEntry* pCurr;
    ScatterEntry* pEnd;
};

// Scatter-table header/kernel layout. src: PDB 1.10.155
struct ScatterTable
{
    uint32_t pad00;              // +0x00
    uint32_t uiSize;             // +0x04
    char pad08[0x8];             // +0x08
    ScatterEntry* pTerminator;   // +0x10
    char pad18[0x8];             // +0x18
    ScatterEntry* pTable;        // +0x20

    ScatterEntry* FindEntry(ScatterEntry* entries, uint32_t hash, const uint64_t& key) const;

    // BSTScatterTableBase<...>::FindImpl  // src: PC_PDB_2019 0x142764850
    ScatterIterator BSTScatterTableBase_FindImpl(const uint64_t& aKey);
};

ScatterEntry* ScatterTable::FindEntry(ScatterEntry* entries, uint32_t hash, const uint64_t& key) const
{
    if (entries == nullptr)
        return nullptr;
    ScatterEntry* entry = &entries[hash & (uiSize - 1)];
    if (entry == nullptr || entry->pNext == nullptr)
        return nullptr;
    do
    {
        if (entry->key == key)
            return entry;
        entry = entry->pNext;
    } while (entry != nullptr && entry != pTerminator);
    return nullptr;
}

ScatterIterator ScatterTable::BSTScatterTableBase_FindImpl(const uint64_t& aKey)
{
    ScatterIterator iter;
    if (pTable != nullptr)
    {
        iter.pEnd = pTable + uiSize;
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, aKey, 0);
        iter.pCurr = FindEntry(pTable, hash, aKey);
        if (iter.pCurr == nullptr)
            iter.pCurr = iter.pEnd;
    }
    return ScatterIterator(iter.pCurr, iter.pEnd);
}
}   // namespace ns_BSTScatterTableBase_FindImpl

// @f4 0x142764960
namespace ns_BSTHashMapBase_GetAt_BSScriptInternalVirtualMachine {
struct HashTable;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_4(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, key, 0);
        return BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_4(this, entries, hash, key, value);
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
bool BSTHashMapBase_GetAt_BSScriptInternalVirtualMachine(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSScriptInternalVirtualMachine

// @f4 0x1427649d0
namespace ns_BSTHashMapBase_GetAt_BSScriptInternalVirtualMachine_2 {
struct HashTable;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_8(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, key, 0);
        return BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_8(this, entries, hash, key, value);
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
bool BSTHashMapBase_GetAt_BSScriptInternalVirtualMachine_2(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSScriptInternalVirtualMachine_2

// @f4 0x142764a30
namespace ns_BSTHashMapBase_GetAt_BSScriptInternalVirtualMachine_3 {
extern "C" void BSFixedString_operator_assign_BSFixedString(void* self, void* ptr);
extern "C" void BSScript_Variable_Assign(void* self, void* ptr);

extern "C" void BSTHashMapBase_GetAt_BSScriptInternalVirtualMachine_3(void* self, void** ptrPtr, void* r8, void* r9)
{
    void* ptr = *ptrPtr;
    if (ptr != nullptr) {
        BSFixedString_operator_assign_BSFixedString(r8, ptr);
        BSScript_Variable_Assign(r9, reinterpret_cast<uint8_t*>(*ptrPtr) + 8);
    }
}
}   // namespace ns_BSTHashMapBase_GetAt_BSScriptInternalVirtualMachine_3

// @f4 0x142764a70
namespace ns_BSTHashMapBase_GetAt_u_int64_BSScript_Internal_VirtualMachine_LoadedArrayEntry {
struct HashTable;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, key, 0);
        return BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine(this, entries, hash, key, value);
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
bool BSTHashMapBase_GetAt_u_int64_BSScript_Internal_VirtualMachine_LoadedArrayEntry(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace ns_BSTHashMapBase_GetAt_u_int64_BSScript_Internal_VirtualMachine_LoadedArrayEntry

// @f4 0x142764b40
namespace ns_BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_11 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_10(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_10(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_11

// @f4 0x142764ba0
namespace ns_BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_12 {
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

    TableEntry* BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_11(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_11(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_12

// @f4 0x142764c00
namespace ns_BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_13 {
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

    TableEntry* BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_12(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_12(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_13

// @f4 0x142764c60
namespace ns_BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_14 {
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

    TableEntry* BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_13(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_13(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_14

// @f4 0x142764db0
namespace ns_BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_15 {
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

    TableEntry* BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_14(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_14(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_15

// @f4 0x142764e10
namespace ns_BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_16 {
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

struct ScatterTable64 {
    uint32_t unknown00;
    uint32_t capacity;
    uint64_t unknown08;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name (scatter-table lookup of a 64-bit key in the given bucket array)
ScatterTableEntry64* BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_15(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t& key)
{
    ScatterTableEntry64* result = nullptr;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_16

// @f4 0x142764e70
namespace ns_BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_17 {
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

    TableEntry* BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_16(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_16(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_17

// @f4 0x142764ed0
namespace ns_BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_18 {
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

    TableEntry* BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_17(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_17(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_18

// @f4 0x142764f30
namespace ns_BSTScatterTableBase_GetAtImpl_BSScriptInternalVirtualMachine {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_5(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_BSScriptInternalVirtualMachine(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_5(destination, &found->value);
    }
    return present;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSScriptInternalVirtualMachine

// @f4 0x142764ff0
namespace ns_BSTScatterTableBase_GetAtImpl_BSScriptInternalVirtualMachine_2 {
// BSTScatterTableBase_GetAtImpl_BSScriptInternalVirtualMachine_2: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_4(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_BSScriptInternalVirtualMachine_2(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_BSScriptInternalVirtualMachine_2(void* const& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_4(t->entries, hash, a_key, a_value);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSScriptInternalVirtualMachine_2

// @f4 0x142765050
namespace ns_BSTScatterTableBase_GetAtImpl_BSScriptInternalVirtualMachine_3 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_4(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_BSScriptInternalVirtualMachine_3(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_4(destination, &found->value);
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSScriptInternalVirtualMachine_3

// @f4 0x1427650f0
namespace ns_BSTScatterTableBase_GetAtImpl_BSScriptInternalVirtualMachine_4 {
// BSTScatterTableBase_GetAtImpl_BSScriptInternalVirtualMachine_4: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_8(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_BSScriptInternalVirtualMachine_4(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_BSScriptInternalVirtualMachine_4(void* const& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_8(t->entries, hash, a_key, a_value);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSScriptInternalVirtualMachine_4

// @f4 0x142765150
namespace ns_BSTScatterTableBase_GetAtImpl_BSScriptInternalVirtualMachine_5 {
extern "C" void BSFixedString_operator_assign_BSFixedString(void* self, void* ptr);
extern "C" void BSScript_Variable_Assign(void* self, void* ptr);

extern "C" void BSTScatterTableBase_GetAtImpl_BSScriptInternalVirtualMachine_5(void* self, void** ptrPtr, void* r8, void* r9)
{
    void* ptr = *ptrPtr;
    if (ptr != nullptr) {
        BSFixedString_operator_assign_BSFixedString(r8, ptr);
        BSScript_Variable_Assign(r9, reinterpret_cast<uint8_t*>(*ptrPtr) + 8);
    }
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSScriptInternalVirtualMachine_5

// @f4 0x142765190
namespace ns_BSTScatterTableBase_GetAtImpl_u_int64_BSScript_Internal_VirtualMachine_LoadedArrayEntry {
// BSTScatterTableBase_GetAtImpl_u_int64_BSScript_Internal_VirtualMachine_LoadedArrayEntry: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_u_int64_BSScript_Internal_VirtualMachine_LoadedArrayEntry(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_u_int64_BSScript_Internal_VirtualMachine_LoadedArrayEntry(void* const& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine(t->entries, hash, a_key, a_value);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_int64_BSScript_Internal_VirtualMachine_LoadedArrayEntry

// @f4 0x142765210
namespace ns_BSTScatterTableBase_GetAtImpl_u_int64_BSTSmallSharedArray_BSScript_Internal_AttachedScript {
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(void* out, void* data, uint32_t len);
extern "C" void BSTSmallSharedArray_BSScript_Internal_AttachedScript_operator_assign(void* self, void* value);

struct Cls {
    uint32_t unk00;
    uint32_t unk04;
    uint8_t unk08[0x8];
    void* unk10;
    uint8_t unk18[0x8];
    void* unk20;
};

struct Node {
    void* key;
    uint8_t unk08[0x10];
    Node* next;
};

extern "C" bool BSTScatterTableBase_GetAtImpl_u_int64_BSTSmallSharedArray_BSScript_Internal_AttachedScript(Cls* self, void** keyPtr, void* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *keyPtr, 0);
    Node* found = nullptr;
    void* table = self->unk20;
    if (table != nullptr) {
        uint32_t mask = self->unk04 - 1;
        Node* node = reinterpret_cast<Node*>(
            reinterpret_cast<uint8_t*>(table) + (static_cast<uint64_t>(mask & hash) << 5));
        if (node != nullptr && node->next != nullptr) {
            void* key = *keyPtr;
            do {
                if (node->key == key) {
                    found = node;
                    break;
                }
                node = node->next;
                if (node == nullptr) {
                    break;
                }
            } while (node != self->unk10);
        }
    }
    bool result = found != nullptr;
    if (result) {
        BSTSmallSharedArray_BSScript_Internal_AttachedScript_operator_assign(out, reinterpret_cast<uint8_t*>(found) + 8);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_int64_BSTSmallSharedArray_BSScript_Internal_AttachedScript

// @f4 0x1427652b0
namespace ns_BSTScatterTableBase_GetAtImpl_BSScriptInternalVirtualMachine_6 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_2(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_BSScriptInternalVirtualMachine_6(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_2(destination, &found->value);
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSScriptInternalVirtualMachine_6

// @f4 0x142765350
namespace ns_BSTScatterTableBase_GetAtImpl_BSScriptInternalVirtualMachine_7 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_4(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_BSScriptInternalVirtualMachine_7(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_4(destination, &found->value);
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSScriptInternalVirtualMachine_7

// @f4 0x1427653f0
namespace ns_BSTScatterTableBase_GetAtImpl_BSScriptInternalVirtualMachine_8 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_6(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_BSScriptInternalVirtualMachine_8(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine_6(destination, &found->value);
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSScriptInternalVirtualMachine_8

// @f4 0x142765490
namespace ns_BSTScatterTableBase_GetAtImpl_u_int64_u_int64_BSScriptInternalVirtualMachine {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_u_int64_u_int64(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_int64_u_int64_BSScriptInternalVirtualMachine

// @f4 0x142765530
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0333d019_GetErrorMsg {
struct ScriptString
{
    void* data;
};

struct MessageSource
{
    void* unk00;
    void*** context;
    ScriptString message;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_0333d019_GetErrorMsg(void* output);
};

extern ScriptString BSFixedString_QEmptyString_empty; // empty-message sentinel
extern uint32_t BSFixedString_QEmptyString_local_static_guard;     // initialisation guard of the sentinel
extern const char string_2[];
extern const char string_3284[];

void BSFixedString_ctor_char(ScriptString* string, const char* text);
void BSFixedString_operator_shl(ScriptString* string, const char* text);
void BSFixedString_operator_assign_BSFixedString(void* output, ScriptString* string);
void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(void* sink, const char* format, int32_t level, char* buffer, uint32_t size);
int atexit_atonexit(void (*callback)());
void atexit_BSFixedString_QEmptyString_empty();

// Returns the cached message, formatting it on first use.
void MessageSource::BSScript_Internal_CachedErrorMessageImpl_lambda_0333d019_GetErrorMsg(void* output)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (message.data == BSFixedString_QEmptyString_empty.data)
    {
        char buffer[0x400];
        BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(**context, string_3284, 2, buffer, sizeof(buffer));
        BSFixedString_operator_shl(&message, buffer);
    }
    return BSFixedString_operator_assign_BSFixedString(output, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0333d019_GetErrorMsg

// @f4 0x1427655e0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_03937cd3_GetErrorMsg {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void BSFixedString_operator_assign_BSFixedString(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char string_2[];
extern const char string_3309[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_03937cd3aeb16f62e8fdf01fb07b776b>
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_03937cd3...>; format "Duplicate array handle 0x%016I64X loaded from array handl...")
void CachedErrorMessage::GetMessage(BSFixedString* out)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, string_3309, **capture);
        message = buffer;
    }
    BSFixedString_operator_assign_BSFixedString(out, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_03937cd3_GetErrorMsg

// @f4 0x142765690
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_09405778_GetErrorMsg {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char string_2;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void lambda_09405778_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_09405778_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_09405778_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_09405778_GetErrorMsg

// @f4 0x142765710
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_19622272_GetErrorMsg {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char string_2;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void lambda_19622272_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_19622272_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_19622272_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_19622272_GetErrorMsg

// @f4 0x142765790
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_199e09d3_GetErrorMsg {
struct BSFixedString_142765790 {
    const char* data;
    bool operator==(const BSFixedString_142765790& rhs) const { return data == rhs.data; }
};

extern "C" {
    extern uint32_t BSFixedString_QEmptyString_local_static_guard;
    extern BSFixedString_142765790 BSFixedString_QEmptyString_empty;
    extern const char string_2[];
    extern const char string_3264[];
    void atexit_BSFixedString_QEmptyString_empty();
    int atexit(void (*fn)());
    BSFixedString_142765790* BSFixedString_ctor_char(BSFixedString_142765790* self, const char* s);
    void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(void* buf, const char* fmt, const char* arg);
    BSFixedString_142765790* BSFixedString_operator_shl(BSFixedString_142765790* self, const char* s);
    BSFixedString_142765790* BSFixedString_operator_assign_BSFixedString(BSFixedString_142765790* self, const BSFixedString_142765790& rhs);
}

struct BSStringT {
    char buf[0x400];
    const char* pData;
    uint32_t size;
    BSStringT() : pData(0), size(0) {}
    const char* CStr() const { return pData ? pData : string_2; }
};

struct CachedErrorMessageImpl {
    void* vtbl;
    const char** pStr;
    BSFixedString_142765790 cachedMsg;

    // Formats and caches the error message string on first query.
    // src: PC_PDB_2019 0x142765790
    void GetErrorMsg(BSFixedString_142765790* arMessage) const;
};

void CachedErrorMessageImpl::GetErrorMsg(BSFixedString_142765790* arMessage) const {
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, string_2);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (cachedMsg == BSFixedString_QEmptyString_empty) {
        const char* s = *pStr;
        {
            BSStringT b;
            BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&b, string_3264, s);
            const char* c = b.CStr();
            BSFixedString_operator_shl(const_cast<BSFixedString_142765790*>(&cachedMsg), c);
        }
    }
    BSFixedString_operator_assign_BSFixedString(arMessage, cachedMsg);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_199e09d3_GetErrorMsg

// @f4 0x142765860
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1bea699f_GetErrorMsg {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char string_2;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void lambda_1bea699f_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_1bea699f_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_1bea699f_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1bea699f_GetErrorMsg

// @f4 0x1427658e0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_305d2cc5_GetErrorMsg {
// The interned string this unit builds and returns.  src: reasoned name (BSFixedString)
struct BSFixedString {
    const char* data;  // +0x00
};

// The script struct reference the message names.  src: reasoned name
struct StructReference {
    uint64_t m_uFormId;     // +0x00
};

// The reporter: the object that owns the diagnostic message.  src: reasoned name
struct ErrorContext {
    char pad00[0x08];
    StructReference** provider;  // +0x08
    BSFixedString message;       // +0x10
};

// The empty text an unset message is compared against.  src: string in the executable
extern "C" char string_2[];

// The "Unable to re-create struct" format text.  src: string in the executable
extern "C" char string_3308[];

// The interned message the whole program shares, and the flag that guards its
// one-time construction.  src: reasoned name (function-local static)
extern "C" char* BSFixedString_QEmptyString_empty;
extern "C" int BSFixedString_QEmptyString_local_static_guard;

// The runtime's exit-handler table.  src: CRT
extern "C" char atexit_BSFixedString_QEmptyString_empty_address[];

// Constructs an interned string from text.  src: reasoned name
extern "C" void BSFixedString_ctor_char(void* self, const char* text);

// Registers the message's destructor with the runtime.  src: CRT
extern "C" int atexit_atonexit(void* table);

// Assigns text to an interned string.  src: reasoned name
extern "C" void BSFixedString_operator_shl(void* self, const char* text);

// Assigns one interned string to another.  src: reasoned name
extern "C" void BSFixedString_operator_assign_BSFixedString(void* dest, const void* source);

// Formats text into a buffer.  src: reasoned name
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Builds the "Unable to re-create struct" diagnostic and hands the caller the
// message.  src: reasoned name
void BSScript_Internal_CachedErrorMessageImpl_lambda_305d2cc5_GetErrorMsg(ErrorContext* self, void* out)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }

    if (self->message.data == BSFixedString_QEmptyString_empty)
    {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, string_3308,
                         (*self->provider)->m_uFormId);
        BSFixedString_operator_shl(&self->message, buffer);
    }

    BSFixedString_operator_assign_BSFixedString(out, &self->message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_305d2cc5_GetErrorMsg

// @f4 0x142765990
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_313bb608_GetErrorMsg {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void BSFixedString_operator_assign_BSFixedString(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char string_2[];
extern const char string_3307[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_313bb6085fdf73625826a32c5e4089ed>
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_313bb608...>; format "Duplicate struct handle 0x%016I64X loaded from struct han...")
void CachedErrorMessage::GetMessage(BSFixedString* out)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, string_3307, **capture);
        message = buffer;
    }
    BSFixedString_operator_assign_BSFixedString(out, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_313bb608_GetErrorMsg

// @f4 0x142765a40
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3176f3e9_GetErrorMsg {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char string_2;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void lambda_3176f3e9_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_3176f3e9_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_3176f3e9_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3176f3e9_GetErrorMsg

// @f4 0x142765ac0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_37f8c676_GetErrorMsg {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char string_2;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void lambda_37f8c676_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_37f8c676_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_37f8c676_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_37f8c676_GetErrorMsg

// @f4 0x142765b40
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3a565003_GetErrorMsg {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char string_2;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void lambda_3a565003_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_3a565003_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_3a565003_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3a565003_GetErrorMsg

// @f4 0x142765bc0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_42ad8da0_GetErrorMsg {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char string_2;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void lambda_42ad8da0_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_42ad8da0_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_42ad8da0_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_42ad8da0_GetErrorMsg

// @f4 0x142765c40
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_48fecc7c_GetErrorMsg {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char string_2;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void lambda_48fecc7c_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_48fecc7c_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_48fecc7c_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_48fecc7c_GetErrorMsg

// @f4 0x142765cc0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_523ce1a6_GetErrorMsg {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char string_2;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void lambda_523ce1a6_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_523ce1a6_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_523ce1a6_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_523ce1a6_GetErrorMsg

// @f4 0x142765d40
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5b5da570_GetErrorMsg {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char string_2;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void lambda_5b5da570_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_5b5da570_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_5b5da570_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5b5da570_GetErrorMsg

// @f4 0x142765dc0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_60beb8b8_GetErrorMsg {
struct BSFixedString_142765dc0 {
    const char* data;
    bool operator==(const BSFixedString_142765dc0& rhs) const { return data == rhs.data; }
};

extern "C" {
    extern uint32_t BSFixedString_QEmptyString_local_static_guard;
    extern BSFixedString_142765dc0 BSFixedString_QEmptyString_empty;
    extern const char string_2[];
    extern const char string_3265[];
    void atexit_BSFixedString_QEmptyString_empty();
    int atexit(void (*fn)());
    BSFixedString_142765dc0* BSFixedString_ctor_char(BSFixedString_142765dc0* self, const char* s);
    void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(void* buf, const char* fmt, const char* arg);
    BSFixedString_142765dc0* BSFixedString_operator_shl(BSFixedString_142765dc0* self, const char* s);
    BSFixedString_142765dc0* BSFixedString_operator_assign_BSFixedString(BSFixedString_142765dc0* self, const BSFixedString_142765dc0& rhs);
}

struct BSStringT {
    char buf[0x400];
    const char* pData;
    uint32_t size;
    BSStringT() : pData(0), size(0) {}
    const char* CStr() const { return pData ? pData : string_2; }
};

struct CachedErrorMessageImpl {
    void* vtbl;
    const char** pStr;
    BSFixedString_142765dc0 cachedMsg;

    // Formats and caches the error message string on first query.
    // src: PC_PDB_2019 0x142765dc0
    void GetErrorMsg(BSFixedString_142765dc0* arMessage) const;
};

void CachedErrorMessageImpl::GetErrorMsg(BSFixedString_142765dc0* arMessage) const {
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, string_2);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (cachedMsg == BSFixedString_QEmptyString_empty) {
        const char* s = *pStr;
        {
            BSStringT b;
            BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&b, string_3265, s);
            const char* c = b.CStr();
            BSFixedString_operator_shl(const_cast<BSFixedString_142765dc0*>(&cachedMsg), c);
        }
    }
    BSFixedString_operator_assign_BSFixedString(arMessage, cachedMsg);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_60beb8b8_GetErrorMsg

// @f4 0x142765e90
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_616ebea3_GetErrorMsg {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char string_2[];
extern void* BSFixedString_QEmptyString_empty;
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_operator_shl(void*, void*);
void BSFixedString_operator_assign_BSFixedString(void*, void*);
void* BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(void*, void*, int, void*, int);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void BSScript_Internal_CachedErrorMessageImpl_lambda_616ebea3_GetErrorMsg(Object* apArg1, void* apArg2)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    {
        unsigned char tmp[1024];
        if ((void*)apArg1->m10 == (void*)BSFixedString_QEmptyString_empty)
        {
            BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(apArg1->m8->m0->m0, apArg1->m8->m8, 1, tmp, 0x400);
            BSFixedString_operator_shl(&apArg1->m10, tmp);
        }
    }
    BSFixedString_operator_assign_BSFixedString(apArg2, &apArg1->m10);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_616ebea3_GetErrorMsg

// @f4 0x142765f40
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_65ce5eb2_GetErrorMsg {
struct BSStringPool {
    struct Entry; // src: PDB 1.10.155
};

struct BSStringT_char_1024 { // src: PDB 1.10.155
    char buffer[1024];
    char* pString;
    unsigned int sLen;
    unsigned int sMaxLen;
};

struct CachedErrorMessageImpl_lambda_65ce { // src: PDB 1.10.155
    void* vtable;
    BSStringPool::Entry** Functor; // src: PDB 1.10.155 (offset 0x8, double pointer)
    BSFixedString sCachedValue; // src: PDB 1.10.155 (offset 0x10)
};

// Callee declarations
extern "C" void BSFixedString_ctor_char(BSFixedString* dest, const void* src);
extern "C" void BSFixedString_operator_shl(BSFixedString* dest, const char* src);
extern "C" void BSFixedString_operator_assign_BSFixedString(BSFixedString* dest, const BSFixedString* src);
extern "C" BSStringPool::Entry* BSFixedString_QString(BSStringPool::Entry* str);
extern "C" void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(BSStringT_char_1024* dest, const char* format, BSStringPool::Entry* arg);
extern "C" __int64 atexit_atonexit(void (*func)(void));
extern "C" void atexit_BSFixedString_QEmptyString_empty(void);

// Globals (from DECLS.txt)
extern const unsigned char string_2[];
extern const char string_3304[];
extern unsigned __int64 BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;

// BSScript_Internal_CachedErrorMessageImpl_lambda_65ce5eb2_GetErrorMsg: GetErrorMsg // src: PDB 1.10.155
void BSScript_Internal_CachedErrorMessageImpl_lambda_65ce5eb2_GetErrorMsg(CachedErrorMessageImpl_lambda_65ce* self, BSFixedString* arMessage) {
    const char* pString = (char*)&string_2;

    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1u;
        BSFixedString_ctor_char((BSFixedString*)&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }

    if (self->sCachedValue.pData == (void*)BSFixedString_QEmptyString_empty) {
        BSStringT_char_1024 v6;
        v6.pString = nullptr;
        v6.sLen = 0u;

        BSStringPool::Entry* pTypeName = *self->Functor;
        BSStringPool::Entry* v5 = BSFixedString_QString(pTypeName);
        BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&v6, string_3304, v5);

        if (v6.pString != nullptr)
            pString = v6.pString;

        BSFixedString_operator_shl(&self->sCachedValue, pString);
    }

    BSFixedString_operator_assign_BSFixedString(arMessage, &self->sCachedValue);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_65ce5eb2_GetErrorMsg

// @f4 0x142766010
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6c614d21_GetErrorMsg {
struct ScriptString
{
    void* data;
};

struct LocalizationService;

struct MessageSource
{
    void* dispatch;
    LocalizationService*** context;
    ScriptString message;

    ScriptString* BSScript_Internal_CachedErrorMessageImpl_lambda_6c614d21_GetErrorMsg(ScriptString* output);
};

extern ScriptString BSFixedString_QEmptyString_empty; // empty-message sentinel
extern uint32_t BSFixedString_QEmptyString_local_static_guard;     // initialisation guard of the sentinel

void BSFixedString_ctor_char(ScriptString* string, const char* text);
void BSFixedString_operator_shl(ScriptString* string, const char* text);
ScriptString* BSFixedString_operator_assign_BSFixedString(ScriptString* output, const ScriptString* string);
void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(LocalizationService* localization, const char* source, uint32_t options, char* destination, uint32_t capacity);
int atexit_atonexit(void (*callback)());
void atexit_BSFixedString_QEmptyString_empty();

// Returns the cached message, formatting it on first use.
ScriptString* MessageSource::BSScript_Internal_CachedErrorMessageImpl_lambda_6c614d21_GetErrorMsg(ScriptString* output)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (message.data == BSFixedString_QEmptyString_empty.data)
    {
        char buffer[0x400];
        BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(**context, "Unable to obtain function call information - returning None", 2, buffer, sizeof(buffer));
        BSFixedString_operator_shl(&message, buffer);
    }
    return BSFixedString_operator_assign_BSFixedString(output, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6c614d21_GetErrorMsg

// @f4 0x1427660c0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_727d175a_GetErrorMsg {
struct BSFixedString {
    const char* data;
    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }
};

extern "C" {
    extern uint32_t BSFixedString_QEmptyString_local_static_guard;
    extern BSFixedString BSFixedString_QEmptyString_empty;
    extern const char string_2[];
    extern const char string_3266[];
    void atexit_BSFixedString_QEmptyString_empty();
    int atexit(void (*fn)());
    BSFixedString* BSFixedString_ctor_char(BSFixedString* self, const char* s);
    void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(void* buf, const char* fmt, const char* arg);
    BSFixedString* BSFixedString_operator_shl(BSFixedString* self, const char* s);
    BSFixedString* BSFixedString_operator_assign_BSFixedString(BSFixedString* self, const BSFixedString& rhs);
}

struct BSStringT {
    char buf[0x400];
    const char* pData;
    uint32_t size;
    BSStringT() : pData(0), size(0) {}
    const char* CStr() const { return pData ? pData : string_2; }
};

struct CachedErrorMessageImpl {
    void* vtbl;
    const char** pStr;
    BSFixedString cachedMsg;

    // Formats and caches the error message string on first query.
    // src: PC_PDB_2019 0x1427660c0
    void GetErrorMsg(BSFixedString* arMessage) const;
};

void CachedErrorMessageImpl::GetErrorMsg(BSFixedString* arMessage) const {
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, string_2);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (cachedMsg == BSFixedString_QEmptyString_empty) {
        const char* s = *pStr;
        {
            BSStringT b;
            BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&b, string_3266, s);
            const char* c = b.CStr();
            BSFixedString_operator_shl(const_cast<BSFixedString*>(&cachedMsg), c);
        }
    }
    BSFixedString_operator_assign_BSFixedString(arMessage, cachedMsg);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_727d175a_GetErrorMsg

// @f4 0x142766190
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7aa398cd_GetErrorMsg {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char string_2;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void lambda_7aa398cd_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_7aa398cd_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_7aa398cd_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7aa398cd_GetErrorMsg

// @f4 0x142766210
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7ae6587c_GetErrorMsg {
// Engine string handle, stored as one pointer-sized field.
struct BSFixedString {
    const char* handle;
};

struct CachedErrorMessageStandIn {
    void* field_00;
    void*** field_08;
    BSFixedString name;
};

struct FormattedMessageBuffer {
    char text[0x400];
    const char* formatted;
    int length;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern char string_2[];
extern char string_3303[];

void BSFixedString_ctor_char(BSFixedString* message, const char* text);
void BSFixedString_operator_shl(BSFixedString* message, const char* text);
void atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty();
void* BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(FormattedMessageBuffer* buffer, const char* format, void* argument);
void* BSFixedString_operator_assign_BSFixedString(void* name, BSFixedString* message);

// Virtual slot 1: formats the message once and binds it when the name is still the default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_7ae6587c_GetErrorMsg(CachedErrorMessageStandIn* self, void* name) {
    const char* text = string_2;
    uint32_t guard = BSFixedString_QEmptyString_local_static_guard;
    if ((guard & 1) == 0) {
        guard |= 1;
        BSFixedString_QEmptyString_local_static_guard = guard;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, text);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (self->name.handle == BSFixedString_QEmptyString_empty.handle) {
        FormattedMessageBuffer buffer;
        buffer.formatted = 0;
        buffer.length = 0;
        BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, string_3303, **self->field_08);
        if (buffer.formatted != 0) {
            text = buffer.formatted;
        }
        BSFixedString_operator_shl(&self->name, text);
    }
    return BSFixedString_operator_assign_BSFixedString(name, &self->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7ae6587c_GetErrorMsg

// @f4 0x1427662e0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7d3df9f8_GetErrorMsg {
// Engine string handle, stored as one pointer-sized field.
struct BSFixedString {
    const char* handle;
};

struct CachedErrorMessageStandIn {
    void* field_00;
    void*** field_08;
    BSFixedString name;
};

struct FormattedMessageBuffer {
    char text[0x400];
    const char* formatted;
    int length;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern char string_2[];
extern char string_3300[];

void BSFixedString_ctor_char(BSFixedString* message, const char* text);
void BSFixedString_operator_shl(BSFixedString* message, const char* text);
void atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty();
void* BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(FormattedMessageBuffer* buffer, const char* format, void* argument);
void* BSFixedString_operator_assign_BSFixedString(void* name, BSFixedString* message);

// Virtual slot 1: formats the message once and binds it when the name is still the default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_7d3df9f8_GetErrorMsg(CachedErrorMessageStandIn* self, void* name) {
    const char* text = string_2;
    uint32_t guard = BSFixedString_QEmptyString_local_static_guard;
    if ((guard & 1) == 0) {
        guard |= 1;
        BSFixedString_QEmptyString_local_static_guard = guard;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, text);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (self->name.handle == BSFixedString_QEmptyString_empty.handle) {
        FormattedMessageBuffer buffer;
        buffer.formatted = 0;
        buffer.length = 0;
        BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, string_3300, **self->field_08);
        if (buffer.formatted != 0) {
            text = buffer.formatted;
        }
        BSFixedString_operator_shl(&self->name, text);
    }
    return BSFixedString_operator_assign_BSFixedString(name, &self->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7d3df9f8_GetErrorMsg

// @f4 0x1427663b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_82258dc9_GetErrorMsg {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char string_2;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void lambda_82258dc9_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_82258dc9_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_82258dc9_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_82258dc9_GetErrorMsg

// @f4 0x142766430
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_86ddea8a_GetErrorMsg {
struct Object_14276deb0;

struct String
{
    const char* data;
};

struct SubObject
{
    uint32_t id;
};

struct Object_142766430
{
    uint64_t unk00;
    SubObject* sub;
    String name;
};

struct FormatBuffer
{
    char text[0x400];
    const char* result;
    uint32_t length;
};

extern const char string_2[];
extern char string_3316[];
extern uint8_t atexit_BSFixedString_QEmptyString_empty_address;
extern Object_14276deb0 BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;

extern "C" {
    void atexit_atonexit(void* target);
    void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(FormatBuffer* buffer, const char* format, uint32_t value);
    void BSFixedString_ctor_char(Object_14276deb0*,const char*);
    void BSFixedString_operator_shl(void* self, const char* text);
    void BSFixedString_operator_assign_BSFixedString(void*,const Object_14276deb0*);
}

void BSScript_Internal_CachedErrorMessageImpl_lambda_86ddea8a_GetErrorMsg(Object_142766430* object, void* owner)
{
    const char* text = ((char*)&string_2);

    if (!((*reinterpret_cast<int*>(&BSFixedString_QEmptyString_local_static_guard)) & 1))
    {
        (*reinterpret_cast<int*>(&BSFixedString_QEmptyString_local_static_guard)) |= 1;
        BSFixedString_ctor_char((Object_14276deb0*)(reinterpret_cast<uint64_t*>(&BSFixedString_QEmptyString_empty)), text);
        atexit_atonexit(reinterpret_cast<uint64_t*>(&atexit_BSFixedString_QEmptyString_empty_address));
    }

    if (object->name.data == *(const char**)reinterpret_cast<uint64_t*>(&BSFixedString_QEmptyString_empty))
    {
        FormatBuffer buffer;
        buffer.result = 0;
        buffer.length = 0;
        BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, string_3316, object->sub->id);
        const char* formatted = buffer.result;
        if (formatted)
            text = formatted;
        BSFixedString_operator_shl(&object->name, text);
    }

    BSFixedString_operator_assign_BSFixedString(owner, (const Object_14276deb0*)&object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_86ddea8a_GetErrorMsg

// @f4 0x142766500
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_897dc3f8_GetErrorMsg {
// Engine string handle, stored as one pointer-sized field.
struct BSFixedString {
    const char* handle;
};

struct CachedErrorMessageStandIn {
    void* field_00;
    void*** field_08;
    BSFixedString name;
};

struct FormattedMessageBuffer {
    char text[0x400];
    const char* formatted;
    int length;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern char string_2[];
extern char string_3300[];

void BSFixedString_ctor_char(BSFixedString* message, const char* text);
void BSFixedString_operator_shl(BSFixedString* message, const char* text);
void atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty();
void* BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(FormattedMessageBuffer* buffer, const char* format, void* argument);
void* BSFixedString_operator_assign_BSFixedString(void* name, BSFixedString* message);

// Virtual slot 1: formats the message once and binds it when the name is still the default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_897dc3f8_GetErrorMsg(CachedErrorMessageStandIn* self, void* name) {
    const char* text = string_2;
    uint32_t guard = BSFixedString_QEmptyString_local_static_guard;
    if ((guard & 1) == 0) {
        guard |= 1;
        BSFixedString_QEmptyString_local_static_guard = guard;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, text);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (self->name.handle == BSFixedString_QEmptyString_empty.handle) {
        FormattedMessageBuffer buffer;
        buffer.formatted = 0;
        buffer.length = 0;
        BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, string_3300, **self->field_08);
        if (buffer.formatted != 0) {
            text = buffer.formatted;
        }
        BSFixedString_operator_shl(&self->name, text);
    }
    return BSFixedString_operator_assign_BSFixedString(name, &self->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_897dc3f8_GetErrorMsg

// @f4 0x1427665d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8e322d14_GetErrorMsg {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char string_2;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void lambda_8e322d14_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_8e322d14_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_8e322d14_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8e322d14_GetErrorMsg

// @f4 0x142766650
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9455d53f_GetErrorMsg {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void BSFixedString_operator_assign_BSFixedString(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char string_2[];
extern const char string_3312[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_9455d53f6ddf9bb6036f7e3b2c460dbe>
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_9455d53f...>; format "Unable to load struct 0x%016I64X from save game")
void CachedErrorMessage::GetMessage(BSFixedString* out)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, string_3312, **capture);
        message = buffer;
    }
    BSFixedString_operator_assign_BSFixedString(out, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9455d53f_GetErrorMsg

// @f4 0x142766700
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_94a0b9b0_GetErrorMsg {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void BSFixedString_operator_assign_BSFixedString(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char string_2[];
extern const char string_3248[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_94a0b9b0a6c8e0f0208ab2081abcf924>
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_94a0b9b0...>; format "Failed to write array table entry for array 0x%016I64X to...")
void CachedErrorMessage::GetMessage(BSFixedString* out)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, string_3248, **capture);
        message = buffer;
    }
    BSFixedString_operator_assign_BSFixedString(out, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_94a0b9b0_GetErrorMsg

// @f4 0x1427667b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9605dbb6_GetErrorMsg {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char string_2;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void lambda_9605dbb6_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_9605dbb6_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_9605dbb6_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9605dbb6_GetErrorMsg

// @f4 0x142766830
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9c72b51f_GetErrorMsg {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void BSFixedString_operator_assign_BSFixedString(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char string_2[];
extern const char string_3310[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_9c72b51fbcbdda30778ba9cbbd1dab26>
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_9c72b51f...>; format "Unable to re-create array 0x%016I64X")
void CachedErrorMessage::GetMessage(BSFixedString* out)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, string_3310, **capture);
        message = buffer;
    }
    BSFixedString_operator_assign_BSFixedString(out, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9c72b51f_GetErrorMsg

// @f4 0x1427668e0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_be3baeb0_GetErrorMsg {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char string_2;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void lambda_be3baeb0_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_be3baeb0_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_be3baeb0_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_be3baeb0_GetErrorMsg

// @f4 0x142766960
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c87d990e_GetErrorMsg {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char string_2[];
extern void* BSFixedString_QEmptyString_empty;
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_operator_shl(void*, void*);
void BSFixedString_operator_assign_BSFixedString(void*, void*);
void* BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(void*, void*, int, void*, int);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void BSScript_Internal_CachedErrorMessageImpl_lambda_c87d990e_GetErrorMsg(Object* apArg1, void* apArg2)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    {
        unsigned char tmp[1024];
        if ((void*)apArg1->m10 == (void*)BSFixedString_QEmptyString_empty)
        {
            BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(apArg1->m8->m0->m0, apArg1->m8->m8, 2, tmp, 0x400);
            BSFixedString_operator_shl(&apArg1->m10, tmp);
        }
    }
    BSFixedString_operator_assign_BSFixedString(apArg2, &apArg1->m10);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c87d990e_GetErrorMsg

// @f4 0x142766a10
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d269bb3c_GetErrorMsg {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void BSFixedString_operator_assign_BSFixedString(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char string_2[];
extern const char string_3305[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_d269bb3ca57dbb686bb88e6fad76d718>
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_d269bb3c...>; format "Failed to write struct table entry for struct 0x%016I64X ...")
void CachedErrorMessage::GetMessage(BSFixedString* out)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, string_3305, **capture);
        message = buffer;
    }
    BSFixedString_operator_assign_BSFixedString(out, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d269bb3c_GetErrorMsg

// @f4 0x142766ac0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d3213256_GetErrorMsg {
// Engine string handle, stored as one pointer-sized field.
struct BSFixedString {
    const char* handle;
};

struct CachedErrorMessageStandIn {
    void* field_00;
    void*** field_08;
    BSFixedString name;
};

struct FormattedMessageBuffer {
    char text[0x400];
    const char* formatted;
    int length;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern char string_2[];
extern char string_3302[];

void BSFixedString_ctor_char(BSFixedString* message, const char* text);
void BSFixedString_operator_shl(BSFixedString* message, const char* text);
void atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty();
void* BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(FormattedMessageBuffer* buffer, const char* format, void* argument);
void* BSFixedString_operator_assign_BSFixedString(void* name, BSFixedString* message);

// Virtual slot 1: formats the message once and binds it when the name is still the default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_d3213256_GetErrorMsg(CachedErrorMessageStandIn* self, void* name) {
    const char* text = string_2;
    uint32_t guard = BSFixedString_QEmptyString_local_static_guard;
    if ((guard & 1) == 0) {
        guard |= 1;
        BSFixedString_QEmptyString_local_static_guard = guard;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, text);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (self->name.handle == BSFixedString_QEmptyString_empty.handle) {
        FormattedMessageBuffer buffer;
        buffer.formatted = 0;
        buffer.length = 0;
        BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, string_3302, **self->field_08);
        if (buffer.formatted != 0) {
            text = buffer.formatted;
        }
        BSFixedString_operator_shl(&self->name, text);
    }
    return BSFixedString_operator_assign_BSFixedString(name, &self->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d3213256_GetErrorMsg

// @f4 0x142766b90
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ece9c0d9_GetErrorMsg {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void BSFixedString_operator_assign_BSFixedString(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char string_2[];
extern const char string_3250[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_ece9c0d99a1a8c11fc117563cae02c17>
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_ece9c0d9...>; format "Failed to write array 0x%016I64X to save game")
void CachedErrorMessage::GetMessage(BSFixedString* out)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, string_3250, **capture);
        message = buffer;
    }
    BSFixedString_operator_assign_BSFixedString(out, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ece9c0d9_GetErrorMsg

// @f4 0x142766c40
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f8b52b4d_GetErrorMsg {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char string_2;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void lambda_f8b52b4d_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_f8b52b4d_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_f8b52b4d_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f8b52b4d_GetErrorMsg

// @f4 0x142766cc0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_fb99de77_GetErrorMsg {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void BSFixedString_operator_assign_BSFixedString(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char string_2[];
extern const char string_3313[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_fb99de7700baf0f89fdf3217d5d971e0>
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_fb99de77...>; format "Struct 0x%016I64X not found on load")
void CachedErrorMessage::GetMessage(BSFixedString* out)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, string_3313, **capture);
        message = buffer;
    }
    BSFixedString_operator_assign_BSFixedString(out, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_fb99de77_GetErrorMsg

// @f4 0x142766d80
namespace ns_BSScript_Internal_RawFuncCallQuery_GetFunctionCallInfo {
extern "C" void BSFixedString_operator_assign_BSFixedString(void* a, void* b);
extern "C" void BSScript_Variable_Assign(void* a, void* b);
extern "C" void BSTArray_CopyTo_BSScriptInternalVirtualMachine(void* a, void* b);

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls {
    uint8_t unk00[0x10];
    uint32_t unk10;
    uint8_t unk14[4];
    void* unk18;
    uint8_t unk20[8];
    uint8_t unk28[0x10];
    uint8_t unk38[8];
};

extern "C" bool BSScript_Internal_RawFuncCallQuery_GetFunctionCallInfo(Cls* self, uint32_t* out, void** slot, void* a4, void* a5, void* a6)
{
    *out = self->unk10;
    void* rax = self->unk18;
    void* rcx = *slot;
    if (rax != rcx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(rax)->refCount);
        }
        *slot = rax;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted*>(rcx)->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
            }
        }
    }
    BSFixedString_operator_assign_BSFixedString(a4, &self->unk20);
    BSScript_Variable_Assign(a5, &self->unk28);
    BSTArray_CopyTo_BSScriptInternalVirtualMachine(&self->unk38, a6);
    return true;
}
}   // namespace ns_BSScript_Internal_RawFuncCallQuery_GetFunctionCallInfo

// @f4 0x142766e70
namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptInternalVirtualMachine {
// BSTScatterTableEntry<uint, BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptInternalVirtualMachine

// @f4 0x142766ed0
namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptInternalVirtualMachine_2 {
// BSTScatterTableEntry<uint, BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::BSTScatterTableKernel_GetNewEntry_BSScriptInternalVirtualMachine_2  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* BSTScatterTableKernel_GetNewEntry_BSScriptInternalVirtualMachine_2(UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntryKernel::BSTScatterTableKernel_GetNewEntry_BSScriptInternalVirtualMachine_2(UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptInternalVirtualMachine_2

// @f4 0x142766f30
namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptInternalVirtualMachine_3 {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntry* BSTScatterTableKernel_GetNewEntry_BSScriptInternalVirtualMachine_3(BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntryKernel::BSTScatterTableKernel_GetNewEntry_BSScriptInternalVirtualMachine_3(BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptInternalVirtualMachine_3

// @f4 0x142766f90
namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptInternalVirtualMachine_4 {
// One 24-byte slot of a scatter table; a null next pointer marks it free.
struct ScatterTableEntry
{
    void* key;
    void* value;
    ScatterTableEntry* next;  // +0x10
};

// The counters of a BSTScatterTable (the entries live in the allocator, passed in).
struct ScatterTableHeader
{
    ScatterTableEntry* GetFreeEntry(ScatterTableEntry* entries);

    uint32_t pad00;
    uint32_t capacity;   // +0x04
    uint32_t freeCount;  // +0x08
    uint32_t freeIndex;  // +0x0c
};

// src: reasoned name (BSTScatterTable get_free_entry): walks down from the last free slot to the next unused one.
ScatterTableEntry* ScatterTableHeader::GetFreeEntry(ScatterTableEntry* entries)
{
    ScatterTableEntry* entry = 0;
    if (freeCount)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            ScatterTableEntry* candidate = &entries[freeIndex];
            if (!candidate->next)
                entry = candidate;
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptInternalVirtualMachine_4

// @f4 0x142766ff0
namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptInternalVirtualMachine_5 {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* BSTScatterTableKernel_GetNewEntry_BSScriptInternalVirtualMachine_5(HashTable* table, HashEntry* entries)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &entries[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptInternalVirtualMachine_5

// @f4 0x142767040
namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptInternalVirtualMachine_6 {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* BSTScatterTableKernel_GetNewEntry_BSScriptInternalVirtualMachine_6(HashTable* table, HashEntry* entries)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &entries[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptInternalVirtualMachine_6

// @f4 0x142767090
namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptInternalVirtualMachine_7 {
// BSTScatterTableEntry<unsigned___int64, BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UInt64BSTSmartPointerBSScript_Internal_EventRelayBSTSmartPointerIntrusiveRefCountEntry {
    uint64_t key;
    void* value;
    UInt64BSTSmartPointerBSScript_Internal_EventRelayBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UInt64BSTSmartPointerBSScript_Internal_EventRelayBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UInt64BSTSmartPointerBSScript_Internal_EventRelayBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UInt64BSTSmartPointerBSScript_Internal_EventRelayBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UInt64BSTSmartPointerBSScript_Internal_EventRelayBSTSmartPointerIntrusiveRefCountEntry* UInt64BSTSmartPointerBSScript_Internal_EventRelayBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UInt64BSTSmartPointerBSScript_Internal_EventRelayBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UInt64BSTSmartPointerBSScript_Internal_EventRelayBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptInternalVirtualMachine_7

// @f4 0x1427670f0
namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptInternalVirtualMachine_8 {
struct HashEntry
{
    uintptr_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

HashEntry* BSTScatterTableKernel_GetNewEntry_BSScriptInternalVirtualMachine_8(HashTable* table, HashEntry* entries)
{
    const uint32_t freeCount = table->freeCount;
    HashEntry* slot = 0;
    if (freeCount)
    {
        const uint32_t mask = table->capacity - 1;
        size_t cursor = table->freeCursor;
        do
        {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            table->freeCursor = static_cast<uint32_t>(cursor);
            HashEntry* entry = entries + index;
            if (!entry->next)
                slot = entry;
        } while (!slot);
        table->freeCount = freeCount - 1;
    }
    return slot;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptInternalVirtualMachine_8

// @f4 0x142767150
namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptInternalVirtualMachine_9 {
// BSTScatterTableEntry<unsigned___int64, BSTSmartPointer<BSScript::Struct,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UInt64BSTSmartPointerBSScript_StructBSTSmartPointerIntrusiveRefCountEntry {
    uint64_t key;
    void* value;
    UInt64BSTSmartPointerBSScript_StructBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values BSTSmartPointer<BSScript::Struct,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UInt64BSTSmartPointerBSScript_StructBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UInt64BSTSmartPointerBSScript_StructBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UInt64BSTSmartPointerBSScript_StructBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UInt64BSTSmartPointerBSScript_StructBSTSmartPointerIntrusiveRefCountEntry* UInt64BSTSmartPointerBSScript_StructBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UInt64BSTSmartPointerBSScript_StructBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UInt64BSTSmartPointerBSScript_StructBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptInternalVirtualMachine_9

// @f4 0x1427671b0
namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptInternalVirtualMachine_10 {
// BSTScatterTableEntry<unsigned___int64, unsigned___int64>: one slot of the hash table.
struct UInt64UInt64Entry {
    uint64_t key;
    uint64_t value;
    UInt64UInt64Entry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values unsigned___int64: the counts of a hash table.
struct UInt64UInt64EntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UInt64UInt64Entry* GetNewEntry(UInt64UInt64Entry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UInt64UInt64Entry* UInt64UInt64EntryKernel::GetNewEntry(UInt64UInt64Entry* entries)
{
    UInt64UInt64Entry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptInternalVirtualMachine_10

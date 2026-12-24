// Functions of bscore/CompactingStore in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <Windows.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x141b16bb0
namespace ns_CompactingStore_HandleType_Access {
namespace CompactingStore
{
    struct StoreBlock
    {
        char unk00[8];
        long refCount;
    };

    class HandleType;

    class Accessor
    {
    public:
        StoreBlock* pStoreBlock;
        void* pAddress;
    private:
        friend class HandleType;
        static void* BeginStoreBlockAccess(volatile StoreBlock* apBlock);
    };

    class HandleType
    {
    public:
        StoreBlock* pStoreBlock;
        void Access(Accessor& arAccess) const;
    };

    void HandleType::Access(Accessor& arAccess) const
    {
        if (arAccess.pStoreBlock != pStoreBlock)
        {
            if (arAccess.pStoreBlock)
                _InterlockedDecrement(&arAccess.pStoreBlock->refCount);
            StoreBlock* blk = pStoreBlock;
            arAccess.pStoreBlock = blk;
            arAccess.pAddress = blk ? Accessor::BeginStoreBlockAccess(blk) : 0;
        }
    }
}
}   // namespace ns_CompactingStore_HandleType_Access

// @f4 0x141b16c20
namespace ns_CompactingStore_Accessor_ctor_void {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* CompactingStore_Accessor_ctor_void(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace ns_CompactingStore_Accessor_ctor_void

// @f4 0x141b16c40
namespace ns_CompactingStore_Accessor_ctor_CompactingStore_StoreBlock {
extern "C" {
    void* CompactingStore_Accessor_BeginStoreBlockAccess(void* param);
}

struct TargetObject {
    void* member_0;
    void* member_8;
};

TargetObject* CompactingStore_Accessor_ctor_CompactingStore_StoreBlock(TargetObject* self, void* value) {
    self->member_0 = value;
    self->member_8 = CompactingStore_Accessor_BeginStoreBlockAccess(value);
    return self;
}
}   // namespace ns_CompactingStore_Accessor_ctor_CompactingStore_StoreBlock

// @f4 0x141b16ca0
namespace ns_CompactingStore_Accessor_ctor_CompactingStore_HandleType {
void* CompactingStore_Accessor_BeginStoreBlockAccess(void* object);

struct Pair {
    void* object;  // 00
    void* extra;   // 08
};

// src: reasoned; copies the object and derives its companion with CompactingStore_Accessor_BeginStoreBlockAccess (null without one). Name unknown.
Pair* CompactingStore_Accessor_ctor_CompactingStore_HandleType(Pair* pair, void* const* object)
{
    void* p = *object;
    pair->object = p;
    if (p) {
        pair->extra = CompactingStore_Accessor_BeginStoreBlockAccess(p);
        return pair;
    }
    pair->extra = 0;
    return pair;
}
}   // namespace ns_CompactingStore_Accessor_ctor_CompactingStore_HandleType

// @f4 0x141b16ce0
namespace ns_CompactingStore_Accessor_dtor {
// src: reasoned; a held object with a reference count at +8
struct Counted {
    void* vtable;            // 00
    volatile long refCount;  // 08
};

struct Holder {
    Counted* object;  // 00
};

// src: reasoned; drops one reference from the held object when there is one. Name unknown.
void CompactingStore_Accessor_dtor(const Holder* holder)
{
    Counted* object = holder->object;
    if (object) {
        _InterlockedDecrement(&object->refCount);
    }
}
}   // namespace ns_CompactingStore_Accessor_dtor

// @f4 0x141b16d00
namespace ns_CompactingStore_Accessor_operator_assign_CompactingStore_Accessor {
struct RefCounted
{
    uint8_t unknown000[8];
    long refCount;
};

struct Object
{
    RefCounted* target;
    uint64_t unknown008;
};

Object* CompactingStore_Accessor_operator_assign_CompactingStore_Accessor(Object* object, Object* source)
{
    RefCounted* current = object->target;
    if (source->target != current)
    {
        if (current)
            _InterlockedDecrement(&current->refCount);
        object->target = source->target;
        object->unknown008 = source->unknown008;
        source->target = nullptr;
        source->unknown008 = 0;
    }
    return object;
}
}   // namespace ns_CompactingStore_Accessor_operator_assign_CompactingStore_Accessor

// @f4 0x141b16d40
namespace ns_CompactingStore_Accessor_operator_assign_CompactingStore_HandleType {
extern "C" void* CompactingStore_Accessor_BeginStoreBlockAccess(void* self);

struct CompactingStore_Accessor_operator_assign_CompactingStore_HandleType_RefCounted {
    uint32_t unk00;
    uint32_t unk04;
    volatile long refCount;
    uint32_t unk0c;
};

struct CompactingStore_Accessor_operator_assign_CompactingStore_HandleType_Struct {
    CompactingStore_Accessor_operator_assign_CompactingStore_HandleType_RefCounted* unk00;
    void* unk08;
};

extern "C" CompactingStore_Accessor_operator_assign_CompactingStore_HandleType_Struct* CompactingStore_Accessor_operator_assign_CompactingStore_HandleType(CompactingStore_Accessor_operator_assign_CompactingStore_HandleType_Struct* self, CompactingStore_Accessor_operator_assign_CompactingStore_HandleType_Struct* other)
{
    CompactingStore_Accessor_operator_assign_CompactingStore_HandleType_RefCounted* old = self->unk00;
    if (old != other->unk00) {
        if (old != nullptr) {
            _InterlockedDecrement(&old->refCount);
        }
        CompactingStore_Accessor_operator_assign_CompactingStore_HandleType_RefCounted* next = other->unk00;
        self->unk00 = next;
        void* result;
        if (next != nullptr) {
            result = CompactingStore_Accessor_BeginStoreBlockAccess(next);
        } else {
            result = nullptr;
        }
        self->unk08 = result;
    }
    return self;
}
}   // namespace ns_CompactingStore_Accessor_operator_assign_CompactingStore_HandleType

// @f4 0x141b16d90
namespace ns_CompactingStore_Accessor_Replicate {
struct Object
{
    void*         vtable;
    volatile long refCount; // 0x08
};

void* CompactingStore_Accessor_BeginStoreBlockAccess(Object* object);

// A handle: the object (counted) and its cached data.
struct Handle
{
    Object* object; // 0x00
    void*             data;   // 0x08
};

struct Source
{
    void CompactingStore_Accessor_Replicate(Handle* handle) const; // assign into the handle

    Object* object; // 0x00
};

void Source::CompactingStore_Accessor_Replicate(Handle* handle) const
{
    if (object != handle->object)
    {
        if (handle->object)
        {
            _InterlockedDecrement(&handle->object->refCount);
        }
        handle->object = object;
        handle->data = object ? CompactingStore_Accessor_BeginStoreBlockAccess(object) : NULL;
    }
}
}   // namespace ns_CompactingStore_Accessor_Replicate

// @f4 0x141b16de0
namespace ns_CompactingStore_Accessor_BeginStoreBlockAccess {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Back-off between attempts: yields for the first 10000 tries, then sleeps.
struct SpinWait
{
    uint32_t count;

    void Wait()
    {
        if (count < 10000)
        {
            ++count;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
};

// Pointer guarded by a reader count (low 31 bits) and a writer bit (bit 31).
struct ReadGuardedPointer
{
    void* object;
    uint32_t lockState;

    void* CompactingStore_Accessor_BeginStoreBlockAccess();
};

// Registers one more reader, spinning while a writer holds the lock, and returns the pointer.
void* ReadGuardedPointer::CompactingStore_Accessor_BeginStoreBlockAccess()
{
    SpinWait wait = { 0 };
    uint32_t expected = lockState & 0x7FFFFFFF;
    bool acquired = false;
    while (!acquired)
    {
        uint32_t current = _InterlockedCompareExchange(reinterpret_cast<long*>(&lockState), expected + 1, expected);
        if (current == expected)
        {
            acquired = true;
        }
        else
        {
            expected = current & 0x7FFFFFFF;
            wait.Wait();
        }
    }
    return object;
}
}   // namespace ns_CompactingStore_Accessor_BeginStoreBlockAccess

// @f4 0x141b16e60
namespace ns_CompactingStore_Store_ctor {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    Object2* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    unsigned char m38;
    uint8_t pad39[0x20f];
    void* m248;
    void* m250;
    void* m258;
    void* m260;
    void* m268;
    int m270;
    uint8_t pad274[0x4];
    void* m278;
    int m280;
    uint8_t pad284[0x4];
    void* m288;
    int m290;
    uint8_t pad294[0x4];
    int m298;
};

struct Object2
{
    void* m0;
    void* m8;
    void* m10;
};

extern unsigned char CompactingStore_Store_vftable[];
void IMemoryStoreBase_ctor(void*, void*, void*);
extern "C" void* memset_2(void*, int, uintptr_t);

extern "C" uint32_t (__stdcall *imp_GetCurrentThreadId)();
extern "C" uint32_t (__stdcall *imp_TlsAlloc)();
extern "C" void* (__stdcall *imp_VirtualAlloc)(void*, uintptr_t, uintptr_t, uint32_t);

Object* CompactingStore_Store_ctor(Object* apArg1, void* apArg2, void* apArg3)
{
    void* value3 = apArg3;
    void* value2 = apArg2;
    Object* value1 = apArg1;
    IMemoryStoreBase_ctor(value1, value2, value3);
    int zero = 0;
    *(void**)value1 = (void*)CompactingStore_Store_vftable;
    (&value1->m8)[0] = zero;
    (&value1->m10)[0] = (Object2*)(uintptr_t)zero;
    (&value1->m18)[0] = (void*)(uintptr_t)zero;
    (&value1->m20)[0] = (void*)(uintptr_t)zero;
    (&value1->m28)[0] = (void*)(uintptr_t)zero;
    (&value1->m30)[0] = (void*)(uintptr_t)zero;
    (&value1->m248)[0] = (void*)(uintptr_t)zero;
    (&value1->m250)[0] = (void*)(uintptr_t)zero;
    (&value1->m258)[0] = (void*)(uintptr_t)zero;
    (&value1->m260)[0] = (void*)(uintptr_t)zero;
    (&value1->m268)[0] = (void*)(uintptr_t)zero;
    uint32_t value4 = imp_GetCurrentThreadId();
    (&value1->m278)[0] = (void*)(uintptr_t)zero;
    (&value1->m280)[0] = zero;
    (&value1->m288)[0] = (void*)(uintptr_t)zero;
    *(void**)((uint8_t*)value1 + 0x290) = (void*)(uintptr_t)zero;
    (&value1->m270)[0] = (int)value4;
    uint32_t value5 = imp_TlsAlloc();
    (&value1->m298)[0] = value5;

    uint32_t value6;
    uint32_t value7;
    if ((uint64_t)value2 <= 0x10000)
    {
        value6 = 0x20000;
        value7 = 0x10000;
    }
    else
    {
        value6 = ((uint32_t)(uint64_t)value2 + 0xffff) & 0xffff0000;
        if ((uint64_t)value3 <= 0x10000)
        {
            value7 = 0x10000;
        }
        else
        {
            value7 = ((uint32_t)(uint64_t)value3 + 0xffff) & 0xffff0000;
            value7 = value7 - 0x10000;
        }
    }

    uint32_t value8save = value6;
    void* value8 = imp_VirtualAlloc(0, value6, 0x2000, 4);
    void* value9 = (uint8_t*)value8 + value7;
    (&value1->m10)[0] = (Object2*)value8;
    (&value1->m20)[0] = value9;
    (&value1->m18)[0] = value9;
    imp_VirtualAlloc(value8, value7, 0x1000, 4);

    Object2* value11 = value1->m10;
    void* value12 = (uint8_t*)value11 + value8save;
    (&value1->m28)[0] = value12;
    (&value1->m260)[0] = (uint8_t*)value12 - 0x10;
    void* value13 = (uint8_t*)value12 - 0x10000;
    (&value1->m258)[0] = value13;
    imp_VirtualAlloc(value13, 0x10000, 0x1000, 4);

    Object2* value14 = value1->m10;
    (&value14->m0)[0] = (void*)(uintptr_t)value7;
    (&value14->m10)[0] = value14;
    (&value14->m8)[0] = value14;
    (&value1->m248)[0] = value14;
    (&value1->m30)[0] = value14;
    (&value1->m290)[0] = 1;
    (&value1->m288)[0] = (void*)(uintptr_t)value7;
    memset_2(&value1->m38, 0, 0x210);
    return value1;
}
}   // namespace ns_CompactingStore_Store_ctor

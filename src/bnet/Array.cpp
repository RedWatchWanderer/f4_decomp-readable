// Functions of bnet/Array in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <utility>
#include <vector>
#include <intrin.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include <stdexcept>
#include <type_traits>
#include <memory>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1425f7310
namespace ns_bnet_impl_Array_clear {
// src: PDB 1.10.155  bnet::NetworkLoop
struct NetworkLoop;

typedef void (*NetworkLoopDestroy_t)(NetworkLoop* loop, int freeMemory);

struct NetworkLoopVtable
{
    NetworkLoopDestroy_t destroy;
};

struct NetworkLoop
{
    NetworkLoopVtable* vtbl;
    char pad[0xd590 - sizeof(void*)];
};

// src: PDB 1.10.155
// bnet::_impl::Array<bnet::NetworkLoop,bnet::Network::NetworkLoopArrayAllocator>
struct NetworkLoopArray
{
    char allocator[0xd048];
    unsigned __int64 count;
    NetworkLoop* data;
};

typedef void (*NetworkLoopArrayFree_t)(void* block);

extern NetworkLoopArrayFree_t bnet_impl_detail_ToValue_ctor_helper;
extern void* bnet_Network_NetworkLoopArrayAllocator_NewArray(NetworkLoopArray* self, unsigned __int64 count);

// Destroys the current elements, releases their storage and resizes the array
// to the requested count (zero means empty).
// src: PDB 1.10.155  Array<NetworkLoop,...>::clear(unsigned __int64)
void bnet_impl_Array_clear(NetworkLoopArray* self, unsigned __int64 size)
{
    NetworkLoop* data = self->data;
    if (data)
    {
        unsigned __int64 n = self->count;
        if (n != 0)
        {
            NetworkLoop* loop = self->data;
            do
            {
                if (loop)
                    loop->vtbl->destroy(loop, 0);
                ++loop;
            } while (--n != 0);
        }
        bnet_impl_detail_ToValue_ctor_helper(data);
    }
    if (size)
    {
        self->data = (NetworkLoop*)bnet_Network_NetworkLoopArrayAllocator_NewArray(self, size);
    }
    else
    {
        self->data = 0;
    }
    self->count = size;
}
}   // namespace ns_bnet_impl_Array_clear

// @f4 0x1425f73d0
namespace ns_bnet_impl_Array_clear_2 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct Elem_bnet_Thread_dtor
{
    char bytes[0x20];
    ~Elem_bnet_Thread_dtor();
};

struct Holder
{
    char pad00[0x88];
    uint64_t count;                 // 0x88
    Elem_bnet_Thread_dtor* items;      // 0x90

    void SetCount(uint64_t n);
};

Elem_bnet_Thread_dtor* bnet_Network_ThreadContainer_ThreadAllocator_NewArray(Holder* self, uint64_t n);

void Holder::SetCount(uint64_t n)
{
    Elem_bnet_Thread_dtor* p = items;
    if (p)
    {
        uint64_t c = count;
        if (c)
        {
            Elem_bnet_Thread_dtor* it = p;
            do
            {
                if (it)
                    it->~Elem_bnet_Thread_dtor();
                ++it;
                --c;
            } while (c);
        }
        bnet_impl_detail_ToValue_ctor_helper(p);
    }
    Elem_bnet_Thread_dtor* a = 0;
    if (n)
        a = bnet_Network_ThreadContainer_ThreadAllocator_NewArray(this, n);
    count = n;
    items = a;
}
}   // namespace ns_bnet_impl_Array_clear_2

// @f4 0x142681d20
namespace ns_bnet_impl_Array_dtor_3 {
extern "C" void bnet_impl_Array_dtor_2_28(void* self);

struct Cls {
    void* unk00;
    uint64_t count;
    uint8_t* data;
};

extern "C" void bnet_impl_Array_dtor_2(Cls* self)
{
    uint8_t* rbp = self->data;
    if (rbp != nullptr) {
        uint64_t rdi = self->count;
        if (rdi != 0) {
            uint8_t* rbx = rbp;
            do {
                if (rbx != nullptr) {
                    bnet_impl_Array_dtor_2_28(rbx + 0x28);
                }
                rbx += 0x48;
            } while (--rdi);
        }
        void** vtbl = *reinterpret_cast<void***>(self->unk00);
        reinterpret_cast<void(*)(void*, uint8_t*)>(vtbl[1])(self->unk00, rbp);
        self->data = nullptr;
        self->count = 0;
        return;
    }
    self->data = nullptr;
    self->count = 0;
}
}   // namespace ns_bnet_impl_Array_dtor_3

// @f4 0x142683910
namespace ns_bnet_impl_Array_clear_3 {
struct ArrayAllocator {
    virtual void* Alloc(uint64_t size);
    virtual void Free(void* p);
};

struct ArrayNode;

struct ArrayHolder {
    ArrayAllocator* allocator;
    uint64_t count;
    ArrayNode* data;
    void bnet_impl_Array_clear_2(uint64_t newCount);
};

struct ArrayNode {
    char head[0x28];
    ArrayHolder children;
    char tail[8];
};

ArrayNode* bnet_CustomArrayAllocator_bnet_ElementNode_NewArray(ArrayHolder* h, uint64_t n);

void ArrayHolder::bnet_impl_Array_clear_2(uint64_t newCount)
{
    ArrayNode* old = data;
    if (old) {
        uint64_t n = count;
        if (n) {
            ArrayNode* it = old;
            do {
                if (it) it->children.bnet_impl_Array_clear_2(0);
                ++it;
                --n;
            } while (n);
        }
        allocator->Free(old);
    }
    ArrayNode* d = 0;
    if (newCount) d = bnet_CustomArrayAllocator_bnet_ElementNode_NewArray(this, newCount);
    count = newCount;
    data = d;
}
}   // namespace ns_bnet_impl_Array_clear_3

// @f4 0x1426a0730
namespace ns_bnet_impl_Array_clear_bnet_CustomArrayAllocator_bnet_ElementNode_u_int64 {
struct Element
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

class Allocator
{
public:
    virtual void unk00() = 0;
    virtual void deallocate(Element* data) = 0;
};

struct Source
{
    Allocator* allocator;
};

struct Container
{
    Allocator* allocator;
    uint64_t count;
    Element* data;
};

void bnet_impl_Array_clear_2(uint64_t* value, int flags);
Element* bnet_CustomArrayAllocator_bnet_ElementNode_NewArray(Container* container, uint64_t count);

void bnet_impl_Array_clear_bnet_CustomArrayAllocator_bnet_ElementNode_u_int64(Container* container, Source* source, uint64_t count)
{
    Element* oldData = container->data;
    if (oldData != 0) {
        uint64_t remaining = container->count;
        if (remaining != 0) {
            Element* element = oldData;
            do {
                if (element != 0)
                    bnet_impl_Array_clear_2(&element->unk28, 0);
                ++element;
                --remaining;
            } while (remaining != 0);
        }
        container->allocator->deallocate(oldData);
    }
    container->allocator = source->allocator;
    if (count != 0) {
        Element* newData = bnet_CustomArrayAllocator_bnet_ElementNode_NewArray(container, count);
        container->count = count;
        container->data = newData;
    } else {
        container->data = 0;
    }
    container->count = count;
}
}   // namespace ns_bnet_impl_Array_clear_bnet_CustomArrayAllocator_bnet_ElementNode_u_int64

// @f4 0x1426d73d0
namespace ns_bnet_impl_Array_cbegin {
struct C {
    long long unk00;
    long long unk08;
    void* unk10;
};

void* bnet_impl_Array_cbegin(C* self)
{
    return self->unk10;
}
}   // namespace ns_bnet_impl_Array_cbegin

// @f4 0x1426d73e0
namespace ns_bnet_impl_Array_cend {
struct Entry {
    char data[0x48];
};
struct Object {
    char pad00[8];
    size_t index;             // 08
    Entry* entries; // 10
};

// The entry at the object's index.
Entry* bnet_impl_Array_cend(Object* object)
{
    return &object->entries[object->index];
}
}   // namespace ns_bnet_impl_Array_cend

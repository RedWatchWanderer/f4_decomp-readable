// Functions of bnet/MediaImage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include <stdint.h>
#include <utility>
#include <new>
#include <algorithm>

// @f4 0x142622740
namespace ns_bnet_MediaImage_dtor {

extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

// The elements: the storage part has its own cleanup, which also runs when clearing them fails.
struct ElementStorage;
void ClearElementResources(ElementStorage* range);
void std_vector_clear_4(ElementStorage* range);
void std_vector_Tidy_9(ElementStorage* range);

struct ElementStorage
{
    ~ElementStorage() { std_vector_Tidy_9(this); }

    void* first;
    void* last;
    void* limit;
};

// The element range owned by the holder, plus its bookkeeping field.  src: layout from the executable
struct ElementContainer
{
    __forceinline ~ElementContainer()
    {
        if (storage.first == storage.last)
            ClearElementResources(&storage);
        else
            std_vector_clear_4(&storage);
        size = 0;
    }

    ElementStorage storage;
    uint64_t size;
};

// The heap part of the vector: it destroys what it holds and frees its block when it goes away.
struct HeapVector
{
    ~HeapVector()
    {
        if (first)
        {
            bnet_impl_detail_ToValue_ctor_helper_address(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    void* first;
    void* last;
    void* limit;
};

struct Holder
{
    __forceinline ~Holder() {}

    HeapVector block;
    uint64_t unk18[10];
    ElementContainer elements;      // +0x68
};

void bnet_MediaImage_dtor(Holder* self)
{
    self->~Holder();
}

}   // namespace ns_bnet_MediaImage_dtor

// @f4 0x1426a97e0
namespace ns_bnet_MediaImage_ctor {
void bnet_impl_detail_FixedString_ctor_29(void* object, void* source);
void bnet_impl_FixedVector_operator_assign_16(void* object, const void* source);

class FixedString_1426a9130
{
public:
    FixedString_1426a9130(FixedString_1426a9130&& source)
    {
        bnet_impl_detail_FixedString_ctor_29(this, &source);
    }
    ~FixedString_1426a9130();

private:
    uint8_t data[0x68];
};

struct NestedBase
{
    NestedBase()
    {
        value00 = 0;
        value08 = 0;
        value10 = 0;
    }
    ~NestedBase();

    uint64_t value00;
    uint64_t value08;
    uint64_t value10;
};

struct Nested : NestedBase
{
    Nested(const Nested& source) : value18(0)
    {
        bnet_impl_FixedVector_operator_assign_16(this, &source);
    }
    uint64_t value18;
};

struct Object
{
    Object(Object&& source);

    FixedString_1426a9130 fixed;
    Nested nested;
};

// src: reasoned name, move constructor of an object containing FixedString and a 0x20-byte member
Object::Object(Object&& source)
    : fixed(static_cast<FixedString_1426a9130&&>(source.fixed))
    , nested(source.nested)
{
}
}   // namespace ns_bnet_MediaImage_ctor

// @f4 0x1426ab890
namespace ns_bnet_MediaImage_operator_assign {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
    unsigned char m20;
    uint8_t pad21[0x47];
    unsigned char m68;
};

struct Object2
{
    void* m0;
    void* __restrict m8;
    void* m10;
    void* m18;
    unsigned char m20;
    uint8_t pad21[0x47];
    bool m68;
};

void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(Object*, Object2*);
void bnet_impl_FixedVector_operator_assign_15(void*, void*);
void bnet_impl_detail_FixedString_Append_77(Object*, void*, void*);

Object* bnet_MediaImage_operator_assign(Object* apArg1, Object2* apArg2)
{
    apArg1->m18 = 0;
    (&apArg1->m20)[0] = 0;
    (&apArg1->m8)[0] = apArg1->m0;
    void* __restrict value = apArg2->m10;
    Object2* other = apArg2;
    Object* dest = apArg1;
    Object2* src = apArg2;
    if (value != (&other->m0)[0])
    {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(dest, src);
        apArg1->m18 = (&apArg2->m18)[0];
    }
    else
    {
        void* __restrict second = (&apArg2->m20);
        bnet_impl_detail_FixedString_Append_77(dest, second, ((apArg2->m18)));
    }
    (&apArg2->m18)[0] = 0;
    (&apArg2->m20)[0] = 0;
    (&apArg2->m8)[0] = apArg2->m0;
    bnet_impl_FixedVector_operator_assign_15(&apArg1->m68, &apArg2->m68);
    return apArg1;
}
}   // namespace ns_bnet_MediaImage_operator_assign

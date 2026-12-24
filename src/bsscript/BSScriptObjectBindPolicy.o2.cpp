// Functions of bsscript/BSScriptObjectBindPolicy in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <utility>
#include <type_traits>
#include <stdint.h>
#include <algorithm>
#include <vector>
#include <stdexcept>
#include <stdarg.h>
#include <cstdarg>
#include <stdio.h>
#include <atomic>
#include <intrin.h>
#include <string.h>
#include <cstdint>
#include <ctype.h>
#include <cstring>
#include <stdlib.h>
#include <memory>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xutility>
#include <xmemory>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"

// @f4 0x1426ab4c0
namespace ns_std_vector_operator_assign_11 {
struct Value
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void std_vector_Tidy_9(Value* object);

Value* std_vector_operator_assign_10(Value* object, Value* source)
{
    if (object != source)
    {
        std_vector_Tidy_9(object);
        object->unknown000 = source->unknown000;
        object->unknown008 = source->unknown008;
        object->unknown010 = source->unknown010;
        source->unknown000 = 0;
        source->unknown008 = 0;
        source->unknown010 = 0;
    }
    return object;
}
}   // namespace ns_std_vector_operator_assign_11

// @f4 0x1426ab510
namespace ns_std_vector_operator_assign_12 {
// src: PDB 1.10.155
namespace bnet {
class MediaImageFile {
    // Only the element size and alignment are needed for vector arithmetic.
    std::aligned_storage<376, 8>::type storage;
};

namespace _impl {
template <class T> class StdAllocator {};
}
}

namespace std {
template <class T, class Allocator> class vector;
}

typedef bnet::MediaImageFile Image;
typedef bnet::_impl::StdAllocator<Image> ImageAllocator;
typedef std::vector<Image, ImageAllocator> ImageVector;

extern "C" {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr);
void std_vector_Tidy_9(ImageVector* self);
void std_vector_clear_4(ImageVector* self);
void std_vector_Destroy_bnet_MediaImageFile_bnet_MediaImageFile(ImageVector* self, Image* first, Image* last);
Image* std_Copy_impl_bnet_MediaImageFile_bnet_MediaImageFile(Image* first, Image* last, Image* dst, ImageAllocator tag) throw(...);
Image* std_Uninit_copy_12(Image* first, Image* last, Image* dst, ImageAllocator* alloc, ImageAllocator tag) throw(...);
bool std_vector_Buy_4(ImageVector* self, size_t count) throw(...);
}

namespace std {
template <> class vector<Image, ImageAllocator> {
    Image* first;
    Image* last;
    Image* end;

public:
    ImageVector& operator=(const ImageVector& rhs);
};
}

// Copy-assigns a vector of 0x178-byte elements, reusing capacity or reallocating when needed.
// src: PDB 1.10.155
ImageVector& ImageVector::operator=(const ImageVector& rhs) {
    if (this != &rhs) {
        if (rhs.first == rhs.last) {
            std_vector_clear_4(this);
        } else if (static_cast<size_t>(rhs.last - rhs.first) <= static_cast<size_t>(last - first)) {
            ImageAllocator tag;
            Image* ptr = std_Copy_impl_bnet_MediaImageFile_bnet_MediaImageFile(rhs.first, rhs.last, first, tag);
            std_vector_Destroy_bnet_MediaImageFile_bnet_MediaImageFile(this, ptr, last);
            last = first + (rhs.last - rhs.first);
        } else if (static_cast<size_t>(rhs.last - rhs.first) <= static_cast<size_t>(end - first)) {
            ImageAllocator tag;
            Image* mid = rhs.first + (last - first);
            std_Copy_impl_bnet_MediaImageFile_bnet_MediaImageFile(rhs.first, mid, first, tag);
            last = std_Uninit_copy_12(mid, rhs.last, last, &tag, tag);
        } else {
            if (first) {
                std_vector_Destroy_bnet_MediaImageFile_bnet_MediaImageFile(this, first, last);
                bnet_impl_detail_ToValue_ctor_helper(first);
            }
            if (std_vector_Buy_4(this, static_cast<size_t>(rhs.last - rhs.first))) {
                try {
                    ImageAllocator tag;
                    ImageAllocator alloc;
                    last = std_Uninit_copy_12(rhs.first, rhs.last, first, &alloc, tag);
                } catch (...) {
                    std_vector_Tidy_9(this);
                    throw;
                }
            }
        }
    }
    return *this;
}
}   // namespace ns_std_vector_operator_assign_12

// @f4 0x1426ab6d0
namespace ns_std_vector_operator_assign_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink {
uint64_t std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Destroy(uint64_t, uint64_t, uint64_t);
extern uint64_t (*bnet_impl_detail_ToValue_ctor_helper)(uint64_t);

uint64_t std_vector_operator_assign_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink(uint64_t arg1, uint64_t arg2)
{
    if (!(arg1 == arg2)) {
        const uint64_t value211 = *reinterpret_cast<const uint64_t*>(arg1);
        if (!(value211 == 0)) {
            const uint64_t value361 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Destroy(arg1, value211, value361);
            const uint64_t value451 = *reinterpret_cast<const uint64_t*>(arg1);
            bnet_impl_detail_ToValue_ctor_helper(value451);
            *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
        }
        const uint64_t value651 = *reinterpret_cast<const uint64_t*>(arg2);
        *reinterpret_cast<uint64_t*>(arg1) = value651;
        const uint64_t value711 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value711;
        const uint64_t value791 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value791;
        *reinterpret_cast<uint64_t*>(arg2) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg2 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg2 + 0x10) = static_cast<uint64_t>(0);
    }
    return arg1;
}
}   // namespace ns_std_vector_operator_assign_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink

// @f4 0x1426ab750
namespace ns_std_vector_operator_assign_13 {
// src: reasoned name - move assignment of a three-pointer refcounted handle
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
void std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_VCCS_Price(void*, void*, void*, uint8_t);

struct Handle
{
    void* a;   // 0x00
    void* b;   // 0x08
    void* c;   // 0x10
};

Handle* MoveAssignHandle(Handle* self, Handle* other)
{
    if (self != other)
    {
        void* p = self->a;
        if (p)
        {
            uint8_t flag;
            uint8_t* pf = &flag;
            std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_VCCS_Price(self->a, self->b, pf, *pf);
            bnet_impl_detail_ToValue_ctor_helper(self->a);
            self->a = 0; self->b = 0; self->c = 0;
        }
        self->a = other->a; self->b = other->b; self->c = other->c;
        other->a = 0; other->b = 0; other->c = 0;
    }
    return self;
}
}   // namespace ns_std_vector_operator_assign_13

// @f4 0x1426ab7d0
namespace ns_std_vector_operator_assign_14 {
typedef struct {
    __int64 m_first;
    __int64 m_last;
    __int64 m_end;
} VectorLike;

__int64 std_vector_Tidy_10(__int64 a1);

__int64 std_vector_operator_assign_12(__int64 a1, __int64 a2)
{
    if (a1 != a2)
    {
        std_vector_Tidy_10(a1);
        *(unsigned __int64 *)a1 = *(unsigned __int64 *)a2;
        *(unsigned __int64 *)(a1 + 8) = *(unsigned __int64 *)(a2 + 8);
        *(unsigned __int64 *)(a1 + 0x10) = *(unsigned __int64 *)(a2 + 0x10);
        *(unsigned __int64 *)a2 = 0LL;
        *(unsigned __int64 *)(a2 + 8) = 0LL;
        *(unsigned __int64 *)(a2 + 0x10) = 0LL;
    }
    return a1;
}
}   // namespace ns_std_vector_operator_assign_14

// @f4 0x1426ab820
namespace ns_std_vector_operator_assign_15 {
struct Buffer
{
    void* data;
    void* end;
    void* capacity;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser bnet_impl_detail_ToValue_ctor_helper;

Buffer* std_vector_operator_assign_13(Buffer* object, Buffer* source)
{
    if (object != source)
    {
        void* data = object->data;
        if (data != NULL)
        {
            bnet_impl_detail_ToValue_ctor_helper(data);
            object->data = NULL;
            object->end = NULL;
            object->capacity = NULL;
        }
        object->data = source->data;
        object->end = source->end;
        object->capacity = source->capacity;
        source->data = NULL;
        source->end = NULL;
        source->capacity = NULL;
    }
    return object;
}
}   // namespace ns_std_vector_operator_assign_15

// @f4 0x1426ac400
namespace ns_bnet_ElementNode_GetInteger_caller {
struct Err {
    uint64_t pad00;
    uint64_t code;      // 0x08
    uint8_t flag;       // 0x10
};

struct Parser {
    void* node;             // 0x00
    Err* err;     // 0x08
    int bnet_ElementNode_GetInteger_caller();
};

int bnet_ElementNode_GetInteger(void* node, const char* key, int* out);
void* bnet_impl_StringUtil_CodePointLength_char(void* p);
void bnet_impl_detail_FixedString_Append_14(void* err, void* msg, void* extra);
extern const char string_2168[];
extern char string_3045;
extern char string_3046;

int Parser::bnet_ElementNode_GetInteger_caller()
{
    int state;
    if (bnet_ElementNode_GetInteger(node, string_2168, &state) != 0) {
        Err* e = err;
        e->code = 0;
        e->flag = 0;
        bnet_impl_detail_FixedString_Append_14(e, &string_3045, bnet_impl_StringUtil_CodePointLength_char(&string_3045));
        return 2;
    }
    switch (state) {
    case 0: return 0;
    case 1: return 1;
    default:
        Err* e = err;
        e->code = 0;
        e->flag = 0;
        bnet_impl_detail_FixedString_Append_14(e, &string_3046, bnet_impl_StringUtil_CodePointLength_char(&string_3046));
        return 2;
    }
}
}   // namespace ns_bnet_ElementNode_GetInteger_caller

// @f4 0x1426b0dc0
namespace ns_std_vector_Assign_rv {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void std_vector_Assign_rv(TargetStruct* dest, TargetStruct* src)
{
    dest->unk00 = src->unk00;
    dest->unk08 = src->unk08;
    dest->unk10 = src->unk10;

    src->unk00 = 0;
    src->unk08 = 0;
    src->unk10 = 0;
}
}   // namespace ns_std_vector_Assign_rv

// @f4 0x1426b0df0
namespace ns_std_vector_Assign_rv_2 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void std_vector_Assign_rv_2(TargetStruct* dest, TargetStruct* src)
{
    dest->unk00 = src->unk00;
    dest->unk08 = src->unk08;
    dest->unk10 = src->unk10;

    src->unk00 = 0;
    src->unk08 = 0;
    src->unk10 = 0;
}
}   // namespace ns_std_vector_Assign_rv_2

// @f4 0x1426b0e20
namespace ns_std_vector_Assign_rv_3 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void std_vector_Assign_rv_3(TargetStruct* dest, TargetStruct* src)
{
    dest->unk00 = src->unk00;
    dest->unk08 = src->unk08;
    dest->unk10 = src->unk10;

    src->unk00 = 0;
    src->unk08 = 0;
    src->unk10 = 0;
}
}   // namespace ns_std_vector_Assign_rv_3

// @f4 0x1426b0e50
namespace ns_std_vector_Assign_rv_4 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void std_vector_Assign_rv_4(TargetStruct* dest, TargetStruct* src)
{
    dest->unk00 = src->unk00;
    dest->unk08 = src->unk08;
    dest->unk10 = src->unk10;

    src->unk00 = 0;
    src->unk08 = 0;
    src->unk10 = 0;
}
}   // namespace ns_std_vector_Assign_rv_4

// @f4 0x1426b0e80
namespace ns_std_vector_Assign_rv_5 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void std_vector_Assign_rv_5(TargetStruct* dest, TargetStruct* src)
{
    dest->unk00 = src->unk00;
    dest->unk08 = src->unk08;
    dest->unk10 = src->unk10;

    src->unk00 = 0;
    src->unk08 = 0;
    src->unk10 = 0;
}
}   // namespace ns_std_vector_Assign_rv_5

// @f4 0x1426b0eb0
namespace ns_std_vector_Assign_rv_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void std_vector_Assign_rv_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink(TargetStruct* dest, TargetStruct* src)
{
    dest->unk00 = src->unk00;
    dest->unk08 = src->unk08;
    dest->unk10 = src->unk10;

    src->unk00 = 0;
    src->unk08 = 0;
    src->unk10 = 0;
}
}   // namespace ns_std_vector_Assign_rv_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink

// @f4 0x1426b0ee0
namespace ns_std_vector_Assign_rv_6 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void std_vector_Assign_rv_6(TargetStruct* dest, TargetStruct* src)
{
    dest->unk00 = src->unk00;
    dest->unk08 = src->unk08;
    dest->unk10 = src->unk10;

    src->unk00 = 0;
    src->unk08 = 0;
    src->unk10 = 0;
}
}   // namespace ns_std_vector_Assign_rv_6

// @f4 0x1426b0f10
namespace ns_std_vector_Assign_rv_7 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void std_vector_Assign_rv_7(TargetStruct* dest, TargetStruct* src)
{
    dest->unk00 = src->unk00;
    dest->unk08 = src->unk08;
    dest->unk10 = src->unk10;

    src->unk00 = 0;
    src->unk08 = 0;
    src->unk10 = 0;
}
}   // namespace ns_std_vector_Assign_rv_7

// @f4 0x1426b0f40
namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Assign_rv {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Assign_rv(TargetStruct* dest, TargetStruct* src)
{
    dest->unk00 = src->unk00;
    dest->unk08 = src->unk08;
    dest->unk10 = src->unk10;

    src->unk00 = 0;
    src->unk08 = 0;
    src->unk10 = 0;
}
}   // namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Assign_rv

// @f4 0x1426b0f70
namespace ns_std_vector_Buy_4 {
// The allocator function the vector storage is obtained from.  src: reasoned name
extern "C" void* (*bnet_impl_Memory_s_allocator)(size_t size);

// One element of the vector.  src: reasoned name
struct BigElement {
    uint8_t data[0x178];
};

// The three-pointer vector storage.  src: reasoned name
struct BigVector {
    BigElement* begin;  // 0x00
    BigElement* end;    // 0x08
    BigElement* cap;    // 0x10
};

// std::vector<T>::_Buy — allocates zero-initialised storage for `capacity`
// elements.  src: VC11 <vector> source; string "vector<T> too long"
bool std_vector_Buy_4(BigVector* self, size_t capacity)
{
    self->begin = NULL;
    self->end = NULL;
    self->cap = NULL;

    if (capacity == 0)
        return false;
    else if (0xae4c415c9882b9ull < capacity)
        std::_Xlength_error("vector<T> too long");
    else {
        BigElement* storage =
            (BigElement*)bnet_impl_Memory_s_allocator(capacity * sizeof(BigElement));
        self->begin = storage;
        self->end = storage;
        self->cap = storage + capacity;
    }
    return true;
}
}   // namespace ns_std_vector_Buy_4

// @f4 0x1426b10b0
namespace ns_std_vector_Destroy_bnet_UgcComment_bnet_UgcComment {
struct Element {
    char data[0x4a0];
};
void bnet_UgcComment_dtor(Element* element);

// Destroys the element (when there is one).
inline void Destroy(Element* element)
{
    if (element) {
        bnet_UgcComment_dtor(element);
    }
}

// Destroys the elements of [first, last).
void std_vector_Destroy_bnet_UgcComment_bnet_UgcComment(void* allocator, Element* first, Element* last)
{
    for (; first != last; ++first) {
        Destroy(first);
    }
}
}   // namespace ns_std_vector_Destroy_bnet_UgcComment_bnet_UgcComment

// @f4 0x1426b1100
namespace ns_std_vector_Grow_to_17 {
size_t std_vector_Grow_to_17(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 1264);
    const size_t maxSize = 0x33d91d2a2067b2ULL;
    if (maxSize - cap / 2 < cap) {
        cap = 0;
    } else {
        cap += cap / 2;
    }
    if (cap < count) {
        cap = count;
    }
    return cap;
}
}   // namespace ns_std_vector_Grow_to_17

// @f4 0x1426b1160
namespace ns_std_vector_Grow_to_18 {
size_t std_vector_Grow_to_18(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 376);
    const size_t maxSize = 0xae4c415c9882b9ULL;
    if (maxSize - cap / 2 < cap) {
        cap = 0;
    } else {
        cap += cap / 2;
    }
    if (cap < count) {
        cap = count;
    }
    return cap;
}
}   // namespace ns_std_vector_Grow_to_18

// @f4 0x1426b11c0
namespace ns_std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Grow_to {
size_t std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Grow_to(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 448);
    const size_t maxSize = 0x92492492492492ULL;
    if (maxSize - cap / 2 < cap) {
        cap = 0;
    } else {
        cap += cap / 2;
    }
    if (cap < count) {
        cap = count;
    }
    return cap;
}
}   // namespace ns_std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Grow_to

// @f4 0x1426b1220
namespace ns_std_vector_Grow_to_19 {
size_t std_vector_Grow_to_19(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 1808);
    const size_t maxSize = 0x243f6f0243f6f0ULL;
    if (maxSize - cap / 2 < cap) {
        cap = 0;
    } else {
        cap += cap / 2;
    }
    if (cap < count) {
        cap = count;
    }
    return cap;
}
}   // namespace ns_std_vector_Grow_to_19

// @f4 0x1426b1280
namespace ns_std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_Grow_to {
size_t std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_Grow_to(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 72);
    const size_t maxSize = 0x38e38e38e38e38eULL;
    if (maxSize - cap / 2 < cap) {
        cap = 0;
    } else {
        cap += cap / 2;
    }
    if (cap < count) {
        cap = count;
    }
    return cap;
}
}   // namespace ns_std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_Grow_to

// @f4 0x1426b12e0
namespace ns_std_vector_Grow_to_20 {
size_t std_vector_Grow_to_20(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 1184);
    const size_t maxSize = 0x3759f22983759fULL;
    if (maxSize - cap / 2 < cap) {
        cap = 0;
    } else {
        cap += cap / 2;
    }
    if (cap < count) {
        cap = count;
    }
    return cap;
}
}   // namespace ns_std_vector_Grow_to_20

// @f4 0x1426b1340
namespace ns_std_vector_Grow_to_21 {
struct LargeRecord
{
    unsigned char storage[49120];
};

struct LargeRecordVector
{
    LargeRecord* first;
    LargeRecord* last;
    LargeRecord* limit;

    size_t std_vector_Grow_to_21(size_t required) const;
};

size_t LargeRecordVector::std_vector_Grow_to_21(size_t required) const
{
    size_t capacity = limit - first;
    const size_t maxCapacity = size_t(-1) / sizeof(LargeRecord);
    capacity = maxCapacity - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < required)
        capacity = required;
    return capacity;
}
}   // namespace ns_std_vector_Grow_to_21

// @f4 0x1426b13a0
namespace ns_std_vector_Grow_to_22 {
struct Element {
    char data[0x200];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};

// The capacity to grow to for count 512-byte elements (half again, at least count).
size_t std_vector_Grow_to_22(const Vector* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = 0x7FFFFFFFFFFFFF - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count) {
        capacity = count;
    }
    return capacity;
}
}   // namespace ns_std_vector_Grow_to_22

// @f4 0x1426b13e0
namespace ns_std_vector_Grow_to_23 {
struct Element {
    char data[0x330];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};

// The capacity to grow to for count 0x330-byte elements (half again, at least count).
size_t std_vector_Grow_to_23(Vector* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = 0x50505050505050 - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count) {
        capacity = count;
    }
    return capacity;
}
}   // namespace ns_std_vector_Grow_to_23

// @f4 0x1426b1440
namespace ns_std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Inside {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Inside(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace ns_std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Inside

// @f4 0x1426b1460
namespace ns_std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_Inside {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_Inside(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace ns_std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_Inside

// @f4 0x1426b1480
namespace ns_std_vector_bnet_UgcComment_bnet_impl_StdAllocator_bnet_UgcComment_Inside {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_bnet_UgcComment_bnet_impl_StdAllocator_bnet_UgcComment_Inside(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace ns_std_vector_bnet_UgcComment_bnet_impl_StdAllocator_bnet_UgcComment_Inside

// @f4 0x1426b14a0
namespace ns_std_vector_bnet_UgcContent_bnet_impl_StdAllocator_bnet_UgcContent_Inside {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_bnet_UgcContent_bnet_impl_StdAllocator_bnet_UgcContent_Inside(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace ns_std_vector_bnet_UgcContent_bnet_impl_StdAllocator_bnet_UgcContent_Inside

// @f4 0x1426b14c0
namespace ns_std_vector_Inside_bnet_UgcNotification {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_Inside_bnet_UgcNotification(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace ns_std_vector_Inside_bnet_UgcNotification

// @f4 0x1426b14e0
namespace ns_std_vector_Inside_bnet_UgcReleaseNote {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_Inside_bnet_UgcReleaseNote(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace ns_std_vector_Inside_bnet_UgcReleaseNote

// @f4 0x1426b1500
namespace ns_std_vector_Make_iter_7 {
// std_vector_Make_iter_7: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result {
    Result(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object {
    uint64_t unk00;  // 00

    Result std_vector_Make_iter_7(void* a_value);
};

Result Object::std_vector_Make_iter_7(void* a_value)
{
    return Result(a_value);
}
}   // namespace ns_std_vector_Make_iter_7

// @f4 0x1426b1510
namespace ns_std_vector_Make_iter_8 {
// std_vector_Make_iter_8: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result {
    Result(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object {
    uint64_t unk00;  // 00

    Result std_vector_Make_iter_8(void* a_value);
};

Result Object::std_vector_Make_iter_8(void* a_value)
{
    return Result(a_value);
}
}   // namespace ns_std_vector_Make_iter_8

// @f4 0x1426b1520
namespace ns_std_vector_Make_iter_9 {
// std_vector_Make_iter_9: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result {
    Result(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object {
    uint64_t unk00;  // 00

    Result std_vector_Make_iter_9(void* a_value);
};

Result Object::std_vector_Make_iter_9(void* a_value)
{
    return Result(a_value);
}
}   // namespace ns_std_vector_Make_iter_9

// @f4 0x1426b1530
namespace ns_std_vector_Make_iter_10 {
// std_vector_Make_iter_10: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result {
    Result(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object {
    uint64_t unk00;  // 00

    Result std_vector_Make_iter_10(void* a_value);
};

Result Object::std_vector_Make_iter_10(void* a_value)
{
    return Result(a_value);
}
}   // namespace ns_std_vector_Make_iter_10

// @f4 0x1426b1540
namespace ns_std_vector_Make_iter_11 {
// std_vector_Make_iter_11: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result {
    Result(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object {
    uint64_t unk00;  // 00

    Result std_vector_Make_iter_11(void* a_value);
};

Result Object::std_vector_Make_iter_11(void* a_value)
{
    return Result(a_value);
}
}   // namespace ns_std_vector_Make_iter_11

// @f4 0x1426b1550
namespace ns_std_vector_Make_iter_12 {
// std_vector_Make_iter_12: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result {
    Result(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object {
    uint64_t unk00;  // 00

    Result std_vector_Make_iter_12(void* a_value);
};

Result Object::std_vector_Make_iter_12(void* a_value)
{
    return Result(a_value);
}
}   // namespace ns_std_vector_Make_iter_12

// @f4 0x1426b1560
namespace ns_std_vector_Orphan_range_bnet_MediaImage_bnet_MediaImage {
// Does nothing (an empty override or callback).
void std_vector_Orphan_range_bnet_MediaImage_bnet_MediaImage()
{
}
}   // namespace ns_std_vector_Orphan_range_bnet_MediaImage_bnet_MediaImage

// @f4 0x1426b1570
namespace ns_std_vector_Orphan_range_bnet_MediaImageFile_bnet_MediaImageFile {
// Does nothing (an empty override or callback).
void std_vector_Orphan_range_bnet_MediaImageFile_bnet_MediaImageFile()
{
}
}   // namespace ns_std_vector_Orphan_range_bnet_MediaImageFile_bnet_MediaImageFile

// @f4 0x1426b1580
namespace ns_std_vector_Orphan_range_bnet_MediaLink_bnet_MediaLink {
// Does nothing (an empty override or callback).
void std_vector_Orphan_range_bnet_MediaLink_bnet_MediaLink()
{
}
}   // namespace ns_std_vector_Orphan_range_bnet_MediaLink_bnet_MediaLink

// @f4 0x1426b1590
namespace ns_std_vector_Orphan_range_bnet_VCCS_Price_bnet_VCCS_Price {
// Does nothing (an empty override or callback).
void std_vector_Orphan_range_bnet_VCCS_Price_bnet_VCCS_Price()
{
}
}   // namespace ns_std_vector_Orphan_range_bnet_VCCS_Price_bnet_VCCS_Price

// @f4 0x1426b15a0
namespace ns_std_vector_Orphan_range_bnet_UgcAuthor_bnet_UgcAuthor {
// Does nothing (an empty override or callback).
void std_vector_Orphan_range_bnet_UgcAuthor_bnet_UgcAuthor()
{
}
}   // namespace ns_std_vector_Orphan_range_bnet_UgcAuthor_bnet_UgcAuthor

// @f4 0x1426b15b0
namespace ns_std_vector_Orphan_range_bnet_UgcComment_bnet_UgcComment {
// Does nothing (an empty override or callback).
void std_vector_Orphan_range_bnet_UgcComment_bnet_UgcComment()
{
}
}   // namespace ns_std_vector_Orphan_range_bnet_UgcComment_bnet_UgcComment

// @f4 0x1426b15c0
namespace ns_std_vector_Orphan_range_bnet_UgcContent_bnet_UgcContent {
// Does nothing (an empty override or callback).
void std_vector_Orphan_range_bnet_UgcContent_bnet_UgcContent()
{
}
}   // namespace ns_std_vector_Orphan_range_bnet_UgcContent_bnet_UgcContent

// @f4 0x1426b15d0
namespace ns_std_vector_Orphan_range_bnet_UgcNotification_bnet_UgcNotification {
// Does nothing (an empty override or callback).
void std_vector_Orphan_range_bnet_UgcNotification_bnet_UgcNotification()
{
}
}   // namespace ns_std_vector_Orphan_range_bnet_UgcNotification_bnet_UgcNotification

// @f4 0x1426b15e0
namespace ns_std_vector_Orphan_range_bnet_UgcReleaseNote_bnet_UgcReleaseNote {
// Does nothing (an empty override or callback).
void std_vector_Orphan_range_bnet_UgcReleaseNote_bnet_UgcReleaseNote()
{
}
}   // namespace ns_std_vector_Orphan_range_bnet_UgcReleaseNote_bnet_UgcReleaseNote

// @f4 0x1426b15f0
namespace ns_std_vector_Reallocate_23 {
// std::vector<bnet element (0x710 bytes), bnet allocator>::_Reallocate
struct Elem
{
    char data[0x710];
};
typedef Elem StatusEntry;

extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 auiSize); // bnet allocate
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMem);              // bnet free

struct Alloc
{
    StatusEntry* allocate(unsigned __int64 _Count) { return (StatusEntry*)bnet_impl_Memory_s_allocator(_Count * sizeof(StatusEntry)); }
    void deallocate(StatusEntry* _Ptr, unsigned __int64) { bnet_impl_detail_ToValue_ctor_helper(_Ptr); }
};
struct NonscalarTag {};
inline NonscalarTag _Ptr_cat_1426b15f0(StatusEntry*, StatusEntry*)
{
    NonscalarTag _Cat;
    return _Cat;
}

class StatusEntryVector;
StatusEntry* std_Uninit_move_30(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Dest, Alloc& _Al, StatusEntry* _Pval, NonscalarTag _Tag); // _Uninitialized_move
inline StatusEntry* _Uninitialized_move_1426b15f0(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Dest, Alloc& _Al)
{
    return std_Uninit_move_30(_First, _Last, _Dest, _Al, (StatusEntry*)0, _Ptr_cat_1426b15f0(_First, _Dest));
}
void std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_VCCS_Price(StatusEntry* _First, StatusEntry* _Last, Alloc& _Al, NonscalarTag _Tag) throw(); // _Destroy_range
inline void _Destroy_range_1426b15f0(StatusEntry* _First, StatusEntry* _Last, Alloc& _Al)
{
    std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_VCCS_Price(_First, _Last, _Al, _Ptr_cat_1426b15f0(_First, _Last));
}

class StatusEntryVector
{
public:
    Alloc _Getal() const { return Alloc(); }
    unsigned __int64 size() const { return _Mylast - _Myfirst; }
    StatusEntry* _Umove(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Ptr)
    {
        return _Uninitialized_move_1426b15f0(_First, _Last, _Ptr, _Getal());
    }
    void _Destroy(StatusEntry* _First, StatusEntry* _Last)
    {
        Alloc _Alval(_Getal());
        _Destroy_range_1426b15f0(_First, _Last, _Alval);
    }
    void std_vector_Reallocate_23(unsigned __int64 _Count); // _Reallocate

    StatusEntry* _Myfirst;
    StatusEntry* _Mylast;
    StatusEntry* _Myend;
};

void StatusEntryVector::std_vector_Reallocate_23(unsigned __int64 _Count)
{
    Alloc _Al = _Getal();
    StatusEntry* _Ptr = _Al.allocate(_Count);
    try
    {
        _Umove(_Myfirst, _Mylast, _Ptr);
    }
    catch (...)
    {
        _Al.deallocate(_Ptr, _Count);
        throw;
    }
    unsigned __int64 _Size = size();
    if (_Myfirst != 0)
    {
        _Destroy(_Myfirst, _Mylast);
        _Al.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace ns_std_vector_Reallocate_23

// @f4 0x1426b16d0
namespace ns_std_vector_Reallocate_24 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct FixedString {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[40];
    ~FixedString() {
        if (first) {
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }
};
struct StringAllocator {};
struct MoveTag {};
FixedString* std_Uninit_move_31(FixedString* first, FixedString* last,
    FixedString* destination, StringAllocator& alloc, FixedString*, MoveTag);

inline FixedString* MoveRange(FixedString* begin, FixedString* end, FixedString* out) {
    StringAllocator alloc;
    MoveTag tag;
    return std_Uninit_move_31(begin,end,out,alloc,nullptr,tag);
}
struct FixedStringVector {
    FixedString* first;
    FixedString* last;
    FixedString* limit;
    void Reallocate(size_t count);
};
// src: the fixed-string move constructor in the uninitialized move helper
void FixedStringVector::Reallocate(size_t count) {
    typedef FixedString String;
    String* replacement = static_cast<String*>(bnet_impl_Memory_s_allocator(count * sizeof(String)));
    try {
        MoveRange(first,last,replacement);
    } catch (...) {
        bnet_impl_detail_ToValue_ctor_helper(replacement);
        throw;
    }
    size_t previousSize = last - first;
    if (first) {
        String* stop = last;
        for (String* item = first; item != stop; ++item)
            if (item) item->~String();
        bnet_impl_detail_ToValue_ctor_helper(first);
    }
    limit = replacement + count;
    last = replacement + previousSize;
    first = replacement;
}
}   // namespace ns_std_vector_Reallocate_24

// @f4 0x1426b17e0
namespace ns_std_vector_Reallocate_25 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);


struct Elem {
    unsigned long long storage[148];
    void bnet_UgcComment_dtor();
    ~Elem() { bnet_UgcComment_dtor(); }
};
typedef Elem Element;
static_assert(sizeof(Element) == 0x4a0, "object stride");
struct ElementAllocator {};
struct MoveTag {};
Element* std_Uninit_move_32(Element* first, Element* last,
    Element* destination, ElementAllocator& alloc, Element*, MoveTag);

inline Element* MoveRange(Element* begin, Element* end, Element* out) {
    ElementAllocator alloc;
    MoveTag tag;
    return std_Uninit_move_32(begin, end, out, alloc, nullptr, tag);
}
struct Vector {
    Element* first;
    Element* last;
    Element* limit;
    void std_vector_Reallocate_25(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector::std_vector_Reallocate_25(size_t count) {
    Element* replacement = static_cast<Element*>(bnet_impl_Memory_s_allocator(count * sizeof(Element)));
    try {
        MoveRange(first, last, replacement);
    } catch (...) {
        bnet_impl_detail_ToValue_ctor_helper(replacement);
        throw;
    }
    size_t previousSize = last - first;
    if (first) {
        Element* stop = last;
        for (Element* item = first; item != stop; ++item)
            if (item) item->~Element();
        bnet_impl_detail_ToValue_ctor_helper(first);
    }
    limit = replacement + count;
    last = replacement + previousSize;
    first = replacement;
}
}   // namespace ns_std_vector_Reallocate_25

// @f4 0x1426b18d0
namespace ns_std_vector_Reallocate_26 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);


struct Elem {
    unsigned long long storage[6140];
    void bnet_UgcContent_dtor();
    ~Elem() { bnet_UgcContent_dtor(); }
};
typedef Elem Element;
static_assert(sizeof(Element) == 0xbfe0, "object stride");
struct ElementAllocator {};
struct MoveTag {};
Element* std_Uninit_move_33(Element* first, Element* last,
    Element* destination, ElementAllocator& alloc, Element*, MoveTag);

inline Element* MoveRange(Element* begin, Element* end, Element* out) {
    ElementAllocator alloc;
    MoveTag tag;
    return std_Uninit_move_33(begin, end, out, alloc, nullptr, tag);
}
struct Vector {
    Element* first;
    Element* last;
    Element* limit;
    void std_vector_Reallocate_26(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector::std_vector_Reallocate_26(size_t count) {
    Element* replacement = static_cast<Element*>(bnet_impl_Memory_s_allocator(count * sizeof(Element)));
    try {
        MoveRange(first, last, replacement);
    } catch (...) {
        bnet_impl_detail_ToValue_ctor_helper(replacement);
        throw;
    }
    size_t previousSize = last - first;
    if (first) {
        Element* stop = last;
        for (Element* item = first; item != stop; ++item)
            if (item) item->~Element();
        bnet_impl_detail_ToValue_ctor_helper(first);
    }
    limit = replacement + count;
    last = replacement + previousSize;
    first = replacement;
}
}   // namespace ns_std_vector_Reallocate_26

// @f4 0x1426b19c0
namespace ns_std_vector_Reallocate_27 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);


struct Elem {
    unsigned long long storage[64];
    void bnet_UgcNotification_dtor();
    ~Elem() { bnet_UgcNotification_dtor(); }
};
typedef Elem Element;
static_assert(sizeof(Element) == 0x200, "object stride");
struct ElementAllocator {};
struct MoveTag {};
Element* std_Uninit_move_34(Element* first, Element* last,
    Element* destination, ElementAllocator& alloc, Element*, MoveTag);

inline Element* MoveRange(Element* begin, Element* end, Element* out) {
    ElementAllocator alloc;
    MoveTag tag;
    return std_Uninit_move_34(begin, end, out, alloc, nullptr, tag);
}
struct Vector {
    Element* first;
    Element* last;
    Element* limit;
    void std_vector_Reallocate_27(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector::std_vector_Reallocate_27(size_t count) {
    Element* replacement = static_cast<Element*>(bnet_impl_Memory_s_allocator(count * sizeof(Element)));
    try {
        MoveRange(first, last, replacement);
    } catch (...) {
        bnet_impl_detail_ToValue_ctor_helper(replacement);
        throw;
    }
    size_t previousSize = last - first;
    if (first) {
        Element* stop = last;
        for (Element* item = first; item != stop; ++item)
            if (item) item->~Element();
        bnet_impl_detail_ToValue_ctor_helper(first);
    }
    limit = replacement + count;
    last = replacement + previousSize;
    first = replacement;
}
}   // namespace ns_std_vector_Reallocate_27

// @f4 0x1426b1a90
namespace ns_std_vector_Reallocate_28 {
// src: reasoned (VS2012 std::vector<T>::_Reallocate, in this unit)
// Grows the storage of a vector of 0x330-byte elements: moves the elements into a new block from the
// unit's allocation hook, destroys the old ones and frees the old block.

extern void* (*bnet_impl_Memory_s_allocator)(size_t aSize);   // the unit's allocation hook
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apBlock);    // the unit's free hook

// A 0x330-byte element of the vector; destroyed by bnet_UgcReleaseNote_dtor.
struct Element
{
    char data[0x330];
};

void bnet_UgcReleaseNote_dtor(Element* apItem);

struct _Nonscalar_ptr_iterator_tag
{
};

// The allocator of the vector, forwarding to the hooks.
struct ElementAllocator
{
    Element* allocate(size_t aCount) { return (Element*)bnet_impl_Memory_s_allocator(aCount * sizeof(Element)); }
    void deallocate(Element* apBlock, size_t) { bnet_impl_detail_ToValue_ctor_helper(apBlock); }
    void destroy(Element* apItem)
    {
        if (apItem)
            bnet_UgcReleaseNote_dtor(apItem);
    }
};

inline _Nonscalar_ptr_iterator_tag _Ptr_cat(Element*&, Element*&)
{
    _Nonscalar_ptr_iterator_tag _Cat;
    return _Cat;
}

// std::_Uninit_move<Element*, Element*, ElementAllocator, Element>
Element* std_Uninit_move_35(Element* _First, Element* _Last, Element* _Dest,
                            ElementAllocator& _Al, Element* _Valty, _Nonscalar_ptr_iterator_tag _Tag);

class ElementVector
{
public:
    void _Reallocate(size_t _Count);

    void _Destroy(Element* _First, Element* _Last)
    {
        ElementAllocator _Al;
        for (; _First != _Last; ++_First)
            _Al.destroy(_First);
    }

    Element* _Myfirst;   // 00
    Element* _Mylast;    // 08
    Element* _Myend;     // 10
};

void ElementVector::_Reallocate(size_t _Count)
{
    ElementAllocator _Al;
    Element* _Ptr = _Al.allocate(_Count);

    try {
        std_Uninit_move_35(_Myfirst, _Mylast, _Ptr, _Al, (Element*)0, _Ptr_cat(_Myfirst, _Ptr));
    } catch (...) {
        _Al.deallocate(_Ptr, _Count);
        throw;
    }

    size_t _Size = _Mylast - _Myfirst;
    if (_Myfirst != 0) {
        _Destroy(_Myfirst, _Mylast);
        _Al.deallocate(_Myfirst, _Myend - _Myfirst);
    }

    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace ns_std_vector_Reallocate_28

// @f4 0x1426b1b80
namespace ns_std_vector_Reserve_41 {
// std::vector<bnet::VCCS::Price,bnet::_impl::StdAllocator<bnet::VCCS::Price>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Vector {
    // bnet::VCCS::Price,bnet::_impl::StdAllocator<bnet::VCCS::Price>: 1808 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[1808];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t std_vector_Grow_to_19(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_Reallocate_23(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_23(std_vector_Grow_to_19(size() + count));
    }
}
}   // namespace ns_std_vector_Reserve_41

// @f4 0x1426b1c20
namespace ns_std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_Reserve_u_int64 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x48];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
size_t std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_Grow_to(Vector* vector, size_t count);
void std_vector_Reallocate_24(Vector* vector, size_t capacity);

// Makes room for count more 0x48-byte elements (growth from std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_Grow_to, reallocation by std_vector_Reallocate_24).
void std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_Reserve_u_int64(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x38E38E38E38E38E - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_24(vector, std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_Grow_to(vector, size + count));
    }
}
}   // namespace ns_std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_Reserve_u_int64

// @f4 0x1426b1cc0
namespace ns_std_vector_Reserve_42 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x4a0];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
size_t std_vector_Grow_to_20(Vector* vector, size_t count);
void std_vector_Reallocate_25(Vector* vector, size_t capacity);

// Makes room for count more 0x4a0-byte elements (growth from std_vector_Grow_to_20, reallocation by std_vector_Reallocate_25).
void std_vector_Reserve_30(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x3759F22983759F - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_25(vector, std_vector_Grow_to_20(vector, size + count));
    }
}
}   // namespace ns_std_vector_Reserve_42

// @f4 0x1426b1d60
namespace ns_std_vector_Reserve_43 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0xbfe0];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
size_t std_vector_Grow_to_21(Vector* vector, size_t count);
void std_vector_Reallocate_26(Vector* vector, size_t capacity);

// Makes room for count more 0xbfe0-byte elements (growth from std_vector_Grow_to_21, reallocation by std_vector_Reallocate_26).
void std_vector_Reserve_31(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x1558E42606566 - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_26(vector, std_vector_Grow_to_21(vector, size + count));
    }
}
}   // namespace ns_std_vector_Reserve_43

// @f4 0x1426b1e00
namespace ns_std_vector_Reserve_44 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x200];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_Reallocate_27(Vector* vector, size_t capacity);

// The capacity to grow to for count elements (half again, at least count).
inline size_t GrowTo(const Vector* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = 0x7FFFFFFFFFFFFF - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count) {
        capacity = count;
    }
    return capacity;
}

// Makes room for count more 0x200-byte elements (reallocation by std_vector_Reallocate_27).
void std_vector_Reserve_32(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x7FFFFFFFFFFFFF - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_27(vector, GrowTo(vector, size + count));
    }
}
}   // namespace ns_std_vector_Reserve_44

// @f4 0x1426b1e90
namespace ns_std_vector_Reserve_45 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x330];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
size_t std_vector_Grow_to_23(Vector* vector, size_t count);
void std_vector_Reallocate_28(Vector* vector, size_t capacity);

// Makes room for count more 0x330-byte elements (growth from std_vector_Grow_to_23, reallocation by std_vector_Reallocate_28).
void std_vector_Reserve_33(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x50505050505050 - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_28(vector, std_vector_Grow_to_23(vector, size + count));
    }
}
}   // namespace ns_std_vector_Reserve_45

// @f4 0x1426b20c0
namespace ns_std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_Xlen {
// std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_Xlen: std::vector length overflow: throws "vector<T> too long".

void std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace ns_std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_Xlen

// @f4 0x1426b20e0
namespace ns_std_vector_Xlen_24 {
// std_vector_Xlen_24: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_24()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace ns_std_vector_Xlen_24

// @f4 0x1426b2100
namespace ns_std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Xlen {
// std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace ns_std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Xlen

// @f4 0x1426b2120
namespace ns_std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_Xlen {
// std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace ns_std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_Xlen

// @f4 0x1426b2140
namespace ns_std_vector_bnet_UgcComment_bnet_impl_StdAllocator_bnet_UgcComment_Xlen {
// std_vector_bnet_UgcComment_bnet_impl_StdAllocator_bnet_UgcComment_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_bnet_UgcComment_bnet_impl_StdAllocator_bnet_UgcComment_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace ns_std_vector_bnet_UgcComment_bnet_impl_StdAllocator_bnet_UgcComment_Xlen

// @f4 0x1426b2160
namespace ns_std_vector_bnet_UgcContent_bnet_impl_StdAllocator_bnet_UgcContent_Xlen {
// std_vector_bnet_UgcContent_bnet_impl_StdAllocator_bnet_UgcContent_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_bnet_UgcContent_bnet_impl_StdAllocator_bnet_UgcContent_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace ns_std_vector_bnet_UgcContent_bnet_impl_StdAllocator_bnet_UgcContent_Xlen

// @f4 0x1426b2180
namespace ns_std_vector_Xlen_25 {
// std_vector_Xlen_25: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_25()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace ns_std_vector_Xlen_25

// @f4 0x1426b21a0
namespace ns_std_vector_Xlen_26 {
// std_vector_Xlen_26: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_26()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace ns_std_vector_Xlen_26

// @f4 0x1426b2540
namespace ns_std_move_iterator_base {
void* std_move_iterator_base(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace ns_std_move_iterator_base

// @f4 0x1426b2550
namespace ns_std_move_iterator_base_2 {
struct std_move_iterator_base_2_Value {
    uint64_t data;
};

// Copies the value into the output and returns the output.
std_move_iterator_base_2_Value* std_move_iterator_base_2(const std_move_iterator_base_2_Value* source, std_move_iterator_base_2_Value* output)
{
    output->data = source->data;
    return output;
}
}   // namespace ns_std_move_iterator_base_2

// @f4 0x1426b2560
namespace ns_std_move_iterator_base_3 {
void* std_move_iterator_base_3(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace ns_std_move_iterator_base_3

// @f4 0x1426b2570
namespace ns_std_move_iterator_base_4 {
void* std_move_iterator_base_4(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace ns_std_move_iterator_base_4

// @f4 0x1426b2580
namespace ns_std_move_iterator_base_5 {
void* std_move_iterator_base_5(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace ns_std_move_iterator_base_5

// @f4 0x1426b2590
namespace ns_std_move_iterator_base_6 {
void* std_move_iterator_base_6(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace ns_std_move_iterator_base_6

// @f4 0x1426b25a0
namespace ns_std_move_iterator_base_7 {
void* std_move_iterator_base_7(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace ns_std_move_iterator_base_7

// @f4 0x1426b25b0
namespace ns_std_move_iterator_base_8 {
void* std_move_iterator_base_8(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace ns_std_move_iterator_base_8

// @f4 0x1426b25c0
namespace ns_std_move_iterator_base_9 {
void* std_move_iterator_base_9(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace ns_std_move_iterator_base_9

// @f4 0x1426b25f0
namespace ns_std_vector_begin {
void* std_vector_begin(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace ns_std_vector_begin

// @f4 0x1426b2600
namespace ns_std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_begin {
void* std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_begin(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace ns_std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_begin

// @f4 0x1426b2610
namespace ns_std_vector_begin_2 {
void* std_vector_begin_2(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace ns_std_vector_begin_2

// @f4 0x1426b2620
namespace ns_std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_begin {
void* std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_begin(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace ns_std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_begin

// @f4 0x1426b2630
namespace ns_std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_begin {
void* std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_begin(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace ns_std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_begin

// @f4 0x1426b2640
namespace ns_std_vector_begin_3 {
void* std_vector_begin_3(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace ns_std_vector_begin_3

// @f4 0x1426b28f0
namespace ns_std_vector_capacity_2 {
// A vector of 1264-byte entries: first, last, end of storage.
struct EntryVector
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	__int64 std_vector_capacity_2() const;
};

// Capacity: the entries the storage holds, 1264 bytes each.
__int64 EntryVector::std_vector_capacity_2() const
{
	return (m_end - m_first) / 1264;
}
}   // namespace ns_std_vector_capacity_2

// @f4 0x1426b2920
namespace ns_std_vector_capacity_3 {
// A vector of 376-byte entries: first, last, end of storage.
struct EntryVector
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	__int64 std_vector_capacity_3() const;
};

// Capacity: the entries the storage holds, 376 bytes each.
__int64 EntryVector::std_vector_capacity_3() const
{
	return (m_end - m_first) / 376;
}
}   // namespace ns_std_vector_capacity_3

// @f4 0x1426b2950
namespace ns_std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_capacity {
// A vector of 448-byte entries: first, last, end of storage.
struct EntryVector
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	__int64 std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_capacity() const;
};

// Capacity: the entries the storage holds, 448 bytes each.
__int64 EntryVector::std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_capacity() const
{
	return (m_end - m_first) / 448;
}
}   // namespace ns_std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_capacity

// @f4 0x1426b2980
namespace ns_std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_capacity {
struct Entry {
    char data[0x48];
};
struct Object {
    Entry* begin;     // 00
    Entry* end;       // 08
    Entry* capacity;  // 10
};

// Capacity in entries.
ptrdiff_t std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_capacity(Object* object)
{
    return object->capacity - object->begin;
}
}   // namespace ns_std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_capacity

// @f4 0x1426b29b0
namespace ns_std_vector_capacity_4 {
// A vector of 1184-byte entries: first, last, end of storage.
struct EntryVector
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	__int64 std_vector_capacity_4() const;
};

// Capacity: the entries the storage holds, 1184 bytes each.
__int64 EntryVector::std_vector_capacity_4() const
{
	return (m_end - m_first) / 1184;
}
}   // namespace ns_std_vector_capacity_4

// @f4 0x1426b29e0
namespace ns_std_vector_capacity_5 {
struct Buffer
{
    const uint8_t* begin;
    uint8_t unknown008[0x8];
    const uint8_t* end;
};

int64_t std_vector_capacity_5(const Buffer* buffer)
{
    return (buffer->end - buffer->begin) / 49120;
}
}   // namespace ns_std_vector_capacity_5

// @f4 0x1426b2a10
namespace ns_std_vector_capacity_6 {
struct Block {
    char data[0x200];
};
struct Object {
    Block* begin;  // 00
    char pad08[8];
    Block* end;    // 10
};

// Number of 0x200-byte blocks between begin and end.
ptrdiff_t std_vector_capacity_6(Object* object)
{
    return object->end - object->begin;
}
}   // namespace ns_std_vector_capacity_6

// @f4 0x1426b2a20
namespace ns_std_vector_capacity_7 {
// A 816-byte element.
struct Element816 {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
};

// std_vector_capacity_7: std::vector::capacity for 816-byte elements.  src: reasoned name (placeholder kept)
size_t std_vector_capacity_7(const std::vector<Element816>* items)
{
    return items->capacity();
}
}   // namespace ns_std_vector_capacity_7

// @f4 0x1426b2f60
namespace ns_std_vector_end {
struct PointerStruct {
    void* padding;
    void* data;
};

void* std_vector_end(PointerStruct* src, void* dst)
{
    *(void**)dst = src->data;
    return dst;
}
}   // namespace ns_std_vector_end

// @f4 0x1426b2f70
namespace ns_std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_end {
struct PointerStruct {
    void* padding;
    void* data;
};

void* std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_end(PointerStruct* src, void* dst)
{
    *(void**)dst = src->data;
    return dst;
}
}   // namespace ns_std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_end

// @f4 0x1426b2f80
namespace ns_std_vector_end_2 {
struct PointerStruct {
    void* padding;
    void* data;
};

void* std_vector_end_2(PointerStruct* src, void* dst)
{
    *(void**)dst = src->data;
    return dst;
}
}   // namespace ns_std_vector_end_2

// @f4 0x1426b2f90
namespace ns_std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_end {
struct PointerStruct {
    void* padding;
    void* data;
};

void* std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_end(PointerStruct* src, void* dst)
{
    *(void**)dst = src->data;
    return dst;
}
}   // namespace ns_std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_end

// @f4 0x1426b2fa0
namespace ns_std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_end {
struct PointerStruct {
    void* padding;
    void* data;
};

void* std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_end(PointerStruct* src, void* dst)
{
    *(void**)dst = src->data;
    return dst;
}
}   // namespace ns_std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_end

// @f4 0x1426b2fb0
namespace ns_std_vector_end_3 {
struct PointerStruct {
    void* padding;
    void* data;
};

void* std_vector_end_3(PointerStruct* src, void* dst)
{
    *(void**)dst = src->data;
    return dst;
}
}   // namespace ns_std_vector_end_3

// @f4 0x1426b2fc0
namespace ns_std_vector_erase_10 {
struct Entry {
    void* object;
    void (*release)(void*);
};

struct IteratorTag {};

struct Iterator : IteratorTag {
    Entry* position;
    Iterator() : position(0) {}
    Iterator(Entry* start) : position(start) {}
};

struct EntryArray {
    Entry* first;
    Entry* last;
    Iterator std_vector_erase_10(Iterator from, Iterator to);
};

Entry* std_Move_7(Entry* from, Entry* to, Entry* dest, IteratorTag tag);
void std_vector_Destroy_BSModsManager(EntryArray* array, Entry* from, Entry* to);
void std_vector_clear_BSModsManager(EntryArray* array);

// Removes the entries in [from, to) and returns an iterator to the entry now at 'from'.
Iterator EntryArray::std_vector_erase_10(Iterator from, Iterator to)
{
    if (from.position == first && to.position == last) {
        std_vector_clear_BSModsManager(this);
        return from;
    }
    if (from.position != to.position) {
        Entry* newLast = std_Move_7(to.position, last, from.position, from);
        std_vector_Destroy_BSModsManager(this, newLast, last);
        last = newLast;
        return from;
    }
    return from;
}
}   // namespace ns_std_vector_erase_10

// @f4 0x1426b3060
namespace ns_std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_erase {
struct Tag {
};

struct Alloc {
};

struct Iter {
    void* p;
    Iter(void* v) : p(v) {}
};

void std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_MediaImage(void* first, void* last, Alloc* al, Tag t);
void* std_Move_bnet_MediaImage_bnet_MediaImage(void* first, void* last, void* dest, Tag t);

static inline Tag Cat(const Iter& a)
{
    return *(const Tag*)&a;
}

struct Vec {
    void* first;
    void* last;

    Iter std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_erase(Iter from, Iter to);
};

Iter Vec::std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_erase(Iter from, Iter to)
{
    Alloc al;
    if (from.p == first && to.p == last) {
        Tag t = Cat(from);
        std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_MediaImage(first, last, &al, t);
        last = first;
    } else if (from.p != to.p) {
        Tag t1 = Cat(from);
        void* ptr = std_Move_bnet_MediaImage_bnet_MediaImage(to.p, last, from.p, t1);
        Tag t2 = Cat(from);
        std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_MediaImage(ptr, last, &al, t2);
        last = ptr;
    }
    return from;
}
}   // namespace ns_std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_erase

// @f4 0x1426b3120
namespace ns_std_vector_erase_11 {
struct Entry {
    void* object;
    void (*release)(void*);
};

struct IteratorTag {};

struct Iterator : IteratorTag {
    Entry* position;
    Iterator() : position(0) {}
    Iterator(Entry* start) : position(start) {}
};

struct EntryArray {
    Entry* first;
    Entry* last;
    Iterator std_vector_erase_11(Iterator from, Iterator to);
};

Entry* std_Move_bnet_MediaImageFile_bnet_MediaImageFile(Entry* from, Entry* to, Entry* dest, IteratorTag tag);
void std_vector_Destroy_bnet_MediaImageFile_bnet_MediaImageFile(EntryArray* array, Entry* from, Entry* to);
void std_vector_clear_4(EntryArray* array);

// Removes the entries in [from, to) and returns an iterator to the entry now at 'from'.
Iterator EntryArray::std_vector_erase_11(Iterator from, Iterator to)
{
    if (from.position == first && to.position == last) {
        std_vector_clear_4(this);
        return from;
    }
    if (from.position != to.position) {
        Entry* newLast = std_Move_bnet_MediaImageFile_bnet_MediaImageFile(to.position, last, from.position, from);
        std_vector_Destroy_bnet_MediaImageFile_bnet_MediaImageFile(this, newLast, last);
        last = newLast;
        return from;
    }
    return from;
}
}   // namespace ns_std_vector_erase_11

// @f4 0x1426b31c0
namespace ns_std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_erase {
struct _Elem_1426667f0 {
    uint8_t dummy;
};

struct EmptyTag {};

void std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Destroy(void* self, _Elem_1426667f0* first, _Elem_1426667f0* last);
_Elem_1426667f0* std_Move_bnet_MediaLink_bnet_MediaLink(_Elem_1426667f0* first, _Elem_1426667f0* last, _Elem_1426667f0* dest, EmptyTag tag);

struct VecIter {
    _Elem_1426667f0* ptr;
    VecIter(_Elem_1426667f0* p) : ptr(p) {}
};

struct Vec {
    _Elem_1426667f0* first;
    _Elem_1426667f0* last;

    VecIter std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_erase(VecIter f, VecIter l);
};

// src: unknown
VecIter Vec::std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_erase(VecIter f, VecIter l) {
    if (f.ptr == first && l.ptr == last) {
        std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Destroy(this, first, last);
        last = first;
    } else if (f.ptr != l.ptr) {
        EmptyTag tag;
        _Elem_1426667f0* newLast = std_Move_bnet_MediaLink_bnet_MediaLink(l.ptr, last, f.ptr, tag);
        std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Destroy(this, newLast, last);
        last = newLast;
    }
    return f;
}
}   // namespace ns_std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_erase

// @f4 0x1426b3270
namespace ns_std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_erase {
struct Tag {
};

struct Alloc {
};

struct Iter {
    void* p;
    Iter(void* v) : p(v) {}
};

void std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_VCCS_Price(void* first, void* last, Alloc* al, Tag t);
void* std_Move_bnet_VCCS_Price_bnet_VCCS_Price(void* first, void* last, void* dest, Tag t);

static inline Tag Cat(const Iter& a)
{
    return *(const Tag*)&a;
}

struct Vec {
    void* first;
    void* last;

    Iter std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_erase(Iter from, Iter to);
};

Iter Vec::std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_erase(Iter from, Iter to)
{
    Alloc al;
    if (from.p == first && to.p == last) {
        Tag t = Cat(from);
        std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_VCCS_Price(first, last, &al, t);
        last = first;
    } else if (from.p != to.p) {
        Tag t1 = Cat(from);
        void* ptr = std_Move_bnet_VCCS_Price_bnet_VCCS_Price(to.p, last, from.p, t1);
        Tag t2 = Cat(from);
        std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_VCCS_Price(ptr, last, &al, t2);
        last = ptr;
    }
    return from;
}
}   // namespace ns_std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_erase

// @f4 0x1426b3330
namespace ns_std_vector_erase_12 {
extern "C" void std_vector_clear_5(void* vec);

struct NonscalarPtrIteratorTag
{
};

extern "C" void* std_Move_bnet_UgcReleaseNote_bnet_UgcReleaseNote(void* first, void* last, void* dest, NonscalarPtrIteratorTag tag);
extern "C" void bnet_UgcReleaseNote_dtor(void* note);

struct UgcReleaseNote
{
    char bytes[0x330];
};

struct NoteIterator
{
    UgcReleaseNote* ptr;
};

struct NoteVector
{
    UgcReleaseNote* first;
    UgcReleaseNote* last;
    UgcReleaseNote* capacity;

    NoteIterator std_vector_erase_12(NoteIterator first, NoteIterator last); // src: PDB 1.10.155
};

NoteIterator NoteVector::std_vector_erase_12(NoteIterator first, NoteIterator last)
{
    if (first.ptr == this->first && last.ptr == this->last)
        std_vector_clear_5(this);
    else if (first.ptr != last.ptr)
    {
        NonscalarPtrIteratorTag tag;
        UgcReleaseNote* moved = (UgcReleaseNote*)std_Move_bnet_UgcReleaseNote_bnet_UgcReleaseNote(last.ptr, this->last, first.ptr, tag);
        UgcReleaseNote* end = this->last;

        for (UgcReleaseNote* node = moved; node != end; ++node)
        {
            if (node)
                bnet_UgcReleaseNote_dtor(node);
        }

        this->last = moved;
    }

    NoteIterator result;
    result.ptr = first.ptr;
    return result;
}
}   // namespace ns_std_vector_erase_12

// @f4 0x1426b3df0
namespace ns_std_vector_push_back_bnet_VCCS_Price {
// src: PDB 1.10.155

struct Item;
void bnet_VCCS_Price_ctor_bnet_VCCS_Price(Item* dst, const Item* src);

struct Item {
    uint8_t unk00[0x710];
    Item(const Item& o) { bnet_VCCS_Price_ctor_bnet_VCCS_Price(this, &o); }
};

struct bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Vector {
    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
    void _Reserve(size_t _Count);
    void construct(Item* _Ptr, const Item& _Val) {
        void* _Vptr = _Ptr;
        ::new (_Vptr) Item(_Val);
    }
    void push_back(const Item& _Val);
};

void bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Vector::push_back(const Item& _Val)
{
    if (&_Val < _Mylast && _Myfirst <= &_Val) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            _Reserve(1);
        }
        const Item& _Ref = _Myfirst[_Idx];
        construct(_Mylast, _Ref);
    } else {
        if (_Mylast == _Myend) {
            _Reserve(1);
        }
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}
}   // namespace ns_std_vector_push_back_bnet_VCCS_Price

// @f4 0x1426b3ec0
namespace ns_std_vector_push_back_bnet_UgcAuthor {
// src: reasoned. std::vector<bnet::_impl::FixedString<40, true, true, StdAllocator<char> > >::push_back(T&&) as
// VS2012 writes it: when the moved element lives inside the vector itself, its index is kept across the grow.
// The vector's std:: member cannot be instantiated in the unit, so it is written over the vector's three pointers.

// Bethesda.net fixed-capacity string with heap overflow (0x48 bytes); its move constructor is bound by this name.
struct FixedString_1426a90a0
{
    FixedString_1426a90a0(FixedString_1426a90a0&& other);

    char* m_heapFirst;      // 00
    char* m_heapLast;       // 08
    char* m_heapEnd;        // 10
    size_t m_length;        // 18
    char m_local[40];       // 20
};

struct FixedStringVector
{
    FixedString_1426a90a0* m_first;     // 00
    FixedString_1426a90a0* m_last;      // 08
    FixedString_1426a90a0* m_end;       // 10
};

// std::vector<...>::_Reserve(count)
void std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_Reserve_u_int64(FixedStringVector* self, size_t count);

inline void ConstructFixedString(FixedString_1426a90a0* p, FixedString_1426a90a0&& value)
{
    void* where = p;
    ::new (where) FixedString_1426a90a0(static_cast<FixedString_1426a90a0&&>(value));
}

void std_vector_push_back_bnet_UgcAuthor(FixedStringVector* self, FixedString_1426a90a0&& value)
{
    if (&value < self->m_last && self->m_first <= &value)
    {
        size_t index = &value - self->m_first;
        if (self->m_last == self->m_end)
            std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_Reserve_u_int64(self, 1);
        ConstructFixedString(self->m_last, static_cast<FixedString_1426a90a0&&>(self->m_first[index]));
        ++self->m_last;
    }
    else
    {
        if (self->m_last == self->m_end)
            std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_Reserve_u_int64(self, 1);
        ConstructFixedString(self->m_last, static_cast<FixedString_1426a90a0&&>(value));
        ++self->m_last;
    }
}
}   // namespace ns_std_vector_push_back_bnet_UgcAuthor

// @f4 0x1426b3f90
namespace ns_std_vector_push_back_bnet_UgcComment {
// src: PDB 1.10.155

struct Item;
void bnet_UgcComment_ctor_bnet_UgcComment(Item* dst, const Item* src);
void std_vector_Reserve_30(void* self, size_t count);

struct Item {
    uint8_t unk00[0x4a0];
    Item(const Item& o) { bnet_UgcComment_ctor_bnet_UgcComment(this, &o); }
};

struct Vec {
    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;

    void construct(Item* _Ptr, const Item& _Val) {
        void* _Vptr = _Ptr;
        ::new (_Vptr) Item(_Val);
    }
    void push_back(const Item& _Val);
};

void Vec::push_back(const Item& _Val)
{
    if (&_Val < _Mylast && _Myfirst <= &_Val) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            std_vector_Reserve_30(this, 1);
        }
        const Item& _Ref = _Myfirst[_Idx];
        construct(_Mylast, _Ref);
    } else {
        if (_Mylast == _Myend) {
            std_vector_Reserve_30(this, 1);
        }
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}
}   // namespace ns_std_vector_push_back_bnet_UgcComment

// @f4 0x1426b4060
namespace ns_std_vector_push_back_bnet_UgcContent {
// src: PDB 1.10.155

struct Item;
void bnet_UgcContent_ctor_bnet_UgcContent(Item* dst, const Item* src);
void std_vector_Reserve_31(void* self, size_t count);

struct Item {
    uint8_t unk00[0xbfe0];
    Item(const Item& o) { bnet_UgcContent_ctor_bnet_UgcContent(this, &o); }
};

struct Vec {
    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;

    void construct(Item* _Ptr, const Item& _Val) {
        void* _Vptr = _Ptr;
        ::new (_Vptr) Item(_Val);
    }
    void push_back(const Item& _Val);
};

void Vec::push_back(const Item& _Val)
{
    if (&_Val < _Mylast && _Myfirst <= &_Val) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            std_vector_Reserve_31(this, 1);
        }
        const Item& _Ref = _Myfirst[_Idx];
        construct(_Mylast, _Ref);
    } else {
        if (_Mylast == _Myend) {
            std_vector_Reserve_31(this, 1);
        }
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}
}   // namespace ns_std_vector_push_back_bnet_UgcContent

// @f4 0x1426b4140
namespace ns_std_vector_push_back_bnet_UgcNotification {
// A 512-byte record with an out-of-line copy constructor.
struct Record_bnet_UgcNotification_ctor {
    Record_bnet_UgcNotification_ctor(const Record_bnet_UgcNotification_ctor& other);

    char data[0x200];
};

// A growable array of records laid out like the standard library's vector.
class RecordVector {
public:
    void std_vector_Reserve_32(size_t count);   // grows the buffer by at least count elements
    void std_vector_push_back_bnet_UgcNotification(const Record_bnet_UgcNotification_ctor& val);

    static void Construct(Record_bnet_UgcNotification_ctor* ptr, const Record_bnet_UgcNotification_ctor& val)
    {
        ::new ((void*)ptr) Record_bnet_UgcNotification_ctor(val);
    }

    bool Inside(const Record_bnet_UgcNotification_ctor* ptr) const { return ptr < last && first <= ptr; }

    Record_bnet_UgcNotification_ctor* first;
    Record_bnet_UgcNotification_ctor* last;
    Record_bnet_UgcNotification_ctor* end;
};

// Appends a copy of val, which may itself be an element of this array.
void RecordVector::std_vector_push_back_bnet_UgcNotification(const Record_bnet_UgcNotification_ctor& val)
{
    if (Inside(&val)) {
        size_t idx = &val - first;
        if (last == end)
            std_vector_Reserve_32(1);
        Construct(last, first[idx]);
        ++last;
    } else {
        if (last == end)
            std_vector_Reserve_32(1);
        Construct(last, val);
        ++last;
    }
}
}   // namespace ns_std_vector_push_back_bnet_UgcNotification

// @f4 0x1426b41f0
namespace ns_std_vector_push_back_bnet_UgcReleaseNote {
// src: PDB 1.10.155

struct Item;
void bnet_UgcReleaseNote_ctor(Item* dst, const Item* src);
void std_vector_Reserve_33(void* self, size_t count);

struct Item {
    uint8_t unk00[0x330];
    Item(const Item& o) { bnet_UgcReleaseNote_ctor(this, &o); }
};

struct Vec {
    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;

    void construct(Item* _Ptr, const Item& _Val) {
        void* _Vptr = _Ptr;
        ::new (_Vptr) Item(_Val);
    }
    void push_back(const Item& _Val);
};

void Vec::push_back(const Item& _Val)
{
    if (&_Val < _Mylast && _Myfirst <= &_Val) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            std_vector_Reserve_33(this, 1);
        }
        const Item& _Ref = _Myfirst[_Idx];
        construct(_Mylast, _Ref);
    } else {
        if (_Mylast == _Myend) {
            std_vector_Reserve_33(this, 1);
        }
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}
}   // namespace ns_std_vector_push_back_bnet_UgcReleaseNote

// @f4 0x1426b4730
namespace ns_std_vector_reserve_46 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x710];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_Reallocate_23(Vector* vector, size_t count);

// Reserves room for count 0x710-byte elements.
void std_vector_reserve_34(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x243F6F0243F6F0) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_23(vector, count);
    }
}
}   // namespace ns_std_vector_reserve_46

// @f4 0x1426b4790
namespace ns_std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_reserve {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x48];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_Reallocate_24(Vector* vector, size_t count);

// Reserves room for count 0x48-byte elements.
void std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_reserve(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x38E38E38E38E38E) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_24(vector, count);
    }
}
}   // namespace ns_std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_reserve

// @f4 0x1426b47f0
namespace ns_std_vector_reserve_47 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x4a0];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_Reallocate_25(Vector* vector, size_t count);

// Reserves room for count 0x4a0-byte elements.
void std_vector_reserve_35(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x3759F22983759F) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_25(vector, count);
    }
}
}   // namespace ns_std_vector_reserve_47

// @f4 0x1426b4850
namespace ns_std_vector_reserve_48 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0xbfe0];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_Reallocate_26(Vector* vector, size_t count);

// Reserves room for count 0xbfe0-byte elements.
void std_vector_reserve_36(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x1558E42606566) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_26(vector, count);
    }
}
}   // namespace ns_std_vector_reserve_48

// @f4 0x1426b48b0
namespace ns_std_vector_reserve_49 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x200];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_Reallocate_27(Vector* vector, size_t count);

// Reserves room for count 512-byte elements.
void std_vector_reserve_37(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x7FFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_27(vector, count);
    }
}
}   // namespace ns_std_vector_reserve_49

// @f4 0x1426b48f0
namespace ns_std_vector_reserve_50 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x330];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_Reallocate_28(Vector* vector, size_t count);

// Reserves room for count 0x330-byte elements.
void std_vector_reserve_38(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x50505050505050) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_28(vector, count);
    }
}
}   // namespace ns_std_vector_reserve_50

// @f4 0x1426b57b0
namespace ns_crypt_argchk {
extern char string_3076[];

// Prints the message (format at 0x14306e800) to stderr.
void crypt_argchk_2(const char* file, const char* text, int line)
{
    fprintf(stderr, string_3076, file, line, text);
}
}   // namespace ns_crypt_argchk

// @f4 0x1426b5ff0
namespace ns_std_Search_wchar_t_wchar_t_int64_int64 {
// Finds the first occurrence of [first2, last2) in [first1, last1).
const uint16_t* std_Search_wchar_t_wchar_t_int64_int64(const uint16_t* first1, const uint16_t* last1, const uint16_t* first2, const uint16_t* last2) {
    ptrdiff_t count1 = last1 - first1;
    ptrdiff_t count2 = last2 - first2;
    for (; count2 <= count1; ++first1, --count1) {
        const uint16_t* mid1 = first1;
        for (const uint16_t* mid2 = first2;; ++mid1, ++mid2) {
            if (mid2 == last2) {
                return first1;
            }
            if (!(*mid1 == *mid2)) {
                break;
            }
        }
    }
    return last1;
}
}   // namespace ns_std_Search_wchar_t_wchar_t_int64_int64

// @f4 0x1426b6100
namespace ns_std_search_char_wchar_t {
// Finds the first occurrence of the wide sequence [first2, last2) in the narrow sequence [first1, last1).
const char* std_search_char_wchar_t(const char* first1, const char* last1, const wchar_t* first2, const wchar_t* last2)
{
    ptrdiff_t count1 = last1 - first1;
    for (; (last2 - first2) <= count1; ++first1, --count1)
    {
        const char* mid1 = first1;
        const wchar_t* mid2 = first2;
        for (;; ++mid1, ++mid2)
        {
            if (mid2 == last2)
                return first1;
            if (!(*mid1 == *mid2))
                break;
        }
    }
    return last1;
}
}   // namespace ns_std_search_char_wchar_t

// @f4 0x1426b6180
namespace ns_std_search_wchar_t_wchar_t {
// Finds the first occurrence of the wide sequence [sfirst, slast) inside [first, last).
// Returns a pointer to the match, or last when the sequence does not occur.
wchar_t* std_search_wchar_t_wchar_t(wchar_t* first, wchar_t* last, const wchar_t* sfirst, const wchar_t* slast)
{
    ptrdiff_t count1 = last - first;
    ptrdiff_t count2 = slast - sfirst;
    while (count2 <= count1) {
        wchar_t* mid1 = first;
        const wchar_t* mid2 = sfirst;
        for (;;) {
            if (mid2 == slast) {
                return first;
            }
            if (*mid1 != *mid2) {
                break;
            }
            ++mid1;
            ++mid2;
        }
        --count1;
        ++first;
    }
    return last;
}
}   // namespace ns_std_search_wchar_t_wchar_t

// @f4 0x1426b6560
namespace ns_std_atomic_fetch_add_atomic_uint_u_int {
// src: REASONED adds to the shared 32-bit value atomically and returns its previous value.
long AtomicAddReturningOldValue(volatile long* value, long delta) {
    return _InterlockedExchangeAdd(value, delta);
}
}   // namespace ns_std_atomic_fetch_add_atomic_uint_u_int

// @f4 0x1426b6570
namespace ns_std_atomic_fetch_add_explicit_atomic_uint_u_int_memory_order {
extern uint8_t lambda_1472f570_operator_call_helper[];

uint32_t std_atomic_fetch_add_explicit_atomic_uint_u_int_memory_order(long* value, uint32_t delta, uint32_t mode)
{
    uint32_t result;
    switch (static_cast<int32_t>(mode)) {
    case 0:
        result = _InterlockedExchangeAdd(value, (long)delta);
        break;
    case 1:
        result = _InterlockedExchangeAdd(value, (long)delta);
        break;
    case 2:
        result = _InterlockedExchangeAdd(value, (long)delta);
        break;
    case 3:
        result = _InterlockedExchangeAdd(value, (long)delta);
        break;
    case 4:
        result = _InterlockedExchangeAdd(value, (long)delta);
        break;
    case 5:
        result = _InterlockedExchangeAdd(value, (long)delta);
        break;
    default:
        result = 0;
        break;
    }
    return result;
}
}   // namespace ns_std_atomic_fetch_add_explicit_atomic_uint_u_int_memory_order

// @f4 0x1426b65c0
namespace ns_std_atomic_load {
// Reads the value atomically.
long std_atomic_load(volatile long* value)
{
    return _InterlockedOr(value, 0);
}
}   // namespace ns_std_atomic_load

// @f4 0x1426b65d0
namespace ns_std_atomic_load_explicit {
// std_atomic_load_explicit: atomic load helper.
__forceinline static long std_atomic_load_explicit(std::atomic<long>* p, std::memory_order o){ return p->load(o); }
__forceinline static long lb(std::atomic<long>* p, std::memory_order o){ return p->load(o); }
__forceinline static long lc(std::atomic<long>* p, std::memory_order o){ return p->load(o); }

long caller(long* ptr, std::memory_order mode)
{
    std::atomic<long>* ap = (std::atomic<long>*)ptr;
    switch (mode)
    {
    case 0:  return std_atomic_load_explicit(ap, mode);
    case 1:
    case 2:  return lb(ap, mode);
    case 5:  return lc(ap, mode);
    default: return 0;
    }
}
}   // namespace ns_std_atomic_load_explicit

// @f4 0x1426b9230
namespace ns_std_vector_char_bnet_impl_StdAllocator_char_push_back_2 {
extern "C" void std_vector_char_bnet_impl_StdAllocator_char_Reserve_BSModsManager(void* self, uint32_t count);

struct Buffer_14261eb30 {
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacity;
};

extern "C" void std_vector_char_bnet_impl_StdAllocator_char_push_back_2(Buffer_14261eb30* self, uint8_t* pos)
{
    uint8_t* end = self->end;
    if (pos < end && self->begin <= pos) {
        uint64_t offset = (uint64_t)(pos - self->begin);
        if (end == self->capacity) {
            std_vector_char_bnet_impl_StdAllocator_char_Reserve_BSModsManager(self, 1);
        }
        uint8_t* write = self->end;
        if (write == nullptr) {
            goto tail;
        }
        *write = *(self->begin + offset);
        ++self->end;
        return;
    }
    if (end == self->capacity) {
        std_vector_char_bnet_impl_StdAllocator_char_Reserve_BSModsManager(self, 1);
    }
    uint8_t* write = self->end;
    if (write == nullptr) {
        goto tail;
    }
    *write = *pos;
tail:
    ++self->end;
}
}   // namespace ns_std_vector_char_bnet_impl_StdAllocator_char_push_back_2

// @f4 0x1426c85b0
namespace ns_IsSpaceOrBracket {
// True for white space or a square bracket.
bool IsSpaceOrBracket(char c)
{
    return isspace(c) || c == '[' || c == ']';
}
}   // namespace ns_IsSpaceOrBracket

// @f4 0x1426c85e0
namespace ns_IsSpaceOrQuote {
// True for white space, a backslash or a double quote.
bool IsSpaceOrQuote(char c)
{
    return isspace(c) || c == '\\' || c == '"';
}
}   // namespace ns_IsSpaceOrQuote

// @f4 0x1426c8610
namespace ns_IsSpaceOrComma {
// True for white space or a comma.
bool IsSpaceOrComma(char c)
{
    return isspace(c) || c == ',';
}
}   // namespace ns_IsSpaceOrComma

// @f4 0x1426c8640
namespace ns_IsSpaceOrEscapedQuote {
// True for white space, a backslash or a double quote.
bool IsSpaceOrEscapedQuote(char c)
{
    return isspace(c) || c == '\\' || c == '"';
}
}   // namespace ns_IsSpaceOrEscapedQuote

// @f4 0x1426cc320
namespace ns_std_vector_int_bnet_impl_StdAllocator_int_back {
struct WordRange
{
    uint32_t* begin;
    uint32_t* end;

    uint32_t* std_vector_int_bnet_impl_StdAllocator_int_back() const;
};

uint32_t* WordRange::std_vector_int_bnet_impl_StdAllocator_int_back() const
{
    return end - 1;
}
}   // namespace ns_std_vector_int_bnet_impl_StdAllocator_int_back

// @f4 0x1426cc3e0
namespace ns_std_Wrap_alloc_bnet_impl_StdAllocator_int_construct {
// Clears the output value when one is given.
void std_Wrap_alloc_bnet_impl_StdAllocator_int_construct(void* object, uint32_t* result)
{
    if (result) {
        *result = 0;
    }
}
}   // namespace ns_std_Wrap_alloc_bnet_impl_StdAllocator_int_construct

// @f4 0x1426cc3f0
namespace ns_std_vector_int_bnet_impl_StdAllocator_int_data {
// Returns the record's leading word.
void* std_vector_int_bnet_impl_StdAllocator_int_data(void** record)
{
    return *record;
}
}   // namespace ns_std_vector_int_bnet_impl_StdAllocator_int_data

// @f4 0x1426cc4a0
namespace ns_std_vector_int_bnet_impl_StdAllocator_int_emplace_back {
struct Vector {
    uint32_t* first;
    uint32_t* last;
    uint32_t* end;
};
void std_vector_int_bnet_impl_StdAllocator_int_Reserve_u_int64(Vector* vector, size_t count);

// Appends a zero, growing the vector by one when it is full.
void std_vector_int_bnet_impl_StdAllocator_int_emplace_back(Vector* vector)
{
    if (vector->last == vector->end) {
        std_vector_int_bnet_impl_StdAllocator_int_Reserve_u_int64(vector, 1);
    }
    uint32_t* slot = vector->last;
    if (slot) {
        *slot = 0;
    }
    ++vector->last;
}
}   // namespace ns_std_vector_int_bnet_impl_StdAllocator_int_emplace_back

// @f4 0x1426cd230
namespace ns_base64_decode_bhvr {
// The value of one base64 digit. Both alphabets are accepted: '+' and '/' of the standard one and '-' and '_' of the
// URL-safe one. A character outside them clears *valid and comes back unchanged.
static inline unsigned char DecodeDigit(unsigned char digit, int* valid)
{
    if (digit >= 'A' && digit <= 'Z')
        digit = digit - 'A';
    else if (digit >= 'a' && digit <= 'z')
        digit = digit - 'a' + 26;
    else if (digit >= '0' && digit <= '9')
        digit = digit - '0' + 52;
    else if (digit == '+' || digit == '-')
        digit = 62;
    else if (digit == '/' || digit == '_')
        digit = 63;
    else
        *valid = 0;
    return digit;
}

// src: PDB 1.10.155 (function name)
// Decodes length base64 characters from text into out and returns the number of bytes written; with no output
// buffer, returns the size the decoded data needs. A newline may stand before any group of four digits (the text is
// broken into lines of 76). *valid is cleared when a character is not a base64 digit.
extern "C" size_t base64_decode_bhvr(const char* text, unsigned char* out, size_t length, int* valid)
{
    *valid = 1;
    if (text[length - 1] == '=')
    {
        --length;
        if (text[length - 1] == '=')
            --length;
    }

    size_t groups = length / 4;
    size_t tail = length % 4;

    if (out == NULL)
    {
        if (length >= 77 && text[76] == '\n')
            length -= length / 77;
        size_t lastGroup = length % 4;
        size_t size = length / 4 * 3;
        if (lastGroup == 2)
            size += 1;
        else if (lastGroup == 3)
            size += 2;
        return size;
    }

    size_t written = 0;
    size_t read;
    for (read = 0; read < groups * 4; read += 4)
    {
        if (text[read] == '\n')
            ++read;
        out[written] = (DecodeDigit(text[read], valid) << 2) | ((DecodeDigit(text[read + 1], valid) >> 4) & 3);
        out[written + 1] = (DecodeDigit(text[read + 1], valid) << 4) | (DecodeDigit(text[read + 2], valid) >> 2);
        out[written + 2] = (DecodeDigit(text[read + 2], valid) << 6) | DecodeDigit(text[read + 3], valid);
        written += 3;
    }

    if (tail == 2)
    {
        out[written++] = (DecodeDigit(text[read], valid) << 2) | ((DecodeDigit(text[read + 1], valid) >> 4) & 3);
        return written;
    }
    if (tail == 3)
    {
        out[written++] = (DecodeDigit(text[read], valid) << 2) | ((DecodeDigit(text[read + 1], valid) >> 4) & 3);
        out[written++] = (DecodeDigit(text[read + 1], valid) << 4) | (DecodeDigit(text[read + 2], valid) >> 2);
        return written;
    }
    return written;
}
}   // namespace ns_base64_decode_bhvr

// @f4 0x1426cd6e0
namespace ns_base64_encode_bhvr {
// src: table of Base64 encoding characters
extern "C" const char str_ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmn[64];

// src: reasoned from the Base64 encoding and adjacent base64_decode_bhvr
extern "C" size_t base64_encode_bhvr(const unsigned char* input, char* output, size_t inputSize, int wrapLines)
{
    // Each 76-character line encodes 57 input bytes.
    const size_t groups = inputSize / 3;
    const size_t fullBytes = groups * 3;
    const size_t remaining = inputSize - fullBytes;
    size_t lineBreaks = 0;

    if (output == NULL) {
        size_t outputSize = groups * 4;
        if (remaining != 0) {
            outputSize += 4;
        }
        const size_t lineBreakCount = wrapLines ? inputSize / 57 : 0;
        if (wrapLines) {
            return outputSize + lineBreakCount;
        }
        return outputSize;
    }

    size_t inputOffset = 0;
    size_t outputSize = 0;
    for (; inputOffset < fullBytes; inputOffset += 3, outputSize += 4) {
        output[outputSize] = str_ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmn[input[inputOffset] >> 2];
        output[outputSize + 1] =
            str_ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmn[((input[inputOffset] & 3) << 4) | (static_cast<size_t>(input[inputOffset + 1]) >> 4)];
        output[outputSize + 2] =
            str_ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmn[((input[inputOffset + 1] & 15) << 2) | (input[inputOffset + 2] >> 6)];
        output[outputSize + 3] = str_ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmn[input[inputOffset + 2] & 63];

        if ((outputSize + 4 - lineBreaks) % 76 == 0 && wrapLines) {
            output[outputSize + 4] = '\n';
            ++outputSize;
            ++lineBreaks;
        }
    }

    if (remaining == 1) {
        output[outputSize] = str_ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmn[input[inputOffset] >> 2];
        output[outputSize + 1] = str_ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmn[(input[inputOffset] & 3) << 4];
        output[outputSize + 2] = '=';
        output[outputSize + 3] = '=';
        return outputSize + 4;
    }
    if (remaining == 2) {
        output[outputSize] = str_ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmn[input[inputOffset] >> 2];
        output[outputSize + 1] =
            str_ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmn[((input[inputOffset] & 3) << 4) | (static_cast<size_t>(input[inputOffset + 1]) >> 4)];
        output[outputSize + 2] = str_ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmn[(input[inputOffset + 1] & 15) << 2];
        output[outputSize + 3] = '=';
        return outputSize + 4;
    }
    return outputSize;
}
}   // namespace ns_base64_encode_bhvr

// @f4 0x1426cdcf0
namespace ns_hash_is_valid {
struct Slot {
    void* handler;
    char pad08[0x78];
};
extern Slot hash_descriptor_2[32];

// 0 when slot index (0-31) of the table at 0x1466a3c30 has a handler, otherwise 11.
uint32_t hash_is_valid_2(int32_t index)
{
    if (static_cast<uint32_t>(index) <= 31 && hash_descriptor_2[index].handler) {
        return 0;
    }
    return 11;
}
}   // namespace ns_hash_is_valid

// @f4 0x1426cdd20
namespace ns_hmac_init {
void crypt_argchk_2(const char* expression, const char* file, uint32_t line);
int hash_is_valid_2(int hash);
int hash_memory_2(int hash, const uint8_t* in, uint32_t inlen, uint8_t* out, uint32_t* outlen);
extern "C" void zeromem(void* out, size_t outlen);

extern "C" __declspec(dllimport) void* malloc(size_t size);
extern "C" __declspec(dllimport) void free(void* ptr);

// src: LibTomCrypt src/mac/hmac/hmac_init.c (string in function)
struct hmac_state
{
    uint8_t md[0x110];
    int hash;
    uint8_t hashStatePadding[0x114];
    uint8_t* key;
};

// src: LibTomCrypt hash_descriptor table layout
struct ltc_hash_descriptor
{
    const char* name;
    uint8_t id;
    uint8_t pad09[3];
    uint32_t hashsize;
    uint32_t blocksize;
    uint8_t oidAndReserved[0x44];
    int (*init)(hmac_state* md);
    int (*process)(hmac_state* md, const uint8_t* in, uint32_t inlen);
    int (*done)(hmac_state* md, uint8_t* out);
    int (*test)(void);
    int (*hmac_block)(const uint8_t* key, uint32_t keylen, const uint8_t* in, uint32_t inlen,
                      uint8_t* out, uint32_t* outlen);
};

extern "C" ltc_hash_descriptor hash_descriptor_2[];

// src: LibTomCrypt src/mac/hmac/hmac_init.c
extern "C" int hmac_init(hmac_state* hmac, int hash, const uint8_t* key, uint32_t keylen)
{
    if (!hmac)
        crypt_argchk_2("hmac != NULL", "src\\mac\\hmac\\hmac_init.c", 37);
    if (!key)
        crypt_argchk_2("key != NULL", "src\\mac\\hmac\\hmac_init.c", 38);

    int err = hash_is_valid_2(hash);
    if (err != 0)
        return err;

    hmac->hash = hash;
    uint32_t hashsize = hash_descriptor_2[hash].hashsize;
    if (keylen == 0)
        return 3;

    uint32_t blocksize = hash_descriptor_2[hash].blocksize;
    uint8_t* buf = (uint8_t*)malloc(blocksize);
    if (!buf)
        return 13;

    hmac->key = (uint8_t*)malloc(blocksize);
    if (!hmac->key)
    {
        free(buf);
        return 13;
    }

    if (keylen > hash_descriptor_2[hash].blocksize)
    {
        uint32_t z = hash_descriptor_2[hash].blocksize;
        err = hash_memory_2(hash, key, keylen, hmac->key, &z);
        if (err != 0)
            goto LBL_ERR;
        if (hashsize < hash_descriptor_2[hash].blocksize)
        {
            uint32_t zeroCount = hash_descriptor_2[hash].blocksize - hashsize;
            zeromem(hmac->key + hashsize, zeroCount);
        }
    }
    else
    {
        memcpy(hmac->key, key, keylen);
        if (keylen < hash_descriptor_2[hash].blocksize)
        {
            uint32_t zeroCount = hash_descriptor_2[hash].blocksize - keylen;
            zeromem(hmac->key + keylen, zeroCount);
        }
    }

    for (uint32_t i = 0; i < hash_descriptor_2[hash].blocksize; ++i)
        buf[i] = hmac->key[i] ^ 0x36;

    err = hash_descriptor_2[hash].init(hmac);
    if (err != 0)
        goto LBL_ERR;

    err = hash_descriptor_2[hash].process(hmac, buf, hash_descriptor_2[hash].blocksize);
    if (err == 0)
        goto done;

LBL_ERR:
    free(hmac->key);
done:
    free(buf);
    return err;
}
}   // namespace ns_hmac_init

// @f4 0x1426cdf00
namespace ns_hmac_process {
// src: LibTomCrypt (hmac_process.c)
struct hash_state
{
    uint8_t data[0x110];
};

struct hmac_state
{
    hash_state md;   // 0x000
    int                  hash; // 0x110
};

// The part of a hash descriptor from its process function on; descriptors are 0x80 bytes each.
struct hash_descriptor_tail
{
    int (*process)(hash_state* md, const unsigned char* in, unsigned long inlen);
    void* rest[15];
};

extern hash_descriptor_tail hmac_process_data[];

void crypt_argchk_2(const char* expression, const char* file, int line); // crypt_argchk
int  hash_is_valid_2(int index);                                          // hash_is_valid

// hmac_process: feeds data to the HMAC's hash.
int hmac_process_2(hmac_state* hmac, const unsigned char* in, unsigned long inlen)
{
    int err;
    if (!(hmac != NULL))
    {
        crypt_argchk_2("hmac != NULL", "src\\mac\\hmac\\hmac_process.c", 30);
    }
    if (!(in != NULL))
    {
        crypt_argchk_2("in != NULL", "src\\mac\\hmac\\hmac_process.c", 31);
    }
    if ((err = hash_is_valid_2(hmac->hash)) != 0)
    {
        return err;
    }
    return hmac_process_data[hmac->hash].process(&hmac->md, in, inlen);
}
}   // namespace ns_hmac_process

// @f4 0x1426cdf90
namespace ns_hmac_done {
// Return codes of the hash helpers.
enum { CRYPT_OK = 0, CRYPT_MEM = 13 };

struct hash_state;
struct hash_descriptor;

// One entry per hash algorithm; the table itself is hash_descriptor_2.
struct hash_descriptor {
    const char *name;                                                            // +0x00
    unsigned long hashsize;                                                      // +0x08
    unsigned long macsize;                                                       // +0x0c
    unsigned long blocksize;                                                     // +0x10
    unsigned long statesize;                                                     // +0x14
    unsigned char reserved[0x40];                                                // +0x18
    int (*init)(hash_state *md);                                                 // +0x58
    int (*process)(hash_state *md, const unsigned char *in, unsigned long len);   // +0x60
    int (*done)(hash_state *md, unsigned char *out);                             // +0x68
    unsigned char tail[0x10];                                                    // +0x70
};

// Opaque hash state; the biggest algorithm needs 0x110 bytes.
struct hash_state {
    unsigned char opaque[0x110];
};

// The HMAC object; hmac_init fills it.
struct hmac_state {
    hash_state md;              // +0x000
    int hash;                   // +0x110
    hash_state hashinner;       // +0x118
    unsigned char *key;         // +0x228
};

extern "C" {
extern hash_descriptor hash_descriptor_2[];
extern const char string_2870[];   // "out != NULL"
extern const char string_3120[];   // "hmac != NULL"
extern const char string_3121[];   // name of the file the assertions live in

void crypt_argchk_2(const char *msg, const char *file, int line);   // crypt_argchk
int hash_is_valid_2(int hash);                                       // hash_is_valid
}

// src: PDB 1.10.155
int hmac_done(hmac_state *hmac, unsigned char *out, unsigned long *outlen)
{
    unsigned char *buf;
    unsigned char *hmacbuf;
    unsigned long macsize;
    unsigned long x;
    int hash;
    int err;

    if (hmac == NULL)
        crypt_argchk_2(string_3120, string_3121, 35);
    if (out == NULL)
        crypt_argchk_2(string_2870, string_3121, 36);

    hash = hmac->hash;
    if ((err = hash_is_valid_2(hash)) != CRYPT_OK)
        return err;

    macsize = hash_descriptor_2[hash].macsize;
    buf = (unsigned char *)malloc(hash_descriptor_2[hash].blocksize);
    hmacbuf = (unsigned char *)malloc(macsize);
    if (buf == NULL || hmacbuf == NULL) {
        if (buf != NULL)
            free(buf);
        if (hmacbuf != NULL)
            free(hmacbuf);
        return CRYPT_MEM;
    }

    if ((err = hash_descriptor_2[hash].done(&hmac->md, hmacbuf)) != CRYPT_OK)
        goto cleanup;

    for (x = 0; x < hash_descriptor_2[hash].blocksize; x++)
        buf[x] = hmac->key[x] ^ 0x5C;

    if ((err = hash_descriptor_2[hash].init(&hmac->md)) != CRYPT_OK)
        goto cleanup;
    if ((err = hash_descriptor_2[hash].process(&hmac->md, buf,
                                          hash_descriptor_2[hash].blocksize)) != CRYPT_OK)
        goto cleanup;
    if ((err = hash_descriptor_2[hash].process(&hmac->md, hmacbuf, macsize)) != CRYPT_OK)
        goto cleanup;
    if ((err = hash_descriptor_2[hash].done(&hmac->md, buf)) != CRYPT_OK)
        goto cleanup;

    x = 0;
    while (x < macsize) {
        if (x >= *outlen)
            break;
        out[x] = buf[x];
        x++;
    }
    *outlen = x;
    err = CRYPT_OK;

cleanup:
    free(hmac->key);
    free(hmacbuf);
    free(buf);
    return err;
}
}   // namespace ns_hmac_done

// @f4 0x1426ce7f0
namespace ns_std_Destroy_range_29 {
typedef uint8_t SlotStorage730[0x730];
extern void bnet_EntitlementsType_BaseMapping_dtor(SlotStorage730*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride730(SlotStorage730* begin, SlotStorage730* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            bnet_EntitlementsType_BaseMapping_dtor(begin);
        }
    }
}
}   // namespace ns_std_Destroy_range_29

// @f4 0x1426ce830
namespace ns_std_Destroy_range_30 {
typedef uint8_t SlotStorage730[0x730];
extern void bnet_EntitlementsType_BaseMapping_dtor(SlotStorage730*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride730(SlotStorage730* begin, SlotStorage730* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            bnet_EntitlementsType_BaseMapping_dtor(begin);
        }
    }
}
}   // namespace ns_std_Destroy_range_30

// @f4 0x1426ce880
namespace ns_std_Alloc_construct_Fn_33 {
struct Tag {};

void bnet_EntitlementsType_BaseMapping_ctor_void(void*);

void std_Alloc_construct_Fn_33(void* apArg1, void* apArg2, void* apArg3, Tag)
{
    if (apArg3 != 0)
    {
        bnet_EntitlementsType_BaseMapping_ctor_void(apArg3);
    }
}
}   // namespace ns_std_Alloc_construct_Fn_33

// @f4 0x1426ce8b0
namespace ns_std_Alloc_construct_Fn_34 {
// std::allocator-style construct: copy-constructs a bnet value in place.
void bnet_EntitlementsType_BaseMapping_ctor_bnet_EntitlementsType_BaseMapping(void* self, const void* other); // copy-constructs the first 0x728 bytes (base part)

struct Value
{
    char base[0x728];
    void* tail;
    Value(const Value& other)
    {
        bnet_EntitlementsType_BaseMapping_ctor_bnet_EntitlementsType_BaseMapping(this, &other);
        tail = other.tail;
    }
};

struct Allocator
{
    void std_Alloc_construct_Fn_34(void* where, Value* p, const Value& value);
};

void Allocator::std_Alloc_construct_Fn_34(void* where, Value* p, const Value& value)
{
    ::new ((void*)p) Value(value);
}
}   // namespace ns_std_Alloc_construct_Fn_34

// @f4 0x1426ce910
namespace ns_std_vector_Umove_21 {
struct Tag
{
};
void std_Uninit_move_36(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_19(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_36(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace ns_std_vector_Umove_21

// @f4 0x1426ce950
namespace ns_std_Uninit_move_40 {
// src: reasoned from the record constructor and the following pointer
struct Record;
void bnet_EntitlementsType_BaseMapping_dtor(Record* record);

struct Record {
    std::aligned_storage<0x728, 8>::type storage;
    Record(Record&);
    ~Record() { bnet_EntitlementsType_BaseMapping_dtor(this); }
};

// src: PDB 1.10.155
namespace bnet {
namespace Entitlements {
class Mapping {
public:
    Record record;
    void* extra;
};
}
namespace _impl {
template <class T> class StdAllocator;
}
}

namespace std {
template <class T> struct _Wrap_alloc;
struct _Nonscalar_ptr_iterator_tag {};
}

using bnet::Entitlements::Mapping;

// src: PDB 1.10.155
namespace std {
template <class Input, class Output, class Allocator, class T>
Output _Uninit_move(Input, Input, Output, _Wrap_alloc<Allocator>&, T*, _Nonscalar_ptr_iterator_tag);

template <>
Mapping* _Uninit_move(Mapping* first, Mapping* last, Mapping* dest,
    std::_Wrap_alloc<bnet::_impl::StdAllocator<Mapping> >&, Mapping*,
    std::_Nonscalar_ptr_iterator_tag) {
    Mapping* next = dest;
    try {
        for (; first != last; ++dest, ++first) {
            ::new (dest) Mapping(*first);
        }
    } catch (...) {
        for (; next != dest; ++next) {
            if (next) {
                next->~Mapping();
            }
        }
        throw;
    }
    return dest;
}
}
}   // namespace ns_std_Uninit_move_40

// @f4 0x1426ce9c0
namespace ns_std_Uninitialized_move_37 {
// std_Uninitialized_move_31: passes its four arguments on to std_Uninit_move_36 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_36(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_31(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag tag;
    std_Uninit_move_36(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_37

// @f4 0x1426cea10
namespace ns_std_Wrap_alloc_construct_bnet_Entitlements_Mapping_bnet_Entitlements_Mapping {
// std::allocator-style construct: copy-constructs a bnet value in place.
void bnet_EntitlementsType_BaseMapping_ctor_bnet_EntitlementsType_BaseMapping(void* self, const void* other); // copy-constructs the first 0x728 bytes (base part)

struct Value
{
    char base[0x728];
    void* tail;
    Value(const Value& other)
    {
        bnet_EntitlementsType_BaseMapping_ctor_bnet_EntitlementsType_BaseMapping(this, &other);
        tail = other.tail;
    }
};

struct Allocator
{
    void std_Wrap_alloc_construct_bnet_Entitlements_Mapping_bnet_Entitlements_Mapping(Value* p, const Value& value);
};

void Allocator::std_Wrap_alloc_construct_bnet_Entitlements_Mapping_bnet_Entitlements_Mapping(Value* p, const Value& value)
{
    ::new ((void*)p) Value(value);
}
}   // namespace ns_std_Wrap_alloc_construct_bnet_Entitlements_Mapping_bnet_Entitlements_Mapping

// @f4 0x1426cea60
namespace ns_std_allocator_traits_construct_32 {
// std::allocator-style construct: copy-constructs a bnet value in place.
void bnet_EntitlementsType_BaseMapping_ctor_bnet_EntitlementsType_BaseMapping(void* self, const void* other); // copy-constructs the first 0x728 bytes (base part)

struct Value
{
    char base[0x728];
    void* tail;
    Value(const Value& other)
    {
        bnet_EntitlementsType_BaseMapping_ctor_bnet_EntitlementsType_BaseMapping(this, &other);
        tail = other.tail;
    }
};

struct Allocator
{
    void std_allocator_traits_construct_32(Value* p, const Value& value);
};

void Allocator::std_allocator_traits_construct_32(Value* p, const Value& value)
{
    ::new ((void*)p) Value(value);
}
}   // namespace ns_std_allocator_traits_construct_32

// @f4 0x1426cf470
namespace ns_std_vector_dtor_24 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct Elem {
    uint64_t raw[0x730 / 8];
};

struct Vec {
    Elem* first;
    Elem* last;
    Elem* end;

    void std_vector_dtor_24();
};

void bnet_EntitlementsType_BaseMapping_dtor(Elem* p);

// src: reasoned name (destroy and free element range)
void Vec::std_vector_dtor_24() {
    Elem* p = first;
    if (p) {
        for (Elem* q = last; p != q; ++p) {
            if (p) {
                bnet_EntitlementsType_BaseMapping_dtor(p);
            }
        }
        bnet_impl_detail_ToValue_ctor_helper(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace ns_std_vector_dtor_24

// @f4 0x1426cfc60
namespace ns_std_vector_Destroy_bnet_Entitlements_Mapping_bnet_Entitlements_Mapping {
struct Element {
    char data[0x730];
};
void bnet_EntitlementsType_BaseMapping_dtor(Element* element);

// Destroys the element (when there is one).
inline void Destroy(Element* element)
{
    if (element) {
        bnet_EntitlementsType_BaseMapping_dtor(element);
    }
}

// Destroys the elements of [first, last).
void std_vector_Destroy_bnet_Entitlements_Mapping_bnet_Entitlements_Mapping(void* allocator, Element* first, Element* last)
{
    for (; first != last; ++first) {
        Destroy(first);
    }
}
}   // namespace ns_std_vector_Destroy_bnet_Entitlements_Mapping_bnet_Entitlements_Mapping

// @f4 0x1426cfcb0
namespace ns_std_vector_Grow_to_24 {
size_t std_vector_Grow_to_24(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 1840);
    const size_t maxSize = 0x239e0d5b450239ULL;
    if (maxSize - cap / 2 < cap) {
        cap = 0;
    } else {
        cap += cap / 2;
    }
    if (cap < count) {
        cap = count;
    }
    return cap;
}
}   // namespace ns_std_vector_Grow_to_24

// @f4 0x1426cfd10
namespace ns_std_vector_Inside_bnet_Entitlements_Mapping {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_Inside_bnet_Entitlements_Mapping(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace ns_std_vector_Inside_bnet_Entitlements_Mapping

// @f4 0x1426cfd30
namespace ns_std_vector_Orphan_range_bnet_Entitlements_Mapping_bnet_Entitlements_Mapping {
// Does nothing (an empty override or callback).
void std_vector_Orphan_range_bnet_Entitlements_Mapping_bnet_Entitlements_Mapping()
{
}
}   // namespace ns_std_vector_Orphan_range_bnet_Entitlements_Mapping_bnet_Entitlements_Mapping

// @f4 0x1426cfd40
namespace ns_std_vector_Reallocate_29 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);


struct Object {
    unsigned long long storage[230];
    ~Object();
};
typedef Object Element;
static_assert(sizeof(Element) == 0x730, "object stride");
struct ElementAllocator {};
struct MoveTag {};
Element* std_Uninit_move_36(Element* first, Element* last,
    Element* destination, ElementAllocator& alloc, Element*, MoveTag);

inline Element* MoveRange(Element* begin, Element* end, Element* out) {
    ElementAllocator alloc;
    MoveTag tag;
    return std_Uninit_move_36(begin, end, out, alloc, nullptr, tag);
}
struct Vector {
    Element* first;
    Element* last;
    Element* limit;
    void std_vector_Reallocate_29(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector::std_vector_Reallocate_29(size_t count) {
    Element* replacement = static_cast<Element*>(bnet_impl_Memory_s_allocator(count * sizeof(Element)));
    try {
        MoveRange(first, last, replacement);
    } catch (...) {
        bnet_impl_detail_ToValue_ctor_helper(replacement);
        throw;
    }
    size_t previousSize = last - first;
    if (first) {
        Element* stop = last;
        for (Element* item = first; item != stop; ++item)
            if (item) item->~Element();
        bnet_impl_detail_ToValue_ctor_helper(first);
    }
    limit = replacement + count;
    last = replacement + previousSize;
    first = replacement;
}
}   // namespace ns_std_vector_Reallocate_29

// @f4 0x1426cfe30
namespace ns_std_vector_Reserve_51 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x730];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
size_t std_vector_Grow_to_24(Vector* vector, size_t count);
void std_vector_Reallocate_29(Vector* vector, size_t capacity);

// Makes room for count more 0x730-byte elements (growth from std_vector_Grow_to_24, reallocation by std_vector_Reallocate_29).
void std_vector_Reserve_39(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x239E0D5B450239 - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_29(vector, std_vector_Grow_to_24(vector, size + count));
    }
}
}   // namespace ns_std_vector_Reserve_51

// @f4 0x1426cfed0
namespace ns_std_vector_Tidy_25 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct Elem {
    uint64_t raw[0x730 / 8];
};

struct Vec {
    Elem* first;
    Elem* last;
    Elem* end;

    void std_vector_Tidy_25();
};

void bnet_EntitlementsType_BaseMapping_dtor(Elem* p);

// src: reasoned name (destroy and free element range)
void Vec::std_vector_Tidy_25() {
    Elem* p = first;
    if (p) {
        for (Elem* q = last; p != q; ++p) {
            if (p) {
                bnet_EntitlementsType_BaseMapping_dtor(p);
            }
        }
        bnet_impl_detail_ToValue_ctor_helper(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace ns_std_vector_Tidy_25

// @f4 0x1426cff70
namespace ns_std_vector_Xlen_27 {
// std_vector_Xlen_27: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_27()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace ns_std_vector_Xlen_27

// @f4 0x1426d0020
namespace ns_std_vector_back {
struct Object {
    char pad00[8];
    char* member;  // 08
};

// Returns the object that holds the member at +8 (the member sits 0x730 bytes into it).
void* std_vector_back(Object* object)
{
    return object->member - 0x730;
}
}   // namespace ns_std_vector_back

// @f4 0x1426d0090
namespace ns_std_vector_capacity_8 {
struct std_vector_capacity_8_Element
{
    uint8_t data[1840];
};

// Reasoned: vector size for 1840-byte elements.
struct std_vector_capacity_8_Vector
{
    ptrdiff_t std_vector_capacity_8() const;

    std_vector_capacity_8_Element* begin; // 0x00
    std_vector_capacity_8_Element* end;   // 0x08
    std_vector_capacity_8_Element* last;  // 0x10
};

ptrdiff_t std_vector_capacity_8_Vector::std_vector_capacity_8() const
{
    return last - begin;
}
}   // namespace ns_std_vector_capacity_8

// @f4 0x1426d0170
namespace ns_std_vector_clear_16 {
struct Element730 {
    uint8_t unk00[0x730];
};

struct ElementRange {
    Element730* begin;
    Element730* end;
};

void bnet_EntitlementsType_BaseMapping_dtor(Element730* element);

void std_vector_clear_16(ElementRange* range)
{
    Element730* end = range->end;
    Element730* element = range->begin;

    if (element != end)
    {
        do
        {
            if (element != 0)
                bnet_EntitlementsType_BaseMapping_dtor(element);
            element = (Element730*)((uint8_t*)element + 0x730);
        } while (element != end);

        range->end = range->begin;
        return;
    }

    range->end = element;
}
}   // namespace ns_std_vector_clear_16

// @f4 0x1426d0360
namespace ns_std_vector_emplace_back_2 {
struct Element {
    char data[0x730];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_Reserve_39(Vector* vector, size_t count);
void bnet_EntitlementsType_BaseMapping_ctor_void(Element* element);

// Appends a default-constructed element (bnet_EntitlementsType_BaseMapping_ctor_void), growing the vector by one when it is full.
void std_vector_emplace_back_2(Vector* vector)
{
    if (vector->last == vector->end) {
        std_vector_Reserve_39(vector, 1);
    }
    Element* slot = vector->last;
    if (slot) {
        bnet_EntitlementsType_BaseMapping_ctor_void(slot);
    }
    ++vector->last;
}
}   // namespace ns_std_vector_emplace_back_2

// @f4 0x1426d0410
namespace ns_std_vector_push_back_bnet_Entitlements_Mapping {
struct RecordPayload {
    unsigned __int64 storage[0x728 / 8];
    void bnet_EntitlementsType_BaseMapping_ctor_bnet_EntitlementsType_BaseMapping(const RecordPayload& source);
    RecordPayload(const RecordPayload& source) { bnet_EntitlementsType_BaseMapping_ctor_bnet_EntitlementsType_BaseMapping(source); }
};
struct Record {
    RecordPayload payload;
    unsigned __int64 value;
};
static_assert(sizeof(Record) == 0x730, "record stride");
class RecordVector {
public:
    Record* first;
    Record* last;
    Record* limit;

    void std_vector_Reserve_39(size_t extra);
    void push_back(const Record& entry);
};

// src: vector storage, reserve call, alias handling and placement construction verified against the target.
void RecordVector::push_back(const Record& entry)
{
    std::allocator<Record> allocator;
    if (&entry < last && first <= &entry) {
        size_t index = &entry - first;
        if (last == limit)
            std_vector_Reserve_39(1);
        std::allocator_traits<std::allocator<Record> >::construct(allocator, last, first[index]);
    } else {
        if (last == limit)
            std_vector_Reserve_39(1);
        std::allocator_traits<std::allocator<Record> >::construct(allocator, last, entry);
    }
    ++last;
}
}   // namespace ns_std_vector_push_back_bnet_Entitlements_Mapping

// @f4 0x1426d0560
namespace ns_std_vector_reserve_52 {
// std_vector_reserve_40 std::vector-like reserve: ensure capacity for at least `count` elements.
// Each element occupies 0x730 bytes; the stored end pointers are byte addresses.
// src: MSVC std::vector<T>::reserve pattern (max_size magic and "vector<T> too long" string).

namespace std {
    __declspec(dllimport, noreturn) void __cdecl _Xlength_error(const char* message);
}

struct VectorBytes {
    char* begin;    // +0x00
    char* last;     // +0x08
    char* endcap;   // +0x10
};

void std_vector_Reallocate_29(VectorBytes* self, size_t count);

void std_vector_reserve_40(VectorBytes* self, size_t count)
{
    ptrdiff_t capacityBytes = self->endcap - self->begin;
    size_t capacity = (size_t)(capacityBytes / (ptrdiff_t)0x730);
    if (capacity >= count)
        return;
    if (count > 0x239e0d5b450239ULL) {
        std::_Xlength_error("vector<T> too long");
    }
    std_vector_Reallocate_29(self, count);
}
}   // namespace ns_std_vector_reserve_52

// @f4 0x1426d12a0
namespace ns_std_Alloc_construct_Fn_35 {
// src: placeholder name std_Alloc_construct_Fn_35 (no PDB entry for this address)
// Construct one element in place (placement new, so the slot is null-tested).
void bnet_VCCS_AssociatedMedia_ctor(void *dst, void *src);

struct Element {
	Element(Element &other) { bnet_VCCS_AssociatedMedia_ctor(this, &other); }
};

void std_Alloc_construct_Fn_35(void *allocator, void *unused, Element *ptr, Element *value)
{
	::new (static_cast<void *>(ptr)) Element(*value);
}
}   // namespace ns_std_Alloc_construct_Fn_35

// @f4 0x1426d12d0
namespace ns_std_Alloc_construct_Fn_36 {
// The element type; its constructor from another element is bnet_VCCS_Catalog_LocalizationData_FieldData_ctor.
struct Element;

Element* bnet_VCCS_Catalog_LocalizationData_FieldData_ctor(Element* a_this, Element& a_source);

struct Element
{
    void* m_unk00;

    Element(Element&& a_source) { bnet_VCCS_Catalog_LocalizationData_FieldData_ctor(this, a_source); }
};

// The element's allocator (stateless, without a construct member of its own).
struct ElementAllocator
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the element at
// a_where from a_value (nothing when a_where is null). The tag and the allocator are not used.
void std_Alloc_construct_Fn_36(std::_Wrap_int, ElementAllocator&, Element* a_where, Element&& a_value)
{
    ::new (static_cast<void*>(a_where)) Element(std::forward<Element>(a_value));
}
}   // namespace ns_std_Alloc_construct_Fn_36

// @f4 0x1426d1340
namespace ns_std_Alloc_construct_Fn_37 {
// std_Alloc_construct_Fn_37: placement copy-constructs an object into storage the caller
// provides. The copy constructor is out of line at 0x14268f020.
struct _bnet_VCCS_Fulfillment_Item_ctor
{
    int unk00;

    _bnet_VCCS_Fulfillment_Item_ctor(const _bnet_VCCS_Fulfillment_Item_ctor& src);
};

void std_Alloc_construct_Fn_37(void* unused, void* unused2, _bnet_VCCS_Fulfillment_Item_ctor* dest, const _bnet_VCCS_Fulfillment_Item_ctor* src)
{
    new (dest) _bnet_VCCS_Fulfillment_Item_ctor(*src);
}
}   // namespace ns_std_Alloc_construct_Fn_37

// @f4 0x1426d13e0
namespace ns_std_vector_Umove_22 {
struct Tag
{
};
void std_Uninit_move_37(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_20(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_37(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace ns_std_vector_Umove_22

// @f4 0x1426d1420
namespace ns_std_vector_Umove_23 {
struct Tag
{
};
void std_Uninit_move_38(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_21(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_38(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace ns_std_vector_Umove_23

// @f4 0x1426d1460
namespace ns_std_vector_Umove_24 {
struct Tag
{
};
void std_Uninit_move_39(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_22(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_39(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace ns_std_vector_Umove_24

// @f4 0x1426d14a0
namespace ns_std_Uninit_move_41 {
// src: PDB 1.10.155

namespace bnet {
class VCCS {
public:
    struct AssociatedMedia {
        std::aligned_storage<0x4f8, 8>::type storage;

        AssociatedMedia(AssociatedMedia&);
        ~AssociatedMedia();
    };
};

namespace _impl {
template <class T>
class StdAllocator;
}
}

using bnet::VCCS;
typedef VCCS::AssociatedMedia Media;
typedef bnet::_impl::StdAllocator<Media> MediaAllocator;

void std_Wrap_alloc_destroy_bnet_VCCS_AssociatedMedia(MediaAllocator* allocator, Media* item);

// src: PDB 1.10.155
Media* UninitMove(Media* _First, Media* _Last, Media* _Dest,
                           MediaAllocator& _Al) {
    Media* _Next = _Dest;
    try {
        for (; _First != _Last; ++_Dest, ++_First) {
            ::new (_Dest) Media(*_First);
        }
    } catch (...) {
        for (; _Next != _Dest; ++_Next) {
            std_Wrap_alloc_destroy_bnet_VCCS_AssociatedMedia(&_Al, _Next);
        }
        throw;
    }
    return _Dest;
}
}   // namespace ns_std_Uninit_move_41

// @f4 0x1426d1510
namespace ns_std_Uninit_move_42 {
// Copy-constructs a range of 0x198-byte string pairs into uninitialized storage,
// destroying the already built elements if a constructor throws. Returns the end of the destination.
// src: StringPair copy ctor in shared symbol map; reasoned: std_Uninit_move_38

struct StringPair {
    __int64 data[51];
    StringPair(const StringPair& o);
    ~StringPair();
};

typedef StringPair Pair;

void std_Wrap_alloc_destroy_bnet_VCCS_Catalog_LocalizationData_FieldData(void* al, Pair* p);

inline void construct(Pair* where, const Pair& v) { ::new ((void*)where) Pair(v); }

Pair* std_Uninit_move_38(Pair* first, Pair* last, Pair* dest, void* al)
{
    Pair* next = dest;
    try {
        for (; first != last; ++dest, ++first)
            construct(dest, *first);
    } catch (...) {
        for (; next != dest; ++next)
            std_Wrap_alloc_destroy_bnet_VCCS_Catalog_LocalizationData_FieldData(al, next);
        throw;
    }
    return dest;
}
}   // namespace ns_std_Uninit_move_42

// @f4 0x1426d1580
namespace ns_std_Uninit_move_43 {
// src: PDB 1.10.155

struct Elem {
    uint8_t unk00[0x298];
    __forceinline Elem(Elem& o);
    ~Elem();
};
void bnet_VCCS_Fulfillment_Item_ctor(Elem* dst, Elem* src);
extern "C" void std_Wrap_alloc_destroy_bnet_VCCS_Fulfillment_Item(void* alloc, void* elem);
inline Elem::Elem(Elem& o) { bnet_VCCS_Fulfillment_Item_ctor(this, &o); }

struct Alloc {
    void destroy(Elem* p) { std_Wrap_alloc_destroy_bnet_VCCS_Fulfillment_Item(this, p); }
};

Elem* UninitMove(Elem* _First, Elem* _Last, Elem* _Dest, Alloc& _Al) {
    Elem* _Next = _Dest;
    try {
        for (; _First != _Last; ++_Dest, ++_First) {
            ::new (_Dest) Elem(*_First);
        }
    } catch (...) {
        for (; _Next != _Dest; ++_Next) {
            _Al.destroy(_Next);
        }
        throw;
    }
    return _Dest;
}
}   // namespace ns_std_Uninit_move_43

// @f4 0x1426d15f0
namespace ns_std_Uninitialized_move_38 {
// std_Uninitialized_move_32: passes its four arguments on to std_Uninit_move_37 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_37(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_32(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag tag;
    std_Uninit_move_37(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_38

// @f4 0x1426d1610
namespace ns_std_Uninitialized_move_39 {
// std_Uninitialized_move_33: passes its four arguments on to std_Uninit_move_38 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_38(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_33(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag tag;
    std_Uninit_move_38(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_39

// @f4 0x1426d1630
namespace ns_std_Uninitialized_move_40 {
// std_Uninitialized_move_34: passes its four arguments on to std_Uninit_move_39 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_39(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_34(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag tag;
    std_Uninit_move_39(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_40

// @f4 0x1426d1710
namespace ns_std_Wrap_alloc_construct_19 {
// addr: 0x1426d1710
// src: reasoned

struct S_bnet_VCCS_AssociatedMedia_ctor
{
    S_bnet_VCCS_AssociatedMedia_ctor(const S_bnet_VCCS_AssociatedMedia_ctor& other);
};

void std_Wrap_alloc_construct_19(void* unused, S_bnet_VCCS_AssociatedMedia_ctor* ptr, const S_bnet_VCCS_AssociatedMedia_ctor& val)
{
    ::new (ptr) S_bnet_VCCS_AssociatedMedia_ctor(val);
}
}   // namespace ns_std_Wrap_alloc_construct_19

// @f4 0x1426d1740
namespace ns_std_allocator_traits_construct_33 {
// addr: 0x1426d1710
// src: reasoned

struct S_bnet_VCCS_AssociatedMedia_ctor
{
    S_bnet_VCCS_AssociatedMedia_ctor(const S_bnet_VCCS_AssociatedMedia_ctor& other);
};

void std_allocator_traits_construct_33(void* unused, S_bnet_VCCS_AssociatedMedia_ctor* ptr, const S_bnet_VCCS_AssociatedMedia_ctor& val)
{
    ::new (ptr) S_bnet_VCCS_AssociatedMedia_ctor(val);
}
}   // namespace ns_std_allocator_traits_construct_33

// @f4 0x1426d1770
namespace ns_std_Wrap_alloc_construct_20 {
void bnet_VCCS_Catalog_LocalizationData_FieldData_ctor(void* self, void* arg);

class T
{
public:
    T(void* arg, T* target)
    {
        if (target)
            bnet_VCCS_Catalog_LocalizationData_FieldData_ctor(this, arg);
    }
};

// src: PC_PDB_2019 0x1426d1770
void std_Wrap_alloc_construct_20(void* self, T* dst, void* arg)
{
    new (dst) T(arg, dst);
}
}   // namespace ns_std_Wrap_alloc_construct_20

// @f4 0x1426d17a0
namespace ns_std_allocator_traits_construct_34 {
// src: placeholder name std_allocator_traits_construct_34 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_VCCS_Catalog_LocalizationData_FieldData_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_VCCS_Catalog_LocalizationData_FieldData_ctor(this, &other); }
};

void std_allocator_traits_construct_34(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace ns_std_allocator_traits_construct_34

// @f4 0x1426d1810
namespace ns_std_Wrap_alloc_construct_21 {
void bnet_VCCS_Fulfillment_Item_ctor(void* self, void* arg);

class T
{
public:
    T(void* arg, T* target)
    {
        if (target)
            bnet_VCCS_Fulfillment_Item_ctor(this, arg);
    }
};

// src: PC_PDB_2019 0x1426d1810
void std_Wrap_alloc_construct_21(void* self, T* dst, void* arg)
{
    new (dst) T(arg, dst);
}
}   // namespace ns_std_Wrap_alloc_construct_21

// @f4 0x1426d1840
namespace ns_std_allocator_traits_construct_35 {
// src: placeholder name std_allocator_traits_construct_35 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_VCCS_Fulfillment_Item_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_VCCS_Fulfillment_Item_ctor(this, &other); }
};

void std_allocator_traits_construct_35(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace ns_std_allocator_traits_construct_35

// @f4 0x1426d2570
namespace ns_std_vector_Grow_to_25 {
size_t std_vector_Grow_to_25(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 1272);
    const size_t maxSize = 0x3385a29dc94203ULL;
    if (maxSize - cap / 2 < cap) {
        cap = 0;
    } else {
        cap += cap / 2;
    }
    if (cap < count) {
        cap = count;
    }
    return cap;
}
}   // namespace ns_std_vector_Grow_to_25

// @f4 0x1426d25d0
namespace ns_std_vector_Grow_to_26 {
struct Element {
    char data[0x198];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};

// The capacity to grow to for count 0x198-byte elements (half again, at least count).
size_t std_vector_Grow_to_26(const Vector* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = 0xA0A0A0A0A0A0A0 - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count) {
        capacity = count;
    }
    return capacity;
}
}   // namespace ns_std_vector_Grow_to_26

// @f4 0x1426d2630
namespace ns_std_vector_Grow_to_27 {
struct Element
{
    char data[0x298];
};

struct Vector
{
    Element* first;   // 0x00
    Element* last;    // 0x08
    Element* end;     // 0x10
};

// Growth policy of a 0x298-byte element vector: capacity grows by half, capped by the maximum size,
// and is at least the requested count.
size_t std_vector_Grow_to_27(const Vector* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = ((size_t)-1 / sizeof(Element)) - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count)
        capacity = count;
    return capacity;
}
}   // namespace ns_std_vector_Grow_to_27

// @f4 0x1426d2690
namespace ns_std_vector_Inside_bnet_VCCS_AssociatedMedia {
struct Range {
    uintptr_t begin;
    uintptr_t end;
};

bool std_vector_Inside_bnet_VCCS_AssociatedMedia(Range* range, uintptr_t address) {
    if (address < range->end && range->begin <= address)
        return true;
    return false;
}
}   // namespace ns_std_vector_Inside_bnet_VCCS_AssociatedMedia

// @f4 0x1426d26b0
namespace ns_std_vector_Inside_bnet_VCCS_Catalog_LocalizationData_FieldData {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_Inside_bnet_VCCS_Catalog_LocalizationData_FieldData(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace ns_std_vector_Inside_bnet_VCCS_Catalog_LocalizationData_FieldData

// @f4 0x1426d26d0
namespace ns_std_vector_Inside_bnet_VCCS_Fulfillment_Item {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_Inside_bnet_VCCS_Fulfillment_Item(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace ns_std_vector_Inside_bnet_VCCS_Fulfillment_Item

// @f4 0x1426d26f0
namespace ns_std_vector_Orphan_range_bnet_VCCS_AssociatedMedia_bnet_VCCS_AssociatedMedia {
// Does nothing (an empty override or callback).
void std_vector_Orphan_range_bnet_VCCS_AssociatedMedia_bnet_VCCS_AssociatedMedia()
{
}
}   // namespace ns_std_vector_Orphan_range_bnet_VCCS_AssociatedMedia_bnet_VCCS_AssociatedMedia

// @f4 0x1426d2700
namespace ns_std_vector_Orphan_range_10 {
// Does nothing (an empty override or callback).
void std_vector_Orphan_range_10()
{
}
}   // namespace ns_std_vector_Orphan_range_10

// @f4 0x1426d2710
namespace ns_std_vector_Orphan_range_bnet_VCCS_Fulfillment_Item_bnet_VCCS_Fulfillment_Item {
// Does nothing (an empty override or callback).
void std_vector_Orphan_range_bnet_VCCS_Fulfillment_Item_bnet_VCCS_Fulfillment_Item()
{
}
}   // namespace ns_std_vector_Orphan_range_bnet_VCCS_Fulfillment_Item_bnet_VCCS_Fulfillment_Item

// @f4 0x1426d2720
namespace ns_std_vector_Reallocate_30 {
// std::vector<bnet element (0x4f8 bytes), bnet allocator>::_Reallocate
struct Elem
{
    char data[0x4f8];
};
typedef Elem StatusEntry; // element name from the symbol map

extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 auiSize); // bnet allocate
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMem);              // bnet free

struct Alloc
{
    StatusEntry* allocate(unsigned __int64 _Count) { return (StatusEntry*)bnet_impl_Memory_s_allocator(_Count * sizeof(StatusEntry)); }
    void deallocate(StatusEntry* _Ptr, unsigned __int64) { bnet_impl_detail_ToValue_ctor_helper(_Ptr); }
};
struct NonscalarTag {};
inline NonscalarTag _Ptr_cat_1426d2720(StatusEntry*, StatusEntry*)
{
    NonscalarTag _Cat;
    return _Cat;
}

class StatusEntryVector;
StatusEntry* std_Uninit_move_37(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Dest, Alloc& _Al, StatusEntry* _Pval, NonscalarTag _Tag); // _Uninitialized_move
inline StatusEntry* _Uninitialized_move_1426d2720(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Dest, Alloc& _Al)
{
    return std_Uninit_move_37(_First, _Last, _Dest, _Al, (StatusEntry*)0, _Ptr_cat_1426d2720(_First, _Dest));
}
void std_vector_Destroy_bnet_VCCS_AssociatedMedia_bnet_VCCS_AssociatedMedia(StatusEntryVector* apThis, StatusEntry* _First, StatusEntry* _Last) throw(); // _Destroy

class StatusEntryVector
{
public:
    Alloc _Getal() const { return Alloc(); }
    unsigned __int64 size() const { return _Mylast - _Myfirst; }
    StatusEntry* _Umove(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Ptr)
    {
        return _Uninitialized_move_1426d2720(_First, _Last, _Ptr, _Getal());
    }
    void std_vector_Reallocate_30(unsigned __int64 _Count); // _Reallocate

    StatusEntry* _Myfirst;
    StatusEntry* _Mylast;
    StatusEntry* _Myend;
};

void StatusEntryVector::std_vector_Reallocate_30(unsigned __int64 _Count)
{
    Alloc _Al = _Getal();
    StatusEntry* _Ptr = _Al.allocate(_Count);
    try
    {
        _Umove(_Myfirst, _Mylast, _Ptr);
    }
    catch (...)
    {
        _Al.deallocate(_Ptr, _Count);
        throw;
    }
    unsigned __int64 _Size = size();
    if (_Myfirst != 0)
    {
        std_vector_Destroy_bnet_VCCS_AssociatedMedia_bnet_VCCS_AssociatedMedia(this, _Myfirst, _Mylast);
        _Al.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace ns_std_vector_Reallocate_30

// @f4 0x1426d27f0
namespace ns_std_vector_Reallocate_31 {
// std::vector<bnet element (0x198 bytes), bnet allocator>::_Reallocate
struct Elem
{
    char data[0x198];
};
typedef Elem StatusEntry; // element name from the symbol map

extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 auiSize); // bnet allocate
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMem);              // bnet free

struct Alloc
{
    StatusEntry* allocate(unsigned __int64 _Count) { return (StatusEntry*)bnet_impl_Memory_s_allocator(_Count * sizeof(StatusEntry)); }
    void deallocate(StatusEntry* _Ptr, unsigned __int64) { bnet_impl_detail_ToValue_ctor_helper(_Ptr); }
};
struct NonscalarTag {};
inline NonscalarTag _Ptr_cat_1426d27f0(StatusEntry*, StatusEntry*)
{
    NonscalarTag _Cat;
    return _Cat;
}

class StatusEntryVector;
StatusEntry* std_Uninit_move_38(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Dest, Alloc& _Al, StatusEntry* _Pval, NonscalarTag _Tag); // _Uninitialized_move
inline StatusEntry* _Uninitialized_move_1426d27f0(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Dest, Alloc& _Al)
{
    return std_Uninit_move_38(_First, _Last, _Dest, _Al, (StatusEntry*)0, _Ptr_cat_1426d27f0(_First, _Dest));
}
void std_vector_Destroy_6(StatusEntryVector* apThis, StatusEntry* _First, StatusEntry* _Last) throw(); // _Destroy

class StatusEntryVector
{
public:
    Alloc _Getal() const { return Alloc(); }
    unsigned __int64 size() const { return _Mylast - _Myfirst; }
    StatusEntry* _Umove(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Ptr)
    {
        return _Uninitialized_move_1426d27f0(_First, _Last, _Ptr, _Getal());
    }
    void std_vector_Reallocate_31(unsigned __int64 _Count); // _Reallocate

    StatusEntry* _Myfirst;
    StatusEntry* _Mylast;
    StatusEntry* _Myend;
};

void StatusEntryVector::std_vector_Reallocate_31(unsigned __int64 _Count)
{
    Alloc _Al = _Getal();
    StatusEntry* _Ptr = _Al.allocate(_Count);
    try
    {
        _Umove(_Myfirst, _Mylast, _Ptr);
    }
    catch (...)
    {
        _Al.deallocate(_Ptr, _Count);
        throw;
    }
    unsigned __int64 _Size = size();
    if (_Myfirst != 0)
    {
        std_vector_Destroy_6(this, _Myfirst, _Mylast);
        _Al.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace ns_std_vector_Reallocate_31

// @f4 0x1426d28c0
namespace ns_std_vector_Reallocate_32 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p);

struct Elem
{
    char bytes[0x298];
};

struct Alloc
{
};

struct Vec
{
    void Reallocate(size_t count);

    Elem* first;      // 0x00
    Elem* last;       // 0x08
    Elem* end;        // 0x10
};

Elem* std_Uninit_move_39(Elem* first, Elem* last, Elem* dest, Alloc& al, void* zero, Alloc alCopy);
void std_vector_Destroy_bnet_VCCS_Fulfillment_Item_bnet_VCCS_Fulfillment_Item(Vec* self, Elem* first, Elem* last);

void Vec::Reallocate(size_t count)
{
    Alloc al;
    Elem* mem = (Elem*)bnet_impl_Memory_s_allocator(count * sizeof(Elem));
    try
    {
        std_Uninit_move_39(first, last, mem, al, 0, al);
    }
    catch (...)
    {
        bnet_impl_detail_ToValue_ctor_helper(mem);
        throw;
    }
    size_t size = last - first;
    if (first)
    {
        std_vector_Destroy_bnet_VCCS_Fulfillment_Item_bnet_VCCS_Fulfillment_Item(this, first, last);
        bnet_impl_detail_ToValue_ctor_helper(first);
    }
    end = mem + count;
    last = mem + size;
    first = mem;
}
}   // namespace ns_std_vector_Reallocate_32

// @f4 0x1426d2990
namespace ns_std_vector_Reserve_53 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x4f8];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
size_t std_vector_Grow_to_25(Vector* vector, size_t count);
void std_vector_Reallocate_30(Vector* vector, size_t capacity);

// Makes room for count more 0x4f8-byte elements (growth from std_vector_Grow_to_25, reallocation by std_vector_Reallocate_30).
void std_vector_Reserve_41(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x3385A29DC94203 - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_30(vector, std_vector_Grow_to_25(vector, size + count));
    }
}
}   // namespace ns_std_vector_Reserve_53

// @f4 0x1426d2a30
namespace ns_std_vector_Reserve_54 {
struct EntryVectorStorage
{
    char* begin;
    char* end;
    char* storageEnd;
};

size_t std_vector_Grow_to_26(const EntryVectorStorage* storage, size_t requestedCapacity);
void std_vector_Reallocate_31(EntryVectorStorage* storage, size_t newCapacity);

void std_vector_Reserve_42(EntryVectorStorage* storage, size_t additionalEntries)
{
    const ptrdiff_t entrySize = 408;
    const size_t maxCapacity = static_cast<size_t>(-1) / entrySize;
    const size_t available = (storage->storageEnd - storage->end) / entrySize;
    if (available < additionalEntries)
    {
        const size_t size = (storage->end - storage->begin) / entrySize;
        if (maxCapacity - size < additionalEntries)
            std::_Xlength_error("vector<T> too long");
        const size_t capacity = std_vector_Grow_to_26(storage, size + additionalEntries);
        std_vector_Reallocate_31(storage, capacity);
    }
}
}   // namespace ns_std_vector_Reserve_54

// @f4 0x1426d2ad0
namespace ns_std_vector_Reserve_55 {
namespace std {
    __declspec(dllimport, noreturn) void __cdecl _Xlength_error(const char* message);
}

// A three-pointer view of the vector's storage.
struct ElementVector {
    char* first;    // +0x00
    char* last;     // +0x08
    char* storageEnd;  // +0x10
};

void* std_vector_Grow_to_27(ElementVector* self, size_t capacity);
void std_vector_Reallocate_32(ElementVector* self, void* fresh);

// src: reasoned name - MSVC std::vector<T>::_Reallocate shape (0x298-byte elements,
// the "vector<T> too long" length check and a two-step grow helper pair).
void std_vector_Reserve_43(ElementVector* self, size_t count)
{
    ptrdiff_t availableBytes = self->storageEnd - self->last;
    size_t available = (size_t)(availableBytes / (ptrdiff_t)664);
    if (available >= count)
        return;

    ptrdiff_t usedBytes = self->last - self->first;
    size_t used = (size_t)(usedBytes / (ptrdiff_t)664);
    if (0x62b2e43dafcea6ULL - used < count)
        std::_Xlength_error("vector<T> too long");

    void* fresh = std_vector_Grow_to_27(self, used + count);
    std_vector_Reallocate_32(self, fresh);
}
}   // namespace ns_std_vector_Reserve_55

// @f4 0x1426d2c80
namespace ns_std_vector_back_2 {
struct Object {
    char pad00[8];
    char* member;  // 08
};

// Returns the object that holds the member at +8 (the member sits 0x4f8 bytes into it).
void* std_vector_back_2(Object* object)
{
    return object->member - 0x4F8;
}
}   // namespace ns_std_vector_back_2

// @f4 0x1426d2c90
namespace ns_std_vector_back_3 {
struct Object {
    char pad00[8];
    char* member;  // 08
};

// Returns the object that holds the member at +8 (the member sits 0x298 bytes into it).
void* std_vector_back_3(Object* object)
{
    return object->member - 0x298;
}
}   // namespace ns_std_vector_back_3

// @f4 0x1426d2ca0
namespace ns_std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_back {
struct Object {
    char pad00[8];
    char* member;  // 08
};

// Returns the object that holds the member at +8 (the member sits 0x710 bytes into it).
void* std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_back(Object* object)
{
    return object->member - 0x710;
}
}   // namespace ns_std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_back

// @f4 0x1426d3170
namespace ns_std_vector_emplace_back_3 {
// bnet-style fixed string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310):
// std::vector<char> storage + length + N-char inline buffer.
template <size_t N>
struct FixedString_1426d3170
{
    FixedString_1426d3170() : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.clear();
    }

    std::vector<char> m_data;       // 0x00
    size_t m_length;                // 0x18
    char m_buffer[N];               // 0x20
};

// 0x4f8-byte element: kind + two fixed strings
struct Element_1426d3170
{
    Element_1426d3170() : m_kind(0) {}

    int m_kind;                                 // 0x000
    FixedString_1426d3170<200> m_first;         // 0x008
    FixedString_1426d3170<1000> m_second;       // 0x0f0
};

template <class T>
struct Alloc
{
    void construct(T* ptr) { ::new ((void*)ptr) T(); }
};

// Stand-in for the std::vector<Element> instantiation: its _Reserve (std_vector_Reserve_41) is not in the
// symbol map, so the real <vector> emplace_back cannot bind it.
class Vec : public Alloc<Element_1426d3170>
{
public:
    void std_vector_emplace_back_3();                       // emplace_back()
    void std_vector_Reserve_41(size_t count);           // _Reserve

    Element_1426d3170* _Myfirst;                // 0x00
    Element_1426d3170* _Mylast;                 // 0x08
    Element_1426d3170* _Myend;                  // 0x10
};

void Vec::std_vector_emplace_back_3()
{
    if (_Mylast == _Myend)
        std_vector_Reserve_41(1);
    construct(_Mylast);
    ++_Mylast;
}
}   // namespace ns_std_vector_emplace_back_3

// @f4 0x1426d3200
namespace ns_std_vector_emplace_back_4 {
struct Object_6d3200;

struct Object2_6d3200
{
    uint8_t pad0[0x8];
    uint64_t m8;
    volatile uint64_t m10;
    uint64_t m18;
    uint64_t m20;
    unsigned char m28;
    uint8_t pad29[0x247];
    volatile int m270;
    uint8_t pad274[0x1c];
    volatile unsigned char m290;
};

struct Object_6d3200
{
    uint8_t pad0[0x8];
    Object2_6d3200* m8;
    void* m10;
};

extern "C" void* std_vector_Reserve_43(Object_6d3200*, int);

void std_vector_emplace_back_4(Object_6d3200* apArg1)
{
    if ((void*)apArg1->m8 == (void*)apArg1->m10)
    {
        std_vector_Reserve_43(apArg1, 1);
    }
    if (apArg1->m8 != 0)
    {
        Object2_6d3200* value2 = apArg1->m8;
        value2->m8 = 0;
        value2->m10 = 0;
        value2->m18 = 0;
        value2->m20 = 0;
        value2->m28 = 0;
        value2->m10 = value2->m8;
        value2->m270 = 0x7fffffff;
        value2->m290 = 0;
    }
    (*(__int64*)&apArg1->m8) += 0x298;
}
}   // namespace ns_std_vector_emplace_back_4

// @f4 0x1426d3270
namespace ns_std_vector_emplace_back_5 {
// src: reasoned name (VS2012 vector emplace_back shape, element bnet::VCCS::Price as the bound _Reserve says): appends a
// default-constructed 0x710-byte price record, growing the storage by one first when it is full.

// bnet fixed string with a heap fallback: heap vector, length, then the inline characters
struct CharVector
{
    CharVector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
    void clear() { _Mylast = _Myfirst; }

    char* _Myfirst;
    char* _Mylast;
    char* _Myend;
};

struct PriceString
{
    PriceString() : length(0) { inlineChars[0] = 0; heap.clear(); }

    CharVector heap;          // 20
    size_t length;            // 38
    char inlineChars[0xc8];   // 40
};

struct PriceList
{
    PriceList() : first(0), last(0), end(0) {}

    void* first;
    void* last;
    void* end;
};

struct VCCS_Price
{
    VCCS_Price() : type(0), unk08(0), unk10(0), isSet(false), hasOverflow(false) {}

    int32_t type;             // 000
    void* unk08;              // 008
    void* unk10;              // 010
    bool isSet;               // 018
    PriceString currency;     // 020
    PriceList listA;          // 108
    PriceList listB;          // 120
    char unk138[0x708 - 0x138];
    bool hasOverflow;         // 708
};

class bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Vector
{
public:
    void _Reserve(size_t count);
    void emplace_back();

    VCCS_Price* _Myfirst;     // 00
    VCCS_Price* _Mylast;      // 08
    VCCS_Price* _Myend;       // 10
};

void bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Vector::emplace_back()
{
    if (_Mylast == _Myend)
        _Reserve(1);
    ::new ((void*)_Mylast) VCCS_Price();
    ++_Mylast;
}
}   // namespace ns_std_vector_emplace_back_5

// @f4 0x1426d33e0
namespace ns_std_vector_push_back_bnet_VCCS_AssociatedMedia {
// src: PDB 1.10.155

struct Item;
void bnet_VCCS_AssociatedMedia_ctor(Item* dst, const Item* src);
void std_vector_Reserve_41(void* self, size_t count);

struct Item {
    uint8_t unk00[0x4f8];
    Item(const Item& o) { bnet_VCCS_AssociatedMedia_ctor(this, &o); }
};

struct Vec {
    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;

    void construct(Item* _Ptr, const Item& _Val) {
        void* _Vptr = _Ptr;
        ::new (_Vptr) Item(_Val);
    }
    void push_back(const Item& _Val);
};

void Vec::push_back(const Item& _Val)
{
    if (&_Val < _Mylast && _Myfirst <= &_Val) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            std_vector_Reserve_41(this, 1);
        }
        const Item& _Ref = _Myfirst[_Idx];
        construct(_Mylast, _Ref);
    } else {
        if (_Mylast == _Myend) {
            std_vector_Reserve_41(this, 1);
        }
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}
}   // namespace ns_std_vector_push_back_bnet_VCCS_AssociatedMedia

// @f4 0x1426d34b0
namespace ns_std_vector_push_back_bnet_VCCS_Catalog_LocalizationData_FieldData {
// src: PDB 1.10.155

struct Item;
void bnet_VCCS_Catalog_LocalizationData_FieldData_ctor(Item* dst, const Item* src);
void std_vector_Reserve_42(void* self, size_t count);

struct Item {
    uint8_t unk00[0x198];
    Item(const Item& o) { bnet_VCCS_Catalog_LocalizationData_FieldData_ctor(this, &o); }
};

struct Vec {
    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;

    void construct(Item* _Ptr, const Item& _Val) {
        void* _Vptr = _Ptr;
        ::new (_Vptr) Item(_Val);
    }
    void push_back(const Item& _Val);
};

void Vec::push_back(const Item& _Val)
{
    if (&_Val < _Mylast && _Myfirst <= &_Val) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            std_vector_Reserve_42(this, 1);
        }
        const Item& _Ref = _Myfirst[_Idx];
        construct(_Mylast, _Ref);
    } else {
        if (_Mylast == _Myend) {
            std_vector_Reserve_42(this, 1);
        }
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}
}   // namespace ns_std_vector_push_back_bnet_VCCS_Catalog_LocalizationData_FieldData

// @f4 0x1426d3590
namespace ns_std_vector_push_back_bnet_VCCS_Fulfillment_Item {
class Element_bnet_VCCS_Fulfillment_Item_ctor
{
public:
    Element_bnet_VCCS_Fulfillment_Item_ctor(const Element_bnet_VCCS_Fulfillment_Item_ctor& other);
    char data[0x298];
};

template <class T>
struct Alloc
{
    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
};

class Vec;
void std_vector_Reserve_43(Vec* v, size_t count);

class Vec : public Alloc<Element_bnet_VCCS_Fulfillment_Item_ctor>
{
public:
    void std_vector_push_back_bnet_VCCS_Fulfillment_Item(const Element_bnet_VCCS_Fulfillment_Item_ctor& value);

    Element_bnet_VCCS_Fulfillment_Item_ctor* first;
    Element_bnet_VCCS_Fulfillment_Item_ctor* last;
    Element_bnet_VCCS_Fulfillment_Item_ctor* end;
};

void Vec::std_vector_push_back_bnet_VCCS_Fulfillment_Item(const Element_bnet_VCCS_Fulfillment_Item_ctor& value)
{
    if (&value < last && first <= &value)
    {
        size_t index = &value - first;
        if (last == end)
            std_vector_Reserve_43(this, 1);
        construct(last, first[index]);
    }
    else
    {
        if (last == end)
            std_vector_Reserve_43(this, 1);
        construct(last, value);
    }
    ++last;
}
}   // namespace ns_std_vector_push_back_bnet_VCCS_Fulfillment_Item

// @f4 0x1426d3750
namespace ns_std_vector_reserve_56 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x4f8];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_Reallocate_30(Vector* vector, size_t count);

// Reserves room for count 0x4f8-byte elements.
void std_vector_reserve_44(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x3385A29DC94203) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_30(vector, count);
    }
}
}   // namespace ns_std_vector_reserve_56

// @f4 0x1426d37b0
namespace ns_std_vector_reserve_57 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x198];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_Reallocate_31(Vector* vector, size_t count);

// Reserves room for count 0x198-byte elements.
void std_vector_reserve_45(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0xA0A0A0A0A0A0A0) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_31(vector, count);
    }
}
}   // namespace ns_std_vector_reserve_57

// @f4 0x1426d3810
namespace ns_std_vector_reserve_58 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x298];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_Reallocate_32(Vector* vector, size_t count);

// Reserves room for count 0x298-byte elements.
void std_vector_reserve_46(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x62B2E43DAFCEA6) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_32(vector, count);
    }
}
}   // namespace ns_std_vector_reserve_58

// @f4 0x1426d3eb0
#pragma push_macro("CRYPT_INVALID_ARG")
#pragma push_macro("CTR_COUNTER_BIG_ENDIAN")
#pragma push_macro("CTR_COUNTER_LITTLE_ENDIAN")
#pragma push_macro("LTC_CTR_RFC3686")
#pragma push_macro("MAXBLOCKSIZE")
namespace ns_ctr_start {
// src: LibTomCrypt (src/modes/ctr/ctr_start.c, named by the assertion strings in the executable): initialises a
// CTR-mode context: checks the cipher, sets the counter width and endianness, keys the cipher, copies the IV,
// optionally pre-increments it (RFC 3686) and encrypts the first pad.

extern "C" void crypt_argchk_2(const char* v, const char* s, int d);   // crypt_argchk
extern "C" int cipher_is_valid_2(int idx);                                 // cipher_is_valid

#define MAXBLOCKSIZE 128
#define CRYPT_INVALID_ARG 16
#define CTR_COUNTER_LITTLE_ENDIAN 0x0000
#define CTR_COUNTER_BIG_ENDIAN 0x1000
#define LTC_CTR_RFC3686 0x2000

// src: LibTomCrypt (symmetric_key, opaque here)
union symmetric_key;

// src: LibTomCrypt (ltc_cipher_descriptor, the fields used here)
struct ltc_cipher_descriptor
{
    const char* name;                   // 00
    unsigned char ID;                   // 08
    int min_key_length;                 // 0c
    int max_key_length;                 // 10
    int block_length;                   // 14
    int default_rounds;                 // 18
    int (*setup)(const unsigned char* key, int keylen, int num_rounds, symmetric_key* skey);                // 20
    int (*ecb_encrypt)(const unsigned char* pt, unsigned char* ct, symmetric_key* skey);                     // 28
    int (*ecb_decrypt)(const unsigned char* ct, unsigned char* pt, symmetric_key* skey);                     // 30
    int (*test)(void);                  // 38
    void (*done)(symmetric_key* skey);  // 40
    int (*keysize)(int* keysize);       // 48
    void* accel[14];                    // 50 (accelerated mode entry points)
};

// cipher_descriptor[]
extern "C" ltc_cipher_descriptor cipher_descriptor_2[];

// src: LibTomCrypt (symmetric_CTR)
struct symmetric_CTR
{
    int cipher;                         // 000
    int blocklen;                       // 004
    int padlen;                         // 008
    int mode;                           // 00c
    int ctrlen;                         // 010
    unsigned char ctr[MAXBLOCKSIZE];    // 014
    unsigned char pad[MAXBLOCKSIZE];    // 094
    __declspec(align(8)) unsigned char key[1];  // 118 (symmetric_key)
};

extern "C" int ctr_start(int cipher, const unsigned char* IV, const unsigned char* key, int keylen,
                         int num_rounds, int ctr_mode, symmetric_CTR* ctr)
{
    int x, err;

    if (!(IV != 0))
        crypt_argchk_2("IV != NULL", "src\\modes\\ctr\\ctr_start.c", 40);
    if (!(key != 0))
        crypt_argchk_2("key != NULL", "src\\modes\\ctr\\ctr_start.c", 41);
    if (!(ctr != 0))
        crypt_argchk_2("ctr != NULL", "src\\modes\\ctr\\ctr_start.c", 42);

    /* bad param? */
    if ((err = cipher_is_valid_2(cipher)) != 0)
        return err;

    /* ctrlen == counter width */
    ctr->ctrlen = (ctr_mode & 255) ? (ctr_mode & 255) : cipher_descriptor_2[cipher].block_length;
    if (ctr->ctrlen > cipher_descriptor_2[cipher].block_length)
        return CRYPT_INVALID_ARG;

    if ((ctr_mode & 0x1000) == CTR_COUNTER_BIG_ENDIAN)
        ctr->ctrlen = cipher_descriptor_2[cipher].block_length - ctr->ctrlen;

    /* setup cipher */
    if ((err = cipher_descriptor_2[cipher].setup(key, keylen, num_rounds, (symmetric_key*)ctr->key)) != 0)
        return err;

    /* copy ctr */
    ctr->blocklen = cipher_descriptor_2[cipher].block_length;
    ctr->cipher = cipher;
    ctr->padlen = 0;
    ctr->mode = ctr_mode & 0x1000;
    for (x = 0; x < ctr->blocklen; x++)
        ctr->ctr[x] = IV[x];

    if (ctr_mode & LTC_CTR_RFC3686)
    {
        /* increment the IV as per RFC 3686 */
        if (ctr->mode == CTR_COUNTER_LITTLE_ENDIAN)
        {
            for (x = 0; x < ctr->ctrlen; x++)
            {
                ctr->ctr[x] = (ctr->ctr[x] + (unsigned char)1) & (unsigned char)255;
                if (ctr->ctr[x] != (unsigned char)0)
                    break;
            }
        }
        else
        {
            for (x = ctr->blocklen - 1; x >= ctr->ctrlen; x--)
            {
                ctr->ctr[x] = (ctr->ctr[x] + (unsigned char)1) & (unsigned char)255;
                if (ctr->ctr[x] != (unsigned char)0)
                    break;
            }
        }
    }

    return cipher_descriptor_2[ctr->cipher].ecb_encrypt(ctr->ctr, ctr->pad, (symmetric_key*)ctr->key);
}
}   // namespace ns_ctr_start
#pragma pop_macro("CRYPT_INVALID_ARG")
#pragma pop_macro("CTR_COUNTER_BIG_ENDIAN")
#pragma pop_macro("CTR_COUNTER_LITTLE_ENDIAN")
#pragma pop_macro("LTC_CTR_RFC3686")
#pragma pop_macro("MAXBLOCKSIZE")

// @f4 0x1426d4090
namespace ns_ctr_encrypt {
// src: reasoned (LibTomCrypt 1.17, src/modes/ctr/ctr_encrypt.c; the strings in the function name the file)

// src: reasoned (LibTomCrypt symmetric_key: a union of the cipher key schedules, used here only by address)
union symmetric_key {
    unsigned char data[0x10];
    unsigned long long align;
};

// src: reasoned (LibTomCrypt 1.17 symmetric_CTR, MAXBLOCKSIZE 128)
struct symmetric_CTR {
    int cipher;
    int blocklen;
    int padlen;
    int mode;
    int ctrlen;
    unsigned char ctr[128];
    unsigned char pad[128];
    symmetric_key key;
};

// src: reasoned (LibTomCrypt 1.17 ltc_cipher_descriptor; 0xc0 bytes per entry)
struct ltc_cipher_descriptor {
    char* name;
    unsigned char ID;
    int min_key_length;
    int max_key_length;
    int block_length;
    int default_rounds;
    int (*setup)(const unsigned char* key, int keylen, int num_rounds, symmetric_key* skey);
    int (*ecb_encrypt)(const unsigned char* pt, unsigned char* ct, symmetric_key* skey);
    int (*ecb_decrypt)(const unsigned char* ct, unsigned char* pt, symmetric_key* skey);
    int (*test)(void);
    void (*done)(symmetric_key* skey);
    int (*keysize)(int* keysize);
    void* accel_ecb_encrypt;
    void* accel_ecb_decrypt;
    void* accel_cbc_encrypt;
    void* accel_cbc_decrypt;
    int (*accel_ctr_encrypt)(const unsigned char* pt, unsigned char* ct, unsigned long blocks, unsigned char* IV, int mode, symmetric_key* skey);
    void* accel_lrw_encrypt;
    void* accel_lrw_decrypt;
    void* accel_ccm_memory;
    void* accel_gcm_memory;
    void* omac_memory;
    void* xcbc_memory;
    void* f9_memory;
    void* reserved_b0;
    void* reserved_b8;
};

extern ltc_cipher_descriptor cipher_descriptor_2[];                 // src: reasoned (cipher_descriptor)
void crypt_argchk_2(const char* v, const char* s, int d);       // src: reasoned (crypt_argchk)
int cipher_is_valid_2(int idx);                                    // src: reasoned (cipher_is_valid)

// src: reasoned (ctr_encrypt)
int ctr_encrypt_2(const unsigned char* pt, unsigned char* ct, unsigned long len, symmetric_CTR* ctr)
{
    int x, err;

    if (!(pt != 0)) { crypt_argchk_2("pt != NULL", "src\\modes\\ctr\\ctr_encrypt.c", 33); }
    if (!(ct != 0)) { crypt_argchk_2("ct != NULL", "src\\modes\\ctr\\ctr_encrypt.c", 34); }
    if (!(ctr != 0)) { crypt_argchk_2("ctr != NULL", "src\\modes\\ctr\\ctr_encrypt.c", 35); }

    if ((err = cipher_is_valid_2(ctr->cipher)) != 0) {
        return err;
    }

    /* is blocklen/padlen valid? */
    if (ctr->blocklen < 1 || ctr->blocklen > (int)sizeof(ctr->ctr) ||
        ctr->padlen < 0 || ctr->padlen > (int)sizeof(ctr->pad)) {
        return 16;
    }

    /* handle acceleration only if pad is empty, accelerator is present and length is >= a block size */
    if ((ctr->padlen == ctr->blocklen) && cipher_descriptor_2[ctr->cipher].accel_ctr_encrypt != 0 && (len >= (unsigned long)ctr->blocklen)) {
        if ((err = cipher_descriptor_2[ctr->cipher].accel_ctr_encrypt(pt, ct, len / ctr->blocklen, ctr->ctr, ctr->mode, &ctr->key)) != 0) {
            return err;
        }
        len %= ctr->blocklen;
    }

    while (len) {
        /* is the pad empty? */
        if (ctr->padlen == ctr->blocklen) {
            /* increment counter */
            if (ctr->mode == 0) {
                /* little-endian */
                for (x = 0; x < ctr->ctrlen; x++) {
                    ctr->ctr[x] = (ctr->ctr[x] + (unsigned char)1) & (unsigned char)255;
                    if (ctr->ctr[x] != (unsigned char)0) {
                        break;
                    }
                }
            } else {
                /* big-endian */
                for (x = ctr->blocklen - 1; x >= ctr->ctrlen; x--) {
                    ctr->ctr[x] = (ctr->ctr[x] + (unsigned char)1) & (unsigned char)255;
                    if (ctr->ctr[x] != (unsigned char)0) {
                        break;
                    }
                }
            }

            /* encrypt it */
            if ((err = cipher_descriptor_2[ctr->cipher].ecb_encrypt(ctr->ctr, ctr->pad, &ctr->key)) != 0) {
                return err;
            }
            ctr->padlen = 0;
        }
        *ct++ = *pt++ ^ ctr->pad[ctr->padlen++];
        --len;
    }
    return 0;
}
}   // namespace ns_ctr_encrypt

// @f4 0x1426d4270
namespace ns_ctr_decrypt {
extern "C" void crypt_argchk_2(const char* cond, const char* file, int line);
extern "C" void ctr_encrypt_2(void* ct, const void* pt, uint32_t len, void* ctr);

extern "C" void ctr_decrypt_2(void* ct, const void* pt, uint32_t len, void* ctr)
{
    if (pt == nullptr) {
        crypt_argchk_2("pt != NULL", "src\\modes\\ctr\\ctr_decrypt.c", 0x1e);
    }
    if (ct == nullptr) {
        crypt_argchk_2("ct != NULL", "src\\modes\\ctr\\ctr_decrypt.c", 0x1f);
    }
    if (ctr == nullptr) {
        crypt_argchk_2("ctr != NULL", "src\\modes\\ctr\\ctr_decrypt.c", 0x20);
    }
    ctr_encrypt_2(ct, pt, len, ctr);
}
}   // namespace ns_ctr_decrypt

// @f4 0x1426d4310
namespace ns_ctr_done {
struct Cipher {
    void (*done)(void* key);  // 00
    char pad08[0xb8];
};
extern Cipher ctr_done_data[];
struct Counter {
    int32_t cipher;   // 000
    char pad004[0x114];
    char key[8];      // 118
};
void crypt_argchk_2(const char* file, const char* text, int line);
int cipher_is_valid_2(int cipher);

// Finishes the CTR state (libtomcrypt ctr_done): checks the cipher, then runs its done hook on the key.
int ctr_done_2(Counter* ctr)
{
    if (!ctr) {
        crypt_argchk_2("ctr != NULL", "src\x5cmodes\x5c" "ctr\x5c" "ctr_done.c", 27);
    }
    int error = cipher_is_valid_2(ctr->cipher);
    if (error) {
        return error;
    }
    ctr_done_data[ctr->cipher].done(ctr->key);
    return 0;
}
}   // namespace ns_ctr_done

// @f4 0x1426d4370
namespace ns_find_cipher {
struct CipherEntry
{
    const char* name;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
};

extern CipherEntry cipher_descriptor_2[];
extern char string_3126[];
extern char string_3127[];

void crypt_argchk_2(const char*, const char*, int);

int find_cipher(const char* name)
{
    if (name == 0)
        crypt_argchk_2(string_3127, string_3126, 26);

    int i = 0;
    CipherEntry* entry = cipher_descriptor_2;
    for (; i < 32; ++i)
    {
        const char* candidate = entry->name;
        if (candidate != 0 && strcmp(candidate, name) == 0)
            return i;
        ++entry;
    }

    return -1;
}
}   // namespace ns_find_cipher

// @f4 0x1426d43f0
namespace ns_register_cipher {
struct CipherDescriptor {
    const char* name;
    uint8_t id;
    uint8_t unk09[7];
    void* functions[22];
};

extern CipherDescriptor cipher_descriptor_2[32];

void crypt_argchk_2(const char* expression, const char* file, int line);

// Adds a cipher to the descriptor table unless one with the same id is already registered; returns its slot or -1
// when the table is full.
int register_cipher(const CipherDescriptor* cipher)
{
    if (cipher == NULL)
        crypt_argchk_2("cipher != NULL", "src\\misc\\crypt\\crypt_register_cipher.c", 27);
    for (int x = 0; x < 32; x++) {
        if (cipher_descriptor_2[x].name != NULL && cipher_descriptor_2[x].id == cipher->id)
            return x;
    }
    for (int x = 0; x < 32; x++) {
        if (cipher_descriptor_2[x].name == NULL) {
            memcpy(&cipher_descriptor_2[x], cipher, sizeof(CipherDescriptor));
            return x;
        }
    }
    return -1;
}
}   // namespace ns_register_cipher

// @f4 0x1426d4550
#pragma push_macro("LOAD32H")
#pragma push_macro("RORc")
#pragma push_macro("byte")
namespace ns_rijndael_setup {
// LibTomCrypt (public domain) rijndael_setup, src/ciphers/aes/aes.c

typedef unsigned long ulong32;

extern "C" void crypt_argchk_2(const char* v, const char* s, int d);

extern const char string_2958[];
extern const char string_3128[];
extern const char string_3129[];

extern const ulong32 rijndael_setup_data[256];
extern const ulong32 rijndael_setup_data_2[256];
extern const ulong32 rijndael_setup_data_3[256];
extern const ulong32 rijndael_setup_data_4[256];

extern const ulong32 rijndael_setup_data_5[256];
extern const ulong32 rijndael_setup_data_6[256];
extern const ulong32 rijndael_setup_data_7[256];
extern const ulong32 rijndael_setup_data_8[256];


struct rijndael_key {
    ulong32 eK[60], dK[60];
    int Nr;
};

union symmetric_key {
    rijndael_key rijndael;
};

enum {
    CRYPT_OK = 0,
    CRYPT_ERROR = 1,
    CRYPT_INVALID_KEYSIZE = 3,
    CRYPT_INVALID_ROUNDS = 4
};

#define byte(x, n) ((unsigned char)((x) >> (8 * (n))))

#define LOAD32H(x, y) { x = ((ulong32)((y)[0] & 255) << 24) | ((ulong32)((y)[1] & 255) << 16) | ((ulong32)((y)[2] & 255) << 8) | ((ulong32)((y)[3] & 255)); }

#define RORc(x, n) _lrotr(x, n)

static ulong32 setup_mix(ulong32 temp)
{
    return (rijndael_setup_data_4[byte(temp, 2)]) ^
           (rijndael_setup_data_3[byte(temp, 1)]) ^
           (rijndael_setup_data_2[byte(temp, 0)]) ^
           (rijndael_setup_data[byte(temp, 3)]);
}

// src: PC_PDB_2019 0x1426d4550
int rijndael_setup_2(const unsigned char* key, int keylen, int num_rounds, symmetric_key* skey)
{
    static const ulong32 rcon[] = {
        0x01000000UL, 0x02000000UL, 0x04000000UL, 0x08000000UL, 0x10000000UL,
        0x20000000UL, 0x40000000UL, 0x80000000UL, 0x1B000000UL, 0x36000000UL
    };

    int i;
    ulong32 temp, *rk;
    ulong32 *rrk;

    if (!(key != 0)) crypt_argchk_2(string_2958, string_3128, 129);
    if (!(skey != 0)) crypt_argchk_2(string_3129, string_3128, 130);

    if (keylen != 16 && keylen != 24 && keylen != 32) {
        return CRYPT_INVALID_KEYSIZE;
    }

    if (num_rounds != 0 && num_rounds != (10 + ((keylen / 8) - 2) * 2)) {
        return CRYPT_INVALID_ROUNDS;
    }

    skey->rijndael.Nr = 10 + ((keylen / 8) - 2) * 2;

    i = 0;
    rk = skey->rijndael.eK;
    LOAD32H(rk[0], key);
    LOAD32H(rk[1], key + 4);
    LOAD32H(rk[2], key + 8);
    LOAD32H(rk[3], key + 12);
    if (keylen == 16) {
        for (;;) {
            temp = rk[3];
            rk[4] = rk[0] ^ setup_mix(temp) ^ rcon[i];
            rk[5] = rk[1] ^ rk[4];
            rk[6] = rk[2] ^ rk[5];
            rk[7] = rk[3] ^ rk[6];
            if (++i == 10) {
                break;
            }
            rk += 4;
        }
    } else if (keylen == 24) {
        LOAD32H(rk[4], key + 16);
        LOAD32H(rk[5], key + 20);
        for (;;) {
            temp = skey->rijndael.eK[rk - skey->rijndael.eK + 5];
            rk[6] = rk[0] ^ setup_mix(temp) ^ rcon[i];
            rk[7] = rk[1] ^ rk[6];
            rk[8] = rk[2] ^ rk[7];
            rk[9] = rk[3] ^ rk[8];
            if (++i == 8) {
                break;
            }
            rk[10] = rk[4] ^ rk[9];
            rk[11] = rk[5] ^ rk[10];
            rk += 6;
        }
    } else if (keylen == 32) {
        LOAD32H(rk[4], key + 16);
        LOAD32H(rk[5], key + 20);
        LOAD32H(rk[6], key + 24);
        LOAD32H(rk[7], key + 28);
        for (;;) {
            temp = skey->rijndael.eK[rk - skey->rijndael.eK + 7];
            rk[8] = rk[0] ^ setup_mix(temp) ^ rcon[i];
            rk[9] = rk[1] ^ rk[8];
            rk[10] = rk[2] ^ rk[9];
            rk[11] = rk[3] ^ rk[10];
            if (++i == 7) {
                break;
            }
            temp = rk[11];
            rk[12] = rk[4] ^ setup_mix(RORc(temp, 8));
            rk[13] = rk[5] ^ rk[12];
            rk[14] = rk[6] ^ rk[13];
            rk[15] = rk[7] ^ rk[14];
            rk += 8;
        }
    } else {
        return CRYPT_ERROR;
    }

    rk = skey->rijndael.dK;
    rrk = skey->rijndael.eK + (28 + keylen) - 4;

    *rk++ = *rrk++;
    *rk++ = *rrk++;
    *rk++ = *rrk++;
    *rk = *rrk;
    rk -= 3;
    rrk -= 3;

    for (i = 1; i < skey->rijndael.Nr; i++) {
        rrk -= 4;
        rk += 4;
        temp = rrk[0];
        rk[0] =
            rijndael_setup_data_5[byte(temp, 3)] ^
            rijndael_setup_data_6[byte(temp, 2)] ^
            rijndael_setup_data_7[byte(temp, 1)] ^
            rijndael_setup_data_8[byte(temp, 0)];
        temp = rrk[1];
        rk[1] =
            rijndael_setup_data_5[byte(temp, 3)] ^
            rijndael_setup_data_6[byte(temp, 2)] ^
            rijndael_setup_data_7[byte(temp, 1)] ^
            rijndael_setup_data_8[byte(temp, 0)];
        temp = rrk[2];
        rk[2] =
            rijndael_setup_data_5[byte(temp, 3)] ^
            rijndael_setup_data_6[byte(temp, 2)] ^
            rijndael_setup_data_7[byte(temp, 1)] ^
            rijndael_setup_data_8[byte(temp, 0)];
        temp = rrk[3];
        rk[3] =
            rijndael_setup_data_5[byte(temp, 3)] ^
            rijndael_setup_data_6[byte(temp, 2)] ^
            rijndael_setup_data_7[byte(temp, 1)] ^
            rijndael_setup_data_8[byte(temp, 0)];
    }

    rrk -= 4;
    rk += 4;
    *rk++ = *rrk++;
    *rk++ = *rrk++;
    *rk++ = *rrk++;
    *rk = *rrk;

    return CRYPT_OK;
}
}   // namespace ns_rijndael_setup
#pragma pop_macro("LOAD32H")
#pragma pop_macro("RORc")
#pragma pop_macro("byte")

// @f4 0x1426d4d00
#pragma push_macro("LOAD32H")
#pragma push_macro("LTC_ARGCHK")
#pragma push_macro("STORE32H")
#pragma push_macro("Te0")
#pragma push_macro("Te1")
#pragma push_macro("Te2")
#pragma push_macro("Te3")
#pragma push_macro("byte")
namespace ns_rijndael_ecb_encrypt {
// LibTomCrypt AES (Rijndael): encrypts one 16-byte block with an expanded key.
// src: strings in the executable ("src\ciphers\aes\aes.c", "pt != NULL", "ct != NULL", "skey != NULL");
// this is LibTomCrypt's rijndael_ecb_encrypt (table-driven build, LTC_SMALL_CODE off).

typedef unsigned int ulong32;

struct rijndael_key
{
    ulong32 eK[60];  // 000 encryption round keys
    ulong32 dK[60];  // 0F0 decryption round keys
    int Nr;          // 1E0 number of rounds
};

union symmetric_key
{
    rijndael_key rijndael;
};

enum
{
    CRYPT_OK = 0
};

void crypt_argchk_2(const char* expression, const char* file, int line);  // crypt_argchk

// The original passes __LINE__ of aes.c; the line numbers are written out here.
#define LTC_ARGCHK(x, line) if (!(x)) { crypt_argchk_2(#x, "src\\ciphers\\aes\\aes.c", line); }

extern const ulong32 rijndael_ecb_encrypt_data[256];  // TE0
extern const ulong32 rijndael_ecb_encrypt_data_2[256];  // TE1
extern const ulong32 rijndael_ecb_encrypt_data_3[256];  // TE2
extern const ulong32 rijndael_ecb_encrypt_data_4[256];  // TE3
extern const ulong32 rijndael_setup_data[256];  // Te4_0
extern const ulong32 rijndael_setup_data_2[256];  // Te4_1
extern const ulong32 rijndael_setup_data_3[256];  // Te4_2
extern const ulong32 rijndael_setup_data_4[256];  // Te4_3

#define Te0(x) rijndael_ecb_encrypt_data[x]
#define Te1(x) rijndael_ecb_encrypt_data_2[x]
#define Te2(x) rijndael_ecb_encrypt_data_3[x]
#define Te3(x) rijndael_ecb_encrypt_data_4[x]

#define byte(x, n) ((unsigned char)((x) >> (8 * (n))))

#define LOAD32H(x, y) do { x = ((ulong32)((y)[0] & 255) << 24) | ((ulong32)((y)[1] & 255) << 16) | ((ulong32)((y)[2] & 255) << 8) | ((ulong32)((y)[3] & 255)); } while (0)
#define STORE32H(x, y) do { (y)[0] = (unsigned char)(((x) >> 24) & 255); (y)[1] = (unsigned char)(((x) >> 16) & 255); (y)[2] = (unsigned char)(((x) >> 8) & 255); (y)[3] = (unsigned char)((x) & 255); } while (0)

int rijndael_ecb_encrypt_2(const unsigned char* pt, unsigned char* ct, symmetric_key* skey)
{
    ulong32 s0, s1, s2, s3, t0, t1, t2, t3, *rk;
    int Nr, r;

    LTC_ARGCHK(pt != NULL, 294);
    LTC_ARGCHK(ct != NULL, 295);
    LTC_ARGCHK(skey != NULL, 296);

    Nr = skey->rijndael.Nr;
    rk = skey->rijndael.eK;

    // map byte array block to cipher state and add initial round key
    LOAD32H(s0, pt); s0 ^= rk[0];
    LOAD32H(s1, pt + 4); s1 ^= rk[1];
    LOAD32H(s2, pt + 8); s2 ^= rk[2];
    LOAD32H(s3, pt + 12); s3 ^= rk[3];

    // Nr - 1 full rounds
    r = Nr >> 1;
    for (;;) {
        t0 = Te0(byte(s0, 3)) ^ Te1(byte(s1, 2)) ^ Te2(byte(s2, 1)) ^ Te3(byte(s3, 0)) ^ rk[4];
        t1 = Te0(byte(s1, 3)) ^ Te1(byte(s2, 2)) ^ Te2(byte(s3, 1)) ^ Te3(byte(s0, 0)) ^ rk[5];
        t2 = Te0(byte(s2, 3)) ^ Te1(byte(s3, 2)) ^ Te2(byte(s0, 1)) ^ Te3(byte(s1, 0)) ^ rk[6];
        t3 = Te0(byte(s3, 3)) ^ Te1(byte(s0, 2)) ^ Te2(byte(s1, 1)) ^ Te3(byte(s2, 0)) ^ rk[7];

        rk += 8;
        if (--r == 0) {
            break;
        }

        s0 = Te0(byte(t0, 3)) ^ Te1(byte(t1, 2)) ^ Te2(byte(t2, 1)) ^ Te3(byte(t3, 0)) ^ rk[0];
        s1 = Te0(byte(t1, 3)) ^ Te1(byte(t2, 2)) ^ Te2(byte(t3, 1)) ^ Te3(byte(t0, 0)) ^ rk[1];
        s2 = Te0(byte(t2, 3)) ^ Te1(byte(t3, 2)) ^ Te2(byte(t0, 1)) ^ Te3(byte(t1, 0)) ^ rk[2];
        s3 = Te0(byte(t3, 3)) ^ Te1(byte(t0, 2)) ^ Te2(byte(t1, 1)) ^ Te3(byte(t2, 0)) ^ rk[3];
    }

    // apply last round and map cipher state to byte array block
    s0 = (rijndael_setup_data_4[byte(t0, 3)]) ^ (rijndael_setup_data_3[byte(t1, 2)]) ^ (rijndael_setup_data_2[byte(t2, 1)]) ^ (rijndael_setup_data[byte(t3, 0)]) ^ rk[0];
    STORE32H(s0, ct);
    s1 = (rijndael_setup_data_4[byte(t1, 3)]) ^ (rijndael_setup_data_3[byte(t2, 2)]) ^ (rijndael_setup_data_2[byte(t3, 1)]) ^ (rijndael_setup_data[byte(t0, 0)]) ^ rk[1];
    STORE32H(s1, ct + 4);
    s2 = (rijndael_setup_data_4[byte(t2, 3)]) ^ (rijndael_setup_data_3[byte(t3, 2)]) ^ (rijndael_setup_data_2[byte(t0, 1)]) ^ (rijndael_setup_data[byte(t1, 0)]) ^ rk[2];
    STORE32H(s2, ct + 8);
    s3 = (rijndael_setup_data_4[byte(t3, 3)]) ^ (rijndael_setup_data_3[byte(t0, 2)]) ^ (rijndael_setup_data_2[byte(t1, 1)]) ^ (rijndael_setup_data[byte(t2, 0)]) ^ rk[3];
    STORE32H(s3, ct + 12);

    return CRYPT_OK;
}
}   // namespace ns_rijndael_ecb_encrypt
#pragma pop_macro("LOAD32H")
#pragma pop_macro("LTC_ARGCHK")
#pragma pop_macro("STORE32H")
#pragma pop_macro("Te0")
#pragma pop_macro("Te1")
#pragma pop_macro("Te2")
#pragma pop_macro("Te3")
#pragma pop_macro("byte")

// @f4 0x1426d5310
#pragma push_macro("LOAD32H")
#pragma push_macro("LTC_BYTE")
#pragma push_macro("STORE32H")
namespace ns_rijndael_ecb_decrypt {
extern "C" {

void crypt_argchk_2(const char* v, const char* s, int d);

extern const uint32_t rijndael_ecb_decrypt_data[256];
extern const uint32_t str_RRRR_jjjj[256];
extern const uint32_t rijndael_ecb_decrypt_data_2[256];
extern const uint32_t rijndael_ecb_decrypt_data_3[256];
extern const uint32_t rijndael_ecb_decrypt_data_4[256];

struct rijndael_key {
    uint32_t eK[60];
    uint32_t dK[60];
    int Nr;
};

union symmetric_key {
    struct rijndael_key rijndael;
};

#define LTC_BYTE(x, n) ((unsigned char)(((x) >> (8 * (n))) & 255))
#define LOAD32H(x, y) ((x) = (((uint32_t)((y)[0] & 255) << 24) | ((uint32_t)((y)[1] & 255) << 16) | ((uint32_t)((y)[2] & 255) << 8) | ((uint32_t)((y)[3] & 255))))
#define STORE32H(x, y) do { (y)[0] = (unsigned char)(((x) >> 24) & 255); (y)[1] = (unsigned char)(((x) >> 16) & 255); (y)[2] = (unsigned char)(((x) >> 8) & 255); (y)[3] = (unsigned char)((x) & 255); } while (0)

// src: PDB 1.10.155
int rijndael_ecb_decrypt(const unsigned char* ct, unsigned char* pt, symmetric_key* skey) {
    uint32_t s0, s1, s2, s3, t0, t1, t2, t3;
    const uint32_t* rk;
    int r;

    if (!(pt != 0)) {
        crypt_argchk_2("pt != NULL", "src\\ciphers\\aes\\aes.c", 473);
    }
    if (!(ct != 0)) {
        crypt_argchk_2("ct != NULL", "src\\ciphers\\aes\\aes.c", 474);
    }
    if (!(skey != 0)) {
        crypt_argchk_2("skey != NULL", "src\\ciphers\\aes\\aes.c", 475);
    }

    rk = skey->rijndael.dK;

    LOAD32H(s0, ct);      s0 ^= rk[0];
    LOAD32H(s1, ct + 4);  s1 ^= rk[1];
    LOAD32H(s2, ct + 8);  s2 ^= rk[2];
    LOAD32H(s3, ct + 12); s3 ^= rk[3];

    r = skey->rijndael.Nr >> 1;
    for (;;) {
        t0 = rijndael_ecb_decrypt_data[LTC_BYTE(s0, 3)] ^
             rijndael_ecb_decrypt_data_2[LTC_BYTE(s3, 2)] ^
             rijndael_ecb_decrypt_data_3[LTC_BYTE(s2, 1)] ^
             rijndael_ecb_decrypt_data_4[LTC_BYTE(s1, 0)] ^ rk[4];
        t1 = rijndael_ecb_decrypt_data[LTC_BYTE(s1, 3)] ^
             rijndael_ecb_decrypt_data_2[LTC_BYTE(s0, 2)] ^
             rijndael_ecb_decrypt_data_3[LTC_BYTE(s3, 1)] ^
             rijndael_ecb_decrypt_data_4[LTC_BYTE(s2, 0)] ^ rk[5];
        t2 = rijndael_ecb_decrypt_data[LTC_BYTE(s2, 3)] ^
             rijndael_ecb_decrypt_data_2[LTC_BYTE(s1, 2)] ^
             rijndael_ecb_decrypt_data_3[LTC_BYTE(s0, 1)] ^
             rijndael_ecb_decrypt_data_4[LTC_BYTE(s3, 0)] ^ rk[6];
        t3 = rijndael_ecb_decrypt_data[LTC_BYTE(s3, 3)] ^
             rijndael_ecb_decrypt_data_2[LTC_BYTE(s2, 2)] ^
             rijndael_ecb_decrypt_data_3[LTC_BYTE(s1, 1)] ^
             rijndael_ecb_decrypt_data_4[LTC_BYTE(s0, 0)] ^ rk[7];

        rk += 8;
        if (--r == 0) {
            break;
        }

        s0 = rijndael_ecb_decrypt_data[LTC_BYTE(t0, 3)] ^
             rijndael_ecb_decrypt_data_2[LTC_BYTE(t3, 2)] ^
             rijndael_ecb_decrypt_data_3[LTC_BYTE(t2, 1)] ^
             rijndael_ecb_decrypt_data_4[LTC_BYTE(t1, 0)] ^ rk[0];
        s1 = rijndael_ecb_decrypt_data[LTC_BYTE(t1, 3)] ^
             rijndael_ecb_decrypt_data_2[LTC_BYTE(t0, 2)] ^
             rijndael_ecb_decrypt_data_3[LTC_BYTE(t3, 1)] ^
             rijndael_ecb_decrypt_data_4[LTC_BYTE(t2, 0)] ^ rk[1];
        s2 = rijndael_ecb_decrypt_data[LTC_BYTE(t2, 3)] ^
             rijndael_ecb_decrypt_data_2[LTC_BYTE(t1, 2)] ^
             rijndael_ecb_decrypt_data_3[LTC_BYTE(t0, 1)] ^
             rijndael_ecb_decrypt_data_4[LTC_BYTE(t3, 0)] ^ rk[2];
        s3 = rijndael_ecb_decrypt_data[LTC_BYTE(t3, 3)] ^
             rijndael_ecb_decrypt_data_2[LTC_BYTE(t2, 2)] ^
             rijndael_ecb_decrypt_data_3[LTC_BYTE(t1, 1)] ^
             rijndael_ecb_decrypt_data_4[LTC_BYTE(t0, 0)] ^ rk[3];
    }

    s0 = (str_RRRR_jjjj[LTC_BYTE(t0, 3)] & 0xff000000U) ^
         (str_RRRR_jjjj[LTC_BYTE(t3, 2)] & 0x00ff0000U) ^
         (str_RRRR_jjjj[LTC_BYTE(t2, 1)] & 0x0000ff00U) ^
         (str_RRRR_jjjj[LTC_BYTE(t1, 0)] & 0x000000ffU) ^ rk[0];
    STORE32H(s0, pt);

    s1 = (str_RRRR_jjjj[LTC_BYTE(t1, 3)] & 0xff000000U) ^
         (str_RRRR_jjjj[LTC_BYTE(t0, 2)] & 0x00ff0000U) ^
         (str_RRRR_jjjj[LTC_BYTE(t3, 1)] & 0x0000ff00U) ^
         (str_RRRR_jjjj[LTC_BYTE(t2, 0)] & 0x000000ffU) ^ rk[1];
    STORE32H(s1, pt + 4);

    s2 = (str_RRRR_jjjj[LTC_BYTE(t2, 3)] & 0xff000000U) ^
         (str_RRRR_jjjj[LTC_BYTE(t1, 2)] & 0x00ff0000U) ^
         (str_RRRR_jjjj[LTC_BYTE(t0, 1)] & 0x0000ff00U) ^
         (str_RRRR_jjjj[LTC_BYTE(t3, 0)] & 0x000000ffU) ^ rk[2];
    STORE32H(s2, pt + 8);

    s3 = (str_RRRR_jjjj[LTC_BYTE(t3, 3)] & 0xff000000U) ^
         (str_RRRR_jjjj[LTC_BYTE(t2, 2)] & 0x00ff0000U) ^
         (str_RRRR_jjjj[LTC_BYTE(t1, 1)] & 0x0000ff00U) ^
         (str_RRRR_jjjj[LTC_BYTE(t0, 0)] & 0x000000ffU) ^ rk[3];
    STORE32H(s3, pt + 12);

    return 0;
}

}
}   // namespace ns_rijndael_ecb_decrypt
#pragma pop_macro("LOAD32H")
#pragma pop_macro("LTC_BYTE")
#pragma pop_macro("STORE32H")

// @f4 0x1426d5b30
namespace ns_rijndael_done {
// Does nothing (an empty override or callback).
void rijndael_done()
{
}
}   // namespace ns_rijndael_done

// @f4 0x1426d5b40
namespace ns_rijndael_keysize {
extern "C" void crypt_argchk_2(const char* msg, const char* file, int line);

extern "C" int rijndael_keysize(int* keysize)
{
    if (keysize == nullptr) {
        crypt_argchk_2("keysize != NULL", "src\\ciphers\\aes\\aes.c", 0x2e3);
    }
    int eax = *keysize;
    if (eax < 0x10) {
        return 3;
    }
    if (eax < 0x18) {
        *keysize = 0x10;
        return 0;
    }
    if (eax < 0x20) {
        *keysize = 0x18;
        return 0;
    }
    *keysize = 0x20;
    return 0;
}
}   // namespace ns_rijndael_keysize

// @f4 0x1426d6dc0
namespace ns_std_vector_Reallocate_33 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t bytes);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* memory);
struct Record { char storage[0x4f0]; };
struct RecordAllocator {};
struct MoveTag {};
void std_Uninit_move_27(Record* first, Record* last, Record* destination, RecordAllocator&, Record*, MoveTag);
void std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_MediaImage(Record* first, Record* last, RecordAllocator&, MoveTag);
struct RecordVector {
    Record* first;
    Record* last;
    Record* end;
    void std_vector_Reallocate_33(size_t capacity);
};
void RecordVector::std_vector_Reallocate_33(size_t capacity) {
    Record* replacement = static_cast<Record*>(bnet_impl_Memory_s_allocator(capacity * sizeof(Record)));
    try {
        RecordAllocator allocator;
        MoveTag tag;
        std_Uninit_move_27(first, last, replacement, allocator, 0, tag);
    } catch (...) {
        bnet_impl_detail_ToValue_ctor_helper(replacement);
        throw;
    }
    size_t count = last - first;
    if (first) {
        RecordAllocator allocator;
        MoveTag tag;
        std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_MediaImage(first, last, allocator, tag);
        bnet_impl_detail_ToValue_ctor_helper(first);
    }
    end = replacement + capacity;
    last = replacement + count;
    first = replacement;
}
}   // namespace ns_std_vector_Reallocate_33

// @f4 0x1426d6ea0
namespace ns_std_vector_Reallocate_34 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);


struct FixedString {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[304];
    FixedString(FixedString&& source);

    ~FixedString() {
        if (first) {
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }
};
struct Element {
    FixedString text;
    unsigned int field150;
    unsigned long long field158;
    unsigned int field160;
    unsigned long long field168;
    unsigned long long field170;
};
static_assert(sizeof(Element) == 376, "record stride");
struct StringAllocator {};
struct MoveTag {};
Element* std_Uninit_move_28(Element* first, Element* last,
    Element* destination, StringAllocator& alloc, Element*, MoveTag);

inline Element* MoveRange(Element* begin, Element* end, Element* out) {
    StringAllocator alloc;
    MoveTag tag;
    return std_Uninit_move_28(begin,end,out,alloc,nullptr,tag);
}
struct Vector {
    Element* first;
    Element* last;
    Element* limit;
    void std_vector_Reallocate_34(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector::std_vector_Reallocate_34(size_t count) {
    Element* replacement = static_cast<Element*>(bnet_impl_Memory_s_allocator(count * sizeof(Element)));
    try {
        MoveRange(first,last,replacement);
    } catch (...) {
        bnet_impl_detail_ToValue_ctor_helper(replacement);
        throw;
    }
    size_t previousSize = last - first;
    if (first) {
        Element* stop = last;
        for (Element* item = first; item != stop; ++item)
            if (item) item->~Element();
        bnet_impl_detail_ToValue_ctor_helper(first);
    }
    limit = replacement + count;
    last = replacement + previousSize;
    first = replacement;
}
}   // namespace ns_std_vector_Reallocate_34

// @f4 0x1426d6fb0
namespace ns_std_vector_Reallocate_35 {
// src: reasoned (VS2012 std::vector<T>::_Reallocate for a 0x1C0-byte element, inlined into a bnet translation unit)
// Grows the storage: moves the elements into a new block from the unit's allocation hook, destroys the old ones and
// frees the old block.

extern void* (*bnet_impl_Memory_s_allocator)(size_t aSize);   // the unit's allocation hook
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apBlock);    // the unit's free hook

// The 0x1C0-byte element of the vector (layout not needed here).
struct _Elem_142623e80
{
    char bytes[0x1c0];
};

// Destroys [first, last) of the vector (the vector's _Destroy member).
void DestroyRange(void* apVector, _Elem_142623e80* apFirst, _Elem_142623e80* apLast);

struct _Nonscalar_ptr_iterator_tag
{
};

// The allocator of the vector, forwarding to the hooks.
struct Elem1C0Allocator
{
    _Elem_142623e80* allocate(size_t aCount) { return (_Elem_142623e80*)bnet_impl_Memory_s_allocator(aCount * sizeof(_Elem_142623e80)); }
    void deallocate(_Elem_142623e80* apBlock, size_t) { bnet_impl_detail_ToValue_ctor_helper(apBlock); }
};

inline _Nonscalar_ptr_iterator_tag _Ptr_cat(_Elem_142623e80*&, _Elem_142623e80*&)
{
    _Nonscalar_ptr_iterator_tag _Cat;
    return _Cat;
}

// std::_Uninit_move<_Elem*, _Elem*, Elem1C0Allocator, _Elem>
_Elem_142623e80* std_Uninit_move_29(_Elem_142623e80* _First, _Elem_142623e80* _Last, _Elem_142623e80* _Dest,
                               Elem1C0Allocator& _Al, _Elem_142623e80* _Valty, _Nonscalar_ptr_iterator_tag _Tag);

class Elem1C0Vector
{
public:
    void _Reallocate(size_t _Count);

    _Elem_142623e80* _Myfirst;   // 00
    _Elem_142623e80* _Mylast;    // 08
    _Elem_142623e80* _Myend;     // 10
};

void Elem1C0Vector::_Reallocate(size_t _Count)
{
    Elem1C0Allocator _Al;
    _Elem_142623e80* _Ptr = _Al.allocate(_Count);

    try {
        std_Uninit_move_29(_Myfirst, _Mylast, _Ptr, _Al, (_Elem_142623e80*)0, _Ptr_cat(_Myfirst, _Ptr));
    } catch (...) {
        _Al.deallocate(_Ptr, _Count);
        throw;
    }

    size_t _Size = _Mylast - _Myfirst;
    if (_Myfirst != 0) {
        DestroyRange(this, _Myfirst, _Mylast);
        _Al.deallocate(_Myfirst, _Myend - _Myfirst);
    }

    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace ns_std_vector_Reallocate_35

// @f4 0x1426d7080
namespace ns_std_vector_Reserve_59 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x4f0];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
size_t std_vector_Grow_to_17(Vector* vector, size_t count);
void std_vector_Reallocate_33(Vector* vector, size_t capacity);

// Makes room for count more 0x4f0-byte elements (growth from std_vector_Grow_to_17, reallocation by std_vector_Reallocate_33).
void std_vector_Reserve_47(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x33D91D2A2067B2 - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_33(vector, std_vector_Grow_to_17(vector, size + count));
    }
}
}   // namespace ns_std_vector_Reserve_59

// @f4 0x1426d7120
namespace ns_std_vector_Reserve_60 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x178];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
size_t std_vector_Grow_to_18(Vector* vector, size_t count);
void std_vector_Reallocate_34(Vector* vector, size_t capacity);

// Makes room for count more 0x178-byte elements (growth from std_vector_Grow_to_18, reallocation by std_vector_Reallocate_34).
void std_vector_Reserve_48(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0xAE4C415C9882B9 - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_34(vector, std_vector_Grow_to_18(vector, size + count));
    }
}
}   // namespace ns_std_vector_Reserve_60

// @f4 0x1426d71c0
namespace ns_std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Reserve_u_int64 {
// 448-byte vector element; its fields are not used here.
struct Record
{
    uint8_t bytes[0x1c0];
};

// std::vector<Record> storage (first, last, end of capacity).
struct RecordVector
{
    Record* first;
    Record* last;
    Record* end;

    size_t size() const { return last - first; }
    size_t max_size() const { return static_cast<size_t>(-1) / sizeof(Record); }
    size_t unused_capacity() const { return end - last; }

    size_t std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Grow_to(size_t count);  // grow-to
    void std_vector_Reallocate_35(size_t count);    // reallocate
    void std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Reserve_u_int64(size_t count);
};

// Reserve: make room for count more elements, growing geometrically.
void RecordVector::std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Reserve_u_int64(size_t count)
{
    if (unused_capacity() < count)
    {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_35(std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Grow_to(size() + count));
    }
}
}   // namespace ns_std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Reserve_u_int64

// @f4 0x1426d7400
namespace ns_std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_data_void {
// Returns the record's leading word.
void* std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_data_void(void** record)
{
    return *record;
}
}   // namespace ns_std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_data_void

// @f4 0x1426d7410
namespace ns_std_vector_data_2 {
void* std_vector_data_2(void** slot)
{
    return *slot;
}
}   // namespace ns_std_vector_data_2

// @f4 0x1426d7420
namespace ns_std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_data {
void* std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_data(void** slot)
{
    return *slot;
}
}   // namespace ns_std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_data

// @f4 0x1426d7680
namespace ns_std_vector_push_back_bnet_MediaImage {
struct FixedString_1426a9130 {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[72];
    FixedString_1426a9130(FixedString_1426a9130&& source);
    void bnet_impl_FixedString_70_1_1_bnet_impl_StdAllocator_char_dtor();
    ~FixedString_1426a9130() { bnet_impl_FixedString_70_1_1_bnet_impl_StdAllocator_char_dtor(); }
};
struct ContainerStorage {
    void* first;
    void* last;
    void* limit;
    size_t count;
    unsigned char local[0x488 - 32];
    ContainerStorage() : first(nullptr), last(nullptr), limit(nullptr) {}
    void std_vector_dtor_8();
    ~ContainerStorage() { std_vector_dtor_8(); }
};
struct ElementContainer : ContainerStorage {
    void bnet_impl_FixedVector_operator_assign_16(ElementContainer& source);
    ElementContainer(ElementContainer&& source) { count = 0; bnet_impl_FixedVector_operator_assign_16(source); }
};
struct Record {
    FixedString_1426a9130 name;
    ElementContainer elements;
    Record(Record&& source) : name(std::move(source.name)), elements(std::move(source.elements)) {}
};
static_assert(sizeof(Record) == 0x4f0, "record stride");
class ElementRecordVector {
public:
    Record* first;
    Record* last;
    Record* limit;

    void std_vector_Reserve_47(size_t extra);
    void push_back(Record&& entry);
};

// src: vector storage, reserve call, alias handling and placement construction verified against the target.
void ElementRecordVector::push_back(Record&& entry)
{
    std::allocator<Record> allocator;
    if (&entry < last && first <= &entry) {
        size_t index = &entry - first;
        if (last == limit)
            std_vector_Reserve_47(1);
        std::allocator_traits<std::allocator<Record> >::construct(allocator, last, std::move(first[index]));
    } else {
        if (last == limit)
            std_vector_Reserve_47(1);
        std::allocator_traits<std::allocator<Record> >::construct(allocator, last, std::move(entry));
    }
    ++last;
}
}   // namespace ns_std_vector_push_back_bnet_MediaImage

// @f4 0x1426d77a0
namespace ns_std_vector_push_back_bnet_MediaImageFile {
// src: PDB 1.10.155

struct Item;
void bnet_MediaImageFile_ctor(Item* dst, const Item* src);
void std_vector_Reserve_48(void* self, size_t count);

struct Item {
    uint8_t unk00[0x178];
    Item(const Item& o) { bnet_MediaImageFile_ctor(this, &o); }
};

struct Vec {
    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;

    void construct(Item* _Ptr, const Item& _Val) {
        void* _Vptr = _Ptr;
        ::new (_Vptr) Item(_Val);
    }
    void push_back(const Item& _Val);
};

void Vec::push_back(const Item& _Val)
{
    if (&_Val < _Mylast && _Myfirst <= &_Val) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            std_vector_Reserve_48(this, 1);
        }
        const Item& _Ref = _Myfirst[_Idx];
        construct(_Mylast, _Ref);
    } else {
        if (_Mylast == _Myend) {
            std_vector_Reserve_48(this, 1);
        }
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}
}   // namespace ns_std_vector_push_back_bnet_MediaImageFile

// @f4 0x1426d7870
namespace ns_std_vector_push_back_bnet_MediaLink {
// The two string sizes follow from the field offsets and the vector stride.
// Their move constructor names are bound in the shared symbol map.
struct FixedString_1426a9130 {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[72];
    FixedString_1426a9130(FixedString_1426a9130&& other);
    ~FixedString_1426a9130();
};
struct FixedString_1426a8e00 {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[304];
    FixedString_1426a8e00(FixedString_1426a8e00&& other);
};
struct TextValue {
    FixedString_1426a8e00 data;
    TextValue(TextValue&& other) : data(std::move(other.data)) {}
};
struct TextEntry {
    FixedString_1426a9130 key;
    unsigned int value;
    TextValue text;

    TextEntry(TextEntry&& other)
        : key(std::move(other.key)), value(other.value), text(std::move(other.text)) {}
};
static_assert(sizeof(TextEntry) == 448, "text entry stride");

class TextEntryVector {
public:
    TextEntry* first;
    TextEntry* last;
    TextEntry* limit;

    void std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Reserve_u_int64(size_t extra);
    void push_back(TextEntry&& entry);
};

// src: vector storage, reserve call, alias handling and placement construction verified against the target.
void TextEntryVector::push_back(TextEntry&& entry)
{
    std::allocator<TextEntry> allocator;
    if (&entry < last && first <= &entry) {
        size_t index = &entry - first;
        if (last == limit)
            std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Reserve_u_int64(1);
        std::allocator_traits<std::allocator<TextEntry> >::construct(allocator, last, std::move(first[index]));
    } else {
        if (last == limit)
            std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Reserve_u_int64(1);
        std::allocator_traits<std::allocator<TextEntry> >::construct(allocator, last, std::move(entry));
    }
    ++last;
}
}   // namespace ns_std_vector_push_back_bnet_MediaLink

// @f4 0x1426d7980
namespace ns_std_vector_reserve_61 {
struct _1426d7980_Item {
    uint8_t data[0x4f0];
};

extern "C" void __fastcall std_vector_Reallocate_33(void* v, size_t n);


struct _1426d7980_Vec {
    _1426d7980_Item* first;
    _1426d7980_Item* last;
    _1426d7980_Item* end;

    // src: reasoned name
    void Reserve(size_t n);
};


// Reserves capacity for at least n elements if below current capacity.
void _1426d7980_Vec::Reserve(size_t n) {
    if (static_cast<size_t>(end - first) < n) {
        if (n > 0x33d91d2a2067b2ull) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_33(this, n);
    }
}
}   // namespace ns_std_vector_reserve_61

// @f4 0x1426d79e0
namespace ns_std_vector_reserve_62 {
struct VectorElement
{
    uint8_t serializedState[376];
};

struct ElementVector
{
    VectorElement* begin;
    VectorElement* end;
    VectorElement* capacityEnd;
};

void std_vector_Reallocate_34(ElementVector* vector, size_t capacity);

void std_vector_reserve_49(ElementVector* vector, size_t capacity)
{
    if (static_cast<size_t>(vector->capacityEnd - vector->begin) < capacity)
    {
        if (capacity > static_cast<size_t>(-1) / sizeof(VectorElement))
            std::_Xlength_error("vector<T> too long");
        return std_vector_Reallocate_34(vector, capacity);
    }
}
}   // namespace ns_std_vector_reserve_62

// @f4 0x1426d7a40
namespace ns_std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_reserve {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    char* f00;          // +0x00
    char* f08;          // +0x08
    char* f10;          // +0x10
};

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char*);
}

extern void std_vector_Reallocate_35(void*, uint64_t);

void std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_reserve(Cls* self, uint64_t p2)
{
    int64_t span = self->f10 - self->f00;
    int64_t count = span / 448;
    if ((uint64_t)count >= p2) {
        return;
    }
    if (p2 > 0x92492492492492ULL) {
        std::_Xlength_error("vector<T> too long");
    }
    std_vector_Reallocate_35(self, p2);
}
}   // namespace ns_std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_reserve

// @f4 0x1426daf00
namespace ns_std_Alloc_construct_Fn_38 {
// src: placeholder name std_Alloc_construct_Fn_38 (no PDB entry for this address)
// Construct one element in place (placement new, so the slot is null-tested).
void bnet_LegalDocument_ctor_bnet_LegalDocument(void *dst, void *src);

struct Element {
	Element(Element &other) { bnet_LegalDocument_ctor_bnet_LegalDocument(this, &other); }
};

void std_Alloc_construct_Fn_38(void *allocator, void *unused, Element *ptr, Element *value)
{
	::new (static_cast<void *>(ptr)) Element(*value);
}
}   // namespace ns_std_Alloc_construct_Fn_38

// @f4 0x1426daf30
namespace ns_std_vector_Umove_bnet_LegalDocument_bnet_LegalDocument_bnet_LegalDocument {
struct Tag
{
};
void std_Uninit_move_40(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_bnet_LegalDocument_bnet_LegalDocument_bnet_LegalDocument(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_40(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace ns_std_vector_Umove_bnet_LegalDocument_bnet_LegalDocument_bnet_LegalDocument

// @f4 0x1426daf70
namespace ns_std_Uninit_move_44 {
// Uninitialized copy of 0x128-byte elements with exception rollback via bnet_LegalDocument_dtor.

struct Elem;
extern void bnet_LegalDocument_ctor_bnet_LegalDocument(Elem* self, const Elem* other);
extern void bnet_LegalDocument_dtor(Elem* self);

struct Elem
{
    Elem(const Elem& other) { bnet_LegalDocument_ctor_bnet_LegalDocument(this, &other); }
    char pad00[0x128];
};

Elem* std_Uninit_move_40(Elem* first, Elem* last, Elem* dest)
{
    Elem* next = dest;
    try
    {
        for (; first != last; ++dest, ++first)
            new (static_cast<void*>(dest)) Elem(*first);
    }
    catch (...)
    {
        for (; next != dest; ++next)
            if (next)
                bnet_LegalDocument_dtor(next);
        throw;
    }
    return dest;
}
}   // namespace ns_std_Uninit_move_44

// @f4 0x1426dafd0
namespace ns_std_Uninitialized_move_41 {
// std_Uninitialized_move_35: passes its four arguments on to std_Uninit_move_40 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_40(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_35(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag tag;
    std_Uninit_move_40(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_41

// @f4 0x1426db010
namespace ns_std_Wrap_alloc_construct_bnet_LegalDocument_bnet_LegalDocument {
// src: PC_PDB_2019 0x1426db010 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void bnet_LegalDocument_ctor_bnet_LegalDocument(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { bnet_LegalDocument_ctor_bnet_LegalDocument(this, &other); }
};

void std_Wrap_alloc_construct_bnet_LegalDocument_bnet_LegalDocument(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace ns_std_Wrap_alloc_construct_bnet_LegalDocument_bnet_LegalDocument

// @f4 0x1426db040
namespace ns_std_allocator_traits_construct_36 {
// std_allocator_traits_construct_36: placement copy-constructs an object into storage the caller
// provides. The copy constructor is out of line at 0x1426db1b0.
struct _bnet_LegalDocument_ctor_bnet_LegalDocument
{
    int unk00;

    _bnet_LegalDocument_ctor_bnet_LegalDocument(const _bnet_LegalDocument_ctor_bnet_LegalDocument& src);
};

void std_allocator_traits_construct_36(void* unused, _bnet_LegalDocument_ctor_bnet_LegalDocument* dest, const _bnet_LegalDocument_ctor_bnet_LegalDocument* src)
{
    new (dest) _bnet_LegalDocument_ctor_bnet_LegalDocument(*src);
}
}   // namespace ns_std_allocator_traits_construct_36

// @f4 0x1426db730
namespace ns_std_vector_Grow_to_28 {
size_t std_vector_Grow_to_28(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 296);
    const size_t maxSize = 0xdd67c8a60dd67cULL;
    if (maxSize - cap / 2 < cap) {
        cap = 0;
    } else {
        cap += cap / 2;
    }
    if (cap < count) {
        cap = count;
    }
    return cap;
}
}   // namespace ns_std_vector_Grow_to_28

// @f4 0x1426db790
namespace ns_std_vector_Inside_bnet_LegalDocument {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_Inside_bnet_LegalDocument(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace ns_std_vector_Inside_bnet_LegalDocument

// @f4 0x1426db7b0
namespace ns_std_vector_Orphan_range_bnet_LegalDocument_bnet_LegalDocument {
// Does nothing (an empty override or callback).
void std_vector_Orphan_range_bnet_LegalDocument_bnet_LegalDocument()
{
}
}   // namespace ns_std_vector_Orphan_range_bnet_LegalDocument_bnet_LegalDocument

// @f4 0x1426db7c0
namespace ns_std_vector_Reallocate_36 {
// std_vector_Reallocate_36: reserve-like operation on a three-pointer vector.
// src: reasoned from staging obj f4blk_o2.cpp (bnet::HttpRequestSlot vector reserve).
extern "C" {
    extern void* (*bnet_impl_Memory_s_allocator)(unsigned long long);
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
}

namespace bnet { namespace _impl {
class HttpRequestSlot {
public:
    HttpRequestSlot(HttpRequestSlot&&);
    ~HttpRequestSlot();
    char pad[0x128];
};
}}

namespace std_Uninit_move_40 {
template <class T> class StdAllocator : public std::allocator<T> {
public:
    StdAllocator() throw() {}
};
}

struct Vec { char* m0; char* m1; char* m2; };
typedef bnet::_impl::HttpRequestSlot Elem;
typedef std_Uninit_move_40::StdAllocator<Elem> ElemAlloc;
typedef std::_Wrap_alloc<ElemAlloc> ElemWrap;

extern template Elem* std::_Uninit_move<Elem*, Elem*, ElemAlloc, Elem>(
    Elem*, Elem*, Elem*, ElemWrap&, Elem*, std::_Nonscalar_ptr_iterator_tag);

template <class OutIt, class Alloc>
OutIt MoveRange(Elem* first, Elem* last, OutIt dst, Alloc& al, Elem* end, std::_Nonscalar_ptr_iterator_tag tag)
{
    return std::_Uninit_move(first, last, dst, al, end, tag);
}

void std_vector_Reallocate_36(Vec* v, long long count)
{
    long long bytes = count * 0x128;
    char* p = (char*)bnet_impl_Memory_s_allocator(bytes);
    std::_Nonscalar_ptr_iterator_tag tag;
    ElemWrap al;
    try {
        MoveRange((Elem*)v->m0, (Elem*)v->m1, (Elem*)p, al, (Elem*)0, tag);
    } catch (...) {
        bnet_impl_detail_ToValue_ctor_helper(p);
        throw;
    }
    char* last = v->m1;
    char* first = v->m0;
    long long n = (last - first) / 0x128;
    if (first) {
        if (first != last) {
            Elem* cur = (Elem*)first;
            Elem* end = (Elem*)last;
            do {
                if (cur) cur->~HttpRequestSlot();
                ++cur;
            } while (cur != end);
        }
        bnet_impl_detail_ToValue_ctor_helper(v->m0);
    }
    v->m2 = (char*)(count * 0x128 + (size_t)p);
    v->m1 = (char*)(p + n * 0x128);
    v->m0 = p;
}

template Elem* MoveRange<Elem*, ElemWrap>(Elem*, Elem*, Elem*, ElemWrap&, Elem*, std::_Nonscalar_ptr_iterator_tag);
}   // namespace ns_std_vector_Reallocate_36

// @f4 0x1426db8b0
namespace ns_std_vector_Reserve_63 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x128];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
size_t std_vector_Grow_to_28(Vector* vector, size_t count);
void std_vector_Reallocate_36(Vector* vector, size_t capacity);

// Makes room for count more 0x128-byte elements (growth from std_vector_Grow_to_28, reallocation by std_vector_Reallocate_36).
void std_vector_Reserve_50(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0xDD67C8A60DD67C - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_36(vector, std_vector_Grow_to_28(vector, size + count));
    }
}
}   // namespace ns_std_vector_Reserve_63

// @f4 0x1426db980
namespace ns_std_vector_Xlen_28 {
// std_vector_Xlen_28: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_28()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace ns_std_vector_Xlen_28

// @f4 0x1426dbb80
namespace ns_std_vector_push_back_bnet_LegalDocument {
// src: PDB 1.10.155

struct Item;
void bnet_LegalDocument_ctor_bnet_LegalDocument(Item* dst, const Item* src);
void std_vector_Reserve_50(void* self, size_t count);

struct Item {
    uint8_t unk00[0x128];
    Item(const Item& o) { bnet_LegalDocument_ctor_bnet_LegalDocument(this, &o); }
};

struct Vec {
    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;

    void construct(Item* _Ptr, const Item& _Val) {
        void* _Vptr = _Ptr;
        ::new (_Vptr) Item(_Val);
    }
    void push_back(const Item& _Val);
};

void Vec::push_back(const Item& _Val)
{
    if (&_Val < _Mylast && _Myfirst <= &_Val) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            std_vector_Reserve_50(this, 1);
        }
        const Item& _Ref = _Myfirst[_Idx];
        construct(_Mylast, _Ref);
    } else {
        if (_Mylast == _Myend) {
            std_vector_Reserve_50(this, 1);
        }
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}
}   // namespace ns_std_vector_push_back_bnet_LegalDocument

// @f4 0x1426dbca0
namespace ns_std_vector_reserve_64 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x128];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_Reallocate_36(Vector* vector, size_t count);

// Reserves room for count 0x128-byte elements.
void std_vector_reserve_51(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0xDD67C8A60DD67C) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_36(vector, count);
    }
}
}   // namespace ns_std_vector_reserve_64

// @f4 0x1426dcd80
namespace ns_std_Do_enable_bnet_InternalUser_bnet_InternalUser {
// src: reasoned name bnet::InternalUser::_Do_enable (std::_Do_enable)

typedef struct {
    char pad[4];
    volatile long weaks;

    virtual void Destroy();
    virtual void DeleteThis();

    void IncWeak() {
        _InterlockedIncrement(&weaks);
    }

    void DecWeak() {
        if (_InterlockedDecrement(&weaks) == 0) {
            DeleteThis();
        }
    }
} RefCount;

typedef struct {
    void* ptr;
    RefCount* rep;
} WeakPtr;

void _Do_enable(void* ptr, WeakPtr* es, RefCount* refptr) {
    if (refptr) {
        refptr->IncWeak();
    }
    if (es->rep) {
        es->rep->DecWeak();
    }
    es->rep = refptr;
    es->ptr = ptr;
}
}   // namespace ns_std_Do_enable_bnet_InternalUser_bnet_InternalUser

// @f4 0x1426dce20
namespace ns_std_shared_ptr_bnet_InternalUser_Resetp0_bnet_InternalUser {
void std_Ptr_base_bnet_InternalUser_Reset0(void*, void*, void*);
void std_Do_enable_bnet_InternalUser_bnet_InternalUser(void*, void*, void*);

void std_shared_ptr_bnet_InternalUser_Resetp0_bnet_InternalUser(void* apArg1, void* apArg2, void* apArg3)
{
    std_Ptr_base_bnet_InternalUser_Reset0(apArg1, apArg2, apArg3);
    if (apArg2 != 0)
    {
        std_Do_enable_bnet_InternalUser_bnet_InternalUser(apArg2, apArg2, apArg3);
    }
}
}   // namespace ns_std_shared_ptr_bnet_InternalUser_Resetp0_bnet_InternalUser

// @f4 0x1426dce60
namespace ns_std_allocate_shared_bnet_InternalUser_bnet_impl_StdAllocator_void {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p);

struct WeakPtr;
struct RefCount;
void _Do_enable(void* apObject, WeakPtr* apWeak, RefCount* apRefCount);

namespace bnet
{
	namespace _impl
	{
		template <class T>
		class StdAllocator
		{
		public:
			typedef T value_type;
			typedef T* pointer;
			typedef const T* const_pointer;
			typedef T& reference;
			typedef const T& const_reference;
			typedef size_t size_type;
			typedef ptrdiff_t difference_type;

			template <class U>
			struct rebind
			{
				typedef StdAllocator<U> other;
			};

			StdAllocator() throw() {}
			template <class U>
			StdAllocator(const StdAllocator<U>&) throw() {}

			pointer allocate(size_type n)
			{
				return static_cast<pointer>(bnet_impl_Memory_s_allocator(n * sizeof(T)));
			}

			void deallocate(pointer p, size_type)
			{
				bnet_impl_detail_ToValue_ctor_helper(p);
			}

			void construct(pointer p, const T& val)
			{
				::new (static_cast<void*>(p)) T(val);
			}

			void destroy(pointer p)
			{
				p->~T();
			}

			size_type max_size() const throw()
			{
				return static_cast<size_type>(-1) / sizeof(T);
			}
		};

		template <>
		class StdAllocator<void>
		{
		public:
			typedef void value_type;
			typedef void* pointer;
			typedef const void* const_pointer;

			template <class U>
			struct rebind
			{
				typedef StdAllocator<U> other;
			};

			StdAllocator() throw() {}
			template <class U>
			StdAllocator(const StdAllocator<U>&) throw() {}
		};
	}

	struct Block64
	{
		uint64_t q0, q1, q2, q3, q4, q5, q6, q7;
	};

	struct Block512
	{
		Block64 b0, b1, b2, b3, b4, b5, b6, b7;
	};


	class InternalUser
	{
	public:
		InternalUser();

		Block512 f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10;
		uint64_t h0, h1, h2, h3, h4, h5;
	};
}

// std::allocate_shared<bnet::InternalUser, bnet::_impl::StdAllocator<void> > (body of the VC11 <memory> template; enable_shared_from_this hook written out)
std::shared_ptr<bnet::InternalUser> std_allocate_shared_bnet_InternalUser_bnet_impl_StdAllocator_void(const bnet::_impl::StdAllocator<void>& _Al_arg)
{
	typedef std::_Ref_count_obj_alloc<bnet::InternalUser, bnet::_impl::StdAllocator<void> > _Refoa;
	bnet::_impl::StdAllocator<void>::rebind<_Refoa>::other _Alref = _Al_arg;
	_Refoa* _Rx = _Alref.allocate(1);
	try
	{
		::new (_Rx) _Refoa(_Al_arg);
	}
	catch (...)
	{
		_Alref.deallocate(_Rx, 1);
		throw;
	}
	std::shared_ptr<bnet::InternalUser> _Ret;
	bnet::InternalUser* pObj = _Rx->_Getptr();
	_Ret._Resetp0(pObj, _Rx);
	if (pObj)
		_Do_enable(pObj, (WeakPtr*)pObj, (RefCount*)_Rx);
	return (_Ret);
}
}   // namespace ns_std_allocate_shared_bnet_InternalUser_bnet_impl_StdAllocator_void

// @f4 0x1426dd010
namespace ns_std_Ref_count_obj_alloc_ctor {
// src: RTTI — vftable ??_7?$_Ref_count_obj_alloc@VInternalUser@bnet@@V?$StdAllocator@X@_impl@2@@std@@6B@
// and the bnet::InternalUser constructor decoration both appear in the development-build symbol map.
namespace bnet {
class InternalUser {
public:
    InternalUser();
};
namespace _impl {
template <class T> class StdAllocator {};
}
}

namespace std {
class _Ref_count_base {
public:
    _Ref_count_base() : m_uses(1), m_weaks(1) {}
    virtual ~_Ref_count_base();
    long m_uses;
    long m_weaks;
};

template <class T, class A>
class _Ref_count_obj_alloc : public _Ref_count_base {
public:
    virtual ~_Ref_count_obj_alloc();
    // The forwarded construction argument is unused for InternalUser's nullary ctor,
    // but its presence reproduces the game's home-slot layout.
    _Ref_count_obj_alloc(int reserved);
private:
    unsigned char m_storage[sizeof(T)];
};

template <class T, class A>
_Ref_count_obj_alloc<T, A>::_Ref_count_obj_alloc(int reserved)
{
    ::new ((void*)m_storage) T();
}

template std::_Ref_count_obj_alloc<bnet::InternalUser, bnet::_impl::StdAllocator<void> >::_Ref_count_obj_alloc(int);

} // namespace std
}   // namespace ns_std_Ref_count_obj_alloc_ctor

// @f4 0x1426dd1e0
namespace ns_std_shared_ptr_bnet_InternalUser_operator_assign {
struct Foo { int x; };

typedef std::shared_ptr<Foo> FooPtr;

FooPtr& std_shared_ptr_bnet_InternalUser_operator_assign(FooPtr& left, FooPtr&& right)
{
    left = std::move(right);
    return left;
}
}   // namespace ns_std_shared_ptr_bnet_InternalUser_operator_assign

// @f4 0x1426dd280
namespace ns_std_Ref_count_obj_alloc_scalar_deleting_dtor {
struct DispatchReleaser { const void* dispatch; };
extern const char std_Ref_count_base_vftable[];
void operator_delete_void(DispatchReleaser* self);

DispatchReleaser* std_Ref_count_obj_alloc_scalar_deleting_dtor(DispatchReleaser* self, uint32_t flags)
{
    self->dispatch = std_Ref_count_base_vftable;
    if ((flags & 1) != 0) {
        operator_delete_void(self);
    }
    return self;
}
}   // namespace ns_std_Ref_count_obj_alloc_scalar_deleting_dtor

// @f4 0x1426dd3f0
namespace ns_std_Ref_count_obj_alloc_Delete_this {
struct Obj
{
    virtual void v0();
    virtual void v1();
    virtual void v2(uint32_t flags);
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p);

struct Holder
{
    void std_Ref_count_obj_alloc_Delete_this();
    Obj* ptr;
};

void std_Ref_count_obj_alloc_Delete_this(Obj* p)
{
    if (p)
        p->v2(0);
    bnet_impl_detail_ToValue_ctor_helper(p);
}
}   // namespace ns_std_Ref_count_obj_alloc_Delete_this

// @f4 0x1426dd420
namespace ns_std_Ref_count_obj_alloc_Destroy {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void bnet_InternalUser_dtor(void*);

void std_Ref_count_obj_alloc_Destroy(Object* apArg1)
{
    bnet_InternalUser_dtor(&apArg1->m10);
}
}   // namespace ns_std_Ref_count_obj_alloc_Destroy

// @f4 0x1426dd430
namespace ns_std_Ref_count_obj_alloc_Getptr {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* std_Ref_count_obj_alloc_Getptr(UnkObject* self) {
    return &self->unk10;
}
}   // namespace ns_std_Ref_count_obj_alloc_Getptr

// @f4 0x1426dd440
namespace ns_std_Ptr_base_bnet_InternalUser_Swap {
// src: reasoned name. Swaps two 16-byte values made of two pointers, second word first.
struct PointerPair {
    void* first;
    void* second;
};

template <class T> inline void Swap(T& x, T& y)
{
    T t = x;
    x = y;
    y = t;
}

void std_Ptr_base_bnet_InternalUser_Swap(PointerPair* a, PointerPair* b)
{
    Swap(a->second, b->second);
    Swap(a->first, b->first);
}
}   // namespace ns_std_Ptr_base_bnet_InternalUser_Swap

// @f4 0x1426dd4b0
namespace ns_std_shared_ptr_bnet_InternalUser_swap {
struct Pair {
    void* first;
    void* second;
};
template <class T> inline void Swap(T& x, T& y)
{
    T t = x;
    x = y;
    y = t;
}

// Swaps two pairs, second word first.
void std_shared_ptr_bnet_InternalUser_swap(Pair* a, Pair* b)
{
    Swap(a->second, b->second);
    Swap(a->first, b->first);
}
}   // namespace ns_std_shared_ptr_bnet_InternalUser_swap

// @f4 0x1426deb10
namespace ns_std_Adjust_heap_bnet_ElementNode_int64_bnet_ElementNode_lessThanKey {
int bnet_impl_StringUtil_Compare_char_char_u_int64(const char* apFirst, const char* apSecond, unsigned __int64 auiCount);   // std::char_traits<char>::compare

// A view of a string: where it is and how long.
struct StringRef {
    const char* data() const { return pText; }
    unsigned __int64 size() const { return uiLength; }
    int compare(const StringRef& arOther) const
    {
        int iResult = bnet_impl_StringUtil_Compare_char_char_u_int64(data(), arOther.data(), std::min(size(), arOther.size()));
        if (iResult == 0 && size() != arOther.size())
            return size() > arOther.size() ? 1 : -1;
        return iResult;
    }

    const char* pText;
    unsigned __int64 uiLength;
};

struct ElementNode;

// A node's children: their count and where they are; moving hands them over.
struct ChildArray {
    ChildArray& operator=(ChildArray&& arOther)
    {
        uiCount = arOther.uiCount;
        pNodes = arOther.pNodes;
        arOther.uiCount = 0;
        arOther.pNodes = 0;
        return *this;
    }

    unsigned __int64 uiCount;
    ElementNode* pNodes;
};

// One node of a parsed reply (0x48 bytes); moving it hands its children over.
struct ElementNode {
    ElementNode& operator=(ElementNode&& arOther)
    {
        iType = arOther.iType;
        kName = arOther.kName;
        kValue = arOther.kValue;
        uiValue = arOther.uiValue;
        kChildren = std::move(arOther.kChildren);
        pParent = arOther.pParent;
        return *this;
    }

    int iType;                                  // 0x00
    StringRef kName;                  // 0x08
    StringRef kValue;                 // 0x18
    unsigned __int64 uiValue;                   // 0x28
    ChildArray kChildren;             // 0x30

    ElementNode* pParent;             // 0x40
};

// Orders nodes by their names.
struct NameLess {
    bool operator()(const ElementNode& arLeft, const ElementNode& arRight) const
    {
        return arLeft.kName.compare(arRight.kName) < 0;
    }
};

void std_Push_heap_bnet_ElementNode_int64_bnet_ElementNode_lessThanKey(ElementNode* apFirst, __int64 aiHole, __int64 aiTop, ElementNode&& arValue, NameLess akPred);   // std::_Push_heap

// src: reasoned name 0x1426deb10: std::_Adjust_heap over the nodes ordered by name (Visual C++ 2012 <algorithm>).
void std_Adjust_heap_bnet_ElementNode_int64_bnet_ElementNode_lessThanKey(ElementNode* _First, __int64 _Hole, __int64 _Bottom, ElementNode&& _Val, NameLess _Pred)
{
    __int64 _Top = _Hole;
    __int64 _Idx = 2 * _Hole + 2;

    for (; _Idx < _Bottom; _Idx = 2 * _Idx + 2) {
        if (_Pred(*(_First + _Idx), *(_First + (_Idx - 1))))
            --_Idx;
        *(_First + _Hole) = std::move(*(_First + _Idx));
        _Hole = _Idx;
    }

    if (_Idx == _Bottom) {
        *(_First + _Hole) = std::move(*(_First + (_Bottom - 1)));
        _Hole = _Bottom - 1;
    }
    std_Push_heap_bnet_ElementNode_int64_bnet_ElementNode_lessThanKey(_First, _Hole, _Top, std::move(_Val), _Pred);
}
}   // namespace ns_std_Adjust_heap_bnet_ElementNode_int64_bnet_ElementNode_lessThanKey

// @f4 0x1426defc0
namespace ns_std_Insertion_sort_bnet_ElementNode_lessThanKey {
struct Reference { void *value; };
void std_Insertion_sort1_bnet_ElementNode_lessThanKey_bnet_ElementNode(void *a, void *b, void *c, bool flag);

void std_Insertion_sort_bnet_ElementNode_lessThanKey(void *a, Reference unused, void *c)
{
    std_Insertion_sort1_bnet_ElementNode_lessThanKey_bnet_ElementNode(a, unused.value, c, false);
}
}   // namespace ns_std_Insertion_sort_bnet_ElementNode_lessThanKey

// @f4 0x1426defe0
namespace ns_std_Make_heap_bnet_ElementNode_int64_bnet_ElementNode_lessThanKey {
struct NodeAllocator
{
    virtual void Slot0();
    virtual void Free(void* apBlock);
};

struct EmptyPredicate
{
};

struct ElementNodeSlot;

void bnet_ElementNode_dtor(ElementNodeSlot* apNode);

struct NodeChildrenSlot
{
    unsigned __int64 m_uiCount;
    ElementNodeSlot* m_pElements;

    NodeChildrenSlot& operator=(NodeChildrenSlot&& arOther)
    {
        m_uiCount = arOther.m_uiCount;
        m_pElements = arOther.m_pElements;
        arOther.m_uiCount = 0;
        arOther.m_pElements = 0;
        return *this;
    }
};

struct ElementNodeSlot
{
    unsigned int m_uiType;
    const char* m_pKey;
    unsigned __int64 m_uiKeyLength;
    unsigned __int64 m_uiValue0;
    unsigned __int64 m_uiValue1;
    NodeAllocator* m_pAllocator;
    NodeChildrenSlot m_kChildren;
    unsigned __int64 m_uiFlags;

    ElementNodeSlot(ElementNodeSlot&& arOther)
    {
        NodeChildrenSlot& rChildren = arOther.m_kChildren;
        m_uiType = arOther.m_uiType;
        m_pKey = arOther.m_pKey;
        m_uiKeyLength = arOther.m_uiKeyLength;
        m_uiValue0 = arOther.m_uiValue0;
        m_uiValue1 = arOther.m_uiValue1;
        m_pAllocator = arOther.m_pAllocator;
        m_kChildren = static_cast<NodeChildrenSlot&&>(rChildren);
        m_uiFlags = arOther.m_uiFlags;
    }

    ~ElementNodeSlot()
    {
        ElementNodeSlot* pBlock = m_kChildren.m_pElements;
        if (pBlock) {
            unsigned __int64 uiLeft = m_kChildren.m_uiCount;
            if (uiLeft != 0) {
                ElementNodeSlot* pChild = pBlock;
                do {
                    if (pChild)
                        bnet_ElementNode_dtor(pChild);
                    ++pChild;
                    --uiLeft;
                } while (uiLeft != 0);
            }
            m_pAllocator->Free(pBlock);
        }
    }
};

void std_Adjust_heap_bnet_ElementNode_int64_bnet_ElementNode_lessThanKey(ElementNodeSlot* apFirst, __int64 aiHole, __int64 aiBottom, ElementNodeSlot&& arValue, EmptyPredicate akPred);

void std_Make_heap_bnet_ElementNode_int64_bnet_ElementNode_lessThanKey(ElementNodeSlot* apFirst, ElementNodeSlot* apLast, EmptyPredicate akPred, __int64* apDiff, ElementNodeSlot* apValue)
{
    __int64 iBottom = apLast - apFirst;
    for (__int64 iHole = iBottom / 2; 0 < iHole;) {
        --iHole;
        ElementNodeSlot kValue(std::move(*(apFirst + iHole)));
        std_Adjust_heap_bnet_ElementNode_int64_bnet_ElementNode_lessThanKey(apFirst, iHole, iBottom, std::move(kValue), akPred);
    }
}
}   // namespace ns_std_Make_heap_bnet_ElementNode_int64_bnet_ElementNode_lessThanKey

// @f4 0x1426df150
namespace ns_std_Med3_bnet_ElementNode_lessThanKey {
uint64_t bnet_BasicSubString_char_Compare(uint64_t, uint64_t);
void std_swap_bnet_ElementNode(uint64_t, uint64_t);

void std_Med3_bnet_ElementNode_lessThanKey(int64_t argument1,int64_t argument2,int64_t argument3)

{
  int value1;

  value1 = (int)(bnet_BasicSubString_char_Compare((uint64_t)(argument2 + 8),(uint64_t)(argument1 + 8)));
  if (value1 < 0) {
    std_swap_bnet_ElementNode((uint64_t)(argument2),(uint64_t)(argument1));
  }
  value1 = (int)(bnet_BasicSubString_char_Compare((uint64_t)(argument3 + 8),(uint64_t)(argument2 + 8)));
  if (value1 < 0) {
    std_swap_bnet_ElementNode((uint64_t)(argument3),(uint64_t)(argument2));
    value1 = (int)(bnet_BasicSubString_char_Compare((uint64_t)(argument2 + 8),(uint64_t)(argument1 + 8)));
    if (value1 < 0) {
      std_swap_bnet_ElementNode((uint64_t)(argument2),(uint64_t)(argument1));
    }
  }
  return;
}
}   // namespace ns_std_Med3_bnet_ElementNode_lessThanKey

// @f4 0x1426df1f0
namespace ns_std_Median_bnet_ElementNode_lessThanKey {
struct Entry {
    unsigned __int64 unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
};
struct Predicate { char value; };
void std_Med3_bnet_ElementNode_lessThanKey(Entry*, Entry*, Entry*, Predicate);

void std_Median_bnet_ElementNode_lessThanKey(Entry* first, Entry* middle, Entry* last, Predicate comp)
{
    if (last - first > 40) {
        __int64 step = (last - first + 1) / 8;
        std_Med3_bnet_ElementNode_lessThanKey(first, first + step, first + 2 * step, comp);
        std_Med3_bnet_ElementNode_lessThanKey(middle - step, middle, middle + step, comp);
        std_Med3_bnet_ElementNode_lessThanKey(last - 2 * step, last - step, last, comp);
        std_Med3_bnet_ElementNode_lessThanKey(first + step, middle, last - step, comp);
    } else {
        std_Med3_bnet_ElementNode_lessThanKey(first, middle, last, comp);
    }
}
}   // namespace ns_std_Median_bnet_ElementNode_lessThanKey

// @f4 0x1426df310
namespace ns_std_Move_backward_bnet_ElementNode_bnet_ElementNode {
struct std_Move_backward_bnet_ElementNode_bnet_ElementNode_Entry
{
    uint32_t field00;
    uint32_t pad04;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
};

std_Move_backward_bnet_ElementNode_bnet_ElementNode_Entry* std_Move_backward_bnet_ElementNode_bnet_ElementNode(std_Move_backward_bnet_ElementNode_bnet_ElementNode_Entry* begin, std_Move_backward_bnet_ElementNode_bnet_ElementNode_Entry* end, std_Move_backward_bnet_ElementNode_bnet_ElementNode_Entry* out)
{
    if (begin != end)
    {
        uint8_t* src = (uint8_t*)end + 0x30;
        std_Move_backward_bnet_ElementNode_bnet_ElementNode_Entry* srcElem = end;
        std_Move_backward_bnet_ElementNode_bnet_ElementNode_Entry* dstElem = out;
        ptrdiff_t delta = (uint8_t*)end - (uint8_t*)out - 0x18;
        uint64_t zero = 0;
        uint64_t* dst = &dstElem->field18;

        do
        {
            src -= 0x48;
            --srcElem;
            --dstElem;
            --out;

            dst = &dstElem->field18;

            out->field00 = *(uint32_t*)((uint8_t*)dst + delta);
            dstElem->field08 = *(uint64_t*)(src - 0x28);
            dst[-1] = *(uint64_t*)(src - 0x20);
            dst[0] = *(uint64_t*)(src - 0x18);
            dst[1] = *(uint64_t*)(src - 0x10);
            dst[2] = *(uint64_t*)(src - 8);
            dst[3] = *(uint64_t*)(src);
            dst[4] = *(uint64_t*)(src + 8);
            *(uint64_t*)(src) = zero;
            *(uint64_t*)(src + 8) = zero;
            dst[5] = srcElem->field40;
        } while ((uint8_t*)dst + delta != (uint8_t*)begin);
    }
    return out;
}
}   // namespace ns_std_Move_backward_bnet_ElementNode_bnet_ElementNode

// @f4 0x1426df3b0
namespace ns_std_Pop_heap_bnet_ElementNode_lessThanKey {
struct Reference { void *value; };
void std_Pop_heap_0_bnet_ElementNode_bnet_ElementNode_lessThanKey(void *a, void *b, void *c, bool flag);

void std_Pop_heap_bnet_ElementNode_lessThanKey(void *a, Reference unused, void *c)
{
    std_Pop_heap_0_bnet_ElementNode_bnet_ElementNode_lessThanKey(a, unused.value, c, false);
}
}   // namespace ns_std_Pop_heap_bnet_ElementNode_lessThanKey

// @f4 0x1426df3d0
namespace ns_std_Pop_heap_bnet_ElementNode_int64_bnet_ElementNode_lessThanKey {
struct Tag {};
struct Entry {
    uint32_t id;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
};
void* std_Adjust_heap_bnet_ElementNode_int64_bnet_ElementNode_lessThanKey(Entry* first, void* zero, ptrdiff_t count, void* extra, Tag flag);

void* std_Pop_heap_bnet_ElementNode_int64_bnet_ElementNode_lessThanKey(Entry* src, Entry* last, Entry* dest, void* extra, Tag flag)
{
    dest->id = src->id;
    dest->f08 = src->f08;
    dest->f10 = src->f10;
    dest->f18 = src->f18;
    dest->f20 = src->f20;
    dest->f28 = src->f28;
    dest->f30 = src->f30;
    dest->f38 = src->f38;
    src->f30 = 0;
    src->f38 = 0;
    dest->f40 = src->f40;
    return std_Adjust_heap_bnet_ElementNode_int64_bnet_ElementNode_lessThanKey(src, 0, last - src, extra, flag);
}
}   // namespace ns_std_Pop_heap_bnet_ElementNode_int64_bnet_ElementNode_lessThanKey

// @f4 0x1426df460
namespace ns_std_Pop_heap_0_bnet_ElementNode_bnet_ElementNode_lessThanKey {
// src: reasoned from the array-element move and cleanup calls in the target.
extern "C" void std_Adjust_heap_bnet_ElementNode_int64_bnet_ElementNode_lessThanKey(void*, long long, long long, void*, bool) throw(...);
extern "C" void bnet_impl_Array_dtor_2(void*);

struct Inner {
    unsigned long long m_first;
    unsigned long long m_count;
    unsigned long long m_data;
    unsigned long long m_end;
    ~Inner();
};

struct Outer {
    unsigned int m_kind;
    unsigned int m_pad;
    unsigned long long m_08;
    unsigned long long m_10;
    unsigned long long m_18;
    unsigned long long m_20;
    Inner m_inner;
};

void std_Pop_heap_0_bnet_ElementNode_bnet_ElementNode_lessThanKey(Outer* base, Outer* onePast, bool flags)
{
    __declspec(align(16)) Outer temp;
    temp.m_kind = onePast[-1].m_kind;
    temp.m_08 = onePast[-1].m_08;
    temp.m_10 = onePast[-1].m_10;
    temp.m_18 = onePast[-1].m_18;
    temp.m_20 = onePast[-1].m_20;
    temp.m_inner.m_first = onePast[-1].m_inner.m_first;
    temp.m_inner.m_count = onePast[-1].m_inner.m_count;
    temp.m_inner.m_data = onePast[-1].m_inner.m_data;
    onePast[-1].m_inner.m_count = 0;
    onePast[-1].m_inner.m_data = 0;
    temp.m_inner.m_end = onePast[-1].m_inner.m_end;
    onePast[-1].m_kind = base->m_kind;
    onePast[-1].m_08 = base->m_08;
    onePast[-1].m_10 = base->m_10;
    onePast[-1].m_18 = base->m_18;
    onePast[-1].m_20 = base->m_20;
    onePast[-1].m_inner.m_first = base->m_inner.m_first;
    onePast[-1].m_inner.m_count = base->m_inner.m_count;
    onePast[-1].m_inner.m_data = base->m_inner.m_data;
    base->m_inner.m_count = 0;
    base->m_inner.m_data = 0;
    onePast[-1].m_inner.m_end = base->m_inner.m_end;
    long long index = ((char*)onePast - (char*)base - 0x48) / 0x48;
    std_Adjust_heap_bnet_ElementNode_int64_bnet_ElementNode_lessThanKey(base, 0, index, &temp, flags);
}

Inner::~Inner()
{
    bnet_impl_Array_dtor_2(this);
}
}   // namespace ns_std_Pop_heap_0_bnet_ElementNode_bnet_ElementNode_lessThanKey

// @f4 0x1426df570
namespace ns_std_Push_heap_bnet_ElementNode_int64_bnet_ElementNode_lessThanKey {
int bnet_impl_StringUtil_Compare_char_char_u_int64(const void* a, const void* b, unsigned __int64 n);

namespace bnet {

class NodeChildren
{
public:
    NodeChildren& operator=(NodeChildren&& rhs)
    {
        m_pBegin = rhs.m_pBegin;
        m_pEnd = rhs.m_pEnd;
        rhs.m_pBegin = 0;
        rhs.m_pEnd = 0;
        return *this;
    }

    void* m_pBegin;
    void* m_pEnd;
};

class ElementNode
{
public:
    ElementNode& operator=(ElementNode&& rhs)
    {
        m_uiType = rhs.m_uiType;
        m_pKey = rhs.m_pKey;
        m_uiKeyLength = rhs.m_uiKeyLength;
        m_uiValue0 = rhs.m_uiValue0;
        m_uiValue1 = rhs.m_uiValue1;
        m_uiValue2 = rhs.m_uiValue2;
        m_kChildren = static_cast<NodeChildren&&>(rhs.m_kChildren);
        m_uiFlags = rhs.m_uiFlags;
        return *this;
    }

    unsigned __int64 KeyLength() const { return m_uiKeyLength; }

    unsigned int m_uiType;
    const char* m_pKey;
    unsigned __int64 m_uiKeyLength;
    unsigned __int64 m_uiValue0;
    unsigned __int64 m_uiValue1;
    unsigned __int64 m_uiValue2;
    NodeChildren m_kChildren;
    unsigned __int64 m_uiFlags;
};

}

struct lessThanKey
{
    static int Compare(const bnet::ElementNode& kLeft, const bnet::ElementNode& kRight)
    {
        int iResult = bnet_impl_StringUtil_Compare_char_char_u_int64(kLeft.m_pKey, kRight.m_pKey, std::min(kLeft.KeyLength(), kRight.KeyLength()));
        if (iResult == 0)
        {
            if (kLeft.m_uiKeyLength != kRight.m_uiKeyLength)
                return kLeft.m_uiKeyLength > kRight.m_uiKeyLength ? 1 : -1;
        }
        return iResult;
    }

    bool operator()(const bnet::ElementNode& kLeft, const bnet::ElementNode& kRight) const
    {
        return Compare(kLeft, kRight) < 0;
    }
};

void std_Push_heap_bnet_ElementNode_int64_bnet_ElementNode_lessThanKey(bnet::ElementNode* pFirst, __int64 lHole, __int64 lTop, bnet::ElementNode&& kVal)
{
    lessThanKey kPred;
    __int64 lIdx = (lHole - 1) / 2;
    while (lTop < lHole && kPred(*(pFirst + lIdx), kVal))
    {
        *(pFirst + lHole) = static_cast<bnet::ElementNode&&>(*(pFirst + lIdx));
        lHole = lIdx;
        lIdx = (lHole - 1) / 2;
    }
    *(pFirst + lHole) = static_cast<bnet::ElementNode&&>(kVal);
}
}   // namespace ns_std_Push_heap_bnet_ElementNode_int64_bnet_ElementNode_lessThanKey

// @f4 0x1426df700
namespace ns_std_Sort_bnet_ElementNode_int64_lessThanKey {
int bnet_impl_StringUtil_Compare_char_char_u_int64(const void* a, const void* b, unsigned __int64 n);

namespace bnet {

class NodeChildren
{
public:
    NodeChildren& operator=(NodeChildren&& rhs)
    {
        m_pBegin = rhs.m_pBegin;
        m_pEnd = rhs.m_pEnd;
        rhs.m_pBegin = 0;
        rhs.m_pEnd = 0;
        return *this;
    }

    void* m_pBegin;
    void* m_pEnd;
};

class ElementNode
{
public:
    ElementNode& operator=(ElementNode&& rhs)
    {
        m_uiType = rhs.m_uiType;
        m_pKey = rhs.m_pKey;
        m_uiKeyLength = rhs.m_uiKeyLength;
        m_uiValue0 = rhs.m_uiValue0;
        m_uiValue1 = rhs.m_uiValue1;
        m_uiValue2 = rhs.m_uiValue2;
        m_kChildren = static_cast<NodeChildren&&>(rhs.m_kChildren);
        m_uiFlags = rhs.m_uiFlags;
        return *this;
    }

    unsigned __int64 KeyLength() const { return m_uiKeyLength; }

    unsigned int m_uiType;
    const char* m_pKey;
    unsigned __int64 m_uiKeyLength;
    unsigned __int64 m_uiValue0;
    unsigned __int64 m_uiValue1;
    unsigned __int64 m_uiValue2;
    NodeChildren m_kChildren;
    unsigned __int64 m_uiFlags;
};

}

struct lessThanKey
{
    static int Compare(const bnet::ElementNode& kLeft, const bnet::ElementNode& kRight)
    {
        int iResult = bnet_impl_StringUtil_Compare_char_char_u_int64(kLeft.m_pKey, kRight.m_pKey, std::min(kLeft.KeyLength(), kRight.KeyLength()));
        if (iResult == 0)
        {
            if (kLeft.m_uiKeyLength != kRight.m_uiKeyLength)
                return kLeft.m_uiKeyLength > kRight.m_uiKeyLength ? 1 : -1;
        }
        return iResult;
    }

    bool operator()(const bnet::ElementNode& kLeft, const bnet::ElementNode& kRight) const
    {
        return Compare(kLeft, kRight) < 0;
    }
};

typedef bnet::ElementNode ElementNodeT;

std::pair<ElementNodeT*, ElementNodeT*> std_Unguarded_partition_bnet_ElementNode_lessThanKey(ElementNodeT* pFirst, ElementNodeT* pLast, lessThanKey kPred);
void std_Make_heap_bnet_ElementNode_int64_bnet_ElementNode_lessThanKey(ElementNodeT* pFirst, ElementNodeT* pLast, lessThanKey kPred, __int64* pDiff, ElementNodeT* pVal);
void std_Sort_heap_bnet_ElementNode_lessThanKey_bnet_ElementNode_bnet_ElementNode_lessThanKey(ElementNodeT* pFirst, ElementNodeT* pLast, lessThanKey kPred);
void std_Insertion_sort1_bnet_ElementNode_lessThanKey_bnet_ElementNode(ElementNodeT* pFirst, ElementNodeT* pLast, lessThanKey kPred, ElementNodeT* pVal);

void std_Sort_bnet_ElementNode_int64_lessThanKey(ElementNodeT* pFirst, ElementNodeT* pLast, __int64 lIdeal, lessThanKey kPred)
{
    __int64 lCount;
    for (; 32 < (lCount = pLast - pFirst) && 0 < lIdeal;)
    {
        std::pair<ElementNodeT*, ElementNodeT*> kMid = std_Unguarded_partition_bnet_ElementNode_lessThanKey(pFirst, pLast, kPred);
        lIdeal /= 2;
        lIdeal += lIdeal / 2;
        if (kMid.first - pFirst < pLast - kMid.second)
        {
            std_Sort_bnet_ElementNode_int64_lessThanKey(pFirst, kMid.first, lIdeal, kPred);
            pFirst = kMid.second;
        }
        else
        {
            std_Sort_bnet_ElementNode_int64_lessThanKey(kMid.second, pLast, lIdeal, kPred);
            pLast = kMid.first;
        }
    }
    if (32 < lCount)
    {
        if (1 < pLast - pFirst)
            std_Make_heap_bnet_ElementNode_int64_bnet_ElementNode_lessThanKey(pFirst, pLast, kPred, 0, 0);
        std_Sort_heap_bnet_ElementNode_lessThanKey_bnet_ElementNode_bnet_ElementNode_lessThanKey(pFirst, pLast, kPred);
    }
    else if (1 < lCount)
    {
        std_Insertion_sort1_bnet_ElementNode_lessThanKey_bnet_ElementNode(pFirst, pLast, kPred, 0);
    }
}
}   // namespace ns_std_Sort_bnet_ElementNode_int64_lessThanKey

// @f4 0x1426df8c0
namespace ns_std_Sort_heap_bnet_ElementNode_lessThanKey_bnet_ElementNode_bnet_ElementNode_lessThanKey {
struct HeapElem { char unk00[0x48]; };
struct HeapPred { };
void std_Pop_heap_0_bnet_ElementNode_bnet_ElementNode_lessThanKey(HeapElem* first, HeapElem* last, HeapPred pred, int iZero);
// src: PC_PDB_2019 0x1426df8c0
void std_Sort_heap_bnet_ElementNode_lessThanKey_bnet_ElementNode_bnet_ElementNode_lessThanKey(HeapElem* first, HeapElem* last, HeapPred pred)
{
    while (last - first > 1)
    {
        std_Pop_heap_0_bnet_ElementNode_bnet_ElementNode_lessThanKey(first, last, pred, 0);
        --last;
    }
}
}   // namespace ns_std_Sort_heap_bnet_ElementNode_lessThanKey_bnet_ElementNode_bnet_ElementNode_lessThanKey

// @f4 0x1426df970
namespace ns_std_Unguarded_partition_bnet_ElementNode_lessThanKey {
extern int bnet_impl_StringUtil_Compare_char_char_u_int64(const char* lhs, const char* rhs, unsigned __int64 count); // ?Compare@StringUtil@_impl@bnet@@SAHPEBD0_K@Z (src: PDB 1.10.155)

namespace bnet
{
// src: PDB 1.10.155 (the class name and its template argument, from the callees' public names; there is no type record, so the
// members are offset names: a non-owning view of a character range, the data pointer at 0 and the length at 8)
template <class T>
class BasicSubString
{
public:
    const T*         unknown000;
    unsigned __int64 unknown008;

    unsigned __int64 Length() const { return unknown008; }

    int Compare(const BasicSubString& rhs) const
    {
        int result = bnet_impl_StringUtil_Compare_char_char_u_int64(unknown000, rhs.unknown000, std::min(Length(), rhs.Length()));
        if (result == 0 && Length() != rhs.Length())
            return Length() > rhs.Length() ? 1 : -1;
        return result;
    }
};

// src: PDB 1.10.155 (the class name, from the instance's public name; no type record: the key substring at 8 is measured from the
// code, the rest of the element is gaps named by their offset)
class ElementNode
{
public:
    uint8_t unknown000[8];
    BasicSubString<char> unknown008;
    uint8_t unknown018[0x30];
};
}

// src: PDB 1.10.155 (the predicate's name, from the instance's public name; its call operator compares the elements' key substrings)
struct lessThanKey
{
    bool operator()(const bnet::ElementNode& lhs, const bnet::ElementNode& rhs) const
    {
        return lhs.unknown008.Compare(rhs.unknown008) < 0;
    }
};

extern void std_Median_bnet_ElementNode_lessThanKey(bnet::ElementNode* first, bnet::ElementNode* mid, bnet::ElementNode* last, lessThanKey pred); // ??$_Median@PEAVElementNode@bnet@@UlessThanKey@@@std@@YAXPEAVElementNode@bnet@@00UlessThanKey@@@Z (src: PDB 1.10.155)
extern void std_swap_bnet_ElementNode(bnet::ElementNode& lhs, bnet::ElementNode& rhs); // ??$swap@VElementNode@bnet@@@std@@YAXAEAVElementNode@bnet@@0@Z (src: PDB 1.10.155)

// Unguarded partition of [first, last) around the median element, by the key predicate.
std::pair<bnet::ElementNode*, bnet::ElementNode*> std_Unguarded_partition_bnet_ElementNode_lessThanKey(bnet::ElementNode* first, bnet::ElementNode* last, lessThanKey pred)
{
    bnet::ElementNode* mid = first + (last - first) / 2;
    std_Median_bnet_ElementNode_lessThanKey(first, mid, last - 1, pred);
    bnet::ElementNode* pfirst = mid;
    bnet::ElementNode* plast = pfirst + 1;

    while (first < pfirst && !pred(*(pfirst - 1), *pfirst) && !pred(*pfirst, *(pfirst - 1)))
        --pfirst;
    while (plast < last && !pred(*plast, *pfirst) && !pred(*pfirst, *plast))
        ++plast;

    bnet::ElementNode* gfirst = plast;
    bnet::ElementNode* glast = pfirst;

    for (;;)
    {
        for (; gfirst < last; ++gfirst)
            if (pred(*pfirst, *gfirst))
                ;
            else if (pred(*gfirst, *pfirst))
                break;
            else
                std_swap_bnet_ElementNode(*plast++, *gfirst);
        for (; first < glast; --glast)
            if (pred(*(glast - 1), *pfirst))
                ;
            else if (pred(*pfirst, *(glast - 1)))
                break;
            else
                std_swap_bnet_ElementNode(*--pfirst, *(glast - 1));
        if (glast == first && gfirst == last)
            return std::pair<bnet::ElementNode*, bnet::ElementNode*>(pfirst, plast);

        if (glast == first)
        {
            if (plast != gfirst)
                std_swap_bnet_ElementNode(*pfirst, *plast);
            ++plast;
            std_swap_bnet_ElementNode(*pfirst++, *gfirst++);
        }
        else if (gfirst == last)
        {
            if (--glast != --pfirst)
                std_swap_bnet_ElementNode(*glast, *pfirst);
            std_swap_bnet_ElementNode(*pfirst, *--plast);
        }
        else
            std_swap_bnet_ElementNode(*gfirst++, *--glast);
    }
}
}   // namespace ns_std_Unguarded_partition_bnet_ElementNode_lessThanKey

// @f4 0x1426dfe20
namespace ns_std_make_heap_bnet_ElementNode_lessThanKey {
struct Entry {
    char data[0x48];
};
void std_Make_heap_bnet_ElementNode_int64_bnet_ElementNode_lessThanKey(Entry* first, Entry* last, void* a, void* b, void* c);

// Runs std_Make_heap_bnet_ElementNode_int64_bnet_ElementNode_lessThanKey over the range when it holds more than one entry.
void std_make_heap_bnet_ElementNode_lessThanKey(Entry* first, Entry* last, void* a)
{
    if (last - first > 1) {
        std_Make_heap_bnet_ElementNode_int64_bnet_ElementNode_lessThanKey(first, last, a, 0, 0);
    }
}
}   // namespace ns_std_make_heap_bnet_ElementNode_lessThanKey

// @f4 0x1426dfea0
namespace ns_std_sort_bnet_ElementNode_lessThanKey {
// A 72-byte element.
struct Element
{
    uint8_t unk00[0x48];
};

// An empty comparison functor passed by value.
struct Less
{
};

void std_Sort_bnet_ElementNode_int64_lessThanKey(Element* first, Element* last, int64_t count, Less pred);

// Sorts the range (std::sort front end).
void std_sort_bnet_ElementNode_lessThanKey(Element* first, Element* last, Less pred)
{
    std_Sort_bnet_ElementNode_int64_lessThanKey(first, last, last - first, pred);
}
}   // namespace ns_std_sort_bnet_ElementNode_lessThanKey

// @f4 0x1426dfee0
namespace ns_std_sort_heap_bnet_ElementNode_lessThanKey {
// std_sort_heap_bnet_ElementNode_lessThanKey: a sort entry point: passes the range and the (empty) comparison object on to std_Sort_heap_bnet_ElementNode_lessThanKey_bnet_ElementNode_bnet_ElementNode_lessThanKey. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less {
};

void std_Sort_heap_bnet_ElementNode_lessThanKey_bnet_ElementNode_bnet_ElementNode_lessThanKey(void* a_first, void* a_last, Less a_pred);

void std_sort_heap_bnet_ElementNode_lessThanKey(void* a_first, void* a_last, Less a_pred)
{
    std_Sort_heap_bnet_ElementNode_lessThanKey_bnet_ElementNode_bnet_ElementNode_lessThanKey(a_first, a_last, a_pred);
}
}   // namespace ns_std_sort_heap_bnet_ElementNode_lessThanKey

// @f4 0x1426dfef0
namespace ns_std_swap_bnet_ElementNode {
extern "C" {
void __fastcall bnet_impl_Array_dtor_2(void* array);
}

// 0x20-byte subobject at offset +0x08..+0x27 of Node.
struct NodeHeaderData {
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;

    NodeHeaderData(NodeHeaderData&& other)
        : field08(other.field08)
        , field10(other.field10)
        , field18(other.field18)
        , field20(other.field20) {}

    NodeHeaderData& operator=(NodeHeaderData&& other) {
        field08 = other.field08;
        field10 = other.field10;
        field18 = other.field18;
        field20 = other.field20;
        return *this;
    }
};

// Allocator-backed recursive child array at offset +0x28..+0x3F.
// Destroyed via bnet_impl_Array_dtor_2, which frees data via allocator->vtable[1]
// after recursively destroying each 0x48-byte child element.
struct ChildArray {
    void*    allocator;
    uint64_t count;
    void*    data;

    ChildArray(ChildArray&& other)
        : allocator(other.allocator)
        , count(other.count)
        , data(other.data) {
        other.count = 0;
        other.data = 0;
    }

    ChildArray& operator=(ChildArray&& other) {
        allocator = other.allocator;
        count = other.count;
        data = other.data;
        other.count = 0;
        other.data = 0;
        return *this;
    }

    ~ChildArray() {
        bnet_impl_Array_dtor_2(this);
    }
};

// 8-byte aggregate tail at offset +0x40..+0x47.
struct NodeTail {
    uint32_t low;
    uint32_t high;
};

// 0x48-byte tree/container node swapped by std_swap_bnet_ElementNode.
struct Node {
    uint32_t                 tag;
    NodeHeaderData header;
    ChildArray     children;
    NodeTail       tail;

    Node(Node&& other)
        : tag(other.tag)
        , header(static_cast<NodeHeaderData&&>(other.header))
        , children(static_cast<ChildArray&&>(other.children))
        , tail(other.tail) {}

    Node& operator=(Node&& other) {
        tag = other.tag;
        header = static_cast<NodeHeaderData&&>(other.header);
        children = static_cast<ChildArray&&>(other.children);
        tail = other.tail;
        return *this;
    }
};

void __fastcall std_swap_bnet_ElementNode(Node& a, Node& b) {
    Node temp(static_cast<Node&&>(a));
    a = static_cast<Node&&>(b);
    b = static_cast<Node&&>(temp);
}
}   // namespace ns_std_swap_bnet_ElementNode

// @f4 0x1426e0130
namespace ns_lessThanKey_operator_call {
int32_t bnet_BasicSubString_char_Compare(const void* a, const void* b); // compares two names

// src: reasoned (an entry named at 0x08)
struct Entry
{
    uint64_t unk00;
    uint8_t  name[8]; // 0x08
};

// src: reasoned (a sort predicate)
struct NameLess
{
    bool lessThanKey_operator_call(const Entry* a, const Entry* b) const;
};

// Whether a's name sorts before b's.
bool NameLess::lessThanKey_operator_call(const Entry* a, const Entry* b) const
{
    return bnet_BasicSubString_char_Compare(a->name, b->name) < 0;
}
}   // namespace ns_lessThanKey_operator_call

// @f4 0x1426e0190
namespace ns_jRead {
struct jReadElement;

namespace bnet {
// src: PDB 1.10.155
struct ElementNode {
    char pad_0x0[0x30];
    __int64 count;         // 0x30
    ElementNode* elements; // 0x38
    char pad_0x40[8];
};
}

// src: PDB 1.10.155
struct __declspec(align(8)) lessThanKey {};

extern "C" {
__int64 jReadParam_char_char_jReadElement_int_bnet_ElementNode(char* a1, char* a2, jReadElement* a3, int* a4, bnet::ElementNode* a5);
void std_Sort_bnet_ElementNode_int64_lessThanKey(bnet::ElementNode* first, bnet::ElementNode* last, __int64 count, lessThanKey pred);
}

// jRead  // src: PDB 1.10.155
__int64 jRead(char* a1, char* a2, jReadElement* a3, bnet::ElementNode* a4)
{
    __int64 result = jReadParam_char_char_jReadElement_int_bnet_ElementNode(a1, a2, a3, nullptr, a4);
    if (a4 != nullptr) {
        bnet::ElementNode* first = a4->elements;
        bnet::ElementNode* last = first + a4->count;
        std_Sort_bnet_ElementNode_int64_lessThanKey(first, last, last - first, lessThanKey());
    }
    return result;
}
}   // namespace ns_jRead

// @f4 0x1426e0200
namespace ns_jReadArrayStep {
extern uint8_t string_2;
uint8_t std_Sort_bnet_ElementNode_int64_lessThanKey(int64_t, int64_t, int64_t, uint64_t);
int64_t jReadFindTok_char_int(uint64_t, int *);
int64_t jReadParam_char_char_jReadElement_int_bnet_ElementNode(int64_t, uint8_t *, uint32_t *, uint64_t, int64_t);

int64_t jReadArrayStep(uint64_t a1,uint32_t *a2,int64_t a3)
{
    int64_t v1;
    int64_t v2;
    int64_t v3;
    uint32_t v4;
    int home_20;

    v3 = jReadFindTok_char_int(a1,&home_20);
    if ((home_20 - 2U & 0xfffffff7) != 0) {
        v4 = 0xd;
        if (home_20 != 0xc) {
            v4 = 9;
        }
        *a2 = 0;
        a2[6] = v4;
        return v3;
    }
    v3 = jReadParam_char_char_jReadElement_int_bnet_ElementNode(v3 + 1,&string_2,a2,0,a3);
    if (a3 != 0) {
        v2 = *(int64_t *)(a3 + 0x38);
        v1 = v2 + *(int64_t *)(a3 + 0x30) * 0x48;
        std_Sort_bnet_ElementNode_int64_lessThanKey(v2,v1,(v1 - v2) / 0x48,0);
    }
    return v3;
}
}   // namespace ns_jReadArrayStep

// @f4 0x1426e02c0
namespace ns_jReadCountArray {
// One parsed JSON value: its kind, the number of array members, the span it
// covers in the text and an error code.
struct jReadElement {
    int dataType;
    int elements;
    int bytelen;
    const char* pValue;
    int error;
};

namespace bnet {
// A counted array of T with its allocator.
template <class T>
struct NodeArray {
    size_t count;
    T* data;
    void* allocator;

    T& operator[](size_t i) { return data[i]; }
    T* begin() { return data; }
    T* end() { return data + count; }
};

// One node of a parsed JSON tree; its children sit in an array.
class ElementNode {
public:
    char name[0x30];
    NodeArray<ElementNode> children;   // 0x30
};
}


extern char string_2[];
char* jReadParam_char_char_jReadElement_int_bnet_ElementNode(char* text, char* query, jReadElement* result, int* queryParams, bnet::ElementNode* node);
char* jReadFindTok_char_int(char* text, int* token);
void std_Sort_bnet_ElementNode_int64_lessThanKey(bnet::ElementNode* first, bnet::ElementNode* last, ptrdiff_t count, int less);

// src: PDB 1.10.155
char* jReadCountArray(char* pJson, jReadElement* pResult, bnet::ElementNode* node)
{
    jReadElement jElement;
    int jTok;
    size_t index = 0;

    pResult->dataType = 2;
    pResult->elements = 0;
    pResult->pValue = pJson;
    pResult->error = 0;
    if (pJson[1] == ']')
        return pJson + 2;

    while (1) {
        if (node) {
            bnet::ElementNode* child = &node->children[index];
            pJson = jReadParam_char_char_jReadElement_int_bnet_ElementNode(pJson + 1, string_2, &jElement, NULL, child);
            if (child) {
                bnet::ElementNode* first = child->children.begin();
                bnet::ElementNode* last = child->children.end();
                std_Sort_bnet_ElementNode_int64_lessThanKey(first, last, last - first, 0);
            }
        } else {
            pJson = jReadParam_char_char_jReadElement_int_bnet_ElementNode(pJson + 1, string_2, &jElement, NULL, NULL);
        }
        if (pResult->error != 0)
            break;
        pJson = jReadFindTok_char_int(pJson, &jTok);
        pResult->elements++;
        if (jTok == 12) {
            pJson++;
            break;
        }
        if (jTok != 10) {
            pResult->error = 9;
            break;
        }
        index++;
    }
    pResult->bytelen = (int)(pJson - pResult->pValue);
    return pJson;
}
}   // namespace ns_jReadCountArray

// @f4 0x1426e0410
namespace ns_jReadCountObject {
enum JsonType {
  Invalid,
  Object,
  Array,
  String,
  Number,
  Boolean,
  Null,
  MemberName,
  Colon,
  EndOfInput,
  Comma,
  CloseObject,
  CloseArray
};
enum JsonError {
  NoError,
  ExpectedName = 3,
  ExpectedColon,
  ExpectedSeparator = 6,
  MemberNotFound = 11
};

struct JsonToken {
  JsonType type;
  int members;
  int length;
  const char *start;
  JsonError error;
};
struct TextView {
  const char *data;
  size_t length;
  void set(const char *p, size_t n) {
    data = p;
    length = n;
  }
};
struct JsonNode {
  JsonType type;
  TextView name, text;
  size_t capacity, count;
  JsonNode *children;
  void *allocator;

  void sortChildren();
};
extern void std_Sort_bnet_ElementNode_int64_lessThanKey(JsonNode *first, JsonNode *last, ptrdiff_t distance,
                          char predicate);
inline void JsonNode::sortChildren() {
  JsonNode *last = children + count;
  std_Sort_bnet_ElementNode_int64_lessThanKey(children, last, last - children, 0);
}
extern const char *jReadFindTok_char_int(const char *, JsonType &);
extern const char *jReadParam_char_char_jReadElement_int_bnet_ElementNode(const char *, const char *path, JsonToken &,
                                 unsigned pathLength, JsonNode *);
extern const char string_2[];

static inline const char *skipSpace(const char *cursor) {
  while (*cursor && *cursor <= ' ')
    ++cursor;
  return cursor;
}
inline const char *jReadGetString(const char *cursor, JsonToken &token,
                                 char quote) {
  token.type = Invalid;
  token.members = 1;
  token.length = 0;
  cursor = skipSpace(cursor);
  if (*cursor == quote) {
    token.start = ++cursor;
    token.length = 0;
    unsigned short escaped = 0;
    while (*cursor) {
      if (escaped)
        escaped = 0;
      else if (*cursor == '\\')
        escaped = 1;
      else if (*cursor == quote) {
        token.type = String;
        ++cursor;
        break;
      }
      ++token.length;
      ++cursor;
    }
  }
  return cursor;
}

const char *jReadCountObject_char_jReadElement_int_bnet_ElementNode(const char *cursor, JsonToken &token,
                          int requestedMember, JsonNode *node) {
  token.start = cursor;
  token.type = Object;
  token.members = 0;
  token.error = NoError;
  if (cursor[1] == '}') {
    cursor += 2;
  } else {
    JsonToken value;
    size_t index = 0;
    for (;;) {
      cursor = jReadGetString(cursor + 1, value, '"');
      if (node && node->count > index) {
        node->children[index].name.set(value.start, value.length);
      }
      if (value.type != String) {
        token.error = ExpectedName;
        break;
      }
      if (token.members == requestedMember) {
        token = value;
        token.type = MemberName;
        return cursor;
      }
      JsonType next;
      cursor = jReadFindTok_char_int(cursor, next);
      if (next != Colon) {
        token.error = ExpectedColon;
        break;
      }
      if (node) {
        JsonNode *member = &node->children[index];
        cursor = jReadParam_char_char_jReadElement_int_bnet_ElementNode(cursor + 1, string_2, value, 0, member);
        if (member)
          member->sortChildren();
        if (value.type != Object && value.type != Array) {
          node->children[index].type = value.type;
          node->children[index].text.set(value.start, value.length);
        }
      } else {
        cursor = jReadParam_char_char_jReadElement_int_bnet_ElementNode(cursor + 1, string_2, value, 0, 0);
      }
      if (token.error != NoError)
        break;
      cursor = jReadFindTok_char_int(cursor, next);
      ++token.members;
      if (next == CloseObject) {
        ++cursor;
        break;
      }
      if (next != Comma) {
        token.error = ExpectedSeparator;
        break;
      }
      ++index;
    }
    if (requestedMember >= 0) {
      token.type = Invalid;
      token.error = MemberNotFound;
    } else {
      token.length = static_cast<int>(cursor - token.start);
    }
  }
  if (node) {
    node->text.set(token.start, token.length);
  }
  return cursor;
}
}   // namespace ns_jReadCountObject

// @f4 0x1426e06f0
namespace ns_jReadFindTok {
// src: reasoned from the leading characters recognized for each token
enum TokenKind
{
    TokenUnknown = 0,
    TokenObjectBegin = 1,
    TokenArrayBegin = 2,
    TokenString = 3,
    TokenNumber = 4,
    TokenBoolean = 5,
    TokenNull = 6,
    TokenColon = 8,
    TokenEnd = 9,
    TokenComma = 10,
    TokenObjectEnd = 11,
    TokenArrayEnd = 12,
    TokenAsterisk = 13
};

// src: reasoned from skipping whitespace and classifying the first token character
const char* jReadFindTok_char_int(const char* text, TokenKind* kind)
{
    char leading = *text;
    const char* cursor = text;
    while (leading && leading <= ' ')
        leading = *++cursor;

    const char first = *cursor;
    if (first == '\0')
        *kind = TokenEnd;
    else if (first == '"' || first == '\'')
        *kind = TokenString;
    else if (first >= '0' && first <= '9')
        *kind = TokenNumber;
    else if (first == '-')
        *kind = TokenNumber;
    else if (first == '{')
        *kind = TokenObjectBegin;
    else if (first == '[')
        *kind = TokenArrayBegin;
    else if (first == '}')
        *kind = TokenObjectEnd;
    else if (first == ']')
        *kind = TokenArrayEnd;
    else if (first == 't' || first == 'f')
        *kind = TokenBoolean;
    else if (first == 'n')
        *kind = TokenNull;
    else if (first == ':')
        *kind = TokenColon;
    else if (first == ',')
        *kind = TokenComma;
    else
        *kind = first == '*' ? TokenAsterisk : TokenUnknown;
    return cursor;
}
}   // namespace ns_jReadFindTok

// @f4 0x1426e07f0
namespace ns_jReadGetString {
struct QuotedToken {
    uint32_t kind;
    uint32_t line;
    uint32_t length;
    const char* text;
};

const char* jReadGetString(const char* input, QuotedToken* token, char delimiter)
{
    token->kind = 0;
    token->line = 1;
    token->length = 0;

    while (*input && *input <= ' ') {
        ++input;
    }

    if (*input == delimiter) {
        const char* cursor = input + 1;
        token->length = 0;
        token->text = cursor;
        uint16_t escaped = 0;
        while (*cursor) {
            if (escaped) {
                escaped = 0;
            } else if (*cursor == '\\') {
                escaped = 1;
            } else if (*cursor == delimiter) {
                token->kind = 3;
                ++cursor;
                break;
            }
            ++token->length;
            ++cursor;
        }
        return cursor;
    }
    return input;
}
}   // namespace ns_jReadGetString

// @f4 0x1426e0880
namespace ns_jReadParam {
// The Bethesda.net client uses jRead, which builds a tree of ElementNodes while reading a reply.

// Token types (jRead's JREAD_ values).
enum {
    JREAD_ERROR = 0,        // general error, eof etc.
    JREAD_OBJECT = 1,       // "{"
    JREAD_ARRAY = 2,        // "["
    JREAD_STRING = 3,       // "string"
    JREAD_NUMBER = 4,       // number (may be -ve) int or float
    JREAD_BOOL = 5,         // true or false
    JREAD_NULL = 6,         // null
    JREAD_KEY = 7,          // object "key"
    JREAD_COLON = 8,        // ":"
    JREAD_EOL = 9,          // end of input string (ptr at '\0')
    JREAD_COMMA = 10,       // ","
    JREAD_EOBJECT = 11,     // "}"
    JREAD_EARRAY = 12,      // "]"
    JREAD_QPARAM = 13       // "*" query string parameter
};

// The result of a read.
struct jReadElement {
    int dataType;           // one of JREAD_...
    int elements;           // number of elements (e.g. elements in array or object)
    int bytelen;            // byte length of element (e.g. length of string, array text "[ ... ]" etc.)
    void* pValue;           // pointer to value string in JSON text
    int error;              // error value if dataType == JREAD_ERROR
};

namespace bnet {

    // A view into the reply text.
    struct StringRef {
        StringRef() {}
        StringRef(const char* apData, unsigned __int64 auiSize) : pData(apData), uiSize(auiSize) {}

        const char* pData;
        unsigned __int64 uiSize;
    };

    // Contiguous array of child ElementNodes embedded in ElementNode (0x18 bytes).
    template <class T>
    struct ElementArray {
        unsigned __int64 uiReserved;        // 0x00
        unsigned __int64 uiSize;            // 0x08
        T* pData;                           // 0x10

        T* begin() { return pData; }
        T* end() { return &pData[uiSize]; }
    };

    // A node of the parsed reply (0x48 bytes).
    class ElementNode {
    public:
        int iType;                          // 0x00
        StringRef kName;                    // 0x08
        StringRef kValue;                   // 0x18
        ElementArray<ElementNode> kChildren; // 0x28
        ElementNode* pParent;               // 0x40
    };

}  // namespace bnet

// Orders child nodes by key (a global functor in the library).
struct lessThanKey {
};

extern char string_2[];   // ""

char* jReadCountObject_char_jReadElement_int_bnet_ElementNode(char* pJson, jReadElement* pResult, int keyIndex, bnet::ElementNode* apNode);                // jReadCountObject
inline char* jReadCountArray(char* pJson, jReadElement* pResult, bnet::ElementNode* apNode);
int jReadTextLen_char(char* pJson);                                                                                  // jReadTextLen
void bnet_ElementNode_AllocateChildren(bnet::ElementNode* apNode, __int64 aiCount);                                                  // ElementNode::AllocateChildren
void std_Sort_bnet_ElementNode_int64_lessThanKey(bnet::ElementNode* apFirst, bnet::ElementNode* apLast, __int64 aiCount, lessThanKey);   // std::_Sort

char* jReadParam(char* pJson, char* pQuery, jReadElement* pResult, int* queryParams, bnet::ElementNode* apNode);
inline char* jRead(char* pJson, char* pQuery, jReadElement* pResult, bnet::ElementNode* apNode);

static inline char* jReadSkipWhitespace_char(char* sp);   // jReadSkipWhitespace

// jReadFindTok: skips whitespace and returns the type of the next token.
inline char* jReadFindTok_char_int(char* sp, int* tokType)
{
    char c;
    sp = jReadSkipWhitespace_char(sp);
    c = *sp;
    if (c == '\0') *tokType = JREAD_EOL;
    else if ((c == '"') || (c == '\'')) *tokType = JREAD_STRING;
    else if ((c >= '0') && (c <= '9')) *tokType = JREAD_NUMBER;
    else if (c == '-') *tokType = JREAD_NUMBER;
    else if (c == '{') *tokType = JREAD_OBJECT;
    else if (c == '[') *tokType = JREAD_ARRAY;
    else if (c == '}') *tokType = JREAD_EOBJECT;
    else if (c == ']') *tokType = JREAD_EARRAY;
    else if ((c == 't') || (c == 'f')) *tokType = JREAD_BOOL;
    else if (c == 'n') *tokType = JREAD_NULL;
    else if (c == ':') *tokType = JREAD_COLON;
    else if (c == ',') *tokType = JREAD_COMMA;
    else if (c == '*') *tokType = JREAD_QPARAM;
    else *tokType = JREAD_ERROR;
    return sp;
}

// jReadString: reads a quoted string into pElem.
inline char* jReadGetString(char* pJson, jReadElement* pElem, char quote)
{
    short skipch;
    pElem->dataType = JREAD_ERROR;
    pElem->elements = 1;
    pElem->bytelen = 0;
    pJson = jReadSkipWhitespace_char(pJson);
    if (*pJson == quote) {
        pJson++;
        pElem->pValue = pJson;   // -> start of actual string
        pElem->bytelen = 0;
        skipch = 0;
        while (*pJson != '\0') {
            if (skipch)
                skipch = 0;
            else if (*pJson == '\\')   // "\" escape character
                skipch = 1;
            else if (*pJson == quote) {
                pElem->dataType = JREAD_STRING;
                ++pJson;
                break;
            }
            ++pElem->bytelen;
            ++pJson;
        }
    }
    return pJson;
}

static inline int jReadStrcmp_jReadElement_jReadElement(jReadElement* j1, jReadElement* j2);   // jReadStrcmp

static inline char* jRead_atoi_char_u_int(char* p, unsigned int* result);   // jRead_atoi

// std::sort over the child nodes (the library's sort, with its _Sort instance).
template <class RanIt, class Pr>
inline void SortNodes(RanIt first, RanIt last, Pr pred)
{
    std_Sort_bnet_ElementNode_int64_lessThanKey(first, last, last - first, pred);
}

// Follow a query through the JSON text and fill the selected tree node.
// src: PDB 1.10.155
char* jReadParam(char* pJson, char* pQuery, jReadElement* pResult, int* queryParams, bnet::ElementNode* apNode)
{
    int qTok, jTok, bytelen;
    unsigned int index, count;
    jReadElement jElement;

    pJson = jReadFindTok_char_int(pJson, &jTok);
    pQuery = jReadFindTok_char_int(pQuery, &qTok);

    pResult->dataType = jTok;
    pResult->bytelen = pResult->elements = pResult->error = 0;
    pResult->pValue = pJson;

    if ((qTok != JREAD_EOL) && (qTok != jTok)) {
        pResult->error = 1;   // JSON does not match Query
        return pJson;
    }

    switch (jTok) {
    case JREAD_ERROR:   // general error, eof etc.
        pResult->error = 2;   // Error reading JSON value
        break;

    case JREAD_OBJECT:   // "{"
        if (qTok == JREAD_EOL) {
            if (apNode) {
                jReadCountObject_char_jReadElement_int_bnet_ElementNode(pJson, pResult, -1, NULL);
                bnet_ElementNode_AllocateChildren(apNode, pResult->elements);
            }
            return jReadCountObject_char_jReadElement_int_bnet_ElementNode(pJson, pResult, -1, apNode);   // return length of object
        }

        pQuery = jReadFindTok_char_int(++pQuery, &qTok);   // "('key'...", "{NUMBER", "{*" or EOL
        if (qTok != JREAD_STRING) {
            index = 0;
            switch (qTok) {
            case JREAD_NUMBER:
                pQuery = jRead_atoi_char_u_int(pQuery, &index);   // get value of index
                break;
            case JREAD_QPARAM:
                pQuery++;
                index = (queryParams != NULL) ? *queryParams++ : 0;   // substitute parameter
                break;
            default:
                pResult->error = 12;   // Bad Object Key
                return pJson;
            }
            if (apNode) {
                jReadCountObject_char_jReadElement_int_bnet_ElementNode(pJson, pResult, -1, NULL);
                bnet_ElementNode_AllocateChildren(apNode, pResult->elements);
            }
            return jReadCountObject_char_jReadElement_int_bnet_ElementNode(pJson, pResult, index, apNode);
        }

        jReadElement jElement2;
        pQuery = jReadGetString(pQuery, &jElement2, '\'');   // Extract query key
        while (1) {
            pJson = jReadGetString(++pJson, &jElement, '\"');
            if (jElement.dataType != JREAD_STRING) {
                pResult->error = 3;   // Expected "key"
                break;
            }
            pJson = jReadFindTok_char_int(pJson, &jTok);
            if (jTok != JREAD_COLON) {
                pResult->error = 4;   // Expected ":"
                break;
            }
            // compare object keyname with query string
            if (jReadStrcmp_jReadElement_jReadElement(&jElement2, &jElement) == 0) {
                // found object key
                return jReadParam(++pJson, pQuery, pResult, queryParams, apNode);
            }
            // no key match... skip this value
            pJson = jRead(++pJson, string_2, pResult, apNode);
            pJson = jReadFindTok_char_int(pJson, &jTok);
            if (jTok == JREAD_EOBJECT) {
                pResult->error = 5;   // Object key not found
                break;
            }
            if (jTok != JREAD_COMMA) {
                pResult->error = 6;   // Expected comma
                break;
            }
        }
        break;

    case JREAD_ARRAY:   // "[NUMBER" or "[*"
        if (apNode)
            apNode->iType = JREAD_ARRAY;
        if (qTok == JREAD_EOL) {
            if (apNode) {
                jReadCountArray(pJson, pResult, NULL);
                bnet_ElementNode_AllocateChildren(apNode, pResult->elements);
            }
            return jReadCountArray(pJson, pResult, apNode);   // return length of array
        }

        index = 0;
        pQuery = jReadFindTok_char_int(++pQuery, &qTok);   // "[NUMBER" or "[*"
        if (qTok == JREAD_NUMBER) {
            pQuery = jRead_atoi_char_u_int(pQuery, &index);   // get array index
        } else if (qTok == JREAD_QPARAM) {
            pQuery++;
            index = (queryParams != NULL) ? *queryParams++ : 0;   // substitute parameter
        }

        count = 0;
        while (1) {
            if (count == index)
                return jReadParam(++pJson, pQuery, pResult, queryParams, apNode);   // return value at index
            // not this index... skip this value
            pJson = jRead(++pJson, string_2, &jElement, apNode);
            if (pResult->error)
                break;
            count++;
            pJson = jReadFindTok_char_int(pJson, &jTok);   // , or ]
            if (jTok == JREAD_EARRAY) {
                pResult->error = 10;   // Array element not found (bad index)
                break;
            }
            if (jTok != JREAD_COMMA) {
                pResult->error = 9;   // Expected comma
                break;
            }
        }
        break;

    case JREAD_STRING:   // "string"
        pJson = jReadGetString(pJson, pResult, '\"');
        if (apNode) {
            apNode->iType = pResult->dataType;
            apNode->kValue = bnet::StringRef((const char*)pResult->pValue, pResult->bytelen);
        }
        break;

    case JREAD_NUMBER:   // number (may be -ve) int or float
    case JREAD_BOOL:     // true or false
    case JREAD_NULL:     // null
        bytelen = jReadTextLen_char(pJson);
        pResult->dataType = jTok;
        pResult->bytelen = bytelen;
        pResult->pValue = pJson;
        pResult->elements = 1;
        pJson += bytelen;
        if (apNode) {
            apNode->iType = jTok;
            apNode->kValue = bnet::StringRef((const char*)pResult->pValue, pResult->bytelen);
        }
        break;

    default:
        pResult->error = 8;   // unexpected character (in pResult->dataType)
    }
    // A terminal value must also be the end of the query.
    pQuery = jReadFindTok_char_int(pQuery, &qTok);
    if (!pResult->error && (qTok != JREAD_EOL))
        pResult->error = 7;   // terminal value found before end of query
    if (pResult->error) {
        pResult->dataType = JREAD_ERROR;
        pResult->elements = pResult->bytelen = 0;
        pResult->pValue = pJson;   // return pointer into JSON at error point
    }
    return pJson;
}

// jReadSkipWhitespace: skips whitespace characters.
static inline char* jReadSkipWhitespace_char(char* sp)
{
    while ((*sp != '\0') && (*sp <= ' '))
        sp++;
    return sp;
}

// jReadStrcmp: compares two string elements, 0 if they are the same.
static inline int jReadStrcmp_jReadElement_jReadElement(jReadElement* j1, jReadElement* j2)
{
    int i;
    if ((j1->dataType != JREAD_STRING) ||
        (j2->dataType != JREAD_STRING) ||
        (j1->bytelen != j2->bytelen))
        return 1;

    char* p2 = (char*)j2->pValue;
    char* p1 = (char*)j1->pValue;
    for (i = 0; i < j1->bytelen; i++)
        if (p1[i] != p2[i])
            return 1;
    return 0;
}

// jRead_atoi: reads an unsigned number.
static inline char* jRead_atoi_char_u_int(char* p, unsigned int* result)
{
    unsigned int x = 0;
    while (*p >= '0' && *p <= '9') {
        x = (x * 10) + (*p - '0');
        ++p;
    }
    *result = x;
    return p;
}

// jRead: reads the value at the query, then sorts the children of the node it filled by key.
inline char* jRead(char* pJson, char* pQuery, jReadElement* pResult, bnet::ElementNode* apNode)
{
    char* pResultJson = jReadParam(pJson, pQuery, pResult, NULL, apNode);
    if (apNode)
        SortNodes(apNode->kChildren.begin(), apNode->kChildren.end(), lessThanKey());
    return pResultJson;
}

// jReadCountArray: counts the elements of an array, reading each one into the matching child node.
inline char* jReadCountArray(char* pJson, jReadElement* pResult, bnet::ElementNode* apNode)
{
    jReadElement jElement;
    int jTok;
    unsigned __int64 i = 0;

    pResult->dataType = JREAD_ARRAY;
    pResult->elements = 0;
    pResult->error = 0;
    pResult->pValue = pJson;
    if (pJson[1] == ']')   // empty array
        return pJson + 2;

    while (1) {
        if (apNode)
            pJson = jRead(++pJson, string_2, &jElement, &apNode->kChildren.pData[i]);   // array value
        else
            pJson = jRead(++pJson, string_2, &jElement, NULL);
        if (pResult->error)
            break;
        pJson = jReadFindTok_char_int(pJson, &jTok);   // , or ]
        pResult->elements++;
        if (jTok == JREAD_EARRAY) {
            ++pJson;
            break;
        }
        if (jTok != JREAD_COMMA) {
            pResult->error = 9;   // Expected comma
            break;
        }
        ++i;
    }
    pResult->bytelen = (int)(pJson - (char*)pResult->pValue);
    return pJson;
}
}   // namespace ns_jReadParam

// @f4 0x1426e0ef0
namespace ns_jReadTextLen {
// The length of the token at text: up to a space/control character, ',', '}' or ']'.
int jReadTextLen_char(const char* text)
{
    int length = 0;
    for (char c = *text; c > ' ' && c != ',' && c != '}' && c != ']'; c = *++text) {
        ++length;
    }
    return length;
}
}   // namespace ns_jReadTextLen

// @f4 0x1426e0f20
namespace ns_jReadTypeToString {
extern void* jReadTypeStrings[];

void* jReadTypeToString(int32_t index)
{
    return jReadTypeStrings[index];
}
}   // namespace ns_jReadTypeToString

// @f4 0x1426e0f30
namespace ns_jRead_atof {
extern double real_3ff0000000000000;
extern double real_bff0000000000000;
extern double real_4024000000000000;

const char* jRead_atof(const char* text, double* result)
{
    double sign = real_3ff0000000000000;
    int8_t ch = static_cast<int8_t>(text[0]);
    if (static_cast<uint8_t>(ch) == '-') {
        sign = real_bff0000000000000;
        ++text;
    } else if (static_cast<uint8_t>(ch) == '+') {
        ++text;
    }

    const double base = real_4024000000000000;
    double value = 0.0;

    ch = static_cast<int8_t>(text[0]);
    while (ch >= '0' && ch <= '9') {
        value = value * base + (ch - '0');
        ++text;
        ch = static_cast<int8_t>(text[0]);
    }

    if (*text == '.') {
        ch = static_cast<int8_t>(text[1]);
        ++text;
        double divisor = base;
        while (ch >= '0' && ch <= '9') {
            value += (ch - '0') / divisor;
            divisor = divisor * base;
            ++text;
            ch = static_cast<int8_t>(text[0]);
        }
    }

    *result = value * sign;
    return text;
}
}   // namespace ns_jRead_atof

// @f4 0x1426e0fe0
namespace ns_jRead_atoi {
extern "C" const char* jRead_atoi_char_u_int(const char* p, int* out)
{
    uint32_t value = 0;
    char c = *p;
    if (c >= '0') {
        do {
            if (c > '9') {
                break;
            }
            value = value * 10 + (uint32_t)(c - '0');
            ++p;
            c = *p;
        } while (c >= '0');
    }
    *out = (int)value;
    return p;
}
}   // namespace ns_jRead_atoi

// @f4 0x1426e1020
namespace ns_jRead_atol {
extern "C" const char* jRead_atol(const char* str, int32_t* out)
{
    const char* p = str;
    int32_t value = 0;
    int32_t negative = 0;
    if (*p == '-') {
        negative = 1;
        ++p;
    }
    char c = *p;
    while (c >= '0' && c <= '9') {
        value = value * 10 + (c - '0');
        ++p;
        c = *p;
    }
    if (negative) {
        value = -value;
    }
    *out = value;
    return p;
}
}   // namespace ns_jRead_atol

// @f4 0x1426e1070
namespace ns_jRead_double {
// The lookup result: a status and the found value at 0x10.
struct Result
{
    int32_t found;  // 0x00
    uint8_t unk04[0xc];
    void*   value;  // 0x10
    uint8_t unk18[0x10];
};

void jReadParam_char_char_jReadElement_int_bnet_ElementNode(void* a, void* b, Result* result, void* c, void* d);
void jRead_atof(void* value, double* out);

// Looks the key up and returns its value as a double, or 0.
double jRead_double(void* a, void* b, void* c, void* d)
{
    Result result;
    jReadParam_char_char_jReadElement_int_bnet_ElementNode(a, b, &result, c, d);
    if (!result.found)
    {
        return 0.0;
    }
    double value;
    jRead_atof(result.value, &value);
    return value;
}
}   // namespace ns_jRead_double

// @f4 0x1426e10c0
namespace ns_jRead_long {
// One value read by the staged reader underneath: what kind of token it landed on, how
// many elements it collected (+0x04) and how long its text is (+0x08), the text itself at
// +0x10 and, at +0x18, the reason the read stopped - zero while the value is intact. The
// layout comes from the stores the reader makes through the pointer passed to it; only the
// kind and the text are read back here (Q5).
struct StagedValue
{
    uint32_t kind;   // +0x00
    uint32_t count;  // +0x04
    uint32_t length; // +0x08
    uint32_t gap0c;  // +0x0c
    char* text;      // +0x10
    uint32_t status; // +0x18
    uint32_t gap1c;  // +0x1c
};

// Reads the next value of the stream into `value`, continuing the scan that starts at the
// position held by `reader`.
extern void jReadParam_char_char_jReadElement_int_bnet_ElementNode(void* reader, void* stream, StagedValue* value, void* arg4,
                          void* arg5);

// Value of the next token as a number: a plain integer is read from its text, a
// true/false literal gives one or zero, and a value that carries no number gives zero.
int jRead_long(void* reader, void* stream, void* arg4, void* arg5)
{
    StagedValue value;

    jReadParam_char_char_jReadElement_int_bnet_ElementNode(reader, stream, &value, arg4, arg5);

    if (value.kind == 0 || value.kind == 6) {
        return 0;
    }
    if (value.kind == 5) {
        return value.text[0] == 't';
    }

    int result = 0;
    int negative = 0;
    const char* scan = value.text;

    if (*scan == '-') {
        negative = 1;
        ++scan;
    }

    char digit = *scan;
    while (digit >= '0' && digit <= '9') {
        result = result * 10 + (digit - '0');
        digit = *++scan;
    }

    if (negative) {
        result = -result;
    }
    return result;
}
}   // namespace ns_jRead_long

// @f4 0x1426e1190
namespace ns_jRead_string {
// Result block filled by the lookup helper: success flag, length, data.
struct jRead_string_char_char_char_int_int_bnet_ElementNode_Result
{
    int iFound;
    int iUnknown04;
    int iLength;
    int iUnknown0C;
    const char* pData;
};

void jReadParam_char_char_jReadElement_int_bnet_ElementNode(void* a_context, void* a_key, jRead_string_char_char_char_int_int_bnet_ElementNode_Result* a_result, void* a_arg4, void* a_arg5);

// Copies the looked-up string into a caller buffer of a_size bytes, always terminated; returns the source length.
int jRead_string_char_char_char_int_int_bnet_ElementNode(void* a_context, void* a_key, char* a_buffer, int a_size, void* a_arg4, void* a_arg5)
{
    *a_buffer = 0;
    jRead_string_char_char_char_int_int_bnet_ElementNode_Result result;
    jReadParam_char_char_jReadElement_int_bnet_ElementNode(a_context, a_key, &result, a_arg4, a_arg5);
    if (!result.iFound)
        return 0;
    for (int i = 0; i < result.iLength; ++i) {
        if (i >= a_size - 1)
            break;
        *a_buffer++ = result.pData[i];
    }
    *a_buffer = 0;
    return result.iLength;
}
}   // namespace ns_jRead_string

// @f4 0x1426e1220
namespace ns_hash_memory {
// src: reasoned from the embedded LibTomCrypt hash_memory source path.
typedef struct hash_state {
    unsigned char data[0x110];
} hash_state;

typedef struct HashDescriptor {
    unsigned char pad0[0x0c];
    unsigned int hashsize;
    unsigned char pad1[0x48];
    int (*init)(hash_state*);
    int (*process)(hash_state*, const unsigned char*, unsigned long);
    int (*done)(hash_state*, unsigned char*);
    unsigned char pad2[0x10];
} HashDescriptor;

extern "C" HashDescriptor hash_descriptor_2[];
extern "C" void crypt_argchk_2(const char*, const char*, int);
extern "C" int hash_is_valid_2(int);
extern "C" char string_2869[];
extern "C" char string_2870[];
extern "C" char string_2959[];
extern "C" char string_3164[];
extern "C" void* const imp_malloc;
extern "C" void* const imp_free;

extern "C" int hash_memory_2(int hash, const unsigned char* in,
                               unsigned long inlen, unsigned char* out,
                               unsigned long* outlen)
{
    hash_state* md;
    int err;

    if (in == NULL) {
        crypt_argchk_2(string_2869, string_3164, 0x21);
    }
    if (out == NULL) {
        crypt_argchk_2(string_2870, string_3164, 0x22);
    }
    if (outlen == NULL) {
        crypt_argchk_2(string_2959, string_3164, 0x23);
    }

    if ((err = hash_is_valid_2(hash)) != 0) {
        return err;
    }

    if (*outlen < hash_descriptor_2[hash].hashsize) {
        *outlen = hash_descriptor_2[hash].hashsize;
        return 6;
    }

    md = (hash_state*)((void* (__cdecl*)(size_t))imp_malloc)(sizeof(hash_state));
    if (md == NULL) {
        return 13;
    }

    if ((err = hash_descriptor_2[hash].init(md)) != 0) {
        goto LBL_ERR;
    }
    if ((err = hash_descriptor_2[hash].process(md, in, inlen)) != 0) {
        goto LBL_ERR;
    }
    err = hash_descriptor_2[hash].done(md, out);
    *outlen = hash_descriptor_2[hash].hashsize;
LBL_ERR:
    ((void (__cdecl*)(void*))imp_free)(md);
    return err;
}
}   // namespace ns_hash_memory

// @f4 0x1426e1350
namespace ns_zeromem {
// src: LibTomCrypt (src/misc/zeromem.c, named by the assertion strings in the executable): zeroes a buffer one
// byte at a time through a volatile pointer so the clearing is not optimised away; LTC_ARGCHKVD on the buffer.

extern "C" void crypt_argchk_2(const char* v, const char* s, int d);   // crypt_argchk

extern "C" void zeromem(volatile char* out, size_t outlen)
{
    if (!(out != ((void*)0)))
        crypt_argchk_2("out != ((void *)0)", "src\\misc\\zeromem.c", 26);
    while (outlen-- > 0)
        *out++ = 0;
}
}   // namespace ns_zeromem

// @f4 0x1426e19c0
namespace ns_std_forward_bnet_VCCS_Fulfillment_DetailsType {
// Returns the object it is handed unchanged.
void* std_forward_bnet_VCCS_Fulfillment_DetailsType(void* object)
{
    return object;
}
}   // namespace ns_std_forward_bnet_VCCS_Fulfillment_DetailsType

// @f4 0x1426e19d0
namespace ns_std_move_bnet_VCCS_Fulfillment_DetailsType {
// Returns the object it is handed unchanged.
void* std_move_bnet_VCCS_Fulfillment_DetailsType(void* object)
{
    return object;
}
}   // namespace ns_std_move_bnet_VCCS_Fulfillment_DetailsType

// @f4 0x1426e19e0
namespace ns_std_move_bnet_detail_Optional_bnet_VCCS_Fulfillment_DetailsType {
// Returns the object it is handed unchanged.
void* std_move_bnet_detail_Optional_bnet_VCCS_Fulfillment_DetailsType(void* object)
{
    return object;
}
}   // namespace ns_std_move_bnet_detail_Optional_bnet_VCCS_Fulfillment_DetailsType

// @f4 0x1426e2110
namespace ns_cipher_is_valid {
struct Slot {
    void* handler;
    char pad08[0xb8];
};
extern Slot cipher_descriptor_2[32];

// 0 when slot index (0-31) of the table at 0x14671cd50 has a handler, otherwise 10.
uint32_t cipher_is_valid_2(int32_t index)
{
    if (static_cast<uint32_t>(index) <= 31 && cipher_descriptor_2[index].handler) {
        return 0;
    }
    return 10;
}
}   // namespace ns_cipher_is_valid

// @f4 0x1426e2140
namespace ns_BSScript_IFindBoundObjectFunctor_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char BSScript_IFindBoundObjectFunctor_vftable[];
}

void BSScript_IFindBoundObjectFunctor_dtor(void* self)
{
    *(void**)self = BSScript_IFindBoundObjectFunctor_vftable;
}
}   // namespace ns_BSScript_IFindBoundObjectFunctor_dtor

// @f4 0x1426e2160
namespace ns_BSScript_IVMObjectBindInterface_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char BSScript_IVMObjectBindInterface_vftable[];
}

void BSScript_IVMObjectBindInterface_dtor(void* self)
{
    *(void**)self = BSScript_IVMObjectBindInterface_vftable;
}
}   // namespace ns_BSScript_IVMObjectBindInterface_dtor

// @f4 0x1426e2180
namespace ns_BSScript_ObjectBindPolicy_dtor {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Obj_26e2180 {
    void* vtbl;
    uint8_t unk08[0x10];
    BSSpinLock lock;
    uint8_t unk20[8];
    uint8_t sub[8];
};

extern uint8_t BSScript_ObjectBindPolicy_vftable;
extern uint8_t BSTScatterTableKernel_NoOpFunctor_BGSGameVM_8;
extern "C" void __fastcall BSTScatterTableBase_KillTable_BSScriptObjectBindPolicy_2(void* sub, uint64_t* tmp, uint8_t flag);
extern "C" void __fastcall BSTScatterTableBase_KillTable_BGSGameVM_8(void* sub, void* fn, uint8_t flag);

void __fastcall target_1426e2180(Obj_26e2180* self) {
    self->vtbl = &BSScript_ObjectBindPolicy_vftable;
    {
        LockGuard guard(&self->lock);
        uint64_t tmp;
        BSTScatterTableBase_KillTable_BSScriptObjectBindPolicy_2(self->sub, &tmp, 1);
    }
    BSTScatterTableBase_KillTable_BGSGameVM_8(self->sub, &BSTScatterTableKernel_NoOpFunctor_BGSGameVM_8, 1);
}
}   // namespace ns_BSScript_ObjectBindPolicy_dtor

// @f4 0x1426e29d0
namespace ns_BSScript_ObjectBindPolicy_HasBoundInfo {
// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& arResult, unsigned __int64 auiData, unsigned int auiSeed);
}

struct BSTSmartPointerIntrusiveRefCount
{
};

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::BoundScript: BSIntrusiveRefCounted first, reduced)
    class BoundScript
    {
    public:
        long iRefCount;   // 00
    };

    // src: PC_PDB_2019 (BSScript::IObjectHandlePolicy, reduced)
    struct IObjectHandlePolicy
    {
        virtual ~IObjectHandlePolicy();                                                         // 00
        virtual bool HandleIsType(unsigned int auiType, unsigned __int64 ahHandle) const;        // 01
        virtual bool GetHandleType(unsigned __int64 ahHandle, unsigned int& arType) const;       // 02
        virtual bool IsHandleLoaded(unsigned __int64 ahHandle) const;                           // 03
        virtual bool IsHandleObjectAvailable(unsigned __int64 ahHandle) const;                  // 04
        virtual bool Unk_05(unsigned __int64 ahHandle);                                          // 05
        virtual unsigned __int64 EmptyHandle() const;                                            // 06
    };

    // src: PC_PDB_2019 (BSScript::IVirtualMachine, reduced)
    class IVirtualMachine
    {
    public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
        virtual IObjectHandlePolicy& GetObjectHandlePolicy();   // 33
    };
}

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arPtr) : pPtr(arPtr.pPtr)
    {
        if (arPtr.pPtr)
            _InterlockedIncrement(&arPtr.pPtr->iRefCount);
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arPtr) throw();

    T* pPtr;
};

typedef BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> BoundScriptPtr;

// BSTSmartPointer<BoundScript>::`scalar deleting destructor'
void* BSTSmartPointer_scalar_deleting_dtor_BGSGameScriptObjectBindPolicy(BoundScriptPtr* apPtr, unsigned int auiFlags) throw();

// src: PC_PDB_2019 (BSTSmallSharedArray<T>): one inline element or a shared buffer.
template <class T>
class BSTSmallSharedArray
{
public:
    BSTSmallSharedArray() : uiSize(0) {}
    ~BSTSmallSharedArray()
    {
        if (uiSize == 1)
            BSTSmartPointer_scalar_deleting_dtor_BGSGameScriptObjectBindPolicy(&Local(), 0);
    }
    BSTSmallSharedArray& operator=(const BSTSmallSharedArray& arArray)
    {
        if (arArray.uiSize == 1)
        {
            if (uiSize == 1)
                Local() = arArray.Local();
            else
                new (&Local()) T(arArray.Local());
        }
        else
        {
            if (uiSize == 1)
                BSTSmartPointer_scalar_deleting_dtor_BGSGameScriptObjectBindPolicy(&Local(), 0);
            pBuffer = arArray.pBuffer;
        }
        uiSize = arArray.uiSize;
        return *this;
    }
    unsigned int GetSize() const { return uiSize; }

    unsigned int uiSize;    // 00
    void* pBuffer;          // 08 (or the single element, in place)

    T& Local() { return *reinterpret_cast<T*>(&pBuffer); }
    const T& Local() const { return *reinterpret_cast<const T*>(&pBuffer); }
};

typedef BSTSmallSharedArray<BoundScriptPtr> BoundScriptArray;

// src: PC_PDB_2019 (BSTScatterTableEntry<unsigned __int64, BoundScriptArray>)
struct AttachedScriptsEntry
{
    unsigned __int64 key;            // 00
    BoundScriptArray value;          // 08
    AttachedScriptsEntry* pNext;     // 18
};

// src: PC_PDB_2019 (BSTHashMap<unsigned __int64, BSTSmallSharedArray<...>>, reduced)
struct AttachedScriptsMap
{
    __forceinline bool GetAt(unsigned __int64 auiKey, BoundScriptArray& arValue) const
    {
        AttachedScriptsEntry* pEntry = find(auiKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    __forceinline AttachedScriptsEntry* find(unsigned __int64 auiKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        AttachedScriptsEntry* pResult = 0;
        if (pEntries)
        {
            AttachedScriptsEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == auiKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    unsigned __int64 unk00;            // 00
    unsigned int unk08;                // 08
    unsigned int uiCapacity;           // 0c
    unsigned int uiFree;               // 10
    unsigned int uiLastFree;           // 14
    AttachedScriptsEntry* pSentinel;   // 18
    void* pAllocatorData;              // 20
    AttachedScriptsEntry* pEntries;    // 28
};

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::ObjectBindPolicy, reduced)
    class ObjectBindPolicy
    {
    public:
        virtual ~ObjectBindPolicy();
        bool HasBoundInfo(unsigned __int64 auiCObjHandle) const throw();

        IVirtualMachine* pVM;                     // 08
        void* pBindInterface;                     // 10
        mutable BSSpinLock kAttachedScriptsLock;  // 18
        AttachedScriptsMap kAttachedScripts;      // 20
    };

    // src: PC_PDB_2019 0x1426e29d0
    bool ObjectBindPolicy::HasBoundInfo(unsigned __int64 auiCObjHandle) const throw()
    {
        bool bResult = false;
        if (auiCObjHandle != pVM->GetObjectHandlePolicy().EmptyHandle())
        {
            BSAutoLock<BSSpinLock> lock(kAttachedScriptsLock);
            BoundScriptArray attachedScripts;
            bResult = kAttachedScripts.GetAt(auiCObjHandle, attachedScripts) && attachedScripts.GetSize() != 0;
        }
        return bResult;
    }
}
}   // namespace ns_BSScript_ObjectBindPolicy_HasBoundInfo

// @f4 0x1426e3bc0
namespace ns_BSScript_ObjectBindPolicy_BindObject {
// BSScript::ObjectBindPolicy::BindObject  // src: PDB 1.10.155
// Binds a script object through the VM bind interface while the thread's
// binding context marker is set, then lets the policy post the new handle.

extern __declspec(thread) int etMemContextS_2;  // per-thread context marker at .tls + 0x9c0

// Saves the thread's context marker and sets a new one for the scope.
struct MarkerScope {  // src: reasoned
    int saved;
    MarkerScope(int aiTag) : saved(etMemContextS_2) { etMemContextS_2 = aiTag; }
};

struct IVMObjectBindInterface {  // BSScript::IVMObjectBindInterface  // src: PDB 1.10.155
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void BindObject(const void* apObj, unsigned __int64 auiCObjHandle, bool abUnused);
};

struct ObjectBindPolicy {  // BSScript::ObjectBindPolicy  // src: PDB 1.10.155
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void PostBindObject(unsigned __int64 auiCObjHandle);
    unsigned __int64 uiUnused08;              // +0x08
    IVMObjectBindInterface* pBindInterface;   // +0x10
};

void BSScript_ObjectBindPolicy_BindObject(ObjectBindPolicy* pPolicy, const void* apObj, unsigned __int64 auiCObjHandle)
{
    MarkerScope scope(22);

    if (pPolicy->pBindInterface != nullptr) {
        pPolicy->pBindInterface->BindObject(apObj, auiCObjHandle, false);
        pPolicy->PostBindObject(auiCObjHandle);
    }

    etMemContextS_2 = scope.saved;
}
}   // namespace ns_BSScript_ObjectBindPolicy_BindObject

// @f4 0x1426e3ca0
namespace ns_BSScript_ObjectBindPolicy_UnbindObject {
// Thread-local state value; saved, set to 0x16 for the duration of the call, then restored.
extern __declspec(thread) int etMemContextS_2;

struct Handler
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08(void** item);
};

struct Owner
{
    void* unk00;
    void* unk08;
    Handler* handler;   // 0x10
};

// Forwards a non-null item to the owner's handler with the thread-local state temporarily set to 0x16.
void BSScript_ObjectBindPolicy_UnbindObject(Owner* owner, void** item)
{
    if (*item && owner->handler)
    {
        int saved = etMemContextS_2;
        etMemContextS_2 = 0x16;
        owner->handler->Unk08(item);
        etMemContextS_2 = saved;
    }
}
}   // namespace ns_BSScript_ObjectBindPolicy_UnbindObject

// @f4 0x1426e46e0
namespace ns_BSScript_ObjectBindPolicy_GetStringSaveSize {
struct BSScript_ObjectBindPolicy_GetStringSaveSize_Object;
const char* BSFixedString_QString(BSScript_ObjectBindPolicy_GetStringSaveSize_Object* object);

// Reasoned: the buffer size needed for the object's name (length plus two).
int32_t BSScript_ObjectBindPolicy_GetStringSaveSize(BSScript_ObjectBindPolicy_GetStringSaveSize_Object* object)
{
    return (int32_t)strlen(BSFixedString_QString(object)) + 2;
}
}   // namespace ns_BSScript_ObjectBindPolicy_GetStringSaveSize

// @f4 0x1426e48a0
namespace ns_BSScript_ObjectBindPolicy_WriteString {
struct String
{
    const char* data;
};

struct BindInterface
{
    uint64_t unk00;
    uint64_t unk08;
    uint16_t* buffer;
};

struct Object
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual uint32_t unk28(uint32_t size, void* data);

    void* pVM;
    BindInterface* pBindInterface;
    uint8_t lockOwner;
};

extern "C" const char* BSFixedString_QString(String* str);
extern "C" uint32_t BSStorage_PrepareStreamBuffer(Object* object, uint64_t size);


// src: PC_PDB_2019 0x1426e48a0
bool BSScript_ObjectBindPolicy_WriteString(Object* object, String* arkStorage)
{
    const char* text = BSFixedString_QString(arkStorage);
    size_t rawLength = strlen(text);
    uint16_t shortLength = (uint16_t)rawLength;
    uint16_t outParam = shortLength;

    uint32_t result;
    if (object->lockOwner != 0 && object->pBindInterface != 0)
    {
        result = BSStorage_PrepareStreamBuffer(object, 2);
        if (result == 0)
        {
            uint16_t value = outParam;
            BindInterface* iface = object->pBindInterface;
            uint16_t* destination = iface->buffer;
            destination[0] = value;
            (&iface->buffer)[0] += 1;
        }
    }
    else
    {
        result = object->unk28(2, &outParam);
    }

    bool succeeded = (result == 0);
    if (succeeded && shortLength != 0)
    {
        const char* textAgain = BSFixedString_QString(arkStorage);
        return object->unk28(shortLength, (void *)(textAgain)) == 0;
    }
    return succeeded;
}
}   // namespace ns_BSScript_ObjectBindPolicy_WriteString

// @f4 0x1426e4a30
namespace ns_BSScript_ObjectBindPolicy_GetBoundInfoSaveSize {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

// One keyed entry of a record: key at 0x00, value at 0x08.
struct RecordEntry
{
    uint64_t key;
    uint8_t value[0x18];  // 0x08
};

// Named record with a packed entry count (count in bits 3 and up).
struct Record
{
    void* unk00;
    FixedString name;     // 0x08
    uint32_t countBits;   // 0x10
    uint32_t pad14;
    RecordEntry entries[1];  // 0x18
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern FixedString BSFixedString_QEmptyString_empty;
extern const char string_2[];

void BSFixedString_ctor_char(FixedString* string, const char* text);
const char* BSFixedString_QString(const FixedString* string);
int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty();
struct SizeCounter
{
    uint32_t size;
};

uint32_t BSScript_ObjBindPolicyInternal_CalculatePropertySizeFunctor_CalculatePropertySize(SizeCounter* counter, const uint64_t* key, const uint8_t* value);

// Number of bytes the record takes when written out; a missing record writes an empty name.
uint32_t BSScript_ObjectBindPolicy_GetBoundInfoSaveSize(const Record* record)
{
    if (record)
    {
        uint32_t nameSize = static_cast<uint32_t>(strlen(BSFixedString_QString(&record->name))) + 5;
        SizeCounter counter;
        counter.size = 0;
        uint32_t count = record->countBits >> 3;
        for (uint32_t i = 0; i < count; ++i)
        {
            const RecordEntry& entry = record->entries[i];
            counter.size += BSScript_ObjBindPolicyInternal_CalculatePropertySizeFunctor_CalculatePropertySize(&counter, &entry.key, entry.value);
        }
        return counter.size + nameSize;
    }
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return static_cast<uint32_t>(strlen(BSFixedString_QString(&BSFixedString_QEmptyString_empty))) + 2;
}
}   // namespace ns_BSScript_ObjectBindPolicy_GetBoundInfoSaveSize

// @f4 0x1426e4e10
namespace ns_BSScript_ObjectBindPolicy_WriteBoundInfo {
class BSFixedString {
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() throw();
    const char* pData;
};

namespace BSStorageDefs {
enum ErrorCode {
    kNone = 0,
    kFailed = 1
};
}

class BSStorage {
public:
    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue);
};

extern BSFixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern const char string_2[];
extern "C" int __cdecl atexit(void(__cdecl*)(void));
void __cdecl atexit_BSFixedString_QEmptyString_empty();

namespace BSScript {

struct IHandleReaderWriter {
    virtual ~IHandleReaderWriter();
};

class BoundScript {
public:
    enum DiffType {
        kNone = 0,
        kAdded = 1,
        kChanged = 2
    };

    class SimpleValue {
    public:
        char m_data[24];
    };

    struct Property {
        BSFixedString name;
        SimpleValue value;
    };

    long iRefCount;
    BSFixedString sType;
    DiffType eDiffType : 3;
    unsigned int uiPropertyCount : 29;
    Property kProperties[1];
};

class ObjectBindPolicy {
protected:
    static bool WriteString(BSStorage& arkStorage, const BSFixedString& asString);
    static bool WriteBoundInfo(BSStorage& arkStorage, const IHandleReaderWriter& akHandleReaderWriter,
                               const BoundScript* akBoundInfo);

private:
    static bool WritePropertyValue(BSStorage& arkStorage, const IHandleReaderWriter& akHandleReaderWriter,
                                   const BSFixedString& asName, const BoundScript::SimpleValue& akValue);
};

// src: PC_PDB_2019 0x1426e4e10
bool ObjectBindPolicy::WriteBoundInfo(BSStorage& arkStorage, const IHandleReaderWriter& akHandleReaderWriter,
                                      const BoundScript* akBoundInfo)
{
    if (akBoundInfo) {
        if (WriteString(arkStorage, akBoundInfo->sType) &&
            arkStorage.Write<unsigned char>((unsigned char)akBoundInfo->eDiffType) == BSStorageDefs::kNone &&
            arkStorage.Write<unsigned short>((unsigned short)akBoundInfo->uiPropertyCount) == BSStorageDefs::kNone) {
            unsigned int uiCount = akBoundInfo->uiPropertyCount;
            bool bSuccess = true;
            int iContinue = 1;
            for (unsigned int i = 0; i < uiCount && iContinue == 1; i++) {
                const BoundScript::Property& kProperty = akBoundInfo->kProperties[i];
                bSuccess = bSuccess && WritePropertyValue(arkStorage, akHandleReaderWriter, kProperty.name, kProperty.value);
                iContinue = bSuccess != 0;
            }
            return bSuccess;
        }
        return false;
    }
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(string_2);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return WriteString(arkStorage, BSFixedString_QEmptyString_empty);
}

}  // namespace BSScript
}   // namespace ns_BSScript_ObjectBindPolicy_WriteBoundInfo

// @f4 0x1426e62a0
namespace ns_BSScript_ObjBindPolicyInternal_CalculatePropertySizeFunctor_operator_call {
int32_t BSScript_ObjBindPolicyInternal_CalculatePropertySizeFunctor_CalculatePropertySize(int32_t* total);

// Adds what BSScript_ObjBindPolicyInternal_CalculatePropertySizeFunctor_CalculatePropertySize returns to the total and answers 1.
uint32_t BSScript_ObjBindPolicyInternal_CalculatePropertySizeFunctor_operator_call(int32_t* total)
{
    *total += BSScript_ObjBindPolicyInternal_CalculatePropertySizeFunctor_CalculatePropertySize(total);
    return 1;
}
}   // namespace ns_BSScript_ObjBindPolicyInternal_CalculatePropertySizeFunctor_operator_call

// @f4 0x1426e65f0
namespace ns_lambda_478989ba_operator_call {
struct Context {
    int32_t* total;  // 00
    int32_t* item;   // 08
};
int32_t BSScript_ObjBindPolicyInternal_CalculatePropertySizeFunctor_CalculatePropertySize(int32_t* item);

// Adds what BSScript_ObjBindPolicyInternal_CalculatePropertySizeFunctor_CalculatePropertySize returns for the item to the total and answers 1.
uint32_t lambda_478989ba_operator_call(Context* context)
{
    int32_t* total = context->total;
    *total += BSScript_ObjBindPolicyInternal_CalculatePropertySizeFunctor_CalculatePropertySize(context->item);
    return 1;
}
}   // namespace ns_lambda_478989ba_operator_call

// @f4 0x1426e6620
namespace ns_BSScript_ObjBindPolicyInternal_CalculateAttachmentSizeFunctor_operator_call {
// A counted reference the accumulator reads through.  src: reasoned name
struct RefHolder
{
    void* m_pValue;  // +0x00
};

// Adds the referenced value's contribution to the accumulator.  src: reasoned name
extern "C" int BSScript_ObjectBindPolicy_GetBoundInfoSaveSize(void* aValue);

// Accumulates one term and keeps going.  src: reasoned name
int BSScript_ObjBindPolicyInternal_CalculateAttachmentSizeFunctor_operator_call(int* aAccumulator, RefHolder* aHolder)
{
    *aAccumulator += BSScript_ObjectBindPolicy_GetBoundInfoSaveSize(aHolder->m_pValue);
    return 1;
}
}   // namespace ns_BSScript_ObjBindPolicyInternal_CalculateAttachmentSizeFunctor_operator_call

// @f4 0x1426e6650
namespace ns_BSScript_ObjBindPolicyInternal_WritePropertyFunctor_operator_call {
bool BSScript_ObjectBindPolicy_WritePropertyValue(void* first, void* second, void* third, void* fourth);

struct CheckState
{
    void* first;   // 00
    void* second;  // 08
    uint8_t active;   // 10

    int BSScript_ObjBindPolicyInternal_WritePropertyFunctor_operator_call(void* third, void* fourth);
};

// Stays active only while every check passes.
int CheckState::BSScript_ObjBindPolicyInternal_WritePropertyFunctor_operator_call(void* third, void* fourth)
{
    active = static_cast<uint8_t>((active && BSScript_ObjectBindPolicy_WritePropertyValue(first, second, third, fourth)) ? 1 : 0);
    return active != 0;
}
}   // namespace ns_BSScript_ObjBindPolicyInternal_WritePropertyFunctor_operator_call

// @f4 0x1426e66a0
namespace ns_BSScript_ObjBindPolicyInternal_WriteAttachmentFunctor_operator_call {
struct Pair {
    void* first;
    void* second;
};
void BSScript_ObjectBindPolicy_WriteBoundInfo(void* first, void* second, void* value);

// Calls BSScript_ObjectBindPolicy_WriteBoundInfo with the pair and the value the second argument points to; answers 1.
uint32_t BSScript_ObjBindPolicyInternal_WriteAttachmentFunctor_operator_call(Pair* pair, void** value)
{
    BSScript_ObjectBindPolicy_WriteBoundInfo(pair->first, pair->second, *value);
    return 1;
}
}   // namespace ns_BSScript_ObjBindPolicyInternal_WriteAttachmentFunctor_operator_call

// @f4 0x1426e66f0
namespace ns_lambda_e352e1db_operator_call {
namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};
}

class BSStorage;
class BSFixedString;

namespace BSScript
{
	struct IHandleReaderWriter;

	namespace BoundScript
	{
		class SimpleValue;
	}

	struct WritePropertyClosure;

	class ObjectBindPolicy
	{
	private:
		static bool WritePropertyValue(BSStorage& arStorage, const IHandleReaderWriter& arHandleReaderWriter, const BSFixedString& arName, const BoundScript::SimpleValue& arValue);

		friend struct WritePropertyClosure;
	};

	// The functor ObjectBindPolicy hands to the property visitor when it saves an object's properties.
	struct WritePropertyClosure
	{
		BSContainer::ForEachResult lambda_e352e1db_operator_call(const BSFixedString& arName, const BoundScript::SimpleValue& arValue);

		unsigned char* pSuccess;
		BSStorage* pStorage;
		const IHandleReaderWriter* pHandleReaderWriter;
	};

	BSContainer::ForEachResult WritePropertyClosure::lambda_e352e1db_operator_call(const BSFixedString& arName, const BoundScript::SimpleValue& arValue)
	{
		const int written = (*pSuccess && ObjectBindPolicy::WritePropertyValue(*pStorage, *pHandleReaderWriter, arName, arValue)) ? 1 : 0;
		*pSuccess = static_cast<unsigned char>(written);
		// Keep visiting only while every property has been written.
		return *pSuccess != 0 ? BSContainer::kContinue : BSContainer::kStop;
	}
}
}   // namespace ns_lambda_e352e1db_operator_call

// @f4 0x1426e6760
namespace ns_BSTSmallSharedArray_Add_BSScriptObjectBindPolicy {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct RefCounted
{
    volatile long refCount;
};

// Intrusive smart pointer (refcount at +0).
struct RefPtr
{
    RefPtr(const RefPtr& other) throw()
    {
        ptr = other.ptr;
        if (other.ptr)
            _InterlockedIncrement(&other.ptr->refCount);
    }

    RefCounted* ptr;
};
struct SmallRefArray
{
    uint32_t count;
    union
    {
        RefCounted* single;
        RefPtr* data;
    };
};

void BSTSmallSharedArray_Add_BSScriptObjectBindPolicy(SmallRefArray* array, const RefPtr& value)
{
    if (array->count == 0)
    {
        new (&array->single) RefPtr(value);
        array->count = 1;
        return;
    }
    uint32_t count = array->count;
    uint32_t newCount = count + 1;
    array->count = newCount;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    size_t size = newCount * sizeof(RefPtr);
    RefPtr* newData = (RefPtr*)((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    if (count == 1)
    {
        memcpy_s(newData, size, &array->single, count * sizeof(RefPtr));
    }
    else
    {
        memcpy_s(newData, size, array->data, count * sizeof(RefPtr));
        void* old = array->data;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(old, false);
    }
    new (&newData[count]) RefPtr(value);
    array->data = newData;
}
}   // namespace ns_BSTSmallSharedArray_Add_BSScriptObjectBindPolicy

// @f4 0x1426e68d0
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSScriptObjectBindPolicy {
extern void* BSTSmallSharedArray_operator_assign_BSScriptObjectBindPolicy(void* dst, const void* src);
extern void BSTSmartPointer_scalar_deleting_dtor_BGSGameScriptObjectBindPolicy(void* elem, unsigned int flags);

struct SmallSharedArray {
    uint32_t size;
    uint32_t unk04;
    uint64_t data;

    __forceinline SmallSharedArray& operator=(const SmallSharedArray& o) {
        BSTSmallSharedArray_operator_assign_BSScriptObjectBindPolicy(this, &o);
        return *this;
    }
    __forceinline ~SmallSharedArray() {
        if (size == 1) {
            BSTSmartPointer_scalar_deleting_dtor_BGSGameScriptObjectBindPolicy(&data, 0);
        }
    }
};

struct ScatterEntry {
    uint64_t key;
    SmallSharedArray value;
    ScatterEntry* next;

    __forceinline ~ScatterEntry() {
        next = 0;
    }
};

struct ExtractFunctor {
    SmallSharedArray* outValue;
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, ExtractFunctor* pred);
};

// src: PC_PDB_2019 0x1426e68d0
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, ExtractFunctor* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry* prev = 0;
            do {
                if (cur->key == *key) {
                    *pred->outValue = cur->value;
                    ScatterEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry();
                    } else {
                        cur->~ScatterEntry();
                        memcpy_s(cur, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSScriptObjectBindPolicy

// @f4 0x1426e69f0
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSScriptObjectBindPolicy_2 {
extern void BSTSmartPointer_scalar_deleting_dtor_BGSGameScriptObjectBindPolicy(void* elem, unsigned int flags);

struct SmallSharedArray {
    uint32_t size;
    uint32_t unk04;
    uint64_t data;

    __forceinline ~SmallSharedArray() {
        if (size == 1) {
            BSTSmartPointer_scalar_deleting_dtor_BGSGameScriptObjectBindPolicy(&data, 0);
        }
    }
};

struct ScatterEntry {
    uint64_t key;
    SmallSharedArray value;
    ScatterEntry* next;

    __forceinline ~ScatterEntry() {
        next = 0;
    }
};

struct AlwaysMatch {};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, AlwaysMatch* pred);
};

// src: PC_PDB_2019 0x1426e69f0
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, AlwaysMatch* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry* prev = 0;
            do {
                if (cur->key == *key) {
                    ScatterEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry();
                    } else {
                        cur->~ScatterEntry();
                        memcpy_s(cur, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSScriptObjectBindPolicy_2

// @f4 0x1426e6b80
namespace ns_BSTSmallSharedArray_CopyFrom {
struct BSTSmartPointerIntrusiveRefCount {};
class BSFixedString { public: ~BSFixedString() throw(); void* data; };
class BSScrapArrayAllocator { public: void* allocator; void* data; uint64_t capacity; };
namespace BSScript { class BoundScript; }

class MemoryManager {
public:
    void Deallocate(void* apMem, bool abAligned) throw();
protected:
    static void UpdateInitState(char* apName, unsigned int* apState) throw();
    friend class BSScript::BoundScript;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void* ourMalloc(unsigned __int64 aSize) throw();

namespace BSScript {
class BoundScript {
public:
    ~BoundScript() throw() { ClearProperties(); }
    void ClearProperties() throw();
    static void operator delete(void* apMem) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, (unsigned int*)&MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(apMem, false);
    }
    volatile long refCount;
    BSFixedString name;
};
}

template <class T, class Policy> class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) throw() : pPtr(other.pPtr)
    {
        if (other.pPtr)
            _InterlockedIncrement(&other.pPtr->refCount);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other) throw()
    {
        T* incoming = other.pPtr;
        T* old = pPtr;
        if (incoming != old) {
            if (incoming)
                _InterlockedIncrement(&incoming->refCount);
            pPtr = incoming;
            if (old && !_InterlockedDecrement(&old->refCount))
                delete old;
        }
        return *this;
    }
    T* pPtr;
};

template <class T, class A> class BSTArray;
template <class T> class BSTSmallSharedArray {
public:
    template <class A> void CopyFrom(const BSTArray<T, A>& arInArray);
    void Clear() throw();

    uint32_t uiSize;
    uint32_t pad;
    T* pExternalStorage;
};

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    T* Data() const { return (T*)this->data; }
};

typedef BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> BoundScriptPtr;

// src: PC_PDB_2019 0x1426e6b80
template <>
template <>
void BSTSmallSharedArray<BoundScriptPtr>::CopyFrom<BSScrapArrayAllocator>(const BSTArray<BoundScriptPtr, BSScrapArrayAllocator>& arInArray)
{
    uint32_t newSize = arInArray.size;
    if (newSize != uiSize) {
        Clear();
        uiSize = newSize;
        if (newSize == 1) {
            new (&pExternalStorage) BoundScriptPtr(arInArray.Data()[0]);
        } else if (newSize > 1) {
            pExternalStorage = (BoundScriptPtr*)ourMalloc((unsigned __int64)newSize << 3);
            for (uint32_t i = 0; i < uiSize; ++i)
                new (&pExternalStorage[i]) BoundScriptPtr(arInArray.Data()[i]);
        }
    } else {
        BoundScriptPtr* dest = uiSize > 1 ? pExternalStorage : (BoundScriptPtr*)&pExternalStorage;
        for (uint32_t i = 0; i < uiSize; ++i)
            dest[i] = arInArray.Data()[i];
    }
}
}   // namespace ns_BSTSmallSharedArray_CopyFrom

// @f4 0x1426e6cf0
namespace ns_BSTSmallSharedArray_CopyTo {
extern "C" void BSTArray_SetSize_BSScriptObjectBindPolicy(void* self, uint32_t count);
extern "C" void BSScript_BoundScript_ClearProperties(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* self, void* a);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool a);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
};

struct Cls {
    uint32_t size;
    uint32_t unk04;
    void* data;
};

struct Dst {
    uint8_t unk00[8];
    void** data;
};

extern "C" void BSTSmallSharedArray_CopyTo(Cls* self, Dst* dst)
{
    BSTArray_SetSize_BSScriptObjectBindPolicy(dst, self->size);
    uint32_t count = self->size;
    void** src;
    if (count > 1) {
        src = static_cast<void**>(self->data);
    } else {
        src = &self->data;
    }
    uint32_t i = 0;
    if (count != 0) {
        do {
            void** slot = &dst->data[i];
            void* old = *slot;
            void* nw = src[i];
            if (nw != old) {
                if (nw != nullptr) {
                    _InterlockedIncrement(&static_cast<RefCounted*>(nw)->refCount);
                }
                *slot = nw;
                if (old != nullptr) {
                    if (_InterlockedDecrement(&static_cast<RefCounted*>(old)->refCount) == 0) {
                        BSScript_BoundScript_ClearProperties(old);
                        BSFixedString_dtor(reinterpret_cast<uint8_t*>(old) + 8);
                        if (MemoryManager_Instance_uiinitFence != 2) {
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, old, false);
                    }
                }
            }
            ++i;
        } while (i < self->size);
    }
}
}   // namespace ns_BSTSmallSharedArray_CopyTo

// @f4 0x1426e6df0
namespace ns_BSTArray_ForEach_BSScriptObjectBindPolicy {
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* get() const { return pPtr; }
    T* pPtr;
};

namespace BSScript
{
    class BoundScript;
    namespace ObjBindPolicyInternal { class CalculateAttachmentSizeFunctor; }

    class ObjectBindPolicy
    {
    protected:
        static unsigned int GetBoundInfoSaveSize(const BoundScript* apScript);
        friend class ObjBindPolicyInternal::CalculateAttachmentSizeFunctor;
    };

    namespace ObjBindPolicyInternal
    {
        class CalculateAttachmentSizeFunctor
        {
        public:
            BSContainer::ForEachResult operator()(const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& arScript)
            {
                uiSize += ObjectBindPolicy::GetBoundInfoSaveSize(arScript.get());
                return BSContainer::kContinue;
            }

            unsigned int uiSize;
        };
    }
}

class BSScrapArrayAllocator
{
public:
    void* pScrapHeap;       // 0x00
    void* pBuffer;          // 0x08
    uint32_t uiCapacity;    // 0x10
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? 0 : (T*)this->pBuffer; }
    T* end() { return size == 0 ? 0 : (T*)this->pBuffer + size; }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 0x1426e6df0
template <>
template <>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::ForEach<BSScript::ObjBindPolicyInternal::CalculateAttachmentSizeFunctor>(BSScript::ObjBindPolicyInternal::CalculateAttachmentSizeFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount>& item : *this)
    {
        result = functor(item);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_BSScriptObjectBindPolicy

// @f4 0x1426e6e50
namespace ns_BSTObjectArena_ForEach_BSScript_ClearDiskLoadedBoundInfoFunctor {
// The callee looks up and visits one item. Declared by its address in the shared symbol map.
void BSScript_ObjectBindPolicy_ClearDiskLoadedBoundInfo(void* owner, void* item);

struct ListNode {
    void* value;
};

struct Chunk {
    ListNode items[32];
    Chunk* next;
};

// The iterator holds the current chunk, the current item pointer and the remaining count.
struct Iter {
    char reserved0[8];
    Chunk* chunk;
    char reserved1[0x20];
    ListNode* current;
    uint32_t remaining;
};

// Visits every remaining item, walking chunk by chunk when a chunk is exhausted.
extern "C" int BSTObjectArena_ForEach_BSScript_ClearDiskLoadedBoundInfoFunctor(Iter* self, void** visitor)
{
    Chunk* chunk = self->chunk;
    uint32_t count = self->remaining;
    ListNode* item = self->current;
    ListNode* end = (ListNode*)&chunk->next;

    while (count) {
        void* value = item->value;
        void* owner = *visitor;
        --count;
        BSScript_ObjectBindPolicy_ClearDiskLoadedBoundInfo(owner, value);
        ++item;
        if (item >= end) {
            chunk = chunk->next;
            if (chunk) {
                item = chunk->items;
                end = (ListNode*)&chunk->next;
            }
        }
    }
    return true;
}
}   // namespace ns_BSTObjectArena_ForEach_BSScript_ClearDiskLoadedBoundInfoFunctor

// @f4 0x1426e6f00
namespace ns_BSTSmallSharedArray_ForEach_BSScript_ObjBindPolicyInternal_FindBoundObjectOnChildFunctor {
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* ptr;
};

namespace BSScript
{
class BoundScript
{
public:
    uint64_t unk00;
    uint64_t unk08;
    unsigned int eScriptType : 3;
};

class IFindBoundObjectFunctor
{
public:
    virtual ~IFindBoundObjectFunctor() {}
    virtual bool operator()(const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& arScript) const = 0;
};

namespace ObjBindPolicyInternal
{
class FindBoundObjectOnChildFunctor
{
public:
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& arScript)
    {
        bFound = bFound || (arScript.ptr && arScript.ptr->eScriptType != 3 && kFunctor(arScript));
        return bFound ? BSContainer::kStop : BSContainer::kContinue;
    }

    const IFindBoundObjectFunctor& kFunctor;
    bool bFound;
};
}
}

template <class T>
class BSTSmallSharedArray
{
public:
    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& arFunctor) const;

    unsigned int uiSize;
    union
    {
        T* pExternalStorage;
        unsigned char InternalStorage[sizeof(T)];
    };
};

// src: PC_PDB_2019 0x1426e6f00
template <class T>
template <class Functor>
BSContainer::ForEachResult BSTSmallSharedArray<T>::ForEach(Functor& arFunctor) const
{
    const T* pArray = (uiSize > 1) ? pExternalStorage : reinterpret_cast<const T*>(InternalStorage);
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (unsigned int i = 0; i < uiSize && eResult == BSContainer::kContinue; ++i)
    {
        eResult = arFunctor(pArray[i]);
    }
    return eResult;
}

template BSContainer::ForEachResult
BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> >::ForEach<
    BSScript::ObjBindPolicyInternal::FindBoundObjectOnChildFunctor>(
    BSScript::ObjBindPolicyInternal::FindBoundObjectOnChildFunctor& arFunctor) const;
}   // namespace ns_BSTSmallSharedArray_ForEach_BSScript_ObjBindPolicyInternal_FindBoundObjectOnChildFunctor

// @f4 0x1426e6fa0
namespace ns_BSTSmallSharedArray_ForEach_BSScriptObjectBindPolicy {
struct Stream;
struct Record;
struct Entry
{
    Record* record;
};

struct EntryArray
{
    uint32_t count;
    union
    {
        Entry* allocated;
        Entry embedded;
    };
};

uint32_t BSScript_ObjBindPolicyInternal_FindBoundObjectOnParentFunctor_operator_call(Stream* stream, const Entry* entry);

void BSTSmallSharedArray_ForEach_BSScriptObjectBindPolicy(const EntryArray* entries, Stream* stream)
{
    const Entry* data;
    if (entries->count > 1)
        data = entries->allocated;
    else
        data = &entries->embedded;

    uint32_t status = 1;
    for (uint32_t index = 0; index < entries->count && status == 1; ++index)
        status = BSScript_ObjBindPolicyInternal_FindBoundObjectOnParentFunctor_operator_call(stream, data + index);
}
}   // namespace ns_BSTSmallSharedArray_ForEach_BSScriptObjectBindPolicy

// @f4 0x1426e7070
namespace ns_BSTArray_ForEach_BSScript_ObjBindPolicyInternal_WriteAttachmentFunctor {
class BSStorage;
class BSScrapArrayAllocator;
struct BSTSmartPointerIntrusiveRefCount;

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

namespace BSScript {
class BoundScript;
struct IHandleReaderWriter;

class ObjectBindPolicy {
    friend class ObjBindPolicyInternal;
protected:
    static bool WriteBoundInfo(BSStorage&, const IHandleReaderWriter&, const BoundScript*);
};

class ObjBindPolicyInternal : public ObjectBindPolicy {
public:
    class WriteAttachmentFunctor {
    public:
        BSContainer::ForEachResult operator()(const BoundScript* script) const {
            WriteBoundInfo(rStorage, HandleReaderWriter, script);
            return BSContainer::kContinue;
        }

        BSStorage& rStorage;
        const IHandleReaderWriter& HandleReaderWriter;
    };
};
}

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* get() const { return pointer; }

private:
    T* pointer;
};

class BSScrapArrayAllocator {
protected:
    void* heap;
    void* data;
    uint32_t capacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        explicit iterator(T* current = nullptr) : current(current) {}
        T& operator*() const { return *current; }
        iterator& operator++() { ++current; return *this; }
        bool operator!=(const iterator& other) const { return current != other.current; }

    private:
        T* current;
    };

    iterator begin() {
        if (!size) {
            return iterator();
        }
        return iterator(static_cast<T*>(this->data));
    }

    iterator end() {
        if (!size) {
            return iterator();
        }
        return iterator(static_cast<T*>(this->data) + size);
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor);
};

typedef BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> BoundScriptPtr;
typedef BSScript::ObjBindPolicyInternal::WriteAttachmentFunctor WriteAttachmentFunctor;

// src: PC_PDB_2019 0x1426e7070
template <>
template <>
BSContainer::ForEachResult BSTArray<BoundScriptPtr, BSScrapArrayAllocator>::ForEach<WriteAttachmentFunctor>(
    WriteAttachmentFunctor& functor) {
    for (const BoundScriptPtr& script : *this) {
        if (functor(script.get()) == BSContainer::kStop) {
            return BSContainer::kStop;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_ForEach_BSScript_ObjBindPolicyInternal_WriteAttachmentFunctor

// @f4 0x1426e70d0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_478989ba {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->pData); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->pData) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace BSScript {
// A script bound to an object.  src: modding community (Buffout 4 PDB, name)
class BoundScript {
public:
    // A property value.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (0x18 bytes)
    struct SimpleValue {
        uint64_t data[3];
    };
};

namespace ObjBindPolicyInternal {
// Works out the saved size of properties.  src: modding community (Buffout 4 PDB, name)
class CalculatePropertySizeFunctor {
public:
    // BSScript::ObjBindPolicyInternal::CalculatePropertySizeFunctor::CalculatePropertySize  // src: modding community (Buffout 4 PDB)
    uint32_t BSScript_ObjBindPolicyInternal_CalculatePropertySizeFunctor_CalculatePropertySize(BSFixedString& name, BoundScript::SimpleValue& value);
};
}
}

// A hash table: property names to values.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class PropertyTable {
public:
    struct Entry {
        BSFixedString key;
        BSScript::BoundScript::SimpleValue value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_478989bab2b954b9c5ffc12034a88c04_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_478989ba(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_478989bab2b954b9c5ffc12034a88c04_: adds up the size of each property (its type has no name in C++).
struct AddPropertySizes {
    BSContainer::ForEachResult operator()(BSFixedString& name, BSScript::BoundScript::SimpleValue& value)
    {
        total += calculator.BSScript_ObjBindPolicyInternal_CalculatePropertySizeFunctor_CalculatePropertySize(name, value);
        return BSContainer::kContinue;
    }

    uint32_t& total;
    BSScript::ObjBindPolicyInternal::CalculatePropertySizeFunctor& calculator;
};

// Calls the functor on each used entry until it says to stop.
template <>
void PropertyTable::BSTScatterTableBase_ForEachImpl_lambda_478989ba<AddPropertySizes>(AddPropertySizes& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_478989ba

// @f4 0x1426e7180
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_e352e1db {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->pData); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->pData) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A store that script data is written to.  src: modding community (Buffout 4 PDB, name)
class BSStorage;

namespace BSScript {
// Reads and writes object handles.  src: RTTI
class IHandleReaderWriter;

// A script bound to an object.  src: modding community (Buffout 4 PDB, name)
class BoundScript {
public:
    // A property value.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (0x18 bytes)
    struct SimpleValue {
        uint64_t data[3];
    };
};

// How script objects are bound to game objects.  src: RTTI
class ObjectBindPolicy {
public:
    // BSScript::ObjectBindPolicy::WritePropertyValue  // src: modding community (Buffout 4 PDB)
    static bool BSScript_ObjectBindPolicy_WritePropertyValue(BSStorage& storage, IHandleReaderWriter& handles, BSFixedString& name, BoundScript::SimpleValue& value);
};
}

// A hash table: property names to values.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class PropertyTable {
public:
    struct Entry {
        BSFixedString key;
        BSScript::BoundScript::SimpleValue value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_e352e1dbce757d21dde233875143b6f8_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_e352e1db(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_e352e1dbce757d21dde233875143b6f8_: writes each property until one fails (its type has no name in C++).
struct WriteProperties {
    BSContainer::ForEachResult operator()(BSFixedString& name, BSScript::BoundScript::SimpleValue& value)
    {
        ok = ok && BSScript::ObjectBindPolicy::BSScript_ObjectBindPolicy_WritePropertyValue(storage, handles, name, value);
        return ok ? BSContainer::kContinue : BSContainer::kStop;
    }

    bool& ok;
    BSStorage& storage;
    BSScript::IHandleReaderWriter& handles;
};

// Calls the functor on each used entry until it says to stop.
template <>
void PropertyTable::BSTScatterTableBase_ForEachImpl_lambda_e352e1db<WriteProperties>(WriteProperties& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_e352e1db

// @f4 0x1426e7510
namespace ns_BSScript_BoundScript_ForEachProperty_BSScript_ObjBindPolicyInternal_CalculatePropertySizeFunctor {
struct Entry
{
    char data[0x20];
    char& first() { return data[0]; }
};

struct Table
{
    char pad00[0x10];
    uint32_t sizeBits;          // 0x10: entry count in the upper bits
    uint32_t pad14;
    Entry entries[1]; // 0x18
};

uint32_t BSScript_ObjBindPolicyInternal_CalculatePropertySizeFunctor_CalculatePropertySize(uint32_t* accumulator, void* first, void* second);

int BSScript_BoundScript_ForEachProperty(Table* table, uint32_t* total)
{
    uint32_t count = table->sizeBits >> 3;
    for (uint32_t i = 0; i < count; ++i)
        *total += BSScript_ObjBindPolicyInternal_CalculatePropertySizeFunctor_CalculatePropertySize(total, &table->entries[i].data[0], &table->entries[i].data[8]);
    return 1;
}
}   // namespace ns_BSScript_BoundScript_ForEachProperty_BSScript_ObjBindPolicyInternal_CalculatePropertySizeFunctor

// @f4 0x1426e7570
namespace ns_BSScript_BoundScript_ForEachProperty_BSScript_ObjBindPolicyInternal_WritePropertyFunctor {
// src: PC_PDB_2019 0x1426e7570

namespace BSContainer
{
    enum ForEachResult : int
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BSScript
{
    class BSStorage
    {
    };

    class IHandleReaderWriter
    {
    };

    class BoundScript
    {
    public:
        struct SimpleValue
        {
            uint64_t unk00;  // 0x00
            uint64_t unk08;  // 0x08
            uint64_t unk10;  // 0x10
        };

        struct Property
        {
            BSFixedString Name;    // 0x00
            SimpleValue Value;     // 0x08
        };

        uint64_t unk00;       // 0x00
        BSFixedString sType;  // 0x08
        uint32_t eDiffType : 3;        // 0x10
        uint32_t uiPropertyCount : 29; // 0x10

        template <class Functor>
        BSContainer::ForEachResult ForEachProperty(Functor& arFunc) const;
    };

    namespace ObjBindPolicyInternal
    {
        class WritePropertyFunctor;
    }
}

bool BSScript_ObjectBindPolicy_WritePropertyValue(BSScript::BSStorage& arStorage, const BSScript::IHandleReaderWriter& arReaderWriter,
                   const BSFixedString& arName, const BSScript::BoundScript::SimpleValue& arValue);

namespace BSScript
{
    namespace ObjBindPolicyInternal
    {
        class WritePropertyFunctor
        {
        public:
            BSContainer::ForEachResult operator()(const BoundScript::Property& arProperty)
            {
                bSuccess = bSuccess && BSScript_ObjectBindPolicy_WritePropertyValue(rStorage, HandleReaderWriter, arProperty.Name, arProperty.Value);
                return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
            }

            BSStorage& rStorage;                           // 0x00
            const IHandleReaderWriter& HandleReaderWriter;  // 0x08
            bool bSuccess;                                 // 0x10
        };
    }
}

template <class Functor>
BSContainer::ForEachResult BSScript::BoundScript::ForEachProperty(Functor& arFunc) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    const uint32_t uiCount = uiPropertyCount;
    for (uint32_t i = 0; i < uiCount; ++i)
    {
        if (eResult != BSContainer::kContinue)
            break;
        eResult = arFunc(((const Property*)((const char*)this + 0x18))[i]);
    }
    return eResult;
}

template BSContainer::ForEachResult BSScript::BoundScript::ForEachProperty<BSScript::ObjBindPolicyInternal::WritePropertyFunctor>(
    BSScript::ObjBindPolicyInternal::WritePropertyFunctor& arFunc) const;
}   // namespace ns_BSScript_BoundScript_ForEachProperty_BSScript_ObjBindPolicyInternal_WritePropertyFunctor

// @f4 0x1426e7600
namespace ns_BSTScatterTableKernel_GetAt_BSScriptObjectBindPolicy {
struct ScatterValue {
    void* first;
    void* second;
};

void BSTSmallSharedArray_operator_assign_BSScriptObjectBindPolicy(ScatterValue& out, const ScatterValue* value);

struct ScatterEntry {
    uint64_t key;
    ScatterValue value;
    ScatterEntry* next;
};

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    ScatterEntry* sentinel;

    bool GetImpl(ScatterEntry* entries, uint32_t hash, const uint64_t& key, ScatterValue& out);
};

// src: reasoned name (scatter-table lookup that copies the value out when the key is found)
bool ScatterTable::GetImpl(ScatterEntry* entries, uint32_t hash, const uint64_t& key,
                                    ScatterValue& out)
{
    ScatterEntry* result = 0;
    if (entries) {
        ScatterEntry* e = &entries[hash & (capacity - 1)];
        if (e && e->next) {
            do {
                if (e->key == key) {
                    result = e;
                    break;
                }
                e = e->next;
            } while (e && e != sentinel);
        }
    }
    bool found = result != 0;
    if (found)
        BSTSmallSharedArray_operator_assign_BSScriptObjectBindPolicy(out, &result->value);
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScriptObjectBindPolicy

// @f4 0x1426e7670
namespace ns_BSTScatterTableKernel_GetAt_BSScriptObjectBindPolicy_2 {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void BSTSmartPointer_operator_assign_BGSGameScriptFragmentSystem_2(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt_BSScriptObjectBindPolicy(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        BSTSmartPointer_operator_assign_BGSGameScriptFragmentSystem_2(context, &found->value);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScriptObjectBindPolicy_2

// @f4 0x1426e76e0
namespace ns_BSTScatterTableBase_KillTable_BSScriptObjectBindPolicy {
struct MemoryManager;
struct TableAllocator;
struct EntryValue;

struct FixedString
{
    const char* text;
};

struct EntryValue
{
    long referenceCount;
    FixedString name;
};

struct TableEntry
{
    FixedString key;
    EntryValue* value;
    TableEntry* chainLink;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void ScrapHeap_Deallocate(TableAllocator* allocator, TableEntry* entries);
void BSFixedString_dtor(FixedString* text);
void BSScript_BoundScript_ClearProperties(EntryValue* value);

struct EntryTable
{
    typedef void (*EntryCallback)(const FixedString* key, EntryValue** value);

    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearch;
    TableEntry* chainEnd;
    TableAllocator* allocator;
    TableEntry* entries;

    void BSTScatterTableBase_KillTable_BSScriptObjectBindPolicy(EntryCallback callback, bool releaseStorage);
};

void EntryTable::BSTScatterTableBase_KillTable_BSScriptObjectBindPolicy(EntryCallback callback, bool releaseStorage)
{
    TableEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        if (remaining)
        {
            do
            {
                --remaining;
                if (entry->chainLink)
                {
                    callback(&entry->key, &entry->value);
                    EntryValue* value = entry->value;
                    entry->chainLink = 0;
                    if (value && _InterlockedDecrement(&value->referenceCount) == 0)
                    {
                        BSScript_BoundScript_ClearProperties(value);
                        BSFixedString_dtor(&value->name);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, value, false);
                    }
                    BSFixedString_dtor(&entry->key);
                }
                ++entry;
            } while (remaining);
        }
        if (releaseStorage)
        {
            ScrapHeap_Deallocate(allocator, entries);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeSearch = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSScriptObjectBindPolicy

// @f4 0x1426e77e0
namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_BSScript_MergedBoundScript_bool {
// src: symbol map (destructor symbol)
struct BSFixedString
{
    ~BSFixedString();
    const char* data;   // 0x00
};

// One chained hash-map slot with two string handles.  src: reasoned name
struct ValueHandle
{
    void* unk00;
};

void BSScript_MergedBoundScript_dtor(ValueHandle* value);

struct MapEntry
{
    BSFixedString key;              // 0x00
    ValueHandle value;    // 0x08
    uint64_t unk10;
    MapEntry* next;       // 0x18
};

// src: reasoned name
struct HashMap
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry* buckets;    // 0x20
};

typedef void (*EntryCallback)(MapEntry* entry, ValueHandle* value);

void ScrapHeap_Deallocate(void* allocator, void* memory);

void BSTScatterTableBase_KillTable_void_BSFixedString_BSScript_MergedBoundScript_bool(HashMap* map, EntryCallback callback, bool freeBuckets)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                    BSScript_MergedBoundScript_dtor(&entry->value);
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            ScrapHeap_Deallocate(map->allocator, map->buckets);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_BSScript_MergedBoundScript_bool

// @f4 0x1426e78a0
namespace ns_BSTScatterTableBase_KillTable_BSScriptObjectBindPolicy_2 {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, bool);
void BSFixedString_dtor(void*) throw();
void BSTSmallSharedArray_Clear(void*);
void BSScript_BoundScript_ClearProperties(void*);

struct BoundScript { volatile long refCount; };

struct SharedArray
{
    int type;
    uint8_t pad4[0x4];
    BoundScript* script;
};

struct EntryView
{
    uint8_t pad0[0x8];
    uint8_t* occupied;
};

struct ClearAttachedScriptsFunctor {};

static inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, memory, false);
}

static inline void ReleaseScript(BoundScript* script)
{
    if (script != 0 && _InterlockedDecrement(&script->refCount) == 0)
    {
        BSScript_BoundScript_ClearProperties(script);
        BSFixedString_dtor((uint8_t*)script + 8);
        FreeMemory(script);
    }
}

struct BSTScatterTableBase
{
    uint8_t pad0[0x4];
    unsigned int m4;
    unsigned int m8;
    unsigned int mc;
    uint8_t pad10[0x10];
    uint8_t* pTable;

    void KillTable(ClearAttachedScriptsFunctor& aFunctor, bool abFreeMemory);
};

void BSTScatterTableBase::KillTable(ClearAttachedScriptsFunctor& aFunctor, bool abFreeMemory)
{
    uint8_t* nullPtr = 0;
    uint8_t* entry = pTable;
    if (entry != nullPtr)
    {
        unsigned int remaining = m4;
        if (remaining != 0)
        {
            entry += 0x10;
            do
            {
                --remaining;
                if ((&((EntryView*)entry)->occupied)[0] != nullPtr)
                {
                    SharedArray array;
                    int type = *(int*)((uint8_t*)entry - 8);
                    (&array.type)[0] = type;
                    if (type == 1)
                    {
                        (&array.script)[0] = *(BoundScript**)entry;
                        if ((&array.script)[0] != 0)
                            _InterlockedIncrement(&(&array.script)[0]->refCount);
                    }
                    else
                    {
                        (&array.script)[0] = *(BoundScript**)entry;
                    }
                    BSTSmallSharedArray_Clear(&array);
                    if ((&array.type)[0] == 1)
                        ReleaseScript((&array.script)[0]);
                    auto t1 = (EntryView*)entry;
                    (&(t1)->occupied)[0] = nullPtr;
                    if (*(int*)((uint8_t*)entry - 8) == 1)
                        ReleaseScript(*(BoundScript**)entry);
                }
                entry += 0x20;
            } while (remaining != 0);
        }
        if (abFreeMemory)
        {
            FreeMemory(pTable);
            m4 = 0;
            pTable = nullPtr;
        }
    }
    else
    {
        m4 = 0;
    }
    m8 = m4;
    mc = m4;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSScriptObjectBindPolicy_2

// @f4 0x1426e7bb0
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_56_char_56_BSScript_ErrorLogger_Severity {
struct StringReference
{
    const void* entry;
};

struct CachedMessage
{
    const void* dispatch;
    const char* text;
    StringReference cachedText;
};

struct ErrorReporter;
struct ErrorReporterDispatch
{
    void (*precedingMethods[61])();
    void (*Log)(ErrorReporter* reporter, CachedMessage* message, uint32_t severity);
};

struct ErrorReporter
{
    const ErrorReporterDispatch* dispatch;
};

extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];

void BSScript_ICachedErrorMessage_ctor(CachedMessage* message);
void BSScript_ICachedErrorMessage_dtor(CachedMessage* message);
void BSFixedString_ctor_void(StringReference* string);
void BSFixedString_dtor(StringReference* string);

void BSScript_IVirtualMachine_PostErrorToLogger_char_56_char_56_BSScript_ErrorLogger_Severity(ErrorReporter* reporter, const char* text, uint32_t severity)
{
    CachedMessage message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.text = text;
    message.dispatch = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor_void(&message.cachedText);
    reporter->dispatch->Log(reporter, &message, severity);
    BSFixedString_dtor(&message.cachedText);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_56_char_56_BSScript_ErrorLogger_Severity

// @f4 0x1426e7c30
namespace ns_BSTScatterTableKernel_SetAt_BSScriptObjectBindPolicy {
struct FixedStr {
    void* pData;
};

struct RefObj {
    volatile long refCount;
};

struct SmartPtr {
    RefObj* ptr;
    __forceinline SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

extern "C" {
void BSFixedString_ctor_BSFixedString(FixedStr* dst, const FixedStr* src);
void BSTSmartPointer_operator_assign_BGSGameScriptFragmentSystem_2(SmartPtr* dst, const SmartPtr* src);
}

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_BSScriptObjectBindPolicy(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const SmartPtr* value);

struct ScatterEntry {
    FixedStr key;
    SmartPtr value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const SmartPtr& newValue)
        : value(newValue) {
        BSFixedString_ctor_BSFixedString(&key, &newKey);
        next = nextEntry;
    }
};

struct FixedStrWrap {
    void* pData;
    __forceinline FixedStrWrap(const FixedStrWrap& o) {
        BSFixedString_ctor_BSFixedString((FixedStr*)this, (const FixedStr*)&o);
    }
};

struct ScatterEntryB {
    FixedStrWrap key;
    SmartPtr value;
    ScatterEntryB* next;

    __forceinline ScatterEntryB(ScatterEntryB* nextEntry, const FixedStrWrap& newKey, const SmartPtr& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntryB* BSTScatterTableKernel_GetNewEntry_BSScriptObjectBindPolicy(ScatterTable* table, ScatterEntryB* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntryB* sentinel;
    bool SetAt(ScatterEntryB* entries, uint32_t hash, const FixedStrWrap* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x1426e7c30
bool ScatterTable::SetAt(ScatterEntryB* entries, uint32_t hash, const FixedStrWrap* key, const SmartPtr* value) {
    bool result = false;
    if (entries) {
        ScatterEntryB* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntryB(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntryB* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    BSTSmartPointer_operator_assign_BGSGameScriptFragmentSystem_2(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntryB* freeEntry = BSTScatterTableKernel_GetNewEntry_BSScriptObjectBindPolicy(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key.pData, 0);
                    ScatterEntryB* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BSScriptObjectBindPolicy((ScatterEntry*)freeEntry, (ScatterEntry*)entry->next, (const FixedStr*)key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntryB), entry, sizeof(ScatterEntryB));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BSScriptObjectBindPolicy((ScatterEntry*)entry, (ScatterEntry*)sentinel, (const FixedStr*)key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptObjectBindPolicy

// @f4 0x1426e7f30
namespace ns_BSTScatterTableKernel_SetAt_BSScriptObjectBindPolicy_3 {
struct FixedStr { void* pData; };
struct ValObj {
    uint64_t unk00[3];
};

extern "C" {
void BSFixedString_ctor_BSFixedString(FixedStr* dst, const FixedStr* src);
void BSScript_BoundScript_SimpleValue_ctor_BSScript_BoundScript_SimpleValue(ValObj* dst, const ValObj* src);
void BSScript_BoundScript_SimpleValue_operator_assign(ValObj* dst, const ValObj* src);
}

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_BSScriptObjectBindPolicy_3(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const ValObj* value);

struct ScatterEntry {
    FixedStr key;
    ValObj value;
    ScatterEntry* next;
    __forceinline ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const ValObj& newValue) {
        BSFixedString_ctor_BSFixedString(&key, &newKey);
        BSScript_BoundScript_SimpleValue_ctor_BSScript_BoundScript_SimpleValue(&value, &newValue);
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScriptObjectBindPolicy_3(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const ValObj* value);
};

// src: PC_PDB_2019 0x1426e7f30
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const ValObj* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    BSScript_BoundScript_SimpleValue_operator_assign(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSScriptObjectBindPolicy_3(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BSScriptObjectBindPolicy_3(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BSScriptObjectBindPolicy_3(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptObjectBindPolicy_3

// @f4 0x1426e80a0
namespace ns_BSTScatterTableKernel_SetAt_BSScriptObjectBindPolicy_4 {
struct RefObj {
    volatile long refCount;
};

struct SmallSharedArr {
    uint32_t size;
    RefObj* data;

    __forceinline SmallSharedArr(const SmallSharedArr& o) {
        size = o.size;
        if (size == 1) {
            RefObj** slot = &data;
            if (slot) {
                *slot = o.data;
                RefObj* p = o.data;
                if (p) {
                    _InterlockedIncrement(&p->refCount);
                }
            }
        } else {
            data = o.data;
        }
    }
};

struct ScatterEntry;
struct ScatterTable;

extern "C" {
void BSTScatterTableKernel_ConstructEntry_BSScriptObjectBindPolicy_4(ScatterEntry* dst, ScatterEntry* next, const uint64_t* key, const SmallSharedArr* value);
void BSTSmallSharedArray_operator_assign_BSScriptObjectBindPolicy(SmallSharedArr* dst, const SmallSharedArr* src);
}
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScriptObjectBindPolicy_4(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterEntry {
    uint64_t key;
    SmallSharedArr value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const uint64_t& newKey, const SmallSharedArr& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const SmallSharedArr* value);
};

// src: PC_PDB_2019 0x1426e80a0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const SmallSharedArr* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    BSTSmallSharedArray_operator_assign_BSScriptObjectBindPolicy(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSScriptObjectBindPolicy_4(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BSScriptObjectBindPolicy_4(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BSScriptObjectBindPolicy_4(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptObjectBindPolicy_4

// @f4 0x1426e8260
namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptObjectBindPolicy {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BSScriptObjectBindPolicy(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSScriptObjectBindPolicy(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSScriptObjectBindPolicy(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSScriptObjectBindPolicy(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BSScriptObjectBindPolicy(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptObjectBindPolicy

// @f4 0x1426e82f0
namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptObjectBindPolicy_2 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BSScriptObjectBindPolicy_2(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSScriptObjectBindPolicy_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSScriptObjectBindPolicy_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSScriptObjectBindPolicy_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BSScriptObjectBindPolicy_2(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptObjectBindPolicy_2

// @f4 0x1426e8380
namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptObjectBindPolicy_3 {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);

struct Key
{
    uint64_t value;
};

struct Table
{
    bool BSTScatterTableKernel_SetAt_BSScriptObjectBindPolicy_3(void* entries, uint32_t hash, const Key* key, void* value, void* slot);
    void BSTScatterTableBase_Rehash_BSScriptObjectBindPolicy_3(); // grows the table
    void BSTScatterTableBase_SetAtImpl_BSScriptObjectBindPolicy_3(const Key* key, void* value, void* slot);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void*    entries; // 0x20
};

// Inserts the pair, growing the table until there is room for it.
void Table::BSTScatterTableBase_SetAtImpl_BSScriptObjectBindPolicy_3(const Key* key, void* value, void* slot)
{
    uint32_t crc;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&crc, key->value, 0);
    uint32_t hash = crc;
    while (!BSTScatterTableKernel_SetAt_BSScriptObjectBindPolicy_3(entries, hash, key, value, slot))
    {
        BSTScatterTableBase_Rehash_BSScriptObjectBindPolicy_3();
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptObjectBindPolicy_3

// @f4 0x1426e8410
namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptObjectBindPolicy_4 {
// BSTScatterTableBase_SetAtImpl_BSScriptObjectBindPolicy_4: inserts a_value under the pointer key *a_key, growing the table until the
// insert succeeds; a_inserted reports whether a new entry was made.

struct HashCode
{
    uint32_t value;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(HashCode* a_out, void* a_key, int a_unk);

struct PointerKeyMap
{
    void BSTScatterTableBase_SetAtImpl_BSScriptObjectBindPolicy_4(void** a_key, void* a_value, bool* a_inserted);
    bool BSTScatterTableKernel_SetAt_BSScriptObjectBindPolicy_4(void* a_entries, uint32_t a_hash, void** a_key, void* a_value, bool* a_inserted);
    void BSTScatterTableBase_Rehash_BSScriptObjectBindPolicy_4();

    unsigned char pad00[0x20];
    void* entries;
};

void PointerKeyMap::BSTScatterTableBase_SetAtImpl_BSScriptObjectBindPolicy_4(void** a_key, void* a_value, bool* a_inserted)
{
    HashCode hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *a_key, 0);
    uint32_t hashValue = hash.value;
    while (!BSTScatterTableKernel_SetAt_BSScriptObjectBindPolicy_4(entries, hashValue, a_key, a_value, a_inserted)) {
        BSTScatterTableBase_Rehash_BSScriptObjectBindPolicy_4();
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptObjectBindPolicy_4

// @f4 0x1426e84a0
namespace ns_BSScrapArray_ctor_u_int_BSScriptObjectBindPolicy {
class BSScrapArrayAllocator {
public:
    const void* vtable;
    void* owner;
    uint32_t scratch;
};

struct BSScrapArray {
    BSScrapArrayAllocator allocator;
    uint32_t size;
    uint32_t capacity;
};

void BSTArrayBase_ctor(void* arrayBase);

void BSTArrayBase_InitialReserve(void* arrayBase, BSTArrayBase::IAllocatorFunctor* functor, uint32_t capacity, uint32_t itemSize);

void* BSScrapArray_ctor_u_int_BSScriptObjectBindPolicy(BSScrapArray* array, uint32_t capacity)
{
    array->allocator.vtable = 0;
    array->allocator.owner = 0;
    array->allocator.scratch = 0;

    BSTArrayBase_ctor(&array->size);

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase::IAllocatorFunctor* baseFunctor = &functor;
    BSTArrayBase_InitialReserve(&array->size, baseFunctor, capacity, 8);
    return array;
}
}   // namespace ns_BSScrapArray_ctor_u_int_BSScriptObjectBindPolicy

// @f4 0x1426e8510
namespace ns_BSScrapArray_ctor_u_int_u_int_BSScriptObjectBindPolicy {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void BSTArrayBase_ctor(void* field);
void BSTArray_InitialSetup_BSScriptObjectBindPolicy(Object* object, uint32_t count, uint32_t flags);

Object* BSScrapArray_ctor_u_int_u_int_BSScriptObjectBindPolicy(Object* object, uint32_t count, uint32_t flags)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    BSTArrayBase_ctor(field);
    BSTArray_InitialSetup_BSScriptObjectBindPolicy(object, count, flags);
    return object;
}
}   // namespace ns_BSScrapArray_ctor_u_int_u_int_BSScriptObjectBindPolicy

// @f4 0x1426e8560
namespace ns_BSTArray_ctor_u_int_BSScriptObjectBindPolicy {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>
class BSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountScrapBSTArray* BSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 8  /* sizeof(BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>) */);
    return this;
}
}   // namespace ns_BSTArray_ctor_u_int_BSScriptObjectBindPolicy

// @f4 0x1426e85d0
namespace ns_BSTArray_ctor_u_int_u_int_BSScriptObjectBindPolicy {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void BSTArrayBase_ctor(void* field);
void BSTArray_InitialSetup_BSScriptObjectBindPolicy(Object* object, uint32_t count, uint32_t flags);

Object* BSTArray_ctor_BSScriptObjectBindPolicy(Object* object, uint32_t count, uint32_t flags)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    BSTArrayBase_ctor(field);
    BSTArray_InitialSetup_BSScriptObjectBindPolicy(object, count, flags);
    return object;
}
}   // namespace ns_BSTArray_ctor_u_int_u_int_BSScriptObjectBindPolicy

// @f4 0x1426e8640
namespace ns_BSTDefaultScrapScatterTable_ctor_BSScriptObjectBindPolicy {
void BSTScatterTableBase_ctor_BSScriptObjectBindPolicy(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_BSScriptObjectBindPolicy(void* apThis)
{
	BSTScatterTableBase_ctor_BSScriptObjectBindPolicy(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_BSScriptObjectBindPolicy

// @f4 0x1426e8660
namespace ns_BSTDefaultScrapScatterTable_ctor_void_BSScriptObjectBindPolicy {
extern const char BSTScatterTableKernel_deadbeef_399[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor_void_BSScriptObjectBindPolicy(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_399;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_void_BSScriptObjectBindPolicy

// @f4 0x1426e86c0
namespace ns_BSTDefaultScrapScatterTable_ctor_BSScriptObjectBindPolicy_2 {
void BSTScatterTableBase_ctor_BSScriptObjectBindPolicy_2(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_BSScriptObjectBindPolicy_2(void* apThis)
{
	BSTScatterTableBase_ctor_BSScriptObjectBindPolicy_2(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_BSScriptObjectBindPolicy_2

// @f4 0x1426e86e0
namespace ns_BSTDefaultScrapScatterTable_ctor_BSScriptObjectBindPolicy_3 {
void BSTScatterTableBase_ctor_BSScriptObjectBindPolicy_3(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_BSScriptObjectBindPolicy_3(void* apThis)
{
	BSTScatterTableBase_ctor_BSScriptObjectBindPolicy_3(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_BSScriptObjectBindPolicy_3

// @f4 0x1426e8700
namespace ns_BSTHashMapBase_ctor_BSScriptObjectBindPolicy {
void BSTScatterTableBase_ctor_BSScriptObjectBindPolicy(void*);

void* BSTHashMapBase_ctor_BSScriptObjectBindPolicy(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSScriptObjectBindPolicy(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BSScriptObjectBindPolicy

// @f4 0x1426e8720
namespace ns_BSTHashMapBase_ctor_void_BSScriptObjectBindPolicy {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_399;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_void_BSScriptObjectBindPolicy(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_399;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_void_BSScriptObjectBindPolicy

// @f4 0x1426e8780
namespace ns_BSTHashMapBase_ctor_BSScriptObjectBindPolicy_2 {
void BSTScatterTableBase_ctor_BSScriptObjectBindPolicy_2(void*);

void* BSTHashMapBase_ctor_BSScriptObjectBindPolicy_2(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSScriptObjectBindPolicy_2(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BSScriptObjectBindPolicy_2

// @f4 0x1426e87a0
namespace ns_BSTHashMapBase_ctor_BSScriptObjectBindPolicy_3 {
void BSTScatterTableBase_ctor_BSScriptObjectBindPolicy_3(void*);

void* BSTHashMapBase_ctor_BSScriptObjectBindPolicy_3(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSScriptObjectBindPolicy_3(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BSScriptObjectBindPolicy_3

// @f4 0x1426e87c0
namespace ns_BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x1426e8800
namespace ns_BSTScatterTableBase_ctor_BSScriptObjectBindPolicy {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_399;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[2];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t initialSize)
    : capacity(CalcPow2Cap(initialSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_399),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate_u_int64_u_int64(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BSScriptObjectBindPolicy

// @f4 0x1426e88f0
namespace ns_BSTScatterTableBase_ctor_void_BSScriptObjectBindPolicy {
extern const char BSTScatterTableKernel_deadbeef_399[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_void_BSScriptObjectBindPolicy(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_399;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_void_BSScriptObjectBindPolicy

// @f4 0x1426e8950
namespace ns_BSTScatterTableBase_ctor_BSScriptObjectBindPolicy_2 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_400;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[3];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x20)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t initialSize)
    : capacity(CalcPow2Cap(initialSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_400),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate_u_int64_u_int64(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BSScriptObjectBindPolicy_2

// @f4 0x1426e8a40
namespace ns_BSTScatterTableBase_ctor_BSScriptObjectBindPolicy_3 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_288;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[4];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x28)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t initialSize)
    : capacity(CalcPow2Cap(initialSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_288),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate_u_int64_u_int64(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BSScriptObjectBindPolicy_3

// @f4 0x1426e8b30
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSScriptObjectBindPolicy {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

void BSFixedString_ctor_BSFixedString(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

TargetObject* BSTScatterTableDefaultKVStorage_ctor_BSScriptObjectBindPolicy(TargetObject* object, void* context, void** source)
{
    BSFixedString_ctor_BSFixedString(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSScriptObjectBindPolicy

// @f4 0x1426e8b70
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BSScript_MergedBoundScript {
// A pooled string: the entry starts with its reference count.
struct StringEntry
{
    volatile long refCount; // 0x00
};

// src: modding community (BSFixedString)
struct BSFixedString_1426e8b70
{
    // Copy construction in place: shares the entry and takes a reference.
    void Construct(const BSFixedString_1426e8b70& other)
    {
        entry = other.entry;
        if (other.entry)
        {
            _InterlockedIncrement(&other.entry->refCount);
        }
    }

    void BSFixedString_ctor_BSFixedString(const char* text); // constructor from text

    StringEntry* entry;
};

struct Pair
{
    BSFixedString_1426e8b70 first;  // 0x00
    BSFixedString_1426e8b70 second; // 0x08
};

struct Entry
{
    Entry* BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BSScript_MergedBoundScript(const char* name, const Pair& pair);

    BSFixedString_1426e8b70 name;   // 0x00
    BSFixedString_1426e8b70 first;  // 0x08
    BSFixedString_1426e8b70 second; // 0x10
};

// Constructor: the name from text, and copies of the two strings.
Entry* Entry::BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BSScript_MergedBoundScript(const char* name, const Pair& pair)
{
    this->name.BSFixedString_ctor_BSFixedString(name);
    first.Construct(pair.first);
    second.Construct(pair.second);
    return this;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BSScript_MergedBoundScript

// @f4 0x1426e8bc0
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BSScript_BoundScript_SimpleValue {
uint64_t BSFixedString_ctor_BSFixedString();
uint64_t BSScript_BoundScript_SimpleValue_ctor_BSScript_BoundScript_SimpleValue(uint64_t, uint64_t);

uint64_t BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BSScript_BoundScript_SimpleValue(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    BSFixedString_ctor_BSFixedString();
    BSScript_BoundScript_SimpleValue_ctor_BSScript_BoundScript_SimpleValue(arg1 + 0x8, arg3);
    return arg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BSScript_BoundScript_SimpleValue

// @f4 0x1426e8c30
namespace ns_BSTScatterTableEntry_ctor_BSScriptObjectBindPolicy {
extern "C" void BSFixedString_ctor_BSFixedString(void* self, const void* other);

struct BSFixedString {
    void* data;
};

struct RefCounted {
    volatile long refCount;
};

struct Result {
    BSFixedString str;
    RefCounted* ref;
    void* unk10;
};

extern "C" Result* BSTScatterTableEntry_ctor_BSScriptObjectBindPolicy(Result* self, void* param_rdx, const void* param_r8, RefCounted** param_r9)
{
    BSFixedString_ctor_BSFixedString(&self->str, param_r8);
    self->ref = *param_r9;
    RefCounted* ref = *param_r9;
    if (ref != nullptr) {
        _InterlockedIncrement(&ref->refCount);
    }
    self->unk10 = param_rdx;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BSScriptObjectBindPolicy

// @f4 0x1426e8c80
namespace ns_BSTScatterTableEntry_ctor_BSScriptObjectBindPolicy_2 {
uint64_t BSFixedString_ctor_BSFixedString(uint64_t, uint64_t);
struct InterlockedWord4At0 {
    volatile long value;
};

uint64_t BSTScatterTableEntry_ctor_BSScriptObjectBindPolicy_2(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    BSFixedString_ctor_BSFixedString(arg1, arg3);
    const uint64_t value321 = *reinterpret_cast<const uint64_t*>(arg4);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value321;
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arg4);
    if (!(value391 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At0*>(value391)->value);
    }
    const uint64_t value501 = *reinterpret_cast<const uint64_t*>(arg4 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value501;
    const uint64_t value581 = *reinterpret_cast<const uint64_t*>(arg4 + 0x8);
    if (!(value581 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At0*>(value581)->value);
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = arg2;
    return arg1;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BSScriptObjectBindPolicy_2

// @f4 0x1426e8ce0
namespace ns_BSTScatterTableEntry_ctor_BSScriptObjectBindPolicy_3 {
extern "C" void BSFixedString_ctor_BSFixedString(void* self, const void* other);
extern "C" void BSScript_BoundScript_SimpleValue_ctor_BSScript_BoundScript_SimpleValue(void* self, void* value);

struct Cls {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" Cls* BSTScatterTableEntry_ctor_BSScriptObjectBindPolicy_3(Cls* self, void* a2, const void* a3, void* a4)
{
    BSFixedString_ctor_BSFixedString(self, a3);
    BSScript_BoundScript_SimpleValue_ctor_BSScript_BoundScript_SimpleValue(reinterpret_cast<uint8_t*>(self) + 8, a4);
    self->unk20 = a2;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BSScriptObjectBindPolicy_3

// @f4 0x1426e8e90
namespace ns_BSTScatterTableScrapAllocator_ctor_BSScriptObjectBindPolicy {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BSScriptObjectBindPolicy(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BSScriptObjectBindPolicy

// @f4 0x1426e8ed0
namespace ns_BSTScatterTableScrapAllocator_ctor_BSScriptObjectBindPolicy_2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BSScriptObjectBindPolicy_2(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BSScriptObjectBindPolicy_2

// @f4 0x1426e8f10
namespace ns_BSTScrapHashMap_ctor_u_int_BSScriptObjectBindPolicy {
void BSTScatterTableBase_ctor_BSScriptObjectBindPolicy(void*);

void* BSTScrapHashMap_ctor_u_int_BSScriptObjectBindPolicy(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSScriptObjectBindPolicy(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_ctor_u_int_BSScriptObjectBindPolicy

// @f4 0x1426e8f30
namespace ns_BSTScrapHashMap_ctor_void_BSScriptObjectBindPolicy {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_399;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_ctor_void_BSScriptObjectBindPolicy(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_399;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_ctor_void_BSScriptObjectBindPolicy

// @f4 0x1426e8f90
namespace ns_BSTScrapHashMap_BSFixedString_BSScript_MergedBoundScript_ctor {
void BSTScatterTableBase_ctor_BSScriptObjectBindPolicy_2(void*);

void* BSTScrapHashMap_BSFixedString_BSScript_MergedBoundScript_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSScriptObjectBindPolicy_2(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BSScript_MergedBoundScript_ctor

// @f4 0x1426e8fb0
namespace ns_BSTScrapHashMap_BSFixedString_BSScript_BoundScript_SimpleValue_ctor_u_int {
void BSTScatterTableBase_ctor_BSScriptObjectBindPolicy_3(void*);

void* BSTScrapHashMap_BSFixedString_BSScript_BoundScript_SimpleValue_ctor_u_int(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSScriptObjectBindPolicy_3(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BSScript_BoundScript_SimpleValue_ctor_u_int

// @f4 0x1426e90f0
namespace ns_BSScript_ScriptIsDeletedFunctor_ctor {
struct Object {
    char pad00[8];
    bool flag;  // 08
};
void BSFixedString_ctor_BSFixedString(Object* object);

// Initializes through BSFixedString_ctor_BSFixedString and clears the flag at +8.
Object* BSScript_ScriptIsDeletedFunctor_ctor(Object* object)
{
    BSFixedString_ctor_BSFixedString(object);
    object->flag = false;
    return object;
}
}   // namespace ns_BSScript_ScriptIsDeletedFunctor_ctor

// @f4 0x1426e91c0
namespace ns_BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_dtor {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x1426e92f0
namespace ns_BSTScatterTableBase_dtor_BSScriptObjectBindPolicy {
struct ValueHandle;

// One chained hash-map slot.  src: reasoned name
struct MapEntry
{
    uint64_t key;                   // 0x00
    uint64_t value;                 // 0x08
    uint64_t unk10;                 // 0x10
    MapEntry* next;       // 0x18
};

// src: reasoned name
struct HashMap
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry* buckets;    // 0x20
};

void BSScript_MergedBoundScript_dtor(ValueHandle* value);
void ScrapHeap_Deallocate(void* allocator, void* memory);
void BSFixedString_dtor(MapEntry* entry);
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSScript_MergedBoundScript(MapEntry* entry, uint64_t* value);

void BSTScatterTableBase_dtor_BSScriptObjectBindPolicy(HashMap* map)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSScript_MergedBoundScript(entry, &entry->value);
                    entry->next = 0;
                    BSScript_MergedBoundScript_dtor((ValueHandle*)&entry->value);
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(map->allocator, map->buckets);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSScriptObjectBindPolicy

// @f4 0x1426e93b0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSScriptObjectBindPolicy {
extern "C" void BSScript_BoundScript_ClearProperties(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[8];
    void* unk08;
};

struct RefCounted {
    volatile long refCount;
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor_BSScriptObjectBindPolicy(Cls* self)
{
    void* rbx = self->unk08;
    if (rbx != nullptr) {
        RefCounted* rc = static_cast<RefCounted*>(rbx);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            BSScript_BoundScript_ClearProperties(rbx);
            BSFixedString_dtor(static_cast<uint8_t*>(rbx) + 8);
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
        }
    }
    BSFixedString_dtor(self);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSScriptObjectBindPolicy

// @f4 0x1426e9420
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSScriptObjectBindPolicy_2 {
struct FixedString {
    const char* data;
};
// BSFixedString destructor.
void BSFixedString_dtor(FixedString* string);
// Destructor of the member at +8.
void BSScript_MergedBoundScript_dtor(void* member);

// A named entry: the name, then its data.
struct NamedEntry {
    FixedString name;  // 00
    char data[8];               // 08

    void BSTScatterTableDefaultKVStorage_dtor_BSScriptObjectBindPolicy_2();
};

// Destructor: destroy the data, then the name.
void NamedEntry::BSTScatterTableDefaultKVStorage_dtor_BSScriptObjectBindPolicy_2()
{
    BSScript_MergedBoundScript_dtor(data);
    BSFixedString_dtor(&name);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSScriptObjectBindPolicy_2

// @f4 0x1426e9450
namespace ns_BSTScatterTableEntry_dtor_BSScriptObjectBindPolicy {
extern "C" {
    void BSScript_MergedBoundScript_dtor(void* param);
    void BSFixedString_dtor(void* self);
}

struct BSFixedStringTarget {
    uint64_t unk_field_0;
    uint64_t unk_field_8;
    uint64_t unk_field_10;
    uint64_t unk_field_18;
};

void BSTScatterTableEntry_dtor_BSScriptObjectBindPolicy(BSFixedStringTarget* self) {
    self->unk_field_18 = 0;

    void* arg_rcx = static_cast<void*>(reinterpret_cast<uint8_t*>(self) + 0x8);
    BSScript_MergedBoundScript_dtor(arg_rcx);

    BSFixedString_dtor(self);
}
}   // namespace ns_BSTScatterTableEntry_dtor_BSScriptObjectBindPolicy

// @f4 0x1426e9520
namespace ns_BSTSmallSharedArray_operator_assign_BSScriptObjectBindPolicy {
void BSTSmartPointer_operator_assign_BGSGameScriptFragmentSystem_2(uint64_t, uint64_t);
void BSTSmartPointer_scalar_deleting_dtor_BGSGameScriptObjectBindPolicy(uint64_t, uint64_t);

int * BSTSmallSharedArray_operator_assign_BSScriptObjectBindPolicy(int *arg1,int *arg2)
{
  int *value1;

  if (*arg2 == 1) {
    if (*arg1 == 1) {
      BSTSmartPointer_operator_assign_BGSGameScriptFragmentSystem_2((uint64_t)(arg1 + 2), (uint64_t)(arg2 + 2));
      *arg1 = *arg2;
      return arg1;
    }
    if (arg1 + 2 != (int *)0x0) {
      *(uint64_t *)(arg1 + 2) = *(uint64_t *)(arg2 + 2);
      value1 = *(int **)(arg2 + 2);
      if (value1 != (int *)0x0) {
        _InterlockedIncrement((long *)(value1));
      }
    }
  }
  else {
    if (*arg1 == 1) {
      BSTSmartPointer_scalar_deleting_dtor_BGSGameScriptObjectBindPolicy((uint64_t)(arg1 + 2), (uint64_t)(0));
    }
    *(uint64_t *)(arg1 + 2) = *(uint64_t *)(arg2 + 2);
  }
  *arg1 = *arg2;
  return arg1;
}
}   // namespace ns_BSTSmallSharedArray_operator_assign_BSScriptObjectBindPolicy

// @f4 0x1426e95b0
namespace ns_BSTSmartPointer_operator_assign_BSScript_BoundScript {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

struct SharedData;
struct SharedMember;

void BSScript_BoundScript_ClearProperties(SharedData* data) throw();
void BSFixedString_dtor(SharedMember* member) throw();

// Member at 0x08 of the shared data, torn down by its destructor.
struct SharedMember
{
    uint8_t memberData[0x10];

    ~SharedMember() { BSFixedString_dtor(this); }
};

// Shared data with its reference count first.
struct SharedData
{
    long refCount;
    uint32_t pad04;
    SharedMember member;  // 0x08

    ~SharedData() { BSScript_BoundScript_ClearProperties(this); }

    static void operator delete(void* memory) { GameHeapFree(memory); }
};

// Counted pointer to shared data; the last release destroys and frees it.
struct SharedDataPointer
{
    SharedData* data;

    SharedDataPointer& BSTSmartPointer_operator_assign_BSScript_BoundScript(SharedData* newData);
};

// Assignment: takes a reference on the new data, then releases the old data.
SharedDataPointer& SharedDataPointer::BSTSmartPointer_operator_assign_BSScript_BoundScript(SharedData* newData)
{
    SharedData* oldData = data;
    if (newData != oldData)
    {
        if (newData)
            _InterlockedIncrement(&newData->refCount);
        data = newData;
        if (oldData && _InterlockedDecrement(&oldData->refCount) == 0)
            delete oldData;
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSScript_BoundScript

// @f4 0x1426e9760
namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_BSScriptObjectBindPolicy {
void BSTSmallSharedArray_operator_assign_BSScriptObjectBindPolicy(void*, void*);

bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_BSScriptObjectBindPolicy(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmallSharedArray_operator_assign_BSScriptObjectBindPolicy(*(void**)apArg1, apArg3);
    return true;
}
}   // namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_BSScriptObjectBindPolicy

// @f4 0x1426e9790
namespace ns_BSScript_ObjBindPolicyInternal_ClearAttachedScriptsFunctor_operator_call {
struct V { int type; long* ptr; };
void BSTSmallSharedArray_Clear(V* v);
void BSTSmartPointer_scalar_deleting_dtor_BGSGameScriptObjectBindPolicy(long** p, void* x);
int BSScript_ObjBindPolicyInternal_ClearAttachedScriptsFunctor_operator_call(void* a, void* b, V* src) { V v; v.type = src->type; if (v.type == 1) { v.ptr = src->ptr; if (v.ptr) _InterlockedIncrement(v.ptr); } else v.ptr = src->ptr; BSTSmallSharedArray_Clear(&v); if (v.type == 1) BSTSmartPointer_scalar_deleting_dtor_BGSGameScriptObjectBindPolicy(&v.ptr, 0); return 1; }
}   // namespace ns_BSScript_ObjBindPolicyInternal_ClearAttachedScriptsFunctor_operator_call

// @f4 0x1426e97e0
namespace ns_BSScript_ObjBindPolicyInternal_ClearBoundInfoFunctor_operator_call {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(void*);
};

extern __declspec(thread) int etMemContextS_2;

int BSScript_ObjBindPolicyInternal_ClearBoundInfoFunctor_operator_call(Object* apArg1, void* apArg2)
{
    if (apArg2 != apArg1->m8)
    {
        int value = etMemContextS_2;
        etMemContextS_2 = 0x16;
        apArg1->m0->vf5(apArg2);
        etMemContextS_2 = value;
    }
    return 1;
}
}   // namespace ns_BSScript_ObjBindPolicyInternal_ClearBoundInfoFunctor_operator_call

// @f4 0x1426e9840
namespace ns_BSScript_ClearDiskLoadedBoundInfoFunctor_operator_call {
// Callback: runs BSScript_ObjectBindPolicy_ClearDiskLoadedBoundInfo on the captured object; returns 1 (continue).

struct CallbackTarget
{
	void BSScript_ObjectBindPolicy_ClearDiskLoadedBoundInfo();
};

struct CallbackContext
{
	uint32_t BSScript_ClearDiskLoadedBoundInfoFunctor_operator_call();

	CallbackTarget* target;  // 00
};

uint32_t CallbackContext::BSScript_ClearDiskLoadedBoundInfoFunctor_operator_call()
{
	target->BSScript_ObjectBindPolicy_ClearDiskLoadedBoundInfo();
	return 1;
}
}   // namespace ns_BSScript_ClearDiskLoadedBoundInfoFunctor_operator_call

// @f4 0x1426e98e0
namespace ns_BSScript_ObjBindPolicyInternal_CopyHandlesFunctor_operator_call {
// Inside the thread's memory context 0x16: finds the slot for the owner's object (BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_Reserve) and, if there is
// one, stores the value in it; returns 1. The previous context is restored afterwards. Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }

    uint32_t saved;
};

struct Object;
void** BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_Reserve(Object* object) throw();

struct Owner
{
    int SetValue(void* value);

    Object* object;   // 00
};

int Owner::SetValue(void* value)
{
    MemoryContextScope scope(0x16);
    if (void** slot = BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_Reserve(object))
        *slot = value;
    return 1;
}
}   // namespace ns_BSScript_ObjBindPolicyInternal_CopyHandlesFunctor_operator_call

// @f4 0x1426e9940
namespace ns_BSScript_ObjBindPolicyInternal_FindBoundObjectOnChildFunctor_operator_call {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct BSTSmartPointerIntrusiveRefCount {};

namespace BSScript {

class BoundScript
{
public:
    char pad00[0x10];
    uint32_t uiFlags;               // 0x10
};

template <class T, class Policy>
class BSTSmartPointerT
{
public:
    T* pPtr;
};

}

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

namespace BSScript {

class IFindBoundObjectFunctor
{
public:
    virtual ~IFindBoundObjectFunctor();
    virtual bool Visit(const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& akObj) const;
};

namespace ObjBindPolicyInternal {

class FindBoundObjectOnChildFunctor
{
public:
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& akObj);

    const IFindBoundObjectFunctor& kFunctor;    // 0x00
    bool bFound;                                // 0x08
};

// src: PC_PDB_2019 0x1426e9940
BSContainer::ForEachResult FindBoundObjectOnChildFunctor::operator()(const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& akObj)
{
    bFound = bFound || (akObj.pPtr && (akObj.pPtr->uiFlags & 7) != 3 && kFunctor.Visit(akObj));
    return bFound ? BSContainer::kStop : BSContainer::kContinue;
}

}
}
}   // namespace ns_BSScript_ObjBindPolicyInternal_FindBoundObjectOnChildFunctor_operator_call

// @f4 0x1426e99a0
namespace ns_BSScript_ObjBindPolicyInternal_FindBoundObjectOnParentFunctor_operator_call {
namespace BSContainer {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// src: PC_PDB_2019 (BSFixedString: one pooled string entry)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();

    const void* pData;
};

// src: PC_PDB_2019 (BSTSmartPointer: one intrusive pointer)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

// src: PC_PDB_2019 (BSTSmallSharedArray<T>: one element in place, else a shared buffer)
template <class T>
class BSTSmallSharedArray
{
public:
    unsigned int GetSize() const { return uiSize; }
    const T* GetData() const { return uiSize > 1 ? (const T*)pBuffer : (const T*)&pBuffer; }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        const T* pData = GetData();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (unsigned int i = 0; i < uiSize && eResult == BSContainer::kContinue; ++i)
            eResult = arFunctor(pData[i]);
        return eResult;
    }

    unsigned int uiSize;    // 00
    void* pBuffer;          // 08 (or the single element, in place)
};

namespace BSScript {

// src: PC_PDB_2019 (BSScript::BoundScript: the script name at +8, the state in the low bits at +0x10)
class BoundScript
{
public:
    enum State { kDeleted = 3 };

    bool IsDeleted() const { return (uiFlags & 7) == kDeleted; }

    void* pVTable;              // 00
    BSFixedString sName;        // 08
    unsigned int uiFlags;       // 10
};

// src: PC_PDB_2019 (BSScript::IFindBoundObjectFunctor)
class IFindBoundObjectFunctor
{
public:
    virtual ~IFindBoundObjectFunctor();
    virtual bool operator()(const BSTSmartPointer<BoundScript>& akObj) const = 0;
};

namespace ObjBindPolicyInternal {

// src: reasoned (local search functor: any deleted child script stops the search)
struct FindDeletedChildFunctor
{
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BoundScript>& akChild)
    {
        bFound = bFound || (akChild && akChild->IsDeleted());
        return bFound ? BSContainer::kStop : BSContainer::kContinue;
    }

    BSFixedString sName;
    bool bFound;
};

// src: PC_PDB_2019
class FindBoundObjectOnParentFunctor
{
public:
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BoundScript>& akObj);

    const BSTSmallSharedArray<BSTSmartPointer<BoundScript> >& rChildScripts;  // 00
    const IFindBoundObjectFunctor& kFunctor;                                // 08
    bool bFound;                                                            // 10
};

// src: PC_PDB_2019 0x1426e99a0
BSContainer::ForEachResult FindBoundObjectOnParentFunctor::operator()(const BSTSmartPointer<BoundScript>& akObj)
{
    if (!bFound && akObj && !akObj->IsDeleted() && kFunctor(akObj))
    {
        FindDeletedChildFunctor kChildFunctor = { akObj->sName, false };
        rChildScripts.ForEach(kChildFunctor);
        bFound = !kChildFunctor.bFound;
    }
    return bFound ? BSContainer::kStop : BSContainer::kContinue;
}

}
}
}   // namespace ns_BSScript_ObjBindPolicyInternal_FindBoundObjectOnParentFunctor_operator_call

// @f4 0x1426e9ad0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptObjectBindPolicy {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableDefaultKVStorage_dtor_BSScriptObjectBindPolicy(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSScriptObjectBindPolicy(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSTScatterTableDefaultKVStorage_dtor_BSScriptObjectBindPolicy(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptObjectBindPolicy

// @f4 0x1426e9b30
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptObjectBindPolicy_2 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    void* m18; // +0x18
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSScript_MergedBoundScript_dtor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSScriptObjectBindPolicy_2(Object* apArg1, int apArg2)
{
    apArg1->m18 = 0;
    BSScript_MergedBoundScript_dtor(&apArg1->m8, apArg2);
    BSFixedString_dtor(apArg1);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptObjectBindPolicy_2

// @f4 0x1426e9ba0
namespace ns_BSScript_IFindBoundObjectFunctor_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

namespace BSScript
{
    class IFindBoundObjectFunctor
    {
    public:
        virtual ~IFindBoundObjectFunctor() {}

        IFindBoundObjectFunctor* BSScript_IFindBoundObjectFunctor_scalar_deleting_dtor(uint8_t deleteFlags);
    };

    IFindBoundObjectFunctor* IFindBoundObjectFunctor::BSScript_IFindBoundObjectFunctor_scalar_deleting_dtor(uint8_t deleteFlags)
    {
        this->IFindBoundObjectFunctor::~IFindBoundObjectFunctor();
        if (deleteFlags & 1)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
        }
        return this;
    }
}
}   // namespace ns_BSScript_IFindBoundObjectFunctor_scalar_deleting_dtor

// @f4 0x1426e9bf0
namespace ns_BSScript_IVMObjectBindInterface_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSScript_IVMObjectBindInterface_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSScript_IVMObjectBindInterface_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSScript_IVMObjectBindInterface_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSScript_IVMObjectBindInterface_scalar_deleting_dtor

// @f4 0x1426e9c40
namespace ns_BSTArray_Add_BSScriptObjectBindPolicy {
// The same machine code as BSTArray<BSTSmartPointer<BSScript::PropertyGroupInfo,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::Add(BSTSmartPointer<BSScript::PropertyGroupInfo,BSTSmartPointerIntrusiveRefCount>&) (0x1427a82e0); the declarations below are named after that copy's types.

// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

namespace BSScript {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class PropertyGroupInfo : public BSIntrusiveRefCounted {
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

typedef BSTSmartPointer<BSScript::PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount> BSScript_PropertyGroupInfoPtr;
class ScrapHeap;

// BSTArray<BSTSmartPointer<BSScript::PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>
struct BSScript_PropertyGroupInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_BSScriptObjectBindPolicy(const BSScript_PropertyGroupInfoPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t BSScript_PropertyGroupInfoPtrArrayScrap::BSTArray_Add_BSScriptObjectBindPolicy(const BSScript_PropertyGroupInfoPtr& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSScript_PropertyGroupInfoPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSScript_PropertyGroupInfoPtr*>(data)[index]) BSScript_PropertyGroupInfoPtr(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSScriptObjectBindPolicy

// @f4 0x1426e9cb0
namespace ns_BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_Add_BSScriptObjectBindPolicy {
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
	volatile long u0;
};

unsigned int BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_Add_BSScriptObjectBindPolicy(Object* apThis, Arg1* apArg1)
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
	_InterlockedIncrement(&v4->u0);
	}
	}
	}
	return v1;
}
}   // namespace ns_BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_Add_BSScriptObjectBindPolicy

// @f4 0x1426e9d40
namespace ns_BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_Add {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_Add(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_Reserve(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_Add

// @f4 0x1426e9d70
namespace ns_BSTArray_AddUninitialized_BSScriptObjectBindPolicy {
// The allocator a scratch array takes its blocks from: block, count and capacity, then two more words.
// src: RTTI (the symbol map names the vtable of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator
{
public:
    void* data;         // 0x00
    uint32_t count;     // 0x08
    uint32_t unk0C;     // 0x0C
    uint32_t capacity;  // 0x10
    uint32_t unk14;     // 0x14
};

// An array of 8-byte items grown on demand; the element count lives in its base.
class ItemArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;  // 0x18
};

// Adds one uninitialised element and returns its index.
uint32_t BSTArray_AddUninitialized_BSScriptObjectBindPolicy(ItemArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->base.AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSScriptObjectBindPolicy

// @f4 0x1426e9db0
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSScriptObjectBindPolicy {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSScriptObjectBindPolicy(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 32;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSScriptObjectBindPolicy

// @f4 0x1426e9ee0
namespace ns_BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_Clear {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_Clear(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace ns_BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x1426ea030
namespace ns_BSTSmallSharedArray_Clear {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();
void BSTSmartPointer_scalar_deleting_dtor_BGSGameScriptObjectBindPolicy(void* p, void* x) throw();
void BSScript_BoundScript_ClearProperties(void* p) throw();

class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* data;
};

struct Elem {
    long refCount;
    BSFixedString name;
};

struct Variant {
    int state;
    Elem** items;
};

void BSTSmallSharedArray_Clear(Variant* v)
{
    if (v->state == 1) {
        BSTSmartPointer_scalar_deleting_dtor_BGSGameScriptObjectBindPolicy(&v->items, 0);
        v->state = 0;
    } else if ((uint32_t)v->state > 1) {
        for (uint32_t i = 0; i < (uint32_t)v->state; ++i) {
            Elem* e = v->items[i];
            if (e && _InterlockedDecrement(&e->refCount) == 0) {
                BSScript_BoundScript_ClearProperties(e);
                e->name.~BSFixedString();
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Instance_cbuffer.Deallocate(e, false);
            }
        }
        Elem** items = v->items;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(items, false);
        v->state = 0;
    } else {
        v->state = 0;
    }
}
}   // namespace ns_BSTSmallSharedArray_Clear

// @f4 0x1426ea120
namespace ns_BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_ClearFront {
// BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_ClearFront(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x1426ea1e0
namespace ns_BSTArray_ConstructDefaultItems_BSScriptObjectBindPolicy {
struct Entry {
    uint32_t kind;  // 00
    char pad04[4];
    void* a;        // 08
    void* b;        // 10
};
struct Vector {
    char pad00[8];
    Entry* data;  // 08
};

// Constructs count entries (kind 0x10000, both pointers null) from position index.
void BSTArray_ConstructDefaultItems_BSScriptObjectBindPolicy(Vector* vector, uint32_t index, uint32_t count)
{
    Entry* entry = vector->data + index;
    if (count) {
        size_t n = count;
        do {
            if (entry) {
                entry->kind = 0x10000;
                entry->b = 0;
                entry->a = 0;
            }
            ++entry;
        } while (--n);
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BSScriptObjectBindPolicy

// @f4 0x1426ea220
namespace ns_BSTScatterTableKernel_ConstructEntry_BSScriptObjectBindPolicy {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void BSFixedString_ctor_BSFixedString(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void BSTScatterTableKernel_ConstructEntry_BSScriptObjectBindPolicy(TargetObject* object, void* value, void* context, void** source)
{
    if (object == NULL)
        return;
    BSFixedString_ctor_BSFixedString(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    object->unknown010 = value;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSScriptObjectBindPolicy

// @f4 0x1426ea270
namespace ns_BSTScatterTableKernel_ConstructEntry_BSScriptObjectBindPolicy_2 {
uint64_t BSFixedString_ctor_BSFixedString(uint64_t, uint64_t);
struct InterlockedWord4At0 {
    volatile long value;
};

void BSTScatterTableKernel_ConstructEntry_BSScriptObjectBindPolicy_2(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg1 == 0)) {
        BSFixedString_ctor_BSFixedString(arg1, arg3);
        const uint64_t value371 = *reinterpret_cast<const uint64_t*>(arg4);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value371;
        const uint64_t value441 = *reinterpret_cast<const uint64_t*>(arg4);
        if (!(value441 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At0*>(value441)->value);
        }
        const uint64_t value551 = *reinterpret_cast<const uint64_t*>(arg4 + 0x8);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value551;
        const uint64_t value631 = *reinterpret_cast<const uint64_t*>(arg4 + 0x8);
        if (!(value631 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At0*>(value631)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = arg2;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSScriptObjectBindPolicy_2

// @f4 0x1426ea2d0
namespace ns_BSTScatterTableKernel_ConstructEntry_BSScriptObjectBindPolicy_3 {
extern "C" void BSFixedString_ctor_BSFixedString(void* self, const void* other);
extern "C" void BSScript_BoundScript_SimpleValue_ctor_BSScript_BoundScript_SimpleValue(void* self, void* arg);

extern "C" void BSTScatterTableKernel_ConstructEntry_BSScriptObjectBindPolicy_3(void* self, void* a2, void* a3, void* a4)
{
    if (self == nullptr)
        return;
    BSFixedString_ctor_BSFixedString(self, a3);
    BSScript_BoundScript_SimpleValue_ctor_BSScript_BoundScript_SimpleValue(reinterpret_cast<uint8_t*>(self) + 8, a4);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20) = a2;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSScriptObjectBindPolicy_3
